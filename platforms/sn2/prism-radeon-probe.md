# Silicon Graphics Prism: what Linux radeon needs from an AGP R350 at probe, and what the live ISO's kernel contains

What the DRM `radeon` driver reads and requires, in order, when it binds an AGP R300-family card behind a TIOCA, and what the T2 Prism ISO's kernel provides to do it. The bridge side is on [the TIOCA GART and AGP page](../../devices/tioca/gart-and-agp.md); the card differences between the R350 and R420 boards are on [the R420 and R350 page](prism-r420-vs-r350.md); what the PROM and EFI do for the card is on [the pipe page](prism-pipe-enumeration.md) and [the VGA page](../../software/firmware/snprom/efi-vga.md); what happens after the probe, from connector detection to the framebuffer, is on [the modeset page](prism-radeon-modeset.md).

**Grades.** *established*: read in a public source file or in a file of the shipped image (software definitions, never silicon measurements). *software expectation*: what Linux needs to work. *inferred*: reasoned, reason given. *unknown*: not settled, with the route. *observed* is not used: no real-hardware capture of a Prism is held. Sources: Linux `linux-sn2` commit `eb5ca12536d3551d919e5cb07a8b8eb0c2eafe03` (2026-10-31), the exact kernel on the ISO (its version string embeds `eb5ca12536d3`); line numbers below are from it. The ia64 SN2 code left Linus' tree in 6.7, so no kernel.org tag carries this driver pair. The ISO is `t2-sn2-prism-oct26.iso`, sha256 `4fde2ed38816307ff1b33fbcb2a0cb4a97f80de13edfab0aabfa9f107d98d898`, read through its ISO 9660 members and its SquashFS root with an archive tool. Nothing from it was run.

## 1. The ISO's kernel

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

**What gives a framebuffer console.** Only radeon: the kernel has KMS only (section 2), the framebuffer console is built in and `drm_client_lib` starts the fbdev client. `radeonfb` is blacklisted and `simpledrm`/`sysfb` need a firmware framebuffer the stock PROM does not provide (no EFI GOP, [the VGA page](../../software/firmware/snprom/efi-vga.md)). Before radeon loads the screen is the legacy VGA text console through the built-in `vgacon`, when the card is left in colour text mode and the legacy ranges are routed.

## 2. KMS only

`kms_driver` has `DRIVER_GEM | DRIVER_RENDER | DRIVER_MODESET` (`radeon_drv.c:596-598`); every legacy user-mode-setting DRM ioctl is `drm_invalid_op` (`:560-579`); `modeset=0` (or `nomodeset`) fails module init (`:629-633`). After `drm_dev_register`, `drm_client_setup` (`:361`) starts the fbdev client. Software expectation, established as source.

## 3. Probe and init, in order

1. **Match and enable** (`radeon_drv.c:305-368`). The alias `1002:4e4b` is `CHIP_R350` (`drm_pciids.h:85`); `1002:4a4d` is `CHIP_R420` (`:61`). The secondary function (`4e6b`) matches nothing and is left alone.
2. **AGP detection** (`radeon_kms.c:114-130`): a function with an AGP capability gets `RADEON_IS_AGP` and `radeon_agp_head_init` (`radeon_agp.c:130-160`), which asks `agp_find_bridge`/`agp_backend_acquire` for the bridge `sgi-agp` registered on the card's bus.
3. **Device init** (`radeon_device.c:1279-1470`). `agpmode` defaults to -1, and -1 forces PCI GART mode for an AGP card (`:1341-1343`); `agpmode=8` keeps AGP. The DMA mask is 32 bits on AGP (`:1362-1364`). The register block is BAR 2 (`:1399-1402`); the first I/O BAR is mapped, and a missing one only logs (`:1411-1419`); VRAM is BAR 0 (`r100.c:2811-2812`). `vga_client_register` needs a VGA-class function (`:1427`).
4. **R300 init** (`r300.c:1511-1598`) reads before writing: `GENMO` byte `0x3c2`, whose VGA RAM enable it clears, which **removes the posted VGA text mode** (`r100.c:3853-3858`); `CP_CSQ_CNTL`, `CP_RB_CNTL` and `SCRATCH_UMSK` (written back as 0 only if non-zero, `r100.c:4026-4042`); the BIOS (section 4); then `RBBM_STATUS` (`0xe40`): the soft reset in `r300_asic_reset` (`r300.c:415-470`) is skipped unless bit 31 (`GUI_ACTIVE`) is set.
5. **Posted test** (`radeon_device.c:657-770`, `r300.c:1545-1546`): the card counts as posted if `CRTC_GEN_CNTL` (`0x50`) or `CRTC2_GEN_CNTL` (`0x3f8`) has bit 25 set, or, failing that, if `CONFIG_MEMSIZE` (`0xf8`) is non-zero. Unposted with a BIOS, the driver runs the combios init tables; unposted without one it prints "Card not posted and no BIOS" and **the probe fails**. Radeon never posts a card by itself.
6. **AGP init** (`radeon_agp.c:220-352`). It needs an aperture of at least 32 MiB (`:245`), reads the card's STATUS through MMIO `0x0f5c` for chips up to RV350 (`:257-258`; MMIO `0x0f60` is COMMAND; the names carry a "PCI" comment because the register block mirrors the config space at `+0xf00`), and forms `agp_status = (STATUS | 8) & bridge_mode`. The OR forces the AGP 3.0 bit, which the bridge mode `0x7d00023a` also has, so `is_v3` is true whatever the card reports; `agpmode=8` then overrides the default rate the status bits would pick (`:288-296`). The card does **not** need to report 8x in STATUS for `agpmode=8` (an earlier page said it did; that was wrong). The mode handed to `agp_enable` is `0x7d00022a` (`:303-329`). The GTT becomes the aperture: base `0x80000000`, 1024 MiB (`:337-342`). R420 skips the status read (`:259-260`). If AGP init fails the driver drops to PCI GART (`radeon_asic.c:154-177`): the path the ISO's configuration file warns about.
7. **Memory controller** (`r300.c:475-507`, `r100.c:2806-2845`). Reads `MEM_CNTL` (`0x140`) bits 1:0 for the channel count (0 gives 64 bit, 1 gives 128, 2 gives 256, anything else 128), `CONFIG_APER_SIZE` (`0x108`) and `CONFIG_MEMSIZE` (`0xf8`; zero is replaced by 8 MiB and written back). The R350 predates the RV350 branch of `r100_get_accessible_vram`, so it reads PCI header type byte `0x0e` and, for a multifunction function, limits visible VRAM to `CONFIG_APER_SIZE` (`r100.c:2768-2804`). On SN2 the kernel places VRAM at memory-controller address 0 (`r300.c:494-501`, the ISO kernel's own change, because the 64-bit PIO base from `pci_resource_start` would land inside the TIOCA's PCI GART range). Then `MC_FB_LOCATION` (`0x148`), `MC_AGP_LOCATION` (`0x14c`), `AGP_BASE` (`0x170`) and `AGP_BASE_2` (`0x15c`) are written (`r300.c:1343-1362`), and `MC_STATUS` (`0x150`) bit 4 is polled for up to 100 ms (`:346-360`).
8. **Start-up** (`r300.c:1379-1444`). `SCLK_CNTL` is read-modify-written through the PLL index and data pair; `GB_TILE_CONFIG` is written (two pipes for `4e4b`, `r300.c:367-374`); GUI idle is polled (`RBBM_STATUS` FIFO count in bits 6:0 must reach 64, then bit 31 must clear; `r100.c:2519-2535`, 100 ms each); `DST_PIPE_CONFIG` is read-modify-written; `BUS_CNTL` gets bus-master.
9. **Microcode, ring and tests** (`r100.c:1017-1263`, `:3675-3705`). 2048 bytes of microcode go in as 256 pairs through `CP_ME_RAM_ADDR`, `CP_ME_RAM_DATAH` and `CP_ME_RAM_DATAL`. The 1 MiB ring (`radeon_ring.c:397-406`), the writeback page and the indirect-buffer pool are in the GTT domain, which on AGP is system memory **inside the aperture**: the card fetches its own ring through the GART, so no GART fetch means no CP. Writeback is off on AGP (`radeon_device.c:502-504`), so progress is polled. `r100_ring_test` writes `0xCAFEDEAD` to a scratch register, emits a packet that stores `0xDEADBEEF` there, and polls it for up to 100 ms; the indirect-buffer test does the same through an indirect buffer. A failure fails the start-up, acceleration is turned off, and `radeon_device_init` retries once with PCI GART (`radeon_device.c:1443-1453`).
10. **Interrupt** (`radeon_irq_kms.c:209-210`, `:238-246`): a shared handler on `pdev->irq`, the legacy line the PROM supplied; MSI is refused for families before RV380 and on AGP. `GEN_INT_CNTL` is written and `GEN_INT_STATUS` read.
11. **Modeset without a BIOS** (`radeon_display.c:855-880`): non-AVIVO chips use the generic connector table (`radeon_combios.c:1435-1621`). For a card that is not mobile and has two CRTCs it makes three connectors: DVI-I-1 (internal TMDS and the TV DAC, DDC on `GPIO_DVI_DDC` `0x64`, hot-plug pin 1), VGA-1 (primary DAC, DDC on `GPIO_VGA_DDC` `0x60`) and SVIDEO-1 (TV DAC, no DDC). DDC is bit-banged over the two GPIO registers; with no answer a connector reads **disconnected** unless the DAC load-detect comparators say otherwise, and a disconnected output gives no mode and so no framebuffer, which is the "Cannot find any crtc or sizes" state; the connector, DDC, load-detect, EDID and mode-set details are on [the modeset page](prism-radeon-modeset.md). Clocks come from "generic clock info" (`radeon_clocks.c:221-275`): reference 2700 (27 MHz), the pixel PLL reference divider read from `PPLL_REF_DIV` bits 9:0 (12 if below 2), the system and memory dividers from `M_SPLL_REF_FB_DIV`, and engine and memory clocks computed from PLL reads, so those PLL registers must hold a sane clock set-up (reading 0 only prints a bandwidth warning). The legacy CRTC PLL code **loops without a bound** on the `PPLL` `ATOMIC_UPDATE_R` bit before it sets the write bit (`radeon_legacy_crtc.c:232`, `:259`) and polls up to 10000 reads for it to clear afterwards (`:213-226`, `:239-252`): the bit must clear after the write bit is set or the mode set hangs.

## 4. What radeon needs from the option ROM

Sources tried, in order (`radeon_bios.c:708-758`): ATRM, ACPI VFCT, a copy at the start of VRAM, the PCI ROM BAR (`pci_map_rom`, `:84-111`), the disabled-ROM trick, a platform ROM. An image must start `0x55 0xaa`, have an x86 PCI data structure and a non-zero header pointer at `0x48`; `ATOM` or `MOTA` at header + 4 means AtomBIOS, anything else legacy combios. The R300 path **rejects AtomBIOS** (`r300.c:1529-1531`) and, with no BIOS at all, carries on for non-AVIVO chips (`:1525-1528`).

So an R350 can run with **no option ROM only if the card is already posted** (section 3 step 5): it then uses the generic connector table and clock defaults. Linux's own ia64 fixup, not the PROM, sets the ROM resource to physical `0xc0000` for a VGA-class function; what is there and what the missing ROM costs are on [the modeset page](prism-radeon-modeset.md#8-the-option-rom-and-physical-0xc0000). Otherwise a combios ROM must be present and its ASIC-init and PLL-init tables (`radeon_combios.c:3305-3320`) must run. The stock PROM runs the ROM itself for a VGA-class function (SAL_B's BIOS emulator, [the VGA page](../../software/firmware/snprom/efi-vga.md)); whether it does so for a TIOCA bus is unknown there. Software expectation.

## 5. Checks in the image and the tree

- Third-party report: the commit messages of `44674bf1b75a` and `eb5ca12536d3` say the pair was tested on a Prism with two FireGL X3 (R420) cards through the TIOCA, and that the firmware had enabled AGP. This is *inferred* evidence for R420 only; nothing reports an R350 under this kernel.
- The ISO kernel differs from `641358e48ce9` (the earlier read) in the AGP, TIOCA and radeon directories only by the VRAM change in `r300.c`.

## Still unknown, and what would settle it

| Unknown | Route |
|---|---|
| Whether a real R350 (or FireGL X2) under this kernel posts, enumerates and passes the ring test | a boot log of one; none held |
| The capability offset and STATUS value of the real card | a PROM console print or `lspci -vv` on a Prism; `0x0f5c` and `0x0f60` imply the capability at configuration offset `0x58` (*inferred* from the register names, not a source) |
| The real card's ROM and whether it is combios | a ROM image; none held |
| Whether `modprobe radeon` is stopped by the command-line blacklist | one run of the ISO |
| Whether the PROM reports TIOCA revision A, which decides whether Linux reads `control2` back after each GART update | a PROM bus-record read |
