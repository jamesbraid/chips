# O2 PROM `firmware` segment: the monitor and flat-panel i2c buses on GBE, and the A/V timing set-up on the MACE i2c controller

What the 4.18 `firmware` segment does on two separate i2c paths. Part 1 is the bit-banged monitor (DDC) and flat-panel buses driven through two GBE registers, which the display bring-up on
[prom-firmware-gbe.md](prom-firmware-gbe.md) uses to read the monitor's EDID and to identify and switch a flat panel. Part 2 is the video input and output timing set-up (`apply_av_timing`), which
drives the MACE i2c controller to configure two video chips and loads timing tables into the MACE video blocks. The segment layout and the start-up chain are in
[prom-software.md](prom-software.md) and [prom-firmware-start.md](prom-firmware-start.md). GBE registers are in [devices/gbe/README.md](../../devices/gbe/README.md); the MACE i2c controller and video blocks are in
[devices/mace/README.md](../../devices/mace/README.md).

Sources and grades: as on [prom-firmware-env.md](prom-firmware-env.md). **PROM 4.18** `firmware` segment (sha256 `11230c35...`), flat code at `0x81000000`, run-time addresses. 4.8 (sha256 `820585be...`)
was checked only for the presence of the same strings, and for the display and keyboard routines on their own pages. **Established** means read in the instructions and re-read in review. **Inferred** means
a reading of what a value means, or code read but not re-read in review. **Model behaviour** is what a run of the shipped code on a QEMU model showed; it is not hardware evidence.

The text came from a differential rebuild study and was independently reviewed (see Review below).

# Part 1: the monitor and flat-panel buses (`0x810101e0` to `0x81011898`)

## Bus and registers (established)

The routines take the GBE base (`0xb6000000`) and bit-bang two buses through two word registers: offset `0x8` for the monitor's DDC bus, offset `0x10` for the flat panel's bus. On the GBE page these are
I2C and I2CFP. As the PROM uses them, a write with bit 0 set pulls SDA low and a write with bit 1 set pulls SCL low; writing 0 releases both lines (open drain). A read returns the same two bits with 1 meaning
the line is low (bit 0 SDA, bit 1 SCL), so released lines read 0 (the routines test `~value & 3`). Every line change is followed by a 10 us delay. **The polarity of reads and writes is the PROM's; the GBE
page records the specification's reset state of 1 for both registers, which does not fit "write 1 pulls low" unless reset leaves the lines low. This is listed as a question, not resolved here.**

Sequences written, as the routines issue them: start condition `0`, `1`, `3` (both released, SDA low, then SCL low too); stop condition `3`, `1`, `0` (the DDC stop waits an extra 5 us after each of its first two writes,
the panel stop does not); a one bit `2`, `0`, then `2` again once SCL has been seen released; a zero bit `3`, `1`, then `3`.

## Common behaviour (established)

- **Waiting for SCL** (a slow device holds it low): read; if low, retry up to 60 more times with a 1 us delay, 61 reads in all, then give up. The DDC copy prints ` # ` at every failed read and `i2c_sync_clk: Slow dev.`
  on giving up; the panel copy prints only `i2cfp_sync_clk: Slow dev.`. Both print through the routine at `0x81045d80` at level 6, only when the word at `0x81055870` is non-zero. The only references to that word in the segment are
  loads, and the word is zero in the image, so nothing prints in a normal boot.
- **Waiting for the acknowledge**: after the eighth bit, SDA is released and SCL released; the byte is acknowledged when the SDA bit reads 1 (low). The routine reads up to 1001 times, 1 us apart.
- **Sending a byte** (DDC `0x810109cc`, panel `0x81010d18`): eight bits, most significant first, then the acknowledge wait. A failure at any step sends a stop, a start, and resends the byte from its first bit. The DDC copy
  gives up after the fourth failure (four attempts) and returns 1 (0 for success); the panel copy gives up after the fifth (five attempts) and returns 0 (1 for success). After the last failure both send a stop. The DDC copy waits 10 us
  between the SCL wait and the acknowledge reads; the panel copy does not.
- **Start and stop**: DDC start `0x81010694` (returns 0), DDC stop `0x8101079c` (returns 0), panel start `0x810106ec` (returns 1), panel stop `0x81010804`.
- **Reading a byte** (DDC `0x81010eb4`, panel `0x81010fb8`): SCL low with SDA released, then per bit release SCL, wait for it, sample, SCL low. The DDC copy then sends an acknowledge and returns 0; the panel copy sends a not-acknowledge
  and returns 1. **Inferred**: the byte routines were read but not re-read in review, and no model run reaches a byte read because no device answers.

## Monitor scan, `0x810101e0` (established)

Arguments: GBE base, a 128-byte buffer. Clears the buffer (`0x81040d28`), sends a DDC stop and repeats it until both lines read released, at most 26 times (returns 1 if never). After 100 us: start, send `0xa0`, send 0, start again, send `0xa1`,
then read 128 bytes, each acknowledged. Any failed step sends a stop and returns 1; a failed first start returns 1 without a stop. After the 128 bytes: stop, and the result is 0 when the first eight bytes are the EDID header
`00 ff ff ff ff ff ff 00` (checked by `0x81010348`, which compares against the 8 bytes at `0x81055878`, and returns 1 on a match), 1 otherwise. Model behaviour: the model's boot gets 1; the four attempts to send `0xa0` run out
after about 4000 register reads because no device acknowledges.

## Panel identification, `0x810103d4` (established)

Argument: GBE base. Prints `crime_i2cFpProbe: Entered.` when the word at `0x81055870` is non-zero, stops the panel bus up to 26 times until both lines read released (returns 0 if never), then reads one byte from the
port expander at address `0x70` (start, address byte `0x71`, one byte, stop; routine `0x81010648`). The panel id is the byte's top three bits: 2 or 3 is a Mitsubishi Corona (returns `0x82`), 4 the ichiban (`0x83`), 5 the 7of9 (`0x84`),
anything else prints `Unknown panel id %d` (only when the word at `0x81055870` is non-zero) and returns 0. Model behaviour: the model boot returns 0 because the address byte is never acknowledged. The panel names come from the
strings `Flat panel found: Mitsubishi ...`.

`0x81010564` does the same one-byte read with address byte `0x7f` (device `0x7e` with the read bit set) and returns 1 when it answers, 0 otherwise. The display bring-up stores the result at `0x810557c4`; model behaviour: 0.

## Panel control (`0x810110b8` to `0x81011898`; not run when no panel answers)

The routines keep eight words of state at `0x81060c20` (**inferred** meaning, from the stores): a pointer to `0x8101120c`; the brightness step (0 to 100, `0x81060c24`); four register values (`0x81060c28` to `0x81060c34`);
a flag from bit 5 of the last control value (`0x81060c38`, set to 1 at start-up); the mode line, 0 or 1 (`0x81060c3c`).

- `0x810110b8` (panel on, start-up): resets that state, writes `0xe7` to the expander at `0x70`, `0xf6` to registers 0 to 3 of the register chip at address `0x82`, `0xce` to its register 8, steps the brightness up 100 times
  and clears the mode line. Returns 1 only if every write was acknowledged. Established.
- `0x8101120c` writes `0xff` to the expander (panel off for panel codes `0x82` and `0x83`); `0x810111c4` reads the expander and writes it back with bit 2 set (panel on for `0x84`); `0x81011230` with bit 2 cleared (panel off for `0x84`).
  Established. The names of the panels' roles for these bits are **inferred**.
- Brightness up (`0x81011274`): each step is a four-write pulse on the expander, `0xe6 0xe4 0xe6 0xe7`, with bit 3 added when the mode line is on, and the counter does not pass 100. Brightness down (`0x81011370`) is the mirror
  (`0xe2 0xe0 0xe2 0xe7`; **inferred**, not re-read). `0x81011468`, `0x810114d8`, `0x81011548`, `0x810115b8` and `0x81011628` remember a value and write it to register 0, 1, 2, 3 or 8 of the chip at `0x82`; `0x810116b4` sets the mode line and
  writes the expander (**inferred**, not re-read).
- `0x81011704` (`crime_i2c`): a command interface over a three-word request (command, pointer to an argument word, result). Commands 0 to 16: 0 start-up, 1 all-high, 2 and 3 brightness up and down by the argument, 4 to 7 set register 0 to 3, 8 set
  register 8, 9 to 14 read back the counter, registers and flag, 15 set the mode line, 16 read it back; the result goes in the third word and the routine returns 0. Any other command prints `crime_i2c: Unknown command %d`
  (not gated on the verbose word) and returns 7. Established for the dispatch bound and the first nine commands; the read-back commands are inferred. **Nothing in the segment calls it**: no call, no constant and no data word holds `0x81011704`.

What the devices at `0x70` and `0x82` are, and what each bit of the expander does, is **unknown**.

# Part 2: A/V timing and the video chips (`0x810018f0` to `0x81002a48`)

## What the boot does (established)

The init chain calls `apply_av_timing` (`0x81002708`, no arguments) once, after the services and before memory sizing. It reads `videostatus`, then looks up `videotiming`, `videoinput`, `videooutput` and `videogenlock` in that order, stopping at the first -1.
On the factory environment `getenv("videotiming")` returns nothing, so the timing lookup (`0x810018f0`) answers -1 and the routine takes its first error exit: it sets `videostatus` to `illegal_env_var` (name, value, mode 0) unless it already holds
that text. No device is touched. Model behaviour: the model boot's trace has no request from this range. Everything below this point is read in the instructions only.

## Variables (`0x810018f0` to `0x81001b44`; established)

Each routine reads one variable and returns a code, or -1 for an unset variable or an unknown value. Comparison is case-insensitive.

| Variable | Values | Code |
|---|---|---|
| `videotiming` | `ntsc` (first four letters compared), `pal` (first three) | 0, 1 |
| `videoinput` | `composite`, `svideo`, `digital`, `loopback` | 0, 1, 4, 8 |
| `videooutput` | `image`, `black`, `colorbars` | `0x0a`, `0x14`, `0x814` |
| `videogenlock` | `internal`, `external`, `analog`, `digital` | 0, `0x40`, `0x80`, `0xc0` |

Three one-instruction return stubs follow (`0x81001b44`, `0x81001b4c`, `0x81001b54`); nothing calls them.

## The MACE i2c controller as the code drives it (established for the bits tested)

Two 64-bit registers at `0xbf330010` (control when written, status when read) and `0xbf330018` (data), matching the MACE page's `0x330010` and `0x330018`. Status bits the code tests: bit 0 the bus is owned, bit 4 a byte is in progress, bit 5 the last
byte was not acknowledged, bit 7 error. Control bits as the routines write them: bit 0 keeps the bus (writing it clear forces the bus idle), bit 1 receives, bit 2 holds the bus after a byte (**inferred** from the values written). The routines:

- wait for a byte (`0x81001b5c`): up to 200 status reads, with a counted spin of about 20 between them, until bit 4 clears; returns 8 on timeout.
- after a byte (`0x81001be0`, optionally waits for bit 4 first and returns -1 if that times out): status bit 5 clear means done; otherwise 200 spin-and-read rounds, 8 on timeout.
- take the bus (`0x81001ce0`): when idle, write the command; when owned, write it with bit 0 clear, spin about 50, read status until bit 0 clears (200 rounds, 8 on timeout) and test bit 7 (8 if set).
- read a register (`0x81001df4`), send address and register (`0x81001fd0`), write a register (`0x810020cc`) and write all registers (`0x810021c8`): **inferred**, read once. The first two sequences are: take the bus; send the chip's address; for a chip that reads by register
  number, send the register with the hold dropped, take the bus again; send the address with the read bit; read data. Write all registers skips entries whose flag byte has bit 0, 2 or 3 set; chips with flag bit 0 get their values in one held transfer.

## The chips and tables (inferred meaning; established layout)

Two chips: address `0x48` with registers `0` to `0x1f` (descriptor `0x81054c48`, probed through register `0x1f`, reads by register number) and address `0x88` with registers `0x3a` to `0x7d` (descriptor `0x81054d68`, probe register -2, meaning a read
of the chip's current register). A descriptor holds the address at `+2`, first register at `+3`, last at `+4`, probe register at `+6` and the table pointer at `+0xc`; each register entry is four bytes: number, value for NTSC, value for PAL, flags. What the chips
are is **unknown**.

Four tables of doublewords go to the MACE video blocks: seven per input (NTSC at `0x81054d80`, PAL at `0x81054db8`) and eight for the output (NTSC at `0x81054df0`, PAL at `0x81054e30`). The input blocks are at `0xbf100000` and `0xbf180000`, the output block at `0xbf200000`
(through the routine at `0x81002534`). The block loader's offsets were read but not re-read; the meaning of every block register is **unknown**.

## `apply_av_timing` (`0x81002708`; established up to the first error exit, steps 3 to 7 read once)

1. Read `videostatus`; look up timing, input, output and genlock in that order, stopping at the first -1.
2. If any is -1: set `videostatus` to `illegal_env_var` (unless it already holds that) and return.
3. Probe the chip at `0x88`, then the chip at `0x48`; if either is absent set `videostatus` to the text `av_error` (the routine at `0x81002404` returns whether a chip answered) and return. The chip probe is a register read: -1 means absent.
4. Take the NTSC or PAL tables. Input bit 0 set (svideo): or 7 into register 2 and `0x80` into register 9 of the `0x48` chip's table entries for this timing, and count the input down by one. Output bit `0x800` set (colorbars): set the `0x88` chip's register `0x3a` entry to `0x80` and drop the bit.
5. Or the input into the seventh input doubleword (`+0x30`), and output or genlock into the sixth output doubleword (`+0x28`). If `videovhw_cfg` is set, convert it with the 64-bit string conversion at `0x8103e968` into the eighth output doubleword (`+0x38`).
6. Load the two input blocks and the output block; write all registers of the `0x88` chip, then the `0x48` chip; route the genlock (`0x8100245c`): for genlock `0x80`, set bit 3 of the `0x88` chip's register `0x61` entry, write it, then pulse bit 7 of the `0x48` chip's register `0x0e` (write with it set, then with it cleared);
   otherwise clear bit 3 of register `0x61`.
7. Set `videostatus` to `inited`.

The tables are changed in place and the changes stay; a second call ORs again.

## Known defects in the shipped PROM

- **The final step tests the wrong stack word.** Before setting `videostatus` to `inited` the routine compares a stack slot with `inited`. The slot holds the `videovhw_cfg` value (it is the slot that `getenv("videovhw_cfg")` fills, `0x4c($sp)`), not the status. With `videostatus` set the status is left alone only
  when `videovhw_cfg` itself reads `inited`. On the two error exits the same slot has not been written yet and holds whatever an earlier call left on the stack. Both differ from a plain "leave it if already set" only for a `videostatus` that is already set, which the factory environment does not have. Established.
- **The register-table search tries a stack byte first.** The search routine (`0x8100237c`) first looks at the entry whose index is an uninitialised stack byte and falls back to a walk from the first entry. The result is the same unless the byte happens to name a matching entry. Established.
- **A chip whose probe register is not in its table makes the routine read through a null entry pointer.** Both tables hold their probe registers, so this does not happen with the shipped tables. Established.
- **Reading a PROM string past a null.** The routine at `0x81002708` calls the equal-text routine on a string pointer that is null when `videostatus` is unset; the guard is the test on the stored word, so no read happens. Not a defect; recorded because the guard looks absent in a quick read.

## Not re-read in review

The byte-read routines of both buses, the brightness-down, register-write and mode-line routines, the read-back commands, the MACE video block loader and the register read, send and write routines of Part 2 (they were read once).

## Review (2026-11-23)

The text came from a differential rebuild study of the 4.18 `firmware` segment (a QEMU model trace, a replay of the recorded register accesses, and instruction-level emulator runs of stock routines) and was reviewed independently of its author. The reviewer extracted the `firmware` segments of the held 4.18 and 4.8 images
(sha256 `11230c35...` and `820585be...`), rebuilt the run-time map from the load records, and disassembled the code. Re-read from the instructions: the monitor scan and EDID header check, the panel probe and its id mapping and strings, the `0x7f` probe, the DDC and panel send-byte routines (retry counts, delays, acknowledge polls), the SCL waits and their
messages and gating word, the DDC start and stop (including the extra 5 us), the panel-on routine and its sequence, the expander read-modify-write routines, the command interface dispatch and its bound, the four variable lookups and their codes, `apply_av_timing` from entry to exit (all seven steps), the genlock routing, the register-table search,
the chip descriptors, and the MACE controller's wait, after-byte and take-the-bus routines. About thirty claims were checked.

Corrections and regrades to the proposed text: the brightness and register-writing routines are graded inferred (read once), not established; the stored word at `0x810557c4` and the panel "wait" are described by what they are, the result of the `0x7f` probe; the chip at `0x88` is probed by a read of its current register (probe register -2), where the proposal said so but did not
give the descriptor layout, now added; the replay test and its access counts were dropped (they are a property of the rebuild, not of the shipped code); the observation that nothing calls the command interface was confirmed by searching the whole segment for the address as a call, an immediate and a data word. The polarity of the GBE i2c registers, and the byte-read routines, are open.
Open items are in [questions/ip32-prom-firmware.md](../../questions/ip32-prom-firmware.md).
