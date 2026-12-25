# Router behaviour: reset, routing, errors, fences and bring-up

What the Router (the SN0 and SN1 network router) does, as the shipped IP27 PROM and IRIX 6.5.7 and 6.5.30 kernels drive it.
Register offsets and the census are in [README.md](README.md). Rating: every item is established read from
IRIX source, the IP27 PROM or the kernel binaries unless a published source is named; none is a hardware measurement.
The reading is of the IP27 (Origin 2000) router; the IP35 kernel uses the same register names for the Origin 3000 router,
so transfer to that chip is inferred, not established.

## Reset state

For the IP27 router, the IRIX register library (the PROM's router register description, compiled identically into the
crash analyser; established as what that description states, and established, not a hardware measurement)
lists a default for every field. For the IP35 router no held source states any reset value: unknown. The IP27 defaults: identity 1, revision 1 (production Routers read 2, [register map](../router_origin2000/register-map.md#register-map)), chip outputs 1, every link-state bit clear, no local
errors, LEDs off, every reset permit set (protection configuration bits 5:0 and every port's reset mask all ones), meta
identifier 0 and not valid, force-local clear, partition 0, global parameters at their table values with bypass enabled,
diagnostic parameters 0, both scratch registers 0, every port's parameters at null-timeout 6 and maximum burst `0x3f0`,
error and histogram registers 0, self-test ready 0, one-wire dividers at 49 with done set. The routing tables hold
undefined values. The PROM's discovery relies on both scratch registers being zero after a reset and on the tables being
unprogrammed (established, from the PROM's own precondition list). The register table's age wrap reset (`0x0a`) and tail-timeout wrap reset (`0xffe`) differ from what the PROM
and kernel later write (below). The port-reset register has three scopes: bits 1 to 6 reset one link engine, bit 0 the
local administration block, bit 7 a warm whole-chip reset; no register-retention table exists in any held source. Settled
by a Router register document or a read of the registers on an idle router before firmware writes.

## Link state

Each port comes up when its peer does: link-working sets, reset-failed stays clear, and eight-bit mode reflects the width
negotiated at the port's last link reset ([port link reset and forced eight-bit mode](../router_origin2000/register-map.md#port-link-reset-and-forced-eight-bit-mode)). The kernel reads reset-failed set as a port that never came out of reset and both
bits clear as a port that came up and then dropped; which an unconnected port reports is not fixed by any source. Every
reader of a Router's status register learns the arrival port from bits 48:46, which the chip fills per request; the PROM
uses that field to learn the topology and to pick the per-port error register of the link it just crossed. A port shuts
down after the retry limit is exceeded (the Galles paper) and its link-working bit clears; software sees this only by
polling, and the kernel polls every router every 2 seconds. Nothing read raises an interrupt from a Router to a Hub.

## Errors and counters

- Status bits 27:24 are the administration block's own errors (single-bit error, stuck, bad direction, tail error),
  write-one-to-clear. The kernel prints them when dumping Router state; nothing acts on them. Which inputs trigger bad
  direction (a direction of 0 in a data message, above 6, a fenced or down port) is unknown; a Router register document would
  settle it.
- Each port's status/error register and its clearing alias are one register at two addresses. The plain address inspects
  (write-one-to-clear in the register table); a read of the alias inspects and clears. The PROM's diagnostic path also
  writes zero to the alias, expecting it to clear the counters. That zero write is established for the alias only;
  it does not show that nonzero writes store at either address or that zero clears the plain register.
- The kernel's periodic poll reads each port's histogram and clearing alias every 2 seconds.

## Reset fences

Two registers implement a fence, programmed together under the router lock. The protection configuration's bits 5:0 are
chip-level permits: bit p-1 clear means a reset arriving on port p does not reset this chip. Each port n's reset mask bits
5:0 control propagation of a reset between port p and port n. For a router in the booting partition the PROM computes the
set F of fenced ports (unconnected, peer in another partition, or toward a MetaRouter that need not pass resets), clears the
permit bits of F and the bits of F in every port's reset mask, then sets the bits for the other ports. A MetaRouter attached
to the partition gets all six permits cleared. The kernel, after each router comes up, clears the permit bit of every down
port and every down port's bit in every up port's mask. The direction of the per-port mask is not fixed by the code: either
"a reset arriving on p is forwarded out n" or the reverse; the first reading is the working reading. A real partition reset
would settle it.

## Routing-table entries and lookup

A table direction is a turn count relative to the port the message enters on, not an absolute exit port. The PROM computes
every entry as (exit port minus entry port) modulo 6, a value 0 to 5, and the chip resolves direction d received on port e to
exit port e+d, wrapping from 6 to 1. While forwarding, router R looks up the direction the next chip will use: it picks the
local table if the destination's meta bits (node number bits 8:4) equal R's meta identifier or R's force-local bit is set,
else the meta table, indexes it by the local bits (3:0) or the meta bits, and takes the 4-bit field for exit port x as the
next chip's turn count, which replaces d in the outgoing header. Firmware initialises entries to `0xffffff` and builds
fields only where a later router needs a direction, so a one-router path ends successfully with the selected entry still
`0xffffff`. Values 6 to 15 consumed at a router are unsupported and the chip's response to them is unknown, as is the
meaning of the meta-identifier-valid bit when clear. One PROM routine that clears tables writes an 18-bit pattern and has
no caller; table fields are 4 bits wide everywhere on the boot path. The bit split above is the IP27 router's (32 meta
entries, 16 local). The IP35 PROM indexes its 16-entry global table (inferred to be the header's meta table) by node number
>> 7 and its 128-entry local table by the low seven bits ([routing tables](README.md#routing-tables-and-remote-reset-mask-public-header-only)).

## Parameters

The PROM's table distribution rewrites the age wrap to `0x20` on every router, except on a system of more than 64 Hubs,
where it writes age wrap `0xfe`, tail-timeout wrap `0xafe` and bypass disabled. The kernel then sets age wrap `0x20`, tail-timeout wrap `0xafe` and
enables bypass unless a MetaRouter is present or a tunable disables it. Diagnostic-parameter send-data-error bits are
toggled only by the PROM's heavy-mode and manufacturing diagnostics to inject one LLP error. Force-eight-bit bits 17:12 and
the port resets are used together by the PROM's power-fail workaround on partitioned systems and by IRIX at boot and
power-off.

## Bring-up as the PROM performs it

The PROM touches a router only through vector operations launched from a Hub (write id 0; access ids 456 read, 123
write, 789 exchange; 128 status polls per attempt; 8 retries, 4 for an exchange; an address, command or protection error
reply fails at once). The boot path per Hub:

1. If the system is partitioned, run the power-fail link-mode workaround (set force-eight-bit on ports 1 to 3 of the first
   two routers, then write the port-reset register with bits 3:1). Then a link check of 32 vector reads of address 0 at
   vector 0, failing if any read fails or the Hub's check-bit count exceeds 5.
2. Discovery: wait up to 1 s for the local Hub's link-up bit (else report one Hub and no routers); read address 0 at vector
   0 (bits 3:0: 0 a Hub, 1 a router). For each router: read scratch 0 for the NIC (or lock with an exchange into scratch 1,
   read the NIC through the one-wire register, store it, unlock), take the arrival port from status bits 48:46, revision from
   bits 7:4 and MetaRouter flag and slot from bits 11:8, save the six status/error registers, check the link with 64 reads of
   scratch 0 (fail if a check-bit count grew by more than 5), read the protection configuration, mark fenced ports, and
   queue each up port for probing. A path is at most 15 hops: the vector register's sixteen nybbles must end in a zero one, and the PROM refuses to probe further ([register map](../router_origin2000/register-map.md#facts-the-public-sections-lack), from IRIX source).
3. Global master: assign node numbers and meta identifiers, compute shortest paths, then for each router read global
   parameters, set the age wrap, lock, set scratch 0 bits 59:56 and bit 60, set force-local, meta-valid and meta identifier
   in the protection configuration, and write all 16 local and 32 meta entries (24-bit values with `0xf` in unrouted
   fields).
4. Fences are programmed as above, on a partitioned system only. One Hub per router reads the router's identity text through
   the one-wire register into KLCONFIG.
5. IRIX afterwards, per router: read status and global parameters, set age wrap, tail-timeout wrap and bypass, set
   histogram select 1 and zero the histogram, program fences from the up-port set, read the NIC, then every 2 seconds read
   each port's histogram and clearing alias and write the LEDs through the status register.

## Revision, byte order and wiring

- Revisions: the status register's bits 7:4 carry the revision (production Origin 2000 Routers read 2); the IP27 router and the IP35 router differ in port count
  (6 against 8) and port-block stride ([README.md](README.md#port-block-addressing-established-per-build-the-two-builds-differ)).
  No other revision difference is known; a Router revision guide would settle it.
- Byte order: registers are 64-bit vector reads and writes; no byte-order behaviour is stated or used.
- Wiring: ports 1 to 6 (IP27) or 1 to 8 (IP35) go to Hubs or other routers by cable; the Star Router carrier has no
  registers, a Null Router appears as a Hub at vector 0 ([router_origin2000](../router_origin2000/README.md#boards) for boards).
