# Origin 200 and 2000 (IP27): how IRIX restarts, halts and powers off

Questions answered: (1) what IRIX's `sysctlr_power_off` does and how the request reaches the module controller; (2) what the halt path ends in. The restart store, the reset value and the PROM's reading of the request word are on [prom-node-numbering](../../software/firmware/ip27/prom-node-numbering.md) ("Reboot reset type"); the power domains and what the controller does with `pwr d` are on [power-and-reset-domains](power-and-reset-domains.md).

Sources: the IRIX 6.5.7 source (kernel shutdown, system-controller and ELSC code, and the base I/O PROM's start-up code), read and described in our own words; the 6.5.22 `unix.IP27` and 6.5.30 miniroot `unix.IP27` kernels; the base I/O PROM 6.156 (`io6prom-6.156.img`, sha256 `024d2f28…`). Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown. Nothing was run on hardware.

## Short answers

| Question | Answer | Grade |
|---|---|---|
| What does `sysctlr_power_off` send, and how? | For every module: the display text `PowerOff` (`dsp PowerOff`), the console text `Removing power.`, then `pwr d 1` (power down in one second); then it spins. Each is one controller packet over the node's I2C master at slave address 8. No Hub reset register is touched. | established |
| What does halt end in? | The restart routine, not a stop. It stores the restart request word (`0x0ead0030`, with `0x100` added when not panicking) to every node, waits 1 s, then resets the Hub through the network-port reset register. The base I/O PROM reads the word and enters its interactive mode instead of booting. | established for the kernel and for the base I/O PROM 6.156 |

## From the system call to the restart routine

`uadmin` command 1, or command 2 after it has killed processes and unmounted the root, calls `mdboot` with the function code. Codes 0 (halt), 2 and 3 end at `prom_reboot`; codes 2 and 3 first print "Sorry, no interactive reboot." and "Sorry, no standalone exec." and carry on as halt. Code 1 (boot) ends at `prom_autoboot`. Code 9 sets the power-off flag first and then ends at `prom_reboot`; `uadmin` command 256 with function 9 sets the flag alone. **established** (6.5.7 source; 6.5.22 `mdboot` at `0xc0000000001fa4f0`).

`prom_reboot` calls `prom_reinit` unless the machine is panicking. On IP27 `prom_reinit` (6.5.22 `0xc0000000000194b4`) does one thing: it calls `he_arcs_restart` (`0xc0000000000296c4`). It tests no power-off flag. `prom_autoboot` calls `he_arcs_reboot`. Both enter the restart routine, with `0x0ead0030` or `0x0ead0040`. No ARCS firmware vector is called. **established** (disassembly of both kernels; the IP35 `prom_reinit` differs, see [restart-halt-and-power-off](../ip35/restart-halt-and-power-off.md)).

## Halt

The restart routine runs the same way for halt, function 2 and function 3, with `0x0ead0030`:

1. Store the word (plus `0x100` when the panic level is zero) to the Hub's processor-A error-stack address register on every node.
2. Wait 1 s for the console to drain.
3. If the reboot-on-panic setting is 2, send `rst` to the module controller, and fall back to the Hub reset if that fails. The shipped value is -1.
4. Otherwise the master processor, and every other processor from its second pass, repeats every 3 s: with the power-off flag clear it stores `0x81` to the network-port reset register; with the flag set it calls `sysctlr_power_off(0)`.

**established** (6.5.7 source; both 6.5.22 and 6.5.30 kernels read in full, see the prom-node-numbering page). Halt therefore never stops in the kernel: it resets the node and relies on what the PROM does with the word.

**What the PROM does with it (established for the base I/O PROM).** The processor PROM (6.156 image `ip27prom.img`) keeps the word, skips diagnostics when bit 8 is set and does not read the command in bits 7 to 4. It leaves the word in the processor's `LLAddr` register. The second stage on the base I/O board reads it back, clears it (the clear is from the source; the listing shows the reads), then tests the whole value: `0x0ead0030` calls the interactive-mode entry (the System Maintenance Menu and command monitor), `0x0ead0040` runs the reboot routine (autoboot at once; on failure it prompts, then enters interactive mode), and anything else runs the normal start-up. In the 6.156 image the compares are at `0xc000000011c82b78` and `0xc000000011c82b84`, the interactive-mode entry is `0xc000000011c00388` (it re-enters the monitor from inside the PROM, as its source does) and the reboot routine is `0xc000000011c81284`. A routine called just before the compares (`0xc000000011c814b8`) can force `0x0ead0030` unless the word is already one of the two (`0xc000000011c82b50` to `0xc000000011c82b6c`); the source calls it the skip-auto-boot virtual switch (**inferred** from the match). The vector stubs at `0xc000000011c00358` to `0xc000000011c00384` load `0x0ead0010` to `0x0ead0040` and are not reached by the kernel's restart path. **established** for the compares and the three targets; the role of each target is **inferred** from its match to the 6.5.7 PROM source (the interactive entry's `0xfeeddead` check at `0xc000000011c003dc` matches the source's).

So after IRIX halt an Origin 2000 resets and stops at the PROM menu without autoboot, and after reboot it resets and boots at once. A HAL that prints "It is now safe to turn off your computer" and spins matches neither.

## Power off: `sysctlr_power_off`

The restart routine calls it with `sdonly` 0 (so every module is addressed), after the word store and the 1 s wait, when the power-off flag is set (step 4 above). The controller-initiated shutdown thread calls it too, with 0 at once when init cannot be signalled and with 1 after the clean-shutdown timeout, which limits it to the modules marked for shutdown ([power-and-reset-domains](power-and-reset-domains.md), "Shutdown and the end state"). Body (6.5.7 source; 6.5.22 kernel at `0xc00000000003f414`, 6.5.30 at `0xc00000000003f990`, the same calls and constants):

1. If the router power-fail workaround flag is set, switch the module-external links to 8-bit mode (`llp_pfail_switch(8)`).
2. For each module, send `dsp PowerOff`: the controller's 8-character display. The helper pads the text with spaces to eight characters.
3. For each module, queue `Removing power.` and a newline on the controller's console channel and flush it. The ELSC "UART" is a 128-byte ring in the kernel; the flush sends it as another controller command.
4. For each module, send `pwr d 1`: the argument is hexadecimal seconds, 1.
5. Loop forever.

Each send holds the module's controller lock at the highest interrupt level (source), builds a packet (length byte, command text, byte that makes the sum zero) and sends it, then reads the reply packet, with one combined I2C transfer through the module's first node: slave address 8 on that node's Hub I2C master (junk-bus registers `0x220000` and `0x220008`). The reply is parsed but a failure of `pwr d` only prints a warning; nothing is retried. **established** (source and both kernels for the sequence; packet format and registers in [devices/l1](../../devices/l1/README.md) "IP27 ELSC" and [devices/hub](../../devices/hub/README.md)).

What the controller does on `pwr d 1` (module power removed after one second, an Origin 200 master forwarding `pwr d 0` to its slave) is on [power-and-reset-domains](power-and-reset-domains.md), "Shutdown and the end state".

## Not settled

| Unknown | What would settle it |
|---|---|
| Whether the base I/O PROM of every released version (below 6.156) takes the same three-way branch | The earlier `io6prom` images in [software/firmware/ip27/generated](../../software/firmware/ip27/generated): the same compare against `0x0ead0030` and `0x0ead0040` |
