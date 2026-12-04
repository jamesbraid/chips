# Linux on the Prism beyond the EFI Shell: kernel and image source, the TIO bring-up it needs, and the "7.0.0-SN2-GPU" note

Question. After the SHub 1 PROM reaches `Shell>` on a Prism, which kernel and image boot Linux there, where do they come from, what do the TIOCA and TIOCP need from the machine for Linux to bring them up, and is the note "kernel 7.0.0-SN2-GPU" right?

**Sources.** The T2 Prism ISO (`t2-sn2-prism-oct26.iso`, sha256 `4fde2ed38816307ff1b33fbcb2a0cb4a97f80de13edfab0aabfa9f107d98d898`, 4,184,461,312 bytes, posted to a Discord channel on 2026-11-03): its `boot/grub/grub.cfg` and `boot/vmlinux-7.3.0-epic1-SN2-GPU-eb5ca12536d3-ia64` extracted and read here (sha256 `2ffaeef5697badfcbc7d79af4cac2593f7024d6bd6afa14dddf403d4aeb6c021`, matching [the binaries list](../../references/ia64-binaries.md)); `ia64-linux-gnu-nm` and `strings` on that file. The community tree `https://github.com/nsafran1217/linux-sn2`, read at commit `eb5ca12536d3` (the ISO's kernel) and tag `v7.3-rc3-epic1-sn2-gpu` (`69571599c577`, the tag the earlier pages cite), with the three kernel tags `v7.0-epic2-sn2-gpu` (`cf436192c70f`), `v7.1-epic2-sn2-gpu` and `v7.2-epic3-sn2-gpu`. The author's public blog posts (nsafran.com): SN2 support, the T2 install and the GPU fixes. Nothing was run and no hardware was read.

**Grades.** *established*: read in the binary, listing or source. *software expectation*: what the kernel needs, never a silicon fact. *inferred*: reasoned. *unknown*: not settled, with the route.

## 1. Kernel and image source

| Item | What it is | Grade |
|---|---|---|
| Kernel tree | linux-sn2, a fork of the `linux-ia64` `master-epic` tree that re-adds `arch/ia64/sn/` (removed from mainline in v5.4) to a current kernel. SN2 support is chosen at compile time: an SN2 kernel does not run on a generic ia64 machine and the reverse (the author's post) | established (post, tree) |
| Kernel on the Prism ISO | Version string `Linux version 7.3.0-epic1-SN2-GPU-eb5ca12536d3-ia64 (nathan@NathanPC) (ia64-linux-gcc (GCC) 14.2.0, GNU ld (GNU Binutils) 2.42) #380 SMP Sun Nov 1 19:29:21 EST 2026`, read from the extracted `vmlinux`. The commit `eb5ca12536d3` ("drm/radeon: use MC address 0 for VRAM on SGI Prism", 2026-10-31) is the tip of the tree's `master-epic-sn2-gpu` branch, on `v7.3`; `localversion-epic` there is `-epic1` and the Makefile gives `7.3.0` with no `-rc`. `-SN2-GPU` is the builder's local-version suffix, not in the tree | established |
| It is not the tag the earlier pages read | `69571599c577` (tag `v7.3-rc3-epic1-sn2-gpu`, 2026-10-10) is on a different line: it is not an ancestor of `eb5ca12536d3` (merge base `f6690a400deb`) and lacks the commits of section 3 | established |
| Boot entry | `grub.cfg`: `linux /boot/vmlinux-7.3.0-epic1-SN2-GPU-eb5ca12536d3-ia64 modprobe.blacklist=amdgpu,radeon console=ttySG0,38400n8 systemd.unit=multi-user.target`, `initrd /boot/initrd-...`; second entry chain-loads the disk's `efi/boot/boot*.efi`. The ISO's `efi/boot/bootia64.efi` is 1,277,952 bytes | established |
| Image | T2 SDE "26-svn" desktop remaster for ia64, installable media with a live mode; one more kernel build (`...-419986bac12b-ia64`) sits in its root filesystem. No `.config`, `/proc/config.gz` or `IKCFG` marker | established (listing recorded in [the binaries list](../../references/ia64-binaries.md); `IKCFG` has no match in the extracted kernel's strings, re-checked here) |
| Other SN2 kernels | SLES 9 SP3 with ProPack 4 SP3 `2.6.5-7.244-sn2`; ProPack 4 SP4 extensions `2.6.5-7.308-rtgfx` (`CONFIG_AGP_SGI_TIOCA=m`) with `fglrx` 8.12.1, the era-correct Prism software ([Prism page](../../platforms/sn2/prism.md#software-sgi-shipped)); Debian 7.11 `3.2.78` ([3.2 I/O discovery](sn2-io-discovery-3.2.md)); the community 7.0 kernel (section 3) | established |

## 2. Verdict on "kernel 7.0.0-SN2-GPU"

- **Refuted for the Prism image.** The kernel the Prism ISO boots is `7.3.0-epic1-SN2-GPU-eb5ca12536d3-ia64`, read from the binary above. No file of the ISO names `7.0.0`.
- **Right about a different artefact.** `7.0.0-epic2-SN2-GPU` follows the same naming and exists: tag `v7.0-epic2-sn2-gpu` has `VERSION = 7`, `PATCHLEVEL = 0`, `SUBLEVEL = 0` and `localversion-epic` `-epic2` (read in the tree). The record of the Altix 350 Debian 7 root disk names it as that disk's kernel (the disk's own README names tag `v7.0-epic2-sn2-gpu`; the kernel was not re-opened here). That is the 350's kernel; it predates every Prism-specific commit (all dated 2026-10-31 and 2026-11-01).
- **"Config lists `SGI_TIOCX=y`".** For the ISO kernel it holds as a symbol fact: `tiocx_init` is a built-in initcall (`__initcall__kmod_tiocx__369_560_tiocx_init5`) and the `tiocx_*` functions (`tiocx_match`, `tiocx_reload`, `tiocx_irq_alloc`, `tiocx_swin_base` and others, 8 text symbols) are in the symbol table; the config itself is not shipped, so `=y` is inferred from the symbols. For the 7.0.0 kernel it was not checked. And TIOCX is not what binds the TIOCA: `CONFIG_SGI_TIOCX` is the FPGA-port driver (`depends on IA64_SGI_SN2`, "fpga devices attached to your TIO", `drivers/sn/Kconfig`); the TIOCA is served by the provider `tioca_init_provider` (built in: present in `nm`) and the AGP module `sgi-agp` (`CONFIG_AGP_SGI_TIOCA`, a module on the ISO).
- Symbols on the ISO kernel that matter here (established, `nm`): `tioca_init_provider`, `tioce_init_provider`, `pcibr_init_provider`, `ice_error_init`, `sn_io_acpi_init`, `sn_pci_provider`, `sn_system_serial_number_string`, `tioca_gart_found`, `tioca_list`, and the strings `TIOCA error` and `SN_TIO_error`.

## 3. What the Prism-era kernel changed (commits after the tag the earlier pages read)

Established from the tree, commit messages quoted by meaning. The author's messages say the checks ran on a real Prism with two FireGL X3 cards (R420) behind a TIO CA and on an Altix 350, and give them the weight of the author's report, not of an independent run.

- **ACPI order fixed** (`93aceb2194cb`, `552316bf6e45`, 2026-11-01). `sn_set_io_os_features()` now runs in `setup_arch`, right after the early console and before the first `acpi_table_init()`: `early_sn_setup()`, then OS features `OSF_PCISEGMENT_ENABLE` and `OSF_ACPI_ENABLE`; the second `acpi_table_init()` is gone. `sn_io_acpi_init()` runs from `acpi_init()` after the namespace loads and before the root buses bind, and returns at once on a PROM without ACPI IO support. This removes the `AE_NO_ACPI_TABLES` failure that [the early-boot page](sn2-early-boot.md#second-table-pass-and-the-dsdt) traced on the older line; a model run against this kernel does not hit it. The message says the ACPI path was tested on a machine with PROM 5.04: PCI, SCSI, IOC4 and tg3 came up and it reached a login.
- **Prism evidence in the messages.** "Tested on a Prism ... DSDT rev 0x20101" (`641358e48ce9`): the Prism's PROM presents the DSDT with a body, so the ACPI path is the real Prism's. "On a Prism ... firmware enables AGP" (`44674bf1b75a`): the PROM leaves AGP enabled on the card, so `sgi_tioca_agp_enable` only logs and sets FastWrite. Both are the author's observations of hardware, rated inferred here.
- **Prism graphics fixes**: `agp/sgi` (do not use the list iterator after the loop, accept the TTM memory types, enable AGP if firmware did not), `ia64/pci` (the boot VGA bus gets its own I/O space, `arch/ia64/pci/pci.c`), `drm/radeon` (VRAM at MC address 0 on SN2, because a 64-bit PIO base with NASID bits lands inside the TIO CA's GART range at `0xc0000000`).
- **Removed**: `arch/ia64/sn/kernel/plx_bridge_fixup.c` (the PLX 8112 window fix-up needed on the Altix 350 PIC riser for PCIe GPUs); `24d78bf62c12` leaves the PROM-programmed bridge window alone on a PROM without ACPI IO support.
- `arch/ia64/sn/pci/tioca_provider.c` and `pcibr_provider.c` are unchanged between the tag and the ISO kernel, so the register-level Linux facts in the TIO and TIOCA pages (read at the tag) hold for the ISO kernel.

## 4. What Linux needs of the machine for a Prism with TIOCA and TIOCP

Software expectation, in kernel order. Register detail is on the linked pages; this is the list the model has to satisfy.

The registers the kernels read and write themselves, outside SAL (SHub RTC, IPI, interrupt event, PIO write status, TLB purge, LEDs, TIOCA, TIOCP, TIOCX, BTE), with the value each needs and what a wrong one does, for the SLES 9 and ProPack 2.6.5 kernels, 2.6.18 and the ISO kernel, are on [the direct-access page](prism-linux-mmio.md).

1. **Early console and SAL.** `early_sn_setup()` finds the SAL entry; `console=ttySG0,38400n8` is the L1 serial console ([L1 requests](../firmware/snprom/l1-requests.md)). SAL `SET_OS_FEATURE_SET` is called first, features 3 then 2; the PROM answers by rebuilding the DSDT and SSDTs (unless the PROM variable `NoACPIIO` is set: [PROM variables](../firmware/snprom/efi-boot.md#prom-variables), which then selects the direct SAL walk with `0x55`, `0x56`, `0x57`).
2. **SHub and TIO nodes.** The kernel's own tables come from ACPI SRAT and SAL `GET_SN_INFO` (`0x1e`). A TIO appears as an `SGITIO` ACPI device (ACPI path) or through `SN_SAL_IOIF_GET_HUBDEV_INFO` `0x55` (direct path), with an odd NASID and widget identities in the hub record. `sn_common_hubdev_init` calls `ice_error_init`: shared interrupt vector `0x36`, handler SAL `SN_SAL_HUB_ERROR_INTERRUPT` `0x02000060`. [TIO page](../../devices/tio/README.md).
3. **Buses.** Each bus: ASIC type (3 TIOCP, 4 TIOCA, 2 PIC), widget number, segment and bus numbers, legacy windows, base address: SAL `0x56` (direct) or ACPI vendor `_CRS` resources (ACPI path, finished by SAL `0x5f`). A TIOCA bus is refused below SAL revision `0x0406` on SHub 1.
4. **Devices.** PCI configuration through SAL `0x01000010` and `0x01000011`; per-device records (`pcidev_info`, `sn_irq_info`) from SAL `0x57` or the ACPI resources; interrupt allocation SAL `0x4a`; the device read-ordering list SAL `0x5a`.
5. **TIOCA bring-up** (`tioca_bus_fixup`, then `tioca_gart_init`): plain read/write storage for `control1` (`+0x08`), `control2` (`+0x10`), `int_status_alias` (`+0x58`), `mult_error_alias` (`+0x68`), `int_mask` (`+0x78`), `gart_aperature` (`+0x28`), `gart_ptr_table` (`+0x200`), then `+0xe8` read by `tioca_dma_d48`; error vector `0x35` handled by SAL `SN_SAL_IOIF_ERROR_INTERRUPT` `0x02000051`. Sequence and values: [Prism page](../../platforms/sn2/prism.md#bring-up-order-established-as-the-code-order) and [TIO page 15.3](../../devices/tio/prom-access-shub1.md#153-what-the-prom-and-the-efi-do-to-a-tioca-after-the-identification-read). The AGP module then reads and writes the card's AGP registers; the PROM is expected to have enabled AGP (author's observation).
6. **PIC or TIOCP bring-up** (`pcibr_bus_fixup`): copy and map the PROM's record, error vector `0x33`, one read-modify-write of `control` bit 21, then per device the translation entries, the interrupt-pin and force-pin stores and the flush read. The attach order against the TIOCA's is [storage-attach-order.md](../../devices/tioca/storage-attach-order.md); the register-level TIOCP contract is [the storage contract](../../devices/tiocp/storage-contract.md).
7. **Time.** The local SHub's RTC advances at the `SAL_FREQ_BASE` type 2 rate; no TIO counter is read ([TIO counter](../../devices/tio/rtc.md)).
8. **Serial number.** `/proc/sgi_sn/system_serial_number` uses SAL `0x02000038` ([L1 system serial](../firmware/snprom/l1-system-serial.md)); nothing else needs it.
9. **Graphics, if wanted.** `radeon` with `agpmode=8` and `agpgart` plus `sgi-agp` loaded first, or the card falls to PCI mode and the machine panics (the ISO's `radeon-prism.conf`); the GRUB entry blacklists `amdgpu` and `radeon`, so a serial login does not touch the card.

## 5. Implementer checklist

1. Boot the ISO kernel, not the tag the earlier pages read, if the aim is a Prism login: it carries the ACPI order fix and the Prism graphics fixes.
2. A serial login needs sections 4.1 to 4.4 and 4.7. TIOCA registers are touched only when `tioca_bus_fixup` runs, at the bus fix-up (before any storage driver) and by `sgi-agp` and `radeon` later.
3. Provide the TIO hub record with odd NASID, ACPI `SGITIO` (or SAL `0x55`), and bus records of type 4 for the TIOCA and type 3 or 2 for the buses that carry storage.
4. Keep the TIOCA registers above as plain storage; vector `0x35` and `0x36` need a SAL error handler that returns 0.
5. Set `NoACPIIO` in the PROM variable store only to force the direct SAL walk; the Prism's own PROM presents DSDT `0x20101` (author's observation).

## Still unknown, and what would settle it

- **Which Prism shape and PROM the author's "Tested on a Prism" runs used, and which build of the PROM.** Route: the author's repository issues or logs, or a boot log of the machine.
- **Whether the 7.0.0 kernel's config has `SGI_TIOCX=y`, and what the 350 disk's kernel is.** Route: extract `/boot` from the Debian 7 root disk record and read its `System.map` or config.
- **Whether `NoACPIIO` is set on real Prisms.** Route: a captured `/proc/sgi_sn` or boot log with the `ACPI  DSDT OEM Rev` line.
- **What a TIOCP-based Prism deskside bus presents to the kernel** (type 3 bus records, flush list). Route: a deskside boot log.
- **The kernel configuration of the Prism ISO.** Route: the T2 build scripts (`sn2-kernel-tools`) or the author's release asset; the vmlinux carries no config.
