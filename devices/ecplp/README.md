# ECP parallel port (IRIX `ecplp` driver)

The IEEE 1284 parallel port on the SGI machines that have one: behind the IOC3's super-I/O window on the Octane, Fuel,
Origin 200 and Origin 300-class boards, and in MACE's external ISA space on the O2. IRIX drives it with the `ecplp`
object (routines `plpattach`, `plp_dma`, `plpintr` and others). Names askers use: parallel port, Centronics, EPP, ECP,
ECP FIFO, `plp`, `ecplp`, `ecpplp.o`, "plp1" (the IRIX device name on the IOC3 boards), `tpt`, Fuel parallel port.

There is no separate chip: the registers belong to the TL16PIR552 on IOC3 boards ([the part page](../tl16pir552/README.md)), reached
through the [IOC3](../ioc3/README.md), and to the ECP1284 block of the O2 ([MACE external ISA](../mace_isa_ext/README.md)). This page says
where each fact lives and holds the ECP FIFO ownership question, [ecp-fuel-public.md](ecp-fuel-public.md). The binary readings are in
[readings/IP32-ecplp.o.md](readings/IP32-ecplp.o.md).

Grades follow [AGENTS.md](../../AGENTS.md); prose also tags a fact **established** when it says what shipped software does rather than what a part does.

## Where the registers are

- **IOC3 boards.** Data `0x20150`, status `0x20151`, control `0x20152`, FIFO `0x20158`, configuration B `0x20159`, extended control
  `0x2015a` (IRIX numbering) and the DMA words at `0x80` to `0x98`: [IOC3 parallel status values](../ioc3/ports.md#parallel-port-status-values) and
  [IOC3 parallel DMA registers](../ioc3/coverage.md#parallel-port-dma-registers-0x80-to-0x98-roles-established-by-two-agreeing-sources).
  The bit layout of each byte register is the TL16PIR552's ([register contract](../tl16pir552/README.md#register-contract-established-with-gaps)), a
  published TI datasheet and so **established** for that part only. That a given board uses that part is inferred for the Fuel revision G and the Octane. Origin 200: a public IP29 board photograph shows the TL16PIR552PH marking (inferred for the port, the revision is not stated; [the part page](../tl16pir552/README.md#use-on-sgi-boards-inferred)). Origin 300-class boards: no marking or schematic is held, so the part there is unknown; a board photograph would settle it.
- **O2.** The Centronics/EPP block at offset 0 and the ECP1284 block at `0x8000` of the external ISA space, one 8-bit register per 256-byte
  slice: [MACE external ISA](../mace_isa_ext/README.md), with the DMA context registers in [MACE ISA control](../mace_isa/README.md).
  The slice number is the register number of the PC layout (inferred: the shipped `ecplp.o` touches exactly the slices a PC parallel port has, and the bit tests match the TL16 tables). Offset `0x0` is the data register (written), `0x100` the status register (read), `0x200` the control register, `0x300` the EPP address register and `0x400` the EPP data register (established; the roles of `0x300` and `0x400` are by position only). In the ECP block `0x8200` is the extended control register: `plpopen` (`0x3fc` to `0x6cc`) reads it, clears the mode field (bits 7:5) and stores the mode for the requested transfer type: `0x40` (FIFO mode) for 64, `0x60` (ECP, after a call to `plp_negotiate`) for 32 and 96, `0xc0` (test mode, bits 7:5 `110`) for 192 and `0x10` (mode `000` with bit 4 set) for 16, and `plpclose`, `plp_setup`, `plp_io`, `plp_tmout` and `plp_dmaxfr` read and write it again (established, read in IRIX 6.5.30 `ecplp.o` of the IP32 build). The FIFO and configuration registers at slices `0x8000` and `0x8100` are not touched by constant address, and no QEMU model of this block exists at `sgi-origami` d21ddde88792, so their roles rest on the PC layout alone (inferred).
  A second group in the same object, `plpfdc_cpp` (`0x2fd0`) and `plpfdc_open` (`0x3294`) to `plpfdc_dmatc` (`0x41a0`), drives the device slices directly: `plpfdc_cpp` touches the data, status and control slices, and `plpfdc_open` and several of the routines after it, up to `plpfdc_dmatc`, also use the EPP address and EPP data slices. `plpfdc_cpp` writes `0xfe`, `0xaa`, `0x55`, `0x00`, `0xff` to the data slice with 4 microsecond delays, reads the status slice, and continues with `0x87` and `0x78` (inferred from the call list in [the readings](readings/IP32-ecplp.o.md); the routines were not read in full). A model must let a peripheral answer those status reads for that path to proceed. Which peripheral it drives is unknown; the answers `plpfdc_open` accepts would settle it.
- **ECR and FIFO status bits (TL16PIR552 only; established for that part, SLLS222A p. 45).** ECR bits 7:5 select the mode (`000` standard, `001` bidirectional, `010` FIFO, `011` ECP, `100` EPP, `110` FIFO test, `111` configuration; `101` reserved), bit 4 is ERRINTREN (0 enables the FAULT interrupt in ECP mode), bit 3 DMAEN, bit 2 SERVICEINTR (1 disables DMA and service interrupts), bit 1 FULL and bit 0 EMPTY, both read-only.
- **Test-mode FIFO limits.** The part's test FIFO "does not stall when overwritten or underrun" and its address counters wrap, with FULL and EMPTY still tracking the state (SLLS222A pp. 41 and 45). So a write to a full FIFO is accepted and a read of an empty FIFO returns the byte at the wrapped read address, which is stale data; the datasheet does not say which stored byte the write replaces or what an empty read returns (the first is unknown, the second inferred from the wrap rule). Neither is observed on a Fuel or an O2; a test-mode overrun and read-back on a TL16PIR552 would settle both.

## Software expectations

- **IRIX on the IOC3** attaches the port only when the board's subdevice mask enables it (bit 6 of the mask,
  [IOC3 identification](../ioc3/README.md#what-identifies-the-chip-established)), probes the extended control register, programs it for the
  PC ECP layout and arms DMA by walking a chain of descriptors into the two DMA contexts: **established**, from `plp_dma` and `plpintr`
  as read on the IOC3 pages above. The descriptor chain is IRIX's own structure, not a hardware format.
- **Linux** registers no parallel child for the IOC3 on any board; **OpenBSD** attaches one on some boards: [IOC3 driver comparison](../ioc3/README.md#against-the-public-drivers-reported-after-the-reading-above).
- **Generic PC drivers** probe the ECP test-mode FIFO (NetBSD `atppc.c`, Linux `parport_pc.c`). NetBSD's probe requires bytes back in the order written; Linux's never compares them;
  their probes are read in [ecp-fuel-public.md](ecp-fuel-public.md#2-what-public-drivers-expect-of-an-ecp-test-mode-fifo). These are expectations of PC
  controllers, not measurements of an SGI board.

## DMA direction and the idle bus

Reverse (device to host) transfers use the same DMA context registers with the direction bit set ([IOC3 parallel DMA registers](../ioc3/coverage.md#parallel-port-dma-registers-0x80-to-0x98-roles-established-by-two-agreeing-sources); on the O2 the context control at `0x314010`). What a port does when an armed reverse transfer has no peripheral to supply data is not stated by the TI datasheet or any held source, so it is unknown (a reverse transfer on a real port with nothing attached would settle it). The driver does not depend on a particular answer: for a reverse transfer `plp_dmaxfr` (`0x1c04`) starts a timeout on `plp_tmout` (`0x11a0`), which on expiry stores the DMA control register at `0x314010` and the extended control register at `0x388200`, reads the residual count at `0x314018`, resets both DMA contexts and signals the waiting caller (established, read in IRIX 6.5.30 `ecplp.o` of the IP32 build). On the IOC3 boards the matching path is `plpwtimeout` (`0x2f4c` in the 6.5.30 IP27 `ecpplp.o`, where the symbol is confirmed): it stores error code 11 in the request record, clears bit 31 of the DMA control word at `+0x8c` (stop), reads the word back and, when bit 2 of the read-back is set, subtracts the low 17 bits of the context A count at `+0x88` from that context's length to get the bytes moved and takes them off the request's count (bit 5 does the same for context B, with `+0x98`); it then zeroes the driver's queue fields and calls two helper routines that were not followed (established, relocations and stores read). Bit 2 of the control word is the read-only context A busy indication in the IRIX header's definition ([IOC3 page](../ioc3/coverage.md#parallel-dma-register-bits-as-the-irix-header-defines-them)), so the subtraction reads as "context A was still busy when the port stopped" (inferred from that definition). In the IOC3 build the only branch on board state is `plpattach`'s subdevice-mask test; `plpopen` tests the kernel tunable `plpopmode`, and the graph root is read only to create and remove the device nodes (established, from the relocations). Leaving the transfer armed until that timeout is therefore consistent with the driver's expectation, and is the model's choice, not a measured behaviour (inferred).

## Interrupts

- **O2.** `plpstart` installs `plpintr` with `setmaceisavector` as vector 4 with mask `0xf0000` (established, IP32 `ecplp.o` `0x29c` to `0x2b4`). Vector 4 is CRIME bit 4, and ISA bits 16 to 31 feed it ([MACE interrupts](../mace/README.md#interrupts-established-mace_intr-setmaceisavector-mace_mask_), established). Of the four bits, 16 is the ECP1284 device request, 17 and 18 report DMA contexts A and B done and 19 a DMA memory error (established, [MACE ISA control registers](../mace_isa/registers.md), specification page 125). `plpintr` (`0xf80`) clears bit 16 in the ISA interrupt status, on bits 17 and 18 copies out received data for a reverse transfer, marks the context free and wakes the waiter, and on bit 19 resets the DMA contexts and fails the request (established, same object).
- **IOC3 boards.** The IOC3 side is [IOC3 interrupts](../ioc3/README.md#interrupts) (pass-through bit 18, context bits 19 and 20, PCI error 21), and the part's side is [the part's interrupts and DMA](../tl16pir552/README.md#interrupts-and-dma). Unknown: how the Fuel's parallel port reaches the IOC3 and the Bridge (the part's IRQ and DMA lines); would be settled by a Fuel board schematic or a traced interrupt on a real board.

## O2 DMA context-done bits

Bits 17 (context A done) and 18 (context B done) of the ISA interrupt status at `0x310010`. This section is read from
the shipped driver and dispatcher alone: `ecplp.o` (sha256 `10704560`) and `mace.o` (sha256 `5c8a35ee`), both
`IP32/usr/cpu/sysgen/IP32boot/`, IRIX 6.5.30. The 6.5.22 `ecplp.o` (`2caccb4b`) has the same code in `plpintr`,
`plp_dmaxfr`, `plp_tmout`, `plp_reset` and `plp_reset_dmacntxts`, and its `mace.o` the same `mace_intr`. The 6.5 base
`ecplp.o` (`e5d0888c`) is compiled differently; its `plpintr` has the same order rule but also cancels the transfer
timeout, and the 6.5 base `mace_intr` (`6bd1ce37`) also dispatches on the unmasked status. Addresses below are 6.5.30. Offsets are from `0x1f310000`.

No routine writes a one to 17 or 18 on purpose, and none reads the status a second time to clear them.

### What takes a done bit down

The sources are the [MACE specification](../../references/documents/specs/mace-specification.pdf) (printed pages;
sha256 `ecbb6880`) and Linux `drivers/parport/parport_ip32.c` (sha256 `c7a7b1bb`, commit `db2ddb871435`). Nothing
here was measured on a part.

| event | takes it down? | rating and basis |
| --- | --- | --- |
| write of that context | yes | inferred: the IRIX driver unmasks the bit again right after the write, and Linux keeps both bits unmasked while it refills |
| channel reset (control bit 2) | yes, both | inferred: page 132 says reset leaves the "interrupt output inactive"; Linux re-enables both interrupts right after writing reset |
| status load | no | inferred: Linux's interrupt dispatch loads the status, yet the driver disables both context interrupts once no data is left "to avoid to face an IRQ storm" |
| DMA disable (control bit 1) | no | inferred: page 132 says the channel is then disabled "but state not modified, just frozen" |
| write of the other context | unknown | the specification is silent; neither driver shows it |
| last-buffer flag | unknown | pages 132 and 133 give it only the terminal count to the device; the IRIX driver waits for both contexts free, so the last buffer raises its bit too (established) |

Page 62 says interrupts "are still cleared within the individual subsystems" and page 125 types bits 17 and 18
read-only; neither names the action. A status load on a real O2 between a completion and the next context write, and
again after a DMA disable, would settle the status-load and DMA-disable rows.

If those two rows hold, a real O2 also redelivers the last done bit of a job at every later MACE ISA interrupt and
prints [the warning](#context-irq-out-of-order). Whether it does is unknown: no console record of a real O2 printing
after a parallel job is held. The same record would settle it.

### Control register writes

All established (`ecplp.o` `10704560`). Every write of `0x4010` is a read-modify-write; none stores a constant.

| when | site of the write | value written, from the value just read |
| --- | --- | --- |
| close | `0x800` (read at `0x7e4`) | bit 1 (enable) cleared; bit 2 (reset) untouched |
| normal end of an output job | none | the output path (`0x1b74` sets bit 1, the transfer routine returns at `0x1bac`) writes nothing more, so enable stays set until close |
| normal end of an input job | `0x1878` | bit 0 (direction) cleared |
| transfer timeout | `0x1200` | bit 1 cleared |
| interrupted wait | `0x202c`, `0x20dc` | bit 1 cleared, then the context reset below |
| context reset (`0x2300`) | two writes | bit 2 set, then cleared |

By the specification's bit layout, close after a finished output job reads `0x2` and writes `0x0` (inferred).
The port reset routine (`0x2718`) also clears bits 2 and 0. It is called at attach (`0x27c`) and from one ioctl
(`0xb4c`), not at open or close (established).

### Register accesses at an interrupt

All established.

1. `mace_intr` (`mace.o` `0x40c`) loads the status at `0x10` once (`0x42c`). It compares the raw value with each
   handler's mask and **never ANDs it with the mask register**. For the parallel port (mask `0xf0000`) it calls
   `mace_mask_disable` (`0x450`), which loads the mask at `0x18` (`mace.o` `0x1c`) and stores it with all four bits
   clear (`0x30`), saves the status value (`0x454`, before the call) and wakes the handler thread (the path taken once the thread exists, inferred from the flag test at `0x494`). So a done bit that is still up is delivered again by any later MACE ISA interrupt, from
   any source, masked or not. `mace_intr` serves both CRIME bits 4 and 5 (`setmaceisavector`, `0x268` to `0x3e4`), so a
   serial interrupt is such a source. A status with none of bits 16 to 19 skips the parallel handler: nothing is saved
   and no thread is woken (`0x484` to `0x48c`).
2. `plpintr` (`ecplp.o` `0xf80`) works on that saved value. It reads and writes no context register and, for bits 17
   and 18, no status register. Under a mutex it takes the context it expects (softc byte 31), drops its bit from the
   wanted-mask word (softc offset 40), marks the context free (byte 29), flips the expected context, and repeats while
   the saved value has another done bit. It then wakes `plp_dmaxfr`.
3. Only when the saved value has bit 16, it loads `0x10` (`0x10d4`) and stores it back with bit 16 clear (`0x10f0`).
   Bits 17 and 18 go back as read.
4. It ends with `mace_mask_update(0xf0000, wanted)` (`0x110c`): load `0x18`, store the merged value.

`plp_dmaxfr` (`0x1c04`) refills with one 64-bit store to `0x4000` (A) or `0x4008` (B) (`0x1f24`; the word holds the
buffer address in bits 31:0, the length minus one from bit 32 and the last-buffer flag in bit 63,
[`par_context_a`](../mace_isa/registers.md#register-par_context_a)) and then
`mace_mask_update` with that context's bit added to the wanted word (`0x1f4c`). The word still holds the other
context's bit if `plpintr` has not processed it yet. No routine tests the valid bits of the control register at
`0x4010`, so a done bit in the saved status is the only way the driver learns that a context finished.

### Order after a channel reset

`plp_reset_dmacntxts` (`0x2300`) sets and clears channel reset at `0x4010`, marks both contexts free and sets both the
next-to-fill and the expected context to A (established). So A is filled first and expected first. From then on the two
indices only alternate on output; open and close do not reset them there. After an odd number of buffers the next transfer fills and
expects B first, so the engine has to run contexts in the order they were written, not always A first (inferred).

### The saved status

`plpintr` acts on the status `mace_intr` saved, not on the live register or on what it still wants.

- **A done bit for a context no longer in the wanted mask is processed like any other** (established). The only test
  is the saved bit against the expected context (`0x1034` to `0x1044`); the wanted word is only written (`0x1054` to
  `0x1064`). The handler drops the bit from the word, marks the context free and flips the expected context, and for a
  reverse transfer copies out whatever that context's record now describes. If the context has been refilled since the
  status was read, the new buffer is freed before it has moved, its own completion is masked, and a later refill
  overwrites it.
- **A later delivery replaces the saved status; the two are not ORed** (established). `mace_intr` stores the whole
  64-bit value with a plain `sd s4,24(s0)` (`0x454`, in the delay slot of the call to `mace_mask_disable`). The thread
  loads its low word with `lw a1,20(s8)` (`mace.o` `0x57c`) just before calling the handler, so a second delivery
  before that load means both runs see the newer value. A later one does not change the value a run already holds. That
  each delivery's `vsema` gives one run is inferred from the semaphore calls.
- **A thread waiting for the mutex already holds its copy** (established). The load at `0x57c` is made before
  `plpintr` takes the mutex (`ecplp.o` `0xfb0` to `0xfc4`). A replaced status can be lost only between the store at
  `0x454` and that load. After the four bits are masked, a parallel delivery needs another MACE ISA interrupt, or the
  unmask by `plp_dmaxfr` (`0x1f4c`), which keeps a still-unhandled context in the wanted word.
- **Nothing re-reads the live status before the unmask** (established). `plpintr`'s only status load is the bit-16
  one (`0x10d4`), and its mask update (`0x110c`, wanted word loaded at `0x1108`) reads only the mask.
  `macevec_intrd` sleeps after the handler returns (`mace.o` `0x584`). A completion the saved copy missed is found
  only if its bit is still up when unmasked, and interrupts again (inferred from the line being a level).

### "context IRQ out of order"

`plpintr` prints it when the saved status has a done bit but not the one for the expected context (`0x1044`,
`0x1124`). It then flips the expected context, processes the one whose bit is up, and flips back (established). The
expected context is not freed. A saved status with **both** done bits never prints it: the handler takes the expected
context and then the other, whichever was expected.

So a second delivery of one context alone prints the message, for A or B alike, and a second delivery carrying both is
silent (established as the code's behaviour). The alone case leaves the expected context as it was (two flips around
the one for the processed bit). The silent case is not harmless: two processed bits flip the index twice where one
real completion should flip it once, so it ends on the wrong context.

The handler tests neither the free bits (softc byte 29) nor the wanted word before it processes a bit, so a done bit
with no context outstanding is processed, or warned about, like any other (established). After a finished job the
bit left up is the last processed context's, and the expected one is the other, so each redelivery prints.

### What a model run showed

Behaviour of a model running IRIX, not of hardware. The traces are not held here.

**Data loss**, with a model that kept a done bit up until that context was written again (one transfer arrived 1768
bytes short):

1. The status saved at A's interrupt also carried B's bit, left up from a completion already handled.
2. The write path refilled B before the interrupt thread ran.
3. The thread applied the saved B bit to the new buffer and freed it while it was still waiting to be sent. The next
   write overwrote it.

A was also delivered a second time, which printed the message and lost nothing.

**The rule below** was then run: 200 full writes, and shortened and killed ones, arrived intact. With 46 aborts it
printed the message 48 times (matched by count, not by time).

- After every channel reset, the first status load showed no done bits.
- After 54 of 57 resets, B was still unmasked.
- A alone was delivered twice in 46 cases, 44 of them right after an abort's reset: the unmask at the start of the
  next write enables A again while its bit is still up.
- B was also delivered twice at the end of almost every transfer, without a message. Those repeats carried B alone
  (15434 with B unmasked, 8 with it masked), and at the one read line by line the handler ran a second time.
- A repeat of the 200 slow writes printed the message 5 times, with every byte intact.

The code accounts for A's message. After a reset A is filled and finishes first, so its repeat carries A alone while
B is expected, and prints. The message belongs to the start of the next write, not to the abort.

Why B's repeat is silent is unknown. By the same comparison a repeat carrying B alone should print, and in this model
A's bit was gone because the rule takes it down when B is written. What the handler compares at those deliveries
would settle it. No data loss is known to follow from it.

### What a model may do

The driver depends on these (inferred):

1. Writing a context takes its done bit down before the mask store that follows. A stale bit would be taken as
   completion of the new buffer.
2. Channel reset takes both down, since the wanted-mask word survives an abort.
3. A completion no status load has returned is never dropped. The write path has no timeout unless `plpioctl` set one
   (softc offset 352 is zeroed at attach and close), so a lost one leaves the writer asleep until a signal.

The rule the model run used: a context write clears its own done bit, channel reset clears both, and a write of one
context also clears the other's done bit **if a status load has already returned it while its mask bit was set**. This
is a model choice, not a claim about MACE.

**It narrows the loss above but does not close it** (inferred from the code; not seen in that run). B's bit stays up
after B is handled, until a context write. `plp_dmaxfr` holds the mutex from the point it takes B (`0x1f98`) to the
store of the new B (`0x1f24`). If A finishes in that interval, `mace_intr` saves A together with the old B, the thread
waits for the mutex, and after the store it frees the new B. The same applies to any hardware that holds the bit until the context is
rewritten.

A model that also took a done bit down at any status load made while its mask bit is set would remove that path:
`mace_intr`'s first load would consume it. It is untested, and it can lose a completion if a second delivery replaces
the saved status before the thread loads it. `plpintr`'s bit-16 load is made with the four bits masked and would
consume nothing; `powerintr`, `cpu_waitforreset` and `a3_err_intr` also load this register.
The path to that loss (inferred): A's load takes A down; B completes; before the thread loads its copy, a serial or
other MACE ISA interrupt saves B over A. A is never marked free, and the writer sleeps at the end of the job, where it
waits for both contexts (`plp_dmaxfr` `0x1d00` to `0x1d40`).

Of the two, only the status-load variant stops redelivery after the last buffer of a job, where no context write or
reset follows. It still misses a completion that lands while the four bits are masked and is returned by another
interrupt's load. It departs from the status-load and DMA-disable rows
of [what takes a done bit down](#what-takes-a-done-bit-down), so it is a model choice, not a claim about MACE. Taking both bits down at DMA
disable is not enough: the earlier context's bit can still be up when the last one completes, and the handler then
processes it twice.

A rule that keeps to what the driver shows, a **model choice**, untested. A done bit comes down:

1. at a write of its context, and at channel reset, as above;
2. at a mask store that leaves its mask bit clear and sets the other context's, once a status load has returned the
   bit. The driver stores that only after `plpintr` has dropped this context from the wanted word (`0x1064`):
   `mace_intr` sets no bits;
3. at a store that clears status bit 16 while no context is armed: every done bit a status load has already returned
   comes down. `plpintr` clears bit 16 (`0x10f0`) only after it has loaded its copy and processed the done bits, and
   no completion can follow before then, because the writer waits for both contexts free.

The second case stops a handled bit riding along with the next completion, and the third stops redelivery after a job
(inferred). An earlier form of the third case dropped the bits at the status load itself. That fails when bit 16 rises
at terminal count, as the MACE specification (p. 132) describes: the load returns done and bit 16 together, a serial
interrupt before the thread loads its copy dispatches again on bit 16 alone, and the new copy has no done bit, so the
writer never wakes. A warning remains possible when a second delivery of an earlier context lands before the driver
handles the first: the thread runs twice on it, the second run prints and leaves the expected index as it was, and
would free the context's new buffer if the writer had refilled it between the two runs. A raised bit 19 also
dispatches `plpintr` again and replaces a saved done bit. A load of this register by another routine while the last
context's bit is unmasked would consume it unseen.

A status load on a real O2 between a completion and the refill would settle the hardware rule.

## Reset values

For the TL16PIR552 itself (SLLS222A pp. 5, 42 to 45): DCR resets to `0xc0` (established, Table 17 default column), ECR resets to mode `000` (established, Table 14 default) and its DMAEN bit is clear (inferred: Table 20 has no reset column), CNFGA reads `0x1f` (implementation ID `0001`, low nibble ones) and CNFGB reads IRQ7 (bits 5:3 `001`), DMA channel 3 (bits 2:0 `011`), compression unsupported and bit 6 the sampled IRQ line; CNFGA and CNFGB are read-only. The QEMU model returns these as constants. Unknown: the parallel registers' power-on values on any SGI board, and the IRQ sample in CNFGB bit 6 (a board fact). The TI datasheet says the RESET input clears the part's registers; its DCR table gives defaults but its ECR table has no reset column, so ECR bits 4:0 are not stated ([the part page](../tl16pir552/README.md#register-contract-established-with-gaps)), and the IOC3's own default table omits the parallel byte registers ([IOC3 reset expectations](../ioc3/README.md#reset-expectations)); the values would be settled by a read of the parallel registers before the first write on a real board, which needs the repository owner's approval.

## Bring-up sequence

The IRIX sequence is on the IOC3 pages: the attach routine reads the extended control register, tests its low bits and then stores `0x34`
([IOC3 register inventory](../ioc3/README.md#register-inventory)); `plp_dma` clears the direction bit of control, then sets extended control bit 3 and
clears bit 2 before the DMA control write ([IOC3 parallel DMA registers](../ioc3/coverage.md#parallel-port-dma-registers-0x80-to-0x98-roles-established-by-two-agreeing-sources)).
Established. The O2's sequence is in the `ecplp.o` readings above and the [MACE page](../mace/README.md).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Where the registers are](#where-the-registers-are) |
| reset values | Unknown: the parallel registers' power-on values on any SGI board (the held TI TL16PIR552PH datasheet, SLLS222A, `library/cache/io-chip/ti-tl16pir552ph-datasheet.pdf`, says RESET clears them; its DCR table gives defaults, its ECR table has none beyond the default mode, and the SGI boards' values are not stated); would be settled by a read of the parallel registers before the first write on a real board, which needs the repository owner's approval. See [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [IOC3 parallel DMA registers](../ioc3/coverage.md#parallel-port-dma-registers-0x80-to-0x98-roles-established-by-two-agreeing-sources) and [IOC3 DMA formats](../ioc3/README.md#dma-and-descriptor-formats); O2 context words in [MACE ISA `par_context_a`](../mace_isa/registers.md#register-par_context_a) |
| byte order | The IOC3's lane rule applies to the byte registers: [IOC3 byte order](../ioc3/README.md#byte-order) (IRIX offsets differ from Linux's by an exclusive-or with 3) |
| error behaviour | Unknown: what a write to a full test-mode FIFO does on the fitted part; would be settled by a bounded physical test on a Fuel (the held TI TL16PIR552PH datasheet, SLLS222A, Library `library/cache/io-chip/ti-tl16pir552ph-datasheet.pdf`, gives the 16-byte FIFO and test-mode wrap-around on pp. 40 to 41 and 45 but not which byte survives), which needs the repository owner's approval ([not settled](ecp-fuel-public.md#not-settled)). The error path IRIX uses is [IOC3 error behaviour](../ioc3/README.md#error-behaviour) (parallel PCI error bit 21: IRIX disables DMA, finds the busy context and recovers the residual) |
| timing and ordering | [IOC3 timing and ordering](../ioc3/README.md#timing-and-ordering), on the O2 [Order after a channel reset](#order-after-a-channel-reset), and the FIFO depth of 16 bytes in [the part page](../tl16pir552/README.md#register-contract-established-with-gaps) |
| revision differences | [the part page](../tl16pir552/README.md#use-on-sgi-boards-inferred): the part is established on Fuel revision B only; revision G is inferred ([ecp-fuel-public.md](ecp-fuel-public.md#1-who-owns-the-fifo)) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: a parallel port carries bytes, not pixel data |
| algorithms | Not applicable: no hash, filter or checksum; ECP run-length compression is reported unsupported by the part ([the part page](../tl16pir552/README.md#register-contract-established-with-gaps)) |
| errata and driver workarounds | Unknown: none documented for the port on any board; would be settled by the TI datasheet errata page (SLLS222A) and a read of the IRIX `plp` routines for board-conditional code |
| board wiring | Unknown: the Fuel's address decode, interrupt and DMA wiring for the parallel port; would be settled by a Fuel revision G board schematic or a marking and trace survey. What is known: [IOC3 board wiring](../ioc3/README.md#board-wiring) and [the part's Fuel wiring](../tl16pir552/README.md#fuel-wiring-unknown) |

Checklist: complete

## Cold read

Last read at 2b9324f57063 on 2026-12-25: 3 gaps fixed, 8 hardware-only, 8 model approximations listed below.

- Empty test-FIFO read returns 0 and logs a guest error; the page infers the byte at the wrapped read address.
- A write to a full test FIFO drops the oldest byte; the page leaves the surviving byte unknown.
- A reverse transfer with no peripheral logs and leaves its context armed; the page calls that the model's choice.
- DMA control bit 2 (context A busy) is never set, so an armed transfer reads not busy.
- Power-on values of the data, DMA address and count, and DMA control registers are zero; the page leaves them unknown.
- ECR bits 4:0 reset to zero; the page does not state them.
- CNFGB bit 6 reads 0 (the IRQ sample); the page leaves it unknown.
- The service line asserts at terminal count and clears on an ECR write; the page leaves the Fuel's route to the IOC3 unknown.
