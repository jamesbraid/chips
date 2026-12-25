# AT29C040A: byte-load program cycle, polling and block locks

Status: transcribed from the published Atmel datasheet and checked against the PDF (SHA-256 `7ab4ab1a1f0ab72b9b868464a53df8dea64dbeadda2d56a676d6beef7e7c92a7`, the digikey-hosted copy, now held in the Library under the same hash). Every page citation below was checked. Also called the O2 system PROM flash, the boot flash, the 29C040A or "flash PROM" (512 KiB, 4 Mbit, socketed at U203 on the photographed boards). The part has no register file, but its command cycles, identity bytes, polling bits and
timing are mapped in `devices/at29c040a/registers.toml` (reference `devices/at29c040a/registers.md`, QEMU header `generated/qemu/at29c040a.h`). Two published O2 board photographs show it at U203 (inferred; see
[prom-rom.md](../../software/firmware/ip32/prom-rom.md)). The base board note in [baseio.md](../baseio/README.md) records an AMD AM29LV800B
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
- The toggle advances with the read cycles, not with time: the toggle-bit waveform note says toggling `OE` or `CE` or both
  operates it, any address may be used if it does not vary, and `OE` must stay high at least 150 ns (`tOEHP`) between reads
  (p. 11, notes 1 to 3; established). Each read cycle therefore flips it once. How many flips a multi-byte CPU read causes
  follows from how MACE splits it into byte cycles (inferred; not stated).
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
would settle it. No O2 software depends on it: the kernel writer loads all 256 positions of each sector and the
diagnostic writes a whole sector back. The one partial load found is the last sector of the PROM's writes of a `0x3f0`
`env` segment, which leaves 16 bytes unloaded past the segment end and below `post1` at `0x4400`
([pacing](#how-the-o2-prom-paces-its-sector-loads)). Anything that models the
part must pick a value for an unloaded byte; `0xff` is the only one the datasheet writes down (p. 2), and it is a
choice, not a measured result.

## Partial loads, repeated bytes and the 10 ms bound

- The write cycle time `tWC` is at most 10 ms (p. 9). The page 9 waveform draws it from the rising edge of the last `WE` pulse (byte 255), so the 150 microsecond load window is inside the 10 ms (established for a full sector; inferred for a partial load, which the figure does not draw).
- A load of fewer than 256 positions ends only by the 150 microsecond rule above. No page gives a different trigger for a partial load.
- The datasheet says nothing about a byte loaded twice at one position inside a sector load, or about a load of `0xff` at a position. Unknown: whether the last write wins and whether `0xff` counts as loaded; would be settled by a read of a physical part. Page 2's "erase then program the whole sector" wording means a zero bit can return to one, so a program always replaces all 256 bytes of the sector (established, p. 2).
- A byte write to a different sector during a load: the datasheet requires A8 to A18 to hold the sector address on every write pulse (p. 9 note 1) and does not say what happens otherwise. Unknown: whether the cycle aborts, programs the first sector or corrupts it; would be settled by a read of a physical part.
- Polling reads: the last loaded byte reads with I/O7 complemented, so the polled address is the last byte loaded, not the highest offset (established, pp. 3 and 11; the second half is inferred from the first).

## MACE write gate and a cycle already running

- The MACE specification (SHA-256 `ecbb68807837ee71dffe6296331f6477f7b0990a4d459f9ec4e6e0d15cd748aa`, pp. 124 and 133) makes miscellaneous-control bit 0 a gate on further byte writes to the flash: with it clear, writes are discarded. It describes the bit as nothing else, in particular not as a flash power control or a program cancel.
- The part latches address and data internally and times the cycle itself (p. 2). Clearing the gate after the last byte therefore does not cancel the load window or the internal program that follows, and reads (polling) are unaffected by the gate (inferred from the two sources; no document states it directly). A write made while the gate is clear never reaches the part, so it does not extend the 150 microsecond window either (established for the discard, MACE pp. 124 and 133).
- The shipped kernel's flash writer clears the gate immediately after the 256th byte and then waits, which is consistent with this (established; see the kernel section above).
- Unknown: the physical wiring of the gate to the part's write enable, and whether any O2 board revision resets the part with the machine; would be settled by a board schematic or continuity record.

## Completion time and part grades (established, pp. 2, 9, 13)

- The write cycle completes within 10 milliseconds of the final byte load (p. 9 waveform).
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
- Hardware mode (established, p. 5): with `A1` to `A18` low and 12.0 V (plus or minus 0.5 V) on `A9`, `A0` selects the manufacturer code (low) or the device code (high). An external programmer can use it (p. 3).
- Device code use (established, p. 3): system software can read the device code and pick the sector size for program operations, so one board can take 256 Kbit to 4 Mbit parts.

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

- Unknown: whether address bits A15 to A18 matter in a command cycle (the flow charts give A14 to A0 only, pp. 10 and 12); would be
  settled by a read of a physical part, or an Atmel statement not in revision 0333I.
- Unknown: what a read in identification mode returns when any of A1 to A18 is high, other than the two lockout locations
  (`0x00002` and `0x7fff2`). The datasheet fixes A1 to A18 low for the identity reads at `0x00000` and `0x00001` only (p. 12 note 2) and
  does not say whether the identity repeats at other addresses; would be settled by a read of a physical part.

## How the shipped IRIX O2 kernel programs it (established)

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
- The shipped IP32 flash header gives a 256-byte flash page, a 512 KiB flash and a 16 KiB protected segment at its start. In the
  6.5.7 source the protection is a software check in one writer only: the PROM first stage's serial recovery loader refuses any address
  below that size, and the programmable area, which holds the environment segment, starts after it (established, own words). The
  kernel's flash-write request behind `syssgi` accepts any 256-byte-aligned offset in the flash, offset 0 included, and applies no
  such check (6.5.7 kernel source; established).
- No O2 flash code read issues the boot block lockout sequence, and IRIX's installer rewrites the first 16 KiB: `flashinst` runs in
  whole-flash mode from offset 0 ([prom-software.md](../../software/firmware/ip32/prom-software.md#the-container-header-and-what-writes-it)).
  Between the PROM 4.8 and 4.18 images, 25 of the 64 sectors there differ, 19 of them in the last byte that the kernel compares
  (file offsets `0x100` to `0x40ff`; image hashes on that page), so an upgrade on a part with the lower lockout set would time out. SGI
  therefore expects the lower boot block of a fitted part to be unlocked (inferred, established).

The IRIX `flash` tool on the same media is the Everest and Origin PROM updater and was not read for the O2. `flashinst` is the O2's installer
command, read on [prom-software.md](../../software/firmware/ip32/prom-software.md#the-container-header-and-what-writes-it).

## How the O2 PROM and the stand-alone diagnostic program it (established)

Read from the public IRIX 6.5.7 source tree, own words, and then read again in the PROM 4.18 image (SHA-256 `11230c353cb14fcc50ede286df228e169e32fc9e5a2206276ae29c259fafb23c`, the build IRIX 6.5.30 ships with) at the addresses in [the pacing section](#how-the-o2-prom-paces-its-sector-loads). The same writer is the one behind the PROM's environment rewrite ([prom-environment.md](../../software/firmware/ip32/prom-environment.md)).

- **PROM writer.** It sets and clears the flash write enable (bit 0 of the same MACE ISA control word the kernel uses) around the whole segment rewrite. It stores each 32-bit word as four byte writes, most significant byte first, in ascending addresses, a whole 256-byte sector at a time except for a short last one. After the 256th byte it spins a fixed count of 2048 loop iterations (a software delay, not a calibrated time), re-reads the byte it just wrote and compares the whole byte. It repeats the wait and compare until they match, with no timeout, so a part that never completes hangs the PROM. It never writes the `0xaa`, `0x55`, `0xa0` prefix, which agrees with the kernel routine above.
- **Partial sectors.** The segment-rewrite routine copies the whole header out of the flash and writes it back; a comment in the source gives the reason as avoiding the problem of crossing a flash sector. That fits the part's rule that a sector is reprogrammed as a whole (p. 2).
- **Stand-alone diagnostic.** The IP32 `ide` MACE flash test has an `unlock_flash` routine. It saves the last 256-byte sector of the part, writes the six-cycle software data protection disable sequence (`0xaa`, `0x55`, `0x80`, `0xaa`, `0x55`, `0x20` to the two command addresses), writes the sector back, waits 7 ms and tests the result. Its test assigns instead of comparing, so it cannot report a failure. Its warning text says the part is destroyed if the routine is run more than 10,000 times, which is the part's typical endurance (p. 1). Its existence says that a diagnostic needed to turn protection off; it does not say any shipped part had it on.
- **Header constants.** The kernel header gives the flash base `0x1fc00000`, a 256-byte page, a 512 KiB size and a 16 KiB protected segment at the start, with the programmable area starting after it.
- **Poll test in the source.** The kernel source's default build tests only bit 7 of the last byte of the sector against bit 7 of the data. A build variant (`P0_WAR`, a workaround whose cause the source does not state) compares the whole byte. The shipped 6.5.30 object compares the whole byte (read above), so it matches the variant (inferred; the reason is unknown).

## How the O2 PROM paces its sector loads

PROM 4.18, `firmware` segment (loaded at `0x81000000`, cached KSEG0), disassembled in full for the routines below. Both writers of the `env` segment, the create routine `0x810394d0` and the rewrite routine `0x810396f0` (`rewriteFlashSegment`), call one word writer through the flash area descriptor at `0x81054f58`: word writer `0x81003450` at descriptor offset `+0x10`, write-enable switch `0x810034e8` at `+0x18`. The switch sets or clears bit 0 of the MACE ISA control word at `0xbf310008`. The caller counts bytes from 0 and the segment starts on a 256-byte boundary, so the count is the position in the sector. Stores go to the uncached `0xbfc04000` alias. (established)

**Per sector** (established):

1. Each 32-bit word is four `sb` stores, most significant byte first (`0x81003478`, in a branch delay slot). One byte costs 11 instructions and one uncached store.
2. The store that makes the count 256 is the last byte of a word. The `bne` at `0x81003474` is not taken, the byte is copied aside for the compare and the code falls into the spin.
3. **The spin** (`0x81003488` to `0x81003498`) loads 0x800 into a register and runs `addu v0,v0,t9` (t9 is -1), `bgtzl v0` back to the `addu` and a delay-slot `addiu t9,-1`: 2048 iterations of 3 instructions, 6144 instructions in all. It touches no memory and no MACE register: it is neither a flash read nor a Count-register wait. It is 12 bytes of cached code.
4. One `lbu` of the byte just stored (`0x8100349c`, uncached read through MACE) is compared with the stored value as a whole byte. Equal clears the count and returns. Unequal reloads 0x800 and spins again (`0x810034c0`), with no limit, so a part that never finishes hangs the PROM.
5. The caller then writes the next word, and the first store of the next sector follows after a few tens of instructions: the rest of the word writer's return path and the caller's loop.

The same five-instruction spin setup and loop is also in the 4.18 flash dump, the 6.5 base media PROM image and the held 2.3 PROM (found by searching for the instruction words; only 4.18 was read in full), so the pacing is not a late change (inferred for those three).

**Partial last sector** (established for the code, inferred for the case): the wait runs only when the count reaches exactly 256. The create routine writes a `0x3f0` segment (`0x3ac` body plus `0x44`), which is three full sectors and a last sector of `0xf0` bytes with no wait after it: the writer returns, clears the write enable and the PROM goes on. A rewrite keeps the segment's own length, so the factory `0x400` segment gets a wait after all four sectors.

**Time on a real O2** (inferred). The loop is 6144 instructions of register-only code from cached memory (the PROM forces K0 to 3 before the firmware runs, [prom-r5000.md](../../software/firmware/ip32/prom-r5000.md), established). Cycle counts follow the CPU manuals, not a measurement:

- R5000: integer code issues one instruction per cycle (the dual issue mechanism pairs only an FP ALU operation with another kind, NEC VR5000 user manual U11761EJ6V0UM ch. 5, p. 98) and a branch costs one delay-slot cycle (p. 90). Best case is 3 cycles per iteration, 6144 cycles: 34.1 microseconds at 180 MHz, 30.7 at 200 MHz. At twice that cost, 68 and 61 microseconds.
- R10000: four-way, out of order, with branch prediction. The decrement chain limits it to 1 cycle per iteration, so 2048 cycles is the floor: 11.7 microseconds at 175 MHz, 10.5 at 195 MHz. Taking the R5000's 3 cycles per iteration as a cautious ceiling, 35.1 and 31.5 microseconds.
- Clocks: the PROM's nominal Count table has 90 and 100 MHz entries (180 and 200 MHz R5000) and 87.37 and 97.5 MHz entries (R10000 at 175 and 195 MHz) in every version ([prom-r5000.md](../../software/firmware/ip32/prom-r5000.md), established); the CRIME specification's processor table lists 175 and 195 MHz (p. 5-13).
- The one uncached read and the stores around it: unknown. The MACE specification (pp. 121 and 133) and the CRIME specification (section 5.6, pp. 5-14 to 5-17) give the PIO handshake but no ISA cycle count, so the cost is not held. The part's own read access is 120 or 150 ns (p. 6), a floor. To reach 150 microseconds the gap would need the read, or the few tens of instructions, to cost about 116 microseconds on top of the 34 above. Nothing held suggests a PIO access is that slow, but that is not measured.

The loop therefore does not reach 150 microseconds: reaching it would take 13 to 15 cycles per iteration, 27 000 cycles at 180 MHz (150 microseconds times 180 MHz, over 2048). The first read-back therefore comes roughly 10 to 70 microseconds after the sector's last byte load, inside the 150 microsecond byte-load window. **Inferred** (code established; cycle counts from the manuals; the read cost unknown).

**A read inside the window is a poll** (inferred). The DATA polling and toggle bit waveforms let `OE` fall 10 ns (`tOEH`) after the last `WE` rise and show status on I/O7 and I/O6 from the first such read, with no 150 microsecond wait (p. 11). The text says a read is a poll "once a programming operation has been initiated" (p. 2) and does not say that initiation waits for the window to end. So the PROM's read-back gets I/O7 complemented even when the old and new last bytes are equal, and it spins and re-reads until the cycle ends, about 10 ms, before the next sector. Were it the old byte instead, an unchanged last byte would match at once and the next sector would be loaded into an open window, which the datasheet does not cover. Unknown: whether such a read also ends the load window early, so that a further byte within 150 microseconds is refused; no O2 writer loads a byte after reading. Would be settled by a read of a physical part. Nothing in the PROM waits for the 150 microsecond window to end.

**DATA polling and the toggle bit** (established for the code): the only poll is the whole-byte equality of the one read-back after a full sector, which acts as DATA polling on the last loaded byte once the cycle has started (inferred, as for the kernel above: the part returns I/O7 complemented until done). The code never reads twice at one address for the toggle bit I/O6, and it has no minimum wait other than the spin. A partial last sector gets no read-back at all.

## Chip erase (unknown)

- Atmel calls chip erase an optional six-byte command and refers its details to a separate application note
  (p. 3). This datasheet does not give the sequence, so none is recorded here. Atmel adds that a boot block lockout on
  either block disables chip erase (p. 4). None of the O2 flash-writing code read (kernel routine, PROM writer, diagnostic) issues it. Unknown: the six bytes; would be settled by
  the Atmel Software Chip Erase application note, which no Library search found.

## Reset and power-on state

- The pin list (p. 1) has no reset input: address, `CE`, `OE`, `WE`, eight data pins and no-connects. A machine reset
  therefore does not reach the part. On the O2 it only clears MACE's write enable, whose reset value is 0 (MACE specification
  Table 54, p. 124; established). An internally timed program cycle that is already running continues (p. 2: the address and
  data are latched internally).
- Array contents, the software data protection state and the boot block lockout state survive power loss. The part ships with
  software data protection off (p. 3, established). A lockout, once set, is described as final for that block and the datasheet documents no
  command that clears it (inferred from the absence of one).
- Product identification mode does not survive power-down (p. 12, note 3, established). Whether power-up always starts in array
  read mode is not stated.
- Hardware data protection at power-up: programming is inhibited below about 3.8 V on `VCC`, and the part waits a typical 5 ms after
  `VCC` reaches that level before it will program (p. 3, established). At any time, holding `OE` low, `CE` high or `WE` high inhibits program cycles, and a pulse under 15 ns (typical) on `WE` or `CE` does not start one (p. 3, established).
- Unknown: whether the array read mode is the state every power-up begins in; would be settled by a read of a physical part
  after power-up, or an Atmel statement not in revision 0333I.

## Bring-up sequence

- **Reading.** None needed. The part answers reads as an EPROM does (p. 2) once `CE` and `OE` are low, so the reset vector fetch
  works with no setup. The O2's ROM window decode is on [prom-rom.md](../../software/firmware/ip32/prom-rom.md).
- **Writing on the O2.** The order the kernel and PROM both use (established): raise the interrupt level (kernel only), set the MACE
  write enable, write the 256 bytes of one sector in ascending order with byte stores, clear the write enable, wait, and re-read the
  last byte until it equals what was written. See the two sections above for the waits.
- **A part with software data protection on.** Each sector program is preceded by the three-byte enable prefix (p. 10).
- **Identification.** Software identification entry and exit sequences are above; each is followed by a 10 ms wait (pp. 5 and 12).

## Error behaviour

- The part has no error flag and no status register. A failed or refused program shows only as the data not changing; software
  must read back. Both IRIX writers do: the kernel with a timeout of 1000 re-reads (established), the PROM
  with none.
- A write with software data protection on and no prefix starts the write timers, changes no byte and polls like a program
  cycle for the write cycle time (p. 3, established).
  Unknown: which data those polling reads return (the sheet does not say whether I/O7 is the complement of the written byte or of
  the stored one), and whether I/O7 of a read at an address other than the last loaded byte is true data or complemented during
  a cycle; would be settled by a read of a physical part, or an Atmel statement not in revision 0333I.
- A locked boot block cannot be erased or programmed (p. 4, established). Unknown: whether an attempted program of a locked block
  shows a polling cycle or returns at once; would be settled by a read of a physical part with a lockout set.
- A gap of more than 150 microseconds between byte loads ends the load and starts programming whatever has been loaded (p. 2,
  established). The result for unloaded bytes is the contradiction recorded above.
- A write while a program cycle is running is outside the datasheet's use of the part: a new read or program access can begin once the
  end of the cycle has been detected (p. 2, established), and until then a read is a poll. Unknown: whether such a write is ignored, corrupts the cycle or restarts the load; would be settled by a read of a physical part, or a later
  Atmel revision that says so.
- With the MACE write enable clear, byte writes never reach the part (MACE specification, Table 54, p. 124 and section 5.5,
  p. 133; established).

## Timing and ordering

- Byte loads: write pulse at least 90 ns, pulse high at least 100 ns, address setup 10 ns and hold 50 ns, data setup 50 ns and
  hold 10 ns (p. 8); each load must start within 150 microseconds (`tBLC`) of the previous one (pp. 2 and 9).
- The sector program takes at most 10 ms (`tWC`) from the last byte load ([p. 9 waveform](#partial-loads-repeated-bytes-and-the-10-ms-bound)). Both IRIX writers wait before they read
  back: the kernel 7 ms then 1 ms steps, the PROM a counted spin of 2048 iterations (established; [how it paces its sector loads](#how-the-o2-prom-paces-its-sector-loads)).
- Software data protection commands obey the same byte-load timing (p. 3). Enabling or disabling protection takes effect at the end of
  the sector program that follows the command (p. 10, notes 2 and 3), which is why the enable and disable sequences are followed by a
  sector load.
- Data polling and the toggle bit may start at any time during the cycle (p. 3).
- Read access time depends on the grade: 90, 120, 150 or 200 ns (p. 6).

## Revision differences

- The datasheet revision held, `0333I-FLASH-05/02`, is the only one. Four speed grades (90, 120, 150, 200 ns), commercial and
  industrial ranges and three packages (PLCC, PDIP, TSOP) differ in access time, standby current and package only (pp. 6 and 13).
  The photographed O2 parts are the 120 ns and 150 ns TSOP grades: the markings on two published board photographs read `12TC` and `15TC`, and the ordering table (p. 13) gives those suffixes as the 120 ns and 150 ns TSOP parts (inferred from the photograph readings, see [prom-rom.md](../../software/firmware/ip32/prom-rom.md)). The datasheet gives one identity pair for all grades (p. 5).
- The "not recommended for new designs" footnote on pp. 5, 6 and 13 marks the 200 ns grade only (`AT29C040A-20`, shaded in the
  operating-range table, the AC read table and the ordering table; read from the page images). The 90, 120 and 150 ns grades,
  including the photographed `-12TC` and `-15TC` parts, are not marked. (established)
- Unknown: differences between this revision and the earlier datasheets or an older die; would be settled by an earlier Atmel
  datasheet revision or a product change notice, none of which is held.

## Errata and driver workarounds

- No errata sheet is held and the datasheet lists none. Its own inconsistency about unloaded bytes is above.
- Driver-side workarounds are the ones in the software sections above: a whole-sector write for any change; the long wait before the
  first read-back; and a read-back that compares the whole byte in the shipped kernel, where the source's default tests only bit 7.
  The cause of the second build variant is not stated in the source.
- Unknown: any Atmel erratum for this part; would be settled by an Atmel product change notice or an errata sheet.

## Board wiring

- **Fitting.** Two published photographs show a socketed part at U203 (see [prom-rom.md](../../software/firmware/ip32/prom-rom.md)); the MACE specification's feature list names an Atmel 512K by 8
  flash on MACE's ISA side (inferred to be this part; it gives no part number).
- **Data and address path.** The CPU's 4 MB ROM window at physical `0x1fc00000` reaches the part through MACE's ISA interface. A
  512 KiB part is repeated eight times through the window (MACE section 5.5, p. 133, established; the count is arithmetic).
  The MACE specification's pin list (printed p. 185) has the ISA signals `SD[7:0]`, `SA[20:0]`, `ROMCS_N`, `IORD_N` and `IOWR_N`
  and no flash-specific read or write strobe. The part's eight data pins can only meet `SD[7:0]`, its 19 address pins fit within `SA[20:0]`,
  and `ROMCS_N`, `IORD_N` and `IOWR_N` are the only candidates for its `CE`, `OE` and `WE` (inferred; the manual does not say which
  pin goes where). The part is x8, so the byte lane is the single `SD[7:0]` lane; which `SA` lines reach `A15` to `A18` on a 512 KiB part,
  and any inversion or buffering, are not in any held source (unknown; settled by a board schematic or continuity record).
- **Write width.** MACE accepts only single-byte writes to the flash window (MACE p. 133, established), so the part only ever sees one-byte
  write cycles, and both IRIX writers store bytes (above). What MACE does with a wider CPU store to the window is not stated (unknown; a MACE
  engineering description would settle it, or a wide store on a real board with the write enable clear, where MACE discards writes, to see whether it also
  signals an error).
- **Write enable.** Bit 0 of the MACE miscellaneous control word at physical `0x1f310008` gates every byte write to the part; the other
  bits are NIC and password-clear bits (MACE Table 54, p. 124).
- **Boot block.** The kernel's 16 KiB protected segment has the position and size of the part's lower boot block (first 16 KiB, p. 4).
  That the two are the same thing is inferred from size and position; the software side of the protection is described under the kernel section.
- A fitted part is expected to have software data protection off (factory state, p. 3; no IRIX writer sends the prefix) and the lower
  boot block unlocked ([the installer rewrites it](#how-the-shipped-irix-o2-kernel-programs-it-established)); both inferred.
- Unknown: the upper boot block lockout of a fitted part. The PROM images end below it (4.18 at `0x69600`), and the only write found
  there is the diagnostic's last-sector rewrite, whose test cannot report failure. Would be settled by a read of location `0x7fff2` in
  identification mode on a real board.
- Unknown: the connection of `CE`, `OE`, `WE` and the upper address lines on any O2 board revision; would be settled by a schematic
  or a continuity record of a board.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | [Reset and power-on state](#reset-and-power-on-state) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | Not applicable: the part has no interrupt or ready pin (pin list, Atmel AT29C040A datasheet 0333I-FLASH-05/02, p. 1, Library `library/cache/asic/at29c040a-datasheet.pdf`: no ready or interrupt pin among the pins); the end of a program cycle is found by polling |
| DMA and descriptor formats | Not applicable: a byte-wide memory part with no bus master; any DMA to the ROM window is MACE's |
| byte order | Not applicable: the part is 512K by 8 and moves one byte per cycle (p. 1); MACE splits the CPU's wider reads into byte cycles and accepts only single-byte writes (MACE p. 133; [prom-rom.md](../../software/firmware/ip32/prom-rom.md#flash-access-established-mace-p-133)). What it does with a wider write is unknown ([Board wiring](#board-wiring)) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [How the shipped IRIX O2 kernel programs it](#how-the-shipped-irix-o2-kernel-programs-it-established) and [the PROM and diagnostic](#how-the-o2-prom-and-the-stand-alone-diagnostic-program-it-established) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Not applicable (algorithms, pixel formats and arithmetic): the part computes nothing; its command sequences are in the sections above.

Checklist: complete

## Cold read

Last read at 2968f71f4f19 on 2026-12-24: 7 gaps fixed, 15 hardware-only, 15 model approximations listed below. Partial: whether a read inside a byte-load window also ends the window; whether a write during a program cycle is ignored, corrupts it or restarts the load; what a load to another sector does to a partly loaded sector; whether a locked block's program attempt polls; whether I/O7 at other addresses is true data during a cycle; the wiring of CE, OE, WE and the upper address lines on any board; the upper boot block lockout state of a fitted part.

- Unloaded bytes of a partly loaded sector read `0xff`; the datasheet says `0xff` on p. 2 and indeterminate on p. 9.
- The 150 microsecond load gap is not timed; a load ends only on a guest read, a byte for another sector or an emulator exit with the write enable clear.
- A byte for another sector programs the staged sector at once, with no 10 ms cycle.
- A byte loaded twice replaces the staged value, and `0xff` counts as loaded.
- A read during a load ends the load, so a further byte is dropped until the cycle ends.
- A program cycle takes the full 10 ms unless a byte for another sector or an emulator exit completes it; the datasheet gives it as a maximum.
- A write during a busy cycle is dropped and logged as a guest error, with no bus error.
- A protected write without the prefix polls with I/O7 the complement of the written byte.
- During a cycle, reads at addresses other than the last loaded byte return the stored array bytes with I/O6 toggling.
- A locked boot block drops programs, logged as a guest error, and does not poll.
- Software identification, the disable sequence and the lockout sequence are refused at their third byte with a bus error, and the identity reads are not modelled.
- The 12 V hardware identification mode, the OE, CE and WE program inhibits and the 15 ns noise filter are not modelled.
- A partial load that follows the enable prefix turns protection on when it completes, and a prefix mismatch loses the prefix bytes already written.
- A multi-byte write to the flash window is refused with a bus error.
- A quit is treated as power-off: a running cycle and a load with the write enable clear are programmed, and a load with it set or a half-sent prefix is dropped. Power loss is not modelled; the datasheet does not say what a power cut leaves.
