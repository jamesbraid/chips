# TIO

Also known as / searched as: TIO, Altix I/O ASIC, Prism TIO, TIO node, ionode, SN2 I/O node, `tio.h`, `TIO_` registers, coretalk, corelet, chiplet, ICE and LB blocks, odd NASID.

Mode: **no-spec**. No TIO programmer's reference or silicon capture is held; SGI's design register table is (see [the IST table](#sgis-ist-register-table)). The sources are SGI's
own Linux platform code for the Altix (linux-5.3 pin 4d856f72c10e, the last release that carries it) and the SHub 1 and
SHub 2 system PROM images, whose readings are software expectations of those images. For this
generation that code ranks as the vendor's software source: a fact it defines is **established**, as a software
definition, never as a measurement. Anything it only implies is **inferred**; anything it does not say is **unknown**.
Registers: [registers.md](registers.md) (the node's own registers: those the Linux code and the SHub 1 firmware name, and the rest from the IST table; `rtc` is described in [rtc.md](rtc.md)). What the SHub 2 firmware does to a TIO, with the rows a model
must answer, is in [prom-access.md](prom-access.md); the SHub 1 firmware (Prism) is in [prom-access-shub1.md](prom-access-shub1.md), and its system-controller word link at `0x9003_8000` in [word-link-shub1.md](word-link-shub1.md).

Quick answers about how the Prism PROM attaches, numbers, counts and drives a TIO (names such as "No TIO lboard", the free-running counter, the `0xd000_2010` fence, the `0x5003_15xx` block) are at the top of [the SHub 1 firmware page](prom-access-shub1.md#quick-answers-how-the-prism-prom-finds-and-drives-a-tio).

## What the chip is

- **A NUMAlink node that hosts widgets, not a CPU node (established).** The kernel gives a TIO its own NASID with the low
  bit set (`IS_TIO_NASID`); SHubs have even NASIDs. The architecture header counts "C-brick, M-bricks and TIOs" as the
  nodes of the NUMAlink fabric, and the hardware-performance interface lists a TIO as an "ionode" next to the
  compute nodes. The kernel's per-node data for a TIO is hub-device data only (widgets, an error interrupt), which suggests no CPUs or memory (inferred).
- **It exposes up to four widgets (established).** The small-window address field is two bits wide (256 MiB each), so widget
  0 to 3. Behind them the code knows four kinds of bridge, told apart by the type the firmware reports and by the widget
  part number: [TIOCP](../tiocp/README.md) (PCI-X), [TIOCA](../tioca/README.md) (AGP), [TIOCE](../tioce/README.md)
  (PCI Express) and the FPGA port [TIOCX](../tiocx/README.md) (widget 3).
- **Its own identity word (established).** Both firmware builds read the TIO's chip identity first and take part `0x4422` (bits 27:12) as a TIO: the SHub 1 PROM at global-window offset `0x1_0000_0000`, the SHub 2 PROM at the local-block offset `0x8000_0000` with the chiplet bit set ([SHub 1](prom-access-shub1.md#1-identity-and-tio_node_id-established), [SHub 2](prom-access.md#tio-class-in-the-prom-established)). `node_id` (`0x9006_0e80`) also reads `0x4422` there on a real Prism (inferred; [readings](#read-on-a-real-prism)).
- **Which products carry one.** Established by SGI manuals: the first-generation RASC brick has a TIO with two PCI-X buses, an AGP-8X bus and the FPGA port ([RASC](../../platforms/sn2/rasc.md#packaging-established-guide)), and the Altix 450 and 4700 RASC blade has two TIOs. The Silicon Graphics Prism is a TIOCA system: the SHub 1 firmware that boots it attaches a TIO and a TIOCA ([Prism](../../platforms/sn2/prism.md#quick-answers-prism-xg2n-tio-tioca)). Inferred: the Altix 4700 and 450 PCIe expansion blades carry a TIOCE, because the firmware accepts no TIOCP for that board type ([I/O chain](../../platforms/sn2/altix-4700-io-chain.md)). Unknown: which Altix 350, 330 and 3000-series boards use a TIO rather than a PIC; the [open question](../../questions/altix-io-sn2-cross-check.md#pic-versus-tio-by-product) lists the manuals not yet read.
  The PIC is the bridge the same provider drives when the node is a SHub, see [../pic/README.md](../pic/README.md).

## How the CPU reaches a TIO (established, address macros; the SHub half is the SHub page's)

- A TIO address is the NASID in the NASID field, then a two-bit chiplet field, then a node offset whose top bit must be
  set. The header's comment gives chiplet 0 as `LB` ("TIO MMR access") and 1 as `ICE` ("coretalk space access"). The NASID
  field's position and width are read from firmware at boot (the address-space field sits two bits below).
- MMRs are reached by `REMOTE_HUB_L`/`_S`, which on a SHub2 system sets the low bit of the chiplet field (`1 << (nasid shift - 2)`)
  for every TIO MMR address (`TIO_IOSPACE_ADDR`), and on a SHub1 system uses the global MMR window. Widget space is reached with no chiplet bit
  set. So the code puts MMRs in chiplet 1 and widgets in chiplet 0, **the opposite of the comment**: [question](../../questions/altix-io-sn2-cross-check.md#tio-chiplet-field).
- **Small windows** (256 MiB, widget number in address bits 29:28 of the node offset) give each widget its configuration and
  register space; every widget has its **widget identification word** at window offset 0 (revision 31:28, part 27:12, manufacturer 11:1, the Crosstalk widget layout,
  the same layout as the PIC). The FPGA-port driver reads widget 3's this way. The TIO's own word, `node_id` in the local block, is a different register in the same layout (below).
- **Big windows** (1 GiB, window number in address bits 32:30) are translated onto a widget by eight translation-table
  entries (`itte` register). The PROM writes them and the kernel never does: the SHub 1 PROM serves window w (1 to 7) from entry w - 1 and the
  high window (offset bit 33 and above) from entry 7, allocating windows top down, so a TIOCA's first 1 GiB of PCI memory lands in window 7
  ([how the PROM maps the TIOCA](#how-the-shub-1-prom-allocates-big-windows-established-for-the-prom)). The kernel only reads a firmware copy of
  these entries (to find the widget of an address in the read-ordering flush).
- **DMA direction.** A TIOCP, TIOCA or TIOCE device addresses memory with a view whose NASID sits in bits 53:40. On a SHub1 system the node
  offset follows directly; on a SHub2 system the two bank-select bits above the bank offset are moved to bits 37:36
  (`PHYS_TO_TIODMA`). A PIC uses a different view (`PHYS_TO_DMA`). Chiplet id 0 is used for memory.

## Discovery and ownership (established)

- The kernel does not scan a TIO. Firmware describes every node, widget and bus: the kernel passes each node's hub-device
  record to a firmware call (`SN_SAL_IOIF_GET_HUBDEV_INFO`), which fills a table of up to sixteen widget identities (part, revision, manufacturer),
  the node's peer NASID ("dual-porting peer"), and the largest PCI segment and bus numbers. Each PCI bus then comes from a second firmware
  call (`SN_SAL_IOIF_GET_PCIBUS_INFO`) carrying a bus record: bridge type, widget number, persistent bus and segment numbers, the legacy
  I/O and memory window addresses and the widget base. A provider is chosen from the bridge type. Interrupt vectors and the device read-ordering
  records also come from firmware. So these come from firmware answers, not from a register walk.
- The PROM itself finds each bridge by its widget identification word, a TIOCE (part `0xce00`, manufacturer `0x01`) included (established, [SHub 2 scan](prom-access.md#tioce-discovery-established), [SHub 1 registry](prom-access-shub1.md#3-corelet-probing-and-the-0xe020-test-established)).
- A TIO's compact node is registered like a SHub's and has hub-device data; its error interrupt is vector `0x36` (`SGI_TIO_ERROR`, a different vector from the SHub's I/O error `0x31`
  and from the PCI bridge error `0x33`; the TIOCA error is `0x35`; the FPGA port's `0x37` is defined but no file read registers or requests it). The handler calls one firmware routine and panics on a
  nonzero result; it does not read TIO error registers. The firmware owns error decode: [what the SHub 2 firmware reads and clears](#what-the-shub-2-firmware-decodes-for-sn_sal_hub_error_interrupt-established).
- The system controller is involved: resetting the FPGA port's clock is a controller operation
  (`SAL_SYSCTL_OP_TIO_JLCK_RST`, "TIO clock reset"), and the board type of a TIO node comes from the controller
  (the sysco repository's Linux L1 firmware notes name SHub2 and TIO routines).
  The controller on the TIO's word link is the ARM Linux L1, which sends no reply to the PROM-version request `0x100b` (inferred, [word link](word-link-shub1.md#l1-request-0x100b-over-the-word-link-what-it-asks-and-what-the-prom-does-with-silence)).

## What the SHub 2 firmware decodes for SN_SAL_HUB_ERROR_INTERRUPT (established)

Read in `shub2snprom.bin` (snprom 10.54, SAL 1.54, sha256 `3ea833181fda8968a5297043f2260d2fc255983ecca1d418292ee008b5e2c793`), decompiler listing only; offsets and the loop are read, meanings are inferred from the image's own message strings. The call (`0x02000060`) runs the TIO provider's `+0x40` method (`0xff594a00`; table `0xff651128`) with the TIO's NASID. All accesses are 8 bytes through the TIO's global window ([how the PROM addresses a TIO](prom-access.md#how-the-prom-addresses-a-tio-established)).

**Not re-derived in this repository.** The SHub 2 PROM image named above is held in the reference root as `sn2/snprom-10.54-70399/boot/efi/efi/sgi/snprom/shub2snprom.bin` (sha256 above, SAL 1.54), but only a spot check was made against it (2026-12-18): the slot `+0x40` of the table at `0xff651128` points to a function descriptor whose entry is `0xff594a00`, the first 64 slots of the table at `0xff651178` are descriptor pointers (nine of them zero), and the strings `Fatal ICE HW error` and `CMA ct single bit error` are in the image. No other address, offset or immediate on this page has been re-derived; each is carried over from the original reading. Route: disassemble it flat at `0xff400000` and compare the cited addresses.

1. Read `0x9001_0000` and `0x9001_0080`. A first value of zero returns 0 at once.
2. When bit 0 of the first value is set, run the ICE handler `0xff599d80`: read `0xb000_0000` and, for each set bit n from 0 to 63 that has a routine in the 64-entry table at `0xff651178`, call it and OR the results. Each routine prints a one-line message and, for some, dumps registers (below). The routines return 1 except bit 58 (`CMA ct single bit error`), which returns 0. The handler prints `Fatal ICE HW error` when the combined result is exactly 1.
3. When the handler result is not 1, write the two values read in step 1 back to `0x9001_0008` and `0x9001_0088` (inferred: write-back clears the pending bits; the `0x9001_0008` write is also the one the early init and the interrupt setup make). A result of 1 skips this write, so the error stays pending, and the call returns 1, which the kernel treats as fatal.
4. The call returns the handler result, or 0 when bit 0 was clear.

Bits of `0xb000_0000` with a routine, by the names the messages carry (inferred meaning): 0 to 6 NPA XN request and response faults; 8 to 12 WRC XN write-response faults; 13 to 15 WRC CRB timeout, NACK and overflow; 16 to 19 coretalk write-request faults; 22 to 26 RRC XN read-response faults; 27 to 29 RRC CRB timeout and NACK; 30 coretalk read request; 32 to 44 FRZ request, graphics, PRB, coretalk-response and translation-table faults; 48 to 54 PMI receive and transmit faults; 56 to 60 CMA coretalk buffer, protocol, single-bit, uncorrectable and tail-timeout faults; 62 and 63 ICE MMR address and access faults. Bits 7, 20, 21, 31, 45 to 47, 55 and 61 have no routine, so a set bit there is not reported and does not make the call fail. The all-ones stores to `0xb000_0008`, `0xb000_0018` and the neighbouring words in the [early-init tables](prom-access.md#early-init-tables-established-1054-0xff6004d8-and-0xff600a00) are probably the matching masks (inferred).

Registers the routines dump: `0xb000_2040` and `0xb000_2048` (request header capture: command, supplemental, source node and chiplet, destination chiplet, header-error bit, echo, valid; address from the second word), `0xb000_4040` and `0xb000_4048` (write-response capture, same fields with a data-error bit), and the 32-entry CRB table from `0xb000_4800` (an entry is shown when bits 63 and 39 are both set). The other dumpers use further ICE and XN registers not read here. The image's error-name tables use three unit prefixes, `TIO_ICE`, `TIO_XN` and `TIO_LB`; the routines above cover ICE and XN faults, and the LB unit's registers (`0x9001_0000` and neighbours) are only read for the pending test. What each status bit means in hardware is unknown.

## The link to the SHub

Linux never programs the link. No register of the TIO or the SHub that sets it up appears in any Linux file read; the node is simply present with
its NASID and widgets when the kernel starts. The PROM does the set-up on the TIO side: routing tables ([order of events](prom-access.md#order-of-events-established-unless-marked)), port
status and link state ([port answers](prom-access-shub1.md#9-tio_port_status-what-a-tios-two-numalink-ports-must-answer)) and the warm-reset enables ([partition fences](prom-access-shub1.md#14-erecting-partition-fences-with-a-tio-on-the-ring)).
What the controller does is unknown here (the sysco repository's firmware notes read the controller's side). The link kind is NUMAlink: the SHub 1 firmware finds a TIO by walking NUMAlink ports and the TIO class reports two NUMAlink ports of its own
([attachment](prom-access-shub1.md#71-attachment-over-numalink-established-for-the-prom-not-through-the-shubs-xio-port), established for the firmware), and the RASC user's guide (007-4718-007, printed pages 9 to 10) says the brick's TIO attaches to NUMAlink directly rather than through the compute node's XIO channel (established, manual). The link layer's protocol, and the hardware meaning of those registers, are **unknown**.

## Registers and constants the code names

[registers.md](registers.md): `node_id`, `itte` (eight entries), `ice_frz_cfg`, `ice_pmi_tx_cfg` and
`ice_pmi_tx_dyn_credit_stat_cb3`. The last three are the only ICE-chiplet registers Linux touches, all from the FPGA-port driver; the PROMs store to many more ([early-init tables](prom-access.md#early-init-tables-established-1054-0xff6004d8-and-0xff600a00)).

`node_id` (`0x90060e80`) is read-write, 64 bits. Linux only reads it, as the TIO's identification word in the widget layout (bits 31:1; revision 31:28). The SHub 2 firmware's node-number method also read-modify-writes it: bits 45:32 take the node's NASID, bits 53:48 take a six-bit power-of-two value, and bits 47:46 and 31:0 are kept ([PROM access](prom-access.md#order-of-events-established-unless-marked), established from the listing; the six-bit value's derivation was read in the decompiler only, so its meaning is inferred). An `access = "r"` entry elsewhere in this unit, such as the credit status register, means the code was seen only reading it, not that the hardware is read-only.

Read together, the FPGA-port driver's procedure is established:

1. Pulse corelet reset: write `1 << 3` to `ice_pmi_tx_cfg`, wait 2 ms, write 0, wait 2 ms.
2. Clear the conveyor-disable bit (bit 61) of `ice_frz_cfg` to enable the conveyor (the driver does this once at attach).
3. Treat `ice_pmi_tx_dyn_credit_stat_cb3` low nibble equal to 15 as "bitstream loaded".
4. On the reload path, when the bitstream is loaded, ask the controller to reset the port clock, then read the identification word at offset 0 of widget 3's small window. A part number of
   `0xce00` is a TIOCE, which the driver leaves alone; otherwise the device is registered as a bus device with the part and manufacturer numbers read, or with both "none" when the bitstream is not loaded or the clock reset failed.

## Widget numbering and windows (established, `addrs.h` v5.3)

A TIO's address space is `uncached | nasid << NASID_SHIFT | node offset`. `AS_SHIFT` is `NASID_SHIFT - 2` and is the width of the node offset; firmware reports `NASID_SHIFT` through `SN_SAL_GET_SN_INFO`, so no absolute width is fixed by the header (with the SHub 1 fallback of 38 the offset is 36 bits). Inside the offset:

| Range of the offset | Meaning | Source |
|---|---|---|
| bits 29:28 | small-window widget number 0 to 3, 256 MiB each (`TIO_SWIN_WIDGETNUM`) | established |
| bits 32:30 | big-window number 0 to 7, 1 GiB each (`TIO_BWIN_WINDOWNUM`) | established |
| bits 33 and up | `TIO_HWIN` (`TIO_HWIN_SHIFT_BITS` 33), nonzero selects ITTE entry 0 in the flush path | established |
| MMR offsets `0x90060e80`, `0xb000....` | register offsets, chiplet-qualified as above | established |

The widget table in the kernel has sixteen slots (`HUB_WIDGET_ID_MAX` 0xf) because it is shared with the SHub, whose small-window widget field is four bits. A TIO's small window has only two widget bits, so only slots 0 to 3 can be addressed by a small-window address; the other slots are **inferred** unused on a TIO.

**Which ITTE a PIO address uses (established, `sn_dma_flush`).** If `TIO_HWIN` of the address is nonzero the kernel uses entry 0. Otherwise a nonzero big-window number picks that entry. Otherwise the address is a small-window address and its widget is bits 29:28. A picked entry that has `valid` clear ends the lookup with no widget. The widget is bits 13:12 of the entry. This is the kernel's use of a firmware-held copy of the entries; no register read or write is observed. **Inferred:** the header says the node offset's top bit must be set, which would make `TIO_HWIN` nonzero for every such address and leave entries 1 to 7 reachable only through offsets with the top bit clear. That reading cannot hold for small-window or MMR addresses (`TIO_SWIN_BASE` builds widget addresses as `w << 28` with no high bit, and every MMR offset the code names is below `2^32`), so at most it describes big-window and DMA-style addresses, and the PROM's own window addresses have the bit clear (below). Whether that is what the hardware does is [open](../../questions/tio-open.md#itte-use).

### Big-window entry in short (PROM-software expectation; hardware decode inferred)

Eight entries, `0xb000_8800 + 8 i` (`TIO_ITTE`), written as 8-byte stores. The format the PROM writes: valid at bit 16, target widget (corelet) at bits 13:12, offset field at bits 7:0 (address bits 37:30 of the PCI-side target). A big window is 1 GiB (node-offset bits 32:30 pick window w = 0 to 7); window w from 1 to 7 uses entry w - 1, entry 7 is the high window, and window 0 has no entry. A CPU physical address `NASID << 38 | w << 30 | x` reaches the TIOCA as widget address `offset << 30 | x`, which `tioca.h` places in PCI memory space from `0x4000_0000` ([the TIOCA window page](../tioca/pio-windows.md#2-the-path-of-one-load) walks one load through it). Whether hardware decodes an entry that way, and what an invalid entry does, are unknown; a TIO register specification or a read-only probe of a real TIO's big-window access (owner approval needed) would settle them.

### How the SHub 1 PROM allocates big windows (established for the PROM)

Read in `shub1snprom.bin` (snprom 10.54, SAL 5.04, sha256 `51ccf9ad830b85ee6c88d6d73d2512322a86454e63db51c57454679283a34617`), the image that boots the Prism; instruction listings were taken with the retools SN2 import. The PIO window map `0xffb74640` (slot 0 of the table at `0xffc2b978`, descriptor `0xffc4ac20`; unmap `0xffb74ec0` is slot 1, the two window look-ups `0xffb75160` and `0xffb75200` slots 2 and 3):

**Not re-derived in this repository.** The SHub 1 PROM image named above is held in the reference root as `sn2/snprom-10.54-70399/boot/efi/efi/sgi/snprom/shub1snprom.bin` (sha256 above), but no address, offset or immediate taken from it on this page has been re-derived here yet; each is carried over from the original reading. Route: disassemble it flat at `0xffa00000` and compare the cited addresses.

- A range ending inside 256 MiB of widget space (`xtalk + size <= 0x10000001`) takes the corelet's small-window record (`object + 0x2f8 + corelet * 0x40`) and writes no ITTE.
- A range that crosses a 1 GiB boundary, or starts at or above 8 GiB, takes the high window: ITTE 7 (`0xb000_8838`), value `0x1_0000 | corelet << 12`, offset field 0, CPU base `NASID << 38 + 0x2_0000_0000`.
- Any other range needs one 1 GiB chunk. A record already valid for the same chunk and corelet is returned first (the compare at `0xffb74896` branches to `0xffb74c40`, which only raises its reference count). Otherwise the loop at `0xffb74840` to `0xffb748bc` keeps the index of the **last free** of the seven records, so allocation runs from record 6 down, for free records only: the first range gets record 6, the next record 5, then 4. The PROM stores `0x1_0000 | (corelet & 3) << 12 | (xtalk >> 30 & 0xff)` into ITTE register i (`extr.u ,0x1e,0x8`, `dep.z ,0xc,0x2`, `mov 0x10000` at `0xffb749c6` to `0xffb749ec`), at the address `0x8000000800000000 | NASID << 38 | (0xb000_8800 + 8 i)` (`movl 0x40b0008800`, `xor 0x4000000000`, `movl -0x7ffffff800000000` from `0xffb748c6`; entry 7 is `0x80000008b0008838 | NASID << 38`, built at `0xffb74d76`, and its value has no offset field; what bits 63 and 35 of that address mean is unknown), reads it back, and records the window's CPU base `NASID << 38 + (i + 1) << 30` (`movl 0x8000000040000000` at `0xffb74b16`; the PROM's `0x8000...` is its uncached bit).
- So **window w (1 to 7) is served by ITTE register w - 1**, and window 0 has no entry. The count of eight registers comes from the PROM (entries 0 to 6 for the windows, entry 7 for the high window, all zeroed by its constructor `0xffb75340`); `tio.h` gives only the base and the stride. The PROM's dma-flush initialiser `0xffb49230` (the routine names `tio_dma_flush_init`, `tioca_bus_fixup` and `tioca_space_to_xtalk` are the image's own, taken from its diagnostic strings, not from Linux or IRIX) reads the same way, from the same address form (`adds -1` at `0xffb49340`, read `0xffb4941c`, store at `0xffb49446`) into the `iio_itte[w]` layout the kernel copies (`hubdev.h`, `iio_itte[8]`). The kernel's `TIO_ITTE(bigwin)` (`tio.h`) indexes from 0 and is never used, so it is consistent only if `bigwin` is the entry number.
- The TIOCA's bus-record builder (`0xffb7d700`) requests three memory ranges (PCI `0x100000..0x3fffffff`, `0x40000000..0x7fffffff`, `0x80000000..0xbfffffff`), a 64 KiB I/O range and a 1 MiB legacy memory range. The TIOCA's address conversion `0xffb7de00` is chosen by a 14-entry jump table on the space code (code 1 `0xffb7dec0`, 2 `0xffb7e0e0`, 4 to 6 `0xffb7e140`, 7 `0xffb7e1f0`, 8 to 13 `0xffb7e210`); the memory arm adds `0x40000000` to a PCI memory address above 128 MiB, `0x08000000` to a legacy memory address, the I/O arm `0x03000000`. The arm for code 1 first adds a field at object + 504; the bus-record builder passes code 4, but the call goes through a wrapper that was not read, so which arm each request takes rests on the space codes and the image's message strings, and the guest's windows imply the object + 504 field is 0 here (unread). The three memory ranges are chunks 1, 2 and 3 of the widget space and take records 6, 5 and 4 in that order: **windows 7, 6 and 5, entries 6, 5 and 4, values `0x1_0000 | corelet << 12 | 1`, `| 2`, `| 3`**; the I/O and legacy ranges are small windows at `corelet << 28 | 0x3000000` and `| 0x8000000`. With NASID 1 and corelet 2 the formulas give the CPU physical addresses `0x41c0100000`, `0x4180000000`, `0x4140000000`, `0x4023000000` and `0x4028000000`, the same five windows an emulated-machine run of the PROM and a Linux guest printed (model behaviour, not hardware evidence: the model takes the values from the PROM's own code, so the match checks the arithmetic only). The call from the bus-record builder through the generic mapper `0xffb3bec0` to `0xffb74640` goes through table slots whose targets were not each traced (inferred); the exact match of five addresses supports it.

Window addresses the PROM builds (`0x1c0100000` for window 7) have bit 35 of the node offset clear. "Bit 35" is the top bit of the 36-bit offset only under a NASID shift of 38, the value the kernel uses when the firmware call does not answer (`sn_sal.h`, v5.3); the shift for a TIO system is reported by firmware and was not read, so the bit number is **inferred**. At 38 it is also the bit SHub 1 Linux sets as the global-window marker (`SH1_GLOBAL_MMR_OFFSET` `0x8_0000_0000`). The SHub 2 TIO accessor sets a different bit, `NASID_SHIFT - 2`, which is the low bit of the two-bit chiplet field above the node offset, not a node-offset bit. So the header's "top bit must be set" does not hold for these addresses on the reading above (inferred; see the [open question](../../questions/tio-open.md#itte-use)). Settled by the `nasid_shift` value the SAL information call returns on a TIO system, or by a read of the node-offset width from a TIO register specification; neither is held. The hardware decode of an entry (target = `offset << 30 | low 30 bits`) is inferred from the macro and the PROM's use; the high window's target and the response to an invalid entry are unknown, and only a TIO register specification or a hardware probe of a big-window access would settle them.

The ITTE layout differs from the SHub's IIO table: a TIO entry has offset 7:0, widget 13:12 and valid at bit 16; the SHub entry carries a four-bit widget at bits 11:8 and has seven usable entries (`IIO_NUM_ITTES`). Do not share the decode.

## Crosstalk widget numbers and widget types (established)

The kernel distinguishes widgets by the bridge type the firmware reports in the bus record (`PCIIO_ASIC_TYPE_TIOCP` 3, `TIOCA` 4, `TIOCE` 5; the SHub-side PIC and PPB use other values) and by the widget's identification word. The record's `bs_xid` is the widget number and indexes the node's widget table. Fixed assignments seen in code: widget 3 is the FPGA port (corelet), and a TIOCE can be the occupant of widget 3 (part `0xce00`). No fixed number is given for TIOCP or TIOCA: the code takes it from firmware. Which widget a given Altix model puts each bridge on is **unknown**; the hub-device record or the I/O topology table a PROM console prints for that model would settle it.

The identification word at small-window offset 0 uses the Crosstalk layout: revision 31:28, part 27:12, manufacturer 11:1. Part numbers named in the pinned files: `0xce00` (TIOCE, `TIOCE_PART_NUM`) and `0xe020` (TIOCA, `TIOCA_PART_NUM`, `tioca.h`); no TIOCP part number is stated by the Linux files read (the SHub 1 and SHub 2 PROMs accept `0xe000` and `0xe010` as a TIOCP, [corelet probing](prom-access-shub1.md#3-corelet-probing-and-the-0xe020-test-established)); the PIC's (`0xd102`) is in the PROM reading, see [PIC](../pic/README.md).

The kernel also declares a Crosstalk widget configuration structure (`struct widget_cfg`, `xwidgetdev.h`: id, status, error address, control, request timeout, interrupt destination, error command, link-layer configuration, flush, each a 32-bit word in the odd half of an eight-byte pair). No TIO code read uses it, so it is established only as a declaration and **unknown** as a TIO hardware contract.

## Address views (established)

- **PIO to a TIO MMR** needs the chiplet field set to 1 on a SHub 2 system and the ordinary global MMR window on a SHub 1 system (see above).
- **Coretalk address** (what a device behind the TIO sends, and what the interrupt destination words hold): NASID in bits 53:40 (`CTALK_NASID_MASK` 0x3fff), chiplet id in bits 39:38 (`CTALK_CID_MASK`), node offset in bits 37:0 (`CTALK_NODE_OFFSET`). The header comment in `addrs.h` names bits 38 to 39 for the chiplet. Chiplet 0 is used for DMA to memory ("our belief ... ICE, which is also zero", the code says of TIO to TIO DMA); that belief is a developer note, not a measurement (inferred).
- **PHYS_TO_TIODMA** (established): SHub 1 uses `nasid << 40 | node offset`. SHub 2 uses `nasid << 40`, the low `NASID_SHIFT - 4` bits unchanged and the two bits above them moved to bits 37:36. This is the view used by TIOCP, TIOCA and TIOCE mappings (all three providers call it).
- **TIOCX** adds `TIOCX_DMA_ADDR` (clears bits 37:36, keeps 55:0) and `TIOCX_TO_TIOCX_DMA_ADDR` (keeps 35:0, moves 55:38 up two); see [TIOCX](../tiocx/README.md).

## Interrupts (established unless marked)

- **Vectors.** `SGI_TIOCA_ERROR` 0x35, `SGI_TIO_ERROR` 0x36, `SGI_TIOCX_ERROR` 0x37 are reserved kernel vectors below the first device vector 0x3c. Device interrupts from bridges behind a TIO use vectors 0x3c to 0xe6 chosen by firmware.
- **Error interrupt.** At node setup (`sn_common_hubdev_init`) a TIO calls `ice_error_init`, which requests vector 0x36 as a shared, level-handled interrupt named "SN_TIO_error" with the node's hub-device record as the cookie, and pins its affinity to the boot CPU when the PROM advertises CPU-disable support on a SHub 2. The handler calls `SN_SAL_HUB_ERROR_INTERRUPT` (0x02000060) with the NASID and panics on a nonzero first result (the firmware's decode is [above](#what-the-shub-2-firmware-decodes-for-sn_sal_hub_error_interrupt-established)). The SHub's own BTE and CRB handling is skipped for a TIO.
- **Allocation.** A bridge's interrupt is allocated by firmware: `SN_SAL_IOIF_INTERRUPT` (0x0200004a) with operation 1 (alloc), 2 (free) or 3 (redirect), the TIO NASID, the widget number, the physical address of an `sn_irq_info` record to fill, a requested vector, and a target NASID and slice. The record the firmware fills holds the vector, the bridge pin (`irq_int_bit`, negative for MSI), the target CPU, and `irq_xtalkaddr`, the Crosstalk address the bridge must write to raise the interrupt. The kernel never computes that address. The TIOCX path uses the same call (`tiocx_irq_alloc`) and refuses even NASIDs.
- **Delivery word (established for the TIOCE).** The bridge's per-pin destination register holds the vector shifted left by 56 ORed with `irq_xtalkaddr`; the kernel masks the pin, stores the word, then unmasks. TIOCP uses its own destination register with the address alone. See the [TIOCE](../tioce/README.md) and [TIOCP](../tiocp/README.md) pages for the registers.
- **Forced interrupt on TIOCE rev A (workaround PV945826).** When the pin is pending, the kernel stores `(1 << 8) | vector` at the TIO address that the Crosstalk address names (NASID from bits 53:40, offset from bits 37:0, through the normal TIO accessor). The NASID there is the one in the Crosstalk address the firmware gave the bridge. On the SHub 2 firmware that address names the bridge's own TIO: `tio_nasid << 40 | 1 << 38 | 0x9000_1000 + 0x100 n` ([bridge interrupts](bridge-interrupts-prom.md#the-address-one-slot-of-the-tios-own-interrupt-block-established)). The kernel masks the node offset to 38 bits, which drops the chiplet bit, and the SHub 2 TIO accessor sets it again, so the store lands on the TIO's interrupt slot register `0x9000_1000 + 0x100 n` (inferred, by composing the two reads). The data is `1 << 8 | vector`; the slot register's meaning and the role of bit 8 are unknown. The SHub 1 PROM gives bridges the same address form, chiplet bit included ([interrupt slots](prom-access-shub1.md#2-route-rows-itte-and-error-interrupt-rows-early-init-stores)); on a SHub 1 system the kernel's accessor is the global MMR window.
- **No lost-interrupt check for TIO bridges** (`sn_check_intr`): the check applies to the PIC only, because bridges behind a TIO "do not target SHub II interrupt registers". That sentence says the TIO delivers interrupts by a different path from the PIC. The path, read from the SHub 2 firmware ([bridge interrupts](bridge-interrupts-prom.md)): the firmware reserves one of eight interrupt slots in the TIO's own local block, programs it with the target NASID and processor id, and gives the bridge the slot's register address as its interrupt address; the bridge's store to it raises the interrupt for that processor with the vector in the data or the bridge's address word (established for the address and slot layout, inferred for the delivery; the TIO's translation of the write into a message to the SHub is not in the firmware). The same firmware also programs `0x9000_0300`, `0x9000_0480`, `0x9000_0500` for the TIO's own error interrupt ([PROM access](prom-access.md#interrupt-delivery-established-access-inferred-meaning)), and `0x9000_0980` for [its controller link](prom-access.md#the-controller-link-interrupt-vector-0xe9). The SHub 1 firmware reserves slots the same way ([SHub 1 firmware](prom-access-shub1.md#quick-answers-how-the-prism-prom-finds-and-drives-a-tio)). SGI's register table names the slot's registers `TIO_INTn`, `TIO_INTn_CONFIG` and `TIO_INTn_ENABLE`; how the write becomes an interrupt on a SHub 2 is [inferred from their fields](bridge-interrupts-prom.md#delivery-to-a-shub-2-processor).

## Firmware and controller interface (established, `sn_sal.h`, `l1.h`, `klconfig.h`)

| Item | Value |
|---|---|
| `SN_SAL_SYSCTL_OP` operation 1 | board type of the I/O board of a NASID, returned in the first or second value |
| `SN_SAL_SYSCTL_OP` operation 2 | reset the TIO's corelet clock (`SAL_SYSCTL_OP_TIO_JLCK_RST`) |
| `SN_SAL_IOIF_GET_HUBDEV_INFO` 0x02000055 | fill the hub-device record: sixteen widget identities, dual-porting peer NASID, maximum segment and bus numbers |
| `SN_SAL_IOIF_GET_PCIBUS_INFO` 0x02000056 | per-bus record (type, widget id, persistent bus and segment, legacy windows, base) |
| `SN_SAL_IOIF_GET_DEVICE_DMAFLUSH_LIST` 0x0200005a | per-widget, per-device flush records (BAR ranges, slot, flush address) used by the read-ordering path |
| `SN_SAL_IOIF_INTERRUPT` 0x0200004a | see above |
| `SN_SAL_HUB_ERROR_INTERRUPT` 0x02000060 | TIO error service |
| board class `KLTYPE_TIO` | 0x12 (class node, type 2) in the klconfig board list |
| I/O board types that carry an FPGA port | controller codes 0x5e, 0x2b and board 0x0800 (named for SA, Athena and Daytona in the header); the Opus TIO brick has code 0x66 |
| module type | `MODULE_SABRICK` 13 ("TIO bring-up brick") and `MODULE_OPUS_TIO` 17 ("Opus TIO riser") |

Each widget has up to `DEV_PER_WIDGET` (32) device records. The performance interface names the TIO class "ionode" and bars it from node-only operations. The product mapping of these code names is **unknown**; the brick guides or a controller firmware table of board codes would settle it.

## Read on a real Prism

A Prism on SAL 5.02 with three SHub 1.2 nodes and two TIOs was dumped four times with SGI's `errdmp` on 2026-11-01. One
dump (named `15_44`) was taken after a machine check, before the PROM had set the TIOs up: its values are **warm-restart**
values, not cold-reset values. The others were taken with Linux up. These are the contributor's unpublished reads, reported by the QEMU `sgi-origami`
commits b736e89afef8 and 492edcd168a8; the dumps are not held here. Field names and positions are from SGI's register
list (Internal Support Tools 3.24, `sscope` 1.62.0, `tio_01_mmrs.pm`, sha256
`73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11`).

- **Identity** (inferred). `TIO_NODE_ID` low half is `0x2442_2049` on both TIOs: revision 2, part `0x4422`,
  manufacturer `0x24`, fixed 1. So `node_id` does carry the part number. After the restart it reads
  `0x0020_0001_2442_2049` (NASID 1, `NODES_PER_BIT` `0x20`); with Linux up, `0x0001_0001_2442_2049`.
- **Arrival port.** `NI_PORT` (bit 56) is the port a vector reference arrived on (established, list). The TIO whose port
  1 joins the node the dumps were taken from reads 1, the other 0 (inferred).
- **Numbering** (inferred). Nodes 0, 2 and 4, TIOs 1 and 3.
- **Link ports** (inferred). `NI0/1_LLP_STAT` read 9 on both linked ports of both TIOs. The port 1 flow words read
  `0x18_1800`; port 0 also has `0x18` in bits 31:24, a captured count that depends on traffic. `LLP_ERR` read
  `0x2_000a_f500` and `0x2_ff0a_d900`; its fields are the SHub's, wider: `POWER_NOT_OK` 35, `SQUASH` 34,
  `RCV_LINK_RESET` 33, `RETRY_TIMEOUT` 32, `RETRY_COUNT` 31:24, `RX_CB_ERR_COUNT` 23:8, `RX_SN_ERR_COUNT` 7:0.
- **`ICE_PMI_TX_DYN_CREDIT_STAT_CB3`** read 3 on both, with nothing on the FPGA port (inferred); bits 33:32 are
  `STATE` (established, list). The PROMs and the kernel look for 15 there.
- **Clock.** `TIO_GC_SRC_CTRL` (`0x9006_0700`) has `SOURCE_SEL` in 33:32 (0 external, 1 internal, 2 network) and
  `MAX_COUNT` in 13:4 (established, list). The PROM leaves `0x2_0000_0040` in the first TIO and `0x40` in the second
  (inferred). In each dump both TIOs' `TIO_RTC` (`0x901c_0000`, 55 bits) are a few seconds past the SHub counter read
  before them, although the sources differ, and after the restart they hold one value: the register counts, and a warm
  restart keeps the count (inferred). That `MAX_COUNT` starts it is inferred.
- **Big windows** (inferred). All eight entries read 0 after the restart. With Linux up both TIOs hold `0x1_2003`,
  `0x1_2002` and `0x1_2001` in entries 4, 5 and 6 (corelet 2), the values [read from the PROM's
  allocator](#how-the-shub-1-prom-allocates-big-windows-established-for-the-prom). The list names entries 0 to 6
  `TIO_ICE_FRZ_PIO_BIG_WINDOW_1` to `_7`.
- **Warm-restart values** that both TIOs show in configuration and credit words (inferred): all ones in the four
  words from `0x9006_0000` (stride `0x80`) and the eight from `0xb000_8880` (stride 8); `0x9005_0000` `0x630_0000`;
  `0x9006_0480` and `0xb000_88c0` `0xf06`; `0xb000_0100` `0x1fff`; `0xb000_0108` `0xf_ffff`; `0xb000_2140` `0x707_0f0f`;
  `0xb000_2150` `0xc0c_0700`; `0xb000_2190` `0x3_0f0f`; `0xb000_4110` `0xf_000f_0020_0000`; `0xb000_6118`
  `0x7_0007_0040_0000`; `0xb000_8120` `0x8020_0003_0007`; `0xb000_9060` `0x880`; `0xb000_a108` `0x2040_0088`;
  `0xb000_a120` `0x820_0088`; `0xb000_b818` and `0xb000_ba18` 4; `0xb000_bc18` 6; `0xb000_e108` `0xff`; `0xb000_e150`,
  `e158`, `e160` `0x800_0800`; `0xb000_e190` `0x88`; `0xd000_0018` and `0xd000_2018` 5; `0xd000_0020` and `0xd000_2020`
  `0x7_fc6f_fd00`; `0xd003_0200` `0x0f0f_3f0f_0f3f_0000`; `0xd003_0210` `0x0808_0810_1010_0000`; `0xd003_02b0`, `02c0`,
  `02d0` `0xc0c_0c0c_0c0c`.
- **Partial cache-line DMA writes are fatal** (inferred for that machine). A radeon that wrote its fence and read
  pointer words back to memory, a few bytes of a line at a time, took `WRC_CT_WR_REQ_BAD_BE`, which the ICE reports as
  fatal and which ended in a machine check. With the card's write-back off, as radeon has it in AGP mode, the same work
  ran to the end.

## Workaround that depends on the TIO revision

The TIO identification word's revision field decides two errata. PV907516 (named in the code): on revision 1, the TIOCP's per-device write
buffer flush register must not be read; on other revisions the read is the kernel's read-ordering primitive. See [TIOCP](../tiocp/coverage.md).
PV910244: the Prism PROM puts the TIO's revision (bits 31:28 of `node_id`) in the TIOCA's bus record, and on revision 1 Linux runs the TIOCA's GART flush sequence
([TIOCA GART](../tioca/gart-and-agp.md)). Linux names no other. The SHub 1 PROM adds two (established for the image): on revision 1 or 2 it writes 1 to bits 17:12 of
`0xb000_8100` around TIOCA I/O-window accesses and clears TIOCA `control2` bits 35:34 ([TIOCA set-up](prom-access-shub1.md#4-tioca-set-up-by-the-prom-register-by-register-established-roles-from-the-kernel-header)), and it ignores a TIOCA whose board record,
which takes its revision from the TIO, holds a revision below 2 ([corelet probing](prom-access-shub1.md#3-corelet-probing-and-the-0xe020-test-established)).

## Not covered

No register of the TIO's local block (LB) is named by any Linux file read except `node_id`, the TIO's own identification word. The PROM readings give offsets and
mostly inferred roles for the local block, the two network ports, the interrupt slots, the counter and the ICE stores ([SHub 2](prom-access.md#local-block-map-established-offsets-inferred-roles),
[SHub 1](prom-access-shub1.md), [bridge interrupts](bridge-interrupts-prom.md), [counter](rtc.md)). Their hardware meaning, the link protocol, the error registers and
the response to any access width other than the ones the software uses are **unknown**; the route is a TIO
register specification or the controller firmware's register tables (sysco holds readings of the latter). The L1 firmware strings of IRIX 6.5.29 (`l1.bin`) were searched for the ICE, XN, NPA, WRC, RRC, FRZ and PMI unit names and hold none of them (only brick-name strings such as "Opus TIO"), so the hardware meaning of each ICE and XN bit stays unknown until a TIO register specification is found.

No reset value or hardware behaviour is established from the Linux header. PROM facts read from one build only are a single reading, and most PROM addresses on these pages have not been re-derived in this repository (each page says so).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers), [local block map from the PROM](prom-access.md#local-block-map-established-offsets-inferred-roles) and [registers and constants the code names](#registers-and-constants-the-code-names) |
| reset values | Cold-reset values unknown ([warm-restart readings](#read-on-a-real-prism) exist for some words); the PROM reads are tolerance, not reset state; would be settled by a TIO register specification (the header cites a "TIO AEGIS Programmers' Reference"; not held, Library search 2026-12-13 found only the Linux headers) or a read of an unwritten register on real hardware (needs the owner's approval) |
| bring-up sequence | [Order of events in the SHub 2 PROM](prom-access.md#order-of-events-established-unless-marked), [SHub 1 PROM quick answers](prom-access-shub1.md#quick-answers-how-the-prism-prom-finds-and-drives-a-tio) and [discovery and ownership](#discovery-and-ownership-established) |
| interrupts | [Interrupts](#interrupts-established-unless-marked) and [the address a bridge interrupt writes](bridge-interrupts-prom.md#the-address-one-slot-of-the-tios-own-interrupt-block-established) |
| DMA and descriptor formats | [Address views](#address-views-established) (coretalk address and `PHYS_TO_TIODMA`); descriptors are the bridges' translation entries, in [TIOCA](../tioca/README.md#gart-established-the-provider), [TIOCE](../tioce/README.md#dma-modes-established-provider) and [TIOCP](../tiocp/registers-extra.md#word-ate) |
| byte order | [Byte order](../shub/README.md#posted-writes-dma-completion-error-reporting-and-byte-order-published-driver-guides) (little-endian Itanium, 64-bit registers, no swap on register access); per-bridge data swap controls are on the [TIOCA](../tioca/README.md#what-the-code-says-it-is) and [TIOCP](../tiocp/README.md#field-layouts-reads-and-reset-sgi-linux-v53-provider-prom-names) pages |
| error behaviour | [Error interrupt 0x36 and what its handler does](#interrupts-established-unless-marked); the firmware's decode of the ICE and XN error bits is [above](#what-the-shub-2-firmware-decodes-for-sn_sal_hub_error_interrupt-established); their hardware meaning is unknown, see [not covered](#not-covered) |
| timing and ordering | [Posted writes and DMA completion](../shub/README.md#posted-writes-dma-completion-error-reporting-and-byte-order-published-driver-guides) and [the read-ordering flush through the ITTE](#widget-numbering-and-windows-established-addrsh-v53); [free-running counter](rtc.md#answer-in-short) |
| revision differences | [Workaround that depends on the TIO revision](#workaround-that-depends-on-the-tio-revision) and [what really differs between the SHub 1 and SHub 2 firmware views](prom-access-shub1.md#differences-between-our-two-pages-and-what-really-differs-in-the-firmware) |
| software expectations | [What a model must answer, SHub 2 firmware](prom-access.md#ready-to-model-list) and [SHub 1 firmware](prom-access-shub1.md#6-what-a-model-must-answer); Linux in [discovery and ownership](#discovery-and-ownership-established) |
| pixel formats and arithmetic | Not applicable: the TIO routes transactions between NUMAlink and its widgets and has no pixel or texel interpretation |
| algorithms | Not applicable: the TIO computes no hash, filter or checksum; the address selection software uses ([which ITTE a PIO address uses](#widget-numbering-and-windows-established-addrsh-v53), [the PROM's big-window allocation](#how-the-shub-1-prom-allocates-big-windows-established-for-the-prom)) is a software choice among fixed windows |
| errata and driver workarounds | [Workaround that depends on the TIO revision](#workaround-that-depends-on-the-tio-revision) and [the forced interrupt for TIOCE revision A](#interrupts-established-unless-marked) |
| board wiring | [Which products carry a TIO](#what-the-chip-is), [Prism quick answers](../../platforms/sn2/prism.md#quick-answers-prism-xg2n-tio-tioca) and [firmware and controller interface (board types)](#firmware-and-controller-interface-established-sn_salh-l1h-klconfigh) |

Checklist: complete

## Cold read

Last read at 2968f71f4f19 on 2026-12-24: 3 gaps fixed, 8 hardware-only, 10 model approximations listed below.

- `0x901c_0000` is plain storage, so it reads back the stored value; the PROM needs a counter that advances ([counter page](rtc.md)).
- `node_id` resets to `revision << 28` with part and manufacturer 0; a real TIO reads `0x2442_2049` in its low half ([readings](#read-on-a-real-prism)).
- The identity word reads manufacturer and bit 0 as 0, and the revision is a property (2 on the Prism).
- A read of `0x901d_0188` takes the lock; plain storage and read-to-take both fit the PROM.
- Unwritten registers reset to 0, except `node_id` (above) and the two warm-reset enables, which read 1.
- An interrupt trigger takes its vector from data bits 63:56; what a bridge sends is unknown.
- A trigger address refuses access through the global window, where the TIOCE revision A forced interrupt and a plain-storage reading would put it.
- An absent corelet reads 0; an invalid ITTE entry and the high window are refused; hardware is unknown for all three.
- The node-die routine's offsets (`0x1_5003_15xx`, `0x1_101d_0080`, `0x1_2000_0000`) are refused, although a model meets them if a controller request times out.
- The SN2 L1 model answers `0x100b` on the TIO's link with status 0; the controller inferred to be there sends no reply.

## SGI's IST register table

SGI's IST 3.24 disc carries a register table for the TIO, design revision 01, pinned by path in the root as
`ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/tio_01_mmrs.pm`. It gives names, addresses, fields and a reset column, but no
access direction and no width (widths are the widest aligned access that holds the fields). It is SGI's own design data, so what it
adds is rated established; where the shipped part's Linux header differs, the header is kept and the register's notes say so.
Its reset column is zero in all 13087 fields, including the part numbers of the identification registers that are
hard-wired to a nonzero value, so no reset value was taken from it.

The table covers the whole TIO node: the node's own registers (this unit), two copies of the PCI-X bridge block at node offsets 0
and `0x1000_0000` ([TIOCP](../tiocp/README.md)), the AGP bridge block at `0x2000_0000` ([TIOCA](../tioca/README.md)) and, at
`0x3000_0000` up, the PCIe bridge it reaches over its SSP port ([TIOCE](../tioce/README.md)). This unit holds all 806 of the
node's own registers: 806 compared, none missing on either side, names differing for 10 (the window translation entries and the
link reset enables keep their names here). Three field rows differ: the conveyor-disable bit of `ice_frz_cfg`, and the offset
field the table omits from the huge-window entry, both kept from the Linux header.
