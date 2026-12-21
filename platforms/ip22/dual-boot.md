# Indy and Indigo2: can one PROM carry a big-endian and a little-endian build, and what remembers the choice

Question answered: can firmware on an Indy (IP24) or Indigo2 (IP22) choose the byte order of the next reset, can one PROM image carry both a
big-endian build (for IRIX) and a little-endian build (for Windows NT) and run the one that matches the CPU, and what survives a reset that a boot
selector could use. This page adds only what the neighbouring pages do not say. It links them for the evidence:
[reset-byte-order](reset-byte-order.md) (EEROM layout, `WR_ST`, the MC `LITTLE` bit, MC views, memory mapping and the stock flip's latent
EEROM defect, sections 1 to 7), [HPC3 byte order](../../devices/hpc3/byte-order.md), [byte order in shipped firmware](../../software/firmware/byte-order.md)
and the [PROM environment](../../software/firmware/ip22/prom-environment.md).

Sources, in addition to those pages: the public IRIX 6.5.7 tree: the IP22 PROM source (start-up code, serial-EEROM routines, build rules, main code) and
the PROM's standalone library source (byte-order command); the IP22 5.3 Rev E and IP24 5.3 Rev B10 images (listed in [prom-images.md](../../software/firmware/prom-images.md));
*HPC3 Chip Specification* 1.4 section 2.6.3.1; *MC Chip Specification* 1.15 sections 1.3, 2.9, 5.1 and 5.6; *MUX Chip Specification* (describing MUX revision 1.2). Nothing was run
and no hardware was read.

Ratings: the six ratings of the emulator manual-page format (*established*, *observed*, *software expectation*, *inferred*, *approximation*, *unknown*). Nothing here
is *observed* or an *approximation*: no capture of a little-endian Indy or Indigo2 and no emulator behaviour is cited. In the labels of
[AGENTS.md](../../AGENTS.md), *established* is established, *software expectation* and *inferred* are inferred, *unknown* is unknown.

## Short answers

| Question | Answer | Rating |
|---|---|---|
| Can firmware set the next reset's byte order? | Yes on an R4000 or R4400: read-modify-write EEROM word 0 (bit 15 set and bit 10 clear for little-endian, the reverse for big-endian), then start an R4000 reset sequence. The write path is SGI's own, in both shipped images. R4600, R4700 and R5000 modules: the bit position is not settled. | write path *established*; reload by `WR_ST` *software expectation*; R4600, R4700 and R5000 *unknown* |
| Does a reset reload it? | A power cycle, the MC `SIN` bit and the watchdog do. `WR_ST` does by the source's stated purpose, and not by any specification text. `WRST` and a CPU warm reset do not. | *established* for power-on, `SIN`, `WRST`; *software expectation* for `WR_ST` |
| Where is the first instruction fetched, and in which order? | `0xbfc00000` (physical `0x1fc00000`) through the MC and HPC3 boot-PROM window, for every reset kind. Byte order does not change which instruction word comes back: the HPC3 returns the same bits to either order. | *established* (specification text); never observed |
| Can both builds coexist in one image? | Yes for execution: the reset vector and the order test are common, and the test the stock PROM already makes (`Config.BE`) can branch to the build that matches instead of flipping the EEROM. The image does not fit today: both shipped images are 512 KiB dumps with about 17 KB (IP22) and 1.5 KB (IP24) left past their last non-zero byte. | order-neutral fetch *established*; coexistence *inferred*; capacity *established* for the images, part *unknown* |
| How does the stock PROM detect the wrong order? | One test, `Config.BE`, read back after a write of Config. It then flips the EEROM and restarts the CPU. It checks nothing else. | *established* |
| What can remember the choice? | The EEROM itself: it is the choice, it survives every reset kind and a power-off, and software writes it. The PROM environment (EEPROM on the Indigo2, battery RAM on the Indy) holds a request or an OS name. | EEROM as source *established*; persistence *inferred*; environment *established* |

## 1. Setting the next reset's byte order

The sequence below is the one SGI's `endian` command and the stock flip use, written as a controlled change instead of a toggle. Every access is a
word access. Each build uses its own address view of the MC registers (reset-byte-order sections 2 and 6): EEROM at `0x1fa00034` and CPUCTRL0 at
`0x1fa00004` when the CPU is big-endian, `0x1fa00030` and `0x1fa00000` when it is little-endian.

1. Read EEROM word 0 (serial read command `0xc000`, register 0).
2. Clear mask `0x8400`, then set `0x8000` for little-endian or `0x0400` for big-endian. The source's `endian -l` and `endian -b` do exactly this
   (the byte-order command); the stock flip instead XORs `0x8400`, which gives the same result only if the two bits were complementary. Leave every other
   bit alone: bit 14 is the HPC3 width, and the rest of the stream is the processor's other mode bits.
3. Write-enable (`0x9800`), write word 0 (`0xa000`), wait for `SI` to go high (about 10 ms worst case; the stock code has no timeout, so a dual PROM
   should add one), write-disable (`0x8000`).
4. Start the restart: store `0x00010000` (`WR_ST`) to CPUCTRL0. The stock flip stores the whole register, which also zeroes `LITTLE`, the refresh enable (`RFE`, bit 4), the burst size and
   every other field (the serial-EEROM routines; the stores are at `0xbfc01f20` in IP22 5.3 Rev E and `0xbfc0a830` in IP24 5.3 Rev B10). The restart does not need them, since the PROM rewrites CPUCTRL0
   from the start. MC spec 5.1 says `WR_ST` leaves refresh running, but not whether a stored `RFE` of 0 overrides that, so a change that must keep memory
   contents should OR `WR_ST` into the value it read.
5. After the restart the CPU's `Config.BE` is the new order; the PROM's first test sees it. The little-endian build writes CPUCTRL0 with `LITTLE`
   set itself (the PROM start-up code).

| Fact | Rating | Source |
|---|---|---|
| Word 0's bits 15 and 10 are the MC's and the R4000's endian bits, little-endian = bit 15 set and bit 10 clear. The MC says both must be changed. | *established* for the roles; sense of bit 15 *software expectation* (source constant) | MC spec 2.9; the byte-order command; reset-byte-order section 1 |
| The EEROM write protocol and the two address views. | *established* | MC spec 5.6; the serial-EEROM routines; both images |
| `SIN` (CPUCTRL0 bit 9) and the watchdog reset "as if power was cycled", so they reload the EEROM, the MC's three bits included. | *established* | MC spec 5.1 |
| `WR_ST` restarts the R4000 through the sequence of MC spec 2.9. That the sequence re-reads the EEROM is what the source relies on; no specification sentence says it. Whether the MC's own three bits are re-read is separate: `WR_ST` leaves "most of MC" alone, so the MC's `LITTLE` register may keep its old value (reset-byte-order section 5). The little-endian build sets it in software either way. | *software expectation*; hardware behaviour *inferred* | MC spec 5.1; the serial-EEROM routines; reset-byte-order sections 3, 5 and 7.1 |
| `WRST` (bit 19) is a warm reset that does not re-read the EEROM; a processor warm reset keeps Config. | *established* | MC spec 5.1; R4000 manual chapter 9 |
| R4000 and R4400: `EndBit` is stream bit 2, word 0 bit 10. | *established* | R4000 manual table 9-1; reset-byte-order section 1 |
| R4600, R4700: stream layout. R5000: `EndBit` is stream bit 8 of the R5000's own table, which would be EEROM word 0 bit 4 if the module clocks the same EEROM from stream bit 3, and the stock flip never touches that bit. Whether an R5000 module's byte order comes from this EEROM at all. | R4600, R4700 *unknown*; R5000 position *inferred*, source of the bit *unknown* | reset-byte-order section 5 |

The R5000 case matters for the Indy: the IP24 5.3 Rev B10 image that ships for R4x00 and R5000 modules makes the same flip for every processor id
and reads EEROM word `0x11` for the R4600, R4700 and R5000 alike (`0xbfc0e3cc` to `0xbfc0e41c`, checked for this page). So a dual PROM must treat
R4000 and R4400 as the supported case and the other three as *unknown* until the EEROM is read or a module schematic is found.

## 2. One image, two builds

### Where the first instruction comes from

An R4000 takes cold reset, soft reset and NMI at `0xbfc00000` (R4000 manual chapter 5, as cited in reset-byte-order section 3). That is physical
`0x1fc00000`, which the MC passes to the HPC3's boot-PROM chip select (HPC3 spec section 2.6.3.1: two 16-bit PROMs, up to 2 MiB each). The first
word of both shipped images is a `j` to `0xbfc003c0` and a `nop`.

The HPC3 text: even PROM addresses return bits 31:16 of a word, odd ones bits 15:0. The text says this lets code in the PROM run on a big- or little-endian
processor, "since bits, not bytes, are read from the same location". The PROM read is by halfword, word or doubleword, chosen by
the byte-count bits. So an instruction word has the same value at the same address for a CPU of either order. *Established* for the text. What it
leaves open is whether a doubleword PROM read puts the two words on the lanes a little-endian CPU expects; the text says so by intent and no run shows
it (**unknown**, needs hardware or the HPC3 logic). Main memory behaves differently (doubleword-invariant, reset-byte-order section 7.2); the PROM
window is the exception that makes this work.

The stock design already relies on it: the big-endian PROM runs its start-up test and the whole flip routine on a CPU that came up little-endian (from `0xbfc003c0`)
before it restarts it. *Software expectation*, never run.

### What a dual image has to do

- **Instructions are the same bits in either order, data is not.** A string or table in the ROM is read by byte, so a big-endian build's data reads
  byte-reversed within each word for a little-endian CPU (the lane rule, reset-byte-order section 7.2). Each build needs its own data. *Inferred*
  from the HPC3 text and the lane rule.
- **Common prefix.** The reset vector, the order test and the four boot exception vectors are fetched before or outside either build. The test
  already exists (below). The vectors at `0xbfc00200`, `0x280`, `0x300` and `0x380` are `j` entries into build-specific handlers in the source
  (the PROM start-up code); in a dual image each vector needs a short stub that tests `Config.BE` with `k0` and `k1` and jumps to its build's handler. They are `0x80`
  apart, which leaves room. *Inferred* (layout from the source; no image has such a stub).
- **Two links.** The stock link puts text at `0x9fc00000` (cached view of the PROM; `Makefile`). A second build needs its own text address inside the
  4 MiB boot window. The source builds little-endian through the same Makefile (`ENDIAN` selects the library directories), so the tool chain exists;
  no little-endian image is held. *Established* for the build rule, *unknown* for a working image.
- **Capacity.** Both held images are 524288 bytes with the last non-zero byte at `0x7bd01` (IP22 5.3 Rev E, zeros to the end) and `0x7f9f1` (IP24 5.3 Rev B10, zeros to `0x7f9ff`, then `0xff`
  from `0x7fa00`). Two builds need about 1 MiB. The HPC3 supports 2 MiB per chip select; the part on the board is not documented here and no shipped software reprograms it (reset-byte-order
  section 5). So the choice is a larger drop-in part (**unknown** whether the socket takes one) or a small little-endian stub that loads the rest of its
  firmware from disk. *Unknown*.
- **The flip becomes unnecessary for the choice and remains the way to change it.** With both builds present, the order test jumps to the build that
  matches; the EEROM write is then only run when the user asks for the other OS.

### How the stock PROM finds out it is in the wrong order

the PROM start-up code writes Config with `2` (uncached K0), reads it back, and tests bit 15 (`BE`, read-only). A big-endian build takes the flip when `BE` is
clear; a little-endian build takes it when `BE` is set. There is no other test: not a RAM magic, not NVRAM, not the reset cause. The flip is the
routine of section 1 with a toggle, then `WR_ST`. Both shipped images are big-endian builds, so only the first case exists in a held image. IP22 5.3
Rev E: test `0xbfc003e8`, flip `0xbfc01f00`; IP24 5.3 Rev B10: flip `0xbfc0a810` (reset-byte-order section 3). *Established*.

The latent defect in the shipped flip (EEROM at the big-endian view while the CPU is little-endian, reset-byte-order section 7.1) does not bite a dual
PROM that gives each build its own view. The little-endian build running on a big-endian CPU in the source has the right views (section 7.1 table).
*Inferred*.

## 3. What survives a reset

| Store | Holds | Power-off | `SIN`, watchdog | `WR_ST` | `WRST`, CPU warm | Cleared by | Rating |
|---|---|---|---|---|---|---|---|
| MC EEROM, word 0 bits 15 and 10 | the CPU's byte order and the MC's | kept | kept, and re-read | kept; re-read by the CPU's restart | kept; not re-read | nothing in held software except the flip and `endian` command rewriting it; the stock PROM rewrites little-endian back to big-endian | source of the mode *established*; persistence *inferred*; "kept" across every reset kind follows from it being a separate part, *inferred* |
| Indigo2 PROM environment (93CS56 on the HPC3) | `OSLoader`, `OSLoadFilename`, `SystemPartition`, `AutoLoad` and the rest | kept | kept | kept | kept | a bad checksum or a bad revision byte (the PROM reinitialises to defaults); an interrupted `setenv` leaves a stale checksum; `resetenv` not decoded | layout *established* ([PROM environment](../../software/firmware/ip22/prom-environment.md)); clearing rules *established* and *inferred* as stated there |
| Indy PROM environment (battery RAM behind the DS1386 path) | the same records | kept while the battery lasts | kept | kept | kept | the same checksum rule; battery failure | record table *established*, write path decoded in the IP24 image (one 32-bit store per byte, [../../software/firmware/ip22/prom-environment.md](../../software/firmware/ip22/prom-environment.md)); battery *inferred* |
| Main memory | anything a loaded program left | lost | lost | refresh continues by the specification, so contents are plausibly kept; the stock flip clears `RFE` (section 1) | kept | the PROM re-sizes every bank on each start and may overwrite it | refresh *established*; contents kept *inferred*; whether the PROM clears RAM *unknown* |
| MC and HPC3 registers | CPUCTRL0 and the rest | reset | reset | "most of MC" kept | kept | by the PROM's own set-up | *unknown* which registers `WR_ST` keeps |

Consequences for a selector:

- **The order is the selector.** A build learns its order from `Config.BE`; the EEROM keeps it between boots. No new storage is needed for the
  steady state, and no byte of the PROM environment has to agree with it.
- **A one-shot request ("next boot NT, then return") needs a byte that survives the restart.** The environment has 8 bytes labelled free at offset
  242 inside the checksummed area on the layout this repository reads; nothing held says IRIX or the PROM uses them. A new variable name has no
  home in the PROM's 27-row table. The OS-specific variables the PROM already has (`OSLoadFilename`, `OSLoader`, `SystemPartition`) can name the
  other OS's loader without any new field. *Inferred* from the layout; whether a shipped binary uses those 8 bytes is **unknown**: the IRIX 6.5.7 source (`IP22nvram.h`, the IP22 kernel board code) never names them and its checksum covers all 256 bytes, so a write there needs the checksum byte redone.
- **RAM is not a mailbox** until a run shows the PROM leaves it alone across `WR_ST`.
- A stock PROM put back in the machine undoes the choice: it rewrites little-endian to big-endian at its first reset (and may stall, section 7.1 of
  [reset-byte-order](reset-byte-order.md)). *Established* for the code.

## 4. Blockers and unknowns

"HW" marks what only a hardware run settles. No run is proposed here.

| Unknown or blocker | What would settle it | HW |
|---|---|---|
| `WR_ST` re-reads the EEROM; whether it re-reads the MC's three bits | the MC's reset logic, or a run: set EEROM word 0 little-endian, store `WR_ST`, read `Config.BE` | yes |
| A doubleword PROM read for a little-endian CPU puts the words in the right lanes | the HPC3's logic description, or an instruction fetch by a little-endian CPU | yes |
| R5000, R4600 and R4700 module byte-order bit and whether the MC's EEROM carries it | the R4600 stream layout is held (Product Overview Table 3: `EndBit` at mode bit 8); still needed: the IDT R5000 and R4700 manuals (not held; the VR5000 and RM5271 manuals are), a module schematic, or a dump of the EEROM of an R5000, R4600 or R4700 module | no for a document; yes for a dump |
| Capacity: a part that holds two builds, and whether the board takes it | the board's PROM wiring and the part type (unknown; no shipped tool reprograms it) | no (documents) |
| Whether any little-endian PROM of the source ever ran | SGI-era evidence; none is held (reset-byte-order section 4) | no |
| What an interrupted EEROM write leaves, and the part's write endurance | the part's data sheet (the part number is unknown) | no |
| Whether the PROM clears RAM across `WR_ST`, and which MC registers survive it | the PROM's memory test code (read for the clearing), the MC's reset logic for the registers | the code: no; the registers: yes |
| Whether any shipped binary uses environment offset 242 to 249 | the IRIX 6.5.7 source never names them (`IP22nvram.h` marks them free; the IP22 board code writes by named offset and re-checksums all 256 bytes); only a raw-offset use in a binary is left | no |
| IP22 5.1 Rev B and IP24 5.0 Rev B6 behave like the two images read | read the routine in both (images held) | no |
