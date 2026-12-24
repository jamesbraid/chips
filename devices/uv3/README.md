# UV3 (UV 300 generation) hub registers

Also known as / searched as: UV3, UV 300, UV300, hub part 0x9578 or 0x4321, `uv_mmrs.h` UV3 section.

Per-generation hub MMR map: part numbers 0x9578 and 0x4321. Adds the router select bit in the node id register, the MMIOH overlay pair (0 and 1) and a GRU GAM configuration register (`gr0_gam_gr_config`). The BAU misc control register gains the prefetch hint bit (bit 37; the v5.3 `uv_mmrs.h` defines it for UV3 and not UV2, established). The kernel uses the m_skt field of `gr0_gam_gr_config` as the left shift that places the node number in a global physical address (linux-5.3 `x2apic_uv_x.c`, established). The RTC comparator pending bit is bit 1 of event register 2 (0x70100), as on UV2 (v5.3 `uv_time.c`, `UVXH_EVENT_OCCURRED2_RTC_1_MASK`, established). The v5.3 `uv_mmrs.h` gives the second MMIOH overlay register (`rh_gam_mmioh_overlay_config1`) the first one's address, 0x1603000, which looks like a copy error (inferred): the v6.6 `uv_mmrs.h` gives 0x1604000 (established), which this map uses (it sits 0x1000 above the first, as the two MMIOH redirect tables do and as UV4 does). A hub reference would settle whether the 5.3 value was ever correct.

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

Linux runs the hub's x86-64 processors little-endian. The kernel reads and writes hub registers as 64-bit loads and stores (`readq` and `writeq` in its local, global 64-bit and global 32-bit window helpers) and uses one-byte stores only for the 64 system-controller interface slots (linux-5.3 `uv_hub.h`; established). The helpers add no read-back or barrier. Linux maps the local MMR window and both global MMR windows (32-bit and 64-bit) uncached (linux-5.3 `x2apic_uv_x.c`, `map_low_mmrs` and `map_mmr_high`; established), so the processor issues the accesses in program order without combining them (inferred from x86 uncached memory). The BAU driver sets the software-acknowledge timeout with three successive stores to the misc control register and no read between them, expecting each to take effect in turn (linux-5.3 `tlb_uv.c`, `enable_timeouts`; inferred).

Unknown: whether the hub completes a store before accepting the next access, and the order in which stores to different hubs or units take effect. A UV hub reference (none held) or a trace of a UV system (hardware-only) would settle it. The UV guides 007-5629-005, 007-5636-006, 007-6351-001 and 007-6361-003 give no register facts.

## Values at OS handoff and reset values

The kernel expects firmware to have set these before it runs. They are not reset values.

- The MMR overlay register has its base and enable bit set; with the bit clear the kernel maps no 64-bit MMR window. The GRU overlay may be left disabled (linux-5.3 `x2apic_uv_x.c`, `map_mmr_high` and `map_gru_high`; established).
- The register at 0x1600000 (`rh_gam_addr_map_config`, `UVH_RH_GAM_CONFIG_MMR` in the kernel) holds m_skt and n_skt, and `gr0_gam_gr_config` holds the global address shift (linux-5.3 `x2apic_uv_x.c`, `get_mn`; established).
- `node_present_table` (16 words) has a bit set per present blade; the kernel counts the bits (linux-5.3 `x2apic_uv_x.c`, `boot_init_possible_blades`; inferred).

Unknown: the value of each register out of reset. No UV firmware or hub reference is held; one of those, or a read on a UV system before firmware writes (hardware-only), would settle it.

## Errors

The first event word, `event_occurred0`, has per-unit error bits: `*_hcerr` in bits 8:0, `*_aoerr0` in bits 19:9 and `*_aoerr1` in bits 30:20, for the units named in [the field table](registers.md#register-event_occurred0) (linux-5.3 `uv_mmrs.h`; established as definitions). What the two suffixes stand for, and what sets each bit, the header does not say, and the platform code reads none of them.

The NUMAlink network is protected by CRC (SGI UV 300 System User Guide 007-6351-001, p. 39; established as manual text). The rack controller keeps a hardware event log of correctable and uncorrectable memory errors and machine checks, read with `uv3dmp` (RMC Software User Guide 007-6361-003, p. 24; established as manual text).

Unknown: what the hub returns or raises on a bad MMR access, a NUMAlink error or a nonexistent node. A hub reference or UV BMC firmware (neither held), or a trace of a UV system (hardware-only), would settle it.

## Board wiring

The UV 300 chassis motherboard (007-6351-001, pp. 34-35, text and Figure 3-3; established as manual text) holds four processors and two HARP ASICs. Each HARP holds two hubs, and each processor connects to one hub by a single 8.0 GT/s QPI channel. That the kernel's UV3 hub (product string "UV300") is one of these is inferred.

| Link | Wiring |
|---|---|
| HARP 0 | QPI to processors 0 and 1; 14 external NUMAlink 7 ports |
| HARP 1 | QPI to processors 2 and 3; 14 external NUMAlink 7 ports |
| HARP 0 to HARP 1 | two NUMAlink 7 links on the board |
| Processor to processor | QPI ring 0-1-2-3-0 |
| Base I/O (Intel Patsburg) | DMI to processor 0 |
| PCIe | each processor drives one x16 and two x8 slots |

A system image needs at least one base I/O board for every 32 processors, as of the manual's publication (p. 32). The single-chassis UV 30EX has its NUMAlink channels disabled (p. 34).

Unknown: how the chassis BMC reaches the HARP (including the NMI signal), and which HARP port each external connector is. A UV 300 board schematic or service document (none held) would settle it.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) and [MMR address map by generation](../../platforms/uv/mmr-address-map.md#uv-hub-mmr-address-map) |
| reset values | Unknown: no held source states one; would be settled by a UV hub reference or a hardware read, see [values at OS handoff](#values-at-os-handoff-and-reset-values) |
| bring-up sequence | [Identifying the generation from the node id register](../../platforms/uv/README.md#hub-generations) and [UV BIOS interface](../../platforms/uv/README.md#firmware-interface-uv-bios) |
| interrupts | [Interrupts, IPIs, NMI and the timer](../../platforms/uv/README.md#interrupts-ipis-nmi-and-the-timer) |
| DMA and descriptor formats | [BAU descriptors and queue](../uv_bau/README.md#message-formats) and [GRU control blocks](../uv_gru/README.md#layout-of-one-chiplet-128-mib) (the BAU driver also runs on UV3; the GRU driver does not, see [what the GRU driver supports](../uv_gru/README.md#what-the-driver-supports)) |
| byte order | [Access width, byte order and ordering](#access-width-byte-order-and-ordering) |
| error behaviour | Unknown: the hub's reaction to a bad access or link fault; would be settled by a hub reference or a UV trace, see [errors](#errors). Unit-level results are in the [BAU status codes](../uv_bau/README.md#sequence-established-tlb_uvc) and [GRU exception causes](../uv_gru/README.md#instruction-set) |
| timing and ordering | Unknown: completion and cross-hub order of register stores; would be settled by a hub reference or a UV trace, see [ordering](#access-width-byte-order-and-ordering). The real-time clock and timer comparator are in [the interrupt and timer table](../../platforms/uv/README.md#interrupts-ipis-nmi-and-the-timer) |
| revision differences | [This generation versus the others](../../platforms/uv/README.md#hub-generations) and [the MMR address map](../../platforms/uv/mmr-address-map.md#uv-hub-mmr-address-map) |
| software expectations | [Platform page: address spaces, node numbering and firmware interface](../../platforms/uv/README.md#address-spaces-the-cpu-sees) |
| pixel formats and arithmetic | Not applicable: the hub routes memory and interrupt traffic and has no pixel interpretation |
| algorithms | [Node numbering and global physical addresses](../../platforms/uv/README.md#node-numbering-and-global-physical-addresses) (NASID, gnode, pnode and the global address derivation) |
| errata and driver workarounds | [BAU misc-control bits the driver sets or clears on UV3](../uv_bau/README.md#hardware-bugs-the-driver-works-around) (no bug is named for UV3) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at d24b4d56c5cb on 2026-12-24: 6 gaps fixed, 4 hardware-only, 0 model approximations listed below. Partial: the reset value of each UV3 register; what the hub does on a bad MMR access, a NUMAlink error or a nonexistent node; whether the hub completes register stores in order; how the chassis BMC is wired to the HARP and which HARP port each external NUMAlink connector is.
