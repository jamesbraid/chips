# UV5 (UV 500 generation) hub registers

Also known as / searched as: UV5, UV 500, UV500, hub part 0xa171, RH10 address map, `uv_mmrs.h` UV5 section.

Per-generation hub MMR map: part number 0xa171. Uses the RH10 address-map registers (0x470000 group) with wider base fields (bits 51:25 for the MMR and GRU overlays, 51:26 for MMIOH); no BAU or GRU queue, descriptor or TLB register groups appear in the kernel header (the only GRU register is `gr0_gam_gr_config`), and the node id register loses the nodes-per-bit field and narrows its node id to 7 bits (38:32). The RTC comparator pending bit is bit 3 of event register 2 (0x70100, field `rtc_1`). The generated map holds only the 25 registers the header defines for it. They are read from the `references/code/linux` checkout at pin `c339f4010dea` (a mainline tree of October 2026 whose `uv_mmrs.h` is the v6.6 one; the linux-5.3 header has no UV5 section).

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

Linux runs the hub's x86-64 processors little-endian. The kernel reads and writes hub registers as 64-bit loads and stores (`readq` and `writeq` in its local, global 64-bit and global 32-bit window helpers; established, mainline `uv_hub.h`). The header also defines one-byte accessors (`uv_read_local_mmr8` and its peers, over `readb` and `writeb`); a Library search of the mainline tree on 2026-12-24 found no caller. The only byte-wide area the header names is 64 system-controller interface slots at the top of the local bus window, local MMR offsets 0x1ffffc0 to 0x1ffffff (`SCIR_WINDOW_COUNT`, `SCIR_LOCAL_MMR_BASE`; established). The linux-5.3 header has the same 64-bit helpers, byte accessors and window, and that kernel (UV1 to UV4 only) writes a byte per CPU at slot `apicid & 0x3f`: bit 0 is a heartbeat toggled once a second, bit 1 is set while the CPU is busy, 0x03 is written when the CPU comes online and 0xff when it goes offline (established, linux-5.3 `uv_hub.h` and `x2apic_uv_x.c`). Whether a UV5 hub still decodes these slots is **unknown**; a UV5 system or hub reference would settle it. The helpers add no read-back or barrier. Whether register stores are posted, and in what order they reach the hub, is **unknown**: no held source says. Routes: a UV hub reference, or a trace of a UV system. The UV administration guides 007-5629-005 and 007-5636-006 were searched on 2026-12-13 and hold no register facts.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) and [MMR address map by generation](../../platforms/uv/mmr-address-map.md#uv-hub-mmr-address-map) |
| reset values | Unknown: the kernel header states no reset value; would be settled by a UV BIOS image or hub reference (none held; the UV guides 007-5629-005 and 007-5636-006 contain no register facts, searched 2026-12-13) or a read of an unwritten register on a UV system (needs the owner's approval) |
| bring-up sequence | [Identifying the generation from the node id register](../../platforms/uv/README.md#hub-generations) and [UV BIOS interface](../../platforms/uv/README.md#firmware-interface-uv-bios) |
| interrupts | [Interrupts, IPIs, NMI and the timer](../../platforms/uv/README.md#interrupts-ipis-nmi-and-the-timer) |
| DMA and descriptor formats | Unknown: the UV5 map defines no BAU message or queue registers and no GRU queue, descriptor or TLB registers; it holds the GRU address overlay (`rh10_gam_gru_overlay_config`), one GRU config register (`gr0_gam_gr_config`, subspace bit 10) and two event bits named for the BAU (`bau_data` in event register 1, `bau_dashboard_int` in event register 2), so no descriptor layout is known for this generation (UV1 to UV4 layouts are on [uv_bau](../uv_bau/README.md) and [uv_gru](../uv_gru/README.md)); would be settled by a UV5 hub reference (none held) or a UV5 kernel carrying the unit. |
| byte order | [Access width, byte order and ordering](#access-width-byte-order-and-ordering) |
| error behaviour | Unknown: what the hub does on a bad MMR access, a NUMAlink error or a nonexistent node is not in the kernel header, and the UV5 map has no BAU or GRU queue, descriptor or TLB registers there; would be settled by a hub reference (none held) or a UV trace |
| timing and ordering | [Access width, byte order and ordering](#access-width-byte-order-and-ordering); the real-time clock and timer comparator are in [the interrupt and timer table](../../platforms/uv/README.md#interrupts-ipis-nmi-and-the-timer) |
| revision differences | [This generation versus the others](../../platforms/uv/README.md#hub-generations) and [the MMR address map](../../platforms/uv/mmr-address-map.md#uv-hub-mmr-address-map) |
| software expectations | [Platform page: address spaces, node numbering and firmware interface](../../platforms/uv/README.md#address-spaces-the-cpu-sees) |
| pixel formats and arithmetic | Not applicable: the hub routes memory and interrupt traffic and has no pixel interpretation |
| algorithms | [Node numbering and global physical addresses](../../platforms/uv/README.md#node-numbering-and-global-physical-addresses) (NASID, gnode, pnode and the global address derivation) |
| errata and driver workarounds | Unknown: the kernel names no hub workaround for this generation (the only named ones are in the BAU driver for UV1 and UV2); would be settled by a hub errata sheet (none held) |
| board wiring | Unknown: blade-level wiring (hub to sockets, NUMAlink ports, base I/O) is not in any held source beyond blade names (007-5629-005 p. 8); would be settled by a UV blade schematic or hardware guide. NMI and system-controller signals reach the hub as event bits, see [the interrupt table](../../platforms/uv/README.md#interrupts-ipis-nmi-and-the-timer) |

Checklist: complete

## Cold read

Last read at d24b4d56c5cb on 2026-12-24: 1 gaps fixed, 4 hardware-only, 0 model approximations listed below.
