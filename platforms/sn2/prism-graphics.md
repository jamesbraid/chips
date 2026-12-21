# Silicon Graphics Prism graphics: scoping note

What a Prism's graphics hardware is, which windows and registers the firmware and Linux touch to bring a display up, what we
already hold, which existing work could stand in for the chip, and the smallest first thing to build. This page adds the
chip-level and driver-level view to the attachment facts already on [the Prism overview](prism.md#graphics-attachment) and
[graphics attachment](graphics-attachment.md); where those pages already state a fact it is linked, not repeated.

Ratings: **established** (read in full in a document, public source or shipped binary), **software expectation** (what public
driver or firmware code needs; never a silicon fact), **inferred** (reasoned; the reason is given), **unknown** (the route that
would settle it is in the last section). **Observed** and **approximation** are as in [AGENTS.md](../../AGENTS.md). A third-party report (a commit message or blog post) is inferred at best.

Sources: the SGI Prism guides cited on the Prism pages (printed page numbers; PDF page equals printed page for 007-4751-001 and
007-4701-003 p.23 is PDF 45); `007-4751-001` *Obtaining Maximum Performance on Silicon Graphics Prism Visualization Systems*;
Linux at `db2ddb871435` (`drivers/gpu/drm/radeon`, `include/drm/drm_pciids.h`) and the public
`linux-sn2` tree (commit `eb5ca12536d3`, patch read from its commit page); the PCI ID list snapshot of 2026-10-01; the held T2
Prism ISO read in place (`rootfs.sqf` listing and a few small files; nothing copied); [voyager](https://github.com/jamesbraid/voyager)
at `699afa97` (`devices/display/r350-r420-delta.md`, `software/linux-sn2/prism-driving.md`, `software/model-contract/`).
No hardware was read and nothing was run.

## 1. What the hardware is and how it attaches

| Shape | Pipes | Board | GPU | Grade |
|---|---|---|---|---|
| Deskside | 1 or 2, slots AGP-5 and AGP-6 (007-4772-001 pp.7, 19, 25) | none named in the guide | unknown: no document names a chip for the deskside board | established for pipes; unknown for GPU |
| Power | 1 to 2 XG2N modules, 2 or 4 pipes (007-4701-003 pp.60, 61) | FireGL X2PRO-256 or X3-256 (007-4701-003 p.iii, Figs 1-1, 1-2, pp.3, 4) | X2PRO: R350; X3: R420 | established (boards); inferred (chips) |
| Team | 2 to 4 XG2N modules, 4 to 8 pipes (same tables) | same | same | same |
| Extreme | up to 8 pipes in a rack; the system limit is 8 pipes and 128 CPUs in -001 (007-4774-001 printed p.57, PDF 83) but 256 CPUs and 16 pipes in -002 (007-4774-002 printed p.57, PDF 85), whose own chapter intro says 128 CPUs (printed p.55, PDF 83) | same XG2N | same | established as printed; the two editions disagree |

- **GPU identity.** Established: SGI's sample `lspci` for a Prism pipe (read in 007-4701-003, printed p.23; the other editions were not re-read
  p.23) shows per pipe a VGA-class function `Radeon R350 NG [FireGL X2]` and a display-class function
  `Radeon R350 [FireGL X2] (Secondary)`, on two buses (`11:01.x` and `12:01.x`) with `(rev xx)`; it is a documentation sample,
  not a capture. The PCI ID list names `4e4b` "R350 GL [FireGL X2 AGP Pro]" and `4a4d` "R420 GL [FireGL X3-256]"
  (snapshot of 2026-10-01), and Linux maps both (`include/drm/drm_pciids.h` lines 85, 61: `CHIP_R350`,
  `CHIP_R420|RADEON_NEW_MEMMAP`). The list has no `(Secondary)` row for either FireGL part, so the secondary function's device ID
  is unknown. **Inferred:** X2PRO-256 is `1002:4e4b` (R350) and X3-256 is `1002:4a4d` (R420), by the guide sample, the
  driver table rows and the name match; the first PCI ID read from a Prism settles it. A kernel commit message states that
  the author tested "a Prism with two FireGL X3 (R420) cards through the TIO CA" (`eb5ca12536d3`, 2026-10-31): inferred, not independent
  evidence and no `lspci` is printed. No Prism guide says which board a deskside carries.
- **Memory.** 256 MB per board: 128 MB framebuffer and 128 MB retained-object memory; `/proc/dri/0/umm` shows a free AGP aperture of
  1065091072 bytes (007-4751-001 p.5). Established as text.
- **Bus.** Established: SGI's `gfxtopology` prints the bus type `agp` for every pipe (007-4751-001 pp.18, 19: `g @ 001c02/1/agp/0a`;
  the field table says the device number is `0a`, and the XFree86 bus ID is `PCI:23:0:0`). The deskside guide says AGP 4X/8X
  (007-4772-001 p.26). Three device numbers appear for the same slot (`01` in the lspci sample, `0a` in the `gfxtopology` location,
  `0` in the XFree86 ID and in the 2019 boot log at `0006:00:00.0`); they are different notations or different samples, and which
  is the PCI device number is unknown.
- **Bridge.** The AGP bridge is the TIOCA: PCI bus provider type 4, chiplet part `0xe020`, a corelet of a TIO
  ([TIOCA](../../devices/tioca/README.md), [Prism overview](prism.md#graphics-attachment)); established as Linux and PROM code,
  inferred that the Prism guides' AGP slots use it (no guide names it). The XG2N is the 2U module that carries the pipes; it is not
  a bridge. "XG2N corelet" is therefore the TIOCA corelet of the TIO on the XG2N's riser. Which riser: the parts index lists "AGP Riser
  for Prism Dual TIO Riser" and "AGP Riser for Onyx4/Prism" (see the overview); two TIOs per dual riser, one per pipe, is inferred.
  How many TIOCAs an XG2N has is unknown; the kernel simply makes one bus per PROM bus record.
- **Pipes behind buses.** One pipe per bus: "Bus 1 slot 1 (Pipe 0)" and "Bus 2 slot 1 (Pipe 1)" (007-4701-003 p.3), and the lspci sample
  uses two buses. Established as figure text. A pipe is two PCI functions (primary VGA and secondary display, inferred from the
  sample; the 2019 log shows `0006:00:00.0` and `.1`, each with a 128 MB prefetchable BAR 0).
- **To the TIO.** The kernel treats a TIO as its own node (odd NASID) with a "closest" node; the PROM needs an L1 slot letter `l`, `^`
  or `b` for the TIO or it attaches no TIOCA ([TIO PROM access](../../devices/tio/prom-access-shub1.md)). Established as code.
  The physical link (XIO port of the XG2N's SHub, two ports per SHub per 007-4774-001 p.62) is inferred.
- **Not graphics: Altix 330 and 350.** No document read gives either a vendor graphics option. The Altix 350 PCI riser has PCI-X buses
  behind a PIC. A community kernel carried a PLX 8112 bridge fix-up so PCI Express GPUs work through an adapter card; the Prism
  kernel removed it (`prism-linux.md` section 3). That is a community path on a different bridge; not a Prism fact.

## 2. What the PROM, EFI and Linux touch

The register-level detail is on [the TIO page](../../devices/tio/prom-access-shub1.md) (section 15), [TIOCA registers](../../devices/tioca/README.md)
and [Linux register access](../../software/linux/prism-linux-mmio.md); this section lists the windows as one set for the display path.

| Window | Who touches it | What | Grade |
|---|---|---|---|
| Corelet base `nasid << 38` + corelet x `0x10000000`, `ld4` of offset 0 | PROM `tio_init` (SAL 5.04 `10.54@0xffaaef86`) | read the part word; `0xe020` plus L1 letter `l`, `^`, `b` attaches a TIOCA | established |
| TIOCA registers `+0x08` control1, `+0x10` control2, `+0x28` aperture, `+0x50` status, `+0x58`, `+0x68`, `+0x78` mask, `+0xb0` pcierr_type, `+0xb8`, `+0xe8` agp_dma_addr_extn, `+0x200` gart_ptr_table, arrays `+0x2_0000` to `+0x3_1fff` | PROM `tioca_attach`, `tioca_error_intr_init`, `tioca_pci_init`; Linux `tioca_gart_init`, `tioca_fastwrite_enable`, `tioca_dma_d48` | plain storage; `+0x50` bit 0 read after a config access | established (code) |
| Config window `+0x101_0000 + func*0x100 + reg` | PROM probe of function 0 (vendor and device words), `tioca_pci_init` for the rest; EFI through SAL `0x01000010`/`11` | a `0xffff` vendor is skipped; a master abort is tolerated | established |
| PCI memory windows `0x100000..0x3fffffff`, `0x40000000..0x7fffffff`, `0x80000000..0xbfffffff`, 64 KiB I/O, 1 MiB legacy memory | PROM 5.04 `tioca_bus_fixup` (`10.54@0xffb7d700`); SAL 4.65 maps only the I/O and legacy windows | where the card's BARs and the legacy VGA window land | established |
| BAR pools: memory `0xc0000` (size `0x40000`), memory `0x100000` (size `0xfff00000`), I/O `0x1000` (size `0xefff`) | PROM `tioca_pci_init`: sizes every BAR and the ROM BAR, places them first-fit, sets command `7` | two 128 MiB BARs land at `0x08000000` and `0x10000000`, matching the 2019 log | established (code); the match is inferred |
| AGP setup of the card | PROM `tioca_agp_func_init` (`10.54@0xffb7b250`): if the card's AGP status has 3.0 and 8x, write control1 calibration field and AGP command `0x7d006322`; else stay in PCI mode | needs an AGP capability (id 2) on the card | established (code); the card's AGP status is unknown |
| Aperture `0x80000000..0xffffffff`, GART table (1 MiB at 16 KiB pages), DMA mode choice (64-bit direct, 48-bit direct, GART) | Linux `tioca_gart_init`, `tioca_dma_map`; `sgi-agp` | the card's DMA addresses | software expectation |
| Legacy VGA I/O ports and `0xa0000` | EFI through SAL `0x02000052` (legacy I/O port access done by the PROM); the memory map has no descriptor for `0xa0000` | the VGA text console | established for the call; inferred for use |
| VGA choice | EFI `SnSelectVGAConsole` calls SAL `0x0200005d`; variables `NoVGA`, `VGACons`; PCDP/HCDP v3 table written by `PcdpSetup` with entries for PCI class 3 subclass 0 only ([EFI](../../software/firmware/snprom/efi.md)) | selects the console VGA device, publishes it to Linux | established for 5.04; SAL 4.65 has no such call |
| Option ROM | the PROM carries an x86 BIOS emulator component (FIT type `0x13`, `0x16ab0` bytes) that SAL_B runs on a class `0x030000` device's ROM during I/O set-up unless the POD variable `NoBiosEmu` is set; the TIOCA code sizes and places the ROM BAR; the EFI only copies the ROM into memory and never executes it ([VGA page](../../software/firmware/snprom/efi-vga.md#5-option-rom-and-the-x86-bios-emulator)) | post the card and set text mode | established for the code; whether the Prism boards carry a ROM is unknown |
| Card BARs (R3xx-class layout) | Linux `radeon`: BAR 0 aperture, an I/O BAR, BAR 2 64 KB register window (`radeon_device_init`: BAR 2 at line 1399, counted from a read at 1330) | MMIO | software expectation; Prism BAR sizes beyond the 2019 log's 128 MB BAR 0 unknown |

**What the EFI shows.** The EFI is a 1.10 sample-implementation lineage. A string and GUID search of the whole image
([the VGA page](../../software/firmware/snprom/efi-vga.md#short-answers)) finds no GOP and no `GraphicsOutput` text (established
absent, with positive controls); the UGA Draw, UGA I/O and UGA Splash GUIDs are present and `GraphicsConsole` consumes UGA Draw, but
nothing on a PCI device produces it (inferred), so the console on a VGA card is the text path `PciVgaMiniPort` plus `VgaClass`
(established). The serial console is always present (SAL `0x21` to `0x2d`) and is the console the T2 image uses
(`console=ttySG0,38400n8`).

**What Linux needs for a console, in order (software expectation):** (1) a PCDP/HCDP revision 3 table with a primary-console VGA
descriptor, else `sn_setup` prints "Disabling VGA console" ([early boot](../../software/linux/sn2-early-boot.md)); (2) the TIOCA bus record (type 4, revision 2 or
more, SAL 4.06 or later) and plain-storage TIOCA registers; (3) a BAR assignment the kernel can claim (the 2019 kernels could not
claim a 128 MB BAR; the Prism ISO kernel uses the ACPI path, DSDT `0x20101`, [Prism Linux](../../software/linux/prism-linux.md));
(4) for `radeon`: `agpgart` and `sgi-agp` loaded first with `agpmode=8`, else the driver falls back to PCI mode and the machine panics
(`etc/modprobe.d/radeon-prism.conf` on the ISO, established as text); the ISO's GRUB entry blacklists `radeon` and `amdgpu`; `vgacon` and
the fbdev core are built in (`modules.builtin`).

**What `radeon` does on an R420 (software expectation, `r420_init`, lines 378 to 469 at `db2ddb871435`).** Resets the GPU, then needs
the card posted (`radeon_boot_test_post_card`); reads a BIOS (`radeon_get_bios`) and initialises ATOM or COMBIOS tables from it;
starts AGP (an `radeon_agp_init` failure drops to PCI mode); sets the memory controller (`r300_mc_init`); and calls `r420_startup`. A
`r420_startup` failure disables acceleration and still returns success, so a display without a working command processor is
reachable in this code. On SN2 the community kernel forces VRAM to MC address 0 (`eb5ca12536d3`: the 64-bit PIO base with NASID
bits would otherwise fall into the TIOCA's GART range at `0xc0000000`). AGP cards get a 32-bit DMA mask
(`radeon_device_init` lines 1362 to 1367), which sends every card DMA through the TIOCA GART. Reported by the community kernel's author, not read in
code here (inferred): PIO to VRAM must be uncached (no write combining on SN2), and pages must be flushed from the CPU caches before
the GPU reads them.

**Microcode and blobs.** Linux loads `radeon/R300_cp.bin` for R300 and R350 and `radeon/R420_cp.bin` for R420 (`r100.c` line 58;
voyager's delta page reads the selection). The ISO carries both under `/lib/firmware/radeon` (2048 bytes each, from the package
`linux-firmware-20260916`, a name not checked against the ISO's package metadata): `R300_cp.bin` sha256 `c3e2184fe221a1ee872075fef7e4a1e71860a7f87823801339d5be010d524fe5`,
`R420_cp.bin` sha256 `76ca2621fe624524e4c09f4b1e7f71ae84bce435abcb50cc8e52814f7b54ca14` (established, hashed from the ISO). They
differ in 155 of 256 word pairs (voyager, host copy). The era-correct driver was ATI's `fglrx` 8.12.1 for SLES 9 with its own
microcode (`fglrx_drv.o` chip table, see the overview); its microcode and its Linux register traffic are closed and unread. The
ISO also carries Mesa's `r300_dri.so` and X drivers `radeon_drv.so`, `ati_drv.so`, `modesetting_drv.so` (listing). A Prism option ROM
image is not held (unknown).

## 3. What we hold

| Holding | What it gives for this question | Gap |
|---|---|---|
| This repository: [Prism overview](prism.md), [graphics attachment](graphics-attachment.md), [TIOCA](../../devices/tioca/README.md), [TIO PROM access](../../devices/tio/prom-access-shub1.md), [EFI](../../software/firmware/snprom/efi.md), [Prism Linux](../../software/linux/prism-linux.md), [Linux register access](../../software/linux/prism-linux-mmio.md), [open questions](../../questions/prism-open.md) | the bridge, its register traffic, the PROM and EFI side, the Linux kernel's expectations, GPU naming | no PCI ID from a real Prism, no ROM, no 5.04 EFI VGA path decoded |
| voyager (R300 FireGL X1 and R350 FireGL X2 on Onyx4 under IRIX 6.5.30) | register maps (display, CP, GA, RB3D, GART, pipes), the command-packet set, an acceptance set for a model, the R350 over R300 and R420 over R300 deltas from public sources only | attach is PCI behind PIC/XBridge with the AGP aperture parked; no R420 register page; its `prism-driving.md` predates the lspci sample and still says the Prism chip is unknown (stale) |
| Prism guides 007-4701-001 to -004, 007-4772-001/-002, 007-4774-001/-002, 007-4751-001, 007-3938-004 | boards, pipes, bus type, sample lspci | no hardware or chip guide; the FireGL boards are not documented by SGI |
| Linux `radeon`, Mesa r300, `linux-sn2`, PCI ID list, the ProPack 3 SP6 documentation CD readme and the ProPack 4 SP3 `CHANGELO.TXT` | driver-side contract, SN2 changes | the ProPack changelog was found by search but could not be opened through the file reader; not read |
| Held ProPack 4 SP4 extensions disc (`2.6.5-7.308-rtgfx`, `fglrx` 8.12.1) | module imports, chip-name table | `fglrx` register traffic not read |
| T2 Prism ISO (`7.3.0-epic1-SN2-GPU-eb5ca12536d3`) | the kernel that drives a Prism today, `sgi-agp`, `radeon`, both CP images, `radeon-prism.conf` | no `dmesg`, no `lspci`, no config |
| AMD register references (R3xx rev 1.0, R5xx rev 1.5) via voyager | R3xx register meaning; CP common to R3xx to R5xx | nothing for R4xx |

## 4. What could stand in

- **Chip engine.** No engine for any R3xx or R4xx part exists in our work; the R300 family is a planned per-board reference engine
  whose input is voyager's contract. For the R350 board the voyager contract applies directly: Linux gives R300 and R350 one ASIC
  table and one microcode file, and voyager's delta page finds no public difference a model that does not time the pipe would see
  beyond a macro-tile threshold (software expectation). The R420 board needs the delta list: `GB_PIPE_SELECT` reporting four pipes,
  four-way per-pipe state, 66 more shader registers and a bank-selected code space, a second microcode image, a memory-controller
  index port at `0x1f8`/`0x1fc`, and the CP resync pair at `0x778`/`0x77c` (software expectation, public Linux and Mesa only). The
  R420 instruction encoding beyond the address extension and the shader arithmetic are unknown.
- **Evidence that fits.** The command-packet set, ring, indirect buffers, fences, interrupts and scan-out registers are the same
  under IRIX (established, whole routines read) and Linux (software expectation), so the shared contract is not a Prism guess.
  What differs on Prism is the bus: IRIX parks the AGP aperture and sees only Bridge-family chips, Linux on Prism uses AGP 8x
  through the TIOCA GART. The chip-side AGP and GART registers (`AGP_BASE`, `MC_AGP_LOCATION`, the `AIC_*` block) are therefore a
  software expectation from `radeon` only, and are not IRIX-evidenced.
- **A stock PC-emulator ATI device** covers only pre-R300 parts (Rage 128 Pro and RV100, 2D) and cannot stand in for either
  Prism board; it would be scaffolding at best and not an evidence-based reference.
- **Standard VGA.** Legacy VGA text and graphics modes are an industry-standard contract, not an ATI fact, so a standard VGA core is
  a legitimate way to put the EFI's text console on screen if the EFI only uses standard VGA registers (unknown: that depends on
  the option-ROM question below).
- **The bridge.** The TIOCA is modelled from the register facts above; voyager's Onyx4 bridge work (PIC) does not apply.

## 5. Recommendation: smallest first deliverable, and what each step needs

0. **Serial console without graphics.** Nothing graphical is needed to boot Linux on a Prism (`console=ttySG0`, `radeon` blacklisted);
   a TIOCA with no function behind it is tolerated (an empty vendor read is skipped). This is the Prism machine's baseline, not a
   graphics deliverable.
1. **Read the EFI's VGA path before modelling anything** (a reading task, no model code). The reading is on [the VGA page](../../software/firmware/snprom/efi-vga.md)
   decodes `PciVgaMiniPort`/`VgaClass` binding, the BIOS-emulator contract, `SnSelectVGAConsole`/SAL `0x5d`, `PcdpSetup` and
   `GraphicsConsole`. Result: the EFI does not need the card's ROM run, only a card already in colour text mode (step 3 stays small
   for a device that powers up in text mode).
2. **Enumeration only: the pipe as two PCI functions behind a TIOCA bus.** Primary VGA function (class `0x0300`) and secondary (class
   `0x0380`), vendor `1002`, device `4e4b` (R350) or `4a4d` (R420) as inferred above, AGP capability (3.0, 8x, fast writes), BAR 0 a
   128 MB prefetchable aperture, an I/O BAR, BAR 2 a 64 KB register window, ROM BAR present or absent per step 1. Prerequisites:
   the TIOCA and TIO PROM-side contracts (done on the pages above), the IOC4/PIC path for the base I/O so the PROM reaches the shell,
   and a PCDP table entry. Acceptance: the PROM sizes and places the BARs as the 2019 log shows, the shell lists the device, Linux
   with `radeon` blacklisted enumerates it, `sgi-agp` binds. This is the smallest step that touches the GPU's identity and is
   checkable against recorded values. Grade the device IDs inferred in the page until a real `lspci -nn` is found.
3. **Text console on the screen.** Standard VGA registers, the `0xa0000` window and legacy I/O via SAL `0x52`, over the VGA
   function of step 2. Prerequisite: step 1 says the EFI uses only standard VGA, or a ROM image and an x86 BIOS-emulator contract
   are available. If the EFI must run the card's ROM, this step grows to the PLL, memory-controller and CRTC registers the ROM
   writes, and is no longer small.
4. **Linux framebuffer (2D, no acceleration).** `radeon` on R350 or R420 with the ISO kernel's `agpmode=8`: posted card, a BIOS
   (ATOM or COMBIOS) from the ROM, the memory controller (`MC_FB_LOCATION` at MC 0, `AGP_BASE`, `MC_AGP_LOCATION`), CRTC and PLL
   registers, the GART or AGP aperture path through the TIOCA, and the ring/scratch writes `r420_startup` makes. Prerequisites: a
   Prism ROM image or a defined stand-in for the BIOS tables (an approximation that needs a stated limit and an independent check), voyager's
   display and CP register pages, and for R420 the delta list. Whether `radeon` shows a display with a non-executing CP is read
   only as code (`r420_init` tolerates a failed startup); not tested.
5. **3D engine.** The R300-family reference engine from voyager's contract, the R350 first (`R300_cp.bin`), then the R420 delta. Prerequisites:
   the engine itself, the soft-float and shader-arithmetic decisions (unknown: the R3xx shader rounding is not specified by any
   document held), the AGP/GART chip path, and fglrx behaviour if era-correct software is wanted (not read). Mesa's `r300_dri.so`
   on the ISO is the only guest that exercises it today.

Booting the Altix 330, Altix 350 and a Prism needs none of steps 2 to 5; step 1 is the only one that could change what the PROM requires.

## 6. The contract for one pipe, in four pages

- **EFI VGA path** ([VGA page](../../software/firmware/snprom/efi-vga.md)): GOP absent, UGA GUIDs present but no producer; the EFI shows an
  80x25 text console through `PciVgaMiniPort` and `VgaClass` on a class `0x030000` function with I/O and memory decode on, and never
  runs the card's ROM; SAL_B does, through the x86 emulator, unless `NoBiosEmu`.
- **Enumeration** ([pipe page](prism-pipe-enumeration.md)): behind a TIOCA, device 0 of a one-device bus, two functions, IDs
  `1002:4e4b` or `1002:4a4d` (secondaries: `4a6d` observed in a published six-pipe Prism `lspci` listing, `4e6b` by pattern, inferred); the PROM's AGP gate is status bits 3 and 1 and
  it writes command `0x7d006322`; BARs and ROM are sized and placed by the PROM from fixed pools.
- **GART and AGP** ([GART page](../../devices/tioca/gart-and-agp.md)): the ordered register writes Linux makes, the bridge mode word
  `0x7d00023a` that `sgi-agp` registers, and what `agpmode=8` needs.
- **R420 against R350** ([R420 page](prism-r420-vs-r350.md)): pipe counts, microcode and the Linux and Mesa register deltas.

## Still unknown, and what would settle it

- **The PCI vendor, device, revision and subsystem IDs a Prism pipe reports, for each board.** Route: a Prism `lspci -nn` or boot log
  that prints `1002:` IDs, or a ProPack disc `pci.ids`/`XF86Config` listing; none held.
- **Which board the deskside carries and whether it has an R420 variant.** Route: deskside guide pages not read, a deskside boot log or `lspci`.
- **Whether the boards carry an option ROM.** The PROM side is answered (it runs a VGA-class device's ROM through the BIOS emulator unless
  `NoBiosEmu` is set; [VGA page](../../software/firmware/snprom/efi-vga.md#5-option-rom-and-the-x86-bios-emulator)). Route for the
  boards: a Prism ROM in a ProPack flash package (the Onyx4 has `sg2flash` for its ROMs). Weak evidence for a ROM: the TIOCA header
  defines a workaround mask for "ATI configuration-space trouble after BIOS execution" (PV908234; the mask is never referenced in the
  code read, [TIOCA](../../devices/tioca/README.md)).
- **TIOCAs per XG2N and the pipe-to-bus map**, and the deskside's AGP-5/AGP-6 wiring. Route: a Prism boot log with bus numbers, or the PROM's klconfig
  builder for the XG2N lboard.
- **The chip-side AGP and GART registers an R350 or R420 uses on Prism.** Route: AMD's R3xx guide for the AGP block, `radeon` AGP
  init read register by register, and the voyager `gart` page; IRIX never enables the aperture.
- **R420 command-processor microcode and shader instruction encoding.** Route: AMD R5xx reference for the common CP; no document held for R4xx
  shader encoding.
- **Whether the ISO kernel's cache and write-combining changes (uncached PIO to VRAM, cache flush before DMA) are in the code.** Route: read the
  `ttm` and `radeon` diffs in the `master-epic-sn2-gpu` branch; only the VRAM-base commit was read here.
- **Extreme pipe limit.** 007-4774-001 p.57 says 8 pipes and 128 CPUs; -002 p.57 says 16 pipes and 256 CPUs while its p.55 says 128 CPUs.
  Route: the other -002 pages that give a limit, and the product datasheet.
