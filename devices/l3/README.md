# L3 system controller (a console host, not a controller)

Mode: no-spec. The "L3" is the third level of SGI's system-controller naming. In the shipped Origin 3000 and Altix
products it is a PC that runs SGI's controller software, so it has no firmware, registers or boards of its own. This
page records that and how the L3 reaches the controllers. Grades follow [AGENTS.md](../../AGENTS.md).

Sources: SGI, *SGIconsole Hardware Connectivity Guide*, 007-4340-003, printed pp. 1 to 7 (cited as read); *SGI L1 and
L2 Controller Software User's Guide* 007-3938-005 p. 8; *SGI Altix 3000 User's Guide* 007-4579-001 p. 71; Linux v2.5.0 `include/asm-ia64/sn/ksys/l1.h`; Linux v5.3 single files listed in [../l1/host-link.md](../l1/host-link.md); sysco
[`software/firmware/controllers.md`](https://github.com/jamesbraid/sysco/blob/main/software/firmware/controllers.md) and [`references/irix-files.md`](https://github.com/jamesbraid/sysco/blob/main/references/irix-files.md) for the held software. The wire format is read from SGI's Altix ICE 3.23 i386 Linux `l1cmd` and `l2cmd` (package `snxsc_firmware` 1.60.4, unstripped; addresses below are in `l2cmd`).

## What the sources say

| Fact | Grade and source |
|---|---|
| The address field in every controller message has a type nibble: 0 L1, 1 L2, 2 L3, 3 attached C-brick, 4 attached I/O brick. The header's comment says the target "could actually be L2, L3, not just L1". | established that the field and its type values exist (public Linux `l1.h`); established that IRIX sends to types 0 and 4 from the kernel ([L1 request codes](../l1/README.md#request-codes-sent-to-the-brick-controller-ip35-l1_commando)) and to type 1 from `l2cmd` (sysco [`host-tool-options.md`](https://github.com/jamesbraid/sysco/blob/main/software/userland/host-tool-options.md)); no code in the header, in `l1.c` or in the Linux v5.3 files sends to type 2. SGI's host tools use type 2 as their own sender address, `0x2ffff000` (see [addresses](#sender-addresses)) |
| The product that plays the L3 is the SGIconsole (the manual never says "L3"; the pairing is sysco's, from the held `snxsc_l3` package name, inferred): a host system that manages servers with MSCs, MMSCs, L1s and L2s. With an L2 present it connects to the L2's dedicated Ethernet subnet by one cable and reaches every L2 and, through them, every L1. With only L1s it uses one serial cable to the L1 (Origin 300 and 350 without a NUMAlink module, Altix 350, Onyx 300 and 350 without a NUMAlink module, Origin 3200 without L2). | established for what the SGIconsole connects to (007-4340-003 pp. 3 to 5); inferred for calling it the L3 |
| The guides use "system console" for the same role: an SGIconsole or a dumb terminal on an L2 or L1 console port. The firmware is updated from the console (`flashsc --l2 <ip>`, run on the SGIconsole). | established (007-3938-005 p. 8; 007-4579-001 p. 71) |
| SGIconsole 2.1 manages up to 64 serial-connected systems and 19 Ethernet-connected ones, and is advised for at most 64 partitions. Serial port servers and Ethernet hubs expand the connections. | established (007-4340-003 p. 7) |
| The software is a set of host programs: `l2`, `l2cmd`, `l2find`, `l2term`, the library `libsnxsc` (package `snxsc_l3` 1.62.0) and the `sgil1` USB driver source, from SGI's Internal Support Tools 3.24 disc, plus `flashsc`, which reflashes the controllers. Sysco lists them from the disc's contents; none of these 1.62.0 programs has been read (the `l1cmd` and `l2cmd` of a different disc, Altix ICE 3.23, have: see [messages](#messages-between-a-console-host-and-an-l2)). | established that they exist and what they are named (sysco [`software/firmware/controllers.md`](https://github.com/jamesbraid/sysco/blob/main/software/firmware/controllers.md)); their wire format is not read from those packages ([messages](#messages-between-a-console-host-and-an-l2) comes from the ICE 3.23 client library that is held) |

## How the L3 reaches the controllers

- **To an L2:** Ethernet, to the daemon's TCP ports (sysco [`software/firmware/l2/daemon.md`](https://github.com/jamesbraid/sysco/blob/main/software/firmware/l2/daemon.md) lists 9001, 9002, 9004, 8000
  and 8002 plus a per-copy bias); established there for the L2 side. The sockets carry [the messages below](#messages-between-a-console-host-and-an-l2), with the L2's own
  router packet, sysco [`router-packet.md`](https://github.com/jamesbraid/sysco/blob/main/software/firmware/l2/router-packet.md). The same daemon accepts L1s over the network, so the packet layout is the
  one the L1 firmware uses for its `RouteIRouter` task; inferred.
- **To an L1 with no L2:** USB through the `sgil1` driver (the L1's USB-B port) or an RS-232 console cable (the manual names only the serial cable; the USB route is from sysco). The L1's USB
  side delivers router packets (sysco [`usb-descriptors-routing.md`](https://github.com/jamesbraid/sysco/blob/main/software/firmware/l1/usb-descriptors-routing.md)); established on the L1 side.
- **Through the node:** not at all. A node's kernel and PROM never talk to an L3; they talk to the L1 over the UART
  ([../l1/host-link.md](../l1/host-link.md)).

## Messages between a console host and an L2

Read from the ICE 3.23 `l2cmd`; that other releases match is inferred.

**Ports.** `sn1SCInit` (`0x804a624`) connects to 8000, or 8002 after `sn1SCUseQuiet`; `sn1SCInitL2App` (`0x804a668`) to 9002 or 9004. A port bias is added to each. Established.

**Frame** (`RouterLoadOutput` `0x805729c`, `RouterInput` `0x8056218`). Every message is an 8-byte header and then the payload. Established.

| Bytes | Content |
|---|---|
| 0 to 1 | code, big-endian |
| 2 | message type: `0x10` request, `0x20` reliable request, `0x40` response, `0x80` event, `0x11` and `0x12` disconnect and its reply, `0x14`, `0x18` and `0x21` configuration exchange, `0x24` ping; before the connection is accepted, `0x01`, `0x02`, `0x04`, `0x08` and `0x22` (below) |
| 3 | sequence number on requests and responses |
| 4 | bit 7: the payload is compressed |
| 5 to 7 | payload length, big-endian |

**Payload** (`RouterPack` `0x80577a8`). A list of arguments, each a big-endian word `(type << 24) | length` followed by its bytes. Type 1 is data, padded to 4 bytes; type 0 is a 4-byte integer, copied without byte swapping. Established.

**Compression** (`BuffUncompress` `0x805a010`). The compressed payload starts with the original length, 4 bytes big-endian. In the stream that follows, `0xfe n b` means `n` copies of `b`, `0xfd hi lo b` means a 16-bit count of `b`, and any other byte is itself. The sender compresses only when the peer's configuration asks for it and the result is smaller. Established for the decoder.

**Opening a connection** (`RouterGetConRequest` `0x805950c`). The L2 speaks first, with code 2. Established for what the client accepts and sends.

1. If the L2 wants a password it sends type `0x01`. The client answers type `0x02` with one data argument, the password as a NUL-terminated string (`RouterGetPassword` `0x8059c10`).
2. The L2 accepts with type `0x04`: one data argument holding three NUL-terminated strings and optionally 4 more bytes. Type `0x22` is a refusal.
3. The client answers type `0x08` (`RouterProcessAccept` `0x8059648`): a data argument with a flags word and a group count, then one with its program name, user name, full name and 4-byte IP address, then a group bitmap if it has one.

**Router packets** (`IRouterForwardPacket` `0x8052000`, `IRouterPacketFromRouter` `0x8052288`) travel as type `0x80`, code 0. The first argument is the data string `IR`; each further argument is one whole packet segment, its 16-byte in-memory record followed by the wire bytes, with the header fields big-endian. The receiver rebuilds the list and ignores other events. Established.

### Sender addresses

A packet's wire header carries the destination address word and then the sender's (segment offsets `+0x18` and `+0x1c`). `sn1SCInit` sets the sender to `0x2ffff000`, type 2; `sn1SCInitL2App` sets `0x1ffff000` plus a 5-bit number, type 1. IRIX 6.5.30 `l1cmd` and `l2cmd` load `0x2ffff000` too (at `0x100079f8`). So type 2 names the command-line program on a console host or node, not a controller box. Established for these programs; that no shipped controller takes type 2 as its own address is inferred.

### Direct serial line to an L1

With no L2, `l1d_open` (`0x804db48`) writes `0x0d`, waits 2 seconds, writes `0x18` and reads until `0x18` comes back, then exchanges PPP-framed router packets. Reading `0xff 0xfb` (telnet negotiation) instead is reported as a wrong terminal-server port. Established.

## What a model needs

Nothing, to boot a guest. An L3 matters only when a modelled L1 or L2 must answer software from a console host. The
`l2cmd` program is not only console-host software: IRIX ships it as `/usr/sbin/l2cmd`, so it can also run on a modelled
node (sysco [`host-tool-options.md`](https://github.com/jamesbraid/sysco/blob/main/software/userland/host-tool-options.md)). The reading in the sysco repository ([`software/firmware/controllers.md`](https://github.com/jamesbraid/sysco/blob/main/software/firmware/controllers.md), the L3 row: a PC that runs controller software, no firmware) that the L3 is a PC and not a
firmware target stands; this repository adds only the address-type field and the manual statements above.

## Open

- The body of the three configuration messages (`0x14`, `0x18`, `0x21`: two words are read from one argument) has no named meaning here; reading `RouterProcessConfigResponse` (`0x8056f28`) and the users of those words would settle it.
- No SGIconsole product disc and no `snxsc_l3` program is held. Sysco names the 1.62.0 file set (`l2`, `l2cmd`, `l2find`, `l2term`, `libsnxsc`) from the Internal Support Tools 3.24 disc, which is held only in part (L1 and L2 images and SVF files). Those programs would show whether 1.62.0 differs from the ICE 3.23 client.
- The L1 side of address type 2: L1 1.44.0's compute-brick receiver sends type 1 and type 2 through the same route chooser (established for that receiver; the I/O-brick receiver was not read; sysco [`power-reset-cbrick.md`](https://github.com/jamesbraid/sysco/blob/main/software/firmware/l1/power-reset-cbrick.md) section 1).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | Not applicable: the page states the L3 is a PC running SGI controller software and "has no firmware, registers or boards of its own" |
| reset values | Not applicable: the L3 is a host PC, not a device with reset state |
| bring-up sequence | [Opening a connection](#messages-between-a-console-host-and-an-l2) and [direct serial line](#direct-serial-line-to-an-l1) |
| interrupts | Not applicable: a node never talks to an L3 ([how the L3 reaches the controllers](#how-the-l3-reaches-the-controllers): "through the node: not at all") |
| DMA and descriptor formats | [Messages between a console host and an L2](#messages-between-a-console-host-and-an-l2); the address field's type nibble is in [what the sources say](#what-the-sources-say) |
| byte order | Established: the held Linux `l1cmd` and `l2cmd` (ICE 3.23, `IRouterSetFrameByteOrder`) keep a two-bit byte-order field in bits 1:0 of byte 6 of each packet segment's 16-byte record (offsets here count from the record's start): 1 means network (big-endian) order and 2 little-endian host order (`IRouterInit` `0x8050b48` picks the host's value; `IRouterForwardPacket` converts to 1 before sending), and the routine converts the header halfword at +0x10, the words at +0x18 and +0x1c and the halfword at +0x22 with `ntohs`, `ntohl`, `htons` and `htonl`. The `snxsc_l3` 1.62.0 programs are not held, so whether they match is inferred; reading them or a capture of an SGIconsole talking to an L2 would settle it. The L1 packet fields are big-endian, see [L1 message body](../l1/host-link.md#message-body) |
| error behaviour | Unknown: how the programs report a controller's error status; type `0x22` as a connection refusal is in [messages](#messages-between-a-console-host-and-an-l2). Would be settled by reading the response handling of the held `l1cmd` and `l2cmd` |
| timing and ordering | Unknown: the client's time-outs and how it orders console and controller traffic (the L2 speaks first on a new connection); no node or boot path depends on it ([what a model needs](#what-a-model-needs)). Would be settled by reading the event loop and time-outs of the held `l1cmd` and `l2cmd` |
| revision differences | [What the sources say](#what-the-sources-say) (SGIconsole 2.1 limits, package `snxsc_l3` 1.62.0) and [open](#open) (no newer L3 software held) |
| software expectations | [What a model needs](#what-a-model-needs) |
| pixel formats and arithmetic | Not applicable: a console host with no pixel data |
| algorithms | [Payload compression](#messages-between-a-console-host-and-an-l2) (run-length); serial lines use PPP framing ([direct serial line](#direct-serial-line-to-an-l1)) |
| errata and driver workarounds | Unknown: whether any erratum or workaround exists for the L3 software; none is recorded and a node never contacts it; would be settled by the SGI L3 controller software release notes, not held. |
| board wiring | [How the L3 reaches the controllers](#how-the-l3-reaches-the-controllers) (Ethernet to the L2 subnet, USB or RS-232 to an L1) |

Checklist: complete

## Cold read

Last read at 2968f71f4f19 on 2026-12-24: 5 gaps fixed, 0 hardware-only, 0 model approximations listed below.
