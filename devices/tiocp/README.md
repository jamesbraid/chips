# TIOCP

Also known as / searched as: TIOCP, TIO-CP, TIO PCI-X bridge, `tiocp.h`, `struct tiocp`, `TIO_CP_` register names, part 0xe000 and 0xe010, Altix 4700 PCI-X bridge, SGI PCI-X host bridge behind a TIO.

Mode: **no-spec** (see [references/documents/specs.md](../../references/documents/specs.md)).

PCI-X bridge of a later system family (the Altix-class SN2 generation, whose crossbar chip is the TIO). The Altix SN2 PROMs carry TIOCP routines (the attach, the error handler and the widget-to-bus routine, read on [the PROM attach page](prom-attach.md)), so it is an SN2 chip; which model has one is open. Nothing in the IRIX 6.5.30 builds read here drives it.

**Register contract for a SAS or IOC disk behind a TIOCP (PCI-X bridge, `0xe000`/`0xe010`, Altix 4700 IA blade, Prism deskside if its buses are TIOCP):** the ordered checklist the SHub 2 PROM and Linux need is [section 3 of the storage contract](storage-contract.md#3-minimal-ordered-checklist-for-a-tiocp-model-that-a-prom-and-linux-boot-of-a-sas-disk-needs): identity word, register storage list, translation RAMs, four type-0 configuration windows at `0x21000 + 0x1000 * s`, PCI mode (`+0x8` bit 33 clear), memory space through a TIO big window, DMA decode, interrupts, flush reads of 0. What the PROM does at attach, with the bus record it builds, is [prom-attach.md](prom-attach.md); the SHub 1 (Prism) PROM's attach order is in [TIOCA against TIOCP](../tioca/storage-attach-order.md).

Status: [registers.md](registers.md) holds the 43 census registers and [registers-extra.md](registers-extra.md) the 35 registers and 12 constants the Linux header adds. The census of the shared Bridge-family accessors lists the offsets those accessors reach
when the chip type is 3 or the part number is `0xe000` or `0xe010`: the `tiocp` rows of
[../pic/census/census.tsv](../pic/census/census.tsv) (43 offsets, 163 access sites). The tool config
[`tools/configs/tiocp.json`](../../tools/configs/tiocp.json) is the older stub and runs no census of its own; the header
[`generated/c/tiocp.h`](../../generated/c/tiocp.h) is generated from those same rows.
In the title of registers.md, "Origin 3000 family Bridge driver" names the binary the offsets were read from (the IP35 `pcibr.o`,
[coverage](coverage.md)), not a machine that holds a TIOCP. The register at `+0xd8` is `pci_bus_addr_addr` there; the `pci_err_upper`
note in registers-extra.md calls it `pci_bus_addr`.

No QEMU model exists: at `sgi-origami` `d21ddde88792` the TIO manual page (`docs/system/ia64/tio.rst`, "Model limits") says the TIOCP has none.

## What the binaries say about the TIO and TIOCP (established)

- **No TIO code.** The names `tio_init_xswitch_widgets` and `Tio_brick_map_widget` occur in `kernel.o` of the IP35 boot
  set, but only in its debug name tables. The object has no text symbol with either name, no call to either and no
  relocation against either: the routines were compiled out of this build or belong to a kernel for another platform. A
  search of every IP27 and IP35 object, member and firmware image for the strings `tio_`, `Tio_`, `TIO_` and `tiocp`
  finds `tiocp.h` as a header name in the debug line tables of `kernel.o`, `pcibr.o`, `pciio_ppb.o` and `xbridge.o` in
  both builds, and of `pic.o` and the USB driver in the IP35 build (the IP27 set has `usrpci.o` in the same position). The header is named as an included file; its contents are not in the binaries.
- **The software enumeration names it.** The debug type information of `space.o` (a member of `os.a` in both the IP27 and
  IP35 boot sets) defines an enumeration `pciio_asic_type_e` with the values UNKNOWN 0, MACE 1, BRIDGE 2, XBRIDGE 3, PIC 4
  and TIOCP 5. This is the PCI I/O layer's own numbering, not the halfword at record +114 that the accessors test (0 to 3),
  so the two must not be conflated. The IP27 build carries the same enumeration, so the name is evidence that a driver could
  be written for the chip, not that the machine has one.
- **TIOCP in the shared accessors.** The `pcireg_*` routines of `pcibr.o` branch on the halfword at record +114 (3 selects the
  fourth chip) and, for a raw pointer, on part `0xe000` or `0xe010` with manufacturer id 36. Every such branch uses the
  same 64-bit layout as PIC. The census differs from the PIC rows in one register: `+0x48`
  (`pcireg_llp_cfg_get`) is reached only on the PIC path; `pcireg_llp_cfg_set` was not read. In `pcireg_llp_cfg_get`
  (`pcibr.o` `0x10bb4`, read in full) a record with chip type 3 branches to a `panic` call (at `0x10d18`), and so does a
  raw pointer whose part number is `0xe000` or `0xe010` with manufacturer 36. The IP35 object's message for that panic reads
  "pcireg_llp_cfg_get(): undefined register" (string in `.rodata`, reached through the object's small-data pointer; the other
  panic in the routine says "unknown bridgetype"), so `+0x48` is undefined for the chip, as the Linux header's padding says.

## Against the public Linux ia64 header (reported after the reading above)

The Linux ia64 SN code of the 2.6.33 era carries a `struct tiocp` (`arch/ia64/include/asm/sn/tiocp.h`). All 41 census
offsets that fall below `+0x10000` and the `+0x10000` translation RAM sit at the same offsets there, with the same
register meanings the accessor names give (agree; two software readings meeting, so inferred, not a measurement). Two
differences, both read in full in the IRIX accessors and independent of the header: `+0x48` does not exist (the shared
accessor panics with "undefined register", the header leaves padding), and the `+0x80000` external translation RAM does
not exist (`pcireg_ext_ate_get` panics with "not a BRIDGE ASIC" for chip type 3 and for parts `0xe000` and `0xe010`; the
census row at `+0x80000` credits the Bridge-only read path to the TIOCP variant and is a scanner artifact). The grading,
the Linux-only facts (54-bit interrupt address, command type in DMA address bits 61:60, the PV907516 flush erratum) and
the tests that would settle the rest are in [devices/tiocp/coverage.md](coverage.md).

## Against SGI's Altix Linux code (linux-5.3 pin 4d856f72c10e)

The PIC page records the provider and its checks ([../pic/README.md](../pic/README.md)); this section is the TIOCP half. Under the evidence rule
for the Altix generation, SGI's own header and provider define names and layouts, so each name below is **established** as a software definition (the
IRIX accessor names the census carries stay inferred; the two readings agree on every offset, which the coverage page tabulates). Files read in full:
`tiocp.h`, `pcibr_provider.h`, `pcibus_provider_defs.h`, `pcibr_reg.c`, `pcibr_dma.c`, `pcibr_ate.c`, `pcibr_provider.c`.

**Names.** The census registers map to the same SGI names as the PIC's, with a `cp_` prefix in place of `p_wid_` or `p_`: `+0x0` `cp_id`,
`+0x18` `cp_err_lower`, `+0x20` `cp_control` (the census name `ssram_size` came from the accessor that sets the SSRAM size field of it), `+0x28`
`cp_req_timeout`, `+0x38` `cp_intr_lower`, `+0x40` `cp_err_cmdword`, `+0x50` `cp_tflush`, `+0x58` `cp_aux_err`, `+0x60` `cp_resp_upper`, `+0x68`
`cp_resp_lower`, `+0x78` `cp_addr_lkerr`, `+0x80` `cp_dir_map`, `+0x90` `cp_map_fault`, `+0xa0` `cp_arb`, `+0xb0` `cp_ate_parity_err`, `+0xc0`
`cp_bus_timeout`, `+0xc8` `cp_pci_cfg`, `+0xd8` `cp_pci_err_lower`, the interrupt block `+0x100` to `+0x1f8`
(`cp_int_status`, `_enable`, `_rst_stat`, `_mode`, `_device`, `_host_err`, `cp_int_addr[8]`, `cp_err_int_view`, `cp_mult_int`, `cp_force_always[8]`, `cp_force_pin[8]`),
`cp_device[4]`, `cp_wr_req_buf[4]` (`+0x240`), `cp_rrb_map[2]`, `cp_resp_status`, `cp_resp_clear`, the PCI-X block `+0x600` to `+0x630`, and `cp_int_ate_ram[1024]` at `+0x10000`.
The PIC's `+0x48` link-layer register has no TIOCP counterpart (the header leaves padding). The full table of the shared names is on the [PIC page](../pic/README.md).

**Registers the header adds** (extra unit `tiocp_extra`, all unreached by IRIX): the upper halves of the widget error, interrupt and PCI error addresses, widget status,
test pin control, the buffer address match pairs, the performance monitor blocks, `cp_pcix_timeout`, the **debug control registers at `+0x700` to `+0x730`** (TIOCP only), the PCI-X
read and write buffers, the manual-parity translation copy at `+0x14000`, the **write request RAM** (`+0x18000`, three banks) and the **read response RAM** (`+0x1c000`, three banks).
The PIC has the write request RAM too, at the same offsets, and no read response RAM or debug registers.
The "no code read reaches it" that [registers-extra.md](registers-extra.md) gives for the three write-request banks holds for the IRIX and Linux code only: the SHub 2 PROM writes zero to all of
them at attach ([attach page](prom-attach.md#tiocp_attach-0xff569f40-established), step 5).

**What the provider adds** (S = SGI Linux v5.3; the PIC differences are in the PIC section):

- **Window layout differs from the PIC.** Seven type-0 configuration windows from `+0x21000` (the first window below is the unused host device),
  device I/O windows from `+0x200000` and the same again with flush from `+0xa00000`. The Linux header gives six 1 MiB spaces from `+0x200000` and puts device n on space 2n for n below 2 and n + 2 otherwise (`cp_devio(n)` in `tiocp.h`), so devices 0 and 1 start at `+0x200000` and `+0x400000` with 2 MiB each and devices 2 and 3 at `+0x600000` and `+0x700000` with 1 MiB each. The SHub 2 PROM uses the same four windows ([the windows](prom-attach.md#the-windows-established-pcibr_addr_pci_to_xio-0xff555600-and-the-register-helpers)), but puts device 3 on the shared memory window, and its record maps window 3 (`+0x700000`) to PCI `0..0xfffff`. Both are software expectations (**established**); the decode in silicon is unmeasured.
  The PIC has eight configuration windows from `+0x20000` and no device I/O windows.
- **DMA addresses.** A 64-bit direct address carries a command type in bits 61:60 (1 memory, 3 message-signalled interrupt) where the PIC carries a
  target widget in bits 63:60. The DMA view of memory is `PHYS_TO_TIODMA`, not the PIC's.
- **Translation entries.** Bit 1 is programmed-I/O (the PIC's coherent bit). For a message-signalled mapping the kernel sets both bit 2 and bit 1. No target widget field.
- **Interrupt address field is 54 bits** (mask `0x003fffffffffffff`) against the PIC's 48.
- **Read ordering (erratum PV907516).** Instead of forcing an interrupt and waiting, S reads the per-device write-request flush register `cp_wr_req_buf[slot - 1]`, which "ensures the data has entered the
  coherence domain, unlike the PIC's". On a TIO whose identification revision is 1 the kernel does not read it and returns without ordering at all (the kernel's choice; what the hardware does on revision 1 is unknown).
- **No part number.** The v5.3 headers define part numbers for the TIOCA (`0xe020`) and TIOCE (`0xce00`) but none for the TIOCP, so `0xe000` and `0xe010` as TIOCP rest on the IRIX accessors and the SAL 5.04 bridge classifier (see [Which product carries a TIOCP](#which-product-carries-a-tiocp)); the silicon's part field is not measured.

## Field layouts, reads and reset (SGI Linux v5.3 provider; PROM names)

Bit layouts are in the extra unit's words ([registers-extra.md](registers-extra.md), 35 registers and 12 constants besides the census registers in [registers.md](registers.md)): the translation entry flags, the 64-bit direct DMA address
attributes (command type in 61:60), the swap bit of a 32-bit mapped address, the control register's page-size bit (21), the device register's
swap-direction bit (19), the widget identification split, the per-pin interrupt bits and the 54-bit interrupt destination field. All
**established** as software definitions, and only for the bits the provider touches. The header gives no field layout for any other register, so
the rest of every register is **unknown**. The PIC page's layouts are a sibling's and fill nothing here.

- **Reads with an expected value (established, driver expectations).** The target flush register (`+0x50`) must read zero; the provider panics on
  any other value after every translation-entry update, as its way of waiting for the stores to complete. The per-device write request flush
  register (`+0x240` and up) is documented as reading zero; its value is discarded, the read itself is the effect.
- **Errors (established for the software side; unknown for the bridge).** Linux requests the shared bridge-error vector `0x33`; its handler makes one firmware call (`SN_SAL_IOIF_ERROR_INTERRUPT`) with the persistent segment and bus numbers and panics on a negative result. The SHub 2 firmware's own handler reads `cp_int_status` (`+0x100`) and reports bits 8 to 63 by name, for example PCI-to-Crosstalk read request timeout, PCI retry count exhausted, device-select timeout and parity errors ([PROM error path](prom-attach.md#the-error-path-in-1054-established)). So a model learns of a PCI-X or crossbar error through `cp_int_status` and the error interrupt. What the bridge does to the failing transaction (the data a failed read returns, whether a write is dropped, which of the capture registers `cp_err_lower`, `cp_err_cmdword`, `cp_pci_err_lower` and `cp_aux_err` it fills) is **unknown**: neither the header nor the firmware strings say, and a TIOCP register specification or the 5.04 firmware's error decoder, which formats those registers, would settle it.
- **Names.** The ATE `pio` name is the v5.3 header's (its comment marks `PCI32_ATE_PIO` TIOCP ASIC ONLY); the PIC page calls the same bit coherent. The code does not expand `bar`.
- **Reset values: unknown for every register.** No source read states one. The provider writes the interrupt address, enable and force
  registers and the control page-size bit at attach, which shows nothing about reset state.
- **Field names exist in a shipped binary, positions not read.** The SAL runtime in the 4.43 and 5.04 PROM images carries a TIOCP attach routine
  and a register and field name pool with a `TIO_CP_` prefix (about 180 names; established as strings, 4.43 and 5.04 images checked). It names fields
  the Linux header does not: in the control register `NS`, `RO`, `BUS_NUM`, `DEV_NUM`, `FUN_NUM`, three parity enables, `RST_PIN_N`, `MEM_SWAP`,
  `PAGE_SIZE`, `CRED_LIMIT` and `SYS_END`; in each device register `EN_ERROR_LOCK`, `EN_PAGE_CHK`, `FORCE_PCI_PAR`, `EN_VIRTUAL`, `DIR_WRT_GEN`,
  `DEV_SIZE`, `REAL_TIME`, `SWAP_DIRECT`, `PREFETCH`, `PRECISE`, `BARRIER`, `CTALK_ARB`, `DEV_SWAP`, `DEV_IO_MEM` and `DEV_OFF`; and a
  status register with `TX_REQ_CREDIT_CNT`, `TX_RSP_CREDIT_CNT`, `PCI_X_SPEED`, `PCI_X_ACTIVE`, `RX_REQ_CREDIT_CNT`. The names confirm the
  Linux bits (page size, swap direction, prefetch, precise, barrier). The 4.43 image and the 5.04 image (the SHub 1 `shub1snprom.bin` of snprom 10.54, sha256 `51ccf9ad...`) each hold 178 distinct names starting `TIO_CP_` and 189 starting `TIO_CP`; the other 11 belong to other register families (`TIO_CPU_ACCESS`, `TIO_CPU_PERM`, `TIO_CP0`, `TIO_CP1`). The grouping of field names under registers follows pool order. Where each field sits is **unknown**. The pool is plain NUL-separated text at image offset `0x21a576` (address `0xffc1a576`) in the 5.04
  image, where the first `TIO_CP` string is `TIO_CPU_PERM0` (the first `TIO_CP_` name is at `0x21f628`), with each register name followed by its field names in order and no width, shift or other byte between them; no static pointer to the
  name pool was found in the image, so the decoder tables are built by code that was not read. Route: read the error decoder that formats
  `TIO_CP_CONTROL` and `TIO_CP_DEVICE_0` (Ghidra export of the 5.04 image; a function-finding pass is needed because the analysis did not
  create the TIOCP attach routine).

## Revision 1 and the flush read

Read in full from `sn_dma_flush` in `pcibr_dma.c` (v5.3; the same test is in v2.6.14, v2.6.18 and v2.6.33; the 2.6.33-era files were not available to a second reading, so that match rests on one reading).

- The routine runs after a programmed-I/O read to a device behind a bridge. For a TIO node (odd NASID) it reads the **TIO's own** node
  identification register (`node_id`, node offset `0x90060e80` in the TIO's local block, reached through the TIO MMR accessor; [TIO registers](../tio/registers.md)), not the bridge's `+0x0`. The load is 64 bits wide and the kernel keeps the low 32, so revision is bits 31:28 of that word, and **returns at once when the revision is 1**. On any other
  revision it reads the per-device write request flush register for the device's slot (`slot - 1`). On a SHub node (PIC) it uses the forced-interrupt
  loop instead.
- So on revision 1 the kernel gives the programmed-I/O read no ordering against earlier DMA at all. The kernel's comment calls it a bring-up
  workaround and the header comment says not to write the register; the code skips a read. **Established** as the kernel's behaviour.
- What the hardware does on revision 1 when the register is read (hang, wrong data, no ordering) is **unknown**; no source says. Settling it
  needs the erratum text or a revision-1 board; neither is held.

## Which product carries a TIOCP

- **Part numbers (established).** The 5.04 PROM's bridge classifier (Ghidra, `0xffab3f40`, read in full) reads the
  32-bit identification word, requires manufacturer 36 in bits 11:1, and returns bridge type 2 for parts `0xd102` and `0xd112` and **type 3 for parts
  `0xe000` and `0xe010`**. Linux numbers the PIC 2 and the TIOCP 3 and says its values "must agree with what prom thinks they are". With the IRIX
  accessors that makes `0xe000` and `0xe010` the TIOCP in every shipped reader. That the silicon part field holds those numbers is still no measurement.
  (`0xd112` is the second PIC head, not the TIOCP.)
- **Boards (unknown; weak inference only).** The PROM routine `tiocp_widget_to_bus` (Ghidra, `0xffb47210`, read in full) maps a TIO widget to a bus number from the
  I/O board value of the widget's record (its error text calls it the ioboard): values 123, 102 and 108 take the base number and **every other value** adds twice the slab. In the PROM's
  brick-name table 102 is the Opus TIO brick and 108 is on-board I/O; 123 is not in that table (which table value the routine reads is inferred from the matching numbers).
  The routine accepts all board values, so it does not show that a TIOCP sits only on those boards, and the page makes no claim about IX- or PX-bricks. No guide read names the
  product, so the board and Altix model lists stay **unknown**. `tiocp_attach` (`0xff569f40` in the SHub 2 PROM) is read on [the PROM attach page](prom-attach.md#tiocp_attach-0xff569f40-established); its slot table is keyed by board type and names no product.

## Posted writes and DMA completion

The SGI driver guides' rules (PIO writes are posted, a PIO read does not flush posted DMA, only an interrupt does) are written for the SHub plus PCI-X bridge subsystem as a whole ([SHub page](../shub/README.md#posted-writes-dma-completion-error-reporting-and-byte-order-published-driver-guides)); they name no bridge. For a TIOCP the kernel uses the same write barrier, but replaces the PIC's forced-interrupt flush with a read of the per-device write-request flush register ([Revision 1](#revision-1-and-the-flush-read)). That the TIOCP posts writes and DMA the way the guides describe is inferred from that use; the PIC's own forced-interrupt rules do not carry over, and the TIOCP's ordering on revision 1 is unknown.

## Open

- Which Altix model carries a TIOCP. The Altix PROM handles one (its widget-to-bus routine is read; boards stay unknown); IRIX does not. SGI's Linux 5.3 platform tree names no product for the
  TIOCP (every `tiocp` hit under `arch/ia64/sn` is code; searched 2026-12-17). A published hardware
  overview of the Altix-class generation would name the models ([question](../../questions/altix-io-sn2-cross-check.md#pic-versus-tio-by-product)).
- The `+0x14000` manual-parity translation RAM and the `+0x1c000` read-response RAM exist only in the public header.
  No IRIX accessor reaches them, and the attach page records no PROM access to them. The `+0x18000` write-request
  banks are not an IRIX accessor either, but the SHub 2 PROM zeroes them at attach ([attach page](prom-attach.md), step 5).
  All are named registers of the extra unit.

## Interrupt pins

INTA and INTC of device *d* reach bridge pin *d* - 1, INTB and INTD pin *d* + 3 (inferred). This is the PROM's rule for
the PIC; the QEMU `sgi-origami` commit edf2a896d406 reports that the wiring of the two chips of the base I/O blade in
SGI's scan netlist agrees. The netlist reading was not repeated here.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers outside the census](registers-extra.md#registers), the shared Bridge-family offsets in the [PIC census](../pic/census/census.tsv) and [field layouts](README.md#field-layouts-reads-and-reset-sgi-linux-v53-provider-prom-names) |
| reset values | Unknown: no source states a reset value for any register; would be settled by a TIOCP specification (none held, Library search 2026-12-13 finds only the Linux headers) or a read of an unwritten register on real hardware (needs the owner's approval) |
| bring-up sequence | [PROM attach](prom-attach.md#tiocp_attach-0xff569f40-established) and [the ordered checklist for a disk controller behind it](storage-contract.md#3-minimal-ordered-checklist-for-a-tiocp-model-that-a-prom-and-linux-boot-of-a-sas-disk-needs) |
| interrupts | [Interrupt word layouts](registers-extra.md#word-int_pin_bits), [TIO interrupt allocation](../tio/README.md#interrupts-established-unless-marked) and [the PROM error path](prom-attach.md#the-error-path-in-1054-established) |
| DMA and descriptor formats | [Translation entry layout](registers-extra.md#word-ate), [64-bit direct DMA address](registers-extra.md#word-pci64_dma_addr) and [32-bit mapped address](registers-extra.md#word-pci32_mapped_addr) |
| byte order | [Field layouts](README.md#field-layouts-reads-and-reset-sgi-linux-v53-provider-prom-names): swap bit of the mapped address, device swap-direction bit; which swaps the PROM sets is in [PROM attach](prom-attach.md#tiocp_attach-0xff569f40-established) |
| error behaviour | [Errors](README.md#field-layouts-reads-and-reset-sgi-linux-v53-provider-prom-names) (what Linux and the firmware do; what the bridge does to a failing transaction is unknown), [PROM error path](prom-attach.md#the-error-path-in-1054-established) and [reads with an expected value](README.md#field-layouts-reads-and-reset-sgi-linux-v53-provider-prom-names) (target flush must read zero) |
| timing and ordering | [Revision 1 and the flush read](README.md#revision-1-and-the-flush-read) and [posted writes and DMA completion for a TIOCP](README.md#posted-writes-and-dma-completion) |
| revision differences | [Where the shared code says the TIOCP differs from the PIC](coverage.md#two-places-where-the-shared-code-says-the-tiocp-differs-from-pic-both-software-expectation) and [revision 1](README.md#revision-1-and-the-flush-read) |
| software expectations | [Storage contract: SHub 2 PROM and Linux](storage-contract.md#2-linux) and [what a model must return to the PROM](prom-attach.md#what-a-model-must-return) |
| pixel formats and arithmetic | Not applicable: the bridge moves PCI-X cycles as bytes and has no pixel interpretation |
| algorithms | [Window and address conversion the PROM uses](prom-attach.md#the-windows-established-pcibr_addr_pci_to_xio-0xff555600-and-the-register-helpers) |
| errata and driver workarounds | [Revision 1 and the flush read](README.md#revision-1-and-the-flush-read) (erratum PV907516) |
| board wiring | Unknown: which slot, bus and interrupt pin of each board that carries a TIOCP goes to which bridge pin is not in any held source (user guides 007-4823-003, 007-4660-002, 007-4579-001 and 007-4857-003 contain no mention of a TIO or TIOCP, pdftotext search 2026-12-13); would be settled by a board schematic or a hinv and klconfig capture of an Altix 4700 IO blade |

Checklist: complete

## Cold read

Last read at 2968f71f4f19 on 2026-12-24: 5 gaps fixed, 7 hardware-only, 0 model approximations listed below.

## SGI's IST register table

SGI's IST 3.24 disc carries a register table for the TIO, design revision 01, pinned by path in the root as
`ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/tio_01_mmrs.pm`. It gives names, addresses, fields and a reset column, but no
access direction and no width (widths are the widest aligned access that holds the fields). It is SGI's own design data, so what it
adds is rated established; where the shipped part's Linux header differs, the header is kept and the register's notes say so.
Its reset column is zero in all 13087 fields, including the part numbers of the identification registers that are
hard-wired to a nonzero value, so no reset value was taken from it.

The table shows the bridge as part of the TIO: the same 178-register block twice, at node offsets 0 and `0x1000_0000`
(`CORELET_STRIDE`), with identical fields. Both copies compare complete against this page's two units: 178 registers each, no
address, field or reset difference. The census unit is generated from binaries and takes no table data, so the field layouts
of its registers are words in the extra unit, and the compare tool lists 76 registers as having no fields: those, and the
registers that are a single full-width value. The table has no register at `+0x48` or `+0x80000`, which agrees with the reading
above that neither exists on this bridge.
