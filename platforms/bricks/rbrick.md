# Origin 3000 R-brick

The R-brick is the router enclosure of the Origin 3000 and Onyx 3000 families. It holds one router
ASIC with eight NUMAlink 3 ports, and it joins processor bricks into a larger system. This page records
what the published SGI documents say about it: the enclosure, the port letters and the USB rule, the
router's function, the L1 and management paths, the six-port limit, the routed configurations and what
is still open. It is a product and topology reference. It is not a register contract for the router
chip. The register facts that the shipped firmware and kernel use are in
`devices/router_origin3000_rbrick/registers.toml`, graded inferred.

The Cx-brick's router board carries the same ASIC family, which [the Cx-brick page](cxbrick.md#router-board-and-numalink)
covers. This page does not assume the two boards share a revision. The router register layout the census
found is on the [router unit page](../../devices/router_origin3000/registers.md).

## Labels and sources

Each fact carries one of four labels, as elsewhere in this repository. **Established** means a published
manual states it, with the document number, revision and page. **Inferred** means it follows from
established facts, or comes from shipped firmware or kernel code or a public driver header, which show
what software expects and not what the hardware does. **Unknown** names what would settle the question.

Published manuals, all SGI:

- *SGI Altix 3000 User's Guide*, `007-4579-001`: the R-brick chapter at pp. 136 and 137, C-brick link
  connectors at p. 105, and the Altix 3700 router minimum and 32-processor example at pp. 79 and 80.
- *Origin 3000 Series Technical Configuration Owner's Guide*, `007-4311-002`: R-brick at pp. 36 to 38,
  L1, L2 and L3 at pp. 41 to 43, interconnect drawings at pp. 55 to 58, base bundles at pp. 76 to 80,
  Appendices A to C at pp. 87 to 93.
- *Origin 3000 Series Owner's Guide*, `007-4240-002` (the `-001` revision is cited where noted):
  enclosure and operator view at pp. 14 to 20 and 191 to 197, cabling at pp. 218 to 219, the L1 control
  hierarchy at pp. 70 to 80, the `router` L1 command at pp. 262 to 263.
- *Origin 3000 System Architecture*, `108-0240-002`: pp. 2-18 to 2-25, 2-40 to 2-43, 2-47 and 2-48, 3-2.
- *Origin 3000 Series Service Procedures*, `108-0301-001`: pp. 2-1 to 2-15 and 3-1 to 3-12. Its footer
  marks it confidential. It is cited for the L1 commands and the serial-number rules.
- *Origin 3000 Series Internal Technical Configuration Manual*, `108-0266-001`: pp. 40 to 41 (the crossbar
  and the USB hub), p. 67 (the bisection-bandwidth table) and pp. 69 to 84 (interconnect drawings).
- *Onyx 3000 Series Graphics System Hardware Owner's Guide*, `007-4264-002`: pp. 4, 9 and 17.
- A preliminary cabling guide, `108-xxxx-PR2`, *System Cabling, SGI 3000 Series Systems*. It is marked
  preliminary and has at least one unresolved editor placeholder. Its statements are graded inferred here.
- Public sales material: the Origin 3000 data sheet (p. 4) and the NUMAflex white paper (pp. 8 and 9),
  used only to corroborate product-level facts.
- Verification note: a later pass re-read the enclosure figures and weight (`007-4311-002` pp. 38 and 109), the
  3.50 in height conflict (`007-4240-002` p. 225), the six-port note and the MetaRouter and repeat-router text
  (`108-0240-002` pp. 2-20 and 2-23 to 2-25), the `router 6 port` commands (`108-0301-001`) and the `router <type>`
  command (`007-4240-002` pp. 262 and 263). The other page citations on this page, the preliminary cabling guide and the
  `hinv` listing were not re-read. The firmware and kernel readings behind
  `devices/router_origin3000_rbrick/registers.toml` could not be re-read, because the shipped L1 firmware set is not in the
  checkout the pass used. They stay graded inferred.
- A public `hinv -vm` listing of a 20-processor Origin 3400, posted in 2009. It is a real-hardware capture
  by someone else, so its inventory lines are graded established. Its port pairing is inferred.

- Source details not repeated above. The retained PDF of `007-4311-002` carries the running head `007-4311-001`
  on the Appendix G table; that is read as a typo in the file and the table is cited as p. 109 of `-002`. The
  `-002` revision record of `108-0240-002` adds "a note about the 6- and 8-port R bricks" (p. iii).
  `007-4240-001` is cited at PDF pp. 217 to 218 and 241 (printed pp. 187, 188 and 211) and PDF p. 281 (printed
  p. 251, the router-type command). The Origin 3000 System Architecture pages carry a confidential legend, as
  do `108-0301-001` (footer) and the cabling draft (proprietary, preliminary).
- The public `hinv -vm` of the 20-processor Origin 3400 is dated 2009-04-06 and carries a 2009-05-13 edit,
  "now running 20 cpus, was 18", which the 20-processor inventory reflects. It is the only retained inventory
  of a routed Origin 3000 compute fabric. The Onyx 350 and Origin 350 inventories that report a `ROUTER` belong
  to the separate NUMAlink module of those products and are used here only for board-number comparison.

## Identity

- **Established.** One R-brick holds one router ASIC with eight NUMAlink 3 ports. It also holds a power
  board, an L1 controller with a two-line, 12-character display, a USB hub, and two single-speed fans. The
  fans are N+1 redundant and hot-swappable, and only SGI support replaces them (`007-4240-002`, pp. 191 to 194;
  `007-4311-002`, p. 36).
- **Established.** It has no processors, memory or I/O. The architecture manual describes the ASIC as an
  arbiter with a crossbar between the ports (`108-0240-002`, pp. 2-19 and 2-21).
- **Established.** It is a 2U brick, 3.35 by 17.38 by 27.5 in, 18 lb, fed +48 Vdc at about 60 W from the
  power bay. It mounts from the front of a 19-inch rack in a fixed position (`007-4311-002`, p. 38 and
  Appendix G, p. 109). The internal configuration manual repeats these figures (`108-0266-001`, p. 41).
- **Conflict, unknown.** The owner's guide lists the height as 3.50 in (89 mm), the nominal 2U pitch
  (`007-4240-002`, p. 225). `007-4311-002` and `108-0266-001` give 3.35 in. The earlier `007-4240-001`
  specification table (printed p. 211, PDF p. 241), rendered, stacks two values in each R-brick cell: `3.35`
  over `3.3 in. (83.82 mm)` and `18 lb` over `20 lb (9 kg)`; its I-brick row shows the same leftover-edit
  pattern. So that revision carries both 3.35 and 3.3 in and both 18 and 20 lb. By revision: `-001` 3.35 and
  3.3 in; `-002` 3.50 in; `007-4311-002` and `108-0266-001` 3.35 in. `108-0266-001` agrees with `007-4311-002`
  and so adds no independent measurement. A measured brick would settle it.

The same design plays four roles. The role follows placement and cabling, not the board:

| Role | Where used | What its ports do |
|---|---|---|
| Ordinary router | Each group of up to four C-bricks | Four ports to C-bricks, four to other routers (`108-0240-002`, p. 2-23) |
| MetaRouter | Systems above 128 processors | Joins groups of 128 processors. Connects only to other R-bricks (`108-0240-002`, p. 2-24; `007-4240-002`, p. 192) |
| Repeat router | Systems above 256 processors | Joins MetaRouters to routers and to each other. All eight ports can connect to R-bricks (`108-0240-002`, pp. 2-24 and 2-25; `007-4311-002`, p. 36) |
| Six-port router | Origin 3400 only | See the next section |

The owner's guide says an eight-port router "supports up to 32 C-bricks". One router has four C-brick
ports, so that sentence describes a cluster of routers. **Inferred** from the port count.

The owner's guide also lists "repeater routers used on 512 processors" and names a 6-port, an 8-port and a
MetaRouter type (`007-4240-002`, pp. 191 to 192). Appendix B of the technical guide lists "a maximum of two
R-brick-16s" for the Origin 3400 (`007-4311-002`, p. 89) and never defines the label. The sales material gives
the same product split: a six-port router for configurations up to 32 processors, an eight-port router up to
128 and a MetaRouter up to 512 (Origin 3000 data sheet p. 4; NUMAflex white paper pp. 8 to 9). The service
procedures add that a warning says the two disabled ports stay off until a temporary authenticator is supplied
(`108-0301-001`, p. 3-3). The "Origin 3600" name appears in one L2 message in the service procedures (p. 3-11),
in no shipped owner's or technical guide.

## Six ports and eight ports

- **Established.** An Origin 3800 needs all eight ports. An Origin 3400 needs six, and its R-bricks have two
  ports disabled so that a system cannot be upgraded or merged illegally. The stated reasons are upgrade
  control and export compliance (`108-0240-002`, p. 2-20). Two six-port routers support at most eight
  C-bricks (`007-4240-002`, p. 191).
- **Established.** Every R-brick has eight router ports. Vendor-shipped R-bricks and router boards come with
  six enabled. The six-port router is the same hardware as the eight-port one with two ports switched off.
  The stated purpose is to stop modifications that would allow illegal installations, upgrades, merges or
  exports (`108-0301-001`, pp. 3-1 and 3-2).
- **Established.** Disabling is done from the L1: the `router 6 port` command, then `router 6 port confirm`.
  Enabling is `router 8 port` with an 18-character authenticator. The authenticator is tied to one brick's
  serial number and expires after 48 hours (`108-0301-001`, pp. 3-3, 3-7, 3-8 and 3-10).
- **Established.** The enabled-port count is non-volatile state set by L1 command. It is not a strap or a
  property of the silicon. Replacing the power board of an eight-port router, or an error that reverts an
  eight-port router to six ports, can leave the ports off until they are re-enabled (`108-0301-001`, p. 3-2).
- **Inferred.** The non-volatile memory is the L1's, since the same manual says it holds the serial numbers
  (`108-0301-001`, p. 2-1).
- **Established** (L1 1.44.0 shipped with IRIX 6.5.30, package 0, read 2026-11-27; the firmware facts and
  addresses are in the sysco repository's `platforms/bricks/router-role-setting.md`, section 7b). The L1 stores a
  two-bit series (`NEW`, `UNDECIDED`, `3400 Series`, `3800 Series`). `router 6 port confirm` stores `3400 Series`;
  at the next `power up` the L1 then brings up only the first six of its eight port records and never touches the
  last two. Leaving service mode with `router service off`, or `router spare`, also stores `3400 Series` and calls the
  port-disable routine on records 6 and 7. The L1 reaches the ports only through one enable output per port on the
  `PORT * CONTROL` expanders; it writes no router ASIC register on these paths.
- **Unknown.** Whether that memory sits on the board the manual calls the power board or on the router board
  that carries the L1. What the ASIC does with a port's enable output (an ASIC enable, a routing-table mask or a
  link-training block), the polarity of each port's bit, and what a cable plugged into a disabled port sees: the
  L1 does not say, and no ASIC document is held. Settled-unknown on those points (needs the router ASIC
  description or hardware).

Which two ports are disabled:

- **Inferred.** The preliminary cabling guide says "router ports 7 and 8 are disabled in the R bricks" for
  Origin 3400 cabling (`108-xxxx-PR2`, p. 2-30). The same paragraph holds an editor placeholder, so the
  statement is graded inferred. The draft's own Origin 3400 tables join routers on ports 1 and 6 only, and
  its 3600 tables add ports 7 and 8.
- **Established** (L1, package 0): the L1 does not choose. The six-port arm is a fixed loop over port records 0 to
  5, so the pair left down is always records 6 and 7 (package 2 has the same loop). **Inferred** that records 6 and 7
  are the rear-panel ports 7 and 8 the cabling draft names (the record order follows the port letters A to H; no
  document ties letters to rear numbers here). A serial number that starts with `M` (the Origin 300 family
  letter) makes the L1 bring up all ports whatever the series. A series of `NEW` behaves as `3400 Series`: the
  start-up code replaces it.

Labels in the manuals disagree. The service procedures print the six-port state as `3600 Series 6 port` in
one step and `3400 Series` in the next, and print an enabled eight-port brick as `3800 Series`. The cabling
draft calls its eight-port systems `3600 Series` and its exception list says `3400 Series`. No mapping from
the `Series` text to a product is taken from either document. Whether the text reports the enabled port
count, the product or both is open.

**Board identity.** **Established** from the public listing: both R-bricks report as `ROUTER Board`, part
`030-1634-002`, revision `-B`. The NUMAlink module of the Origin 300 and Origin 350 (the Origin 350 from a public `hinv -vm` posted 2009-12-12) reports part
`030-1634-003`, revision `-A` (see [the Origin 300 NUMAlink module](origin300-numalink-module.md)). The
shared root and the matching software revision are the only links. IRIX reports `Revision 1` for the router
on both. That is a software label, not a silicon revision. Whether `-002` and `-003` carry the same ASIC
revision and port wiring is unknown.

## NUMAlink 3 ports

The rear panel has eight 100-pin link connectors, lettered A to H and numbered 1 to 8. The letters follow
the numbers in order (`007-4240-002`, pp. 194 to 196; `007-4311-002`, p. 37, Figures 3-18 and 3-19).

| Port | Letter | Carries USB in the cable | Documented use |
|---|---|---|---|
| 1 | A | No | R-brick to R-brick |
| 2 | B | Yes | C-brick, or R-brick in a MetaRouter |
| 3 | C | Yes | C-brick, or R-brick in a MetaRouter |
| 4 | D | Yes | C-brick, or R-brick in a MetaRouter |
| 5 | E | Yes | C-brick, or R-brick in a MetaRouter |
| 6 | F | No | R-brick to R-brick |
| 7 | G | No | R-brick to R-brick |
| 8 | H | No | R-brick to R-brick |

- **Established.** A C-brick connects to port 2, 3, 4 or 5, because only those ports carry the USB signals
  that reach the C-brick's L1 (`007-4311-002`, p. 36; `007-4240-002`, p. 196). Ports 1, 6, 7 and 8 are for
  R-brick to R-brick links only.
- **Established.** R-brick to R-brick links are normally on ports 1, 6, 7 and 8, "however, they are not
  restricted to these four ports". When such a link uses a port that carries USB, the USB signals are
  ignored. A MetaRouter uses all eight ports for R-bricks (`007-4311-002`, p. 36; `007-4240-002`, pp. 196
  and 197).
- **Established.** Each link connector has two LEDs. Green means the cable is connected properly. Yellow
  means packets are crossing the link (`007-4240-002`, p. 196). The signals that drive them are unknown.
- **Established.** A full configuration has four C-bricks per R-brick (`007-4240-002`, p. 191).
- **Established.** The crossbar has seven possible outputs per input. Ports 2 to 5 carry USB and take
  C-bricks, and ports 1, 6, 7 and 8 are R-brick to R-brick only (`108-0266-001`, pp. 40 and 41).
- **Inferred.** A C-brick on port 1, 6, 7 or 8 would have no management path to its L1. The guides do not say
  the link would fail electrically. They say only that the C-bricks "are cabled only to ports 2, 3, 4, and 5"
  (`007-4240-002`, p. 196).
- **Unknown.** Whether port letters, rear numbers and the chip's internal link numbers coincide. Whether a
  C-brick on port 1 passes data and fails only on management.
- **Established.** The Altix 3000 guide gives the same port roles in its R-brick chapter: ports 1, 6, 7 and 8 are
  for R-brick to R-brick links only, and ports 2 to 5 are for C-bricks or R-bricks (`007-4579-001`, p. 137,
  Figure 8-2). Its features list gives eight 1.6 GB/s channels each way (p. 136). The guide places the router in its
  NUMA 3 architecture (p. 81) and names the cable NUMAlink 3 (pp. 31, 33). Calling the Altix router a NUMAlink 3
  part is **inferred** from that. Whether it is one board with the Origin R-brick is unknown.

## Router function

These come from the architecture manual, `108-0240-002`, pp. 2-18 to 2-22. All are **established** as
product description. None is a register contract.

- A message is one or more 128-bit micropackets, each with an 8-bit sideband field. A tail bit marks the last
  one. The header micropacket carries the destination and routing information in its low 23 bits. These are
  a destination ID (one of 512 destinations), a direction field, an age field and a congestion-control field
  that selects the virtual channel.
- There is one static path between any two compute nodes, defined by distributed routing tables. Software can
  steer around a failed component by rewriting the tables.
- Each port has four virtual channels. Requests use channels 0 and 1 and responses use 2 and 3. The odd
  channels prevent deadlock inside a class.
- On entry the ASIC takes the exit port from the header's direction field and arbitrates for it. The age
  field runs from 0 to 240, where a higher value is more urgent, and it rises at a programmable rate while the
  message is inside the brick.
- Routing uses two tables. A register holds the brick's own ID. The low four bits of the destination index the
  local table, which has 16 entries. The upper five bits index the remote table, which has 32 entries. When the
  upper five bits equal the ID register the local table is used, otherwise the remote table is used. A
  remote-table entry names the port the message will use to leave the next R-brick, and the ASIC writes it into
  the direction field. For the local table the manual says only that the entry steers the message to the correct
  destination. **Inferred** that it has the same direction-field meaning.
- The crossbar connects any input to any of seven outputs, not eight. The crosspoint diagram has an empty
  diagonal (`007-4311-002`, pp. 36 and 37). A message never leaves by the port it came in on.
- Vector routing exists for network configuration and administration. A vector-routed message carries its whole
  path and bypasses the tables.
- The link layer uses a CCITT CRC and retransmits on error (`108-0240-002`, p. 2-18). The Bedrock side of the
  link moves 80 bits at 200 MHz and 20 bits at 800 MHz (`108-0240-002`, p. 2-14).

Unknown, and not set by any cited page: the register addresses and widths of the ID register and both tables;
whether a table entry or the direction field names an absolute port or a turn from the ingress port; reset
contents; how destination IDs map to NASIDs; the aging rate; the arbitration policy; credit and retry behaviour;
the vector-routing encoding; error and timeout replies. A public register specification for the fitted ASIC
revision, or a register capture from a matching system, would settle them.

## L1, USB hub and the management path

- **Established.** The R-brick's L1 sits on the router board. It monitors temperature, voltage margins and LEDs,
  reads the serial EEPROMs and drives the front display (`007-4240-002`, p. 194). It has no processor reset or
  NMI switch. Those exist on the C-brick only (`007-4240-002`, p. 75).
- **Established.** The L1 has two RS-232 ports, console and diagnostic. The architecture manual says another
  ASIC inside the brick can connect to the L1 through its serial ports, and names the router ASIC as one of
  them (`108-0240-002`, p. 2-47).
- **Established.** The L1 connects to the USB hub's internal port and reaches the L2 through the hub
  (`108-0240-002`, p. 2-40 and Figure 2-30). The rear L1 PORT carries the hub's upstream link to the L2
  (`007-4240-002`, p. 195; `108-0240-002`, p. 2-42).
- **Established.** The router board carries a USB hub with six master ports. One goes to the R-brick's own L1.
  Four go through the NUMAlink cables on ports 2 to 5 to the L1s of the attached C-bricks. One goes to the L2
  (`108-0240-002`, p. 2-42; `007-4240-002`, p. 73). A C-brick's L1 reaches the L2 only through this hub when an
  R-brick is present. Without an R-brick, a C-brick uses its own L1 USB port (`007-4240-002`, p. 70).
- **Established.** The internal configuration manual adds that the hub fans out the L2's USB to the R-brick's own
  L1 and to the four C-bricks. Each R-brick has a dedicated USB connection to the L2 on a four-pin rear
  connector, so R-bricks do not pass USB to each other (`108-0266-001`, p. 40).
- **Established.** In L1 commands the brick appears as a module such as `001r19`. The digits are the rack, `r`
  is the brick type and the last two digits are the slot. Only L1 index 0, the local brick, is valid for an
  R-brick (`007-4240-002`, pp. 234 and 262 to 269).
- **Established.** The `router` command pair shows or sets the router type: `ordinary`, `meta` or `repeater`,
  with `ord` and `rep` as short forms. It exists on R-bricks only (`007-4240-002`, pp. 262 and 263; the `-001`
  revision lists the same three types). The guide's sample output shows `ordinary`, and its example L1 prompt is `001r19-L1>` (p. 262; the format is explained on p. 269).
- **Established.** The meta and repeater types are for eight-port
  bricks. Ordinary is for six- or eight-port bricks. The type can be set regardless of how many ports are enabled,
  and a wrong type may affect system function. A change takes effect at power-up or reset (`108-0301-001`,
  pp. 3-3, 3-8 and 3-11). The report line is `<module>: <N> Series: router type is <type>`. A non-router brick
  answers that the command is not supported on its brick type.
- **Established** (L1 1.44.0, package 0 and 2; sysco `platforms/bricks/router-role-setting.md`, sections 1 to 5).
  The L1 stores the type in a four-bit field (`ordinary` 0xf, `meta` 0xe, `repeater` 0xc). Only the reset release
  uses it: it writes the nibble to bits 7:4 of the `ROUTER CONTROL` expander, and the configuration reply to the L2
  carries it unchanged. The `router` command drives nothing itself.
- **Unknown.** Which router chip inputs those four pins reach, and so what the type changes in the ASIC or the
  PROM path. The IP35 PROM reads bits 23:20 of router register `0x50` as MetaRouter and repeat flags
  ([MetaRouter routes and roles](../ip35/metarouter-route-and-roles.md)); that the nibble reaches those bits is
  **inferred** from the common four-bit width only. Settled-unknown (needs the router board's pin description or
  a register read on a real MetaRouter).
- **Established.** The rear panel has a PWR connector to the power bay, a power switch that turns on the L1 (the
  12 Vdc LED), a front On/Off switch that turns on the rest of the brick (the 48 Vdc LED), a circuit breaker
  labelled CB1, and the L1 PORT to the L2 (`007-4240-002`, pp. 194 and 195).

### Power and reset in the stock L1 (firmware reading)

Read from L1 1.44.0 in the IRIX 6.5.30 `l1.bin` (container SHA-256
`c355c542554a41b23b69dca4c201c566e8352e8f9fb870d2365c74cdd8ab0c0f`), ColdFire packages 0 and 2, the ones that
serve brick letter `R` (packages 3 and 5 do not list it). The full reading with addresses is in the sysco
repository, `software/firmware/l1/power-reset-ibrick-rbrick.md` (the reading these facts came from is pinned at sysco commit `981745e60420c8ce33a4c002fd45f0fd726d53a7`, where the page was `docs/l1/power-reset-ibrick-rbrick.md`). These are software expectations about the L1,
established for the code paths named, not measurements of the brick.

- The L1 accepts `power up`, `power up hold`, `power down`, `reset` and `reset hold` from any request source and
  cannot forward commands itself. The serial-number check described below is one routine run before every
  `power up`, the same for the R-brick as for the I-brick; persistent setting `0x50` nonzero skips it.
- Two supplies have enable bits on one active-low expander (8-bit address form `0x72`): bit `0x01` (the 48 V
  supply) and bit `0x04`. `power up` clears them in turn, 25 firmware ticks after each; while both are still off
  it first runs a check and waits 50 ticks before the first. It then waits 100 ticks and, when persistent
  setting `0x3d` is 0 or 2 and the first character of setting `0x0d` is not `M` (the Origin 300 family letter),
  runs a helper for router ports 0 to 5 (inferred: the six router ports; otherwise it runs the helper once for
  all ports), then `reset`. What settings `0x3d` and `0x0d` hold beyond that is not read. `power down` holds
  reset and sets the two bits in reverse. The length of a tick is unknown.
- `reset hold` writes bits `0x0d` of the router-control expander (8-bit address form `0x46`) to `0x01` and clears
  bit `0x08` of the power expander. Release first writes the router type (setting `0x3c`, bits `0xf0`), then,
  only if a supply is on, in steps of 10 ticks: sets power-expander bit `0x08`, then writes `0x09`, `0x0d` and
  `0x0c` to bits `0x0d`. The pins those bits reach are unknown.
- At L1 cold start the power expander is written `0xff` (both supplies off) and the router-control expander
  `0xf1` (bits `0x0d` at `0x01`, the hold value). No automatic power-up task exists for this letter: an R-brick at
  mains is off and in reset until a `power up` request reaches its L1 or its front On/Off switch is pressed. The
  display-control expander's change hook (8-bit address form `0x40`, the same hook as in the I-brick) calls the
  power-up routine when no supply is on and the power-down routine when some are, unless setting `0x77` disables
  the button (established for the code path; that input bit 0 is the switch is inferred). The owner's guide says
  the On/Off switch turns on the rest of the R-brick (`007-4240-002`, pp. 192 and 195).
- A C-brick's `*` broadcast does not reach an R-brick when there is no L2 (established for the R side, inferred
  for the C side). The R-brick L1 opens no RS-422 peer port and its router has no peer slot; its only links are a
  console port, the processor-to-router node link, the power-bay serial link and one USB device port. The
  C-brick sends `*` only on its two peer slots. Inferred: the R-brick takes `power` and `reset` only from its own
  console or from a USB host, which is the L2, and the front switch needs no command. The owner's guide ships an
  L2 with every tall rack of C-bricks and has no router in the Origin 3200, the model it describes without an L2
  (`007-4240-002`, pp. 6, 15 and 16), so no published configuration needs `*` to reach a router. Consequence for
  an emulated R-brick: without an L2 nothing powers it through the stock L1 protocol except its own front
  switch and console.

## Serial numbers and the L2

**Power-on serial checks.**

- **Established** (`108-0240-002`, p. 3-2). The R-brick refuses to power on unless the brick serial number in its
  L1 non-volatile memory matches the serial EEPROM, the system serial number has the form `Lnnnnnnn`, the number
  is not the disable value `L9999999`, and it matches the neighbouring bricks. The blank value `L0000000` makes the
  L1 copy a number from a neighbour.
- **Established** (`108-0301-001`, pp. 2-1, 2-2, 2-5 and 2-15). The system serial number is held in the L2's
  non-volatile memory and in each brick's L1. At power-on each brick's copy is compared with the hardware L2's. A
  C-, G-, I-, P- or X-brick whose copy differs adopts the L2's number and powers on. An R-brick whose copy differs
  does not power up until its number matches the L2's and it is reset with a brick-specific authenticator. The
  service text lists five error cases: brick serial mismatch (EEPROM against NVRAM), invalid format, brick disabled
  (`L9999999`), no serial assigned (brick and L2 both `L0000000`), and system serial mismatch (brick NVRAM against
  the L2's).
- **Conflict, resolved for the stock L1 (2026-11-27).** The architecture manual compares with neighbouring bricks,
  and a blank brick copies a neighbour's number. The service procedures compare with the hardware L2. In the
  shipped 1.44.0 L1 (sysco `software/firmware/l1/serial-number-requests.md`) the R-brick is one of the types that
  enforce serial security (`R D 6 5 @ O F H B L`): the pre-power check compares the stored system serial number with a
  reference string, and `serial set` is refused unless a skip setting is on. At start the reference is the brick's own
  stored number, so a lone, assigned R-brick passes; a blank number (`L0000000` or any `x0000000`) fails with
  "No system serial number assigned" (error -2104), and a stored number that differs from a reference learned from
  another unit fails with -2101. The reference is replaced by the number in a module record received from an
  attached unit. **Established** for the check and the order of its tests. **Inferred** that for an R-brick the only
  source of such a record is the L2 over USB, because its L1 opens no peer serial link (the record-receiving path
  was not traced); that matches the service procedures and means an R-brick does not copy a neighbour's number.
  Both manuals let a blank brick take a number: from a neighbour in the architecture manual, and from the L2 in
  the service procedures, where a reset (`L0000000`) R-brick takes the number of an L2 that holds one
  (`108-0301-001`, pp. 2-7 and 2-9). Neither page says which L1 firmware it describes.

**The L2 requirement.**

- **Established.** An L2 is optional in an Origin 3200 and standard in every Origin 3400 and 3800. It is **required
  in a rack that holds an R-brick**, and it is also needed for remote maintenance and for a rack display
  (`007-4311-002`, p. 42; `007-4240-002`, p. 75; `108-0240-002`, p. 2-48). Every compute rack of an Origin 3800 needs
  one (`007-4311-002`, Appendix C, p. 93).
- **Established.** The L2 has a four-port USB host controller, one 10/100 Ethernet port, two RS-232 ports, an RS-485
  port for D-bricks and a rack display connector. Its L1 ports connect to the R-bricks (`007-4311-002`, p. 42). The L2
  is a rack-level board, not a chip inside the R-brick.
- **Conflict.** The service procedures list set-ups for carrying out their steps with no hardware L2: a computer running an L2
  emulator and the L3 software, joined by USB to the R-brick in systems of more than two C-bricks, or to the
  C-brick in systems of two or fewer, or a terminal on the bottom C-brick's serial port (`108-0301-001`, pp. 2-4
  and 3-4). Without a hardware L2 the same manual says serial numbers "must be set manually" and that a system of
  more than 8 processors needs an L2 system controller (pp. 2-1 and 2-14), tying the no-L2 case to an Origin 3200
  of 8 processors or fewer (Table 2-1, p. 2-2, and the note on p. 2-1). It never says whether an emulator counts as
  that controller. Inferred: an emulator can stand in for the L2 on an R-brick for 8 processors or fewer, unless a
  source says otherwise; the published requirement above stays the established statement, and none of this shows
  that the PROM or IRIX boots a routed system with nothing at all on that USB link.
- **Unknown, and the central open question for this brick.** Whether the stock PROM or IRIX needs an L2 to bring up a
  routed Origin 3000, or needs one only to carry management traffic that an unmanaged boot ignores. The guides describe
  supported operation, not boot dependencies. A traced boot of a routed system without an L2, and then with a
  behavioural L2, would settle it.

## Routed configurations

- **Origin 3200.** No R-brick. **Established.** The 3200 reaches eight processors by cabling its two C-bricks directly,
  and "the R-brick is not supported in SGI Origin 3200 systems" (`007-4311-002`, Appendix A, p. 87; `007-4240-002`,
  p. 191).
- **Origin 3400.** **Established.** A tall-rack system of one to eight C-bricks (4 to 32 processors), with two six-port
  R-bricks and a mandatory L2 in its standard bundles. The bundles list two R-bricks at 4, 8, 16 and 32 processors, one
  I-brick with a Fibre Channel PCI card, and one L2 (`007-4311-002`, pp. 76 to 78; `007-4240-002`, p. 191).
- **Origin 3800.** **Established.** Eight-port R-bricks, up to eight C-bricks and three R-bricks per compute rack, 4 to
  128 C-bricks, compute racks that hold only C- and R-bricks, and an I/O rack for the I, P, X and D bricks. The 16- and
  32-processor bundles list two R-bricks and one L2 per compute rack (`007-4311-002`, pp. 79 and 80 and Appendix C,
  p. 93). Above 128 processors the system adds MetaRouters, and above 256 it adds repeat routers (`108-0240-002`,
  pp. 2-24 and 2-25).
- **Onyx 3400 and Onyx 3800.** **Established.** They use R-bricks the same way. The Onyx 3000 guide shows a dual-rack
  system with two G-bricks, four C-bricks, two R-bricks, two I-bricks and an N-brick (`007-4264-002`, p. 17).
- **Altix 3700 (NUMA 3 architecture).** **Established.** A system of up to 512 processors needs at least four 8-port routers
  per 32 processors (`007-4579-001`, p. 79). The 32-processor example in Figure 3-3 (p. 80) draws eight C-bricks and
  four R-bricks. **Inferred** that two C-bricks per router is the usual ratio; the guide states only the minimum. Figure 3-4 (p. 82)
  draws the smallest routed Altix 3000 system the guide prints: four C-bricks and two R-bricks, each C-brick's two nodes
  cabled one to each R-brick, so each R-brick has four C-brick links, and four "To network fabric" arrows per R-brick.
  Which C-brick connector goes to which R-brick port, and how the R-bricks join each other, are not drawn:
  [the Altix 3000 page](../sn2/altix-3000.md#multi-c-brick-cabling) has the detail and the unknowns.

**Cabling draft, small systems.** The 24-processor table puts routers at units 19 and 25 (`C 27` and `C 30` on
ports 2 and 3 of the unit-25 router, four C-bricks on ports 2 to 5 of the unit-19 router); the 32-processor
tables put routers at 19 and 25 or 19 and 27, so the second router's unit varies by layout (`108-xxxx-PR2`,
pp. 2-32 to 2-34). That layout matches the first router of the 2009 Origin 3400 capture (active ports
`[1,2,3,4,5,6]`) and not the second (`[1,4,6]` for one C-brick, where the draft's fill order would give port 2).
The draft's *3400* section shows the one-router system for 8, 12 and 16 processors (two, three or four
C-bricks on ports 2 to 5 of one router at unit 19, pp. 2-30 and 2-31) and two routers joined on ports 1 and 6
from 24 processors up. So the one-router drawing is a 3400-series configuration in a draft source, which
answers "which product" for it; the conflict with the orderable two-router bundles stands and is a conflict
between a draft and a bundle list, not between revisions of one document. No cited page says why the bundles
carry a second router at 4 to 16 processors. Draft-only, graded as the draft's content (established), not as
shipped wiring:

| System | Routers and C-bricks | C-brick ports | Router to router | Source |
|---|---|---|---|---|
| Origin 3400, single rack | U19 with C-bricks at U07, U10, U13, U16; U25 with C-bricks at U27, U30, U33, U36 | 2, 3, 4, 5 on each | U19 to U25, port 1 to 1 and 6 to 6 (two cables) | Table 2-9, p. 2-33 (the table says U25; the figure beside it labels the router R27) |
| Origin 3400, multirack | U19 with C-bricks at U10, U13, U16, U21; U27 with C-bricks at U24, U29, U32, U35 | 2, 3, 4, 5 on each | 1 to 1 and 6 to 6 | Table 2-10, p. 2-34 |
| Origin 3600 | U19 and U27, the same C-brick units as the multirack 3400 | 2, 3, 4, 5 on each | 1 to 1, 6 to 6, 7 to 7 and 8 to 8 (four cables) | Table 2-12, p. 2-37 |

The 3400 uses two router-to-router cables and the 3600 four for the same eight C-bricks; the 3400 count matches
the 10-cable 32-processor drawing (8 C-brick cables plus 2). An eight-C-brick Origin 3800 has two eight-port
R-bricks (`007-4311-002`, pp. 79 to 80) and the draft does not cable it; "a six-port R-brick for an
eight-C-brick 3800" would combine two products, since the 3800 uses eight ports. A shipped 32-processor system
is cabled on ports 1 and 6 only, and all four ports is the high-bandwidth option (see the larger-systems
paragraphs below). The draft's 3400 text says "router ports 7 and 8 are disabled in the R bricks and therefore
are not used" (p. 2-30).

### Interconnect drawings

The interconnect table below was read from `007-4311-002` pp. 55 to 58. The extracted text orders the columns of
p. 56 ambiguously, so its two quantity boxes were assigned by arithmetic (four processors per C-brick, four
C-bricks per router); a rendering of the page image confirmed every row.

**Established** from the drawings in `007-4311-002`, pp. 55 to 58, and `108-0266-001`, pp. 69 to 84. The counts are
printed as numbers, not as ports.

| Processors | C-bricks | R-bricks | Router-to-router cables | Racks |
|---|---|---|---|---|
| 2 or 4 | 1 | 0 | 0 | 1 |
| 4 to 8 | 2 | 0 | 1 | 1 |
| 8 to 16 | 4 | 1 | 4 | 1 |
| 32 | 8 | 2 | 10 | 1 |
| 64 | 16 | 4 | 24 | 2 |
| 128 | 32 | 8 | 48 | 4 |
| 256 | 64 | 20 | 104 | 8 |

The drawings label routers 19, 27 and 38. **Inferred** that these are rack-unit positions, because the public
listing shows R-bricks at `001r19` and `001r25`. The cabling draft has a unit column and the same reading.

- **Conflict.** The 8-to-16-processor drawing uses one R-brick, but every Origin 3400 bundle from 4 processors up
  ships two. The one-router drawing appears in the generic Origin 3000 figure, which names no product. The cabling draft
  has a 3400 table for one router at 8, 12 and 16 processors. **Unknown:** whether a bundle's second router is redundant
  or required. The orderable bundles are the only configurations tied to a named product.
- **Established** (the drawings and the bandwidth table, `108-0266-001`, p. 67, Table 4-11). At 32 processors the
  standard system joins the two R-bricks with two NUMAlink cables, 6.4 Gbytes/s. A high-bandwidth option uses four
  cables, 12.8 Gbytes/s. The 32-processor bundles list ten 1-metre cables, eight to C-bricks and two between routers
  (`007-4311-002`, pp. 56, 78 and 80).
- **Inferred.** The standard system joins the two routers once on port 1 and once on port 6. The draft's port tables
  agree, but the shipped drawing prints no ports.
- **Established.** The shipped 256-processor drawing has R-bricks at unit 38 in four racks, each drawn with ports 3,
  4, 7 and 8 labelled (`007-4311-002`, p. 58). The draft places these above 128 processors. **Inferred** that no
  smaller system uses the unit-38 slot, because every 32-processor bundle ships two R-bricks and ten cables. **Unknown:**
  whether a one-rack 3800 accepts a MetaRouter-flagged R-brick that reaches only the two rack routers.

### Observed routed system (public listing)

**Established** from a public `hinv -vm` listing of a 20-processor Origin 3400, posted in 2009. It shows five C-bricks
(`001c07`, `001c10`, `001c13`, `001c16` and `001c27`) with 20 R12000 processors and two R-bricks (`001r19` and
`001r25`) and 21,504 MB of memory. Both report `ROUTER Board`, part `030-1634-002`, revision `-B`. The two `ROUTER` software entries read
`Module 001c07/Slot 0, Revision 1, Active Ports [1,2,3,4,5,6]` and `Module 001c27/Slot 0, Revision 1, Active Ports [1,4,6]`.

- **Inferred.** The first router has four C-bricks on ports 2 to 5 and links on ports 1 and 6. The second has one
  C-brick on port 4 and the same two links. This assumes the software's port numbers equal the rear numbers. The two
  links join the same pair of R-bricks, and they pair port 1 with port 1 and port 6 with port 6, as the draft's
  Origin 3400 tables do.
- **Conflict.** The draft's fill order puts a lone C-brick on port 2, not port 4. Three readings fit: the listing's port
  numbers are not the rear numbers, the C-brick was cabled to port 4, or the site did not cable to the draft's pattern.
  Which C-brick sits on which port, and the cable list, are unknown. The listing records no cable ends.
- **Inferred.** IRIX names each router by a C-brick module because the kernel's router record takes the module of the
  node whose setup built it.

### Preliminary cabling draft (inferred)

`108-xxxx-PR2` is a draft. Its statements are graded inferred, and its tables disagree with its figures in places.

- Rack routers sit at U19 and U27; MetaRouters and repeat routers at U38 (`108-xxxx-PR2`, pp. 2-28 and 2-56).
  The rules: cable from the same port to the same port; ports 1 and 6 within a rack (U19 to U27); port 7 to the
  same unit in the adjacent rack; port 8 to the same unit two racks away, or to a MetaRouter. The draft lists
  exceptions for 32, 48, 64, 80 and 112 processors (and the rule sentence names 160, with no list entry). Its
  table for 96 processors is not on the exception list yet breaks the same-port rule: its rack 002 to rack 003
  cables join port 8 to port 7. The standard 112-processor table matches its text; the alternate 112-processor
  table is not in the text. The 48-processor table cables U27 port 7 to port 1, and port 8 to port 6, of a router
  in the next rack (pp. 2-38 and 2-39). The 128-processor 3600 tables (pp. 2-53 to 2-55) follow the rules
  exactly: eight routers in four racks, 32 C-bricks and 16 router-to-router cables, 48 in all, the count of the
  128-processor interconnect drawing. Cable lengths read about 1 m within a rack, and in most rows 2 m on port 7
  and 3 m on port 8 (the 48-, 64- and 80-processor port 8 cables are 2 or 3 m). The per-port lists for 48 to 128
  processors are in [the fabric tables page](origin3000-router-fabric-tables.md).
- MetaRouter and repeat-router ports, as the draft's rules (established as the draft's content, pp. 2-28 and
  2-56). Between two MetaRouters: ports 1 to 1, 2 to 2, 5 to 5 and 6 to 6. From a MetaRouter to a repeat router:
  MetaRouter port 1 to repeat-router ports 4 and 8, port 2 to ports 1 and 5, port 5 to ports 6 and 2, port 6 to
  ports 7 and 3. From 160 processors the rack routers' port 8 goes to a U38 router on its port 3, 4, 7 or 8. The
  U38 routers are cabled to each other on port 1 at 288 processors and on ports 1 and 2 from 320. On the
  416-processor table (pp. 2-114 to 2-121) two MetaRouters reach each repeat router on its ports 8 and 4, 1 and
  5, 2 and 6, from MetaRouter ports 1, 2 and 5, as the rule says. So a MetaRouter's ports 3, 4, 7 and 8 face rack
  routers, and its ports 1, 2, 5 and 6 face other MetaRouters or repeat routers. Two other sources agree: the
  repeat router's pairs, ports *p* and *p* + 4, are the pairs the PROM checks
  ([MetaRouter page](../ip35/metarouter-route-and-roles.md)), and the PROM's own tree template puts a
  MetaRouter's meta dimensions on ports 3, 4, 7 and 8. A MetaRouter carries no hub on any port (the PROM rejects
  one).
- The draft is not usable as a wiring list where its tables and figures disagree: the 128-processor 3800 figure
  shows racks 001, 002, 011 and 012, its table uses 002, 003, 012 and 013; that table adds four U38 routers
  although p. 2-28 says routers only up to 128 processors, giving 12 routers and 52 cables against the shipped
  drawing's 8 and 48; its U38 ports (3, 4, 7, 8) differ from the rack-router port (8), against its own same-port
  rule. The 128-processor 3800 table is not shipped wiring. The PROM's number walk accepts these tables when the
  far-end port byte is read 1-based, so the defects are drafting errors, not PROM findings.
- **Not shipped wiring.** The draft's 128-processor 3800 table has four unit-38 routers and 52 cables. The shipped
  drawing has eight routers and 48 cables. The draft's own figure and table also name different racks.

Where the draft and the shipped drawings disagree, the shipped drawing is the better guide:

| Processors | Draft | Shipped drawing | Status |
|---|---|---|---|
| 32, router cables | four (ports 1, 6, 7, 8) | two by default (ports 1, 6), four as a high-bandwidth option | Use two by default |
| 128, MetaRouters | 12 routers, 52 cables | 8 routers, 48 cables | Use the shipped drawing |
| 160 | 62 cables | 64 cables | Unknown, above 128 processors |
| 192 and 224 | 16 and 18 routers | 14 and 16 routers | Unknown |
| 416 | 184 cables | 204 cables, probably a misprint | Unknown |
| I/O rack numbers | 111 and 112 at the right of row one | 112 and 111 at the left of row two | the shipped figure |
| 48, 80 and 112 processors | 18, 30 and 42 cables (3, 5, 7 routers) | no shipped drawing | the draft's rack pattern, inferred |

The name "3600" appears in no shipped owner's or technical guide. The product lines are the 3200, 3400 and 3800
(`007-4240-002`, p. 15). It does appear in one L2 message in the service procedures (`108-0301-001`, p. 3-11).

### Larger systems: shipped drawings against the draft

Graded E established (printed on a cited page or read from a rendered figure), I inferred, U unknown. The
shipped sources are `007-4311-002` pp. 55 to 58, 76 to 81 and Appendix C p. 93, `108-0266-001` printed pp. 67
and 69 to 84, and `007-4240-002` pp. 14, 19 to 20 and 113. The draft stays a draft.

The draft's "3600" tables carry the cabling that shipped up to 128 processors (counts E, ports I). The
drawings print the number of R-bricks and cables, not port numbers. Counting the draft's cable rows gives the
same totals as the drawings at 64, 96, 128, 256, 288, 320, 352, 384, 448, 480 and 512 processors:

| Processors | C-bricks | Shipped drawing: R-bricks, cables | Draft tables: R-bricks, cables | Same |
|---|---|---|---|---|
| 32 | 8 | 2, 10 | 2, 12 | cables differ, see below |
| 64 | 16 | 4, 24 | 4, 24 | yes |
| 96 | 24 | 6, 36 | 6, 36 | yes |
| 128 | 32 | 8, 48 | 8, 48 (3600 table); 12, 52 (3800 table) | the 3600 table only |
| 160 | 40 | 14, 64 | 14, 62 | cables differ |
| 192 | 48 | 14, 78 | 16, 78 | R-bricks differ |
| 224 | 56 | 16, 90 | 18, 90 | R-bricks differ |
| 256 | 64 | 20, 104 | 20, 104 | yes |
| 288 to 384 | 72 to 96 | 24 to 32, 118 to 164 | the same | yes |
| 416 | 104 | 36, 204 | 36, 184 | cables differ |
| 448 to 512 | 112 to 128 | 38 to 44, 200 to 240 | the same | yes |

The drawings are `007-4311-002` pp. 56 to 58 (32, 64, 128 and 256 processors) and `108-0266-001` pp. 69 to 84
(every size above). There is no shipped drawing at 48, 80 or 112 processors; the draft's tables for those give
3, 5 and 7 routers and 18, 30 and 42 cables. The shipped 416-processor figure of 204 is above the shipped
448-processor figure of 200, so it is probably a misprint (inferred). The shipped 128-processor drawing shows 8
R-bricks and 48 cables, which is the draft's 3600 table and not its 3800 table: a 3800 at 128 processors was
cabled like the 3600 tables, with no U38 router. Inferred: the 48-, 80- and 112-processor tables are the wiring
of those sizes, because they follow the same rack pattern and cable arithmetic, though no shipped source counts
them.

Two or four cables at 32 processors (E). The shipped bisection-bandwidth table (`108-0266-001` p. 67, Table
4-11) has two 32-processor rows: note 1 joins the two routers with two NUMAlink cables, 6.4 Gbytes/s; note 2
joins them with four cables, "high bandwidth model", 12.8 Gbytes/s. The shipped 32-processor drawing shows two
cables between the routers, and the 3400 and 3800 32-processor bundles list ten 1 m NUMAlink cables, eight to
C-bricks and two between routers (`007-4311-002` pp. 56, 78 and 80). So the standard shipped system joins the two
R-bricks once on port 1 and once on port 6. The draft's 3600 32-processor table (ports 1, 6, 7 and 8, 12 cables)
is the shipped table's high-bandwidth model, not a draft error; that the draft's four cables are the shipped
model's four is inferred, since the shipped table prints no ports. The ports of the standard system's two cables
are inferred (the pairing rule and the 3400 tables), not read from a drawing. At 3.2 Gbytes/s a link, the same
table's 12.8 Gbytes/s at 64 and 128 processors is four cables, the number that cross the middle of the draft's
64 and 128 tables (inferred).

The third R-brick per rack is the U38 slot, and a 32-processor system has no use for it (E that the shipped
256-processor drawing has U38 R-bricks, I that the limit's third R-brick is that slot, U for any 32-processor
cabling). The 3800 compute-rack list allows "a maximum of three R-bricks per rack" (`007-4311-002`, Appendix C,
p. 93); the two rack routers are at U19 and U27. The draft puts MetaRouters and repeat routers at U38 and says
R-bricks act as rack routers only up to 128 processors (p. 2-28). The shipped 256-processor drawing has four
R-brick 38s, in racks 002, 003, 012 and 013 and not in the other four racks, each drawn with ports 3, 4, 7 and 8
labelled (`007-4311-002`, p. 58, rendered). That each goes to port 8 of one rack router is the draft's table,
graded inferred. Every 32-processor bundle ships two R-bricks and ten cables, and the 3800's minimum is "two
8-port routers" (`007-4240-002`, p. 19). No source places a third R-brick in a one-rack system or says what it
would join. Unknown: whether the PROM and L1 accept a MetaRouter-flagged R-brick that reaches only two rack
routers.

Rack and I/O rack numbering (E, from the shipped owner's guide). Compute racks are 001 to 008 in one row and 011
to 018 in a second. I/O racks are numbered 1QP: the hundreds digit 1 marks an I/O rack, Q is the quadrant and P
the position. The shipped figure has 102 and 101 at the left of row one and 121 and 122 at its right, 112 and
111 at the left of row two and 131 and 132 at its right (`007-4240-002` p. 14, Figure 1-6, rendered). The draft's
figure puts 111 and 112 at the right of row one and 121 and 122 at the left of row two; the shipped figure wins.
Both agree that the hundreds digit is 1 for I/O and that compute racks keep 0. The draft alone says that
"adjacent rack" in its cabling rules means the next compute rack in the same row, and shows the L2 in the compute
rack's top unit. The shipped 256-processor drawing's racks are 001 to 004 and 011 to 014. The draft's 3800
128-processor table uses racks 002, 003, 012 and 013, the four that hold U38 routers in the shipped drawing,
while its own figure shows 001, 002, 011 and 012.

Inferred, and the point that matters for a model of the wiring: the shapes at 48, 64, 80, 96 and 112 processors
are not hypercubes. At 64 the four routers join each other, and at 96 and 112 the closing links join ports of
different numbers. The PROM's number calculation was replayed on every shape from 48 to 128 processors ([MetaRouter page](../ip35/metarouter-route-and-roles.md#accepted-and-rejected-wiring-se-replay)): it rejects the 48-processor shape at the pair check and accepts the others, and on four routers all joined to each other (the 64-processor wiring) it numbers 0, 4, 8, 12 when the routers read back unnumbered and fails on stale equal numbers ([why](../ip35/nasid-numbering.md#why-a-router-that-was-already-numbered-can-fail-the-walk-software-expectation-replay)). Software expectation, not a hardware measurement.

### Rack numbering

**Established** (`007-4240-002`, p. 14, Figure 1-6). Compute racks are 001 to 008 in one row and 011 to 018 in a
second. I/O racks are numbered with a hundreds digit of 1, then the quadrant and the position. The shipped figure puts
the first I/O rack at 101.

## Shipped firmware and kernel readings (inferred)

Everything in this section comes from reading shipped firmware and kernel code, or from the public SN1 router header. It
describes what software expects. None of it is a measurement of the chip.

- **Identity.** The firmware asks the router's L1 for its module identity with the letter `R` forced, and for its serial
  number. If the identity query fails, the firmware uses its own node's module identity. If the serial query fails, it
  uses a random number.
- **Lock.** The firmware takes the router lock by reading the set-if-zero alias of scratch register 3, and it releases the
  lock by writing 0 to scratch register 3. Under the lock it writes the module identity to scratch register 1 and the
  serial to scratch register 0.
- **Router type.** Discovery reads the position word, inverts two bits and treats a clear bit as a metarouter or a
  repeat router. The type setting is the L1's persistent setting. Its upper nibble holds `0xf` for an ordinary router,
  `0xe` for a metarouter and `0xc` for a repeat router, and the firmware writes it to a router-control expander at
  reset. How the nibble reaches the PROM's register is inferred.
- **Kernel checks.** The kernel refuses a chip whose part field is not the router part, and it reads the revision from
  the top nibble of the status word. It marks port *p* active when its link-working bit is set. The kernel keeps router
  module identities in a table of at most 128 entries.
- **Hardware graph types.** The kernel's hardware-graph record for a router board uses type `0x31` for a router attached
  to a node, `0x33` for a metarouter, `0x34` for a repeat router and `0x32` for a null router with no component.
  The module field holds the router's module identity and the identity field holds the 48-bit serial.
- **Enabled-port count.** No routine examined reads an enabled-port count. The active-port list comes from the link bits.
  Whether a six-port brick reads as two ports without link bits is inferred.

- **Identity, extended.** The PROM reaches a router's L1 through the router's L1 window and asks it `0x0003`
  (and `0x000e`). It forms the router's module id from that rack and slot with the letter forced to `R`; if
  that fails it prints "Unable to read router module id ... using cbrick's id" and uses its own node's module id.
  It asks the router's L1 `0x0004` for the serial; on failure it prints "Unable to read router NIC ...; using
  random number." (software expectation, PROM 6.210).
- **Router lock and writes, extended.** Under the router lock (a read of scratch 3's set-if-zero alias `0x518`
  that returns 0; a write of 0 to `0x118` releases it) the PROM writes the module id into scratch register 1
  (`0x108`) bits 15:0, the serial into scratch register 0 (`0x100`) bits 47:0, and `0x7` into global parameters 1
  (`0x28`) bits 11:8. It skips all of this when scratch 0's
  low 48 bits are already nonzero (established, `0x1fc257b8` to `0x1fc257e8`, IP35 PROM 6.210; the router unit page
  said the low 16 bits and has been corrected).
- **Router type, header names.** The public SN1 header (`v2.5.0`, `include/asm-ia64/sn/sn1/router.h`, lines 277
  and 278) names bits 23:20 of register `0x50` `RJC_POS_BITS`, "Router position bits". That supports the inferred
  step that the L1 `router` type setting drives them, because discovery treats bit 20 clear as MetaRouter and
  bit 21 clear as repeater router.
- **Kernel hardware graph.** The kernel names the vertex `module/<router id>/router`, or `metarouter` or
  `repeaterrouter` by board type, and joins routers by edges named for the port. That is the 2009 Origin 3400
  capture's `/hw/module/001r19/router`. It refuses a chip whose status bits 27:12 are not `0x3017` ("Not a
  router, %v"), takes the revision from bits 31:28 and marks port *p* active when bit 35 + 2*p* is set. It also
  rewrites global parameters 0 (bits 19:16 to `0xc`, bits 8:5 to `0xa`) and global parameters 1 (bits 31:12 to
  bit 30 only); the field meanings are unknown.
- **Kernel table and power-down.** The kernel keeps router module ids in a table of at most 128, printing
  "duplicate rack/bay exist for %M" on a repeat. Its auto-power-down handler sends `env reset` to an event source
  it finds among the routers; event verification needs letter `R` from a source not identified.
- **Serial text to number (inferred, from a model-run observation).** The PROM turns the router L1's serial text
  into a number by reading its alphanumeric characters as base-36 digits and stores all 64 bits of it in scratch 0,
  so a serial of 14 or more characters puts junk into bits 63:56 (the booted flag and local identifier) and breaks
  discovery. Inferred only: the observation comes from a run of the stock PROM on a model, and it conflicts with
  the established row above that puts the serial in bits 47:0 (the row is established only for serials that fit
  in 48 bits). Base 36 is established for different routines (the PROM's conversion of the I/O board barcode, and
  Linux's `Laser` formula), not for this wrapper, and no published document states a length limit. Two serial
  forms exist: the six-character brick serial (letters then digits, such as `AAA000`) and the eight-character
  system serial `Lnnnnnnn` (`L9999999` disabled, `L0000000` blank); `108-0301-001` Table 2-2 (p. 2-3) prints a
  nine-character `L00000000`, a typo against its own format. Established: both forms fit under 2^48 read as
  base 36 (36^8 is about 2.8e12, 36^9 about 1.0e14, 2^48 about 2.8e14). Ten characters can exceed 2^48 but not
  2^56; eleven or more can reach bits 63:56; thirteen or more can overflow 64 bits. Unknown: whether the real PROM
  masks the value. Reading the PROM's store instruction and conversion routine would settle it.
- **Unknowns after this reading.** What drives `0x50` bits 21:20 (a read on a matching R-brick before and after
  `router meta`); the meaning of the global-parameter fields (the header's definitions checked against a register
  dump); the board type the PROM gives a hubless router with neither flag clear; which node sets each router up
  (the kernel's router-setup caller, or a `hinv` of a system with known cabling).

### Partition fences and reset

- **Protection.** Each link has a reset-permit bit, the low bits of the protection configuration word. A clear bit
  blocks a reset that arrives on that link. Each link also has a reset mask, which the firmware writes at the link's
  address.
- **Mask layout.** Protection configuration is at router offset `0x10` and the per-link mask at `P(L) + 0x18` for link *L*
  (1 to 8), so link 1 is `0x10018`, link 2 `0x10818`, link 3 `0x20018` and so on. Bits 7:0 of both are per-link permits, bit
  *L*-1 for link *L*; all eight set is `0xff`. Layout from the public SN1 router header (Linux history v2.5.0, `RR_PROT_CONF`,
  `RR_RESET_MASK`, `RRM_RESETOK`); established for the names and bit positions. The reset value and bits 63:8 are **unknown**:
  the firmware reads and writes only bits 7:0 and nothing reads the rest. After a fence of `0xe1` followed by a clear, bits 7:0
  read `0x1e` (the complement of the fenced set), the PROM relying on a read returning the last value written (inferred
  from the write sequence; no real router was read).
- **Link addresses.** The eight reset masks sit at the addresses listed in `devices/router_origin3000_rbrick/registers.toml`. Each
  link's error status word sits 16 bytes below its reset mask. The addresses are not linear in the link number.
- **Fence operation.** The firmware fences a router in two calls. A fence clears the bits of a port mask in the protection
  word and in the reset masks. A clear sets the complement of that mask, so the other bits end up set. It takes the lock
  first and releases it after. A failed access stops the sequence and returns an error. The firmware does not read the registers back to check
  its writes. It relies on each read returning the last value written.
- **Fence routine, in order.** One PROM routine applies a fence or a clear to one router. Its inputs are the
  router's vector route, a port mask *M* (only bits 7:0 used), the operation, a choice of registers (protection
  configuration, the eight reset masks, or both) and the set of links whose masks it visits. Software expectation:
  1. Take the router lock: read `0x518` until bit 0 reads zero, retrying every 10 ms for up to 3 s. A lock read
     failure or the 3 s expiry prints "Unable to lock rtr vec" and returns an error without touching the fence
     registers. That a read of `0x518` sets the bit is inferred from the header name (scratch 3's set-if-zero
     alias) and the test-and-wait loop.
  2. If the protection configuration is selected, read `0x10`; a fence clears the bits of *M* in bits 7:0, a
     clear sets them; write back with all other bits as read.
  3. If the reset masks are selected, for each selected link *L* from 1 to 8 in ascending order, read
     `RR_RESET_MASK(L)`, apply the same rule and write it back.
  4. Release the lock by writing 0 to `0x118`. If that write fails it prints "Unable to unlock rtr vec" and
     returns a generic error, replacing any earlier error code.
  A failed vector read or write stops the sequence at that register, releases the lock and returns the
  failure. The routine never reads back to check a write; it relies on each read returning the last value
  written, because it rewrites every bit outside *M* from what it read. The caller treats any nonzero return as
  failure; a negative vector-access result is a failure, and that a success returns zero is inferred. One pass
  makes twenty vector requests over nine registers: the lock read, a read and a write of `0x10` and of each of the
  eight masks, and the unlock write. The access order on one router is: lock read `0x518`; `0x10`;
  `0x10018`, `0x10818`, `0x20018`, `0x20818`, `0x30018`, `0x30818`, `0x40018`, `0x40818`; unlock write `0x118`.
- **What partition set-up asks for.** The fence loop runs only when a PROM flag test and an earlier check in its
  caller pass; it ran on a model of an Onyx 3400, since its messages print. It visits every discovery-table entry
  that is not a node and belongs to the booting partition (MetaRouter entries are not excluded). For each it builds
  a mask *F* from per-port marks (bit *L*-1 set when port *L* is marked), finds a vector route to the router
  (printing "Can't find route between local HUB to router" if there is none), prints an informational line with
  the router's identity, route and mask, then makes two calls, each selecting both register kinds and all eight
  links: fence with *F* (failure "Can't fence ports mask *F* on router vec *V*") and clear with the 64-bit
  complement `~F` (failure "Can't clear ports mask `~F` on router vec *V*"; for *F* = `0xe1` the message prints
  `0xffffffffffffff1e`). It makes both calls even when *F* is zero, in which case the fence changes nothing and
  the clear sets all eight bits. Inferred, because the route lookup was not traced: vector route 0 means the
  router is cabled straight to the booting node's Bedrock.
- **How ports are marked.** Discovery marks a port whose link-working bit is clear, in a status value its caller
  passes in (that this is the router's status register is inferred, since the caller was not traced); it reads
  `0x10` once and marks an up port when the port's reset-permit bit is clear (a failed read is treated as zero).
  Later in the same set-up routine, before the fence loop, a boundary pass visits every router entry whose
  partition field is set and recomputes the mark of each of its eight ports: it marks a port with no neighbour or
  with a node neighbour in another partition, clears the mark for a node or router neighbour in the same
  partition and for other neighbour kinds, and for a router neighbour in another partition depends on a further
  check that was not traced. That it runs before the fence loop is established; a flag test and a helper result
  can skip it while the fence loop still runs, and then *F* comes from discovery alone. That both run on the
  observed model boot path is inferred: the model resets `0x10` to zero, so discovery alone would give *F* =
  `0xff`, but the observed mask is `0xe1` (ports 1, 6, 7, 8 uncabled and ports 2 to 5 leading to C-bricks in the
  booting partition), which matches the boundary pass and not discovery alone.
- **End state.** By arithmetic from the sequence, bits 7:0 of `0x10` and of each of the eight reset masks end as
  `~F & 0xff`; for *F* = `0xe1` that is `0x1e`. For a given *F* the final state does not depend on the reset
  value, because the fence clears every bit of *F* and the clear sets every other bit; *F* itself can depend on
  `0x10` at discovery. Bits above 7 keep whatever the first read returned. Established for the code.
- **Metarouter variant.** When the PROM prepares a MetaRouter for resets within a partition it fences all eight
  ports in the protection configuration alone. If exactly one of the MetaRouter's ports faces the partition and a
  preceding helper succeeds, it then fences mask `0xff` in that link's reset mask alone (clearing its bits 7:0)
  and follows with a clear using `~0xff`, which sets no bits and so only rewrites the word it read. On failure it
  prints "Unable to setup META-RTR". A different path, not traced, runs when the facing set is not exactly one
  port.
- **Header fields.** The public header (`sn1/router.h`, Linux `v2.5.0`, commit
  `381ab1f538162eb985c9244aa7d56e54315881ab`) puts protection configuration at `0x10` (line 77), with bits 7:0
  `RPCONF_RESETOK(L)` (bit *L*-1 for link *L*, line 170), bits 11:8 a meta identifier, bit 12 force-local and
  bit 13 a directory-compare disable (lines 164 to 169). Each link also has `RR_RESET_MASK(L)` at `P(L) + 0x18`
  (line 108), with `P(L) = (((L + 1) & 0xe) << 15) | (((L + 1) & 1) << 11)`; its bits 7:0 are `RRM_RESETOK(L)`
  (line 633), and `RRM_RESETOK_ALL` is all eight bits, `0xff` (lines 45, 47, 634). The eight mask addresses
  are `0x10018`, `0x10818`, `0x20018`, `0x20818`, `0x30018`, `0x30818`, `0x40018`, `0x40818` for links 1 to 8; the
  stride is not linear, and `0x11018` is not a fence register. Established for names and positions (public
  header).
- **Kernel's later use.** Read 2026-11-02: the IRIX 6.5.30 kernel's router initialisation clears the bits of links
  absent from its port mask in `0x10` and in each present link's mask, never sets a bit, and its probe reads `0x10`
  as the fence state. Established for the fence registers; unknown for any other use.
- **Which ports get fenced.** Discovery marks a port whose link is down, and an up port whose permit bit is clear. A
  boundary pass then recomputes the marks of every router in the booting partition. A port with no neighbour, or with a
  node neighbour in another partition, is marked. The fence loop then fences that mask and clears its complement on every
  router in the partition, even when the mask is empty.
- **Warm reset and port-reset register.** The header's `RR_PORT_RESET` (`0x8`) has local reset at bit 0
  (`RPRESET_LOCAL`), link reset of link *L* at bit *L* for *L* 1 to 8 (`RPRESET_LINK`) and warm reset at bit 9
  (`RPRESET_WARM`, `1 << 9`). The Origin 2000 router's warm-reset bit is bit 7; the SN1 router's moved
  (established, public header). The PROM carries a register and field name list for the router whose
  port-reset entry lists a warm reset, then ports 8 down to 1, then the local block: bit 9, bits 8 to 1, bit 0,
  highest bit first; the list gives names, not widths or effects (established; header and shipped name order
  agree). No instruction sequence in the PROM or in any IP35 boot-set kernel object writes `0x8` with a constant:
  every call site of the PROM's two vector write routines was listed and the register recovered or read where it
  is not a constant (the constant-addressed writers fall into these classes: the fence registers, the port parameter and error-clear words, the diagnostic parameters, the routing tables, the scratch lock and the L1 UART words `0x240` to `0x268`; PROM addresses in this reading are listing addresses without the `0xc000000000000000` prefix), and the kernel's call-site census has no `0x8` site. The only callers that can pass an
  arbitrary register are the PROM's interactive vector command and the kernel debugger's vector write. So
  shipped software never sets the warm bit in normal operation (absence of constant-addressed writers:
  established; sites whose register comes from a caller's variable were not all traced). The node-originated path is
  a network-interface port reset (`0x680008`, value `0x6` from IRIX and from the PROM's reboot routine), which
  sends a warm reset over the link and appears at a router port as a received warm reset (inferred). Who sets bit
  9 on hardware (a brick controller is the candidate) is unknown.
- **Arrival permit and mask direction.** The arrival permit is protection configuration `0x10` bit *L*-1 for link
  *L*. That it governs a reset arriving on port *L* (a cleared bit stops that arrival resetting this chip) is
  inferred: the header names it per port as "reset ok", the PROM clears the bits of ports with no connection or
  facing another partition and sets the bits of ports facing its own partition, and for a MetaRouter it clears
  all eight permits; the kernel only clears permit bits of ports that did not come up. For the reset mask, link
  *n*'s `RR_RESET_MASK` bit *p*-1 is read two ways: A, "a reset arriving on port *p* may be forwarded out port
  *n*", or B, "a reset arriving on port *n* may be forwarded out port *p*". The PROM writes the same fenced set
  to all eight masks, so the code alone cannot tell them apart; the Origin 2000 MetaRouter programming (each
  partition-facing port gets a mask equal to the group of ports facing the same partition) and the kernel's
  clearing of a down port's bit in every up port's mask are symmetric too. The PROM's combined policy decides
  it: the lower-ID partition alone fences a router shared by two partitions, with the fenced set every port but
  its own. Under A a foreign arrival is forwarded nowhere and the other partition's reset cannot enter; under B
  an arrival on the foreign port would still be forwarded out the fencing partition's port, so the other
  partition's reboot would reach the fencing partition's hub (whose reset enable the PROM leaves at 1), while the
  other partition leaves its own hub's enable at 0, the shape A needs. A is the working reading (inferred, not a
  specification). The shipped name list names the eight permit bits of `0x10` as per-port "reset ok" fields and
  lists the eight masks as one unnamed word each, so no shipped name separates the readings either.
- **Does an accepted warm reset clear the permit or a mask?** Unknown; no source states it. Nothing in the PROM
  depends on the answer: its clear pass sets every bit outside the fenced set even when that set is empty, the
  boundary pass recomputes the marks of every router whose partition field is set before the fence step, and the
  kernel's router set-up only clears bits it finds down, after the PROM programmed them. The router's scratch 0
  bit 63 (the reset-space mark) is the one register the partition logic needs to survive another partition's reset,
  and nothing says what clears it. A read of `0x10` and the masks before and after a warm reset would settle it.
- **Link status values.** Status register `0x0` carries, per port *L* (1 to 8), link-working at bit 35 + 2*L*
  (`RSRI_LINKWORKING`) and reset-failed at bit 34 + 2*L* (`RSRI_LINKRESETFAIL`); the header's two-bit value
  (`RSRI_LSTAT`) is 0 `WENTDOWN`, 1 `RESETFAIL`, 2 `LINKUP`, 3 `NOTUSED` (established, names and positions). Its
  comments describe reset-failed as a link that did not come out of reset, and separate links that failed after
  reset before and after the router tables were programmed. Three adjacent PROM messages read "link failed",
  "link did not come out of reset" and "link working", matching values 0, 1 and 2 (inferred from string order;
  the routine that picks among them was not traced). What a port facing an unpowered or held node reads is
  unknown: a never-powered node is a candidate for `RESETFAIL` and an unused port for `NOTUSED`, by the names only,
  and no capture exists. The PROM's text decoder for a port's error word tests bit 38 "power not applied from
  source", bit 37 "output port deadlocked", bit 36 "received warm reset", bit 35 "received link reset", bits 34 to
  32 for retry timeout, receiver overflow and illegal port; the positions match `RSERR_POWERNOK`,
  `RSERR_PORT_DEADLOCK`, `RSERR_WARMRESET` and `RSERR_LINKRESET` (established). That an unpowered peer sets bit 38
  is inferred from the text. The decoder is reached only from the routine that prints a saved error dump, which
  loads the words from memory and not from a live vector read, and no code on this path reads the two-bit link
  status value of such a port.
- **Discovery of links, neighbours and late links.** PROM discovery tests only the link-working bit, so a port
  reading `NOTUSED` would be treated as working and probed; a clear bit leaves the port unexplored and
  fence-marked, and a set bit marks it explored (also fence-marked when its permit bit in `0x10` is clear). An
  explored port is probed by a vector read of the neighbour's local block revision register (`0x600000`): part
  `0x3012` is a hub, `0x3017` a router, anything else prints a status message and is skipped, and a failed read
  prints `Discovery encountered bad link; continuing...` (branches at `0x1fc26fa0` and `0x1fc27074`; the link-working test spans `0x1fc26810` to `0x1fc26868`, with flag bit 1 set at `0x1fc2685c` for a fence-marked port; software expectation, PROM 6.210; that `0x1fc27074` is the probe routine itself is not confirmed). A router port that is up while its neighbour is held in
  reset therefore reads as a bad link if the neighbour does not answer (what a held neighbour's local block does on
  a vector read is unknown). A port down at discovery that comes up later is not explored on that boot; only the
  rediscovery triggered by the wait for peers revisits the table (inferred from the listing).
- **Port status errors.** The error decoder prints power not applied at the far end for bit 38, output port deadlocked for
  bit 37, received warm reset for bit 36 and received link reset for bit 35. Bits 34 to 32 cover retry timeout, receiver
  overflow and illegal port, in an order the decoder does not settle. The decoder runs on a saved dump, not on a live read.
- **Link state.** The two-bit link state reads 0 for went down, 1 for reset failed, 2 for link up and 3 for not used. The
  routine that chooses the printed message was not traced.
- **Late links.** A port that is down at discovery and comes up later is not explored on that boot. Only a rediscovery
  revisits it, or the next boot does.

### Hub port numbers of the R-brick L1 (unknown)

Read from the L1 1.44.0 firmware container shipped with IRIX 6.5.30 (SHA-256
`c355c542554a41b23b69dca4c201c566e8352e8f9fb870d2365c74cdd8ab0c0f`), which holds five ColdFire packages. Two
carry router-brick code: package 0, the generic 1 MB package (container offset 0, body from byte `0x68`), and
package 2, a 2 MB package. Both dispatch brick type `R` (`0x52`) to a router descriptor initialiser (package 0:
`0xffe44432` calls `0xffe4a330`; package 2: `0xffe4a4a2` calls `0xffe693d0`). Addresses below are package 0
first-bank addresses, load base `0xffe00000`; the two initialisers write the same values, and the router tables
after them (`0xffe4a3bc` to `0xffe4a5d3` in package 0, 536 bytes from `0xffe6945c` in package 2) differ in 30 words, each of them a flash pointer in both packages (compared word for word). That the
router brick runs a 1 MB package is inferred from the later 1.62.1 container, which labels one of its 1 MB
packages for the router brick; it changes no row. Software expectation throughout.

- The router personality holds no USB hub port numbering. The L1 on the router board is a USB device behind the
  hub; nothing in its router code names a hub port for itself, for a C-brick or for the upstream link. Hub
  port numbers exist only on the USB host side, the L2. All three stay unknown.
- The R-brick's own L1: the descriptor initialiser writes 1 to descriptor `+0x10` (`0xffe4a34c` to
  `0xffe4a34e`); the USB set-up routine reads that word from the descriptor block `0x30001e30`
  (`0xffe5556a` to `0xffe55574`); at 1 or more it starts one USB device controller, slot 0 at `0x40000000`
  (`0xffe5559e` to `0xffe555a6`), and a second only when the word is 2 (`0xffe555b4`). So the L1 has one USB
  device port. The architecture manual places this L1 on the hub's internal port (`108-0240-002`, p. 2-42),
  without a number.
- Each C-brick's L1 (rear ports 2 to 5): the peer-link initialiser (`0xffe2dba4`) fills 13 peer slots with
  `0xff` (none) (`0xffe2dc22` to `0xffe2dc2e`) and switches on the brick type through the table at `0xffe2dcd6`.
  Type `R` takes the default arm (`0xffe2de0a`), which assigns no slot, and the open loop that follows
  (`0xffe2de86` to `0xffe2df32`) skips every `0xff` slot, so the R-brick's L1 opens no serial link to any
  C-brick's L1. Type `C` instead takes `0xffe2dda2`: slot 1 gets UART device 3 and slot 9 gets device 4
  (`0xffe2ddc8` to `0xffe2ddd0`). The C-brick's L1 reaches the L2 through the hub without passing through the
  R-brick's L1 (inferred from the published hub drawing and the absence of any peer link).
- Upstream to the L2: no R code addresses the hub's upstream side. The owner's guide puts the hub's upstream
  link on the rear L1 PORT connector (`007-4240-002`, p. 195), the whole published statement.
- What the R personality does number: its NUMAlink ports. The router device registration (`0xffe4a234`) passes
  a port table of eight `0x18`-byte entries (table `0xffe4a510`, count 8) to the port-table set-up routine
  (`0xffe4a2ce` to `0xffe4a2d8`), which steps through it in `0x18`-byte strides (`0xffe4f500` to `0xffe4f504`; the table ends at `0xffe4a5cf`). Entry *i* carries a pointer at `+0x8` to a one-letter label; the labels run A
  to H for entries 0 to 7 (`0xffe4a69b` to `0xffe4a6a9`). Byte `+0` selects one of four port-control I/O
  expanders, which pair the ports as H with A, B with C, D with E and F with G (expander records `0xffe4a3ec` to
  `0xffe4a42b`). Byte `+3` is a one-bit mask: `0x02` for A, doubling through `0x80` for G, and `0x01` for H
  (established for the values). That the mask's bit position is the rear port number modulo 8 is inferred from
  the letter order on the rear panel; the meaning of the masked bit was not read. The table is the L1's own
  numbering for status and control, not the hub's and not the router chip's link numbering.
- Router initialiser: the registration calls it once (`0xffe4a2fc`) with a one-entry table at `0xffe4a5d0`; it
  (`0xffe49f40`) sets a done flag at `0x300000d8` and records the table pointer and count at `0x300000dc` and
  `0x300000e0` and nothing else. The router hook (`0xffe4a1b4`, descriptor `+0x9c`) walks those entries and calls
  `0xffe4a060`, which reads persistent setting `0x3c` (bits 7:4 of the byte at record `+0x17`), keeps it when it is `0xc`, `0xe` or `0xf` and otherwise
  stores `0xf`, writes it into the upper four bits of the router-control expander, and, when a further test
  passes (`0xffe4c6ac`), sets one bit of the power-control expander and writes the router-control expander
  under mask `0xd` as `0x9`, `0xd` and `0xc` with waits between (`0xffe4a082` to `0xffe4a1a6`). None of this
  involves the hub. What the four upper bits select is unknown; that the six-port and eight-port setting
  shares them is a candidate, not a finding.
- The firmware neither supports nor contradicts the reading that puts C-bricks on ports 2 to 5 and the links on 1
  and 6: it lists its ports by letter in rear-panel order and ties no letter to a hub port or a router-chip link
  number, so "the software port numbers equal the rear numbers" stays an assumption.
- The one check that would settle the hub numbers is an L2 console or log capture from a routed Origin 3000 that
  lists the USB path of each attached L1 next to its module identity (for example `001r19` and `001c07`). A
  reading of the L2 daemon's USB attach path would show only whether it uses the numbers, not which brick is
  cabled where.

## What is open

The questions that bound this page, each with what would settle it:

- Whether the stock PROM or IRIX needs an L2 to bring up a routed system. A traced boot without an L2, and then with one.
- Whether a six-port brick disables ports 7 and 8 always, and how the L1 makes the ASIC refuse them. A capture of the L1 and
  router status on a six-port brick.
- The register layout of the router ASIC on the fitted revision: the ID register, the routing tables, the port reset word and
  the masks. A public specification for that revision, or a register capture from a matching system.
- Whether an accepted warm reset clears the permit bits and the masks. A read of those registers before and after a warm reset.
- Which serial-number comparison the stock L1 runs, with neighbours or with the L2. Power-on with a blank, a mismatched and a
  disabled serial, with and without an L2.
- What the router-type setting changes in the ASIC or the PROM path. A capture of router status after each type is set, on a
  matching brick, taken at reset.
- The height of the brick, and the second router's role in the 8-to-16-processor bundles. A measured brick, and the bundle's
  own cabling guide.
- The wiring of a real Origin 3800 above 128 processors. A final cabling guide, or an inventory of such a system.
