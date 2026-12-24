# Bedrock processor interface (PI)

The processor interface is the Bedrock unit a processor touches first and most. The Bedrock has two of them, PI0 and PI1,
each facing two processor slots, A and B. Each one holds the interrupt pending banks and per-processor masks, the
real-time counter and its compares, the region and cached-alias controls, the protection registers, the graphics credit
registers and the error capture for its two processors. The census of the shipped kernels names both interfaces and both
slots by the strings the PROM and kernel print (see [devices/bedrock/README.md](../bedrock/README.md)).

Register layouts, with a grade on each field, are in [devices/bedrock_pi/registers.toml](registers.toml). The generated
reference is [devices/bedrock_pi/registers.md](registers.md). Offsets in this page and in the reference are inside one
interface; PI1 repeats the same layout 2 MiB higher in the node window. The neighbouring units are the
[local block](../bedrock_lb/README.md), which drives the real-time clock both interfaces count, and the
[I/O interface](../bedrock_ii/README.md), which routes graphics credits back to a processor.

No Bedrock specification is held, and no read of the interface on hardware is recorded. The sources are the public Linux
2.5.40 SN1 processor-interface register headers, read from the history tree at tag `v2.5.40`: `include/asm-ia64/sn/sn1/hubpi.h`
(the generated register list, field layouts and comments; "the header" on this page, and the line numbers cited here) and
`hubpi_next.h` beside it (error and cached-alias constants and a simplified error-status layout). The header gives names, offsets, widths and field positions, and it gives behaviour only in comments. It states
no reset value for any register. So every field position is graded established from the header and every behaviour a comment
describes is graded inferred. The only reset values on record come from the IP35 PROM's own register table (they are in
[registers.toml](registers.toml) as `reset_from`, for example the CPU number 0, both CPU enables 1, the CRB scale factor 0x64); they are
software expectations, not hardware reads, and every other reset is unknown. The same table gives all ones for the CPU protect,
I/O protect and region present registers (the header says all three survive a soft reset and gives no value); a model that starts
them at all ones follows that table, not a measured chip reset.

Reset fetch, the compatibility segment (ckseg1) and the Bedrock node number, as the PROMs and IRIX use them: [platforms/decode-reset-and-kseg1.md](../../platforms/decode-reset-and-kseg1.md).

Mapped uncached accesses, the region-present register and the Hub memory configuration word, as the PROMs and IRIX use them: [platforms/decode-mapped-uncached-and-region.md](../../platforms/decode-mapped-uncached-and-region.md).

Names a search may use: Bedrock PI, PI0, PI1, IP35 processor interface, `PI_CPU_NUM`, `PI_CPU_ENABLE_A`, `PI_INT_PEND_MOD`, `PI_CALIAS_SIZE`, Origin 3000,
Origin 350, Tezro, Fuel, Onyx 350, SN1 node.

## Answers at a glance

| Question | Answer | Grade |
|---|---|---|
| Per-processor registers: enable, NMI, IPI, RT compare, processor ID, with offsets and visibility | table in [multiprocessor start](../../software/firmware/ip35/prom-multiprocessor-start.md#2-the-per-processor-registers): CPU number `0x20`, present `0x40`/`0x48`, enable `0x50`/`0x58`, NMI `0x70`/`0x78`, pending modify `0x90`, pending `0x98`/`0xa0`, RT compare `0x108`/`0x110`; the processor ID is the processor's CP0 register, not a PI register | established offsets and widths; resets established |
| Does CPU number answer the slot plus the interface shifted by one? | yes: bit 0 slot (A=0, B=1), bit 1 interface; slice = interface << 1 or slot. Each processor reads its own interface's value through the local view (`0x1000000`) | established (header, PROM election, per-slice launch block) |
| What starts another processor | no PI register: a launch block in memory plus a pending bank 0 bit (10 for slot A, 11 for B, on the target's own interface) raised through `PI+0x90`; see [restart blocks](../../software/firmware/ip35/prom-restart-blocks.md) and, for how this bit relates to the run-time inter-processor interrupt bits, [Interrupt banks and masks](#interrupt-banks-and-masks). IRIX also writes 1 to the enable and NMI registers | established |
| What sets CPU enable | the PROM only clears it. Reset value 1 in the PROM register table; whether strapped, reset-driven or set by the module controller is unknown; a Bedrock specification, or the node-reset sequence of the module controller firmware if it drives the enables (not read), would settle it | established, unknown |
| Offset `0x20` writes | no effect inferred (the PROM writes it from its exception stubs and keeps reading the slice number); whether silicon flags the write is unknown | inferred, unknown |
| Does a load of a graphics credit counter stall or return late | nothing read says so; treat any stall as a model mechanism. What a load returns while stores are in flight is unknown | inferred from absence |
| Interface 1 head and widget interrupts | each interface has its own pending banks. A pending bit set by hardware stays until software clears it with a modify write of the bit number (bit 8 clear) to that interface's `PI+0x90`; the PROM's bridge test clears interface 1's through the `+0x200000` alias ([bridge interrupt stores](../../software/firmware/ip35/prom-bridge-interrupt-stores.md)) | established for the clearing store, inferred that the bit stays latched |
| What clears a VPro graphics interrupt at the Bedrock | the same modify write clears bank 0 bit 1 (processor A) or 2 (B), which hardware sets; which register the VPro driver writes at the board side to drop its request is not read here | established (generic), unknown (board side) |
| What the Bedrock keeps after a failed widget read, and the timed-out CRB register at `0x480` | for a refused write: bit 4 or 5 (timeout) or 6 or 7 (error reply) of the error pending register at `0x400` (not of pending bank 0) for the issuing side, plus error status 0 and 1 (`0x430`/`0x440` for A, `0x450`/`0x460` for B) if their valid bit is clear; for a read that times out: type 3 in status 0 and the in-memory spool, with no pending bit of its own (inferred); see [Bedrock errors](../bedrock/README.md). `0x480` and `0x488` are `PI_CRB_TIMEOUT_A` and `_B`: bits 3:0 the read request buffer timeout and bits 11:4 the write request buffer timeout, reset 0 (PROM register table), and the header says writing ones forces a timeout. No shipped kernel or PROM routine reads them (none appears in the access census), so whether a refused widget read sets any bit there is unknown, settled by reading `0x480` after a read that no widget answers on hardware | pending bits and status registers established (print code); read timeout latch inferred; `0x480` effect unknown |
| Per-page migration interrupt | bank 0 bit 3 (`page_migration`) is the migration pending bit; counters live in the memory controller: [Bedrock MD](../bedrock_md/README.md#page-migration) | established (shipped IRIX 6.5.30 header) |

## Access and reset

- Every register is 64 bits wide.
- The header says these registers are not reset by a soft reset: the CPU and I/O protection registers, region present,
  cached-alias size, the two CPU enables, and the error stack address and size. The error status records and the spurious
  message records are described as not cleared at reset. The header gives no value for any of them at power-on.
- Access is stated for some registers, such as "read/write" in the protection and enable comments, and is not stated for
  many others. Where the header is silent, the register is recorded as read and write and its description says so.
  Registers the header describes as read only are recorded read only.
- Reset values: the only ones on record are the PROM 6.210 register table's, for the registers that have a reset in the
  [register reference](registers.md#registers). They are software expectations, not hardware reads. Every other reset is unknown.

## Processor identity and presence

- A read of the CPU number register gives the reading processor's slot in bit 0 and its interface in bit 1.
- The CPU present registers are set by the interface on the first transaction from each processor. The header gives no
  write behaviour for them.
- A clear CPU enable bit makes the interface ignore that processor's bus request, so it never gets the bus. The header
  says this and nothing else about the enable.
- The NMI registers raise a non-maskable interrupt to their processor when written. The header gives no predicate on the
  written value and no latch behaviour, so what a given stored value does is unknown.

- IA-64 view (established, from SGI's Linux port for the Itanium node, Linux v2.5.0 and v2.5.40; see
  [platforms/sn1-ia64](../../platforms/sn1-ia64/README.md)): the two processors of an interface are Itaniums on one
  front-side bus behind a Synergy ASIC, and the port's slice number is `interface << 1 | slot`, the same two bits the CPU
  number register reports. Inter-processor interrupts there are 64-bit stores to `ipi_a` (`0x80`) and `ipi_b` (`0x88`), which
  the register headers do not define; they are listed in the registers file with that source. No MIPS software reaches them: the IP35 kernel
  and PROM access census has no register row at `0x80` or `0x88` (its `0x80` row is a boot-space read, a different address space), and
  OpenBSD and IRIX send inter-processor interrupts through the pending-modify register instead. Whether the same two offsets exist on a MIPS-facing
  interface is unknown. The Itanium port describes the same Bedrock interface, so they probably do (inferred), but no MIPS
  software uses them. A Bedrock specification would settle it.

## Protection and regions

- The CPU protection register has one bit per region. A denied access to a local register gets an error reply to a
  partial read or write, named PRERR and PWERR in the header.
- The I/O protection register has one bit per region. It decides whether I/O-initiated interrupt writes may set pending
  bits. Only the pending-modify register is reachable that way.
- The protection override register takes a write with a special data pattern that sets the writing processor's region
  bit in the CPU protection register. The header does not give the pattern.
- Region present has one bit per region. A clear bit blocks speculative coherent reads to that region. A coherent read to
  an absent region gets an error reply, and no error register changes. Partial accesses are not checked, and cached-alias
  accesses are not affected. These sentences are the header's comment. IRIX writes the region set to both interfaces without forcing bit 0, and reads the
  register only in its cached bus-error handler, to say that a faulting address lay in an absent region ([platforms/decode-mapped-uncached-and-region.md](../../platforms/decode-mapped-uncached-and-region.md)).
- The cached-alias size is a four-bit code. The header says every cached-alias space in a system must use the same size.
  `hubpi_next.h` beside it names the codes: 0 for no alias, 1 to 15 for 4 KB doubling to 64 MB (established from the header).
  IRIX's range check decodes code `c` (nonzero) as `0x1000 << (c - 1)` bytes and stores 2 (8 KiB) on both interfaces of every node;
  the PROM stores 1. The uncached alias, which gives each slice its own low memory, is described in
  [platforms/ip35/slice-low-memory.md](../../platforms/ip35/slice-low-memory.md).

## Interrupt banks and masks

Each interface has two pending banks. Bank 0 maps to interrupt level 2 and bank 1 to level 3, unless the remap
register moves bits 31 to 0 of bank 1 to level 2. Each processor has its own pair of masks. The masks for bank 0 pass a
pending bit to a level 2 interrupt (bit 10 of the processor's Cause register), and the masks for bank 1 pass bits 63 to
32 to a level 3 interrupt (bit 11 of Cause). The header's comment on bank 1 says bits 31 to 0 go to level 3 or level 2
depending on the low four bits of the remap register. The header lays those four out as four separate one-bit fields
(`remap_0` to `remap_3`), not as a numeric selector, and gives no mapping from a bit to a group of bank 1 bits (established as
header layout). No shipped consumer writes the register: the IP35 kernel and PROM access census has no site at `0xf0`, and the
IRIX source, Linux 2.5.40 and OpenBSD never name it beyond the register list. Which bank 1 bits each remap bit moves is unknown, and
so is whether the register is anything but zero in practice; a Bedrock specification would settle it.

- Pending-modify sets one bit (bit 8 set) or clears it (bit 8 clear). Bit 6 chooses the bank and bits 5 to 0 the bit.
  It is the only pending register an I/O write may reach, and I/O protection checks it. The alias at `0x180`
  has the same layout and checks, and the header does not say why there are two.
- Bank 0 bit 1 and bit 2 are the graphics interrupts for CPU A and CPU B. Hardware sets them and software clears them.
- Bank 0 bit 3 is the page migration bit. The header says only one processor per Bedrock should enable it.
- Bank 0 bit 0 is general (the header gives it no name). Bit 4 is the header's UART bit (`uart_ucntrl`), whose comment
  describes nothing; see [Ordering and interrupt line behaviour](#ordering-and-interrupt-line-behaviour).
- Bank 0 bits 5 and 6 come from the CPU-to-CPU pending registers.
- Bank 0 bits 63 to 7 are general; the header gives them no hardware source, so software chooses which bit means what. Three
  schemes appear and do not run together: the PROM's launch wait uses bits 10 (slot A) and 11 (slot B) of the target's own
  interface; IRIX reserves bits 7 (slot A) and 8 (slot B) as its CPU-action levels, with 9 for the module controller message
  (established from the 6.5.30 IP35 reserved-level table in [graphics widget attach](../../platforms/ip35/graphics-widget-attach.md)); OpenBSD
  uses bit 7 plus the whole slice number, so 7 and 8 on interface 0 and 9 and 10 on interface 1. The same bit number can therefore
  mean different things in the PROM and in a booted kernel; none conflicts with a hardware use (inferred, from the header's
  "general" label and from the schemes running at different times).
- Bank 1 bit 58 is named performance counter overflow in the register layout, and the performance counter text says an
  overflow sets it. The header's comment on the same bank calls it the real-time clock drop-out bit, the name the Origin 200 Hub's
  register tables use for it. Shipped software uses neither name: the IRIX 6.5.30 IP35 kernel and the IRIX source reserve the level
  as "Clock Error" (level 122, bank 1 bit 58) and no handler for it appears in the source, and OpenBSD names the bit "clock
  error". Established for the reservation. Whether the Bedrock raises it for a real-time clock drop-out as well as for
  a counter overflow is unknown; the header's counter text makes the overflow source established as header text, and a Bedrock
  specification would settle the other.
- Bank 1 bits 56 and 57 are the CPU A and CPU B NACK interrupts. Bit 59 is correctable system error for CPU B and bit 60
  for CPU A. Bit 61 is memory correctable, bit 62 network error, and bit 63 system shutdown. Bits 54 and 55 are crossbar
  and local-block errors. The header says bits 54, 55, 62 and 63 only reflect other logic.
- Lower fixed bits of bank 1, as named by the public SN1 interrupt header (`include/asm-ia64/sn/sn1/intr.h` in the linux-history
  tree, commit `7570df54ef8c`, lines 196 to 230; established): bit 53 bridge error "set up by the PROM", bits 52 to 45 PROM
  interrupts 0 to 7 with entry 0 at 52 and not for kernel use, bits 44 and 43 TLB flush B and A ("used for tlb flush random"), bits 42
  and 41 link failure B and A, bits 40 and 39 network-interface broadcast error B and A, bit 38 I/O error "set up by the PROM", bits 37
  and 36 debug B and A ("used by symmon to stop all cpus"), bits 35 to 0 free. OpenBSD's header agrees on bits 63 to 54 and 42 to 39,
  marks 44 and 43 available, folds 53 into the PROM range (53 to 45) and marks 38 to 36 as the PROM's. The out-of-tree MIPS port's bank-1
  file is the Origin 200 assignment (PROM range in reverse order) and does not describe this chip.
- IRIX 6.5.30's IP35 kernel reserves a level numbered 121 as processor B's nack count (bank 1 bit 57) whereas on the Origin 200 Hub the
  same level number is the I/O error; here the I/O error is level 102 (bank 1 bit 38). A level number moved between the two Hub
  generations without its bank and bit is wrong (established from the kernel's level table). The IRIX table labels bits 39 to 42 "Remote
  NI Error" and "LLP Pfail WAR" where Linux says broadcast error and link failure; which name describes the hardware is unknown.
- The remap register's bit 4 forwards the memory and unit errors (correctable, uncorrectable and page migration, and the
  network, local-block and crossbar errors) to the I/O interface. The I/O interface then interrupts the node named in its
  destination register. The header's comment gives this purpose.
- The CPU-to-CPU pending registers have one bit per region. A store by a processor sets the bit for its own region. A read
  returns the bits, and a write clears each bit whose data bit is one. A mask register covers both.

## Real-time clock and profiling

- The real-time counter is 55 bits, wraps to zero, and counts each rising edge of the global clock. It sits in its own
  64 KB page so user space can map it. The clock rate comes from the local block, see its page.
- Each processor has a real-time compare. When the counter equals it, the processor's real-time pending bit is set. The
  header's comment on the compare register says this sends a level 4 interrupt.
- The header's comment on the real-time pending registers says level 5, which conflicts with the compare register's comment. The
  profiling pending registers carry the same sentence, also level 5, so the real-time one reads as a copy. IRIX settles it for
  software: its hard-coded level list gives level 4 to the real-time clock and level 5 to the profiling timer, and the 6.5.30 IP35
  kernel's cause-level table (`cause_intr_tbl`, `.data` 0x1e18, 16 bytes a slot) sends level 4 (Cause bit 12, slot 4 at 0x1e58) to
  the timeout handler and leaves level 5 (slot 5, 0x1e68) without a handler. Established, with the real-time pending bit on level 4 inferred for the hardware.
- A real-time pending bit reaches the processor only while its enable bit is set. Any store to the pending register clears
  the bit.
- The profiling compare is 32 bits. When the low 32 bits of the counter match it, both profiling pending registers are set.
  Each processor has its own profiling pending and enable bits, so each can be cleared alone.

## Graphics credits

Each processor has a graphics page, a credit counter, a bias, an interrupt counter and an interrupt compare (the credit counter
and bias are 12 bits, the interrupt counter and compare 26 bits, from the header's layout). A separate
credit mode register switches the counter from counting doublewords to counting transactions. The header gives these
comments, which describe behaviour and so are graded inferred:

- Uncached I/O stores into the enabled page are graphics write commands tracked by the credit counter, not ordinary
  writes. The counter drops by one per doubleword sent and rises by one per doubleword acknowledged.
- When the credit counter is below the bias, write-ready is withheld, an interrupt is sent, and write-ready is allowed
  again. The header's bias comment says the flow-control interrupt is sent when the counter is at or below the bias. The
  two comments do not agree on the edge.
- The interrupt counter is written by software, loaded from the compare on an interrupt, NMI or soft reset, and zeroed
  when the credit counter rises above the bias. It counts one per clock while the credit counter is at or below zero.
  The clock rate is not given.
- The header does not say which pending bit carries the flow-control interrupt, or how long write-ready stays withheld.
  IRIX attaches its high-water handler to bank 0 bit 1 + slot, the header's graphics interrupt (established, see
  [IRIX graphics flow control](#irix-graphics-flow-control-interrupt-programming-and-page-migration)), so that is the
  likely bit; that hardware sets it at the credit crossing is not held.
- **No read hold (inferred, from absence).** Neither the header's comments nor any shipped code read says that a processor load of
  a credit counter is held or delayed; the comments describe only write-ready being withheld for stores. What a load returns while stores
  are in flight is **unknown**. A model that stalls such a load is a model mechanism, not a hardware fact: label it an approximation
  and give it a test that fails without it.

## Error capture

- The interface has one error pending register at `0x400`, covering both of its processors (not one per processor; each
  processor has its own mask, see below). Its bits are twelve CPU A and CPU B pairs in bits 0 to 23, with the CPU B
  bit at the even position, then bit 24 for memory uncorrectable, then five more pairs in bits 25 to 34 with the CPU A bit
  at the even position. Errors are raised as the header names them, for example spool complete, spurious message,
  write-buffer error, system-state parity, system data and address ECC, command parity, uncached uncorrectable, bad data
  and request-buffer timeout.
- The write-with-clear register clears each bit whose data bit is one. The writable view takes a direct write to every
  unreserved bit except memory uncorrectable.
- Each processor has a mask over the error bits, and a set bit lets that error raise the level 6 interrupt to the
  processor. The header says only one processor per Bedrock should enable memory uncorrectable.
- Each processor has an error status 0 and an error status 1 record, saved only when the valid bit is set. Status 0 holds
  the error type, the request number, the supplemental field, the command, the address, an overrun flag and the valid
  bit. Status 1 holds the spool, timeout and invalidate counts, the coherency request buffer number, a write flag, two
  encoded bits, eight named flags, and an 11-bit source. Field positions, established from the header's layout: spool count 20:0,
  timeout count 28:21, signed invalidate count 38:29, buffer number 41:39 (write buffer 0 to 7, read buffer 0 to 4 in the simplified
  layout's comments), write flag 42 (0 read buffer, 1 write buffer), two encoded bits 44:43, flags `T` 45, `I` 46, `H` 47, `W` 48,
  `A` 49, `R` 50, `V` 51 and `P` 52, source 63:53. The simplified layout in `hubpi_next.h` folds bits 52:43 into one "status from the read
  or write buffer" field; the header gives the eight letters no expansion, so what each flag means is unknown. Each record has a write-clear alias. Any write to the alias clears
  both of that processor's records.
- The status 1 write flag is bit 42 (0 read, 1 write). The shipped kernel prints these buffers as RRB and WRB, and the
  header does not expand either. The error type codes in the Bedrock header (`hubpi_next.h`, Linux v2.5.40), given
  for the error stack record (established from the header; the IP27 Hub printer's tables differ, below): read 0 access error, 1 uncached
  partial read, 2 directory error, 3 timeout, 4 poison access violation, 5 excessive NACKs, 6 response data error, 7 packet
  length error; write 0 access error, 1 uncached write error, 3 timeout, 6 response data error, 7 packet length error. Write
  codes 2, 4 and 5 are not defined. Which fault sets which pending bit or code is unknown; a Bedrock specification, or forcing each fault on hardware and
  reading the pending and status registers, would settle it. The IP27 kernel's Hub printer
  (SN0, not Bedrock; [devices/bedrock/README.md](../bedrock/README.md), "PI error status 0"; binary evidence in
  [questions/hub-write-error-type-2.md](../../questions/hub-write-error-type-2.md)) has the same numeric codes for 0, 1 and 3, but
  its label for 1 is "Uncached Partial Write Error", not the header's "Uncached Write Error". Its entry for 2 is "UNKNOWN".
  Its entries for 4 to 7 point at directory-state strings, not error names. Those are not Bedrock codes.
- The error stack address is the next write to the error stack, and it increments after each write within the size the
  stack-size register selects. The register's own description gives the size as a count of 64-bit entries and no encoding; a size macro in the same headers gives `4096 << (size - 1)` with 0 disabling the stack (inferred, see the error layout below).
- Each processor has a NACK count with an enable bit, and the two share one compare value. A negative acknowledgement that
  arrives when the count equals the compare gets an error reply instead of a NACK, the count clears, and the processor's
  NACK pending bit is set. The spool compare registers (`0x470` for A, `0x478` for B) hold a 20-bit compare value (bits 19:0, established from the header) and the header's
  comment on them says only that there is one per processor. The only related text is the pending bit's one-line label,
  "spool end hit high water" (bits 0 and 1 of the error pending register, `hubpi_next.h`), so the compare is inferred to set that bit when the spool
  reaches it. What it is compared with (the stack address, the count in status 1, or the entry count) is unknown. No IP35 kernel or PROM
  access reaches `0x470` or `0x478` (access census), and the IRIX 6.5.7 source predates this chip, so nothing shipped
  settles it; a Bedrock specification would.
- The spurious message capture holds the header of an incoming message that matches no coherency request buffer entry
  when its valid bit is clear.

## Diagnostic registers

- The system bus error check enable has six bits: ECC generation, data-quality generation, address and data parity,
  command parity, state checking and data-quality checking. The header gives no reset value.
- The bad check bit registers invert the check bits sent with uncorrectable reply data in each set position.
- The error injection register arms one error kind per bit for the next outbound transfer of that kind. The bit clears
  when the error is injected. A bit stays set until a matching transfer occurs, so software can poll it.
- The reply level register stops the processors from issuing requests while the reply FIFO holds more entries than the
  value. The FIFO holds 63 entries.
- The debug select register chooses the debug signals the interface drives. The header names thirteen low and thirteen
  high selector bits, with the names in the register's description.

## Performance counters

Each processor has a control register and two counters. The control register holds an event selector, a mode and an enable
for each counter. The counters are 40 bits wide. On overflow a counter wraps to zero, sets its own overflow bit and sets
the performance overflow bit in bank 1. The header does not list the events or the mode encodings. Control register layout (established from
the header): counter 0 select 27:0, mode 30:28, enable 31; counter 1 select 59:32, mode 62:60, enable 63. No shipped software programs it: the access census of the IP35 kernel and PROM has no write to `0x40200` to `0x40210`; the only reader found is the
kernel's crash-dump register walk, which reads them with the rest of the interface ([the Bedrock overview](../bedrock/README.md), "Register walk of
the crash dump"), and the IRIX 6.5.7 source predates the chip. The event list and the mode encodings are unknown; a Bedrock specification would settle them.

## Bring-up and software expectations

What the consumers do, in order. Every item is established from public Linux and OpenBSD code unless it names a
shipped binary; none is a hardware measurement.

- OpenBSD reads its slice from the CPU number register, reads region present and cached-alias size through the local
  form (and only prints them), writes zero to all four masks of PI0 and reads both pending banks, then does the same for
  PI1 through the node-named window. It then writes region present to all ones and cached-alias size to zero on both
  interfaces, launches the other processors through the PROM entry, and at every priority change rewrites the running
  processor's two masks and reads the pending banks back (`ip27_machdep.c`, OpenBSD 2df91d80c1).
- At run time OpenBSD clears a widget interrupt by a modify write of its bit through the processor's own interface
  followed by a pending read, and sends an inter-processor interrupt with a modify write of `0x100 | (7 + slice)` to the
  target's interface.
- The out-of-tree Linux MIPS port clears pending bank 0 bits 0 to 12 and 63 and bank 1 bits 39 to 63 at init, enables
  both real-time interrupts, zeroes the counter and arms compare A for every clock event.
- The Itanium port zeroes all eight masks of both interfaces, clears every set pending bit and the error registers, and
  when it blocks an interrupt spins until the mask reads back the written value, so a mask that discards writes would
  hang it.
- The PROM 6.210 startup path reads a per-position startup scratch word before failed-start recovery. It does not read
  the processor-number register or a presence field; the observation names the firmware consumer, not a reset value.
  Rating: established from disassembly.
- Processor launch, enable and NMI use: [Answers at a glance](#answers-at-a-glance) and the linked multiprocessor-start page.

## Ordering and interrupt line behaviour

- The pending-modify register takes a value with bit 8 set to set the named bit and clear to clear it, with bit 6
  choosing the bank. Bits 54, 55, 62 and 63 of bank 1 cannot be changed this way. Whether a crosstalk write with bit 8
  clear can clear a bit is not excluded by the header. Rating: established. The header states the set and clear form, and the PROM, IRIX 6.5.30 and OpenBSD all store it
  that way (the dispatcher's clear store and the launch and IPI sets); nothing read tests the header's silence on a crosstalk
  write with bit 8 clear.
- A crosstalk write to the node-named pending-modify address carries the same value word a processor would write.
- Each processor's level-2 line follows pending bank 0 and mask 0, level 3 follows pending bank 1 and mask 1 (with the
  remap for the low half), the timer line follows the real-time pending bit and enable, and the error line follows the
  error pending bits and mask, all recomputed on every change. Rating: inferred; no header or consumer states
  edge-versus-level, and the Origin 200 Hub's lines are the structural precedent.
- Which mask pair a processor uses is its slot bit, and which interface, bit 1 of its slice. Every consumer selects by
  those bits. That the local form always resolves to the requester's own interface is a consumer expectation that no
  header states (inferred).
- The UART pending bit (bank 0 bit 4) is raised by the node's L1 UART; whether silicon sends it to both interfaces or one is
  unknown (no public source). Settled by: a read of both interfaces' pending banks during a UART interrupt on hardware.

## Errata and driver workarounds

- Offsets `0x80` and `0x88` are used by the Itanium port as inter-processor interrupt registers and are not in the MIPS
  header's register set; they are retained as consumer observations (see [Processor identity and presence](#processor-identity-and-presence)).
- The Itanium port's mask read-back spin (above) is the only workaround in the consumers; why it is needed is not stated, and whether hardware
  needs it is unknown.
- No erratum for this unit is published. Unknown: whether any exists; would be settled by a Bedrock revision guide.

## Byte order, revisions and wiring

- Byte order. Every register is 64 bits and no consumer accesses one in halves, so no byte-order behaviour is
  recorded. Unknown: how a sub-doubleword access is handled; would be settled by a Bedrock specification or a hardware read
  of a PI register at a narrow width.
- Revisions. Unknown: whether the PI differs between Bedrock revisions; the revision register is in the
  [local block](../bedrock_lb/README.md), and no PI field is known to change; would be settled by a Bedrock specification or reads of one
  PI register on two Bedrock revisions.
- Board wiring. The unit is inside the Bedrock; its pins are the two processor buses. The mapping of slot A and B and
  interface 0 and 1 to processors is under [Processor identity and presence](#processor-identity-and-presence).

## IRIX graphics flow control, interrupt programming and page migration

Rating: established, from IRIX 6.5.30 disassembly (the generic graphics flow-control module, SHA-256
`2908dd361cfa0ac90885ee35563674f7f07cb891e363d28b127e7a2316a01850`; the Odyssey flow-control module, SHA-256
`c4c87485c608dea4531f8fbcaeaa9bd2d16dae279bf381da1bad9db8de837d62`; the kernel relinked with the Odyssey driver) and the
Linux v2.5.40 `hubpi.h` lines 105, 332-383, 1053-1057, 2025-2031, 2067-2077, 2108-2111, 2144-2155, 2188-2193 and 3925-3930.
Offsets in this list are offsets inside those modules. Board-register items (Odyssey `0x101c` and so on) belong on the Odyssey page.

- Page layout: the graphics page register has the page address at 39:17 and enable at bit 40. Attach writes the page
  with bit 40 (module offset `0x5ec`); detach writes `0xdeadbabe` (`0x748`).
- Credit counter access: the credit-count routine (`0x4ec`) loads from the local form `0x9200000001000000 + 0x308 + 0x28 * slot`
  and shifts left 3. The slot is bit 0 of the per-CPU byte at `0x528`, which comes from the kernel's CPU-slice routine
  (`0xc00000000029336c`).
- Attach writes bias 0 (`0x5b4`), then the saved count to the counter (`0x5d0`), and writes the bias at the attach-finish
  routine (`0x6a4`). Detach zeroes the bias (`0x73c`), saves the counter (`0x768`, `0x76c`) and zeroes the interrupt
  counter (`0x750`).
- Sizing: total = byte size / 8, at most 256 (`0x320`), bias 68 (`0x2f0`). Odyssey passes 8 x `odyssey_dwcredits` (100 as
  shipped) or `0x800` bytes depending on board type (kernel `0xc000000000471a2c` to `0xc000000000471a9c`), giving 100 or
  256 credits with bias 68 (IP30 uses 256 and 69).
- Wait loop: the Odyssey await-returned-credits routine (`0xbc`), called before 31 command-issue sites, waits while the
  count is below the bias for up to 25000 x 1 us (`0x108`) and exits at once if the hold flag at board structure `+0x68`
  is set (`0x114`). If the count exceeds the total (`0x16c`) it logs "Credits stuck above maximum". Failure is "gfx credits
  below bias": raise priority, detach, tear down, reset flow, reattach. The KONA equivalent has the same shape with 1000
  polls.
- Init writes 20000 to both interrupt compares (registers `0x320` and `0x348`; module offsets `0x128` and `0x150`) on PI0
  and PI1 of every node and zeroes credit mode (register `0x20068`; module offsets `0xe8` and `0x108`), through the
  node-named window.
- Interrupt plumbing: the connect routine attaches pending0 bit 1 + slot (kernel `0xc000000000060d88`) to the delayed
  high-water prehandler. Detach clears bit 1 + slot through the local pending-modify register and reads pending0
  (`0x758`). The map entry is written at attach (`0x648`: slot, interface = slice bit 1, node, widget) and zeroed at detach
  (`0x6c4`).
- Odyssey high-water handler (`0x370`): the hold flag is at `+0x68`. The "ignoring high water interrupt after abnormal
  teardown" path zeroes the bias register, clears the pending bit through `0x90` and reads pending0 (`0x510` to `0x57c`).
  Otherwise it rechecks the count up to 10 times 1 us apart (`0x3e0`), sets the hold flag, forces a reschedule (`0x434`
  to `0x44c`) and arms a 1500-tick timer (`0x614`; 15 s at 100 Hz, inferred). It writes `0x200` to flag-clear `0x101c`
  (`0x468`), reads FIFO status `0x1064` and, if bit 17 is set, writes `0x200` to flags `0x1014` (`0x500`). It enables
  low-water with `0x200` to `0x1034` (`0x498`). The low-water handler is `0x584` (disables through `0x103c`); the FIFO
  timeout (`0x67c`) logs "odsy: board %d - CFIFO timeout". Slack (total minus bias) is 32 for 100/68 and 188 for 256/68.
  Status bit 15 is CFIFO_HW, 16 CFIFO_MT, 17 CFIFO_LW; flags bit 9 is CFIFO_LW_FLAG. The Odyssey retrace limit is 300
  retraces, then a forced swap at 301.
- Inferred: credit sizing is "acknowledge on FIFO accept". Unknown: counter wrap or signedness (the header's interrupt-counter
  comment suggests signed; IRIX compares unsigned), the interrupt counter's clock or rate (20000 has no known duration),
  and which of the bias test and the interrupt counter raises pending0 bit 1 + slot (the handler name suggests the counter;
  inferred). The header comments disagree ("below bias" against "at or below").
- Interrupt connect (`0xc00000000005f308`): a modify write of the level (bank 0 is 0-63, bank 1 is 64-127, bit 8 clear) to
  `0x90` of the processor's own interface, a read of `0x98`, then a store of the software mask to the mask register. Mask
  and unmask (`0xc00000000005f7f4`): masking reads back until equal, unmasking does not. The interface comes from slice
  bit 1 (`+0x200000`); the slot from bit 0 (`0xa8`/`0xb0` slot A, `0xb8`/`0xc0` slot B).
- Boot clear (`0xc0000000000610d8`): zero four masks per interface in the order `0xa8`, `0xb8`, `0xb0`, `0xc0`, then read
  pending `0x98` and `0xa0` and clear each set bit through a modify write to the calling processor's own first interface
  (`0x9200000001000090`), reading back `0x9200000001000098`. One caller at `0xc000000000065f54`, in the routine starting at
  `0xc000000000065f0c`, once per compact node. The reserve table (`0xc000000000060f04`) walks from the node's first
  processor and ends at the first disabled, other-node or beyond-count processor; one table per interface.
  Unknown: whether the modify register reaches another interface's or node's pending state.
- Page migration on the IRIX side: 6.5.10 to 6.5.16 connect a per-node handler to the first enabled processor and enable
  bit 3 in that processor's pending0 mask only. The migration path never writes pending-modify `0x90` (it touches only the
  candidate and threshold registers). 6.5.17 empties the handler; 6.5.30 keeps level 3 reserved but connects nothing. See
  the register-level sequence on [the memory page](../bedrock_md/README.md#page-migration).
- Processor-enable stores: the PROM writes zero only to disable a partner that fails its liveness test (listing
  `0x1fc68944`, `0x1fc69328`, `0x1fc693d8`, and the monitor command routine `0x1fc64300` at store `0x1fc64588`). The
  liveness post value `0x24` is written to each processor's own real-time compare (first write `0x1fc69274`). Established, from
  disassembly of the PROM; the role is inferred.
- Established: an IP45 with two CPUs fits slices A and C, giving PI0/A and PI1/A (Nekonomicon thread 16726611, PROM 6.210,
  IRIX 6.5.29m).
- NMI and real-time consumers (established): the Linux IP35 series stores 1 under an undefined REAL_NMI_SIGNAL, and
  its patch 14 ("address a CPU's own PI for NMI, IPI and RT counter") uses `+0x200000` for PI1. Real-time counter
  consumers: OpenBSD `ip27_machdep.c` 104-114 and 1147, `ip35-timer.c` 37-45, 68, 133-140 and 171-177, `ip35-init.c` 29-49,
  `ip35-irq.c` 43-73 and 171. The counter rate is 1.25 MHz (`sn1/ip27config.h` lines 50 and 245, `freq_rtc` line 62, boot
  window offset `0x60`, OpenBSD `ip27.h` 74-90).
- Consumer defects, not specifications: linux-ip35 clears a bank-1 interrupt with a bank-0 value (`ip35-irq.c` line 171);
  the Itanium error handler writes complemented masks to the modify register (`error.c` 74-177).
- Error layout from the headers (Linux v2.5.40 `hubpi_next.h` 109-151, 33-34, 257-266; `hubpi.h` 3552-3559, 2566-2647): status 0 is bit 63
  valid, 62 overrun, 61:25 address, 24:17 command, 16:6 supplemental, 5:3 request number, 2:0 type. The error stack size is
  `4096 << (size - 1)` and 0 disables it (the size macro; inferred, because the register's description gives no encoding); the stack address is 32:3. The nack count is 19:0 with enable at 20 and compare
  19:0. Pending: bits 0-23 are pairs with B even and A odd, bits 25-34 are reversed, bit 24 is uncorrectable memory.
- IRIX bus-error step table: PI error status 0/1 slot A at `0x430`/`0x440`, slot B at `0x450`/`0x460`, clear aliases A
  `0x448` and B `0x468`, error stack addresses A `0x418` and B `0x420`. It then reads the I/O interface translation entries,
  outbound access `0x400110` and misc error mask `0x4001e8` bits 0 and 4. Pending `0x400` bit 21 (slot A) and bit 20 (slot
  B), the uncached-uncorrectable pair, are written back to clear. The address compare is status0 61:25 shifted left 3
  against the faulting physical address. The network interface is checked first. The wider chain is in
  [the Bedrock overview](../bedrock/README.md).
- Resets: the toml's graphics-block resets (credit counter `0x40`, bias `0x24`, interrupt compare `0x10000`, credit mode 1)
  are PROM-register-table values, established about state the PROM leaves rather than measured chip resets.

## What is unknown

- Reset values of every register except those the PROM's register table gives (established). The header gives none.
- The access mode of the registers the header does not describe. They are recorded read and write.
- Which bank 1 bits each of the four remap bits moves, which fault sets which error type, the performance counter mode and
  event select encodings, the status 1 flag letters, and whether the error stack size macro (`4096 << (size - 1)`) matches the hardware's encoding.
- The pattern that the protection override register takes.
- Whether the Bedrock raises bank 1 bit 58 for a real-time clock drop-out as well as for a performance counter overflow, and
  whether the real-time compare line is wired to level 4 as IRIX uses it (inferred) or to level 5 as one header comment says. A read of the processor's Cause
  register at a real-time compare match on a node controller would settle it (Cause bit 12 for level 4, bit 13 for level 5), or a Bedrock specification.
- The hardware condition that raises the graphics flow-control interrupt, the length of time write-ready is withheld, and
  the clock the interrupt counter counts. The pending bit itself is bank 0 bit 1 (A) or 2 (B), the header's graphics interrupts, to which the IRIX
  connect routine attaches its high-water handler (established, flow control section above); that the hardware sets exactly that bit when the counter reaches the compare is the part not held.
- What a store of a value other than one to an NMI register does.
- How the shipped kernels use the performance registers and the error stack beyond the bus-error step table above:
  no consumer of the performance registers was found (the crash-dump read only), and the error stack's consumers have not been
  read in full. The graphics credit registers are read in IRIX 6.5.30 under the graphics flow control section above.

A Bedrock specification, or a read of the interface's registers on hardware after PROM hand-off, would settle the reset
values and the access modes. A logic analyser on the processor bus during a stalled graphics store would settle the
flow-control interrupt. None of these is held or requested.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) |
| reset values | [Access and reset](#access-and-reset) |
| bring-up sequence | [Bring-up and software expectations](#bring-up-and-software-expectations) |
| interrupts | [Interrupt banks and masks](#interrupt-banks-and-masks) |
| DMA and descriptor formats | Not applicable: the interface forwards processor requests and holds interrupt, timer and error state; it has no DMA engine and no descriptors |
| byte order | Unknown: how a sub-doubleword access is handled; would be settled by a Bedrock specification or a narrow-width read of a PI register on hardware |
| error behaviour | [Error capture](#error-capture) |
| timing and ordering | [Ordering and interrupt line behaviour](#ordering-and-interrupt-line-behaviour) |
| revision differences | Unknown: whether the PI differs between Bedrock revisions; would be settled by a Bedrock specification or reads of one PI register on two Bedrock revisions |
| software expectations | [Bring-up and software expectations](#bring-up-and-software-expectations) |
| pixel formats and arithmetic | Not applicable: the graphics registers are flow-control credits and counters, not pixel data ([Graphics credits](#graphics-credits)) |
| algorithms | Not applicable: no hash, CRC or packet filter; the counters and compares are described in [Real-time clock and profiling](#real-time-clock-and-profiling) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Byte order, revisions and wiring](#byte-order-revisions-and-wiring) |

Checklist: complete

## Cold read

Last read at 1831d0057cd3 on 2026-12-24: 4 gaps fixed, 8 hardware-only, 18 model approximations listed below.

- CPU present is set from the fitted population at power-on, not by a first transaction. Partial: whether silicon sets it on a first transaction and clears it at reset.
- CPU enable powers on set for fitted slots and clear for empty ones. Partial: whether strapping, reset or the module controller drives the power-on value.
- Cached-alias size starts at 0 and is kept across resets; the request-buffer timeout at `0x30` is set to 0 by every reset. The page calls both unknown. Partial: their power-on values and what a reset does to the timeout.
- Error pending, error stack address and error stack size reset to 0 and are kept across resets. Partial: their power-on values.
- The error stack address does not advance, nothing is spooled, and error status records are never saved. Partial: which faults fill them and the increment rule.
- NACK counts never move, because the model never negatively acknowledges. Partial: the NACK trigger and the count-clear rule.
- Performance counters store writes but never count, the control word selects nothing, and bank 1 bit 58 is never raised. Partial: the event list, mode encodings and counter width.
- The protection override uses the local block key and sets region 0. Partial: the pattern the header leaves out and which region it sets.
- The graphics credit counter counts one per store and wraps modulo 4096; a store that leaves it below the bias sets the pending bit and holds the next counted store until the interrupt is taken or credits return (at most 1 s); the interrupt counter runs at 1.25 MHz. Partial: the trigger edge, wrap, signedness, which bit and how long the hold lasts, and the interrupt counter clock.
- NMI pulses only on a store with bit 0 set; other values are logged and dropped. Partial: whether a store latches, whether zero retracts, and whether a disabled processor takes it.
- The real-time compare line drives Cause IP4 (level 4, as IRIX uses it), not the level 5 some header comments give. Partial: which level the compare is wired to.
- Node-wide sources, including the UART bit 4, reach both interfaces. Partial: whether silicon raises one interface or both.
- Bank 1 bit 63 (system shutdown) is never set. Partial: its source.
- Offsets 0x80 and 0x88 read zero and drop writes, and so do debug select, force-bad-check-bit, reply level, spool compare and error injection. Partial: whether those registers exist on a MIPS-facing interface and what they hold.
- Only aligned 64-bit accesses are accepted, plus 32-bit reads of the real-time counter halves; other widths fail. Partial: how silicon handles sub-doubleword accesses.
- A processor on interface 1 reaches its own interface through the local form by an overlay. Partial: whether the local form always resolves to the requester's own interface.
- A read of CPU number with no issuing processor (qtest, another node) returns slot A.
- Writes to CPU number and CPU present log an unimplemented-write message and change nothing.
