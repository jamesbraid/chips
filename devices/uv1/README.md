# UV1 (UV 1000 generation) hub registers

Also known as / searched as: UV1, UV 1000, UV1000, UV100, IP93 blade, hub part 0x88a5, `uv_mmrs.h` UV1 section.

Per-generation hub MMR map: part number 0x88a5. The oldest generation; only the v3.10 header and the v5.x headers carry it. The header read here is `references/code/linux-5.3` at pin `4d856f72c10e`, whose `uv_mmrs.h` is byte-identical to v5.4's. It has a 64 MiB local window and the original GRU, BAU and RTC register groups, and a dual_hub bit in the MMR overlay register (bit 46). None of the kernel files read for this page use dual_hub, so its meaning is **unknown**; a hub reference would settle it. The kernel names the generation "UV100/1000" (linux-5.3 `x2apic_uv_x.c`, established). The header's target physical apic id mask register (0x320130, a 32-bit enable field) sits at the address UV2 and UV3 give to their third BAU activation status register (a 64-bit aux error word); UV1 defines no third status register. The two are different layouts at one offset. The kernel reads the UV1 mask once at boot to take the high apic id bits for interrupt destinations, and its UV1 BAU path reads only activation status 0 and 1 (linux-5.3 `x2apic_uv_x.c`, `tlb_uv.c`; established). Whether silicon shares one register across generations is **unknown**; a UV1 hub reference would settle it.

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

Linux runs the hub's x86-64 processors little-endian. The kernel reads and writes hub registers as 64-bit loads and stores (`readq` and `writeq` in its local, global 64-bit and global 32-bit window helpers) and uses one-byte stores only for the 64 system-controller interface slots (linux-5.3 `uv_hub.h`; established). The helpers add no read-back or barrier. Whether register stores are posted, and in what order they reach the hub, is **unknown**: no held source says. Routes: a UV hub reference, or a trace of a UV system. The UV administration guides 007-5629-005 and 007-5636-006 were searched on 2026-12-13 and hold no register facts.

For some registers the header also gives a second, `_32`-suffixed offset in the low-memory MMR32 space (`uv_hub.h`); no kernel file read for this page uses them. Examples: `UV1H_BAU_DATA_CONFIG_32` is 0x438, `UV1H_BAU_DATA_BROADCAST_32` 0x440 and `UV1H_LB_BAU_SB_ACTIVATION_CONTROL_32` 0x9a8 (`uv_mmrs.h` at the pin). [registers.toml](registers.toml) lists none of them; the rest are in the header's `_32` macros.

The header marks some fields `WP` without expanding the letter. In the paths the kernel uses it only writes them: the IPI send bit in `ipi_int` (`uv_hub_send_ipi` in `uv_hub.h`) and the activation control register (`uv_bau.h`). Treating them as one-shot triggers is **inferred** from those writes. No kernel file read for this page uses the `mmr_read` and `mmr_write` bits of the TLB control registers, also marked `WP`. What a read of any `WP` field returns is **unknown**.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) and [MMR address map by generation](../../platforms/uv/mmr-address-map.md#uv-hub-mmr-address-map) |
| reset values | Unknown: the kernel header states no reset value; would be settled by a UV BIOS image or a hub reference (none held; the UV guides 007-5629-005 and 007-5636-006 contain no register facts, searched 2026-12-13) |
| bring-up sequence | [Identifying the generation from the node id register](../../platforms/uv/README.md#hub-generations) and [UV BIOS interface](../../platforms/uv/README.md#firmware-interface-uv-bios) |
| interrupts | [Interrupts, IPIs, NMI and the timer](../../platforms/uv/README.md#interrupts-ipis-nmi-and-the-timer) |
| DMA and descriptor formats | [BAU descriptors and queue](../uv_bau/README.md#message-formats) and [GRU control blocks](../uv_gru/README.md#layout-of-one-chiplet-128-mib) |
| byte order | [Access width, byte order and ordering](#access-width-byte-order-and-ordering) |
| error behaviour | Unknown: what the hub does on a bad MMR access, a NUMAlink error or a nonexistent node is not in the kernel header; would be settled by a hub reference (none held) or a UV trace. Unit-level results are in the [BAU status codes](../uv_bau/README.md#sequence-established-tlb_uvc) and [GRU exception causes](../uv_gru/README.md#instruction-set) |
| timing and ordering | [Access width, byte order and ordering](#access-width-byte-order-and-ordering); the real-time clock and timer comparator are in [the interrupt and timer table](../../platforms/uv/README.md#interrupts-ipis-nmi-and-the-timer) |
| revision differences | [This generation versus the others](../../platforms/uv/README.md#hub-generations) and [the MMR address map](../../platforms/uv/mmr-address-map.md#uv-hub-mmr-address-map) |
| software expectations | [Platform page: address spaces, node numbering and firmware interface](../../platforms/uv/README.md#address-spaces-the-cpu-sees) |
| pixel formats and arithmetic | Not applicable: the hub routes memory and interrupt traffic and has no pixel interpretation |
| algorithms | [Node numbering and global physical addresses](../../platforms/uv/README.md#node-numbering-and-global-physical-addresses) (NASID, gnode, pnode and the global address derivation) |
| errata and driver workarounds | [BAU hardware bug on UV1: concurrent request limit](../uv_bau/README.md#hardware-bugs-the-driver-works-around) |
| board wiring | Unknown: blade-level wiring (hub to sockets, NUMAlink ports, base I/O) is not in any held source beyond blade names (007-5629-005 p. 8); would be settled by a UV blade schematic or hardware guide. NMI and system-controller signals reach the hub as event bits, see [the interrupt table](../../platforms/uv/README.md#interrupts-ipis-nmi-and-the-timer) |

Checklist: complete

## Cold read

Last read at 31e299e75343 on 2026-12-24: 3 gaps fixed, 1 hardware-only, 0 model approximations listed below. Partial: reset values (no UV BIOS image or hub reference is held to check against); error behaviour on a bad MMR access, a NUMAlink error or a nonexistent node; whether stores are posted and in what order they reach the hub; the meaning of the dual_hub bit (bit 46 of the MMR overlay register); whether the apic id mask register at 0x320130 is shared with later generations; blade wiring (no blade schematic is held, so it is the hardware-only item).
