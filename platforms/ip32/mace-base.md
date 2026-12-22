# O2 MACE base: PCI bridge, interrupt routing, serial and RTC frontends

This page covers the parts of the O2 MACE I/O ASIC that the register sources
in `devices/mace_pci/registers.toml`, `devices/mace_isa/registers.toml` and `devices/mace_timer/registers.toml`
do not state in prose: where the PCI devices sit and which CRIME bits they
reach, how PCI byte positions and bus-master windows map, the CPU apertures
onto PCI memory, the PCI reset path, the external serial and RTC
frontends, and the Misc Control register with its Number-In-a-Can line.
Register offsets, widths and reset values live in the defs; this
page does not repeat them.

Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown.

Sources:

- **[mace]** SGI, *MACE I/O ASIC Specification*, chip revision 2.0, cover dated
  May 31, 1996, many pages dated July 16, 1996. Stored as
  `references/documents/specs/mace-specification.pdf`, SHA-256
  `ecbb68807837ee71dffe6296331f6477f7b0990a4d459f9ec4e6e0d15cd748aa`. Page
  numbers are the printed ones. The public copy carries confidential legends.
  The specification permits three expansion slots plus two onboard SCSI masters
  (printed pages 7-8 and 157).
- **[crime-spec]** SGI, *CRIME 1.5 Specification*, revision 0.3, PDF pages 51-52
  (printed 3-7 and 3-8), for the two RAM-window descriptions only.
- **[o2ref]** SGI, *O2 Workstation Hardware Reference Guide*, 007-3275-003,
  stored as `references/documents/manuals/007-3275-003.pdf`. Printed pages 34 and 43
  are the PCI board installation sections.
- **[guide]** SGI, *IRIX 6.3 for O2 Device Driver Programming Guide*,
  007-3443-002. A published guide, not stored in this repository (see
  [published-sources.md](../../references/documents/published-sources.md)). Its PCI pages are cited
  below as read for this page. Pages used for byte lanes: 380, 397-398 and 558-559.
- Public driver code (established: what that revision expects, not a
  hardware reset value or behaviour):
  - Linux `db2ddb87143519e20a95aa36c60b36107b736a58`:
    `arch/mips/include/asm/ip32/mace.h`, `arch/mips/include/asm/mach-ip32/mangle-port.h`,
    `arch/mips/sgi-ip32/{ip32-platform.c,ip32-irq.c,ip32-dma.c}` and
    `arch/mips/pci/{pci-ip32.c,fixup-ip32.c,ops-mace.c}`.
  - OpenBSD `2df91d80c104636deeef8124252ddd5951b55fbf` (SGI 7.9 branch):
    `sys/arch/sgi/localbus/{macebus.h,macebus.c,com_lbus.c}`,
    `sys/arch/sgi/dev/dsrtc.c` and `sys/arch/sgi/pci/macepcibridge.c`. Its O2
    device map identifies populated board positions, which is separate from what
    MACE 2.0 can decode.
  - NetBSD `07004b2a9dac23a1cdd33b76dc45b65be56c6f1f`:
    `sys/arch/sgimips/mace/pci_mace.c` and the shared
    `sys/arch/mips/mips/bus_space_alignstride_chipdep.c` it includes, plus the
    pre-2015 `sys/arch/sgimips/sgimips/bus.c` (the parent of `96875ac74ffd`).
    Used for the byte-position section only.

## Address map

| Block | Physical base | Extent | Grade |
|---|---:|---:|---|
| MACE register window | `0x1f000000` | 4 MiB, eight 512 KiB blocks | established ([mace] 181, primary address map) |
| PCI host bridge control | `0x1f080000` | 512 KiB (`0x1f080000` to `0x1f0fffff`), six registers | established ([mace] 161, 181) |
| Peripheral controller | `0x1f300000` | 512 KiB | established ([mace] 181) |
| Audio interface | `0x1f300000` | 64 KiB | established ([mace] 181, table 92) |
| ISA DMA and control | `0x1f310000` | 64 KiB | established ([mace] 181, table 92) |
| Keyboard and mouse | `0x1f320000` | 64 KiB, two banks of `0x20` bytes: keyboard at `+0x00`, mouse at `+0x20`, chosen by address bit 5 | established ([mace] 181, tables 92 and 93) |
| I2C interface | `0x1f330000` | 64 KiB | established ([mace] 181, table 92) |
| Count and compare timers | `0x1f340000` | 64 KiB | established ([mace] 181, table 92) |
| External ISA I/O | `0x1f380000` | 512 KiB | established ([mace] 181) |
| Serial port 1 (COM 1) | `0x1f390000` | 32 KiB | established ([mace] 133, table 68: ISA base plus `0x10000`, COM 2 at `+0x8000`) |
| Serial port 2 (COM 2) | `0x1f398000` | 32 KiB | established ([mace] 133, table 68: ISA base plus `0x18000`, to the clock at `0x20000`) |
| Calendar clock | `0x1f3a0000` | 64 KiB | established ([mace] 133, table 68: ISA base plus `0x20000`, to future expansion at `0x30000`) |

Extents are the spacing of the specification's address tables. The chip repeats a register that exists to fill the whole
block it decodes (printed page 181), so a block's extent is not the span its registers use.

The MACE primary address map (printed page 181) gives the window base
`0x1f000000`. [devices/mace_video_out/mace-video.md](../../devices/mace_video_out/mace-video.md) grades that base as
inferred. The address map states it, so that grade is out of date. This page
does not edit that page.

Within the peripheral controller, the three timer compare registers repeat at
`0x1f350000`, `0x1f360000` and `0x1f370000` (established, [mace] 181). Only
the PCI block's six registers fail to repeat (established, [mace] 161).

## PCI bridge and expansion bus

- The PCI bus runs at 33.33 MHz. The bridge is a rev 2.1 host with the 64-bit
  extensions and is designed for three 64-bit expansion slots and two onboard
  SCSI devices at a minimum (established, [mace] 157 to 158).
- The O2 has one PCI option position, in the PCI tray. The O2 reference guide
  describes installing one board there (established, [o2ref] printed pages 34
  and 43). The chip's three slot positions do not all fit this machine.
- Slot width and signalling voltage are unknown. The guides read here do not
  state them.
- The bridge does not accept a dual-address cycle as a target. A 64-bit data
  width therefore does not give a PCI address above 32 bits (established,
  [mace] 157 to 158 and 161).
- The O2 PCI adapter does not respond to REQ64#. A 64-bit logical transfer
  runs as two 32-bit data phases (established, [guide] 379). The chip text
  describes 32-bit and 64-bit target transfers ([mace] 157). The guide is the
  O2-specific statement, and the chip revision it describes is unknown.

### Device numbers

PCI device numbers are not given by the chip. The chip's interrupt table
names the devices by slot. The numbering below is the one the public drivers
use.

- Devices 1 and 2 are the two onboard AIC-7880 SCSI functions, at bus 0 devfn
  `0x08` and `0x10` (inferred: Linux's O2 PCI quirk and OpenBSD's O2 map agree: Linux `arch/mips/pci/ops-mace.c:63-68` targets bus 0 devfn `0x08` and `0x10`, function 0, although the comment above it numbers the positions 0, 1 and 2).
- Device 3 is the option board, devfn `0x18` (inferred: Linux
  `fixup-ip32.c` and OpenBSD `macepcibridge.c` agree; the board's IDSEL
  wiring is not documented here).
- Devices 4 and 5 are the chip's slots one and two. The stock O2 board has no
  slot there (inferred from the guides and from driver comments).
- The onboard AIC functions use vendor and device ID `9004:8078` (inferred:
  public AIC drivers). Their revision and subsystem IDs are unknown.

### What the PROM leaves in the onboard SCSI functions' configuration space

Read from the stock 4.18 PROM (the 431872-byte image, SHA-256 `11230c35...fb23c`): the bridge install and slot scan
(`0x81011f28` to `0x81012218`), the configuration accessors (read `0x81011c74`, write `0x81011d88`, whole bodies) and the
Adaptec driver's chip set-up (`0x8101a268`, called at `0x8101a110` from the attach routine at `0x8101a0d4`). The image has
nine calls to the write accessor: three in the scan, four in the chip set-up and one status clear each in the driver's
attach and error paths (`0x8101a1b0`, `0x81019d84`); all were read.

**Image and mapping.** Every address on this page is a PROM virtual address in the firmware segment of that image. The
file is a flash container: a segment header with the name `firmware` and version `4.18` sits at file offset `0x9300`, and
the segment is loaded at `0x81000000`, so file offset = `0x9300` + (address - `0x81000000`). A disassembly that maps the
whole file at `0x81000000` shifts every address by `0x9300` and puts unrelated code at the ones given here. The mapping
checks out: of 4987 `jal` targets in the segment, 2987 land on an `addiu sp,sp,-N` prologue at this mapping and 148 if
the file is shifted by `0x48`. The 4.8 image (SHA-256 `820585be...`, 428800 bytes, same layout) has the same scan and chip set-up
at lower addresses: allocator start `0x8100ff3c`, BAR skip `0x81010078`, BAR write `0x810100a0`, chip set-up `0x810197c8`
with command `0x46` at `0x810197f0`. Both revisions give the same values below.

- **Access.** A configuration cycle is a 32-bit address word written to `0x1f080cf8` (through the uncached window) and
  the data word at `0x1f080cfc`: `0x80000000 | device << 11 | offset`. Byte and halfword accesses are
  read-modify-write of the containing word. Established.
- **Scan.** Devices 1, 2 and 3 on bus 0, in that order. For each device whose vendor halfword is neither 0 nor `0xffff`
  the scan first writes the command register as 0 (`0x8101207c`), then probes the six base address registers at `0x10`
  to `0x24`: write all ones, read back, **skip the register if bit 0 of the read-back is set (an I/O register) or its
  size mask is empty, and otherwise write `0x80000000 | next` and add the size rounded up to 4 KiB (at least 4 KiB) to
  `next`**. `next` starts at `0x1000` and is shared by all devices (`0x81011fac`, `0x81012110` to `0x81012124`).
  Established. The ROM base register (`0x30`) is not touched.
- **Result for the two `9004:8078` functions.** The chip's first base register is an I/O register and its second a 4 KiB
  memory register (inferred: the AIC-7870 data book's register description; see [aic7880](../../devices/aic7880/README.md)).
  So **BAR0 is never assigned**: the PROM writes it all ones and leaves it there; its read-back would be `0xffffff01`
  by that description (inferred). **BAR1 is `0x80001000` on device 1 and `0x80002000` on device 2.** The driver's
  register base is `0xa0000000 | (0x1a000000 + next)`, i.e. CPU `0x1a001000` and `0x1a002000`, through the memory
  window in the aperture section below (`0x810193bc` to `0x810193cc`). Established for the arithmetic, inferred for which register is which.
- **Command register.** 0 after the scan, then `0x0046` from the chip set-up (`0x8101a28c`, `0x8101a290`): memory
  decode, bus master and parity-error response; I/O decode is not enabled. Established. The set-up also writes
  `0xe900` to the status register to clear the error bits it names, byte `0x0c` (cache line size) = `0x20` and byte
  `0x0d` (latency timer) = `0x10`. Established. The interrupt line register (`0x3c`) is never written.
- **Not the expected values.** Nothing in this image produces I/O addresses `0x1000` and `0x1100`: `0x1000` is only the
  allocator's start and the offset of device 1's memory window. A driver for this machine should read the base
  registers, not assume them, and must either use the memory register or assign an I/O address and set command bit 0
  itself. What IRIX does after the PROM, and whether a different PROM revision assigns I/O registers, is unknown.

### Interrupt routing

The chip's external interrupt table (printed page 166) and its CRIME bit
assignments (printed page 179) fix the route from each PCI INTx line to a
CRIME bit. The device column is the inferred numbering above.

| PCI device | INTA | INTB | INTC | INTD | Grade |
|---|---|---|---|---|---|
| 1, SCSI controller 0 | CRIME 8 (input 0) | unrouted | unrouted | unrouted | INTA established; B to D unrouted inferred (OpenBSD maps none, NetBSD refuses them; Linux's table sends all four pins to the SCSI interrupt; IRIX's table lists only INTA and leaves B to D at 0, which is no PCI input, so nothing is routed there) |
| 2, SCSI controller 1 | CRIME 9 (input 1) | unrouted | unrouted | unrouted | Input 1 to CRIME 9 established; the pin the second chip drives is unknown and table 87 labels the input INTB#, so the INTA column names the input, not a known pin; B to D unrouted inferred (Linux sends all four pins to the SCSI interrupt; IRIX leaves B to D at 0 as for controller 0) |
| 3, option board | CRIME 10 (input 2) | CRIME 13 (input 5) | CRIME 14 (input 6) | CRIME 15 (input 7) | chip wiring established; the connector wiring on the O2 board is inferred |
| 4, slot one | CRIME 11 (input 3) | CRIME 15 (input 7) | CRIME 13 (input 5) | CRIME 14 (input 6) | chip wiring established; no stock slot inferred |
| 5, slot two | CRIME 12 (input 4) | CRIME 14 (input 6) | CRIME 15 (input 7) | CRIME 13 (input 5) | chip wiring established; no stock slot inferred |

- Input 0 is "SCSI Controller INTA#" and input 1 is "SCSI Controller 1" in the
  control and CRIME tables (established, [mace] 164 and 179). Table 87 (printed
  page 166) labels input 1 "SCSI Controller INTB#". The route to CRIME bit 9
  is established by the other two tables. Which physical pin the second SCSI
  chip uses on the board is unknown.
- Linux's `irq_tab_mace` and NetBSD rotate INTB to INTD for devices 4 and 5
  the other way. The chip table is followed here, and IRIX's own table for the
  three slots agrees with it (established from the IRIX source). The disagreement
  with Linux and NetBSD is recorded in the sources and is not resolved.
- IRIX's table has one entry per slot and pin, and the SCSI rows give only INTA.
  The B to D entries are therefore the table's zero fill, which is vector 0, the
  first video input, not a PCI bit. No SCSI driver asks for them, so the zero is
  a placeholder and not a route (inferred).
- A card that raises INTA on the option board should set CRIME bit 10 and no
  other PCI bit. The O2 reference guide and PROM enumeration should find it at
  devfn `0x18`.

The PCI error condition reaches CRIME bit 7, and the MACE PCI control enables
for inputs 0 to 7 are described in `devices/mace_pci/registers.toml`.

## PCI byte positions

The chip's PCI section has no table for byte positions. The rules below come
from the published O2 driver guide and from the public drivers. They describe
how software sees PCI programmed I/O and bus-master memory on this bridge.

### CPU programmed I/O

| CPU access width | Effect | Grade |
|---|---|---|
| 8-bit | A PCI byte at offset `p` is reached at CPU offset `p ^ 3`. The value is not swapped. | the offset rule is established ([guide] Table 15-3, printed page 398); that the byte value is not swapped is inferred |
| 16-bit | Offset `p ^ 2`. The halfword value is not swapped. | the offset rule is established ([guide] Table 15-3). The no-swap reading follows from [guide] 397 and the table, which gives only address bits |
| 32-bit | Address and value unchanged. | established ([guide] 397) |
| 64-bit | Not specified. Drivers do not swap it, and the bridge issues only 32-bit cycles. | unknown |
| I/O space against memory space | The same rule at each width. | inferred (the guide and all three driver lineages treat them alike) |

Software sees 32-bit words unchanged, with the XOR on sub-word offsets and no
value swap. Linux's ordinary `readX` and `writeX` use the same swizzle as its port accessors and do not swap values. Only its `__mem_*` variants, used by the string helpers (`readsX`, `insX`), call `cpu_to_le*`; that keeps a byte stream in order and is driver code, not hardware (established; `arch/mips/include/asm/mach-ip32/mangle-port.h:12-24` and `io.h`, Linux `db2ddb871435`). OpenBSD and NetBSD give the sub-word swizzle for ordinary accessors too (see "Driver evidence" below).

### Bus-master memory windows

The bridge gives PCI masters a 4 GiB memory space. The lower 2 GiB reach host
RAM, and the upper 2 GiB are for PCI-to-PCI memory (established, [mace] 159).
The lower 2 GiB split into two views of the first 1 GiB of host RAM.

| PCI address | View | Behaviour | Grade |
|---|---|---|---|
| `0x00000000` to `0x3fffffff` | byte swapped | Window existence established ([mace] 159). A fully enabled, aligned 64-bit write of `0x0807060504030201` delivers `0x0102030405060708` to memory ([guide] 380). | established (window); established (the 64-bit example) |
| same | byte swapped | For device-to-memory transfers, the byte at PCI address `A+i` lands at RAM byte `r+i` at every width (the ordered-stream mode, [guide] 558). Memory-to-device reads follow the same window but have no document of their own. Linux, OpenBSD and NetBSD use this window for ordinary PCI DMA. | inferred |
| `0x40000000` to `0x7fffffff` | native | Window existence established ([mace] 159). Values keep their numeric value. A byte at offset `p` sits at `p ^ 3`, a halfword at `p ^ 2`, and the two halves of a 64-bit value arrive swapped ([guide] 558 to 559). | window established; per-byte rule inferred (the guide names two modes, not these windows) |
| `0x80000000` and up | PCI-to-PCI | Not host RAM (established, [mace] 159 to 160). PCI device memory BARs belong here (established, [mace] 159). | established |
| partial or disabled byte enables, other reverse-direction cases | unknown | | unknown |

A 64-bit native-view write with disabled byte positions can store bad data
(revision 0 only, established, [mace] 167). Revision 0 is covered below.

### CPU apertures onto PCI memory

| CPU physical | PCI memory | Relation | Grade |
|---|---|---|---|
| `0x280000000` to `0x2ffffffff` | `0x80000000` to `0xffffffff` | CPU = PCI + `0x200000000` | established from the drawn address figure ([mace] 159 to 160); values as printed in the figure |
| `0x1a000000` to `0x1bffffff` | `0x80000000` to `0x81ffffff` | CPU = PCI - `0x80000000` + `0x1a000000` | the 32 MiB span is drawn (established); the span that works depends on the CRIME revision |

On the Petty Crime CRIME variant, PCI low memory at `0x1b000000` to
`0x1bffffff` hangs the system. The range `0x1a000000` to `0x1affffff` aliases
correctly (established, [mace] 167). The fitted O2's CRIME revision is
unknown, so the low alias size is unknown too. The MACE host-bridge revision
readback cannot tell the two CRIME variants apart.

### Revision 0 errata

The specification lists these under revision 0 and gives no status for later
revisions. The MACE 2.0 register readback is 1 (see `devices/mace_pci/registers.toml`).

- The bridge gives PCI I/O cycles a 4-byte-aligned address. Byte and halfword
  I/O accesses may miss on a device that decodes the full address (established,
  [mace] 167).
- A 64-bit native-view write with disabled byte positions can store bad data
  (established, [mace] 167). This does not affect 32-bit masters.

## Bursts and read-ahead

- A burst ends at a 128-byte line boundary. The bridge disconnects there, and
  a master that continues must start another transaction. The chip text's
  example is a 256-byte read: a 128-byte burst, a disconnect at the line end,
  and another transaction for the rest (established, [mace] 158).
- The bridge's virtual PCI cache line is at most 128 bytes. A device's
  configured cache-line size may be smaller (established, [mace] 158 to 159).
- Memory Read and Memory Read Line get the same read-ahead. Memory Read
  Multiple gets read-ahead only when PCI Control bit 11 is set, and then only
  when the master reads across a 128-byte boundary. See `devices/mace_pci/registers.toml`
  (established, [mace] 158 and 164).
- Read-ahead is a prefetch hint. It is not hardware cache coherency.
- A PCI memory write invalidates buffered reads for the same 128-byte region
  (established, [mace] 159). The specification does not say that a CPU store
  to RAM does the same, so that is unknown.
- Capacity, replacement order, latency, initial contents, and the effect of
  an interrupt that arrives during an outstanding prefetch are not documented
  (unknown). An implementation without retained prefetch data must say so and
  test the behaviour it claims.

## Interrupt delivery

- PCI inputs are level sensitive. MACE sends a new value to CRIME when an
  input's level changes (established, [mace] 179).
- The peripheral controller ORs each group of sources and sends the result
  to CRIME whenever the group's level changes (established, [mace] 179). Status
  bits 0 to 7 feed CRIME bit 6, bits 8 to 15 feed CRIME bit 5, and bits 16 to 31
  feed CRIME bit 4 (established, [mace] 179).
- The PCI inputs reach CRIME bits 8 to 15 when enabled, and the PCI error
  condition reaches CRIME bit 7 (established, [mace] 179).
- MACE interrupt messages must be strongly ordered with the DMA writes posted
  by the same source. The processor must not see a completion interrupt before
  that DMA data is visible in memory. This applies to PCI storage DMA and to any
  MACE DMA engine (established, [mace] 179). The rule does not settle the
  byte-swap view above.
- MACE reports each input's level change to CRIME, which does not latch the level (established, [mace] 179; CRIME 1.5
  specification PDF pp. 110 to 111). A PCI device's cause such as the AIC-7880's must therefore be acknowledged at that
  controller before the MACE and CRIME levels fall (inferred from the non-latching rule).
- A timer interrupt is acknowledged by writing its compare register. That is established
  ([mace] 147). That RTC and UART interrupts are acknowledged in those devices,
  after which the peripheral group falls, is inferred: the specification names
  no acknowledge for them ([mace] 125 to 126).
- Peripheral mask bits gate delivery. They do not clear the device condition
  behind a status bit (inferred from [mace] 147, which clears the timer condition by writing the compare register; the specification does not state it).

<!-- Question: which CRIME interrupt status bit does each chip raise, and how does each reach memory?
     Evidence: the CRIME unit in the crime repository, platforms/ip32/mace-base.md (PCI bits, bus-master
     windows), the VICE note in the crime repository (window 0x17000000, DMA through a 64-entry TLB). -->
```mermaid
flowchart TB
  cpu["CPU"]
  subgraph crime["CRIME"]
    mem["memory controller"]; irq["interrupt status"]
  end
  ram[("system memory")]; gbe["GBE"]; vice["VICE"]
  mace["MACE: PCI bridge, audio, video,<br/>serial, ethernet, timers"]
  cpu <-->|"windows from 0x10000000"| crime
  cpu <-->|"window 0x17000000"| vice
  cpu <-->|"windows from 0x18000000"| mace
  mem <--> ram
  gbe -->|"frame buffer reads"| mem
  vice -->|"DMA via 64-entry TLB"| mem
  mace -->|"bus-master DMA"| mem
  gbe -->|"bits 16-19"| irq
  vice -->|"bit 31"| irq
  mace -->|"PCI 8-15, PCI error 7, peripheral 4-6"| irq
  mem -->|"memory error 21, CPU error 20"| irq
```

## PCI reset

| Fact | Grade | Source |
|---|---|---|
| `PCIRst_N` is a PCI-group output in the chip's pin table. It is the only PCI-group reset signal there. | established | [mace] 188 |
| No bit of the six PCI host registers drives it. The control register holds interrupt enables, SERR and parity response, arbiter setup and error enables. The flags register holds latches. The revision register is a flush write. | established | [mace] 161 to 165, Tables 85 and 86 |
| Ring-base bit 0 resets the external serial and parallel controllers through the `RstISA` pin in the ISA pin group, not a PCI pin. | established | [mace] 123 and 185 |
| Linux and OpenBSD never reset the PCI bus. | established for those drivers only; a driver that never resets says nothing about the hardware | public Linux and OpenBSD sources |
| The IRIX O2 driver guide's PCI chapter has no bus reset call. | established as an absence in that guide | [guide] chapter 15 |
| On an O2, the specified way to assert PCI RST# is whatever asserts the board's cold reset. | inferred | the pin names and the absence of any other reset control |
| `PCIRst_N` follows the chip's `SysReset` input, which is a CRIME-facing input. | the two pins exist (established, [mace] 194); whether they are connected, and the reset timing and polarity, are unknown | |
| What a PCI reset clears inside the bridge (error latches, read buffers, configuration state) | unknown | |

The specification shows no warm PCI reset register. Only a machine reset, which
returns the bridge and all PCI devices to power-on state, is specified as
resetting the PCI bus.

## Serial frontends

- Two external 16C550-compatible UARTs sit at `0x1f390000` and `0x1f398000`,
  with byte registers on a 256-byte stride (established, [mace] 133). The
  registers have the standard 16550 meanings, and the chip's serial mode is
  described as behaving exactly like a National 16550 while the serial DMA engine is disabled (established, [mace] 129).
- The TI IR and clock register sits at the 16550 scratch-register position.
  It is accessible only while LCR DLAB is set (established, [mace]
  126). Table 55 types every field read-only, so whether software writes it is
  unresolved.
- In that register, bit 7 selects the IR encoder and decoder. Bits 5:0 are a
  clock prescaler that divides the input clock by 0 to 31.5 in steps of 0.5
  (established, [mace] 126).
- With a 22 MHz input, prescaler 3 gives a 7.33 MHz baud-rate base, and 5.5
  gives the 4.00 MHz MIDI base (established, [mace] 126).
- Public Linux and OpenBSD code register the UART input clock as 1,843,200 Hz
  (inferred, established). That value is not what the 22 MHz path
  above produces by itself. The PROM stores `0x18` (divide by 12, about 1.833 MHz) there, inferred, which would make Linux's 1,843,200 Hz
  nearly right, and IRIX picks its own prescaler from 22 MHz; both are in the serial interrupts and clock section of [the MACE page](../../devices/mace/README.md).
- Device interrupts reach peripheral status bit 20 (port 1) and bit 26 (port 2),
  then CRIME bit 4 and R10000 IP2 (established, [mace] 125 and 179, CRIME 1.5 specification Table 5-5; the IRIX driver and Linux use the same
  bits, detail on the same MACE page).
- The TL16PIR552PH data sheet controls the port's external interrupt output with
  modem control bit 3, which master reset clears (inferred, TI SLLS222A printed
  pages 25 and 30). The part's identity in the O2 is not established, so this
  stays inferred until it is. The register items are in
  `devices/mace_uart/registers.toml`.
- The same data sheet puts the prescaler in the six low bits of the scratch-position
  register, says infrared is selected by "the seventh bit", and after reset makes UART 0 an
  infrared channel and UART 1 an ordinary UART (inferred, TI SLLS222A printed
  page 33). "The seventh bit" carries no bit number, so it does not clearly differ
  from the MACE specification's bit 7 above. The data sheet's UART 0 and UART 1 are not mapped to MACE ports 1 and 2 here, since
  that wiring is unknown. See the unresolved list.
- The MACE serial DMA channels are a separate feature, covered in
  [mace-serial-dma.md](../../devices/mace_serial_dma/mace-serial-dma.md). A PIO-only frontend must not claim
  DMA support.

## RTC frontend

- The external Dallas DS1687 calendar clock is reached through directly
  addressed byte registers on a 256-byte stride, at `0x1f3a0000` (established,
  [mace] 121 and 133). It is not an IOC3-style address and data pair.
- The MACE supplies the clock's alarm interrupt to peripheral status bit 8, and
  the clock has no DMA channel (established, [mace] 121, 125 and 133).
- Deassertion is taken to come from the clock's own status acknowledgment, and the MACE
  to have no separate response (inferred; [mace] 125 to 126 names none).

- Established: Linux registers a DS1685-compatible RTC at this address with a register step of `0x100`, BCD mode and an interrupt (`arch/mips/sgi-ip32/ip32-platform.c:95-131`, Linux `db2ddb871435`). That matches the 256-byte register stride above and shows the frontend's shape; it says nothing about the clock's RAM contents or power-on calendar value. OpenBSD's slice count and part name are under "Driver evidence" below.
- The contents of battery-backed RAM and the power-on calendar value are unknown. What the first-stage PROM writes there (bytes `0x37` to `0x3f`, with `0x3b` to `0x3e` always zero) is on [the first-stage page](../../software/firmware/ip32/prom-sloader.md).
  Register meanings belong to the clock's own contract, which this repository
  does not yet hold.

## Misc Control and the Number-In-a-Can line

- Misc Control sits at offset `0x08` of the peripheral block, beside the ring
  base and the interrupt status and mask (established, [mace] 122). It holds the
  Flash-ROM write enable, the Number-In-a-Can line control, the LED enables,
  the DP-RAM write enable and the timer test mode (established, [mace] 124).
  Its fields are in `devices/mace_isa/registers.toml`.
- The specification lists a "simple interface to Number-In-a-Can serial PROM"
  among the ISA features (established, [mace] 121). The register drives one
  bidirectional line. Bit 2 holds it low when clear and releases it when set.
  Bit 3 reads its current level (established, [mace] 124).
- The protocol on that line, its timing, the part on the other end and the
  bytes it holds are not in the specification (unknown).
- The specification puts the system serial number and the Ethernet address in
  the Dallas calendar module, which has a unique 56-bit silicon serial number
  embedded in it (established, [mace] 121). Nothing in the Misc Control
  description assigns the address to the Number-In-a-Can line, so the line is
  not a source for the address on the specification's evidence (established as
  an absence in [mace] 121 to 124).
- The specification says every register is read and written by 64-bit
  programmed I/O (established, [mace] 122). It does not say what a narrower
  access to Misc Control does, and it does not place a 32-bit word of the
  register in either half of the 64-bit value (unknown).

## Driver evidence and limits of the byte-lane sources (established unless stated)

Line numbers below come from the O2 base datasheet and were not re-opened in the driver trees.

**Device numbers and slots.** Linux's `fixup-ip32.c` (line 12) numbers PCI devices from 0 and calls device 2 the expansion slot, one lower than its
interrupt table. Linux and OpenBSD both treat the two AIC-7880 controllers as devices 1 and 2 (OpenBSD's `REXTVALID` fixup, `macepcibridge.c:401`).
NetBSD scans devices 0 to 4 only (`macepci_bus_maxdevs`). Linux's header calls slots 3 and 4 "N/C"; OpenBSD's row comments say "no slots" and
"unless you solder them". The O2 and O2+ hardware guides (007-3275-003 pp. 34, 43, 70; 007-4486-001 pp. 38, 47) describe one PCI board in one tray and
give it no slot label; after a card is fitted `hinv` lists it (established, guides).

**Interrupt rotations for devices 4 and 5.** OpenBSD gives device 4 CRIME inputs 15, 13, 14 and device 5 inputs 14, 15, 13, which matches the chip
table (established for the chip, MACE pp. 166 and 179); Linux and NetBSD give device 4 14, 15, 13 and device 5 15, 13, 14, the other rotation. Linux's
slot-0 INTA is the eleventh input after the CRIME base (offset 10, inferred from the OpenBSD value) and Linux says shared inputs 5 to 7 are "never
normally used". Linux's handler reads the CRIME status and then the peripheral status for groups 4 to 6, which agrees with the two-stage routing.

**Configuration data lane swizzle.** The PCI configuration data port is itself byte-lane swizzled by software: Linux selects bytes with
`(offset & 3) ^ 3` and halfwords with `((offset >> 1) & 1) ^ 1` (`ops-mace.c:39-88`). Current NetBSD defines `CHIP_WRONG_ENDIAN` (`pci_mace.c:373`) and
never undefines it, so its I/O tag also gets the swizzle, as does the older NetBSD bus code; this is the evidence behind "I/O space is the same as
memory space" (inferred). Linux's AIC driver stores little-endian descriptors in the byte-swapped DMA window, part of why that window is inferred to
carry an ordered byte stream. OpenBSD reaches 8-bit ISA registers at lane 7 of each 256-byte slice (`macebus.c`) and Linux's serial platform data uses
a 0x100 register shift (`ip32-platform.c:18-34`); OpenBSD maps 128 clock register slices and names the part DS1687 (`dsrtc.c:227-260`).

**Limits of the documents on byte lanes (established, document statements).** The MACE block diagram (p. 7) shows an endian converter in the PCI
controller on both the programmed-I/O and DMA paths; the address-map figure (p. 160) has no lane annotations; the CRIME 1.5 specification (PDF p. 52)
describes its reverse-endian alias only as swapping sub-64-bit references; the CRIME link carries big-endian 64-bit items (MACE p. 170). Software
allocation of CPU apertures differs by driver: Linux's 32-bit PCI resource uses the drawn 32 MiB range at `0x1a000000`, while Linux 64-bit and OpenBSD
use the high window (`0x2_8000_0000` up).

**Control error enables, bits 31:24 (Table 85, p. 164, with flags in Table 84, p. 163; established by name).** Bit 24 enables the overrun interrupt
(error flag 23, read-buffer overrun), 25 detected parity error (flag 24), 26 system error (flag 26), 27 illegal transaction (flag 27), 28 retry
(flag 28), 29 data parity (flag 29), 30 target abort received (flag 30), 31 master abort received (flag 31); flag 25 (interrupt test) has no enable. The
pairing is by name, not numbered by the table. That clearing an enable does not stop the flag latching is inferred from the enables and flags being
separate registers. The CRIME 1.5 specification (PDF pp. 110 to 111) also says level changes are reported without latching.

**PCI reset route (inferred from pin names only).** CRIME's cold-reset request (processor interface control bit 11) is a plausible software route to
`PCIRst_N` (MACE pp. 188 and 194); the specification does not connect them.

Unknown: where hardware places the bytes of a PCI I/O or memory access when the CPU runs little-endian (Windows NT on an O2). A stock NT miniport reads
plain bytes at `base + n`, which the big-endian placement cannot serve (established, weak; the supporting bring-up evidence was not
checked). Would be settled by an O2 capture of accesses at each width or the NT HAL's observed access pattern. Unknown: which byte offsets inside a
256-byte ISA slice decode as a register (the specification gives the decode, software uses lane 7); would be settled by reading lanes 0 to 7 of one
UART slice on hardware.

## Unresolved

- The `PCIRst_N` timing and what a PCI reset clears (see the reset table).
- Partial and disabled byte enables, and the 64-bit programmed I/O rule.
- The PCI error flags reset word. The register summary gives the flags register
  a reset of zero (printed page 162). The detailed table (Table 84, printed
  page 163) gives DEVSEL timing at bits 3:2 with reset 1, and fast back-to-back
  capable at bit 1 with reset 1. Public Linux and OpenBSD headers put DEVSEL at
  bits 7:6 (established: Linux `arch/mips/include/asm/ip32/mace.h:43-46`; the OpenBSD header, `sys/arch/sgi/localbus/macebus.h`, was not re-read, so the OpenBSD half is unverified). Until that conflict is settled, no complete reset word and no
  DEVSEL bit placement is asserted.
- The prescaler's reset value. The PROM and IRIX both write it before use, so no shipped program depends on it.
- Which part the O2's two external UARTs are. The TI data sheet is the only
  source for the modem control bit and the scratch reset above, so those stay
  inferred until the part is identified.
- The infrared select bit in the scratch-position register: bit 7 in the MACE
  specification (printed page 126). The TI data sheet (printed page 33) says only
  "the seventh bit", which reads as bit 6 or bit 7 depending on whether the count starts at 0 or 1, so it is not a settled difference. The MACE reading is established as printed.
- Whether the scratch value survives the MACE external reset from ring-base bit
  0. The TI data sheet says master reset has no effect on it, but nothing shows
  that the MACE reset pin is a master reset.
- The physical pin that the second onboard SCSI controller uses (the table
  label and the route to CRIME bit 9 disagree on the label).
- The serial DMA channel blocks, which [mace-serial-dma.md](../../devices/mace_serial_dma/mace-serial-dma.md)
  covers, and their open questions.
- The Number-In-a-Can line protocol, timing, part and contents (see the Misc
  Control section above).
- Narrow access to Misc Control (see the same section).
- Slot width and signalling voltage.
- Read-buffer capacity, replacement, latency and initial contents, and whether
  a CPU store invalidates read buffers (see the bursts and read-ahead section).
- Whether PCI Control bit 16 invalidates only prefetch buffers or all read
  buffers, as the printed table's split suggests (see `devices/mace_pci/registers.toml`).
- Bus grant timing under PCI Control bit 15 (park on host or on the last master
  in use). The published text names the two parking targets and nothing about
  when a grant moves between them (unknown).
