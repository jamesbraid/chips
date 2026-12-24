# TIO and TIOCA: what the SHub 1 firmware (Prism) does, and what a model must answer

Question. The Prism runs the SHub 1 PROM, so the TIO class methods in that image decide what a Prism's TIO and TIOCA must answer. The
[SHub 2 page](prom-access.md) covers the other build. Which TIO and TIOCA registers does the SHub 1 PROM touch, in what order, and
which answers does Linux's TIOCA provider then rely on?

**Image and method.** Read: `shub1snprom.bin` of snprom 10.54 (SAL 5.04, sha256 `51ccf9ad...34617`, flat at `0xffa00000`, SAL_B at
`0xffa01000`, SAL global pointer `0xffd98000`). The whole image was analysed and decompiled in Ghidra (IA-64 module, `--sn2-prom
--sal-runtime`), and every address, immediate, mask and store width quoted as established was read in an `ia64-linux-gnu-objdump` listing
of the same bytes. Where only the decompiler shows a value, the entry says so. Nothing was run and no hardware was read. **Not read:**
SAL 4.65 (snprom 10.15) and SAL 4.90 (10.40): those images were not in the workspace. The
[4.65 against 5.04 comparison](../../platforms/sn2/prism.md#sal-465-against-sal-504-ghidra-read-2026-11-22) calls `tio_init`,
`ca_discover` and `tioca_space_to_xtalk` the same code and `tioca_attach` the same up to the closest-node loop; the register rows below
are therefore 5.04 rows, and 4.65 is inferred to match.

**Not re-derived in this repository.** The SHub 1 PROM image named above is held in the reference root as `sn2/snprom-10.54-70399/boot/efi/efi/sgi/snprom/shub1snprom.bin` (sha256 above), but apart from the bridge interrupt address (section 2), the two calls of the node-number method and the header-type and capability-list reads (section 4), no address, offset or immediate taken from it on this page has been re-derived here yet; each is carried over from the original reading. Route: disassemble it flat at `0xffa00000` and compare the cited addresses.

Kernel side: the public linux-sn2 tree (`arch/ia64/sn/pci/tioca_provider.c`, `include/asm/sn/tioca.h`, `tioca_provider.h`,
`pcibus_provider_defs.h`, `addrs.h`, `sn_sal.h`, branch `master-epic-sn2`) and the 2.6.5-7.308 reading on
[the Prism page](../../platforms/sn2/prism.md#tioca-kernel-expectations-265-7308). Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown.

## Quick answers: how the Prism PROM finds and drives a TIO

Names this page answers to: Prism TIO, XG2N TIO, TIOCP and TIOCA corelets, SHub 1 PROM, SAL 5.04, snprom 10.54, "No TIO lboard", "Unable to find host for memless node", "clock is bad", `0x9006_0e80` node id, `0x901c_0000` counter, `0xd000_2010` fence, `0x1_5003_1500` block. Each row gives the answer and the section that holds the derivation. What real TIO silicon returns for any of these is unknown unless a row says otherwise: no TIO specification or capture is held. Ratings are the section's own.

| Question | Answer | Rating | Detail |
|---|---|---|---|
| How is a TIO attached: NUMAlink port or SHub XIO port? | Over NUMAlink. The discovery walk reaches it through a NUMAlink port, reads its identity word (part `0x4422`) and gives it two NUMAlink ports of its own. No path that finds a TIO from an XIO widget scan exists in the image | established (walk); inferred (no XIO path) | [7.1](#71-attachment-over-numalink-established-for-the-prom-not-through-the-shubs-xio-port) |
| How does it get its node number before it has one? | The numbering pass computes the NASID; the PROM writes it to the TIO's node-id register `0x9006_0e80` (14 bits at 45:32, plus 6 bits at 53:48) over the discovery route vector, not by NASID. Later accesses use the NASID | established | [7.2](#72-node-number-where-the-nasid-comes-from-and-the-order-of-the-install-established) |
| Where is the TIO board record created, and what is "No TIO lboard"? | TIO class slot `0x318` (`0xffaad610`), called from the TIO's early-init method, builds a type `0x12` board named "TIO" in a compute node's klconfig memory. `tio_init` prints the message when that lookup finds no board | established | [7.3](#73-the-tio-board-record-and-no-tio-lboard-established), [10](#10-the-host-search-for-a-headless-node-no-tio-lboard-and-unable-to-find-host) |
| What prints "Unable to find host for memless node"? | The host search finds no compute node of the same partition that is not itself headless and whose klconfig already holds a board with the TIO's geoid. A TIO whose `0x901d_0080` bit 58 reads back as written takes this path | established | [10](#10-the-host-search-for-a-headless-node-no-tio-lboard-and-unable-to-find-host) |
| Where is the TIO object flag (object byte `+91` bit 0) cleared? | Not found. The only store to that byte is in the object property setter `0xffa13190` (store at `0xffa13340`); its four direct callers pass property numbers 12 and 21, so the clear comes through an indirect call | unknown | [7.3](#73-the-tio-board-record-and-no-tio-lboard-established) |
| Who writes `agp_dma_addr_extn` (`0xe8`)? | Nothing in the PROM's direct-offset code or in linux-sn2 `arch/` or `include/`. Treat it as plain storage | inferred (negative); unknown (hardware) | [7.5](#75-agp_dma_addr_extn-0xe8-no-writer-in-the-prom-inferred-negative-unknown-who-sets-it) |
| What counts a TIO as an "iochipset" in "Found N objects (X chipsets, Y routers, Z iochipsets)"? | A new entry whose class method (slot `0x190`) answers kind 3. The TIO class is chosen when the identity word reads part `0x4422`; it is added only if its discovery step (the advertisement and the five system-controller identity requests) returns success. A chip reached again over a second port, or with the same kind, rack, bay, slot and slab as an existing entry, is counted once; a TIO and a SHub never merge because their kinds differ | established | [11](#11-what-found-n-objects-x-chipsets-y-routers-z-iochipsets-counts), [object count](../../software/firmware/snprom/numalink-object-count.md) |
| When a TIO fails the lock pair (`0x901d_0180`, `0x901d_0188`), does the PROM drop it and carry on? | The lock itself never drops it: a timed-out acquire is ignored and the step goes on after 1 s (10 s in the advertisement step, which prints "cache_advert: timed out locking"). A TIO that answers none of the vector accesses fails its discovery step, so `discover_object` prints its failure line, the chip is not added and the crawl goes on; the fourth such failure in one crawl fails discovery with "LLP link was up but could not talk to router". The earlier emulator run that silenced the TIO went exactly this way | established (code) | [13](#13-the-0x901d_0188-spin-lock-and-the-timeouts-that-carry-on), [11](#11-what-found-n-objects-x-chipsets-y-routers-z-iochipsets-counts) |
| What must the TIO answer so the PROM never writes `0x9003_8000`? | Nothing makes a counted TIO avoid it. The advertisement step that makes a TIO an iochipset asks the TIO's system controller for its identity over that word link (requests `0x0003`, `0x000e`, `0x0013`, `0x000e`, `0x0009`; later `0x100b`). If the TIO answers the vector reads and the lock pair but nobody answers the link, the unanswered request runs the node-die routine for the local node and halts the boot processor. To keep the PROM off the link the TIO must fail the earlier vector accesses so discovery drops it (the first emulator run: TIO uncounted, boot continues); to be counted, something must reply on the link | established (code) | [word link](word-link-shub1.md#what-silence-does) |
| Is `0x9003_8000` the SHub 2 controller UART layout (tx word, tx status, rx word, rx status)? What does the status helper expect? | Yes: four 8-byte registers `0x80` apart, bit 0 of each status word the only bit tested. The status helper (class slot `0x258`) reads status words `0x9001_0000`/`0x9001_0080` and treats bits 20 and 23 as receive and transmit events. The reply layout is an ordinary framed reply (flag `7e`, header `0x20 \| n`, status 0, arguments, CRC residue `0xf0b8`) | established (layout, access); inferred (bit roles) | [word link](word-link-shub1.md#register-contract), [the reply](word-link-shub1.md#the-reply-the-prom-accepts) |
| What is the `0x5003_15xx` block on a TIO, and does the peer or barrier code visit a TIO? | It is the SHub firmware-word block at `0x1_5003_1500` to `0x1_5003_1580`. No peer wait or barrier treats a TIO as a peer. The only code reaching it at a TIO's NASID is the node-die routine, after a system-controller request to the TIO times out, and it tests none of the words it reads, so any value passes. What real TIO hardware returns is unknown | established (code); unknown (hardware) | [8](#8-the-0x1_5003_15xx-block-at-a-tios-nasid-the-node-die-routine-not-a-peer) |
| How are corelets 0 to 2 discovered, and what does an absent one return? | A 4-byte read (`ld4.acq`) at offset 0 of `NASID << 38 \| n * 0x1000_0000`; the part is bits 27:12 (`0xe000` and `0xe010` TIOCP, `0xe020` TIOCA; the three constants are loaded at `0xffaaeb5c`, `0xffaaeb60` and `0xffaaeb66`, the read is `ld4.acq` at `0xffaaef86`, the stride `0x1000_0000` at `0xffaaeb96`, all re-read in the listing); the manufacturer (bits 11:1, `0x24`) and revision (31:28) are not tested by `tio_init`. Nothing matches part 0 or `0xffff`, so a model returns 0. What hardware returns for a missing chiplet is unknown | established (PROM); unknown (hardware) | [3](#3-corelet-probing-and-the-0xe020-test-established) |
| Does a TIOCA's 4-byte ID read have to match its 8-byte ID word? | Yes in the low 32 bits: the PROM reads the same word at both widths (`revision << 28 \| 0xe020 << 12 \| 0x24 << 1`) | established (both reads); inferred (they must agree) | [3](#3-corelet-probing-and-the-0xe020-test-established) |
| What is `0xd000_2010`, and who writes the fence value 0? | `TIO_NI1_LLP_RESET_EN`, the second NUMAlink port's LLP warm-reset enable. The TIO fence method (class slot `0x1f0`, `0xffa63670`) stores 0 (fence) or 1 (open) to `0xd000_0010 + 0x2000 p` for each port, called from `intcon_pttn_erect_reset_fences` (`0xffa51200`) from the partition set-up in `main_three`. Two stores per TIO, no read-back | established (access, name); inferred (meaning) | [14](#14-erecting-partition-fences-with-a-tio-on-the-ring) |
| What does "clock is bad" test? | After the PROM writes a value `T` to every node's counter `0x901c_0000`, 5 microseconds later it reads each counter and tests `T < value`. An odd (TIO) NASID that fails only prints; an even NASID is marked bad. A model needs a counter that advances after the store | established | [15.1](#151-the-clock-check-and-clock-is-bad-established-harmless), [counter page](rtc.md) |
| What are the rate and enable of `0x901c_0000`? | Rate 20 MHz (50 ns), enable bit 0 of `0x9006_0700` (the PROM stores `0x1_0000_0041`); neither measured. The PROM only needs the counter to move forward within 5 microseconds | inferred | [counter page](rtc.md) |
| What does Linux read first from a TIO and its bridges on a Prism? | Nothing by a register walk: it takes widgets and buses from SAL; its first direct reads are the TIO node-id word (`0x9006_0e80`, revision bits 31:28), the TIOCA and TIOCP bridge registers, and the SHub clock | established | [Linux MMIO](../../software/linux/prism-linux-mmio.md) |

## Addressing (established)

- Every TIO register access through the wrappers is one 8-byte uncached load (`0xffa0e5a0`: `ld8` then `mf.a`) or store (`0xffa0e640`: `st8` then `mf.a`) with
  `psr.i` and `psr.dt` cleared (`rsm 0x24000`, so physical-mode access). Read and write wrappers `0xffa0bd20` and `0xffa0c560` take a route word first. Zero means the direct
  access; non-zero takes the vector path (`0xffa0cec0`), not read here.
- Register offsets in the PROM's immediates and tables carry bit 38 (`0x40_0000_0000`) as a marker for the TIO local block. The accessor
  strips it. The address is `0x8000_0008_0000_0000 | NASID << 38 | offset` (`0xffa0bd20` listing: `xor` of bit 38, `or` of
  `0x8000000800000000`). `0x8_0000_0000` is Linux's SHub 1 `GLOBAL_MMR_OFFSET`, so a TIO register `0x9006_0e80` is Linux
  `GLOBAL_MMR_ADDR(nasid, 0x9006_0e80)`. Offsets without bit 38 and with bit 32 set (`0x1_xxxx_xxxx`) take
  `0x8000_0008_0000_0000 | NASID << 38 | offset`; offsets with neither get `+ 0x180_0000` added. The second form is the SHub's. The
  `+ 0x180_0000` twins in immediates such as `0x40_9186_0000` and `0x40_b180_8880` sit on the dead branch of the same inlined macro and are
  never reached with bit 38 set (listing `0xffa985e0` to `0xffa986a0`).
- Corelet n of a TIO is at `0x8000_0000_0000_0000 | NASID << 38 | n << 28` (tio_init advances by `0x1000_0000`; `0xffaaeb96`). Its identification word at offset 0 is read with a **4-byte** `ld4.acq` (section 3), not through the 8-byte accessor.
- The chip identification word is read through the SHub-style form `0x8000_0009_0000_0000 | NASID << 38` (offset `0x1_0000_0000`;
  `0xffa0f8c0`, `movl 0x100000000`): part in bits 27:12 (stored as a 16-bit value), revision in 31:28.

## TIO class (established)

Four class tables hang off the array at `0xffbd8a18`: `0xffbd7c18` (name "SHub", accept part `0x4363`), `0xffbd7f98`, `0xffbd8318` and
`0xffbd8698`. The fourth is the TIO: name method `0xffa97cc0` returns "TIO", accept `0xffa97ce0` returns true for part `0x4422` only
(`mov r14=17442`). The class selector `0xffa0f7e0` calls each class's accept with the part and revision of the node record. Slot numbers
match the SHub 2 build for every slot used below. Slot entries, as `slot` `address`:

`0x28` early init `0xffad01e0` - `0x30` late init `0xffad05b0` - `0x108` node number `0xffa97fe0` - `0x120` chipset early init `0xffa98170` -
`0x140` `0xffa98b60` - `0x148` `0xffa98ca0` - `0x168` and `0x170` read and write of `0x901d0080` `0xffa97d10`, `0xffa98fa0` - `0x1b8` `0xffa614e0` -
`0x1d8` routing tables `0xffa620a0` - `0x228` `0xffa90430` - `0x288` `0xffa94570` - `0x298` chip info `0xffa946b0` - `0x2a8` `0xffa329f0` -
`0x2e0` `0xffaade10` - `0x2e8` corelet discovery `0xffaadef0` - `0x2f8` `0xffa1efd0` - `0x308` `0xffa7bff0` - `0x318` `0xffaad610`.
Slots `0x18` and `0x308` are empty returns. The 5.04 image prints "Initializing headless node" and "Late initialization of headless node" from
slots `0x28` and `0x30` as the SHub 2 image does.

## 1. Identity and TIO_NODE_ID (established)

- **Identity word** (`0xffa0f8c0`, the node-record builder): one 8-byte read at the SHub-style offset `0x1_0000_0000` (above). Part (bits
  27:12) selects the class; revision (31:28) is kept in the node record. A TIO answers `0x4422`.
- **TIO_NODE_ID, `0x9006_0e80`, writer** = slot `0x108`, `0xffa97fe0`, called directly from the routing-table install `0xffa620a0` at
  `0xffa62bfc`, after slot `0x1b8`. One read-modify-write: a single read (call at `0xffa9803c`) into a stack temporary, both field edits on that
  temporary, and a single write (call at `0xffa9812c`). Bits 45:32 take the node's NASID (`dep.z` 32 width 14, mask `0xffffc000ffffffff`); bits 53:48 take
  `2^bitlen(arg >> 9)` (`dep.z` 48 width 6, mask `0xffc0ffffffffffff`), the value of a doubling loop at `0xffa980b0` that shifts the argument right
  one bit and doubles a counter starting at 1 until the argument is 0 (so 1 for an argument below 512). Bits 47:46 and 31:0 are never changed.
- Readers of `0x9006_0e80`: the TIOCA attach (`0xffb61186` onward) takes the revision from bits 31:28; slot `0x120` reads bits 53:48 back; slot `0x138` (`0xffa98b06`), `0xffaae546` and `0xffb477a6` also read it.

## 2. Route rows, ITTE and error-interrupt rows, early-init stores

All 8-byte accesses, local-block offsets as above. SHub 1 and SHub 2 match for the sets below, checked by listing.

**Route install** (slot `0x1d8`, `0xffa620a0`), per network port n = 0 and 1, then shared: `0xd002_4000 + 0x2000 n + 8 i` and `0xd002_4800 + 0x2000 n + 8 i`
(256 entries each, read-compare-write, bit 63 set on the value); `0xd002_5000 + 0x2000 n` := 0; `0xd003_0490 + 0x200 n` bit 0 set when a port flag is
set; `0xd003_0520 + 0x200 n` bits 15:8 := `0xc0` (`mov r14=49152`) when the first argument is 0; then `0xd002_0000 + 8 i`, `0xd002_0800 + 8 i`,
`0xd002_1000` := 0; slot `0x1b8` (`0xffa614e0`): `0xd000_0020 + 0x2000 n` bits 9:0 := `0x190` (`and -1024`, `or 400`), and `0xd003_0500`, `0xd003_04b0`
and `0xd003_04c0` (+ `0x200 n`) with the low nibble of each 16-bit lane cleared (`and -16`, `-983041`, `0xfffffff0ffffffff`, `0xfff0ffffffffffff`);
then the node-number write (section 1). The per-port tail (`0xd002_5000`, `0xd003_0520`, `0xd003_0490`) is a loop at `0xffa62c20` entered from
`0xffa626cc`; the exact order of the last two inside the loop is not separated here. What the registers mean is inferred, as on the SHub 2 page.

**Early init, slot `0x28` (`0xffad01e0`), in order:**

1. Slot `0x120` (`0xffa98170`): `0x9006_0700` := `0x1_0000_0041` through slot `0x140` (args 2 and 50: `(50/10 - 1) * 16 | 1 << 32 | 1`; `0xffa98bf0`);
   `0x901c_0000` := 0; builds two node bit vectors from the node table and the 6-bit value read back from `0x9006_0e80`, then writes the first
   vector's four words to `0x9006_0000 + 0x80 i`, `0xb000_8880 + 8 i`, `0x9006_0800 + 0x80 i` and the second's to `0x9006_0280 + 0x80 i`,
   `0xb000_88a0 + 8 i`, `0x9006_0a00 + 0x80 i`, i = 0 to 3. The vector contents are inferred (presence masks), the addresses and the
   loop of four are established.
2. Slot `0x2f8` (`0xffa1efd0`): node object set-up, no TIO register access. Slot `0x2a8` (`0xffa329f0`): table A (82 stores) then table B
   (9 stores), then the interrupt target (below).
3. Slot `0x308`: empty. A progress call (`0xffa13190`, arguments 21 and 1): no TIO register.
4. `0xffa0afd0`: read `0x901d_0080` (slot `0x168`), clear then set bit 58, write it back (slot `0x170`). The SHub 2 image has the same step (`0xff4e02cc` calls `0xff419090`).
5. Slot `0x168` read of `0x901d_0080`, clear then set bits 57 and 40 (masks `0xfdffffffffffffff`, `0xfffffeffffffffff`; or `0x200000000000000`,
   `0x10000000000`), slot `0x170` write. So the word ends with bits 58, 57 and 40 set (read-modify-write each time). Early init is not the only writer of this word: slots `0x168` and `0x170` are also called from `0xffa1a6d0` (bit 56), `0xffa47870` (`0xffa47f00`, `0xffa47b66`, `0xffa48146`), `0xffa5b5d0`, `0xffa60550`, `0xffa637b0` and `0xffacc6e0` (bits 40 and 57). Which of them run for a TIO node was not traced (unknown); a model should keep the register as plain read/write storage.
6. Slot `0x18`: empty. Slot `0x288` (`0xffa94570`): finds the PROM-side object, no TIO register. Slot `0x318` (`0xffaad610`): creates the
   klconfig-style board record (type `0x12` per the SHub 2 page). Slot `0x2e0`: sets flag 2 when slot `0x2d8` returns less than 1.

**Tables A and B** (data at `0xffbdd0c8`, 82 pairs, and `0xffbdd5f0`, 9 pairs; each pair is offset with bit 38 set, then an 8-byte value): the offset
sets and values are identical to the SHub 2 build's first and second tables (checked against the lists on the SHub 2 page: same 29 all-ones
offsets, same 52 zero offsets, same 9 zero offsets; `0xd004_0208` appears twice). Store order, which the SHub 2 page lists grouped by value:
`0x9001_0008`, `0x9001_0088`, `0x9007_1000`, `0xb000_0008`, `0xb000_0018`, `0xb000_0020`, `0xb000_2008`, `0xb000_2020`, `0xb000_2040`, `0xb000_2048`, `0xb000_4008`,
`0xb000_4020`, `0xb000_4060`, `0xb000_4068`, `0xb000_4040`, `0xb000_4048`, `0xb000_6008`, `0xb000_6020`, `0xb000_6060`, `0xb000_6068`, `0xb000_6040`, `0xb000_6048`, `0xb000_8008`,
`0xb000_8020`, `0xb000_8060`, `0xb000_8040`, `0xb000_8050`, `0xb000_8048`, `0xb000_8058`, `0xb000_a008`, `0xb000_a020`, `0xb000_a060`, `0xb000_a068`, `0xb000_b008`, `0xb000_b018`,
`0xb000_b020`, `0xb000_e008`, `0xb000_e018`, `0xb000_e020`, `0x9007_1380`, `0xd004_0008`, `0xd004_0028`, `0xd004_0060`, `0xd004_0208`, `0xd004_0218`, `0xd004_0208`, `0xd004_0228`,
`0xd004_0238`, `0xd004_0260`, `0xd004_0270`, `0xd004_0130`, `0xd004_0140`, `0xd004_0150`, `0xd004_0508`, `0xd004_0518`, `0xd004_0528`, `0xd004_0538`, `0xd004_0560`, `0xd004_0570`,
`0xd004_0580`, `0xd004_0590`, `0xd004_0160`, `0xd000_0048`, `0xd004_0608`, `0xd004_0618`, `0xd004_0628`, `0xd004_0638`, `0xd004_0660`, `0xd004_0670`, `0xd004_0680`, `0xd004_0690`,
`0xd004_0170`, `0xd000_2048`, `0x9007_1900`, `0x9005_0588`, `0x9005_0508`, `0x9005_0600`, `0x9005_0280`, `0x9005_0300`, `0x9005_0380`, `0x9005_0400`, `0x9007_1100`; table B
follows: `0xd004_0540`, `0xd004_0550`, `0xd004_0640`, `0xd004_0650`, `0xd004_0240`, `0xd004_0250`, `0xd004_0040`, `0xb000_0028`, `0x9005_0480` (all zero). The writer is
`0xffae3f50` (offset, value pairs until a zero offset). Three more offset lists (`0xffbdeed8`, `0xffbdf2a8`, `0xffbdf628`, 20, 19 and 17 entries) sit with
the error handlers; the last carries the values `0x17f83ff` (to `0x9005_0588` and `0x9005_0508`), 8 (to `0x9001_0008`, `0x9001_0088`) and 0. Their
consumers were not traced.

**ITTE** (`0xb000_8800 + 8 i`, i = 0 to 6, and `0xb000_8838`): the PROM writes them, as the SHub 2 image does (its writer is at `0xff5930ac` to `0xff59314c`, entry 7 at
`0xff593496`, `0xff593736`, `0xff593876`, `0xff594066`, `0xff594326`). The PIO big-window map `0xffb74640` (descriptor `0xffc4ac20`, in the bus operations table at `0xffc2b978`) picks a free
window record of the node's seven 1 GiB records, then stores to `0xb000_8800 + 8 idx` the value `0x1_0000 | (width << 12) | ((xtalk_addr >> 30) & 0xff)`
(`mov r14=65536`, `dep.z 12,2`, `extr.u 30,8`; the field is 2 bits wide, bits 13:12, and "width" is our name for it) and reads it back (`0xffb74acc`). Entry 7 (`0xb000_8838`) covers a window that starts at or above
`0x2_0000_0000` and ends at or below `0x10_0000_0000`; its value is `0x1_0000 | width << 12` (store at `0xffb74d70`, read-back at `0xffb74dbc`). Unmap, `0xffb74ec0`
(descriptor `0xffc4ac30`), decrements the descriptor's reference count (`+56`) and, only when it reaches zero, writes the whole entry as 0 (`mov r41=r0` at `0xffb75096`, store at `0xffb750ac`); the `and -2`
at `0xffb750c6` clears bit 0 of the PROM's own descriptor field at `+60`, not a hardware bit. `0xffb75340` is the constructor: it zeroes all eight entries (a loop over 0 to 6, then `0xb000_8838` at `0xffb7562c`).
`0xffb49230` reads entries (hub-device info). The windows are the PROM's own PIO maps, for example the three 1 GiB memory windows `tioca_bus_fixup` takes
(section 4). The hardware use of an ITTE entry is as inferred on the SHub 2 page. Grade: established (access), inferred (meaning).

**Error and interrupt rows** (8-byte, all as on the SHub 2 page unless noted):

- Slot `0x2a8` target (`0xffa32b40`): `0x9000_0480` := `vector << 52 | pid << 4` (vector `0x36`), `0x9000_0300` := target NASID, `0x9000_0500` := `0xd`.
- Slot `0x228` (`0xffa90430`), when bit 5 of the node object's flags word (`+0x50`) is clear (otherwise it calls `0xffa8e290` and returns): read-modify-write of `0x901d_0100`
  (the address comes from slot `0x270`, `0xffa90d80`; `& 0x83ffffffffffffff | 0x1c00000000000000`: bits 62:58 cleared, bits 60:58 set); when the cpuid[2] signature is not
  `0xaeeeeeee8badbeef`, `0x9003_8180` := 0 (slot `0x260` with argument 3: `0x9003_8000 + (3 << 7)`); then `0x9000_0980` := `pid << 4 | 0xe9 << 52`, `0x9000_0a00` := 0, `0x9001_0008` := `0x90_0000`,
  `0x9001_0088` := `0x90_0000`. The SHub 2 image has the same slot (`0xff4a5010`) with the same `0x901d_0100` read-modify-write and cpuid test.
- `tio_eint_init` (`0xffb75660`, caller through descriptor `0xffc4ac70`, not traced): allocates vector `0x36`, then `0x9001_0008` := `0x90_0000`,
  `0x9000_0480` := `pid fields << 4 | 0x36 << 52`, `0x9000_0500` := **1** (the early-init store above is `0xd`). It is a later rewrite of the same
  three registers. `tio_intr_init` (`0xffb78ee0`): for compute node c writes TIO `c | 1` (the constant carries bit 38, so NASID bit 0 is set)
  `0x9000_0300` := a target value and `0x9000_0980` := `(pid) << 4 | 0xe9 << 52`.
- `0x9001_0000`/`0x9001_0080` reads in `0xffa32cb0` and `0xffa32d30` (pending status `& 0xd`) and `0x9001_0008` write-back as on the SHub 2 page.
- **TIO interrupt slots** (`tio_intr_alloc` `0xffb79bb0` via `tio_intr_reg_manage` `0xffb79030`, decompiler reading checked against the listing): the TIO has eight
  slots, i = 0 to 7. For each the PROM reads `0x9000_1080 + 0x100 i` (target: bits 63:50 NASID, bits 19:4 the 16-bit pid) and `0x9000_1800 + 0x80 i` (non-zero means
  in use). An in-use slot with the same target is shared (a count at node object `+0xc50 + 4 i` is incremented). Otherwise the lowest free slot gets
  `0x9000_1080 + 0x100 i` := `NASID << 50 | pid << 4` and `0x9000_1800 + 0x80 i` := 1. The address it returns for a bridge to write to is the TIO register `0x9000_1000 +
  0x100 i` (in the TIO's `NASID << 40` coretalk form, with bit 38 set for chiplet 1: `0xffb79626` to `0xffb7968c` ORs `1 << 38`, `NASID << 40` and `0x40_9000_1000 + (i << 8)`, the same form as the
  [SHub 2 image](bridge-interrupts-prom.md#the-address-one-slot-of-the-tios-own-interrupt-block-established)). Free on release: `0x9000_1800 + 0x80 i` := 0, then `0x9000_1080 + 0x100 i` := 0. This is the four-immediate set the SHub 2 10.11
  image had. Grade: established (offsets, widths, field positions), inferred (that a write to `0x9000_1000 + 0x100 i` raises the interrupt; the vector comes from the written data, as in the
  kernel's `vector << 56` destination form).

## 3. Corelet probing and the `0xe020` test (established)

Late init (`0xffad05b0`) calls slot `0x2e8` (`0xffaadef0`) unless flag 2 is set; that runs `tio_init` (`0xffaaeb10`, wrapper `0xffaaf110`):

1. Looks up the TIO lboard of the NASID; with none it prints "tio_init: No TIO lboard for NASID" and returns.
2. `0xffaae050`: read-modify-write `0xb000_6100` (bit 12 clear) and, when the slot letter is not `b`, `0xb000_8100` (bit 61 clear) as on the SHub 2 page.
3. The slot letter is `0xffac0420`'s result (L1 request `0x13`, [section 7.4](#74-l1-request-0x0013-for-a-tio-nasid-established-path-unknown-transport-and-address)). Its value is r8, 16 bits.
   **Corelet identification word (established, objdump listing).** For corelet n = 0 to 2 the PROM reads **4 bytes**, not 8: `ld4.acq r58=[r14]` at `0xffaaef86` (bundle
   `0xffaaef80`, slot +6) with r14 = `0x8000_0000_0000_0000 | NASID << 38 | n * 0x1000_0000`, offset 0 of the window; the loop adds `0x1000_0000` per corelet (`movl r43=0x10000000`,
   `0xffaaeb96`; the add at `0xffaaedac`). The `ld8.acq` in slot +0 of the same bundle (`0xffaaef80`, and the second at `0xffaaef90`) only reloads the window pointer from the stack frame
   (`[sp+16]`, stored at `0xffaaed40`); it is not a device access. The load is unguarded: no safe-read wrapper, no handler, in the caller's processor state (a Prism run showed `psr.dt` 0 and `psr.i` 1 there; model behaviour, not hardware).
   The word is masked with `0x0fff_f000` (`movl r45=0xffff000`, `0xffaaeb46`; `and` at `0xffaaef96`) and shifted down 12 (`extr.u 12,20`, `0xffaaefa6`), giving the part; revision 31:28
   and bits 11:0 are discarded. It is printed ("corelet_discover: lbrd = 0x%x, type = 0x%x, base = 0x%lx", `0xffbb67e8`) before any compare. The compares test **the part only**:
   `0xe000` (57344) or `0xe010` (57360) is a TIOCP (`0xffaaefcc`, `0xffaaefd0`), `0xe020` (57376) a TIOCA (`0xffaaf096`); there is no manufacturer, revision or `0xce00` test in this routine.
   A TIOCP is attached when the slot value is one of `0x5e 0x6a 0x6c 0x2b 0x66 0x6b 0x7b 0x300 0x500 0x600 0x700 0x800 0xd00` (the predicates built at `0xffaaebd0` to `0xffaaed2c`, branches at
   `0xffaaf000` to `0xffaaf02c`; the set the SHub 2 page gives); the TIOCA is attached only when it is `l` (108), `^` (94) or `b` (98) (`0xffaaf0a0`, `0xffaaf0ac`; `0xffaaf0fc` calls `ca_discover`).
   A part that matches neither falls to the next corelet (`0xffaaeda0`).
   **Layout of the word, and which fields each reader tests (established).** The 32-bit word is the crosstalk widget ID layout (IRIX source, the widget-ID masks and the `XWIDGET_PART_NUM`, `_REV_NUM` and `_MFG_NUM` extractors): bits 31:28 revision, bits 27:12 part number, bits 11:1 manufacturer (the "source id" of the match registry below), bit 0 not part of any field mask. For a TIOCA the PROM expects revision `r` (read from the chip, 1 for revision A), part `0xe020` and manufacturer `0x24`, so the word is `r << 28 | 0xe020 << 12 | 0x24 << 1`; TIOCP parts `0xe000` and `0xe010` carry the same manufacturer. Reader by reader: `tio_init` (this routine) tests the part alone and drops revision and bits 11:0; the widget-id scan and the match registry (table below) test manufacturer and part and never the revision; the TIOCA register-dump path tests part `0xe020` and manufacturer `0x24` on the 8-byte word. Bit 0 is tested by none; its value on hardware is unknown (the model returns 0), and a read would settle it.
   **Corelet 3.** The word at `0x8000_0008_b000_be18 | NASID << 38` is read with the 8-byte accessor `0xffa0e5a0` (`ld8`, `mf.a`, `psr.i` and `psr.dt` cleared; call at `0xffaaee4c`)
   and must equal `0xf` as a whole 64-bit value (`cmp.eq 15`, `0xffaaee50`); otherwise corelet 3 is skipped. Linux names the same register `TIO_ICE_PMI_TX_DYN_CREDIT_STAT_CB3` and calls
   credit count (bits 3:0) equal to `0xf` `bitstream_loaded` (`arch/ia64/sn/kernel/tiocx.c`, `include/asm/sn/tiocx.h`, linux-sn2); that it means "FPGA port present" is inferred. Then the CX port set-up
   `0xffa80580` runs; non-zero prints "CX PORT init failed. nasid 0x%x. rv= %d". On success the PROM reads **8 bytes** at corelet 3's window offset 0 (plain `ld8` at `0xffaaeed6`, the value is
   only printed with the corelet index, "corelet_discover: corelet_idx=%d, corelet_type=0x%x") and builds the CX record (`0xffaae7f0`).
   **Absent corelet.** Part `0xffff` (word `0xffffffff`) and part 0 (word 0) both match nothing in `tio_init` or in the registry below, so either id word makes the loop move on. A model returns 0 for an
   absent corelet: it is also what the widget scan stores as corelet 3's id when its FPGA test fails (`0xffb49cd6`), though no listing shows the PROM treating 0 as a "no widget" marker (inferred). The
   `0xb000_be18` word is a separate register: all-ones there would pass the scan's `& 0xf` test (row 11 of section 6), so it must not read all-ones either. What hardware returns for an absent corelet, and whether the
   SAL machine-check path would recover a refused access, is unknown; a bus error on this load is not handled by the routine.
4. `ca_discover` (`0xffaf23f0`): needs a `KLSTRUCT_TIOCA` (type `0x33`) record under the lboard; a record whose revision byte (+3) is below 2 prints "Ignoring probe of rev
   1 CA bus due to PV 908609" and the TIOCA is not probed. It then reads the PCI vendor and device IDs of function 0 straight through the corelet
   window (`0xffaf2310`: `window | 0x101_0000 | func << 8 | reg`, 2-byte reads, `0xffaf20e0` safe read), builds a VGA klconfig record (type 53) when the vendor is not
   `0xffff`, and stores the IDs in it.

**Who reads a corelet's identification word, and how wide (established, objdump listing; the SHub 2 10.54 column was read in the same way). SHub 2 forms the address as `NASID << (40 - V)`, as the [SHub 2 page](prom-access.md) says, not `NASID << 38`.**

| Reader | SHub 1 5.04 | SHub 2 10.54 | Width | What is tested |
|---|---|---|---|---|
| `tio_init`, corelets 0 to 2 | `0xffaaef86` | `0xff4cc146` | 4 bytes, `ld4.acq` | part 27:12 only (`0xe000`, `0xe010`, `0xe020`) |
| widget-id scan, corelets 0 to 2, same window offsets | `0xffb49be6`, `0xffb49c30`, `0xffb49c70` in `0xffb49a60` (node loop `0xffb49e40`, call at `0xffb4a00c`) | `0xff56ce30`, `0xff56ced0`, `0xff56cf80` in `0xff56cc50` (call at `0xff56d48c`) | 4 bytes, `ld4.acq` | mfg 11:1, revision 31:28, part 27:12, then the match registry |
| widget-id scan, corelet 3 | after the `0xb000_be18` test (`and 15`, `0xffb49cc6`; `0xffb49d90` runs the CX set-up), `ld8.acq` of `0x8000_0000_3000_0000 \| NASID << 38` at `0xffb49dd0`; a failed test stores id 0 (`0xffb49cd6`) | `ld8.acq` at `0xff56d2a0`, window base + `0x3000_0000`; `and 15` at `0xff56d0c6`, a failed test stores 0 at `0xff56d0d6` | 8 bytes | as above |
| klconfig component builder, a TIOCA (through `ca_discover`) and corelet 3; not a TIOCP | `ld8 r35=[r32]` at `0xffaae580` in `0xffaae490` (via `0xffaae7f0` and `0xffaae6a0`, called by `ca_discover` at `0xffaf242c`, and by `tio_init` for corelet 3 at `0xffaaef4c`; a TIOCP goes to `0xffaae1f0` at `0xffaaf04c`, whose own body has no id load, callees not traced) | `ld8 r32=[r32]` at `0xff4cb3f0` in `0xff4cb310` (via `0xff4cb810`) | 8 bytes, plain `ld8` | part only: `0xe020` gives record type `0x33`, anything else `0x34`; the record's revision byte comes from the TIO's `0x9006_0e80`, not from the corelet |
| TIOCA register dump (error path of `tioca_pci_init`, `0xffb7b23c`; also `0xffb26bbc`) | `ld8` at `0xffb24426` in `0xffb243c0` (strings "CA registers (hex offset in []) at 0x%lx", "ca_id [000]") | `ld8` at `0xff548d16` in `0xff548cb0` (call at `0xff59c75c`), same part and mfg tests | 8 bytes | part `0xe020` and mfg `(word >> 1) & 0x7ff` = `0x24`, else prints "ca_id doesn't look like a tio CA part" |

The match registry (data at `0xffc2b258`, 16-byte entries of `source id << 32 | part` and a descriptor, found by `0xffb69c10`, which compares both words and never the revision; terminator `0xffffffff` at
`0xffc2b2c8`): `0x24/0xe020` TIOCA (`tioca_attach` `0xffb60ea0`), `0x01/0xce00` TIOCE (`0xffb64160`), `0x24/0xe000` and `0x24/0xe010` TIOCP (`0xffb47420`), `0x00/0xd100` (`0xffb45e40`), `0x24/0xd102` and
`0x24/0xd112` PIC (`0xffb6d740`). An id word of 0 or `0xffffffff` matches no entry. The TIOCA's offset-0 word is therefore read at both 4 and 8 bytes: the model must return the same low 32 bits
(`revision << 28 | 0xe020 << 12 | 0x24 << 1`; bit 0 is not tested) for both. Linux never reads corelets 0 to 2: it takes the ids from `hdi_xwidget_info` in the hub device record (filled by SAL call `0x0200_0055`, `arch/ia64/sn/kernel/io_init.c`; inferred that these are the scan's words). The only Linux read of a window's id is `tiocx_reload`
(`arch/ia64/sn/kernel/tiocx.c`, linux-sn2), an 8-byte `*(volatile u64 *)` load at `TIO_SWIN_BASE(nasid, 3) + 0` (`TIOCX_CORELET` 3, window `w << 28`, `include/asm/sn/addrs.h`), then `part = (id & 0x0ffff000) >> 12`;
`TIOCA_PART_NUM`/`TIOCA_MFGR_NUM` (`include/asm/sn/tioca.h`) are defined and not used by any code in that tree, and every TIOCA register the kernel reads goes through `__sn_readq_relaxed`
(`pci/tioca_provider.c`, `include/asm/sn/tioca_provider.h`). Not read: whether a TIOCA register other than offset 0 is ever read at 4 bytes (none was found; the config-window reads are 2-byte).

## 4. TIOCA set-up by the PROM, register by register (established; roles from the kernel header)

Offsets are from the TIOCA register block, which is the corelet window (above); names from Linux `struct tioca` ([TIOCA registers](../tioca/registers.md)).
The PROM maps `0x248` bytes of the window through the corelet's map method (`0xffb60ee6`, size `0x248`), and uses ordinary uncached pointer
loads and stores, 8 bytes wide.

**`tioca_attach` (`0xffb60ea0`)**, called from the TIOCA's bus-record builder:

| Order | Offset | Access | Value | Grade |
|---|---|---|---|---|
| 1 | `0x58` `int_status_alias`, `0x68` `mult_error_alias` | W | all ones | established |
| 2 | `0x70` `first_error`, `0x90` `crm_ct_error_detail_1`, `0x98` `crm_ct_error_detail_2` | W | 0 | established |
| 2b | `0x88` `crm_pkterr_type_alias` := all ones; `0xa0` `crm_tnumto`, `0xa8` `gart_err`, `0xb0` `pcierr_type`, `0xb8` `pcierr_addr` := 0; `0x90` and `0x98` := 0 again (`0xffb61160` to `0xffb611d0`) | W | as listed | established |
| 3 | TIO `0x9007_1a00` | W | 0 (`0xffb60fa6`, `0xffb60fdc`) | established |
| 4 | corelet window `+0x2_0028 + 0x40 i`, i = 0 to 127 (so `0x2_0000` to `0x2_1fff`) | W | `0xdeadbeefbeefdead` (`0xffb26280`, called after the closest node is chosen) | established |
| 5 | `+0x3_0000 .. +0x3_1fff`: 64 iterations at stride `0x80`, two four-word groups each (128 groups of `0x40`); `+0x2_0000 .. +0x2_3fff`: 128 iterations, 256 groups; and `0x2_0030 + 0x40 i` := 0, i = 0 to 127 | W | words `0xdeadbeefbeef0000 + 0x100 n + w` (n the iteration, w the word index 0 to 7 across the pair) | established (access), inferred (a RAM init) |
| 6 | `0x08` `control1` | RMW | `& ~0x7f` (clears bits 6:0, including FW enable) | established |
| 7 | `0x10` `control2` | RMW | `& 0xffe000fffc00ffff \| 0x1ff << 40` (clear bits 25:16 `pci_max_retry`; clear the 13-bit `crm_tnumto_period` field, bits 52:40, then OR in `0x1ff << 40`); when the revision is 1 or 2 (`(6 >> rev) & 1`, rev from `0x9006_0e80`) also clear bits 35:34 (GART prefetch enables) | established |

Step 4 and 5 are the TIOCA's internal arrays; the kernel never touches `0x2_0000` or `0x3_0000`; a model needs them writable (8 bytes) or
accepts and discards them. The order inside the function is `1, 2, 3` first (`0xffb60f90` to `0xffb60fdc`), then `2b` (`0xffb61160` to `0xffb611d0`), then `4, 5`, then `6, 7` (`0xffb61426` to `0xffb614f0`).

**Error interrupt init (`tioca_error_intr_init`, `0xffb7d510`)**: allocates vector 53 (`0x35`) through the bridge provider table's allocator (slot `+0x28`),
then `0x48` `err_int_dest_addr` := `vector << 56 | xtalk address`, and `0x78` `int_mask` := `0xffff_ffff_ffdf_c01e` (a bit set masks; bits 0, 5 to 13 and 21
stay unmasked). The interrupt allocator `tioca_intr_alloc` (`0xffb7cf30`) stores the same form to `0x38` `inta_dest_addr` (line A) or `0x40` `intb_dest_addr` (line B; `0xffb7d230`) and edits `0x78`. Those two destination stores and the `0x48` one are TIOCA rows too (row 15).

**PCI function probing (`tioca_pci_init`, `0xffb7a680`)**, one pass per function (one for revision 1, up to eight when function 0 is multifunction):
config address `window | 0x101_0000 | func << 8 | reg` (bus 0; `0xffb7b520`); a read through `tioca_pio_safe` (`0xffb7e9b0`):

- `0x78` `int_mask` bit 0 set for the duration (restored after), `0xb0` `pcierr_type` := 0, `0x58` `int_status_alias` := 1.
- Revision 1 or 2: TIO `0xb000_8100` bits 17:12 := 1 around accesses whose address low 28 bits are in `0x300_0000..0x301_0000` (the TIOCA I/O window, not
  config space; the SHub 2 page's wording "configuration access" read the window as config), restored after.
- After the access `0x50` `int_status` bit 0 is tested. If set: `0xb0` `& 0x3ff_0000_0000_00` (bits 49:40) must equal `0x8000_0000_0000` (master abort, bit 47) or the PROM
  prints "unexpected ca_pcierr_type" and goes on; then `0xb0` := 0, `0x58` := 1, `0xb8` := 0 and the read value is forced to all ones. An absent function therefore
  tolerates either a master abort with `int_status[0]` set, or a plain `0xffff` read with no error.
- A vendor ID of `0xffff` is skipped; 0 prints "bogus vendor id" and a debug dump.
- The PROM reads the header type (configuration offset `0x0e`) with a direct 1-byte load and tests bit 7 for a multifunction device (`adds r14=14` at `0xffb7a896`, `ld1.acq` at `0xffb7a8b0`), and walks the capability list with 1-byte loads from offset `0x34` (`0xffb7ada0` to `0xffb7ae20`; established, listing). `tioca_pci_init` itself writes no interrupt line (`0x3c`; the constant 60 does not occur in its listing), but the PROM's generic PCI code does (**established**, listing). `0xffb3ede0` reads the interrupt pin (offset `0x3d`, 1 byte) through the bus object's methods and, when it is nonzero, writes 1 byte to `0x3c`: the word at `+20` of the interrupt record that the bus object's method at `+0x58` returns (`irq_irq` in Linux's `struct sn_irq_info` layout; inferred), or 255 when it returns none. `0xffb2c2e0` calls it for each device record of a bus, and the walk `0xffb2c370` does so for the TIOCA bus list (node list `+0x90`, loop at `0xffb2caa0` to `0xffb2cb3c`). That walk is called from the handlers of SAL calls `0x0200_0055` (at `0xffb1f0cc`) and `0x0200_005f` (at `0xffb1f78c`; jump table `0xffba52a0`); the conditions on those two paths were not read. A model's TIOCA-side configuration space must accept the byte write.

Then BAR sizing and placement (writes `0xffffffff`, reads the size, writes the assigned address; pools memory `0xc0000` size `0x40000`, memory `0x100000` size
`0xfff00000`, I/O `0x1000` size `0xefff`), the expansion ROM likewise, command register (offset 4) := 7 and status (offset 6) := 0 when every BAR fit.
An AGP capability (id 2, config offset from the capability list) goes to `tioca_agp_func_init` (`0xffb7b250`): if the card's AGP status has bits 3 and 1 set (AGP 3.0 and
8x; `& 10 == 10`), `0x08` `control1` := `(cal << 7) | (control1 & ~0x3c0)` where cal is status bits 12:10 (7 becomes 0), the AGP command register at capability +8 :=
`0x7d00_6322`, and when status bit 17 is set a 16-bit 0 is written at capability offset `+0x20` (`0xffb7b4f0` to `0xffb7b510`). Otherwise the bus stays in PCI mode (`0xffb7b3xx` message). The PROM clears control1 bit 6 (FW) in that RMW; the kernel
sets it back later.

**`tioca_bus_fixup` (`0xffb7d700`)**: no TIOCA register access. It maps the three memory windows (PCI `0x100000..0x3fffffff`, `0x40000000..0x7fffffff`,
`0x80000000..0xbfffffff`) and the 64 KiB I/O and 1 MiB legacy-memory windows through the PIO allocator (`0xffb3cca0`), which can reach the ITTE writes of section 2
for windows above 256 MiB of widget space. That these maps do reach `0xffb74640` was not traced (inferred). `tioca_space_to_xtalk` (`0xffb7de00`) is the 4.65
function read earlier.

## 5. The bus record behind SAL `0x0200_0056` (`SN_SAL_IOIF_GET_PCIBUS_INFO`)

(Established unless marked.) The call stores a pointer to the PROM's own TIOCA object through the out pointer and returns 0, or 1 when the lookup fails
(dispatcher `0xffb1f300`, lookup `0xffb2a140`: it compares the call's first argument with `record+0xc` and its second with `record+8`). The numbers
that lookup compares come from `pci_bus_mapping` (`0xffb2aff0`, caller `0xffb2d50c`): it builds a sorted list of every bus (`0xffb29920`, `pcibus_insert`
`0xffb29730`: PIC and TIOCP on node list `+0x88`, TIOCA on `+0x90`, TIOCE on `+0x98`) and, for each TIOCA, calls `ca_pci_bus_map_create` (`0xffb2a620`).
That function sets the persistent numbers:

- **Value** = a module term + a table term. The module term is the module's first-seen index times 16 (`0xffb6a690`; zero on a single-module system).
  The table term for slot letter `l` is `L[slab][2]` with the table at `0xffc2b7e4` (slab 1 gives 5, slab 2 gives 6); for other letters it is the row for that
  letter in the table at `0xffc2b2d8` (row stride 17 words) plus `slab * 4`.
- **Segment or bus.** When the PROM global at `[[0x1000040] + 0x40] + 0x10` (not a node field) is zero the value goes to the bus word (`record+8`) and the segment (`record+0xc`) is 0; otherwise the segment
  word gets the value and the bus word is 0. The flag starts at 1 (segment mode) and drops to 0 only for a kernel that asks for it: [section 7.6](#76-segment-mode-or-bus-mode-established-mechanism-one-hop-not-traced). The 2019 Prism logs list `0006:00` with the boot VGA, which fits segment mode with
  an `l` slot in slab 2 (inferred; the kernel logs do not name the slab).

The other fields of the record (the PROM's object; Linux's `struct tioca_common` is `0x48` bytes and its first `0x38` match): ASIC type 4 (`+0x00`), corelet number (`+0x04`, the xid),
legacy I/O base and legacy memory base (`+0x10`, `+0x18`, from `pciio_bus_fixup` / `tioca_bus_fixup`; the values come from the PIO allocator, not traced), TIOCA register
base (`+0x20`; `0x8000_0000_0000_0000`-form window address, section 3), widget info pointer (`+0x28`, the corelet record), TIO revision (`+0x30`, bits 31:28 of `0x9006_0e80`) and
closest NASID (`+0x34`; the nearest node with memory: `0xffb60ea0` loops over the node table, calls the distance function `0xffa0b210` and keeps the smallest positive value).
Revision and closest NASID sit where Linux's `struct tioca_common` expects `ca_rev` and `ca_closest_nasid`.

## 6. What a model must answer

### To reach the `Shell>` prompt (software contract, not a boot)

| # | Row | Needed answer | Grade |
|---|---|---|---|
| 1 | TIO identity word, `GLOBAL(N, 0x1_0000_0000)` | 8-byte read, bits 27:12 `0x4422`, bits 31:28 a revision (the PROM brackets revisions 1 and 2; Linux's PV910244 flush workaround applies to revision 1 only; a model wanting 3 or more avoids them) | established (access), established (`0x4422`), unknown (real revision) |
| 2 | `0x9006_0e80` | read/write 64 bits; PROM sets bits 45:32 and 53:48 in one read-modify-write ([section 1](#1-identity-and-tio_node_id-established)); bits 31:28 = the revision in row 1 | established |
| 3 | route and tables of section 2: `0xd002_4000/4800/5000/0000/0800/1000`, `0xd000_0020`, `0xd003_0490/0500/04b0/04c0/0520` | plain 8-byte storage | established (access) |
| 3a | `0xd000_0010` and `0xd000_2010` (`TIO_NI0_LLP_RESET_EN`, `TIO_NI1_LLP_RESET_EN`) | 8-byte read/write storage; the reset value is unknown (a model reading 1 before the first store is a hypothesis, nothing in the PROM needs it); the partition-fence step stores 0 or 1 to each, once, never read back ([section 14](#14-erecting-partition-fences-with-a-tio-on-the-ring)). Without them the PROM stops at "Erecting partition fences" | established (access), unknown (reset) |
| 4 | `0x9006_0700`, `0x901c_0000` (a clock counter: it must advance after a store, [section 15.1](#151-the-clock-check-and-clock-is-bad-established-harmless)), `0x901d_0080` (bits 58, 57, 40 set by the PROM; read back), `0x9006_0000/0280/0800/0a00 + 0x80 i`, `0xb000_8880/88a0 + 8 i` | plain storage, except `0x901c_0000` | established |
| 5 | tables A and B (91 stores) | accepted; no read-back seen | established (access) |
| 6 | `0x9000_0300/0480/0500/0980/0a00`, `0x9001_0000/0008/0080/0088` | writes accepted; the two status reads return 0 | established (access), inferred (0) |
| 7 | `0x9006_0f00`, `0x901d_0100`, `0x9003_8180` | `0x9006_0f00` readable; `0x901d_0100` read/write (bits 62:58 cleared then 60:58 set by the PROM, bits 15:8 returned by the chip-info method); `0x9003_8180` accepts a store of 0 | established (access), unknown (values) |
| 8 | ITTE `0xb000_8800..8838` | eight read/write words, the PROM writes `0x1_0000 \| widget << 12 \| addr[37:30]` and reads back | established (access), inferred (meaning) |
| 9 | `0xb000_6100` bit 12, `0xb000_8100` bit 61 (and bits 17:12 for rev 1 and 2) | read/write storage | established |
| 10 | corelet windows `NASID << 38 \| n << 28`, n = 0 to 2, offset 0 | read as **4 bytes** by `tio_init` and the widget scan, and as 8 bytes by the klconfig builder (a TIOCA, corelet 3), the corelet 3 reads and the TIOCA dump (section 3 table): low 32 bits = `revision << 28 \| part << 12 \| mfg << 1`; a TIOCA answers part `0xe020`, mfg `0x24`; an absent corelet answers 0 (any value with part not `0xe000 0xe010 0xe020` is harmless to `tio_init`; the widget scan also needs mfg/part to match no registry entry) | established (code), unknown (hardware) |
| 11 | `0xb000_be18` (8-byte read, address `0x8000_0008_b000_be18 \| NASID << 38`) | `tio_init` tests the whole word `== 0xf`; the widget scan tests `word & 0xf == 0xf`; any other value skips the CX path. Leave 0 unless a CX bitstream is modelled (all-ones would pass the scan's test). Linux calls this credit count `== 0xf` `bitstream_loaded`; that it means an FPGA port exists is inferred | established (access), inferred (meaning) |
| 12 | TIOCA only when the L1 slot letter is `l`, `^` or `b` and the klconfig TIOCA record's revision byte is 2 or more | otherwise "ignoring board type" and no TIOCA | established |
| 13 | TIOCA block, offsets `0x08 0x10 0x50 0x58 0x68 0x70 0x78 0x88 0x90 0x98 0xa0 0xa8 0xb0 0xb8`, window `+0x2_0000..+0x3_ffff` | read/write 8-byte storage (0x50 reads bit 0 for an error) | established |
| 14 | TIOCA config window `base + 0x101_0000 + func << 8 + reg` | PCI function 0 (and further functions when multifunction): vendor ID read as 2 bytes by `ca_discover` (`tioca_pci_init` reads the vendor and device word as 4 bytes, section 15.3); absent function: `0xffff` (with or without `int_status[0]` and `pcierr_type` bit 47) | established |
| 15 | TIOCA `0x38 0x40 0x48 0x78` (`0x38`/`0x40` from `tioca_intr_alloc`, `0x48`/`0x78` from the error-interrupt init) | stores accepted | established |
| 15a | TIO interrupt slots `0x9000_1080 + 0x100 i`, `0x9000_1800 + 0x80 i`, i = 0 to 7 (reads at all eight on every allocation; zero reads mean free) and trigger `0x9000_1000 + 0x100 i` | 8-byte read/write storage; a write to the trigger register is what a bridge's interrupt address targets | established (access), inferred (trigger) |
| 16 | I/O window `base + 0x300_0000` | reads and writes through `tioca_pio_safe` with the rev 1 or 2 `0xb000_8100` bracket | established |
| 17 | port blocks `0xd000_0000 + 0x2000 n`, n = 0, 1: `+0x00`, `+0x48`, `+0x1040 + 0x10 i` | a linked port reads 9 in bits 3:0 of `+0x00` and non-zero bits 22:16 in the four `+0x1040` words; `+0x48` bit 35 clears when written 0 ([section 9](#9-tio_port_status-what-a-tios-two-numalink-ports-must-answer)) | established (access), inferred (meaning) |
| 18 | `0x901d_0000`, lock pair `0x901d_0180` (release) and `0x901d_0188` (status) | `0x901d_0000` read/write; status bit 0 reads 0 when free ([section 13](#13-the-0x901d_0188-spin-lock-and-the-timeouts-that-carry-on)) | established (access), unknown (hardware) |
| 19 | word link `0x9003_8000`, `8080`, `8100`, `8180` | needed for the PROM to count the TIO: the identity requests must be answered ([word-link page](word-link-shub1.md#register-contract)) | established (code) |

What does not appear on any row (no store or load found in the functions read): `0xe8` `agp_dma_addr_extn`, `0xe0` `pci_dma_addr_extn`, `0x28` and `0x200` (the GART), `0x30`
(`gfx_detach`). The kernel sets the GART ones. Nothing in the PROM or in Linux sets `0xe8` ([section 7.5](#75-agp_dma_addr_extn-0xe8-no-writer-in-the-prom-inferred-negative-unknown-who-sets-it)); who does is unknown.

### For Linux's TIOCA provider (`tioca_bus_fixup` and `tioca_gart_init`)

Each Linux access with the PROM state it needs:

| Linux access | PROM state it needs | Grade |
|---|---|---|
| SAL `0x0200_0056` (segment, bus) returns 0 and the record | section 5; ASIC type 4 at `+0`; segment/bus numbers present | established |
| SAL revision at least `0x0406` (`is_shub1() && sn_sal_rev() < 0x0406` in linux-sn2) | SAL 5.04 is above it | established |
| `kmemdup` of the record, `ioremap(REGION_OFFSET(base), ..)` | the record's `+0x20` base is the corelet window address, usable with the uncached attribute added | established (access), inferred (value form) |
| `nasid_to_cnodeid(closest_nasid)`; `pci_find_bus(segment, bus)` must exist | PROM's closest-node loop gave a valid compute NASID; PCI scan found the bus (SAL `0x0200_0057` and PCI config SAL; the PCI config route is not read here) | established (Linux), unknown (PCI config route) |
| `control1` `|= 1 << 42` | register readable and writable; PROM left bits 6:0 clear | established |
| `control2` clear bits 33:32 then write 2 into that two-bit field; clear 35:34 | readable and writable; PROM left bits 25:16 clear and the `crm_tnumto_period` field (52:40) at `0x1ff` | established |
| `int_status_alias` and `mult_error_alias` := `1 << 4` (bit 4, GART fetch error) | write accepted (write-one-to-clear is inferred, not read) | established (access) |
| `int_mask` clear bit 4 | `int_mask` at `0xffff_ffff_ffdf_c01e` after the PROM, so bit 4 is set (masked) and the RMW clears it | established (PROM value), established (clear) |
| `gart_aperature` := `0x8020_0007` (2 GiB, 16 KiB pages) | accepts it; the PROM never wrote the register | established (access) |
| `gart_ptr_table` := `SH1_TIO_PHYS_TO_DMA(paddr) \| 1` (NASID `<< 40`) | accepts it and later fetches 8-byte GART entries from that address | established (access), inferred (fetch) |
| revision A flush (`control2` bit 36, read back) | revision from the record's `+0x30` (the `0x9006_0e80` revision) | established |
| `request_irq(SGI_TIOCA_ERROR = 0x35)`; handler calls SAL `0x0200_0051` | the PROM's `err_int_dest_addr` (`0x48`) holds vector `0x35`; delivery path unknown | established (PROM write), unknown (delivery) |
| AGP aperture reads `agp_dma_addr_extn` (`0xe8`) in the 48-bit DMA path | the PROM never writes it; Linux reads it back | unknown |

## 7. How a Prism TIO is found, numbered, given a board record and an L1 answer (objdump read, 2026-11-22)

Same image and method as above (flat `shub1snprom.bin`, SAL 5.04; every address, immediate and branch below was read in an `ia64-linux-gnu-objdump` listing of the flat image at
`0xffa00000`; the data tables were read from the bytes). Nothing was run. Class slot numbers are offsets into the class tables listed under "TIO class". A "record" is the PROM's node record (the 16-bit NASID at `+0`,
the part at `+2`, the revision byte at `+4`, the route word at `+24`, the class pointer at `+32`); an "object" is the 72-byte entry the discovery code keeps for one record.

### 7.1 Attachment: over NUMAlink (established for the PROM), not through the SHub's XIO port

- **Discovery is a NUMAlink walk.** `intcon_run_discover` (`0xffa47870`, the "Discovering node interconnect" step, progress code 28 at `0xffa1b0c6`, call at `0xffa1b0dc`) calls the walker `0xffa47290` (call at `0xffa47aac`), which records the local chipset and then loops over every object it has
  found. For each it asks the object's class for its NUMAlink port count (class slot `0x188`, `0xffa47640`: SHub 2 at `0xffa5d5b0`, both router classes 8 at `0xffa642a0` and `0xffa66f70`, TIO 2 at `0xffa61240`), and for each port whose record flag
  (port byte `+3`, bit 0) is set it calls `discover_object` (`0xffa45780`, call at `0xffa477cc`). `discover_object` follows the port with a route vector (the path word; the message "Max vector length 16 exceeded on path" is at `0xffa458d0`).
  The end message is "Found %d objects (%d chipsets, %d routers, %d iochipsets) in %ld usec" (`0xffa47780`).
- **What tells a TIO from a SHub or a router.** Two reads, both through the vector path. (1) The identity word at offset `0x1_0000_0000` (`0xffa46b6c` calls `0xffa0bd20` with the route word; the same word the local node builder reads, section 1): bits 27:12 are the part and
  `0xffa0f7e0` runs each class's accept method over it: SHub `0x4363` (`0xffa959a0`), NL3 router `0x3017` (`0xffa948d0`, name "NL3router"), NL4 router `0x239` (`0xffa949e0`, "NL4router"), TIO `0x4422` (`0xffa97ce0`). (2) The class then answers what kind of
  object it is through slot `0x190`: SHub 1 (chipset), routers 2, TIO 3 (I/O chipset; `0xffa5d5c0`, `0xffa642b0`, `0xffa66f80`, `0xffa61250`). `intcon_add_object` (our name; `0xffa450e0`) stores that kind in the object at `+90` (call at `0xffa453dc`) and counts it into the three
  totals the end message prints (object `+24`, `+28`, `+32`, indexed by kind at `0xffa45410` to `0xffa45420`). A TIO is therefore an "iochipset" found at the far end of a NUMAlink port, with two NUMAlink ports of its own whose status the class reads at `0xd000_0048 + 0x2000 n`
  (slot `0x1a8`, `0xffa61270`; slot `0x1b0`, `0xffa61330`, calls `0xffa60710` for n = 0 and 1; that function clears bit 35 of `0xd000_0048 + 0x2000 n` with a write when it is set, `0xffa607ec`, then checks that the low nibble of `0xd000_0000` is 9, so the register is software-clearable).
- **Negative result for the XIO port.** The node-record builder `0xffa0f8c0` has fourteen call sites (an independent review opened all of them): eleven pass route 0, `0xffaee15c` effectively passes 0, and two pass a route word: `0xffa46d4c` in the discovery path above, and `0xffb0998c`, which pops the route from the POD argument stack (a vector debug command).
  The identify function `0xffa46a50` also has indirect callers at `0xffb09aec` (POD) and `0xffa5cecc`, which sits inside `0xffa5c910`, a function nothing in the image references. No path that finds a TIO from a SHub XIO widget scan was found, and nothing else matches part `0x4422`; the TIO class has no XIO-type method (its corelets are read in the TIO's own `nasid << 38` window, section 3).
  Grade: established (the NUMAlink discovery path, the two reads, the class kind); inferred (that nothing attaches a TIO over XIO, because the SHub class's own I/O-widget code was not walked); unknown (what the real SHub XIO port carries in a Prism, which is hardware).

### 7.2 Node number: where the NASID comes from and the order of the install (established)

- **Source.** The NASID written to the TIO is the 16-bit word at record `+0` (object `+48`). It is not read from the TIO. A freshly discovered record starts with the local node's NASID as a placeholder (established: `0xffa0dcf0` at `0xffa4597c`, stored at `0xffa459a0`). `intcon_assign_numbers` (`0xffa4d3a0`, entered through a padding bundle at `0xffa4d390`; boot progress code 29 "Assigning and distributing nasids, routes, etc.", call at `0xffa1b26c`; failure code `0x8b` "Nasid assignment failed")
  then rewrites it for every object whose flag byte `+91` bit 0 is set: `(old - base) / granule` through the integer divide `0xffa149c0` (call at `0xffa4d97c`), stored back at `0xffa4d990`; objects that are not routers also get the number copied to `+94` and a bit set in a presence bitmap (`0xffa4d9c0` to `0xffa4da16`).
  Base starts at 0 (`0xffa4d3c0`) and granule at 2 (`0xffa4d3d6`). The granule is shifted right by 1 before this loop (`0xffa4d7bc`, `0xffa4d7d6`), so the divisor at `0xffa4d97c` defaults to 1 (code reading only, not run). The environment variables `NASIDOffset` and `NASIDStride` (read at `0xffa4e9dc` to `0xffa4ea8c`) can override base and stride, and `RtrRoutes` also exists; so a default Prism keeps the discovery-time numbers unless those are set, and what those are is not decoded (unknown).
  Two helpers finish the pass: `0xffa4efa0` starts from `0xffa4f1a0`'s result (call at `0xffa4f05c`) and takes the maximum with the non-router NASIDs (with a width term from object `+109`); assign stores them at `0xffa4e430` (second output, `sp+18`) and `0xffa4e446` (first output, `sp+16`) and hands them to the distribution step as its two arguments.
  `tio_intr_init` (section 2) forms the TIO's NASID as the compute NASID with bit 0 set, and the L1 code below treats an odd NASID as a TIO (`0xffac0440`), so odd NASIDs for TIOs is what the code expects (established); that the numbering pass produces them is not shown here.
- **Order.** The distribution function `0xffa5b5d0` ("Distributing routing tables", call at `0xffa1b2ac`) calls the class's route-install method (slot `0x1d8`, loaded at `0xffa5bf30`) for each object. For the TIO that is `0xffa620a0` (it prints "Set up %s: index %d, %I, nasid %d" at `0xffa622fc`), which (1) copies the record (the copy's NASID is overwritten with the local NASID at `0xffa62286`, so the NASID written to the TIO is the numbering pass's, not that copy's), (2) writes the per-port route
  rows and the `0xd002_0000` rows, then `0xd002_1000` := 0 (`0xffa62bac`), (3) calls slot `0x1b8` (`0xffa614e0`, `0xffa62bcc`), (4) calls slot `0x108` (`0xffa97fe0`, `0xffa62bfc`) with the record, the record's NASID and the maximum NASID limit (`0xffa4efa0`'s result reaches `0xffa97fe0` as its fourth argument; its third is the other limit and is unused).
  The `0xd002_1000` store and steps (3) and (4) (the block at `0xffa62b70`) run only when bit 0 of record byte `+43` is clear (`0xffa62b3c` branches to it); that bit is set by TIO slot `0x1c8` (`0xffa61cc0`) and its SHub twin (`0xffa5e450`) after a port bring-up. Its meaning is inferred: the node already carries its final number.
- **How the TIO is reached before it has a number.** Every access in `0xffa97fe0` goes through the route-word accessors `0xffa0bd20` (read, call at `0xffa9803c`) and `0xffa0c560` (write, `0xffa9812c`) with the record's route word (`+24`) as the first argument, not zero. A non-zero route word takes the vector path
  (`0xffa0be50`, through `0xffa0cec0`; it also touches local SHub registers at `0x9_1007_4100` and `0x9_1006_6080` plus `NASID << 38`, `0xffa0bf26`, `0xffa0bf96`, not decoded), so the NASID argument is not what addresses the TIO; the direct form `0x8000_0008_0000_0000 | NASID << 38 | offset` is used when the route word is 0. So the node number is written into `0x9006_0e80` over the discovery vector, and
  later accesses (for example the revision read in slot `0x138`, `0xffa98b06`, form `0x8000_0008_9006_0e80 | NASID << 38`, route 0) use the NASID. A model must route vector reads and writes to the TIO and apply `0x9006_0e80` before NASID-addressed accesses reach it.
  Bits 53:48 hold `2^bitlen(limit >> 9)` as in section 1, and the limit is the maximum NASID limit from `0xffa4efa0` (established), so the field counts 512-NASID regions rounded up to a power of two (inferred).
- Boot order (progress codes through `0xffa0ddb0`; the sequencer is `0xffa1ade0`): 28 discover, 29 assign and distribute (`0xffa1b240`), 30 begin node-id install (`0xffa1b1d6`), 31 and 32 inside the install function (`0xffad7aa6`; it sets the local `cr.lid` first, `0xffaec240`), then `main_three` (`0xffad7280`) with 33 "Installation of new node id complete", 34 late
  node-id routines, 35 "Calling remote mem. available notification routines" (the TIO early-init loop `0xffa1a9e0` at `0xffad74fc` and the late-init loop `0xffa1ac80` at `0xffad751c`, which reaches `tio_init`) and 36 "Discovering I/O" (`0xffad7526`).

### 7.3 The TIO board record and "No TIO lboard" (established)

- **The message.** Printed by `tio_init` (`0xffaaf110`, message at `0xffaaf160`, string `0xffbb68d0`) when `0xffaa94c0(nasid, 18)` returns 0: it looks for a klconfig board of type 18 (`0x12`) for that NASID (the klconfig lookup `0xffaa8a40` first maps the NASID to the
  NASID whose memory holds its klconfig, `0xffaa3960`, then tail-calls `0xffaa8e30`, which I did not open). With no board it returns; `corelet_discover` (`0xffaaeb10`), which `0xffaaf110` otherwise tail-calls at `0xffaaf18c`, does not run.
- **Where the board is created.** In TIO class slot `0x318` (`0xffaad610`): it calls `0xffa9fe80(record, 18, flag)`, which calls the board builder `0xffaa1ea0`. That builds the board and names it "TIO" (string `0xffbb5dd8`, `0xffaa1ff6`) for every type except 17, which is the SHub's and is named "IP41" (`0xffaa2040`). It allocates the board with
  `0xffaed240` (which needs a hardware-config block for the NASID, `0xffaa4c60`; failures print "hwcfg_io_board_init: Cannot allocate lboard." at `0xffaed460`, "WARNING: Can't add %I lboard to nasid %d" at `0xffaa230c`, or, from slot `0x318` itself, "ERROR: failed to create lboard for headless node %d!" at `0xffaad666`).
  Slot `0x318` is called from the TIO early-init method (slot `0x28`, `0xffad01e0`; call at `0xffad051c` via offset `0x318` at `0xffad04fc`), after slot `0x288` (`0xffa94570`, call `0xffad04dc`) has created the node's system-controller handle.
- **What must exist for the message not to print.** (a) The TIO's object must be visited by the early-init loop `0xffa1a9e0` (call of slot `0x28` at `0xffa1ac4c`): it walks objects that have bit 3 and bit 16 of the `+104` word set and bit 0 of byte `+91` clear (the property switch at `0xffa129f0`, cases 3, 11 and 19; the branch polarity is read from `0xffa1ab9c` and `0xffa1abc6`),
  and skips the object when the arbitration bit 56 of TIO register `0x901d_0080` is already set (`0xffa1a6d0`). That `+91` bit 0 must be clear here yet is set for the numbering pass means something clears it in between; I did not find the clear (unknown). A second look found one store to that byte, in the object property setter `0xffa13190` (read-modify-write at `0xffa13340`, mask 1); the four direct callers of the setter (`0xffa1ac0c`, `0xffaccabc`, `0xffad034c`, `0xffae821c`) pass property numbers 12 and 21, so the clear comes through an indirect call that was not traced (unknown; would be settled by decoding the setter's jump table at `0xffd98000 - 2051664` and the callers that load a function pointer). (b) Slot `0x288` must have made the handle (`0xffa9462c` calls `0xffa8f9c0`, "couldn't create sysctl_t for headless nasid %d" at `0xffa94640`). (c) The klconfig host mapping `0xffaa3960` must resolve the NASID to a node with a hardware-config block. It is the identity when `0xffa99b80` returns 0 (that function reads the node's advertisement register `0x901d_0080` and returns 1 when bit 58 is set, or when bit 39 is set and bit 57 clear,
  and 0 otherwise or for the local node; TIO early init sets bit 58 at `0xffa0afd0`, so a TIO takes the other branch; the reading of those bits as "headless" is inferred). For such a node it finds the object by the halfword table `[[0x1000038] + 16] + 2 + 2 * nasid` (`0xffaa3aa6`, filled by `intcon_assign_numbers` at `0xffa4e610`) and searches the topology for a hosting node
  (`0xffaa95a0` for a memless node, call at `0xffaa3b7c`, which prints "WARNING: Unable to find host for memless node %d!", `0xffaa3ba0`; `0xffaa98c0` for object type 4, call at `0xffaa3bfc`, which prints "Unable to find host for router %d", `0xffaa3c10`) when it finds none. So a TIO board needs a compute node in reach that can hold its klconfig. This is the precondition most likely to keep a model's TIO from getting a board when everything above is in place.

### 7.4 L1 request `0x0013` for a TIO NASID (established path, unknown transport and address)

- **Entry.** The slot-letter function `0xffac0420(nasid)` tests bit 0 of the NASID (`0xffac0440`). Odd (TIO) goes to `0xffa80270` (call `0xffac045c`), even to `0xffa80490`. Both call the L1-handle finder `0xffa7fcb0(nasid)` and then the cached-or-asked reader (`0xffa7d760` for the TIO; `0xffa7e6d0` for the even form). A result with
  low byte 255 is "unknown" and the function returns `0xffff`. A letter reply is folded to lower case (`0xffa7cd3c` to `0xffa7cd60`: values 65 to 90 get 32 added).
- **Handle.** `0xffa7fcb0(nasid)` builds the node record (route 0) and calls `0xffa99b80`. When that returns 0 (the local node, or a node whose advertisement bits do not say headless) it reads that node's own PROM global pointer, `0x1000038` locally and `0x8000_0030_0100_0038 | NASID << 38` for another node
  (`0xffa7ffe0` to `0xffa800a6`: a memory word, not an L1 address), and when it is non-zero returns the system-controller object stored at `+384` of that global (`0xffa80196` to `0xffa801fc`). Otherwise, which is the TIO's case (bit 58 set, above), it takes the per-NASID table `[[0x1000040] + 0x108]` (8 bytes per NASID, `0xffa7fd66`).
  The TIO's entry is made by TIO class slot `0x288` (`0xffa94570`, in early init): it calls `0xffa8f9c0`, which allocates a 3768-byte system-controller object (`0xffa8fa6c`), initialises it from the record with `0xffa8b5d0` (copies the record's 40 bytes into the object's first words and sets bits 1 and 3 of its flag word at `+80`; bit 5 follows a caller argument
  that I did not trace) and stores it in the table at `0xffa8fb56`. With no table entry `0xffa7fcb0` falls back to the executing node's object (`0xffa7fe16`: `cr.lid` bits 26:23, entry at `0x100_0000 + (id + 2) * 8`, `+24`), accepts it when its magic word at `+3760` is `0x4c015343` and its NASID matches, and otherwise starts one with `0xffa8f960`.
- **Request.** `0xffa7d760` first asks the handle's cache (`0xffa81510`), then, except for the simulator signature `cpuid[2] = 0xaeeeeeee8badbeef` (which uses `0xffa7c780`), builds the request in `0xffa7cbe0`: clear a 128-byte buffer (`0xffa16750`), open the handle (`0xffa819c0`), pack the request with code `0x13` and a six-byte
  body (`mov r43=19` at `0xffa7cc50`, `mov r42=6`, call `0xffa81f40`), then flush (`0xffa82c10`), read the reply (`0xffa82270`) and close (`0xffa81e40`). The open call takes a channel selector `0xffff000` or `0x4ffff000` (`0xffa819d6`), and the handle holds up to twenty channels at `+0x210 + n * 0x98` (`0xffa81a6c`).
- **Channel transport (read 2026-11-25).** The transport is a word link at `0x9003_8000` ([the word-link page](word-link-shub1.md)), and the route is the object's chip class. Which L1 a request for a TIO NASID reaches, and what bytes go out, is unknown here (the transport routines are `0xffa8ca50`, `0xffa7d1f0` and `0xffa82a10`); the handle carries the TIO's own record (so its route word), and the strings in the advertisement code (`cache_advert: sysctl_vec_slab_get failed for TIO`, `0xffbb22f8`; `sysctl_vec_slot_get`, `0xffbb2330`) show that
  slab, slot and module of a TIO are also read through vector-addressed system-controller calls, which points at the TIO's own route rather than a compute node's UART (inferred, not shown). Unknown without a capture of the L1 link or a Prism.

### 7.5 `agp_dma_addr_extn` (`0xe8`): no writer in the PROM (inferred negative; unknown who sets it)

- Searched the whole flat image for every `adds rN=232,rM` (47 sites: 19 below `0xffb00000`, 22 in the I/O code up to `0xffb8f5f0`, 6 in the PAL tail) and for every `mov` of 232 or 224. In TIOCA code the only ones are reads: the POD register dump (`0xffb24b1c`, prints "ca_agp_dma_addr_extn [0E8]"), the DMA-address decoder (`0xffb24300`)
  and a status print (`0xffb27a9c`). `tioca_attach` (`0xffb60ea0`), `tioca_pci_init` (`0xffb7a680`), `tioca_agp_func_init` (`0xffb7b250`), `tioca_error_intr_init` (`0xffb7d510`), `tioca_intr_alloc` (`0xffb7cf30`), `tioca_bus_fixup` (`0xffb7d700`) and the rest of `0xffb7a600` to `0xffb7f600` contain no 224 or 232 offset.
  The other I/O-code sites are PIC and TIOCP code (`0xffb48696` to `0xffb491d0`, `0xffb6eaf6` to `0xffb6f320`, identified by their strings), a PCI-bridge dump and structure fields (`0xffb2ddd6`, `0xffb35c46`); the 19 below `0xffb00000` and the 6 in the PAL tail are node, L1 and PAL code that I did not open one by one. So "no writer" is inferred, not established: it holds for direct-offset stores. Gaps: post-increment chains, offsets taken from tables, and the POD `tioca wr` command. An independent review opened the 19 sites below `0xffb00000`, the 6 in the PAL tail and `0xffb1ee8c`; none writes a TIOCA register. The POD `tioca rd` and `tioca wr` commands (usage strings at `0xffbc3510`, code near `0xffb26ebc`) take a buffer number and count, which suggests the PCI read buffers rather than this register (inferred; not decoded).
- Public SGI Linux (linux-sn2 branch, `arch/ia64/sn/pci/tioca_provider.c:351` and `arch/ia64/include/asm/sn/tioca.h:51, 334-337`) reads the register once, to check that the upper node bits of an AGP direct address equal `agp_dma_extn >> 20` (field `CA_AGP_DMA_NODE_ID`, bits 35:20), and nothing under `arch/` or `include/` writes it. So neither the PROM code read nor Linux's `arch/` writes `0xe8`.
  Unknown without hardware or a TIO specification: whether the TIOCA resets it to a value or derives it itself, or whether another component writes it (an out-of-tree driver, the EFI or IO-PROM stage, which were not read). A model should make it read/write storage and, when the AGP direct path matters, hold the node id of the DMA target in bits 35:20 (established from the Linux check; not a hardware fact).

### 7.6 Segment mode or bus mode (established mechanism, one hop not traced)

- **The flag.** `[[0x1000040] + 0x40] + 0x10` is a 64-bit word in the PROM's I/O globals block (168 bytes, allocated by `io_init_memory` (our name), `0xffb2cbf0`). Its only writers are `io_reinit_memory` (the image's own string, `0xffb2d110` entry, body `0xffb2d120`): it stores 1 at `0xffb2d316` when its argument is non-zero and 0 at `0xffb2d440` when it is zero, and
  `0xffb2cbf0` itself, which stores **1** during allocation (`0xffb2d010`; no predicate). `pci_bus_mapping` (`0xffb2aff0`, after the allocation in `0xffb2d450`; the call at `0xffb2d50c`) therefore starts in **segment mode**: `ca_pci_bus_map_create` (`0xffb2a620`, branch at `0xffb2a900`) puts the value in the segment word
  (`record + 0xc`) and 0 in the bus word, and records the highest value in globals `+0x28` (`0xffb2a92c`). The first call of the allocation is not shown, because the boot-time I/O initialisation reaches `0xffb2d450` through code I did not trace (four calls to `0xffb2d450` exist: three pass 1 in the third argument and skip the allocation; `0xffb203ec` forwards an argument from the method-table wrapper `0xffb20350`, the likely zero path); that it runs before the numbering is inferred
  from the function needing the block.
- **SAL `0x02000066` (the OS feature call, `0xffb5fc90`, table entry `0xffc26458`).** Feature 3 (Linux's `OSF_PCISEGMENT_ENABLE`, `sn_feature_sets.h`) runs `0xffb20230`: if the flag is 0 it calls `io_reinit_memory(1)` and re-runs the bus mapping (`0xffb2d450`), then sets bit 3 of the word at `[[0x1000040] + 0xc8]`
  (`0xffb5fe76` to `0xffb5fed6`), and returns 0 status. Feature 2 (ACPI, depends on the `NoACPIIO` environment variable) sets bit 2 of the same word (`0xffb60040` to `0xffb60076`). Any other value returns -1 in `r8` (`0xffb5fd3c`). SAL `0x02000065` (`0xffb60170`, entry `0xffc26468`) is the read side and was not opened.
- **SAL `0x02000055` (`SN_SAL_IOIF_GET_HUBDEV_INFO`, dispatcher entry `0xffb1e660`, case at `0xffb1efb0`).** On the first call (guarded by globals `+0x18`, which it sets to 1 at `0xffb1f160`) it reads the OS buffer's u32 at `+744` (`0xffb1f076`). If non-zero and the flag is 0, it calls `io_reinit_memory(1)`; if zero and the flag is 1, it calls `io_reinit_memory(0)` and
  re-runs the mapping (`0xffb1f2f6`). Then it writes the globals `+0x28` (largest segment) and `+0x30` (largest bus) back into the buffer at `+744` and `+748` (`0xffb1f280`, `0xffb1f286`). In linux-sn2, `sn_fixup_ionodes` (`io_init.c:102-103`) sets `max_segment_number = 0xffffffff` and
  `max_pcibus_number = 0xff` before the call, and `struct hubdev_info` ends with those two fields, so the offsets agree. `sn_setup` (`setup.c:385`) sends `OSF_PCISEGMENT_ENABLE` third, after features 0 and 1. The allocator also reads `PciDebugMask` into globals `+104`. The offsets `+744` and `+748` match the `hubdev_info` layout (confirmed by review).
- **Answer.** The Prism PROM boots in segment mode and stays in it for any kernel that either sends feature 3 or passes a non-zero `max_segment_number` (linux-sn2 does both). It drops to bus mode only for a kernel that passes 0 in the hubdev buffer and has not sent feature 3. For a TIOCA record that means segment word = the table value,
  bus word = 0; the 2019 `0006:00` is segment 6, bus 0, which fits this (the kernel in those logs is not identified, so which of the two requests it sent is unknown).
  Unknown: the first caller of `0xffb2d450` with a zero third argument (the PROM's own I/O discovery step), the value the SAL `0x02000065` read side returns, and whether the shipped Prism kernels of the 2019 logs send either request.

## 8. The `0x1_5003_15xx` block at a TIO's NASID: the node-die routine, not a peer

Same image and method as above (Ghidra decompile for the control flow, `ia64-linux-gnu-objdump` listing for every address and constant quoted). Nothing was run and no
hardware was read. Question: an emulator run of the stock PROM on a two-node Prism model stops with a read at physical `0x4950031500` (NASID 1, the TIO, global window,
`0x8000_0009_5003_1500`). What is that block on a TIO, and does the PROM wait on a TIO there?

**Answer.** The block is the SHub 1 firmware-word block ([`cpu_hist`, `fw_word_1540`, `cpu_bits`, `fw_debug_word` and the barrier words](../shub/registers.md)). It is the SHub's local-block form of
the offset (bit 32 set, `0x1_5003_1500` to `0x1_5003_1580`). A TIO has no such register in any source held (**unknown** whether the hardware decodes it). **No peer wait or barrier treats a
TIO as a peer** (established). The only code that reaches that block at a TIO's NASID is the node-die routine, and the TIO reaches it only when a request to the TIO's system controller
gets no reply. The PROM goes on afterwards whatever the words read, because it tests none of them. (Silence on the earlier, vector-addressed identity requests ends differently: the die routine then
runs for the local node and halts the boot processor, see [the word-link page](word-link-shub1.md#what-silence-does).)

**No peer wait (established).**

- The discovery barrier (`0xffa47870`, "Waiting for peers to complete discovery", message string `0xffbb0f00`) loops over the discovered objects from the second one. It takes an object
  only when the 64-bit word at object `+0x58`, masked with `0x1ff0000`, equals `0x10000` (listing: `movl r47=0x1ff0000` and `mov r48=65536` at `0xffa47af0`, `and` and `cmp.eq` at `0xffa47d46` and `0xffa47d50`).
  That is object kind byte `+0x5a` equal to 1 with bit 0 of `+0x5b` clear. Kind is the class's slot `0x190` answer: SHub 1, router 2, TIO 3 ([7.1](#71-attachment-over-numalink-established-for-the-prom-not-through-the-shubs-xio-port)),
  so a TIO is skipped. For each SHub it takes it reads the peer's `SCRATCH1` through class slot `0x168` (`0x1_101d_0080`) and its progress count at `0x1_5003_1580` (`0xffa469f0`, `movl` at `0xffa46a16`).
- The master election arrays and the tree and global barriers take class-1 entries only ([the barrier section](../../software/firmware/snprom/numalink-neighbours.md#barriers-master-election-and-the-stages-after-distribution-with-a-second-node);
  not re-read here).
- The early and late init walks (`0xffa1a9e0`, `0xffa1ac80`) do include class 3, and call the TIO's own slots `0x28` and `0x30`. Those touch the TIO words of section 2 (`0x901d_0080` and friends), not `0x1_5003_15xx`.

**The die routine at a TIO (established for the code).** The trigger is the L1 request `0x100b` that TIO class slot `0x2f8` (`0xffa1efd0`, a jump to `sysctl_init` `0xffa1f430`) sends for the TIO's own object
([the PROM-version report](word-link-shub1.md#l1-request-0x100b-over-the-word-link-what-it-asks-and-what-the-prom-does-with-silence): three integers, 1, 5 and 4). With no reply for 3,000,000 ticks, `0xffa82a10` calls `0xffad2cb0(nasid, 0x8d)` with the object's
NASID, which is the TIO's. The routine then, in order, all through the global window of that NASID (`0x8000_0008_0000_0000 | nasid << 38 | offset`). Rows 2, 2b and 3 repeat for k = 0 to 3:

| # | Access | Address (offset) | Value |
|---|---|---|---|
| 1 | read the identity word (record build `0xffa0f8c0`) | `0x1_0000_0000` | the TIO's `0x4422` picks the TIO class for the steps below |
| 2 | for slice k = 0 to 3 (`0xffa0e0d0`): 8-byte read, then 8-byte write | `0x1_5003_1500 + 0x10 k` | write `old << 8 \| 0x8d` |
| 2b | same call: two 16-bit stores (the LED words) | `0xf_fed0_0000 + ((k >> 1 & 1) << 16)` and `0xf_fed2_0000 + (((k >> 1 & 1) ^ 1) << 16)` | `0x8d` with bits 5 and 6 added when that bit is 1 |
| 3 | TIO class method `+0xf8` (`0xffa99000`) with bit 26 + k, value 0: spin-lock read of `0x901d_0188` (limit 1,000,000 us), read-modify-write of `0x901d_0000` clearing bit 32 + 26 + k (bits 58 to 61), write 0 to `0x901d_0180` | TIO form | any |
| 4 | `0xffa0aee0`: read-modify-write, bit 39 set | `0x1_101d_0080` | any |
| 5 | `0xffa9fc70(nasid, 0, 0)`: write | `0x1_2000_0000` | `0x1_0001_0000_0000` |
| 6 | same: read, then write with bits 29:26 cleared | `0x1_5003_1550` | any |
| 7 | wait 300,000 us (`0xffa0db90`) | | |

The display step in front (the `ERR 8d` text) is skipped for a TIO: its condition is the object's tag word and display flag, and the TIO's object is the scratch one the failing request still holds (the same reasoning
as [the stand-in section](../../software/firmware/snprom/numalink-neighbours.md#time-retries-failure-established); inferred for the TIO, since no TIO object was traced).

- **No value is tested.** Rows 2 to 6 keep or rewrite what they read; the only loops are the spin lock of row 3 (`0xffa0ad80`: poll `0x901d_0188` bit 0 for up to 1,000,000 us per bit, four bits, then go on regardless: it returns -9 and every caller here drops it).
  Established (decompile of `0xffad2cb0`, `0xffa0e0d0`, `0xffa99000`, `0xffa0aee0`, `0xffa9fc70`; listing for the addresses and the `shl` at `0xffa99056`).
- **No park.** `0xffa9fc70` halts the processor only for route 0, its own NASID and a zero second argument (`0xffa9fba0`, which also compares the processor's own slice; the die routine passes 0). A TIO's NASID is never the local one, so the routine returns after the delay and `sysctl_init` drops the `-24`
  (`sysctl_init` returns the value of the call at `0xffa1f62c`; the TIO's early-init slot `0x28`, `0xffad01e0`, ignores what slot `0x2f8` returns). Established. A silent `0x100b` at a TIO costs about 3.3 s of the node's RTC plus up to 4 s of lock waits.
- **Rows 2, 4, 5, 6 and 2b use the SHub's offsets on a TIO.** The die routine never asks the class for them. Nothing on the TIO side of the PROM touches `0x1_5003_15xx`, `0x1_101d_0080` or `0x1_2000_0000` otherwise, so a TIO model that
  has no such registers is not wrong for the boot; it only has to survive these accesses (accept the stores, return any word for the loads) or never have a request time out.
- **What the hardware does** with a load or store to those offsets at a TIO (error response, ignore, alias) is **unknown**. Route: a TIO register specification, or the system controller's behaviour on `0x100b` (below).
- **The reset path touches the TIO too (established).** SAL `0x02000002` (`SN_SAL_SYSTEM_RESET`, `0xffb1ba90`) calls the class `+0xf8` method of every NASID in the node table with bit `0x3b` and value 1. For the TIO that is `0xffa99000` again:
  lock `0x901d_0188`, read-modify-write of `0x901d_0000` (unchanged: the mask is `1 << 91`, and an IA-64 `shl` by more than 63 gives 0), release `0x901d_0180`. A model keeping the pair as plain storage satisfies it.

## 9. `tio_port_status`: what a TIO's two NUMAlink ports must answer

Same image and method as above; nothing was run. Question: an emulator run prints `tio_port_status: vector 0x21/0 NI1 from module/001c01/slab/0/node failed: Hub got HW err accessing rtr.`.
What must a port behind NI0 and NI1 answer, and is the line fatal?

**Answer (established).** `tio_port_status` (TIO class slot `0x1b0`, `0xffa61330`) probes port n = 0 and 1 with `0xffa60710(record, n)`. A negative result prints the line and the loop goes on with the next port; a port that
returns 1 sets bit n of the returned mask. Nothing in the routine aborts, retries or halts, so the line is not fatal there. "Hub got HW err accessing rtr." is the text of result -1, and `0xffa60710` returns -1 for a port whose
link nibble is not 9, so it is the PROM's ordinary report for **a port with no link** (the SHub's `shub_port_status` prints the same text for its own unused NI1: [node bring-up](../../software/firmware/snprom/node-bringup.md)).
The text names a hardware error, but nothing in this path measured one. Whether later steps need both bits of the mask was not traced (unknown); the callers below store or use it as a link mask.

**What port n must answer.** All accesses are 8-byte, through the record's route word (the vector path: the TIO has no node number yet during discovery), at the port block `0xd000_0000 + 0x2000 n`:

| # | Access | The PROM needs | Else |
|---|---|---|---|
| 1 | read `+0x48` | any value. If bit 35 is set it writes the value back with bit 35 clear and reads again | still set: result 0, port down, no message |
| 2 | read `+0x00` | bits 3:0 equal 9 | result -1, message |
| 3 | unless `cpuid[2]` is the simulator signature: for i = 0 to 3 read `+0x1040 + 0x10 i` | bits 22:16 non-zero within 128 reads of each | result -1, message |
| 4 | result 1 | | |

The meaning is inferred: 9 is the link-up state (the only value that lets the port continue), the `+0x1040` words are link-quality counters. A model that answers 9 must also answer step 3 and, because the crawl then follows
the port, the far end's identity word; a far end that does not answer ends the crawl with "LLP link was up but could not talk to router." after four failures ([7.1](#71-attachment-over-numalink-established-for-the-prom-not-through-the-shubs-xio-port)). A model that does not want a link
on a port returns any nibble but 9 at `+0x00` and accepts the message.

**What the line prints (established).** `vector 0x%lx` is the record's route word (`+0x18`). The vector accessors read it as 4-bit fields: the low nibble is the hop count and each further nibble one turn
(`0xffa0cec0`, `0xffa0cf20`), so `0x21` is one hop with turn 2 (the turn's meaning is inferred). `/%d` is the record's NASID, which is the local node's placeholder until numbering. `NI%d` is n, `%I` the geoid of the record. The text
comes from the result code (`0xffa0cfd0` maps it to a code, `0xffa17d00` looks the code up in the 19-entry table at `0xffbd7820`):

| Result | Code | Text | Produced by |
|---|---|---|---|
| -1 | `0xca` | Hub got HW err accessing rtr. | `0xffa60710` for nibble not 9 or the `+0x1040` poll; the vector accessor when its result register still reads with bit 63 set after the PROM wrote 0 to it |
| -2, -3 | `0xc9` | Hub got overrun/mismatch rply. | accessor: bit 62 of the reply word (-2); a reply whose address or count check fails, or an unexpected status (-3) |
| -4, -5 | `0x96` | Hub NI saw too many link errors. | accessor: reply status 4 or 5 |
| -6 | `0xcb` | Hub got protection err from rtr. | accessor: reply status 6 |
| -7 | `0xc8` | Rtr is not replying--may be dead. | accessor: no reply after eight tries of 1,024 polls |
| other | `0x97` | Hub NI got a misc err from Rtr. | (`0xffa0cfd0` also maps -8 to `0xcc`, "Hub got invalid vector err from rtr.", and -9 to `0xc8`; the accessor was not seen returning them) |

This fits the emulator runs: before the model answered the TIO's port reads, NI0 printed "Rtr is not replying" (-7, no answer at all); once it answered, NI0 passed and NI1 printed the -1 line, which is what a
port whose nibble reads other than 9 gives (inferred: the model's NI1 values were not read for this page).

**Callers (established for the calls, inferred for the use).** The TIO's advertisement step `0xffa60a70` (`cache_advert`, from the discovery slot `0x1c0`) calls it under the TIO's lock and stores `mask & 3` into bits 55:54 of the
word `0x901d_0080` that the crawl reads as the link mask. Slot `0x1c8` (`0xffa61aa0`, the port bring-up) also calls it, then reads `0xd000_0010 + 0x2000 n` and sets two flag bits per port record
(bit 0 from the mask, bit 1 from the inverse of bit 0 of that read); slot `0x1f0` (`0xffa63670`) later writes `0xd000_0010 + 0x2000 n` := 0 or 1.

## 10. The host search for a headless node, "No TIO lboard" and "Unable to find host"

Same image and method; nothing was run. [Section 7.3](#73-the-tio-board-record-and-no-tio-lboard-established) named `0xffaa95a0` and `0xffaa98c0` without reading them. A TIO has no memory, so its klconfig board is kept in
another node's memory, the "host". Everything below is established from the decompile and the listing unless marked.

**The mapping, `0xffaa3960(nasid)`.** It builds the record of the NASID and asks `0xffa99b80` whether the node is headless: yes when the node's advertisement word (TIO `0x901d_0080`, through class slot `0x168`) has bit 58 set, or
bit 39 set with bit 57 clear, or the read fails (it prints "Error: reading advertisement register"); always no for the local node. Not headless: the host is the node itself. Headless: it takes the object index from the halfword table `[[0x1000038] + 0x10] + 2 + 2 * nasid` (filled by
`intcon_assign_numbers`), asks for the object's geoid (`0xffa12430`) and kind (`0xffa12250`), then
- kind 4 (a router): `0xffaa98c0`; on failure it prints "WARNING: Unable to find host for router %d!";
- anything else, a TIO included: `0xffaa95a0`; on failure it prints "WARNING: Unable to find host for memless node %d!";
and returns -1 after either warning.

**The memless-node search, `0xffaa95a0(nasid, geoid, ...)`.** It walks the objects of kind 1 only (`0xffa13980` starts at -1 and steps through the object table in order; the kind mask comes from `0xffa13740`: bit 0 kind 1, bit 1 kind 3, bit 2 kind 2),
copying each object's record (`0xffa14870`). The first object that passes all three tests is the host, and its NASID is returned:

1. byte `+5` of its record equals byte `+5` of the local node's record (the partition byte, [SCRATCH2 bits 15:8](../../software/firmware/snprom/numalink-neighbours.md#candidate-arrays-and-the-election-0xffa42640));
2. the candidate is not itself headless (`0xffa99b80` returns 0);
3. `0xffaa74e0` succeeds on the candidate's own klconfig: its configuration base is `[[0x1000038 of the candidate] + 0x20] + 0x10014` (zero until that node has built its hardware-configuration block), and it must hold a
   board with the headless node's geoid (`0xffaa8ff0`; a geoid with byte 4 clear takes the first node-class board instead) that has a component of struct type 2 (`0xffaa9150`). Why the host's board list already carries the geoid is
   inferred: the TIO sits in the same brick as its host SHub and the console lines of the emulator runs print the same `module/001c01/slab/0/node` for both. That does not make the compared geoids equal: the compare (`0xffa11ab0`) also reads the geoid's type byte at +4, and equal geoids would make [section 11](#11-what-found-n-objects-x-chipsets-y-routers-z-iochipsets-counts) count the TIO and its SHub once, which the runs did not. So the board that carries the TIO's geoid is more likely the one slot `0x318` creates (cause 3 below).

No object passes: -1, the warning above. Called for a node that is not headless it only runs test 3 on the node itself. The router search `0xffaa98c0` has the same shape with different tests: test 1 is skipped when the local
byte is `0xff`; test 2 is bit 25 of the object's property word (`0xffa129f0` case `0x15`, the memory-less flag `0x2000000`) being clear; test 3 is `0xffaa8010`, a board for the geoid (the first board of type `0x31`, Linux's `KLTYPE_ROUTER`, when the geoid's byte 4 is clear) with a component of type 9; the host's NASID is read
out of the board's address (bits 48:38).

**What the board lookup needs, `0xffaa94c0(nasid, 0x12)`.** It is `0xffaa8a40(nasid)` followed by `0xffaa8e30(base, 0x12)`:

- `0xffaa8a40`: host -1 gives no base. Host equal to the NASID gives that node's configuration base (the pointer above, zero when unbuilt). Otherwise `0xffaa7bf0(nasid, host)` walks the host's board list for a board whose NASID field (`+0x30`)
  equals the NASID and whose class nibble (`type & 0xf0`) is `0x10` (Linux's `KLCLASS_NODE`; `KLTYPE_SNIA` is `0x11` and `KLTYPE_TIO` `0x12`); none gives no base.
- `0xffaa8e30` follows the board's same-NASID chain (the NASID of the next host at `+0xe2`, its offset at `+0xe4`) for the exact type byte at `+5`.

**What prints "tio_init: No TIO lboard for NASID 0x%x found!"** (`0xffaaf110`, when `0xffaa94c0` returns 0), in the order the code reaches them:

1. the host search failed (the memless warning is printed first);
2. the host's configuration block is not built, so there is no base;
3. the host's list has no node-class board for the NASID: TIO slot `0x318` (`0xffaad610`, in early init) did not create one. Its own failures print "ERROR: failed to create lboard for headless node %d!", "WARNING: Can't add %I lboard to nasid %d" or
   "hwcfg_io_board_init: Cannot allocate lboard.";
4. the chain holds a node-class board but none of type `0x12`.

`tio_init` runs in late init, after slot `0x318`. The emulator runs of 2026-11-25 printed none of these lines, which means the search found node 0 as the host.

**What a model must keep (established).** The TIO's `0x901d_0080` must read back what the PROM wrote, with bit 58 set (early init and the advertisement step set it). If it read as zero the PROM would count the TIO as a node with memory,
return the TIO's own NASID as its host and read the TIO's RAM pointer at `0x8000_0030_0100_0038 | nasid << 38` (established for the code; that a TIO does not answer there is inferred, from its having no memory).

## 11. What "Found N objects (X chipsets, Y routers, Z iochipsets)" counts

Same image and method; nothing was run. The line is printed by `intcon_run_discover` (`0xffa47870`, through the crawl `0xffa47290`, format string `0xffbb0e40`) after "Discovering NUMAlink connectivity" and before
"Waiting for peers to complete discovery".

**Answer (established).** N is the number of distinct chips in the PROM's object table, the local node included, and X, Y and Z split it by the kind the chip's class reports. They are not boards, widgets or ports.

- **The table and the counters.** The crawl starts with one entry, the local node, added by `intcon_add_object` (`0xffa450e0`). For each entry it asks the class for its port count (slot `0x188`: SHub 2, routers 8, TIO 2) and, for every port
  whose record flag (byte `+3`, bit 0) is set, calls `discover_object` (`0xffa45780`) with that port's path vector. `discover_object` reads the far chip's identity word (`0xffa46a50`), runs the class's discovery slot `0x1c0` on it
  (for a TIO the advertisement step of section 9, `0xffa60a70`), and only if that returns 0 or more adds the chip. A failure prints "discover_object: vector 0x%lx from %I failed: %s" and returns an error; the crawl
  counts such errors (the count is never reset) and on the fourth fails with "LLP link was up but could not talk to router.".
- **Kind (established).** `intcon_add_object` stores the class's slot `0x190` answer at object `+0x5a` and bumps the counter for that kind at `table + 0x14 + 4 * kind`: kind 1 is a SHub ("chipsets", X), kind 2 an NL3 or NL4 router ("routers", Y)
  and kind 3 a TIO ("iochipsets", Z). The total printed first is the table's entry count (`table + 0x10`).
- **Distinct.** Before storing, the routine compares the new record's geoid with every entry already linked (`0xffa11ab0`, a three-way compare that treats equal keys as the same chip). A chip reached again over a second port or from a second
  neighbour is not added; the existing entry's index is returned. So a TIO with two ports linked to the SHubs is counted once.
- **Limit.** The table has room for a fixed number of 72-byte entries; one more prints "PCFG_SIZE is too small!" and fails.

An emulator run printed "Found 3 objects (2 chipsets, 0 routers, 1 iochipsets) in 43747 usec": two SHubs and the TIO. The TIO is in the count only because its identity word answered `0x4422` and the advertisement step succeeded, which needs the
five identity requests of [the word-link page](word-link-shub1.md#how-the-route-is-chosen) to have been answered. Nothing below a TIO (its TIOCP, TIOCA or TIOCE corelets) is counted here; those are found later by `tio_init`
([section 3](#3-corelet-probing-and-the-0xe020-test-established)).

## 12. TIO accesses the earlier sections left out

Same image and method; nothing was run. A scan of every `movl` immediate in the whole-image listing that carries the TIO form (bit 38 as the marker, or the global window `0x8000_0008_xxxx_xxxx` with an offset of `0x8000_0000`
and above) against sections 1 to 7 found these offsets with no row. All are 8-byte accesses reached through the object's route word or the direct global window as in sections 2 and 7.

| Offset | Access | What touches it | Grade |
|---|---|---|---|
| `0x901d_0000` | read-modify-write; two writes of 0 | A flag word with two sets of bits. Class methods `+0xd8` (`0xffa99340`: wait for bit n clear, then set it, with an optional deadline), `+0xe0` (test bit n, `0xffa99540`), `+0xe8` (set bit n if clear, `0xffa995d0`), `+0xf0` (clear bit n, `0xffa99710`) work on bit n; `+0xf8` (`0xffa99000`) and `+0x100` (`0xffa99170`) set, clear and test bit n + 32. Bit 7 is the transmit/receive lock of [the word-link page](word-link-shub1.md#the-send-path-established) (10 s deadline, then cleared by force); bit 17 is the latch of `0xffa1a6d0` (taken, then bit 56 of `0x901d_0080` set, then released). The advertisement step writes the whole word 0 twice (`0xffa60a70`). The node-die loop clears bits 58 to 61, SAL system reset passes bit `0x3b` | established |
| `0x901d_0180`, `0x901d_0188` | write 0; read | The spin-lock pair around every read-modify-write above and around the advertisement step: poll `0x901d_0188` bit 0, release by writing 0 to `0x901d_0180`. [Section 13](#13-the-0x901d_0188-spin-lock-and-the-timeouts-that-carry-on) has the timeouts | established (access), unknown (hardware meaning) |
| `0x901d_0080` (more than section 2 lists) | vector read-modify-write in discovery | `cache_advert` (`0xffa60a70`) sets bit 58 and bit 39, puts the port mask in bits 55:54 and the module id byte in bits 30:23, and writes the word back through class slot `0x170`, after the identity requests; the latch sets bit 56. Bit 58 is what makes `0xffa99b80` call the node headless | established (the bits written), inferred (the names) |
| `0x9003_8000`, `0x9003_8080`, `0x9003_8100`, `0x9003_8180` | the word link | [the word-link page](word-link-shub1.md); section 2 listed only `0x9003_8180` | established |
| `0x9001_0000`, `0x9001_0080` read; `0x9001_0008`, `0x9001_0088` write | status helper | bits 20 and 23 read, `0x10_0000` and `0x80_0000` written ([word-link page](word-link-shub1.md#register-contract)) | established (access), inferred (meaning) |
| `0xd000_0010 + 0x2000 n` | read in the port bring-up (`0xffa61aa0`); write 0 or 1 in `0xffa63670` | `TIO_NI0_LLP_RESET_EN` and `TIO_NI1_LLP_RESET_EN`, the PROM's names; bit 0 is inverted into bit 1 of the port record's flags; the partition-fence step writes 0 to a port whose far end is absent or in another partition and 1 to the others ([section 14](#14-erecting-partition-fences-with-a-tio-on-the-ring)) | established (access, name), inferred (meaning) |
| `0xd000_1040 + 0x2000 n + 0x10 i`, i = 0 to 3 | read, up to 128 times each | the link-quality poll of [section 9](#9-tio_port_status-what-a-tios-two-numalink-ports-must-answer) | established |
| `0xb000_0000` | read | the ICE error summary (name inferred) read by the error handler `0xffb78d50`: each set bit selects a handler from the table at `0xffc2b9c8`; a combined result of 1 prints "Fatal ICE HW error". Reached only after a TIO error interrupt; the caller chain was not traced | established (access), unknown (when it runs) |
| `0xb000_4800 + 8 i`, i = 0 to 31 | read | the handlers for the write-response-controller and read-response-controller CRB timeouts (`0xffb77980`, `0xffb78040`) dump 32 entries and print any with bit 63 and bit 39 set | established (access), unknown (when it runs) |

The scan also lists the `0x91xx_xxxx` and `0xb180_xxxx` immediates of section "Addressing": the dead-branch twins of `0x9000_xxxx` and `0xb000_xxxx` offsets, never reached with bit 38 set. The tables A and B, the three further offset lists and the
interrupt-slot registers are in section 2. The SAL runtime, which runs later, was not scanned.

## 13. The `0x901d_0188` spin lock, and the timeouts that carry on

Same image and method; nothing was run. An emulator run logged 34,745 "a lock read takes the lock" reads of the TIO's `0x901d_0188`. What does the PROM do when the lock never frees, and which path does a real machine take?

**The lock (established).** `0xffa99200` (TIO class slot `0xc8`, `0xffa992b0` for the same call) calls `0xffa0ad80(object, 0x40_901d_0188, timeout)`. It first saves the slice's progress word (`0xffa0e020`, rewritten on exit through the progress writer `0xffa0ddb0`), then reads `0x901d_0188` through the object's route (direct or vector) in a loop:

1. a read that fails (negative accessor result) or whose bit 0 is clear ends the loop: the lock is taken. A clear bit returns 0; a failed read returns the accessor's negative code, which a caller that tests for 0 (the advertisement step) does not take as success;
2. otherwise, if the clock has reached the entry time plus the timeout, it returns -9 (`0xfffffffffffffff7`);
3. otherwise it waits (`0xffa0fc90`: a delay of 1000 units, and every 100,000 us the progress display toggles) and reads again.

The release is `0xffa99250` (slot `0xd0`, `0xffa99300`): a write of 0 to `0x901d_0180`. It is made after every acquire, whether or not the acquire timed out. Nothing in the PROM writes `0x901d_0188` or sets bit 0 itself.

**The carry-on path (established).** The callers read in this page throw the -9 away: `0xffa99000`, `0xffa99710`, `0xffa995d0` and `0xffa99340` call the acquire as a statement, do their read-modify-write and release. A timed-out
acquire therefore costs its timeout (1,000,000 us) and the PROM goes on without the lock, then writes 0 to `0x901d_0180`. The other waits around it:

| Wait | Where | Limit | On expiry |
|---|---|---|---|
| spin lock | `0xffa0ad80`, all the callers above | 1,000,000 us | -9, ignored, proceed |
| the advertisement step's lock | `0xffa60a70` calls the acquire with timeout 0 (so one read) and repeats every 10,000 delay units | 10,000,000 us of the RTC | prints "cache_advert: timed out locking 0x%lx from %I", takes the lock as held, goes on |
| claim of bit n of `0x901d_0000` | `0xffa99340` | the caller's deadline, 0 for none | -1 for a deadline; with none it waits for ever (the latch `0xffa1a6d0` passes 0 for bit 17) |
| transfer lock, bit 7 | `0xffa8f770` | 10,000,000 us | clears bit 7 by force (`+0xf0`) and claims again, so it never fails |
| object software lock | `0xffa8ca50` | 15,000,000 us | force-release, trace entry, claims again |

The die loop makes four spin-lock acquires (one per bit), so a stuck lock adds up to 4 s to its roughly 3.3 s.

**Which path a real machine takes.** Unknown by measurement; **inferred** the immediate one. The PROM is the only agent that touches `0x901d_0188` in anything read, and it pairs every acquire with the release write, so the status reads bit 0 clear at each
acquire whether the register is plain storage or a read-to-take lock that the write of 0 releases. Neither reading is contradicted by any code: a model with plain storage that always reads 0 satisfies every access, and so does a lock that
sets bit 0 on a read of 0 and clears it on a write to `0x901d_0180`. The timeout path is the PROM's guard for a lock held by something else, and nothing read says what that would be.

**What a long run of lock reads means.** A model that sets bit 0 on every read but clears it on a different register or offset makes every later acquire run its whole second, which is the pattern an emulator run logged. Check that the write of 0 at
`0x901d_0180` is the clear, and that the read the PROM makes at `0x901d_0188` is the only one that sets it; the same pair on a SHub is `0x1_101d_0188` and `0x1_101d_0180` ([SHub registers](../shub/registers.md)).

## 14. Erecting partition fences with a TIO on the ring

Question. An emulator run of the Prism model (two SHub 1 nodes and a TIO) stops in "Erecting partition fences" on an 8-byte store of 0 to TIO NASID 1 at offset `0xd000_2010` (`0x8000_0048_d000_2010`). What is the register, what does the step write on the TIO and the SHubs, in which order, is anything read back, and what does the "io_mfg_info" line before it need?

**Image and method.** `shub1snprom.bin` (snprom 10.54, SAL 5.04, sha256 `51ccf9ad...34617`, flat at `0xffa00000`), read in an `ia64-linux-gnu-objdump` listing of the whole image; slot addresses are bundle +0, +6 or +c. Register names from the PROM's own name table. The order of the stores was taken from one emulator run of the stock image on the Prism model with a debugger skipping the two TIO stores it cannot yet answer (model behaviour, not hardware evidence). The SHub half of the routine, on a lone node, is in [the SHub reset page](../shub/prom-reset.md#partition-fences-0xffa51200-intcon_pttn_erect_reset_fences). Nothing was run on hardware.

**Not re-derived in this repository.** The SHub 1 PROM image named above is held in the reference root as `sn2/snprom-10.54-70399/boot/efi/efi/sgi/snprom/shub1snprom.bin` (sha256 above), but no address, offset or immediate taken from it on this page has been re-derived here yet; each is carried over from the original reading. Route: disassemble it flat at `0xffa00000` and compare the cited addresses.

**Answer (established unless marked).**

- `0xd000_2010` is `TIO_NI1_LLP_RESET_EN`, the second NUMAlink port block (`0xd000_2000` onward); `0xd000_0010` is `TIO_NI0_LLP_RESET_EN`. Source: the PROM's TIO name table has one 16-byte record per register (a word, then the offset; `0xd000_0010` at `0xffc13720`, `0xd000_2010` at `0xffc137c0`), and the name pool holds `TIO_NI0_LLP_RESET_EN` (`0xffc1b5bb`) and `TIO_NI1_LLP_RESET_EN` (`0xffc1b854`). Both records carry the same field-table index (bits 47:32 of the word, `0x772`), which is why only the first name is followed by the field name `OK` (`0xffc1b5d0`). No Linux file names it (`tio.h`, `tiocx.h` and the other TIO headers carry five registers, none in the NI block), and a Library text search for the TIO name finds nothing. The SHub's `SH_NI1_LLP_RESET_EN` is `0x1_5000_2010`, "Controls LLP warm reset propagation", field `OK` bit 0 "Allow LLP warm reset to reset SHUB", mask 1, initial value 1 (Linux/MIPS 2.4 SN2 `shub_mmr.h`, commit 8ef7d46c94d5). The TIO's NI registers have the same names and the same field counts as the SHub's, register for register (bits 63:48 of each record's word, the register plus its fields, are the same in both tables: `RESET_EN` 2, `RESET` 3, `CHAN_MODE` 6, `CONFIG` 5), so the block looks like the SHub's NI block (**inferred**). The field position does not rest on the sibling: the PROM's field table (entry for `OK` at `0xffc0ca08`, name offset `0x6110`, bit word `0x000b0000`) puts `OK` at bit 0, with bits 63:1 outside any field, and the same table gives `CHAN_MODE` bits 4:0, `CONFIG` bits 37:0 and `RESET` bits 1:0 as the SHub header does (**established** for the position, as a firmware data table; the sense, allow-warm-reset-to-reset, is the SHub header's and **inferred** here).
- The store is the step's whole effect on a port: write 0 to fence it (no warm reset received on that link resets the chip), write 1 to leave it open. **Inferred** from the SHub header text; nothing else in the PROM states what the bit does.
- Chain, innermost first: the 8-byte store helper `0xffa0e640` (`rsm 0x24000`, `st8` at `0xffa0e656`, `mf.a`; the debugger stop `0xffa0e650` is its bundle) is called at `0xffa0c65c` from the node-object write `0xffa0c560(route, nasid, offset, value)`, which is called at `0xffa6378c` from the TIO's fence method `0xffa63670` (slot `0x1f0` of the TIO class table `0xffbd8698`, descriptor `0xffc4c150`; `b6` at the stop). The method is called at `0xffa5167c` and `0xffa516dc` from `intcon_pttn_erect_reset_fences` (`0xffa51200`; the PROM's own name, from its two error strings), which prints "Erecting partition fences" (`0xffa5135c`) and "DONE" (`0xffa5152c`) and is called at `0xffa4873c` from the partition set-up `0xffa485a0`, called at `0xffad761c` from `main_three` (`0xffad7280`).
- The TIO method is the SHub method (`0xffa60410`) with another base: for port p = 0, 1 it stores to `0x40_d000_0010 + 0x2000 p` (the `0x40_0000_0000` marker is stripped by `0xffa0c560`, which forms `0x8000_0008_0000_0000 | NASID << 38 | offset`) for each bit p set in `mask & 0xff`, through the direct (global-window) path because the caller zeroes the route word of a numbered node; it returns at once unless bit 0 of its fourth argument (3) is set; the value is 0 when the operation argument is 1 and 1 otherwise.
- Read-back or poll: none. The store helper, the wrapper, both methods and `0xffa51200` read no device register, and the model run shows no device read between the stores. The PROM's only read of the TIO's registers is the port bring-up read through the route word (`0xffa61aa0` for a TIO), long before.
- Value 0 and reset: the 0 is operation 1, "fence", on the TIO's second port, which has nothing behind it (the same port whose `NI1` status line in the console reads "Hub got HW err accessing rtr."). It is not an artefact of the model's reset value: the mask comes from `0xffa50bd0`, which recomputes the port flags from the neighbour table just before the step (below), whatever the bring-up read returned. The reset value is **unknown**; 1 is the SHub register's header initial value and the model's hypothesis, not a source for the TIO.

**How the step picks its stores (established, from the listing and the run).** `0xffa51200` walks the PROM's node table (72-byte records; the table pointer comes from `0xffa1c2e0`, the count is at table `+0x10`). A record is used when its partition byte (record `+0x35`) equals the local node's and, for a chip that is not a router, its flag byte `+0x5b` has bit 0 clear; the working copy of its descriptor then gets a zero route word, so every store goes by NASID. Routers keep their route word (not read here). For each used record it asks the class for the port count (slot `0x188`, 2 for an SHub and a TIO), builds mask M with bit p-1 set for each port entry whose byte `+3` bit 1 is set, and calls slot `0x1f0` twice: `(descriptor, M, 1, 3, 0xff)` and `(descriptor, ~M, 2, 3, 0xff)`. Each used chip therefore gets exactly two stores, one per port: 0 to the ports in M, 1 to the others. A port entry's bit 1 is set by `0xffa50bd0` when the entry's neighbour index is -1 (nothing behind the port) or the neighbour is a non-router in another partition, and cleared when the neighbour is in the same partition; for a router in another partition it calls `0xffa4f9b0` and sets the bit when that returns 0 (not read). `0xffa50bd0` runs unless the partition check `0xffa50880` returned 1 (two records sharing a partition id), which sends the code to `0xffa50f00` (not read). A negative store result prints "Can't fence ports mask ..." or "Can't clear ports mask ..." and the loop goes on.

**The stores, in order, for two SHubs and a TIO (observed in the model run on cpu 0, ring of two nodes; all 8 bytes).** Records are in table order: the local SHub, the other SHub, then the TIO.

| # | Chip | Address | Register | Value | Why |
|---|---|---|---|---|---|
| 1 | SHub NASID 0 (local) | W `0x8000_0009_5000_2010` | `SH_NI1_LLP_RESET_EN` | 0 | operation 1, M = port 1: nothing behind NI1 |
| 2 | SHub NASID 0 | W `0x8000_0009_5000_0010` | `SH_NI0_LLP_RESET_EN` | 1 | operation 2, `~M`: port 0 |
| 3 | SHub NASID 2 | W `0x8000_0089_5000_0010` | `SH_NI0_LLP_RESET_EN` | 1 | M empty, so operation 1 stores nothing; operation 2 stores both ports |
| 4 | SHub NASID 2 | W `0x8000_0089_5000_2010` | `SH_NI1_LLP_RESET_EN` | 1 | same call |
| 5 | TIO NASID 1 | W `0x8000_0048_d000_2010` | `TIO_NI1_LLP_RESET_EN` | 0 | operation 1, M = port 1: nothing behind the TIO's second port |
| 6 | TIO NASID 1 | W `0x8000_0048_d000_0010` | `TIO_NI0_LLP_RESET_EN` | 1 | operation 2, `~M`: port 0 |

Stores 3 and 4 are on the other node's SHub, reached through the global window of NASID 2 (`0x8000_0000_0000_0000 | 0x8_0000_0000 | 2 << 38`); stores 1 and 2 use NASID 0's. Which SHub port faces which neighbour is not read here: the masks say only that the SHub 0 has one linked port and the SHub 1 and the TIO's port 0 are linked (two links: SHub 0 to SHub 1, SHub 1 to the TIO). After store 6 the step makes no further device access and prints "DONE". The next accesses of cpu 0 are the PROM's ordinary progress-write cycles (a read-modify-write of `0x1_5003_1500`, two 2-byte LED writes, the `0x1_101d_0188` lock read and `0x1_101d_0180` release, `0x1_5003_1540` read and write) and the console bytes of "DONE", all already answered by the model.

**What a model needs.** `TIO_NI0_LLP_RESET_EN` and `TIO_NI1_LLP_RESET_EN` as 8-byte storage in the TIO's global window, accepting stores 5 and 6. In the run, skipping exactly those two stores (the first store the model could not answer, then `0xd000_0010` with value 1, the next) lets the PROM print "DONE" and reach `Shell>`; no other TIO or SHub store was refused. A port link behind a flagged port would, on the SHub, stop delivering warm resets; the TIO needs no behaviour beyond storage until a guest warm reset is modelled. The stores before the TIO's are SHub registers that the SHub model already answers.

**The "io_mfg_info" line before it (established for the path, inferred for the effect).** `io_mfg_info` (`0xffaf1ee0`) reads the I/O board's EEPROM through the system controller: request code `0x0006` to destination `0x0ffff006` (`0x4ffff006` from the even-node path when the cached module type is neither `m` nor `o`; the L1 uses only the task number), four integer arguments (device id 1, or 98 when the module type letter the L1 reported is `o`; selector 2, the board information area; offset; length `0x40`), repeated at offsets `0x00`, `0x40`, ... until the reply's "bytes left" is 0. The run sent it with device id 1 at offsets `0x000` to `0x1c0`. The reply the PROM accepts is status 0, count 2: a "bytes left" integer and a raw block, together an IPMI-style board area whose bytes sum to 0 (details and the minimal reply in [the L1 request page](../../software/firmware/snprom/l1-requests.md#request-0x0006-in-io-discovery)). Any negative status, wrong tag or count, or a bad version, length or checksum makes `read_board_ia` fail; `io_mfg_info` then prints "io_mfg_info: Could not retrieve EEPROM info on nasid 0", empties the board string and returns, and its caller ignores the result. So the need is an L1 request, not a NIC read: the same request the earlier "init_klcfg_hub: Could not retrieve EEPROM info" line comes from (there on the node's own board). Harmless to the boot: the run printed it and still reached `Shell>`, and no brick or widget is skipped (the L1 request page, "Failures"). The effect is that the widget's klconfig record carries an empty manufacturing string and no laser number (`Laser:` is never parsed); what a guest does with that is not read. A valid board area from the L1 model removes the line.

**Not checked.** `0xffa50f00` and the router entries `0xffa4f9b0`, `0xffa4fb40`; which SHub port faces which neighbour; whether a TIO-side hardware warm reset clears these registers (no source); the SAL runtime, which may write the registers later.

## 15. Boot-path steps after the TIO set-up on the way to `Shell>`: the clock check, the serial number, and what the TIOCA sees

Same image and method as above (flat `shub1snprom.bin`, SAL 5.04, `ia64-linux-gnu-objdump`; the FIT components were also cut out and searched for strings). A model run
of this image reached the EFI shell with the TIO, a TIOCA on corelet 2 and an OPbrick PIC present, and printed the two lines below. A model run shows model behaviour, not
hardware; the reads here are of the image.

### 15.1 The clock check and "clock is bad" (established; harmless)

- **Code.** The print is at `0xffaf119c` (the format string "%I: clock is bad" is built at `0xffaf0ffc`), inside the clock check `0xffaf0f10`, called from `0xffaa715c`.
  That check is the last step of the board-walk clock distribution described in [the boot sequence page](../../software/firmware/snprom/boot-sequence.md#the-clock-distribution-at-the-board-walk).
  `%I` prints the node's name, here the TIO's `module/001l02/slab/1/xtalk`.
- **Test.** `0xffaf1910` (call at `0xffaf0fcc`) reads the master node's clock counter, writes that value `T` into every other node's counter through class slot `0x150`
  (the TIO's is `0xffa98de0`, a store to register `0x901c_0000` of the node) and returns `T`. `0xffa0db90(5)` (call at `0xffaf0fec`) waits 5 microseconds of the master's
  clock. The loop then reads each node's counter through class slot `0x160` (call at `0xffaf114c`; the TIO's is `0xffa98f30`, one 8-byte read of the same register) and
  compares `cmp.ltu T < value` (`0xffaf1150`). A value that is not strictly greater than `T` falls through. For an odd NASID (`and r14=1,r35` at `0xffaf1160`) the
  fall-through prints and goes on to the next node (`0xffaf11b0`); for an even NASID it takes the branch at `0xffaf117c` to `0xffaf11d0` and marks the node's hub
  components bad (status 211).
- **What the model must return.** A TIO register `0x901c_0000` that behaves as a counter: after the PROM stores `T` it must read greater than `T` five microseconds
  of the master's clock later. As plain storage it reads back `T`, and the check prints. A counter that advances at the SHub's 20 MHz (50 ns) passes; the TIO's rate
  and whether it counts without a separate enable are unknown (the TIO's own control register `0x9006_0700` is written by slot `0x140`, as for the SHub).
- **Rate, enable and readers:** [rtc.md](rtc.md) (inferred 20 MHz from the period the PROM writes into `0x9006_0700`; Linux reads no TIO counter).
- **Harmless?** Yes for boot: the odd branch only prints and stores nothing (the status 211 branch is the SHub's). Evidence: the model run printed the line and went on to `Shell>`. Whether Linux reads the TIO counter is not established (the SHub counter is the clock source).

### 15.2 The system serial number request (established)

- **Code.** `0xffaa9d70` asks the L1 for the system serial through `0xffa7dda0` (call at `0xffaa9e3c`) and prints the warning at `0xffaa9ebc` when the wrapper returns
  non-zero. The simulator CPU-id signature skips the print and selects the default `N0000105`; without it the default is `00000000`, which the "Altix IO Topology Information" table shows as `Serial Number:00000000` (corrected and extended in [the system serial page](../../software/firmware/snprom/l1-system-serial.md)).
- **Request.** L1 request code `0x0008`, no arguments, to destination word `0x0ffff006` (the open target `0x0ffff000` ORed with 6) on the master node's own L1 link
  (the C-brick's L1, rack 1 bay 1 on the model run). The wrapper opens the link (`0xffa819c0`), builds the frame with code 8 and zero argument slots (`0xffa81f40`, call at
  `0xffa7de3c`), sends it with the 3 s timeout wrapper (`0xffa82c10`) and interprets the reply with `0xffa82270` (call at `0xffa7decc`). It is sent once, with the `0x0012` and `0x0010` group of
  [the L1 request page](../../software/firmware/snprom/l1-requests.md) (item 16).
- **Reply needed.** Status 0, argument count 1, one argument of tag 1 (a NUL-terminated string), in a frame with header byte `0x20 | open handle` as for every other reply. The
  string is copied into a 16-byte scratch buffer of the caller, so at most 15 characters, and the routine that consumes it (`0xffaa9b50`) steps over 9 bytes, so a serial of
  8 characters fills it exactly; a shorter string is not refused, the routine then reads bytes past the terminator (the 15 and the 8 are inferred from the frame layout and the loop count; a real serial is 8 characters in the PROM's own defaults). Any other status (the `-104` a blank L1 returns, `-101` for an unknown request) or a different argument count or tag selects the default text and the warning; it is
  not fatal (a model run printed it and reached `Shell>`). What the real L1 returns (its format) is not read here: route, the sysco L1 firmware reading for request `0x0008`.

### 15.3 What the PROM and the EFI do to a TIOCA after the identification read

The identification read is the 4-byte `ld4.acq` of the corelet window's offset 0 ([section 3](#3-corelet-probing-and-the-0xe020-test-established)); part `0xe020` with the L1 slot letter
`l`, `^` or `b` leads to the steps below. Registers are the TIOCA block ([TIOCA registers](../tioca/registers.md)); all are 8-byte accesses through the corelet window.

1. **Probe, `ca_discover` (`0xffaf23f0`) through `tioca_probe` (`0xffaf20e0`), once per function it reads (function 0 for the vendor and device words).** W `0xb0` `pcierr_type` := 0;
   W `0x58` `int_status_alias` := 1; then the 2-byte configuration read at window `+ 0x101_0000 + func << 8 + reg` through the protected read `0xffaeb170` (registers 0 and 2);
   R `0x50` `int_status` bit 0. If it is set: R `0xb0`, bits 49:40 must be `0x8000_0000_0000` (bit 47, master abort) or the PROM prints "tioca_probe of addr ... resulted in
   unexpected ca_pcierr_type"; then W `0x58` := 1, W `0xb0` := 0, W `0xb8` `pcierr_addr` := 0 and the value is forced to all ones. Unlike the later configuration reads, this probe does
   not touch `int_mask`. Needs a KLSTRUCT_TIOCA record of revision 2 or more.
2. **Attach, `tioca_attach` (`0xffb60ea0`), reached through the match registry (the trigger is the first I/O information call, inferred):** the rows of [section 4](#4-tioca-set-up-by-the-prom-register-by-register-established-roles-from-the-kernel-header)
   in order: W `0x58`, `0x68` all ones; W `0x70`, `0x90`, `0x98` 0; TIO `0x9007_1a00` := 0; then `0xb0` 0, `0x88` all ones, `0xb8`, `0xa8`, `0xa0` 0, and `0x90`, `0x98` 0 again; the array writes at window `+0x2_0000`
   to `+0x3_1fff` (so those offsets must accept 8-byte stores); R/W `0x08` `control1` (clear bits 6:0); R/W `0x10` `control2` (clear 25:16, set 52:40 to `0x1ff`, and 35:34 cleared for revision 1 or 2).
3. **Error interrupt, `tioca_error_intr_init` (`0xffb7d510`):** W `0x48` `err_int_dest_addr` (vector 53 and the Crosstalk address); W `0x78` `int_mask` := `0xffff_ffff_ffdf_c01e`.
4. **Function probing and BAR set-up, `tioca_pci_init` (`0xffb7a680`):** for each configuration access through `tioca_pio_safe` (`0xffb7e9b0`, the only caller is the one at `0xffb7a7ec`): R `0x78`; W `0xb0` := 0; W `0x78` with bit 0 set (only when it was clear, put back after the access); W `0x58` := 1; the access itself (4-byte for the vendor/device word, with the TIO `0xb000_8100` bracket for revision 1 or 2 on the I/O window); R `0x50` bit 0;
   on error R `0xb0` and the bit 47 test as above, then W `0xb0` := 0, W `0x58` := 1, W `0xb8` := 0. Then the BAR size and assign writes, the command register, and for an AGP-capable card
   R/W `0x08` (the calibration field and the AGP command). Interrupt allocation writes `0x38` or `0x40` and edits `0x78`.
5. **The EFI core carries no TIOCA register code.** Its strings name `AltixPciRootBridge`, the IOC4 and Qlogic pass-through drivers and its own copies of the PIC accessors only. It reaches
   a TIOCA bus through SAL: `SN_SAL_IOIF_GET_PCIBUS_INFO` (`0x0200_0056`, immediates at `0x20986` and `0x36076` of the EFI core) and standard `SAL_PCI_CONFIG_READ`/`WRITE`
   (`0x0100_0010`/`11`, `Ia64PCIRead` and its writer in the core; `SalProc` call at `0x1f53c`), which the SAL runtime hands to the PROM's physical-mode handler. The route from
   there to the TIOCA's configuration methods (`tioca_config_get`/`set`, `0xffb7b620`, `0xffb7b850`) is found but not decoded: they read the window with plain loads and, gated on two bytes of the bus record
   (`+616`, `+618`), read and write back a stacked temporary twice around the access. So what the EFI makes the TIOCA see is configuration cycles at the window addresses of item 4, with no register writes of its own until
   those methods are read.

**Linux's TIOCA provider after that, in order of first access** (linux-sn2 `arch/ia64/sn/pci/tioca_provider.c`, `tioca.h`, `tioca_provider.h`, pin `69571599c577`; established as code). `tioca_bus_fixup`
touches no register; `tioca_gart_init` then does: RMW `0x08` `control1` (set bit 42); RMW `0x10` `control2` (clear 33:32, set 2 there, clear 35:34); W `0x58` and W `0x68` (bit 4, the GART fetch error);
RMW `0x78` (clear bit 4); W `0x28` `gart_aperature`; W `0x200` `gart_ptr_table` (`address | 1`). Later: `tioca_tlbflush` RMW `0x10` (revision A only, bit 36 plus a read back), `tioca_fastwrite_enable` RMW
`0x08` (bit 6), `tioca_dma_d48` R `0xe8` `agp_dma_addr_extn`. Nothing else is read or written; the error handler makes one firmware call. All of these need only plain read/write storage.

## Differences between our two pages, and what really differs in the firmware

Several items first appeared as differences only because the SHub 2 page had not listed them. The SHub 2 10.54 image has all of these as well: the ITTE map writer
(above), the bit-58 read-modify-write of `0x901d_0080` (`0xff4e02cc` calls `0xff419090`), and the slot `0x228` sequence with the L1-word read-modify-write and the cpuid test
(`0xff4a5010`). The SHub 2 page now lists them. The firmware differences found are:

- the identity-read offset: `0x1_0000_0000` here, LB `0x8000_0000` there;
- bit 38 in the table and immediate offsets here (a marker the accessor strips), against the explicit chiplet bit there.

What this page adds that the SHub 2 page lacks: the TIOCA attach and probe register stores (section 4), `tio_eint_init` and `tio_intr_init`, and the TIO interrupt slots.
The tables at `0xffbdd0c8` and `0xffbdd5f0` match the SHub 2 tables as sets, with the same values.

## Unknowns and what would settle each

- **The reset value of `TIO_NI0_LLP_RESET_EN` and `TIO_NI1_LLP_RESET_EN`.** The SHub register's header initial value is 1; no source states the TIO's, and the PROM does not depend on it (section 14). Route: a TIO register specification, or a read on hardware of the port bring-up's value before any PROM store (needs approval; it is a reset value only if nothing earlier in the PROM's start-up wrote the register).
- **SAL 4.65 and 4.90.** Not read. Route: read `snprom-10.15` and `10.40` `snprom.bin` with the same slot addresses (4.65 `tio_init` is `0xffaadfd0`).
- **Which segment/bus mode a Prism ends in, and the slab of its TIOCA.** Mechanism read (section 7.6): segment mode unless the kernel passes `max_segment_number` 0 and never sends feature 3. Still open: which of the two the 2019 Prism kernels sent, the first caller of `0xffb2d450` with a zero third argument, and the SAL `0x0200_0065` read side (`0xffb60170`). Route: the kernel in the 2019 logs, then read `0xffb60170` and the boot-time I/O initialiser.
- **The TIOCA register base value in `record+0x20`** (whether bit 63 is present) and the legacy I/O and memory bases. Route: decompile the corelet map method behind `(corelet+0x18)->+0x18` and the PIO allocator `0xffb3cca0`.
- **How standard SAL PCI configuration calls reach `tioca_config_get`** (`0xffbd43a0` strings; the methods are at `0xffb7b620` and `0xffb7b850`, found in [section 15.3](#153-what-the-prom-and-the-efi-do-to-a-tioca-after-the-identification-read) and not decoded). Route: the dispatcher that serves SAL function `0x01000010`; the immediate `0x1000010` found in SAL_B is a firmware-global address, not the function number.
- **Hardware behaviour for an absent corelet (the ID word, and whether the SAL machine-check path recovers a refused 4-byte load at `0xffaaef86`), an absent PCI function, and the reset values of every row.** Route: a TIO and TIOCA register specification, the machine-check handler in the SAL runtime, or a hardware capture. Model runs show model behaviour only.
- **What the TIO does on a write to `0x9000_1000 + 0x100 i`, and the three extra offset lists** `0xffbdeed8`, `0xffbdf2a8`, `0xffbdf628`. Route: a TIO register specification, the error-handler consumers.
- **Who writes `agp_dma_addr_extn` (`0xe8`) and whether a model must pre-set it.** Searched the PROM and linux-sn2: no writer (section 7.5). Route: a TIO or TIOCA register specification, a hardware read of the reset value (needs approval), or the SGI graphics kernel module if it can be found.
- **How the TIO number is chosen and which L1 a TIO request reaches.** Section 7.2 and 7.4: the base and granule in `intcon_assign_numbers`, the `+91` bit 0 clear between numbering and early init, the host search for a memless node (`0xffaa95a0`, `0xffaa98c0`: read in [section 10](#10-the-host-search-for-a-headless-node-no-tio-lboard-and-unable-to-find-host)), and the system-controller transport (`0xffa8ca50`, `0xffa7d1f0`: read in [the word-link page](word-link-shub1.md)). Still open: the base and granule and the `+91` bit 0 clear. Route: a capture of a Prism boot console with the "Set up ..., nasid %d" lines.
- **Whether the rows are enough for a Linux login.** A model run of this image reached `Shell>` (section 15) and a model run booted a Linux image to its login prompt; both are model behaviour, and this page reads the image only. Route: the model's own run record, not hardware.
