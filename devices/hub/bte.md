# Hub block transfer engines

The Origin 2000 Hub (SN0) has two block transfer engines, BTE 0 and BTE 1, in its I/O section.
Each copies or zero-fills a range of node memory in 128-byte cache lines without the processor
touching the data. The register map and the decode of the length/status word are in
[devices/hub/README.md](README.md) and the generated reference
[devices/hub/registers.md](registers.md). The Bedrock (SN1) engines are a separate page,
[bedrock-io-interface.md](../bedrock_ii/README.md).

## Register slots added from the public header

Chips' census of the shipped IRIX kernel did not reach every engine slot. These are in
[devices/hub/registers-extra.toml](registers-extra.toml), with their grades:

- Engine 0 notification address at `0x410020` and engine 0 and engine 1 interrupt addresses at
  `0x410028` and `0x420028` (offsets established from the public Linux mainline SN0 Hub I/O
  register header, tag v6.12). The header gives no access type, so the access is an assumption
  and the registers are graded inferred.
- Interrupt address fields: the level occupies bits 22:16 and the destination node bits 8:0.
  The header's masks give these positions.
- Control/terminate bits: zero-fill is bit 0, notify is bit 4 and poison is bit 8. The header names
  all three and gives no behaviour for them beyond what the Theory of Operations says below.
- Length/status busy is bit 20.
- The I/O error clear register has an engine-0 and an engine-1 error-clear bit at bits 17 and 18.
  The header marks both meanings as uncertain, so they are inferred.

## Page migration and the poison bit

The Origin and Onyx2 Theory of Operations, SGI part 007-3439-002 revision 002, says the BTE moves
the page data during page migration and replication, after the operating system has decided to
move or replicate a page (section "Page Migration and Replication", printed page 49). This is
the only use of the engine that the manual gives.

The same manual's directory-state list (printed page 45) says a Poisoned entry means the page has been migrated to
another node, and any access to it causes a bus error that tells the operating system the translation must be
updated. Printed page 50 holds only a note, under the heading "Directory Poisoning", that this is "an architectural
feature which is being proposed for future implementations" and that where it is unavailable the operating system
does a conventional TLB shootdown. The manual does not say that the BTE copy sets the Poisoned state; that
the copy sets it in the source page's directory entry is inferred from the control bit's name.

So the poison bit's effect is documented only as a proposal. Whether a shipped Hub revision
implements it is unknown. Chips has the kernel's poison-copy routine (see the Hub README's
`bte_poison_copy` entry), but no source shows that the hardware sets directory state for it.

## Unknown

- The access type and reset value of each engine register, which no public source states.
- What a completion writes to the notification address, and whether a notify-mode and an
  interrupt-mode completion can both fire for one transfer.
- Whether a load of the control register terminates a transfer, and what it returns.
- How an error reaches software, beyond the error bit and the I/O error clear bit.
- Whether shipped hardware implements directory poisoning, and what a poisoned directory entry
  does to a later access.

## Programming, completion and errors

Ratings: every item is a software expectation from the shipped IRIX kernel and the IP27 PROM's diagnostic unless a
different source is named; the Origin and Onyx2 Theory of Operations (007-3439-002 rev 002) is a published manual but does
not describe the engine's registers. Nothing here is a hardware measurement.

- **Launch.** Every observed program writes the source, destination, length and status (busy plus length in cache lines),
  and a notification address (kernel) or an interrupt address (PROM diagnostic), and last the control register, whose
  store starts the engine. The kernel writes length after destination; the diagnostic writes length first. Arming length
  cannot start the engine, since the diagnostic does it before the source holds anything. What a control store does with busy
  clear is unobserved.
- **Addresses.** Physical, 128-byte aligned, the register keeps bits 39:7, so the node field is included and local and remote
  memory are reachable; the PROM stores cached-window addresses with higher bits set and relies on the register dropping
  them. The kernel's checks require 128-byte alignment and a length that is a multiple of 128 bytes with a minimum of one
  line; nothing enforces it in hardware (unobserved). An armed zero length is never programmed.
- **Completion, notify mode (control bit 4 set).** The engine counts the length down, clears busy and writes its final
  length-and-status value (zero on success) as one 64-bit doubleword to the notification address. The kernel sets the word
  to all ones, launches, and waits for it to change. During a transfer the length reads back as the remaining count.
  Whether more than the first doubleword of the line is written is unobserved.
- **Completion, interrupt mode (control bit 4 clear).** The engine sets pending bit `level` (interrupt address bits 22:16)
  on the processor interface of node `node` (bits 8:0), exactly as a device interrupt does; levels 0 to 63 land in the
  first pending bank and 64 to 127 in the second, and software clears the bit through the interrupt-modify register.
  The kernel in notify mode never programs the interrupt address and the PROM in interrupt mode never programs the
  notification address, so exactly one signal per transfer is inferred, not stated.
- **Termination.** A load of the control register stops the engine; the kernel does this at three sites. A fourth in its
  error handler never reaches the register because of a mistyped pointer (the same in IRIX 6.5.5 and 6.5.7). What the load
  returns, and what length-and-status shows afterwards, are unobserved.
- **Zero fill (control bit 0 with notify).** Every observed use leaves the destination zero, but every observed use also
  programs a zeroed page as source, so writing zeros, ignoring the source and replicating the 128-byte source block cannot
  be told apart. The kernel only uses zero fill on Hub revision 2.3 or later and copies from the zero page on older parts.
- **Poison (control bit 8).** IRIX requests it during page migration; its directory effect is documented only as a proposal
  (see above), so whether a shipped revision implements it is unknown.
- **Errors.** A failed transfer latches the error bit in length-and-status and shuts the engine down (its enable bit in the
  miscellaneous enable mask clears). The error reaches software through the I/O interface's request-buffer machinery and error
  interrupt, not a BTE register. The kernel's recovery: process and flush the failed request buffers, load the control
  register, set the engine's enable bit in the mask, write its bit in the I/O error clear register and clear the
  interrupt-sent bit in the interrupt-destination register; it also writes the engine's error-clear bit once each boot. The
  PROM diagnostic reports a failure and a hang as separate results. A hardware notification write on error is not
  established; the kernel writes an error value into the notification word in software.
- **Reset.** All twelve registers read zero at reset (single source: the IRIX register table, software expectation). What a
  reset does to an in-flight transfer is unknown.
- **Concurrency.** The two engines run at once; IRIX assigns engine 0 to processor slice A and engine 1 to slice B by
  convention, and nothing observed enforces it.

## DMA, interrupts and byte order

The engines read and write ordinary physical memory 128 bytes at a time, cache-coherently; the public header's
request-buffer encodings name block-read, exclusive-read and write-invalidate message types for them (software expectation as the
header's naming). They produce no interrupt wiring of their own: completion in interrupt mode is a pending bit on a
processor interface and an error raises the Hub I/O error interrupt ([io-interface.md](io-interface.md)). The notification
write is one 64-bit doubleword in guest byte order; nothing crosses a Bridge or crosstalk widget, so the Bridge's
translation and byte-swap machinery is not involved (inferred).
