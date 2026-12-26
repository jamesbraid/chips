# NUMAlink 4 router (R-brick, CR-brick, Dense router module, IRU routers)

Also called: NL4 router, the R-brick, CR-brick and dense router module router, the Altix 350, 3700 Bx2 and 4700 router,
the NUMAlink 4 router ASIC (`R4_` register table).

The NUMAlink 4 router is the eight-port crossbar that joins SHub 2 and TIO nodes in the later Altix machines. It has no
memory window: a node reaches its registers only by sending a "vector" request along a route, through the vector
registers of the node's own SHub ([node-access.md](node-access.md)). Register numbers, names and bit ranges are in
[registers.toml](registers.toml) and the generated [registers.md](registers.md). This page says where each fact comes
from and what is still unknown. The older Origin 3000 router is in [../router_nl3/README.md](../router_nl3/README.md),
[../router/README.md](../router/README.md) and [../router_sn1/README.md](../router_sn1/README.md); the Altix 3000 router brick carries a chip of that family
(see "Generations").

Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown.

## Sources and what each gave

- **SGI's Linux platform code** (Linux v5.3, `arch/ia64/sn/kernel/sn2/sn_hwperf.c`,
  `arch/ia64/include/asm/sn/sn2/sn_hwperf.h`, `arch/ia64/include/asm/sn/sn_sal.h`,
  `arch/ia64/include/asm/sn/klconfig.h`, `arch/ia64/include/asm/sn/module.h`, `arch/ia64/include/asm/sn/shub_mmr.h`,
  `arch/ia64/include/asm/sn/geo.h`). Result: the kernel never reads a router register. It sees routers only as
  objects the firmware reports. No register offset of the router or of the node's network interface is defined in
  the v5.3 kernel headers (the 502-line `shub_mmr.h` has none, and the 2.6.24 `shubio.h` defines only the I/O interface's
  own link registers). Everything register-level below therefore comes from the PROM.
- **Published manuals** (SGI printed manuals 007-4823-001 Altix 4700 guide pp.61, 65, 66; 007-4579-001 Altix 3000 guide pp.135
  and 140; the CR-brick and Altix 350 pages already in [../../platforms/sn2/](../../platforms/sn2/README.md)). Result:
  product and port facts only. No manual held states a router register. The Altix 4700 guide pages support the dense
  router module's link LEDs and its 32 NUMAlink channels at 3.2 GB/s each way (second-hand, not re-read).
- **The held SN2 PROM images** (SNPROM 10.54 build 70399, both the SHub 1 and the SHub 2 image; 10.40, 10.11, 4.43
  checked for the same strings). Each carries the register description tables its error and dump code uses, one table
  per chip family. The NUMAlink 4 router's table (names prefixed `R4_`) gives 242 register groups, 753 registers
  counting the eight ports, with every field's bit range. The record layout was parsed by hand (see below), the
  SHub 2 vector send routine decoded with Ghidra (`--sn2-prom`) and every constant in it checked against objdump. Ghidra
  readings are the vector routine and the chip-match functions; the table parse is plain Python over the image.

The register description table (established as a structure, read in full): a register record is a 16-byte entry (name
offset, first field index, field count, register number); a field record is 8 bytes (name offset, high bit, low bit,
flags). 753 registers parse with no gap, and the first register's 25 fields end exactly where the second begins.
Names come from a string pool in the same image.

Flag values carried by the fields (inferred from the fields that carry each): 0 reserved; 1 read-only status; 0xb
read-write; 7 read-write with a bit that looks self-clearing or arming (the reset, software arm, disarm and trigger,
error-detail-clear, test-control, capture-arm, force-debit and
`ARM_FORCE_CB_ERROR` bits and `PORT_PERF_WIN.CLEAR`); 8 and 0xf only the scratch alias registers (8 on the 64-bit and
8-bit aliases, 0xf on the two 1-bit ones). The router table has no flag 9; that value marks the node's
`VEC_STATUS_ALIAS` (node-access.md). The register lists in registers.toml turn this into `r` or `rw` by bit 1
(writable); flag 8 has neither bit, so the `r` recorded for the eight 64-bit and 8-bit scratch aliases is a default,
not a reading, and their access is **unknown** (a PROM store to or load from an alias address would settle it; none has been found).

## Generations (what the "R-brick" family is)

| Router | Part number (bits 27:12 of register 0) | Where | Grade |
|---|---|---|---|
| Origin 3000 router (IP35 family) | `0x3017` | Origin 3000 R-brick; the SHub 1 PROM also carries a match function for this value, and the PROM has an `NL3router` name | the value established in both sets of binaries; that the Altix 3000 R-brick carries the same chip is inferred from the identical value and the guide's "router chip, eight-port crossbar" (007-4579-001 p.135). SAL 5.04's accepted part numbers, its NL3 method table and every register it reaches on one: [the NL3 section](../../software/firmware/snprom/numalink-neighbours.md#numalink-3-router-part-0x3017-what-the-prom-accepts-and-does-to-one) |
| NUMAlink 4 router | `0x239` (569) | Altix 350 router option, 3700 Bx2 CR-brick, 4700 and 450 IRU routers, Dense router module | established: the PROM's per-chip match function compares the identification halfword with 569 and its name entry is `NL4router` |

Which of the two a 3700 R-brick carries is unknown, and the SHub 1 PROM cannot tell: it accepts both `0x3017` and `0x239` (see
[the Altix 3000 short answers](../../platforms/sn2/altix-3000.md#short-answers-3300-and-3700-node-chip-internal-channel-router-generation-smallest-cabling)).
The Altix 350 router option, the 3700 Bx2 CR-brick and the 4700 and 450 IRU routers are NUMAlink 4 (`0x239`).

The PROM dispatches on the chip identification word through a table of per-chip method tables. The SHub 2 images
hold three entries (SHub 2, `0x239`, TIO `0x4422`) in that table, though the SHub 2 image's discovery code also
compares a chip's part number with `0x3017` at six sites (`0xff45b4bc`, `0xff45f2ac`, `0xff465ffc`, `0xff46b930`, `0xff46bf2c`, `0xff4b8f9c`), so it knows the
NUMAlink 3 router part too (whether a shipped SHub 2 system can hold one is unknown: the held product pages list NUMAlink 4
routers for the SHub 2 systems, which suggests inherited code (inferred); the six sites were not decoded, and a SHub 2
inventory listing a `0x3017` router would settle it); the SHub 1 images hold four (SHub 1 `0x4363`, `0x3017`, `0x239`,
`0x4422`). Read in full: the three compare constants in the SHub 2 image and the name each entry returns; the SHub 1
image's four compare constants and the name each entry returns ("SHub", "NL3router", "NL4router", "TIO") were read in
the SAL 5.04 build too ([router access](global-config.md#router-access-from-a-shub-1-node-sal-504)), so the pairing of
`0x3017` with `NL3router` and `0x4422` with `TIO` is established there, not inferred.

The NUMAlink 3 router's own register table (`RR_` names) is in the SHub 1 images and is recorded field by field on
[the NUMAlink 3 router page](../router_nl3/README.md). The SHub 1 PROM reaches an NL3 router with the same port-block
formula (`((p+1) & 0xe) << 15 | ((p+1) & 1) << 11`, read in `0xffa64d10`, `0xffa642e0` and the SAL runtime's hwperf
table of `0x10000` to `0x40828`); what it does with each register is in
[the NL3 section](../../software/firmware/snprom/numalink-neighbours.md#numalink-3-router-part-0x3017-what-the-prom-accepts-and-does-to-one).

## How software reaches the router

**Linux (established).** There is no router driver and no router MMIO. `sn_hwperf.c` asks the firmware for a list of
objects with the SAL call `SN_SAL_HWPERF_OP` (`0x02000050`) and prints them in `/proc/sgi_sn/sn_topology`. An object
is a 128-byte name, a 128-byte location string, flags (belongs to this partition, shared) and a port count. Routers
are recognised by name only: a name containing `NL4Router` is a NUMAlink 4 router, `NL3Router` a NUMAlink 3 router and
any other name with `Router` an old one. For each object `SN_HWPERF_ENUM_PORTS` returns an array of
{port, connected object id, connected port}. A node's ports and a router's ports are walked the same way, which is how
the kernel finds the router next to a node and the nodes behind it (the nearest-node search). Link protocol is printed
as `LLP3` when either end is an NL3 router and `LLP4` otherwise; the kernel's own comment says it does not read the link
configuration registers, because a NUMAlink 4 router can be configured to speak the NUMAlink 3 protocol.
Router locations use the same geoid text as nodes (`rack`, brick-type letter, bay, with `^slot` on bladed systems).
`SN_HWPERF_GET_MMRS` and `SET_MMRS` take an object id and an array of {address, data} pairs and are executed by the
firmware; what an address means for a router object is not defined in the kernel. **unknown**.

`SN_SAL_IROUTER_OP` (`0x02000043`) is not the NUMAlink router. "IRouter" there is the generalised system controller
channel (open, close, send and receive subchannel packets to the L1 and L2). Do not read the name as router
registers (`sn_sal.h`, established).

**Kernel's view of brick type (established, `klconfig.h` and `module.h`, v5.3).** Router boards are class `0x30`:
`KLTYPE_ROUTER 0x31`, `KLTYPE_META_ROUTER 0x33`, `KLTYPE_REPEATER_ROUTER 0x34`; the module brick-type list has
`MODULE_RBRICK` as type 1. Whether SN2 kernels use these classes for the Altix routers: no use was found in the files
read; the header is shared with the Origin 3000 era. **unknown** for SN2.

**Firmware (established, SHub 2 PROM).** The PROM sends vector requests with its own routine, described in
[node-access.md](node-access.md). One routine does both a node-local read (route 0, a plain read of the node's own
global MMR window) and a read across routers (nonzero route). Route layout, status codes and the lock are there.

## Router address space (established as a map; roles inferred from names)

The register number is the 32-bit value that goes in the `ADDRESS` field of the vector request (bits 34:3 of the
request, see node-access.md). The table shows these blocks:

The register number's bits 27:24 select a block in every register the table lists (established as a pattern of the
numbers; that they are hardware block selects is inferred): 0 the router's local block, 1 the global and debug
registers, 2 the arbiters, 8 to 15 ports A to H.

| Number range | Contents | Grade |
|---|---|---|
| `0x0` to `0x48` | status and revision (`0x0`), global parameters 0 and 1 (`0x10`, `0x20`), the L1 mailbox: `ASIC_TO_L1_STATUS` (`0x30`), `ASIC_TO_L1_DATA` (`0x38`), `L1_TO_ASIC_STATUS` (`0x40`), `L1_TO_ASIC_DATA` (`0x48`) | established (numbers); inferred (role) |
| `0x1000` to `0x1098` | ten scratch registers, each followed by an alias one doubleword up | established; the aliases look like write-zero and set-zero variants (the SHub 1 table's `RR_SCRATCH_REG0_WZ` and `_SZ` names are the NUMAlink 3 equivalent), inferred |
| `0x2000` to `0x2060`, `0x2700` | local-block first-error and error registers, the local-block test-point select | established |
| `0x1002700` | `LB1_TEST_POINT_SELECT_512`, the second local-block test-point select (diagnostic) | established, name and number from the PROM table |
| `0x2002700`, `0x2002720`, `0x2002740`, `0x2002760`, `0x2002780`, `0x2002800` | arbiter and queue test-point selects `ARBL`, `ARBR`, `CDQ0` to `CDQ3` `_TEST_POINT_SELECT_512` (diagnostic) | established, from the PROM table |
| `0x4000` to `0x6000` | local-block dateline and pre-age, `PIO_TIME_OUT` (`0x4020`), 16 multicast translation entries (`0x4e00` to `0x4e78`), multicast destination table, reply-gather buffer and configuration, four destination vectors, then the local and global routing tables at `0x5000` and `0x6000` | established; "local block" read as the router's own port, inferred |
| `0x1001900` to `0x1001938` | real-time-clock source and control, throttle interval, time, status and skip, debug-port configuration, v-bit emulation | established |
| `0x1003000` to `0x1003100` | hard, soft and port reset, protection configuration, per-port reset masks at `0x1003020 + 8 * port`, port performance window | established |
| `0x1004000` to `0x1008080`, `0x1080000` to `0x1190080` | trigger and sampling facility, test-point selects and compares, debug data, stop-clock control, performance-profile and trigger-pattern registers | established; diagnostic, no guest use found |
| `0x2000010` to `0x2000680` | per-port virtual-channel credit initial counts (four channels per port, and for the two arbiters), ageing rates, throttle enables | established |
| `0x8000000 + 0x1000000 * port` | the eight port blocks, A to H (below); the PROM's port number n = 1 to 8 gives block `0x7000000 + n * 0x1000000` | established |

The register table names only the first word of an array (the multicast destination table at `0x4e80`, the reply-gather
buffers at `0x4f00`, the local-block tables at `0x5000` and `0x6000`, each port's three route tables), so registers.toml lists
one register there; the lengths come from the PROM's loops ([global-config.md](global-config.md)).

Port block (offsets from the port base, established): local routing table `+0x0`, global routing table `+0x1000`,
neighbour table `+0x1800`, parameters `+0x1840`, spray direction and four spray command masks `+0x1848` to `+0x1868`,
link-layer configuration `+0x1888`, test control `+0x1890`, link state `+0x1898`, the two error words `+0x18a0` and
`+0x18a8`, capture words `+0x18b0` to `+0x18c0`, credit `+0x18c8`, debit `+0x18d0`, credit state `+0x18d8`, packet
count `+0x18e0`; error summary, first error, report mask `+0x2200` to `+0x2218`, error detail `+0x2000`, detail clear
`+0x2100`; test-point select `+0x2700`; performance configuration `+0x7000` with 37 counters to `+0x7138`. The SHub 1 PROM's
router insert routine (`0xffa67220`) also writes 1 to `+0x2208` of each port: `PORT_ERROR_CLEAR`, which the PROM table omits and SGI's IST register table lists as clearing
the port's error summary (established). The IST table also has `LB_ERROR_CLEAR` at `0x2018`, a write-one-clear alias of
`LB_ERROR_SUMMARY`.

Table sizes are **established** from the loop bounds of the PROM's table writer and table dump: the local table 512
doublewords (`+0x0` to `+0x1000`), the global table 256, the neighbour table 8 ([global-config.md](global-config.md)).

Routing table entries (established for the fields): local and global tables hold `VALID` (bit 63) and a direction
field (`DIR0`, bits 4:0, in the port tables); the local-block tables use `DIR1`; the neighbour table holds `VALID` and
a 14-bit `NEIGHBOR_ID` (bits 13:0), which is as wide as a NASID the Altix address map allows. What a direction value
selects is partly known: in the PROM's tables a router or SHub entry is a turn count (0 to 7 for a router, 0 or 1 for a
SHub), `0xf` is "no route", and 0 and 4 are terminal codes at the last hop (Short answers below; established as what the SHub 1
route programmer writes, inferred for the SHub 2 route calculation). Unknown: how the router chip decodes a value
(the codes for the local block and for "no route"), and the SHub 2 route calculation `0xff4663d0` itself (its SHub 1
counterpart `0xffa5a670` was read); the loops that write the tables were read ([global-config.md](global-config.md)). Reading the SHub 2 routine, or a
router register document, would settle them.

## Identity and link reads

- **Register 0 (established, field positions; both PROM readings).** `CHIP_REVISION` bits 31:28, `PART_NUMBER` 27:12,
  `MFG_ID` 11:1, bit 0 `FORCE1`. SGI's IST register table gives `MFG_ID` as `0x024` (IBM) and bit 0 as 1 (established). The PROM's link check reads this word with a vector read and stores
  bits 27:12 and 31:28 as the chip's part number and revision, then picks the chip's method table
  from the part number. The same word carries `PORTA_LINK_UP` to `PORTH_LINK_UP` at bits 32 to 39, `INPORT` 43:40 (the
  port the request came in on, inferred), `POSITION` 47:44, per-port error flags `PORTA_ERROR` to `PORTH_ERROR` at bits
  48 to 55, `LB_ERROR` 56 and `LOCAL_POK` 57 (power ok, inferred). A router model must return `0x239` in bits 27:12 or
  the PROM treats the object as an unknown chip. The SHub 1 PROM reads this word at address `0x1_0000_0000`, not 0, so
  a model must answer that address with register 0 (inferred; how the chip decodes bit 32 is unknown,
  [node-access.md](node-access.md#shub-1-sal-504-the-vector-request-as-the-image-sends-it)).
- **Revision.** The PROM prints it as `Chiprev=%d`. No value is checked against a minimum in the functions read.
- **Router serial number ("NIC").** The PROM prints `rtr_box_nic` and `rtr_mfg_nic` among the fields of a router's
  configuration record (SHub 2 SAL 10.40 image, strings at file offset `0x1e356a` and `0x1e3582`, next to `rtr_flags`,
  `rtr_vector` and `rtr_port[%d]`). Those are the field names of the public Linux router record in the klconfig
  header (`rou_box_nic`, the NIC of the containing module; `rou_mfg_nic`, an offset to the manufacturing NIC string;
  `arch/mips/include/asm/sn/klconfig.h`), so the print is a dump of that record, inferred from the matching names.
  It is not a router register read. No NUMAlink 4 register is named for a serial number. How the record's NIC fields
  are filled for a NUMAlink 4 router is unknown: the Origin 2000 router has a one-wire master at `0x38`, the Origin 3000
  router's number comes from a request to its L1 ([router_sn1](../router_sn1/README.md)), and the geoid of a NUMAlink 4
  router comes from its L1 over the mailbox (Short answers), so the L1 is inferred as the source. The code that stores
  the fields was not read; reading it in SHub 2 SAL 10.54 would settle it.
- **Link state seen from a node.** A node's link is up when its LLP state field `LINK_RESET_STATE` reads 9 (inferred
  from the SHub 1 PROM's use: it is the only value that lets the port continue; the field is named in the PROM
  table). The router's own view is `LLP_STATE` in each port block (send and receive finite-state machine states and
  `LINK_RESET_STATE`) and the link-up bits in register 0. **The encodings of the state fields are unknown** beyond the one value 9 above; the send and receive state values and the other `LINK_RESET_STATE` values would be settled by the chip-error and link-retrain code in the SN2 PROM ("Link retrained after %d ms", `intcon_chklink`), not read here, or by a router register document.

## Router addressing (what a node puts in the request)

Established from the SHub 2 PROM's vector routine (constants cross-checked): the request carries a 64-bit route of
sixteen 4-bit nibbles. The routine takes the first nibble, subtracts one and puts the result in the request's `NI_PORT`
bit, so the first nibble is 1 or 2, the node's network port number 1 or 2 (it has two; `SH*_NI0` and `SH*_NI1` in
node-access.md). The remaining nibbles go to the route register, shifted down four bits. Each following nibble of this vector route is
the absolute output port at the next router, not a turn count (established that the SHub 1 PROM stores
absolute ports in the vector route, inferred that the router reads them so; the PROM prints them as "Outgoing route" and "Return route"
([boot-sequence.md](../../software/firmware/snprom/boot-sequence.md)); the SHub 2 routine has the same shape, inferred;
the PROM's "path 0x%lx" and "Max vector length 16 exceeded" messages agree: sixteen nibbles are sixteen hops). The
direction values in the routing tables are a different thing: turn counts, below in "Short answers". When only the first nibble is set, the route register would be zero
and the routine puts `0xf` in nibble 8 of it (bits 35:32); what that terminator means is **unknown** (it is a route-register
value, not the table entry `0xf` meaning "no route"; no source ties the two). What would settle it: the router's vector
decode, which no held image shows, or a route-register capture from a real router. The port letters
A to H in the router's tables are port numbers 0 to 7; the PROM prints router ports as a number (`router %d port %d`)
and the R-brick's rear connectors as 1 to 8 or A to H (007-4579-001 p.140), so the 1 to 8 numbering of the Origin
3000 router formula and the A to H lettering name the same eight ports (inferred, from the guide's connector list).

What the PROM builds on top (names from its strings; behaviour inferred unless the page says otherwise): a discovery
crawl that reads register 0 of each neighbour, counts chipsets, routers and I/O chipsets, assigns `metaid`s and NASIDs
(fat-tree depth check, "meta router" and repeater checks, "connects to %s, expected %s", "check NUMAlink cabling"),
computes routes (`Outgoing route`, `Return route`, "routing table" prints), then writes the routing tables, partition
fences and the real-time-clock distribution (`R4_RTC_SOURCE`). A node with no peer skips all of this (established in
[../../software/firmware/snprom/boot-sequence.md](../../software/firmware/snprom/boot-sequence.md)). For SHub 2 images
the router configuration routines are `nl4r_init_global`, `nl4r_config_global` and `nl4r_config_port` (error text
"error on vector access"), `nl4r_fence_ports` (takes the router lock, fences ports, releases it) and `nl4r_mip_clear`
(clears "MIP" state when a link goes down, using SHub bits `0xd`, `0xe`, `0xf` of the PROM's own flag word). What values
they program, read in full for the first and third (SHub 2 SAL 10.54): `nl4r_init_global` writes zero to the local-block
first-error (`0x2000`), error summary (`0x2010`), first-error (`0x2020`), report mask (`0x2030`) and error detail
(`0x2050`, `0x2060`) registers, writes `0xc000000000000000`
(`FORCE_EN` and `CLEAR`) to `PORT_PERF_WIN`, and sets `FREE` in all sixteen reply-gather buffers (`0x4f00` to
`0x4f78`, stride 8). It also copies the node's clock period into `RTC_INTRN_CNTRL` (`0x1001908`), sets the local-block clock select to `0xf` and writes a timestamp to `0x2008`; the write order and the rest are in [global-config.md](global-config.md). `nl4r_config_port` takes a port number n and, at `0x7000000 + n * 0x1000000` plus the port-block
offset, zeroes the error summary and first-error words, writes 1 to the error-detail-clear register, zeroes both link
error counters, and writes `0x5c0000000006` to the error-report mask: the retry, check-bit and sequence-number count
non-zero bits, `EXTEND_TURN_ERR`, `RCV_LINK_RESET` and `RCV_WARM_RESET`. Because the base is `0x7000000 + n *
0x1000000`, port block A (`0x8000000`) is n = 1: the PROM numbers ports 1 to 8, as the Origin 3000 router does. The
middle routine, `nl4r_config_global`, is read in [global-config.md](global-config.md): it locks the router, runs
`nl4r_init_global`, and sets the real-time-clock source select of each connected port; it writes no routing table.
The tables are written by a separate routine, also described there.

## Short answers: direction nibble, reply types, lock sequence, mailbox and identity

Questions asked by people modelling a router for the Altix 350 and Bx2 PROMs (SHub 1 SAL 5.04, SHub 2 SAL 10.54). Details, addresses and grades are on the linked pages.

- **What direction nibble does the PROM write for a NUMAlink 4 router port?** The value in a routing-table entry is a *turn count*, not a port number: for each router on a route, the entry in the previous chip's table is `(output port - input port) modulo the next chip's port count` (8 for a router, 2 for a SHub), and `0xf` in a table entry means "no route". This is the table direction field; the nibbles of the vector route a node sends (above) are absolute output ports. The two end-of-route values are 4 when the next object is a node and 0 when it is a router, written by the node method (`0xffa5e510` in the SHub 1 image, `0xff46a580` in the SHub 2 image, same first instructions) and the router method (`0xffa67650`, `0xff471420`), which stores nothing in its own local or global tables for a neighbouring router and files the destination in its neighbour table instead. The SHub 1 route calculation is `0xffa5a670` ("Calculating routes", 3,936 bytes); its SHub 2 counterpart `0xff4663d0` is 3,920 bytes and was not read for the turn arithmetic, so equality with SHub 1 there is **inferred**. What the receiving chip does with 4 and 0 is **unknown**. Detail: [the terminal hop values](global-config.md#the-terminal-hop-values-0-and-4).
- **Which reply types does a router return to a vector request?** The node's vector status reports `TYPE` 0 for a good read, 1 for a good write, and 4, 5 or 6 for failures. The SHub PROMs treat 4 and 5 as link errors ("Hub NI saw too many link errors", results -4 and -5) and 6 as a protection error ("Hub got protection err from rtr", -6); any other type, an overrun or a mismatch of address or tag is -2 or -3, and no reply after eight attempts is -7. Which of 4, 5 and 6 a route error produces is unknown: the PROM only maps each type to a message. It would be settled by the SHub 2 image's vector-status decoder (not in this checkout), or by a capture of a vector request with a bad route (a physical read, which needs owner approval). Established as the PROM's own decoding; the hardware names of the types are not in any image. Full table: [node-access.md](node-access.md).
- **What lock sequence precedes a router access?** A plain vector read or write needs no router lock. The node side takes its own software vector lock first (lock number 9 with a 5,000,000 tick limit on SHub 1; the SHub 2 routine takes the equivalent in `0xff419e80`) and polls the node's vector busy bit. Changing a router is done under the router lock: repeat a vector read of `SCRATCH3_ALIAS` (`0x1038`) until bit 0 reads clear, then do the reads and writes, then write 0 to `SCRATCH3` (`0x1030`); the limit is 10,000,000 time units, and a failure prints `router lock of %I failed`. A read of the alias probably sets bit 0 (inferred; the PROM
  cannot tell a test-and-set from plain storage, so either gets a model through). Details: [the router lock](global-config.md#the-router-lock).
- **What is the router mailbox handshake and what does a reply look like?** The router's L1 mailbox is four registers: `0x30` (transmit status; the PROM waits while bit 0 is set, read as busy, inferred), `0x38` (transmit data), `0x40` (receive status, bit 0 set means a word is waiting; the PROM writes 0 to it at start and after taking each word) and `0x48` (receive data). Bytes go eight to a word, first byte in bits 7:0, padded with `0x7e`. The frame is the L1 request frame (flag `0x7e`, header, address word, request code, argument count, arguments, FCS-16 with escapes for `0x7e` and `0x7d`). A reply frame carries header byte `0x20 | subchannel`, a four-byte big-endian status (0 good, negative failure), a one-byte argument count and then the arguments (integer: tag 0 and four bytes big-endian; raw bytes: tag `0x80 | n` and n bytes; string: tag 1 and text with a NUL). For the three requests the PROM makes, a good reply has status 0 and one integer (`0x0003` gives two: the rack and bay word, then the brick type character; `0x0013` the slot; `0x000e` the slab). Silence for 3 s parks the boot processor. An emulator run saw the SHub 1 PROM send `0x0003`, `0x000e`, `0x0013`,
  `0x000e` (the first `0x000e` comes from the module-id step, which asks for the slab only for some brick type letters). Established for the access sequence and the requests; **established** for the reply framing, which comes from our notes on the SN2 L1 PROM 1.62.1, not from a capture of a router answering; status bits of `0x30` and `0x40` other than bit 0 are unknown. Sources: [the mailbox section](../../software/firmware/snprom/numalink-neighbours.md#the-routers-l1-mailbox-s2-row-6) and, for each request's reply, the sysco repository's `software/firmware/l1/sn2-prom-link-1.62.1.md`.
- **Where does a NL4 router's slot and geoid come from during discovery?** From the router's own system controller, not from the router ASIC and not from its port or position: the PROM sends request `0x0003` (module: rack and bay and brick type, packed into bits 31:0), `0x0013` (slot, low 4 bits into bits 45:42) and `0x000e` (slab, low 4 bits into bits 35:32) through the mailbox above and builds the geoid from them with kind 3. The only things taken from the ASIC are the part number, the entry port and `POSITION` (which picks the router's role, not its identity). A non-zero `SCRATCH0` (`0x1000`) read first means "already advertised": the PROM then uses that word instead of asking. Established; see [the object-count page](../../software/firmware/snprom/numalink-object-count.md#where-a-routers-identity-comes-from-established).

## Read on a real R-brick

The router of an Altix 350, with the SHub on port A, was read over the L2 and with SGI's `errdmp`, one dump with the
machine at the EFI shell on SAL 4.56. These are the contributor's unpublished reads, reported by the QEMU `sgi-origami` commits 904ccfc59d76 and
2a5f25844d5c; the dumps are not held here. Field names are those of SGI's register list (Internal Support Tools 3.24,
`sscope` 1.62.0, `nl4rtr_01_mmrs.pm`, sha256 `c7263dd1ee07ccea060790e7d0313e04ca1a5fdf039217a0e50940bdf8532bb2`), which
agree with the PROM's table.

- Register 0 reads `0xf101_1023_9049`: bit 0 set, `MFG_ID` `0x24`, part `0x239`, revision 1, `PORTA_LINK_UP` (bit 32),
  `INPORT` 1, `POSITION` `0xf`, the nine error bits clear and `LOCAL_POK` (bit 57) 0 (inferred for that brick).
- `GLOBAL_PARM0` and `GLOBAL_PARM1` read `0xf009` and `0x1f` (inferred; values after firmware set-up).
- A port's `LLP_STATE` reads `0x514e` with a neighbour and `0x7f3` without; an empty port was also read as `0xbf3`
  (inferred).
- All seven open ports have `POWER_NOT_OK` (bit 0) set in both the error summary (`+0x2200`) and the first-error word
  (`+0x2210`), after the PROM's clears (inferred).
- The error-clear registers in [registers.toml](registers.toml) explain the PROM's write of 1 to `+0x2208`
  of each port: it clears `POWER_NOT_OK` there.

No reading is a reset value.

## What an emulator author can rely on

1. To get the SHub 1 PROM through discovery a router model needs the vector protocol on the node side and, on the router
   side: register 0 (also when read at address `0x1_0000_0000`); the L1 mailbox, answered (silence parks the boot
   processor after 3 s); `SCRATCH0` reading 0 until written; the lock alias `0x1038` with bit 0 clear when free;
   `GLOBAL_PARM0` bits 23:16 and `PROTECTION_CONFIG` reading 0; bit 0 of each port's `+0x2200` clear; and storage for
   what the PROM writes (inferred from what the PROM reads and tests,
   [the neighbour page](../../software/firmware/snprom/numalink-neighbours.md#address-bit-32-and-the-router-registers-the-prom-reads-before-writing-sal-504)).
2. The register numbers, names and bit positions in registers.toml are as the PROM names them. Reset values are
   **unknown**: the PROM table gives none, and the IST table's reset column is zero in every register.
3. Link and timeout counts (`SEND_DEADLOCK_TO_VAL`, `DEADLOCK_TO_VAL`, `TAIL_TO_VAL`, the LLP `MAXRETRY` and
   `NULLTIMEOUT`, credits) are tuning values; their units are not stated anywhere read.

What the PROM programs into a router, in order, and how the Altix 350 attaches modules to one or two routers: [global-config.md](global-config.md). Open items are listed in [../../questions/numalink4-router-open.md](../../questions/numalink4-router-open.md).

## Checks against the sources

- Offsets of the `R4_` table were checked three ways: the first register's field range runs to the second's first
  field, no two registers share a number, and the eight port copies of each port register are a constant 0x1000000
  apart except the per-port registers in the global block, which keep a constant stride of 8, 0x10 or 0x20 (one family,
  `D_COUNT_INIT`, is irregular and is kept as eight separate registers).
- The vector routine's constants (`0x10067080`, `0x10067100`, `0x10074000`, `0x10074100`, the `0x1c8` operation code,
  the poison value written to the read-data register, the 1,024-try polls) were read twice, once in the decompiler
  output and once in the objdump listing of the image.
- The chip-match functions (`0xff4a9540`, `0xff4af370`) compare `0x239`; the state-word register number is 4096 for the
  router and `0x901d0080` for TIO ([node-access.md](node-access.md)). The global-initialisation routine is at
  `0xff4c7c40` and the port-configuration routine at `0xff4c8580`; their table writes are listed in
  [global-config.md](global-config.md).
- All 753 registers of the SHub 2 10.54 `R4_` table agree with registers.toml: every number, every non-reserved
  field's bit range and flags value, and the `r`/`rw` derivation from the flags (5,323 fields, no mismatch). The
  block-select pattern (bits 27:24) holds for all 753: blocks 0, 1, 2 and 8 to 15.
- In the NUMAlink 3 `RR_` table, global registers `0x0` to `0x48`, `RR_VECTOR_HW_BAR` at `0x8000` and the port-block
  offsets (PARMS `0x10000`/`0x10800`, ERROR_CLEAR +0x88, tables +0x100/+0x200) match the port-block formula.
- Not read: the 10.40, 10.11 and 4.43 tables (only the strings are known to be present); SAL `hwperf_op` and any ProPack module's
  use of router registers; 2.6.x and ProPack kernel files.
- The SHub 1 PROM's `VEC_RDDATA`, `VEC_RETURN` and `VEC_STATUS` sit at the same relative positions as SHub 2's with a
  `0x1_0000_0000` bias, but `VEC_DATA`, `VEC_PARMS` and `VEC_ROUTE` are `0x1000` lower (`0x1_1006_6000` against
  `0x1006_7000`; node-access.md). The field layouts agree except the status register's source field, which is 14 bits in
  SHub 1 and 16 in SHub 2.

## Check against SGI's IST register table

The register list is checked against `nl4rtr_01_mmrs.pm` from the IST 3.24 support tools (`defs-compare`, table
revision 01). All 762 registers match by number, with no field layout difference. It added the nine error-clear
registers the PROM table lacks. Its names differ only where this map folds the eight ports into one indexed register.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Router address space](#router-address-space-established-as-a-map-roles-inferred-from-names) and [registers.md](registers.md) (names, numbers and bit ranges are read from the SN2 PROM's register description table: established, cited per row in the Source column; the grade column takes only established, inferred or unknown) |
| reset values | Unknown: no source gives a cold-reset value (a real router gives [running values](#read-on-a-real-r-brick)); the SHub 1 PROM reads a few registers before writing them ([what it relies on](#what-an-emulator-author-can-rely-on)); would be settled by a router register document or a read of an unconfigured router with the owner's approval ([questions](../../questions/numalink4-router-open.md)) |
| bring-up sequence | [global-config.md](global-config.md) |
| interrupts | Unknown: whether the router raises any interrupt or unsolicited message; none of the PROM, the node-access path or the kernel reads one, so it is polled through vector requests and the router's L1 mailbox ([How software reaches the router](#how-software-reaches-the-router)); would be settled by a router register document or the SAL error-handling code |
| DMA and descriptor formats | Not applicable: the router carries packets and mailbox words and holds no descriptors or DMA engine |
| byte order | [Vector registers](node-access.md#vector-registers-established-names-numbers-field-positions-from-the-prom-tables-both-generations) and [Route format](node-access.md#route-format-route-layout-established-hop-semantics-inferred): registers are 64-bit vector reads and writes; the one byte order stated is the L1 mailbox's, first byte in bits 7:0 ([Short answers](#short-answers-direction-nibble-reply-types-lock-sequence-mailbox-and-identity)) |
| error behaviour | [Short answers](#short-answers-direction-nibble-reply-types-lock-sequence-mailbox-and-identity) (reply types 4, 5 and 6; which type a route error produces is unknown, settled by the SHub 2 vector-status decoder or a capture) |
| timing and ordering | [The router lock](global-config.md#the-router-lock) and [Short answers](#short-answers-direction-nibble-reply-types-lock-sequence-mailbox-and-identity) (lock sequence) |
| revision differences | [Generations](#generations-what-the-r-brick-family-is) and [global-config.md](global-config.md#shub-1-against-shub-2) |
| software expectations | [What an emulator author can rely on](#what-an-emulator-author-can-rely-on) |
| pixel formats and arithmetic | Not applicable: the router carries packets, never pixel data |
| algorithms | [The table writer](global-config.md#the-table-writer-method-slot-0x1d8-0xff471a80) and [the route entry a hop writes](global-config.md#the-route-entry-a-hop-writes-method-slot-0x1e0-0xff4733a0) for the turn-count arithmetic |
| errata and driver workarounds | Unknown: no workaround or erratum is found in the PROMs read; would be settled by a router revision guide or the ProPack kernel's `sn_hwperf` code ([questions](../../questions/numalink4-router-open.md)) |
| board wiring | [Altix 350: how modules attach to routers](global-config.md#altix-350-how-modules-attach-to-routers-007-4660-002) and [Generations](#generations-what-the-r-brick-family-is) |

Checklist: complete

## Cold read

Last read at 5fc579d8 on 2026-12-25: 1 gaps fixed, 4 hardware-only, 10 model approximations listed below.

- Revision reads 1; the page had no value. The contributor's unpublished reads show a real router's register 0 [reads revision 1](#read-on-a-real-r-brick) (inferred).
- `POSITION` reads `0xf` (ordinary router); the R-brick's pin values are unknown.
- Bits 0 and 57 read 1 and bits 11:1 and 56:48 read 0; only the name `FORCE1` suggests a value (bit 0).
- Registers read 0 until written and reset clears them; most read-only and self-clearing fields are plain storage.
- The other scratch aliases, and writes to `0x1038`, are refused, although the table marks the one-bit aliases writable.
- A refused access gets no reply and no reply type; the hardware's types are unknown.
- Route tables are stored and unused; requests forward by route nibbles.
- The mailbox transmit status always reads idle, and the L1's answers (both CR-brick routers alike) are configured stand-ins.
- Ports 1 to 8 are taken as connectors A to H in order.
- A route is limited to 15 hops, the model's network port limit.

Read against the QEMU `sgi-nl4-router` device and its manual page at sgi-origami 632d1149b12c.
