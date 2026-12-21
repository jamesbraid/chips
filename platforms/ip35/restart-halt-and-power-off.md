# Origin 300 and 3000 family (IP35): how IRIX restarts, halts and powers off

Question answered: what IRIX's halt path ends in, and how it powers the machine off. The restart store sequence and values are on [prom-md-config](../../software/firmware/ip35/prom-md-config.md) ("Reboot reset type") and the cross-CPU stop on [partitioning](partitioning.md); this page adds the halt ending and the two power-off routes.

Sources: the 6.5.22 `unix.IP35` kernel (read here, with symbols) and the 6.5.30 kernel (read in chips, same shape); the IP35 PROM 6.210 (`ip35prom.img`, sha256 `d74b4b7e…`); the L1 request list in [devices/l1](../../devices/l1/README.md). The 6.5.7 source has no IP35 board code, only the shared `uadmin` and `mdboot` code, which the 6.5.22 kernel matches instruction for instruction in its switch. Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown. Nothing was run on hardware.

## Short answers

| Question | Answer | Grade |
|---|---|---|
| What does halt end in? | The restart routine with `0x0ead0030`, not a stop: the word is stored to every node, then the Bedrock is reset (`1` to `+0x1680010`, `6` to `+0x1680008`). Which stage then stops at a menu is not in the held PROM. | established for the kernel; the PROM-side stop is inferred |
| How does it power off? | When the power-off flag is set, `prom_reinit` sends the L1 request `0x2005` (task 6, local L1) and spins. No word is stored and no reset register is written. | established for the call; that `0x2005` powers off is inferred from the name |
| Is there a second route? | Yes, inside the restart routine: with the flag set it sends the L1 text command `* pwr d`, or `p <partition> pwr d` to the L2. Reached only by the reboot path. | established for the strings and calls; the switching word is unknown |

## Halt

`uadmin` reaches `mdboot` (6.5.22 `0xc000000000271314`) with the function code. Its switch matches the Origin 200 one: codes 0, 2 and 3 end at `prom_reboot` (`0xc00000000027194c`), code 1 at `prom_autoboot` (`0xc0000000000404c0`), and code 9 stores 1 to the power-off flag first. **established** (6.5.22 disassembly).

`prom_reinit` (`0xc0000000000404dc`) tests the power-off flag. Clear, it calls `he_arcs_restart` (`0xc000000000041188`), which enters the restart routine with `0x0ead0030`. `prom_autoboot` has no test and calls `he_arcs_reboot` (`0xc0000000000411a8`), `0x0ead0040`. **established**.

The restart routine stores the word, waits 1 s and then runs the Bedrock reset, as in the page linked above. So halt resets the node; it does not stop the kernel in a loop and does not call the PROM. **established**.

**What stops the machine at the PROM afterwards (inferred).** The node PROM 6.210 reads the word from local-block `+0x8010`, writes it, with bit 8 cleared, to the processor's `LLAddr` register (`0x1fc69d98` to `0x1fc69da0`) and clears the marker and command bits in the register. It prints "Skipping diags as requested by kernel" when bit 8 was set. It does not branch on the command nibble: its one other reader of `LLAddr` (`0x1fc620a4`) sets the nibble to restart (`0x30`) when the partition record is invalid, which stops auto-boot in the same way the Origin 200 PROM does. The 6.210 image holds no maintenance-menu text, so the stage that would test `0x0ead0030` against `0x0ead0040` is another image, the base I/O PROM, which is not held. On the Origin 200 the matching stage does branch ([restart-halt-and-power-off](../ip27/restart-halt-and-power-off.md)); that the IP35 stage does the same is **inferred**. The image that would settle it is the Origin 300 or 3000 base I/O PROM.

## Power off

**Route 1: `prom_reinit` (halt with `-p`, power-off function 9).** With the flag set, `prom_reinit` calls `get_elsc` and `elsc_pwr_off` (`0xc0000000000d182c`) and then branches to itself. `elsc_pwr_off` opens the local L1 (target `0x0ffff000`), sends request `0x2005` with task 6 and no arguments, and parses the answer; `prom_reinit` ignores the result. Every CPU runs this wrapper, so each sends the request (see partitioning). The restart store and the reset registers are not reached. **established** (kernel and the `l1_command.o` reading in [devices/l1](../../devices/l1/readings/IP35-l1_command.o.md)). That `0x2005` removes power is **inferred** from the name; the L1 firmware that serves it is not read here. It would be settled by the L1 request table of the 1.44.0 firmware in the sysco repository.

**Route 2: the restart routine, flag set.** `prom_reinit` takes route 1 first, so the routine sees the flag only when entered through `prom_autoboot`: function 1 after the flag was set alone, or the panic path that reboots. After the word store and the 1 s wait, and with the reboot-on-panic word not 2, the master CPU (and any CPU after its first pass) calls `sc_power_down_all` (`0xc0000000000d24f8`) every 3 s instead of the network reset. It then:

- with the word at offset `0x8c68` from the pointer held at the fixed address `0xffffffffffffc400` above zero: asks the L1 for its partition number (`elsc_partition_get`) and sends the text command `p <number> pwr d` to the L2;
- otherwise: calls `sc_power_down` (`0xc0000000000d24ac`), which sends `* pwr d` to the local L1.

Both go through `sc_command_interp` as request 0 (execute a text command, task 3). It builds the target address from its type argument (shifted left 28), rack `0x3ff` and bay `0x3f`: `0x1ffff000` for the L2 route, `0x0ffff000` for the local L1. **established** for the strings (file offsets `0x40bd80` and `0x40bd88` in the 6.5.22 kernel), the two calls and the constants. What that word holds is **unknown** (no held source names it); the layout of the structure the fixed address points at would settle it. That the L1 treats `pwr d` as power-down is **inferred** from the L1 command table ([devices/l2](../../devices/l2/README.md) lists the same text sent by the PROM).

## Not settled

| Unknown | What would settle it |
|---|---|
| Which stage stops at the maintenance menu after halt on IP35 | The base I/O PROM image for the Origin 300 or 3000 |
| Whether the L1 serves `0x2005` as power-off | The L1 request table of the shipped firmware |
| What the word at offset `0x8c68` from the pointer at `0xffffffffffffc400` is | The layout of the structure that pointer addresses |
