# TIOCA GART and aperture: what Linux programs, in order, and what `agpmode=8` needs from the bridge

Which TIOCA registers Linux's TIOCA provider and the `sgi-agp` AGP backend write on the way to a working AGP aperture, with the values, and what `radeon` with `agpmode=8` asks of that bridge. The register names and offsets are on [the TIOCA register page](registers.md); the PROM's own accesses are on [the TIO PROM access page](../tio/prom-access-shub1.md#4-tioca-set-up-by-the-prom-register-by-register-software-expectation-roles-from-the-kernel-header); the pipe's enumeration is on [the pipe page](../../platforms/sn2/prism-pipe-enumeration.md).

**Grades.** *established*: read in a public source file (the TIOCA is documented nowhere else, so these are software definitions, never silicon measurements) or in the shipped PROM image. *software expectation*: what Linux needs. *inferred*: reasoned, reason given. *unknown*: not settled, with the route. *observed* is not used: no real-hardware capture is held. Sources: Linux `linux-sn2` at `master-epic-sn2` `641358e48ce9` (`arch/ia64/sn/pci/tioca_provider.c`, `arch/ia64/include/asm/sn/tioca.h`, `tioca_provider.h`, `addrs.h`, `drivers/char/agp/sgi-agp.c`, `agp.h`); its `master-epic-sn2-gpu` branch tip `eb5ca12536d3`, the kernel on the T2 Prism ISO (`t2-sn2-prism-oct26.iso`, sha256 `4fde2ed38816307ff1b33fbcb2a0cb4a97f80de13edfab0aabfa9f107d98d898`), has identical copies of `sgi-agp.c`, `tioca_provider.c` and `pci.c` (diff empty); Linux `db2ddb871435` (`radeon_agp.c`, `radeon_device.c`, `radeon_drv.c`, `radeon_kms.c`). Linux `eb5ca12536d3` itself was re-read for sections 2b and 4 (the line numbers there are from it; the files this page cites are unchanged from `641358e48ce9`), together with the ISO's module tree and symbol table. Nothing was run.

## 1. Constants

| Name | Value | Source |
|---|---|---|
| `CA_APERATURE_BASE` | `0x80000000` | `tioca.h:593` |
| `CA_AGP_MAPPED_BASE`, `_SIZE` | `0x80000000`, `0x40000000` (1 GiB; the header's comment says 2 GB) | `tioca.h:587-588` |
| `CA_PCI32_MAPPED_BASE`, `_SIZE` | `0xc0000000`, `0x40000000` (1 GiB) | `tioca.h:584-585` |
| `CA_APERATURE_SIZE` | the two sizes added: `0x80000000` (2 GiB) | `tioca.h:594` |
| GART entry | `(PHYS_TO_TIODMA(addr) >> 12) \| (1 << 63)`; SHub 1: `PHYS_TO_TIODMA(x) = NASID << 40 \| node offset` | `tioca_provider.h:122-152`, `addrs.h:155` |
| GART size | `2 GiB / page size` entries of 8 bytes: 131,072 entries (1 MiB) with 16 KiB pages, 524,288 (4 MiB) with 4 KiB | `tioca_provider.c` `tioca_gart_init` |
| Kernel page size | 16 KiB (`0x4000`): `empty_zero_page` has ELF symbol size 16384 in the ISO's `vmlinux` (sha256 `2ffaeef5697badfcbc7d79af4cac2593f7024d6bd6afa14dddf403d4aeb6c021`, from the ISO with sha256 `4fde2ed38816307ff1b33fbcb2a0cb4a97f80de13edfab0aabfa9f107d98d898`); the source declares it `empty_zero_page[PAGE_SIZE]` (`include/linux/pgtable.h:2056`, `mm/mm_init.c:64` at `eb5ca12536d3`; ia64 does not define `__HAVE_COLOR_ZERO_PAGE`) | symbol table of `vmlinux`; extract `empty_zero_page-readelf.txt` (sha256 `06628e14ea6f2dd35adb51230e0c3ef49f1684a7af0331f96b8ea1ae985ed8c3`, `readelf -Ws`) |
| AGP window in the table | entries `0` to `1 GiB / page size - 1`; the PCI window starts at entry `0x40000000 / page size` (65,536 with 16 KiB pages) | same |

All established as source. The Prism kernel's page size is 16 KiB, *established* as software from the ELF symbol size of `empty_zero_page` in the ISO's `vmlinux` (row above), which also agrees with the PROM-side value `0x80200007` in [the TIOCA page review](README.md#review). The ISO ships no kernel configuration (no `IKCFG_ST`, `config.gz` or `kernel_config_data` string in `vmlinux`; extract `vmlinux-facts.txt`, sha256 `260d140bca5a51fd6e549b9c5fdf9170d7f4e3d0192084093cbf0b7e88510b6b`).

## 2. Register sequence, in order

**Before Linux (the PROM).** `tioca_attach`, `tioca_error_intr_init`, `tioca_pci_init` and, when the card passes the AGP gate, `tioca_agp_func_init` leave: `int_status`/error words cleared, `control1` bits 6:0 clear then, for the AGP card, `control1` bits 9:7 := the card's calibration-cycle field, `control2` `pci_max_retry` clear and `crm_tnumto_period` `0x1ff`, `int_mask` `0xffffffffffdfc01e`, and the card's AGP command `0x7d006322` ([pipe page](../../platforms/sn2/prism-pipe-enumeration.md#4-the-agp-capability-the-prom-checks)). It never writes `0x28`, `0x200`, `0xe8` or the fast-write bit. Software expectation, from the PROM page.

**Linux, `tioca_bus_fixup` then `tioca_gart_init` (`tioca_provider.c`), per TIOCA with at least one device on its bus.** The kernel first refuses an SHub 1 PROM older than SAL 4.06, asks SAL `0x02000056` (segment, bus) for the PROM's bus record, maps the register block, finds the bus, then:

| # | Access | Value | Register |
|---|---|---|---|
| 1 | validate `CA_APERATURE_SIZE`; compute `ap_reg` | see below | |
| 2 | allocate the GART (zeroed pages on the closest node) | `1 MiB` or `4 MiB` | memory |
| 3 | `control1` set bit 42 | `CA_AGPDMA_OP_ENB_COMBDELAY` | `0x08` |
| 4 | `control2` clear bits 33:32, then set `2 << 32` | `CA_GART_MEM_PARAM` = 2 (coherent GET fetches) | `0x10` |
| 5 | `control2` clear bits 35:34 | GART read and write prefetch off (hardware bug PV930029) | `0x10` |
| 6 | write `0x10` | `CA_GART_FETCH_ERR`, to `int_status_alias` then `mult_error_alias` | `0x58`, `0x68` |
| 7 | `int_mask` clear bit 4 | unmask GART fetch errors | `0x78` |
| 8 | write `ap_reg` | `0x80200007` (16 KiB pages) or `0x80200005` (4 KiB) | `0x28` `gart_aperature` |
| 9 | write `gart_coretalk_addr \| 1` | table address in coretalk form, bit 0 set | `0x200` `gart_ptr_table` |
| 10 | `request_irq(0x35)` and affinity | error interrupt | |

`ap_reg` = size field `0x200 << 12` (2 GiB; `0x3ff` is 4 MiB, one fewer low bit per doubling, 0 is 4 GiB) `| 2` if pages are 16 KiB `| 1` (AGP enable) `| 4` (PCI enable) `| 0x80000000` (base). Each `control` write is a read-modify-write of the whole register. Software expectation as source; the PROM-image cross-check of the stores is in [the TIOCA page](README.md#review) (read at `tioca_bus_fixup`, `tioca_fastwrite_enable`, `tioca_dma_map`).

**After that, per mapping.** Writing a GART entry then `tioca_tlbflush`: with the table coherent (`ca_gart_iscoherent`, set here) nothing is needed except on a revision A part, where the PV910244 sequence is: clear `control2` bits 33:32, set bit 36 (`CA_GART_FLUSH_TLB`), set bits 33:32 back to 2, read `control2` back. An uncoherent table would set bit 36 and read back. Software expectation as source.

## 2b. What Linux reads from the TIOCA, and what value it needs back

Everything here is a *software expectation*: what the kernel and the `sgi-agp` backend do, never what the silicon does. All accesses are 64-bit loads and stores to the register block the PROM mapped. The `set` and `clear` helpers in `io.h` are a load, the change and a store, so every "RMW" row below is a read as well as a write.

| Register | Offset | Read by Linux | When | Value needed |
|---|---|---|---|---|
| `control1` | `0x08` | RMW, set bit 42 (`tioca_provider.c:181`) | once, at bus fixup | readable; every other bit written back unchanged (the PROM's calibration field in 9:7 survives) |
| `control2` | `0x10` | three RMWs (`:183-188`): clear 33:32, set `2<<32`, clear 35:34 | once, at bus fixup | readable and writable; the field holds what was written |
| `int_mask` | `0x78` | RMW, clear bit 4 (`:196`) | once, at bus fixup | readable and writable; the PROM's `0xffffffffffdfc01e` becomes `0xffffffffffdfc00e` |
| `control2` | `0x10` | one read-back after the flush sequence (`tioca_provider.h:185-189`) | per GART update, **only when** the part revision the PROM reports is A (`ca_rev` 1, mask `PV910244`) | any value; the result is discarded and nothing is polled. The sequence clears 33:32, sets bit 36, sets `2<<32` again |
| `agp_dma_addr_extn` | `0xe8` | read (`tioca_provider.c:351`) | only for a device whose DMA mask is exactly 48 bits (`:531`) | not reached on the radeon path: radeon sets a 32-bit mask on AGP (`radeon_device.c:1362-1364`) |

No other TIOCA register is read by the kernel or the backend: not `id` (the revision comes from the PROM's bus record, `tioca_common.ca_rev`, `tioca_provider.h:96`), not `status1`, `status2`, `int_status`, `mult_error`, `first_error`, `gart_err`, `pcierr_*`, the interrupt destination registers, `gart_tlb_addr` or the debug registers. The write-only accesses are in section 2: `int_status_alias` and `mult_error_alias` get `0x10`, `gart_aperature` (`0x28`) and `gart_ptr_table` (`0x200`) are stored once. Linux never reads `0x28` or `0x200` back.

**Flush and polls.** `tioca_tlbflush` (`tioca_provider.h:162-201`) does nothing on a part that is not revision A, because `ca_gart_iscoherent` is set at `tioca_provider.c:186`. The uncoherent path (set `control2` bit 36, read `control2`, `:199-200`) is not taken. Neither path polls: nothing in the TIOCA provider or in `sgi-agp.c` loops on a status bit. `sgi_tioca_cache_flush` is empty (`sgi-agp.c:259-261`), so the kernel relies on the GART table being read coherently from host memory. A page insert refuses a range that overlaps a non-zero table entry (`-EBUSY`, `sgi-agp.c:212-216`).

**Error and interrupt registers, and the handler on `0x35`.** The only accesses Linux makes are the one-time write of `0x10` to `int_status_alias` and `mult_error_alias` and clearing mask bit 4 (`tioca_provider.c:194-196`). It requests IRQ `SGI_TIOCA_ERROR` (`0x35`, `intr.h:23`), shared, sets the level handler (`:643-653`), and the handler `tioca_error_intr_handler` (`:552-570`) makes one SAL call, `SN_SAL_IOIF_ERROR_INTERRUPT` (`0x02000051`, `sn_sal.h:71`), with the bus's segment and bus number, and returns "handled" whatever the call returns. It reads and clears nothing in the TIOCA itself: all status reading and clearing is the PROM's SAL handler. Inferred consequence: the line is level-triggered, so it must drop once the PROM's handler has cleared the error state, or the kernel re-enters the handler without end. What the PROM handler reads is not settled here (see the PROM access page).

**Card-side config reads that `sgi-agp` makes (through the PROM's config cycles).** `sgi_tioca_agp_enable` (`sgi-agp.c:84-112`) reads the card's AGP STATUS (capability offset 4) and COMMAND (offset 8) and logs them. If COMMAND has `AGP_ENABLE` (bit 8) it writes nothing, which is the case after the PROM's `0x7d006322`. If not, it writes `min(card depth, 0x7d) | 3<<13 | SBA | 8x`, then the same value with bit 8, then reads COMMAND back; the card's COMMAND must hold bits 31:24, 15:13, 9:8 and 1. Fast write (`tioca_fastwrite_enable`, `tioca_provider.c:217-265`) is not reached: radeon clears the FW bit before it calls `agp_enable`, so the backend sees mode `0x7d00022a`. `agp_sgi_init` also needs the card's class code to be `0x030000` (`sgi-agp.c:332`) and an AGP capability to be found from the capability list (`:334`).

## 3. `sgi-agp` and the bridge mode

`agp_sgi_init` (`sgi-agp.c`) runs when the module loads and `tioca_gart_found` is nonzero. For each TIOCA in `tioca_list` it walks that bus's devices for one with class `PCI_CLASS_DISPLAY_VGA << 8` (`0x030000`) and an AGP capability; a TIOCA with none gets no bridge. For that device it registers one AGP bridge with:

| Field | Value |
|---|---|
| `dev` | the VGA function (primary function only) |
| `gart_bus_addr` | `info->ca_gfxap_base` = `0x80000000` |
| `mode` | `0x7d00023a` = request depth `0x7d` (125) `\| SBA (0x200) \| 64-bit (0x20) \| FW (0x10) \| AGP 3.0 (0x8) \| 8x only (0x2)` |
| aperture | one fixed size: `ca_gfxap_size / 1 MiB` = 1024 MiB, `ca_gfxgart_entries` entries |
| GATT | `gatt_table` is the AGP window's part of the kernel GART (`ca_gfxgart`); `gatt_bus_addr` = `ca_gfxgart_base`; nothing is allocated or freed |
| `cant_use_aperture` | true (the CPU does not reach memory through the aperture) |
| flags | `size_type` `U16_APER_SIZE`, `needs_scratch_page` false, memory types: all of the generic types map to one entry format (`agp_type_to_mask_type` must return 0) |

Page insert writes `tioca_physpage_to_gart(page_phys)` for each page and flushes with `tioca_tlbflush`; remove writes 0. The CA has no AGP capability of its own, so `agp_enable` only talks to the card (`sgi_tioca_agp_enable`):

1. read the card's AGP STATUS and COMMAND and log them ("TIOCA AGP: status ... command ... requested ...");
2. if `AGP_ENABLE` (bit 8) is already set in the card's command, leave it alone ("the rate must not change while AGP_ENABLE is set");
3. otherwise write `min(card RQ depth, bridge RQ depth) | (3 << 13) | SBA | rate` (4x if the request has `AGPSTAT3_4X`, else 8x), then the same value with `AGP_ENABLE`;
4. if the request has FW (bit 4), call `tioca_fastwrite_enable`: every class `0x030000` function on the bus must have an AGP capability with status FW; then each gets `PCI_AGP_COMMAND_FW` and the TIOCA gets `control1` bit 6.

A community commit reports that on a Prism the PROM has already enabled AGP, so only the log and the fast-write branch ran, and that "the path that programs the card has not run" (linux-sn2 `44674bf1b75a`): third-party text, inferred at best. It agrees with the PROM writing `0x7d006322` ([pipe page](../../platforms/sn2/prism-pipe-enumeration.md#4-the-agp-capability-the-prom-checks)).

## 4. What `radeon` with `agpmode=8` needs from the host bridge

`radeon` disables AGP when `agpmode` is -1 (`radeon_device.c:1341`), the default, and sets `RADEON_IS_AGP` for a function with an AGP capability (`radeon_kms.c:123`). The ISO's `radeon-prism.conf` (sha256 `cfc23de10770518521052d543de94a243fa1ca7bb20aa3523965814e1bca2cf5`, in the ISO with sha256 `4fde2ed38816307ff1b33fbcb2a0cb4a97f80de13edfab0aabfa9f107d98d898`) sets `agpmode=8` ([scoping note](../../platforms/sn2/prism-graphics.md#2-what-the-prom-efi-and-linux-touch)). With it set, `radeon_agp_init` (`radeon_agp.c`) needs, in order:

1. `agpgart` and `sgi-agp` loaded first, so `agp_find_bridge` or `agp_backend_acquire` finds a bridge for the card (`radeon_agp_head_init`); a bridge whose chipset is `NOT_SUPPORTED` makes AGP unavailable and the driver falls back to PCI mode.
2. An aperture of at least 32 MiB (`agp_info.aper_size < 32` disables AGP): 1024 MiB is provided.
3. A bridge mode word carrying AGP 3.0 and 8x. `is_v3` comes from `agp_status = (RREG32(RADEON_AGP_STATUS) | RADEON_AGPv3_MODE) & bridge_mode` for chips up to RV350 (so for the R350; `radeon_agp.c:257-261`), where `RADEON_AGP_STATUS` is the card's MMIO register `0x0f5c`; R420 and later use the bridge mode alone. The OR forces the AGP 3.0 bit, and `sgi-agp`'s `0x7d00023a` has it, so `is_v3` is true whatever the card's STATUS holds. With `agpmode=8` the requested mode 8 is legal because `is_v3`, and it overrides the default that the STATUS bits would have chosen (`:288-296`). A card that reports 8x in STATUS is therefore **not** needed for `agpmode=8`; it matters only for the default rate when `agpmode` is 0 or unset, and with the default of -1 AGP is switched off before this code runs (`radeon_device.c:1341-1343`). (An earlier version of this page said the R350 card must report 8x; that was wrong for `agpmode=8`.) The read of `0x0f5c` must not fault. Software expectation.
4. `mode.mode` is then the bridge mode with the rate bits replaced by `RADEON_AGPv3_8X_MODE` (2) and FW cleared (`&= ~RADEON_AGP_FW_MODE`); `agp_enable` is called with `0x7d00022a` (`0x7d00023a & ~0x17 | 2`, `radeon_agp.c:303-329`). On a Prism the PROM has already enabled AGP 8x, so step 2 of the enable above does nothing.
5. The GTT is then the AGP aperture: `gtt_start = agp_base = aper_base = 0x80000000`, `gtt_size` 1024 MiB (`radeon_agp.c`, after the enable). The card gets a 32-bit DMA mask when AGP (`radeon_device.c:1362`), which sends all of its DMA through the aperture and the GART. The community kernel also forces VRAM to MC address 0 so the aperture is not shadowed ([scoping note](../../platforms/sn2/prism-graphics.md#2-what-the-prom-efi-and-linux-touch)).
6. The card's own AGP, GART and memory-controller registers (`AGP_BASE`, `MC_AGP_LOCATION`, `AIC_*`) are the card side, not the bridge's: see [the R420 and R350 page](../../platforms/sn2/prism-r420-vs-r350.md).

So the bridge needs: the register accesses of section 2 (storage that holds what is written; `0x200` pointing at a table the bridge may fetch 8-byte entries from; `0x28` readable back), a GART fetch that translates an AGP-window bus address in `0x80000000..0xbfffffff` to the coretalk page in each entry, and an interrupt at vector `0x35` for fetch errors. Nothing here needs fast writes: radeon clears the FW bit it was handed.

## Still unknown, and what would settle it

| Unknown | Route |
|---|---|
| Reset values of every register above | the TIO AEGIS Programmers' Reference (not held); no PROM or kernel code states one |
| The TIOCA GART fetch behaviour: coretalk read size, error codes, and what a wrong or invalid entry (bit 63 clear) returns | the same reference; a model's tests would be the only check until then |
| Whether the card's request-queue and 64-bit bits work as the command `0x7d006322` assumes | an AGP STATUS print from the PROM console or a Prism `lspci -vv` |
| Whether `agpmode=8` works on a real R350 board | an R350 boot log; only R420-class evidence exists, as a third-party commit message (a Prism with two FireGL X3 cards under the same kernel). The card's own 8x bit is not the question: section 4 item 3 |
| Whether the PROM reports revision A (`ca_rev` 1) for the part, which decides whether Linux's flush reads `control2` back | a PROM bus-record read; none held |
| Who sets `agp_dma_addr_extn` (`0xe8`) for the 48-bit direct mode | [TIO PROM access section 7.5](../tio/prom-access-shub1.md#75-agp_dma_addr_extn-0xe8-no-writer-in-the-prom-inferred-negative-unknown-who-sets-it); with a 32-bit DMA mask the radeon path never uses it |
