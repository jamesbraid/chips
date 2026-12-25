# mace_pci

MACE PCI control block: error capture, interrupt and error enables, read-buffer revision, and the configuration address and data ports. Offsets are from the block base (constant BASE). Only these six registers exist in the block, and they are not repeated across it (established, printed page 161; the general rule on page 181 that registers repeat to fill their block is overridden here by the explicit statement on page 161). A read of any other offset in the block returns 0xff in each byte position it covers, and a write to one is discarded (established, printed pages 161 and 162).

Source: published MACE 2.0 I/O ASIC specification (printed pages 161 to 165), public Linux MACE PCI accessor, and OpenBSD and NetBSD O2 MACE drivers.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). What the IRIX kernel, the PROM and the diagnostics expect of the error flags is in [kernel-errors.md](kernel-errors.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).

## PCI control (`0x1f080008`): reset value and what firmware leaves in it

Also searched as: MACE PCI control reset, `PCI_CONTROL`, interrupt enable bits left set after reset, aic78xx selection-timeout interrupt lost.

- **Hardware reset: 0.** Every bit of the register resets to zero (established, MACE 2.0 specification Table 85, printed pages 164 and 165), so
  bits 0 to 7, which let PCI inputs 0 to 7 reach CRIME bits 8 to 15, are all off after reset. No held source says real hardware
  leaves any bit set.
- **The O2 PROM does not turn the PCI inputs on.** The standalone library's PCI set-up writes the whole register with
  `0xff000500` (error enables 31:24, parity response bit 10, SERR bit 8; bits 0 to 7 clear) after clearing the error flags; the
  Adaptec diagnostic writes `0xff000503` and reads it back. So a guest that starts from the standalone PROM init finds bits 31:24, 10 and 8 set and
  every PCI input enable (bits 7:0) clear (established, IRIX source `init_pci` in the standalone library and the PROM diagnostics). Enables 0 and 1 from that write do not persist: it belongs to the PCI configuration-space test of the `ide` diagnostics program, not to the boot path, and the test writes `0xff000500` back before it ends (established, IRIX source of the `ide` PCI diagnostic).
- **The IRIX kernel writes `0xfe008dff`** in its machine-level reset (`mlreset`), or `0xfe0085ff` with read-multiple prefetch disabled:
  all eight input enables (bits 7:0), SERR and parity bits 8 and 10, arbiter parking bit 15, error enables 31:25, and bit 11 for read-multiple prefetch
  (established, IRIX kernel `mlreset`; see [the MACE page](../mace/README.md#pci-error-path-established-mace_pci_error-pci_error_intr-badaddr-vec_dbe-mlreset)).
  A guest that never writes bits 7:0 therefore gets no PCI interrupt through MACE: the input enables are the guest's job.

## Reset values

Source for every row: MACE I/O ASIC Specification, chip revision 2.0, July 16 1996 (printed pages 162 to 165, tables 82 to 86).

| Register | Reset | Rating |
|---|---|---|
| error address | 0 | established |
| error flags | bits 1 and 2 (fast back-to-back, DEVSEL medium) read 1, so the table gives `0x6`; the register summary on page 162 says 0 | the bit-level values in Table 84 are established; the whole-word reset `0x6` is **inferred**, because the register summary on page 162 says 0 and the bit-3:2 placement also disagrees with the public Linux header (bits 7:6), see [the register conflicts](../../questions/mace-register-conflicts.md). Use `0x6` for the whole word (inferred: the bit-level table is more specific than the summary, and bits 0 to 3 are read-only status). No held source settles bits 1 to 3; a read of the register on a real O2 before firmware writes it would (owner approval). Because of that conflict and the DEVSEL placement, a test should assert only the bits it needs, not the whole word |
| control | 0: every interrupt enable, parity, SERR, arbiter and parking bit clear | established |
| flush / revision | the table gives 0 for the register but a read returns the bridge revision (0 on MACE 1.0, 1 on MACE 2.0): the value read is never a reset value | established |
| CONFIG_ADDRESS, CONFIG_DATA | 0 for both: table 82 (printed page 162) prints `0x0` | established (the printed value; not measured on a part) |

What firmware leaves is not a reset value; see the PCI control section above.

## Bring-up sequence

Specification facts (established, printed pages 161 to 165): the bridge is bus 0 and the only configuration route is mechanism 1 through `CONFIG_ADDRESS` and `CONFIG_DATA`; a type 0 cycle puts a single one in address bits 17:11 to select the device, with the function in bits 10:8 and the register in bits 7:2 (printed page 161). Control bits 7:0 start disabled, so software must enable each PCI input before a device interrupt reaches CRIME.

Software order, as the PROM and the IRIX kernel do it (established, IRIX standalone and kernel code read in full):

1. Write the error flags with 0, then the control register as a full word (the PROM `0xff000500`, the kernel `0xfe0085ff` or `0xfe008dff`; the values are explained above).
2. Scan devices 1 to 3 through the configuration ports: write command 0, size each base address register by writing all ones and reading back, assign addresses from a shared allocator, then set the command register. The PROM's detailed result for the two onboard SCSI functions is in [the platform page](../../platforms/ip32/mace-base.md#what-the-prom-leaves-in-the-onboard-scsi-functions-configuration-space).
3. Install the PCI error handler on CRIME vector 7 and enable the inputs the drivers use (bits 7:0).

Linux follows the same shape: it clears the error address and error flags, then writes the control register with `0xff008500` (error enables 31:24, parity response, SERR, parking), leaving the eight input enables clear (established, `arch/mips/pci/pci-ip32.c`, `mace_init`). Nothing in the specification requires the order. The specification marks the error address read-only, yet Linux and NetBSD both write it at attach. Whether that write is discarded or clears the address is unknown (see [the register conflicts](../../questions/mace-register-conflicts.md)).

## Interrupts

Established (specification printed pages 164, 166 and 179). PCI inputs 0 to 7 are level sensitive. Input n reaches CRIME interrupt bit 8 plus n when control bit n is set. Inputs 0 and 1 are the two SCSI controllers, 2 to 4 are the INTA lines of three slots and 5 to 7 are shared INTB to INTD lines wired in a spiral (table 87). Error conditions reach CRIME bit 7 when the matching enable in control bits 24 to 31 is set. MACE sends the new level to CRIME whenever a group's level changes and does not latch it, so the cause must be cleared at the device. Interrupt messages must be strongly ordered after DMA writes posted by the same source (printed page 179); see [timing and ordering](#timing-and-ordering).

The interrupt test bit (error flags bit 25, set by software) sends one interrupt packet to CRIME. Its read-back differs by bridge revision, see [revision differences](#revision-differences).

Which processor pin each CRIME bit reaches belongs to [the CRIME repository](https://github.com/jamesbraid/crime). The board routing of each device's INTA to a bit is in [the platform page](../../platforms/ip32/mace-base.md#interrupt-routing).

## DMA and bus-master windows

The bridge has no descriptors: bus masters (the two SCSI controllers and slot cards) issue ordinary PCI memory cycles, and the bridge turns them into CRIME memory transactions. All of this is established from specification printed pages 157 to 160 unless marked.

- The bridge responds only to PCI memory cycles in the lower 2 GiB, single or burst, 32 or 64 bit data. Memory cycles in the upper 2 GiB, all I/O cycles and dual-address cycles are ignored.
- PCI `0x00000000` to `0x3fffffff` is a byte swapped view of the first 1 GiB of host memory and `0x40000000` to `0x7fffffff` a native view. PCI `0x80000000` and up is PCI to PCI space, not host RAM.
- The PCI address is a RAM offset, not a CPU physical address. How CRIME places a RAM offset in the CPU map, and bank decode, are in [the CRIME repository](https://github.com/jamesbraid/crime).
- Bursts end at a 128-byte line boundary and the master must start a new transaction (printed page 158).
- Exact byte positions per width in each window are not in the specification. The software-expectation rules and the one published driver-guide example are in [the platform page](../../platforms/ip32/mace-base.md#bus-master-memory-windows).

Unknown: how partial or disabled byte enables, and unaligned 1 to 7 byte bus-master reads and writes, land in memory in each window; would be settled by a bus-master capture on a real O2 or a MACE document with the byte-lane table.

Read-ahead. With control bit 11 set, a Memory Read Multiple that crosses a 128-byte boundary prefetches the next 128 bytes; clear, it behaves like Memory Read and Memory Read Line (printed pages 158 and 164). Bits 16 to 23 of the control register select read-buffer invalidation when the matching PCI interrupt input asserts; bit 16 is worded as prefetch buffers and bits 17 to 23 as all read buffers. A write to the revision register invalidates the read buffers whatever the data. A PCI memory write invalidates buffered reads of the same 128-byte region (printed page 159); the specification does not say a CPU store does. Buffer capacity (the feature list says two kilobytes of read-ahead buffering, printed page 8), replacement order and latency are not stated.

Arbitration. Five external masters. The default is round robin for all; control bits 9 (revision 1 only), 12, 13 and 14 move masters 6, 3, 4 and 5 into a fixed higher-priority level (printed pages 164 and 165). The two statements of the order inside that level disagree: table 85 ranks the requests 6, 5, 4, 3 from first to fourth priority, while the text after it says slot 3 has the highest priority and slot 1 the lowest, naming the devices 3 to 6 in one place and slots 1 to 3 in another. Which holds, and which slot each request belongs to, is unknown; two masters held in the fixed level and requesting together on a part would settle it. Bit 15 parks the bus on the host (0) or on the last master used (1). Unknown: grant timing under either parking choice; would be settled by a bus trace or the MACE arbiter description, which the published specification does not give.

- Driver address choices (established): Linux's ip32 helper maps a CPU physical address to a PCI device address by masking with `0x3fffffff` and restores a high-memory placement for offsets at or above 256 MiB (`arch/mips/sgi-ip32/ip32-dma.c`, `c339f4010dea`), and OpenBSD's `mace_pcibr_pa_to_device` masks with the CRIME memory mask (`sys/arch/sgi/pci/macepcibridge.c`), so both hand PCI devices lower-window (byte swapped) addresses. NetBSD's examined IP32 attachment uses its generic DMA tag. These show which window software uses, not which byte lanes the chip uses.
- CRIME places RAM offset `r` at CPU physical `0x40000000 + r`; only offsets below 256 MiB also appear at the low CPU alias `r`. So PCI `0x10000000` (swapped view) and `0x50000000` (native view) both name RAM offset `0x10000000`, CPU physical `0x50000000`, while CPU physical `0x10000000` is not RAM. Bank control decodes the offset into a bank with 32 or 128 MiB spans, lowest-numbered matching bank winning (established, CRIME 1.5 specification revision 0.3, PDF pages 47 to 52 and 135 to 137, 152). The DIMMs of a given O2 are not identified by these pages.
- The bridge is a PCI target for 32-bit and 64-bit data and does not accept a dual-address cycle, so a 64-bit data width does not mean a PCI address above 32 bits (established, printed pages 157, 158 and 161). The specification gives no complete bus-master byte-enable or unaligned-access rule in these pages. A 256-byte read is a 128-byte burst, a target disconnect at the cache-line end and a second transaction for the rest (printed page 158), and PCI 2.1 treats Disconnect as a normal target termination at a resource boundary (printed pages 41 to 43). What the chip does with a burst that crosses from the swapped view into the native view is **unknown**; a bus-master read across PCI `0x3fffffff` to `0x40000000` on a part would settle it.
- Byte placement, what is known: the O2 driver guide (007-3443-002, printed pages 379 and 380) says the O2 PCI adapter does not respond to REQ64#, describes a 64-bit logical transfer as two 32-bit data phases, and says swapping acts on 64-bit units (established; the guide gives one numeric full-unit write example, restated on [the platform page](../../platforms/ip32/mace-base.md#bus-master-memory-windows)). Revision 0 can store bad data for a 64-bit native-view write with disabled byte lanes (printed page 167). No printed page gives a per-byte map for short, unaligned or disabled-lane transfers in either direction; a published PCI-to-CRIME lane diagram or a byte-addressed bus-master capture would settle it.
- Established for CPU access to a device's memory BAR: OpenBSD reaches the high PCI memory window with `o ^ 3` for bytes, `o ^ 2` for halfwords and `o` for words (`macepcibrvar.h`, `macepcibridge.c`), and Linux applies the same `^ 3` adjustment to byte accessors and none to words (`mangle-port.h`, `io.h`, `ops-mace.c`; the configuration-data adjustment there does not by itself establish memory-BAR placement). The specification does not state this mapping for the revision-1 bridge, whether both CPU windows share it, or which revision an O2 carries (page 165; the revision-0 PCI I/O subword erratum on page 167 does not bear on device memory).


## CPU windows onto PCI

Established from the address figure (printed pages 159 to 161); the figure's address labels are as printed.

| CPU physical | PCI space | Notes |
|---|---|---|
| `0x18000000`, 32 MiB | I/O `0` to 32 MiB | also double mapped into KSEG1 |
| `0x1a000000`, 32 MiB | memory `0x80000000` to `0x81ffffff` | CPU = PCI - `0x80000000` + `0x1a000000` |
| `0x100000000`, 4 GiB | I/O, full space | drawn in the figure |
| `0x280000000`, 2 GiB | memory `0x80000000` to `0xffffffff` | CPU = PCI + `0x200000000` |

Every I/O cycle goes to a PCI device: no MACE or CRIME register is visible in PCI I/O space (printed page 161). The bridge masters only single 32-bit data phase transactions (printed page 157). The earliest CRIME ("Petty Crime") hangs on an access to the upper 16 MB of the low I/O and low memory windows (`0x19000000` and `0x1b000000` ranges, printed page 167); an O2 whose PROM brings up the display has a CRIME that reads ID `0xa1`, since that PROM stops at any other value including the earliest part's `0xa0` (inferred; [the PROM display page](../../software/firmware/ip32/prom-firmware-gbe.md)), so such a machine is not the earliest CRIME. A machine run only from the serial console is not covered, and a CRIME ID read on it would settle that. Unknown: what an I/O or memory cycle that no device claims returns and which error flags it sets; would be settled by reading a vacant I/O port and a vacant memory address on a real O2 and then the error flags. The specification only describes the configuration case.

Established ([mace] printed page 173, section 10.1.5 and table 88): messages on the CRIME link carry a six-bit tag naming the functional block. CPU programmed I/O to PCI uses three tags: `0x1C` for configuration space and the low I/O and memory windows, `0x1D` for PCI I/O, and `0x1E` for PCI memory. The tags `0x20` to `0x2F` name the sixteen PCI prefetch buffers, and `0x1F` and `0x30` to `0x3F` are unused PCI tags. The table gives no byte-lane rule for any tag, so it does not say how a CPU byte address selects a byte of a device's memory BAR; the lane rule stays established (see the byte-order paragraph below). Unknown: whether the tag a CPU access takes depends on which CPU window it came through (low alias versus the `0x280000000` window) or on the PCI address it reaches, since the table names only the destination classes. Would be settled by the CRIME specification's description of the tag assignment on the processor side.

Established: Linux maps PCI I/O at `0x18000000` for 32 MiB.

## Byte order

Established: the link between CRIME and MACE is big-endian, 64-bit doublewords sent as two 32-bit words, with no endian switching on that link (printed page 170). The host bridge registers are 32-bit words at 4-byte offsets. Established: the CPU reaches PCI memory and I/O space with an address swizzle (`p ^ 3` for bytes, `p ^ 2` for halfwords, none for words) and no value swap; the PCI driver guide states the offset rule and all three public kernels agree. Bus-master data uses the two windows above. The full tables with ratings, the I/O versus memory space question and the little-endian CPU question are in [the platform page](../../platforms/ip32/mace-base.md#pci-byte-positions). No MACE page gives a byte-lane table, so the lane rules there are established or inferred, never established for hardware.

### Byte placement evidence, line by line

- **Device-memory formula.** The software-expectation rule for CPU access to a device's memory BAR at PCI address `B` and byte register offset `r` is: CPU physical
  `0x1a000000 + (B - 0x80000000) + (r ^ 3)` through the low alias (`B` in `0x80000000` to `0x81ffffff`), or `0x200000000 + B + (r ^ 3)` through the high window.
  Window translation places the BAR, `r ^ 3` chooses its byte lane, the register offset stays `r` and bytes are not endian-swapped. Example, BAR at `0x80001000`: a byte access
  at CPU `0x1a001084` or `0x280001084` reaches BAR byte `0x87`, while `+0x87` reaches `0x84`. Word accesses are not remapped or split. The addresses are selected examples, not
  observed O2 BAR assignments. Linux selects the high device-memory window on 64-bit builds and the low alias on 32-bit builds (`mace.h`, `pci-ip32.c`); OpenBSD's Adaptec
  driver takes the memory BAR when present and accesses its registers as bytes. Established, public drivers.
- **Published full-unit write, restated at the PCI pins.** The driver guide (007-3443-002, printed pages 379 and 380) says the O2 adapter does not answer REQ64#, so a 64-bit
  logical transfer is two 32-bit data phases, and that swapping acts on 64-bit units; its one numeric example is a bus-master write of `0x0807060504030201` through a swapped address
  arriving in memory as `0x0102030405060708`. PCI 2.1 puts the least significant byte of each data phase on lane 0 (printed page 9), a linear memory burst advances four bytes per
  phase (page 28), and a 64-bit master that is refused REQ64# sends the upper word on the lower 32 data lines in the second phase (pages 109 to 111). For an aligned write with all
  four byte enables on in each phase the item is therefore, on AD[31:0], `0x04030201` (lanes `01 02 03 04`, bytes `A+0` to `A+3`) then `0x08070605` (lanes `05 06 07 08`, bytes
  `A+4` to `A+7`). If host memory presents `0x0102030405060708` in the big-endian format of the CRIME to MACE link, ascending memory bytes would also be `01` to `08`, so an identity copy
  reproduces that one vector. **Inferred**: neither the guide nor the MACE specification shows the lane map between PCI and the link or observes byte-addressed RAM, so this does not
  establish an identity or a swap for either window.
- **The link.** MACE numbers bytes big-endian on the 64-bit CRIME link: byte 0 in the high bits, high 32-bit word first (printed page 170). In read and write sub-block packets bit 0 of the
  eight-bit mask disables byte 7 (pages 176 and 177). CRIME 1.5 says a native reference preserves memory-system byte order and a reverse-endian sub-64-bit reference swaps bytes (PDF page
  52), and its doubleword figure shows two 32-bit transfers on the link (PDF pages 66 and 67). **Established** as what the specifications say. None of these passages maps a PCI byte
  enable and address to a RAM byte.
- **What no source gives.** The mapping from each PCI byte address and transaction width in each window to RAM byte addresses and values, for reads and writes, including 8-, 16-, 32- and
  64-bit transfers, disabled lanes, the upper native window and a burst that crosses a 32-bit, 128-byte or `0x40000000` boundary, is **unknown**. A published PCI to CRIME lane diagram or a
  byte-addressed bus-master capture would settle it. The revision 0 erratum (a 64-bit master writing the native view with disabled lanes stores bad data, printed page 167) does not define
  the swapped-window rule or behaviour on revision 1.
- **Read-ahead wording.** The bridge's virtual PCI cache line is at most 128 bytes and a device's configured cache line may be smaller (printed pages 158 and 159). Memory Read and Memory
  Read Line are treated alike and are what a master uses when it will stop before the next 128-byte boundary; Memory Read Multiple with bit 11 set may fetch the next 128-byte region. This
  is a prefetch hint, not cache coherency. Bit 11 resets to zero (page 164).

## Error behaviour

The error flags and the address register, what sets them and what each interrupt enable does, are in [the MACE page](../mace/README.md#error-reporting-for-a-refused-or-timed-out-cpu-access). In short (established, printed pages 161 to 163):

- A master abort on a configuration cycle sets flags 31, 19 and 20 and captures the configuration address; clearing 31 clears 19. Bits 20 and 21 and the address stay, invalid, until the next error condition (printed page 162). Bits 20 and 21 are read-only, so writing 0 to the flags does not clear them. The next error presumably sets both afresh, so bit 20 reads 0 after a later I/O or memory abort (inferred from "invalid until the next error").
- An illegal transaction size to any of the six registers may give unexpected results and sets flag 27.
- A cycle no device claims: **master abort** is the flag, **received master abort** (bit 31) together with
  **error address for master abort** (bit 19), which holds the failing address (printed page 163). Bit 31 is
  established from software for configuration reads (the PROM and `ide.IP32` read the flags after the data, see
  [the kernel-errors page](kernel-errors.md#a-configuration-read-of-an-absent-device)). The second address-type flag
  depends on the cycle: a configuration cycle also sets bit 20 (established, printed page 162). A memory-space cycle would
  set bit 21, "error address to memory space" (inferred from the table's bit names, printed page 163). The
  specification gives no example for memory or I/O cycles, and an I/O cycle has neither type bit, so its pair is
  **unknown** beyond bits 31 and 19 (inferred). Settling route: read the flags after a deliberate read of an empty memory
  address and of an empty I/O address on a part, which needs the owner's approval.
- A read of an unlisted offset in the 512 KiB block returns all ones in every byte lane and a write is discarded.
- The error address is valid only while one of flags 16 to 19 is set.

Established: IRIX treats a master abort on configuration as the normal outcome of an empty slot and drops it without a message; it reads an all-ones configuration word as "no device".

Unknown: the value the configuration data port returns on a master abort (the specification gives none); would be settled by reading `CONFIG_DATA` for an empty slot on a real O2. PCI 2.1 has a master-aborted read return all ones, and the IRIX all-ones "no device" test relies on that (established), so a model should return all ones until a read says otherwise (inferred). The PROM and `ide.IP32` do not depend on the data value: after the data read they test bit 31 of the error flags and, if it is set, return all ones themselves (inferred from software, [kernel-errors](kernel-errors.md)).

Unknown: the value a read of `CONFIG_ADDRESS` returns. The specification lists the register write-only and gives no read value; would be settled by a read of `CONFIG_ADDRESS` on a real O2.

**Clearing bits 17 and 18.** Bits 17 (data parity address valid) and 18 (target abort address valid) are read-only. Each
clears when its error flag does, by writing 0 to bit 29 or bit 30 (established, printed pages 162 and 163). Shipped
software clears them that way: the IRIX kernel writes 0 to the whole register after reading flags and address
(established, `pcimh.o` `0x21f4` to `0x221c`), and the 4.18 PROM and `ide.IP32` write back a value with bits cleared
(established, PROM image offset `0x1af90`, `ide.IP32` `0xa00ee4a8`).

Unknown: whether a second error keeps the first captured address or replaces it, while the first address-valid flag is
still set. The specification's "if the first error condition detected is a master abort" (printed page 162) introduces an
example and states no first-error-only rule. The IRIX handler clears the flags at once, and neither it, the PROM,
`ide.IP32`, Linux, NetBSD nor OpenBSD was found to depend on either behaviour.

## Timing and ordering

- The bus clock is 33.33 MHz (established, printed page 157).
- Printed page 179 requires an interrupt message to CRIME not to pass DMA write data from the same source (but see the contradiction below).
- A PCI write invalidates buffered reads for the same 128-byte region (established, printed page 159). A flush through the revision register takes effect on a write of any value; the specification gives no latency.
- Software must still do its own CPU cache maintenance: the system has no hardware cache coherent I/O (printed page 157, "optional cache coherency signals are not supported").
- Link level ordering (established, printed pages 171 and 172): transactions from CRIME to one MACE subsystem complete in issue order, but two PIO writes to different subsystems may complete out of order; CRIME keeps at most two PIO writes or one PIO read outstanding; transactions CRIME starts and transactions MACE starts have no ordering between them.
- The specification contradicts itself on interrupt ordering: the interrupt map (printed page 179) requires interrupt messages to be strongly ordered with DMA writes from the same source and bans out-of-band signalling, while the system interface chapter (printed page 172) says interrupt packets bypass pending memory writes in CRIME and software should flush with one PIO read. Which holds on the fitted CRIME is unknown; it would be settled by a CRIME specification revision statement or a hardware test of a DMA write followed at once by its interrupt, and software that does the PIO read is safe either way.
- Unknown: the effect of a PCI interrupt arriving during an outstanding prefetch; would be settled by a test on a real O2. The held specification says only that flushing or interrupt-triggered invalidation while a read is in progress is broken in host bridge revision 0 (printed page 167) and is silent on revision 1 (MACE 2.0).

## Revision differences

The revision register reads 0 for MACE 1.0 and 1 for MACE 2.0 (established, printed page 165). Differences the specification prints, between host bridge revision 0 and 1:

| Item | Revision 0 | Revision 1 | Source |
|---|---|---|---|
| control bit 9 | reserved, read only | arbiter level for REQ_N[6] | printed page 164 |
| error flags bit 25 (interrupt test) | clears itself one clock after being set, always reads 0 | stays set until software writes 0 | printed page 162 |
| read-buffer invalidation (flush write or interrupt triggered) | listed as broken: bad read data may result while a read is in progress | not listed | printed page 167 |
| PCI I/O cycles | 4-byte aligned address, so byte and halfword accesses may miss devices that decode the full address | not listed | printed page 167 |
| upper 2 GiB of PCI I/O | aliased to the lower 2 GiB | not listed | printed page 167 |
| Memory Read or Read Line after Memory Read Multiple | treated as Memory Read Multiple | not listed | printed page 167 |
| fixed-priority arbiter | can grant two devices at once if more than one is in the fixed level | not listed | printed page 167 |
| 64-bit master write to the native view with disabled byte lanes | bad data written | not listed | printed page 167 |

The page-167 list is headed for revision 0 and gives no status for revision 1, so absence from the list for revision 1 is not evidence of a fix. Which revision a given O2 carries is **unknown**; it would be settled by a read of `0x1f08000c` on that board, and no held capture has one.

## Software expectations

IRIX kernel and PROM use of each register, the handler's decode and the probes that read CRIME's status after a refused access are in [the MACE page](../mace/README.md#pci-error-path-established-mace_pci_error-pci_error_intr-badaddr-vec_dbe-mlreset) and [its comparison with the public drivers](../mace/README.md#against-the-public-drivers). Linux and the BSDs configure through `CONFIG_ADDRESS` and `CONFIG_DATA` only and do not reset the PCI bus.

- Parking and flush: control bit 15 (reset zero) parks the grant on the host when clear and on the last master in use when set, and is a field separate from bit 11 (Memory Read Multiple read-ahead) (established, [MACE 2.0 specification] printed page 164, table 85). Linux names the two fields separately and programs parking as part of a wider control word (`arch/mips/include/asm/ip32/mace.h` and `arch/mips/pci/pci-ip32.c` at `c339f4010dea`; established, which shows the field exists and says nothing about grant timing). Every 32-bit write to `0x1f08000c` requests read-buffer invalidation whatever its data, and a read returns the bridge revision, 1 on MACE 2.0 (established, printed page 165). Buffer capacity, replacement policy, invalidation latency, prefetch races, arbitration fairness and the effect on CPU cache coherency are **unknown**; the specification gives none of them.
- Configuration registers a present function does not implement: PCI Local Bus Specification 2.1 (printed page 186, section 6.1) requires a write to a reserved register of a present device to complete normally with the data discarded, and a read of a reserved or unimplemented register to complete normally and return zero (established for the PCI rule). Pages 197 and 198 describe the all-ones sizing probe of base-address and expansion-ROM registers; an unimplemented base-address register reads back zero. An access to an absent device or function is distinct and ends in the bridge's master abort with all-ones read data. So a probe of BAR2 to BAR5 (`0x18` to `0x24`) or the expansion-ROM register (`0x30`) of a function that lacks them completes without a MACE error (inferred for the MACE bridge from the PCI rule; the MACE specification does not repeat it).


## Errata and driver workarounds

- The hardware errata are the revision 0 list in [revision differences](#revision-differences).
- Established (IRIX 6.5.30 kernel): `rad_attach` clears control bit 11 (read-ahead) and checks that it stuck, printing a message if it did not. The kernel never uses byte or halfword accesses to `CONFIG_DATA`: it reads or writes the whole word and merges narrow fields in software (Linux does use byte and halfword accesses, at lane `(reg & 3) ^ 3` and `((reg >> 1) & 1) ^ 1`; the specification gives no lane rule for the sub-word forms it lists, unknown, and a byte read of a known register on a part would settle it, see [the platform page](../../platforms/ip32/mace-base.md#pci-byte-positions) for the driver evidence), and keeps only the low 16 bits of the old command/status word so a write never stores ones into the status half.
- The kernel writes 0 to the whole error flags register to clear it, not `flags & ~mask` as NetBSD does.

## Board wiring

Chip wiring is established from the specification (printed pages 164, 166 and 179); which of it is populated on the O2 board is established or inferred. The full table of devices 1 to 5 with each interrupt pin, the PROM's base address assignments and the expansion slot facts are in [the platform page](../../platforms/ip32/mace-base.md#pci-bridge-and-expansion-bus). Summary:

| PCI device (as the public drivers number them) | Function | INTA to CRIME bit | Rating |
|---|---|---|---|
| 1 | onboard SCSI controller 0 | 8 (input 0) | INTA established by the chip tables |
| 2 | onboard SCSI controller 1 | 9 (input 1) | Input 1 to CRIME 9 established; the physical pin the second chip drives is unknown (an O2 schematic would settle it), and table 87 labels the input INTB# |
| 3 | the PCI option board | 10 (input 2), INTB to INTD on 13 to 15 | established (chip wiring); inferred (connector wiring) |
| 4 and 5 | chip slots one and two, no slot on the stock board | 11 and 12 | established (chip wiring); inferred (absence of a slot) |

Unknown: slot width and signalling voltage; would be settled by an O2 schematic or a measurement of the slot, since the hardware guides read here do not state them. Unknown: whether `PCIRst_N` follows the system reset input; would be settled by a schematic, not held. The held specification's pin list shows `PCIRst_N` as an output of the chip (printed page 188), `SysReset` as an input (page 194) and `RstISA` as an output (page 185), and does not say what drives `PCIRst_N`. The PCI reset facts are in [the platform page](../../platforms/ip32/mace-base.md#pci-reset).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA and bus-master windows](#dma-and-bus-master-windows) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: the bridge moves words and bytes and has no pixel data |
| algorithms | Not applicable: the bridge has no packet filter, hash or CRC |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at 3223e009a651 on 2026-12-24: 0 gaps fixed, 13 hardware-only, 16 model approximations listed below. Partial: the page changed after this read and needs a fresh one; whether a second error replaces the captured error address or keeps the first, and whether a later I/O or memory abort clears bit 20 (printed page 162 of the MACE specification states neither).

- Config-data master abort reads all ones; the page leaves the value unknown (inferred from the PCI rule).
- CONFIG_ADDRESS reads all ones; the page gives no read value for the write-only register.
- Only error flags 31, 27, 20 and 19 are ever set; the other error bits are not implemented.
- Bit 20 stays set through a later I/O-window abort; the page infers the next error sets it afresh.
- A second master abort keeps the first captured address while bit 19 is set; the page calls this unknown.
- Interrupt test (flag 25) sends no interrupt and reads 0, though the model reports revision 1; the page says it sends one and on revision 1 stays set.
- Control bits 9, 11 to 14 and 16 to 23 are refused with a bus error, so the whole write fails; IRIX's `0xfe008dff` is refused.
- The parking bit (15) is stored and has no effect; the page leaves grant timing unknown.
- Flush writes do nothing, since the model keeps no read buffers; invalidation timing is unknown on the page.
- Only a master abort raises CRIME bit 7; the page says each enable in control bits 24 to 31 does.
- Only the INTA pin of devices 1 to 3 is routed (inputs 0 to 2); device 3's INTB to INTD, which the page wires to inputs 5 to 7, are not.
- Device 2's INTA goes to input 1; the page leaves the physical pin unknown.
- Byte and halfword CONFIG_DATA accesses use Linux's lane rule, which the page marks unknown.
- The lower 1 GiB bus-master view, which the page calls byte swapped, is an identity alias on the `o2` machine; without `pci-native-word-swap` or `o2-storage-diagnostic` it is refused.
- The native view reverses bytes within each aligned word on the `o2` machine (`pci-native-word-swap`) and is an identity alias without it; the page leaves the byte mapping unknown.
- Base address and expansion ROM register writes are refused with a bus error outside the onboard SCSI controllers' BAR0, BAR1 and unimplemented registers, the option card's BARs and a qtest card; the page describes no such refusal.
