# TIOCA against TIOCP (and PIC): the order the SHub 1 PROM and Linux attach storage behind each

Question. In what order do the PROM and Linux attach a storage controller behind a TIOCA, as opposed to behind a TIOCP? The [TIOCP storage contract](../tiocp/storage-contract.md) is the SHub 2 (Altix 4700) answer for a TIOCP; this page is the SHub 1 (Prism) PROM and the linux-sn2 7.x kernel, with the TIOCA side beside it.

**Image and method.** PROM: `shub1snprom.bin` of snprom 10.54 (SAL 5.04, sha256 `51ccf9ad...34617`, flat at `0xffa00000`), read in an `ia64-linux-gnu-objdump` listing of the same bytes; call order is the order of `br.call` sites in each routine, and each callee's identity is the name the [PIC page](../pic/README.md) and [TIO page](../tio/prom-access-shub1.md) give it. Linux: linux-sn2 tag `v7.3-rc3-epic1-sn2-gpu` (`69571599c577`; `arch/ia64/sn/kernel/io_common.c`, `io_init.c`, `io_acpi_init.c`, `arch/ia64/sn/pci/tioca_provider.c`, `pcibr/pcibr_provider.c`). Nothing was run and no hardware was read.

**Grades.** *established*: read in the listing or source. *software expectation*: what the PROM or Linux needs (Linux is rated this throughout). *inferred*: reasoned. *unknown*: not settled, with the route.

## Answer in short

- **No shipped configuration puts storage behind a TIOCA** (software expectation as to what the guides and logs show). A TIOCA is the AGP bridge: its slots are AGP-5 and AGP-6 for the graphics boards ([Prism deskside](../../platforms/sn2/prism-deskside.md), [graphics attachment](../../platforms/sn2/prism.md#graphics-attachment)), and the 2019 public boot log shows one VGA device, two functions, behind it. Storage on a Prism sits behind a PIC (base compute module, IOC4 and a SATA controller on domain 0001 in the 2019 log) or, if the deskside's PCI-X buses are TIOCP, behind a TIOCP.
- **The PROM treats the two bridge types with different attach routines but a shared slot pipeline for the PIC and TIOCP, and a separate single-device path for the TIOCA** (software expectation, section 1). A storage controller put behind a TIOCA would be probed as one multi-function device, with no per-slot Device register, no read-response-buffer allocation and two interrupt lines (A and B) instead of eight.
- **Linux attaches both through one table of providers** (`sn_pci_provider[]`, section 2): the PIC and TIOCP use the `pcibr` provider, the TIOCA its own. For a storage controller the differences are DMA addressing (no 32-bit direct window on a TIOCA; 32-bit devices go through the GART) and interrupt support (no force or retarget hook on a TIOCA).

## 1. The PROM, in order

### TIOCP (SHub 1 `tiocp_attach`, `0xffb47420`; registry entries `0x24/0xe000` and `0x24/0xe010`)

Same routine for both parts; it prints `tiocp_attach: ioboard=..., bridge=..., corelet=...` (string `0xffbd0578`). Register contents are as the [SHub 2 page](../tiocp/prom-attach.md); the call order here is the SHub 1 image's, read in the listing (established):

1. Records: debug helper `0xffb38c60`, the provider's base method `0xffb47190`, the board's slot letter from the L1 (`0xffac0420`), resource records (`0xffb69a10`), the bridge identification and the TIO revision (the 8-byte reads of `0x8000_0008_9006_0e80 | NASID << 38` at `0xffb477dc` and `0xffb477fc`).
2. Interrupt-device reset: `0xffaba9c0` with `0x6db6db` (`0xffb47e6c`); `0xffb6bd50` (`0xffb47e8c`).
3. Control: read `0xffab3f40` (`0xffb47eac`), the mask sequence (same masks as the PIC's, plus `movl 0x40000000` at `0xffb47f86`), write `0xffab41f0` (`0xffb4804c`).
4. `0xffabf2c0` (`0xffb480ac`), resource record (`0xffb4810c`), interrupt-destination helper `0xffab5230` (`0xffb4819c`, a no-op for a TIOCP: the helpers act only on type 2), `0xffaba710`, flush read `0xffab62d0` (`0xffb481dc`), `0xffaba710`.
5. The window pools (`0x200000`/`0x3fffff`, `0x400000`/`0x5fffff`, `0x600000`/`0x6fffff`, `0x700000`/`0x3ffeffff`, `0xffb48206` to `0xffb48316`).
6. Three passes over the device slots: slot probe `0xffb36020` (`0xffb483cc`), address-space set-up `0xffb37520` (`0xffb4847c`), Device-register set-up `0xffb37e70` (`0xffb4851c`).
7. Read response buffers are assigned (`0xffb341b0`, call at `0xffb4880c`), then the per-device attach calls (`0xffb33420` at `0xffb48a4c` to `0xffb48ccc`, `0xffb32380`, `0xffb32470`) and, for a PCI-X-mode bridge, the per-slot PCI-X step `0xffb37010` (`0xffb48d8c`).

The PIC's `pic_attach2` (`0xffb6d9c0`) runs the same pipeline: interrupt-device reset, control read-modify-write, `0xffabf2c0`, resource record, `0xffab5230` (which does write the target-id field on a PIC), flush read, then slot probe (`0xffb6e89c`), address space (`0xffb6e93c`), Device registers (`0xffb6e9cc`), initial read-response-buffer assignment (`0xffb6ec6c`), per-device attach calls and the PCI-X step (`0xffb6f13c`). So a storage controller behind a PIC or a TIOCP is, in the PROM: found by a guarded type-0 configuration read at `window + 0x21000 + 0x1000 * slot` (PIC: `+0x20000 + 0x1000 * device`, device = slot + 1), sized and placed in the slot probe and address-space passes, given its Device register, given read-response buffers, then attached ([storage contract](../tiocp/storage-contract.md) for the register-level rules; a QLogic part gets three buffers, an IOC4 must sit in slots 0 to 2).

### TIOCA (registry entry `0x24/0xe020`, `tioca_attach` `0xffb60ea0`; only for L1 slot letters `l`, `^`, `b`)

In order (established; register values on [the TIO page, 15.3](../tio/prom-access-shub1.md#153-what-the-prom-and-the-efi-do-to-a-tioca-after-the-identification-read) and [section 4](../tio/prom-access-shub1.md#4-tioca-set-up-by-the-prom-register-by-register-software-expectation-roles-from-the-kernel-header)):

1. **Probe**, `ca_discover` (`0xffaf23f0`) through `tioca_probe` (`0xffaf20e0`): 2-byte configuration reads of function 0 through the corelet window (`window | 0x101_0000 | func << 8 | reg`), after `W 0xb0 := 0` and `W 0x58 := 1`, then `R 0x50` bit 0. A KLSTRUCT_TIOCA record of revision below 2 is not probed (the PROM prints "Ignoring probe of rev 1 CA bus due to PV 908609").
2. **Attach**, `tioca_attach`: interrupt-status aliases, error registers, TIO `0x9007_1a00`, the internal arrays, then `control1` and `control2` read-modify-writes.
3. **Error interrupt**, `tioca_error_intr_init` (`0xffb7d510`): `W 0x48`, `W 0x78`.
4. **Function probing and BARs**, `tioca_pci_init` (`0xffb7a680`): per function, a protected access through `tioca_pio_safe` (`0xffb7e9b0`), then BAR size and assign writes and the command register.
5. **Interrupt allocation**, `tioca_intr_alloc` (`0xffb7cf30`): `0x38` (line A) or `0x40` (line B) and an edit of `0x78`.

What is absent compared with the TIOCP and PIC (established by absence in the routines above): no per-slot loop (the configuration window has no device-number field, so one device with up to eight functions), no Device register, no read-response-buffer allocation (`0xffb341b0` is not called from this path), no 8-line interrupt-device field, no PCI-X step.

### Where the two meet

The match registry (`0xffc2b258`) picks the attach by the identification word of the corelet (part and manufacturer, never revision), and every later PCI access by the SAL calls `0x01000010` and `0x01000011` goes to the bridge method the attach registered (`tioca_config_get` and `set`, `0xffb7b620` and `0xffb7b850` for the TIOCA; the route there from the SAL dispatcher is not decoded). The EFI core has no TIOCA register code and no copy of the PIC attach: it asks SAL `0x02000056` per segment and bus and issues SAL configuration cycles ([TIO page, 15.3 item 5](../tio/prom-access-shub1.md#153-what-the-prom-and-the-efi-do-to-a-tioca-after-the-identification-read)).

## 2. Linux, in order (software expectation)

Common to all bridges (`io_common.c`, `io_init.c`):

1. `sn_io_early_init` (`arch_initcall`): prime `sn_pci_provider[]` with the default provider, then `pcibr_init_provider()` (installs the `pcibr` provider for both the PIC and the TIOCP, `pcibr_provider.c:257` and `:258`), `tioca_init_provider()`, `tioce_init_provider()`.
2. Discovery: the ACPI path (`sn_io_acpi_init`: `SGIHUB` and `SGITIO` devices, SAL `0x5f`) when the DSDT OEM revision is at least `0x20101`, otherwise `sn_io_init` (SAL `0x55` per hub, then `sn_pci_controller_fixup` with SAL `0x56` per segment and bus). A TIO's hub record goes through `sn_common_hubdev_init`, which calls `ice_error_init` (vector `0x36`). See [SN2 early boot](../../software/linux/sn2-early-boot.md#io-discovery-in-sn2-kernels).
3. `sn_common_bus_fixup` calls the provider's `bus_fixup` for the bus, then links the hub's widget record.
4. The generic PCI scan runs configuration cycles through SAL; for each device `sn_io_slot_fixup` (SAL `0x57`) and `sn_pci_fixup_slot` (`io_common.c:228`) bind `SN_PCIDEV_BUSPROVIDER` to `sn_pci_provider[asic type]`, install the DMA ops (`sn_dma_set_ops`) and register the device's interrupt.
5. `sn_io_late_init` (`fs_initcall`) sets each bus's closest node for the PIC, TIOCP and TIOCE only (`io_common.c:516` to `:556`).

Differences by bridge, for a storage controller:

| Step | PIC and TIOCP (`pcibr` provider) | TIOCA |
|---|---|---|
| Bus fix-up | `pcibr_bus_fixup` (`pcibr_provider.c:114`): copy the PROM's record, `ioremap`, request the bridge error vector `0x33`, read-modify-write `control` bit 21 (page size, `PAGE_SIZE < 16384` clears it, else sets it, `:155` to `:158`) | `tioca_bus_fixup` (`tioca_provider.c:584`): refuse below SAL revision `0x0406` on SHub 1, copy and `ioremap`, `tioca_gart_init` (the register sequence on [the Prism page](../../platforms/sn2/prism.md#bring-up-order-established-as-the-code-order)), `request_irq` vector `0x35`, set the controller's node to the closest node |
| Closest node | `sn_io_late_init` | in `bus_fixup` |
| DMA mapping | `pcibr` direct 32 or 64, or ATE entries | `tioca_dma_map` (`:513`): 64-bit mask uses the direct 64 map, a 48-bit mask the direct 48 map, anything else (every 32-bit storage controller) the GART (`tioca_dma_mapped`); no MSI (`SN_DMA_MSI` returns 0) |
| Interrupt hooks | `pcibr_force_interrupt`, `pcibr_target_interrupt` | both `NULL` (`tioca_pci_interfaces`, `:660`) |
| Flush read | `+0x240 + 8 * slot` after interrupts (skipped for TIO revision 1) | none; DMA read ordering for a device on a TIOCA comes from the firmware's flush list only (unknown) |

## 3. Implementer checklist

1. Present storage behind a PIC or TIOCP, not a TIOCA. If a model must put storage behind a TIOCA anyway: one device, functions 0 to 7, config window `+0x101_0000`; revision of the KLSTRUCT_TIOCA record at least 2; L1 letter `l`, `^` or `b`; interrupts on INTA or INTB only; DMA mask 32 needs the GART working; no `+0x240` flush registers; DMA ordering and the PROM's own handling of a non-VGA device on this bus are untested.
2. Keep the TIOCA registers and arrays the PROM writes as plain storage ([TIO page](../tio/prom-access-shub1.md)).
3. Expect the PROM's order TIOCA: probe, attach, error init, function probe and BARs, interrupt allocation; TIOCP and PIC: record, interrupt-device reset, control, slot probe, address space, Device registers, read buffers, per-device attach.

## Still unknown, and what would settle it

- **Whether a non-graphics device behind a TIOCA works in the PROM.** `tioca_pci_init` was read for its register traffic, not for vendor or class special-casing. Route: decode its device-class tests (`0xffb7a680`) and the VGA record builder in `ca_discover`.
- **Whether any real Prism has storage behind a TIOCA, or any TIOCP at all.** Route: a deskside boot log with PCI domains listed, or the board parts list ([Prism deskside open questions](../../questions/prism-open.md)).
- **How a SAL configuration cycle reaches `tioca_config_get`/`set`** and whether the TIOCA path has a guarded read like `0xffaeb170`. Route: the dispatcher for SAL `0x01000010`.
- **Hardware behaviour of an unclaimed configuration cycle on a TIOCA** (the PROM tolerates any answer through the protected read). Route: a specification or a hardware read.
