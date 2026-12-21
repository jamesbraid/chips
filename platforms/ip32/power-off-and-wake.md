# O2 software power-off and the wake alarm

Question answered: (1) what supplies the mode-PROM pad 8 on the O2 CPU module, and whether that supply stays up through a software power-off; (2) how a user sets the wake alarm from IRIX and from the PROM, and whether the stock PROM 4.18 holds an alarm-set or power-off routine. Pad 8 is covered in [cpu-module-connector.md](cpu-module-connector.md) section 1; the byte-order question this serves is in [reset-byte-order.md](reset-byte-order.md).

Sources: the IRIX 6.5.7 source tree (kernel and PROM code, described by role below); the PROM 4.18 image (sha256 `11230c35…`, read from the local cache, never committed); the Maxim DS1685/DS1687 datasheet as summarised in [devices/ds1685/README.md](../../devices/ds1685/README.md); and the Library, searched for an O2 standby or power-supply description. Ratings follow [AGENTS.md](../../AGENTS.md): established, observed, software expectation, inferred, approximation, unknown. Nothing was run on hardware. The 6.5.22 and 6.5.30 trees were not read.

## Short answers

| Question | Answer | Grade |
|---|---|---|
| What feeds pad 8 (the mode-PROM supply) on the O2 CPU module? | Unknown. No held document gives a standby rail for the module, and no O2 power-supply description was found in the Library. | unknown |
| Does pad 8 stay up through a software power-off? | Unknown. The power-off path sets PAB, which drives the clock's PWR pin (below). Whether that pin switches the supply that feeds pad 8 is inferred, not documented, so pad 8 stays up only if its supply is off that switched rail. Nothing held says which. | unknown |
| How does IRIX set the wake alarm? | Command `wakeupat`, which calls `syssgi(SGI_SET_AUTOPWRON)`. The kernel stores the time and programs the clock's hour and minute alarm at halt. | established (code) |
| Does IRIX power the machine off? | `shutdown -p -i0` (and `halt -p`) set the power-off flag, then the kernel's halt path programs the alarm and calls its own `cpu_powerdown`. | established (code) |
| Does the stock PROM 4.18 hold an alarm-set routine? | Source: yes. `off` with a date (`poweroff_cmd`) sets the alarm and powers off. The image holds the message strings. The code that prints them was not located in the shipped image. | established (source); observed (strings); unknown (shipped code address) |
| Does the PROM have a power-off entry? | Yes: the ARCS PowerDown vector (index 4) and the monitor command `off` with no arguments. The patcher at `0x81000530` stores `0xbfc01648` in that vector, so the running entry is the flash routine there, not `0x810005d0` (a stub that the patcher overwrites). The source path from either reaches `cpu_powerdown`; the shipped image's path past its start-reason dispatch is unknown. | established (source); established (disassembly of the 4.18 patcher and stub, from [../../software/firmware/ip32/prom-software.md](../../software/firmware/ip32/prom-software.md)); unknown (shipped path to `cpu_powerdown`) |

## 1. What holds power through a power-off

**The clock and its power-off bit (established for the code and the pin; inferred for the supply).** The IRIX kernel's `cpu_powerdown` (the IP32 kernel board code) and the PROM's (the IP32 PROM source (hard-reset wrapper)) both drive the real-time clock, a DS17287-family part (the DS17287 clock header; the Maxim part is the DS1685/DS1687 in [devices/ds1685/README.md](../../devices/ds1685/README.md)). They select bank 1, enable the kickstart and alarm-power bits, clear the kickstart and wake flags, and set bit 3 of bank-1 extended control A (PAB). The Maxim datasheet (page 21) defines PAB as the PWR pin's state: PWR is active low while PAB is 0 and high impedance while it is 1. That PWR switches the O2's supply is not documented; it is inferred from the pin's use in the datasheet and in the kernel. The kernel's loop repeats the write and a one-second delay if the machine is still powered, which is the only evidence in the code of what it expects to happen.

**What keeps the clock alive (inferred).** The devices page says the part runs from the auxiliary battery when VCC is absent, and that a kickstart while unpowered drives PWR low to switch the supply on. The O2's own battery and its wiring are not described in any held document, so the clock's supply on the O2 is unknown.

**Pad 8 (unknown).** Whether the module's pad 8 supply is on the PWR-switched rail is not documented. A standby rail would keep the pad up through the power-off; a rail switched by PAB would not. The third-party project's board draws its power from pad 8 (see cpu-module-connector.md section 1), which is a claim about that project, not a fact about the module.

**Settling this.** The O2 power-supply schematic or service description, showing which rail feeds the module connector and whether PWR switches it. Or a physical measurement of pad 8 across a software power-off, which is a physical test and is not requested here.

**Library search.** An origami-library search for O2 standby, power-supply and module power-off text returned only unrelated mirror files. Also read for a standby rail, with no result: the O2 Workstation Hardware Reference Guide (007-3275-003) and the O2+ guide (007-4486-001), whose power-supply sections cover only replacing the supply and the connector pinouts of external ports; the O2 CPU upgrade instructions (007-3998-003); the CRIME 1.5 and MACE specifications, whose pin tables list only core and I/O 3.3 V supplies for the chips and no standby or always-on net; and the IRIX source, where a search for "standby" in the IP32 kernel and PROM code finds only an audio codec state, and the clock code that sets the power-off bit names no rail. No O2 power-supply description was found. This does not prove none exists.

**Unknown: which supply feeds the mode-PROM pad on the module, and whether it stays up through a software power-off.** It would be settled by the O2 power-supply or motherboard schematic (which rail reaches the module connector's pad-8 net, and whether the clock's PWR output switches it), or by measuring pad 8 across a software power-off. Nothing in the processor documents requires it to stay up: the stream is read only after `VccOk` rises (see [cpu-module-connector.md](cpu-module-connector.md) section 2), so a switched rail is sufficient for a power cycle to re-read it.

## 2. How a user sets the wake alarm

**From IRIX (established, code).**

- The user command is `wakeupat` (its date parser). It reads an AT-style date, rejects a time already past, and calls `syssgi(SGI_SET_AUTOPWRON, when)`. the `shutdown(1M)` manual page names `wakeupat` as the way to power back on. There is no `wakeupat` man page in the tree.
- The syscall command is `SGI_SET_AUTOPWRON` (value 104, `sys/syssgi.h`). The handler in the kernel syssgi handler checks `CAP_SYSINFO_MGT` and stores the time in `autopoweron_alarm`. It is enabled only when `softpowerup_ok` is set, and the IP32 kernel initialisation code sets it, so the path is on for IP32.
- The kernel programs the alarm from `set_autopoweron` in the IP32 kernel clock code. It writes the minute and hour alarm registers, and sets the date-alarm byte to its don't-care value, so the alarm matches any day. Seconds are ignored. The wake is at the next matching hour and minute.
- Documentation disagrees with the code. The `syssgi(2)` manual page says the call is implemented only on Octane, Indy, Indigo2 and Challenge M. The IP32 init code enables it. Graded: the code is established; the man page is stale (established as text).

**Power-off from IRIX (established, code).**

- `shutdown -p -i0`, or `halt -p` (which calls `shutdown -y -g0 -i0 -p`), is the user path (the `shutdown` and `halt` scripts). For state 0 with `-p`, the script runs `uadmin(A_SETFLAG, AD_POWEROFF)` and then `init 0`.
- On IP32, the kernel's halt path in the kernel ARCS interface code calls `set_autopoweron()` and then the kernel's own `cpu_powerdown()` when the power-off flag is set. It does not call the PROM's PowerDown vector on this path. The kernel's power switch (the IP32 kernel board code) also calls `set_autopoweron()`.
- So the alarm is programmed from the stored `autopoweron_alarm` at halt, not when `wakeupat` runs. A plain `reboot` does not power off.

**From the PROM (established, source; shipped code unknown).**

- the PROM's standalone library source (power-off command) is registered as the monitor command `off` in the IP32 PROM's command table (the IP32 PROM source (firmware main code), entry text "power off machine:\toff").
- `off` with no argument calls `cpu_powerdown(0)`, which powers off with no alarm. `off` with a date, either `mmddhhmm[ccyy|yy][.ss]` or `day hour minute`, writes the hour and minute alarms and the bank-1 date byte, then calls `cpu_powerdown(1)`. That is the PROM's alarm-set routine, reachable from the serial console prompt. The date byte is written before `cpu_powerdown` selects bank 1, and the PROM does not select it first, so the write reaches the bank-1 alarm only if the caller left bank 1 selected (inferred from the source; the IRIX kernel selects bank 1 before its write; not run).
- The source's PowerDown dispatch (`powerdown()` in the IP32 PROM source (firmware initialisation)) calls `cpu_powerdown()` and writes no alarm. In the 4.18 image the vector holds the flash routine `0xbfc01648`, which re-enters with start reason 4 ([../../software/firmware/ip32/prom-sloader.md](../../software/firmware/ip32/prom-sloader.md)). The reason-4 entry (`0x81000880`) calls `0x810000e0`, which was not traced, so the shipped path to `powerdown()` is unknown. Source inconsistency: the firmware initialisation code declares `cpu_powerdown(void)`, but the hard-reset wrapper defines `cpu_powerdown(int setwie)`. The call passes no argument, so the value of `setwie` at the call is whatever register holds it. Effect on the wake-interrupt-enable bit: unknown.

**Shipped PROM 4.18 (observed for strings; code unknown).**

- Image: `ip32prom-4.18.image`, sha256 matches `11230c35…`. The `firmware` segment's header (`SHDR`) is at file offset `0x9300`, and its first word branches to `0x81000048`, so flash-to-file mapping for the firmware is `0x81000000` = file `0x9300`. The halt-vector code at `0x81000530` disassembles to the stores documented in [../../software/firmware/ip32/prom-firmware-start.md](../../software/firmware/ip32/prom-firmware-start.md), which confirms the mapping.
- Strings present (observed): "power off machine:\toff" at `0x81049114`; "Setting alarm to %d %d %d" at `0x81051b58`; "Okay to power off" (three copies, the halt message); "Power supply did not shut down" (two copies).
- The code that prints or calls them was **not located**. No literal pointer word and no lui/addiu pair to these addresses was found in the firmware body. The monitor command table at `0x81054100` decodes as 12-byte rows, but the rows I checked point into the middle of their strings (help pointers consistently 8 or more bytes past the text start), so I could not identify the `off` row or its function address. Unknown. Tools used: capstone under uv (MIPS64 big-endian), with objdump lacking MIPS support on this host.

**Settling the shipped routine.** A disassembly of the monitor command table with the correct row layout (a Ghidra MIPS pass is the primary tool), or a model run of `off` with a date, which shows what a model does and is not hardware evidence.

## 3. What this changes for the emulator flow

A design that powers the O2 off and wakes it from the calendar alarm relies on two facts here: the alarm IRIX sets matches hour and minute on any day, and the PROM's `off` routine exists in source. A PROM alarm set with a date is meant to match that day too, but that is inferred (see section 2). The source part is established; the shipped part is observed only as strings. Whether the module is still powered at the wake depends on pad 8, which is unknown (section 1).
