# L1 and ELSC system controllers (host-visible side)

Also known as / searched as: L1, L1 controller, system controller, ELSC (Origin 2000), brick controller, MSC (Altix 350), `l1.o`, `l1_command.o`, `elsc.o`, `brl1`, `uart_putc`, `get_L1_baud`, `sc_open`, 57600 baud, UART at `0x9000000030000000`.

Mode: **no-spec** (see [references/documents/specs.md](../../references/documents/specs.md): no specification is held). The L1 (Origin 3000-class bricks, IP35
build) and the ELSC (Origin 2000-class modules, IP27 build) are microcontrollers that sit beside the node controller. They
are not memory-mapped devices of their own; the host sees them through three paths, all read here:

1. a 16550-style UART in a node-local window, used by the IP35 kernel to exchange framed packets with the brick's L1;
2. the same kind of UART on the router chip, reached by vector packets (the console path of a router brick);
3. the IP27 board's I2C master, over which the ELSC takes command packets.

The register, request-code and ELSC facts on this page are read from IRIX 6.5.30 objects: `IP35/usr/cpu/sysgen/IP35boot/l1.o` and `l1_command.o` (relocatable, cited by
offset), and `IP27/usr/cpu/sysgen/IP27boot/elsc.o` (same). The public SGI Linux header `asm-ia64/sn/ksys/l1.h` (v2.5.0, history tree snapshot 381ab1f5; sources
and grades on [host-link.md](host-link.md#sources-and-grades)) was read afterwards for names and conflicts only.

Census: [census/](census/census.md) (`census.tsv`, `census-sites.tsv`, `fields.tsv`, `context.tsv` for the UART window;
`router-uart-sites.tsv` for the router path; `command-sites.tsv`, `command-values.tsv` for the request codes and
`task-sites.tsv` for the task byte), configs
[`l1.json`](../../tools/configs/l1.json), [`l1-commands.json`](../../tools/configs/l1-commands.json),
[`l1-tasks.json`](../../tools/configs/l1-tasks.json), header [`generated/c/l1.h`](../../generated/c/l1.h).

## What this census covers, and what it does not

- The node-local UART rows come from the window scan: 98 access sites in `l1.o`, plus 20 in the local block window
  (`+0x20`, `+0x30100`, `+0x604200`, `+0x800090`, `+0x800098`; `get_myid` reads `+0x20`). The scan needed one extension, the config key `or_is_add`: the
  controller's registers are reached as a window constant plus a register offset or-ed in, and the stock scan did not follow
  an `ori` on a window pointer. The key is off by default and set only for this chip.
- The router UART path and the request codes are call-argument censuses (see [../router/README.md](../router/README.md)).
- The data bytes `0x7e` and `0x44` the census lists for `+0x80` are the frame flag and the console type byte stored by `brl1_send_console_packet`; the other constants in [registers.md](registers.md) are masks whose meaning is read only where this page names it.
- The L1 packet payloads (what each request returns) are not decoded here: only the codes the host sends.
- The L2 and the "L3" are named only by address-type constants in the public header; no held IRIX routine addresses them.
  What they are, and how a host reaches them, is on [../l2/README.md](../l2/README.md) and [../l3/README.md](../l3/README.md).
- The packet header, message body, subchannels and the SN1 IA-64 and SN2 hosts of the same UART are on
  [host-link.md](host-link.md); that page also covers the Linux reading of this register file.
- Reset values: unknown for every register. No code relies on a register's value before writing it; the one read-first access, `uart_init` polling line-status bit 6, tests a status bit and is not a power-on default.

## Node-local UART (IP35, `l1.o`)

The base is the 64-bit literal `0x9000000030000000` plus the node number shifted left 33 (the halfword at +0 of the port
record, `dsll32` by 1). The scan lists the offsets from that base. Every access is a 64-bit load or store of the low byte
(`ld`/`sd` with `andi 0xff` after a read), at an 8-byte stride; the bytes behave like a 16550 register file indexed 0 to 5
(inferred from the tests below; the 16550 names are the public part's, a hypothesis for this chip). IRIX reaches the file only through this node-indexed address. Whether the same offset in the local special-space form (`+0x10000080` in place of `+0x30000080`, an alias a model may choose to decode) also reaches the UART is unknown; IRIX does not use it, the QEMU manual page `l1.rst` reports that the Origin 300 field diagnostic monitor writes its console there when booted headless (seen in a model run only), and no held source settles it; a Bedrock register map that names the special-space alias would.

Grades in the tables of this page are **established** and **inferred** (see [AGENTS.md](../../AGENTS.md)): **established** means the offset or code, access width and use are read in the cited routine; **inferred** means a role taken from a routine name, from the 16550 hypothesis or from a sibling; what the shipped IRIX code or a public header expects is established as software behaviour, not read from hardware; "established for the access, inferred for the role" splits the two. **Public-header agreement** means the public Linux header gives the same name and value (a cross-check, not a source). "Established for the code, the header names the role" in the request table means the code is read from the call and the role is the header's.

| offset | 16550 role (inferred) | access | what the code does | grade |
|---|---|---|---|---|
| `+0x80` | data, divisor latch low | rw | `uart_putc` (`0x24`, 40 bytes) stores one byte from the port record's output buffer; `uart_getc` (`0x4c`, 92 bytes) returns the low byte; `uart_init` writes the divisor low byte here while `+0x98` bit 7 is set. | established |
| `+0x88` | interrupt enable, divisor latch high | rw | `uart_init` writes the divisor high byte, later the constant 1; `uart_intr_enable` (`0x374`) ors in its second argument; `uart_intr_disable` (`0x4d4`) ands with its second argument. Both clear bit 7 of `+0x98` first. | established |
| `+0x90` | FIFO control (write), interrupt identity (read) | rw | `uart_init` writes 1 then 7; `brl1_intr_poll` and `brl1_intrd` read it and test mask 0x6, then bit 2 (calls `brl1_receive`) and bit 1 (calls `brl1_send_cont`). | established for the access, inferred for the 16550 encoding |
| `+0x98` | line control | rw | `uart_init` writes 0x80, later 3. | established |
| `+0xa0` | modem control | w | `uart_init` writes 0x22 once. | established |
| `+0xa8` | line status | r | `uart_getc` masks 0xd and 0x1 and 0xc; `brl1_send_chars` and `brl1_send_console_packet` test bit 5; `uart_init` tests bit 6 before reprogramming, with a timeout. | established |
| `+0x800090` (local block) | pending-interrupt modify (`PI_INT_PEND_MOD` in the Hub source): clear level | w | `brl1_intr_poll` (`0x1de4`) writes 4 | established for the access; inferred for the role on Bedrock (the Hub source clears a pending bit by writing its level without bit 8, and sets it with bit 8; Bedrock is a sibling) |
| `+0x800098` (local block) | `PI_INT_PEND0`: pending interrupts | r | `brl1_intr_poll` tests bit 4 (mask 0x10) before servicing; `brl1_intrd` unblocks interrupt bit 4 on exit. | established for the access and the register name (IP35 PROM register table); established for bit 4 as the UART interrupt in the Hub source, inferred on Bedrock |

- Other offsets the same routines touch are Bedrock registers, not controller registers: the real-time counter `+0x30100`
  and the clock period `+0x604200` (bits 13:4) are read by `uart_init`, `rtr_uart_putc` and `rtr_uart_init` to build a timeout. They are described in [../bedrock/README.md](../bedrock/README.md).
- `per_hub_init` (see [../bedrock/README.md](../bedrock/README.md)) stores 15 at `0x9000000030000000` plus `8 * slice + 192`;
  that block sits above the UART registers and is not touched by `l1.o`.

## Baud rate and programming sequence (established)

- `get_L1_baud` (`l1.o` `0x0`, 8 bytes) returns the constant 57600 (`dli 0xe100`). `uart_init` (`0xa8`, 716 bytes, read in
  full) takes the baud as its second argument and divides the constant 12,000,000 (`0xb71b00`) by the baud shifted left 4,
  which is the 16550 divisor formula for a 12 MHz clock (inferred as the clock, from the constant). The divisor is 13, which is 57,692 baud; the L1's own `uart` command reports that figure for the node-side port (007-3938-006 pp. 110 to 111, quoted from the QEMU manual page and not re-read here, so unconfirmed).
- `uart_init` order: poll line-status bit 6 (transmitter empty, by the 16550 reading) until it is set or a deadline of 100000
  past the converted real-time counter passes; write `+0x98` = 0x80; write `+0x88` = divisor bits 15:8; write `+0x80` = divisor bits 7:0; write `+0x98` = 3;
  write `+0xa0` = 0x22; write `+0x88` = 1; write `+0x90` = 1, then 7. Ten units of `uart_delay` (a call to `us_delay`)
  separate each write.
- `uart_getc` return values: -3 when none of line-status bits 3, 2 and 0 is set; the received byte when bit 0 is set; -2 when
  bit 0 is clear and bit 2 or 3 is set.

## Router-side UART (IP35, `rtr_uart_*` in `l1.o`)

A router brick has no node-local window to the L1, so `rtr_uart_putc` (`0x634`), `rtr_uart_getc` (`0x784`) and
`rtr_uart_init` (`0x818`) use `vector_read_node` and `vector_write_node` with the register numbers below. The numbers are
the router's second JBUS bank (the public router header names `RR_JBUS1(_D)` at `0x240 + 8 * D`) and follow the same
16550 indexing. The register numbers and access are established from the call arguments; the roles in the table's last column are
inferred from that indexing and from `uart_init`, which the routine mirrors. `rtr_uart_init` (`0x818`, read at its call sites) follows the
order of `uart_init` with one difference: the interrupt-enable index receives 0 where the node-local routine writes 1.

| router register | index | access | use |
|---|---:|---|---|
| `0x240` | 0 | rw | data / divisor low |
| `0x248` | 1 | w | divisor high, then 0 |
| `0x250` | 2 | w | 1, then 7 (FIFO control by the 16550 reading) |
| `0x258` | 3 | w | 0x80, then 3 (line control) |
| `0x260` | 4 | w | 0x22 |
| `0x268` | 5 | r | line status; `rtr_uart_putc` tests bit 5, `rtr_uart_init` bit 6 |

## Packet framing (established, `brl1_send` `0xf0c` and `crc16_calc` `0xc4c`, read in full)

- A frame starts and ends with the byte 0x7e (126). Inside the frame a byte equal to 0x7e or 0x7d (125) is sent as 0x7d
  followed by the byte xor 0x20. The first byte after the opening flag is the caller's type byte (a3 of `brl1_send`); up to
  127 payload bytes follow (`brl1_send` returns the count it took, at most 127).
- The check is a 16-bit CRC: `crc16_calc` (a0 the running value, a1 the next byte) returns
  `table[(a0 ^ a1) & 0xff] ^ (a0 >> 8)` masked to 16 bits. The table is the first 256 halfwords of the object's `.data`;
  all 256 entries equal the standard reflected table for the polynomial `0x8408` (compared entry by entry, the first
  entries being 0x0000, 0x1189, 0x2312, 0x329b). The initial value is 0xffff, the type byte and the payload bytes feed it
  in order, and the complement is sent low byte first, with the same escaping. This is the CRC-16 of the HDLC family.
- `brl1_send_chars` (`0xce8`) drains the staged frame. When the doubleword at record +8 equals 15 it calls `uart_putc`
  directly; otherwise it calls the routine whose address is the doubleword at record +24 (`brl1_init` stores it; that it is
  `rtr_uart_putc` is inferred from the `.srdata` relocations, which hold `uart_getc`, `uart_putc`, `rtr_uart_getc` and a
  fourth routine pointer). On the direct path, when the byte at record +55 is zero it reads line-status bit 5 and stores 16
  there if the bit is set; each byte sent decrements the byte (inferred: bit 5 means a 16-byte transmit FIFO is empty).


`brl1_connect_intr` (`0x2070`) records the CPU in the halfword at +52 of the port record, calls `intr_connect_level`
with level 4 and the interrupt routine, prints a diagnostic on failure and in either case calls `uart_intr_enable` with 1.
`brl1_intrd` ends by calling `intr_unblock_bit` with that CPU and 4. Level 4 is bit 4 of the pending register at
`+0x800098`: the IRIX Hub source numbers pending-register bit 0 as interrupt level 0 and hardwires bit 4 as the UART
interrupt (established for the Hub, IRIX source; the register offsets 0x90 and 0x98 match the Bedrock register table in the
IP35 PROM, [bedrock registers](../bedrock/registers.md), so that Bedrock has the same hardwired bit is inferred). The two
registers are the node-indexed alias (`+0x1800000` plus the register offset,
[bedrock views of one register](../bedrock/README.md#views-of-one-register-offsets-in-this-table-the-header-and-other-documents))
of the pending-modify register (0x90) and `PI_INT_PEND0` (0x98); this page keeps the low 24 bits.

## Request codes sent to the brick controller (IP35, `l1_command.o`)

Every request is built by `sc_construct_msg` and sent through `sc_command_kern`. The census reads the request code
(sixth argument) and task (fifth argument) at each of 28 call sites; the target address at each of the 30 `sc_open` calls is
`0x0ffff000` in 21 and `0x4ffff000` in two (the I/O brick path). The other seven (`sc_command_interp`, `iobrick_rack_bay_type_get`, `iobrick_sc_version` and the four `peer_iobrick_` routines) pass an address the scan could not resolve. `elsc_display_line`'s request is also computed, as the line number plus 4100. The public header encodes the
address as type, rack, bay and task fields with type 0 for an L1 and 4 for an attached I/O brick: `0x4ffff000` has type 4,
and `0x0ffff000` has type 0 with both rack and bay fields set to all ones, which the header calls "local" (inferred).
All sites use task 6 except `sc_command_interp`, which uses task 3; the header names task 3 the command interpreter and
task 6 general requests (agreement).

| request | caller (`l1_command.o`) | header name | grade |
|---|---|---|---|
| `0x0` | `sc_command_interp` | `L1_REQ_EXEC_CMD` (interpret an ASCII command) | established for the code, the header names the role |
| `0x1` | `elsc_debug_get` | `L1_REQ_RDBG` (read debug switches) | established, public-header agreement |
| `0x3` | `_elsc_rack_bay_type_get`, `elsc_cbrick_type_get`, `iobrick_rack_bay_type_get`, `peer_iobrick_type_get` | `L1_REQ_RRBT` | established, public-header agreement |
| `0x5` | `sc_version`, `iobrick_sc_version` | `L1_REQ_FW_REV` | established, public-header agreement |
| `0x8` | `iobrick_get_sys_snum` | `L1_REQ_SYS_SERIAL` | established, public-header agreement |
| `0x9` | `elsc_partition_get`, `peer_iobrick_partition_get` | `L1_REQ_PARTITION_GET` | established, public-header agreement |
| `0xb` | sent by the stock IP35 PROM 6.210 only (two routines, entries `0x1fc57398` and `0x1fc5e878`), not by the kernel | none | partition-record flag: a two-bit non-volatile field whose nonzero answer makes the PROM fetch a record from the L2 and then send `0x1006`; the answer is `0` on a one-chassis machine (established, PROM listing; that it is the PROM side of the `partdb` and `partmgr` path is inferred, see [partitioning](../../platforms/ip35/partitioning.md)) |
| `0xa` | `sc_portspeed_get`, `peer_iobrick_portspeed_get` | `L1_REQ_PORTSPEED` | established, public-header agreement |
| `0xc` | `iobrick_attached_bricks` | none | established; role inferred from the name |
| `0xe` | `elsc_slab_get` | none | established; role inferred from the name |
| `0x1002` | `elsc_cons_subch` | `L1_REQ_CONS_SUBCH` | established, public-header agreement |
| `0x1003` | `elsc_cons_node` | `L1_REQ_CONS_NODE` | established, public-header agreement |
| `0x1004`, `0x1005` | `elsc_display_line` (line number plus 4100) | `L1_REQ_DISP1`, `L1_REQ_DISP2` | established, public-header agreement |
| `0x1006` | `elsc_partition_set`, `peer_iobrick_partition_set` | `L1_REQ_PARTITION_SET` | established, public-header agreement |
| `0x1009` | `elsc_led_set` | none (the header has `0x1007` for the event subchannel) | established; role inferred |
| `0x100a` | `elsc_evt_unreg` | none | established; role inferred from the name |
| `0x100c` | `sc_set_system_state` | none | established; role inferred from the name |
| `0x2001` | `elsc_system_reset` | header: `0x2001` is `L1_REQ_PCI_UP`, `0x2000` is `L1_REQ_RESET` | established that this routine sends `0x2001`; role inferred from the name and from the L1 firmware, which serves `0x2001` as the reset (established); the header's numbering matches no firmware held, see below |
| `0x2005` | `elsc_pwr_off` | none | established; role inferred from the name |
| `0x2006` | `elsc_pwr_cycle` | none | established; role inferred from the name |
| `0x2007`, `0x2008` | `elsc_ody_expander_get`, `elsc_ody_expander_set` | none | established; role inferred from the name |

Conflict: the IP35 kernel sends `0x2001` for a system reset, and the L1 firmware 1.44.0 of IRIX 6.5.30
serves `0x2001` as the system reset in every package (0, 1, 2, 3 and 5) and lists no handler for `0x2000`; so does the
package 3 image of the Internal Support Tools 3.24 disc (established, sysco `software/firmware/l1/request-codes.tsv`,
handler `0xffe1335a` in the Origin 300 package). The public header, which comes from the later Altix-class tree, gives
`0x2000` to a full reset, `0x2001` to PCI power-up, `0x2002` to PCI power-down and `0x2003` to PCI reset. Every one is the
shipped number minus one (the shipped L1 serves `0x2002` to `0x2004` as PCI operations A to C, and the kernel's PCI verbs
below follow the same order: up, down, reset). The header's numbering matches no firmware held, so the shipped code, not the header,
is the request map for IP35 bricks; which firmware generation uses the header's numbers is unknown and an L1 image or a
request capture from that generation would settle it.

The I/O-brick PCI power and reset routines (`iobrick_pci_pwr`, `iobrick_pci_slot_pwr`, `iobrick_pci_bus_pwr`,
`iobrick_pci_slot_rst`, `iobrick_pci_bus_rst` and the `peer_` forms) send no numeric request of their own. Each formats an
ASCII command and passes it to `sc_command_interp` (task 3, request `0x0`): `pci <bus> <slot> <verb>` for a slot, or
`pci <bus> <verb>` for a whole bus when the slot argument is -1. The routine takes the verb from its request-code argument,
which only selects a string: `0x2002` gives `u` (power up), `0x2003` gives `d` (power down) and `0x2004` gives `rst`
(reset) (established: `iobrick_pci_pwr` `0x2874` and `peer_iobrick_pci_pwr` `0x2fa4` read in full, the three format and verb
strings at `.rodata` `0x4a0`, `0x4b0`, `0x4c0`, `0x4c4` and `0x4c6`). The slot and bus power wrappers pass the caller's
selector (`0x2002` or `0x2003`) through; the reset wrappers pass `0x2004`. The L1 1.44.0 command table has the matching rows (`pci <number> u|d|rst`
and `pci <number> <number> u|d|rst`), which is the other end of the same exchange (established, sysco
`software/firmware/l1/command-table.tsv`). The numbers `0x2002` to `0x2004` are the numeric requests the same L1 serves for
PCI operations A to C, which the kernel does not send.

## IP27 ELSC: command packets over the I2C master (`elsc.o`)

- `elsc_command` (`elsc.o` `0x464`) builds a packet in a local buffer: a length byte n (the length of the command string),
  the n command bytes, and a final byte equal to the negated sum of the length byte and the command bytes. It sends the n+2
  bytes with `i2c_master_xmit_recv`, passing the node number (the halfword at record +0) and the constant 8 as the next
  argument (inferred: the controller's bus address; the I2C master routines are the Hub junk-bus ones described in
  [../hub/README.md](../hub/README.md)), and a receive buffer of 96 bytes. The response is accepted only when its length
  byte plus 2 equals the received count, the count is at least 2 and the length byte is below 96; the data bytes plus the
  length byte plus the trailing byte must sum to zero modulo 256.
- Return values: -100 when the transfer count differs from the request length (read from the first check after the call),
  -112 for a response length or format fault, -111 for a checksum fault, 0 otherwise. The shipped message table lists "Response
  packet checksum error" and "Response format error" for the last two; which index each code selects was not read.
- The `_elscuart_*` and `elscuart_*` routines do not touch a device: they keep a 128-byte ring in the record and call
  `elsc_command` and `elsc_parse` to carry console text (read: `_elscuart_flush` `0x1e34` formats the pending bytes with
  `sprintf` and sends them through `elsc_command`).

## Open

The host-protocol questions (L2 routing, console baud, no-argument requests) are in [questions/l1-l2-l3-host-protocol.md](../../questions/l1-l2-l3-host-protocol.md); the full list is [questions/README.md](../../questions/README.md). Open from this page: which firmware generation uses the public header's request numbering (an L1 image or a request capture of that generation would settle it), the reset values and the UART part (see the behaviour checklist), and the L2 addressing ([../l2/README.md](../l2/README.md)).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Node-local UART](#node-local-uart-ip35-l1o), [router-side UART](#router-side-uart-ip35-rtr_uart_-in-l1o) and [registers](registers.md#registers) |
| reset values | Unknown: no code reads a register before writing it, so no reset value is established (see [what this census covers](#what-this-census-covers-and-what-it-does-not)); would be settled by naming the UART part and reading its datasheet (the 16550 roles are inferred; no held source names the part) |
| bring-up sequence | [Baud rate and programming sequence](#baud-rate-and-programming-sequence-established) and [what a model of the link needs](host-link.md#what-a-model-of-the-link-needs) |
| interrupts | [Node-local UART](#node-local-uart-ip35-l1o) (interrupt identity, `+0x800090` clear and `+0x800098` pending) and [the SN2 host path](host-link.md#the-sn2-host-path) |
| DMA and descriptor formats | [Framing](host-link.md#framing), [message body](host-link.md#message-body) and [chunk transport](irouter-chunk-transport.md#where-the-chunks-sit-established); the UART has no DMA, the packets are byte-wise |
| byte order | [Message body](host-link.md#message-body) (big-endian integers) and [chunk transport](irouter-chunk-transport.md#where-the-chunks-sit-established); the UART registers are 64-bit accesses of the low byte, see [node-local UART](#node-local-uart-ip35-l1o) |
| error behaviour | [Response](host-link.md#response) (status codes), [reassembly state and errors](irouter-chunk-transport.md#reassembly-state-and-errors-established) and [`uart_getc` return values](#baud-rate-and-programming-sequence-established) |
| timing and ordering | [Baud rate and programming sequence](#baud-rate-and-programming-sequence-established) (write order, `uart_delay` between writes, 100000-unit deadline) |
| revision differences | [Firmware images and releases](../../software/firmware/l1-sysco/firmware-images.md#releases), [text commands by release](text-commands.md#releases) and [Fuel brick-type reply](fuel-l1-brick-type.md#1-the-reply-to-request-0x0003-established-1440-and-1481) |
| software expectations | [What a model of the link needs](host-link.md#what-a-model-of-the-link-needs) and [request codes sent to the brick controller](#request-codes-sent-to-the-brick-controller-ip35-l1_commando) |
| pixel formats and arithmetic | Not applicable: a system-controller UART and message protocol with no pixel data |
| algorithms | [Packet framing and the CRC-16](#packet-framing-established-brl1_send-0xf0c-and-crc16_calc-0xc4c-read-in-full) |
| errata and driver workarounds | Unknown: no read source names an erratum or a workaround for the UART or the protocol; would be settled by an SGI L1 firmware release-note document (none held: Library searches on 2026-12-13 and 2026-12-24 for L1 release notes found no such document, the second with a backend down) |
| board wiring | [Console and L1-to-L2 connectors of the IP53 family](console-connectors.md) and [where the UART is](host-link.md#where-the-uart-is) |

Checklist: complete

## Cold read

Last read at 31e299e75343 on 2026-12-24: 5 gaps fixed, 4 hardware-only, 12 model approximations listed below. Partial: whether IRIX `brl1_receive` accepts a flag directly after a flag (not decoded at `0x1348`, see [host-link.md](host-link.md#framing)).

- UART reset values: the model zeroes LCR, IER, MCR, scratch and divisor and reads LSR `0x60`, MSR `0x10`, identity `0x01` (page: unknown).
- Line status is always `0x60` plus data-ready: no FIFO depth, no error bits, so the `uart_getc` `-2` path never runs.
- Receive buffer is 4096 bytes and a full buffer drops the frame (page: hardware FIFO depth unknown).
- The divisor is stored but not used: no character time, transmit is immediate, no baud effect.
- Identity reads only `0x01`, `0x02` and `0x04`; line-status, modem-status and FIFO-timeout causes are not modelled.
- Modem status at `+0xb0` always reads clear-to-send set (page: IRIX never reads it).
- The UART also answers at the local special-space alias `+0x10000080` (page: unknown whether silicon does).
- Interrupt output goes to Bedrock pending bank 0 bit 4 on both processor interfaces (QEMU manual page: no source says which interface silicon targets).
- Requests `0x2002` to `0x2004` (PCI operations A to C) return `-100` on the IP35 L1 model; the page says shipped firmware serves them.
- Request `0x3` with no configured brick identity returns `-104`; no page in this repository documents such an error reply (the firmware takes the type from board records or a configuration selector, [brick-type-reply.md](brick-type-reply.md)).
- Request `0xa` (port speed) answers `0` (400 MHz) unless the machine sets `port-speed-first`; the firmware computes it from stored settings bits whose factory values are unknown ([link rate check](../../software/firmware/ip35/prom-io-link-rate-check.md#what-the-l1-side-does-with-request-0xa-established-for-l1-firmware-1440)).
- The routed (IRouter) `brick` reply on the IP53 family names only types `0x37`, `0x39` and `0x51` (the console command also names `0x38`); [text-commands.md](text-commands.md) lists 29 names.
