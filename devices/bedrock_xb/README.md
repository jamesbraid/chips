# Bedrock internal crossbar (XB)

The crossbar is the switch inside the Bedrock node controller that connects its units to one another. It is
an 8-input, 6-output switch. The crossbar at crosstalk widget 0 is the XBridge's, not this one (see
[bridge-family.md](../bridge/family.md)).

**Mode: no-spec.** No specification is held here, and no held shipped code reaches a crossbar register (see Software expectations and workarounds). The only source is the public
Linux 2.5.40 SN1 crossbar header (`include/asm-ia64/sn/sn1/hubxb.h` and `hubxb_next.h`, read directly). Its
register names, offsets, field layouts and comments are software definitions, so every register fact is
**inferred**. None of the layout or behaviour is established; the one exception is the reset values, which the IP35 PROM 6.210 register table states (see Reset grades below) and `registers.toml` therefore grades established in the retools sense (the source states them). The register list, fields and grades are generated from
`devices/bedrock_xb/registers.toml` into [devices/bedrock_xb/registers.md](registers.md).

Reset fetch, the compatibility segment (ckseg1) and the Bedrock node number, as the PROMs and IRIX use them: [platforms/decode-reset-and-kseg1.md](../../platforms/decode-reset-and-kseg1.md).

## The block

The block runs from `0x700000` to `0x700190`, 36 registers, each 64 bits wide (the header's type). Of these:

- 4 control registers: parameters (`0x700000`), slow grant (`0x700008`), spew control (`0x700010`) and I/O
  queue arbitration trigger (`0x700018`).
- 14 queue error records from `0x700020` (output and input queues of PI0, PI1, the memory-to-PI queues, the
  memory input queue, the NI and I/O and LB queues), with one error-clear register per record at `+0x100`.
- The first-error register (`0x700090`), its clear (`0x700190`), and two debug selects (`0x700098`, `0x7000a0`).

The census dump table (see [devices/bedrock/README.md](../bedrock/README.md)) covers this block as one row,
`0x700000` to `0x7000a0`, with 21 names. The clear registers and the first-error clear sit outside that row.

The header gives no access direction for most registers. The defs unit records the control and error registers as
read-write and the clears as write-only, both assumptions from the header's wording. The first-error register is
read-only because the header says it is not writable.

## Queue error records

The header gives field layouts for the records of PI0 output and input, the memory-to-PI0 output, the memory input,
the NI output, LB output and LB input queues. The other seven records have no fields in the header.

Notes the header attaches to particular records (inferred, from its comments):

- The PI0 input record has no underflow field: the processor interface precludes it.
- The memory-to-PI0 record has no invalid-select field: the crossbar select is decoded on the memory side.
- The LB input record covers request-channel errors only. The reply channel has no flow control, so it cannot
  overflow or deadlock.
- Errors after the first on the memory input queue are logged in the memory unit's input error registers.
- The PI0 output record can be written by software to test error handling, and the write raises an interrupt.

## First error

The first-error register latches the first crossbar error. Its valid bit is set when an error occurs while the
valid bit is clear. The header says a set valid bit interrupts both processor interfaces (PI0 and PI1). That
interrupt persists until the error record that captured the error is cleared, and then the first-error register
is cleared, in that order. The register is not writable, but it is set whenever software writes any error record.

The source field names the record that captured the error. The companion header (`hubxb_next.h`) gives 14 source
codes, one per queue record, named after the records. They run from `0xf` for the PI0 output record down to `0x2` for the
LB input record, in the order of the records' addresses: the record at `0x700020 + 8n` has code `0xf - n`. Inferred: the
code-to-record pairing rests on the names matching. Values `0x0` and `0x1` are not assigned. The type and channel fields have no
encodings in the header. The IP35 kernel's crossbar error printer (`show_hub_xb_err`, `kernel.o` `0x164b0`, read in full) gives the
source codes the same names (`0x2` LIQ up to `0xf` POQ0, `0x0` and `0x1` "Unknown") and decodes the type field (bits 3:0) as `1` invalid
select, `2` overflow, `3` underflow, `4` deadlock timeout, `5` tail timeout, and `0` and `6` to `15` as "Unknown"; the order matches the
error records' field names. It prints the channel field (bits 7:4) as a bare number with no names, so the channel encoding stays
unknown. It skips the whole report when the valid bit (bit 12) is clear. Software expectation (the kernel's own tables), not a
hardware read.

Both processor interfaces take the interrupt: the header says one interrupt reaches PI0 and PI1, and the
[processor interface page](../bedrock_pi/README.md) lists bit 54 of pending bank 1 as the crossbar error bit, which the header says only
reflects other logic. Inferred: one node-wide line fans out to both interfaces' bit 54. The public Linux SN1 code connects bit 54 (`XB_ERROR`) on every enabled processor of a node at error initialisation, and its error handler (in the v2.5.0 history snapshot's SN1 `error.c`) clears the bit and panics when it is set in pending bank 1; it never reads a crossbar register. That confirms only that the bit exists and reaches a processor, not which processor interfaces receive it, so the fan-out is still the header's statement. The IP35 kernel object
names pending bank 1 level 118 (bit 54) "Local XBar Error" in its fixed-level table, but no interrupt handler for that level was
found in it: the crossbar registers are saved and printed by the general error-spool path (`save_hub_xb_error` at `0x13ab0`, called from
`save_hub_err`, and `show_hub_xb_err`, called from `show_hub_err`). Software expectation for the name and the absence of a connect call in this
object; whether the shipped kernel connects a handler some other way is not shown.

Whether a write of zero to an error record (or of bits outside its defined fields) counts as an error and latches
the first-error register is unknown: the header says a write to "any" error record sets it and gives no mask rule.
A write of zero to PI0 output followed by a read of the first-error register would settle it.

## Control registers

- **Parameters.** Bit 0 enables bypass grants. Bits 11:4, 31:12 and 51:32 hold the age, deadlock and tail wrap
  periods. The header does not give their units or how the crossbar uses them.
- **Slow grant.** Eight 4-bit periods, one per unit, in the order LB, II, NI, MMQ, MP1, MP0, PI1, PI0 from the low
  bits up. The all-ones value gives no grants and one less than all ones the slowest rate. It applies backpressure
  only and does not change bypass grants.
- **Spew control.** Eleven selectors, one per traffic point, from the LB input record up to the PI0 output record.
  The header says at most one should be set. A set selector takes PI1 away from everything but a debug connection.
- **I/O queue arbitration trigger.** The number of clocks the I/O output queue waits before crossbar arbitration
  starts, so the slower I/O data rate can catch up in its buffer.
- **Debug data select.** Bits 13:0 each select one of 14 queue observation points. Bit 14 selects source-field
  observation and bit 15 selects low-data observation. More than one selected point makes the debug output
  undefined.
- **Debug arbitration select.** Three bits select the debug mux for the queues and arbiter. The header does not give
  the output of each value.

## Clearing

Each error-clear register "clears" its base record, and the first-error clear clears the first-error register. The
header gives no write rule. It does not say whether any write clears the record, or whether only set bits do
(write-one-to-clear). **Unknown.**

The clear registers take the same field layout as the records they clear.

The public Linux SN1 tree's node error-clear routine (`hub_error_clear`, in its `huberror.c`; present in the v2.5.0 history snapshot and the Library's separate SN1 tree, not checked in the exact 2.5.40 tree) writes zero to every clear register in address order, from the PI0 output clear to the first-error clear, with the comment "Clear XB error regs, in order". It runs at node error initialisation. Every other clear in that routine writes all ones, so the author expected a zero write to clear these. Software expectation that any write, zero included, clears the record; it is not evidence about whether a write of ones clears only the set bits.

To settle it: a published crossbar specification, or a hardware read of a record before and after a write to its
clear register with an error latched.

## Reset values

The header defines two constants for the parameters register, named as the reset defaults and the active defaults.
The reset default decodes to bypass on, age period 2, and deadlock and tail periods with only the top bit of their
20-bit fields set. The active default sets all 20 bits of the deadlock period. Whether firmware writes the active value
is **unknown**.

The IP35 PROM 6.210 register table states a reset for each register that has flagged fields (see Reset grades below).
Software expectation, not a hardware read: parameters `0x0008_0000_8000_0021`, the same word as the header's reset
default; I/O queue arbitration trigger `0x5`; slow grant, spew control, the 14 error records, the 14 clear registers, the
first-error register and the data debug select all zero. The arbitration debug select has no stated reset, so its reset
is **unknown**, and so is the hardware reset of every register (a firmware table is not a hardware read). A value read
after firmware initialisation is not a reset value. The per-register values are in [registers.toml](registers.toml).

## What no source here states

Arbitration, the effect of the age, deadlock and tail periods, bypass grants, backpressure in operation, deadlock and
tail timeouts, errors raised by traffic, and the output of the debug selects are all **unknown**. This repository
holds no specification, capture or consumer code that describes them. Settling them needs a published crossbar
specification or a hardware capture. Register tests alone cannot settle them.

## Software expectations and workarounds

- Bring-up: the Bedrock access census ([census](../bedrock/census/census.md)) covers the IP35 kernel and its boot objects, the L1 objects and the IP35
  PROM image, and finds no access at any offset from `0x700000` to `0x7000a0` (the next offset after the network unit's `0x682008` is the
  memory unit's `0x780000`), while it does find the network, local-block and memory units. So the held firmware and kernel write no crossbar register
  at bring-up and leave the power-on state alone. Software expectation, with the limit that the census follows constant offsets only, so an access
  through a computed address would not show.
- The public Linux SN1 node error-clear routine writes zero to each error-clear register in order (see [Clearing](#clearing)). That is
  the one public consumer of these registers. Rating: software expectation. It implies the author expected a zero write to clear a
  record, which a write-one-to-clear register would not do.
- Twenty-one of the 36 registers are never touched by any public consumer, so their masks and side effects rest on the
  header alone (inferred).
- The only consumer of the first-error interrupt (the Linux SN1 handler above) panics on it, so the "both processor interfaces take it" statement is the
  header's claim, not a consumer expectation.
- No erratum or driver workaround exists in any held source. Unknown whether any exists; would be settled by a Bedrock
  revision guide.

## Header field masks and registers with no structure

Rating: established as header definitions only (public Linux 2.5.40 SN1 `hubxb.h`); a defined-field mask does not show
that reserved bits read zero or that every defined bit is writable.

- `xb_parms` (`0x700000`): defined mask `0x000f_ffff_ffff_fff1` (lines 280-459).
- `xb_slow_gnt` (`0x700008`): `0x0000_0000_ffff_ffff`, eight 4-bit period fields. `0xf` means no grants and `0xe` is the
  slowest. Bypass grants are unaffected.
- `xb_spew_control` (`0x700010`): `0x7ff`, eleven selectors. At most one should be selected, and a selected stream uses
  PI1 as a debug connection.
- `xb_ioq_arb_trigger` (`0x700018`): `0xf`, the clocks the I/O output queue waits before starting crossbar arbitration.
- `xb_debug_data_ctl` (`0x700098`): `0xffff`. Bits 13:0 select one of 14 observation points (selecting several gives
  undefined output), bit 14 selects source-field observation, bit 15 selects low-data observation.
- `xb_debug_arb_ctl` (`0x7000a0`): `0x7`. The header does not give the output formats.
- Queue error records with a header structure, defined-field masks (the other seven read as unstructured; inferred, as
  for every register here): PI0 output `0x3333` (2-bit invalid select, overflow, underflow and tail timeout at bits 1:0, 5:4,
  9:8, 13:12); PI0 input `0x33` (overflow 1:0, deadlock timeout 5:4); memory-to-PI0 output `0x3330` (overflow, underflow and
  tail timeout, no invalid select); memory input `0xf0` (deadlock timeout 7:4); NI output `0xfff0` (overflow 7:4, underflow
  11:8, tail timeout 15:12); LB output `0x3303` (invalid select 1:0, underflow 9:8, tail timeout 13:12, no overflow); LB
  input `0x11` (overflow bit 0, deadlock timeout bit 4). The PI1 and second memory-to-PI records take the PI0 layouts by
  name only.
- Seven registers have no structure in the header: `0x700030`, `0x700038`, `0x700048`, `0x700050`, `0x700068`,
  `0x700070` and `0x700078` (header lines 1260-1273 list them without a union). The IP35 PROM register table (6.210, entries from image
  offset `0x1617a0`; layout decoded from the image, the same decode that reproduces every reset in the toml) gives all seven a field list,
  and each is the list of a sibling: `0x700030` (PI1 output) and `0x700070` (I/O output) use the PI0 output list (invalid select 1:0,
  overflow 5:4, underflow 9:8, tail timeout 13:12); `0x700038` (PI1 input), `0x700068` (NI input) and `0x700078` (I/O input) use the PI0 input
  list (overflow 1:0, deadlock timeout 5:4); `0x700048` (memory-to-PI1) and `0x700050` (memory output) use the memory-to-PI0 list
  (overflow 5:4, underflow 9:8, tail timeout 13:12; bits 3:0 are a flagged reserved field with reset 0). Software expectation (firmware table).
  The table's reserved field above the PI0 output list starts at bit 20, so bits 19:14 belong to no field; the memory-to-PI0 list reserves 63:14.
  Whether bits 19:14 exist in the silicon is unknown. The toml now carries these lists for all seven; a probe that writes ones and reads back
  on a node controller would settle which bits are writable.
- First-error register (`0x700090`): the latched record persists until the specific queue error register is cleared and
  then the first-error register is cleared (header lines 760-784). The type encoding is in the kernel's table (see First error); the channel encoding is unknown.
  No consumer was found that handles the case where both PIs receive the error successfully (inferred from that absence).
- Reset grades: the PROM register table gives resets for most of these registers (the toml carries them). The table has the
  layout of IRIX's hwreg tables: each field has a "set upon reset" flag and a "system reset initial value", and a register's
  reset is the OR of its flagged fields (IRIX source, `hwreg_reset_default`; layout decoded from the image, and every value in
  the toml matches that decode). The table states reset values, not values the PROM writes, so the grade is established in
  the retools sense; as a prose rating it is software expectation, since it is a firmware table and not a hardware read. A
  register whose fields are all unflagged has no stated reset: `xb_debug_arb_ctl` is one, and carries none. Where this README says a reset is
  unknown it means the hardware reset, not the PROM table value.

## Behaviour checklist

The crossbar is internal to the Bedrock: it moves messages between units and has no firmware or driver interface beyond the
registers above. Also searched as: the Bedrock XB, the "Bedrock crossbar" `hubxb` registers, crossbar queue errors.

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) and [The block](#the-block) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Software expectations and workarounds](#software-expectations-and-workarounds): no held firmware or kernel touches a crossbar register at bring-up (census); the public Linux SN1 error-clear routine writes zero to each clear register |
| interrupts | [First error](#first-error) |
| DMA and descriptor formats | Not applicable: the crossbar switches packets between units and holds no descriptors or DMA engine |
| byte order | Unknown: whether the crossbar swaps or reorders any byte lanes (the registers are 64-bit control and status words and no source describes data handling); would be settled by a published crossbar specification or a hardware capture ([What no source here states](#what-no-source-here-states)) |
| error behaviour | [Queue error records](#queue-error-records) and [First error](#first-error); the clear rule is unknown ([Clearing](#clearing)) |
| timing and ordering | Unknown: arbitration, age, deadlock and tail periods have no stated units or effect ([What no source here states](#what-no-source-here-states)); would be settled by a published crossbar specification or a hardware capture |
| revision differences | Unknown: no revision difference is known for the crossbar; would be settled by a Bedrock revision guide |
| software expectations | [Software expectations and workarounds](#software-expectations-and-workarounds) |
| pixel formats and arithmetic | Not applicable: the crossbar carries packets, never pixels |
| algorithms | [Control registers](#control-registers) describes the grant-rate and arbitration parameters; the arbitration algorithm itself is unknown ([What no source here states](#what-no-source-here-states)) |
| errata and driver workarounds | [Software expectations and workarounds](#software-expectations-and-workarounds) |
| board wiring | Not applicable: the block is inside the Bedrock and has no pins of its own |

Checklist: complete
