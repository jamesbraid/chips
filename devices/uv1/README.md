# UV1 (UV 1000 generation) hub registers

Also known as / searched as: UV1, UV 1000, UV1000, UV100, IP93 blade, hub part 0x88a5, `uv_mmrs.h` UV1 section.

Per-generation hub MMR map: part number 0x88a5. The oldest generation; only the v3.10 header and the v5.x headers carry it. The header read here is `references/code/linux-5.3` at pin `4d856f72c10e`, whose `uv_mmrs.h` is byte-identical to v5.4's. It has a 64 MiB local window and the original GRU, BAU and RTC register groups, and a dual_hub bit in the MMR overlay register (bit 46). None of the kernel files read for this page use dual_hub, so its meaning is **unknown**; a hub reference would settle it. The kernel names the generation "UV100/1000" (linux-5.3 `x2apic_uv_x.c`, established). The header's target physical apic id mask register (0x320130, a 32-bit enable field) sits at the address UV2 and UV3 give to their third BAU activation status register (a 64-bit aux error word); UV1 defines no third status register, so a UV1 model implements only the mask there. On a UV1 system whose ACPI OEM table id is `UVH` (the non-unique apic id mode) the kernel reads it once at boot, keeps bits 31:16 and ORs them into the destination apic id of interrupts that may pass through the hub, a BIOS-chosen setting that "prevents a deadlock between interrupts and IO port operations" (linux-5.4 `x2apic_uv_x.c` `uv_set_apicid_hibit`; established as the driver's statement). Its UV1 BAU path reads only activation status 0 and 1 (`tlb_uv.c`; established).

The register table's role text for `bau_data_broadcast` says UV2 and later: UV1 defines the register but the kernel skips the write on a UV1 hub (linux-5.4 `tlb_uv.c`; established).

The map is generated mechanically from SGI's Linux platform header by [tools/uv-import](../../tools/uv-import/parse.py):
offsets and field positions come from the header's address macros and field masks and are **established** as
definitions; the access letter (read-only or read-write) is the header's comment on each field, where it gives one.
Role text on a register is a paraphrase of how the kernel uses it and is **inferred**; most registers carry none. Reset
values are **unknown** (the header states none). Registers appear only where the kernel header defines them for this
generation; the rest of the hub is unknown. Register offsets by generation are side by side in
[the MMR address map](../../platforms/uv/mmr-address-map.md); window bases, node numbering and interrupt delivery are
on the [platform page](../../platforms/uv/README.md). The BAU and GRU contracts are in [uv_bau](../uv_bau/README.md)
and [uv_gru](../uv_gru/README.md).

Reference: [registers.toml](registers.toml), [registers.md](registers.md).

## Access width, byte order and ordering

Linux runs the hub's x86-64 processors little-endian. The kernel reads and writes hub registers as 64-bit loads and stores (`readq` and `writeq` in its local, global 64-bit and global 32-bit window helpers) and uses one-byte stores only for the 64 system-controller interface slots (linux-5.3 `uv_hub.h`; established). The helpers add no read-back or barrier. The kernel maps the MMR windows uncacheable (linux-5.4 `x2apic_uv_x.c` `map_low_mmrs`, `map_mmr_high`; established), so the processor issues the accesses in program order (inferred from x86 uncacheable memory rules). The BAU path writes activation control, then reads activation status with nothing between and takes idle as completion (`tlb_uv.c` `uv_flush_send_and_wait`, `uv1_wait_completion`), so it expects that read to already reflect the write: a model should update the status within the write (inferred). Unknown: whether the hub completes a store before acknowledging it, and the order in which stores through the global window reach other hubs; a UV hub reference or a trace of a UV system would settle it. The UV administration guides 007-5629-005 and 007-5636-006 were searched on 2026-12-13 and hold no register facts.

For some registers the header also gives a second, `_32`-suffixed offset in the low-memory MMR32 space (`uv_hub.h`); no kernel file read for this page uses them. Examples: `UV1H_BAU_DATA_CONFIG_32` is 0x438, `UV1H_BAU_DATA_BROADCAST_32` 0x440 and `UV1H_LB_BAU_SB_ACTIVATION_CONTROL_32` 0x9a8 (`uv_mmrs.h` at the pin). [registers.toml](registers.toml) lists none of them; the rest are in the header's `_32` macros.

The header marks some fields `WP` without expanding the letter. In the paths the kernel uses it only writes them: the IPI send bit in `ipi_int` (`uv_hub_send_ipi` in `uv_hub.h`) and the activation control register (`uv_bau.h`). Treating them as one-shot triggers is **inferred** from those writes. No kernel file read for this page uses the `mmr_read` and `mmr_write` bits of the TLB control registers, also marked `WP`. What a read of any `WP` field returns is **unknown**.

## Blade wiring (UV 1000 compute blade)

From the blade block diagram in the SGI Altix UV 1000 System User's Guide (007-5663-003, Figure 3-4, p. 42; established as manual text):

| Hub port | Goes to |
|---|---|
| CSI-1 (QPI) | socket P0, its QPI-3, 5.86 GT/s |
| CSI-0 (QPI) | socket P1, its QPI-0, 5.86 GT/s |
| 4 NUMAlink 5 ports | the backplane, 6.25 GT/s per port, 15 GB/s aggregate |
| FB-DIMM channel | two DIMMs on the directory memory riser (directory is 1/16 of main memory size) |
| separate memory interface | reduced-latency DRAM, 733 MT/s |

I/O does not hang off the hub. The two sockets are joined by two QPI links, and each sends one further QPI link (6.4 GT/s; P0 QPI-0, P1 QPI-3) to the mezzanine connector that takes the base I/O, boot drive and PCIe riser cards. The diagram also draws a BMC with GPIO, I2C, JTAG, serial and backplane Ethernet signals, but does not show which of them reach the hub. Hub pin assignments are unknown; a blade schematic would give them.

## Errata and driver workarounds

- BAU concurrent request limit: see [the BAU hardware bugs](../uv_bau/README.md#hardware-bugs-the-driver-works-around).
- Interrupt and IO port deadlock: the BIOS-chosen apic id high bits from the mask register at 0x320130, described at the top of this page, must be ORed into interrupt destinations on `UVH` systems.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) and [MMR address map by generation](../../platforms/uv/mmr-address-map.md#uv-hub-mmr-address-map) |
| reset values | Unknown: the kernel header states no reset value; would be settled by a UV BIOS image or a hub reference (none held; the UV guides 007-5629-005 and 007-5636-006 contain no register facts, searched 2026-12-13) |
| bring-up sequence | [Identifying the generation from the node id register](../../platforms/uv/README.md#hub-generations) and [UV BIOS interface](../../platforms/uv/README.md#firmware-interface-uv-bios) |
| interrupts | [Interrupts, IPIs, NMI and the timer](../../platforms/uv/README.md#interrupts-ipis-nmi-and-the-timer) |
| DMA and descriptor formats | [BAU descriptors and queue](../uv_bau/README.md#message-formats) and [GRU control blocks](../uv_gru/README.md#layout-of-one-chiplet-128-mib) |
| byte order | [Access width, byte order and ordering](#access-width-byte-order-and-ordering) |
| error behaviour | Unknown: what the hub does on a bad MMR access, a NUMAlink error or a nonexistent node is not in the kernel header or the user's guide (007-5663-003 p. 44 says only that NUMAlink is CRC protected); would be settled by a hub reference (none held) or a UV trace. Unit-level results are in the [BAU status codes](../uv_bau/README.md#sequence-established-tlb_uvc) and [GRU exception causes](../uv_gru/README.md#instruction-set) |
| timing and ordering | [Access width, byte order and ordering](#access-width-byte-order-and-ordering); the real-time clock and timer comparator are in [the interrupt and timer table](../../platforms/uv/README.md#interrupts-ipis-nmi-and-the-timer) |
| revision differences | [This generation versus the others](../../platforms/uv/README.md#hub-generations) and [the MMR address map](../../platforms/uv/mmr-address-map.md#uv-hub-mmr-address-map) |
| software expectations | [Platform page: address spaces, node numbering and firmware interface](../../platforms/uv/README.md#address-spaces-the-cpu-sees) |
| pixel formats and arithmetic | Not applicable: the hub routes memory and interrupt traffic and has no pixel interpretation |
| algorithms | [Node numbering and global physical addresses](../../platforms/uv/README.md#node-numbering-and-global-physical-addresses) (NASID, gnode, pnode and the global address derivation) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Blade wiring](#blade-wiring-uv-1000-compute-blade); NMI and system-controller signals reach the hub as event bits, see [the interrupt table](../../platforms/uv/README.md#interrupts-ipis-nmi-and-the-timer) |

Checklist: complete

## Cold read

Last read at d24b4d56c5cb on 2026-12-24: 5 gaps fixed, 4 hardware-only, 0 model approximations listed below. Partial: reset values (no UV BIOS image or hub reference is held); error behaviour on a bad MMR access, a NUMAlink error or a nonexistent node; whether the hub completes a store before acknowledging it and the order stores reach other hubs; the meaning of the dual_hub bit (bit 46 of the MMR overlay register; no code in linux v2.6.35, v3.0 or v5.4 reads it).
