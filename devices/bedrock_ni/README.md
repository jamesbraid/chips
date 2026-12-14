# Bedrock network interface (NI)

The network interface is the Bedrock's NUMAlink port. Its registers sit in the node's register space from `0x680000`
to `0x682000`: 13 control, status and error registers, one 128-entry local routing table and one global routing entry,
142 registers in all. Register layouts, with a grade on each field, are in [devices/bedrock_ni/registers.toml](registers.toml);
the generated reference is [devices/bedrock_ni/registers.md](registers.md). The name map for the port
(`LINK (NI)` on the C-brick) is in [interconnect-naming.md](../../references/interconnect-naming.md). The neighbouring units are the
[local block](../bedrock_lb/README.md), which holds the node's identity and the vector engine, and the
[I/O interface](../bedrock_ii/README.md).

No Bedrock specification is held, and no read of the port on hardware is recorded. The sources are the public Linux
2.5.40 SN1 register headers (`include/asm-ia64/sn/sn1/hubni.h` and `hubni_next.h` in the `references/code/linux-2.5.40` pin,
`7570df54ef8c`; the offsets, field positions and the port-parameters default were re-read there in a later verification pass). They give register names, offsets, widths and
field positions, and a few comments. The headers state no reset value for any register. So every field is graded from
the header alone, and a comment's claim about behaviour is graded inferred.

Reset fetch, the compatibility segment (ckseg1) and the Bedrock node number, as the PROMs and IRIX use them: [platforms/decode-reset-and-kseg1.md](../../platforms/decode-reset-and-kseg1.md).

## Link status and reset

- Port status has a two-bit status field. The header names bit 1 link up and bit 2 remote power. It gives no encoding
  for the status, so bit 0 has no stated meaning. Bit 1 meaning link up rests on the name alone.
- Port reset is a write-only trigger with three bits: link reset out (bit 0), port reset (bit 1) and local reset (bit 2).
  The header's comments say bit 1 sends a warm reset over the link and bit 2 resets this Bedrock. What the far end does
  with a link reset is not stated.
- Reset enable has one bit. The header's comment says it lets a reset arriving over the link reset the Bedrock. The header
  does not say whether the same bit gates a local reset, so that is unknown.
- Diagnostic parameters carry three bits, named send data error, port disable and send error off. The header gives no
  behaviour for them beyond the names.

## Virtual channels and link parameters

- Channel control selects a virtual channel for each message class: one, two, nine and vector, for requests and for
  replies (bits 0 to 7), and a send channel select (bit 8). The header gives no encoding beyond the names.
- Channel test exposes the link test logic: a 20-bit seed, an 8-bit mask, a 20-bit data field, valid, check-bit
  error, a three-bit flit field, clear and error-capture bits. The header gives the layout only.
- Port parameters hold the maximum burst (9:0), null timeout (15:10), maximum retry (25:16), data-available select
  (27:26), first-error and squash-error enables (29 and 30) and one virtual-channel error enable per channel (34:31).
  The header names a reset-defaults value for them, `0x7a3ff1bf0` as the header's macro builds it. The header gives no
  source for it, so it is inferred as a header claim and not a hardware reset value.
- Channel age holds a request injection age (7:0) and a reply injection age (15:8). The header's comment says a higher
  reply age gives replies priority over requests when the network is saturated. That is inferred from the comment.

## Errors and the network interrupt

- Port errors holds eight-bit sequence-number, check-bit and retry counts (7:0, 15:8, 23:16), four-bit tail-timeout
  and FIFO-overflow counts (27:24, 31:28), four-bit external and internal short, long and bad-header counts (35:32 to
  51:48), and a link-reset-in bit at 52. The header's comment says the eight-bit counters do not wrap and that bits 52
  to 24 assert the network interface interrupt. The interrupt statement is inferred from the comment. The header does
  not say which processor-interface pending bit, if any, receives it.
- Port header A and port header B hold the captured header of an erroring packet: a valid bit, age, direction,
  destination, command, prexsel and address fields in A, and supplemental, source and address fields in B.
- Port sideband carries eight sideband bits, eight error flags (bad destination, bad prexsel, receive error, bad
  message, squash, sequence-number status, check-bit status and send error) and four active virtual-channel bits. The
  header says it is not cleared on reset. That is inferred from the comment.
- Port error clear has the same layout as port errors. Its comment repeats the port-errors comment, including the
  statement that reads are non-destructive. That conflicts with the register's name, so whether a read clears the
  latched errors, and so whether it drops the interrupt, is unknown. The header does not settle it.

## Routing tables

- The local table has 128 entries at a stride of eight bytes, starting at `0x681000`. Each is indexed by the 7-bit local
  destination and holds a four-bit next exit port and one low virtual-channel bit.
- The global table at `0x682000` has one entry with the same fields, indexed by the one-bit meta destination.
- The header names both tables and gives no access direction. The unit records them as read-write, from their use as
  lookup tables. What an exit port value selects on the port is not stated anywhere in the header.

## Reset values

Unknown: the headers state no reset value for any register, and no read of the port on hardware is recorded. The only
power-on state on record is what the stock IP35 PROM 6.210 programs (see [Bring-up](#bring-up-and-software-expectations)); that
is a software expectation, and the PROM runs after the hardware's own reset. Settled by: a Bedrock specification, or a read
of each register after PROM hand-off on an Origin 300 with the PROM-written ones excluded.
One reset fact is stated: the port sideband register is not cleared on reset (the header, inferred from a comment).

## Bring-up and software expectations

Rating for this section: software expectation from disassembly and a trace of the stock IP35 PROM 6.210 on an Origin 300;
not a hardware measurement.

- Nothing is written to bring the link up. The power-on pass programs reset enable 1, diagnostic parameters 0, channel
  control `0x166`, the port parameters, channel age `0xc800`, zero writes to port errors and sideband, and a read of port
  error clear. There is no write to port reset and no second write to any parameter register. The firmware treats link-up
  as something the hardware produces on its own once the port is programmed.
- Discovery then reads port status bit 1 in a loop against a deadline of 1,000,000 microseconds on the processor
  interface's real-time counter. With nothing cabled it printed `Local hub NUMAlink is down`, then `*** Local network link
  down`, `Port 1 connection: Not connected`, and continued as the only node. With the bit set it runs a link test and
  discovery through the local block's vector engine with route 0.
- A link that comes up after that poll is picked up only by a rediscovery pass, which polls again for up to the same time.
- After discovery the PROM writes the routing tables and reset enable: 1 for each hub whose link mark is clear (an
  unpartitioned pair), 0 where the mark is set.
- Link up but the peer does not answer: a failed vector read of the neighbour's revision register prints `Discovery
  encountered bad link; continuing...` and the object is not added. What the failed read is on hardware (timeout or error
  reply) is unknown.
- The published architecture guide (108-0240-002, PDF page 73) says a link's send logic, once the retry limit is reached,
  shuts down until reset (established as the guide's sentence); how that shows in port status is unknown.
- Routing table exit-port values: the PROM writes `0xf` for some entries; what `0xf` means to the port is unknown.

## Interrupts

Port-error bits 52:24 drive the node's network-error pending bit, bank 1 bit 62 of both processor interfaces ([Bedrock
PI](../bedrock_pi/README.md#interrupt-banks-and-masks) names bit 62 as network error). Rating: inferred; the PI header
names the pending bit and this unit's header names the error bits, but no source ties them with a sentence. The
interrupt stays asserted while any of those bits is set (level, inferred); whether a latch holds it is unknown. What ends it
is under [Errors and the network interrupt](#errors-and-the-network-interrupt).

## Timing and ordering

- The link must show up within one second of the discovery poll starting with no software step on either side, or the node
  boots alone (inferred from the PROM's deadline); the manual's advice to reset the L1 if the slave was not discovered fits
  a link that can miss that window (007-4365-002 printed page 38).
- Link training time is unknown; would be settled by a hardware capture timing port status after power-on.
- A peer that vanishes mid-run leaves its port down until a link or port reset (the architecture guide's sentence above),
  not merely until the peer returns.

## Byte order, DMA and revisions

- DMA: not a DMA unit. The port carries requests and replies between units and the router; descriptors do not exist at
  this unit.
- Byte order: all registers are 64-bit; no byte-order behaviour is stated or used. Unknown for narrower accesses; would be
  settled by a Bedrock specification.
- Revisions: no difference between Bedrock revisions is known for this unit. Settled by a Bedrock revision guide.

## Errata and driver workarounds

None found: neither the kernel nor the PROM carries a workaround aimed at this unit. The IRIX 6.5.30 kernel's use of
these registers has not been read in full (route in [What is unknown](#what-is-unknown)). Unknown; would be settled by that
kernel reading.

## Board wiring

The port is the C-brick's NUMAlink connector (`LINK (NI)`, see [interconnect-naming.md](../../references/interconnect-naming.md)).
The cable goes to a router or, on a two-node Origin 300, directly to the peer's port. See the router pages
([router](../router/README.md)) for what sits at the other end. Rating: established from the manuals' port names.

## What is unknown

- Reset values of every register. The headers give none.
- What writes to port errors and to port sideband do. Neither header comment says.
- Whether the reset enable also gates a local reset.
- Whether a read of port error clear clears the latched errors.
- The meaning of port status values 0, 2 and 3, and of status bit 0.
- What an exit port value means on the port, and what the routing tables do on a direct link.
- Link training time, and what the far end's port status shows while it is reset.
- How the shipped IRIX Origin 300 and Origin 350 kernels use these registers: which port-status bits they test, what they write to port reset and reset enable, which latched-error bits (52 to 24, with bit 52 as a link reset from another partition) they test, and what they do with the header and sideband words. An earlier version stated these as established, from a note of another project, and the kernel code was not available to re-read. Route: read the IP35 kernel's Bedrock link-error and link-reset code in full.

A Bedrock network interface specification would settle most of these. Failing that, a read-only trace of a port on
hardware, with its cable and far-end state recorded, would settle the port status and reset questions.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up and software expectations](#bring-up-and-software-expectations) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | Not applicable: the port carries request and reply packets and holds no descriptors or DMA engine ([Byte order, DMA and revisions](#byte-order-dma-and-revisions)) |
| byte order | [Byte order, DMA and revisions](#byte-order-dma-and-revisions) |
| error behaviour | [Errors and the network interrupt](#errors-and-the-network-interrupt) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Byte order, DMA and revisions](#byte-order-dma-and-revisions) |
| software expectations | [Bring-up and software expectations](#bring-up-and-software-expectations) |
| pixel formats and arithmetic | Not applicable: the unit carries packets and never interprets pixel data |
| algorithms | [Routing tables](#routing-tables) for the routing lookup; there is no hash or CRC at register level |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete
