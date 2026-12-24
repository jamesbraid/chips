# TIOCP: what the SHub 2 firmware does to one at attach, and the bus record it builds

Question. When the SHub 2 PROM (`shub2snprom.bin`, snprom 10.54 build 70399, SAL 1.54, sha256 `3ea833181fda8968a5297043f2260d2fc255983ecca1d418292ee008b5e2c793`) finds a TIOCP behind a TIO, which registers does it touch, in what order and with what values, which windows does it use, what bus record does it hand to the kernel, and what does it read from the chip? This is the PROM half of the TIOCP contract; the kernel half and the register layouts are on [the TIOCP page](README.md), [the register tables](registers.md) and [the extra registers](registers-extra.md). The TIO side of the same discovery is [the TIO PROM page](../tio/prom-access.md). The ordered contract for a disk controller behind the bridge, for the PROM and for Linux, is [the storage contract page](storage-contract.md).

**Method.** Whole image decompiled in Ghidra with the IA-64 module (SN2 import); the routines named below were read in full and each constant, store width, mask and compare re-checked in an `ia64-linux-gnu-objdump` listing of the same bytes. Names in quotes are strings the image prints (it prints SGI's field names for its own bridge record, for example `pbi_int_ate_size`); register names elsewhere are the page's. Nothing was run and no hardware was read.

**Grades.** *established*: the access, width, value or branch is read in the listing. *established*: what the PROM needs or tolerates, never a silicon fact. *inferred*: reasoned, reason given. *unknown*: not settled, with what would settle it. No TIOCP register specification is held, so no reset value is established.

**Not read: the EFI side.** The EFI root-bridge driver the brief asks about is part of the EFI component the PROM loads after "Running" (FIT type `0x1f`), not of the flat PROM listing: the image holds no string for a root-bridge protocol and none of the routines below is the EFI driver. What this page gives for the windows is what the PROM's own bridge code uses (the SAL I/O runtime and the attach), which the EFI driver reaches through the SAL calls. The EFI component would have to be extracted from the FIT and read to settle the driver's own accesses.

## How a TIOCP is found (established, from the [TIO page](../tio/prom-access.md#corelet-discovery-and-ice-registers-established))

`tio_init` (`0xff4cc2d0`) reads the 4-byte identification word at widget window n of the TIO (`bit 63 | NASID << (40 - V) | n * 0x1000_0000`, n = 0 to 2, `ld4.acq` at `0xff4cc146`) and takes part = bits 27:12. Part `0xe000` or `0xe010` is a TIOCP, attached when the slot-type word `0xff4cc5c0` (a system-controller answer for the board, the same word whose list the TIO page gives) is one of `0x6a 0x5e 0x700 0x800 0x6c 0x2b 0x66 0x6b 0x300 0x7b 0xd00 0x500` or `0x600`. Then it calls, in order:

1. `0xff4cae30` (early bridge initialisation, below),
2. `0xff513d10` (`bridge_discover`, below),

and the attach itself, `tiocp_attach` (`0xff569f40`, descriptor `0xff6719c0`), runs later from the I/O set-up. Every register helper behind them (`pcireg_*`, `0xff507650` to `0xff5132d0`) takes either a raw bridge pointer or a bridge record, tests the 4-byte word at offset 0 (part `0xe000` or `0xe010` with manufacturer `(word >> 1 & 0x7ff) == 0x24` is type 3, TIOCP; part `0xd102` or `0xd112` with the same manufacturer is type 2, PIC) and does the same 8-byte access for both types unless the entry says otherwise. All register accesses are 8-byte loads and stores to the bridge's uncached window address.

## Early initialisation, `0xff4cae30` (established)

In order:

| # | Access | Value | Note |
|---|---|---|---|
| 1 | W `+0x110` (`cp_int_rst_stat`) | `0x0000_ffff_7fc0_fe7b` | `pcireg_intr_reset_set` |
| 2 | R `+0x20` (`cp_control`), W with bit 9 cleared (`0x200`) | | `pcireg_control_bit_clr` |
| 3 | W `+0x108` (`cp_int_enable`) | 0 | `0xff513c80` makes rows 3 to 5, in this order |
| 4 | W `+0x110` | all ones | |
| 5 | W `+0x128` (`cp_int_host_err`) | 0 | |
| 6 | W `+0x80` (`cp_dir_map`) | 0 | `pcireg_dirmap_set` |
| 7 | W `+0x280`, W `+0x288` (`cp_rrb_map[0]`, `[1]`) | `0x8888_9999` each | `pcireg_rrb_set` |

## `bridge_discover`, `0xff513d10` (established)

Reads the identification (`pcireg_id_get`: one 8-byte load of `+0x0`; prints `bridge_discover: Enter - bridge_base = 0x%lx, bridge_id = 0x%x`), asks the system controller for the board's NIC string (`0xff514490`; with the simulator marker in CPU ID register 2 it uses a fixed string instead) and for the board type, and builds the PROM's configuration records (`0xff501e20`, `0xff5135d0`: record fields, the "Laser" identifier from the NIC string). No bridge register other than the identification word is touched. A board-type answer outside the PROM's table names the board "WEIRDIO" and the records are still built. The type letters the name table knows (the high byte of the controller's board answer, `0xff4924e0`) are `0x3d` "IXbrick", `0x23` "PXbrick", `0x76` "CGbrick", `0x6b` "IAbrick", `0x6a` "PAbrick", `0x5e` "SAbrick", `0x62` "GAbrick", `0x66` "OpusTiobrick", `0x2b` "AthenaBrick", `0x7d`, `0x2c` and `0x2e` "Extendedbrick", and `0x6f`, `0x6d`, `0x6c` and `0x7b` "onboardIO". This is the family of codes the TIO page's gating list tests; it is a controller answer, not a TIOCP register.

## `tiocp_attach`, `0xff569f40` (established)

Argument: the board component record built above (`+0x18` the hub provider pointer, `+0x28` the widget number, `+0xc` the hub widget id). The bridge base is `0xff569cb0` (a call through the provider, offset 0 size 8) and the corelet index is bits 29:28 of it. Prints `tiocp_attach: ioboard=0x%x, bridge=0x%lx, corelet=0x%x`.

**Refusals.** The slot-type word `0x400` (two-slot PCIe) and `0x62` skip the attach (the record is not built, return -1). The gate list on the TIO page does not contain `0x400`, so the two agree. Step 1 below runs before this test (call at `0xff56a0bc`, test at `0xff56a0c0`), so a refused board still has its interrupt latches cleared.

**Register traffic, in order:**

| # | Access | Value | Note |
|---|---|---|---|
| 1 | W `+0x110` | all ones | clears every interrupt latch |
| 2 | R `+0x0` (8 bytes) | | `bs_rev_num` = revision (bits 31:28) in bits 3:0 and part (27:12) shifted to bit 4 and up |
| 3 | R TIO `0x9006_0e80` twice (the TIO's node-number register, through its global window) | | `bs_tio_rev_num`, same packing; part `0x4422` with revision 1 prints "A", revision 2 "B", anything else "unknown" (`tiocp_attach: %s ASIC: rev %s (code=0x%x)`) |
| 4 | R `+0x20` (bits 5:4 = speed) and R `+0x8` (bit 33 = PCI-X mode) | | `pbi_bridge_mode` = `speed * 2 | pcix` |
| 5 | W 0 to `+0x18000 + 8 i`, `+0x18800 + 8 i`, `+0x19000 + 8 i`, i = 0 to 255 | `st8.rel` | the three banks of the write-request RAM, 256 entries each ([extra registers](registers-extra.md)); one 8-byte store per entry |
| 6 | W `+0x120` (`cp_int_device`) | `0x006d_b6db` | `pcireg_intr_device_set`: each of eight lines gets the same 3-bit field, value 3 |
| 7 | R/W `+0x80` (`cp_dir_map`) | see below | `0xff590380`, direct-map set-up |
| 8 | R `+0x20`, W `+0x20` | see below | `cp_control` |
| 9 | W `+0x10000 + 8 i` := 0, i = 0 to 1023 | | `pcireg_int_ate_set`, the whole internal translation RAM |
| 10 | W `+0x118` (`cp_int_mode`) := 0, R `+0x50` (flush read), W `+0x118` := `0x600` | | `pcireg_intr_mode_set`, `pcibr_tflush_get` |
| 11 | per device 0 to 3: config reads, `cp_device[n]` writes, read-buffer allocation | below | `0xff55a730`, `0xff55bc30`, `0xff55c580`, `0xff5587a0`, `0xff557a10` |

`cp_dir_map` (step 7): the direct-mapped DMA target is the first node that has memory (`0xff4879d0`), shifted to the PROM's window; for a TIOCP the register is read-modify-written as `bits 25:20 := (diroff * 8 & 0x3f00000)` then `bits 16:0 := diroff & 0x1ffff` (`pcireg_dirmap_diroff_set`, `diroff` = that address `>> 31`); the PIC-only widget field (`pcireg_dirmap_wid_set`, bits 23:20) and the PIC-only interrupt-destination target id (`pcireg_intr_dst_target_id_set`) are **not** written for a TIOCP (the helpers act only for type 2). Bit 17 (`0x20000`, "add 512") is set when the base is `0x2000_0000` and cleared otherwise (`0xff50bca0`, `0xff50bfb0`).

`cp_control` (step 8), mask order read in the listing (`0xff56af40` to `0xff56b0dc`): read; clear bits 55:48, bits 42:40, bit 62 and bit 61; set bit 30 unless `(2 >> tio_rev) & 1`; clear bit 30 again when `(4 >> tio_rev) & 1`; set bits 31 and 29; clear bit 21; write. (`tio_rev` is bits 3:0 of `bs_tio_rev_num`, the TIO revision of step 3. Revision 0 and revisions 3 and up leave bit 30 set; revision 2 sets and then clears it; revision 1 does neither, so bit 30 keeps the value read back. What bit 30 is: unknown. Bit 21, cleared here, is the page-size bit the SN2 Linux bus fix-up later clears for pages under 16 KiB and sets otherwise (`PCIBR_CTRL_PAGE_SIZE` in `pcibr_provider.h`, `pcibr_bus_fixup` in `pcibr_provider.c`): established.)

Slot set-up (step 11) runs in passes over device numbers `bs_min_slot` = 0 to `bs_max_slot` = 3 (`+0xf0`, `+0xf1`): first the config probe for every slot, then address-space set-up for every slot, then the device register for every slot; the slot-type switch described below, a PCI-X-only pass of `pcibr_slot_info_free` (`0xff55b720`, string `pcibr_slot_info_free: slot=%d`) over every slot, `pcibr_initial_rrb` once, and the per-type `pcibr_rrb_alloc_init` calls follow:

- **Config probe, `pcibr_slot_info_init` (`0xff55a730`):** the vendor and device word (register `0x0`, 4 bytes, type-0 window below; `0xffff` means empty and the slot is skipped) of each function is read through the guarded access routine `0xff559840` (via `0xff558e50`). That routine writes `0x40` to `+0x110` after the access (call at `0xff55993c`) and runs a flush; a failed access returns "failed" to the caller and the slot is treated as empty. The probe's other reads (header type at register `0xe`, one byte, bit 7 = multi-function, up to eight functions, with a TIO revision of 1 only two; registers `0xc`, `0xd`, `0x3e`; the command register; the BARs) are plain loads (`0xff58f9b0`) and its config writes (cache line size, which the image's own message says is set to `0x20`; latency timer; BAR sizing, `0xff58fe60`) are plain stores: none of them writes `+0x110`. On a PCI-X mode bus it also looks for the PCI-X capability (the image prints `PCI-X capability at ...`; not read further). A device with vendor `0x10a9` and device `0x100a` (an IOC4) gets a special fix-up (`0xff556c70`). A device header type other than 0 and 1 prints `strange header type`. That bit 6 is a bus-error latch is **inferred** only from the write following each guarded probe: the error handler's name table starts at bit 8, so the image names nothing below that. What `0x40` clears: unknown.
- **Address-space set-up, `pcibr_slot_addr_space_init` (`0xff55bc30`):** BAR sizing by config writes and reads; each BAR is placed in the slot's device-direct window or the shared window (below).
- **Device register, `pcibr_slot_device_init` (`0xff55c580`):** R `cp_device[n]` (`+0x200 + 8 n`), clear bit 27 and set bit 25 (a PIC of revision 1 gets bits 27 and 25 cleared instead), then for devices 0 to 2 set bit 12 and bit 18 and replace bits 11:0 by the device-direct window base `>> 20` with bit 13 cleared; device 3 uses the shared window and has bits 12:0 cleared apart from the base field, bit 18 set. W `cp_device[n]`. Field meanings are unknown; constants read in the listing.
- **Read buffers, `pcibr_rrb_alloc_init` and `pcibr_initial_rrb` (`0xff557a10`, `0xff5587a0`):** read buffers are assigned per slot through `cp_rrb_map` (`+0x280`, `+0x288`), `cp_resp_status` (`+0x290`) and `cp_resp_clear` (`+0x298`) via helpers `0xff557040` and `0xff557380`, 4 buffers for the first requests of a slot (`pcibr_rrb_alloc_init(.., 4)`) and 2 for the secondary virtual channel in the split case; for a PCI-X mode bridge (bit 0 of `pbi_bridge_mode`) the attach (call at `0xff56be3c`) and the slot routines `0xff559390` and `0xff559dc0`, not these two read-buffer routines, also call `0xff556970`, which touches no bridge register (read in the listing): from the bridge record's words `+0x190` (n) and `+0x194` it returns -1 when n is 0 and 0 when n is over 16, else divides 100 x (16 - n) by the `+0x194` word (`0xff4269c0`) and returns 100 if the quotient is over 100, otherwise the quotient plus 1; the calls at `0xff5595bc` and `0xff56be3c` store it at record `+0x198`. The exact counts follow what is found; the register contract is "read/write storage".

These are the accesses the PROM makes to the bridge; what a model needs is that each register is plain read/write storage, that the 256 + 256 + 256 write-request entries and the 1024 translation entries accept 8-byte stores, that `+0x110` accepts any write, and that config reads of the four device windows return `0xffffffff` for an empty device (see "What a model must return").

## The windows (established, `pcibr_addr_pci_to_xio`, `0xff555600`, and the register helpers)

Offsets are from the bridge's widget window (`bit 63 | NASID << (40 - V) | corelet * 0x1000_0000`, so each corelet is a 256 MiB window):

| Window | Offset | Source |
|---|---|---|
| Type-0 configuration, bus 0 | `0x21000 + device * 0x1000 + function * 0x100 + register`, device 0 to 3 here | `0xff512c80` type 3: `(dev * 0x400 + func * 0x40 + reg / 4 + 0x8400) * 4`; the PIC form is `(dev + 1) * 0x1000 + ... + 0x20000` |
| Type-1 configuration | write `cp_pci_cfg` (`+0xc8`) := `(bus << 16) | (device << 11)`, then access `0x28000 + function * 0x100 + register` | `0xff50cbc0`, `0xff512fe0` |
| Device-direct window 0 and 1 | `0x200000` and `0x400000` (2 MiB each, PCI address ranges `0x200000..0x3fffff` and `0x400000..0x5fffff` in the record) | `0xff555600`: `iVar4 * 0x200000 + 0x200000` |
| Device-direct window 2 and 3 | `0x600000` and `0x700000` (1 MiB each; PCI ranges `0x600000..0x6fffff` and `0x0..0xfffff`) | same, `0x400000 + 0x100000 * k` for k = 2, 3 |
| Shared PCI memory window | widget offset `0x4000_0000 + PCI address` (address under `0x100000`, or from `0x700000` to just under `0x3fff_0000`); with the byte-swap mode kept in the record (`+0x638`: `0x1000` byte stream, `0x2000` word values, written through `cp_control` bit 22, `0x400000`) | `0xff555600`: `lVar18 = 0x40000000 + addr` |
| Flush aliases of the four device-direct windows | `0xa00000`, `0xc00000`, `0xe00000`, `0xf00000` | `0xff555600` uses them instead of the plain windows when the bus record's `+0x108` (`bs_busnum`) is not 0; the attach sets it to 0, so they are not used here. The same offsets are `cp_devio_flush(n)` in the SN2 Linux `tiocp.h` |
| Internal translation RAM | `0x10000 + 8 * entry`, 1024 entries | `0xff5132d0` |
| Write-request RAM | `0x18000`, `0x18800`, `0x19000`, 256 entries each | attach step 5 |

The widget offset `0x4000_0000` is past the 256 MiB small window of the corelet, so a CPU reaches it through a TIO big window (an ITTE entry, [TIO page](../tio/prom-access.md#itte-established-for-the-prom-unknown-for-hardware-use)); the PROM asks the TIO provider's piotrans method (`+0x18` of the hub provider table, `0xff593d40`) for the CPU address. The three provider entries the TIO page listed as possible interrupt allocators (`0xff556670`, `0xff59fe30`, `0xff5b0290`) are the TIOCP, TIOCA and TIOCE `piotrans_addr` methods (their strings are `pcibr_piotrans_addr`, `tioca_piotrans_addr`), not interrupt code: see [the interrupt page](../tio/bridge-interrupts-prom.md).

## The bus record (established)

`SN_SAL_IOIF_GET_PCIBUS_INFO` (`0x02000056`, handler `salruntime_sn_pciio`, case at `0xff542e20`) returns a pointer to the PROM's bridge record (`pcibr_soft`); the kernel copies the first `pcibus_info` bytes. Lookup (`0xff54ea30`) walks the PROM's bus list and matches the record's segment (`+0xc`) against the first argument. The record is `0x640` bytes, zero-filled by the allocator, and `tiocp_attach` fills it. Names are the image's (`pcibr_dump_soft`, `0xff551dc0`).

| Offset | Field | Value for a TIOCP | Source |
|---|---|---|---|
| `+0x00` | `bs_asic_type` | 3 | `0xff569f40` |
| `+0x04` | `bs_xid` | the corelet's widget number (`+0x28` of the component record), 0 to 2 | |
| `+0x08` | `bs_persist_busnum` | see below | `0xff54e770` |
| `+0x0c` | `bs_persist_segment` | see below | |
| `+0x10` | `bs_legacy_io` | 0: nothing writes it in the attach; no other writer found | unknown beyond that |
| `+0x18` | `bs_legacy_mem` | 0, same | unknown beyond that |
| `+0x20` | `bs_base` | the bridge window address | |
| `+0x28` | `bs_xwidget_info` | the component record pointer | |
| `+0x30` | `pbi_moduleid` | the module id from the controller answer for the TIO's NASID (`0xff4cc3b0`, `0xff4260f0`) | |
| `+0x34` | `pbi_bridge_type` | 3 | |
| `+0x36` | `pbi_bridge_mode` | `speed * 2 | pcix` from `+0x20` bits 5:4 and `+0x8` bit 33 | |
| `+0x38` | `pbi_int_ate_resource.ate` | allocation of `pbi_int_ate_size * 8` bytes | |
| `+0x40` | `...num_ate` | `0x400`, copied from `+0x50` | `0xff56b216` |
| `+0x48` | `...lowest_free_index` | 0 | |
| `+0x50` | `pbi_int_ate_size` | **`0x400`: 1024 translation entries, 8 bytes each, 8 KiB at `+0x10000`** | `0xff56a8dc` to `0xff56a8e6` |
| `+0x58` | `pbi_dir_xbase` | the direct-map base (`0xff590380`) | |
| `+0x60` | `pbi_hub_xid` | the hub widget id (`+0xc` of the component record) | |
| `+0x68` + `8 * i` | `pbi_devreg[i]` | the value written to `cp_device[i]` by `pcibr_slot_device_init` | `0xff55c776` |
| `+0xa8` | `pbi_valid_devices` | 4-byte mask from the board type (below); the name is the image's dump order, the meaning (bit n = device n) is inferred from the values | |
| `+0xb8` | `bs_magic` | `0x3a42523a` | |
| `+0xbc` | `bs_brick_busnum` | `tiocp_widget_to_bus` (`0xff569d30`): the bus base for (board type, widget, slab) from a table (`0xff58f3e0`), plus `slab * 2` unless the board type is `0x7b`, `0x66` or `0x6c`; 0 and a message if the table has no entry | |
| `+0xc0` | `bs_rev_num` | bridge revision and part (attach step 2) | |
| `+0xc4` | `bs_tio_rev_num` | TIO revision and part (attach step 3) | |
| `+0xd0` | name string | `"%s:slot%d:slab%d:corelet%d:bus%d"` | |
| `+0xe0` | `bs_provider` | the component record's `+0x18` (the hub provider); that it is the TIO table `0xff651128` is inferred, see [the interrupt page](../tio/bridge-interrupts-prom.md) | |
| `+0xe8`, `+0xe9`, `+0xea` | `bs_first_slot`, `bs_last_slot`, `bs_last_reset` | first 0; last and reset slot from the board type (below) | |
| `+0xf0`, `+0xf1` | `bs_min_slot`, `bs_max_slot` | 0 and 3 | |
| `+0x100` | `bs_dir_xport` | the hub widget id byte (`+0x60`), copied by the direct-map set-up | `0xff590380` |
| `+0x102` | `bs_nasid` | the TIO's NASID | |
| `+0x104` | `bs_ioboard` | the slot-type word | |
| `+0x108` | `bs_busnum` | 0 | |
| `+0x110` + `0x20 * i` | `bs_devio[i]` space code, widget base, PCI base, PCI max | set per device by `pcibr_slot_device_init`; ranges as in the window table | |
| `+0x348`..`+0x3f0` | address-space bookkeeping | I/O base `0x1000`, memory ranges `0x200000..0x3fffff`, `0x400000..0x5fffff`, `0x600000..0x6fffff`, `0x700000..0x3ffeffff`, `0x10000..0x9ffff`, `0..0xfffff` | `0xff56b296` to `0xff56b3a6`; names unknown |

**Bus and segment numbers (`0xff54e770`).** The PROM keys a table of ten-byte module identifiers (`%s.%d` built from the module id and the corelet's slab, `0xff58ecc0`); each new key takes the next block of 16 bus numbers (`index * 16`; with more than 12 keys and no PCI domains the value wraps down by 200). The bus number is that plus `bs_brick_busnum`. With PCI domains **off** (the PROM's I/O global at `+0x10` is 0) `bs_persist_segment` is 0 and `bs_persist_busnum` is that number; with domains **on** the number becomes the segment and `bs_persist_busnum` is 0. Which setting a 10.54 boot takes: not read (the variable behind it is the PROM's own configuration).

### The bus base per board type and corelet (established)

`0xff58f3e0(board type, widget, slab)` searches 19 entries of 17 words at `0xff650be8` (type, then one bus base per widget
0 to 15) and `tiocp_widget_to_bus` passes `bs_ioboard`, `bs_xid` and the slab (read in the listing and the table bytes).
Type `0x6c` uses a second table at `0xff6510f4`. Bases for corelets 0, 1, 2 (a zero means none):

| Board type | 0 | 1 | 2 |
|---|---|---|---|
| `0x300`, `0x500`, `0xd00`, `0x6a`, `0x6b` | 1 | 2 | 3 |
| `0x5e`, `0x62`, `0x66`, `0x2b`, `0x700`, `0x800` | 2 | 1 | 3 |
| `0x600` | 2 | 1 | 0 (widget 3 has 3) |
| `0x7b` | 1 | 2 | 0 (widget 3 has 3) |
| `0x400` | 0 | 0 | 0 (widget 3 has 1) |

**Slots from the board type (`0xff569f40`, decompile with the compares re-read in the listing).** `bs_first_slot` is 0 throughout; the last slot (`+0xe9`), valid-devices mask (`+0xa8`) and last-reset slot (`+0xea`) are set from the slot-type word and the corelet number, "has base I/O" being `0xff556a60` (true when an entry in the node's board list has bit 4 of byte 9 set):

| Slot-type word | Corelet | Last, mask, reset |
|---|---|---|
| `0x7b`, and any word's fall-through | any other case | 1, 3, 1 |
| `0x600` | any | 0, 1, 0 |
| `0x300` | 0 | 2, 7, 2 |
| `0x500` | 0 | 0, 1, 0 |
| `0xd00` | any | 0, 1, 0 |
| `0x6a`, `0x6b` | 0 | base I/O listed: 3, `0xd`, 3; none: 0, 1, 0 |
| `0x2b`, `0x5e`, `0x66`, `0x6c`, `0x700`, `0x800` | 1 | base I/O listed: 3, `0xf`, 3; none: 1, 3, 1 |

`0x300`, `0x500` and the `0x6a`, `0x6b` rows with any other corelet, and the last row with corelet 0 or 2, give 1, 3, 1. A word not in the table, or a negative answer from the controller, prints `%s: Unknown ioboard: 0x%x` or `%s: ioboard was unknown by L1 (ret val = 0x%x)` and the attach fails. These values do not change which of devices 0 to 3 are scanned: the probe, address-space and device-register passes above run over `bs_min_slot` to `bs_max_slot` (0 to 3) before this switch. `bs_first_slot` and `bs_last_slot` are the two arguments of `pcibr_initial_rrb` (`0xff5587a0`, call at `0xff56b89c`); what reads the valid-devices mask (`+0xa8`, a field of the same name and offset in the SN2 Linux `struct pcibus_info`, which the kernel declares and no code reads) and the last-reset slot (`+0xea`) was not read.

## The error path in 10.54 (established)

- **Error interrupt set-up, `pcibr_error_intr_init` (`0xff5919a0`, descriptor `0xff66fd90`):** asks the hub provider's allocator (`+0x28`, `tio_intr_alloc`) for vector `0x33` with the target NASID and slice that `0xff5b1fd0` leaves (a scan of the processor table that stores a NASID and slice and leaves -1 and -1, meaning any, when it finds none; what it picks: not read); then W `cp_intr_lower` (`+0x38`) := the 54-bit address (`pcireg_intr_dst_addr_set`, mask `0x3f_ffff_ffff_ffff`); W `+0x128` := `0x33`; and for a TIOCP only, for n = 0 to 7: `cp_int_addr[n]` (`+0x130 + 8 n`) vector field (bits 63:56) := `0x33` and address field (bits 53:0) := the same address. Then R `+0x108`, W it OR `0x7eff_7ffe_fe00`, R `+0x50`. (For a PIC of revision 1 only, `+0x28` := `0x750` and two enable bits are cleared.)
- **Error handler, `tiocp_error_intr_handler` (`0xff56c700`, descriptor `0xff6719f0`):** R `+0x100` (`cp_int_status`), print it, and for each set bit 8 to 63 count it and, if the rate is above 100 per millisecond, print `%s: %s, Error rate %d/msec` with the bit's name from the table of strings at `0xff650450` (the first entries: `08: Reserved Bit 08`, `09: PCI to Crosstalk read request timeout`, `10: PCI retry operation count exhausted.`, `11: PCI bus device select timeout`, `12: PCI device reported parity error`, `13: PCI Address/Cmd parity error`). After the counting, every call with a status bit in 63:8 ORs `0x44_0000_8800` (bits 11, 15, 34 and 38) into a PROM-global mask word (other writers of that word were not looked for); a status that shares a bit with it first goes to the detailed handler `0xff5538d0` (it re-reads `+0x100`, decodes the bits and reads many error registers; not read) and then continues with the test below. A status with any of the bits in `0x6293_3fc0_6200` set (all of them are among the bits `0x7eff_7ffe_fe00` that the init enables) prints `PCI Bridge Error interrupt killed the system` and returns -1; any other status is cleared by W `+0x110` := status OR `0x40`. A status that has only bits 7:0 set returns 0 without touching the register. The names for the rest of the table are the image's own and were not copied into this page.
- **DMA flush list, `tio_dma_flush_init` (`0xff56c340`, descriptor `0xff6719a0`):** builds the per-device flush records the kernel reads through `SN_SAL_IOIF_GET_DEVICE_DMAFLUSH_LIST`; out-of-memory prints `tio_dma_flush_init: out of memory`. Register traffic not read.

## The identity word and everything else read from a TIOCP

- **Identity word.** Offset 0. Read as 4 bytes (`ld4.acq`) by every dispatch (`tio_init` at `0xff4cc146`; each `pcireg_*` helper's type test): part bits 27:12 = `0xe000` or `0xe010` and manufacturer `(word >> 1) & 0x7ff` = `0x24` (36), revision bits 31:28. Read as 8 bytes by `pcireg_id_get` (`0xff507650`, `ld8.acq`) for `bridge_discover` and the attach, and bits 31:28 and 27:12 are packed into `bs_rev_num`. The revision is compared with nothing (the TIO's revision, not the bridge's, drives the one difference found: `cp_control` bit 30 and the number of functions scanned).
- **Everything else read:** `+0x20` (speed bits 5:4, and the whole word to modify), `+0x8` bit 33 (PCI-X mode), `+0x50` (flush reads), `+0x100`, `+0x108` and `+0x290` (interrupt status and enable, read-buffer status), `+0x200 + 8 n` (device registers), config windows. The PROM also reads the **TIO's** `0x9006_0e80` for the revision. Nothing is tested against a particular reset value.

## What a model must return

| Item | Needed | Grade |
|---|---|---|
| Identity at `+0x0` | a 64-bit word with bits 27:12 = `0xe000` (or `0xe010`), bits 11:1 = `0x24`, bits 31:28 = a revision; 4-byte and 8-byte reads of offset 0 both work | established (access); established (values) |
| Plain 64-bit storage | `+0x20`, `+0x80`, `+0x108`, `+0x110`, `+0x118`, `+0x120`, `+0x128`, `+0x130` to `+0x168`, `+0x200` to `+0x218`, `+0x280`, `+0x288`, `+0x298`, `+0x38`, `+0x28`, `+0xc8` | established (access) |
| `+0x20` bits 5:4 and `+0x8` bit 33 | any value; they only select the bridge mode recorded | established |
| `+0x100` (`cp_int_status`) | reads 0 | inferred (only read in the error handler) |
| `+0x290` (`cp_resp_status`), `+0x50` | readable; any value | established (access) |
| Write-request RAM, translation RAM | 8-byte stores accepted at `0x10000..0x11ff8`, `0x18000..0x187f8`, `0x18800..0x18ff8`, `0x19000..0x197f8` | established |
| Type-0 configuration reads of devices 0 to 3 | `0xffffffff` for an empty slot (vendor `0xffff`), otherwise the device's registers; a write to `+0x110` of `0x40` after each guarded vendor probe must be accepted; the other config accesses write nothing to `+0x110` | established (access); established (empty reads) |
| Type-1 configuration | `cp_pci_cfg` stored and used by the window at `0x28000` | established |
| TIO node-number register | `0x9006_0e80`, revision in bits 31:28 (the model's choice of revision decides bit 30 of `cp_control` and the scan width) | established |
| Interrupt target | see [the interrupt page](../tio/bridge-interrupts-prom.md) | |

## Open

- **The EFI side.** Extract the EFI component from the FIT and read the root-bridge driver's own window and config accesses. Not read here.
- **`bs_legacy_io` and `bs_legacy_mem`.** Zero as built; whether a later PROM stage fills them was not found. Route: a search of stores to record `+0x10` and `+0x18` in the later I/O set-up, or the kernel's use (the kernel takes them from this record).
- **Meaning of `cp_control` bit 30** and of the 256-entry write-request RAM contents the PROM zeroes (the kernel header calls them write-request RAM).
- **Whether the PROM runs with PCI domains**, which decides the segment and bus numbers.
- **The system-controller answers** behind the slot-type word (the base I/O blade's controller identity).
