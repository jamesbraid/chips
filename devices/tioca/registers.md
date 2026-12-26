<!-- generated from devices/tioca/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 062845e3cacf5f5a5318bdf82ceedc73e6befbfaf9b2d64a3a4e4eb623ff0677 -->

# TIOCA (TIO AGP bridge), as SGI's Linux Altix platform code defines it

Names, offsets and bit fields are the definitions of SGI's Linux Altix platform code (header, AGP and PCI provider, v5.3). The TIOCA's own register specification is not held. The header gives no access direction and no reset value for any register. Each row states its access and the grade of that reading from what the provider does. The reset values given are warm-restart readings of a real Prism, not cold-reset values.

Unit `tioca`, macro prefix `TIOCA`.
Default source: SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| maint_wrt | byte | Write views of the diagnostic RAM ports that share an address with a read view. |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `id` | 0x0 | r | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `control1` | 0x8 | rw | 64 |  |  | 0x5f000000a7f (inferred; post-firmware reading, not a cold-reset value: Prism warm restart after a machine check, before the PROM set the bridge up (the contributor's unpublished reads; QEMU sgi-origami 6e48861c803c)) | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c; the contributor's unpublished reads of a Prism, SAL 5.02 (reported by QEMU sgi-origami 6e48861c803c; dumps not held): 0x05f0_0000_0800 with Linux up |
| `control2` | 0x10 | rw | 64 |  |  | 0x611fff0c00000000 (inferred; post-firmware reading, not a cold-reset value: Prism warm restart after a machine check, before the PROM set the bridge up (the contributor's unpublished reads; QEMU sgi-origami 6e48861c803c)) | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c; the contributor's unpublished reads of a Prism, SAL 5.02 (reported by QEMU sgi-origami 6e48861c803c; dumps not held): 0x6101_ff02_0000_0000 with Linux up |
| `status1` | 0x18 | r | 64 |  |  | 0x406e (inferred; post-firmware reading, not a cold-reset value: Prism warm restart after a machine check, before the PROM set the bridge up (the contributor's unpublished reads; QEMU sgi-origami 6e48861c803c)) | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c; the contributor's unpublished reads of a Prism, SAL 5.02 (reported by QEMU sgi-origami 6e48861c803c; dumps not held): 0xff_406e after radeon ran |
| `status2` | 0x20 | r | 64 |  |  | 0x388c08080808000 (inferred; post-firmware reading, not a cold-reset value: Prism warm restart after a machine check, before the PROM set the bridge up (the contributor's unpublished reads; QEMU sgi-origami 6e48861c803c)) | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c; the contributor's unpublished reads of a Prism, SAL 5.02 (reported by QEMU sgi-origami 6e48861c803c; dumps not held): the same in every dump |
| `gart_aperature` | 0x28 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `gfx_detach` | 0x30 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `inta_dest_addr` | 0x38 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `intb_dest_addr` | 0x40 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `err_int_dest_addr` | 0x48 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `int_status` | 0x50 | r | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `int_status_alias` | 0x58 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `mult_error` | 0x60 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `mult_error_alias` | 0x68 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `first_error` | 0x70 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `int_mask` | 0x78 | rw | 64 |  |  | 0x3edff1 (inferred; post-firmware reading, not a cold-reset value: Prism warm restart after a machine check, before the PROM set the bridge up (the contributor's unpublished reads; QEMU sgi-origami 6e48861c803c)) | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c; the contributor's unpublished reads of a Prism, SAL 5.02 (reported by QEMU sgi-origami 6e48861c803c; dumps not held): 0x14_c000 with Linux up |
| `crm_pkterr_type` | 0x80 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `crm_pkterr_type_alias` | 0x88 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `crm_ct_error_detail_1` | 0x90 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `crm_ct_error_detail_2` | 0x98 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `crm_tnumto` | 0xa0 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `gart_err` | 0xa8 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `pcierr_type` | 0xb0 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `pcierr_addr` | 0xb8 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `pci_rd_buf_flush` | 0xd8 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `pci_dma_addr_extn` | 0xe0 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `agp_dma_addr_extn` | 0xe8 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `force_inta` | 0xf0 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `force_intb` | 0xf8 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `debug_vector_sel` | 0x100 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `debug_mux_core_sel` | 0x108 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `debug_mux_pci_sel` | 0x110 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `debug_domain_sel` | 0x118 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `gart_ptr_table` | 0x200 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `gart_tlb_addr` | 0x208 | unknown | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |
| `maint_rd_gfx0` | 0x10000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_rd_gfx1` | 0x10008 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_rd_gfx2` | 0x10010 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_rd_gfx3` | 0x10018 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_rd_wd_buff0` | 0x20000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_rd_wd_buff1` | 0x20008 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_rd_wd_buff2` | 0x20010 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_rd_wd_buff3` | 0x20018 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_rd_op_queue` | 0x20028 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_rd_be_buff0` | 0x20030 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_rd_be_buff1` | 0x20038 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_rd_rmt` | 0x24000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_rd_rd_buff0` | 0x30000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_rd_rd_buff1` | 0x30008 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_rd_rd_buff2` | 0x30010 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_rd_rd_buff3` | 0x30018 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_wrt_rmt` | 0x34000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_wrt_gfx0` | 0x10000 | unknown | 64 |  | maint_wrt | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_wrt_gfx1` | 0x10008 | unknown | 64 |  | maint_wrt | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_wrt_gfx2` | 0x10010 | unknown | 64 |  | maint_wrt | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_wrt_gfx3` | 0x10018 | unknown | 64 |  | maint_wrt | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_wrt_wd_buff0` | 0x20000 | unknown | 64 |  | maint_wrt | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_wrt_wd_buff1` | 0x20008 | unknown | 64 |  | maint_wrt | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_wrt_wd_buff2` | 0x20010 | unknown | 64 |  | maint_wrt | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_wrt_wd_buff3` | 0x20018 | unknown | 64 |  | maint_wrt | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_wrt_rd_buff0` | 0x30000 | unknown | 64 |  | maint_wrt | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_wrt_rd_buff1` | 0x30008 | unknown | 64 |  | maint_wrt | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_wrt_rd_buff2` | 0x30010 | unknown | 64 |  | maint_wrt | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `maint_wrt_rd_buff3` | 0x30018 | unknown | 64 |  | maint_wrt | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |

### Register `id`

Widget identification word (part 0xe020, manufacturer 0x24, revision A = 1 per the header constants). The kernel keeps the revision the firmware reports in the bus record, not a value read here, and uses it to select four workarounds named in the provider header. Name and offset are the vendor header's definition (struct member ca_id). Access r: inferred from the name and role (an identification word); Linux never reads it (the kernel takes the revision from the firmware's bus record); the SHub 1 PROM reads it as 4 bytes in its corelet scan and as 8 bytes in its klconfig builder and register dump, and tests the part and manufacturer. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `rev_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:12 | `part_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:1 | `mfg_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `read_one` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `control1`

Control 1. The provider sets bit 42 (AGP DMA operation combining delay enable; a provider comment ties it to PV895469 with a question mark) when it initialises the GART, and sets bit 6 (AGP fast write enable) when every function on the bus supports fast writes. Everything else is untouched. Name and offset are the vendor header's definition (struct member ca_control1). Access rw: established from software, because the provider changes single bits by reading the register back and writing it (read-modify-write).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 51:44 | `pci_int_lpcnt` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 42 | `agpdma_op_enb_combdelay` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 40:36 | `agpdma_op_combdelay` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 31:24 | `pio_addr_offset` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 19 | `pcim_fast_btb_enb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 18:16 | `pcim_io_nbe_ad` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 13 | `inj_data_perr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 12 | `inj_addr_perr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 11 | `agp_init_cal_enb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 10 | `agp_cal_prscl_byp` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 9:7 | `agp_cal_cycle` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 6 | `agp_fw_enable` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 5 | `gfx_wr_swap` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 4 | `pio_mem_swap` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 3 | `pio_io_swap` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 2 | `dma_pci_swap` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 1 | `dma_agp_swap` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 0 | `sys_big_end` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `control2`

Control 2. The provider programs GART memory parameter 2 (cached, coherent GART table), clears both GART prefetch enables, and sets the GART TLB flush bit (36) to flush explicitly. On revision A hardware it pulses the flush with the memory parameter cleared first (PV910244: the flush is ignored while the table is cached), then restores the parameter. Name and offset are the vendor header's definition (struct member ca_control2). Access rw: established from software, because the provider changes single bits by reading the register back and writing it (read-modify-write). The flush bit is read back after setting.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `crm_max_credit` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 57 | `crm_prescaler_byp` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 56 | `crm_tnumto_enb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 52:40 | `crm_tnumto_period` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 36 | `gart_flush_tlb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 35 | `gart_wr_prefetch_enb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 34 | `gart_rd_prefetch_enb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 33:32 | `gart_mem_param` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 31 | `pci_arb_err_enb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 30 | `msi_int_enb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 29:28 | `rt_int_en` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 25:16 | `pci_max_retry` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 15:8 | `pci_latency_to` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 7:0 | `agp_latency_to` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `status1`

Name and offset are the vendor header's definition (struct member ca_status1). Access r: inferred from the name (a status word); the code read never touches it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `gart_tlb_val` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 14:8 | `crm_space_avail` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 6:4 | `crm_credit_avail` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 3 | `intb_n` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 2 | `inta_n` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 1:0 | `corelet_id` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `status2`

Name and offset are the vendor header's definition (struct member ca_status2). Access r: inferred from the name (a status word); the code read never touches it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 57:56 | `pdma_rdbuff_avail` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 55:52 | `pdma_wrbuff_avail` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 51:48 | `pdma_opq_avail` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 47 | `pci_pio_op_stat` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 46:40 | `adma_rdbuff_avail` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 39:32 | `adma_wrbuff_avail` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 31:24 | `adma_opq_avail` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 23:16 | `gfx_wrbuff_avail` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 15:8 | `gfx_opq_avail` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 7:0 | `gfx_credit_avail` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `gart_aperature`

GART aperture. The provider writes size, page-size and enable bits plus the bus base in one 64-bit store: size field 0x3ff for 4 MiB, one bit fewer set per doubling down to 0x000 for 4 GiB (the field is the complement of the size in 4 MiB units); bit 1 set when the kernel page is 16 KiB; enable bits 0 (AGP) and 2 (PCI); the bus base ORed in unshifted (the base field starts at bit 22, and the base 0x80000000 falls inside it). The name is spelled aperature in the header. Name and offset are the vendor header's definition (struct member ca_gart_aperature). Software only writes it (one 64-bit store, last in GART setup, after the table is built). Writability: established. Readability and any bit that reads back differently: unknown, so rw stays as the widest access. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:22 | `gart_ap_base` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 21:12 | `gart_ap_size` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 2 | `gart_ap_enb_pci` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 1 | `gart_page_size` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 0 | `gart_ap_enb_agp` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `gfx_detach`

Name and offset are the vendor header's definition (struct member ca_gfx_detach). Software never touches this register in the code read, so access direction is unknown. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `gfx_detach` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `inta_dest_addr`

Name and offset are the vendor header's definition (struct member ca_inta_dest_addr). Linux never touches this register. Access rw: the SHub 1 PROM writes it (established); readability is unknown, so rw stays as the widest access. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none. The SHub 1 PROM writes it when it allocates an interrupt for line A (vector in bits 63:56, Crosstalk address below).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:56 | `int_dest_vect` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 53:3 | `int_dest_addr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `intb_dest_addr`

Name and offset are the vendor header's definition (struct member ca_intb_dest_addr). Linux never touches this register. Access rw: the SHub 1 PROM writes it (established); readability is unknown, so rw stays as the widest access. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none. The SHub 1 PROM writes it when it allocates an interrupt for line B (same form as line A).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:56 | `int_dest_vect` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 53:3 | `int_dest_addr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `err_int_dest_addr`

Name and offset are the vendor header's definition (struct member ca_err_int_dest_addr). Linux never touches this register. Access rw: the SHub 1 PROM writes it (established); readability is unknown, so rw stays as the widest access. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none. The SHub 1 PROM writes it with the kernel's error vector (0x35) and the Crosstalk address.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:56 | `int_dest_vect` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 53:3 | `int_dest_addr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `int_status`

Name and offset are the vendor header's definition (struct member ca_int_status). Linux never touches this register. Access r: inferred, because the SHub 1 PROM only reads it (bit 0, after each protected configuration access) and the write-to-clear form is the alias at 0x58. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none. The SHub 1 PROM reads bit 0 after every protected configuration access and treats a set bit as an error to clear.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21 | `gfx_credit_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 20 | `mult_intb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 19 | `mult_inta` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 18 | `intb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 17 | `inta` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 15 | `sba_type1_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 14 | `agp_req_oflow` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 13 | `pci_arb_to` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 12 | `pio_invalid_addr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 11 | `cxm_req_cred_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 10 | `cxm_rsp_cred_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 9 | `tnumto` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 8 | `crm_dverr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 7 | `crm_pkterr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 6 | `pio_req_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 5 | `gfx_wr_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 4 | `gart_fetch_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 0 | `pci_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `int_status_alias`

Interrupt status write alias. The provider writes the GART fetch error bit here to clear it (the alias is the write-to-clear form of ca_int_status; the name says alias, the clear role is the provider's use). Name and offset are the vendor header's definition (struct member ca_int_status_alias). The provider writes the single bit it wants cleared to this register to drop residual GART fetch errors before unmasking. That a written 1 clears the matching status bit is inferred from the provider's own comment (clear residual errors first); readability is unknown, so rw stays as the widest access. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none. The SHub 1 PROM writes all ones while attaching, and 1 before and after each protected configuration access.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21 | `gfx_credit_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 20 | `mult_intb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 19 | `mult_inta` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 18 | `intb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 17 | `inta` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 15 | `sba_type1_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 14 | `agp_req_oflow` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 13 | `pci_arb_to` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 12 | `pio_invalid_addr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 11 | `cxm_req_cred_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 10 | `cxm_rsp_cred_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 9 | `tnumto` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 8 | `crm_dverr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 7 | `crm_pkterr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 6 | `pio_req_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 5 | `gfx_wr_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 4 | `gart_fetch_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 0 | `pci_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `mult_error`

Name and offset are the vendor header's definition (struct member ca_mult_error). Software never touches this register in the code read, so access direction is unknown. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21 | `gfx_credit_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 20 | `mult_intb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 19 | `mult_inta` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 18 | `intb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 17 | `inta` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 15 | `sba_type1_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 14 | `agp_req_oflow` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 13 | `pci_arb_to` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 12 | `pio_invalid_addr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 11 | `cxm_req_cred_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 10 | `cxm_rsp_cred_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 9 | `tnumto` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 8 | `crm_dverr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 7 | `crm_pkterr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 6 | `pio_req_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 5 | `gfx_wr_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 4 | `gart_fetch_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 0 | `pci_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `mult_error_alias`

Multiple-error write alias. The provider writes the GART fetch error bit here to clear it, together with the status alias. Name and offset are the vendor header's definition (struct member ca_mult_error_alias). The provider writes the single bit it wants cleared here beside the status alias write. That a written 1 clears the bit in the multiple-error register is inferred from the provider's comment; readability is unknown, so rw stays as the widest access. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none. The SHub 1 PROM writes all ones while attaching.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21 | `gfx_credit_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 20 | `mult_intb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 19 | `mult_inta` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 18 | `intb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 17 | `inta` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 15 | `sba_type1_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 14 | `agp_req_oflow` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 13 | `pci_arb_to` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 12 | `pio_invalid_addr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 11 | `cxm_req_cred_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 10 | `cxm_rsp_cred_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 9 | `tnumto` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 8 | `crm_dverr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 7 | `crm_pkterr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 6 | `pio_req_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 5 | `gfx_wr_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 4 | `gart_fetch_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 0 | `pci_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `first_error`

Name and offset are the vendor header's definition (struct member ca_first_error). Linux never touches this register. Access rw: the SHub 1 PROM writes it (established); readability is unknown, so rw stays as the widest access. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none. The SHub 1 PROM writes 0 while attaching.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21 | `gfx_credit_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 20 | `mult_intb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 19 | `mult_inta` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 18 | `intb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 17 | `inta` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 15 | `sba_type1_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 14 | `agp_req_oflow` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 13 | `pci_arb_to` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 12 | `pio_invalid_addr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 11 | `cxm_req_cred_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 10 | `cxm_rsp_cred_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 9 | `tnumto` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 8 | `crm_dverr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 7 | `crm_pkterr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 6 | `pio_req_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 5 | `gfx_wr_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 4 | `gart_fetch_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 0 | `pci_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `int_mask`

Interrupt mask. The provider clears the GART fetch error bit (enables it); the sense of the mask bit is the provider's use. Name and offset are the vendor header's definition (struct member ca_int_mask). Access rw: established from software (read-modify-write). The provider clears the GART fetch error bit to unmask it, so a set bit masks the interrupt: inferred from the unmask comment.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21 | `gfx_credit_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 20 | `mult_intb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 19 | `mult_inta` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 18 | `intb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 17 | `inta` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 15 | `sba_type1_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 14 | `agp_req_oflow` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 13 | `pci_arb_to` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 12 | `pio_invalid_addr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 11 | `cxm_req_cred_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 10 | `cxm_rsp_cred_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 9 | `tnumto` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 8 | `crm_dverr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 7 | `crm_pkterr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 6 | `pio_req_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 5 | `gfx_wr_ovflw` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 4 | `gart_fetch_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 0 | `pci_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `crm_pkterr_type`

Name and offset are the vendor header's definition (struct member ca_crm_pkterr_type). Software never touches this register in the code read, so access direction is unknown. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 28 | `first_crm_pkterr_mssng_hdr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 27 | `first_crm_pkterr_mssng_tail` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 26 | `first_crm_pkterr_early_tail` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 25 | `first_crm_pkterr_early_term` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 24 | `first_crm_pkterr_sberr_nh` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 23 | `first_crm_pkterr_cw_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 22 | `first_crm_pkterr_hdr_param` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 21 | `first_crm_pkterr_addr_algn` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 20 | `first_crm_pkterr_addr_rng` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 19 | `first_crm_pkterr_inv_tnum` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 18 | `first_crm_pkterr_pactype` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 17 | `first_crm_pkterr_didn` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 16 | `first_crm_pkterr_sberr_hdr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 12 | `crm_pkterr_mssng_hdr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 11 | `crm_pkterr_mssng_tail` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 10 | `crm_pkterr_early_tail` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 9 | `crm_pkterr_early_term` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 8 | `crm_pkterr_sberr_nh` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 7 | `crm_pkterr_cw_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 6 | `crm_pkterr_hdr_param` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 5 | `crm_pkterr_addr_algn` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 4 | `crm_pkterr_addr_rng` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 3 | `crm_pkterr_inv_tnum` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 2 | `crm_pkterr_pactype` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 1 | `crm_pkterr_didn` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 0 | `crm_pkterr_sberr_hdr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `crm_pkterr_type_alias`

Name and offset are the vendor header's definition (struct member ca_crm_pkterr_type_alias). Linux never touches this register. Access rw: the SHub 1 PROM writes it (established); readability is unknown, so rw stays as the widest access. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none. The SHub 1 PROM writes all ones while attaching.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 28 | `first_crm_pkterr_mssng_hdr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 27 | `first_crm_pkterr_mssng_tail` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 26 | `first_crm_pkterr_early_tail` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 25 | `first_crm_pkterr_early_term` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 24 | `first_crm_pkterr_sberr_nh` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 23 | `first_crm_pkterr_cw_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 22 | `first_crm_pkterr_hdr_param` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 21 | `first_crm_pkterr_addr_algn` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 20 | `first_crm_pkterr_addr_rng` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 19 | `first_crm_pkterr_inv_tnum` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 18 | `first_crm_pkterr_pactype` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 17 | `first_crm_pkterr_didn` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 16 | `first_crm_pkterr_sberr_hdr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 12 | `crm_pkterr_mssng_hdr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 11 | `crm_pkterr_mssng_tail` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 10 | `crm_pkterr_early_tail` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 9 | `crm_pkterr_early_term` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 8 | `crm_pkterr_sberr_nh` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 7 | `crm_pkterr_cw_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 6 | `crm_pkterr_hdr_param` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 5 | `crm_pkterr_addr_algn` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 4 | `crm_pkterr_addr_rng` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 3 | `crm_pkterr_inv_tnum` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 2 | `crm_pkterr_pactype` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 1 | `crm_pkterr_didn` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 0 | `crm_pkterr_sberr_hdr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `crm_ct_error_detail_1`

Name and offset are the vendor header's definition (struct member ca_crm_ct_error_detail_1). Linux never touches this register. Access rw: the SHub 1 PROM writes it (established); readability is unknown, so rw stays as the widest access. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none. The SHub 1 PROM writes 0 while attaching.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 35 | `cw_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 34 | `pio_op` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 33:32 | `mem_rd_param` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 31:24 | `gfx_cred` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 23:16 | `dw_data_en` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 15:8 | `tnum` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 7:6 | `data_sz` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 5:4 | `src_id` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 3:0 | `pkt_type` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `crm_ct_error_detail_2`

Name and offset are the vendor header's definition (struct member ca_crm_ct_error_detail_2). Linux never touches this register. Access rw: the SHub 1 PROM writes it (established); readability is unknown, so rw stays as the widest access. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none. The SHub 1 PROM writes 0 while attaching.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 55:3 | `pkt_addr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `crm_tnumto`

Name and offset are the vendor header's definition (struct member ca_crm_tnumto). Linux never touches this register. Access rw: the SHub 1 PROM writes it (established); readability is unknown, so rw stays as the widest access. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none. The SHub 1 PROM writes 0 while attaching.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8 | `crm_tnumto_wr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 7:0 | `crm_tnumto_val` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `gart_err`

Name and offset are the vendor header's definition (struct member ca_gart_err). Linux never touches this register. Access rw: the SHub 1 PROM writes it (established); readability is unknown, so rw stays as the widest access. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none. The SHub 1 PROM writes 0 while attaching.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 39:4 | `gart_err_addr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 1:0 | `gart_err_source` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `pcierr_type`

Name and offset are the vendor header's definition (struct member ca_pcierr_type). Linux never touches this register. Access rw: the SHub 1 PROM reads and writes it (established); readability is unknown, so rw stays as the widest access. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none. The SHub 1 PROM writes 0 before every protected configuration access and, after an error bit, expects bit 47 (master abort) among bits 49:40 before it clears it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 49 | `pcierr_mst_retry_tout` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 48 | `pcierr_mst_tabt` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 47 | `pcierr_mst_mabt` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 46 | `pcierr_mst_rd_perr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 45 | `pcierr_mst_wr_perr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 44 | `pcierr_mst_serr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 43 | `pcierr_slv_rd_perr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 42 | `pcierr_slv_wr_perr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 41 | `pcierr_slv_serr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 40 | `pcierr_a64` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 39:36 | `pcierr_cmd` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 35:32 | `pcierr_enb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 31:0 | `pcierr_data` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `pcierr_addr`

Name and offset are the vendor header's definition (struct member ca_pcierr_addr). Linux never touches this register. Access rw: the SHub 1 PROM writes it (established); readability is unknown, so rw stays as the widest access. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none. The SHub 1 PROM writes 0 while attaching and after an error.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `pcierr_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `pci_rd_buf_flush`

Name and offset are the vendor header's definition (struct member ca_pci_rd_buf_flush). Software never touches this register in the code read, so access direction is unknown. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1:0 | `pci_rd_buf_flush` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `pci_dma_addr_extn`

Name and offset are the vendor header's definition (struct member ca_pci_dma_addr_extn). Software never touches this register in the code read, so access direction is unknown. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 28 | `pci_dma_pio_mem_type` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 27:12 | `pci_dma_node_id` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 9:8 | `chiplet_id` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 5:0 | `upper_node_offset` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `agp_dma_addr_extn`

AGP DMA address extension. The 48-bit direct AGP DMA path reads it and requires its node-id field to equal the upper node bits of the target; the node-id field is 16 bits wide at bit 20, which overlaps the pio-mem-type bit 28 the header also names (see the unit page). Name and offset are the vendor header's definition (struct member ca_agp_dma_addr_extn). The 48-bit direct AGP path reads it (established), so it is readable. Whether software or firmware writes it is not shown by the code read; rw stays as the widest access, write direction unknown. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 35:20 | `agp_dma_node_id` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `force_inta`

Name and offset are the vendor header's definition (struct member ca_force_inta). Software never touches this register in the code read, so access direction is unknown. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `force_inta` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `force_intb`

Name and offset are the vendor header's definition (struct member ca_force_intb). Software never touches this register in the code read, so access direction is unknown. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `force_intb` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `debug_vector_sel`

Name and offset are the vendor header's definition (struct member ca_debug_vector_sel). Software never touches this register in the code read, so access direction is unknown. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59:56 | `debug_pm_vsel` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 55:52 | `debug_ps_vsel` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 51:48 | `debug_as_vsel` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 47:44 | `debug_bi_vsel` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 43:40 | `debug_bo_vsel` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 39:36 | `debug_pe_vsel` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 35:32 | `debug_ba_vsel` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 31:28 | `debug_cr_vsel` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 27:24 | `debug_cx_vsel` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 23:20 | `debug_ad_vsel` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 19:16 | `debug_pd_vsel` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 15:12 | `debug_gt_vsel` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 11:8 | `debug_gw_vsel` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 7:4 | `debug_pp_vsel` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 3:0 | `debug_mn_vsel` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `debug_mux_core_sel`

Name and offset are the vendor header's definition (struct member ca_debug_mux_core_sel). Software never touches this register in the code read, so access direction is unknown. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `debug_nsel7` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 58:56 | `debug_msel7` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 54:52 | `debug_nsel6` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 50:48 | `debug_msel6` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 46:44 | `debug_nsel5` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 42:40 | `debug_msel5` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 38:36 | `debug_nsel4` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 34:32 | `debug_msel4` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 30:28 | `debug_nsel3` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 26:24 | `debug_msel3` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 22:20 | `debug_nsel2` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 18:16 | `debug_msel2` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 14:12 | `debug_nsel1` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 10:8 | `debug_msel1` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 6:4 | `debug_nsel0` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 2:0 | `debug_msel0` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `debug_mux_pci_sel`

Name and offset are the vendor header's definition (struct member ca_debug_mux_pci_sel). Software never touches this register in the code read, so access direction is unknown. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `debug_nsel7` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 58:56 | `debug_msel7` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 54:52 | `debug_nsel6` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 50:48 | `debug_msel6` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 46:44 | `debug_nsel5` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 42:40 | `debug_msel5` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 38:36 | `debug_nsel4` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 34:32 | `debug_msel4` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 30:28 | `debug_nsel3` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 26:24 | `debug_msel3` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 22:20 | `debug_nsel2` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 18:16 | `debug_msel2` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 14:12 | `debug_nsel1` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 10:8 | `debug_msel1` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 6:4 | `debug_nsel0` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 2:0 | `debug_msel0` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `debug_domain_sel`

Name and offset are the vendor header's definition (struct member ca_debug_domain_sel). Software never touches this register in the code read, so access direction is unknown. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `debug_domain_h` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 0 | `debug_domain_l` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `gart_ptr_table`

GART table pointer. The provider stores the coretalk address of the page table ORed with 1 (bit 0 valid). Table entries are 8 bytes: the coretalk page address shifted right 12, with bit 63 set for valid. Name and offset are the vendor header's definition (struct member ca_gart_ptr_table). Software only writes it (the table's coretalk address ORed with 1, last store of GART setup). Writability: established. Readability: unknown, so rw stays as the widest access. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 55:12 | `gart_ptr_addr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 0 | `gart_ptr_val` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `gart_tlb_addr`

Name and offset are the vendor header's definition (struct member ca_gart_tlb_addr). Software never touches this register in the code read, so access direction is unknown. Reset value unknown: the header, the provider and the SHub 1 PROM reading state none.

Array of 8 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `gart_tlb_entry_val` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |
| 55:0 | `gart_tlb_addr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioca.h, tioca_provider.h, arch/ia64/sn/pci/tioca_provider.c |  |

### Register `maint_rd_gfx0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:6 | `rd_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_rd_gfx1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:6 | `rd_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_rd_gfx2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:6 | `wrt_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_rd_gfx3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:6 | `rd_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_rd_wd_buff0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:6 | `rd_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_rd_wd_buff1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:6 | `rd_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_rd_wd_buff2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:6 | `rd_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_rd_wd_buff3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:6 | `rd_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_rd_op_queue`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:13 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12:6 | `rd_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_rd_be_buff0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:13 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12:6 | `rd_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_rd_be_buff1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:6 | `rd_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_rd_rmt`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:6 | `rd_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_rd_rd_buff0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:13 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12:6 | `rd_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_rd_rd_buff1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:13 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12:6 | `rd_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_rd_rd_buff2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:13 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12:6 | `rd_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_rd_rd_buff3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:13 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12:6 | `rd_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_wrt_rmt`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:6 | `wrt_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_wrt_gfx0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:6 | `wrt_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_wrt_gfx1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:6 | `wrt_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_wrt_gfx2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:6 | `wrt_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_wrt_gfx3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:6 | `wrt_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_wrt_wd_buff0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:14 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:6 | `wrt_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_wrt_wd_buff1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:14 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:6 | `wrt_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_wrt_wd_buff2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:14 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:6 | `wrt_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_wrt_wd_buff3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:14 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:6 | `wrt_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_wrt_rd_buff0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:6 | `wrt_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_wrt_rd_buff1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:13 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12:6 | `wrt_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_wrt_rd_buff2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:13 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12:6 | `wrt_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `maint_wrt_rd_buff3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `pio_dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:13 | `mbz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12:6 | `wrt_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `sel_ram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rsvd_zero` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `AGP_DIRECT_BASE` | 0x40000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioca.h (CA_AGP_DIRECT_BASE) | Start of the 48-bit AGP direct window, up to 0xffffffffffff. Direct DMA below this base is PIO space. |
| `AGP_DMA_PIO_MEM_TYPE` | 0x10000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioca.h (CA_AGP_DMA_PIO_MEM_TYPE) | Bit 28 of the AGP DMA address extension, named PIO memory type. It overlaps the 16-bit node-id field the header places at bit 20; the header comment says bits 27:26 are unused. |
| `AGP_MAPPED_BASE` | 0x80000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioca.h (CA_AGP_MAPPED_BASE) | Start of the graphics aperture, the part of the GART the AGP driver owns; also the base of the whole aperture. |
| `AGP_MAPPED_SIZE` | 0x40000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioca.h (CA_AGP_MAPPED_SIZE) | Size of the graphics aperture, 1 GiB. Aperture total is 2 GiB. |
| `DIRECT64_COHERENT` | 0x1000000000000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioca_provider.c (tioca_dma_d64) | Packet type 1 (coherent memory get and put) in bits 63:60 of a 64-bit direct DMA address. Type 2 would be non-coherent PIO; the provider always uses 1. Bits 53:0 are the coretalk address. |
| `ERROR_VECTOR` | 0x35 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/intr.h (SGI_TIOCA_ERROR) | Kernel interrupt vector of the TIOCA error interrupt. The handler makes one firmware call and does not read TIOCA registers. |
| `GART_ENTRY_VALID` | 0x8000000000000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioca_provider.h (tioca_paddr_to_gart) | Bit 63 of a GART entry: valid. The rest is the coretalk page address shifted right 12. |
| `PART_NUMBER` | 0xe020 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioca.h (TIOCA_PART_NUM) | Widget part number of the TIOCA. Manufacturer number 0x24, revision A is 1. |
| `PCI32_DIRECT_BASE` | 0xc0000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioca.h (CA_PCI32_DIRECT_BASE) | Start of the 32-bit direct DMA window. The provider sets its size to zero, so the window is unused: the header says an addressing flaw makes 32-bit direct DMA unusable below 3 GiB, and all 32-bit DMA goes through the GART. |
| `PCI32_MAPPED_BASE` | 0xc0000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioca.h (CA_PCI32_MAPPED_BASE) | Start of the PCI 32-bit GART-mapped window (the upper half of the aperture). |
| `PCI32_MAPPED_SIZE` | 0x40000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioca.h (CA_PCI32_MAPPED_SIZE) | Size of the PCI GART-mapped window, 1 GiB (the header comment says 2 GB). |
| `PCI_DMA_PIO_MEM_TYPE` | 0x10000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioca.h (CA_PCI_DMA_PIO_MEM_TYPE) | Bit 28 of the PCI DMA address extension, named PIO memory type. |
| `PIO_ADMIN` | 0x0 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioca.h (CA_PIO_ADMIN, _LEN 0x10000) | PIO window of the internal registers, 64 KiB. |
| `PIO_AGP_DMAREAD` | 0x30000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioca.h (CA_PIO_AGP_DMAREAD) | AGP DMA read buffer, diagnostics, 64 KiB. |
| `PIO_AGP_DMAWRITE` | 0x20000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioca.h (CA_PIO_AGP_DMAWRITE) | AGP DMA write buffer, diagnostics, 64 KiB. |
| `PIO_GFX` | 0x10000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioca.h (CA_PIO_GFX) | Graphics write buffer, diagnostics, 64 KiB. |
| `PIO_PCI_IO` | 0x3000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioca.h (CA_PIO_PCI_IO, _LEN 0x5000000) | PCI I/O cycles, mapped to PCI addresses 0 to 0x04ffffff. |
| `PIO_PCI_MEM` | 0x40000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioca.h (CA_PIO_PCI_MEM, _LEN 0xc0000000) | PCI memory cycles mapped to PCI addresses 0 to 0xbfffffff. |
| `PIO_PCI_MEM_OFFSET` | 0x8000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioca.h (CA_PIO_PCI_MEM_OFFSET, _LEN 0x8000000) | PCI memory cycles at the address offset held in the PIO address offset field of control 1. |
| `PIO_PCI_TYPE0_CONFIG` | 0x1000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioca.h (CA_PIO_PCI_TYPE0_CONFIG, _LEN 0x1000000) | PCI type 0 configuration window, 16 MiB. |
| `PIO_PCI_TYPE1_CONFIG` | 0x2000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioca.h (CA_PIO_PCI_TYPE1_CONFIG, _LEN 0x1000000) | PCI type 1 configuration window, 16 MiB. |
