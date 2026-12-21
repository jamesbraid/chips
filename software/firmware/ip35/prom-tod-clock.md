# IP35 PROM 6.210: reading the time-of-day clock

Scope. The BASEIO (I/O) PROM monitor inside `ip35prom.img` 6.210 (gzip ELF at image offset `0x8cbb0`, linked at
`0xc000000013000000`), read in Ghidra as a flat image and checked against the disassembly. Addresses are monitor
addresses. Ratings follow [AGENTS.md](../../../AGENTS.md): established, observed, software expectation, inferred, approximation, unknown.

## Established

- `0xc000000013040560` (`cpu_get_tod`, named by its own message strings, 800 bytes) is the only routine in this
  monitor that touches the clock. It fills a time record for its caller (`0xc0000000130a6abc` returns it; the ARCS-style
  time call and the elapsed-seconds helper `0xc0000000130d2f9c` use it). The monitor has no clock writer: the cached base and layout words are used only by the probe and `cpu_get_tod`,
  and neither stores a time field; its only related string is `fixme: cpu_update_nvram`. The monitor does store control
  bytes: the probe writes bytes `0xb` and 6, a layout 1 read writes `0x7ff8` and a layout 2 read writes `0xb`.
- The base is `0x80000` above the register base of an IOC the monitor finds in the configuration data. One lookup
  routine is tried first (`0xc0000000130dcc6c`), then a second (`0xc0000000130dcc24`); the code names neither chip, so
  which is the IOC3 and which the IOC4 is inferred from the order of the words in the error text. Neither found: it prints `Did not find an IOC3 or IOC4 NVRAM base address`. The
  first use (`0xc000000013040510`) writes 0 to byte `0xb`, `0xff` to byte 6, then `0x80` to byte `0xb`. Byte 6 reading
  back `0xff` selects layout 1, anything else layout 2. The probe runs for whichever IOC was found; unlike the kernel,
  the monitor has no IOC4 shortcut.
- Layout 1: byte `0x7ff8` gets `0x40` (freeze), BCD year `0x7fff`, month `0x7ffe`, date `0x7ffd`, hours `0x7ffb`, minutes
  `0x7ffa`, seconds `0x7ff9`, then `0x7ff8` gets 0. Layout 2: byte `0xb` gets 0, BCD seconds, minutes, hours, date,
  month, year at bytes 1, 2, 4, 8, 9, `0xa`, then `0xb` gets `0x80`. Fields are decoded as high nibble times 10 plus low nibble,
  with no range check.
- Year arithmetic: the BCD year plus `0x7b2` (1970), in both layouts. No century byte is read and no leap rule is
  applied; the record holds a full year and the seconds helper does its own calendar sum.

## Inferred

- The I-brick's 32 KB NVRAM test range makes layout 1 the likelier one on IO7 (see the check against the monitor code below); the part is still unnamed.
- Layout 1 is the Mostek M48T35 / Dallas DS1742 family map (control byte, clock in the top eight bytes of the part).
- Layout 2 matches the Dallas DS1286 register map: seconds at 1, minutes 2, hours 4, date 8, month 9, year `0xa`, command
  register at `0xb` whose bit 7 is the transfer-enable bit. The match is by offsets only; no name appears in the PROM.

## Unknown

- Which layout the I-brick IO7 uses: the monitor probes at run time, so the code does not say. The part on IO7 is
  therefore **unknown** from this PROM.
- The 1970 base here disagrees with the 1968 base IRIX uses for the same bytes
  (the kudzu repository's `software/kernel/ip35-tod-clock.md` has the IRIX side): a clock IRIX
  set reads two years later in the monitor. The two callers of the time routine (`0xc0000000130a6fdc`,
  `0xc0000000130d2fa4`) were not read, so what the monitor does with the value is unknown.

## The IRIX side, for comparison (established, 6.5.30 `unix.IP35`, listing read)

The kernel's clock reader `rtodc` is at `0xc00000000006a438` (1324 bytes) and its writer `wtodc` at `0xc00000000006a964` (1060 bytes). `rtodc` adds
the BCD year to a base of **1968**, not 1970 (`addiu a5,v0,1968` at `0xc00000000006a5b4`); `wtodc` subtracts the same 1968 (`addiu ...,-1968` at
`0xc00000000006abdc` and `0xc00000000006ad04`, one per layout). The layout probe is the monitor's sequence: store 0 to byte `0xb`, `0xff` to byte 6, `0x80` to byte
`0xb`, then read byte 6 and compare with `0xff` (stores at `0xc00000000006a7a8`, `0xc00000000006a7b0`, `0xc00000000006a7b8`; the read-back `lbu` at `0xc00000000006a7bc`).
So the two programs agree on the probe and the layouts and disagree on the year base by two years; the monitor never writes the clock.

## Checked against the monitor code

Checked by an independent re-read of the PROM 6.210 I/O monitor (gzip ELF at image offset `0x8cbb0`), Ghidra (flat load, decompile of
`0xc000000013040560` and `0xc000000013040510`) cross-checked with a full MIPS disassembly. Checked and matching: `cpu_get_tod` adds
`0x7b2` (1970) to the BCD year in both layouts; both layouts' offsets and the probe order (0 to byte `0xb`, `0xff` to
byte 6, `0x80` to byte `0xb`, then read byte 6) match; no century byte is read; no routine stores a time field.

Not yet checked: the two callers of the time routine (`0xc0000000130a6fdc`, `0xc0000000130d2fa4`).
