# TIOCA PIO windows: how a CPU load reaches PCI memory, I/O and legacy space, and what Linux's radeon touches

The path a processor access takes to the card behind a TIOCA, what the PROM sets up for it, and which windows Linux's `radeon` and `vgacon` use. The big-window translation entries are on [the TIO page](../tio/README.md#how-the-shub-1-prom-allocates-big-windows-established-for-the-prom); the bridge registers on [the TIOCA register page](registers.md); the GART and aperture on [the GART page](gart-and-agp.md); the probe order on the radeon probe page in the voyager repository (`software/linux-sn2/radeon-r350-probe-and-modeset.md`).

**Grades.** *established*: read in full in the shipped SHub 1 PROM (snprom 10.54, SAL 5.04, sha256 `51ccf9ad830b85ee6c88d6d73d2512322a86454e63db51c57454679283a34617`) or in a public source file (software definitions, never silicon measurements). *established*: what Linux or the PROM does or relies on. *inferred*: reasoned, reason given. *unknown*: not settled, with the route. Kernel: Linux `linux-sn2` `eb5ca12536d3` (the ISO kernel; the ISO's sha256 is `4fde2ed38816307ff1b33fbcb2a0cb4a97f80de13edfab0aabfa9f107d98d898`). Addresses seen in a guest are from a run of the PROM and that kernel on an emulated machine: the PROM's code computes them, so they check the PROM reading, but they are not hardware evidence.

## 1. The windows the PROM hands the kernel

The TIOCA's bus-record builder (`tioca_bus_fixup`, `0xffb7d700`) maps these ranges and the PROM reports them to the kernel as root-bridge windows. With the TIO as NASID 1 (SHub 1 shift 38) and the TIOCA on corelet c:

| Space | PCI range | Widget (xtalk) address | CPU physical address of the window | Window |
|---|---|---|---|---|
| memory #1 | `0x100000` to `0x3fffffff` | pci + `0x40000000` | `NASID << 38 \| 7 GiB + pci` = `0x41c0100000` for pci `0x100000` | big window 7 |
| memory #2 | `0x40000000` to `0x7fffffff` | `0x80000000` and up | `NASID << 38 \| 6 GiB` = `0x4180000000` | big window 6 |
| memory #3 | `0x80000000` to `0xbfffffff` | `0xc0000000` and up | `NASID << 38 \| 5 GiB` = `0x4140000000` | big window 5 |
| I/O and legacy ports | `0` to `0xffff` | pci + `0x03000000` | `NASID << 38 \| c << 28 \| 0x3000000` = `0x4023000000` for c = 2 | small window of corelet c |
| legacy memory | `0` to `0xfffff` | pci + `0x08000000` | `NASID << 38 \| c << 28 \| 0x8000000` = `0x4028000000` for c = 2 | small window of corelet c |

The widget addresses are `tioca_space_to_xtalk` (`0xffb7de00`; the name is the PROM image's own, from its diagnostic strings, not from Linux or IRIX), which agrees with the kernel's `CA_PIO_PCI_MEM` (`0x40000000`, PCI `0` to `0xbfffffff`), `CA_PIO_PCI_MEM_OFFSET` (`0x08000000`, 128 MiB, PCI memory through `control1` bits 31:24) and `CA_PIO_PCI_IO` (`0x03000000`, PCI I/O `0` to `0x4ffffff`) in `tioca.h:446-485`. The PROM refuses to map legacy memory when `control1` bits 31:24 are non-zero. Its conversion is a jump table on the space code: the arm for code 1 (`0xffb7dec0`) adds a field at object + 504 before the `0x40000000` base, the memory arm for codes 4 to 6 (`0xffb7e140`) does not for ranges above 128 MiB. The builder passes code 4, but through a wrapper that was not read, so which arm each request takes is inferred from the codes and the image's message strings; the guest's windows imply the object + 504 field is 0 here (unread). The big windows are allocated top down among free records (a record already valid for the same chunk and corelet is reused first), memory #1 first, by the PROM's window map `0xffb74640`; the three ranges are widget chunks 1, 2 and 3 (ITTE offset field 1, 2, 3) in entries 6, 5 and 4. Established (code read in full; the call from the bus-record builder to the window map is inferred, and five computed addresses match the guest's windows exactly). Which corelet a real Prism uses is unknown; the guest's TIOCA is corelet 2.

Linux never writes a translation entry. The kernel takes these windows from the PROM's ACPI tables and maps a BAR with `ioremap`, which returns `__IA64_UNCACHED_OFFSET | phys` for anything the EFI memory map does not call write-back (`arch/ia64/mm/ioremap.c:16-19, 32-71`), so a BAR 2 register at physical `0x41c01003c2` is the region 6 address `0xc0000041c01003c2`.

## 2. The path of one load

A 1-byte load of BAR 2 + `0x3c2` with the PROM's placement (BAR 2 at PCI `0x100000`):

1. Region 6 address `0xc0000041c01003c2`, uncached; physical `0x41c01003c2`.
2. Bits 48:38 are 1: NASID 1, odd, a TIO. Bits 37:36 (the chiplet field) are 0: widget space is reached with chiplet 0 ([the chiplet question](../../questions/altix-io-sn2-cross-check.md#tio-chiplet-field)). Node offset `0x1c01003c2`.
3. Offset bits 32:30 are 7: big window 7, translation entry 6 (`0xb000_8830`). The PROM wrote it valid, widget field = the TIOCA's corelet, offset field 1.
4. Target address in the TIOCA's widget space: `1 << 30 | 0x1003c2` = `0x401003c2` (inferred decode of the entry, [TIO page](../tio/README.md)).
5. That is inside `CA_PIO_PCI_MEM`: PCI memory address `0x1003c2`, a one-byte memory read on the PCI side.
6. The card claims it through BAR 2 (64 KiB at `0x100000`): register `0x3c2`, the VGA miscellaneous output mirror.

## 3. What the TIOCA does with these cycles

Little is public. The TIO programmer's reference the header quotes is not held.

- **Address map.** Established as source, section 1. Configuration cycles use `0x01000000` (type 0) and `0x02000000` (type 1); the PROM reaches function f, register r at `window | 0x101_0000 | f << 8 | r`, so device 0 only.
- **Byte lanes, size and splitting.** Unknown. The error registers hold a 32-bit data word, a 4-bit enable field and a 4-bit command (`CA_PCIERR_DATA`, `_ENB`, `_CMD`, `tioca.h:295-300`) and a 64-bit-address flag, so the PCI side is a 32-bit path with byte enables (inferred). The PROM clears `control1` bits 6:0 and Linux never sets `pio_mem_swap` or `pio_io_swap` (bits 4 and 3), so PIO is not byte swapped (inferred). Whether a 1, 2 or 8-byte access becomes one cycle, two, or a widened one is unknown; both the PROM and Linux issue 1, 2, 4 and 8-byte accesses to this bridge.
- **Errors.** The names are established as the header's definitions; the hardware behaviour is inferred from the PROM's probe. A failed PCI cycle sets `int_status` bit 0 and fills `pcierr_type` (master abort bit 47, target abort 48, master SERR 44, parity 45 and 46, retry timeout 49) and `pcierr_addr`; `pio_invalid_addr` (bit 12), `pio_req_ovflw` (bit 6) and `pci_arb_to` (bit 13) are the other PIO-related causes. The PROM's probe accepts either "master abort with `int_status[0]` set" or a plain all-ones read. Any unmasked cause raises vector `0x35`, whose handler is one SAL call. The data a read returns after a master abort and whether the processor sees a bus error: unknown.
- **Writes and ordering.** Inferred: PIO writes are posted, as the barrier implies. Linux's barrier is `__sn_mmiowb`, which spins on the SHub's `PIO_WRITE_STATUS` pending-write count (`arch/ia64/sn/kernel/iomv.c:73-84`), a SHub register, not a TIOCA one. `status2` bit 47 (`pci_pio_op_stat`) is named but nothing reads it: unknown. After every read through a TIO window Linux runs `sn_dma_flush` (`arch/ia64/include/asm/sn/io.h`, `arch/ia64/sn/pci/pcibr/pcibr_dma.c:242-340`): it finds the widget from the PROM's copy of the translation entries and a device from the PROM's flush list, and reads a TIOCP bridge flush register on a match. Whether the PROM lists a TIOCA device there is unknown; if not, the flush returns before touching hardware (inferred).

## 4. What radeon and vgacon touch

| Range | Accessed by | Access | Window |
|---|---|---|---|
| BAR 2 (64 KiB registers) | radeon | 4-byte `readl`/`writel`; 1-byte only for `GENMO` `0x3c2` (`R_0003C2_GENMO_WT`, `r100d.h:543`; `r100_vga_render_disable` `r100.c:3853-3858`, called first from `r300_init`, `r300.c:1516`, and from `r100_init`, `r100.c:4051`; `r100_mc_stop` `:3804`, `:3814`); PLL and MC index/data pairs; the config mirror at `+0xf00` (AGP STATUS `0x0f5c`) | big window 7 |
| BAR 0 (128 MiB, VRAM) | radeon: kmap for the framebuffer console, uncached, 4 and 8-byte stores | `ioremap` | big window 7 |
| ROM | radeon `pci_map_rom` | `ioremap(0xc0000, 0x20000)` of the shadow resource: Linux's own ia64 fixup for a VGA-class function sets `0xc0000-0xdffff` (`arch/ia64/pci/fixup.c:61-76`), and the PROM's per-device record replaces it only if it carries a non-zero ROM address (`io_acpi_init.c:440-458`); `drivers/pci/rom.c:239-260`; 1, 2 and larger reads | physical `0xc0000`, not the TIOCA legacy window; whether that is RAM is unknown ([the platform note on physical 0xc0000](../../platforms/sn2/prism-t2-kernel.md#2-the-option-roms-physical-address-at-0xc0000)) |
| `0xb8000` text | `vgacon` | `ioremap(legacy memory window + 0xb8000)` (`arch/ia64/sn/kernel/setup.c:355-372`), 1 and 2-byte | legacy memory window |
| VGA ports `0x3b0..0x3bb`, `0x3c0..0x3df` | `vgacon` | among ports below 64 KiB only these reach `io_space[0]`, based at the legacy I/O window, non-sparse (`setup.c:426-430`, `iomv.c:21-40`); other ports below 64 KiB get no address. On the ACPI path ports from 64 KiB up go through `__ia64_mk_io_addr` with space `port >> 24` (`IO_SPACE_BITS` 24, `arch/ia64/include/asm/io.h:37, 40`), so ports below 16 MiB also reach `io_space[0]` | legacy I/O window |
| BAR 1 (I/O) | radeon maps it; nothing on the R300 path reads it | `io_space[2]` | legacy I/O window |

Every radeon access up to the first ring test is a BAR 2 access, so window 7 alone unblocks the probe. radeon's `vga_client_register` (`radeon_device.c:1427`) only stores a decode callback (`drivers/pci/vgaarb.c:958-972`) and touches no hardware. Windows 5 and 6 are in use only if a BAR is placed above 1 GiB of bus address, which the PROM does not do for this card (both BARs are in the first gigabyte; the AGP aperture at bus `0x80000000` and up is DMA space).

## Still unknown, and what would settle it

| Unknown | Route |
|---|---|
| Hardware decode of an entry, the high window, an invalid entry | the TIO register specification; a Prism capture |
| Byte-lane, size and split rules; data and bus-error response after a master abort | the TIO programmer's reference; a capture |
| The TIOCA's corelet on a real Prism | a PROM console print ("CA BUS ... PIO addr map") |
| Whether the PROM lists a TIOCA device for the dma-flush | the PROM's flush-list reading; not done |
| What physical `0xc0000` is for the ROM shadow | the PROM's ROM shadow code and EFI memory map |
