# TIOCX

Also known as / searched as: TIOCX, CX port, corelet extension port, TIO FPGA port, RASC FPGA bus, SSP port (inferred), `tiocx.c`, `tiocx.h`, `cx_device`, Core Services bus.

Mode: **no-spec**. **Not a chip**: TIOCX is SGI's Linux driver bus for the FPGA port of a [TIO](../tio/README.md), which the driver calls the CX port (Unknown: what CX stands for; the driver, the header, the SHub 2 PROM's strings and a Library search give no expansion; an SGI TIO specification would settle it) at widget 3 of the
TIO's small windows. The kernel header and driver (linux-5.3 pin 4d856f72c10e, `tiocx.h` and `tiocx.c`) define a bus type `tiocx` whose devices are whatever FPGA bitstream is
loaded behind that port; drivers match on the widget part and manufacturer number found at offset 0 of the port's window. There is no register map of its own: the three ICE registers
and the corelet number the driver uses are in [../tio/registers.md](../tio/registers.md), and the procedure is on [the TIO page](../tio/README.md).

## What the driver establishes

- Only TIO nodes (odd NASID) whose I/O board type, asked from the controller, is one of the three FPGA-carrying board types the driver lists
  (a "SA", an "Athena" and a "Daytona" board type in the controller header; two of the three are brick types and one is a board type) are scanned. Those names are the controller's board-type constants; no product name is given.
  A TIO whose widget 3 reports part `0xce00` is a [TIOCE](../tioce/README.md) on the same port and is skipped.
- At attach the driver resets corelet 3, enables the conveyor and registers a device with the widget's part and manufacturer numbers. A part number of zero (the driver's "none") means no bitstream was seen: the SHub 2 firmware reads widget 3's identification word only when the credit status register reads 15 and the CX set-up call then succeeds, and takes it as zero when the credit test fails ([I/O chain](../../platforms/sn2/altix-4700-io-chain.md#the-lookup-and-who-runs-it-established), established for the firmware), the SHub 1 PROM (Prism, SAL 5.04) applies the same credit test and then reads widget 3's word with an 8-byte load ([TIO PROM access, SHub 1](../tio/prom-access-shub1.md)), and the driver's reload path also yields zero when the clock reset fails. Such a device is still registered so user space can see the state. A per-device control file accepts 1 (reset then reload), 2 (reload) and 3 (reset only) (`store_cxdev_control` in `tiocx.c`, linux-5.3 pin 4d856f72c10e).
- Interrupts for devices on the port are allocated through a firmware call that takes the TIO NASID, the widget, a kernel vector and a target. The only caller of `tiocx_irq_alloc` in the pinned kernel, the Core Services driver, asks three times for any vector (`-1`, `mbcs.c`), and `-1` picks from `0x3c` up ([TIO interrupt allocator](../tio/bridge-interrupts-prom.md#tio_intr_alloctio_nasid-irq-target_nasid-target_slice-record-0xff59b0d0-established)). The TIOCX error vector is `0x37`. Neither PROM's direct calls of the TIO interrupt allocator pass it: the calls are at `0xff59451c` and `0xff59495c` in `shub2snprom.bin` (allocator `0xff59b0d0`) and at `0xffb756bc` in `shub1snprom.bin` (allocator `0xffb79bb0`), all with `0x36` (snprom 10.54, established). So the firmware routes `0x37` only if the OS requests it through `SN_SAL_IOIF_INTERRUPT`; that no indirect call inside the firmware supplies it is inferred (in the SAL code of both images, `mov`/`adds` of the constant 55 appear only in a progress code and two interruption-vector stubs; a computed value would not show).
- DMA macros: the header also defines a DMA mask for an FPGA device (see below for what the driver actually uses), with two bits stripped (`TIOCX_DMA_ADDR` clears bits 37:36 and keeps only the low 56 bits; the header's comment calls this stripping the address-space bits); a TIOCX-to-TIOCX view
  keeps bits 35:0 and moves bits 55:38 up by two.

## What sits behind the port

In the public Linux tree one driver binds to it, the FPGA Core Services driver, which matches part `0xfff0` or `0xf001` with manufacturer 1 and presents the [MBCS register block](../mbcs/README.md)
(established, `drivers/char/mbcs.c`). SGI's RASC user's guide (007-4718-007, printed pages 9 to 12) describes the port as the TIO's "SSP" and gives the packaging, see [RASC](../../platforms/sn2/rasc.md). That the SSP and the
driver's corelet 3 are the same port is **inferred**: the guide says the FPGA connects to the TIO's SSP port and the driver calls the FPGA port the CX port, and no text equates them. Interrupts a bitstream raises
reach the host through vectors the firmware allocates per device (the driver asks for three, one per engine); the defined vector `0x37` is not used by the files read.

The exported helper `tiocx_dma_addr` (used by the Core Services driver) applies the TIO DMA view `PHYS_TO_TIODMA`, the view the TIO's other bridges use, and does not use the `TIOCX_DMA_ADDR` mask this page lists above
(established, `tiocx.c` and `mbcs.c`). The mask is defined and unused in the files read.

The shipped SN2 kernel (SLES 9 SP3, 2.6.5-7.244, symbol table read with `readelf`, not Ghidra; no function was decompiled) carries `tiocx_init`, `tiocx_match`, `cx_device_probe`, `tio_corelet_reset`,
`tiocx_reload`, `tiocx_irq_alloc`/`_free` and the exported `cx_*` registration functions, plus `show_cxdev_control` and `store_cxdev_control` (established: the code shipped). No `mbcs` symbol is in that kernel image: its configuration sets the Core Services driver as a module (`CONFIG_SGI_MBCS=m`) and the same release's kernel package carries `mbcs.ko` (established, see the [MBCS page](../mbcs/README.md)).

## Which products carry the port

From SGI's RASC user's guide (007-4718-007, printed pages 9 to 12; [RASC](../../platforms/sn2/rasc.md#packaging-established-guide)): the first-generation RASC brick, a peer-attached I/O brick whose TIO attaches to NUMAlink directly, and the RASC blade of the Altix 450 and 4700, which carries two computational FPGAs, each on the SSP of its own TIO (established, manual). The firmware's board-type names agree for the blade: the type the driver calls Daytona (`0x0800`) is the firmware's "ADblade" and the Abacus blade type `0x0700` is its "RAblade", also an FPGA blade though the driver does not scan it ([I/O chain](../../platforms/sn2/altix-4700-io-chain.md)); that the Daytona type is the RASC blade is inferred. The driver's SA and Athena brick types (controller codes `0x5e` and `0x2b`) are the firmware's "SAbrick" and "Athena", but the [I/O chain page](../../platforms/sn2/altix-4700-io-chain.md#the-accepted-values-decoded-established-as-constants-the-product-readings-are-inferred) records the controller's own label for `0x5e` as "TIO Test Card"; that SA is the first-generation brick is inferred from the Kconfig text ("SABrick") and is weakened by that label. Which bitstreams load: SGI's Core Services (part `0xfff0` or `0xf001`, manufacturer 1) is the only one the public driver recognises; a customer algorithm is built around it and loaded by the host's device manager (guide, pages 13 and 167 to 176), and its content is not public. Whether any retail system shipped the brick is unknown.

## Open

What a bitstream other than SGI's Core Services looks like on this port, and whether a retail system shipped the first-generation brick, are **unknown**; the board-type constants
come from the controller header with no product name. Bitstream-dependent behaviour (reset values, the algorithm registers, the SSP packet format) is recorded as unknown on the
[MBCS page](../mbcs/README.md) and in [the open questions](../../questions/tiocx-rasc-open.md).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [The three ICE registers the driver uses](../tio/registers.md#registers); TIOCX has no register map of its own and the block behind the port is [MBCS](../mbcs/registers.md#registers) |
| reset values | [Reset behaviour of the block behind the port](../mbcs/README.md#resets-run-control-clocks-and-completion-ordering-published-design-guide) and [the corelet reset pulse](../tio/README.md#registers-and-constants-the-code-names); the port's three ICE registers have no stated reset value (Unknown there: see [TIO](../tio/README.md#not-covered)) |
| bring-up sequence | [What the driver establishes](#what-the-driver-establishes) (corelet reset, conveyor enable, device registration) and [the TIO procedure](../tio/README.md#registers-and-constants-the-code-names) |
| interrupts | [What the driver establishes](#what-the-driver-establishes) (firmware-allocated vectors; error vector 0x37) and [what sits behind the port](#what-sits-behind-the-port) |
| DMA and descriptor formats | [What the driver establishes](#what-the-driver-establishes) (DMA address macros) and [what sits behind the port](#what-sits-behind-the-port) (`tiocx_dma_addr`); engine descriptors are on the [MBCS page](../mbcs/README.md#how-software-drives-it-established-driver) |
| byte order | [Byte order of the host](../shub/README.md#posted-writes-dma-completion-error-reporting-and-byte-order-published-driver-guides) (little-endian Itanium); byte order inside a bitstream is Unknown: no source states it (text search of 007-4718-007 for endian found none); would be settled by a bitstream test on hardware, see [MBCS byte order](../mbcs/README.md#behaviour-checklist) |
| error behaviour | [What the driver establishes](#what-the-driver-establishes) (error vector 0x37 defined, routed by neither PROM on its own and requested by no driver read) and [Open](#open) |
| timing and ordering | [Completion ordering and clocks of the block behind the port](../mbcs/README.md#resets-run-control-clocks-and-completion-ordering-published-design-guide) and [Altix-wide posting rules](../shub/README.md#posted-writes-dma-completion-error-reporting-and-byte-order-published-driver-guides) |
| revision differences | [Which products carry the port](#which-products-carry-the-port); the driver treats three board types alike; the RASC release differences are on the MBCS page ([2.20 additions](../mbcs/README.md#identification-established-driver-inferred-the-link-to-rasc), [register overlap up to 2.20](../mbcs/README.md#address-layout-established-header-and-driver)) |
| software expectations | [What the driver establishes](#what-the-driver-establishes) and [what sits behind the port](#what-sits-behind-the-port) |
| pixel formats and arithmetic | Not applicable: the bus carries whatever a bitstream defines; the driver and the Core Services block interpret no pixel data |
| algorithms | [DMA address transforms](#what-the-driver-establishes) (the `TIOCX_DMA_ADDR` and TIOCX-to-TIOCX macros); the bus layer computes no hash or filter |
| errata and driver workarounds | [What the driver establishes](#what-the-driver-establishes) (a zero part number can also mean a failed clock reset) and the [Core Services driver's quirks](../mbcs/README.md#how-software-drives-it-established-driver) (a wrong completion flag cleared, an ignored interrupt allocation result) |
| board wiring | The TIO-to-FPGA SSP connection and the loader FPGA are in [RASC packaging](../../platforms/sn2/rasc.md#packaging-established-guide) and the board types in [What the driver establishes](#what-the-driver-establishes). Unknown: how the FPGA's interrupt and side-band signals are wired on each board; would be settled by a RASC blade or brick schematic, none of which is cited on this page |

Checklist: complete

## Cold read

Last read at 2968f71f4f19 on 2026-12-24: 1 gaps fixed, 1 hardware-only, 0 model approximations listed below. Partial: what "CX" stands for (no held source expands it).

## SGI's IST register table

The TIO's register table ([what it is](../tio/README.md#sgis-ist-register-table)) has no register block for this
port beyond the TIO's own ICE registers, which are in the [TIO](../tio/registers.md) unit.
