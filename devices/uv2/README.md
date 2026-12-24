# UV2 (UV 2000 and 3000 generation) hub registers

Also known as / searched as: UV2, UV 2000, UV 3000 (UV2 generation), hub part 0x8eb8 or 0x1111, `uv_mmrs.h` UV2 section.

Per-generation hub MMR map: part numbers 0x8eb8 and 0x1111. The second generation; the header at the linux-5.3 pin the platform page cites (`4d856f72c10e`) carries UV1 as well, see [uv1](../uv1/README.md). The RTC register is replicated across the cache lines of its page: the kernel comment says from hub revision 2.0, and the kernel reads UV1 at offset 0 and later hubs at a per-processor cache-line offset (linux-5.3 `uv_time.c`, established; the replication itself is not in the register header). The RTC comparator pending bit is bit 1 of event register 2 (0x70100); on UV1 the same comparator is bit 52 of event register 0 (0x70000). The kernel's timer code reads and clears the one bit on each generation (linux-5.3 `uv_time.c`, established; the bit positions are established from the header). The global 32-bit MMR window is 32 MiB at 0xfc000000, half the UV1 size (the local window is 32 MiB at 0xfa000000; [platform page](../../platforms/uv/README.md#address-spaces-the-cpu-sees)).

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

Linux runs the hub's x86-64 processors little-endian. The kernel reads and writes hub registers as 64-bit loads and stores (`readq` and `writeq` in its local, global 64-bit and global 32-bit window helpers) and uses one-byte stores only for the 64 system-controller interface slots (linux-5.3 `uv_hub.h`; established). The helpers add no read-back or barrier. Whether register stores are posted, and in what order they reach the hub, is **unknown**: no held source says. Route: a UV hub reference. The UV administration guides 007-5629-005 and 007-5636-006 were searched on 2026-12-13 and hold no register facts.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) and [MMR address map by generation](../../platforms/uv/mmr-address-map.md#uv-hub-mmr-address-map) |
| reset values | Unknown: the kernel header states no reset value; would be settled by a UV BIOS image or a UV hub reference (none held; see the access section for the guides searched) |
| bring-up sequence | [Identifying the generation from the node id register](../../platforms/uv/README.md#hub-generations) and [UV BIOS interface](../../platforms/uv/README.md#firmware-interface-uv-bios) |
| interrupts | [Interrupts, IPIs, NMI and the timer](../../platforms/uv/README.md#interrupts-ipis-nmi-and-the-timer) |
| DMA and descriptor formats | [BAU descriptors and queue](../uv_bau/README.md#message-formats) and [GRU control blocks](../uv_gru/README.md#layout-of-one-chiplet-128-mib) |
| byte order | [Access width, byte order and ordering](#access-width-byte-order-and-ordering) |
| error behaviour | Unknown: what the hub does on a bad MMR access, a NUMAlink error or a nonexistent node is not in the kernel header; would be settled by a UV hub reference (none held). Unit-level results are in the [BAU status codes](../uv_bau/README.md#sequence-established-tlb_uvc) and [GRU exception causes](../uv_gru/README.md#instruction-set) |
| timing and ordering | [Access width, byte order and ordering](#access-width-byte-order-and-ordering); the real-time clock and timer comparator are in [the interrupt and timer table](../../platforms/uv/README.md#interrupts-ipis-nmi-and-the-timer) |
| revision differences | [This generation versus the others](../../platforms/uv/README.md#hub-generations) and [the MMR address map](../../platforms/uv/mmr-address-map.md#uv-hub-mmr-address-map) |
| software expectations | [Platform page: address spaces, node numbering and firmware interface](../../platforms/uv/README.md#address-spaces-the-cpu-sees) |
| pixel formats and arithmetic | Not applicable: the hub routes memory and interrupt traffic and has no pixel interpretation |
| algorithms | [Node numbering and global physical addresses](../../platforms/uv/README.md#node-numbering-and-global-physical-addresses) (NASID, gnode, pnode and the global address derivation) |
| errata and driver workarounds | [BAU hardware bugs on UV2](../uv_bau/README.md#hardware-bugs-the-driver-works-around) and the UV2 revision 1 special case in [node numbering](../../platforms/uv/README.md#node-numbering-and-global-physical-addresses) |
| board wiring | Unknown: blade-level wiring (hub to sockets, NUMAlink ports, base I/O) is not in any held source. The held UV2 blade names are IP109 and IP109-BASEIO, from a UV 2000 system controller listing (007-5636-006 printed p. 16, established as manual text); would be settled by a UV2 blade schematic or hardware guide. NMI and system-controller signals reach the hub as event bits, see [the interrupt table](../../platforms/uv/README.md#interrupts-ipis-nmi-and-the-timer) |

Checklist: complete

## Cold read

Last read at 31e299e75343 on 2026-12-24: 6 gaps fixed, 3 hardware-only, 0 model approximations listed below.
