# TPU: the SGI Tensor Processing Unit XIO board

Also known as / searched as: TPU, SGI Tensor Processing Unit, XT-TPU-ORIGIN-1, `tpu.o`, `tpureg.h`, `tpudrv.h`, Crosstalk widget part 0xc202, 013-2590 board, signal processing XIO option.

The SGI Tensor Processing Unit (TPU) is a signal and image processing coprocessor on a Crosstalk I/O (XIO) option board for the Origin 2000
family. SGI documented it in 1999 and 2000 (the installation guide's copyright years) and kept its IRIX driver in the kernel object
sets through IRIX 6.5.30 (2006). This page records, with ratings, what the shipped IRIX software, the boot firmware, the published guide and the
public IRIX source say about it. The register map is in [registers.md](registers.md) (source: [registers.toml](registers.toml)).

The widget identity, the register map, the host driver interface, the way a job is loaded and started, and how it ends are settled. What the
board's datapath computes, and the meaning of most sequencer instructions and registers, is not: nothing held defines it. Nothing here is a
hardware measurement.

Ratings as in [AGENTS.md](../../AGENTS.md): **established**, **inferred**, **unknown**. A fact tagged **[source]** rests only on the public IRIX
6.5.7 source tree (the driver, its header comments and the PROM discovery code); no shipped object or header confirms it. Everything else
untagged rests on a shipped header, a shipped object or firmware image, or a published document, as the row says. The shipped register header is byte-identical to the
source copy; the other three headers and one master file differ by the 2002 additions listed in section 9.

## Evidence used

| Source | What it gives |
|---|---|
| IRIX 6.5.30 `usr/include/sys/tpureg.h`, `tpudrv.h`, `tpucom.h`, `tpuerrno.h`; `var/sysgen/master.d/tpu`, `tpuidbg`, `tpusim`; `var/sysgen/system/irix.sm`; `usr/include/sys/invent.h`, `usr/include/sys/SN/klconfig.h` | register names and masks, ioctl structures, error codes, inventory and KLCONFIG type codes |
| IRIX 6.5.30 `usr/cpu/sysgen/IP27boot`, `IP30boot`, `IP35boot` `tpu.o`, `tpuidbg.o`, `tpusim.o` | driver behaviour, read in full for every routine that touches the board; the object reports `$Revision: 1.15` built 20 July 2006 |
| IRIX 6.5.30 `usr/cpu/firmware/ip27prom.img`, `ip35prom.img`, `IP30prom.bin`; `sbin/hinv` | boot-time discovery and inventory text |
| IRIX 6.5.30 `usr/relnotes/eoe/ch4` | bug lists that name the TPU driver |
| Public IRIX 6.5.7 source tree, the kernel TPU driver with its test and debug companions, the four headers, the `hinv` command source, the PROM's configuration-library source (I/O discovery and configuration data), the PROM's standalone library source (IP30 board code) | **[source]** rationale, defaults and names the objects do not carry, and the cross-check of every object routine |
| *SGI Tensor Processing Unit (TPU) XIO Board Introduction*, 007-4222-002 | placement, power, software set-up, `hinv` line |
| *Illustrated Parts Catalog* HMM-408-B (December 1999) pages 4 and 33 | assembly number |
| M. Fouquet-Lapar, *The von Neumann Architecture and Alternatives* (2008 slide deck), PDF pages 9 and 11 to 14 | function units, chain primitives, applications, "150 TPUs" |
| Usenet posts and one Hacker News comment | hearsay on availability and customers |

## 1. What it is

| Fact | Rating | Source |
|---|---|---|
| A digital signal processor board with the name "SGI Tensor Processing Unit (TPU)", implemented as a Crosstalk I/O (XIO) board. It works as a shared-memory coprocessor for signal and image processing and uses mastered DMA to read and write the host node's memory. | established | *SGI Tensor Processing Unit (TPU) XIO Board Introduction*, 007-4222-002, page 1 |
| Product number `XT-TPU-ORIGIN-1`; board part number `013-2590-xxx`. | established | same, page 2 ("Part Verification"); the sale post below gives the same product number |
| The printed circuit assembly is listed as `030-1452-003` "PCA XIO TPU", used on the Origin 2000. The catalogue's December 1999 revision lists the assembly among the part numbers it updates. | established | *Illustrated Parts Catalog* HMM-408-B (Origin 2000, Onyx2, Cray Origin 2000, MetaRouter), December 1999, pages 4 and 33 |
| Supported chassis: Origin 2000 deskside and SGI 2200, Origin 2000 rackmount, SGI 2400 and 2800, Onyx2 deskside, Origin 200 GIGAchannel. At most 3 boards per node board; per chassis 11 (deskside), 11 per module with BaseIO installed or 12 per module (rackmount), 3 (Onyx2 deskside), 3 (GIGAchannel). Slot rules: Onyx2 deskside slots 3, 5 and 6 only (not 2 or 4); GIGAchannel any three of the five slots 11 to 15; rackmount any usable XIO slot including 1 and 2. | established | same, pages 2 and 5 to 12 |
| Power: 44 W average; at most 2.7 A at 5 V and 11.0 A at 3.3 V. The panel plate has no ports and three LEDs: 2.5 PWR, 3.3 PWR, LINK UP (green when normal, amber on a fault). | established | same, pages 2 and 3 |
| Needs IRIX 6.5.5 or later and an IP27 PROM at revision 6.25 or later (`hinv -mv` shows the PROM revision). The manual's steps: set `INCLUDE: tpu`, `INCLUDE: tpuidbg`, `INCLUDE: tpusim` in `/var/sysgen/system/irix.sm`, add `DRIVER_ADMIN: tpu_ XBAR_CREDITS=3` and `DRIVER_ADMIN: tpusim_ NDEV=144`, then `systune percent_totalmem_16m_pages 20`, `percent_totalmem_256k_pages 20`, `maxlkmem 0`, then `autoconfig`. The two page-size settings match the page sizes the driver accepts for a job (section 5); `maxlkmem 0` removes the locked-memory limit. | established | same, page 4 |
| The driver objects `tpu.o`, `tpuidbg.o` and `tpusim.o` ship in the IRIX 6.5.30 kernel object sets for **IP27, IP30 and IP35** (`usr/cpu/sysgen/IP27boot`, `IP30boot`, `IP35boot`), and the shipped `/var/sysgen/system/irix.sm` lists the three as `EXCLUDE` (the state the manual tells the user to change). Object sizes for IP27: 77,664, 36,080 and 14,960 bytes. The three builds contain the same hardware programming (section 9). | established | IRIX 6.5.30 media |
| The 6.5-base IP27 PROM (June 1998) holds no TPU text; the 6.5.30 IP27 and IP35 PROMs and the IP30 PROM and diagnostics do. This agrees with the guide needing a PROM from 6.25 on. | established (strings read in the images) | `ip27prom.img` in the 6.5-base and 6.5.30 sets; `ip35prom.img`, `IP30prom.bin` |
| After boot the guide has the user run `hinv` and look for lines with "Tensor", and shows one line per board of the form `External Tensor Processing Unit, module 1 slot 11`. The device directories for the boards are under `/hw/tpu`, and the software also needs `/hw/tpu/any`. The lines are the manual's example, not a capture. | established (what the guide says); unknown what a real machine printed | same, page 12 ("Startup") |
| The shipped `sbin/hinv` contains three strings for the class: `External Tensor Processing Unit, `, `XIO Tensor Processing Unit, ` and `XIO Tensor Processing Unit Plus, `; each is followed by the module number (when nonzero) and the slot. The class constant `INV_TPU` is 24 in the shipped `invent.h` and in the Linux 2.4 IA-64 header, whose `INV_TPU_EXT` (0, "External XIO Tensor Processing Unit") is at line 594; the shipped header adds `INV_TPU_XIO` (1) and `INV_TPUPLUS_XIO` (2). | established | IRIX 6.5.30 `sbin/hinv`, `invent.h`; public Linux file |
| How the driver picks the type: if the board's identification string contains `Part:001-3423-900` the type is External. Otherwise it reads the ASIC revision nibble of the widget id: revision 0 gives XIO, any other value gives XIO Plus. The guide's `hinv` example shows External for every board listed, so the production board's identification string carries that part token. A second ASIC revision, marketed or at least reported as "TPU+", therefore exists. | established (the driver logic, all three builds); inferred (that the production board carries the token) | `tpu_inventory_add` in the three `tpu.o` builds; release note below |
| The 6.5.30 release notes list TPU driver fixes in 6.5.3 (choose the crossbar-to-hub port from the board's physical location) and 6.5.17 (millisecond timeouts; `hinv` location wrong for TPUs on an Origin 3000; assigned interrupts; `hinv` cannot tell TPU from TPU+; slow virtual-to-physical mapping). | established | `usr/relnotes/eoe/ch4`, bug numbers 638509, 856688, 856698, 856726, 856769, 856795 |
| Not a shipping volume product: a 2000 sale-wanted post asks for "SGI Tensor Processing Unit (XT-TPU-ORIGIN-1)", and a 2002 post by a DSP engineer says SGI "has made an XIO board called the TPU ... very difficult to get any information on this board, and according to SGI it will probably not be available as a product" and points to an SGI developer newsletter page. | inferred (hearsay) | Usenet `39EFE59F.79E2B144@aol.com` (20 October 2000), `3D63BDBE.D09892E4@tcelectronic.com` (21 August 2002) |

## 2. What the TPU computed

| Fact | Rating | Source |
|---|---|---|
| Function units: ten floating-point functional units (1.5 Gflops), twelve application-specific functional units (3.1 Gops), 8 MB of SRAM buffer memory (6.4 GB/s), "deeply pipelined and heavily chained vector operations". These are SGI's own marketing figures; no clock, pipeline depth or word format is given. | established (as SGI's statement) | deck slide 12 (PDF page 12) |
| Block labels: a sequence controller with microcode memory, XTalk DMA to an input/output buffer, a floating-point crossbar feeding multiply-accumulate units and accumulators, a fixed-point crossbar feeding fixed-point add, fixed-point multiply, a "BLU", two shifters and two "DDA" blocks with register files, a condition unit, a very large buffer memory. "DDA" and "BLU" are not expanded anywhere held. | established (labels) | deck slides 11 and 13 |
| Operations the board was built for: array processing as chains of library primitives. The named primitives are FFT, RFG (reference function generator with complex multiply), CTM (corner turn) and DET (detect, I squared plus Q squared). Example chains: range compression, matched filter, range decompression, phase change; image formation on a 4096 by 8192 array of 32-bit samples as four chains separated by global transposes. | established (as stated by SGI) | deck slides 11 and 12 |
| Applications SGI lists: radar, medical imaging (CT), image compression, decompression and filtering. A synthetic-aperture-radar image-formation reading of the example is a reasoning, not a statement; defence or seismic use is hearsay only. | established (list); inferred (SAR); unverified (defence) | deck slide 14; Hacker News item 11724763 |
| "Adaptive processing (customer co-development)": reconfigurable data paths, a programmable sequence controller with data-dependent dynamic addressing; microcode memory loaded by DMA over XTalk ("microcode source logical array" on the slide). The shipped driver agrees with the DMA-loaded program (section 6). | established (slide); inferred (agreement) | deck slide 13 |
| Number formats seen in the register definitions: the status register has an "input IEEE error" bit, two floating-point operand overflow fields of three bits each, a fixed-point add overflow bit and two port overflow bits, and eight buffer memories (A to H) with two parity bits each. This supports IEEE floating point with 32-bit samples (the example array) plus fixed-point paths; the exact formats, precision and rounding are unknown. | inferred | `tpureg.h` (sequencer status layout) |
| The sequencer addresses its buffer in 8-byte words with 29-bit address fields, which is far more than 8 MB of SRAM; how the field is shared with the other memories is unknown. | established (field widths); unknown (use) | `tpureg.h` |
| An Origin 3000 version: the deck dates the product "1998" for "MIPS based O2K/O3K architectures", and the IP35 driver build and the 6.5.17 note about TPUs on an Origin 3000 show the board was run there. Nothing held shows a separate second board for the Origin 3000. | established (the O3000 support); no evidence for a distinct board | deck slide 9; `IP35boot/tpu.o`; release note 856698 |

## 3. The XIO interface

### 3.1 Identity

| Fact | Rating | Source |
|---|---|---|
| Crosstalk widget part number `0xc202`, manufacturer number `0x24`. The driver registers for exactly this pair (`tpu_reg`, `dli 0xc202` and `addiu 36` in IP27 `tpu.o` at 0x194; the same call in IP30 and IP35) and the IP30 hinv table keys on it. The revision nibble is bits 31:28 of the id register. This upgrades the "inferred" row in [the Crosstalk page](../crosstalk/README.md). | established | `tpu.o` x3 (`tpu_reg`); IP30 PROM table |
| Manufacturer number 0x24 is shared with Xbridge, PIC and the TIO parts; what it identifies is unknown, as on the Crosstalk page. | unknown | [interconnect naming](../../references/interconnect-naming.md) |
| The widget is a single function with one set of registers, 4 MB of address space used: widget registers at 0x0, address translation at 0x80000, DMA engine 0 at 0x100000, DMA engine 1 at 0x200000, sequencer at 0x300000. Widget registers are 32-bit, in the low (odd) word of each 8-byte slot; the other blocks are 64-bit except the two translation configuration registers. | established | `tpureg.h`; the driver maps each block separately with the Crosstalk PIO translation call |
| An identification string (number-in-a-can) is read through the register at widget offset 0x5c, the low half of the 8-byte slot at 0x58. The generic widget layout in [the Crosstalk page](../crosstalk/README.md) lists that slot as the auxiliary error command word for Bridge-class widgets; the shipped TPU header gives it only to the number-in-a-can register and defines no auxiliary error command word, so on this widget the slot is the number-in-a-can. Whether the hardware also has the other function in the slot is unknown: no held software touches it. The PROM stores the string, with its `Laser` and `Name` tokens parsed out, in the board's KLCONFIG record; the kernel keeps a copy and serial numbers are taken from it. The bit protocol is not re-derived here (it is the same device other XIO boards use). | established | IP35 PROM `tpu_widget_discover` at 0x1fc4a324 (NIC read, then the two token parses); `tpu_inventory_add` in `tpu.o` |

### 3.2 Registers

The full map is [registers.md](registers.md): widget registers (identity, status, error address, control, request time-out, interrupt destination,
error command, link configuration, target flush, number-in-a-can, error data enable, interrupt status, enable and reset, seven auxiliary interrupt addresses,
sense and test-pin enable), a 128-entry address translation table, two identical DMA engines, and the sequencer with 36 loadable registers and
64 instructions. Field positions are the shipped header's. Which behaviours the driver exercises, and what it writes:

| Register | What the shipped driver does | Rating |
|---|---|---|
| Widget control | Soft reset: set bit 20, clear it, read the register back to flush (`tpu_reset`). At attach: keep only the id nibble, then set crossbar credit (default 4 from the object's data, overridden by `DRIVER_ADMIN: tpu_ XBAR_CREDITS=n`; the guide sets 3; this is an 8-bit field at 31:24 in the TPU header, not the 15:12 field of the generic widget control register on the Crosstalk page, and the other control fields match the generic layout), bit 19 (tag mode), bit 9 (system endianness) and max transactions = 31 (value `0x803f0` plus credits in bits 31:24). A reconfigure-after-offline path rewrites only the id nibble with bits 27:24 of the board's PIO address (`tpu_xtk_init`, `tpu_wid_init`). | established |
| Interrupt status reset | At attach writes the full defined mask `0x7ffe737f` to clear everything; each interrupt handler acknowledges its own bit. The enable register is never written: the three auxiliary interrupts used are delivered without it (inferred: the driver relies on them arriving). | established |
| Auxiliary interrupt addresses 0 to 6 | All seven set to `0x00ffffff` (an invalid value) at attach; 0, 1 and 2 are then programmed by the interrupt connect callbacks: address bits 47:32 in bits 23:8 (address bits 31:24 are not carried) and the 8-bit vector in bits 7:0. | established |
| Interrupt destination (upper, lower) | Programmed by the connect callback of the widget error interrupt: vector bits 31:24 and target widget bits 19:16 of the upper word with address bits 47:32 in its low 16 bits; address bits 31:0 in the lower word. | established |
| Test-pin enable | `0xffffff00` at attach (gate zero onto the eight external pins); the privileged external-test ioctl writes a caller value. | established |
| Address translation | Both enables and the page size code in the configuration register, diagnostic register 0, then entries (section 5). | established |
| DMA engines | Both engines: `config0` and `config1` = `0x100000`, then bits 19:16 replaced by the target widget of the error interrupt; diagnostic 0, timer 0, counter 0, performance config `0x1d`. | established |
| Sequencer | Register and instruction-memory initialisation and the boot sequence of section 5. | established |

Reset values: **unknown** for every register. The driver writes after its own soft reset and reads no register first. The numbers it writes are listed above and in
[registers.md](registers.md), not reset values. A read of the registers on a board before the first write, or the ASIC specification (not held), would settle them.

### 3.3 Interrupts and errors

The driver connects four interrupts per board. Each has its own Crosstalk interrupt resource; the widget error interrupt is created with the
error-interrupt flag.

| Interrupt | Delivered by | Handler action (all builds, read in `tpu.o`) | Rating |
|---|---|---|---|
| Widget error ("DMA error") | the widget interrupt destination registers; status bits other than the three auxiliary ones | Saves interrupt status and both DMA engines' status words, writes the saved status back to the reset register, counts it, prints a warning. The run is not stopped by it. | established |
| Barrier (completion) | auxiliary interrupt 0, status bit 0 | Saves the interrupt status, sequencer status register (register 10) and source register (register 19); pulses the barrier-interrupt clear bit (bit 3 of the B flag register: set, then toggle off); writes 1 to the reset register; ends the run with state INTERRUPTED_B and status OK; copies the DMA counters. | established |
| Sequencer error | auxiliary interrupt 1, status bit 1 | Resets the board, pulses the error clear bit (bit 6 of the B flag register), writes 2 to the reset register; ends the run with status `TPU_LERROR` (the returned status words are stale, see below). | established |
| DMA channel error | auxiliary interrupt 2 | Saves status of the sequencer and both engines, pulses channel-error clear (bit 13 of the B flag register), writes the saved status to the reset register; ends the run with status `TPU_CERROR`. | established |

Which hardware condition raises the sequencer error and the channel error interrupt is not stated. The header names error bits (sequencer status
bits for FIFO overflow and underflow, parity, illegal opcode, input IEEE error, overflow, receive and transmit error) and DMA status bits
(translation out of bounds or invalid, protection, request time-out, packet error, buffer overflow and underflow, stale packet, parity). The flag
register has separate clear bits for error status (bit 6, pulsed by the sequencer error handler) and channel error status (bit 13, pulsed by the channel
error handler), so the board latches the two apart (**inferred**). **Unknown:** which status bits feed each of the two interrupts. The ASIC
specification (not held), or a board with each condition forced, would settle it.

The error interrupt mask (register 15) is written to zero at attach (`tpu_ldi_init`, both drivers) and, in the 6.5.7 driver only, again at each boot
**[source]** (the IRIX TPU driver source). The program image then loads register 15 with its own value (section 5.2), so the driver's zero does not show what
a running chain uses. **Unknown:** whether zero masks or enables a source; the ASIC specification, or a board with a condition forced under each
setting, would settle it.

Driver defect, both versions: the sequencer error handler records the interrupt and sequencer status in its own fields but returns to the caller the
fields the channel error handler saved (zero if no channel error has occurred), so a `TPU_LERROR` result does not carry the failing status
(**established**, `tpu_ldiError_intr` at 0x44b8 of IP27 `tpu.o`; the same in the 6.5.7 source).

The 6.5.30 builds add an asynchronous Crosstalk error hook (registered with `xwidget_error_register`; handler `tpu_xwidget_error_intr`): it logs the
error code and mode, dumps the I/O error record, and records `TPU_ASY_ERR` (20) as the ending status when the board is online and open (it does not test the run state, so an idle board's status word is set too and the next run clears it). It does not wake the
caller, so the job ends by its own interrupt or time-out, **inferred** from the absence of a wake-up call in the routine. The 6.5.7 source has no such hook. An abort
(signal, halt or time-out) pulses the soft reset, and every job end zeroes the translation table entries before unpinning memory, so a runaway program cannot
reach memory the host has reused (the source gives this as the reason **[source]**).

### 3.4 Boot firmware and KLCONFIG

| Fact | Rating | Source |
|---|---|---|
| The Origin PROMs (IP27 and IP35 images in 6.5.30) discover the board at widget-id match `0xc202`: they set the widget id nibble in widget control (the IP35 PROM also sets tag mode and max transactions 31: control = old bits, id, `0x801f0`; the kernel then adds bit 9 and the credit field), build a KLCONFIG board record with component type 28 (`KLSTRUCT_TPU`), copy the identification string and fill `brd_nic`, `brd_name` and the component's manufacturing-NIC offset. The component's revision is the id register revision nibble. | established (IP35 PROM `init_tpu_widget_discover` at 0x1fc45440, `init_klcfg_tpu` at 0x1fc45358, `tpu_widget_discover` at 0x1fc4a324); inferred for IP27 (same strings and the same store pattern at image offset 0x3ebe4) | `ip35prom.img`, `ip27prom.img` of 6.5.30 |
| Board type code. The shipped 6.5.30 `klconfig.h` defines `KLTYPE_TPU` as `KLCLASS_IO2 | 0x2` (0x82), and the IP35 PROM stores 0x82 as the type byte. The 6.5.7 source and the public Linux trees define it as `KLCLASS_IO | 0xB` (0x2B); the OpenBSD SGI port defines its board type as `IO2 | 0x02` (0x82), the shipped value. The value was renumbered between 1999 and 2006. Which PROM revision first used 0x82, and whether the PROM 6.25 the guide names still used 0x2B, are unknown. `KLSTRUCT_TPU` is 28 in both. | established (both values and where each occurs); unknown (the cut-over revision) | shipped `klconfig.h`; IP35 PROM; 6.5.7 source; Linux `klconfig.h`; OpenBSD `sys/arch/sgi/include/mnode.h` |
| The shipped IP27 and IP35 PROMs carry the board dump text "corresponds to a TPU board". The public 6.5.7 source has the PROM `hinv` printing the component as `ASIC TPU Rev N, (widget W)` (the SN0 `hinv` command code) and the I/O-board PROM skipping TPU boards in a topology check (the I/O PROM inventory code), but the shipped images contain no such format string, so neither is seen in a 6.5.30 image. The IP30 PROM and `ide` diagnostics print `slot N TPU ASIC rev R` and add the board as an ARCS adapter of class `TPUAdapter` when widget `0xc202`/`0x24` is found. So an Octane PROM also recognises the board. | established (the strings named); **[source]** (the `hinv` line, the topology check and the IP30 `hinv` table) | `ip27prom.img`, `ip35prom.img`, `IP30prom.bin`, `ide.CPUBOARD-IP30` strings; **[source]** the SN0 `hinv` command code, the I/O PROM inventory code, the IP30 board code |

## 4. The host programming model

Every fact in this section is read in the shipped 6.5.30 `tpu.o` unless tagged.

### 4.1 Device nodes

| Fact | Rating |
|---|---|
| The driver attaches to each widget with part `0xc202`/mfg `0x24` and adds under the widget's hardware-graph vertex two character devices with the driver prefix `tpu_`: `tpu` (the working node) and `admin` (status and control only), both mode 0666. It also creates `/hw/tpu` and a "convenience" directory of short names pointing at the widget vertex, and `/hw/tpu/any/tpu` and `/hw/tpu/any/admin`. | established |
| Short names: Origin 2000 modules `mMMsSS` (module and I/O slot, from `/module/N/slot/ioS`), Octane `slotNN` (from `/node/xtalk/N`), simulated boards `simNNN`. The IP35 build adds a fourth form for an Origin 3000 X-brick path `/module/<rack><class><slot>/Xbrick/xtalk/N`: the short name is the six characters after `/module/` (for example `001c04`), a dot, and one slot digit looked up from the widget number N. The lookup table in the object is, for widgets 0 to 15: 0, 8, 9, 12, 13, 5, 6, 7, 1, 2, 10, 11, 3, 4, 14, 15, so widgets 8, 9, 12 and 13 become slots 1, 2, 3 and 4 and widgets 10, 11, 14 and 15 map to themselves. This differs from the kernel's own X-brick table on widgets 9 and 12 (slots 3 and 2 there; see [the X-brick page](../../platforms/bricks/xbrick.md)), so the TPU short name agrees with the manuals' slot numbering and with the Linux v2.5.40 table listed there, and not with the kernel's table. The module number the driver keeps is the brick slot (the two digits at the end of the module string) with a 6-bit rack value above it: bits 2:0 are the rack's units digit minus one, bits 4:3 the tens digit and bit 5 the hundreds digit, each masked to fit. A path matching none of the four forms logs "unable to construct name" and the board gets no short name. | established (all four forms; IP35 form read in full in `tpu_conv_add` of `IP35boot/tpu.o`, string and table dumped from the object) |
| `/hw/tpu/any/tpu` lets the driver choose a free board for each ioctl: it takes the first online, non-simulated, non-exclusive, unassigned board on its list; none free returns `EAGAIN` immediately (the source marks the missing wait as a to-do **[source]**). An ioctl on a specific board is allowed while it is busy; the job itself then returns busy. | established |
| Open: `O_EXCL` opens succeed only when the board is not open, not assigned and not exclusive (`EBUSY` or `EAGAIN` otherwise). Close drops all opens. `mmap` of a `tpu` node (not `any`) maps any widget address range straight into the caller and needs the device-management capability; it is the diagnostic path, not the library's. | established |

### 4.2 ioctls

Codes are `'T' 'P' 'U'` in the top three bytes (0x54505500) plus the number below. Shipped header `tpucom.h`; handlers in `tpu.o`.

| Name | Number | Needs | Does |
|---|---|---|---|
| `TPU_RUN` | 8 | not on admin nodes | the job: section 4.3 |
| `TPU_HALT` | 2 | specific board only | resets the board, sets state HALTED and status `TPU_HIO`, wakes the running caller; `EIO` if nothing is running |
| `TPU_RESUME` | 3 | specific board only | returns `ENOSYS` (breakpoint resume is not implemented) |
| `TPU_REGS` | 4 | | copies out the register set (the driver's own 32-bit and 64-bit views of every register in [registers.md](registers.md), without the sequencer instruction memory) |
| `TPU_INST` | 6 | board idle | reads back the 64 sequencer instructions using the read-back bit and flag override |
| `TPU_STAT`, `TPU_STAT_LIST` | 13, 14 | | per-board status (name, state, online, open count, module, slot, user flag, DMA statistics) and the list of all boards |
| `TPU_STATS`, `TPU_GSTATS` | 12, 22 | | per-board call and error counters; driver-wide assignment counters |
| `TPU_CONFIG` | 9 | device-management capability, specific board | argument 0 varies the board offline (halts a running job with status `TPU_DOWNED`, disconnects interrupts), 1 online (reset, reinitialise, reconnect) |
| `TPU_SET_FLAG`, `TPU_GET_FLAG` | 10, 11 | set: capability, specific board | a 64-bit user word kept in the board's state |
| `TPU_SET_FAULT`, `TPU_GET_FAULT` | 15, 16 | set: capability, specific board | software fault injection: immediate, deferred (status registers rewritten through masks) or time-out (the sequencer is not started); counts, interval and duration |
| `TPU_GET_SOFT`, `TPU_GET_TRACE`, `TPU_GET_GTRACE` | 17, 18, 21 | | copy out the driver state and the 1024-entry trace buffers |
| `TPU_EXT_TEST` | 20 | capability, specific board | writes the test-pin enable register |
| `TPU_LOAD_CACHE`, `TPU_WALK_CACHE` | 5, 7 | not in the 1999 source | added by the 2002 header revision: cache virtual-to-physical page translations for a process so jobs can skip pinning (section 4.3) |

### 4.3 TPU_RUN: loading and starting a job

The caller passes a `tpud_run_t` (shipped `tpucom.h`): `timeout` (seconds, or milliseconds when flag `f_timeout_in_ms` is set; zero means the default
of 32 seconds), `ldi_offset` (byte offset of the program image inside the buffer), `page_size`, `page_count` (1 to 128) and `page_addr[128]`, the
user virtual addresses of the buffer pages. The first 136 bytes of the structure are written back: ending status, interrupt status, sequencer status and timer
words, per-engine status, word counts and tick counts, four real-time-clock stamps (call start, board start, board end, call end) and the device id.

1. Validate: page count, `ldi_offset` below the buffer size and 4-byte aligned, a page size of 16 KB, 64 KB, 256 KB, 1 MB, 4 MB or 16 MB, and (6.5.30) the pinned-mode flag only with the device-management capability: the shipped object's capability check in the run ioctl passes bit 37, the same constant as the other privileged ioctls and the `mmap` path, and the 6.5.7 capability header defines that bit as device management; without it the call fails with status 19 (`EPERM`, below). Established (`tpu.o` `tpu_ioctl_run`, IP27 build, bit 31 of the flags word then `cap_able` with bit 37, failure path loads 19; the name `TPU_FPIN_PERM` is in no held file, so the match to it is by that status).
2. Pin each user page for DMA (`fast_userdma`), unless the caller set `f_pinned` or `f_addrs_cached` (6.5.30). In cached mode physical addresses come from the per-process cache that `TPU_LOAD_CACHE` filled, keyed by process and virtual address.
3. Under the board lock: fail with `TPU_OFFLINE` or `TPU_BUSY`; build the DMA address list for the pages and translate it to Crosstalk DMA addresses; reset the DMA counters; load the translation table (section 5).
4. Start the sequencer (section 5), mark the board RUNNING, arm the time-out timer, then sleep until: the barrier interrupt, a sequencer or channel error interrupt, the time-out, `TPU_HALT`, a config-down, or a signal. A signal resets the board and returns `TPU_INTR`.
5. Invalidate the table entries (zero all of them), copy the interrupt-time status into the structure, return the board to IDLE, unpin, return the mapped errno.

`tpuerrno.h` status codes (value, errno): 0 OK; 1 `TPU_INTR` (`EINTR`); 2 `TPU_HIO`, 3 `TPU_TIMEOUT`, 4 `TPU_CERROR`, 18 `TPU_LERROR`, 15 `TPU_OFFLINE`, 16
`TPU_DOWNED`, 17 `TPU_SIM_FAULT`, 20 `TPU_ASY_ERR` (all `EIO`); 5 page count, 6 page size, 7 LDI offset (`EINVAL`); 8 busy (`EBUSY`);
9, 11, 12, 13, 14, 21 pinning, physical-mapping and cache faults (`EFAULT`); 10 out of lockable memory (`EAGAIN`); 19 pinned-mode permission (`EPERM`).
Codes 19 to 21 are in the 2002 header only. Board states: IDLE 1, RUNNING 2, INTERRUPTED_B 3, INTERRUPTED_C 4, INTERRUPTED_L 5, HALTED 6, TIMEDOUT 7.

### 4.4 The user library

No user library, man page, header or release-note chapter for it is on any held medium. The shared header says that `tpucom.h` holds "common
driver/library definitions" and defines a library magic number built from the letters T, P and L, so a user-level library existed; the deck calls the
programming model "library-based" with a "primitive library" of FFT, RFG, CTM and DET and a "chain development" step. Its name, entry points and
file format are unknown. The kernel interface above is complete enough for a library to be written against: it is one blocking ioctl per chain. **Unknown:** whether the
library built chains at run time or shipped them prebuilt, and what generated the program images.

## 5. DMA and the program image

### 5.1 Address form

The board never sees host virtual addresses. A job's buffer is up to 128 equal pages; table entry *i* covers the board-side range [*i* x page
size, (*i* + 1) x page size). Each entry holds the page's Crosstalk DMA address (the host's physical address after the platform's DMA translation), bits 47:14, a
valid bit (49), a read-only bit (48, named by the header; the driver never sets it, so its use is inferred) and four parity bits (53:50) that the driver leaves zero. The hardware's page size code has eight values (16 KB to 256 MB) and is global
for the run; the driver accepts codes 0 to 5 only (16 KB to 16 MB). Each page must be a single physically contiguous page of the chosen size (a shorter segment
returns `TPU_PHYSCONTIG`), which is why the guide asks for 16 MB and 256 KB large pages. Sequencer DMA instructions then name a position in this
contiguous board-side space in 8-byte words. **Established** (header and driver).

The hardware does not check the four parity bits the host writes (**inferred**: both drivers write zero there for every page
(the IRIX 6.5.7 TPU driver source **[source]**) and jobs run). It generates and checks the table's parity itself (**inferred**: the translation diagnostic
register has a parity-force bit and the DMA status a translation parity error bit; neither driver sets the force bit). **Unknown:** what entry bits
53:50 read back after such a write (zero or the generated parity); a write and read of one entry on a board would settle it.

Byte order: the driver passes the user's pages to the board as they are, with no conversion of the image or the data, and sets the widget's
system-endianness bit (section 3.2). The image and programmed I/O load the same registers. **Inferred:** DMA moves big-endian 8-byte words, so the
first byte of an image word lands in bits 63:56 of its register; image words 36 and 37 are the upper and lower words of instruction 0. The driver sets no other
byte-order control. **Unknown:** which half of a data word the datapath treats as the first 32-bit sample; the programming guide, a chain
image with known data, or a board test would settle it.

| Fact | Rating |
|---|---|
| Two DMA engines. Engine 0 moves host to board and engine 1 board to host, by the driver's statistics names ("output" and "input" seen from the host). Each has two configuration registers whose bits 19:16 hold the Crosstalk target widget id (the same widget as the error interrupt target; the driver sets all four from the interrupt callback) and bit 20 set at attach (named "coherent transaction" and required on Octane's HEART bridge in a source comment). What `config0` and `config1` each control is unknown; the ASIC specification would settle it (not held). | established (writes); inferred (direction); **[source]** (the comment) |
| Performance counters per engine: the counter counts 8-byte words, the timer counts 10 ns ticks; the debug code prints MB/s as words x 800 / ticks. Reset before each run. | established |
| The crossbar credit count (bits 31:24 of widget control) limits outstanding data packets towards the crossbar; the source says the hardware default is 3, that 4 should speed up DMA and has worked for correctly written chains, and the shipped default is 4. The guide sets 3. | established (the field and the shipped default 4); **[source]** (the rationale) |

### 5.2 Chaining and starting a job

There are no descriptor rings in host memory. The program that chains primitives is the sequencer program itself, and the host hands the board one
**image** per job. The image sits in the buffer at `ldi_offset` and is 164 eight-byte words long (1,312 bytes):

| Image words | Lands in |
|---|---|
| 0 to 35 | sequencer registers 0 to 35 (register addresses 92 to 127, widget offsets 0x3002e0 to 0x3003f8): host instruction, mode, transmit start, coefficient and data block sizes and increments, start-address block, status (read-only), receive controls, error mask, branch codes, loop count, diagnostic (read-only), source (read-only), eight pipe-in buses, receive block, increments, line size, mask, T flag, B flag, compare, jump masks |
| 36 to 163 | sequencer instruction memory, 64 instructions of two words each (register addresses 128 to 255) |

The driver's start-up sequence (`tpu_boot`, IP27 `tpu.o` at 0x3b40) is, in order **(established)**:

1. Write the B flag with `0x33ee`, bits 13, 12, 9, 8, 7, 6, 5, 3, 2 and 1: channel-error clear (13), receive system go (12), boot (9), flag override (8), diagnostic status clear (7), error status clear (6), system go (5), barrier interrupt clear (3), board reset (2), timer status clear (1). Bit names and positions are from [registers.md](registers.md#register-ldi_b_flag).
2. Write `0xfff` to sequencer register 0 and clear registers 1 to 9, 28 to 30 and 35; write the pattern `0xdeadbeefcafefeed` to register 34; set the mask register to "host barrier disable" (bit 38) and T flag 0. Registers 11 to 17 and 20 to 27 are cleared only at attach (`tpu_ldi_init`), which also clears register 0 and the others listed here; registers 10, 18 and 19 are never written.
3. Load instruction 0 with a bootstrap: class DMA_RESET, destination INST (instruction memory), mask X_DONE (mask field bit 15, the transmit port's done flag; [registers.md](registers.md#constants) calls it `IM_BIT_X_DONE`), register address 92, host address `ldi_offset >> 3`, block 164 words.
4. Write the B flag in four steps: `boot` with override (`0x300`, bits 9 and 8), `boot` (`0x200`), `receive system go` (`0x1000`, bit 12), 0. The sequencer fetches the image over the DMA engine into registers 92 up and instruction memory, replacing the bootstrap, and runs from instruction 0.
5. Completion is a barrier-wait instruction with the barrier-interrupt mask bit: attach fills all 64 instruction slots with it (class 0xa, mask bits 12 and 13, upper word `0x50300000`), so a program that runs off its last instruction raises the barrier interrupt. The handler (section 3.3) reads the sequencer status and timer words and ends the job.

Other pieces of the same code: attach initialisation pulses `system go` then `chain go` in the B flag register with override held (established; the source comment says this clears the transmit data path **[source]**); reading instruction memory sets the read-back bit in the transmit address register and flag override while it reads, then restores both.

**Unknown:** what the other fourteen instruction classes do (section 6); how a program starts further DMA than the image; which register values make a useful chain; what the interrupt on instruction-memory completion means for multi-pass chains. A chain longer than 64 instructions cannot be one image, so longer chains must be either several jobs back to back (the deck's "synchronized / concatenated chains" and "host scheduling / control") or self-loading with DMA instructions; the held material does not say which.

## 6. The program format

The board has two program memories, in the deck's words: a "microcode memory" for the datapath controller, and the 64-entry instruction memory for the
sequencer in front of it. The driver loads only the second, and the deck says the first is also loaded by DMA from host memory.

| Fact | Rating |
|---|---|
| Sequencer instruction: two 64-bit words, 95 bits used. Upper word bits 30:27 instruction class, 26:25 destination select (0 pipe, 1 coefficient, 2 data, 3 instruction memory), 24:8 a 17-bit mask whose bit positions match the barrier status bits of the source register (done flags, single cycle, RISC, barrier interrupt, clear select, condition select, bit 8 an enable, low byte a status code), and 7:0 the sequencer register address for register-load and bootstrap instructions (4 bits of opcode for opcode instructions). Lower word: bits 63:32 host address in 8-byte words, bits 31:0 block length in words. | established (layout and constants); the use of every field other than in the two instructions below is unknown |
| Class numbers: 0 OPCODE, 1 BLOCK, 2 CPF, 3 JUMP2, 4 JUMP3, 5 L_SREG, 6 DMA, 7 MIS_CLK (also PIPE_CLK), 8 DMA_RESET, 9 NOP, 0xa BARRIER_WAIT, 0xb C_WRITE, 0xc I_DMA_CTR, 0xd X_SEL, 0xe R_SEL, 0xf TST. | established (names); the driver issues only classes 8 and 0xa |
| Opcode names (low 4 bits of an opcode instruction): LCA 1, LSA 2, LBA 3, PAR 4, LRA 5, LMA 7, SCA 8, SBA 9, SMA 0xa, SRA 0xb, SST 0xf, NOP 0. The header does not say what they mean; the "L" and "S" groups mirror each other, which reads as load and store of an address, count or memory register, but that is a reading of the names. | established (names); unknown (meaning) |
| Datapath microcode format: nothing in any held source or object. The driver never builds one. | unknown |
| The sequencer registers carry loop counters, coefficient and sample address generators (base, increment, block size, initial) for transmit and receive sides, eight pipe-in buses, branch addresses and eight jump masks, so a program is a set of address-generator settings plus a short control program. This is a reading of the register names. | inferred |

What would settle it: a copy of the TPU library or any chain image (the program buffers it passes to the driver), the TPU programming guide or the
library man pages, or the ASIC specification. None is held.

## 7. The simulator

`tpusim.o` is a driver-test harness, not a model of the board's computation. **Established** (read in all three builds; no instruction-level difference
between them apart from the page size used for its allocations):

- It creates `NDEV` fake boards (`DRIVER_ADMIN: tpusim_ NDEV=n`; default 4 in all three shipped builds (the 1999 source has 8), capped at 256; the guide sets 144) under `/hw/tpusim/N/tpu`, each with a `sim` node.
- Each fake board gets five page-aligned blocks of ordinary kernel memory standing in for the five register windows; the only register initialised is the id register, to a placeholder, so it does not even carry the real part number.
- It supplies the five Crosstalk services the TPU driver uses: PIO address translation returns the fake block, DMA translation returns the address list unchanged, interrupt allocation hands out an interrupt with a fixed fake target and counting vector, connect immediately calls the setfunc callback, disconnect does nothing.
- `TPU_RUN` on a fake board does the real host work (pinning, address list, table writes into plain memory), starts the "sequencer" by writing registers that nothing reads, and 2 seconds later (a kernel timer) calls the barrier-interrupt handler. So the job always "completes" with whatever status the memory happens to hold. The `TPUSIM_ATTACH` ioctl attaches the driver to another vertex by path.
- The driver's "any" assignment skips fake boards, and the fault-injection ioctls let applications exercise error paths against them.

So it does not double as a functional spec: it implements no chain semantics. It is evidence for the driver's host-side contract, and it
shows the driver was written to be exercised without hardware, which is why the guide's installation steps include it.

## 8. Shipments and end of life

| Fact | Rating | Source |
|---|---|---|
| The product shipped: it has a kit number, an assembly number in a parts catalogue revision, an installation guide with a revision suffix (the -002 is the only one held; -001 and -003 were not found), and an entry in the guide's own support matrix. | established | guide; HMM-408-B |
| Date: the driver's first source revision is stamped 10 June 1998 **[source]**; the guide is copyright 1999-2000; the catalogue revision of December 1999 updates the assembly; a sale-wanted post of October 2000 quotes the kit number; the deck dates the product 1998. | established (the stamps); inferred (a first-ship date in 1998 or 1999) | as listed |
| Support continued: the shipped header revision stamps date a driver change to 24 May 2002 (the cache, `f_pinned`, millisecond time-out and the extra error codes); the 6.5.17 release notes list TPU fixes including the Origin 3000; the IP35 build was recompiled for 6.5.30 on 20 July 2006 with the X-brick path. | established | shipped headers; release notes; object strings |
| Customers and numbers: "largest installation with 150 TPUs" and "continues to be sold and fully supported today" in a 2008 SGI slide by an SGI applications engineer. A defence customer base is an anonymous comment; a 2002 post says SGI told a prospective buyer it would "probably not be available as a product". These conflict; the SGI slide is first-hand but is marketing and undated in what it claims. No customer, count, price or withdrawal date is held. | established (the slide); unverified (defence); unknown (shipments, price) | deck slide 14; Hacker News 11724763; Usenet 2002 |
| Withdrawal: no end-of-life notice is held. The driver stayed in the 6.5.30 kernel object sets (the last IRIX release) but as `EXCLUDE`d by default, which is its state in the shipped 6.5.30 file. | unknown (date); established (the code outlived the sales claims) | `irix.sm` |
| TPU+: a later ASIC revision the driver and `hinv` distinguish (section 1); its date and difference are unknown. | established (existence); unknown (the rest) | `tpu_inventory_add`; release note 856769 |

## 9. The three builds compared, and 6.5.7 against 6.5.30

IP27, IP30 and IP35 `tpu.o` are the same driver source built for three kernels (the same revision string, built within 30 minutes). I compared every routine of the
three by the immediates, load and store offsets and calls it contains. The only differences are the processor-specific code scheduling, the position of
global-pointer-relative data, and one routine: the IP35 name builder additionally understands `/Xbrick/xtalk/` paths. `tpuidbg.o` and `tpusim.o` differ only in the page size they use for allocations.
All register programming (section 3.2 and 5.2) is identical in the three builds. Against the 1999 source (revision 1.4) the 6.5.30 driver (revision 1.15) has:

| Change | Evidence |
|---|---|
| Widget control now written with tag mode, system endianness and max transactions 31 at attach (the source writes only the credit field) | `tpu_xtk_init` in the three objects, 0x803f0 |
| Millisecond time-outs, pinned and cached address modes, `TPU_LOAD_CACHE` and `TPU_WALK_CACHE`, a 1024-bin physical-address cache (a table-size constant in the master file), three new status codes | shipped headers and master file differ from the source copies in exactly these places; the object's trace strings and routines agree |
| The asynchronous Crosstalk error hook | `tpu_xwidget_error_intr`; not in the source |
| Hardware-graph path and inventory classification for the X-brick and for the Plus revision | `tpu_conv_add` (IP35), `tpu_inventory_add` |
| The register header, the bootstrap instruction, the interrupt handlers' register actions and the translation table layout are unchanged | the shipped `tpureg.h` equals the source copy byte for byte; routines compared as above |
| Boot reinitialises fewer sequencer registers: the 1999 driver writes zero to every writable one of registers 0 to 30, including 11 to 17 and 20 to 27, on each boot; the 6.5.30 driver writes `0xfff` to register 0 and does not write 11 to 27 at boot | the IRIX TPU driver source (`tpu_boot`) **[source]**; IP27 `tpu.o` `tpu_boot` at 0x3b40 |

## 10. For anyone modelling the board

The settled parts are enough to build a **driver-visible stub** and not enough to run a chain:

- Identity and discovery: a Crosstalk widget with part `0xc202`, mfg `0x24`, a revision nibble (0 for the first ASIC), an identification string with `Part`, `Name` and `Laser` tokens, and the KLCONFIG record the firmware builds. The inventory text depends on the string and the revision (section 1).
- Register file: every register of [registers.md](registers.md), with the access rules the driver relies on: widget registers are 32-bit at the odd word; the interrupt status reset takes the full defined mask at attach and the barrier and sequencer-error handlers write 1 and 2; the flag registers accept the written patterns of section 5.2; instruction memory and registers 92 to 127 accept the bootstrap DMA; the read-back bit makes instruction memory readable.
- Interrupts: four sources through one widget destination and three auxiliary address registers; the barrier interrupt is the completion event.
- A stub that fetches the 164-word image through the translation table when the boot sequence completes and then raises the barrier interrupt (or an error one) would satisfy every held software path. It would not compute anything: the datapath and the instruction semantics are unknown, and no held fact says what the board does between the boot and the barrier, how long it takes, or what lands where in the buffer. A timed run on a board, or the ASIC specification, would settle the time.
- Do not use the simulator as a behaviour source (section 7).
- Do not model a distinct Origin 3000 TPU, 3D or "matrix" versions: nothing held shows one. The Plus revision is the only variant shown.

## Held

| Item | Identity |
|---|---|
| *SGI Tensor Processing Unit (TPU) XIO Board Introduction*, 007-4222-002 | 571,891 bytes, SHA-256 `0b2d500c17d3d2a02034ab8723cc8d263567fbf28a0bfe5751e7668b30c8d86d` |
| *Illustrated Parts Catalog* HMM-408-B | December 1999 |
| *The von Neumann Architecture and Alternatives* slide deck | 2008, 58 slides; SHA-256 `a0365f8813171d6548833a2d4906aac0aaec2af4f2d9b5d57b16771c98186916` |
| IRIX 6.5.30 driver objects, headers, master files, release notes, PROMs, `hinv` | paths under `usr/cpu/sysgen/IP27boot`, `IP30boot`, `IP35boot` (`tpu.o`, `tpuidbg.o`, `tpusim.o`), `usr/include/sys` (`tpureg.h`, `tpudrv.h`, `tpucom.h`, `tpuerrno.h`, `invent.h`), `usr/include/sys/SN/klconfig.h`, `var/sysgen/master.d`, `var/sysgen/system/irix.sm`, `usr/relnotes/eoe/ch4`, `usr/cpu/firmware`, `sbin/hinv` |
| IRIX source tree, 6.5.7 (`irix-657m-src`) | driver, headers, master files, `hinv`, PROM discovery; read in full for the driver |
| Linux inventory header constant | `include/asm-ia64/sn/invent.h` of the Linux/MIPS 2.4 tree |

## Not held

No board schematic, ASIC specification, DSP or ASIC part name, performance measurement, programming guide, `hinv` capture of a real machine, user
library, man page, library header, chain image or sequencer program, TPU installation media beyond the driver objects and headers, SGI product
announcement, price list or end-of-life notice. The user library, the sequencer's datapath microcode format and the arithmetic semantics are not reachable by any
software route held; the open items are listed in [the TPU open questions](../../questions/tpu-open.md). An Origin 200 6.5.30 kernel
disassembly in the artifact library mentions the `tpu` and `tpusim` names; it was not read (no line search is available), and the mentions are expected to be
the stub functions the master files define for a kernel built without the drivers. The 2002 post's pointer, an SGI developer newsletter page
(`DevNews/g-imagery-q4_99.html` on the `toolbox.sgi.com` site), is not held and was not fetched.

## What would settle the rest

- Datapath and instruction semantics, the user library and the chain generator: a copy of the library or of any chain image, the programming guide, the ASIC specification, or captured chains. A physical capture would need an agreed proposal; none is planned.
- Which PROM first used board type 0x82: an IP27 PROM image from 1999 to 2002 (the guide names PROM 6.25). The only IP27 PROM held is 6.156 of November 2003 ([PROM images](../../software/firmware/prom-images.md)). The 6.5.7 source's `klconfig.h` defines no I/O class 2 (classes stop at the pseudo-graphics class), so the renumbering came with the Origin 3000 (IP35) releases; no held file narrows it further.
- What `hinv` printed on a real machine: a published listing from a machine with the board (none is held).
- The customer and shipment questions: SGI price lists and order catalogues of 1999 to 2002, and the developer newsletter page above.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](#32-registers) and [registers.md](registers.md#registers) |
| reset values | Unknown: no reset value is established (the driver writes only after its own soft reset and reads no register first, see [registers](#32-registers)); would be settled by the TPU ASIC specification (not held) or a read of the board's registers before first write (needs the owner's approval and a board) |
| bring-up sequence | [Boot firmware and KLCONFIG](#34-boot-firmware-and-klconfig) and [TPU_RUN: loading and starting a job](#43-tpu_run-loading-and-starting-a-job) |
| interrupts | [Interrupts and errors](#33-interrupts-and-errors) |
| DMA and descriptor formats | [DMA and the program image](#5-dma-and-the-program-image) and [chaining and starting a job](#52-chaining-and-starting-a-job) |
| byte order | [Identity](#31-identity) (widget registers are 32-bit in the low word of each 8-byte slot, the other blocks 64-bit) and [address form](#51-address-form) (DMA words are big-endian, inferred). Unknown: which half of a DMA word is the first 32-bit sample to the datapath; would be settled by the programming guide, a chain image with known data or a board test (which needs an agreed proposal) |
| error behaviour | [Interrupts and errors](#33-interrupts-and-errors) |
| timing and ordering | [TPU_RUN](#43-tpu_run-loading-and-starting-a-job) (time-out timer, barrier completion) and [chaining and starting a job](#52-chaining-and-starting-a-job) |
| revision differences | [The three builds compared, and 6.5.7 against 6.5.30](#9-the-three-builds-compared-and-657-against-6530) |
| software expectations | [The host programming model](#4-the-host-programming-model) and [for anyone modelling the board](#10-for-anyone-modelling-the-board) |
| pixel formats and arithmetic | [What the TPU computed](#2-what-the-tpu-computed) (function units, chain primitives, applications); datapath formats are unknown, see [what would settle the rest](#what-would-settle-the-rest) |
| algorithms | [What the TPU computed](#2-what-the-tpu-computed) and [the program format](#6-the-program-format) |
| errata and driver workarounds | [What it is](#1-what-it-is) (the 6.5.3 and 6.5.17 release-note driver fixes), the stale status after a sequencer error in [interrupts and errors](#33-interrupts-and-errors), and [the three builds compared](#9-the-three-builds-compared-and-657-against-6530) |
| board wiring | [What it is](#1-what-it-is) (slot rules per chassis, panel LEDs, power) and [identity](#31-identity). The four interrupts leave the board as Crosstalk interrupts through the interrupt destination and auxiliary address registers ([section 3.3](#33-interrupts-and-errors)), not as board pins. Unknown: which board signal each of the eight external test pins (the [sense](registers.md#register-sense) and [leds](registers.md#register-leds) registers) reaches; would be settled by the board schematic (not held) |

Checklist: complete

## Cold read

Last read at 2968f71f4f19 on 2026-12-24: 4 gaps fixed, 5 hardware-only, 0 model approximations listed below. Partial: which sequencer and DMA status bits raise the sequencer error interrupt and which the DMA channel error interrupt, and whether a zero in register 15 masks or enables a source; what translation entry bits 53:50 read back after the driver writes zero; which half of a DMA word is the first 32-bit sample to the datapath.
