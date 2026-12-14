# Silicon Graphics Prism: the live T2 image's kernel, and the platform side of its graphics board

What the T2 Prism live image's kernel ships (configuration, modules, firmware, what boots), and the platform side of the R350 graphics board: the ia64 PCI fixup that gives the card's option ROM physical address `0xc0000`, and what the PROM does about it. The bridge is on [the TIOCA GART and AGP page](../../devices/tioca/gart-and-agp.md). What the Linux `radeon` driver does with the card after it is found (probe, connectors, DDC, mode set, framebuffer, interrupt) is in the voyager repository at `software/linux-sn2/radeon-r350-probe-and-modeset.md`.

**Grades.** *established*: read in a public source file or in a file of the shipped image (software definitions, never silicon measurements). *software expectation*: what Linux needs to work. *inferred*: reasoned, reason given. *unknown*: not settled, with the route. *observed* is not used: no real-hardware capture of a Prism is held. Sources: Linux `linux-sn2` commit `eb5ca12536d3551d919e5cb07a8b8eb0c2eafe03` (2026-10-31), the kernel on the image; line numbers are from it. The ia64 SN2 code left Linus' tree in 6.7, so no kernel.org tag carries this driver pair. The image is `t2-sn2-prism-oct26.iso`, sha256 `4fde2ed38816307ff1b33fbcb2a0cb4a97f80de13edfab0aabfa9f107d98d898`, read through its ISO 9660 members and its SquashFS root with an archive tool. Nothing from it was run.


## 1. The image's kernel

Version string in `vmlinux`: `Linux version 7.3.0-epic1-SN2-GPU-eb5ca12536d3-ia64`, built with GCC 14.2.0 for IA-64. **No kernel configuration ships**: there is no `/boot/config-*`, no embedded config in `vmlinux` (none of `IKCFG_ST`, `config.gz`, `kernel_config`), and the root has only the `proc_config.gz(5)` manual page. The values below are therefore read from what does ship, the module tree and the symbol table, and each is *inferred* from that evidence, except the page size, which is *established* as software from the ELF symbol size.

| Option | Value | Evidence |
|---|---|---|
| `CONFIG_AGP` | `m` | `agpgart.ko` exists; not in `modules.builtin`; no `agp_*` symbol in `System.map` |
| `CONFIG_AGP_SGI_TIOCA` | `m` | `sgi-agp.ko` (16,432 bytes, depends on `agpgart`), the only SGI module |
| `CONFIG_DRM` | `m` | `drm.ko` in `modules.dep` |
| `CONFIG_DRM_RADEON` | `m` | `radeon.ko` (4,885,456 bytes), PCI aliases include `1002:4e4b` and `1002:4a4d`, not `4e6b` |
| `CONFIG_FB` | `y` | `fb.ko` and the framebuffer helpers are in `modules.builtin`; `register_framebuffer` in `System.map` |
| framebuffer console | `y` | `fbcon_init` and `fbcon_set_*` in `System.map` |
| `CONFIG_VGA_CONSOLE` | `y` | `vgacon.ko` in `modules.builtin`; `vgacon_startup` and the VGA arbiter in `System.map` |
| `CONFIG_DRM_FBDEV_EMULATION` | `y` | `drm_kms_helper.ko` has the `fbdev_emulation` parameter; `drm_client_lib.ko` starts the fbdev client by default; `radeon.ko` calls `drm_client_setup` |
| `CONFIG_FB_RADEON` | `m`, blacklisted | `radeonfb.ko` exists; `modprobe.conf` blacklists it |
| page size | 16 KiB, *established* | `empty_zero_page` has ELF symbol size 16384 in `vmlinux` (`readelf -Ws`); the source declares it `[PAGE_SIZE]` (`include/linux/pgtable.h:2056`, `mm/mm_init.c:64`) |

Retained extracts the table relies on, all from the ISO with sha256 `4fde2ed38816307ff1b33fbcb2a0cb4a97f80de13edfab0aabfa9f107d98d898`:

| Extract | sha256 |
|---|---|
| `vmlinux-7.3.0-epic1-SN2-GPU-eb5ca12536d3-ia64` | `2ffaeef5697badfcbc7d79af4cac2593f7024d6bd6afa14dddf403d4aeb6c021` |
| `modules.builtin` | `d30bdd4c894f7da2d8027cb414e4b29894f721425f8575faf6bbd534d2af2b68` |
| `modules.dep` (the full file; the graphics lines are kept as `modules.dep.graphics`, sha256 `1a7a16a7d7b85001c26896233e680aa0ea9abda32fd97533961796229c7e6bc6`) | `151b5b4e2c46caeab6db03945f6f4c5de4539f91023fcb08dee4fcf554021104` |
| `radeon.ko` | `92cd0808642a9c078f356f3664642ebcfd0aedeb0ea5f02b24522c3e2da4ecc0` |
| `sgi-agp.ko` | `6401ee6982513ab41a249c7a05dcb32764d3ec5536338005a3d6bee28171e13c` |
| `System.map-7.3.0-epic1-SN2-GPU-eb5ca12536d3-ia64` | `ce7bda075c986e3d3ed0654aa85be16b361b2c7e8fd131ad373df198c33dd8d0` |
| `kernel-facts.txt` (version string, no embedded config, symbol facts) | `897bbc6f38550f1a537335f4398f4d8f47fa10cea231d1d1b8bfbc7f0ad7093b` |
| `vmlinux-facts.txt` (second extraction: `vmlinux` hash, the config search) | `260d140bca5a51fd6e549b9c5fdf9170d7f4e3d0192084093cbf0b7e88510b6b` |
| `empty_zero_page-readelf.txt` (the `readelf -Ws` line) | `06628e14ea6f2dd35adb51230e0c3ef49f1684a7af0331f96b8ea1ae985ed8c3` |

**Firmware.** `radeon.ko` asks for `radeon/R300_cp.bin` (R300, R350, RV350, RV380 and the RS400/RS480) through `request_firmware` (`r100.c:1042-1049`, `:1085`); no microcode is built in (no `R300_cp` string in `vmlinux`). The root filesystem has `/lib/firmware/radeon/R300_cp.bin`, 2048 bytes, sha256 `c3e2184fe221a1ee872075fef7e4a1e71860a7f87823801339d5be010d524fe5`, and `R420_cp.bin`, 2048 bytes, `76ca2621fe624524e4c09f4b1e7f71ae84bce435abcb50cc8e52814f7b54ca14`. The initrd holds none of `radeon`, `agpgart`, `sgi-agp` or `radeon/` firmware, so it is read after the root is mounted.

**What the live boot does.** The default menu entry is `modprobe.blacklist=amdgpu,radeon console=ttySG0,38400n8 systemd.unit=multi-user.target`: serial console, radeon not loaded. The ISO's own `radeon-prism.conf` says `softdep radeon pre: agpgart sgi-agp` and `options radeon agpmode=8`, with the comment that without them radeon falls back to PCI mode on these cards and "panics the machine". `modprobe.conf` carries `#options radeon agpmode=-1 no_wb=1`, commented out. Whether an explicit `modprobe radeon` gets past the command-line blacklist is *unknown* (kmod normally applies blacklists to alias-driven loads, so a named load most likely works, *inferred*; one run settles it).

**What gives a framebuffer console.** Only radeon: the kernel has KMS only (see section 1 of the Linux page), the framebuffer console is built in and `drm_client_lib` starts the fbdev client. `radeonfb` is blacklisted and `simpledrm`/`sysfb` need a firmware framebuffer the stock PROM does not provide (no EFI GOP, [the VGA page](../../software/firmware/snprom/efi-vga.md)). Before radeon loads the screen is the legacy VGA text console through the built-in `vgacon`, when the card is left in colour text mode and the legacy ranges are routed.

## 2. The option ROM's physical address at 0xc0000

**Who chooses `0xc0000`.** `pci_fixup_video` (`arch/ia64/pci/fixup.c:30-78`), a class-header fixup for every VGA-class function: when no bridge on the path clears the VGA-enable bit, the function is (or becomes) the default VGA device and its command register enables I/O or memory, **Linux itself** sets the ROM resource to `0xC0000` with length `0x20000` and `IORESOURCE_ROM_SHADOW`, and logs "Video device with shadowed ROM at [mem 0x000c0000-0x000dffff]" (`fixup.c:61-76`). It says nothing about a ROM being there. The SN fixup replaces the resource only when the PROM's per-device record has a non-zero `pdi_pio_mapped_addr[PCI_ROM_RESOURCE]` ("a valid ROM image exists and has been shadowed by the PROM": `arch/ia64/sn/kernel/io_acpi_init.c:440-458`; the non-ACPI path `io_init.c:224-226`). A Prism boot that ends with `0xc0000-0xdffff` therefore means the PROM gave no ROM address (*inferred*; one with a ROM is *unknown*).

**What the PROM or SAL_B put there.** Nothing is known to be written to CPU physical `0xc0000`. The PROM's x86 BIOS emulator copies the first 64 KiB of a ROM to `0xc0000` of its **own** 1 MiB emulated memory ([the VGA page](../../software/firmware/snprom/efi-vga.md#5-option-rom-and-the-x86-bios-emulator)); the EFI copies a ROM into pool memory and does not place it at `0xc0000`. What physical `0xc0000` is on a SHub 1 node (RAM, PROM-owned or compatibility space) is *unknown*; the route is the PROM's EFI memory map and its ROM shadow routine (strings "pciio_pio_addr: ROM shadow failed").

## 3. The card's interrupt: from INTA to a CPU vector

Why the kernel prints "can't derive routing for PCI INT A" and "PCI INT A: no GSI" for every device and still gives the card a working interrupt line, what the PROM programs for it, and what a machine model has to supply. The chip side (which `GEN_INT_STATUS` bits fire, which Linux paths wait for them) is in the voyager repository at `software/linux-sn2/r300-interrupts.md`. Kernel lines are from `eb5ca12536d3` as above. PROM addresses are in `shub1snprom.bin` (snprom 10.54, SAL 5.04, sha256 `51ccf9ad830b85ee6c88d6d73d2512322a86454e63db51c57454679283a34617`, flat at `0xffa00000`); the AML builders are at `0xffb4a210` to `0xffb52b00` ([the table builders](../../software/firmware/snprom/os-handoff-tables.md#1-acpi)).

### 3.1 The two warnings are expected, and the line comes from the PROM

| Step | What happens | Source | Grade |
|---|---|---|---|
| `pcibios_enable_device` calls `acpi_pci_irq_enable` | looks for a `_PRT` entry on the ACPI object of the device's bus (`dev->bus->bridge`: the root bridge for a device on a root bus), evaluated on every lookup | `arch/ia64/pci/pci.c:422-433`, `drivers/acpi/pci_irq.c:200-232` | established |
| No entry on the device's bus or any parent | prints "can't derive routing for PCI INT A" and returns no entry | `pci_irq.c:337` | established |
| No entry, so no GSI | `dev->irq` is above 15, the ISA fallback refuses, "PCI INT A: no GSI" is printed and the function returns 0 with `dev->irq` untouched | `pci_irq.c:439-455` | established |
| `dev->irq` was set earlier from the PROM's record | `sn_acpi_slot_fixup` finds the device's ACPI object by `_ADR` and the bus's `_BBN`, copies the PROM's `pcidev_info` and `sn_irq_info` out of the object's `_CRS` vendor resource, then `sn_pci_fixup_slot` stores `dev->irq = irq_irq` and calls `sn_irq_fixup` | `arch/ia64/sn/kernel/io_acpi_init.c:171-238, 427-460`, `io_common.c:227-272` | established |
| `sn_irq_fixup` | links the record into the per-irq list, reserves the vector, sets the level-triggered flow handler when `irq_int_bit` is not -1, records the target CPU from `irq_nasid` and `irq_slice` and pins the irq's affinity there | `arch/ia64/sn/kernel/irq.c:338-369` | established |
| The driver's `request_irq(dev->irq)` | an ordinary shared request on the "SN hub" chip, whose mask and unmask are empty and whose acknowledge reads `SH_EVENT_OCCURRED` and writes the masked value to the alias register | `irq.c:79-113, 246-256` | established |
| The PCI core's own seed | the PROM also writes the allocated irq into the device's interrupt line register (config byte `0x3c`), so `dev->irq` starts as that value before the fixup | [SAL runtime](../../software/sal/sn2-runtime.md) (PROM store), PCI core | established (PROM store), software expectation (core) |

The warnings therefore say only that the `_PRT` lookup failed. They do not mean the interrupt is unrouted, and `dev->irq` is not changed by them. The console of a model boot of this kernel shows the same four lines for the IOC4, the Ethernet and SCSI functions and the card, an IOC4 irq of 60, and "ACPI: Using platform specific model for interrupt routing" and "register_intr: No IOSAPIC for GSI 52" for the ACPI SCI (all *observed on a model*, so *inferred* for hardware).

### 3.2 What the PROM's ACPI carries for interrupt routing

- **A `_PRT` exists, but on the device objects, not on the root bridges** (*established* that the string is used once; *inferred* that the use is in the device branch only). In the SAL_B code of the image the `_PRT` string is referenced once, at `0xffb4debc` in the routine at `0xffb4dbe0`, and that routine has one caller, `0xffb5148c`, inside the node builder at `0xffb4e170`. The node builder makes both root-bus nodes (name `P%03x`, with `_SEG` and `_BBN`) and device nodes (name `D%03x`, with `_ADR`, `_CRS` and, for a slotted device, `_SUN`); it picks the name at `0xffb4e940` and sends the device case to `0xffb4f0c0` onward, where the `_PRT` call lies after the device's `_ADR`, `_CRS` and `_SUN` (the predicates were not decoded, which is why the branch is *inferred*). The other two node builders, `0xffb4a530` (`_HID`, `_SEG`, `_BBN`, `_CRS`, `P%03x`) and `0xffb4c2b0` (hub and TIO nodes), never reference `_PRT`. The compressed SAL runtime and EFI components were not scanned.
- **Entry content.** The routine returns at once when the device record's interrupt-record pointer (record `+0x58`) is null, so only devices with an interrupt get one. Otherwise it builds one entry: a 32-bit address whose bits 31:16 are the device byte (record `+0x64`) and bits 15:0 the function byte (`+0x65`), the pin read from config byte `0x3d` minus 1, a zero (no link device), and the irq from the interrupt record (`+0x14`), as a byte when it fits. The call that wraps it takes a count of 1 (*inferred*: a one-entry package).
- **Why Linux never sees it.** This kernel evaluates `_PRT` only on the bridge object of the device's own bus. For a device on a root bus that object is the root bridge, which has none; a device object's `_PRT` would be read only for a PCI-to-PCI bridge's secondary bus. So the lookup fails for every device on every root bus, which is the observed result for domains 1 and 0x15.
- **Shape of the tables a model run showed** (*observed on a model*; the PROM generated them): DSDT length `0x53a` (OEM revision `0x20101`), three root bridges (`_SEG` 2, 1 and `0x15`; each with "no secondary bus range in _CRS", so the bus range comes from `_BBN`), four SSDTs (three of `0x95` bytes and one of `0xef`, the larger one *inferred* to be the two-function card). The kernel loaded five AML tables. Nothing in the kernel needs an interrupt controller object: there is no IOSAPIC and no GSI.

A model does not need to emit a `_PRT` for the kernel to work, and adding one on a root bridge would make the kernel register a GSI with no IOSAPIC behind it ("No IOSAPIC for GSI") rather than use the PROM's irq, so a model should leave the PROM's tables as they are.

### 3.3 What the PROM programs when it allocates the card's INTA

Allocator at `0xffb7cf30`, the bridge-type routine for a TIOCA interrupt line (*established* for the stores and masks read; the address operand's source was not traced; its caller and the moment it runs were not traced, so *inferred* to run during the device scan, which is when the PROM writes the irq into config byte `0x3c`). With the line's interrupt record, it:

| Step | Store or call | Grade |
|---|---|---|
| 1 | If the record's irq already has sharers (share count above 1), copies the target NASID and slice from the first record on that irq, so all sharers go to one target | established |
| 2 | Calls the hub provider's allocate method (through the provider table at `+0x28`, here the TIO's) with the node, irq, requested target and an out record. It fills `irq_nasid`, `irq_slice`, `irq_xtalkaddr` and the irq | established |
| 3 | Stores `irq << 56 \| irq_xtalkaddr` to the bridge's `inta_dest_addr` (`+0x38`) for line A, or `intb_dest_addr` (`+0x40`) for line B | established |
| 4 | Clears bits 17 and 19 of `int_mask` (`+0x78`) for line A, bits 18 and 20 for line B, in its cached copy (`bridge +152`) and in the register. After the PROM's earlier write of `0xffff_ffff_ffdf_c01e` these four bits start masked, so allocation is what unmasks the line's interrupt and its multiple-interrupt bit | established |
| 5 | Calls a helper (`0xffb38c60`) with a flag word, a format string, the node, the slice and the address: a trace line (the arguments' shape; the helper was not read) | inferred |

The free path (`0xffb7d370`) sets the same two mask bits again. The kernel never writes `inta_dest_addr`, `intb_dest_addr` or `int_mask` for an interrupt: the TIOCA provider's `force_interrupt` and `target_interrupt` are NULL (`tioca_provider.c:660-667`), so there is no lost-interrupt workaround and no kernel retargeting for a TIOCA line. Only an affinity change reaches the PROM, through `sn_intr_redirect` (`SAL_INTR_REDIRECT`, `irq.c:63-77, 142-147`), and on failure the kernel frees and allocates again (`irq.c:149-176`).

### 3.4 The delivery chain, in order

| # | Hop | What moves | Grade |
|---|---|---|---|
| 1 | The card asserts INTA (level) on the TIOCA's PCI side | `ca_int_status` bit 17 (`inta`) is the status bit for the line; nothing reads it for INTA (the kernel does not, the PROM reads only bit 0) | software definition (bit name); behaviour inferred |
| 2 | The TIOCA, with bit 17 unmasked, sends the vector to the address in `inta_dest_addr` | an 8-byte write whose data carries the vector in bits 63:56; address bits 53:3 of the register | established (register layout and PROM store); inferred (that the data is the register's top byte, and that it is sent once per assertion or repeatedly while asserted) |
| 3 | The address is a slot trigger register of the card's own TIO: `tio_nasid << 40 \| 1 << 38 \| 0x9000_1000 + 0x100 n` | slot n's configuration `0x9000_1080 + 0x100 n` holds `target NASID << 50 \| pid << 4`; its enable `0x9000_1800 + 0x80 n` is 1 | established ([the TIO page](../../devices/tio/bridge-interrupts-prom.md#the-address-one-slot-of-the-tios-own-interrupt-block-software-expectation) for SHub 2, [the SHub 1 TIO page](../../devices/tio/prom-access-shub1.md#2-route-rows-itte-and-error-interrupt-rows-early-init-stores) for this PROM) |
| 4 | The TIO turns the write into an interrupt message for that NASID and processor id | external interrupt, vector from the write's data | inferred |
| 5 | The SHub delivers it to the processor named by the pid (bits 6:0 low NASID, 10:7 slice, 15:11 NASID high) | the CPU takes the vector `irq` as an external interrupt | established for the message layout, inferred for a TIO-originated message ([SHub interrupts](../../devices/shub/interrupts.md#processor-id-and-message-layout-the-prom-uses)) |
| 6 | The kernel's acknowledge reads `SH_EVENT_OCCURRED` and writes the masked value to its alias | reads and writes must be accepted | established (`irq.c:102-113`) |

The TIOCA's error interrupt (vector `0x35`, `SGI_TIOCA_ERROR`; the PROM's `err_int_dest_addr` store at `0xffb7d510` and `int_mask` `0xffff_ffff_ffdf_c01e`) takes the same hops. The kernel's handler makes SAL call `SN_SAL_IOIF_ERROR_INTERRUPT` (`0x02000051`, `tioca_provider.c:552-570`). An error interrupt count of 0 after a healthy boot is the expected value.

### 3.5 What a count of 0 means

An idle boot does not exercise the card's interrupt on any machine. The driver enables the software interrupt only while a fence waiter sleeps, enables a vertical-blank interrupt only for a vertical-blank wait or page flip, and the first thing a fence wait does is read the fence value (voyager `software/linux-sn2/r300-interrupts.md`). So `/proc/interrupts` showing 0 for the card's irq and for the TIOCA error irq after a boot, a framebuffer console or a program that never sleeps on the GPU is the expected result and shows nothing about delivery. A discriminating check is a sleeping fence wait or a vertical-blank wait, with the count read afterwards.

### 3.6 What a machine model must supply, in order

1. **PROM-visible state** (nothing new if the PROM runs as shipped): the device record's interrupt record and the TIOCA, TIO and SHub register stores of 3.3, accepted and read back as the PROM expects ([TIOCA registers](../../devices/tioca/registers.md), [TIO slots](../../devices/tio/prom-access-shub1.md)).
2. **Config space of the card**: interrupt pin `0x3d` = 1 on both functions (each function with a pin has its own interrupt record, *inferred*; two functions on one irq take the share-count path of step 1), and a byte-writable interrupt line register `0x3c` that reads back what the PROM stored.
3. **SAL**: `SN_SAL_IOIF_INIT` returning 0 with status 0, which builds the per-device records and the ACPI objects. `GET_PCIDEV_INFO` is not used on this ACPI path; the records come from the vendor resource. `IOIF_INTERRUPT` is needed only for an affinity change. `IOIF_ERROR_INTERRUPT` only after an error.
4. **ACPI tables**: unchanged PROM output. No `_PRT` on root bridges, no IOSAPIC, no GSI. The `_CRS` vendor resource on each device object must carry the PROM's record pointers, since that is where `irq_irq` comes from.
5. **TIOCA behaviour**: while the PCI INTA line is high and `int_mask` bit 17 is clear, send the vector from `inta_dest_addr` bits 63:56 to the address in bits 53:3; set `int_status` bit 17 (*inferred*, harmless: nobody reads it). The line is level, so a second assertion after the driver cleared the source must send again.
6. **TIO behaviour**: a write to a slot trigger raises the slot's target processor's external interrupt with the write's vector (bits 63:56 of the data); slot target and enable are plain storage.
7. **SHub behaviour**: accept the reads and writes of `SH_EVENT_OCCURRED` and its alias; deliver the vector as an external interrupt to the pid's processor.

### 3.7 Still unknown

| Unknown | Route |
|---|---|
| Whether the PROM writes a `_PRT` for every device object, and its exact AML (package shape, one entry or more) | the AML a running PROM serves (`/sys/firmware/acpi/tables/DSDT` and the SSDTs of a model boot), or a full read of the builder at `0xffb4dbe0` and its wrapper `0xffb5b1f0` |
| Whether INTA is sent once per assertion or repeated while it stays asserted, and what sets and clears `int_status` bit 17 | no shipped software depends on it for INTA; a TIOCA specification, which is not held |
| What the TIO's slot trigger does with data that has a vector but no processor field, and whether it forwards the vector unchanged | a TIO specification, or the TIO side of the PROM's own error-interrupt handling |
| Which irq the PROM gives the card (63 was reported on a model boot) and which slot it takes | depends on the order of allocations; an observation of `/proc/interrupts` per device on a boot |

## 4. Checks in the image and the tree

- Third-party report: the commit messages of `44674bf1b75a` and `eb5ca12536d3` say the pair was tested on a Prism with two FireGL X3 (R420) cards through the TIOCA, and that the firmware had enabled AGP. This is *inferred* evidence for R420 only; nothing reports an R350 under this kernel.
- The ISO kernel differs from `641358e48ce9` (the earlier read) in the AGP, TIOCA and radeon directories only by the VRAM change in `r300.c`.

## Still unknown, and what would settle it

| Unknown | Route |
|---|---|
| Whether `modprobe radeon` is stopped by the command-line blacklist | one run of the image |
| Whether the PROM reports TIOCA revision A, which decides whether Linux reads `control2` back after each GART update | a PROM bus-record read |
| What a real PROM puts at physical `0xc0000` and in its per-device ROM record for a TIOCA function with a ROM | the PROM's per-device record builder and ROM shadow routine; a boot log of a Prism |
