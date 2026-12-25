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
field positions, and a few comments. The headers state no reset value for any register. The IP35 PROM register table does (see [Reset values](#reset-values)). So every field is graded from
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
- What a cabled port reads in status bits 1:0 while its link is down or still training is unknown; only the uncabled
  reading is inferred (see below). Settled by: a read of port status on hardware at a recorded cable and far-end state, or
  a Bedrock specification.

## Virtual channels and link parameters

- Channel control selects a virtual channel for each message class: one, two, nine and vector, for requests and for
  replies (bits 0 to 7), and a send channel select (bit 8). The header gives no encoding beyond the names.
- Channel test exposes the link test logic: a 20-bit seed, an 8-bit mask, a 20-bit data field, valid, check-bit
  error, a three-bit flit field, clear and error-capture bits. The header gives the layout only.
- Port parameters hold the maximum burst (9:0), null timeout (15:10), maximum retry (25:16), data-available select
  (27:26), first-error and squash-error enables (29 and 30) and one virtual-channel error enable per channel (34:31).
  The header names a reset-defaults value for them, `0x7a3ff1bf0` as the header's macro builds it. The header gives no
  source for it, so it is inferred as a header claim. The PROM 6.210 register table lists the same word (see
  [Reset values](#reset-values)); that is established, and neither is a hardware reset read.
- Channel age holds a request injection age (7:0) and a reply injection age (15:8). The header's comment says a higher
  reply age gives replies priority over requests when the network is saturated. That is inferred from the comment.

## Errors and the network interrupt

- Port errors holds eight-bit sequence-number, check-bit and retry counts (7:0, 15:8, 23:16), four-bit tail-timeout
  and FIFO-overflow counts (27:24, 31:28), four-bit external short, long and bad-header counts and internal short and long counts (35:32 to
  51:48), and a link-reset-in bit at 52. The header's comment says the eight-bit counters do not wrap and that bits 52
  to 24 assert the network interface interrupt. The interrupt statement is inferred from the comment. The header does
  not say which processor-interface pending bit, if any, receives it.
- Port header A and port header B hold the captured header of an erroring packet: a valid bit, age, direction,
  destination, command, prexsel and address fields in A, and supplemental, source and address fields in B.
- Port sideband carries eight sideband bits, eight error flags (bad destination, bad prexsel, receive error, bad
  message, squash, sequence-number status, check-bit status and send error) and four active virtual-channel bits. The
  header says it is not cleared on reset. That is inferred from the comment.
- Port error clear has the same layout as port errors. Its comment repeats the port-errors comment, including the
  statement that reads are non-destructive. That conflicts with the register's name. Software reads it to clear: the
  IRIX 6.5.30 kernel's error-reset routine (kernel `.text` `0x177ac`) does a bare load of it with the result unused, and
  the same kernel writes 0 to port errors (`0x680100`) after each read of it. The IRIX 6.5.7 source for the Origin 200
  Hub, where the register has the same role and the header says "clear the error bits", does a bare read in its error
  reset, reads it for the counts, and loops on its link-reset bit until a read shows it clear. Read-to-clear is
  established for the Hub and established for the Bedrock; the hardware behaviour is unknown, and so is
  whether the read or the write to port errors drops the interrupt. Settled by: a Bedrock specification, or a read of
  the register twice on hardware with a latched error.

## Routing tables

- The local table has 128 entries at a stride of eight bytes, starting at `0x681000`. Each is indexed by the 7-bit local
  destination and holds a four-bit next exit port and one low virtual-channel bit.
- The global table at `0x682000` has one entry with the same fields, indexed by the one-bit meta destination.
- The header names both tables and gives no access direction. The unit records them as read-write, from their use as
  lookup tables. What an exit port value selects on the port is not stated anywhere in the header. Settled by: a Bedrock
  specification, or a route-table dump plus packet capture from a cabled pair.

## Reset values

The headers state no reset value for any register, and no read of the port on hardware is recorded, so the hardware reset is unknown. The stock IP35 PROM 6.210 carries a register table with a reset value for each register and programs the port at bring-up (see [Bring-up](#bring-up-and-software-expectations)). `registers.toml` records the table's values as established in the retools sense (the source states them); as a prose rating they are established, and the PROM runs after the hardware's own reset. Settled by: a Bedrock specification, or a read
of each register after PROM hand-off on an Origin 300 with the PROM-written ones excluded.
One reset fact is stated: the port sideband register is not cleared on reset (the header, inferred from a comment).
The PROM table nevertheless lists 0 for sideband, as it does for the other registers; that is the table's initial
value, and the header's statement is the only source on whether a reset clears it.
The QEMU model (sgi-origami d21ddde88792, the Network interface section of `docs/system/mips/sgi/hardware/bedrock.rst`)
resets channel control to `0x100` and port parameters to the table's `0x7a3ff1bf0`, keeps the sideband word and zeroes
every other stored register (port status is computed from the cable on each read). Those zeros are an emulator choice
made for a deterministic start, not a hardware value. The PROM rewrites channel control and port parameters at bring-up
anyway.

## Bring-up and software expectations

Rating for this section: established from disassembly and a trace of the stock IP35 PROM 6.210 on an Origin 300;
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
is under [Errors and the network interrupt](#errors-and-the-network-interrupt). Settled by: a Bedrock specification, or
a read of PI pending 1 bit 62 on hardware before and after the error counts are cleared.

## Timing and ordering

- The poll at the head of discovery is 1 s. The wait-for-peers routine (`0x1fc5f2b8`) is called only by the lead processor
  (`0x1fc60b28`) and calls discovery again on its first iteration (`0x1fc5f3ac`), before it tests the object count (a
  count under 2 then waits 500,000 us, `0x1fc5f500`). So by reading the code a lone node polls discovery for a second time, and two
  nodes whose PROMs start within about 2 s of each other can still see each other (inferred from the disassembly; not
  executed on hardware). The published emulator boot captures show one `Local hub NUMAlink is down` and `Found 1 objects`
  within a few milliseconds; they are model runs, so they neither confirm nor refute the second discovery poll. Settled by: a timed
  console capture of a lone Origin 300 on hardware. A link that comes up later is picked up only by a rediscovery
  pass or the next boot. The manual's advice to reset the L1 if the slave was not discovered fits a link that can miss that
  window (007-4365-002 printed page 38).
- Link training time, and the far end's port status while it is reset, are unknown; would be settled by a hardware
  capture timing port status after power-on, with the peer reset and released.
- Unknown: whether a peer that vanishes mid-run leaves its port down until a link or port reset, or only until the peer
  returns. The architecture guide's sentence above covers a retry limit, not a vanished peer; would be settled by a
  Bedrock specification.

## Byte order, DMA and revisions

- DMA: not a DMA unit. The port carries requests and replies between units and the router; descriptors do not exist at
  this unit.
- Byte order: all registers are 64-bit; no byte-order behaviour is stated or used. Unknown for narrower accesses; would be
  settled by a Bedrock specification.
- Revisions: no difference between Bedrock revisions is known for this unit. Settled by a Bedrock revision guide.

## Errata and driver workarounds

None found: neither the PROM nor the IRIX 6.5.30 kernel's error-check, port-down and error-reset routines (read, see the
PROM section above) carry a workaround aimed at this unit. Other kernel uses of these registers, such as the link-reset
and restart paths beyond what that section lists, were not read in full (route in [What is unknown](#what-is-unknown)).

## Board wiring

The port is the C-brick's NUMAlink connector (`LINK (NI)`, see [interconnect-naming.md](../../references/interconnect-naming.md)).
The cable goes to a router or, on a two-node Origin 300, directly to the peer's port. See the router pages
([router](../router/README.md)) for what sits at the other end. Rating: established from the manuals' port names.

## Port parameters, status and reset as software uses them

Rating: established unless marked.

- The header macro value is `0x7a3ff1bf0` (burst `0x3f0`). The PROM writes `0xffffffffa3ff1990` at `0x1fc6779c`, which
  decodes to burst `0x190`, null timeout 6, retries `0x3ff`, data-available select 0, first error 1, squash 0 and the
  four virtual-channel error enables (bit 31 from the literal, bits 32 to 34 from the sign extension). Bit 28 and bits
  63:35 are undefined and not stored. The burst differs from the header default.
- Port status: OpenBSD reads bit 18 as "more nodes than M mode holds" (`sginode.c` 100-103, `hub.h` 218). It is reserved on
  Bedrock, which uses the local block's region-size field (47:46, N mode value 2); real Origin 300s print "Machine is in
  M mode" (OpenBSD list capture). The Itanium code reads bit 1 as link up and skips statistics when clear
  (`hubcounters.c` 146-149 and 213). The PROM tests only bit 1: `func_1fc34b50` returns `(status >> 1) & 1` and
  `func_1fc343bc` returns `status & 3`. Caller `0x1fc5f91c` prints "LLP Link never came out of reset!" for nonzero and "LLP
  Link failed after reset!" for 0, and is reached only with link-up clear and diagnostic argument 3, which the discovery
  caller at `0x1fc34464` does not pass. IRIX 6.5.30 tests bits 1:0 in its bus-error check.
- An uncabled Tezro PROM prints "Local hub NUMAlink is down", while a Fuel is said to show a PIO bus error with no link
  message; no held console trace contains that, so the remark is unverified (unknown). Inferred from the Tezro text alone: status bits 1:0 read 1 in that state.
- Port reset: OpenBSD writes `0x05` (local plus link reset) to every other node and then its own (`ip27_machdep.c`
  706-729); the Itanium code defines `0x06` (`ip37.c` 42-47). The Origin 200 used bit 0 local, bit 1 link and bit 7
  port, so the meanings moved. For the Bedrock the route is the shipped Bedrock code: the IP35 PROM and the IRIX 6.5.30 IP35 restart path both write `0x6` (port reset, bit 1, and local reset, bit 2; see the PROM section below), which is the encoding the page's bit list uses; OpenBSD's `0x05` sets link reset and local reset by the same bit list. Which of the two the hardware needs for a node restart is unknown; a port-reset trace on a cabled pair would settle it. Both consumers write reset enable (`hubni_next.h` line 143) = 1 before the reset register.
- Port error clear: the header comment and the register name conflict. The consumers read it to clear (Itanium
  `huberror.c` line 89, `hubcounters.c` 146-219; IRIX reads it to "zero the counts" and in its error reset), so
  read-to-clear is established from consumer use, not header text (details under Errors above).
- Origin 200 NI fields moved (`sn0/hubni.h` 74-93): node number 16:8, chip id and revision 3:0 and 7:4, region size 17,
  link-up 29; link-reset-in moved from bit 37 (line 197) to bit 52.
- Widget 0 on an Origin 350 reports Bedrock `0xc110` revision 3 in IP53 captures, whereas Linux 2.6.5 `xbow.h`
  names PXBOW `0xd100`. These are probably two different widgets: the PROM's widget scan treats `0xd000`, `0xd002`,
  `0xd100` and `0xd102` as the crossbar and `0xc110` as the Bedrock, and records the hub's own port with `0xc110`
  (`0x1fc4bb40`, `0x1fc4c5e4`; inferred from the disassembly). Whether the Origin 350's widget 0 is the hub's own port or a
  crossbar is unknown. Settled by: a PROM-console widget listing from an Origin 350 with the part numbers beside the
  port numbers, or the Linux widget table.
- PI pending 1 bit 62 sits on the level-3 line in bank 1, and the remap register moves bits 31:0 only.
- Reset labels: the toml's port-parameter reset (`0x7a3ff1bf0`) is the PROM 6.210 register table's value, and it equals the header macro. Decoding the table entry's nine field records (flagged resets: virtual-channel error enables `0xf`, first-error enable 1, maximum retry `0x3ff`, null timeout 6, maximum burst `0x3f0`; the rest 0) gives the same word. Established (a firmware table, not a hardware read). The PROM writes `0xffffffffa3ff1990` after reset, differing in burst only. Treat both as PROM-left state, not chip reset.

## PROM hub-initialisation stores, routing table writes and discovery timing

Rating: established, from the IP35 PROM 6.210 disassembly. Check
[partition fences and reset](../../software/firmware/ip35/prom-partition-fences-and-reset.md) first for stores already covered there.

- Power-on hub init (`func_1fc676c8`): reset enable 1 (`0x1fc67724`), diagnostic parameters 0 (`0x1fc67730`), channel
  control `0x166` (`0x1fc67748`), port parameters (`0x1fc6779c`), channel age `0xc800` (`0x1fc677a8`), port errors 0
  (`0x1fc677b4`), a read of port-error clear `0x680120` (`0x1fc677c0`), sideband 0 (`0x1fc677c8`). The reboot routine
  `func_1fc642b8` writes reset enable 1 then port reset `0x6` and loops (`0x1fc38d80`). IRIX 6.5.30 restart writes the
  request word to local-block scratch 2 on every node in remote form, then reset enable 1 and port reset `0x6`, repeating
  every 3 s of the real-time counter.
- Routing table: entry 0 is set to 0 before discovery (`0x1fc60b5c`) and around node-number assignment (`0x1fc611ec`,
  restored at `0x1fc611f0`). All 128 entries come from the discovery table (`func_1fc5cff0`, stores `0x1fc5d044`, global
  `0x1fc5d074`; peers by vector writes `0x1fc5d10c` to `0x1fc5d160`). The hub entry builder sets all 128 local words and the
  global word to 15 (`0x1fc27284` to `0x1fc2729c`). Route calculation (`0x1fc5d450`) returns at once when the router count
  is 0 (`0x1fc5d4e4`, `0x1fc5d4f0`).
- With no router object the route calculation does nothing: the router count is loaded from the table header
  (`0x1fc5d4e4`) and the routine returns success at once when it is 0 (`0x1fc5d4f0`). The router entry builder
  (`0x1fc2571c`) increments the router count; the hub entry builder (`0x1fc272b4`) increments the hub count instead
  (established; the header the routine tests is assumed to be the table the builders fill). Had the calculation
  run, its per-destination turn fill (`0x1fc20e8c`) would report an error for a hub whose neighbour is not a router
  (`0x1fc22ccc`, `0x1fc22d3c`), because the routine has no hub-to-hub case; the early return is what keeps a directly
  cabled pair from reaching that error (inferred from the code; not executed).
- Timings (microseconds, from the delay routine at `0x1fc6b79c` and `0x1fc6b73c`): the head of discovery polls port status
  bit 1 for 1,000,000 us (`0x1fc587a4`, deadline from the PI real-time counter at `0x1fc587d4` to `0x1fc587e8`). The peer
  wait (`0x1fc5f2b8`) has a deadline of 120,000,000 us (`0x1fc5f37c` to `0x1fc5f38c`) and ORs `0x20000` (bit 17) and the
  object count into scratch 1 (`0x1fc5f3b4` to `0x1fc5f3cc`); each other hub's scratch 1 is read by vector read
  (`0x608008`). Bit 17 clear means wait 2,000,000 us (`0x1fc5f764`). A count mismatch prints "found N objects, not M",
  pauses 8,000,000 us and rediscovers (`0x1fc5f390` to `0x1fc5f3a8`); a failed read prints that the hub is no longer
  accessible (`0x1fc5f744`); both print "Rediscovering network.". After peers finish there is a 500,000 us pause
  (`0x1fc5f500`), then a second check re-reads scratch 0 and 1 of hubs outside reset space (bit 38 clear means rediscover,
  up to 3 passes, `0x1fc5f678` to `0x1fc5f6d0`). A timeout prints "Timed out waiting for ... reason:" and marks the hub
  headless (flag bit 16, `0x1fc5f440`); helper `0x1fc5c3c4` is polled every 250 ms (not decoded); flag bit 28 means
  outside reset space. "Discovery encountered bad link; continuing..." is at `0x1fc2707c`; the part-field compare with
  `0x3012` and `0x3017` is at `0x1fc34bdc` and `0x1fc34be4`; diagnostic `0x1fc34b70` reads the neighbour part and injects
  send errors (not traced).
- Global master election: the score is (has base I/O) + 2 x (named by the master variable). Ties go to the lower nonzero
  module number. The master numbers itself 0 and the cabled hub 1 (`0x1fc5df74` to `0x1fc5df84`).
- IRIX 6.5.30 NI check (`check_ni_errors_nasid`, kernel `.text` `0x18a24`, `0xc000000000058ba4`) is covered in
  [the Bedrock overview](../bedrock/README.md). The port-down routine (`0x18974`) runs only on a partitioned system and uses
  both masks, read from the kernel's literal pool: it first polls up to 1000 times 200 us apart while status bits 2:1 are 10b,
  then reads port error clear and masks it with bits 51:24 (`0x0fffffff000000`), writes 0 to port errors, and reads port
  error clear again, this time masked with bits 52:24 (`0x1fffffff000000`), writing 0 to port errors again if any bit is set.
  The check reads port errors (masked 52:24), port status and the node's PI pending 1 (offset `0xa0`). With no latched
  error and status bits 1:0 zero it reports the link down, runs the port-down routine and returns non-fatal if reset enable
  is 0, and returns fatal if reset enable is set. With latched errors on a partitioned system it clears them and runs
  the port-down routine (non-fatal). On an unpartitioned system bit 52 alone with reset enable 0 is non-fatal; anything
  else prints the nonzero four-bit counts (bits 51:24) and the header and sideband words, sends two protected broadcasts
  and is fatal (a further routine at `0x18d20` panics). The statistics path saves port status at join, reads port-error
  clear when the saved bit 1 is set, adds counts 7:0, 15:8 and 23:16 with 255 saturating, and is fatal if bits 52:24 are
  nonzero. An error-rate monitor reports bit 52 and nonzero 4-bit counts. Established, from disassembly of the
  kernel; not run.
- Origin 3200 configurations (Origin 300 manuals 007-4311-002 sections 7.2, 7.5.1, 8.1 and appendix A, 007-4240-002 and
  007-4365-002): a single-system image of 4, 6 or 8 processors over a NUMAlink 3 cable at 1.6 GB/s each way, with
  "reset L1 command" advice. Rating: the section numbers and statements are as the manuals give them; the page numbers
  were copied from an earlier datasheet and are not rechecked here (inferred), and several are cited on platform pages.

## Which Origin 3200 configurations ship, and where the console goes

Established from the manuals (SGI Origin 3000 Series Technical Configuration Owner's Guide 007-4311-002, January 2001, and
Owner's Guide 007-4240-002, December 2001) for the statements and section numbers; the printed page numbers were not rechecked (the two guides are catalogued in the Library's technical-publications list, but their PDFs were not found there at this check; opening them settles the page numbers)
against another copy, so treat them as inferred locators.

- 007-4311-002 section 7.5.1 (pages 74 to 76) lists four Origin 3200 base bundles: a 2-processor C-brick; a single
  4-processor C-brick; two 2-processor C-bricks; two 4-processor C-bricks. Each has one I-brick with a Fibre Channel PCI card
  and an 18 GB system disk; the single-C-brick bundles carry one 1 m NUMAlink cable, the dual-C-brick bundles two.
- Sizes are 2, 4, 6 or 8 processors in steps of 2 or 4 (sections 7.2 and 8.1, pages 70 and 84). The Origin 3200 definition
  (Appendix A, page 87) is a minimum of one C-brick, a maximum of two, a minimum of 512 MB, at most two I/O bricks of which one
  must be an I-brick, and no R-brick. 007-4240-002 page 15 says up to 8 processors, at least one I-brick, no routers.
- The C-brick LINK (NI) connector goes to an R-brick, or to another C-brick when the system has no R-brick, as the Origin 3200
  does; the XIO (II) connector goes to an I-, P- or X-brick (007-4240-002 pages 124 and 191). With one C-brick the LINK
  connector is unused (a preliminary cabling guide, established for the intent; the cable count is inferred from the bundles,
  since the lists do not name cable ends).
- The stock PROM accepts a lone Bedrock with no neighbour: established for a one-chassis Origin 300 with the same PROM build
  (`Local hub NUMAlink is down`, `Found 1 objects (1 hubs, 0 routers)`, `No other nodes present; becoming global master`);
  inferred for a lone Origin 3200 C-brick with an I-brick, because no PROM run on that fit exists. A stock-PROM run of such a
  fit would settle it.
- Console on a pair (007-4240-002 pages 64 and 122, established): with no L2 controller a dumb terminal goes on the Console
  connector of a C-brick, and with several C-bricks in a rack the console goes on the bottom-most C-brick that is connected
  to an I-brick. The I-brick has no console connector. The PROM elects the node with the base I/O as global master, which is
  the C-brick the manual points at. What the other node's PROM prints, and whether it reaches the master's terminal, is
  unknown.

## What is unknown

- Reset values of every register. The headers give none.
- What writes to port errors and to port sideband do. Neither header comment says, although the PROM and the IRIX 6.5.30
  kernel both write 0 to them (the unit lists both as read-only, from the header). Settled by: a write of a nonzero
  value then a read on a node controller, or a Bedrock specification.
- Whether the reset enable also gates a local reset.
- Whether a read of port error clear clears the latched errors on the Bedrock (software expects it; see Errors).
- The meaning of port status values 0, 2 and 3, and of status bit 0.
- What an exit port value means on the port, and what the routing tables do on a direct link.
- Link training time, and what the far end's port status shows while it is reset.
- How the IRIX 6.5.30 IP35 kernel uses these registers outside its error-check, port-down and error-reset routines (described under the PROM section above): its link-reset and node-restart writes to port reset and reset enable, and the Origin 350 kernel's differences, if any. Route: read the rest of that kernel's NUMAlink code.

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

## Cold read

Last read at c00fd4a6e64b on 2026-12-24: 3 gaps fixed, 5 hardware-only, 16 model approximations listed below.

- Port status bits 0 and 2 read 0 on a live link (page: unknown). Partial: whether bits 0 and 2 change on a live link.
- A cabled port that is down or training reads 0 in bits 1:0 (page: unknown). Partial: what bits 1:0 read while the link is down or training.
- An uncabled port reads bit 0 set and bit 1 clear. The page infers bit 0 from Tezro text; the model header cites a one-node console the page does not hold. Partial: whether an uncabled port reads bit 0 set.
- The link comes up as soon as a cable is present and both ends are powered (page: training time unknown). Partial: link training time and far-end status during reset.
- A port reset (bit 1) resets the far Bedrock; a link reset (bit 0) alone does nothing (page: what the peer does with a link reset is not stated). Partial: what the far end does with a port reset and with a link reset.
- Local reset (bit 2) is not gated by reset enable (page: unknown). Partial: whether reset enable gates local reset.
- A warm reset arriving with reset enable clear latches link reset in (port errors bit 52) and does not reset (page: refusal unstated). Partial: what a refused link reset does.
- The port error interrupt follows the register level with no latch, so clearing the errors drops it (page: latch unknown). Partial: whether a latch holds the interrupt.
- A read of port error clear clears the latched errors (page: unknown). Partial: whether a read clears latched errors on the Bedrock.
- Nonzero writes to port errors and port sideband are stored (page: unknown). Partial: what those writes do.
- Reset enable, diagnostic parameters, channel age, port errors, port header A and B and the routing tables reset to zero (page: hardware reset unknown; the PROM table is not a hardware read). Partial: their reset values.
- Channel test (0x680028) is not modelled; reads return zero and writes are dropped (page gives fields, not behaviour). Partial: channel test behaviour.
- Port header A and B are never captured and read zero (page: error header capture). Partial: capture contents and timing.
- Error counters never increment; the only errors are those a register write stores and link reset in from a refused warm reset (no link protocol). Partial: when counts increment on hardware.
- Channel control, channel age, diagnostic parameters and port parameters are stored with no effect on traffic (page names the fields only). Partial: their behaviour.
- Routing tables are stored and never consulted (page: exit-port meaning unknown). Partial: what an exit port value selects.
