# Indy and Indigo2: what sets the CPU's byte order at reset, and whether firmware can change it

Question answered: where the R4000, R4400 and R4600 in the Indy (IP24) and Indigo2 (IP22) get their byte order and other boot-mode bits at reset, whether running firmware can choose little-endian for the next reset without changing hardware, what the stock PROM does when it comes up in the opposite byte order from the one it was built for, and whether SGI itself ran these boards little-endian.

Sources, in the repository's evidence order. (1) The public IRIX source tree (`irix-657m-src`): `stand/arcs/IP22prom/r4k_eerom.s`, `stand/arcs/IP22prom/csu.s`, `stand/arcs/IP22prom/main.c`, `stand/arcs/lib/libsk/cmd/endian_cmd.c`, `stand/arcs/lib/libsk/lib/loader.c`, `irix/kern/sys/mc.h`, `irix/kern/ml/IP22.c`. (2) The shipped PROM images `SGI Version 5.3 Rev E IP22 Jan 29, 1996 (BE)` (sha256 `7b3eb338…`) and `SGI Version 5.3 Rev B10 R4X00/R5000 IP24 Feb 12, 1996` (sha256 `333a0b2e…`), both listed in [prom-images.md](../../references/prom-images.md); addresses are PROM addresses. The other IP22 and IP24 images were not re-read here. (3) *MC Chip Specification*, revision 1.15 (SGI, MC revisions A and B; the specification behind [devices/mc](../../devices/mc/README.md)), sections 1.3, 2.9, 3.2, 5 (the note under the register list), 5.1, 5.6 and 5.15. (4) *MIPS R4000 Microprocessor User's Manual* (second edition, also covers the R4400), chapter 9 table 9-1, chapter 4 Config register. Nothing was read from a physical machine.

Grades: **established**, **inferred**, **unknown**, as in [AGENTS.md](../../AGENTS.md). No hardware capture of a little-endian Indy or Indigo2 is held, so nothing here is observed.

## Short answers

| Question | Answer | Grade |
|---|---|---|
| Who supplies the mode bits at reset? | The MC. It clocks a serial EEROM (the "R4000 configuration EEROM") and the R4000 reads 256 bits from it on the boot-mode pins. The MC keeps the first three bits for itself. | established |
| Can software write them? | Yes. The MC's EEROM register lets the CPU bit-bang the EEROM; the spec says this exists so the endian mode can be changed. | established |
| Do they persist? | Yes. It is a non-volatile serial EEROM read at every power-on and every R4000 reset sequence, so a written value survives power cycles. | established that it is the boot-time source; persistence is inferred from it being an EEROM |
| Can firmware pick little-endian for the next reset with no hardware change? | Yes: write the two endian bits of EEROM word 0, then start an R4000 reset sequence through the MC. SGI's own PROM code does exactly this in the other direction. | established that the EEROM is writable and that a reset sequence reloads it (spec 2.9, 5.6); that the `WR_ST` restart is the one that reloads it rests on the PROM source's stated purpose, the spec being silent (section 3) |
| Does the stock PROM let a loaded program hand off little-endian? | No. After every reset it tests the byte order the CPU came up with and, if that is little-endian, tries to rewrite the EEROM back to big-endian and resets. It checks nothing else first. Whether the rewrite works from a little-endian CPU is unknown (section 3); if it does not, the PROM stalls in the EEROM write wait, which has no timeout. | established for the test, the absence of other checks and the attempt; unknown for the outcome |

## 1. What the MC does at reset

- The reset sequence the MC runs (spec section 2.9): reset to the MC is released with all MC reset outputs asserted; the MC reads three bits from the EEROM; it asserts the R4000's power-OK input and the R4000 clocks in 256 bits; it waits for the R4000's PLL; it releases the R4000 cold reset, then the MC's own PLL and reset, then the R4000 reset. Established.
- The EEROM stream is therefore 259 bits: three for the MC, then the R4000's 256-bit boot-mode word. Spec 2.9: the first bit is the endian mode the MC drives to the rest of the machine, the second is the width of the first HPC's GIO64 interface, the third is reserved. The endian bit is **duplicated later in the stream for the processor**, and "the software will have to update both bits to change the endian mode". Established.
- The R4000 side: mode bit 2 (`EndBit`) is the byte order, 1 = big-endian, 0 = little-endian (R4000 manual, table 9-1), and it reaches Config bit 15 (`BE`). Config bits 31:6 are set by hardware at reset and are read-only to software (R4000 manual, Config register). A warm reset does not re-read the stream (R4000 manual, chapter 9, "Warm Reset"). Established.
- The same sequence applies after the MC is told to restart the CPU (below). Established for the PROM's reliance on it; see section 3.

### EEROM word 0, the two endian bits

Word 0 is the first 16 bits clocked out, most significant first. The MC takes the first three, so R4000 mode bit *n* is stream bit *n* + 3, which is word-0 bit 15 − (*n* + 3). Mode bit 2 is therefore word-0 bit 10.

| Word 0 bit | Mask | Meaning | Grade |
|---|---|---|---|
| 15 | `0x8000` | MC endian bit; 1 = little-endian | established (source constant for "little"; spec says only "the first bit") |
| 14 | `0x4000` | HPC GIO64 width; left alone by the endian code | established (spec 2.9, 5.9) |
| 10 | `0x0400` | R4000 `EndBit`; 1 = big-endian | established (position derived from spec 2.9 and R4000 table 9-1; matches the source constant for "big") |

The source defines little-endian as `0x8000` set with `0x0400` clear, and big-endian as the reverse, with a mask of `0x8400` over both (`endian_cmd.c`, `r4k_eerom.s`). The PROM's flip XORs the mask, so it toggles both bits without checking which state they were in. This also settles the open item in [prom-software.md](prom-software.md): the "bit 10 of the `0x8400` mask" is the R4000's own endian bit. If the two bits disagree the spec says (CPUCTRL0 `LITTLE` description) "the machine will not work". Word 0x11, which the PROM reads for the R4600 secondary-cache size, lies beyond the 259-bit stream (word 16 is the last word the stream touches); inferred from the arithmetic.

## 2. How software writes the EEROM

- Register: the MC's `EEROM`, at `0x1fa00034` for a big-endian CPU and `0x1fa00030` for a little-endian one (every MC register answers at two addresses four bytes apart, and the programmer must use the one that matches the CPU's byte order; spec section 5 note under the register list, 3.2, and [devices/mc](../../devices/mc/README.md)). Bits: `CS` 2, `SCK` 4, `SO` (data to the EEROM) 8, `SI` (data from it) `0x10`; bit 0 unused. The CPU does all the clocking itself. Established (spec 5.6; `mc.h`).
- Protocol: an 11-bit command plus register number, then 16 data bits, most significant first; write enable before and write disable after; after a write, wait for `SI` to go high (about 10 ms worst case). The source uses the standard serial-EEROM read, write-enable, write and write-disable commands (`0xc000`, `0x9800`, `0xa000`, `0x8000`). Established (source; same sequence in both PROM images).
- Kernel and PROM accesses to this register are word accesses; a kernel comment says the MC appeared to answer only word writes to it (`irix/kern/ml/IP22.c`, next to the NVRAM accessors). Established.

## 3. What the stock PROM does at reset

The R4000 takes reset, soft reset and NMI at `0xbfc00000` (R4000 manual, chapter 5), and the first instruction is `j 0xbfc003c0` in both images. From there (IP22 5.3 Rev E; the IP24 image has the same instructions at the same addresses up to the call):

1. `0xbfc003c0` to `0xbfc003d4`: set Status, clear Cause, PageMask, WatchLo, WatchHi.
2. `0xbfc003d8` to `0xbfc003dc`: write Config with `2`.
3. `0xbfc003e0` to `0xbfc003ec`: read Config back, mask bit 15, branch over the next step if it is set. The read-back works because `BE` is read-only (section 1).
4. `0xbfc003f4`: `jal` to the byte-order flip, **only when `BE` is clear**. IP22 5.3 Rev E: routine at `0xbfc01f00`. IP24 5.3 Rev B10: routine at `0xbfc0a810`.

The flip routine, read in full in both images (IP22 `0xbfc01f00` to `0xbfc01f28`; IP24 `0xbfc0a810` to `0xbfc0a838`):

- read EEROM word 0, XOR `0x8400`, write it back (IP22 `xori` at `0xbfc01f0c`; IP24 `0xbfc0a81c`);
- store `0x00010000` to `0xbfa00000` (IP22 `0xbfc01f18` to `0xbfc01f20`; IP24 `0xbfc0a828` to `0xbfc0a830`) and return, which does not happen because the reset takes effect.

The source describes this routine as the switch between the two byte orders and the final store as the reset that makes the rewritten EEROM take effect (`stand/arcs/IP22prom/r4k_eerom.s`). The store is the MC's `WR_ST` bit (CPUCTRL0 bit 16, "warm restart"): "starts a R4000 reset sequence without resetting any of the other chips and most of MC. Refresh continues" (spec 5.1). The other reset bit, `WRST` (bit 19), "does a warm reset to R4000 … which does not reread the EEROM" (spec 5.1; established that it does not re-read). The address `0xbfa00000` is the little-endian view of CPUCTRL0; the source writes it as the register's big-endian address with the low word-select bit flipped, because this code runs when the CPU is in the opposite byte order from the one the PROM was built for. Established: the code, the constants and the spec text. That `WR_ST` re-reads the EEROM is not stated by the spec, which says only "R4000 reset sequence" (the sequence in 2.9 reads the EEROM, so this is consistent but not explicit). What states it is the source's purpose for the store, which is first-rank evidence for what firmware relies on; no hardware has shown it. Grade: established as the intended and relied-on behaviour, not independently confirmed by the spec or by hardware. Separately unknown: whether `WR_ST` makes the MC re-read its own three bits (the spec says it leaves "most of MC" alone). The PROM does not depend on it: after the flip, `csu.s` writes CPUCTRL0 itself, including the `LITTLE` bit that matches the build.

### What the PROM checks first

Nothing but `Config.BE`. There is no test of a restart block, a RAM magic, NVRAM, the soft-reset or NMI cause in front of the flip: the code from `0xbfc00000` to the `jal` is the list above (read in both images). So a loaded program that sets the EEROM little-endian and resets the CPU cannot get a stock IP22 or IP24 PROM to run little-endian: the PROM tries to put it back (or stalls trying, see the next section). Established for the two images read. Not read: IP22 5.1 Rev B, IP24 5.0 Rev B6, which are still unread for this routine.

The routine that does this by command, `endian -(b|l)` in the PROM monitor, exists in source but is built only into debug builds (`stand/arcs/IP22prom/main.c`, the command table entry is under the debug conditional). Neither shipped image carries that usage string (string search of both). Established.

### An address-view wrinkle in the shipped flip

The flip routine in the **IP20** PROM source derives its EEROM address by flipping the word-select bit, as it does for CPUCTRL0. The **IP22** source does the CPUCTRL0 flip but hard-codes the EEROM at `0x1fa00034`, the big-endian view; both shipped images use `0xbfa00034` for every EEROM access (IP22 `0xbfc01f2c` onward; IP24 `0xbfc0a83c` onward). Run on a little-endian CPU in a big-endian build, that is the wrong view for the MC. The MC is wired to the low 32 bits of the system bus only, so each register has one address per byte order (the one whose word lands on those lines), and the spec says the programmer must pick the right one (spec section 5 note under the register list). A register access at the wrong address for the MC's endian mode sets the `ADDR` bit of `CPU_ERROR_STAT`, which the spec describes as a memory bus error (spec 5.15). So on a CPU that came up little-endian, the shipped PROM's own repair path probably reads and writes the EEROM through the wrong address, and its write-wait loop (`eerom_hold`, which polls `SI` and has no timeout) would then never finish. Inferred, from the spec's address rule and the disassembly. Whether the access faults, is ignored, or works anyway on the Indy and Indigo2 MC is **unknown**; the routine was never seen run on a little-endian CPU. The same hard-coded address is the right one for the opposite case, a little-endian build that finds a big-endian CPU.

## 4. Evidence that SGI ran these boards little-endian

- The PROM source builds either way. `csu.s` takes the flip when `BE` is set in a little-endian build and clear in a big-endian one, writes a different initial CPUCTRL0 for each (`0x3c042010` against `0x3c002010`, which differ by the MC `LITTLE` bit, `0x40000`), and the monitor prints `(LE)` or `(BE)` in its banner. The shipped IP22 banner ends `(BE)`. The build rules list `LE` among the endian builds (`stand/arcs/commondefs`, `stand/arcs/ENDIANdefs`). Established that the capability was built and maintained; no little-endian PROM image is held, so no shipped little-endian image is known.
- The kernel header `irix/kern/sys/mc.h` carries a complete second register map for a little-endian CPU, and the IP22 kernel start-up code sets the HPC3 descriptor-endian flag from a run-time byte-order test (`irix/kern/ml/IP22.c`; the shipped IP22 kernel object carries the same symbol). The PROM, by contrast, always clears that flag (`csu.s`, HPC3 set-up). Established.
- The PROM's program loader reads little-endian ECOFF files, swaps their headers, then prints "file loaded but not executed: opposite endian" and returns success without running them; the source marks that check as temporary (`stand/arcs/lib/libsk/lib/loader.c`). The message is in both images. Established. Together with the line above, this is the picture of a boot path that was started and not finished.
- The MC specification describes switching the machine between big and little endian as a design goal (sections 1.1, 1.3, 2.9 and 5.6).
- John R. Mashey, SGI, wrote in 1995 that most SGI machines have the machinery for the little-endian byte order Windows NT needs, that Indigo2, Indy and Indigo "might be doable", and that he had "played with an SGI Indigo running NT" (Usenet, misc.invest.stocks and comp.graphics, 17 November 1995; read in a public archive copy, message-id not shown there; a search of the project's mail archive did not find it again). Inferred only: an engineer's statement, no artefact. The Indigo is IP20, not IP22 or IP24.

No NT-era PROM, ARCS extension or kernel for IP22 or IP24 is in the held sources. Searches of the document library for NT on the Indy and Indigo2 found nothing.

## 5. The EEROM word map, the other processors and what each MC reset bit restarts

Added to answer which MC reset bits reach what, what the EEROM words hold, how R4600 and R5000 modules differ, and whether the EEROM is
a real EEPROM. Ratings: the grades above, and the QEMU manual-page rating (*established* for a published specification, *software
expectation* for what the stock PROM or IRIX reads or relies on, *inferred*, *unknown*). The MC specification is the one cited at the top.
Nothing was run and no hardware was read.

### EEROM words

The stream is clocked out most significant bit first, so stream bit *s* is word *s* div 16, bit 15 minus (*s* mod 16). The MC takes
stream bits 0 to 2; the R4000 mode bit *n* is stream bit *n* + 3. *Established* (MC specification 2.9; the PROM's read routine, section 3).

| Word and bits | Content | Grade | QEMU rating |
|---|---|---|---|
| word 0 bit 15 | first MC bit: the machine's endian mode, 1 = little (the source's constant) | established | *established* for the role, *software expectation* for the sense |
| word 0 bit 14 | second MC bit: HPC GIO64 width, 0 = 32-bit, 1 = 64-bit; the MC uses it for boot ROM fetches before software runs (MC specification 2.9 and the GIO64 arbitration register text) | established | *established* |
| word 0 bit 13 | third MC bit: reserved, nothing held uses it | established as reserved | *established* |
| word 0 bit 10 | the R4000's own `EndBit`, 1 = big-endian (R4000 mode bit 2) | established | *established* |
| word 0, other bits, and words 1 to 15 and the first three bits of word 16 | the rest of the R4000 mode stream, as the R4000 manual's boot-mode table defines it | established for the layout rule; the shipped values were never read | *established* |
| word `0x11` (17) | for an R4600 or R4700 with a secondary cache: the cache size in 4 KiB pages; zero for the primary-cache-only part. Read by the PROM's secondary-cache sizing routine for those parts and by the kernel's cache set-up; the PROM image reads it at `0xbfc0ea14` (IP22 5.3 Rev E, already above) | established | *software expectation* |
| word `0x11` position | beyond the 259-bit stream, so the processor never clocks it; it is a software-only field in the same part | inferred from the arithmetic | *inferred* |

The same serial interface and part also hold the system-identification data (MC specification 5.6: "the interface is the same as the
interface to the system identification EEROM"). Which words those occupy is **unknown**.

### What kind of part it is

- **It keeps its writes.** The MC specification's design depends on it: the processor writes the EEROM, forces a cold reset, "when the
  processor comes back up it will be using the new values", and the EEROM is the only source of the mode bits at power-on
  (specification 2.9, 5.6). The write sequence is the standard serial-EEPROM one (write enable, write with a ready poll, write disable) and the
  ready wait is the self-timed write of a non-volatile part (specification 5.6: SI reads high when done). Established for the design and the
  protocol, *established*; that a value survives a power cycle is inferred from it being the power-on source, *inferred*.
- **Part number and endurance:** the protocol is the 93C56-family microwire sequence (inferred); no part number, capacity or write
  endurance is stated. **Unknown**, *unknown*.
- **The boot PROM is a separate part and its type is not settled.** HPC3 provides a write-enable register for the boot PROM, resetting to
  writes disabled, and says it exists "to provide support for future use of a FLASH PROM"; the MC's `PROM_WR_EN` bit only chooses whether a
  PROM write raises a bus-error interrupt (HPC3 specification, PBUS section; MC specification 5.1). Established for the registers,
  *established*. The kernel header names the write-enable address and no use was found in the PROM, IP22 kernel and header sources, and the shipped `flash` tool
  knows only the Everest, Racer and SN boards; so no shipped software reprograms an IP22 or IP24 PROM in place (the tool strings are
  established, the absence in other code is inferred). A PROM swap is therefore the way to change the PROM, *inferred*; the part type
  (mask ROM, EPROM or flash) is **unknown**.

### The other processors

- **R4000 and R4400.** The layout above is the R4000's. Established, *established* (R4000 manual, boot-mode table).
- **R5000 and the QED RM52xx family.** The boot-mode stream has a different layout: stream bit 0 is reserved zero, bits 1 to 4 the block
  write data pattern, bits 5 to 7 the clock multiplier, **bit 8 `EndBit`** (byte order, ORed with the `BigEndian` pin), bits 9 and 10 the
  non-block-write mode, and so on to bit 38, with bits 39 to 255 reserved and required to be zero (VR5000 User's Manual, Table 10-1; the
  RM5271 data sheet's Table 4 has the same byte-order bit and a different multiplier encoding). Established, *established*.
- **If an R5000 module clocks the same EEROM** from stream bit 3 as the MC does, its `EndBit` would be EEROM stream bit 11, word 0 bit 4
  (`0x0010`), not word 0 bit 10. The stock flip toggles word 0 bit 10, which for an R5000 would be stream bit 5, inside the block-write
  data-pattern field, and never touches bit 4. **Inferred**, conditional on the shared EEROM. The 5.3 Rev B10 image
  that ships for R4x00 and R5000 modules flips the same two bits for every processor and tests no PRId before it (IP24 `0xbfc003c0` to
  `0xbfc003f4`, flip routine `0xbfc0a810`; read for this page, the same instructions as IP22's at the same addresses up to the call).
  Established for the image. So SGI's own repair path is only known to be right for the R4000 layout.
- **How an R5000 module takes its byte order is unknown.** Three readings fit: its own mode ROM on the module with the MC's EEROM
  unused by it, the shared EEROM with a different bit position, or the `BigEndian` pin tied to the MC's endian signal. The PROM's R5000 cache
  code reads the secondary-cache configuration from Config, not from EEROM word `0x11` (the sizing routine's R4600 and R4700 branch is the
  only one that reads it; shared PROM library source, not checked in the IP24 image), *software expectation*. Route: a CPU-module schematic or a
  continuity record of the R5000 module, or the R5000 daughter-card EEROM contents. **Unknown**, *unknown*.
- **R4600 and R4700.** No manual is held. The EEROM word `0x11` shows the module EEROM carries processor-specific data for them. Whether their
  mode stream has the R4000's layout is **unknown**.

### The MC reset bits

| Bit | Specification text | What it restarts | Rereads the EEROM | Grade | QEMU rating |
|---|---|---|---|---|---|
| `SIN` (CPUCTRL0 bit 9) | resets the entire system, "the same effect as cycling power" | the whole machine, the MC included | yes, as at power-on | established | *established* |
| `WR_ST` (bit 16) | "warm restart": starts an R4000 reset sequence without resetting any other chip and most of the MC; refresh continues | the R4000, by what is **inferred** to be the sequence of 2.9 steps 3 to 10 (power-OK, 256-bit read, cold reset, reset) | yes, **inferred**: the specification calls the sequence a restart of the R4000's initialisation, the adjacent bit says "does not reread", 2.9 and 5.6 say a forced cold reset reloads the EEROM, and the PROM source's stated purpose is to reload it | the text established; the reread inferred | *established*, *inferred* |
| `WRST` (bit 19) | warm reset to the R4000 | the R4000's reset pin only | no (stated) | established | *established* |
| `DOG` watchdog (bit 8 enable) | on expiry resets the machine "as if power was cycled" | the whole machine | yes, as `SIN` | established | *established* |

Which MC registers `WR_ST` leaves alone is **unknown**: the specification says "most of" the MC and lists none. DRAM refresh keeps
running (established). **MEMCFG** is not stated either way; the stock PROM does not depend on it, because its reset path stores zero to
both bank registers and re-probes every bank before any use (IP22 `0xbfc00f70` to `0xbfc00f80`, read for this page).
That makes the choice invisible to the stock PROM: established for the PROM, *software expectation*.

**CPUCTRL0 bit 18 (`LITTLE`) on `WR_ST`.** The specification says the bit is set automatically by the boot-time EEROM and that the
BIG/LITTLE pin follows the register. It does not say a `WR_ST` reloads it, and the MC's three leading EEROM bits are read in the MC's own
reset sequence (2.9 step 2), which `WR_ST` does not run. So `WR_ST` leaving bit 18 as software wrote it is the likelier reading, *inferred*.
Two facts agree with it: the stock flip stores a whole-register value of `0x10000`, which clears bit 18 whatever it was (right for the
repair direction, and no help for a byte-order change toward little-endian), and SGI's own little-endian PROM build writes CPUCTRL0 with bit 18
set at the start of every run (section 4). A little-endian rebuild must therefore set the bit itself; if the bit does follow the EEROM,
setting it again is harmless. *Inferred*.

## 6. The byte mapping when the CPU runs little-endian

Added to answer how the MC, the HPC3 and the GIO64 bus map bytes for a little-endian R4x00, and what a wrong-view MC register access does.
Grades as in section 5. Sources: MC specification 1.3, 5 (note under the register list), 5.14 and 5.15, the memory map text; GIO64
specification 4.2.1; HPC3 specification pp. 3 and 5 ([HPC3 byte order](../../devices/hpc3/byte-order.md)); `irix/kern/sys/mc.h` and
`hpc3.h`; the PROM's little-endian build paths (section 4). Nothing was run.

| Path | Mapping for a little-endian CPU | Grade | QEMU rating |
|---|---|---|---|
| MC registers | Word accesses carry the same 32-bit value in either order, on the MC's low 32 SysAD lines. The register has two word addresses four apart, and the programmer uses the even one in little-endian mode and the odd one in big-endian (`0x...30` against `0x...34` for the EEROM). So **word-invariant in value, address exclusive-or 4**. Byte and halfword accesses to MC registers are not described. | established for words; unknown for narrower | *established*, *unknown* |
| HPC3, devices behind it (SCSI, Ethernet, serial, RTC) and GIO slots | A processor access reaches the 32-bit GIO64 bus with its order in the endian bit of the byte-count cycle; the MC is the master for it (inferred). Word accesses are order-insensitive at one address, so **word-invariant at the same address**; byte and halfword accesses are order-sensitive, because the device register is bits 7:0 or 15:0 of its word (little-endian byte at the word address, big-endian byte at the word address plus 3). `hpc3.h` has one address map for both builds, where `mc.h` has two. | established (HPC3 spec p. 5, GIO64 spec 4.2.1); the master and the single map are inferred and a *software expectation* | *established*, *software expectation* |
| Main memory, CPU access | Nothing in the MC or MUX descriptions swaps lanes for the CPU. The R4x00's lane rule then decides: a little-endian byte at address *A* sits on the lane a big-endian CPU calls address *A* exclusive-or 7, a halfword exclusive-or 6, a word exclusive-or 4, a doubleword unchanged. So memory is **doubleword-invariant, not address-invariant**: the same bits, relabelled. The MUX chip specification is not held. | inferred | *inferred* |
| DMA masters | The hardware can follow either order. The GIO64 bus swaps nothing (4.2.1); each DMA channel and the descriptor fetch carry their own order bit, so a driver sets them to the CPU's order and the data matches what the CPU sees. The MC's CPUCTRL1 has fixed-order modes for old HPC1.5 and the expansion slots. | established | *established* |
| Boot PROM fetches | Bits, not bytes: instruction words read the same in either order (HPC3 spec p. 26). | established | *established* |

So the mapping is "the same bits on the same lines, with byte addresses relabelled" and not a swap in a chip: neither the MC nor the HPC3
converts for the CPU. An emulator that models a little-endian CPU on this machine should therefore keep word-sized device and register
values unchanged, apply the exclusive-or only to sub-word accesses, use the second address map for the MC, and set DMA order from the
channel and descriptor bits. That is the *inferred* reading for memory and the *established* one for registers and DMA.

**A wrong-view MC register access.** The MC sets bit 10 (`ADDR`) of `CPU_ERROR_STAT`, described as a "memory bus error" for an address that
maps to no memory bank or "for an MC register read or write [that] was not correct for MC's endian mode", and records the address in
`CPU_ERROR_ADDR` (MC specification 5.14 and 5.15). Established, *established*. The memory map text gives the response for an unmapped
or reserved address: a bus-error response on a read and a bus-error interrupt on a write. That the wrong-view access gets the same
response is **inferred** from sharing the `ADDR` bit, *inferred*. What data a faulting read returns, and whether the PROM's handler is
armed at that point of the repair path, is **unknown**. So the access does not reach the EEROM register, and the stock repair cannot succeed through it (*inferred*). What
happens instead is **unknown**: a bus-error exception taken by the PROM's handler, an ignored access that leaves the EEROM ready-wait
(which has no timeout) spinning, or something else.

**NT on the Indy or Indigo2.** No new evidence: the sources named in section 4 are all there is. The held PROM source builds little-endian
and flips the MC's `LITTLE` bit, but no little-endian image, NT-era ARC extension or run log for IP22 or IP24 is held. **Unknown**.

## What remains unknown

- Whether the shipped little-endian repair path works on the Indy and Indigo2 MC (the wrong-view EEROM access above). Settling it needs a run of the PROM on a machine whose EEROM was written little-endian: hardware, not assumed here.
- The behaviour of IP22 5.1 Rev B and IP24 5.0 Rev B6 (images held, routine not read).
- Whether any MC revision other than A and B (the Indy and Indigo2 parts are not named in the specification) resets differently.
- Whether `WR_ST` re-reads the EEROM on the hardware: no held document says so in words (sections 3 and 5 give the reading, **inferred**), and no hardware run shows it.
- Whether SGI ever produced a little-endian IP22 or IP24 PROM image. None is held.
- Whether the MC or MUX chips swap lanes for DMA data under a little-endian CPU, and the reset values of the HPC3 endian bits: see [HPC3 byte order](../../devices/hpc3/byte-order.md) and section 6.

Sibling pages for the other machines: [IP32 (O2)](../ip32/reset-byte-order.md), [IP30 (Octane)](../ip30/reset-byte-order.md).
