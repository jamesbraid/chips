# Hub network interface

The Hub network interface is the port onto CrayLink, the fabric that joins nodes. Its registers sit
in the Hub register space from `0x600000` to `0x638180`: the port parameters and port error registers
at `0x608000`, and the routing tables at `0x638000`. The register list, the census reach and the
reset-value status are in [devices/hub/registers.md](../hub/registers.md). The field layouts added here are in
[devices/hub_ni/registers-extra.md](registers-extra.md), built from
[devices/hub_ni/registers-extra.toml](registers-extra.toml).

## From the public header

The field layouts, enumerations, the offsets the census does not reach, and the software default
constants come from the public Linux SN0 Hub network interface header (arch/mips/include/asm/sn/sn0/hubni.h). The header
gives names, masks and shifts. It gives no access types and no reset values. Where the IRIX register table states a
register's access or reset, the register is graded established and `registers-extra.toml` carries the table's value
(see [Firmware and driver evidence](#firmware-and-driver-evidence-for-the-network-interface-established-unless-stated));
a register the table does not list keeps an assumed access, graded inferred, and no reset. The header's default constants
are graded inferred as values software writes. No reset here is a hardware read.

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
  34 and queue overflow at 33. Five error counts follow: credit timeout at 31:28, tail timeout at
  27:24, retry at 23:16, check-bit errors at 15:8 and sequence-number errors at 7:0. Bit 32 is outside
  the header's error mask and has no name. The header gives the sequence counter a maximum of 0xff; the retry and
  check-bit counters are also eight bits and the two timeout counts four.
- **Ageing controls.** Virtual channel at 11:10 with three named values (A, B and any), a two-bit
  congestion field at 9:8 that the header gives no values for, and an eight-bit age at 7:0. The
  census names the CPU 0 and CPU 1 memory controls. The header also names the CPU PIO controls, the
  block-transfer engine controls and the I/O memory and PIO controls, which this unit adds at their
  header offsets.
- **Routing tables.** The header gives 32 meta entries and 16 local entries, each eight bytes apart.
  The census names entry 0 of each. The header's exit-port mask is four bits (`0xf`) and it names no other field, so entries 1 to 31 and 1 to 15 are added as arrays of
  64-bit registers whose one field is the exit port.
- **Other offsets the census does not reach.** The return vector, the PIO protection bits and their
  override register, and the port parameters register are added at their header offsets. The override
  register's unlock value is not in the header and is not imported.

## How software launches a vector operation

Also searched as: vector PIO, vector read, vector write, vector exchange, null route, zero-hop vector, vector timeout,
`NI_VECTOR_PARMS`, `NI_VECTOR_STATUS`, `NET_ERROR_TIMEOUT`.

The IRIX kernel and the IP27 PROM use the same three routines (read, write and exchange; established, IRIX source).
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
7. **Judge the reply.** Overrun (bit 62) is an error: a write counts it as an attempt and retries (a later matching reply still returns -2), while a read or exchange returns -2 at once (established, `vector_write_node`, `vector_read_node` and `vector_exch_node` in [the Hub page](../hub/README.md)). The response type in bits 2:0 must be the operation's own type:
   4 (address error), 5 (command error) and 6 (protection error) become the matching software errors; anything
   else (including 2 and 7) is a reply error. The echoed identifier, write id and address (31:3) must match what was
   launched, else reply error. Only then is `NI_VECTOR_READ_DATA` read as the result.

Software error codes: 0 none, -1 hardware (stale valid), -2 overrun, -3 reply mismatch, -4 address error, -5 command
error, -6 protection error, -7 timeout (retries exhausted), -8 invalid vector or path, -9 router lock timeout.
`NET_VEC_NULL` is route 0; the PROM treats a zero-length route as "no hops, no router programming needed".

What the target does with each operation: a read returns the register and a write stores the datum. An exchange is
described in the PROM's own vector code as storing the datum only if the register currently holds zero and returning the old value either way
(established; the one use is the router lock on scratch register 1, which works with an unconditional swap too, so the
conditional rule rests on that description alone; see [the Router register map](../router_origin2000/register-map.md)).

**What a vector to a null route with the link down returns on real hardware** is not stated by any source. The software
contract is that the status register never shows valid, the operation times out after the retries and the routine
returns -7 (so about 8 x 128 reads for a read, plus the delays). An address, command or protection reply (types 4 to 6)
is what the hardware would send if something answered with an error; whether a Hub with its link down synthesises one
for an unroutable vector is **unknown**. Settled by launching a read with route 0 on a single-node Origin 200 with the
link down and reading `NI_VECTOR_STATUS` at once.

## Link diagnostics in the PROM

Established from the PROM 6.156 disassembly (addresses below are in that image); the routine and command names are strings in it.

- **At discovery** (`hub_link_vector_diag`, `0x1fc2216c`, run for each Hub found, unless diagnostics are off): vector-reads the far Hub's `NI_PORT_ERROR` (`0x608008`); 32 times vector-reads its scratch registers 0 and 1 (`0x600100`, `0x600108`) and vector-writes all ones to its `NI_IO_PROTECT` (`0x600400`); reads the far and near port errors again. A check-bit count (15:8) that rose by more than 5 marks the link bad. It does not set diagnostic bit 0.
- **`hubsde` command** (`0x1fc2df2c`), peer Hub attached: does a clearing read of the peer's port error (`0x608088`), flips its own `NI_DIAG_PARMS` bit 0, vector-writes all ones to the peer's `NI_IO_PROTECT`, and passes if a second clearing read shows a nonzero check-bit (15:8) or sequence-number (7:0) count.
- **`rtrsde` command** (`0x1fc2dae8`), peer Hub attached: vector-reads the peer's `NI_DIAG_PARMS`, vector-writes it back with bit 0 flipped, vector-reads it again, and passes if the local `NI_PORT_ERROR` shows either count. So software expects a Hub with the bit set to corrupt its replies as well as its writes.

That bit 0 corrupts what the Hub transmits, counted by the receiver, is inferred from these pass conditions. Unknown: whether a read request (no data) is also corrupted, and what the bit does on the Hub's own receive side; a two-node capture with the bit set and each operation in turn would settle it.

## Open conflicts inside the public header

These are recorded in the unit rather than resolved.

- **Null-packet timeout.** The header gives this field a shift of 10 and a mask of six bits at bit 16.
  The shift and the software default put it at 15:10, which is the position used here, graded inferred. The vendor table's reset `0x1bf0` is `6 << 10` plus the burst `0x3f0`, so the table also puts the field at bit 10 (established). The IP27 PROM 6.156 does reach `NI_PORT_PARMS` (established, disassembly): it stores `0x7f0` when the status revision code is 2 and `0x1bf0` otherwise (`0x1fc5712c`), and its router test rewrites only the burst field, bits 9:0 (`0x1fc4fa48`, `0x1fc4fb48`). Neither value nor mask shows where the timeout field ends, so the width against the header's bit-16 mask stays unknown; a Hub document would settle it. The header also carries two software default words for this register, `0x1bf0` and `0x7f0` (null-packet timeout 1, for Hub 2.0), by Hub revision; they are values software writes, not resets, and the table's reset is `0x1bf0`.
- **Vector parameters, access identifier.** The header's mask covers 49:40. Another source places the
  top bit at 50. This unit follows the header. The three identifiers the 6.5.30 kernel writes (123, 456 and 789) all fit in ten bits, and its reply check masks the status identifier with `0x3ff`, so shipped software never uses bit 50 of either word (established, `vector_write_node`, `vector_read_node` and `vector_exch_node` in [the Hub page](../hub/README.md)); it cannot tell 49:40 from 50:40.
- **Vector status, source field.** The header's mask covers 60:51. Another source gives it one more
  bit. This unit follows the header. None of the three vector routines examines the source field (they check the identifier, the write id and the address only), so the held kernel cannot tell 60:51 from 61:51; a Hub document or a captured reply with a nonzero source would.
- **Timeout nibbles of the port error.** The shipped IRIX decode text reads bits 27:24 as one tail-timeout flag per virtual channel
  (0 to 3) and bits 31:28 as one credit-timeout flag per virtual channel; the public header names them as four-bit counts. Position and width
  agree, the meaning does not. Unknown: whether each nibble is a count or four flags; a Hub specification, or a link forced into credit timeout
  with the register read at once, would settle it.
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
  register as fatal and expects it to raise this interrupt if left set. Rating: established.
- **Vector operations.** The sequence IRIX and the PROM use is under
  [How software launches a vector operation](#how-software-launches-a-vector-operation), including the retry counts and
  the software error codes.
- **Reset.** The header and the vendor table give the error registers no reset value; what the hardware holds at reset is unknown.
  Unknown: link reset, warm reset and forced eight-bit mode, and which registers survive a link reset; settled by a Hub
  specification or a capture of a link reset on hardware.
- **DMA.** The unit is not a DMA engine; it carries coherent remote traffic, including DMA requests that entered through
  another node's I/O path. The ageing registers describe how requester classes are prioritised when a fabric is present.

## Byte order, revisions, errata and wiring

- Byte order: registers are 64 bits wide and accessed whole; no byte-order behaviour is stated. Unknown for narrower
  accesses; would be settled by a Hub specification.
- Revisions and errata: the kernel's power-fail workaround switches the link width (see [Forced eight-bit mode](#firmware-and-driver-evidence-for-the-network-interface-established-unless-stated)); no other
  erratum is known. Unknown whether the unit differs between Hub revisions; would be settled by a Hub revision guide.
- Board wiring: the port is the Hub's CrayLink connector, to a router or to a peer Hub directly on an Origin 200 pair;
  see the router pages ([router](../router/README.md)).

## Firmware and driver evidence for the network interface (established unless stated)

Read from IRIX 6.5.7 register tables, PROM 6.156 and the 6.5.30 kernel disassembly. None of it is a register read from a
machine.

**Access and reset, as the IRIX register table states them.** The status register's bits 18 (more nodes), 17 (region
size) and 16:8 (node number) are read-write because firmware assigns them; bits 30:28 are read-only; chip revision 7:4 and
identity 3:0 are read-only. Reset: bit 18 = 0 (M mode), bit 17 = 1 (fine), node 0, revision 2, identity 0, bits 30:28 = 0
(`0x20020`). Bits 30:28 are link state the hardware reports, so the table's 0 there is not a state the register holds; the
Behaviour notes infer bit 28 set on a Hub with no peer.
Protection configuration (`0x600010`, one bit, reset 1, bit 0 permits reset) is read-write. The register file records them read-write: the table says so, and the PROM writes bits 17 and 16:8 of status and writes the protection register. Vector
parameters (`0x600200`, 51 bits), vector (`0x600208`), vector write data (`0x600210`) and return vector (`0x600308`) are
read-write with undefined reset; vector status (`0x600300`) is readable, valid and overrun reset 0, with its clearing alias
`0x600380` reading and clearing (same fields as the plain register is inferred, since the table gives the alias one
undivided read-clear field). Port error (`0x608008`, 38 bits) is read-write with undefined reset; alias `0x608088` clears
on read. The register file records vector parameters and port error read-write as the table states (the census saw only writes and reads).
Unknown: whether a write to port error (`0x608008`) clears bits or is ignored; the table says read-write and the clearing alias is the read-clear path. The PROM zeroes the return
vector and a diagnostic command writes a recognisable value before launch, which supports software access but not a reset
value or an automatic-update rule.

**Revision codes.** Code 0 = Hub 0.0, 1 = 1.0, 2 = 2.0, 3 = 2.1, 4 = 2.2, 5 = 2.3, 6 = 2.4 (Linux `hub.h`, IRIX hinv
routine); the table's reset is code 2. Consumers gate differently: the IRIX hardware inventory reads the klconfig
revision and warns below code 3 and, with more than 32 processors configured, requires code 5 or later; the graphics
attach routine reads the register on the master node and declines the head below code 4 while its printed warning names
Hub 2.3 (code 5). IRIX with IMPACT graphics on code 3 printed "requires its master node to have a hub chip of version 2.3 or
better". The closing text, "hub chip of version 2.3 or better.", is in the 6.5.22 `mgras.a` and the 6.5.30 IP27 kernel (bounded string lookup in the IRIX binaries); the leading words and the compare immediate were not re-derived. Observed revisions in
public captures (not re-opened): an Origin 200 without graphics reports "ASIC HUB Rev 3" (2001 Linux boot); an Origin 200
with KONA/IR2 reports Rev 5 on both nodes (two installs); Onyx2 with InfiniteReality3 reports Rev 5 on both boards
(summarised fetch, lower confidence); an Origin 2000 deskside reports Rev 5; a two-node Origin 2200 reports "HUB Revision
5" (2015-04-17 `hinv -vm`); an Origin 200 GIGAchannel with two 270 MHz R12000 reports "Revision 5 Speed 90.00 Mhz"
(comp.sys.sgi.marketplace, 4 Aug 2005). Revision tracks processor speed in these captures (225 and 270 MHz systems report
5, 180 MHz systems report 3); no capture shows code 4.

**Protection override and parameters.** The override at `0x600408` is write-only with no reset and a special action: writing
the eight ASCII characters `SGIrules` (`0x5347_4972_756c_6573`) unlocks protection; the programmed-access protection
register (`0x600400`) is 64 bits, reset all ones, one bit per region. The same password appears in the processor and I/O
interfaces (the table is the only source for the network-interface copy). Diagnostic parameters (`0x600110`): bit 18
port-timeout reset has no defined reset state, bit 12 forces eight-bit mode at the next link reset (it does not change a
running link), bit 6 disables the port, bit 0 sends deliberate data errors, other bits reset 0. What bit 0 reaches is described under [Link diagnostics in the PROM](#link-diagnostics-in-the-prom). Global parameters (58 bits):
max retry 57:48 resets `0x3ff`, tail-timeout wrap 47:32 resets `0xfffe`, credit timeout 19:16 and tail timeout 7:4 reset `0xf`.
Port parameters (16 bits): null-packet timeout 15:10 resets 6, max burst 9:0 resets `0x3f0`.

**Routing tables.** 32 meta entries (`0x638000 + 8n`) and 16 local entries (`0x638100 + 8n`), four bits each (published PROM
manual 108-0170-001 printed p. 4-20), hold the relative turn at the attached router toward a region. The header also defines `NI_BASE_TABLES` (0x630000) but places the two tables at 0x638000 and 0x638100 directly. Selection for
supported programmed routes (independently reviewed IRIX firmware reading): compare destination node bits 8:4 with the
issuing Hub's programmed node bits 8:4; equal selects the local table indexed by destination bits 3:0, different selects the
meta table indexed by destination bits 8:4. M-mode fabric limits destinations to 0 to 255. The nibble is relative to the
physical ingress port, so zero means "the ingress port", not a terminator or missing-route marker. No Hub force-local
control is established.

**Vector operations never reach the local Hub (established, PROM manual printed p. 6-2).** A vector is a string of router exit
ports; vector `0x0` accesses the device directly connected to the local Hub (a router, or the peer Hub on a Hub-to-Hub
Origin 200). There is no route meaning "myself"; local registers are reached by direct PIO. On a peerless Origin 200 every
vector operation addresses a device that does not exist. Vector routing exists because after reset no node has a number and
every node believes it is node zero. Observed on the emulator only (guest behaviour, not hardware): stock PROM 6.156 issues
no vector operations with the link down; IRIX 6.5.30 issues five in one burst when its fail-soft daemon starts (a status
read, a diagnostic-parameters read, that pair again, then a diagnostic-parameters write, all on the null route) and
survives all five failing.

Unknown: what real hardware answers to an unanswerable vector launch. Candidate A is an address-error response, which claims
a receiver judged the request. Candidate B, better supported, is no response: error types 4 to 6 are verdicts only a
receiver can render, the valid bit resets 0 and never sets, the guest's launch loop times out (about 1 ms in IRIX, and every
caller tolerates failure) and no real-hardware transcript held shows the hardware-error dump's vector-status line. The
request side carries read, write or exchange (two-bit operation field). The router-response source field encoding is
unresolved (the IRIX header calls the field the target, bits 60:51). Would be settled by a Hub ASIC document or by running the PROM's vector-read command on a real peerless
Origin 200 (a timeout confirms B).

**A vector that runs past a peer Hub.** On a Hub-to-Hub link (a two-module Origin 200) a nonzero route needs a router to carry it beyond the peer, and the link has none, so the peer receives a request it cannot forward. Unknown what the peer answers. An address-error reply (type 4) is the candidate the header names for a request judged and refused; no reply at all is the other. If the reply comes, what its source field holds (the peer's node number, or nothing) is unknown with the field's meaning. A vector read with route 1 launched from one Hub of a two-module Origin 200, reading `NI_VECTOR_STATUS` at once, would settle both.

**Peerless link-down evidence.** The PROM writes protection to 1 at network-interface initialisation, briefly writes all
ones except bit 0 during node bring-up and then 1 again, and stores `0x2_0000` to the status register (zeroing the
read-only bits 30:28, so unchanged). Discovery polls link-up for one second and then prints "Local hub NUMAlink is down."
A separate routine decodes status bit 28 into "LLP Link never came out of reset" (1) and "LLP Link failed after reset" (0). The
2017 linux-mips capture's "Port status: NF" is the partition-fence flag, not the link reason. Contract of bit 28: reset
sets it, link up clears it, it stays clear until the next reset, so a link that comes up and then drops reads 0; a Hub with no
peer reads link-up 0, reason 1 after reset (established for the code paths, inferred for the register value). Unknown: reading
`0x600000` on a real peerless Origin 200 or one-node Origin 2000 would settle bit 28 (1 confirms).

**Port reset writes.** Bit 7 warm reset, bit 1 link reset and bit 0 reset-entire-Hub are write-only in the table; nothing is
stored and a read is unspecified. Linux reboot writes bits 7 and 0 together (`0x81`); OpenBSD writes bits 1 and 0 (`0x3`)
to every other node and then to its own after writing 1 to the protection register; the vendor firmware writes `0x81` on every
ordinary power-on path before printing anything, so the write resets regardless of the companion bit and without protection
having been armed. Every IRIX, PROM and standalone-monitor reset path writes bits 7 and 0 together and none writes bit 7 alone
(unknown). A Hub receiving a warm reset resets its node as if from the module controller; the PROM always performs a second
Hub reset because propagation beyond a module was unreliable; a Hub with protection bit 0 clear does not reset on an incoming
reset, and IRIX reading protection zero with a downed link prints "link reset due to other partition reset". Bits 7 and 0
reset every node reachable without crossing a fence; the partition tear-down command writes each node in turn because fences
stop it at partition boundaries; IRIX uses it as the fallback when the module controller's system reset fails (established for
the encoding and who writes what, effects inferred). Unknown: whether bit 0 resets only this Hub's node or the whole machine (OpenBSD's write order, other nodes first and itself last with bits 1 and 0, reads as this Hub only: inferred); a two-node capture of a bit 0 write without bit 7 would settle it.

**Link reset (bit 1).** The link layer re-runs its reset handshake with the peer (Spider router paper: peers negotiate
width at reset, starting narrow to the widest shared width, established; that a software reset re-runs it is inferred). Node
number, region and addressing mode, protection, routing tables, vector registers, diagnostic and port parameters are inferred to survive
(IRIX keeps running across it; no source states it register by register, so which registers survive is unknown, as above). While resetting: link-up 0, down-reason 1; afterwards link-up 1, reason 0, bit 30 reads the
negotiated width; with no peer answer the link stays down with reason 1. Port error bit 37 sets on this Hub and on the peer;
firmware clears it on the sender, the kernel clears it on every node's Hub in its handler, and the PROM notes it may read set
after a system reset (inferred). A read of `0x608088` returns and clears the register; while the reset runs bit 37 reads set
again, afterwards one clearing read leaves it clear; a plain read of `0x608008` does not clear. IRIX counts bit 37 among fatal
port errors and the kernel's bus-error and processor-interface error paths panic on it; that the network-interface error
interrupt (second pending bank bit 62) is asserted while a fatal bit is set and drops on the clearing read is inferred. The
kernel budgets up to 1250 us worst case and normally reads the result 100 us after the write; silicon duration and in-flight
traffic behaviour are unknown (software quiesces first). Unknown: which end latches bit 37, whether a peerless Hub does, and
whether the pending line is level or latched; would be settled by the Hub specification or a two-node capture.

**Forced eight-bit mode.** Diagnostic bit 12 is read-write, reset 0; writing it stores it and does not change the running
link; at the next link reset the Hub offers only eight-bit width. With it clear on both ends the link comes up sixteen wide;
forcing one end suffices. Status bit 30 reads the negotiated width at the last reset on both ends (0 on a Hub with no peer).
The bit survives link reset (IRIX reads it back by vector to decide the current mode). Origin 200 two-module power-fail
workaround: IRIX sets 16-bit at boot and 8-bit on the power-off path or when the module controller reports power-down; one
processor per module sets bit 12 on the peer Hub by vector read-modify-write, sets it in its own Hub, waits 100 us and writes
2 to its own port reset, and every processor that took the power-fail interrupt reads `0x608088` until bit 37 clears (unbounded
in IRIX 6.5.7 and 6.5.30; 6.5.30 unrolls six reads then loops). The PROM runs the same workaround only on a partitioned
system: sets bit 12 in its own Hub only, writes 2, waits 100 us and does one clearing read; its local link diagnostic then does
one clearing read, 32 vector reads and a plain read of `0x608008` and fails the link only if the check-bit error count (bits
15:8) exceeds 5, returning early if link-up is clear. IRIX's error handler writes 2 to port reset before panicking so routers
stay reachable; on a two-module Origin 200 the processor powering off, if alone on its node, leaves bit 37 set (inferred).

**Address mode.** M mode gives 4 GB per node with the node field at address bits 39:32; N mode gives 2 GB with the node
number one bit lower (established; OpenBSD tests bit 18 at `0x600000` to set its mode flag, Linux masks 16:8 for its
node number). The Hub register window is reached position-independently (crosstalk I/O base with node field zero plus
`0x0100_0000`, widget 1's small window on node zero) or node-explicitly (the named node's I/O base plus `0x0180_0000`).

Unknown: the node numbers firmware assigns in a two-module Origin 2000 pairing. One witnessed two-module Onyx2 gave module 1
slots 1 to 4 numbers 0 to 3 and module 2 slots 1 to 4 numbers 4 to 7; the number is firmware-programmed, so cabling or
discovery could change it. Would be settled by stock-PROM discovery on a multi-module build.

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
| algorithms | Not applicable: no hash or CRC at register level; the routing tables are plain lookup tables ([Added from the public header](#from-the-public-header)) |
| errata and driver workarounds | [Byte order, revisions, errata and wiring](#byte-order-revisions-errata-and-wiring) |
| board wiring | [Byte order, revisions, errata and wiring](#byte-order-revisions-errata-and-wiring) |

Checklist: complete

## What stays open

- The access type and reset value of every register in this interface, other than the IRIX register table's values given above
  (single-sourced, no measurement).
- The meaning of the vector source field and of the congestion field.
- What the Hub itself returns when nothing answers a vector operation; see the unknown above. It needs a read on a real
  peerless Origin 200 or a Hub document.
- Link reset timing, which end latches port-error bit 37, whether a peerless Hub latches it and whether the pending
  line is a level; see the link-reset paragraph above.
- Whether a Hub with no cabled peer reports its link as down for the reason the header names (bit 28 one); no register read
  from such a machine is held.

## Further facts from the network-interface datasheet

- **Request and reply queues (established, Theory of Operations 007-3439-002 Figure 3-2, printed pp. 78 to 79).** The unit converts
  Hub requests and replies to and from the CrayLink message format. Input and output FIFOs keep request and reply traffic in separate
  logical queues like the other three Hub interfaces, and the separation must hold across a direct Hub link or a Router fabric, so a
  blocked request cannot take the path its reply needs. Router placement is a property of the machine topology, not of this register block.
  A published two-module Origin 200 joins the two Hubs directly by CrayLink (Origin200 Owner's Guide 007-3708-002, Figure 1-4, printed
  p. 6; established).
- **Register reach.** A processor reaches this window either position-independently (crosstalk I/O base with node field zero plus
  `0x0100_0000`, which names whichever Hub the reader is attached to) or node-explicitly (the node's I/O base plus `0x0180_0000`).
  Every register is 64 bits.
- **Status register readers.** Linux reads `0x600000` in C and assembly to learn its node number before anything is node-relative; OpenBSD
  reads it to set its M/N mode flag and prints the mode in an early banner line. A wrong bit 18 changes node-window size (4 GB in M mode,
  2 GB in N mode) and node-number position in every physical address (established).
- **Revision field and KLCONFIG.** The firmware places this field's value in the Hub component revision of KLCONFIG. A stock-PROM
  comparison on an Origin 200 showed the KLCONFIG revision changing when only bits 7:4 changed and staying put when the widget identification
  revision changed (established). IRIX 6.5.30's `hinv` reads the KLCONFIG revision, not the register, and warns below code 3; it requires
  code 5 only when more than 32 processors are configured (the retained 6.5.5 and 6.5.7 source has the same two comparisons).
  `mgras_attach` is a separate consumer that reads the register directly on the master node.
- **Vector status field widths.** The IRIX register table gives the status source and access-identifier fields as 61:51 and 50:40, and the
  vector parameters' access identifier as 50:40; the Linux header's masks cover 60:51 and 49:40 in both. The extra bit has read zero in every
  vector operation traced on the model, so the difference changes no observed value. Access types for the vector registers match what the 6.5.30 kernel does: it stores `0x600200`, `0x600208` and `0x600210` (write), stores a poison value to `0x600310` and reads it back (read-write), and reads `0x600300` and `0x600380` (read); the PROM also loads and stores `NI_PORT_PARMS` (see the null-packet timeout under [Open conflicts](#open-conflicts-inside-the-public-header)).
- **Ageing registers.** Eight registers at `0x600500` to `0x600538`, 12 bits each (virtual channel 11:10, congestion control 9:8, age 7:0),
  one pair per requester class (each processor, the block-transfer engine, the I/O interface), with separate memory and programmed-access
  entries (inferred from the header's names).
- **Status bit meaning of the port error fields.** Linux's structure for the port error register adds that bit 32 is reserved and every
  other field matches the mask position for position and width for width. OpenBSD's Hub header has no port-error structure and no vector
  registers, so Linux, which derives from the IRIX header, is the only public witness (established).
- **IRIX bus-error path.** `check_ni_errors` runs for every instruction or data bus error and from the processor-interface and I/O
  interface error handlers. With link-up and down-reason both clear and protection nonzero it prints "NI Link went down" and the caller panics
  "Fatal Craylink error"; with protection zero it treats the state as another partition's reset and continues (established from disassembly of
  IRIX 6.5.30). A peerless Hub that reported reason zero would therefore panic IRIX on its first bus error, which the one-node
  Origin 200 and Origin 2000 reach through their empty-slot probes (inferred from the register rule above).
- **Chip revision reset.** The IRIX register table's reset for bits 7:4 is 2 (Hub 2.0); fielded Hubs report 3 and 5 as listed above.

## Cold read

Last read at 2968f71f4f19 on 2026-12-24: 3 gaps fixed, 14 hardware-only, 17 model approximations listed below.

- Vector to a route nothing answers: the model leaves the status untouched, so the poll times out; the page leaves the hardware answer unknown.
- Vector past a Hub-to-Hub peer: the model answers address error (type 4), one of the page's two candidates; the page leaves it unknown.
- Peerless link reset: the model latches port error bit 37 on the one Hub; the page leaves whether a peerless Hub latches it unknown.
- Link reset: completes at the write with no duration; the page leaves the duration unknown.
- Port error: writing ones clears the bits; the page leaves whether writes clear unknown.
- Clearing alias `0x600380`: a read returns 0 and clears; the page does not say what the read returns.
- Vector status `0x600300`: a write of zero clears the status; the IRIX register table marks its fields read-write, and the page states no write effect.
- Port reset bit 0: restarts the whole machine; the page leaves whether it reaches beyond one node unknown.
- Port reset bit 7 alone: logged, no effect; the page leaves it unknown.
- Diagnostic bit 0: acts only on a vector write sent to a Router, counting in its check-bit field (15:8), never the sequence field (7:0); a direct Hub-to-Hub link counts nothing, so there the PROM's `hubsde` and `rtrsde` commands would fail, and the bit never corrupts a reply.
- Diagnostic bit 6 (port disable): stored, not acted on; the header names it a port disable.
- Protection and I/O protection: stored, never enforced; an incoming warm reset is not modelled, so protection bit 0 does not gate a reset.
- Vector overrun (bit 62): never set; the page's software path tests it.
- Network-interface error interrupt (bank 1 bit 62): never fires; the page rates the interrupt established.
- N mode: bit 18 is stored, but the address map stays in M mode; the page describes N-mode windows as established.
- Revision: power-on code is 3 by default and 5 on the gigachannel, Origin 2000 and Onyx2 products; the table's reset of 2 is never used. The page lists an Origin 200 with KONA/IR2 at 5 on both nodes, which the Origin 200 model does not reproduce unless it is the gigachannel.
- Status reset: sets bit 28 (reason) on every Hub until its link comes up, following the page's inference; the register table gives bits 30:28 as 0 at reset.
