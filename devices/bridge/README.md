# Bridge and XBridge

Mode: **spec-backed** (the census is compared with the address maps of the Bridge and XBridge specifications, which
[references/documents/specs.md](../../references/documents/specs.md) lists as citable; field layouts are not compared). Every fact below was first read from the IRIX
6.5.30 shipped files: the IP27 and IP30 kernels (`unix`, linked, with symbols), the IP35 driver objects `pcibr.o` and
`xbridge.o`, the IP30 CPU PROM (`IP30prom.bin`), and the IP27, IP35 and I/O-board PROMs (scanned, no access resolved,
see "What the census does not reach"). The public Linux drivers (`arch/mips/include/asm/pci/bridge.h` and
`arch/mips/pci/pci-xtalk-bridge.c` in the Linux v5.3 and v6.1 trees, whose header constants do not differ (checked by diff; only structure fields changed), and the older IP27 and IP30 trees) and the OpenBSD
`xbridgereg.h` and `xbridge.c` are compared afterwards (section "Against the public drivers") and never supply a fact. The tiocp (43), probe? (5) and pic-xbow-face (2) rows have no spec comparison: no TIOCP or PIC specification is held (specs.md lists both as not held), pic-xbow-face is the PIC's own crossbar identity, and a probe? row names no chip variant, so there is no map to compare it against.
Census: [census/](census/census.md) (`census.tsv`, `fields.tsv`, `context.tsv`, `census-sites.tsv`,
`census-windows.tsv`), config [`tools/configs/bridge.json`](../../tools/configs/bridge.json), headers
[`generated/c/bridge.h`](../../generated/c/bridge.h) and [`generated/c/xbridge.h`](../../generated/c/xbridge.h).

Bridge and XBridge are the XIO-to-PCI bridges of the Origin 2000 family and the Octane. IRIX drives them with one
driver: the accessor routines `pcireg_*` serve four chips (Bridge, XBridge, PIC, TIOCP) and choose among them at run
time. This page covers the first two. PIC has its own page ([../pic/README.md](../pic/README.md)); the same accessors
serve it, so its rows appear in the census under their own variant and are not described here.

Also known as: the Origin 200 Bridge (board IP29, platform IP27), the Octane Bridge (IP30), the BaseIO and IO6 Bridge of
the Origin 2000 and Onyx2, the GIGAchannel and XIO Bridge, part `0xc002`; XBridge is `0xd002`, PIC `0xd102`. Software
and chips named beside it include the ISP1040, IOC3, IOC4, RAD1, bcm570x (`tg`) and Xframe (`xg`) cards. Questions about
byte order, swap bits and DMA placement are answered in [byte-order.md](byte-order.md). Questions about the master
widget, DMA address forms, translation entries, interrupt pins, reset pins, the PROM's `bridge_sanity` expectations, widget
faces and the error command word are answered in [routing-and-diagnostics.md](routing-and-diagnostics.md).

## What identifies the chip, and what IRIX does with the answer

- **Record and dispatch (established).** Every `pcireg_*` routine takes either a pointer to the driver's per-chip
  record or a raw window pointer. A pointer whose bits 63, 60 and 57 are all set
  (`(ptr & 0x9200000000000000) == 0x9200000000000000`, the shape of an uncached physical window) is raw: the routine
  reads the identification word at +0x4 and chooses by part number. Any other pointer is a record: the routine reads
  the chip type from the halfword at record +114 and the window base from the doubleword at record +8. Types 0 and 1 are
  the Bridge family and select the 32-bit layout; types 2 and 3 select 64-bit accesses at the slot address itself (PIC,
  TIOCP). Read in full: `pcireg_control_get` at `0xc00000000007f060` of the IP27 `unix`.
- **Identification word (established).** The word at slot 0x0 is read at +0x4 as a 32-bit load. The routines isolate
  bits 31:28 (revision), 27:12 (part number) and 11:1 (manufacturer number). Part `0xc002` with manufacturer 54 is
  Bridge; part `0xd002` with manufacturer 36 is XBridge. The raw-pointer dispatch also accepts `0xd102` and `0xd112`
  (PIC) and `0xe000` and `0xe010` (TIOCP) with manufacturer 36. Which part is which chip is read from the dispatch
  structure and from `pic.o` setting type 2 with `0xd102` and `0xd112` (established for PIC, inferred for the rest).
  Bit 0 of the word is not used.
  The part number `0xd100` that `xbow_widget_present` tests is not one of these: the shipped Crosstalk crossbar header
  (`sys/xtalk/xbow.h` in the 6.5.30 header set) lists `0xd100` as the crossbar function of the PIC package (its comment says
  "PIC") and `0xd000` as a second crossbar part (its comment says "Xbridge"), against `0x0` for the Crossbow. So the
  `0xd100` block is the PIC's own crossbar identification, read from the block `xbow_widget_present` is given: established for the
  value and the header's naming, inferred that the code reads that block rather than a Bridge-family register file. The header names no
  `0xe000` or `0xe010` part; those two values rest on the dispatch structure alone.
- **Attach (established, `xbridge_attach` at `0xc0000000000703ac` of the IP27 `unix`, 2592 bytes, read in full).** It
  is the attach routine for both chips. It maps the window with `pcibr_bridge_ptr_get`, reads the identification word
  and, for part `0xc002` with manufacturer 54 only, reads the status register and returns -1 unless status bit 5 is
  set (PCI mode, see the status register below): a Bridge part that reports GIO mode is refused. It forms
  `revision | (part << 4)` and keeps it in record +120. It stores type 1 at record +114 when the part is `0xd002`
  with manufacturer 36, otherwise type 0, and stores the count of internal address-translation entries at record
  +112: 128 for type 0 and 1024 for type 1. The count follows the part number alone, never the revision. The held XBridge specification (rev 0.5) describes revision A with 512 entries (see [the family page](family.md#xbridge)); on a revision A part entries 512 to 1023 may not exist, though IRIX zeroes them (unknown; the Origin 300's `hinv` shows revision 2, and writing then reading back entry 512 would settle it for a given part). Later steps compare record +120 with `0xc0022`, `0xc0023` and `0xc0024`
  (Bridge revisions 2, 3 and 4 in the public naming); every XBridge compares above all three.

## Register conventions (established)

- **Slots.** The registers sit in 8-byte slots. Every Bridge-family routine reads and writes a slot as **one 32-bit
  word at slot +4** (`lw`/`sw`; the data is in the low word of the big-endian doubleword). The census records the slot
  address with `halves` 4. The only 64-bit accesses are the two translation arrays (`ld`/`sd`). PIC and TIOCP differ
  (64-bit at the slot address). A routine that takes a 64-bit value for a slot (the interrupt enable and reset setters) stores only its low word on a Bridge or XBridge: the chip-type test in `pcireg_intr_enable_set` sends types 0 and 1 to one `sw` at slot +4 (`0x10c`) and types 2 and 3 to an `sd` at the slot (established, read in full in the 6.5.30 IP27 kernel). The IP30 PROM, the only PROM with resolved accesses, uses 32-bit `lw`/`sw` at slot +4
  as well.
- **Indexed families.** The accessors bound-check their index: 8 interrupt pins, 8 devices and 8 write-buffer slots
  (a compare against 8), 2 response-buffer registers, and for the internal translation entries `index < 129` on type 0
  and `index < 1025` on type 1. The bound lets one index through past the 128 and 1024 entries the attach clears;
  whether that is slack in the check or a real extra entry is unknown.
- **Windows above the registers** (census `census-windows.tsv`, handed to the IOC3, IOC4 and PCI-configuration work):
  PCI type 0 configuration at `0x20000` to `0x27fff` for devices 0 to 7 (4 KB per device slot), type 1 configuration at `0x28000`, external translation
  RAM at `0x80000`, device windows from `0x200000` (the driver's own buckets: 2 MB at `0x200000` and `0x400000`, 1 MB at
  `0x600000` and at each 1 MB step above, devices 2 to 7 filling `0x600000` to `0xbfffff`). Nothing resolved touches `0x30000` (interrupt acknowledge) or `0xc00000`
  (external flash window).
- **Console record's configuration base.** On IP27 the console record in the configuration block stores the type 0
  configuration alias of the console IOC3's slot (`0x20000 + 0x1000 * device` in the widget window), not its device window:
  [prom-console-input.md](../../software/firmware/ip27/prom-console-input.md#the-console-record-in-the-configuration-block-uart-config-and-memory-bases).

## Register inventory

Offsets are slot addresses from the window base; the access is a 32-bit word at slot +4 unless the width column says
8. **Applies** says which of the two chips the routine reaches (B Bridge, X XBridge): read from the dispatch of the
accessor in the IP27 `unix` and, for four accessors where the chips differ, run in the unicorn harness
(`retools/tools/chips/run_routine.py`) over the IP35 copy of the accessors (a harness stop is a panic path or a stub read, not told
apart). Grade is of the role and fields: **E** established (the accessor and its callers read in full, or an arithmetic
the code performs), **I** inferred (role from an accessor name or a PROM string, no field arithmetic read), **U**
unknown. **Established** are as in [AGENTS.md](../../AGENTS.md), and so is **inferred**. Names are the public names used in `generated/c/bridge.h`, except where an IRIX accessor name is quoted.

Two views to keep apart. The widget identification word (slot `0x0`) is the 32-bit load at `+0x4`, which software that
numbers bytes of the window calls "byte 4": `pcireg_control_get` loads it with `lw` at displacement 4 of the raw window
pointer (`0xc00000000007f0cc` in the IP27 `unix`). The interrupt address register of pin n (slot `0x130` + 8n) is a
32-bit word at `0x134` + 8n on Bridge and XBridge (`lw`, `pcireg_intr_addr_get` at `0xc000000000084e94`) and a
doubleword at `0x130` + 8n on PIC and TIOCP (`ld` at `0xc000000000084f10`). Established for the instructions; which chip
each path serves is the dispatch described above. In both layouts the register is one slot.

Totals over the **41 rows** below (families count once each; a row graded for some fields and inferred for the rest counts under its first grade): **21 established, 20 inferred.** One of the established rows, test pin control (`0x70`), rests on the layout printed in the two specifications; no software uses it. [registers.toml](registers.toml) is generated from the census and its grade says only that a load or store in a shipped routine reaches that offset with that width (its own header says so); it is not a grade of the register's role, which is what the table here rates. The `0x70` row is not in registers.toml (no shipped routine touches it): it is in [registers-extra.toml](registers-extra.toml), graded established from the specification's text.

### Widget block (the registers every XIO widget carries, offsets 0x0 to 0x70)

| slot | register | access | applies | who touches it | what the code does | grade |
|---|---|---|---|---|---|---|
| `0x0` | widget identification | r | both | `xbridge_attach`, `pcibr_alloc_all_rrbs`, `pcireg_id_get` and every dispatch | 32-bit read at +4; fields 31:28, 27:12, 11:1 isolated; see above | established |
| `0x8` | widget status | r | both | `xbridge_attach` (`pcireg_stat_get`) | bit 5 tested for a Bridge part (set means PCI mode); the PROM's field table names bits 31:24 `LLP_REC_CNT`, 23:16 `LLP_TX_CNT`, 6 `FLASH_SEL`, 5 `MODE` (values `GIO` and `PCI`) and 4:0 `PENDING` | established (bit 5), inferred (rest) |
| `0x10` | widget error address, upper | r | both | `pcireg_bus_err_get`; PROM error dump | read together with the lower word and returned as one 64-bit address; the PROM prints it under "Error address" | inferred |
| `0x18` | widget error address, lower | r | both | `pcireg_bus_err_get`; PROM error dump | as above | inferred |
| `0x20` | widget control | rw | both | `xbridge_attach`, `pcibr_map`, `pcibr_unmap`, `pcibr_reset`, `pcireg_ssram_size_set`, `pcireg_speed_get` | bit 21 set at attach; bit 31 (the flash write enable) set by `pcibr_map` only around a mapping that reaches the flash window at `0xc00000` and cleared by `pcibr_unmap` ([platforms/ip30/flash.md](../../platforms/ip30/flash.md), from the IRIX 6.5.7m source); bit `24 + slot` cleared then set by `pcibr_reset`; bits 18:17 replaced by the SSRAM size code (type 0 only); bits 5:4 returned as the bus speed (type 1 only). The PROM names bits 31 `FLASH_WR_EN`, 30 `EN_CLK50`, 29 `EN_CLK40`, 28 `EN_CLK33`, 27:24 `RST_MSK`, 23 `IO_SWP`, 22 `MEM_SWP`, 21 `PAGE_SZ`, 20 `SS_PAR_BAD`, 19 `SS_PAR_EN`, 18:17 `SS_RAM`, 16 `F_BAD_PKT`, 15:12 `LLP_XBAR_CRD`, 9 `ENDIAN`, 8:4 `MAX_TRANS`, 3:0 `WID_ID` | established (bits 31, 27:24, 21, 18:17, 5:4), inferred (rest) |
| `0x28` | widget request timeout | rw | both | `pcireg_req_timeout_get`, `pcireg_req_timeout_set` | accessors only; no constant stored by the Bridge-family attach | inferred |
| `0x30` | interrupt destination, upper | rw | both | `pcibr_setwidint`, `pcireg_intr_dst_*` | bits 19:16 hold the target widget (`pcireg_intr_dst_target_id_set` clears `0xf0000` and stores `(id & 0xf) << 16`); bits 15:0 hold address bits 47:32 (`pcireg_intr_dst_addr_set` clears `0xffff` and stores `(addr >> 32) & 0xffff`) | established |
| `0x38` | interrupt destination, lower | rw | both | `pcireg_intr_dst_addr_set` | stored whole: address bits 31:0 | established |
| `0x40` | widget error command word | r | both | `pcireg_cmdword_err_get`; `pcibr_error_dump`; PROM error dump | read; the PROM's field table names bits 31:28 `DIDN`, 27:24 `SIDN`, 23:20 `PACTYPE`, 19:15 `TNUM`, 14 `COHERENT`, 13:12 `DS`, 11 `GBR`, 10 `VBPM`, 9 `ERROR`, 8 `BARRIER` | inferred |
| `0x48` | widget LLP configuration | rw | both | `pcireg_llp_cfg_get`, `pcireg_llp_cfg_set` | accessors only | inferred |
| `0x50` | widget target flush | r | both | `pcireg_tflush_get` | read and discarded after the device-register, interrupt-enable and interrupt-reset writes of `pcibr_device_flags_set`, `pcibr_priority_bits_set`, `pcibr_intr_connect`, `pcibr_intr_disconnect` and `pcibr_error_cleanup`: a flush of the posted write | established (use as a read-back), inferred (name) |
| `0x58` | auxiliary error command word | r | both | `pcireg_linkside_err_get`; PROM error dump | read; the PROM prints it under "Aux error command word" | inferred |
| `0x60` | response buffer error, upper | r | both | `pcireg_resp_err_buf_get`, `pcireg_resp_err_dev_get`, `pcireg_resp_err_get` | bits 19:16 returned as a buffer number (shift 16, mask `0xf`), bits 22:20 as a device number (shift 20, mask 7), bits 15:0 are address bits 47:32 | established |
| `0x68` | response buffer error, lower | r | both | `pcireg_resp_err_addr_get` | address bits 31:0 | established |
| `0x70` | test pin control | rw | both | none | no shipped routine touches it. The published Bridge ASIC specification (rev 4.0, 3/27/97, section 3.2.15, table 20) gives bits 11:8 as test data out and four 2-bit pin-function selects at 7:6, 5:4, 3:2 and 1:0, all printing 0 in the specification's reset-value column (Table 20, printed p. 27, read from the page image); the Xbridge ASIC specification (rev 0.5, section 6.2.15, table 51) widens it to eight selects and an 8-bit data field at 23:16. Which pins a board routes out is not stated | established (layout, from the two specifications), unknown (use: no software depends on it; settled by the census, which finds no access at 0x70 in any scanned image, and by the specifications, which describe it as a selector for test pin outputs) |

### Bridge block (offsets 0x80 to 0x298)

| slot | register | access | applies | who touches it | what the code does | grade |
|---|---|---|---|---|---|---|
| `0x80` | direct-map window | rw | both | `pcibr_directmap_init`, `pcireg_dirmap_*` | field writes: bits 23:20 widget (`dirmap_wid_set` clears `0xf00000` and stores `(w & 0xf) << 20`), bits 16:0 offset (`dirmap_diroff_set` clears `0x1ffff`; `pcibr_directmap_init` passes it the translated address shifted right 31), bit 17 add-512-MB (the Bridge applies it only when the offset field is 0, [specification](../../references/documents/specs/bridge-asic-specification-rev4.0.registers.md); the XBridge rev 0.5 Table 52, p. 142, states the same condition; `dirmap_add512_set` sets `0x20000`, `dirmap_add512_clr` clears it) | established |
| `0x90` | SSRAM parity error (Bridge) or map fault address (XBridge) | r | B (`pcireg_ssram_parity_get`), X (`pcireg_map_fault_get`, harness) | the two getters | one 32-bit read at +0x94 under either name; the two names are the two chips' | inferred |
| `0xa0` | arbitration | rw | both | `pcireg_arbitration_get`, `_set`, `_bit_set`, `_bit_clr` | accessors only on these chips (the one caller, `_bit_set` with `0xf00000` in `pcibr_error_intr_handler`, is on the PIC path) | inferred |
| `0xb0` | number-in-a-can (NIC) | rw | both | `pcireg_nic_addr` | returns a pointer to window +0xb4 instead of accessing it (census kind `a`); the PROM carries a "Number-In-a-Can (NIC)" string. In XBridge mode the revision A specification leaves this register inert and moves the pin to widget 0 offset `0x70` ([XBridge register deltas](family.md#xbridge-register-deltas-resets-and-dma-behaviour-rev-05-revision-a)) | inferred |
| `0xc0` | PCI bus timeout | rw | both | `xbridge_attach`, `pcireg_timeout_*` | attach clears bits 9:0 (mask `0x3ff`) when `revision | part << 4` is below `0xc0024` | established (bits 9:0), inferred (rest) |
| `0xc8` | PCI configuration (type 1 counter) | rw | both | `pcireg_type1_cntr_get`, `pcireg_type1_cntr_set` | accessors only | inferred |
| `0xd0` | PCI bus error address, upper | r | both | `pcireg_pci_bus_addr_get`, `pcibr_error_extract`; PROM error dump | the two are returned as one 64-bit address, `0xd0` word shifted left 32 over the `0xd8` word, without a mask in the accessor (Bridge and XBridge read each as a 32-bit word at +4; the PIC layout reads `0xd8` as one doubleword); the width of the upper field is not shown by the accessor | inferred |
| `0xd8` | PCI bus error address, lower | r | both | as `0xd0` | as `0xd0` | inferred |
| `0x100` | interrupt status | r | both | `pcibr_error_intr_handler`, `pcibr_force_interrupt`, IP30 PROM (three routines) | read; the handler tests bits 31:8 as errors and bits 7:0 are the pin inputs; the IP30 PROM tests mask `0x40` (name `PWR_SWITCH/6` in its table) and mask `0x20` (`PASSWD/5`) | established |
| `0x108` | interrupt enable | rw | both | `xbridge_attach`, `pcibr_detach`, `pcibr_intr_connect`, `pcibr_intr_disconnect` | attach reads the register and ORs in a 64-bit literal (`0x00003eff7ffffe00`, low word bits 30:9; early revisions clear bits 28, 11 and 15 again, see "Attach order" below); on a Bridge or XBridge only the low word is stored, as one 32-bit write at `0x10c`, and bits 32 to 45 of the literal belong to the PIC path; detach writes 0; connect and disconnect set and clear a pin bit | established |
| `0x110` | interrupt reset | w | both | `xbridge_attach`, `pcibr_error_cleanup`, `pcibr_dmard_error` | attach writes `0x7f`; the cleanup passes the 64-bit constant `0x3cff00000041`, of which the 32-bit store keeps `0x41`; `pcibr_dmard_error` writes `0x10`; one more routine writes `0x40` | established |
| `0x118` | interrupt mode | rw | both | `xbridge_attach` | attach writes 0; set and clear accessors exist | inferred |
| `0x120` | interrupt device | rw | both | `xbridge_attach`, `pcibr_intr_alloc`, `pcibr_intr_free` | attach writes `0xffffffff`; `pcibr_intr_alloc` clears three bits and sets them to the device number, per pin (pin `p` at bits `3p+2:3p`, the loop in `pcibr_intr_alloc` runs pins 0 to 7); free clears with mask 7 | established for the field layout and use (`pcibr_intr_alloc` read in full), unknown for why attach writes all ones |
| `0x128` | interrupt host error field | rw | both | `pcireg_intr_host_err_get`, `pcireg_intr_host_err_set` | `pcibr_setwidint` writes the low byte of the interrupt vector here | inferred |
| `0x130` + 8n | interrupt address (n = 0 to 7) | rw | both | `pcibr_intr_connect`, `pcibr_setpciint`, `pcireg_intr_addr_*` | bits 7:0 are the vector (`intr_addr_vect_set` clears `0xff` and stores `v & 0xff`); bits 17:8 (mask `0x3ff00`) are address bits that `intr_addr_addr_get` shifts right 2 and merges with the destination register's address | established (vector, mask), inferred (rest) |
| `0x170` | interrupt view | r | X | `pcireg_intr_view_get` | read on type 1; none on type 0 (harness) | inferred |
| `0x178` | interrupt multiple | r | X | `pcireg_intr_multiple_get` | as `0x170` | inferred |
| `0x180` + 8n | force interrupt always (n = 0 to 7) | w | X | `pcireg_force_always_set` | write on type 1; type 0 reaches `panic` (read in full) | established (chip, bound), inferred (role) |
| `0x1c0` + 8n | force interrupt with pin (n = 0 to 7) | w | X | `pcibr_force_interrupt` (`pcireg_force_intr_set`) | write per pin on type 1 | inferred |
| `0x200` + 8n | device (n = 0 to 7) | rw | both | `pcibr_device_flags_set`, `pcibr_priority_bits_set`, `pcibr_endian_set`, `pcireg_device_*`; IP30 PROM (one write) | `pcibr_endian_set` sets or clears the two bits `0x180000`; the flags and priority routines rewrite the register and read the flush register (bit translation under "Device register bits written by the flag routines"); the IP30 PROM writes device 2 with `0x1004` | established (flag routines), inferred (rest) |
| `0x240` + 8n | write-buffer flush (n = 0 to 7) | r | both | `pcibr_wrb_flush` (`pcireg_wrb_flush_get`) | read of the device's slot; the value is returned | inferred |
| `0x280`, `0x288` | even and odd response buffers | rw | both | `pcibr_alloc_all_rrbs`, `pcibr_rrb_flush`, `pcireg_rrb_*` | index 0 touches `0x280`, index 1 `0x288`; each register is eight 4-bit buffer fields, field `i` at bits `4i+3:4i` (see "Response buffer fields" below); the attach path passes `0x8` | established (the allocator `do_pcibr_rrb_alloc` read in full) |
| `0x290` | response status | r | both | `pcireg_rrb_status_get` | read | inferred |
| `0x298` | response clear | w | both | `pcireg_rrb_clear_set` | write | inferred |

### Arrays

| slot | register | width | access | applies | who touches it | what the code does | grade |
|---|---|---:|---|---|---|---|---|
| `0x10000` + 8n | internal address-translation entries | 8 | rw | both | `xbridge_attach`, `pcireg_int_ate_get`, `pcireg_int_ate_set` | 128 entries on type 0 and 1024 on type 1 (record +112); attach zeroes all of them, one 64-bit store each; accepted index bound `< 129` and `< 1025`. `pcireg_int_ate_get` reads an entry with a 64-bit `ld` (`0xc000000000088f94`), although the IRIX header calls the 64-bit entry write-only ([translation entries](routing-and-diagnostics.md#translation-entries)); the IP27 `unix` has no direct `jal` to it. Unknown: what that load returns on the chip; a 64-bit read of a written entry on a real Bridge would settle it | established |
| `0x80000` + 8n | external translation RAM | 8 | rw | B | `pcibr_init_ext_ate_ram`, `pcireg_ext_ate_get`, `pcireg_ext_ate_set` | sized by a probe, see below; `pcireg_ext_ate_get` calls `panic` for types 1 to 3 ([registers.xbridge.md](registers.xbridge.md#registers) lists the offset only because the shared accessor carries it) | established |

### Not reached by any shipped routine or public driver (unknown)

- XBridge registers between `0x2a0` and `0x10000`: no routine in the two kernels, the IP35 objects or the PROMs reaches them, and
  the public OpenBSD and Linux headers name nothing there. The held XBridge rev 0.5 specification (address map, PDF pages 124 to 131,
  and the PCI Bridge subsection of its transcription) does define two groups. Offsets `0x2a0` to `0x2f8` are undefined. Established
  as what the specification prints; its marks are UNVERIFIED, since no public header names them:
  - Buffer address match, `0x300` to `0x3f8`: sixteen buffers, buffer n's upper-address match register at `0x300 + 0x10n` and
    its lower-address match at `0x308 + 0x10n`, both read only.
  - Buffer performance, `0x400` to `0x5f8`: for each even-numbered buffer 2n a group of eight read/write registers at
    `0x400 + 0x40n`: flush count with data touch (+0x00), flush count without data touch (+0x08), request-in-flight count
    (+0x10), prefetch request count (+0x18), total PCI retry count (+0x20), maximum PCI retry count (+0x28), maximum latency
    count (+0x30) and clear all (+0x38). The map ends at `0x5f8`, the clear-all register of buffer 14.

  `0x600` to `0xffff` is not in the map (inferred undefined). The counters' units and what clear-all does are not stated beyond the
  names: unknown, and no shipped software reads them.
- The interrupt-acknowledge window at `0x30000` and the flash window at `0xc00000`: no resolved access.

## Software expectation sequences

- **Attach order (established, `xbridge_attach`, read in full).** In order, with the chip-type branches: status test
  (Bridge part only); identification; the mode and speed accessors, whose result goes to record +116; for
  `revision | part << 4` below `0xc0024`, `pcireg_timeout_bit_clr(0x3ff)`; interrupt reset `0x7f`; interrupt device
  `0xffffffff`; `pcibr_directmap_init`; `xbridge_attach` sets control bit `0x200000` through `pcireg_control_bit_set`; every internal translation entry zeroed; on type 0
  `pcibr_init_ext_ate_ram`; interrupt enable read, ORed with the literal; then two revision tests change the mask before the write (below); interrupt mode 0; target flush read.
  **Enable mask by revision (established, `0xc000000000070918` to `0xc000000000070950` and `0xc000000000070d98` to `0xc000000000070db4`, read in full).** With `v` = the
  `revision | part << 4` word at record +120: the routine reads the enable register (`pcireg_intr_enable_get`) and ORs the literal `0x00003eff7ffffe00` (bits 9 to 30, 32 to 39 and 41 to 45). If `v` is below
  `0xc0023` (signed compare; Bridge revisions 1 and 2) it then clears bit 28 (`0x10000000`). If `v` equals `0xc0022` exactly (Bridge revision 2) it also prints a debug message
  ("Turning on LLP_REC_CBERR for Rev B Bridge", at level 4), ORs in bit 20 (`0x100000`) and ANDs with `0xffffffbbffff77ff`, which clears bits 11, 15, 34 and 38; the message and the AND are in
  that order (the AND sits in the call's delay slot). Every other `v` goes straight to the write with the literal's bits and, below `0xc0023`, bit 28 clear. The write is `pcireg_intr_enable_set`.
  The shipped text table that the IP35 `pcibr_error_dump` uses (IP27 `pcibr.o` carries the same first string, "08: GIO non-contiguous byte enable in crosstalk packet"; the rest of its table was not compared) names bit 20 "LLP Receiver check bit error", bit 28 "Framing error, response cmd data size does not match actual",
  bit 11 "PCI bus device select timeout" and bit 15 "PCI abort condition"; bits 34 and 38 are PCI-X names that no Bridge raises, so their clear is moot there (inferred; the revision-2 path
  is the only place that names them). So on a revision 2 Bridge the receiver check-bit error is armed (the message says so), and the PCI master time-out bit, the PCI abort bit and bit 28 are left disabled, as on revision 1 for bit 28.
  **Why (public IRIX source for the same driver, own words; established):** bit 28 is the bad-response-packet error. The driver clears it for every revision below C inside a compile-time workaround switch for Bridge error interrupts, and the source gives no hardware reason beyond the revision gate, so "an erratum of revisions A and B" is inferred, not stated. On a revision B (2) part it also enables the receiver check-bit error and disables the PCI PIO error pair (the PCI master time-out, bit 11, and the PCI abort, bit 15; bits 34 and 38 in the same AND are the upper-word counterparts that no Bridge raises), with a comment that the PIO error is not re-armed by the error handler and that the change guards against silent data corruption on revision B. Published inventories list Bridge revisions 2 to 4 on Origin 200 and 2000 boards ([family.md](family.md#bridge)). Shipped software needs revision 4 or later on an Octane PCI cage, whose actual revision word is unknown ([questions](../../questions/README.md)).
  The same four bits (11, 15, 34, 38) are the programmed-I/O error bits that the PIC error handler adds to or drops from its dump mask (devices/pic/README.md, "Error interrupt service"). Why bit 28 is left off
  below revision 3 is not stated anywhere in the object: unknown (inferred only: an erratum workaround, from the revision gate). `xbridge_attach` returns -1 on two exit paths and 0 on the third. The returning instructions in each build's `xbridge.o` are: IP27 `0x15c` and `0x918` (-1), `0x85c` (0); IP30 `0x150` and `0x8d8` (-1), `0x820` (0); IP35 `0x19c` and `0xb14` (-1), `0xa3c` (0).
- **External translation RAM probe (established, `pcibr_init_ext_ate_ram` at `0xc00000000007566c`, read in full).** For
  sizes 1, 2 and 3 it writes `0x0123456789abcdef` to the last entry of the candidate size from a table of 8192, 16384
  and 65536 entries (the table is in the `unix` data section), writes zero to the last entries of the smaller
  candidates, reads the last entry back and records the largest size that returned the pattern. It then calls
  `pcireg_ssram_size_set` with that size (a code 1 to 3, shifted to bits 18:17 of control) and zeroes every entry.
  Reached on type 0 only.
- **Interrupt destination and vector (established, `pcibr_setwidint` at `0xc00000000007916c`).** It reads the target,
  address and vector from the interrupt object (`xtalk_intr_target_get`, `xtalk_intr_addr_get`,
  `xtalk_intr_vector_get`), writes the target id with `pcireg_intr_dst_target_id_set` and the address with
  `pcireg_intr_dst_addr_set`, then writes the vector's low byte to the host error field with `pcireg_intr_host_err_set`.
  `pcibr_setpciint` writes the vector and address bits of a pin with `pcireg_intr_addr_vect_set` and
  `pcireg_intr_addr_addr_set`.
- **Interrupt enable and disable (established, `pcibr_intr_connect`, `pcibr_intr_disconnect`).** Connect sets the pin's
  bit in interrupt enable, then reads the target flush register; disconnect clears the bit, then reads the flush
  register. What the chip does when the enabled pin is already asserted is not stated: the specification describes a packet when a pin
  goes active and, with `INT_MODE`, a clear packet when it deasserts, and says the status bit shows the pin whether or not it is
  enabled (unknown). Enabling a pin that a device is holding, and watching the Hub's pending bit, would settle it on a real
  Bridge. OpenBSD re-raises when the status bit is still set after its handler, so it does not depend on the answer.
- **Slot reset (established, `pcibr_reset` at `0xc000000000074688`).** It saves the slot's PCI configuration, clears
  the control bit `1 << (24 + slot)`, delays through `nano_delay` with a 1,000,000 ns interval, sets the bit, delays
  again, then writes the configuration back. A set bit drives the pin high (released), established: Bridge specification rev 4.0, Control table
  ([transcription](../../references/documents/specs/bridge-asic-specification-rev4.0.registers.md#bridge-control-register-table-11-pdf-pages-3537-printed-2123), printed pp. 21-23).
- **Error clean-up (established, `pcibr_error_cleanup`).** Writes `0x41` to the interrupt reset register (the low
  word of `0x3cff00000041`), then reads the flush register. `pcibr_dmard_error` writes `0x10`.

## Device register bits written by the flag routines (established)

Read in full in both kernels: `pcibr_device_flags_set` (`IP27boot/pcibr.o` at 0x3d90 and `IP35boot/pcibr.o` at
0x3ffc, 512 bytes each, the same logic), `pcibr_priority_bits_set` (344 bytes) and `pcibr_endian_set` (232 bytes).
Each keeps a shadow of the slot's device register in the per-slot part of the bridge record (slot index shifted
left 7; the shadow word is at +0x138 in the IP27 build and +0x140 in the IP35 build, and the lock is at +0x80 and
+0x8c). A routine builds a set mask and a clear mask, computes `(shadow & ~clear) | set` (set wins when both name
a bit) and, only when the result differs, writes it with `pcireg_device_set`, stores it to the shadow and reads the
target flush register.

`pcibr_device_flags_set` takes a flag word. Each pair of flag bits is a "set" bit and a "clear" bit for one
device-register bit or pair of bits:

**Grade of the table.** Established: the mapping from flag bits to device-register bits (the kernel routine read in full, and the same bit positions in the public Linux driver's device-register constants). The hardware meaning of each device-register bit is stated by the Bridge specification rev 4.0 (Device register table, Table 36, printed pp. 41 to 43; see the Device register notes in [family.md](family.md) and [byte-order.md](byte-order.md)), so it is established as what the specification states for the Bridge; the public names in the third column agree with it, with one difference: the header calls bit 17 a precise exception and the specification describes a precise transaction (a clear bit fetches a whole cache line on every read). The specification's own Device-register reset values are marked unverified in the held transcription.

| flag bits (set, clear) | device register bits | public name of those bits |
|---|---|---|
| 16, 17 | 24 and 23 together | PMU and direct write-gather enables (`BRIDGE_DEV_PMU_WRGA_EN`, `BRIDGE_DEV_DIR_WRGA_EN`) |
| 18, 19 | 18 | prefetch (`BRIDGE_DEV_PREF`) |
| 20, 21 | 17 | precise exception (`BRIDGE_DEV_PRECISE`) |
| 22, 23 | 15 | barrier (`BRIDGE_DEV_BARRIER`) |
| 26, 27 | 22 | 64-bit device size (`BRIDGE_DEV_DEV_SIZE`) |

The bit positions agree with the device-register constants in Linux 6.1 `arch/mips/include/asm/pci/bridge.h`. Per-row grade: every row is
established for the flag-bit-to-register-bit mapping (the mask the routine builds) and for the Bridge's meaning of the bit (specification text, above); the XBridge and PIC are inferred to keep the meanings except where family.md notes a move (page-mapped swap); the bit numbers are in `generated/c/bridge_extra.h`. Two
conditions apply. The 64-bit request (flag bit 26) is dropped from the set mask when the record's chip type
(halfword at +114) is 2, which is the PIC. No other flag bit is tested (bits 0 to 15, 24, 25 and 28 up are
ignored). The routine returns 1 on every path. The only direct caller in the 6.5.30 IP27 and IP35 kernel sets is
the Fibre Channel adapter attach (`fcadpattach` in `fcadp.o`, call at 0x6ef4), which passes flag bit 17 alone
(write-gather off). No other object or archive member in either set references the routine, by relocation or in a
data table, so any other flag combination can come only from a driver outside the boot sets.

`pcibr_priority_bits_set(record, slot, mode)` touches one bit, `0x200000` (bit 21, the real-time bit in the public
header), and only when the word at record +120 (`revision | part << 4`) equals `0xc0022`, a revision 2 Bridge.
Modes 1 and 2 increment a per-slot counter (+0x140 in the IP27 build, +0x148 in the IP35 build) and set the bit
when the counter becomes 1; on any other chip they still increment the counter and return -1. Mode 0 decrements the
counter, returning -1 if it was already 0 or below, and clears the bit when the counter reaches 0 (on a chip that is
not a revision 2 Bridge the clear is skipped).

`pcibr_endian_set(old, new)` clears the pair `0x180000` (bits 20:19, the PMU and direct byte-swap bits in the
public header) when its two arguments are equal and sets it otherwise.

Bit 13 (the per-device swap bit in the public header) is written by none of these three routines. The kernel sets or clears it when it maps a device window
([programmed-I/O placement](byte-order.md#programmed-io-placement-byte-order-and-the-driver-guide)).

## IP30 PROM (established for the accesses, role inferred)

The IP30 PROM reaches one Bridge-family chip at `0xbf000000` (the uncached window of physical `0x1f000000`) and uses
32-bit accesses at slot +4. The census tags its rows `bridge` from the config's variant hint for that window, so they
are not evidence for Bridge against XBridge. Three routines matter:

- The routine at `0xbfc16300` sets up the chip behind the bridge for the console: it writes device 2 with `0x1004`,
  sets bit 1 of the PCI command register in configuration space (`0x22004`), writes `0x400000` to the first address
  register (`0x22010`), then writes that chip's own registers through device window 2 (`0x600000`). The offset field of
  the device register (bits 11:0) is in megabytes: 4 gives the `0x400000` the PCI address register receives.
- The routine at `0xbfc16680` is the error dump. It reads, in order, interrupt status (`0x104`), error command word
  (`0x44`), error address (`0x14`, `0x1c`), auxiliary error command word (`0x5c`), response buffer error (`0x64`,
  `0x6c`) and PCI bus error address (`0xd4`, `0xdc`), then the configuration registers at `0x22004`, `0x22044` and
  `0x22040`.
- The routines at `0xbfc00c10` and `0xbfc00dc0` read interrupt status and test mask `0x40` and mask `0x20`.

The PROM also carries the field-name tables quoted above (a block from `0xbfcc1fc0` to about `0xbfcc3040`); each
entry is a mask, a shift and a name. Which register each table decodes is inferred from the order of the dump
routine's strings and, for the response buffer error table, from the fields the kernel accessors use (device number
bits 22:20 and buffer number bits 19:16, which agree).

## What the census does not reach

- The IP27 PROM and the I/O-board PROM (`io6prom.img`): scanned with no resolved access; the window base is built at
  run time and neither has symbols. Open.
- Registers reached through an index the scan does not follow (device, interrupt pin, buffer and translation indexes):
  recorded at the family base.
- The decision trees of `pcibr_pioerror` and the IP27 `pcibr_error_dump`: not read in full (the revision 2 attach path is read, see "Attach order"; the IP35 `pcibr_error_dump` is in devices/pic/README.md); the
  constants they pass are in `census/fields.tsv`.

## Reset expectations

Nothing in the shipped software reads a Bridge or XBridge reset value, so no reset value comes from software (routes
tried: both kernels, the IP35 objects, the IP30 PROM). Bridge reset values are printed in the held Bridge specification
rev 4.0, for example the control register's reset of widget ID 0xF, max outstanding transactions 0x1F, big-endian system
bit set, reset pins high (0xF), and clock enables on, and the status register's retry counters and pending count at 0
([control register](../../references/documents/specs/bridge-asic-specification-rev4.0.registers.md#bridge-control-register-table-11-pdf-pages-3537-printed-2123),
printed pp. 21-23, read by eye from the scan with no second source, so established only as what the specification
states). The XBridge revision A values, read from the rev 0.5 document (the transcription omits most of them), are on [the family page](family.md#xbridge-register-deltas-resets-and-dma-behaviour-rev-05-revision-a). What the code assumes at attach, by what it
overwrites: pending interrupts are cleared (`0x7f`), the interrupt device register is written to all ones, the interrupt
mode to 0, every internal translation entry to 0, and the PCI retry counter field is cleared for the early Bridge
revisions. Which of those are settings rather than reset values is not known.

## Against the public drivers

Compared after the reading above. **Agree** means the driver's number or name is the one the binary uses;
**disagree** is a difference in value or behaviour.

- **Agree: slot layout and widths.** The Linux `bridge_t` structure puts every register at slot +4 as a 32-bit field
  and the translation arrays as 64-bit entries; OpenBSD reads and writes the same offsets.
- **Agree: identification.** Linux defines part `0xc002` with manufacturer `0x036` and part `0xd002` with `0x024`
  (`BRIDGE_WIDGET_PART_NUM`, `XBRIDGE_WIDGET_PART_NUM`, `BRIDGE_WIDGET_MFGR_NUM`, `XBRIDGE_WIDGET_MFGR_NUM`), the
  revisions A to D as 1 to 4. The binary compares 54 and 36 and uses `0xc0022` to `0xc0024` as revision thresholds.
- **Agree: control bits.** Page size bit 21, flash write enable bit 31, SSRAM size 18:17, reset pins 27:24 and the
  speed field 5:4 (OpenBSD `BRIDGE_WIDGET_CONTROL_SPEED_MASK 0x30`, shift 4) match the constants the binary uses. The
  PROM's own field names agree with the Linux names at every position except two spellings: the PROM calls the
  link-counter overflow bits `LLP_REC_CNT_OFLOW` and `LLP_TX_CNT_OFLOW` where Linux calls them `LLP_RCTY` and
  `LLP_TCTY`.
- **Agree: interrupt addressing.** Linux and OpenBSD put the vector in bits 7:0 and the address bits at 17:8
  (`BRIDGE_INT_ADDR_FLD 0xff`, `BRIDGE_INT_ADDR_HOST 0x3ff00`); the Linux probe writes the destination upper register
  as `(addr >> 32 & 0xffff) | widget << 16`, the field layout the IRIX accessors use.
- **Agree: direct map.** Linux `BRIDGE_DIRMAP_W_ID` (shift 20), `BRIDGE_DIRMAP_ADD512` (bit 17) and
  `BRIDGE_DIRMAP_OFF` (`0x1ffff`) are the fields the binary's accessors edit; the Linux bit 18 (`RMF_64`) is never
  touched by IRIX.
- **Agree: interrupt reset and enable.** Linux `BRIDGE_IRR_ALL_CLR` is `0x7f`, the value attach writes; Linux sets
  `0x7ffffe00` into interrupt enable ("more stuff in int_enable"), the low word of the literal the binary ORs in.
- **Agree: translation entry counts.** OpenBSD `BRIDGE_INTERNAL_ATE` 128 and `XBRIDGE_INTERNAL_ATE` 1024 are the counts
  stored at record +112.
- **Agree: XBridge-only registers.** OpenBSD marks `0x180 + 8d` (force always) and `0x1c0 + 8d` (force with pin) as
  XBridge-only; the binary panics on them for type 0.
- **Response buffer fields** (established: `do_pcibr_rrb_alloc`, `IP35/usr/cpu/sysgen/IP35boot/pcibr.o` at 0x5370, 0x23c bytes, read in full, with
  the register getter `pcireg_rrb_get` at 0x17404 and `pcibr_rrb_alloc` at 0x5f68). The allocator takes the bridge record, a slot, a virtual
  channel and a count. The register index is `slot & 1`: `0x280` for even slots, `0x288` for odd. Each register holds eight 4-bit fields. A field
  is in use when its bit 3 is set; the allocator walks the fields from field 0 up, rewrites each free one with a new value and stops when the
  count is spent (it returns 0 when all were placed, -1 otherwise). The new value is `8 | (slot >> 1) | (vchan << k)`, with k = 2 for the Bridge
  (part 0xc002, manufacturer 54) and the XBridge (part 0xd002, manufacturer 36), and k = 1 for every other part, which is the PIC and the TIO-class
  part. The slot and channel limits differ with k as well: with k = 2 the slot is below 8 and the channel 0 or 1, so the field is
  bit 3 valid, bit 2 virtual channel, bits 1:0 the device pair `slot >> 1`; with k = 1 the slot is below 4 and the channel 0 to 3, so the field is
  bit 3 valid, bits 2:1 virtual channel, bit 0 the device pair `slot >> 1`. Slot 255 is refused in both cases (the call prints an error through
  `cmn_err` and returns -1). The Bridge-style layout equals the public driver constants below; the second layout is the PIC's and is not in them.
- **Agree: response buffer fields.** OpenBSD `RRB_VALID 0x8`, `RRB_VCHAN 0x4`, `RRB_DEVICE_MASK 0x3`; Linux
  `BRIDGE_RRB_EN 0x8`; the attach path passes `0x8`.
- **Disagree: interrupt device register at attach.** The Linux probe and OpenBSD both write 0 to the interrupt device
  register; IRIX writes `0xffffffff` (the PIC path writes `0x6db6db`, every field 3). Neither public driver says why. What the register holds is
  read from `pcibr_intr_alloc` (`IP35boot/pcibr.o` at 0x78cc, 0x610 bytes): for each pin in the caller's pin mask, from pin 0 up, whose
  interrupt object does not yet exist it allocates one (`xtalk_intr_alloc_nothd`) and, once the object is installed, calls
  `pcireg_intr_device_bit_clr` with `7 << (3 * pin)` and `pcireg_intr_device_bit_set` with the device's slot number (the byte at +540 of the device record that `pcibr_info_get` returns) shifted by `3 * pin`, so field `p` names the
  device that pin `p` is attributed to. The attach value is written before any pin has been allocated: all-ones makes every field 7 (and 0x6db6db
  makes every field 3), a placeholder that the allocation overwrites. Nothing in the shipped code treats the all-ones value as a
  marker (established, IP35 `pcibr.o`): the only calls of the four interrupt device accessors are in `pcibr_intr_alloc` (the clear and
  the set above, at 0x7c84 and 0x7c98), `pcibr_intr_free` (a clear of the same three bits at 0x7f80, which leaves the field at 0, not
  7) and `pcibr_slot_info_return` (0xc364), which stores the register unexamined in a snapshot record at +0x198. So a field
  that has been allocated and freed reads 0 and a field never allocated reads 7 (or 3 on the PIC), and no routine distinguishes them.
  Why the attach writes that value rather than 0 (the public drivers' choice) is **unknown**; no held software depends on it,
  which is a valid end state. What the hardware does with a pending pin whose field names a device that has no interrupt
  object would need a hardware observation, and is not a question any shipped code asks.
- **Disagree: control swap bits.** The Linux probe clears the I/O and memory swap bits (23 and 22) in control; the
  IRIX attach does not touch them. The Bridge specification prints reset 0 for both ([byte-order.md](byte-order.md), read by eye with no second source, so established only as what the specification states); the XBridge rev 0.5 Control table (Table 42, printed pp. 134-135) also prints 0 for both. What revision 2 silicon resets to is unknown; a read of Control on an XBridge before any guest writes it would settle it.
- **Not in the public drivers: the SSRAM probe.** Neither public driver sizes the external translation RAM; IRIX does
  (above).
- **Public register names with no IRIX access:** test pin control (`0x70`), interrupt acknowledge (`0x30000`),
  external flash window (`0xc00000`).

## Routines in the IP27 `io6.o`, `pciiox.o` and `xbridge.o` builds

Read in full from the IRIX 6.5.30 IP27 objects (`IP27/usr/cpu/sysgen/IP27boot/io6.o`, `pciiox.o` and `xbridge.o`, relocatable;
addresses are offsets in `.text`). `io6.o` and `pciiox.o` each register a callback with `nic_vmc_add` for the part-number
prefixes of one board. Inferred: the callback receives the Bridge vertex of a matching board, because it passes the
argument to `pcibr_hints_fix_rrbs` and `xtalk_piotrans_addr`. Both callbacks call `xtalk_piotrans_addr` with offset 0 and length
`0x1000000` and store words at +644 and +652 of the pointer it returns, which are the low words of the doubleword
response-buffer registers at `0x280` and `0x288` (see "Bridge block") if that pointer is the register base.

- `io6_init` (`IP27/usr/cpu/sysgen/IP27boot/io6.o` at 0x0, 64 bytes)
  calls `nic_vmc_add` three times with the callback `io6_vmc` and the part-number prefixes `030-0734-`, `030-1023-` and
  `030-1124-`, in that order (the strings sit 16 bytes apart in `.rodata`). It returns nothing of its own. Established.
- `io6_vmc` (`IP27/usr/cpu/sysgen/IP27boot/io6.o` at 0x40, 260 bytes)
  takes the Bridge vertex in `a0`. It calls `nic_vertex_info_match` with the prefix `030-0734-`, then reads the byte at
  `0xffffffffffffc523`; when that byte is nonzero it calls `panic` with the string "SN00 without programed nic on mother
  board" (the match result is not tested there) and the code after it runs if `panic` returns. It then calls `pcibr_hints_dualslot` (vertex, 2, 4),
  `pcibr_hints_subdevs` (vertex, 2, and `0xbf` when the match was nonzero, else `0xb7`), `xtalk_piotrans_addr` and
  `pcibr_hints_fix_rrbs`. Using the pointer `xtalk_piotrans_addr` returned it rewrites two words: at +644 it keeps bits 31:28 and
  sets bits 27:0 to `0x0ca98888`, and at +652 it keeps bits 31:20 and sets bits 19:0 to `0x000c8888`; the second store sits in the
  delay slot of the `hwgraph_traverse` call that follows with the path `pci/controller`. Last it calls `device_inventory_add`
  with the vertex that traversal returned, class 21 and four zeros. Established. Inferred: the two words are the low halves of the
  even and odd response-buffer registers, since the Bridge register inventory records `0x280` and `0x288` as the response buffer
  registers that `pcibr_alloc_all_rrbs` indexes by 0 and 1 and the stores are 4 bytes past them. The byte at `0xffffffffffffc523` is
  the one `cpuprom_map` in `hubspc.o` tests; what sets it is unknown, and the route is the stores to that address in the kernel.
- `menet_vmc` (IP27 kernel, IRIX 6.5.30, in `IP27boot/menet.o`, `.text` `0x20`) takes the Bridge vertex and
  matches the prefix `030-0873-`, the MENET board. It sets the subdevice word to `0x31` for PCI devices 0 to 2 and `0x01` for
  device 3, and declares second slots 4 to 7 for devices 0 to 3. Established; re-read in the object in a verification pass. The board is on [the MENET page](../menet/README.md).
- `sn00_vmc` (IP27 kernel, IRIX 6.5.30, in `IP27boot/kernel.o`, `.text` `0xc818`) matches the five Origin 200 system-board prefixes
  `030-1025-`, `030-1244-`, `030-1291-`, `030-1308-` and `030-1389-`. It sets device 2's subdevice word to `0xff` and declares
  the second slot at device 3, the dual-slot guest described on [the PCI discovery page](../../platforms/ip27/pci-discovery.md).
  Established; re-read in the object in a verification pass. The code calls the dual-slot hint for device 2 with slot 3
  and the subdevice hint for device 2 with `0xff`.
- `pciiox_init` (`IP27/usr/cpu/sysgen/IP27boot/pciiox.o` at 0x0, 32 bytes)
  calls `nic_vmc_add` once with the callback `pciiox_vmc` and the prefix `030-1062-`. Established.
- `pciiox_vmc` (`IP27/usr/cpu/sysgen/IP27boot/pciiox.o` at 0x20, 80 bytes)
  takes the Bridge vertex in `a0`, calls `pcibr_hints_fix_rrbs` and then `xtalk_piotrans_addr`, and stores whole words through the
  returned pointer: `0x00999888` at +644 and `0x888` at +652 (the second store is in the delay slot of the return). Unlike
  `io6_vmc` it keeps no bits of the old values and makes no hint or inventory call. Established. Inferred: these are the same
  response-buffer words as in `io6_vmc`, for the same reason.
- `xbridge_init` (`IP27/usr/cpu/sysgen/IP27boot/xbridge.o` at 0x0, 84 bytes)
  calls `pcibr_debug` with 1, 0 and the string "pcibr_init()", then `xwidget_driver_register` twice with the
  prefix `xbridge_`: for part `0xd002` and manufacturer 36, then for part `0xc002` and manufacturer 54, each with flags 0.
  Established. Those pairs are the XBridge and Bridge identities listed under "What identifies the chip", so one driver
  serves both.

## How IRIX 6.5.23 picks a DMA translation

In short (details and addresses below; also searched as: `pciio_dmatrans_addr`, `pcibr_dmatrans_addr`, A32 direct, A64, ATE, direct map, 2 GiB window,
DMA above 2 GiB, direct-map register `0x80`). A call with the 64-bit flag (`0x40`) always gets the A64 form, whatever the page's address. Only without that flag is the A32
window tried, and it covers the 2 GiB of the master node starting at the node's address 0 (PCI `0x80000000` to `0xffffffff`), so a physical page at or above 2 GiB
(node offset) has no A32 address and the call fails (no fallback to ATE). ATE is used only by mapped requests (`pcibr_dmamap_alloc`) that are not marked fixed. The range
comes from the master node's number alone, through the direct-map register (offset `0x80`: widget field, 17-bit offset field, add-512-MB bit); neither KLCONFIG's
memory size nor a kernel variable feeds it.

Which of the three views in [family.md](family.md#dma-windows) a DMA address comes from: the 2 GiB direct window (A32),
the 64-bit direct form (A64) or the page map (ATE). Read from the shipped kernel objects by objdump, branch conditions
checked in the MIPS disassembly. The IRIX 6.5.23 objects are read: product `eoe_6523m` (`eoe_6523m.sw` sha256
`0eb79f5391d6ddc30f68689afd3bc1d099cf62f5b79bed2948278cba2abe650d`, the file the "Installation Tools and Overlays (1 of 3)"
disc carries), members `IP27boot/pcibr.o` (sha256 `cbcdf332a660ff8b4fcba0bf7e591a47b52cb9810d729b54fbd2a407241fe11d`),
`IP30boot/pcibr.o` (`a2ea52f704572e4062c09316f94fc6c143ce9c091c0817ba0252465e8624bf07`) and `IP30boot/heart.o`
(`fbf286be1169983e0c8dc08ff22c76732a4e7cead2a01dbf2540275b73be7dea`). In both `pcibr.o` builds `pcibr_dmatrans_addr`,
`pcibr_directmap_init`, `pcibr_dmamap_alloc` and `pcibr_dmamap_addr` are instruction-for-instruction identical (addresses
normalised) to the 6.5.22 and 6.5.30 objects. Established for those four routines; the 6.5.23 miniroot kernels were not read.
Addresses below are `IP27/unix` 6.5.30 unless named; `pcibr.o` offsets add `0xc000000000070e40` to give that kernel's address.

**Flags 0x40060.** The call is `pciio_dmatrans_addr(vertex, 0, paddr, size, 0x40060)` (the DIVO driver, `divo_dma`, per
page). `pciio_dmatrans_addr` (0xc000000000092c00) is a `jal` to `pcibr_dmatrans_addr` with a pass-through of the arguments and result, which ORs the slot's default
flag word (`+0x7c` of the pcibr info record) into the argument. Only these bits steer the choice (established, read in
the code): `0x40` selects A64; `0x10` and `0x20` pick the prefetch attribute of the 64-bit form
(`pcibr_flags_to_d64`); only `0x2000000` is tested (`dsll32` at 0x73f28), and when it is clear `0x1000000` is ORed in
(0x74064), which reads as a virtual-channel choice; the low three bits go to `xtalk_dmatrans_addr`. Bit `0x40000` of 0x40060 is not read by `pcibr_dmatrans_addr`; where it matters,
if anywhere, is not settled. The public names (`PCIIO_DMA_A64` and the others) were not checked against a header here.

**What comes in.** `xtalk_dmatrans_addr` ends in `hub_dmatrans_addr` (0xc00000000003bc88), which returns its physical
address argument unchanged (established; [devices/hub/README.md](../hub/README.md)). On the IP30 it is `heart_dmatrans_addr`.
So the 48-bit "Crosstalk address" the Bridge code works with is the CPU physical address, node number included
(nasid << 32 on the IP27).

**Worked 64-bit addresses, and whether translation is one rule (established, IRIX 6.5.7m source and the 6.5.23 objects).** An A64 address is
`widget << 60 | attribute bits | crosstalk address`, with prefetch at bit 59, precise at 58, virtual channel 1 at 57 and barrier at 56 (`pcibr_flags_to_d64`;
data mappings set prefetch, command mappings set barrier and clear prefetch), and the low 48 bits are the crosstalk address. On the IP27 the crosstalk address is
the CPU physical address, `nasid << 32 | offset`, because `hub_dmatrans_addr` returns its argument. So:

| PCI address | widget (63:60) | attributes (59:56) | crosstalk address | physical on node 0 |
|---|---|---|---|---|
| `0xa300000000f18000` | `0xa` (the Origin 200's master Hub widget) | `0x3`: virtual channel 1 and barrier | `0xf18000` | `0xf18000` (about 15.1 MiB) |
| `0xaa00000003009536` | `0xa` | `0xa`: prefetch and virtual channel 1 | `0x3009536` | `0x3009536` (about 48.0 MiB) |

The two addresses fall in the same window with the same widget; they differ only in attributes (a command mapping against a prefetched data mapping), and
there is no range or 16-to-50-MB boundary in the rule. An offset of 48.0 MiB is ordinary RAM in a guest of 64 MiB or more. The rule is one fixed transform for every buffer:
no per-buffer table and no hardware state beyond the device register's A64 attribute bits (`pcibr_try_set_device`, mask `0x898000`); the only
per-attach input is the master widget number, and the Hub side is the identity. A32 and ATE are the two views that do carry per-map state (the direct-map register and the page
map entries).

**Byte order of a 64-bit data phase (Bridge ASIC specification rev 4.0, Appendix A, tables 72, 76 and 80, pages 136, 138 and 140; established for the tables).** With swap clear, a
64-bit data phase keeps byte lanes: a doubleword `ABCDEFGH` on the Crosstalk side (A at bits 63:56) sits on PCI lanes 63:56 to 7:0 in the same order (table 80). The
same doubleword over a 32-bit bus is two phases, `ABCD` at PCI address 0 and `EFGH` at address 4 (table 76). So the half that a little-endian device sees
as the low dword (lanes 31:0, PCI address 0) is `EFGH` in a 64-bit phase and `ABCD` in a 32-bit phase pair: with swap clear, a 64-bit phase **exchanges the two 32-bit halves
relative to the 32-bit rule**, and keeps lane positions. With swap set the two agree: table 72 reverses all eight bytes (`HGFEDCBA`), so the dword at PCI address 0 is `DCBA`, the same
as the 32-bit tables give. The tables are titled for the Crosstalk-to-PCI direction; the swap bits' text ("exchanges data per Appendix A", for `SWAP_DIRECT`, `SWAP_PMU` and `DEV_SWAP`) applies
the same lane rules to DMA, which is inferred for the direction; a PCI master writing a known doubleword into memory with the swap bits clear and then set, read back by the CPU, would settle it. If DMA follows the tables, one swap rule cannot serve both widths: a model would treat a 64-bit
data phase as lane-preserving (halves exchanged against the 32-bit rule when swap is clear) and a 32-bit phase as a per-word reversal. The IRIX driver guide states the swap-clear order as the 32-bit rule at every width, so the hardware placement of a swap-clear 64-bit DMA phase is unresolved ([byte-order.md](byte-order.md#where-software-programs-byte-order-irix-defaults-card-flags-and-the-unresolved-64-bit-placement)). Whether a given card issues 64-bit
phases is its own (REQ64) behaviour and not settled here. The permutation for every width and swap setting, and the programming each driver uses, is in [byte-order.md](byte-order.md).

**One-shot translation, `pcibr_dmatrans_addr` (0xc000000000073e6c), established:**

1. 0x73ecc: ask the Crosstalk layer for the address; 0 fails (debug message, returns 0). 0x73ee0 to 0x73eec: if bits 63:60 are
   clear the target widget is the master widget byte at record `+0x30` (0x7405c), else bits 63:60 are the widget and the
   address is the low 48 bits. All ones fails (0x73ef4).
2. 0x73f10: a target widget equal to the Bridge's own (`+0x28`) goes to `pcibr_addr_xio_to_pci` and is not DMA to memory.
3. 0x73f1c: `flags & 0x40` clear: go to the A32 test at 0x73fcc. Set: A64 first. The per-slot device register must accept the
   attribute bits (`pcibr_try_set_device`, mask 0x898000, 0x73f98); the result is `widget << 60 | low 48 bits | attribute
   bits` (0x73f54, 0x740d4 onward). No test on the address value: a page above 2 GiB gets the same A64 form as one below.
4. A64 fallback: only if `try_set_device` reports failure and the record halfword `+0x74` bit 0 is clear (0x73fac), the flags
   are masked (0x73fc4) and the A32 test follows. With that bit set the call returns 0.
5. A32 test (0x73fcc to 0x74008), all five must pass or the call returns 0 with no ATE fallback: size not above 0x80000000;
   address not below the window base held at record `+0x50`; target widget equal to the direct-map widget byte at `+0x58`;
   (address - base) + size not above 0x80000000; and `pcibr_try_set_device` with mask 0x8f8000 (0x74040) must accept
   (otherwise 0x74054 returns 0). The result is `0x80000000 | (address - base)`, zero-extended
   (0x74010 to 0x74104 caches it per slot). It is never sign-extended.

**Where the A32 window comes from, `pcibr_directmap_init` (0xc000000000071c74), established.** It asks
`xtalk_dmatrans_addr` for the physical address `nasid << 32` of the master node's memory (nasid is the halfword loaded at 0x71cb8 from the compact-node table; the node is node 0 unless the vertex has a
`PCIBUS_DMATRANS_NODE` admin string, in which case the node it names is used and an unresolvable one is reported with
`cmn_err`), size 0x4000, flags 0. Then:
direct-map offset field = that address >> 31 (`pcireg_dirmap_diroff_set`, 17 bits, so address bits 47:31); widget field =
record byte `+0x30`; widget byte copied to `+0x58`. If the translated address is exactly `0x20000000`, add-512-MB is set
and the window base at `+0x50` is `0x20000000`. Otherwise add-512-MB is cleared and the base is the address with bits 30:0
cleared. The window is therefore the 2 GiB of the master node starting at its address 0 (or 512 MB into it for the Octane
case below), reaching PCI `0x80000000` to `0xffffffff`. A node 0 master gives offset 0, widget = master widget,
add-512 clear, which is the 0x900000 write an emulated Onyx2 run shows (model behaviour, not hardware evidence). The base is computed once at
attach from the node of the master Hub, not from KLCONFIG memory size or a kernel variable (the nasid table is the only
input) and not hard-coded to 2 GiB or 512 MB except the `0x20000000` compare.

**Mapped translation, `pcibr_dmamap_alloc` (0xc000000000072f98) and `pcibr_dmamap_addr` (0xc000000000073818), 6.5.22 object
only.** Alloc, in order: flag `0x40` and `try_set_device` accepting means an A64 map; else flag `0x1` (a fixed map): `try_set_device`
(mask 0x8f8000) accepting means an A32 map holding the window base and `0x80000000`, and failing makes the allocation fail
(0x731b8 to 0x731dc), so ATE is reached only when `0x1` is clear. An ATE map's base is `0x40000000 + (first entry << 14)`,
with `0x20000000` ORed in for flag `0x1000` (0x7332c) or the slot's bit (0x73358) and cleared for flag `0x2000` (0x73370).
Addr: an A64 map returns attribute bits | `widget << 60` | low 48 bits, masked by a global constant only when flag `0x80000` is
set. The 6.5.30 IP27 kernel's `pcibr_dmamap_addr` (`0xc00000000006bae8`) ANDs the flags with `0x80000`, computes both the masked and the
unmasked value, and `movz s1,t8,t3` at `0xc00000000006bb7c` keeps the unmasked one when that AND is zero, so the mask applies only
with the flag set (established, read in full); an A32 map returns 0 for an address below the base or whose end passes base + 0x80000000, else
`0x80000000 + (address - base)`; an ATE map writes entries (`ate_write`). So a mapped request that is not marked fixed never uses
the direct window, and one that is cannot reach past it.

**Machines.**

- IP27 (Onyx2, Origin 200 and 2000): the sequence above. Window base is `(nasid of master) << 32`, rounded down to 2 GiB.
- IP30 (Octane): `heart_dmatrans_addr` is not an identity: it calls `heart_addr_phys_to_xio` (`IP30boot/heart.o` 6.5.23,
  0x864), which adds `0x20000000` to an address below `0x4000`, returns an address at or above `0x20000000` unchanged and
  maps the range between through a widget translation. So translating physical 0 gives `0x20000000`, the value
  `pcibr_directmap_init` compares with (the 6.5.30 `IP30/unix` pinned in this repository: compare at 0xa8000000200439c4,
  function 0xa800000020043974; in the 6.5.30 miniroot `unix.IP30` the function is at 0x2003bef4 with the compare at 0x2003bf44). Add-512-MB is set, offset 0, base `0x20000000`. `pcibr_dmatrans_addr`
  (0xa800000020045968 in the same kernel; 0x2003dee8 in the miniroot kernel, where the sum is compared with `0x80000000` at 0x2003e068 to 0x2003e07c) has one extra test the IP27 build lacks: address
  plus size below `0x80000000` (0xa800000020045aec; 0x2003e068 to 0x2003e07c), so the A32 view reaches physical
  `0x20000000` to just under `0x80000000`, not the 2 GiB the window nominally spans. Established for the code in the
  6.5.22, 6.5.23 and 6.5.30 objects; why the IP30 build has the test is not known. The 6.5.30 IP30 PROM also sets add-512: the routine at `0xbfc535c0` forms the window of the widget number it is given (`0x9000_0000_1000_0000 | widget << 24`), reads `+0x84`, ORs in `0x20000` and writes it back (established, disassembly of `IP30prom.bin`). No direct `jal` reaches it, so whether boot runs it, and for which widgets, is unknown; older PROMs were not read.
- IP35: separate object. `pcibr_directmap_init` asks for the node's memory address as `nasid << 33` and `hub_dmatrans_addr` returns the physical address unchanged; the rest of `pcibr_dmatrans_addr` was not compared. See [the IP35 graphics widget DMA page](../../platforms/ip35/xio-graphics-dma.md).

**Cross-checks (software expectations).** OpenBSD `sys/arch/sgi/xbow/xbridge.c` (`xbridge_pa_to_device`, direct-map setup)
confines DMA memory to physical 0 to 2 GiB on both IP27 and IP30 (`sgi/ip27_machdep.c`, `ip30_machdep.c`: `ucr_high = 2^31 - 1`), programs
`BRIDGE_DIR_MAP` with the master widget (HEART's widget on the Octane) and base `ucr_low >> 31`, and returns
`(pa - ucr_low) + 0x80000000`; it never programs add-512. Linux `arch/mips/pci/pci-xtalk-bridge.c` writes `masterwid << 20` (offset 0, add-512 clear) and gives drivers the
64-bit form `masterwid << 60 | BAR` only, never the A32 window.

**IRIX 6.5.21f (the Onyx2 guest base).** Product `eoe_6521f` (`eoe_6521f.sw` sha256
`028e4cefbab303527afa0c23b24c6844b389e75639a4d260351adb650c8c1809`, from the "Overlays (2 of 4)" disc): `IP27boot/pcibr.o`
sha256 `4750808d0e5b8a81182cccf72d0f1ad7d07b0588e64bf957cae55698ce4055e9`, `IP30boot/pcibr.o`
`c8eaa61281edef2ab61e1ad24e97be63a84980ed2287c60a4c9edd042be57c62`, `IP27boot/kernel.o` for `hub_dmatrans_addr`. The 6.5.21f
linked kernels and miniroot were not read. Offsets below are in the IP27 `pcibr.o`.

- Selection is the same as above, read in `pcibr_dmatrans_addr` (0x40b4): flag `0x40` gates A64 (0x4164), bit `0x2000000`
  is the only attribute bit tested (0x4170, 0x42a8 ORs `0x1000000`), the A32 test (0x4210 to 0x4250) has the same five
  conditions, and the failure results are 0 with no ATE fallback. The record fields moved: default flags `+0x6c`, own
  widget `+0x20`, master widget `+0x28`, window base `+0x40`, direct-map widget `+0x48`, a halfword at `+0x64` replacing
  `+0x74`. `pciio_dmatrans_addr` is a call with pass-through (`IP27boot/pciio.o` 0x2e4) and `hub_dmatrans_addr`
  (`kernel.o` 0x227f8) returns its argument. Established.
- There is no `pcibr_directmap_init` and no `pcireg_dirmap_*` routine. The register is programmed inline in `pcibr_attach2`
  (0x13a4 to 0x1434): `xtalk_dmatrans_addr(xconn, 0, nasid << 32, 0x4000, 0)` as later builds (nasid from the compact-node table,
  `lh` at 0x13d8), widget from bits 63:60 of the answer or else the master widget byte, offset = address bits 47:31 when
  address >= 2 GiB, and when the address is below 2 GiB the add-512-MB bit is set if address bits 30:0 are at least
  `0x20000000` (0x1c30 to 0x1c4c), not only for exactly `0x20000000`. One 32-bit store to Bridge `+0x84` (0x1434). For node 0
  that is `0x900000` with the master on widget 9. The window base is then read back from the register (0x1528 to 0x1540):
  `offset << 31`, zero-extended, or `0x20000000` when the offset is 0 and add-512 is set, else 0. Established for the code.
- Direct-map handling in `pcibr_dmamap_alloc` (0x30ec) and `pcibr_dmamap_addr` (0x3980): an A32 map stores `0x80000000`
  built from `li 0x8000` and `dsll 16` (0x3278 to 0x3280) and returns `0x80000000 + (address - base)`; an ATE map's base
  comes from `sll` of the entry index by 14, which stays below `0x80000000`. `pcibr_dmatrans_list` builds
  `0x80000000` the same way. No `lui 0x8000` result, no `sll` on an address and no sign extension reaches a returned
  value in any of them. Established for these routines; routines not named were not read for this.

So the 6.5.21f kernel's `pcibr` cannot return `0xffffffff_8xxxxxxx` either. The same limits apply to its window: a page at
or above base + 2 GiB gets the A64 form or a failed call.

**What this does not settle.** Whether any shipped 6.5.x code converts a page above the window into a 32-bit sign-extended
direct-map address. None of the paths above does: they return the A64 form, a zero-extended A32 value, or 0. The caller does
not make one either: in the IP27 `divo.a` of the 29 builds from 6.5.2 to 6.5.30 (6.5.11m DIVO 2.4, `divo.a` sha256 prefix
`48c7a193`, `divo_dma.o` `fb93a9d9`; the 6.5.23 build `d3588c60`) the page address is formed with `lwu` and `dsll` and the result
stored with `sd`, so no held DIVO build produces it (the survey covered 29 builds; only the 6.5.11m `divo_dma.o` loop was
read instruction by instruction). See [the question on pages above 2 GiB](../../questions/README.md).

## Routines in the IP30 and IP27 kernels

The accessors and the attach routines of the Octane kernel, which serve this chip family through the same `pcireg_*`
dispatch, are described routine by routine in [software/kernel/ip30/bridge-routines.md](../../software/kernel/ip30/bridge-routines.md).

The routines of the IP27 kernel that serve the same family are in [software/kernel/ip27/bridge-routines.md](../../software/kernel/ip27/bridge-routines.md).

## Unclaimed cycles, the master time-out and window behaviour

- The specification does not state what the processor sees when a programmed read times out. Every consumer that reads an empty
  slot guards it with a bus-error handler and treats the fault as "no device", so what the hardware returns is inferred.
  - IP27 PROM 6.156 configuration probe at `0x1fc40368`: fault handler at `0x1fc5aee4`; it clears the PCI group in INT_RESET before
    the read at `0x1fc4045c`; after a completed read it tests INT_STATUS bit 11 at `0x1fc40488` and, if set, prints "Bridge
    timeout, pci_id 0x%x" and reports the device absent.
  - IRIX 6.5.30 `pcibr_probe_work` clears the time-out enable (`pcibr_disable_mst_timeout_work`), reads through `badaddr_val`,
    resets the interrupt group and restores the enable. Mainline Linux reads each configuration word through `get_dbe()`. OpenBSD
    `xbridge_conf_read` zeroes INT_ENABLE ("especially error interrupts") and reads through `guarded_read_4`.
  - Both the PROM and OpenBSD probe with the time-out enable clear, so INT_STATUS bit 11 cannot be what makes a real Origin 2000
    `hinv` list only populated devices; the fault can. A real Origin 2000 PROM capture lists only populated devices (Library
    `forum/nekonomicon-thread-16727716-origin-is-sick-prom-pod.html`). Established (public capture) for the listing; inferred for the
    mechanism.
- A cycle counts as unclaimed per PCI decode: a target answers for every address its enabled BARs cover, so only an address outside
  all of them is a master time-out (inferred). No board here has a PCI-to-PCI bridge, so no secondary bus search is needed. The
  Bridge does not mask or substitute the Status half of a type-0 Command/Status read; the device supplies it (inferred; no source
  says the Bridge alters it). A write to an unclaimed address posts and the error is reported like the read's. A 32-bit device's
  doubleword is two word cycles; whether the chip issues the second cycle after the first fails is unknown.
- Unknown: what the failed read returns to the processor (bus error against data), and whether a narrower read of widget offset
  `0x400208` (device 1's window, `0x208` past its base) really reaches the master time-out. An 8-byte read of that address is the
  Hub's own bus-error register (`IIO_IIBUSERR`, on the Hub page). Would be settled by a read-only capture on a real Origin 200 or a
  PROM trace.
- Unknown: whether an Origin 200 IOC3 decodes its entire window. The BASEIO PROM 6.156 reads the IOC3 keyboard data register at
  `0xa0` through the device window on a plain BaseIO with no keyboard fitted (established for the read; inferred that the
  IOC3 decodes its whole window, which belongs on the IOC3 page).
- Doubleword access: the specification says each widget-space location is reached by a doubleword packet and the device windows
  serve 8-byte accesses. The 6.5.7 header declares a union of every access size per window, including a 64-bit view, and OpenBSD
  has 64-bit Bridge bus-space accessors (`sys/arch/sgi/xbow/xbridge.c`). For a 32-bit device (Device bit 22 clear) the doubleword
  is two 32-bit cycles with the high word at the lower offset (see [byte order](byte-order.md)). Established (specification);
  established (drivers). IRIX's Octane audio driver stores doublewords into RAD subcode storage. Unknown (would be settled
  by a survey of 64-bit loads and stores through 32-bit device windows): OpenBSD `xbridge_read_raw_8`/`write_raw_8`, Linux
  `readq`/`writeq` and other IRIX drivers.
- Type-1 configuration and the interrupt-acknowledge cycle: no Bridge-attached board has a PCI-to-PCI bridge or an interrupt
  controller on the PCI bus. Linux 2.4 `arch/mips/sgi-ip27/ip27-pci.c` says type 1 access is not documented well enough and uses
  type 0 only, which agrees with `0x30000` being unused. Established.
- External SSRAM absence: the Origin 200 has 128 internal ATEs and no SSRAM. The IRIX probe (`pcibr_init_ext_ate_ram`) writes
  `0x0123456789abcdef` to the last entry of each candidate size and keeps the largest size whose read-back matches. There is no fault
  handler around it, so presence is inferred from where the read-back stops matching, never from an exception. With nothing fitted
  the probe must read back a value that differs from the pattern, so the size is 0 and the Control SSRAM-size field and the parity
  register stay 0 (inferred from the probe's logic). No source states that an unfitted port reads all ones.
- Flash window (`0xc00000`): the chip-select strap (status bit 6) and the Control bit 31 write enable are in [registers-extra.md](registers-extra.md#constants). A board may fit a second flash chip select
  2 MB into the window (the Origin 200 GIGAchannel cabinet uses that address for its system-controller status word; the public IP30
  address map defines a second 2 MB flash aperture at `0xe0_0000`). Inferred for the Octane second-select population; unknown for its
  read behaviour. The specification does not state an unpopulated select's electrical read value or completion rule. The window is 4 MiB, `0xc00000` to `0xffffff` (Table 43, printed pp. 55 and 56), as two 2 MiB regions with the access rules in [the IP30 flash page](../../platforms/ip30/flash.md#address-window-and-size).
- BASEIO PROM loader at image offset `0x47c9c` (6.156): it composes node 0, widget 8, offset `0xc0_0000`, guards the access with a
  bus-error handler, sets Control bit 31, then identifies the part before reading an image byte. It writes the AMD autoselect
  sequence as 16-bit stores at twice the word address (`0xaa` to word `0x5555`, `0x55` to word `0x2aaa`, `0x90` to word `0x5555`),
  reads the manufacturer and device IDs as 16-bit loads at offsets 0 and 2, then resets with `0xf0`. It accepts AMD `0x01`/`0x22da`,
  ST `0x20`/`0xd7` and Fujitsu `0x04`/`0x22da` as 16-bit parts it copies byte by byte; and AMD `0x01`/`0xd5`, AMD `0x01`/`0xad`,
  Hyundai `0xad`/`0xd5` and ST `0x20`/`0xf1` as byte-wide parts read through the low lane of every other word. Any other pair
  prints "Error: Unknown type of BASEIO PROM" and falls back to the reduced copy inside its own image. With the part identified it
  copies the 4 KB header and checks the magic at `0x40` ("Magic number is not valid." otherwise). Established (code read in
  full). The PROM reads `0x0000`/`0x0000` from a plain read-only image, so the window needs a programmable part.
- Device(x) window base reset: the specification gives no reset value for DEV_OFF (bits 11:0) ("see the address mapping chapter";
  Table 36 area). The IP27 PROM's `bridge_sanity` expects device 0 at `0x18001000`, device 1 at `0x18001002` and device `i` at `0x18001002 + i` for i = 2 to 7, `0x18001004` to `0x18001009` (established; [routing-and-diagnostics.md](routing-and-diagnostics.md#interrupts) and [byte-order.md](byte-order.md)). The windows lie end to end from PCI address zero in 1 MB steps.
  After firmware runs, an Octane2 reads slots 4 to 7 as `0x1800_1006` to `0x1800_1009` (established; whether firmware wrote them is
  unknown). The IP35 PROM's `bridge_sanity` on an XBridge head expects `0x1800_1002` and `0x1800_1004` to `0x1800_1009` and reads
  `0x1800_1000` from each (boot archive `firmware.boot.2026-09-10T16:41:23+00:00`, lines 45 to 51). That these are devices 1 to 7 in
  order, and that the XBridge values apply to this Bridge, are inferred.
- XBridge register access: the bridge-half registers hold at most 32 bits in bits 31:0 of a doubleword and accept only a
  doubleword packet with four data enables (a 32-bit load or store); anything else is an address error. Crossbar-half registers
  likewise: a reserved address, another packet size, a write to a read-only or read-and-clear register, or a read of a write-only
  register (the eight link reset registers) sets the register-access-error bit (pp. 51-58 and 75). That a write-only read is also
  logged and interrupts when widget 0 control bit 5 is set is inferred. What a write-only register returns when read is not stated.
  The translation RAM takes 64-bit writes and 32-bit reads (OpenBSD reads Bridge and XBridge registers with a 32-bit access at offset
  plus 4, `xbow.h` lines 109 to 113). Slots below `0x300` the map leaves undefined (`0x78`, `0x88`, `0x98`, `0xa8`, `0xb8`, `0xe0` to
  `0xf8`, `0x2a0` to `0x2f8`) are invalid addresses. Established (specification). GIO mode does not exist on the XBridge (p. 24), so
  the GIO-timeout bit is reserved and the flash-select and PCI-not-GIO status bits are input pins; the external SSRAM range is
  reserved (p. 179), so SN1 skips the size probe.
- Configuration space access width: the specification lists each device's configuration space as "read/write Word" (a SGI "word"
  is 32 bits, a double word 64) and says nothing about a 64-bit access. Established: SGI's Origin 300 board diagnostic for
  the IOC3 in slot 4 loads the IOC3's configuration header at offset 0 as 64 bits and expects the value to equal the two 32-bit
  words, identity word in the upper half and command/status in the lower. Inferred: the head splits an 8-byte configuration read
  into two 4-byte accesses, lower address first into the upper half; the same split for a write is inferred by analogy and no
  consumer issues one. Unknown whether the chip issues two PCI configuration cycles or one 64-bit cycle; a PCI bus capture during an uncached 64-bit load from a device's configuration slot (`0x20000 + 0x1000 * device`) would settle it.
- XBridge interrupt-acknowledge slot `0x3_0000`: the slot is eight bytes (Bridge specification rev 4.0 map, p. 55; the other page numbers in this item are the XBridge specification rev 0.5's). `0x3_0008` to
  `0x7_ffff` is in no map entry, so it is an invalid address (inferred from the map plus the undefined-address rule, p. 123). The
  special-cycle generation the mapping chapter lists for the first 2 MB (p. 176) has no map entry. The PCI command table marks Special
  Cycle "not used" and Interrupt Acknowledge "generated only by the bridge" (Table 93, p. 194). The PCI chapter says the cycle exists
  for systems with an interrupt controller: a host write generates the interrupt-acknowledge command and a read returns the eight-bit
  value the controller supplies (p. 201). The software-notes appendix lists the slot as a word read (Table 134, p. 253). Established
  (specification). Unknown: which access starts the cycle, and what a no-responder cycle returns (the specification states only the
  master-abort rule for any bridge-originated cycle, p. 198). A 32-bit read and then a 32-bit write of `0x30000` on a Bridge with no
  interrupt controller on its bus, read back through INT_STATUS (master time-out, bit 11) and the value the read returns, would settle both. Linux mainline names the slot (`bridge.h` lines 228 to 234 and 372);
  OpenBSD does not; neither driver uses it.

## Open

See [questions/README.md](../../questions/README.md) for the PROMs that reach the chip through a run-time window. What the XBridge buffer match and buffer
performance registers at `0x300` to `0x5f8` count is also unknown. The response buffer field layout is settled above ("Response buffer fields").

## Used by

- [Byte order: swap bits, Appendix A, DMA placement](byte-order.md)
- [Routing, interrupts, reset pins and firmware expectations](routing-and-diagnostics.md)
- [Bridge and XBridge: the PCI windows and swap controls IRIX drives](../../software/kernel/bridge-pci-driver-windows.md)
- [Routines of the IP27 kernel that serve the Bridge family](../../software/kernel/ip27/bridge-routines.md)
- [Bridge-family accessors and attach routines of the IP30 kernel](../../software/kernel/ip30/bridge-routines.md)

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register inventory](README.md#register-inventory) (census), [registers.md](registers.md#registers), and the held Bridge specification rev 4.0 address map ([bridge-asic-specification-rev4.0.registers.md](../../references/documents/specs/bridge-asic-specification-rev4.0.registers.md#register-address-map-table-6-pdf-pages-3032-printed-1618), printed pp. 16-18). |
| reset values | Bridge: the held specification rev 4.0 prints a per-field reset value for most registers ([control register](../../references/documents/specs/bridge-asic-specification-rev4.0.registers.md#bridge-control-register-table-11-pdf-pages-3537-printed-2123), printed pp. 21-23; [status](../../references/documents/specs/bridge-asic-specification-rev4.0.registers.md#bridge-status-register-table-8-pdf-page-34-printed-20)); the transcription marks them UNVERIFIED because only one source (the page image) records them, so this page rates them as what the specification prints (established as a reading of one document, never a hardware read). Software never reads a reset value ([Reset expectations](README.md#reset-expectations)); the XBridge revision A values are on [the family page](family.md#xbridge-register-deltas-resets-and-dma-behaviour-rev-05-revision-a). |
| bring-up sequence | [Established sequences](README.md#software-expectation-sequences) (what IRIX writes at attach, established) and [PROM expectations](routing-and-diagnostics.md#what-the-firmware-diagnostic-expects-ip27-prom-bridge_sanity). |
| interrupts | [Interrupts](routing-and-diagnostics.md#interrupts) (pin mapping, status, enable, destination) and [interrupt delivery as Crosstalk writes](family.md#interrupt-delivery-as-crosstalk-writes). |
| DMA and descriptor formats | [How IRIX picks a DMA translation](README.md#how-irix-6523-picks-a-dma-translation), [translation entries](routing-and-diagnostics.md#translation-entries), [DMA address formation](routing-and-diagnostics.md#dma-address-formation-as-the-prom-and-irix-see-it) and [DMA windows](family.md#dma-windows). |
| byte order | [The five controls](byte-order.md#the-five-controls), [what the Appendix A tables say](byte-order.md#what-the-appendix-a-tables-say-bridge-specification-rev-40-printed-pp-131-to-148) and [where DMA bytes land](byte-order.md#where-dma-bytes-land-the-part-appendix-a-does-not-state). |
| error behaviour | [Error command word](routing-and-diagnostics.md#error-command-word-offsets-0x40-and-0x58) and the specification's [INT_STATUS error bits](../../references/documents/specs/bridge-asic-specification-rev4.0.registers.md#int_status-register-table-30-pdf-pages-4850-printed-3436) (printed pp. 34-36); [interrupts](routing-and-diagnostics.md#interrupts) for how they reach the host. |
| timing and ordering | [Target flush register](../../references/documents/specs/bridge-asic-specification-rev4.0.registers.md#bridge-target-flush-register-pdf-page-39-printed-25) (a read returns 0 once earlier transfers have completed), [arbitration priority](../../references/documents/specs/bridge-asic-specification-rev4.0.registers.md#arbitration-priority-register-table-23-pdf-page-44-printed-30) and [PCI/GIO time-out](../../references/documents/specs/bridge-asic-specification-rev4.0.registers.md#pcigio-time-out-register-table-25-pdf-pages-4546-printed-3132). |
| revision differences | [Differences in one place](family.md#differences-in-one-place), [how software tells them apart](family.md#how-software-tells-them-apart) and [what identifies the chip](README.md#what-identifies-the-chip-and-what-irix-does-with-the-answer). |
| software expectations | [Against the public drivers](README.md#against-the-public-drivers), [the PROM diagnostic](routing-and-diagnostics.md#what-the-firmware-diagnostic-expects-ip27-prom-bridge_sanity) and [what each piece of software programs](byte-order.md#what-each-piece-of-software-programs). |
| pixel formats and arithmetic | Not applicable: Bridge and XBridge move PCI and widget transactions and carry no pixel data or pixel arithmetic. |
| algorithms | [How IRIX picks a DMA translation](README.md#how-irix-6523-picks-a-dma-translation) and the specification's [arbitration priority register](../../references/documents/specs/bridge-asic-specification-rev4.0.registers.md#arbitration-priority-register-table-23-pdf-page-44-printed-30) (request wait and high/low priority rings). |
| errata and driver workarounds | [Revision-gated differences](family.md#differences-in-one-place) (for example the unusable PCI I/O window below revision 4) and [against the public drivers](README.md#against-the-public-drivers); no vendor errata sheet for Bridge or XBridge is held. |
| board wiring | [Which widget a Bridge targets](routing-and-diagnostics.md#which-widget-a-bridge-targets-for-dma-and-interrupts), [reset pins](routing-and-diagnostics.md#control-register-reset-pins-bits-2724) and [the one-wire NIC pin](routing-and-diagnostics.md#one-wire-nic-pin-offset-0xb0). |

Checklist: complete

## Cold read

Last read at 1831d0057cd3 on 2026-12-24: 23 gaps fixed, 14 hardware-only, 14 model approximations listed below.

- Error address, error command word, interrupt destination and host error registers reset to 0; the Bridge model never writes the error address or command registers, though this page infers an invalid address is captured.
- Device window base resets to 0, 2, then 4 to 9; the specification gives no value.
- A read of an empty slot fails with a bus error and an unclaimed write completes; the hardware response is unknown.
- After a failed first word of a doubleword read the second PCI cycle is not issued.
- Swap-clear DMA in a 64-bit slot reverses each aligned doubleword; the hardware placement is unresolved.
- Enabling an already-asserted pin sends an interrupt packet.
- The PCI reset output bits are stored and reset no device, contrary to their specified effect.
- A read of an undefined register returns all ones; a zero store to `0x19c` completes with no error.
- Unfitted external SSRAM completes accesses and reads all ones.
- A 64-bit read of an internal translation entry fails, although `pcireg_int_ate_get` issues one.
- The Origin 200 Bridge answers at widget 0 and widgets 2 to 15.
- XBridge: only the first 512 translation entries map pages; PCI bit 29 and entry bit 5 each request swap, and bit 29 leaves the index.
- XBridge: interrupt enable keeps bits 8 and 16, which the revision A table reserves; a force write to a disabled pin sends nothing.
- XBridge: a head with a board part answers on its own `0xb0`, which revision A leaves inert.
