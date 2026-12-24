# UV3 (UV 300 generation) hub registers

Also known as / searched as: UV3, UV 300, UV300, hub part 0x9578 or 0x4321, `uv_mmrs.h` UV3 section.

Per-generation hub MMR map: part numbers 0x9578 and 0x4321. Adds the router select bit in the node id register, the MMIOH overlay pair (0 and 1) and a GRU GAM configuration register (`gr0_gam_gr_config`). The BAU misc control register gains the prefetch hint bit (bit 37; the v5.3 `uv_mmrs.h` defines it for UV3 and not UV2, established). The kernel uses that register's m_skt as the left shift that places the node number in a global physical address (linux-5.3 `x2apic_uv_x.c`, established). The RTC comparator pending bit is bit 1 of event register 2 (0x70100), as on UV2 (v5.3 `uv_time.c`, `UVXH_EVENT_OCCURRED2_RTC_1_MASK`, established). The v5.3 `uv_mmrs.h` gives the second MMIOH overlay register (`rh_gam_mmioh_overlay_config1`) the first one's address, 0x1603000, which looks like a copy error (inferred): the v6.6 `uv_mmrs.h` gives 0x1604000 (established), which this map uses (it sits 0x1000 above the first, as the two MMIOH redirect tables do and as UV4 does). A hub reference would settle whether the 5.3 value was ever correct.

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

Linux runs the hub's x86-64 processors little-endian. The kernel reads and writes hub registers as 64-bit loads and stores (`readq` and `writeq` in its local, global 64-bit and global 32-bit window helpers) and uses one-byte stores only for the 64 system-controller interface slots (linux-5.3 `uv_hub.h`; established). The helpers add no read-back or barrier. Whether register stores are posted, and in what order they reach the hub, is **unknown**: no held source says. Routes: a UV hub reference (none held), or a trace of a UV system (hardware-only). The UV administration guides 007-5629-005 and 007-5636-006 were searched on 2026-12-13 and hold no register facts.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) and [MMR address map by generation](../../platforms/uv/mmr-address-map.md#uv-hub-mmr-address-map) |
| reset values | Unknown: the kernel header states no reset value; would be settled by a UV hub reference (none held; the UV guides 007-5629-005 and 007-5636-006 contain no register facts, searched 2026-12-13) or a read of an unwritten register on a UV system (hardware-only; no read is proposed here) |
| bring-up sequence | [Identifying the generation from the node id register](../../platforms/uv/README.md#hub-generations) and [UV BIOS interface](../../platforms/uv/README.md#firmware-interface-uv-bios) |
| interrupts | [Interrupts, IPIs, NMI and the timer](../../platforms/uv/README.md#interrupts-ipis-nmi-and-the-timer) |
| DMA and descriptor formats | [BAU descriptors and queue](../uv_bau/README.md#message-formats) and [GRU control blocks](../uv_gru/README.md#layout-of-one-chiplet-128-mib) (the BAU driver also runs on UV3; the GRU driver does not, see [what the GRU driver supports](../uv_gru/README.md#what-the-driver-supports)) |
| byte order | [Access width, byte order and ordering](#access-width-byte-order-and-ordering) |
| error behaviour | Unknown: what the hub does on a bad MMR access, a NUMAlink error or a nonexistent node is not in the kernel header; would be settled by a hub reference (none held) or a UV trace (hardware-only). Unit-level results are in the [BAU status codes](../uv_bau/README.md#sequence-established-tlb_uvc) and [GRU exception causes](../uv_gru/README.md#instruction-set) |
| timing and ordering | Unknown: whether register stores are posted, and in what order they reach the hub; would be settled by a UV hub reference (none held) or a trace of a UV system (hardware-only). The real-time clock and timer comparator are in [the interrupt and timer table](../../platforms/uv/README.md#interrupts-ipis-nmi-and-the-timer) |
| revision differences | [This generation versus the others](../../platforms/uv/README.md#hub-generations) and [the MMR address map](../../platforms/uv/mmr-address-map.md#uv-hub-mmr-address-map) |
| software expectations | [Platform page: address spaces, node numbering and firmware interface](../../platforms/uv/README.md#address-spaces-the-cpu-sees) |
| pixel formats and arithmetic | Not applicable: the hub routes memory and interrupt traffic and has no pixel interpretation |
| algorithms | [Node numbering and global physical addresses](../../platforms/uv/README.md#node-numbering-and-global-physical-addresses) (NASID, gnode, pnode and the global address derivation) |
| errata and driver workarounds | [BAU misc-control bits the driver sets or clears on UV3](../uv_bau/README.md#hardware-bugs-the-driver-works-around) (no bug is named for UV3) |
| board wiring | Unknown: blade-level wiring (hub to sockets, NUMAlink ports, base I/O) is not in any held source. The 007-5629-005 manual (p. 8) names blades only for the UV1000 (IP93), not UV3, so it does not settle this; would be settled by a UV3 blade schematic or hardware guide (none held). NMI and system-controller signals reach the hub as event bits, see [the interrupt table](../../platforms/uv/README.md#interrupts-ipis-nmi-and-the-timer) |

Checklist: complete

## Cold read

Last read at 31e299e75343 on 2026-12-24: 9 gaps fixed, 3 hardware-only, 0 model approximations listed below. Partial: the reset value of each UV3 register; what the hub does on a bad MMR access, a NUMAlink error or a nonexistent node; whether register stores are posted and in what order they reach the hub.
