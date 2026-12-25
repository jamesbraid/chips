# UV4 (UV 400 generation, including UV4A) hub registers

Also known as / searched as: UV4, UV 400, UV400, UV4A, hub part 0x99a1, `uv_mmrs.h` UV4 section.

Per-generation hub MMR map: part number 0x99a1. Moves the BAU and RTC groups, gives the MMR32 window 16 MiB in the v5.4 header and none in v6.6, drops the UV1 to UV3 payload queue (replaced by the proc interrupt queue), fills all 64 bits of event register 0 and adds event register 1. The RTC comparator pending bit moves to bit 19 of event register 2 (0x70100; bit 1 on UV2 and UV3). See the UV4A notes in the address map page.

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

Linux runs the hub's x86-64 processors little-endian. The kernel reads and writes hub registers as 64-bit loads and stores (`readq` and `writeq` in its local, global 64-bit and global 32-bit window helpers; established, `uv_hub.h` at the linux-5.3 pin `4d856f72c10e`). The header also defines one-byte accessors (`readb` and `writeb`) for the local and global 64-bit windows. The 64 system-controller interface slots are one-byte slots at the top of the local bus window ([platform page](../../platforms/uv/README.md#address-spaces-the-cpu-sees)), and the header's own helpers that update them use these byte accessors. The helpers add no read-back or barrier. Whether register stores are posted, and in what order they reach the hub, is **unknown**: no held source says. Routes: a UV hub reference, or a trace of a UV system. The UV administration guides 007-5629-005 and 007-5636-006 were searched on 2026-12-13 and hold no register facts.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) and [MMR address map by generation](../../platforms/uv/mmr-address-map.md#uv-hub-mmr-address-map) |
| reset values | Unknown: the kernel header states no reset value; would be settled by a UV BIOS image or hub reference (none held; the UV guides 007-5629-005 and 007-5636-006 contain no register facts, searched 2026-12-13) or a read of an unwritten register on a UV system (needs the owner's approval) |
| bring-up sequence | [Identifying the generation from the node id register](../../platforms/uv/README.md#hub-generations) and [UV BIOS interface](../../platforms/uv/README.md#firmware-interface-uv-bios). Unknown: the order in which firmware and the kernel program hub registers at boot; would be settled by the boot-time writes in `x2apic_uv_x.c` at the pins (not re-read) or a UV BIOS image |
| interrupts | [Interrupts, IPIs, NMI and the timer](../../platforms/uv/README.md#interrupts-ipis-nmi-and-the-timer) |
| DMA and descriptor formats | [BAU descriptor, payload and the queue entry the UV4 proc interrupt queue also uses](../uv_bau/README.md#message-formats) and [GRU control blocks](../uv_gru/README.md#layout-of-one-chiplet-128-mib) (the BAU driver runs on UV4 and writes the first and last bounds of its proc interrupt queue, with the hub managing the tail; the GRU driver does not, see [what the GRU driver supports](../uv_gru/README.md#what-the-driver-supports)) |
| byte order | [Access width, byte order and ordering](#access-width-byte-order-and-ordering) |
| error behaviour | Unknown: what the hub does on a bad MMR access, a NUMAlink error or a nonexistent node is not in the kernel header; would be settled by a hub reference (none held) or a UV trace. Unit-level results are in the [BAU status codes](../uv_bau/README.md#sequence-established-tlb_uvc) and [GRU exception causes](../uv_gru/README.md#instruction-set) |
| timing and ordering | Unknown: whether register stores are posted and in what order they reach the hub; would be settled by a UV hub reference (none held) or a UV trace (needs the owner's approval). The real-time clock and timer comparator are in [the interrupt and timer table](../../platforms/uv/README.md#interrupts-ipis-nmi-and-the-timer); the counter frequency is firmware data, unknown |
| revision differences | [This generation versus the others](../../platforms/uv/README.md#hub-generations), [UV4A notes](../../platforms/uv/mmr-address-map.md#uv4a) and [the MMR address map](../../platforms/uv/mmr-address-map.md#uv-hub-mmr-address-map) |
| software expectations | [Platform page: address spaces, node numbering and firmware interface](../../platforms/uv/README.md#address-spaces-the-cpu-sees) |
| pixel formats and arithmetic | Not applicable: the hub routes memory and interrupt traffic and has no pixel interpretation |
| algorithms | [Node numbering and global physical addresses](../../platforms/uv/README.md#node-numbering-and-global-physical-addresses) (NASID, gnode, pnode and the global address derivation) |
| errata and driver workarounds | Unknown: the kernel names no hub workaround for this generation (the only named ones are in the BAU driver for UV1 and UV2); would be settled by a hub errata sheet (none held) |
| board wiring | Unknown: blade-level wiring (hub to sockets, NUMAlink ports, base I/O) is not in any held source beyond blade names (007-5629-005 p. 8); would be settled by a UV blade schematic or hardware guide. NMI and system-controller signals reach the hub as event bits, see [the interrupt table](../../platforms/uv/README.md#interrupts-ipis-nmi-and-the-timer) |

Checklist: complete

## Cold read

Last read at c00fd4a6e64b on 2026-12-24: 6 gaps fixed, 0 hardware-only, 0 model approximations listed below.
