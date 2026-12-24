# Indy and Indigo2: what sets the CPU's byte order at reset, and whether firmware can change it

Question answered: where the R4000, R4400 and R4600 in the Indy (IP24) and Indigo2 (IP22) get their byte order and other boot-mode bits at reset, whether running firmware can choose little-endian for the next reset without changing hardware, what the stock PROM does when it comes up in the opposite byte order from the one it was built for, and whether SGI itself ran these boards little-endian.

Sources, in the repository's evidence order. (1) The public IRIX source tree (`irix-657m-src`): the IP22 PROM source (serial-EEROM routines, start-up code, main code), the PROM's standalone library source (byte-order command, program loader), `sys/mc.h`, the IP22 kernel board code. (2) The shipped PROM images `SGI Version 5.3 Rev E IP22 Jan 29, 1996 (BE)` (sha256 `7b3eb338…`) and `SGI Version 5.3 Rev B10 R4X00/R5000 IP24 Feb 12, 1996` (sha256 `333a0b2e…`), both listed in [prom-images.md](../../software/firmware/prom-images.md); addresses are PROM addresses. The other IP22 and IP24 images were not re-read here. (3) *MC Chip Specification*, revision 1.15 (SGI, MC revisions A and B; the specification behind [devices/mc](../../devices/mc/README.md)), sections 1.3, 2.9, 3.2, 5 (the note under the register list), 5.1, 5.6 and 5.15. (4) *MIPS R4000 Microprocessor User's Manual* (second edition, also covers the R4400), chapter 9 table 9-1, chapter 4 Config register. For the R5000 module also: NEC *VR5000 User's Manual*, table 10-1 and section 15.11; *R5000 CPU Upgrade Installation Guide for the Indy Workstation and CHALLENGE S Server* (007-3241-001). Nothing was read from a physical machine.

Grades: **established**, **inferred**, **unknown**, as in [AGENTS.md](../../AGENTS.md). No hardware capture of a little-endian Indy or Indigo2 is held, so nothing here is observed.

## Short answers

| Question | Answer | Grade |
|---|---|---|
| Who supplies the mode bits at reset? | The MC. It clocks a serial EEROM (the "R4000 configuration EEROM") and the R4000 reads 256 bits from it on the boot-mode pins. The MC keeps the first three bits for itself. | established |
| Can software write them? | Yes. The MC's EEROM register lets the CPU bit-bang the EEROM; the spec says this exists so the endian mode can be changed. | established |
| Do they persist? | Yes. It is a non-volatile serial EEROM read at every power-on and every R4000 reset sequence, so a written value survives power cycles. | established that it is the boot-time source; persistence is inferred from it being an EEROM |
| Can firmware pick little-endian for the next reset with no hardware change? | Yes: write the two endian bits of EEROM word 0, then start an R4000 reset sequence through the MC. SGI's own PROM code does exactly this in the other direction. | established that the EEROM is writable and that a reset sequence reloads it (spec 2.9, 5.6); that the `WR_ST` restart is the one that reloads it rests on the PROM source's stated purpose, the spec being silent (section 3) |
| Does the stock PROM let a loaded program hand off little-endian? | No. After every reset it tests the byte order the CPU came up with and, if that is little-endian, tries to rewrite the EEROM back to big-endian and resets. It checks nothing else first. Whether the rewrite works from a little-endian CPU is unknown (section 3); if it does not, the PROM stalls in the EEROM write wait, which has no timeout. | established for the test, the absence of other checks and the attempt; unknown for the outcome |
| Does `WR_ST` reload `LITTLE` from the EEROM? | IRIX's own PROM flip routine writes the EEROM and then sets `WR_ST` with the comment that the reset makes the new EEROM bits take effect, so firmware relies on it; the MC specification is silent on the `LITTLE` bit itself. Whether the hardware reloads `LITTLE` at that reset is not shown by any held run. | established (established as the routine's intent); unknown for the hardware |
| What does the MC do on a wrong-endian view access (for example the EEROM register at `0x1fa00034` in the big-endian view against `0x1fa00030` in the little-endian view)? | It sets `ADDR` (bit 10) of `CPU_ERROR_STAT` and latches the address; the access does not reach the register. Bus-error exception, the data a read returns, and whether a write through the little-endian address from a big-endian CPU is accepted are not shown by any source (section 6). | established for the status bit; unknown for the rest |
| Does the EEROM byte-order latch cover R4600 and R5000 modules, or only R4000 and R4400? | The serial EEROM sits on the CPU module (MC specification, block diagram on page 1), so an R4600, R4700 or R5000 module most likely feeds its processor from it in the same framing. Their streams put `EndBit` at mode bit 8, which is word-0 bit 4 (`0x0010`). IRIX's PROM flips `0x8400` for every processor, with no processor test, so on these parts it would miss `EndBit`. An R5000 also has a `BigEndian` pin, ORed with `EndBit`, whose wiring on the module is not known (section 5). | established for the R4000 family layout, the EEROM's place on an R4000 module and what the PROM does; inferred for the R4600, R4700 and R5000 modules and their bit; unknown for the pin |
| Is memory doubleword-invariant or word-invariant? | Doubleword-invariant: byte address xor 7, halfword xor 6, word xor 4 (section 7.2). | established at specification level; not observed |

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

The source defines little-endian as `0x8000` set with `0x0400` clear, and big-endian as the reverse, with a mask of `0x8400` over both (the byte-order command, the serial-EEROM routines). The PROM's flip XORs the mask, so it toggles both bits without checking which state they were in. This also settles the open item in [../../software/firmware/ip22/prom-software.md](../../software/firmware/ip22/prom-software.md): the "bit 10 of the `0x8400` mask" is the R4000's own endian bit. If the two bits disagree the spec says (CPUCTRL0 `LITTLE` description) "the machine will not work". Word 0x11, which the PROM reads for the secondary-cache size of the R4600, R4700 and R5000 (section 5), lies beyond the 259-bit stream (word 16 is the last word the stream touches); inferred from the arithmetic.

## 2. How software writes the EEROM

- Register: the MC's `EEROM`, at `0x1fa00034` for a big-endian CPU and `0x1fa00030` for a little-endian one (every MC register answers at two addresses four bytes apart, and the programmer must use the one that matches the CPU's byte order; spec section 5 note under the register list, 3.2, and [devices/mc](../../devices/mc/README.md)). Bits: `CS` 2, `SCK` 4, `SO` (data to the EEROM) 8, `SI` (data from it) `0x10`; bit 0 unused. The CPU does all the clocking itself. Established (spec 5.6; `mc.h`).
- Protocol: an 11-bit command plus register number, then 16 data bits, most significant first; write enable before and write disable after; after a write, wait for `SI` to go high (about 10 ms worst case). The source uses the standard serial-EEROM read, write-enable, write and write-disable commands (`0xc000`, `0x9800`, `0xa000`, `0x8000`). Established (source; same sequence in both PROM images).
- Kernel and PROM accesses to this register are word accesses; a kernel comment says the MC appeared to answer only word writes to it (the IP22 kernel board code, next to the NVRAM accessors). Established.

## 3. What the stock PROM does at reset

The R4000 takes reset, soft reset and NMI at `0xbfc00000` (R4000 manual, chapter 5), and the first instruction is `j 0xbfc003c0` in both images. From there (IP22 5.3 Rev E; the IP24 image has the same instructions at the same addresses up to the call):

1. `0xbfc003c0` to `0xbfc003d4`: set Status, clear Cause, PageMask, WatchLo, WatchHi.
2. `0xbfc003d8` to `0xbfc003dc`: write Config with `2`.
3. `0xbfc003e0` to `0xbfc003ec`: read Config back, mask bit 15, branch over the next step if it is set. The read-back works because `BE` is read-only (section 1).
4. `0xbfc003f4`: `jal` to the byte-order flip, **only when `BE` is clear**. IP22 5.3 Rev E: routine at `0xbfc01f00`. IP24 5.3 Rev B10: routine at `0xbfc0a810`.

The flip routine, read in full in both images (IP22 `0xbfc01f00` to `0xbfc01f28`; IP24 `0xbfc0a810` to `0xbfc0a838`):

- read EEROM word 0, XOR `0x8400`, write it back (IP22 `xori` at `0xbfc01f0c`; IP24 `0xbfc0a81c`);
- store `0x00010000` to `0xbfa00000` (IP22 `0xbfc01f18` to `0xbfc01f20`; IP24 `0xbfc0a828` to `0xbfc0a830`) and return, which does not happen because the reset takes effect.

The source describes this routine as the switch between the two byte orders and the final store as the reset that makes the rewritten EEROM take effect (the IP22 PROM source (serial-EEROM routines)). The store is the MC's `WR_ST` bit (CPUCTRL0 bit 16, "warm restart"): "starts a R4000 reset sequence without resetting any of the other chips and most of MC. Refresh continues" (spec 5.1). The other reset bit, `WRST` (bit 19), "does a warm reset to R4000 … which does not reread the EEROM" (spec 5.1; established that it does not re-read). The address `0xbfa00000` is the little-endian view of CPUCTRL0; the source writes it as the register's big-endian address with the low word-select bit flipped, because this code runs when the CPU is in the opposite byte order from the one the PROM was built for. Established: the code, the constants and the spec text. That `WR_ST` re-reads the EEROM is not stated by the spec, which says only "R4000 reset sequence" (the sequence in 2.9 reads the EEROM, so this is consistent but not explicit). What states it is the source's purpose for the store, which is first-rank evidence for what firmware relies on; no hardware has shown it. Grade: established as the intended and relied-on behaviour, not independently confirmed by the spec or by hardware. Separately unknown: whether `WR_ST` makes the MC re-read its own three bits (the spec says it leaves "most of MC" alone). The PROM does not depend on it: after the flip, the PROM start-up code writes CPUCTRL0 itself, including the `LITTLE` bit that matches the build.

### What the PROM checks first

Nothing but `Config.BE`. There is no test of a restart block, a RAM magic, NVRAM, the soft-reset or NMI cause in front of the flip: the code from `0xbfc00000` to the `jal` is the list above (read in both images). So a loaded program that sets the EEROM little-endian and resets the CPU cannot get a stock IP22 or IP24 PROM to run little-endian: the PROM tries to put it back (or stalls trying, see the next section). Established for the two images read. Not read: IP22 5.1 Rev B, IP24 5.0 Rev B6, which are still unread for this routine.

The routine that does this by command, `endian -(b|l)` in the PROM monitor, exists in source but is built only into debug builds (the IP22 PROM source (main code), the command table entry is under the debug conditional). Neither shipped image carries that usage string (string search of both). Established.

### An address-view wrinkle in the shipped flip

The flip routine in the **IP20** PROM source derives its EEROM address by flipping the word-select bit, as it does for CPUCTRL0. The **IP22** source does the CPUCTRL0 flip but hard-codes the EEROM at `0x1fa00034`, the big-endian view; both shipped images use `0xbfa00034` for every EEROM access (IP22 `0xbfc01f2c` onward; IP24 `0xbfc0a83c` onward). Run on a little-endian CPU in a big-endian build, that is the wrong view for the MC. The MC is wired to the low 32 bits of the system bus only, so each register has one address per byte order (the one whose word lands on those lines), and the spec says the programmer must pick the right one (spec section 5 note under the register list). A register access at the wrong address for the MC's endian mode sets the `ADDR` bit of `CPU_ERROR_STAT`, which the spec describes as a memory bus error (spec 5.15). So on a CPU that came up little-endian, the shipped PROM's own repair path probably reads and writes the EEROM through the wrong address, and its write-wait loop (`eerom_hold`, which polls `SI` and has no timeout) would then never finish. Inferred, from the spec's address rule and the disassembly. Whether the access faults, is ignored, or works anyway on the Indy and Indigo2 MC is **unknown**; the routine was never seen run on a little-endian CPU. The same hard-coded address is the right one for the opposite case, a little-endian build that finds a big-endian CPU.

## 4. Evidence that SGI ran these boards little-endian

- The PROM source builds either way. the PROM start-up code takes the flip when `BE` is set in a little-endian build and clear in a big-endian one, writes a different initial CPUCTRL0 for each (`0x3c042010` against `0x3c002010`, which differ by the MC `LITTLE` bit, `0x40000`), and the monitor prints `(LE)` or `(BE)` in its banner. The shipped IP22 banner ends `(BE)`. The build rules list `LE` among the endian builds (the PROM build rules, the PROM byte-order build rules). Established that the capability was built and maintained; no little-endian PROM image is held, so no shipped little-endian image is known.
- The kernel header `sys/mc.h` carries a complete second register map for a little-endian CPU, and the IP22 kernel start-up code sets the HPC3 descriptor-endian flag from a run-time byte-order test (the IP22 kernel board code; the shipped IP22 kernel object carries the same symbol). The PROM, by contrast, always clears that flag (the PROM start-up code, HPC3 set-up). Established.
- The PROM's program loader reads little-endian ECOFF files, swaps their headers, then prints "file loaded but not executed: opposite endian" and returns success without running them; the source marks that check as temporary (the PROM's standalone library source (program loader)). The message is in both images. Established. Together with the line above, this is the picture of a boot path that was started and not finished.
- The MC specification describes switching the machine between big and little endian as a design goal (sections 1.1, 1.3, 2.9 and 5.6).
- John R. Mashey, SGI, wrote in 1995 that most SGI machines have the machinery for the little-endian byte order Windows NT needs, that Indigo2, Indy and Indigo "might be doable", and that he had "played with an SGI Indigo running NT" (Usenet, misc.invest.stocks and comp.graphics, 17 November 1995; read in a public archive copy, message-id not shown there; a search of the project's mail archive did not find it again). Inferred only: an engineer's statement, no artefact. The Indigo is IP20, not IP22 or IP24.

No NT-era PROM, ARCS extension or kernel for IP22 or IP24 is in the held sources. Searches of the document library for NT on the Indy and Indigo2 found nothing.

## 5. The EEROM word map, the other processors and what each MC reset bit restarts

Added to answer which MC reset bits reach what, what the EEROM words hold, how R4600 and R5000 modules differ, and whether the EEROM is
a real EEPROM. Ratings: the grades above, and the QEMU manual-page rating (*established* for a published specification, *established* for what the stock PROM or IRIX reads or relies on, *inferred*, *unknown*). The MC specification is the one cited at the top.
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
| word `0x11` (17) | for an R4600, R4700 or R5000 with a secondary cache: the cache size in 4 KiB pages; zero for the primary-cache-only part. Read by the PROM's secondary-cache sizing routine for those parts (PRId implementation `0x20`, `0x21`, `0x23`) and by the kernel's cache set-up; the images read it at `0xbfc0ea14` (IP22 5.3 Rev E, `0x20` only) and `0xbfc0e408` to `0xbfc0e41c` (IP24 5.3 Rev B10, all three) | established | *software expectation* |
| word `0x11` position | beyond the 259-bit stream, so the processor never clocks it; it is a software-only field in the same part | inferred from the arithmetic | *inferred* |

The part is on the CPU module, wired to the processor: the MC specification's block diagram (page 1) draws "Serial EEROM" inside the CPU
Module box. Established for the R4000 modules it describes. Section 5.6 names a second, system identification EEROM with the same interface.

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
  (mask ROM, EPROM or flash) is **unknown**. What settles it: the marking on the PROM package of an IP22 or IP24 board (a photograph of the part is enough), or the PROM page of an IP22 board schematic; a program-and-read-back test through the HPC3 write enable is not proposed.

### The other processors

- **R4000 and R4400.** The layout above is the R4000's. Established, *established* (R4000 manual, boot-mode table).
- **R5000 and the QED RM52xx family.** The boot-mode stream has a different layout: stream bit 0 is reserved zero, bits 1 to 4 the block
  write data pattern, bits 5 to 7 the clock multiplier, **bit 8 `EndBit`** (byte order, ORed with the `BigEndian` pin), bits 9 and 10 the
  non-block-write mode, and so on to bit 38, with bits 39 to 255 reserved and required to be zero (VR5000 User's Manual, Table 10-1; the
  RM5271 data sheet's Table 4 has the same byte-order bit and a different multiplier encoding). Established for those two parts, *established*. The
  IDT R5000 the Indy and Indigo2 modules carry has no manual held here; that its stream matches is **inferred** (same core family), *inferred*.
- **An R5000 module's stream comes from its EEROM.** **Inferred.** The EEROM is on the CPU module, the MC takes its own three bits from
  it before the processor clocks in the rest (specification 2.9), and the VR5000 wants a 256-bit serial stream at that point. The module's
  EEROM holds its cache size in word `0x11`. SGI's R5000 upgrade (007-3241-001) swaps only the PROM chip and the CPU module, with no step
  that sets a jumper or writes an EEROM, so the mode bits travel with the module. No held document describes an R5000
  module's schematic, so a separate mode ROM on it is not excluded. The IDT part uses a serial mode stream too (IDT *R5000 Device Errata*
  revision 1.2 names bit 37 of it).
- **`EndBit` is then word 0 bit 4 (`0x0010`), 1 = big-endian.** **Inferred.** Mode bit 8 is stream bit 11. The stock flip toggles word 0
  bit 10, which for an R5000 is mode bit 2, inside the block-write data-pattern field, and never touches bit 4. The 5.3 Rev B10 image
  that ships for R4x00 and R5000 modules flips the same two bits for every processor and tests no PRId before it (IP24 `0xbfc003c0` to
  `0xbfc003f4`, flip routine `0xbfc0a810`), as the source does. The flip runs only when the processor comes up little-endian, so this
  shows what SGI's software expected on that path, not that an R5000 ever took it.
- **The `BigEndian` pin is unknown.** It is ORed with `EndBit` (VR5000 table 10-1), and the manual's section 15.11 gives the two intended
  wirings: pin grounded and the order chosen by the mode ROM, or mode bit 8 zero and the order chosen by the pin. With the pin high, no
  EEROM value makes the processor little-endian, while bit 15 would still switch the MC, a mismatch the MC specification says will not
  work. Nothing held says how the module ties it: the kernel, the PROM source and images, the upgrade guide and the *Indy Workstation
  Owner's Guide* (007-9804-060, whose one jumper is the password jumper) are silent. A module schematic, a continuity record, or a dump of
  an R5000 module's word 0 would settle it
  (bit 4 clear on a working big-endian module means the pin is high; bit 4 set fits the grounded-pin wiring but does not prove it).
- **Word `0x11` says nothing about the mode stream.** It is the module's secondary-cache size in 4 KiB pages, zero without one. The PROM's
  library and the IRIX kernel read it for the R4600, R4700 and R5000, which cannot size that cache from `Config`; the IP24 5.3 Rev B10
  image reads it at `0xbfc0e408` to `0xbfc0e41c` after the PRId test at `0xbfc0e3cc`. It lies past the last stream bit.
- **R4600.** The IDT79R4600 Product Overview (the sgistuff copy, `docs/library/cache/misc/www.sgistuff.net_hardware_other_documents_R4600_Prod_OV.pdf` in the Origami repository, sha256 `2b96e4fd5ef9d07930f4466edf76dbbcb366c2bd8346051b426df6d76c16c45c`) gives the 256-bit boot-time mode stream in its Table 3. It is not the R4000's layout: mode bit 0 is reserved zero, bits 4:1 the write-back data rate, bits 7:5 the clock divisor, **bit 8 byte order (0 little-endian, 1 big-endian)**, bits 10:9 the write mode, and bits 255:19 must be zero. *Established* for the part's own stream. If an R4600 module clocks its EEROM from stream bit 3, as the MC does, the stock flip's bit (word 0 bit 10, stream bit 5, mode bit 2) would land in the write-back data rate field, and its `EndBit` would be stream bit 11, word 0 bit 4 (`0x0010`), as for the R5000. An R4600 module's EEROM is its mode source by the same reasoning as for the R5000: **inferred**, *inferred*.
- **R4700.** No manual is held. The EEROM word `0x11` shows the module EEROM carries processor-specific data for it. Whether its mode stream is the R4600's or the R4000's is **unknown**; settled by an IDT R4700 data sheet or manual (not held) or a module schematic.

### The MC reset bits

| Bit | Specification text | What it restarts | Rereads the EEROM | Grade | QEMU rating |
|---|---|---|---|---|---|
| `SIN` (CPUCTRL0 bit 9) | resets the entire system, "the same effect as cycling power" | the whole machine, the MC included | yes, as at power-on | established | *established* |
| `WR_ST` (bit 16) | "warm restart": starts an R4000 reset sequence without resetting any other chip and most of the MC; refresh continues | the R4000, by what is **inferred** to be the sequence of 2.9 steps 3 to 10 (power-OK, 256-bit read, cold reset, reset) | yes, **inferred**: the specification calls the sequence a restart of the R4000's initialisation, the adjacent bit says "does not reread", 2.9 and 5.6 say a forced cold reset reloads the EEROM, and the PROM source's stated purpose is to reload it | established (the text); inferred (the reread) | *established*, *inferred* |
| `WRST` (bit 19) | warm reset to the R4000 | the R4000's reset pin only | no (stated) | established | *established* |
| `DOG` watchdog (bit 8 enable) | on expiry resets the machine "as if power was cycled" | the whole machine | yes, as `SIN` | established | *established* |

Which MC registers `WR_ST` leaves alone is **unknown**: the specification says "most of" the MC and lists none. DRAM refresh keeps
running (established). **MEMCFG** is not stated either way; the stock PROM does not depend on it, because its reset path stores zero to
both bank registers and re-probes every bank before any use (IP22 `0xbfc00f70` to `0xbfc00f80`, read for this page).
That makes the choice invisible to the stock PROM: established for the PROM, *established*.

**CPUCTRL0 bit 18 (`LITTLE`) on `WR_ST`.** The specification says the bit is set automatically by the boot-time EEROM and that the
BIG/LITTLE pin follows the register. It does not say whether a `WR_ST` reloads it. Whether `WR_ST` runs the MC's own EEROM step (2.9 step 2) is
not stated either: the spec says only that most of the MC is left alone. Both readings fit every fact here: the stock flip's whole-register store of
`0x10000` clears bit 18 whichever way it goes, and the little-endian PROM build writes CPUCTRL0 with bit 18 set at the start of every run, which a
whole-register store has to do in any case. So the question is **unknown**, with the two readings and the observation that would separate them on
the [MC page](../../devices/mc/README.md#cpuctrl0-byte-order-and-reset-bits). Section 7.1 gives the argument for a reload (a little-endian
PROM cannot finish a flip from a big-endian start otherwise, unless a wrong-view write lands anyway).

## 6. The byte mapping when the CPU runs little-endian

Added to answer how the MC, the HPC3 and the GIO64 bus map bytes for a little-endian R4x00, and what a wrong-view MC register access does.
Grades as in section 5. Sources: MC specification 1.3, 5 (note under the register list), 5.14 and 5.15, the memory map text; GIO64
specification 4.2.1; HPC3 specification pp. 3 and 5 ([HPC3 byte order](../../devices/hpc3/byte-order.md)); `sys/mc.h` and
`hpc3.h`; the PROM's little-endian build paths (section 4). Nothing was run.

| Path | Mapping for a little-endian CPU | Grade | QEMU rating |
|---|---|---|---|
| MC registers | Word accesses carry the same 32-bit value in either order, on the MC's low 32 SysAD lines. The register has two word addresses four apart, and the programmer uses the even one in little-endian mode and the odd one in big-endian (`0x...30` against `0x...34` for the EEROM). So **word-invariant in value, address exclusive-or 4**. Byte and halfword accesses to MC registers are not described. | established for words; unknown for narrower | *established*, *unknown* |
| HPC3, devices behind it (SCSI, Ethernet, serial, RTC) and GIO slots | A processor access reaches the 32-bit GIO64 bus with its order in the endian bit of the byte-count cycle; the MC is the master for it (inferred). Word accesses are order-insensitive at one address, so **word-invariant at the same address**; byte and halfword accesses are order-sensitive, because the device register is bits 7:0 or 15:0 of its word (little-endian byte at the word address, big-endian byte at the word address plus 3). `hpc3.h` has one address map for both builds, where `mc.h` has two. | established (HPC3 spec p. 5, GIO64 spec 4.2.1); the master and the single map are inferred and *established* | *established*, *software expectation* |
| Main memory, CPU access | Nothing in the MC or MUX descriptions swaps lanes for the CPU. The R4x00's lane rule then decides: a little-endian byte at address *A* sits on the lane a big-endian CPU calls address *A* exclusive-or 7, a halfword exclusive-or 6, a word exclusive-or 4, a doubleword unchanged. So memory is **doubleword-invariant, not address-invariant**: the same bits, relabelled. The *MUX Chip Specification* (describing MUX revision 1.2) is held and has no byte-order input and no swap on the memory path ([section 7.2](#72-is-memory-doubleword-invariant-or-word-invariant)). | inferred; specification-level, not observed (7.2) | *inferred* |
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

## 7. Follow-ups

Added to answer two questions raised after sections 5 and 6: why the stock flip routine stores CPUCTRL0 at the little-endian address, and whether main memory keeps doublewords or words intact when the CPU runs little-endian. Grades as above. New sources: the public-tree files the IP22 PROM source (start-up code, serial-EEROM routines), the IP20 PROM source (serial-EEROM routines), the PROM's standalone library source (R4000 cache routines, byte-order command); the IP22 5.3 Rev E and IP24 5.3 Rev B10 images, disassembled again; the *MUX Chip Specification* (the MC's data-path partner for the same R4000 machines; its corrections list runs to 25 June 1992 and it describes "MUX revision 1.2"), which is held and was missed in section 6; the *GIO Bus 64 Specification* (6 May 1992 draft), 4.2.1 and figure 4-1; the *MIPS R4000 Microprocessor User's Manual*, chapter 1 (figures 1-6 and 1-7) and chapter 12 ("Sequential and Subblock Ordering"). Nothing was run and no hardware was read.

### 7.1 Which view the flip routine uses

**The premise that the CPU is big-endian at the store is inverted.** Both images reach the flip only when `Config.BE` is clear: `bnez` at `0xbfc003ec` skips the `jal` at `0xbfc003f4` (IP22 flip at `0xbfc01f00`, IP24 at `0xbfc0a810`; same instructions in both). So in the big-endian build the flip runs on a little-endian CPU, and the store to `0xbfa00000` is the correct little-endian view of CPUCTRL0, not a wrong-view access. The source picks the branch by build: a little-endian build flips only when `BE` is set. Established (disassembly, the PROM start-up code, `mc.h` big-endian map CPUCTRL0 `0x1fa00004`, little-endian map `0x1fa00000`, MC specification section 5 note).

The routine is only called from that one place. The monitor's `endian` command (debug builds only, section 3) uses the build's own EEROM address and does no reset. So there are two live cases:

| Build | CPU at the flip | CPUCTRL0 store (the build's address with the word bit flipped) | EEROM at the fixed `0x1fa00034` |
|---|---|---|---|
| big-endian (both shipped images) | little-endian | `0x...00`, right view | big-endian view, **wrong view** |
| little-endian (source only) | big-endian | `0x...04`, right view | `0x...34`, right view |

Established for the addresses and the branch polarity. So the question narrows to the EEROM accesses in the big-endian build, which on a little-endian CPU use the other order's address. Taking the options in turn:

- **The MC switches views when its EEROM bit is written.** No evidence, and the specification points the other way: the MC reads its own EEROM bit during its reset sequence (2.9), `LITTLE` is that bit held in a register that the pin follows (5.1), and the EEROM port is a plain bit-banged interface (5.6) that needs a forced reset to take effect. Nothing described reloads the mode before the store. Inferred (the specification is silent on any other path). One thing does change the MC's view at the store: the PROM writes the whole register as `0x00010000`, so `LITTLE` (bit 18) is zero from that write on. Established for the value and for the pin following the register.
- **The exclusive-or does not apply to CPUCTRL0.** It does. The specification gives every register two addresses four apart and `mc.h` lists both maps. Established.
- **`WR_ST` fires before an error matters.** For the CPUCTRL0 store there is no error. For the EEROM accesses: every start of the PROM clears `CPU_ERR_STAT` and `GIO_ERR_STAT` at `0xbfc003fc` to `0xbfc00408` (both images), and Status is written at `0xbfc003c0` with the interrupt enable and mask bits clear (`0x30410000`), so a `CPU_ERR_STAT.ADDR` flag or bus-error interrupt from the repair path would go unseen. Established. Whether a wrong-view read also returns a bus-error response, which would raise an exception in the PROM, is **unknown**: the specification gives that response for unmapped addresses and says only that a wrong-view register access sets `ADDR` (5.15).
- **The store was misread.** Yes, as above.

Why the big-endian build uses the big-endian EEROM address anyway is not stated. Three facts bear on it:

1. The Indigo (IP20) source of the same routine derives the EEROM address the same way as CPUCTRL0 (flipping the word bit of the build's own address), and the shipped IP20 image uses `+0x30` and `+0` consistently ([IP20 PROM page](../../software/firmware/ip20/prom-software.md#the-flip-routine-and-what-runs-little-endian-established-unless-marked)). The IP22 source replaced the EEROM expression with a fixed `0x1fa00034` and kept the CPUCTRL0 one. Established (source diff).
2. The same `eerom_read` is called from the secondary-cache sizing code, which runs on the CPU's own order: IP24 5.3 Rev B10 at `0xbfc0e40c` for processor ids `0x20`, `0x21` and `0x23` (R4600, R4700, R5000), IP22 5.3 Rev E at `0xbfc0ea14` for `0x20` only. For that caller the fixed big-endian address is right in a big-endian build. A shared routine with one fixed address fits the literal. Inferred.
3. In the little-endian build the fixed address is also right, because the flip runs on a big-endian CPU there. Only the big-endian build, flipping on a little-endian CPU, is off. Established for the arithmetic.

So the best-supported reading is a latent defect that only the big-endian build carries, never exercised because an Indy or Indigo2 that came up little-endian would have been running a little-endian PROM. Inferred. Whether the MC tolerates it is **unknown**. What is known against it: the MC is wired to `SysAD(31:0)` only (3.2, 5), and a little-endian word at an address with bit 2 set travels on `SysAD(63:32)` (R4000 manual figures 1-6, 1-7). The EEROM write would then present its data on lanes the MC does not read, and the read would sample lanes it does not drive; the ready wait on `SI` has no timeout. Inferred from the lane rule; nothing documents what an undriven lane reads as. A captured run of the stock image on a machine whose EEROM is little-endian, or a register-decode description of the MC, would settle it; neither is held.

**A consequence for the opposite direction.** After a `WR_ST` the little-endian build's start-up writes CPUCTRL0 in the little-endian view to set `LITTLE`. Section 5 leaves open whether `WR_ST` reloads the MC's mode bit or keeps what software last wrote, and the store above wrote it zero (big-endian). If the MC kept it and so kept big-endian register decode, that first little-endian CPUCTRL0 write would be a wrong-view write and `LITTLE` would never be set, so the little-endian PROM could not finish a flip from big-endian. If SGI's little-endian build ever worked from a big-endian start, either `WR_ST` reloads the MC's mode bit from the EEROM or a wrong-view register write lands anyway. Which is **unknown**; the design intent leans toward the reload, which would also answer the `WR_ST` question left open in section 5. Inferred, and conditional on the path having been exercised.

### 7.2 Is memory doubleword-invariant or word-invariant?

**Doubleword-invariant**: the memory path moves the 64 data lines between the CPU and the DRAM unchanged, and a little-endian CPU addresses the bytes on those lines differently. Established at specification level only: read from the held MUX (revision 1.2), MC (revision 1.15), GIO64 (draft) and R4000 texts, and not observed on hardware. The conclusion rests partly on what those drafts do not describe (no byte-order input or CPU-side swap in the MUX, no lane mapping in the MC), so the whole is stronger than *inferred* and weaker than a captured run.

| Access size | Address a little-endian CPU uses for the bits a big-endian CPU reaches at *A* |
|---|---|
| byte | *A* exclusive-or 7 |
| halfword | *A* exclusive-or 6 |
| word | *A* exclusive-or 4 (the 32-bit value is unchanged) |
| doubleword | *A* |

The discriminating test: a big-endian program stores `0x11223344` at X and `0x55667788` at X+4 (X a multiple of 8), the CPU is flipped to little-endian, and a little-endian word load at X reads **`0x55667788`**. Under the word-invariant reading it would read `0x11223344`. A little-endian byte load at X reads `0x88`, and at X+7 reads `0x11`. Not observed.

Evidence, in order of weight:

1. **The CPU side.** In little-endian mode byte *n* of a doubleword is on `SysAD` bits `8n+7:8n`; in big-endian mode it is on bits `63-8n:56-8n` (R4000 manual chapter 1, figures 1-6 and 1-7; chapter 12: for a little-endian byte request at address 0 mod 8, `SysAD(7:0)` is valid). Established. This is the only place a byte-order difference enters the memory path.
2. **The data path has no swap for the CPU.** The MUX carries all CPU-to-memory data (MUX specification 1.1). A CPU write goes `SysAD` to the write buffer to the memory data flops with no reordering; the one alteration, copying the low word to the high word for a 32-bit processor, is switched off for the R4000 (1.3.1, and the corrections list: the control input was removed and tied high). A CPU read selects bank A or bank B in full (`data_sel` 2 and 3 in the table in 1.3.2); the other two settings move only the high memory word to the low half (the specification gives no reason; for a 32-bit processor is inferred from the same document's R3000 notes in 1.4.1). The read-path block diagram also labels two boxes `swapA` and `swapB` that the text does not define beyond that table, so a half-swap there is not excluded by the text alone. A cache line fill or write-back is a sequence of full doublewords, so it can only use the full-width settings (inferred; the specification does not say which settings a block read uses). The word *endian* does not appear in the MUX specification, and the MUX has no byte-order input. The half-swap controls that do exist are on the GIO paths (1.4.1, 1.4.2), where they match a 32-bit device to the lane the CPU used. Established. A word-invariant memory would need the MUX to swap halves on cache fills and write-backs for a little-endian CPU, and no such control exists; swapping only uncached word loads would make cached and uncached views of the same memory disagree.
3. **The DRAM lanes.** The CAS lines are numbered by little-endian byte number, memory bank A on `CAS(15:8)` and B on `CAS(7:0)` (MC specification 2.2.6, under 2.2), and CAS is used as the byte write enable for writes shorter than a doubleword (3.1.3). So a physical lane *n* is little-endian byte *n* whichever order the CPU runs; a big-endian CPU's byte *A* lands on lane *A* exclusive-or 7. Established that the lanes are numbered so; the MC logic that turns a request into lanes is not described, so that a big-endian store reaches the right lane is taken from the machine working. Inferred.
4. **GIO64.** A little-endian 64-bit transfer has byte *n* on bits `8n+7:8n`, a big-endian one byte *n* on `63-8n:56-8n` (GIO64 specification 4.2.1 and figure 4-1, which is on p. 4-10), the same lanes as the CPU's. The bus swaps nothing. Established.
5. **DMA descriptors need an order bit.** The MC's graphics DMA descriptor has a little-endian bit (MC specification change log), and the HPC3 has one global bit for descriptor fetches (HPC3 byte-order page, row 6). A descriptor is built only from 32-bit words, whose bit patterns do not depend on byte order. The only thing that does depend on the CPU's order is which half of a doubleword holds the word at a given address. Word-invariant memory would leave nothing for the bit to decide; doubleword-invariant memory needs it. Inferred, and it supports the same reading.

**The planner's argument.** That the MC register addresses differ by 4 between the two orders shows the MC sits on `SysAD(31:0)` with nothing in between that swaps. That is a fact about the CPU's lane rule, which the R4000 manual already states, and it would be the same under either memory mapping: a half-swap inside the MUX would not move the MC's registers. So the argument is sound as far as it goes and does not settle memory by itself. Items 2 and 3 do.

**What software sees.** A 32-bit value written by big-endian software keeps its value but reads at the word address exclusive-or 4 from a little-endian CPU; byte data (strings and tables a big-endian PROM leaves in RAM) reads at the byte address exclusive-or 7. A little-endian port that assumes the word-invariant mapping (byte exclusive-or 3, words in place) will mis-read those, and cannot treat DMA as order-neutral: the channel and descriptor order bits still have to match the CPU. Word accesses to GIO devices are not affected: the MUX can copy the word to both halves on reads and swap halves on writes (1.4.1, 1.4.2), consistent with the HPC3 reading "bits, not bytes" for the boot PROM (HPC3 specification section 2.6.3.1). Which setting the MC picks for each access is not described in the held text.

**Searched for code that touches memory under both orders, and found none.** The `_MIPSEL` paths in the IP22 PROM and library, the IP22 board code, `mc.h`, `hpc3.h` and `sbd.h` differ only in bit-field order and in the register view; the run-time byte-order tests (the IP22 board code, and the Indigo's at `0xbfc08e00`) read back a byte in the mode the code is already running in. The flip routine itself touches no memory.

**Still unknown.** Whether the shipped Indy and Indigo2 MUX parts match the held revision 1.2 text (it is the specification for the machines the MC specification is written for; the PROM programs the MC's `MUX_HWM` field, so a MUX of that interface is present); how the MC turns a request into CAS lanes under a little-endian CPU; and what a wrong-view register access returns (7.1).

## What remains unknown

- How an R5000 module ties its `BigEndian` pin, and so whether its EEROM can make it little-endian at all (section 5). Until then a tool should not switch an R5000; if the pin is low, little-endian would be word 0 bit 15 set and bit 4 clear (inferred), with bit 10 left alone, not the `0x8400` change.
- Whether the shipped little-endian repair path works on the Indy and Indigo2 MC (the wrong-view EEROM access above). Settling it needs a run of the PROM on a machine whose EEROM was written little-endian: hardware, not assumed here.
- The behaviour of IP22 5.1 Rev B and IP24 5.0 Rev B6 (images held, routine not read).
- Whether any MC revision other than A and B (the Indy and Indigo2 parts are not named in the specification) resets differently.
- Whether `WR_ST` re-reads the EEROM on the hardware: no held document says so in words (sections 3 and 5 give the reading, **inferred**), and no hardware run shows it.
- Whether SGI ever produced a little-endian IP22 or IP24 PROM image. None is held.
- Whether the MC or MUX chips swap lanes for DMA data under a little-endian CPU, and the reset values of the HPC3 endian bits: see [HPC3 byte order](../../devices/hpc3/byte-order.md) and section 6.

Sibling pages for the other machines: [IP32 (O2)](../ip32/reset-byte-order.md), [IP30 (Octane)](../ip30/reset-byte-order.md).
