# Onyx4 graphics cards: which ATI parts the captures show, what the IRIX driver does at attach, and how the PROM prints them

The Onyx4 captures print ATI device `1002:4e47`, an R300-class FireGL X1 part, while SGI's porting guide describes an R350-class FireGL X2-256; the IRIX 6.5.30 IP35 graphics module lists both families in its match table, so the two statements are not a contradiction, but no raw PCI configuration, BAR size or interrupt route has been published.

The attachment side (G2, G2N, bridge widget) is on [onyx4-fitment.md](onyx4-fitment.md). Open items are in [questions/onyx4-ati-identity.md](../../questions/onyx4-ati-identity.md). Grades follow [AGENTS.md](../../AGENTS.md).

## Identity: what is printed, and what the databases call it

| Source | Statement | Grade |
|---|---|---|
| Graphics porting guide 007-4297-001, printed pp. 7-9 | Each G2 or G2N brick has two pipes, each an ATI FireGL X2-256 on an R350 GPU with 256 MiB local memory. No PCI ID is printed | established (as the guide's statement) |
| Eight-node Onyx4 PROM `hinv -v` (2014) | Under a `CGBRICK` Bridge revision 3 at widget 10, two VGA controllers, each listed at "pci id 1" function 0 (a VGA controller) and function 1 (vendor `1002`, device `4e47`, "class 3 subclass 3") | observed |
| Prototype-rebuilt-as-Onyx4 inventories (2020, 2021) | The 2020 PROM inventory lists the same pair under each of two graphics controllers; the 2021 IRIX listing prints two "SG2" boards and two each of `1002:4e47` and `1002:4e67`, all at "PCI slot 1", with no function numbers. The owner calls the cards PCI-X FireGL X1 | observed; the owner's naming is a statement |
| PCI ID database (snapshot 2026.10.24) | `4e47` "R300 GL [FireGL X1]"; `4e67` "R300 GL [FireGL X1] (Secondary)"; `4e4b` "R350 GL [FireGL X2 AGP Pro]"; `4e44` "R300 [Radeon 9700/9700 PRO]"; `4e46` "R300 [Radeon 9600 TX]"; `4148` "R350 [Radeon 9800/9800 SE]" | established as the database's names, not a datasheet |
| Linux Radeon framebuffer and DRM tables, OpenBSD PCI table | `4e47` is the R300 family, FireGL X1 group. OpenBSD names `4e67` "FireGL X1 Sec." Linux has no Radeon match for `4e67` | inferred (software names; carried from prior notes, not re-read here) |

The grouping of the four captured entries as two cards, each with a `4e47` primary function and a `4e67` secondary function, is **inferred** from the repetition; no capture assigns an ID to a card or pipe. The porting guide's R350 and 256 MiB are not assigned to the captured `4e47` by anything published; whether early Onyx4 systems used the X1-class part and later ones the X2-class part is **unknown**, the owner's remark that early systems used FireGL X1 being the only statement.

## The IRIX 6.5.30 IP35 graphics module

The module is `fglrx.o` under the IP35 kernel objects of IRIX 6.5.30, relocatable ELF64 MIPS-IV, 567,504 bytes, SHA-256 `072451083d188a2652fd109f65da692619c1f2c84672793b218b14f896756fb9`. It carries symbols and a symbol table; the media index (carried from a prior note) puts it in the `eoe.sw.gfx` product. Offsets below are `.text` or `.data` section offsets of this object, read by disassembly with relocations in this pass.

**Match table (established).** `fglrx_devids` is six 8-byte records at `.data` +0xe0. Each is two halfwords the driver compares, then two more:

| Record | vendor:device | second pair |
|---|---|---|
| 0 | `1002:4e44` | `1002:0002` |
| 1 | `1002:4e47` | `1002:0152` |
| 2 | `1002:4e46` | `1002:0152` |
| 3 | `1002:4148` | `1002:0002` |
| 4 | `1002:4e4b` | `1002:0152` |
| 5 | `1002:4e44` | `1002:0172` |

`fglrx_reg` (`.text` +0x54c to +0x690) walks the table, skips a record whose vendor and device already appeared earlier, and calls the PCI driver registration routine once per distinct pair with the name prefix `fglrx_`; it reads only the first halfword pair of each record (loads at record +0xe0 and +0xe2 in its loop). The sixth record repeats `4e44`, so five pairs register. The second halfword pair is not read by `fglrx_reg`; its meaning, a subsystem match for instance, is **unknown**. The table includes `4e4b`, the R350 FireGL X2 identity, next to `4e47`, so the module can bind either generation (inferred as a reading of the table, not of a run).

**What `fglrx_attach` does (`.text` +0xbdc to +0x1558; sequence read in full, established as code).**

1. PCI configuration reads through `pciio_config_get`: offset 0 (2 bytes), 2 (2), 8 (1), 0x2c (2), 0x2e (2) and 9 (3 bytes). Their meaning as vendor, device, revision, subsystem vendor, subsystem ID and class code is by standard header position (inferred). It also reads slot, bus and function from the PCI info record.
2. It queries BAR sizes and bases for BAR indexes 0, 1 and 2 (`pciio_info_bar_size_get`, `pciio_info_bar_base_get`) and builds PIO maps from them.
3. **Expansion-ROM probe.** It reads configuration offset 0x30 (4 bytes), masks it with `0xfffff800`, writes all-ones, reads it back, computes the ROM size as the two's complement of the read-back with the low four bits ORed in (`(~v | 0xf) + 1`, 32-bit), then writes the saved base with bit 0 set (ROM enable). It maps that many bytes through the selector-1 PIO space (the call has a map out-pointer before its last argument, so 0x1000 is read as a flags word, not a length; inferred from the call shape) and tests the first two bytes for `0x55 0xaa`; only on a match does it allocate a buffer of the probed size. An earlier note read "mapping of 0x1000 bytes": the code shows the length is the probed ROM BAR size, and 0x1000 is the flags argument.
4. **Legacy VGA window.** A PIO mapping with selector 4, bus address `0xa0000` and length `0x20000`.
5. **Register stores** through a pointer from `pciio_piomap_addr`, built from the base and size of BAR index 2 (the index convention of the helper was not resolved, so BAR 2 is **inferred**; Linux uses resource 2 for the registers). 32-bit stores in this order: `0x17` to offset `0x4018`, `0x400` to `0x429c`, `0x17` to `0x4018` again, then `0` to offset `0x40`; then read-modify-write clearing bits 25 and 16 (`0xfdfeffff` mask) at offsets `0x50` and `0x3f8`. The register names are not resolved from this object; the zero store at `0x40` matches the interrupt-control register of the public Radeon headers (inferred), which would make it an interrupt disable, and the two read-modify-writes look like CRTC enable and cursor enable clears on both CRTCs (inferred, by the same offsets in the public headers; not re-read here).
6. Later in `fglrx_attach`: `pciio_intr_alloc` (+0xb3c), `pciio_error_register` (+0xc7c) and `pciio_intr_connect` (+0xcc4). DMA goes through `pciio_dma_addr` and the `pciio_dmamap_*` calls in the mapping helpers (`fglrx_irix_kern_addmap`, `__ke_pci_alloc_consistent`). `firegl_install_irq` calls a compatibility `__ke_request_irq`. The module is a port of a vendor graphics driver onto IRIX's PCI services (its names are `firegl_*`, `__ke_*`, `FGLRX*`; inferred from the names). Which interrupt path runs on a given card is unknown.

None of this gives BAR sizes, BAR types or a reset image; the driver asks the platform for them. The Linux values below are the only published numbers.

**The graphics ROM (carried from a prior note; not re-read here).** The IRIX 6.5.30 media has a 40,960-byte PCI expansion ROM in the graphics firmware tree of the same product, SHA-256 `eb7c01d27867030b109e19510d672288516b535bda21b5fd34747781f53985f4`: header `55 aa`, a PCI data structure at offset 0x194 naming vendor `1002` and device `4e47`, and no `4e67`. That it is the image on the captured cards is unknown.

## How the PROM prints an adapter line (PROM 6.210 base-I/O monitor; established)

The Onyx4 transcript uses the PROM inventory format. The nested base-I/O monitor of the IP35 PROM 6.210 container (container SHA-256 `d74b4b7ef9c11c66692019db9af698104595be7a0573a86feae8a83441921318`, monitor ELF 1,468,990 bytes, SHA-256 `f903b3ce33b86c286f168ba43395f36a0073c24b1d4e703adce240f683b8c2d7`, load address `0xc000000013000000`) prints each adapter as follows (instruction addresses are virtual addresses in that image, read in full):

- `0xc0000000130a152c`: the "pci id" number is the byte at component +0x18, printed unchanged.
- `0xc0000000130a1538` to `0xc0000000130a1540` and `0xc0000000130a15ec` to `0xc0000000130a1610`: the halfword at component +0x24 is tested at bit 11; only when it is set is " function %d" printed, with the value (bits 10:8) taken as is. No increment or decrement.
- `0xc0000000130a1594` to `0xc0000000130a15d8`: the "Vendor, Device, class, subclass" line takes the vendor from the low half and the device from the high half of a word at `cache + 8 * slot + 72`, and the class from the top byte of the word at `+76`; the class byte is passed twice, so "class" and "subclass" always print equal. The cache record is selected by the slot byte alone.

Consequences. The vendor and device printed under "function 1" come from a per-slot cache and are not tied to function 1. The printed class and subclass carry no information beyond the base class byte, which agrees with the finding on [tezro-ti-bridge.md](../../questions/tezro-ti-bridge.md). A "function" suffix is a three-bit inventory field; whether it equals the raw PCI function number needs the producer of the +0x24 halfword, which was not found. The production of the cache record was not traced either.

## Linux R300 driver expectations (software expectation; carried from prior notes, not re-read)

These come from the public Linux Radeon framebuffer and DRM sources (a snapshot at `db2ddb87143519e20a95aa36c60b36107b736a58` and the framebuffer files at `f7018c21350204c4cf628462f229d44d03545254`); they are what a driver expects of the family, not measurements of the SGI card. The R300 register header marks some fields as guesses and says its material came partly from captured command buffers and extrapolation from the R200.

| Item | Value |
|---|---|
| Framebuffer and registers | PCI resource 0 and resource 2; the framebuffer driver maps a `0x4000`-byte register window |
| DMA | a 32-bit mask for AGP and for PCI up to the RS740 family |
| Interrupt control and status | MMIO `0x40` and `0x44`; vblank bits 0 (CRTC 0) and 9 (CRTC 1) |
| Soft reset | `0xf0`; CP, VAP and GA reset bits at 0, 2 and 13. The driver warns that a command-processor reset can hang the host |
| Interrupt delivery | legacy PCI interrupts; MSI starts at RV380, after the R300 family |
| Firmware | the R300 command-processor firmware is loaded from a separate file the driver names; its contents are not published here |

No ATI or AMD register manual for R300 or R350 was found in the held document set.

## Sources

- Binaries: IRIX 6.5.30 IP35 `fglrx.o` (SHA-256 above), read with relocations; IP35 PROM 6.210 container and its nested base-I/O monitor (SHA-256 above).
- SGI, *UltimateVision Graphics Porting Guide*, 007-4297-001, printed pp. 7-9; SGI, *Onyx4 UltimateVision User's Guide*, 007-4634-002.
- PCI ID database snapshot 2026.10.24 (names only).
- Linux Radeon sources and OpenBSD PCI table at the revisions named above (carried).
- Published captures: eight-node Onyx4 (public forum thread 16728909) and the prototype-to-Onyx4 conversion thread (public forum thread 2263).
