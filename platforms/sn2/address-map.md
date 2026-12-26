# SN2 node physical address map

How an Altix (SN2) processor, SHub or TIO forms and decodes an address: the node number, the address-space selector, the local and global register windows, memory aliases, I/O windows and the DMA address a bridge sees. Everything is read from SGI's own Linux platform headers and setup code for SN2 (Linux v5.3, `arch/ia64/include/asm/sn/addrs.h` and `arch.h`, plus the setup, I/O and DMA code that uses them). That source is the vendor's software and defines these facts, so they are **established** as definitions of what the kernel computes. What the hardware does with a given address is **inferred** from those definitions and says so. The SHub 2 values come from the SHub 2 PROM, read in [devices/shub/shub2.md](../../devices/shub/shub2.md); no hardware read is held. See [questions/sn2-address-map-open.md](../../questions/sn2-address-map-open.md) for what that leaves open.

The shape is the same family as the Origin 3000's Bedrock node (a NASID in the high bits, a per-node offset below it), but the field positions, the window offsets and the chip are different; do not carry Bedrock numbers over ([ip35 address map notes](../ip35/nasid-numbering.md) are a separate machine). See [../../devices/shub/README.md](../../devices/shub/README.md) for the chip.

**PROM view.** The SHub 2 first-stage firmware (SAL_A) uses only the local MMR window (`0x2_0000_0000 + offset`, with bit 63 set for uncached access in physical mode). The SHub 2 SAL runtime, which runs later, also uses the global window (`0x3_0000_0000`), for example for the firmware flag register at `0x3_101d_0300` and the registers at `0x3_101d_0280` and `0x3_901d_0000` (established as constants in the 1.40 runtime's chipset functions). The SHub 1 firmware uses `0x80_0000_0000 + offset`, with the offsets the kernel header gives for SHub 1 (for example `0x81_101d_0080` is offset `0x1_101d_0080`). `SN_SAL_GET_SN_INFO` in the SHub 2 build computes the NASID width and shift from the register at `0x2_2011_0000`: mask `(1 << (V + 10)) - 1`, shift `40 - V`, V from 0 to 4 (established as the firmware's computation, [devices/shub/shub2.md](../../devices/shub/shub2.md#nasid-shift-and-mask-established-as-the-firmwares-computation); what V is on hardware is unknown): [software/firmware/snprom](../../software/firmware/snprom/README.md).

## What software is told, and what it assumes

The kernel does not hard-code the node number field. It asks firmware once per CPU (SAL call `SN_SAL_GET_SN_INFO`, see [../../software/firmware/snprom/sal/README.md](../../software/firmware/snprom/sal/README.md)) and keeps the answer in a small per-CPU record:

| Field | From | Meaning |
|---|---|---|
| shub2 | v0 bits 7:0 | 0 for SHub 1, 1 for SHub 2 |
| nasid mask | v1 bits 15:0 | width of the node number, as a mask, for example 0x7ff for 11 bits |
| nasid shift | v1 bits 23:16 | bit position of the node number's lowest bit. The comment in the header says bits 23:15; the code that takes the field uses bits 23:16 |
| as shift | the kernel | nasid shift minus 2 |
| system size, sharing domain size, region size, coherency id, partition id | v0 | log2 of maximum nodes, log2 of nodes per sharing domain, region size, coherency domain id, partition id |

If the call is not implemented (an old PROM) the kernel falls back to SHub 1 with mask 0x7ff, shift 38, system size 10 (a thousand nodes), sharing domain size 8, and takes the region size from the SHub identification register. Those fallback numbers are the only concrete values for the fields the sources give. Established as the fallback; whether real SHub 1 firmware reports the same is **inferred**. For SHub 2 the kernel sources give no values; the SHub 2 PROM computes shift `40 - V` and mask `(1 << (V + 10)) - 1` from a register (V from 0 to 4, so 10 to 14 NASID bits; established as the PROM's computation, see [devices/shub/shub2.md](../../devices/shub/shub2.md)); which V a real chip reports is unknown.

## Anatomy of a node address

Below, N is the nasid shift (38 in the fallback), A = N - 2 is the address-space shift.

```
 63 61 60 ...      N+k-1 .. N   N-1 .. A    A-1 ........ 0
+-----+------------+-----------+-----------+-------------+
| rgn |  (zero)    |   NASID   |    AS     | node offset |
+-----+------------+-----------+-----------+-------------+
```

- **Region (bits 63:61).** The IA-64 virtual region. The kernel sees physical memory through region 7 (cached, `PAGE_OFFSET`) and I/O through region 6 (uncached, `__IA64_UNCACHED_OFFSET`, 0xc000...). The same node addresses are used in physical mode with bit 63 set for uncached access; the kernel's TLB-purge code does this, and the register stores it makes through `GLOBAL_PHYS_MMR_SPACE` carry region 4's base (bit 63 set) as the physical uncached attribute. The region bits are cleared when the kernel converts a virtual address to physical (`TO_PHYS_MASK`).
- **NASID.** Node number. Even NASIDs are SHubs (processor and memory nodes); odd NASIDs are TIOs. The macro `IS_TIO_NASID` tests bit 0, and the header says so ("low NASID bit is 0: memory and SHub MMRs; low bit 1: TIO"). Memory-less or processor-less SHubs exist ("headless nodes") and get compact node numbers after the populated ones. The maximum node number is 16383 (`MAX_NUMALINK_NODES` 16384, the TIO DMA format has 14 bits of it); the fallback mask is 11 bits wide.
- **AS (2 bits at A).** Address-space selector, used when the NASID is a SHub's. Same values on both chips:

  | AS | Name | Kernel macro | Meaning |
  |---|---|---|---|
  | 0 | local resources and MMR | none | registers and special spaces; see below |
  | 1 | GET | `AS_GET_SPACE` | the header calls it "GET space"; no use in the kernel files read, role unknown |
  | 2 | AMO | `AS_AMO_SPACE` | atomic memory operations (fetch-and-op, "fetchop"); used by the special memory driver and the cross-partition code; encoding below |
  | 3 | cacheable memory | `AS_CAC_SPACE` | ordinary cached memory |

  The cached kernel mapping is `PAGE_OFFSET | AS_CAC_SPACE | physical`; the AMO mapping is `uncached | AS_AMO_SPACE | physical`. So the physical address the processor emits for ordinary memory has AS = 3, and the kernel's "physical address" for the same byte has AS = 0 (`TO_PHYS` removes both region and AS bits). This is how three different views of one byte of memory are selected; whether AS = 1 and 2 reach the same DRAM line through different controllers is inferred from the names.
- **Node offset (A bits).** Byte offset in the node: 64 GiB with the fallback shift. The same offset is used to index memory, AMO, GET and (in the local resources space) registers.

### Short answers: the NASID field, the "address-space bits 49:48" and which space decodes what

- **NASID position and width (established as the fallback, inferred for real firmware).** Bits 48:38 (11 bits) for SHub 1 with the fallback values, taken from `GET_SN_INFO` on a PROM that supports it; the SHub 1 PROM itself reads the node number from bits 42:32 of the SHub identification register ([boot sequence](../../software/firmware/snprom/boot-sequence.md)). SHub 2 uses shift `40 - V` and mask `(1 << (V + 10)) - 1`, so the field always ends at bit 49 whatever V is.
- **Bits 49:48 are not address-space bits.** The address-space selector is the two bits at N - 2 (bits 37:36 with the fallback). Bit 48 is the top bit of the SHub 1 NASID field, bit 49 is zero for SHub 1, and on SHub 2 bits 49:48 are the top bits of the NASID. A reading of 49:48 as an address-space field does not fit the headers.
- **Which space decodes what.** Cached node RAM is AS 3 (`PAGE_OFFSET | AS_CAC_SPACE | physical`); the uncached alias of ordinary memory and the MMRs sit in AS 0 (local MMR window `0x80_0000_0000 + offset`, global window `0x8_0000_0000` + NASID); AMO is AS 2 (uncached only). The flash is not in a node's RAM window: the PROM reaches it in the compatibility space at `0xff80_0000` to `0xffff_ffff` (uncached through bit 63) and per node at `(nasid << 38) | 0x8000_000f_ff80_0000`.
- **After the PROM changes NASID (q: is RAM at 0 or the NASID 0 window still reachable).** On a lone node the NASID is 0 (inferred), so nothing moves. Low RAM stays reachable through the AS 0 node field 4 alias (`1 << 40`, "local memory regardless of node id"), which the PROM uses for the SAL shadow copy at `0x100_00a0_0000` and for the pointer table at `0x1000000`; the NASID does not enter those addresses. Progress 0x23 is the remote-memory notification, not the NASID choice: the install is progress 0x59, 0x5a, 0x1f, 0x20 ([NASID change](../../software/firmware/snprom/boot-sequence.md#the-nasid-change-and-the-start-of-main_three)). The PROM numbers type 1 node records 0, 2, 4, ... from the defaults `NASIDOffset` 0 and `NASIDStride` 2, so the choice reads as the node's position in the PROM's node list, not a hardware strap (inferred from the code; the L1 and slot inputs are not excluded).
- **What covers RAM at `0x4000000` on a real 350.** See the [EFI memory map on a lone node](../../software/firmware/snprom/efi-boot.md#efi-memory-map-on-a-lone-node).

### AMO space (AS = 2)

Each atomic variable takes a 64-byte line of which the first eight bytes are the variable; the remaining address bits select the operation (kernel header for the special-memory driver). The offsets and macro names are established as the encodings the kernel issues; the operation column is **inferred** from the macro names (the header comment describes only the variable layout):

| Access | Offset added to the address | Operation |
|---|---|---|
| load | 0 / 8 / 16 / 24 | read, read and increment, read and decrement, read and clear |
| store | 0 / 24 / 32 | write, AND into the variable, OR into the variable |
| store | 56 | clear the cached copy (named `FETCHOP_CLEAR_CACHE` in the header) |

The same cache line is also reachable cached, through AS = 3. The header warns that a line used for AMO variables must not hold anything else: if the cached alias is modified and written back it overwrites the uncached value. On SHub 2 the kernel clears the SHub's AMO cache by loading four lines from a scratch page through AMO space before it zero-fills memory with the block transfer engine (`SH2_AMO_CACHE_ENTRIES` 4); SHub 1 does not.

### AS = 0: local resources, MMRs and compatibility

The header comment describes AS = 0 as "local resources and MMR space": if the top bit of the node offset is clear it is local resources space, and there the node-number field is reinterpreted as a space id: **0** the IA-64 and NT compatibility space, **2** the local MMR space, **4** local memory regardless of the local node's id. If the top bit of the node offset is set it is global MMR space. The constants agree with that reading for SHub 1 and the fallback shift:

| Constant | SHub 1 | SHub 2 |
|---|---|---|
| `LOCAL_MMR_OFFSET` | 0x80_0000_0000 (node field value 2 at shift 38) | 0x2_0000_0000 |
| `GLOBAL_MMR_OFFSET` | 0x8_0000_0000 (top bit of a 36-bit node offset) | 0x3_0000_0000 |

For SHub 2 the constants sit well below any plausible NASID field, so the node-field reading does not apply; with the PROM's shift of 36 to 40 the AS field starts at bit 34 to 38, so both offsets lie inside the node offset. Bit 33 then selects MMR space and bit 32 "use the NASID field" (**inferred**: the only reading that fits every address constant, [devices/shub/shub2.md](../../devices/shub/shub2.md); no document states the decode). The kernel forms register addresses as:

- local: `uncached | LOCAL_MMR_OFFSET | register` (used for the real-time clock, event register and LEDs, where "this node's" copy is wanted)
- global, on a given node: `uncached | GLOBAL_MMR_OFFSET | (nasid << N) | register`
- global, physical mode: the same with bit 63 set in place of the region
- remote SHub 1 with a register offset that does not have bit 32 set (the II block, 0x400000 and up): small window 1 plus 0x800000, i.e. `global node base + 0x1000000 + 0x800000 + register`, which puts the II registers 0x1c00000 into a node's global window; offsets with bit 32 set (processor interface, memory/directory, local block, the clock, purge and IPI registers, all of SHub 1's non-II MMRs) go to `global node base + register` directly. Header comment: "non-II MMRs start at the top of the big window space (4 GiB)".

For TIOs the macros differ: on SHub 1 TIO register addresses use the same global form; on SHub 2 they are `uncached | (nasid << N) | register | (1 << A)`, i.e. with the lowest AS bit set (**inferred**: the header calls the two AS bits of a TIO address a chiplet id, 0 for the TIO local block and 1 for the "ICE"; TIO pages are the I/O stream's).

## I/O windows (SHub 1)

A node's global window also carries the I/O space (all in `global node base`, which is `uncached | GLOBAL_MMR_OFFSET | NASID << N`):

| Window | Size | Where | Notes |
|---|---|---|---|
| Small windows | 16 MiB each (`SWIN_SIZE_BITS` 24) | base + widget << 24, widget 0 to 15 | one per Crosstalk widget; widget number mask 0xf |
| Big windows | 512 MiB each (`BWIN_SIZE_BITS` 29) | base + 512 MiB + window << 29 | seven translation entries in the II map them; window number is three bits |
| Small window 0 | 16 MiB | stands in via the top big window | the kernel treats `HUB_NUM_BIG_WINDOW` (6) as the surrogate for small window 0, to work around a processor-interface defect (header comment) |

The II translation table (see [../../devices/shub_ii/README.md](../../devices/shub_ii/README.md)) maps each big window to a 48-bit Crosstalk address: the header text says five offset bits are joined to the 29 window-relative bits, so a big window reaches 16 GiB of a widget in the header's M-mode figure (the same comment gives 8 GiB for N-mode: 28 bits plus five, plus an I/O space bit; which mode applies to the fallback layout is unknown), of which only a fraction is addressable. A bridge's registers are in its widget's small window; the PROM hands the kernel the ready-made base (`bs_base` in the bus record) and the kernel does not compute it.

## TIO address space (the SHub 2 formula; SHub 1 TIO uses the global form above)

| Constant | Value | Meaning |
|---|---|---|
| `TIO_IO_BASE(n)` | `uncached | n << N` | base of a TIO's address space |
| `TIO_SWIN_SIZE_BITS` | 28 | small windows are 256 MiB |
| `TIO_SWIN_WIDGET_MASK` | 3 | four small windows, widgets 0 to 3 |
| `TIO_BWIN_SIZE_BITS` | 30 | big windows are 1 GiB |
| `TIO_BWIN_WINDOW_SELECT_MASK` | 7 | window number, three bits |
| `TIO_HWIN_SHIFT_BITS` | 33 | selector for "H windows": `node offset >> 33` |
| Coretalk address | nasid at bit 40 (mask 0x3fff), chiplet id at bit 38 (mask 3), node offset below bit 38 (mask 0x3fffffffff) | address format as seen by a TIO's core |

The header says a TIO address has its top node offset bit set and a two-bit chiplet id in place of AS: 0 for the TIO local block (MMR access), 1 for the "ICE" chiplet (coretalk access). TIO internals belong to the TIO device pages, written separately.

## DMA addresses seen by bridges

PIC (the PCI-X bridge reached through SHub) gets a 64-bit crosstalk address from `PHYS_TO_DMA`: remove the region and AS bits, keep the offset, and move the node number down two bits (`((x & NASID_MASK) >> 2) | NODE_OFFSET(x)`), so the node number occupies bits N-2 upward in the DMA address, the position the AS bits held in the processor address.

TIOCP, TIOCA and TIOCE get `PHYS_TO_TIODMA`, which differs by chip:

- SHub 1: `(nasid << 40) | node offset`. Established.
- SHub 2: `(nasid << 40) | network address`, where the network address keeps the low N-4 bits of the physical address and moves the next two bits (the "bank" select) up to bits 37:36. Established as the macro; the meaning of the bank bits is **unknown**.

The block transfer engine's source, destination and notification address have the AS bits cleared before being written, and on SHub 2 pass through the TIO conversion above.

## Memory and the physical address handed to the kernel

Firmware describes node memory to the kernel through the standard EFI memory map and ACPI tables (SRAT proximity domains): the kernel maps proximity domain to NASID with `pxm_to_nasid`. The physical addresses in these tables are node addresses without region or AS bits, as the kernel's `TO_PHYS` defines. How much memory per node and how the PROM lays it out inside the 64 GiB offset (hole sizes, interleave) is not in the code read; **unknown** (see the question page).

## Simulator and legacy I/O (informational)

- Legacy VGA ports and the PCI legacy I/O window are mapped by firmware; the kernel gets the base from the bus record (`bs_legacy_io`, `bs_legacy_mem`) and ORs in the uncached region. On SN2, ports below 64 KiB other than the VGA ranges point at nothing.
- Under the SGI simulator the kernel maps legacy ports at `0xc0000087cc000000` (SHub 1) or `0xc00000028c000000` (SHub 2) ORed with the port number with its low two bits dropped and shifted left 12 (the IDE ports 0x1f0 to 0x1f7, 0x3f6 and 0x3f7 also get the port number ORed in). Simulator-only; recorded for completeness.

## Accesses to undefined MMR offsets

The installer kernel's uncached byte loads of physical `0x1_008e_1610..17` ([installer hang](../../software/linux/installer-hang-under-relocation.md)) are not in MMR space, and what SHub 1 answers to an address nothing decodes is not in any source read.

**Decode (SHub 1, shift 38).** `0x1_008e_1610` has the node field 0, AS 0 and bit 35 clear: local resources space, node field 0, the IA-64 compatibility space of the [AS = 0 table](#as--0-local-resources-mmrs-and-compatibility) (established as arithmetic over the header's layout). The register offsets `0x1_xxxx_xxxx` (the MD, PI, LB, XN blocks) are reached only with bit 35 set (global window) or node field 2 (local window), so the same offset bits with those selectors would have been a register; without them it is not. Every RAM descriptor the PROM builds is AS 3 (`0x30_0000_0000` and up, [efi-boot.md](../../software/firmware/snprom/efi-boot.md)); the compatibility space holds only the 16 MiB alias at `0x100_0000`, the flash at `0xff80_0000` and the port-space window, all below 4 GiB. The PROM's second flash address, `0xf_ff80_0000`, has bit 35 set and so lies in the global window, not here. An offset above 4 GiB in that space has no occupant in any source (inferred: a hole). Had bit 35 been set, `0x1_008e_xxxx` would still be a hole: the registers held here for that range run to `0x1_0006_a000`, the next is at `0x1_1000_0000`, and nothing sits at `0x1_0183_0200` (inferred, from the 2.4 header).

**Response.** Not established. What the sources say:
- `SH_PI_ERROR_SUMMARY` bit 25, `ADDR_ACCESS`, is described as "Access to Address is not supported", next to bit 24 `REQ_FORMAT` ("FSB request format not supported") (SGI Linux 2.4 `include/asm-ia64/sn/sn2/shub_mmr.h`, line 7791; established). That is the processor-interface name for this case.
- Every `SH_PI_*_ERROR_MASK` bit masks detection of its source, INIT all ones. The SHub 1 PROM writes `SH_PI_ERROR_MASK` (`0x1_2005_0a80`) with `0x1_8320_0000` early and `0x8320_0000` later, which keeps bits 31, 25, 24 and 21 masked: `livelock`, `addr_access`, `req_format`, `hung_bus` ([prom-reset.md](../../devices/shub/prom-reset.md), table after `0xffa23600`). Set `AttrCheck` and the value is `0x8020_0000`, so `addr_access` and `req_format` are then detected. So on the default PROM path `addr_access` is not detected (established: shipped firmware, by address; the mask semantics are the header's wording). I did not re-read these writes in Ghidra for this entry.
- A store to an undefined offset inside a decoded block (`0x1_1005_0608`, local block) is answered with an error reply: `pio_write_status` bit 2 (`write_error`) sets, `pi_error_detail_1` and the local block's detail words record the address, and the PROM reads them back and clears them with no machine check (established, [prom-reset.md](../../devices/shub/prom-reset.md), forced PIO write error). That is a posted write inside a decoded block, not a load to a hole.
- The Linux SN2 kernel (v5.3 `huberror.c`, `mca.c`) handles II and TIO errors and passes platform error records to the PROM; it names no PI address-access error and decodes none. It panics only for a fatal II or TIO status returned by `SN_SAL_HUB_ERROR_INTERRUPT`.

**Unknown:** what an uncached 1-byte load at `0x1_008e_1610` returns on SHub 1 (data, an error reply or no reply); it would be settled by a read-only probe of an idle Altix 350 or an SGI SHub 1 specification.

**Not found (detail):** what a load to a hole returns (data, error reply, or no reply), whether a masked `addr_access` still completes the bus cycle with a reply, whether a 1-byte access to an MMR differs from 8 bytes, and which error events reach the processor as a machine check rather than an interrupt (`event_occurred` and the error interrupt mask `0x7ef` exist, the map from PI summary bits to them does not). That real Altix machines survive the load is a premise from the installer notes, not something a source here shows.

**Smallest approximation for a model (inferred, not hardware behaviour).** Complete an uncached load to an unmapped address in the local node's AS 0 space with the access width's worth of zero bytes, raise no machine check and no interrupt, and set `SH_PI_ERROR_SUMMARY` bit 25 (with `first_error` and detail) only when bit 25 of `SH_PI_ERROR_MASK` is clear, which the PROM leaves set. Count the access so a stray guest read stays visible in the model's log. The unwind table end the installer kernel builds from these bytes is used only to match kernel backtraces, so any completed value lets it boot. A discriminating test would be a real node read of an AS 0 offset above 4 GiB; none is held.

## NASID 0's global window on SHub 2

`0x3_0000_0000`, NASID 0's global window, lies inside the hole a node has from 4 GiB to 32 GiB. The PROM moves a node off
NASID 0 and then stores to the one that keeps it, so the node must pass the access through (inferred from software;
reported by the QEMU `sgi-origami` commit d1f6a6f76e45).

## Established versus inferred, in one list

- Established: the AS values and names; the field shift relation `AS shift = NASID shift - 2`; the local and global MMR offsets for both chips; the window sizes; the DMA conversion macros; the fallback field values; the SHub 2 PROM's shift `40 - V` and mask `(1 << (V + 10)) - 1`.
- Inferred: the node-field reading of AS = 0 on SHub 1; what AS 1 (GET) is; why the II lands at 0x1c00000; the TIO AS-bit reading on SHub 2.
- Inferred, SHub 2: the bit 33 and bit 32 decode of the local and global MMR windows.
- Unknown: which V a SHub 2 chip reports; the memory layout inside a node's offset.

## Source checks

Checked against Linux v5.3 `addrs.h`, `arch.h`, `shubio.h`, the SN2 setup, BTE, I/O and driver code that uses them, and `mspec.c`; matching:

- Field relation `AS shift = NASID shift - 2`, the 2-bit AS mask, AS values 1, 2 and 3 and their macros, `TO_PHYS_MASK`, `CAC_BASE`, `AMO_BASE`, `IS_TIO_NASID` (bit 0), `NODE_OFFSET`, and the 64 GiB size at shift 38.
- `SH1_LOCAL_MMR_OFFSET` 0x80_0000_0000, `SH2_LOCAL_MMR_OFFSET` 0x2_0000_0000, `SH1_GLOBAL_MMR_OFFSET` 0x8_0000_0000, `SH2_GLOBAL_MMR_OFFSET` 0x3_0000_0000, the uncached region and the region 4 (bit 63) base for physical mode. The SHub 1 values "node field value 2 at shift 38" and "top bit of a 36-bit offset" are arithmetic-consistent and `inferred`.
- Register address macros: local, global, global physical, `SH1_IS_BIG_WINDOW_ADDR` split on bit 32, small window 1 plus 0x800000 for II offsets, direct global for offsets with bit 32 set, and the SHub 2 TIO form with `1 << (NASID_SHIFT - 2)`.
- The 0x1c00000 arithmetic: small window 1 is the global base plus (1 << 24), plus 0x800000, plus the II block start 0x400000 gives 0x1c00000. The block starts there; register N sits at 0x1800000 + N.
- Window sizes and masks: small windows 24 bits with widget mask 0xf; big windows 29 bits with window mask 0x7; `NODE_BWIN_BASE0` is the global base plus 512 MiB; TIO small windows 28 bits with mask 3; TIO big windows 30 bits with mask 7; `TIO_HWIN_SHIFT_BITS` 33; coretalk NASID at 40 (mask 0x3fff), chiplet at 38, offset mask 0x3fffffffff; seven translation entries, and big window 6 stands in for small window 0.
- Big window reach per widget, from the `shubio.h` translation-table comment: 16 GiB in M-mode (five offset bits with SysAD[28:0]); in N-mode, five bits with SysAD[27:0] plus the IOSP bit as Crosstalk[47], 8 GiB.
- DMA formulas: `PHYS_TO_DMA`, `SH1_TIO_PHYS_TO_DMA` and `SH2_TIO_PHYS_TO_DMA`, with the N-4 bit offset and the two bank bits moved to 37:36; and the BTE source and destination conversion.
- AMO encodings: the offsets and names (`FETCHOP_LOAD` 0, `_INCREMENT` 8, `_DECREMENT` 16, `_CLEAR` 24, `_STORE` 0, `_AND` 24, `_OR` 32, `_CLEAR_CACHE` 56) are in `mspec.h`. Its comment covers only the 64-byte variable layout and the aliasing hazard, so the operation meanings are `inferred` from the names. The SHub 2 four-line AMO cache flush is in `mspec_zero_block`, before a zero-fill BTE copy.
- `SN_SAL_GET_SN_INFO` bit positions: the header comment's 23:15 against the code's 23:16 (the code is used). The fallback values (mask 0x7ff, shift 38, size 10, sharing 8, coherency = NASID >> 9) and the two simulator I/O bases and port formula.
- Decode of `0x1_008e_1610` as in the decode section above: local resources space, node field 0, `established` as arithmetic over the header's layout.
- Accesses to undefined MMR offsets: `SH_PI_ERROR_SUMMARY` is `0x1_2006_0680`; bit 25 `ADDR_ACCESS` ("Access to Address is not supported") is at `shub_mmr.h` lines 7791 to 7794, next to bit 24 `REQ_FORMAT`. `SH_PI_ERROR_MASK` is `0x1_2005_0a80`, INIT `0x7ffffffff`, with `ADDR_ACCESS` at bit 25 (lines 6334 to 6466): a set bit masks detection.
- The PROM function `0xffa23600` looks up `AttrCheck` with no buffer; only the sign of the status is used, so any value, including an empty one, counts as set. It writes `0x8020_0000` to `SH_PI_ERROR_MASK` when the attribute is present (list at `0xffbd92d8`) and `0x8320_0000` when it is absent (`0xffbd9388`). The earlier lists at `0xffbd9280` and `0xffbd9330` hold `0x1_8020_0000` and `0x1_8320_0000`. `0x8320_0000` is bits 31, 25, 24 and 21.
- The approximation in that section is labelled as one, states its limitation and gives a discriminating test: a real read of an AS 0 offset above 4 GiB.
- The two quoted header comment fragments (the "low NASID bit is 0" line and the local-memory space id) are short and attributed.

Still open:

- The node-field reading of AS = 0 on SHub 1 is `inferred`; no second source.
- The meaning of GET space, and of the TIO chiplet ids, is `inferred` from the names.
- The SHub 2 NASID shift is taken from the PROM (shub2.md).
- The memory layout inside a node's offset is `unknown`.
- The DSDT OEM revision threshold 0x20101 is in `acpi.h`. The code that fills `sn_acpi_rev` from the table was not in the files fetched, so the "decided by the DSDT's OEM revision" statement on the SAL page is plausible but unverified.
- Not verified: the forced write error at `0x1_1005_0608` and the "no machine check" claim (from [prom-reset.md](../../devices/shub/prom-reset.md), not re-read); which early mask list the PROM selects by default; the v5.3 `huberror.c` and `mca.c` statements; and that real Altix machines survive the load.
