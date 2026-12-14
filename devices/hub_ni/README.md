# Hub network interface

The Hub network interface is the port onto CrayLink, the fabric that joins nodes. Its registers sit
in the Hub register space from `0x600000` to `0x638180`: the port parameters and port error registers
at `0x608000`, and the routing tables at `0x638000`. The register list, the census reach and the
reset-value status are in [devices/hub/registers.md](../hub/registers.md). The field layouts added here are in
[devices/hub_ni/registers-extra.md](registers-extra.md), built from
[devices/hub_ni/registers-extra.toml](registers-extra.toml).

## Added from the public header

The field layouts, enumerations, the offsets the census does not reach, and the software default
constants come from the public Linux SN0 Hub network interface header (arch/mips/include/asm/sn/sn0/hubni.h). The header
gives names, masks and shifts. It gives no access types and no reset values. So the access of each
register added here is an assumption and is graded inferred, the reset of every register stays
unknown, and the header's default constants are graded inferred as values software writes.

- **Status, revision and identity.** Eight-bit mode at bit 30, link-up at 29 and the down reason at
  28. The header's comment says the down reason reads 0 for a link that failed and 1 for one that
  never came out of reset. Bit 18 selects more memory or more nodes, bit 17 selects fine or coarse
  regions, the node number is nine bits at 16:8, the chip revision four bits at 7:4 and the chip
  identity four bits at 3:0.
- **Port reset.** Warm reset at bit 7, link reset at bit 1 and whole-Hub reset at bit 0. The header
  gives no read value for this register.
- **Protection and diagnostic parameters.** The protection configuration has one bit, which the
  header names as permitting reset. The diagnostic parameters have port timeout reset at bit 18,
  eight-bit link mode at bit 12, port disable at bit 6 and send data error at bit 0.
- **Global parameters.** Maximum retry count in ten bits at 57:48, tail timeout wrap in sixteen bits
  at 47:32, credit timeout in four bits at 19:16 and tail timeout in four bits at 7:4.
- **Port parameters.** Maximum burst in ten bits at 9:0. The null-packet timeout is six bits; see the
  first open conflict below for its position.
- **Vector routing.** The parameters register holds an access identifier, a write identifier, a
  register address at 19:3 and a two-bit operation. The status register holds valid and overrun
  bits at 63 and 62, a source field, the echoed identifiers and address, and a three-bit response
  type. The header names the response types 0 read, 1 write, 2 undefined, 3 exchange, 4 address
  error, 5 command error, 6 protection error and 7 unknown, and says a type with bit 2 set is an
  error. The header gives no meaning for the source field.
- **Port error.** Link reset at bit 37, internal error at 36, bad message at 35, bad destination at
  34 and queue overflow at 33. Four error counts follow: credit timeout at 31:28, tail timeout at
  27:24, retry at 23:16, check-bit errors at 15:8 and sequence-number errors at 7:0. Bit 32 is outside
  the header's error mask and has no name. Each counter's maximum is 0xff.
- **Ageing controls.** Virtual channel at 11:10 with three named values (A, B and any), a two-bit
  congestion field at 9:8 that the header gives no values for, and an eight-bit age at 7:0. The
  census names the CPU 0 and CPU 1 memory controls. The header also names the CPU PIO controls, the
  block-transfer engine controls and the I/O memory and PIO controls, which this unit adds at their
  header offsets.
- **Routing tables.** The header gives 32 meta entries and 16 local entries, each eight bytes apart.
  The census names entry 0 of each. The entry width is not in the header, so entries 1 to 31 and
  1 to 15 are added as arrays with no width.
- **Other offsets the census does not reach.** The return vector, the PIO protection bits and their
  override register, and the port parameters register are added at their header offsets. The override
  register's unlock value is not in the header and is not imported.

## How software launches a vector operation

Also searched as: vector PIO, vector read, vector write, vector exchange, null route, zero-hop vector, vector timeout,
`NI_VECTOR_PARMS`, `NI_VECTOR_STATUS`, `NET_ERROR_TIMEOUT`.

The IRIX kernel and the IP27 PROM use the same three routines (read, write and exchange; software expectation, IRIX source).
Each performs these steps, in this order, against the Hub that launches the operation (local or through the node
alias):

1. **Clear and check.** Read `NI_VECTOR_CLEAR` (`0x600380`, read to clear). Then read `NI_VECTOR_STATUS`; if the valid
   bit (63) is already set the routine gives up with a hardware error, because a stale reply would be mistaken for
   the new one.
2. **Load the operands.** Write `NI_VECTOR_READ_DATA` (`0x600310`) with `0xdeadbeefdeadbeef` for a read or exchange
   (so a failed read is recognisable); write `NI_VECTOR_DATA` (`0x600210`) with the data for a write or exchange;
   write `NI_VECTOR` (`0x600208`) with the route.
3. **Switch the virtual channel.** Set the virtual-channel field (bits 11:10) of the launching CPU's memory ageing
   register (`0x600500` for slice 0, `0x600510` for slice 1) to channel B, because a router fault means vector traffic
   must travel on B while normal traffic uses A.
4. **Fire.** Write `NI_VECTOR_PARMS` (`0x600200`): a private identifier in bits 49:40 (123 for write, 456 for read,
   789 for exchange), the caller's write id in 39:32, the target register address in 19:3 and the operation in
   1:0 (0 read, 1 write, 3 exchange). This store starts the operation.
5. **Restore the channel** (second store to the ageing register).
6. **Poll `NI_VECTOR_STATUS`** for the valid bit: 128 polls, no delay between them for a read and exchange and a one
   microsecond delay for a write in the 6.5.7 source (the shipped kernel binary's delay is 10 microseconds; 16 polls under the logic simulator). A pass that never sees valid is a timeout and
   the whole operation is **retried**: up to 8 times for read and write, 4 times for exchange.
7. **Judge the reply.** Overrun (bit 62) is an error. The response type in bits 2:0 must be the operation's own type:
   4 (address error), 5 (command error) and 6 (protection error) become the matching software errors; anything
   else (including 2 and 7) is a reply error. The echoed identifier, write id and address (31:3) must match what was
   launched, else reply error. Only then is `NI_VECTOR_READ_DATA` read as the result.

Software error codes: 0 none, -1 hardware (stale valid), -2 overrun, -3 reply mismatch, -4 address error, -5 command
error, -6 protection error, -7 timeout (retries exhausted), -8 invalid vector or path, -9 router lock timeout.
`NET_VEC_NULL` is route 0; the PROM treats a zero-length route as "no hops, no router programming needed".

**What a vector to a null route with the link down returns on real hardware** is not stated by any source. The software
contract is that the status register never shows valid, the operation times out after the retries and the routine
returns -7 (so about 8 x 128 reads for a read, plus the delays). An address, command or protection reply (types 4 to 6)
is what the hardware would send if something answered with an error; whether a Hub with its link down synthesises one
for an unroutable vector is **unknown**. Settled by launching a read with route 0 on a single-node Origin 200 with the
link down and reading `NI_VECTOR_STATUS` at once.

## Open conflicts inside the public header

These are recorded in the unit rather than resolved.

- **Null-packet timeout.** The header gives this field a shift of 10 and a mask of six bits at bit 16.
  The shift and the software default put it at 15:10, which is the position used here, graded inferred.
- **Vector parameters, access identifier.** The header's mask covers 49:40. Another source places the
  top bit at 50. This unit follows the header.
- **Vector status, source field.** The header's mask covers 60:51. Another source gives it one more
  bit. This unit follows the header.
- **Credit-timeout comment.** The header's comment on the credit-timeout field repeats the comment on
  the field above it. The name used here is the mask's own name.
- **Stability.** The header says every register in it is subject to change until tapeout. The
  layouts are graded established as the header's content, and any later revision of the header is a
  reason to recheck them.

## Behaviour notes

Ratings: software expectations from IRIX source, the IP27 PROM and public headers unless stated; nothing here is a hardware
read except where a capture is named.

- **Link-down reason on a peerless Hub.** Reset sets the status register's "reason" bit (bit 28); the link coming up clears
  it, and it stays clear until the next reset, so a link that comes up and later drops reads zero. A Hub with no cabled peer
  therefore reads link-up 0 and reason 1 after reset (inferred; the reason bit is read-only). IRIX's network error check
  reads the status and, if bits 29 and 28 are both zero, reads the protection register at `0x600010`: nonzero prints
  "NI Link went down" and panics "Fatal Craylink error"; zero is treated as a link reset by another partition. The
  stock PROM writes one to the protection register at initialisation, never sets status bits 30:28 (they are read-only), polls
  link-up for one second and prints "Local hub NUMAlink is down." when it stays zero. A real single-module Origin 200
  prints that line and "Found 1 objects (1 hubs, 0 routers)" (public linux-mips capture, 2017). Rating: established for
  the code paths (disassembly of IRIX 6.5.30 and PROM 6.156), inferred for the register value; reading `0x600000` on a real
  peerless Origin 200 would settle it.
- **Interrupt.** The unit raises one interrupt, the network-interface error, on the processor interface's second pending
  bank (see [Hub interrupts](../hub/README.md#interrupts-to-the-processor): level 126 for the local node, 103 plus slice
  for remote). On a single-node machine no network error can occur. IRIX counts the link-reset bit of the port error
  register as fatal and expects it to raise this interrupt if left set. Rating: software expectation.
- **Vector operations.** The sequence IRIX and the PROM use is under
  [How software launches a vector operation](#how-software-launches-a-vector-operation), including the retry counts and
  the software error codes.
- **Reset.** The error registers' reset values are undefined in the header; the hardware leaves them undefined at reset.
  Unknown: link reset, warm reset and forced eight-bit mode, and which registers survive a link reset; settled by a Hub
  specification or a capture of a link reset on hardware.
- **DMA.** The unit is not a DMA engine; it carries coherent remote traffic, including DMA requests that entered through
  another node's I/O path. The ageing registers describe how requester classes are prioritised when a fabric is present.

## Byte order, revisions, errata and wiring

- Byte order: registers are 64 bits wide and accessed whole; no byte-order behaviour is stated. Unknown for narrower
  accesses; would be settled by a Hub specification.
- Revisions and errata: the kernel's power-fail workaround switches the link width (named in [Left out](#left-out)); no other
  erratum is known. Unknown whether the unit differs between Hub revisions; would be settled by a Hub revision guide.
- Board wiring: the port is the Hub's CrayLink connector, to a router or to a peer Hub directly on an Origin 200 pair;
  see the router pages ([router](../router/README.md)).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers-extra.md](registers-extra.md#registers) and [the Hub register reference](../hub/registers.md) |
| reset values | Unknown: the header gives none and the census reads some; the IRIX register description's values are in [the Hub register reference](../hub/registers.md); settled by a Hub specification or a read of each register before firmware writes it ([What stays open](#what-stays-open)) |
| bring-up sequence | [Behaviour notes](#behaviour-notes) and [How software launches a vector operation](#how-software-launches-a-vector-operation) |
| interrupts | [Behaviour notes](#behaviour-notes) |
| DMA and descriptor formats | Not applicable: the unit carries request and reply packets and has no descriptors or DMA engine ([Behaviour notes](#behaviour-notes)) |
| byte order | [Byte order, revisions, errata and wiring](#byte-order-revisions-errata-and-wiring) |
| error behaviour | [Hub error handling: II and NI error latches](../hub/README.md#ii-and-ni-error-latches) and [Behaviour notes](#behaviour-notes) |
| timing and ordering | [How software launches a vector operation](#how-software-launches-a-vector-operation) |
| revision differences | [Byte order, revisions, errata and wiring](#byte-order-revisions-errata-and-wiring) |
| software expectations | [Behaviour notes](#behaviour-notes) |
| pixel formats and arithmetic | Not applicable: the unit carries packets and never interprets pixel data |
| algorithms | Not applicable: no hash or CRC at register level; the routing tables are plain lookup tables ([Added from the public header](#added-from-the-public-header)) |
| errata and driver workarounds | [Byte order, revisions, errata and wiring](#byte-order-revisions-errata-and-wiring) |
| board wiring | [Byte order, revisions, errata and wiring](#byte-order-revisions-errata-and-wiring) |

Checklist: complete

## What stays open

- The access type and reset value of every register in this interface. The public header gives
  neither, and the census reads only some of them.
- The meaning of the vector source field and of the congestion field, and the entry width of the
  routing tables.
- What the Hub itself returns when nothing answers a vector operation (the software side, a timeout after retries,
  is above). This is the central question for a single-node machine that software still launches vector operations
  on. It needs a read on hardware or a hardware document.
- The behaviour of the link on reset, warm reset and forced width, and the timing of each. None of it
  is imported here.
- Whether a Hub with no cabled peer reports its link as down for the reason the header names. No
  register read from such a machine is held.

## Left out

Facts in this area that rest on the vendor's own kernel and PROM source, on firmware disassembly
that this repository does not hold, or on behaviour chosen for a software reconstruction rather than
observed on hardware, are not imported. Among them are the reset and access values in the vendor's
register table, the vector-operation sequences and their counts, the link-reset sequence and its
timing (the vector sequence is now in "How software launches a vector operation"), the no-peer down reason, the
power-fail workaround that switches link width, and the interrupt that the error bit raises. Each needs a binary read in this repository, or a hardware
capture, before it can be imported.
