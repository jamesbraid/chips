# TIOCX

Also known as / searched as: TIOCX, CX port, corelet extension port, TIO FPGA port, RASC FPGA bus, SSP port (inferred), `tiocx.c`, `tiocx.h`, `cx_device`, Core Services bus.

Mode: **no-spec**. **Not a chip**: TIOCX is SGI's Linux driver bus for the FPGA port of a [TIO](../tio/README.md), "CX" for the corelet extension port at widget 3 of the
TIO's small windows. The kernel header and driver (linux-5.3 pin 4d856f72c10e, `tiocx.h` and `tiocx.c`) define a bus type `tiocx` whose devices are whatever FPGA bitstream is
loaded behind that port; drivers match on the widget part and manufacturer number found at offset 0 of the port's window. There is no register map of its own: the three ICE registers
and the corelet number the driver uses are in [../tio/registers.md](../tio/registers.md), and the procedure is on [the TIO page](../tio/README.md).

## What the driver establishes

- Only TIO nodes (odd NASID) whose I/O board type, asked from the controller, is one of the three FPGA-carrying board types the driver lists
  (a "SA", an "Athena" and a "Daytona" board type in the controller header) are scanned. Those names are the controller's board-type constants; no product name is given.
  A TIO whose widget 3 reports part `0xce00` is a [TIOCE](../tioce/README.md) on the same port and is skipped.
- At attach the driver resets corelet 3, enables the conveyor and registers a device with the widget's part and manufacturer numbers. A part number of zero (the driver's "none") means no bitstream was seen: the SHub 2 firmware reports a zero identification word for widget 3 unless the credit status register reads 15 ([I/O chain](../../platforms/sn2/altix-4700-io-chain.md#the-lookup-and-who-runs-it-established), established for the firmware), the SHub 1 PROM (Prism, SAL 5.04) applies the same test and then reads widget 3's word with an 8-byte load ([TIO PROM access, SHub 1](../tio/prom-access-shub1.md)), and the driver's reload path also yields zero when the clock reset fails. Such a device is still registered so user space can see the state. A per-device control file accepts 1 (reset then reload), 2 (reload) and 3 (reset only).
- Interrupts for devices on the port are allocated through a firmware call that takes the TIO NASID, the widget, a kernel vector and a target; the TIOCX error vector is `0x37`, which no file read uses: the only caller of the allocation call, the Core Services driver, asks three times for any vector (`-1`), and the SHub 2 firmware's own TIO error set-up allocates `0x36` only, with no interrupt allocation in its FPGA-port set-up (a controller request; decompiler reading of snprom 10.54, `0xff492850` and `0xff594480`). Whether any firmware path routes `0x37` is therefore **unknown** (no use was found); a search of every caller of the firmware's TIO interrupt allocator for that vector would settle it. The 10.54 SHub 2 image that reading used is not held now; the held SHub 2 image is the older SAL 1.40, which the decompiler could not seed, so the search needs a fresh export of the 10.54 SHub 2 image.
- DMA macros: the header also defines a DMA mask for an FPGA device (see below for what the driver actually uses), with two bits stripped (`TIOCX_DMA_ADDR` clears bits 37:36 and keeps only the low 56 bits; the header's comment calls this stripping the address-space bits); a TIOCX-to-TIOCX view
  keeps bits 35:0 and moves bits 55:38 up by two.

## What sits behind the port

In the public Linux tree one driver binds to it, the FPGA Core Services driver, which matches part `0xfff0` or `0xf001` with manufacturer 1 and presents the [MBCS register block](../mbcs/README.md)
(software expectation, `drivers/char/mbcs.c`). SGI's RASC user's guide (007-4718-007, printed pages 9 to 12) describes the port as the TIO's "SSP" and gives the packaging, see [RASC](../../platforms/sn2/rasc.md). That the SSP and the
driver's corelet 3 are the same port is **inferred**: the guide says the FPGA connects to the TIO's SSP port and the driver calls the FPGA port the CX port, and no text equates them. Interrupts a bitstream raises
reach the host through vectors the firmware allocates per device (the driver asks for three, one per engine); the defined vector `0x37` is not used by the files read.

The exported helper `tiocx_dma_addr` (used by the Core Services driver) applies the TIO DMA view `PHYS_TO_TIODMA`, the view the TIO's other bridges use, and does not use the `TIOCX_DMA_ADDR` mask this page lists above
(software expectation, `tiocx.c` and `mbcs.c`). The mask is defined and unused in the files read.

The shipped SN2 kernel (SLES 9 SP3, 2.6.5-7.244, symbol table read with `readelf`, not Ghidra; no function was decompiled) carries `tiocx_init`, `tiocx_match`, `cx_device_probe`, `tio_corelet_reset`,
`tiocx_reload`, `tiocx_irq_alloc`/`_free` and the exported `cx_*` registration functions, plus `show_cxdev_control` and `store_cxdev_control` (software expectation: the code shipped). No `mbcs` symbol is in that kernel image: its configuration sets the Core Services driver as a module (`CONFIG_SGI_MBCS=m`) and the same release's kernel package carries `mbcs.ko` (software expectation, see the review on the [MBCS page](../mbcs/README.md)).

## Which products carry the port

From SGI's RASC user's guide (007-4718-007, printed pages 9 to 12; [RASC](../../platforms/sn2/rasc.md#packaging-established-guide)): the first-generation RASC brick, a peer-attached I/O brick whose TIO attaches to NUMAlink directly, and the RASC blade of the Altix 450 and 4700, which carries two computational FPGAs, each on the SSP of its own TIO (established, manual). The firmware's board-type names agree for the blade: the type the driver calls Daytona (`0x0800`) is the firmware's "ADblade" and the Abacus blade type `0x0700` is its "RAblade", also an FPGA blade though the driver does not scan it ([I/O chain](../../platforms/sn2/altix-4700-io-chain.md)); that the Daytona type is the RASC blade is inferred. The driver's SA and Athena brick types (controller codes `0x5e` and `0x2b`) are the firmware's "SAbrick" and "Athena"; that SA is the first-generation brick is inferred from the Kconfig text ("SABrick"). Which bitstreams load: SGI's Core Services (part `0xfff0` or `0xf001`, manufacturer 1) is the only one the public driver recognises; a customer algorithm is built around it and loaded by the host's device manager (guide, pages 13 and 167 to 176), and its content is not public. Whether any retail system shipped the brick is unknown.

## Open

What a bitstream other than SGI's Core Services looks like on this port, and whether a retail system shipped the first-generation brick, are **unknown**; the board-type constants
come from the controller header with no product name. Bitstream-dependent behaviour (reset values, the algorithm registers, the SSP packet format) is recorded as unknown on the
[MBCS page](../mbcs/README.md) and in [the open questions](../../questions/tiocx-rasc-open.md).

## Review

An independent review (2026-11-14) checked the page against the Linux v5.3 FPGA-port driver and header: bus type name, match on part and probe on part plus manufacturer, the odd-NASID and board-type scan, skipping part `0xce00`, corelet reset and conveyor enable at attach, device registration with no bitstream, the control file's values 1, 2 and 3, the interrupt-allocation arguments and both DMA macros. It corrected the clear mask of `TIOCX_DMA_ADDR` (bits 37:36 and every bit above 55). Its two judgement findings are resolved above: the zero-part wording, and the note that the three board types are two brick types and one board type in the controller header. The "What sits behind the port" section and the MBCS and RASC pages were reviewed on 2026-11-15 ([MBCS page](../mbcs/README.md)). Not cleared: the product list above and the interrupt-vector statement, both added later.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [The three ICE registers the driver uses](../tio/registers.md#registers); TIOCX has no register map of its own and the block behind the port is [MBCS](../mbcs/registers.md#registers) |
| reset values | [Reset behaviour of the block behind the port](../mbcs/README.md#resets-run-control-clocks-and-completion-ordering-published-design-guide) and [the corelet reset pulse](../tio/README.md#registers-and-constants-the-code-names); the port's three ICE registers have no stated reset value (Unknown there: see [TIO](../tio/README.md#not-covered)) |
| bring-up sequence | [What the driver establishes](#what-the-driver-establishes) (corelet reset, conveyor enable, device registration) and [the TIO procedure](../tio/README.md#registers-and-constants-the-code-names) |
| interrupts | [What the driver establishes](#what-the-driver-establishes) (firmware-allocated vectors; error vector 0x37) and [what sits behind the port](#what-sits-behind-the-port) |
| DMA and descriptor formats | [What the driver establishes](#what-the-driver-establishes) (DMA address macros) and [what sits behind the port](#what-sits-behind-the-port) (`tiocx_dma_addr`); engine descriptors are on the [MBCS page](../mbcs/README.md#how-software-drives-it-software-expectation-driver) |
| byte order | [Byte order of the host](../shub/README.md#posted-writes-dma-completion-error-reporting-and-byte-order-published-driver-guides) (little-endian Itanium); byte order inside a bitstream is Unknown: no source states it (text search of 007-4718-007 for endian found none); would be settled by a bitstream test on hardware, see [MBCS byte order](../mbcs/README.md#behaviour-checklist) |
| error behaviour | [What the driver establishes](#what-the-driver-establishes) (error vector 0x37 defined, not requested; see the interrupt note there) and [Open](#open) |
| timing and ordering | [Completion ordering and clocks of the block behind the port](../mbcs/README.md#resets-run-control-clocks-and-completion-ordering-published-design-guide) and [Altix-wide posting rules](../shub/README.md#posted-writes-dma-completion-error-reporting-and-byte-order-published-driver-guides) |
| revision differences | [Which products carry the port](#which-products-carry-the-port); the driver treats three board types alike, and no revision difference is named |
| software expectations | [What the driver establishes](#what-the-driver-establishes) and [what sits behind the port](#what-sits-behind-the-port) |
| pixel formats and arithmetic | Not applicable: the bus carries whatever a bitstream defines; the driver and the Core Services block interpret no pixel data |
| algorithms | [DMA address transforms](#what-the-driver-establishes) (the `TIOCX_DMA_ADDR` and TIOCX-to-TIOCX macros); the bus layer computes no hash or filter |
| errata and driver workarounds | [What the driver establishes](#what-the-driver-establishes) (a zero part number can also mean a failed clock reset, see [what the driver establishes](#what-the-driver-establishes)) |
| board wiring | [What the driver establishes](#what-the-driver-establishes) (three board types carry the port) and [RASC packaging](../../platforms/sn2/rasc.md#packaging-established-guide) |

Checklist: complete
