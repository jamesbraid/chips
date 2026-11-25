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

## What remains unknown

- Whether the shipped little-endian repair path works on the Indy and Indigo2 MC (the wrong-view EEROM access above). Settling it needs a run of the PROM on a machine whose EEROM was written little-endian: hardware, not assumed here.
- The behaviour of IP22 5.1 Rev B and IP24 5.0 Rev B6 (images held, routine not read).
- Whether any MC revision other than A and B (the Indy and Indigo2 parts are not named in the specification) resets differently.
- Whether `WR_ST` re-reads the EEROM on the hardware: no held document says so in words (section 3), and no hardware run shows it.
- Whether SGI ever produced a little-endian IP22 or IP24 PROM image. None is held.
- The HPC3 and device side of a little-endian CPU (the PROM clears the descriptor-endian flag, the kernel sets it); not read beyond the two lines above.

Sibling pages for the other machines: [IP32 (O2)](../ip32/reset-byte-order.md), [IP30 (Octane)](../ip30/reset-byte-order.md).
