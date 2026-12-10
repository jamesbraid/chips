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

## 3. Checks in the image and the tree

- Third-party report: the commit messages of `44674bf1b75a` and `eb5ca12536d3` say the pair was tested on a Prism with two FireGL X3 (R420) cards through the TIOCA, and that the firmware had enabled AGP. This is *inferred* evidence for R420 only; nothing reports an R350 under this kernel.
- The ISO kernel differs from `641358e48ce9` (the earlier read) in the AGP, TIOCA and radeon directories only by the VRAM change in `r300.c`.

## Still unknown, and what would settle it

| Unknown | Route |
|---|---|
| Whether `modprobe radeon` is stopped by the command-line blacklist | one run of the image |
| Whether the PROM reports TIOCA revision A, which decides whether Linux reads `control2` back after each GART update | a PROM bus-record read |
| What a real PROM puts at physical `0xc0000` and in its per-device ROM record for a TIOCA function with a ROM | the PROM's per-device record builder and ROM shadow routine; a boot log of a Prism |
