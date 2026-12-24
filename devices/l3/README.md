# L3 system controller (a console host, not a controller)

Mode: no-spec. The "L3" is the third level of SGI's system-controller naming. In the shipped Origin 3000 and Altix
products it is a PC that runs SGI's controller software, so it has no firmware, registers or boards of its own. This
page records that and how the L3 reaches the controllers. Grades follow [AGENTS.md](../../AGENTS.md).

Sources: SGI, *SGIconsole Hardware Connectivity Guide*, 007-4340-003, printed pp. 1 to 7 (cited as read); *SGI L1 and
L2 Controller Software User's Guide* 007-3938-005 p. 8; *SGI Altix 3000 User's Guide* 007-4579-001 p. 71; Linux v2.5.0 `include/asm-ia64/sn/ksys/l1.h`; Linux v5.3 single files listed in [../l1/host-link.md](../l1/host-link.md); sysco
[`software/firmware/controllers.md`](https://github.com/jamesbraid/sysco/blob/main/software/firmware/controllers.md) and [`references/irix-files.md`](https://github.com/jamesbraid/sysco/blob/main/references/irix-files.md) for the held software.

## What the sources say

| Fact | Grade and source |
|---|---|
| The address field in every controller message has a type nibble: 0 L1, 1 L2, 2 L3, 3 attached C-brick, 4 attached I/O brick. The header's comment says the target "could actually be L2, L3, not just L1". | established that the field and its type values exist (public Linux `l1.h`); established that IRIX sends to types 0 and 4 from the kernel ([L1 request codes](../l1/README.md#request-codes-sent-to-the-brick-controller-ip35-l1_commando)) and to type 1 from `l2cmd` (sysco [`host-tool-options.md`](https://github.com/jamesbraid/sysco/blob/main/software/userland/host-tool-options.md)); no code in the header, in `l1.c` or in the Linux v5.3 files sends to type 2 |
| The product that plays the L3 is the SGIconsole (the manual never says "L3"; the pairing is sysco's, from the held `snxsc_l3` package name, inferred): a host system that manages servers with MSCs, MMSCs, L1s and L2s. With an L2 present it connects to the L2's dedicated Ethernet subnet by one cable and reaches every L2 and, through them, every L1. With only L1s it uses one serial cable to the L1 (Origin 300 and 350 without a NUMAlink module, Altix 350, Onyx 300 and 350 without a NUMAlink module, Origin 3200 without L2). | established for what the SGIconsole connects to (007-4340-003 pp. 3 to 5); inferred for calling it the L3 |
| The guides use "system console" for the same role: an SGIconsole or a dumb terminal on an L2 or L1 console port. The firmware is updated from the console (`flashsc --l2 <ip>`, run on the SGIconsole). | established (007-3938-005 p. 8; 007-4579-001 p. 71) |
| SGIconsole 2.1 manages up to 64 serial-connected systems and 19 Ethernet-connected ones, and is advised for at most 64 partitions. Serial port servers and Ethernet hubs expand the connections. | established (007-4340-003 p. 7) |
| The software is a set of host programs: `l2`, `l2cmd`, `l2find`, `l2term`, the library `libsnxsc` (package `snxsc_l3` 1.62.0) and the `sgil1` USB driver source, from SGI's Internal Support Tools 3.24 disc, plus `flashsc`, which reflashes the controllers. Sysco lists them from the disc's contents; none of these 1.62.0 programs has been read (the `l1cmd` and `l2cmd` of a different disc, Altix ICE 3.23, have: see Open). | established that they exist and what they are named (sysco [`software/firmware/controllers.md`](https://github.com/jamesbraid/sysco/blob/main/software/firmware/controllers.md)); their wire format is not read from those packages (see Open for the client library that is held) |

## How the L3 reaches the controllers

- **To an L2:** Ethernet, to the daemon's TCP ports (sysco [`software/firmware/l2/daemon.md`](https://github.com/jamesbraid/sysco/blob/main/software/firmware/l2/daemon.md) lists 9001, 9002, 9004, 8000
  and 8002 plus a per-copy bias); established there for the L2 side. The message format on those sockets is the L2's own
  router packet, sysco [`router-packet.md`](https://github.com/jamesbraid/sysco/blob/main/software/firmware/l2/router-packet.md). The same daemon accepts L1s over the network, so the packet layout is the
  one the L1 firmware uses for its `RouteIRouter` task; inferred.
- **To an L1 with no L2:** USB through the `sgil1` driver (the L1's USB-B port) or an RS-232 console cable (the manual names only the serial cable; the USB route is from sysco). The L1's USB
  side delivers router packets (sysco [`usb-descriptors-routing.md`](https://github.com/jamesbraid/sysco/blob/main/software/firmware/l1/usb-descriptors-routing.md)); established on the L1 side.
- **Through the node:** not at all. A node's kernel and PROM never talk to an L3; they talk to the L1 over the UART
  ([../l1/host-link.md](../l1/host-link.md)).

## What a model needs

Nothing, to boot a guest. An L3 matters only when a modelled L1 or L2 must answer software from a console host. The
`l2cmd` program is not only console-host software: IRIX ships it as `/usr/sbin/l2cmd`, so it can also run on a modelled
node (sysco [`host-tool-options.md`](https://github.com/jamesbraid/sysco/blob/main/software/userland/host-tool-options.md)). The reading in the sysco repository ([`software/firmware/controllers.md`](https://github.com/jamesbraid/sysco/blob/main/software/firmware/controllers.md), the L3 row: a PC that runs controller software, no firmware) that the L3 is a PC and not a
firmware target stands; this repository adds only the address-type field and the manual statements above.

## Open

The format of the messages between an L3 and an L2 beyond the shared router packet, and whether any shipped product
used address type 2 as a distinct controller, are open (the L1 side is answered: L1 1.44.0's compute-brick receiver sends type 1 and type 2 through the same route chooser, so no L1 treats an L3 target differently from an L2 target; established for that receiver, the I/O-brick receiver was not read, sysco [`software/firmware/l1/power-reset-cbrick.md`](https://github.com/jamesbraid/sysco/blob/main/software/firmware/l1/power-reset-cbrick.md) section 1; what an SGIconsole sends is not read): [../../questions/l1-l2-l3-host-protocol.md](../../questions/l1-l2-l3-host-protocol.md).
No SGIconsole product disc or L3 software newer than 1.62.0 is held. Sysco names the 1.62.0 L3 file set (`snxsc_l3`: `l2`, `l2cmd`, `l2find`, `l2term`, `libsnxsc`) from the disc's contents. The Internal Support Tools 3.24 disc is held only in part: its firmware and CPLD files (L1 and L2 images and SVF files), not the `snxsc_l3` host programs. What is held of the host side is the Altix ICE 3.23 disc's i386 Linux `l1cmd` and `l2cmd`, which link the same client library statically, with symbols (`IRouter*`, `PPPWrite`, `l1d_*`, `sn1SC*`). Reading their write path shows the layering: an iRouter frame goes through `IRouterWritePacket` to `PPPWrite` (PPP framing) to a raw write on a serial device (opened by `l1d_tty_open`; the program finds it with `ls -1 /dev/snsc/*c*`, or opens a TCP connection for an L2). Established; the frame header's byte order is below. Reading `snxsc_l3` itself would settle whether it differs.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | Not applicable: the page states the L3 is a PC running SGI controller software and "has no firmware, registers or boards of its own" |
| reset values | Not applicable: the L3 is a host PC, not a device with reset state |
| bring-up sequence | Unknown: what the L3 software exchanges with an L2 or L1 when it opens a link, before its first request, is not read; would be settled by reading the connect path of the held `l1cmd` and `l2cmd` (see [open](#open)). No node boot path depends on it ([what a model needs](#what-a-model-needs)) |
| interrupts | Not applicable: a node never talks to an L3 ([how the L3 reaches the controllers](#how-the-l3-reaches-the-controllers): "through the node: not at all") |
| DMA and descriptor formats | [What the sources say](#what-the-sources-say) (the address field with its type nibble) and the shared router packet in [how the L3 reaches the controllers](#how-the-l3-reaches-the-controllers) |
| byte order | Established: the held Linux `l1cmd` and `l2cmd` (ICE 3.23, `IRouterSetFrameByteOrder`) keep a two-bit byte-order field in bits 1:0 of byte 6 of the iRouter frame header: 2 means network (big-endian) order and 1 the sender's host order (little-endian from an i386 host), and the routine converts the header halfword at +0x10, the words at +0x18 and +0x1c and the halfword at +0x22 with `ntohs`, `ntohl`, `htons` and `htonl`. The `snxsc_l3` 1.62.0 programs are not held, so whether they match is inferred; reading them or a capture of an SGIconsole talking to an L2 would settle it. The L1 packet fields are big-endian, see [L1 message body](../l1/host-link.md#message-body) |
| error behaviour | Unknown: how an L3 reports or handles controller errors is not read; would be settled by the same `libsnxsc` reading or an SGIconsole capture; see [open](#open) |
| timing and ordering | Unknown: how the L3 orders its console and controller traffic; the page records only that no node or boot path depends on it ([what a model needs](#what-a-model-needs)); would be settled by the SGI L3 controller software, which is not held. |
| revision differences | [What the sources say](#what-the-sources-say) (SGIconsole 2.1 limits, package `snxsc_l3` 1.62.0) and [open](#open) (no newer L3 software held) |
| software expectations | [What a model needs](#what-a-model-needs) |
| pixel formats and arithmetic | Not applicable: a console host with no pixel data |
| algorithms | Unknown: whether the L3 software computes anything of its own (the page records none); would be settled by the SGI L3 controller software, which is not held. |
| errata and driver workarounds | Unknown: whether any erratum or workaround exists for the L3 software; none is recorded and a node never contacts it; would be settled by the SGI L3 controller software release notes, not held. |
| board wiring | [How the L3 reaches the controllers](#how-the-l3-reaches-the-controllers) (Ethernet to the L2 subnet, USB or RS-232 to an L1) |

Checklist: complete

## Cold read

Last read at 31e299e75343 on 2026-12-24: 5 gaps fixed, 0 hardware-only, 0 model approximations listed below. Partial: whether any shipped product used address type 2 as a distinct controller, and the L3-to-L2 message format beyond the shared router packet.
