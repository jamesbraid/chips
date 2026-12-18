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
  register header, tag v7.2-rc7). The header gives no access type, so the access is an assumption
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

- The access type and reset value of each engine register on silicon. The IRIX table's values are below (software expectation); the public header states neither.
- What a completion writes to the notification address, and whether a notify-mode and an
  interrupt-mode completion can both fire for one transfer.
- Whether a load of the control register terminates a transfer (the kernel assumes it does, below), and what it returns. A load of the register on a live Hub with a transfer running would settle both.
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

## Engine register access and status layout, as the IRIX table and drivers show them (software expectation)

All six registers per engine are 64-bit, readable and writable, reset 0, and every access software makes is a 64-bit load or
store. The IRIX table marks the source-address field read-only and its low reserved bits writable, which mirrors the
notification-register entry and every driver's behaviour; this is read as a transposed annotation (inferred, single source,
cross-read with the drivers), with the destination entry inheriting it by reference. The register file's access column
(`r` on engine 0's source, destination and control, `w` on engine 1's notification address) only records the loads and stores the census
found in code, so it is not the hardware access type. Address fields of both are writable; bits 63:40 and
6:0 are reserved. The reset of 0 is single-sourced from the table, and the completion write (final length/status, zero on success,
one 64-bit doubleword) is a software expectation.

Length/status: bits 63:21 reserved, 20 busy (read-write), 19:17 reserved, 16 error, 15:0 length (read-write); the maximum
single transfer is 65,535 lines. The table marks bit 16 read-write, yet the engine-stall workaround in the IRIX kernel (6.5.7)
errors both engines (each then reads error and busy set), stores zero to each length/status and requires error still set
and busy clear, so a store clears busy and length but cannot clear error; error clears through the engine bit of the I/O error
clear register or not at all. Control/terminate: reserved 63:9, 7:5, 3:1. Notification address: bits 39:7 are stored, 63:40 and
6:0 read zero (a 128-byte aligned line); in notify mode the engine writes the final length/status as a 64-bit doubleword.
Interrupt address: bits 22:16 are address bits in the table and interrupt level in the public header (same position); the
interrupt-mode kernel composes the register as level << 16 | node, and the header masks allow levels 0 to 127 and nodes 0 to 511.

**Enable mask and error clear.** `IIO_IMEM` (`0x4001e8`): bit 4 enables engine 0, bit 8 engine 1, bit 0 widget 0. The table's reset of 0 for it comes from an entry that points at a placeholder record, so its reset is unknown
([Hub reset expectations](README.md#reset-expectations)); nothing booted writes it before first use; the PROM diagnostic never touches it and needs both engines working from power-on,
so transfers must complete from reset with no enable-mask write. The table marks the bits write-only but the kernel reads, ORs
and writes the register. The bit sense is split in the vendor tree. The kernel's recovery sets the bits to re-enable (an engine
clears its own bit on an error); the crosstalk error handler (the kernel's Hub I/O code, 6.5.7) reads the mask and refuses to touch widget
registers when the widget 0 and engine 0 bits are both clear, so set means alive (the strongest witness, functional), while its
comment and the Hub error code's shutdown-reason string read set as shut down (the opposite sense, cosmetic). The register file names
these `b0esd` and `b1esd`, "BTE shut down due to error", which follows the second reading; the functional code supports set =
enabled, and the register-level truth is open: both witnesses are recorded here. `IIO_IECLR` (`0x4001f8`): writing bit 17 clears
engine 0's latched error state and bit 18 engine 1's; the kernel writes them at every boot before first use and in recovery.

**The PROM's engine diagnostic (software expectation; IRIX 6.5.7 source, the PROM's Hub diagnostics; published manuals establish the mode list,
the non-fatal failure and codes 159 and 160).** It runs on the local master CPU only, before network discovery and only when
diagnostics are enabled. Four 512 KB buffers in node-local memory at physical `0x0150_0000` and `0x0158_0000` (sources for
engines 0 and 1) and `0x0160_0000`, `0x0168_0000` (destinations), inside a diagnostic-reserved region; sources are filled with
distinct byte patterns and both destinations with a third, through cached stores. Per engine (0 then 1): length/status = busy
plus `0x1000` lines (`0x0010_1000`, 512 KB); source and destination = the buffer's cached-memory window (`0xa800...`) address
(bits above 39 set, so the register's truncation to bits 39:7 matters); interrupt address = level 63 node 0 (`0x003f_0000`) for
engine 0 and level 62 node 0 (`0x003e_0000`) for engine 1. Then both engines' control is stored 0 (interrupt-mode plain copy).
It polls for 30 s (30,000,000 us on the PROM clock): read the first interrupt-pending bank of its own Hub and test bit 63; once
set, test bit 62; only if both are set does it write the interrupt numbers to the interrupt-modify register to clear both; if
bit 62 is not yet set it does not loop back, it proceeds with bit 62 pending and never clears it. On timeout it prints both
pending banks, "Hub BTE test failed: hang." and result code 160. Then it compares each source with its destination eight bytes
at a time via cached loads; any difference is code 159. Pass prints nothing at normal verbosity. The published Power-On
Diagnostics manual (108-0161-002) says the test covers copy, termination, zero-fill, poison, interrupt and notification
modes; the 6.5.7 source performs only the two-engine interrupt copy. Levels 62 and 63 are the diagnostic's choice, not the
hardware's. Order of stores: kernel, source then destination then length/status, notification, control last; diagnostic,
length/status first. Arming length cannot start the engine, so the control store is the trigger.

**Hub-wide facts.** The kernel header describes the fill capability as replication of the 128-byte block; no program observed
distinguishes write-zeros, ignore-source or replicate (software expectation). Real Hubs sometimes fail to write the completion
notification: IRIX carries a retry-and-nudge workaround (one-line transfers on both engines, up to sixteen retries) and a
separate stall workaround for old chip revisions that deliberately wedges both engines against a bad address at boot on
routered systems; the hardware bug is inferred from the workaround. Kernel driver header and register constants are identical
between IRIX 6.5.5 and 6.5.7 apart from one prototype; the PROM diagnostic exists only in the 6.5.7 tree.
Mainline Linux and OpenBSD 7.9 carry no BTE register, bit or code (negative searches with controls), and the PROM Technical
Reference 108-0170-001 has nothing on the BTE.

**Page migration policy (established, Theory of Operations 007-3439-002 printed pp. 49-51, Figure 2-12 and "Directory
Poisoning"; poisoning is "proposed for future implementations").** Each page has 64 reference counters; hardware compares the
counter for the accessing region with the home region's, and when the difference crosses a software-chosen threshold the Hub
interrupts the OS, which leaves the page, replicates a read-only page or migrates a writable one; the engine moves the bytes only
after that decision. A region is normally the two processors sharing one Hub (a different grouping above 128 processors).
Regular directory memory has 12-bit counters, extended directory memory 20-bit counters. The manual gives no interrupt
level, threshold register, saturation rule or synchronisation. Without poisoning the OS does a conventional TLB shootdown; with
it the copy poisons the source directory entry, a stale TLB access takes a special bus error preserving the virtual address
and the handler invalidates the entry. Ordering of engine completion, page-table update and invalidation is unspecified.

**Address ownership (inferred, synthesis of programmer's reference 007-3410-001 pp. 12-13, the Laudon and Lenoski Origin
overview pp. 4-5 and the Christie partitioning paper pp. 3-4).** Source, destination and notification addresses keep their
programmed node field and resolve by programmed node number, not board position or the launching Hub: the local Hub serves an
address matching its number, else the peer if its number matches, else unclaimed-target behaviour; with both Hubs at reset
number 0, zero-field requests stay local. Transfers do not inherit processor Calias, Ualias or slice transformations; the CPU's
register address selects the engine and the stored physical address controls the later transaction (including addresses below
the Calias boundary). Unknown: misaligned programming, an armed zero length, reset effect on an in-flight transfer, whether a
control store with busy clear does anything, what a control load and length/status after termination return, and whether the
engine writes more than the first doubleword of the notification line. Would be settled by the Hub specification or a
hardware test.

## DMA, interrupts and byte order

The engines read and write ordinary physical memory 128 bytes at a time, cache-coherently; the public header's
request-buffer encodings name block-read, exclusive-read and write-invalidate message types for them (software expectation as the
header's naming). They produce no interrupt wiring of their own: completion in interrupt mode is a pending bit on a
processor interface and an error raises the Hub I/O error interrupt ([io-interface.md](io-interface.md)). The notification
write is one 64-bit doubleword in guest byte order; nothing crosses a Bridge or crosstalk widget, so the Bridge's
translation and byte-swap machinery is not involved (inferred).
