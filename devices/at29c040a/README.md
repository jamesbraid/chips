# AT29C040A: byte-load program cycle, polling and block locks

Status: transcribed from the published Atmel datasheet and checked against the PDF (SHA-256 `7ab4ab1a1f0ab72b9b868464a53df8dea64dbeadda2d56a676d6beef7e7c92a7`, the digikey-hosted copy, now held in the Library under the same hash). Every page citation below was checked. The part has no register file, but its command cycles, identity bytes, polling bits and
timing are mapped in `devices/at29c040a/registers.toml` (reference `devices/at29c040a/registers.md`, QEMU header `generated/qemu/at29c040a.h`). Two published O2 board photographs show it at U203 (inferred; see
[o2-prom-rom.md](../../platforms/ip32/prom-rom.md)). The base board note in [baseio.md](../baseio/README.md) records an AMD AM29LV800B
on a different board instead.

Source: Atmel, *AT29C040A: 4-megabit (512K x 8), 5-volt only, 256-byte sector Flash Memory*, revision
`0333I-FLASH-05/02`, 17 pages. Page numbers are printed pages, which match the PDF pages.

## Byte-load program cycle (established, p. 2)

- Data is latched one byte at a time. A8 to A18 select the sector and A0 to A7 select the byte position
  inside it. Positions may be loaded in any order.
- Loading ends when no new byte load starts within 150 microseconds of the last one. Internal control then
  erases and programs the sector, which frees the external bus.
- The text gives no separate rule that waits for 256 distinct bytes before programming starts.

## Polling during a program cycle (established, pp. 3 and 11)

- The last loaded byte reads back with I/O7 complemented.
- Repeated reads at a fixed address toggle I/O6 until the cycle completes. The level of the first and last
  toggle is not fixed.
- Page 3 defines a protected write without the unlock prefix as a polling cycle that changes no array byte.

## Block protection (established, p. 4)

- The first and last 16 KiB blocks each have their own lock. A locked block is protected from erase and
  programming.

## Unloaded positions in a partial load (unknown)

- Page 2 says a byte that is not loaded erases to `0xff`.
- Page 9 waveform note 3 calls an unloaded byte indeterminate.
- Page 10 repeats that warning for the software-protected waveform and says all 256 bytes must be loaded in
  its protection algorithms.

The datasheet therefore gives no single guaranteed result for a sector that is only partly loaded. A
measurement on a physical part, or a later revision of the datasheet that resolves the contradiction,
would settle it.

## Completion time and part grades (established, pp. 2, 9, 13)

- The write cycle completes within 10 milliseconds of the final byte load (pp. 2 and 9).
- The ordering table identifies `AT29C040A-12TC` (120 ns) and `AT29C040A-15TC` (150 ns) as commercial TSOP parts
  (p. 13).

## Software data protection (established, transcribed)

- Enable: before a sector load, write `0xaa` to `0x5555`, `0x55` to `0x2aaa` and `0xa0` to `0x5555`, using
  address bits A14 to A0. Once enabled, protection survives power transitions. The prefix is drawn on page 10. Page 3 says a protected write without the command sequence still polls and leaves
  the data unchanged.
- Disable: write `0xaa` to `0x5555`, `0x55` to `0x2aaa`, `0x80` to `0x5555`, `0xaa` to `0x5555`, `0x55` to
  `0x2aaa` and `0x20` to `0x5555`, then a sector load (p. 10).

## Software identification (established, transcribed)

- Enter: write `0xaa` to `0x5555`, `0x55` to `0x2aaa` and `0x90` to `0x5555`, then wait 10 milliseconds (pp. 5
  and 12).
- Reads at `0x00000` and `0x00001` return manufacturer `0x1f` and device `0xa4`.
- Exit: write `0xf0` to `0x5555`, then wait 10 milliseconds (pp. 5 and 12).
- The board photographs do not show this mode or its use on an O2.

## Register map

The unit models four byte spaces: the 19-bit array, the 15-bit command address (A14 to A0) that the unlock cycles decode, the array
address seen in product identification mode, and the poll read. The command registers are `cmd_5555` (cycles 1, 3, 4 and 6) and
`cmd_2aaa` (cycles 2 and 5), the identity registers are the manufacturer code (`0x1f`), the device code (`0xa4`) and the two boot-block lock states, and the poll register carries
I/O7 (data polling) and I/O6 (toggle). Command bytes: `0xaa` and `0x55` unlock, then `0xa0` enable software data protection, `0x80` start
the disable or lockout sequences, `0x90` enter and `0xf0` exit product identification, `0x20` finish disable and `0x40` finish the boot
block lockout, whose last write is `0x00` to address 0 (lower block) or `0xff` to address `0x7ffff` (upper block), each followed by a 10 ms pause.
Boot block lock detection reads `0xfe` (programmable) or `0xff` (locked) from `0x00002` and `0x7fff2` in identification mode (page 4).
Timing constants are the byte-load cycle (150 microseconds), the write cycle (10 milliseconds), the identification pause and the AC
byte-load, polling and read figures (pages 6, 8, 9 and 11). All of them are established from the datasheet's pages; the upper boot
block base is arithmetic on a 512 KiB array (inferred).

## How the shipped IRIX O2 kernel programs it (software expectation)

The 6.5.30 O2 kernel object (`root/IP32/usr/cpu/sysgen/IP32boot/kernel.o`, listed in the inventory) carries `flash_write_sector` at `.text`
offset `0x2574` (288 bytes), read in full. The IRIX 6.5 base media's copy of the same object carries a routine with the same
steps at `0x23c8`, also read in full. For one sector:

- It refuses a destination whose low eight bits are not zero (a sector is 256 bytes, matching the part), printing a message and
  returning 1.
- It raises the interrupt level, sets bit 0 of the 64-bit MACE ISA control word at physical `0x1f310008` (the flash write
  enable, `misc` in [devices/mace_isa](../mace_isa/registers.toml)) with a read-modify-write that keeps the low byte, and stores the 256
  bytes one at a time in ascending order with single-byte writes.
- It clears bit 0 again, restores the level, waits 7000 microseconds, then reads the last byte of the sector (offset 255) and compares
  it with the last source byte. If they differ it waits 1000 microseconds and reads again, up to 1000 re-reads (a final 1000
  microsecond wait precedes the timeout), and prints an error and returns 1 on timeout. The test is whole-byte equality, so it reads
  as DATA polling on the last loaded byte (**inferred**): the part returns the complement of bit 7 until the cycle ends.
- It never writes the `0xaa`, `0x55`, `0xa0` prefix. That agrees with the part's software data protection being off, which the datasheet
  says is the state it ships in (page 3); it is **inferred** that the O2 fitted part is in that state, and a part with protection on would
  ignore these writes.
- The shipped IP32 flash header gives a 256-byte flash page, a 512 KiB flash and a 16 KiB protected segment at its start. How the
  16 KiB segment relates to the part's boot block lockout is **unknown**; the kernel routine does not touch the lockout.

The IRIX `flash` and `flashinst` tools on the same media are the Everest and Origin PROM updaters and were not read for the O2. The
O2 PROM's own flash writer (its environment-variable rewrite path) was not read either: a scan of the PROM image for the two unlock
addresses found none in the uncompressed image, which settles nothing if some segments are compressed. Route: decode the PROM routine
named `rewriteFlashSegment`.

## Chip erase (unknown)

- Atmel calls chip erase an optional six-byte command and refers its details to a separate application note
  (p. 3). This datasheet does not give the sequence, so none is recorded here.
