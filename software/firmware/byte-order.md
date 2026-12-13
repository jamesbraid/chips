# Byte order in shipped SGI MIPS firmware and tools: what exists and what does not

Does any shipped SGI PROM or IRIX tool support a little-endian MIPS machine, and what can change a machine's byte order? This page
reads 170 PROM images and the IRIX 6.5 and 6.5.30 boot, diagnostic and flash binaries for that question only. Windows NT for MIPS
(little-endian kernel, little-endian ARC firmware) is the reason to ask. Labels follow [AGENTS.md](../../AGENTS.md): established is a
code path or string read in a listing, inferred is a reasoned reading, unknown is not settled. The image totals (170 images, `jr ra`
counts, absence of a pattern) are the result of one scan, described under "Images read"; a pattern that was not found is inferred
absent, not established absent.

## Answer

- **No PROM image we hold is built little-endian.** Every one of the 170 (all board families below) has its instruction words
  encoded big-endian: the count of `jr ra` words (`0x03e00008`) read big-endian is 59 or more in every image (up to several
  thousand) and read little-endian is zero in all of them. The one apparent exception, the Indigo 4.0.1 Rev D image, reads zero in
  both directions because it is a dump with each 16-bit pair of bytes swapped (the reset vector reads `f0 0b 80 00` where the other IP12
  images read `0b f0 00 80`); swapped back it has 753 big-endian `jr ra` words, the same count as the other 256 KiB IP12 image.
  It is not a little-endian build. Established. (For the IP27, IO6 and IP35 images the count is of the unpacked payload.)
- **Three families carry a reset-time test of `Config.BE`, and they do three different things.** The Crimson PROM (IP17) continues
  its start-up on a little-endian CPU, after storing one byte to a board register; the Indigo (IP20), Indigo2 (IP22) and Indy (IP24) PROMs rewrite the CPU-mode EEPROM back to
  big-endian and restart the CPU. The Indigo2 IMPACT, POWER Indigo2, Octane, O2 and every Origin and Fuel PROM never test it.
  Established for each test (listings below); what each does afterwards is as graded below.
- **The IP17 PROM is the only shipped firmware that is aware of running little-endian.** It tests the CPU's byte order 137 times,
  indexes two register-address tables by it, ships `endian` and `e2endian [big|little]` monitor commands, and refuses to load an
  executable of the wrong byte order. Established.
- **The only code that changes a byte-order bit is the IP20/IP22/IP24 flip routine and the IP17 `e2endian` command.** On every
  other MIPS board no shipped software writes the bit; the IP19 CPU PROM source also writes it (EAROM, not a shipped image). On the Origin 200/2000 and Fuel/Origin 300/3000 boards the PROMs carry prompts for the CPU mode word and the IRIX `flash` tool
  prompts for mode-word fields; none of those prompts names an endian field, and where each stores its answer was not traced.
  Detail and grades below.
- **Nothing in any held image is aimed at Windows NT, except the Indigo PROMs' default boot variables** (4.0.5D read, 4.0.5G strings only; below).
- **The IRIX 6.5.7 firmware source goes further than the images.** It has a little-endian IP20 build product, an NT build variant of
  the IP20 PROM, and an Everest CPU PROM that stores a byte-order preference in each IP19 slice's EAROM (IP25: a mode block in the PROM).
  No held image is built from any of the three; the Everest IO4 payloads are not the CPU PROM. See "What the 6.5.7 firmware source adds".

## Per machine: can firmware pick the next reset's byte order, can the PROM run under the other order, did SGI ever run it

Searched as: dual boot, endian flip, little-endian Windows NT, `Config.BE`, mode word. One row per board; each page has the evidence.

| Machine | Next-reset byte order set by firmware? | PROM code under the other order? | Evidence SGI ran it little-endian |
|---|---|---|---|
| Indy, Indigo2 (IP24, IP22), Indigo (IP20) | Yes: write the endian bits of EEROM word 0, then restart the CPU through the MC ([page](../../platforms/ip22/reset-byte-order.md), [dual boot](../../platforms/ip22/dual-boot.md)) | One source builds either way; shipped images are big-endian and flip back | Built and maintained in source (build rules, banner `(LE)`), a 1995 engineer's statement; no shipped little-endian image |
| Origin 200 and 2000 (IP27) | Only by rewriting the mode word at flash `+0x64` and a cold reset ([dual boot](../../platforms/ip27/dual-boot.md), [reset mode bits](../../platforms/ip35/reset-mode-bits.md)) | Not as shipped; a two-order entry template is inferred | None; every table row has the bit set |
| Origin 300 and 3000, Fuel, Tezro (IP35) | Same word at `+0x64`, written by the PROM's raw-entry prompt ([dual boot](../../platforms/ip35/dual-boot.md)) | Not as shipped | None |
| Octane (IP30) | Unknown, no path found ([page](../../platforms/ip30/reset-byte-order.md)) | No: one big-endian build | None; the platform header says little-endian is not addressed |
| O2 (IP32) | No path known: the mode bits come from the module's serial ROM or mode stream and CRIME has no write path ([page](../../platforms/ip32/reset-byte-order.md)) | No | None; CRIME's design notes list removing little-endian support |
| Crimson (IP17) | Yes: the `e2endian` command (this page) | Yes: the only shipped PROM that runs little-endian | Shipped firmware aware of it |

## Images read

| Family | Images | Method |
|---|---|---|
| IP5, IP6, IP12 | 1, 1, 3 (4.0 OPT, 4D1-3.1 Rev C, 4.0.1 Rev C twice and Rev D) | raw flash images, base `0xbfc00000` |
| IP17 | 1 (4.0.3) | raw |
| IP20 | 1 (4.0.5D Rev A) | raw |
| IP22, IP24 | 2, 2 (5.1 Rev B, 5.3 Rev E; 5.0 Rev B6, 5.3 Rev B10) | raw |
| IP26, IP28 | 2, 2 (6.0.1 Rev A; 6.2 Rev A) | raw |
| IP30 | 21 (2.15 to 4.17) | raw |
| IP32 | 18 (2.3 to 4.18) | raw |
| IP27, IO6 | 36 each (4.9/5.3 to 6.156) | promgen64 container unpacked, payload read |
| IP35 | 31 (6.37-test to 6.211) | container unpacked, payload read |
| IO4 | 13 | raw |

The IO4 images were scanned raw, without unpacking, and carry the banner `IO4 PROM Monitor %s (BE)`. Their segmented builds hold
compressed IP19, IP21 and IP25 CPU PROMs, all big-endian; the unpacked payloads are described in
[everest-prom-payloads.md](everest-prom-payloads.md) and were not part of this scan. The IRIX `symmon` boot files for IP19, IP21 and IP25
are the other nearby evidence (below). Images listed
as held in [prom-images.md](../../references/prom-images.md) but not in the published catalogue (an Indy 5.3 dump and an Octane 4.9
image) were not read here.

Method (the scan result behind every count and "none found" on this page): every image was scanned for the encoding direction, for `mfc0`/`mtc0` of Config (CP0 register 16) and the instructions that
follow (a window of 10 to 40 instructions), for `xori ...,0x8400`, and for strings. A pattern search finds only code whose
instructions match the pattern as written, so an absence is inferred; the listings quoted below were produced with the MIPS `objdump` from the toolchain
container and read by hand.

## IP17 (Crimson), PROM 4.0.3: the little-endian path

Reset runs at `0xbfc003c0`: Status, Cause, PageMask and the watch registers are cleared, Config is written with 3 (K0 only; bit 15 is
0 in the value written), read back, and bit 15 (`andi v0,v0,0x8000` at `0xbfc003ec`) is tested. When the bit is **clear**
(little-endian), the PROM stores the byte `1` at `0xbd800007` (`0xbfc003f8` to `0xbfc00408`) and carries on with the normal start-up
at `0xbfc00410`. It does not flip anything. Established. What `0xbd800007` is is unknown: the PROM's two register tables list a
CPU-board register at `0xbd800000` in the big-endian view and at `0xbd800004` in the little-endian view (below), so the offset has the
lane swizzle, but no other code names it. The IP17 PROM reads the word at `0xbd800000` once, at `0xbfc0f968`.

The little-endian awareness is pervasive and read, not guessed:

- `0xbfc11ac8` returns 1 when Config bit 15 is clear (`mfc0; srl 15; andi 1; xori 1`) and is called from 137 sites. Established.
- Two parallel tables of CPU-board and I/O register addresses sit at `0xbfc39960` (big-endian view) and `0xbfc39988`
  (little-endian view), 10 pointers each; the little-endian pointers are the big-endian ones with the byte lane swizzled
  (`xor 3` for byte registers, `+4` for the `0xbd8...` and `0xbd0...` entries, `0xbf200001` becomes `0xbf200002`). An eleventh
  position reads the first entry of the next table (big-endian side) or the separate pair at `0xbfc399b0` (little-endian side,
  `0xb7f40000`), which is why it does not swizzle. Code picks the table
  with `0xbfc11ac8` (for example `0xbfc0c6d0` to `0xbfc0c6fc`). Established for the selection; the meaning of each register is not read.
- The monitor command table (`0xbfc38540` on) has `endian` (handler `0xbfc0c7ac`, prints which order the CPU is in from the strings at
  `0xbfc39d60` and `0xbfc39d68`) and `e2endian` (handler `0xbfc0c7f4`, help text "e2 endian bit: e2endian [big|little]"). With no
  argument `e2endian` reads bit 2 of a byte; with `b` it sets that bit (`ori 0x4`) and with `l` it clears it (`0xbfc0c714`,
  `0xbfc0c760` on). The byte is the entry at offset `0x1c` of the table the byte-order test selects: `0xbfe00000` in the big-endian
  view and `0xbfe00003` in the little-endian view. This is a read-modify-write setter and its only callers are `0xbfc0c870` and
  `0xbfc0c880`, both in the command handler. Established. That the byte is the CPU-board mode EEPROM's endian bit is inferred from the
  command name and the string "e2 endian bit".
- The program loader rejects the wrong order: "not little endian byte order" at `0xbfc38454` and "not big endian byte order" at
  `0xbfc38478`, and a warning "IO3B needed for little endian IO" at `0xbfc39a8c`. The loader tests the file magic against the CPU's
  order and the warning is a read of one byte (call sites read in [the IP17 software page](../../platforms/ip17/prom-software.md)).

So the Crimson PROM is endian-neutral at the level of its own code (it addresses registers through the two tables) and can be
told to restart the other way with `e2endian`. [The IP17 PROM software page](../../platforms/ip17/prom-software.md) reads the
little-endian paths in full: a scan of direct references finds no code that halts or restarts on a little-endian CPU. Whether a boot completes on the real board is still unknown.

## IP20, IP22 and IP24: test, flip, restart

All six images (Indigo 4.0.5D Rev A, Indigo2 5.1 Rev B and 5.3 Rev E, Indy 5.0 Rev B6 and 5.3 Rev B10) start the same way after the
reset vector: write Config with 2 (3 on IP20), read it back, `andi v0,v0,0x8000`, and call the flip routine only when the
bit is **clear**. Established, listings read in all six.

| Image | Config test (`andi`) | Flip routine | `xori ...,0x8400` | EEPROM read, write | Restart store (`sw` of `0x10000` to `0xbfa00000`) | EEPROM register |
|---|---|---|---|---|---|---|
| IP20 4.0.5D Rev A | `0xbfc003e8` | `0xbfc01320` | `0xbfc0132c` | `0xbfc01414`, `0xbfc01490` | `0xbfc01340` | MC `+0x30` |
| IP22 5.1 Rev B | `0xbfc003e8` | `0xbfc019d0` | `0xbfc019dc` | `0xbfc01ac4`, `0xbfc01b40` | `0xbfc019f0` | MC `+0x30` |
| IP22 5.3 Rev E | `0xbfc003e8` | `0xbfc01f00` | `0xbfc01f0c` | `0xbfc01ff4`, `0xbfc02070` | `0xbfc01f20` | MC `+0x34` |
| IP24 5.0 Rev B6 | `0xbfc003e8` | `0xbfc01d60` | `0xbfc01d6c` | `0xbfc01e54`, `0xbfc01ed0` | `0xbfc01d80` | MC `+0x34` |
| IP24 5.3 Rev B10 | `0xbfc003e8` | `0xbfc0a810` | `0xbfc0a81c` | `0xbfc0a904`, `0xbfc0a9d0` | `0xbfc0a830` | MC `+0x34` |

The routine, identical in all five apart from the register offset and the addresses: read EEPROM word 0 (opcode `0xc000`), XOR the
result with `0x8400` (bits 15 and 10), write the word back (enable-write `0x9800`, write `0xa000`, then disable, with a ready poll),
store `0x10000` at `0xbfa00000`, and return to the caller. The PROM bit-bangs the part through the MC register: chip select, shift
out 11 bits, shift in 16. The store of `0x10000` is the restart request of the CPU-mode register at MC offset 0; because it is a
restart the "return" is normally never reached. Established (the sequence), inferred (that the store of `0x10000` is the
CPU-restart-and-reload request, from the string and the structure; see [platforms/ip22/prom-software.md](../../platforms/ip22/prom-software.md)
for the same 5.3 Rev E reading). The two mask bits are settled by the firmware source below: bit 15 selects little-endian and bit 10
big-endian, and [the Indigo2 reset page](../../platforms/ip22/reset-byte-order.md) grounds them in the MC specification.

Callers, searched for `jal` and `j` to each routine across the whole image: the flip routine has exactly one caller, the reset-path
`jal` at `0xbfc003f4` (all five). The word write routine has exactly one caller, the flip routine. The word read routine has one
other caller in IP22 5.3 (`0xbfc0ea14`: reads word 17, shifts it left by 12 and stores it as a configuration value) and one other in
IP24 5.0 (`0xbfc0dd24`) and IP24 5.3 (`0xbfc0e40c`). No other site in any of the five images combines the base `0xbfa0` with
`0x30`/`0x34` or stores `0x10000` to MC offset 0. So the shipped PROMs hold **one** writer of the EEPROM's byte-order bit and one
restart request, both reached only when Config.BE is clear. Established for these five (the 5.1 Rev B listing, 5.0 Rev B6 and 4.0.5D
were read at the routine and the callers; their rest-of-image scans are the pattern search above).

What a little-endian CPU does with these PROMs: the reset-path code up to the test is word-oriented and runs the same either way (the
PROM's own instruction words are encoded big-endian); the flip routine uses word loads and stores only. So the stock behaviour on a
machine that comes up little-endian is a restart into big-endian. That reading is inferred from the code (it XORs `0x8400` into word 0 and stores `0x10000`); nobody ran it.

### The "Big Endian" write to the MC mode register

IP22 5.1 and 5.3, IP24 5.0 and 5.3, IP26 and IP28 contain the same diagnostic helper, with the format string "basic_DMA_setup: set
CPUCTRL0 = %x (Big Endian)". It is a read-modify-write of the MC register at `0xbfa00004`: set bit 1 (the string before it says
"refresh 4 lines"), set or clear bit 14 (the string says "Snoop"), then clear `0x40000` (bit 18) and print the result with "(Big
Endian)". Addresses: IP22 5.1 `0xbfc096a4` (the `and`-mask build), IP22 5.3 `0xbfc0a56c` to `0xbfc0a63c`, IP24 5.0 `0xbfc09bb4`, IP24
5.3 `0xbfc09c74`, IP26 `0xbfc0799c`, IP28 `0xbfc094a0`. The same function is linked into the IRIX 6.5-base `ide.IP22` at
`0xa8486b80` to `0xa8486ca0`. Established (the read-modify-write).

Bit 18 is the MC's little-endian select: the MC chip specification (R4000 project, revision 1.15, section 5.1, page 27) gives `LITTLE` at bit 18, bit 17
reserved, bit 16 warm restart and bit 19 R4000 warm reset, and NetBSD `sgimips/dev/imcreg.h` (`IMC_CPUCTRL0_LITTLE` `0x40000`) agrees. The helper therefore
clears the little-endian select, which matches the "(Big Endian)" label. The public Linux `mc.h` (v5.3) names `0x20000` `SGIMC_CCTRL0_LENDIAN` and `0x40000`
`SGIMC_CCTRL0_WRESETDMEM`; those two names disagree with the specification and NetBSD and are not used here. Established for the bit meaning (specification and a
public driver); the revision basis is the specification's revisions A and B and NetBSD's IP22 and IP24 driver, which share the layout.

### The Indigo's NT-flavoured boot defaults

The Indigo PROM 4.0.5D Rev A contains a table of pointers at `0xbfc45c40` to `0xbfc45c4c` to four default values: two copies of
`scsi()disk(1)rdisk()partition(1)`, `osloader.exe` and `\nt\system\ntoskrnl.exe`. They are in the same order as the four variable
descriptors `SystemPartition`, `OSLoadPartition`, `OSLoader`, `OSLoadFilename` (descriptors at `0xbfc45760`, `0xbfc4578c`,
`0xbfc457b8`, `0xbfc457e4`). The pairing is by order, so inferred; the strings are established. The strings `osloader.exe` and `\nt\system\ntoskrnl.exe` also occur in the Indigo 4.0.5G image (the table was not read there);
no other image scanned contains `ntoskrnl`, `osloader.exe`, `winnt` or `windows nt`. The same PROM builds the ARC system
parameter block (next section). The string "Setting endianness." exists in the image at `0xbfc42bb0`, among the start-up progress lines,
but no code reference to it was found, and the Config.BE test runs before any console output, so the string is not tied to the
test.

## ARC parameter block and vectors in the MIPS PROMs

Searching for the constant `0x53435241` (the ARC signature: `lui 0x5343` and `ori 0x5241` within 40 instructions of each other, or a
data word) finds a builder in: IP20 4.0.5D (`lui` `0xbfc28644`, `ori` `0xbfc2864c`), IP22 5.3 E (`0xbfc376b4`, `0xbfc376c8`), IP24 5.3
B10 (`0xbfc31974`, `0xbfc31988`), IP26 (`0xbfc18894`), IP28 (`0xbfc165e8`), IP30 4.17 (`lui` `0xbfc4e564`, `ori` `0xbfc4e58c`), all 18
IP32 images, IO6, and the IP27 and IP35 payloads (as data words). A first pass that required the two instructions to be adjacent
missed IP22, IP24 and IP30, which interleave other work between them. IP22 5.1, IP24 5.0 and the older IP30 images were not
re-searched with the wide window. Read in full:

- IP20 4.0.5D, `0xbfc28644` on: stores at `0xa0001000` signature, length `0x48`, version `1` (halfword at `+8`), revision `10`
  (halfword at `+0xa`), restart block 0, debug block 0, general-exception vector `0xbfc06ab0`, TLB-miss vector `0xbfc06b84`, then
  the firmware-vector length `0x88`: a 34-slot vector. Established.
- IP22 5.3 E (`0xbfc376ac` to `0xbfc37720`) and IP24 5.3 B10 (`0xbfc3196c` to `0xbfc319e0`), identical in shape: the same `0x48`,
  version 1, revision 10, restart and debug 0, two exception-vector pointers into the PROM (`0x9fc36350`, `0x9fc364a4` in IP22;
  `0x9fc30590`, `0x9fc306e4` in IP24), firmware-vector length `0x8c` (35 slots) with the vector at `0xa0001800`, private-vector
  length `0x34` at `0xa0001c00`, adapter count 0. A `0x34`-byte table is copied to `0xa0001c00` just before. Established.
- IP32 4.18, `0xbfc207d8` on: the same `0x48`, version 1, revision 10, restart and debug 0 and `+0x2c` (adapter count) 0; it
  then copies a `0x8c`-byte (35-slot) vector to `0xa0001800` and a `0x34`-byte table to `0xa0001c00`. Established.
- IP30 4.17: the signature is stored with a doubleword store at `+0x1000` of a base built with `dsll32` (`0xbfc4e594`), next to a
  length value of 144 (`0xbfc4e560`); the rest was not read.

So the MIPS PROMs and the Visual Workstation PROM use the same block layout (below), differing in vector length (34 slots on IP20,
35 on IP22, IP24 and IP32, as on the Visual Workstation) and in the exception-vector fields. All of these are big-endian words on
the MIPS side; a little-endian MIPS client would read them byte swapped. No swapped copy of the signature word (`0x41524353` or
`0x52414353`) was found by a data search of the scanned images; that is inferred absent, and the search does not cover other
layouts.

## IP26 and IP28: no test, constant Config writes

IP26 (POWER Indigo2, R8000) and IP28 (Indigo2 IMPACT, R10000) never read bit 15 of Config in the reset path. IP28 writes Config
with the constant `2` at `0xbfc003cc` and `3` at `0xbfc009f4` (bit 15 is 0 in both), reads Config at `0xbfc00478` (masks bit 13) and at `0xbfc00ad0` (masks bits 18:16) for sizing, and has two read-modify-write helpers that replace only bits 2:0 (`0xbfc1e77c`
sets 3, `0xbfc1e798` sets 2, both masking with `-8`) and a bare `mtc0 a0,$16` wrapper at `0xbfc21e50`. Neither `0xbfc21e50` nor `0xbfc1e798` has a direct `jal` or `j` caller (`0xbfc1e77c` has two, at
`0xbfc00828` and `0xbfc02208`), so they are reached some other way or not at all; unknown.
There is no `xori 0x8400` and no access to MC offset `0x30` or `0x34` in either image. Established for the writes. Where the R10000
gets its mode word on the IP28 is not in the PROM (unknown). IP26 contains no `mtc0` of Config at all (seven reads of register 16
only, in cache-size code).

## IP30 and IP32 (Octane, O2): no test

- IP30 (21 images, 2.15 to 4.17): the reset path writes Config with `2` at `0xbfc0072c` (4.17) and never reads bit 15. Later copies of
  the reset code write Config at `0xbfc30504` and `0xbfc309b4`, and other Config writes sit at `0xbfc17644`, `0xbfc17660`, `0xbfc4b554`
  and `0xbfc4b570`. [The IP30 page](../../platforms/ip30/reset-byte-order.md) reads all of them (in 4.17 and 3.7): the writes replace
  bits 2:0 or store a whole K0 value (2 or 3), none touches bit 15, and the word at `0xbfca5ee8` that an earlier pass listed as a
  Config write is in a data region (its neighbours decode as noise), not code. The same page searches the 6.5.30 kernel, `symmon.IP30`,
  `ide.IP30`, `sash64` and the `flash` tool, with positive controls: none sets or tests byte order, no HEART field is known to
  control it, and the `flash` tool has no mode-word option for this board (the options listed under the Origin family below do not
  apply to IP30). Where the mode word comes from is **unknown**; that page records what was tried and what would settle it. The
  strings `LITTLE`, `BIG` and `ENDIAN` in the PROM (file offset `0x97e68` in 4.17) are the field names the PROM uses when it decodes
  the Bridge control register (`IO_SWP`, `MEM_SWP` and neighbours), not CPU byte order. Established.
- IP32 (18 images, 2.3 to 4.18): the start-up replaces Config bits 2:0 with 3 (`0xbfc0073c` to `0xbfc00750` in 4.18, a
  read-modify-write that keeps bit 15) and no code tests bit 15. The banner says `PROM Monitor (BE)`. Established for the start-up
  write. Other Config writers exist and were read only at these sites: cache-bit read-modify-writes at `0xbfc01b50` (clears bits 12 and
  3) and `0xbfc01c30` (clears bit 12), both keeping bit 15, and bare `mtc0 a0,$16` wrappers at `0xbfc0722c` and `0xbfc0e0f0` whose callers
  were not traced. So "no writer of bit 15 found" here means none that was read, not none in the image.

No writer of the O2 or Octane CPU mode word, and no cold-reset request that could reload a different one, was found in either family's
PROM (inferred absent, subject to the bare Config wrappers above); those two reset paths were not searched exhaustively (CRIME cold-reset and the HEART mode-register reset bits not located in
the code). Unknown whether any shipped software exists that issues them.

## IP27, IO6 and IP35: the word in flash is compared, never tested for endian

The Origin 200/2000 node PROM (IP27, 36 images) and the Fuel/Origin 300/3000 PROM (IP35, 31 images) read a CPU mode word from flash,
write it to Config, read Config back and compare:

- IP27 6.156 payload: `lw` of the word at `0x9000000010000064` (`0xbfc00c80`), `mtc0` to Config (`0xbfc00c84`), `mfc0` back
  (`0xbfc00c8c`), compare bits 15:0 (`andi 0xffff` both sides, `bne` at `0xbfc00c94`), then compare bits 24:16 (`srl 16`,
  `andi 0x1ff`, `beq` at `0xbfc00ccc`). A mismatch stores the progress code `0xb4` (`0xbfc00d04`, again at `0xbfc00d80`) and calls the routine at `0xbfc38fe0`, which
  zeroes the slice's CPU-enable doubleword and returns (read in [reset-mode-bits.md](../../platforms/ip35/reset-mode-bits.md)). Established
  for the compare and the callee; unknown whether the processor stops on silicon.
- IP35 6.210 payload: the same sequence with the word at `0x9000000018000064` (`0xbfc006a8`), `mtc0` at `0xbfc006ac`,
  compare at `0xbfc006bc` and `0xbfc006f4`, failure code `0xb4` stored at `0xbfc00730` and `0xbfc00770`, then a call to `0xbfc50c34` (read in [reset-mode-bits.md](../../platforms/ip35/reset-mode-bits.md)). The word is read at physical `0x18000064`, not
  `0x10000064`. Established. The IP27 4.9 and 5.x PROMs do not write Config at all at reset (their Config reads are the cache-size
  helpers at `0xbfc02ca0` to `0xbfc02ce4`).

The compare includes bit 15, so (if bit 15 of Config cannot be written, inferred) a word with bit 15 clear would fail the
compare on a CPU that came up big-endian; the code does not test or select byte order itself. Whether the silicon makes bit 15 writable is not settled by this code (the write-and-compare cannot
tell); unknown.

**Writers of that word.** (The listing shows only an uncached load from `0x...10000064` / `0x...18000064`; that the location is the
node's flash is the reading other pages give, not something the load shows.) Neither the PROM nor IRIX's `flash` was decoded all the way to the mode-word store, so what follows
is what the images say they do:

- 16 IP27 PROM images (6.57, 6.60, 6.62, 6.64, 6.69, 6.75, 6.80, 6.94 and 6.103 to 6.156) carry an interactive menu that asks for the secondary cache size, CPU and hub frequency,
  machine type, CPU type, then either individual fields (DDR SRAM, tandem mode bit, SysClk divisor, SCClk divisor, SCClk tap,
  outstanding requests) or the prompt "Enter raw MIPS mode bits" (format `[  0x%x] : `, string at payload `0x69538` in 6.156). The
  raw prompt can supply a word with any bit 15 value. The prompt is reached from the `powerflash` command and stores the word unmasked
  at record `+4` (traced in [reset-mode-bits.md](../../platforms/ip35/reset-mode-bits.md); the references go through a global pool, which is why
  the `lui`/`ori` searches missed it).
- 18 IP35 PROM images (6.131 to 6.211) list the command `setmodebits NODE [...]` ("Prgm modebits with values"), the prompt "Enter raw
  mode bits", and name the stored fields `HubModeBits` and `CpuCfg0Reg` to `CpuCfg3Reg`; there is also `verify_modebits`. The
  command table entry is at payload `0x13f9c0`; the table entry carries a small id word, and the handler is found through a separate pointer array (handler
  `0xbfc202a8` in 6.210, traced in [reset-mode-bits.md](../../platforms/ip35/reset-mode-bits.md)).
- 15 IO6 PROMs print the Config word with named fields (the line `<15>    MemEnd` is the bit 15 entry), 28 carry the message "CPU and PROM modebits
  mismatch."; the six IP27 images 4.9 to 5.19 carry a symbol-name table with
  `get_endian`. The strings are established. The routine is located and read in other builds, see "The `get_endian` routine" below; the
  4.9 to 5.19 images themselves were not available to read it in.
- IRIX `/usr/sbin/flash` (6.5.30: identical bytes to `/usr/sbin/flashio`; the 6.5-base copy carries the same "Mode bit setting definitions" text; N32 big-endian) knows four board families
  (`flashio_everest`, `flashio_racer`, `flashio_sn0`, `flashio_sn1`). With `-f` the paths other than the IP30 one (`flashio_racer`, which ignores `-f`) offer an overlay of configuration, prompting for
  CPU type (R10K/R12K or R14K), L2 HSTL mode, SysAD HSTL mode, secondary cache size code, tandem mode, the SysClk-to-cache-clock
  alignment, CPU frequency, cache size, configuration type and machine type, and names the stored values `HubModeBits`, `CpuCfg0Reg` to
  `CpuCfg3Reg`, `CpuSpeed` and `HubSpeed`. Its text says "Mode bit setting definitions may be found in the MIPS R10000 manual".
  None of the prompts is for byte order. `get_config_fields` (`0x100126e0` in the 6.5.30 file) only parses numeric fields from the
  image's own header text (two of them multiplied by one million) into a structure; it does not touch bit 15. The routine that
  composes `HubModeBits` was not read. Established for the prompts and for `get_config_fields`; unknown for the composition.
- `/sbin/nvram` and `lsflash` contain no byte-order, EEPROM or mode-bit strings (strings scan).

## The `get_endian` routine (IP27 and IP35 PROMs)

The IP27 PROM source has a four-instruction leaf routine named `get_endian` that returns 1 when Config bit 15 is clear (little-endian)
and 0 when it is set (the IP27 PROM source (assembly helpers), declared in `libasm.h`). It only reads: `mfc0` Config, shift right 15, mask 1, exclusive-or
with 1, return. Established, rated *software expectation*. It sets, selects and drives nothing, so it is not an agent that loads or changes the
mode bits.

- **The same 24 bytes are in the shipped payloads.** A byte-pattern search finds the routine once in each of the IP27 6.11 payload (`0x1fc04660`),
  the IP27 6.156 payload (`0x1fc045e0`) and the IP35 6.210 and 6.211 payloads (`0x1fc04104`), and at `0x1fc04660` with a symbol of that name and
  size 24 in the unstripped PROM 6.48 executable the source tree carries (the 6.11 and 6.48 addresses agree). Established, *software expectation*.
- **Nothing calls it.** In all four payloads and in the 6.48 executable no `jal` or `j` targets it, no `ori`, `addiu` or `daddiu` forms its
  low address, and the source has no caller. The only 8-byte matches of its address in the 6.48 executable are in its symbol table and debug sections. So it is
  carried as dead code, and no IP27 or IP35 PROM tests the byte order it reports. An indirect call through a computed pointer is not
  excluded by the scan; no data pointer to it was found. Established for the scan, *software expectation*.
- **Not read:** the IP27 4.9 to 5.19 images that carry its name. Whether any of them calls it is **unknown**; the route is to read those
  six images with the same pattern search. The held 6.11 and later builds do not call it.

## IRIX boot and diagnostic binaries

- **`ide.IP22` (6.5-base).** Contains a complete copy of the flip routine of the IP22 5.3 family at `0xa8524590` (`xori a1,v0,0x8400`
  at `0xa852459c`; read word `0xa8524684`; write word `0xa8524750`; restart store `0xa85245a8` to `0xa85245b0`; the same MC `+0x34`
  register). The routine has **no caller** in the image: no `jal`, no pointer in the data section, and no `lui`/`ori` pair forms its
  address. The read routine has one caller at `0xa8503520`. Established for the absence of direct references; unknown whether a command
  reaches it some other way. The image also holds the "eeprom pin signals" test (menu strings at `0xa8560a8c`, `0xa8588b20`) and the
  "Big Endian" CPUCTRL0 helper above.
- **Kernel objects and `symmon`.** IP20, IP22 and IP28 `kernel.o` carry the symbol `set_endianness`; IP22 also `bset_endianness`
  (strings only; the objects have no symbol table readable by the toolchain here, so the functions were not decoded and what they set
  is unknown; the name and the neighbouring `_hpc3_write2` suggest the HPC3 DMA endian bits, inferred). No `xori 0x8400` appears in
  any IP20, IP22, IP26, IP28, IP30, IP32 or IP35 kernel object, `os.a`, `sash`, `symmon` or `ide` (the only hits are `ide.IP22`
  above and noise in data sections). So no IRIX kernel or boot binary we hold writes the CPU-mode EEPROM except through the
  unreferenced `ide.IP22` copy: inferred (a word-pattern search that cannot see a mask built another way, not a full decode).
- **Loaders.** `sash` (the 32-bit `sash.ARCS`), `ide*`, `ideloader`, `symmon.IP27/IP35` and the IO6, IP26, IP27, IP28, IP30, IP32 and
  IP35 PROMs carry "WARNING: file loaded but not executed: opposite endian"; a byte search of `sash64` and `symmon.IP30` finds no such
  string (the earlier list named both). In `ide.IP22` the print site is `0xa84fb270`, reached after a
  successful load when a global flag at `0xa8668a30` is non-zero; the endian comparison and the flag's meaning were not decoded.
  `sash` and `ideloader` also contain `swapendian`. So the shipped loaders know the difference between executables of the two orders
  and refuse the opposite one. The strings are established; the check itself is unread, so what it compares is unknown.
- IP5, IP6 and IP12 PROMs say "inappropriate byte order" on loading (IP6 and IP12); they have no Config register (R2000/R3000) and no
  byte-order test. Established for the strings; the absence of a test is inferred from the pattern scan.

## What the 6.5.7 firmware source adds

Source: the IRIX 6.5.7 tree, the standalone firmware source and the IRIX product build definitions, read at each
site named. Where a held image covers the same code, the sections above read it; the offsets and strings here were checked against the
held IP22 5.3 Rev E, IP24 5.3 Rev B10 and IP28 6.2 Rev A images only where said, and not against the IP20 4.0.5D image, which was not at
hand. Each item is established as what the source says, rated *software expectation*, unless marked.

- **One little-endian product exists in the build rules.** The product definition for a little-endian Indigo (the IRIX product build definitions;
  comments: kernel and standalone tree for every IP20 graphics option) is the only one in the directory that sets the compiler and linker
  byte-order flag; the rest leave it empty. The PROM byte-order build rules turn the flag into an `EL` or `BE` path component, so each standalone
  library has a separate output directory per order. The IP20, IP22, IP26, IP28, IP30 and baseio makefiles all include it. No held image is
  built this way (above), so the product is a capability, not a shipped artefact.
- **The reset-time test is absent from network-boot builds and has an IP20-only second half.** In both the IP20 and IP22 PROM start-up code the Config.BE test and the flip call sit inside a conditional that network-boot builds leave out. A big-endian build
  flips when `BE` is clear (the held images), a little-endian build when it is set. The
  IP20 source then reads the HPC1 endian word (the word at `0x1fb800c0`), and a big-endian build zeroes it if its CPU bit is set while a
  little-endian build sets that bit if it is clear; a comment says no reset is needed afterwards because the MC and the R4000 already
  know. The IP20 little-endian build also adds the HPC-little bit (`0x2000`) to the CPUCTRL1 value that the big-endian build writes as
  `0x1016`, and its initial CPUCTRL0 differs by the MC little-endian select (`0x40000`). This is the source behind the IP20 page's HPC
  and CPUCTRL1 readings (platforms/ip20/prom-software.md); the value `0x1016` matches the image.
- **Three copies of the flip routine, one address difference.** The IP20 and IP22 PROM copies and the standalone library's copy of the serial-EEROM routines all XOR `0x8400` into word 0 and then store the CPUCTRL0 warm-restart bit. The IP20 copy derives the EEROM
  address from the register's big-endian address with bit 2 flipped (MC `+0x30`), the IP22 copy hard-codes `+0x34`, matching the table above.
  The CPUCTRL0 store uses the big-endian address with bit 2 flipped, `0x1fa00000`, in all three. Only the shared-library copy adds a run
  of 20 no-ops, commented as the up-to-2.4 microsecond wait before the read data is valid. The PROM copies' ready wait never gives up and
  flashes the LED instead (IP20 toggles the console-LED bit, IP22 the HPC3 write register's LED bits); the `endian` command's own wait
  gives up after about 20 ms and returns an error.
- **The two bits in word 0.** The `endian` command's file, the byte-order command, defines `0x0400` as the big-endian bit and `0x8000` as the little-endian bit
  and the command clears both before setting one, so the PROM's XOR of `0x8400` is a swap only while exactly one is set. This is the source
  behind the IP22 reset page's word-0 table; the roles themselves are grounded there in the MC specification and the R4000 manual.
- **The `endian` monitor command is debug-only and the shipped images agree.** the byte-order command reads word 0, replaces the two
  bits and writes it back without restarting. It builds only for R4000-class boards that are not Everest, IP30 or IP32, and the IP20 and
  IP22 command tables list it, under a dot-prefixed name, only in debug builds. The IP28 table has no entry, although the IP28 and IP30
  inventories list the file. No `endian -(b|l)` string is in the held IP22, IP24 or IP28 images. Established.
- **The monitor banner tag is a compile-time constant.** The IP20 and IP22 `version` commands print `(BE)` or `(LE)`, and the baseio monitor
  prints `BE` or `LE` followed by the word size, all chosen by the build. Nothing else in those PROM directories branches on the build's byte
  order; the held IP22 and IP24 images print `(BE)`. Established.
- **IP26 and IP28 never try to leave big-endian.** Their start-up sets the HPC3 descriptor-fetch order to big-endian (as the IP22 source also
  does) and the start-up tune sets every audio DMA port big-endian, each with a comment saying so. Neither directory has a Config.BE test or
  an EEROM write.
- **IP27 and baseio set MemEnd to big-endian in the default mode word.** The baseio flash-programming code builds the default R10000 mode
  word with Config bit 15 (MemEnd) set, commented as big-endian, and then prompts for the other fields (the IO6 PROM source's flash command); the IP27
  PROM edits other fields of the stored word and has no byte-order prompt. A routine that prints MemEnd as part of a mode-word dump exists in
  the PROM's configuration-library source (SN0 code). Nothing calls the `get_endian` helper (see the section above), so it reports nothing to any caller.
- **No IP35 PROM source.** The 6.5.7 tree has no IP35 firmware directory, and no PROM source exists in the 6.5.5 tree (it holds the
  kernel and root only). The IP35 bytes are in the images above, not in source.
- **An NT build variant of the IP20 PROM is compiled in by one flag.** The flag changes: a monitor command `nt DISK:PART [d|n]`
  (the PROM's standalone command source) that builds an ARC-style disk path, stores it in `SystemPartition` and `OSLoadPartition`, and sets
  `OSLoadOptions` to `nodebug` or empty; the device tree, where the HPC becomes the parent of Ethernet, SCSI, serial and audio
  (the IP20 PROM source's configuration file); the order of configuration classes and types, with memory last (the ARCS hardware-inventory header,
  the PROM's `hinv` command source), and no memory line in the inventory print; and the alternate NVRAM defaults used when a run-time flag says
  the CPU is little-endian (the PROM's standalone library NVRAM code): `SystemPartition` and `OSLoadPartition` at SCSI disk 1 partition 1, loader
  `osloader.exe`, load file `\nt\system\ntoskrnl.exe`, host id 6. The flag is set by a probe in the PROM's standalone library HPC code (it stores a word
  and looks at the first byte), which also sets or clears the five HPC1 endian bits to match. The flag is defined in the shared library
  (the NVRAM code), not left undefined. No makefile in the tree defines the flag, so which build used it is not shown. Only IP20 code and the shared
  libraries mention it. The public Linux `arch/mips/include/asm/fw/arc/hinv.h` carries the same flag and the same class and type
  reordering (checked in the current tree and in the linux-mips, linux-history and linux-fullhistory trees), so the reordering is public.
  The held IP20 4.0.5D image carries the alternate-defaults table, so it was built with the flag (inferred from the table being compiled
  only under it). Unknown: whether that image has the `nt` command and the memory-last class order; the image was not at hand.
- **Everest CPU PROMs: IP19 stores the order in each slice's EAROM, IP25 in a mode block in the PROM.** On an IP19 board the
  R4000 boot-time mode stream is the first 32 bytes of a serial EAROM, one per CPU slice, and bit 2 of byte 0 is the byte order (1 big). At
  start-up the boot master announces its own EAROM's preference ("Big endian" or "little endian") on the console and the system controller
  display, interrupts the slaves with it (levels 4 and 5), each disagreeing slave rewrites its own EAROM and asks for a reset, and the master
  resets the whole machine (the IP19 PROM source's configuration and slave-start code; the banner prints `LE` or `BE`). A power-on-diagnostic command `big N` writes
  the master's bit and prints the write count (the IP19 PROM source's POD monitor). The IP25 board has no EAROM: the R10000 mode word (bit 15
  memory endian) is linked into the CPU PROM at physical `0x1fc00400`, set for big-endian in every variant in the tree, and the PROM has no
  switch. The shared flip macros (`include/biendian.h`) address PROM strings with the low two address bits flipped when the CPU is
  little-endian, and the UART, NVRAM and MC3 access paths switch with order. This is source only (CPU PROM binaries are not held); the
  shipped IO4 monitor payloads carry the EAROM repair messages, and the 6.5 IP19 and IP25 kernel objects carry no EAROM or byte-order string,
  so nothing in the stock kernel names the bit. The IO4 board's endian register is written from the CPU's order in the same code; the CPU PROM
  stores 1 for big-endian and the IO4 monitor the opposite, so which way round the hardware wants is unsettled. Detail, addresses and grades:
  [the Everest CPU board page](../../platforms/everest/cpu-board.md).

## Visual Workstation PROM 1.1005: a little-endian ARC firmware to copy the shape of

The SGI Visual Workstation 320 and 540 firmware is SGI's own ARC firmware for x86 and Windows NT (loader `arcldr.exe`); it is
little-endian by nature of the machine. These facts are from the pages [boot-path.md](../visws/boot-path.md) and
[firmware.md](../visws/firmware.md) (the 1.1005 image; the older images were not re-read for the byte-level tables) and are
established there unless noted.

- **Parameter block at physical `0x1000`.** The firmware writes it early (the routine at `1.1005@0x1134635`): signature `ARCS`
  (bytes in order, which is `0x53435241` as a little-endian word, the same integer the MIPS PROMs above store), length `0x48`,
  version 1 (word at `0x1008`), revision 10 (word at `0x100a`), restart block at `0x100c` (zero at first, later the address of a
  `0x228`-byte `RSTB` block), debug block `0x1010` zero, `0x1014` and `0x1018` (exception and TLB-miss vectors) not written, the
  firmware vector length `0x8c` at `0x101c` and pointer `0x1200` at `0x1020`, the private vector length `0x3c` at `0x1024` and
  pointer `0x1300` at `0x1028`, adapter count `0` at `0x102c`.
- **Firmware vector, 35 entries at `0x1200`.** `0x8c` bytes copied from a static table; entries 0 to 34 in the standard ARC order
  (Load, Invoke, Execute, Halt, PowerDown, Restart, Reboot, EnterInteractiveMode, reserved, GetPeer, GetChild, GetParent,
  GetConfigurationData, AddChild, DeleteComponent, GetComponent, SaveConfiguration, GetSystemId, GetMemoryDescriptor, reserved,
  GetTime, GetRelativeTime, GetDirectoryEntry, Open, Close, Read, GetReadStatus, Write, Seek, Mount, GetEnvironmentVariable,
  SetEnvironmentVariable, GetFileInformation, SetFileInformation, FlushAllCaches). Entries are stdcall thunks, all returning in
  `EAX`. Slots 8 and 19 are not callable (8 points at data, 19 is zero); there are no slots 35 and 36 (test-Unicode-character and
  display status), and Windows 2000's setup loader guards its display-status call on the vector length. Halt, as shipped, jumps through
  its own vector slot, so it never returns. SaveConfiguration is a no-op returning success. Open, Read, Write and Seek reach a
  20-slot file table with 64-bit positions and FAT, NTFS (read), ISO 9660 and TFTP behind them.
- **Private vector, 15 entries at `0x1300`.** `0x3c` bytes; entry 8 is zero. The last two non-null entries are the PCI configuration
  read and write helpers the firmware's drivers use (`devid, register, value`). The NT 4 and Windows 2000 loaders never call it.
- **Tree.** Nodes of `0x38` bytes: the `0x24`-byte ARC component, then parent, peer, child, one word and a configuration-data
  pointer. Every component the firmware adds is version 1, revision 10; configuration data is a partial resource list (version 0,
  revision 0, device-specific descriptors). The root is class system, type ArcSystem, identifier `SGI-nnn_ARCx86_mp` with nnn 320,
  540, 330 or 530 from the board type. Under the system node the adapter `SGI REV INFO` carries a 256-byte text block (motherboard
  fab and revision, bus speed, Cobalt and I/O generation, bridge, serial I/O and display-engine words) and has children `SYS TYPE`,
  `BOARD REV`, `COBALT`, `COBALT I/O`, `DISPLAY ENGINE` and `ARC PROM` (the last carries flash bytes that include the version
  digits setup compares). The HAL refuses to run without this tree and reads it through these node names.
- **Memory descriptors.** `0x14`-byte blocks (type, base page, page count, magic `0x4b45565e` at `+0x0c`, next at `+0x10`) sorted by
  base page; pages are 4 KiB; types 0 exception block, 1 system block, 2 free, 3 bad, 4 loaded program, 5 firmware temporary, 6
  firmware permanent, plus `0x14` (the firmware's page tables at `0xd00000`) and `0x16` (graphics memory, 4 MiB aligned). `GetMemoryDescriptor(NULL)` returns the head; any other pointer must carry the magic.
  RAM becomes one free descriptor up to 32 MiB and firmware-temporary descriptors above; a fixed list covers low memory.
- **Hand-off.** The firmware builds the boot entry from the ARC variables (`SystemPartition`, `OSLoader`, `OSLoadPartition`,
  `OSLoadFilename`, `OSLoadOptions`), loads a 32-bit PE/COFF image (machine `0x14c`) into free memory, builds name=value argument and
  environment strings, polls its devices once, runs `clts` and `fninit`, sets the stack to `0x61ff0` and calls the entry as
  `(argc, argv, envp)` in flat 32-bit protected mode with its own descriptor tables and page tables live (CR3 `0xd00000`). Nothing
  is quiesced because the firmware never enables interrupts. The loader reads the block fields at `0x100c` to `0x1028` once and
  calls fourteen vector slots (NT 4: GetPeer, GetChild, GetConfigurationData, GetMemoryDescriptor, GetTime, GetRelativeTime, Open,
  Close, Read, GetReadStatus, Write, Seek, GetEnvironmentVariable, plus Restart in setup; Windows 2000 calls the same thirteen and its
  setup adds display status). Nothing in the firmware is specific to NT or Linux.

What this model shows for a MIPS little-endian firmware: the ARC data structures are plain 32-bit little-endian words with no
byte-order-specific fields, so a little-endian MIPS firmware would build the same block at the same offsets and hand the same
signature integer `0x53435241` to the loader; the block layout, the 35-slot vector, the version-1 revision-10 component stamps and the
descriptor shape are the same as the big-endian MIPS PROMs above (IP20, IP32 builders). Inferred (from the two PROMs' identical
fields; no little-endian MIPS ARC firmware is held).

## Open

- What the IP17 PROM's byte written to `0xbd800007` does, and whether the PROM can finish a boot little-endian: needs the IP17
  register map for the CPU board and a run; no image or capture answers it.
- Which command in `ide.IP22` could reach the flip routine, and what `set_endianness` and `bset_endianness` set in the IP20, IP22
  and IP28 kernels: decode the kernel objects.
- Whether the Hub and Bedrock replay the flash mode word at a cold reset (the stores are traced: the raw prompts keep bit 15 as
  typed; see [reset-mode-bits.md](../../platforms/ip35/reset-mode-bits.md)).
- Whether the IP20 4.0.5D image carries the source-only paths above (`nt` command, memory-last class order): read the image for them. The
  Everest case is read from the CPU PROM source; the shipped IO4 payloads are not the CPU PROM, so whether real Everest CPU PROMs carry the same
  paths needs a dump of one ([questions/everest-prom-software.md](../../questions/everest-prom-software.md)).
- Whether any shipped software writes the O2 or Octane CPU mode word or the CRIME or HEART cold-reset bits: not found in the PROMs.
  For the Octane the 6.5.30 kernel, `symmon.IP30`, `ide.IP30` and `sash64` were searched too and have none
  ([the IP30 page](../../platforms/ip30/reset-byte-order.md)); the O2 kernel and diagnostics were not searched.
