# L2 system controller (Origin 3000 and Altix 3000 racks; the Altix 4700 software L2)

Mode: no-spec. The L2 is a board with its own CPU and firmware, not a memory-mapped device. A node never reads or writes
an L2 register. This page says what the L2 is, what it joins, and how a host reaches it. The L1 side is
[../l1/host-link.md](../l1/host-link.md); the shipped L2 firmware, board contract and daemon are read in the sysco
repository (named at the end). Grades follow [AGENTS.md](../../AGENTS.md).

Sources: SGI, *SGI L1 and L2 Controller Software User's Guide*, 007-3938-005, printed pages 3 to 5, 8 to 19, 50 and 137
to 138; *SGI Altix 3000 User's Guide*, 007-4579-001, pp. 35 to 44, 55 to 58, 62 to 64, 70 to 72; *SGIconsole Hardware
Connectivity Guide*, 007-4340-003, pp. 3 to 5 (printed); Linux v2.5.0 `include/asm-ia64/sn/ksys/l1.h`; Linux v5.3
`snsc.c`, `sn_sal.h`. Also cited in the text: *SGI Origin 3000 Series Owner's Guide*, 007-4240-002; *SGI Altix 3700 Bx2 User's Guide*,
007-4377-002; the Origin 3900 owner's guide, 007-4653-001; *SGI L1 and L2 Controller Software User's Guide*, 007-3938-006; *SGI Altix 4700 System User's Guide*, 007-4823-003 (page numbers where cited). Firmware facts are quoted from sysco and carry its grades.

## What it is

| Fact | Grade and source |
|---|---|
| A supervisor above the per-brick L1 controllers. It controls resource sharing and the L1s of its rack, keeps controller configuration and topology between L1s and other L2s, routes messages between upstream devices (consoles) and downstream ones (L1s), and interprets power sequencing, because bricks must power up in a set order. | established (007-3938-005 pp. 3 to 4, 13) |
| Several hardware L2s in one system are peers. Each propagates configuration to the others and tracks its own L1s. | established (007-3938-005 p. 4) |
| One L2 is mounted at the top of a rack and uses no rack units; rack 001 carries a touch display on its rear door. The display offers power up, power down, reset, NMI and destination selection, and shows the firmware version and serial number (`SGI L2 Controller, Firmware V1.17.7`). | established (007-4579-001 pp. 37 to 44) |
| Ports: four downstream USB ports (an L2 is the USB master; each goes to an R-brick's hub or, with no R-brick, to a C-brick's L1), one 10/100 Ethernet port, a console RS-232 port and a modem RS-232 port at 115 kbaud (the manual's figure; the shipped firmware programs 38,400, see Hardware and firmware, console baud), the touch display, and power from the power distribution strip. | established (007-4579-001 p. 39) |
| The L2 firmware has two parts, a boot image and a kernel image. There is no second copy to fall back to; a bad kernel image is not run, and the L2 can be reflashed from its console port (`flashsc --l2recover`). The L1, by contrast, has a boot image and two images, A and B, and runs the newer valid one. | established (007-4579-001 pp. 71 to 72) |
| Brick names are `rrrbss.p`: rack, brick type letter, slot, and partition when partitioned. A brick's L2-level address is `a.b.c.d:x:y`, the L2's IP address, USB port number and an L1 index (0 is the L1 on that USB cable). The software guide says only that other index values are system and device specific; its `config verbose` example (p. 50) lists attached bricks under higher indexes, an inferred reading. The owner's guide (007-4240-002) is inconsistent about the other values: the prose after `config` (p. 97) gives 1 for an I/O brick attached to the local brick, 3 for an attached C-brick and 4 for an I/O brick on that C-brick; Tables B-7 (p. 269, the L2's `config`) and B-2 (p. 234, the L1's own `config`) give the ranges 1, "2 or 3" and "3 or 4", which overlap at 3; Table B-3 reads the index differently on an I/O brick's L1 (1 to 4 are the C-bricks on its ports A to D); and Table B-2 says only index 0 is valid on an R-brick. Each is the guide's own statement (established as text). L1 1.44.0 keeps a table of ten 0x70-byte records and reports each record's table position as its index byte. Position 0 is the L1 itself; positions 1 to 4 are records received on its peer ports 9 to 12 (selectors 1, 3, 14 and 15 put ports 9, 10 and 11 at positions 1, 2 and 3 and any other port at 4); positions 5 to 9 are the group of five received through node port 1 and positions 10 to 14 the group through node port 2, of which only 0 to 9 fit the table in packages 0, 1 and 2. Each position has one writer, so the table has no overlap at 3 (established for the table layout, sysco `software/firmware/l1/module-table-capacity.md`; established that the L1 sends the index byte array in its reply to the L2's configuration request, sysco `software/firmware/l2/config-request-reply.md`; inferred that the L2's `config` prints this byte, because the display routine was not read). Unknown: how these positions map onto the guide's values, and which of the guide's tables describes a real listing; a real L2 `config verbose` listing with attached I/O bricks would settle it. | established (007-3938-005 pp. 9 to 10; 007-4579-001 pp. 62 to 63; 007-4240-002 pp. 97, 234, 268 to 269) |
| Commands the L2 does not understand pass to the L1s of the current destination (`rack <list> slot <list>`, `partition <n>`; default all racks and slots). The L2 interprets `power`, `config`, `select`, `destination` and similar. | established (007-3938-005 pp. 10 to 13, 137) |
| Operating modes on the console port: L2 prompt, console mode (Ctrl-D, all input to the selected system console) and L1 mode (`l1`, input to one L1); Ctrl-T escapes. The L2 picks the console from two things, the last brick and subchannel that produced output and the brick with the lowest rack and slot; the guide does not say which wins. | established (007-3938-005 pp. 8 to 15) |

## Hardware and firmware, as shipped (quoted from sysco)

Read from the L2 image of IRIX 6.5.30, firmware 1.44.0 (Origin 3000 era; that Altix 3000 runs the same firmware line is inferred, see [open](#open)). Grades are
sysco's.

- PowerPC MPC8xx-family microcontroller (memory-map register `0xfa200000`), a 50 MHz bus, embedded Linux 2.4.7 from a
  read-only cramfs, board contract in `platforms/l2/board-contract.md`. Established there.
- Daemon `l2`, listening on ports 9001, 9002, 9004, 8000 and 8002 plus a bias (`--copy N` adds `10 * N`), reaches L1s
  over USB through the SGI `sgil1` kernel driver (`/dev/sgil1_<n>`, up to 40 devices, a control node
  `/dev/sgil1_cs`), over the network, or over a serial line. USB is the default. Established there
  (`software/firmware/l2/daemon.md`).
- A task registry above the same framing as the L1: tasks the daemon registers for clients include `l2part` 10, `l2flash`
  8 and `l2gui` 6; the partition database lives in the flash top sectors. Established there.
- The L2 keeps partitions as a database from a brick (or a whole rack) to a number 1 to 63, with a 4-bit type index, 6-bit rack and 6-bit slot in the brick identifier and no topology input; whether the L2 or the PROM enforces contiguity or the "specific bricks in each partition" rule above 18 Cx-bricks is unknown (the L2 binary was not searched for a topology test). An L2 `reset` acts on whole partitions: one aimed at a single brick of a partition resets the whole partition (established, `007-4653-001` p. 120). Established for the record format: L2 1.44.0 partition service and manager, read in sysco `software/firmware/l2/partition-record.md` (commit `4b2f695fe9159c0a6aa7b251a1235c8a88aa9a63`).
- **Reply to the PROM's partition-record request (established, L2 1.44.0 and IP35 PROM 6.210).** A task-10 code-1 request (brick in), addressed to destination `0x1ffff00a` (controller type 1, task `0xa`), is answered by one 36-byte segment whose second integer descriptor is the partition number: 0 for an unlisted brick or an unpartitioned mode, never -1. That fits the PROM reader's byte `0x23` and word-at-`0x40` checks ([partitioning](../../platforms/ip35/partitioning.md)). The PROM's request code is 1: both fetch senders (entries `0x1fc57398` and `0x1fc5e878`) call the frame builder at `0x1fc53ae0` with a third argument of 1, which the builder stores as the halfword at +50 of the frame (read in the PROM 6.210 listing; established, the PROM's own code and not a hardware capture).
- Console baud: the Altix 3000 user's guide gives 115 kbaud (007-4579-001 p. 39) and the owner's guide 38.4 kbaud (007-4240-002 p. 81). The shipped firmware programs 38,400 at its second stage: the board-information block holds the word `0x9600`, which is 38,400 written in hexadecimal digits, the kernel maps it to its 38,400 code, and the daemon's session table prints "console port 38400" and offers 9600, 19200 and 38400 for the modem port (established, sysco `platforms/l2/board-contract.md` and `software/firmware/l2/kernel-interface.md`). The first stage's serial setup was traced in sysco ([board contract](https://github.com/jamesbraid/sysco/blob/main/platforms/l2/board-contract.md), clock paragraph): it takes the baud from the same information block but its bus-clock word is the small value 50 where the second stage stores 50,000,000, so its divisor computes to zero and its own rate is not derivable from the code (established, arithmetic on the stored words); the second stage computes a divider field of 81. The generator divides by the field plus one (established, Linux `arch/powerpc/platforms/8xx/cpm1.c`, `cpm_setbrg`, which also assumes 16 times oversampling), so from a 50 MHz clock that is 38,110 baud, 0.8% below 38,400. Whether the hardware can run 115 kbaud is inferred yes for the MPC8xx baud-rate generator (a divider field of 26 gives 115,741 baud, 50,000,000 / (16 × 27); the RS-232 driver's limit is not held); a capture from a real L2 console would settle the first-stage rate.

## What a host sees of it

1. **A node's kernel does not address the L2 directly.** A message from a node goes to its own L1 over the UART, with a
   target address whose type field names L1, L2 or L3 (0, 1 and 2; Linux v2.5.0 `l1.h`; see
   [../l1/host-link.md](../l1/host-link.md)). An L1 forwards a type-1 target to its L2: the compute-brick receiver of L1 1.44.0 sends type-1 and type-2 destinations to one route chooser, which queues the request for the USB host (an L2 attached to that L1) or for a peer slot that leads to an L2, and with no L2 route answers a router error (code -1, detail 8). Established for the Origin 300 compute-brick receiver and the Altix 350 type `O` receiver; the I/O-brick receiver was not read (sysco `software/firmware/l1/power-reset-cbrick.md` section 1 and `sn2-power-time-requests-1.62.1.md`). The destination's type nibble is the field in the public header (established).
2. **On SN2 the PROM mediates.** The kernel's controller pipe is `SN_SAL_IROUTER_OP` ("IRouter") with one subchannel per
   open and 127-byte chunks (`snsc.c`, `sn_sal.h`, Linux v5.3). The kernel names the target by node, not by L2; the PROM
   owns the route. What the PROM itself sends an L2 is read: the text commands `version` (a probe), `p <partition> rst` and
   `p <partition> pwr d`, all to destination word `0x1ffff003` through its own L1, and the L1 answers a routing error when no
   L2 is attached (and the PROM sends `* rst` or `* pwr d` to its own L1 only when its partition is 0) ([software/firmware/snprom/l1-requests.md](../../software/firmware/snprom/l1-requests.md), "Requests after boot"; sysco
   `software/firmware/l2/altix-l2-model.md`). Established for the PROM and for a ColdFire `O` L1. What IRIX user space sends is read: `l1cmd` and `l2cmd` send one text request, an integer 0 then the command text, to destination `0x0ffff003` or `0x1ffff003` (task 3, the L1's command interpreter), through the controller device the tool finds under the hardware graph (`--scdev` names one) or an L2 over the network (established, sysco `software/userland/host-tool-options.md`). The Linux `l1cmd` and `l2cmd` (i386, Altix ICE system-tools disc 3.23) carry the same client library (`sn1SCTextCmd`, `sn1SCReq`, `L1DirectRequest` are in their symbol tables) and find the kernel pipe with `ls /dev/snsc/*c*`, the node `snsc.c` creates (established from the strings; that they send the same text request over it is inferred). A symbol-level read of their write path, recorded in [../l3/README.md](../l3/README.md#open), shows an iRouter frame going through PPP framing to a raw write on a serial device or a TCP socket; that read did not decode the bytes, so the exact bytes a Linux tool writes to the pipe are unknown, and a trace of one `l1cmd` write or a disassembly of that write path would settle it.
3. **Operators and consoles** reach the L2 by the console port, by telnet through the daemon's shell service, or by the
   Ethernet port from an L3 (SGIconsole), which sees every L1 through the L2s.
4. **Firmware** is replaced through the L2: `flashsc --l2 <ip> ... l1.bin all` reflashes L1s, `... l2.bin local` the L2.
   Established (007-4579-001 pp. 71 to 72).

## Which systems have one

| System | L2 | Grade and source |
|---|---|---|
| Origin 3000 series, Onyx 3000, Origin 300 and 350 with NUMAlink module | yes, except an Origin 3200 without one | established (007-4340-003 p. 5) |
| Altix 3700 | yes: standard in the 3700; required in a rack with an R-brick or an L2 touch display, or for remote maintenance | established (007-4579-001 pp. 35 to 36) |
| Altix 3700 Bx2 | no hardware L2. The L1 of a CR-brick or NUMAlink 4 R-brick acts as an L2 emulator when a USB-to-Ethernet adapter is plugged into its type A connector; the adapter goes on the bottom CR-brick (64 processors or fewer) or on named R-bricks in larger systems | established (007-4377-002 pp. 18, 24 to 25, 33 to 35; agrees with 007-4340-003 p. 5) |
| Altix 350 and 330 | none required; an optional L2 joins through the base module's USB type B L1 port | established (007-4340-003 p. 4 for the 350; [platforms/sn2/altix-350.md](../../platforms/sn2/altix-350.md)) |
| Altix 4700 and 450 | no L2 hardware. Every IRU has an embedded Linux system controller. The L1 application always runs. Connecting the IRU's (or a Dense router's) Ethernet connector to a live LAN makes it start the L2 application, which controls several L1s and talks to other L2s. The L1 command `l2` reports whether it runs, and `! init 4` starts it. | established (007-3938-005 pp. 3, 5, 19 to 20; 007-3938-006 pp. 4, 13 to 14; Altix 4700 guide 007-4823-003 pp. 27, 31); established for the 450 only through the shared 007-3938-006 text, its own guide was not read |

The NUMAlink 4 cables carry the 4700's controller traffic between enclosures by low-voltage differential signalling
(007-3938-005 p. 5). Whether that traffic shares the NUMAlink wires or only the cable assembly is **unknown**; an Altix 4700 cable specification or schematic would settle it.

## Open

[../../questions/l1-l2-l3-host-protocol.md](../../questions/l1-l2-l3-host-protocol.md) lists the PROM's routing of L2
traffic, the console-baud conflict and the 4700's LVDS path. No Altix 3000 product L2 image is named as such, so the Altix 3000 L2 firmware is taken to be the 1.x line sysco reads (inferred from the manual's firmware-version strings, 007-4579-001 p. 44: `V1.17.7`; 007-3938-005 p. 5 for the 4700 change). Sysco reads 1.44.0 in full and compares L2 1.62.0, from the Internal Support Tools 3.24 disc for the Altix and L3 console host, against 1.48.0: both cramfs trees hold the same 308 files, 14 differ in content, and the kernel is the same length, so the Altix-era image is the same family (established, sysco `COVERAGE.md`, "L2 (1.62.0 against 1.48.0)"). That an Altix 3000 shipped with that image is inferred.

## Related pages in the sysco repository

`software/firmware/l2/README.md`, `daemon.md`, `l1-conversation.md`, `partition-task.md`, `router-packet.md`,
`platforms/l2/board-contract.md`, and `software/firmware/controllers.md`.

What a model of the L2 needs for an Altix 3700, 3700 Bx2, 4700 or 450, graded and with a ready-to-model list, is in the sysco repository, `software/firmware/l2/altix-l2-model.md`.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | Not applicable: the L2 is a board with its own CPU and firmware, not a memory-mapped device; "a node never reads or writes an L2 register" (page intro) |
| reset values | A node sees none of it (the boot images are listed in [what it is](#what-it-is)). The L2's own reset path, read from the 1.44.0 boot image (established, sysco `software/firmware/l2/image-layout.md` and `platforms/l2/board-contract.md`): the core starts at flash `0xfe000100` with MSR `0x1002`, writes the internal-memory-map register to `0xfa200000`, sets the system-interface, clock and cache registers, programs the memory controller, copies its vectors to RAM, prints a banner on the console UART, checks the second stage's image record (a word sum of zero) and runs it; the second stage copies itself to RAM `0x700000`, brings up PCI and USB, unzips the kernel and jumps to it. A failed check prints `BOOT FAILED` with the recovery steps and halts. Register values after reset are the MPC8xx part's (not held); the board does not document any other reset state |
| bring-up sequence | [What a host sees of it](#what-a-host-sees-of-it) (PROM mediation on SN2, firmware replacement) and [what it is](#what-it-is) (boot and kernel images, `flashsc --l2recover`) |
| interrupts | Not applicable: the L2 raises no interrupt to a node; a node talks to its own L1 over the UART and the L1 forwards, see [what a host sees of it](#what-a-host-sees-of-it) |
| DMA and descriptor formats | [What a host sees of it](#what-a-host-sees-of-it) (messages carry a target address whose type field names L1, L2 or L3) and the router packet in [sysco](https://github.com/jamesbraid/sysco/blob/main/software/firmware/l2/router-packet.md); no DMA is visible to a node. Inside the L2, the boot stages drive the console serial channel and the EEPROM's I2C controller through communications-processor buffer descriptors in dual-port RAM (established, sysco [board contract](https://github.com/jamesbraid/sysco/blob/main/platforms/l2/board-contract.md)); that the part moves those bytes by its serial DMA is inferred from the MPC8xx design |
| byte order | [L1 message body: big-endian](../l1/host-link.md#message-body); that the L2 uses the same packet layout is inferred (see [what a host sees of it](#what-a-host-sees-of-it) item 1) |
| error behaviour | [What a host sees of it](#what-a-host-sees-of-it) item 2 (the L1 answers a routing error when no L2 is attached) |
| timing and ordering | [What it is](#what-it-is) (brick power-up order is interpreted by the L2) and the daemon's ports and conversation in [sysco](https://github.com/jamesbraid/sysco/blob/main/software/firmware/l2/daemon.md) |
| revision differences | [Which systems have one](#which-systems-have-one) (hardware L2 versus the L1 emulating an L2 on Bx2 and the 4700/450 software L2) and [open](#open) (firmware line) |
| software expectations | [What a host sees of it](#what-a-host-sees-of-it) |
| pixel formats and arithmetic | Not applicable: a rack controller with no pixel data |
| algorithms | [What it is](#what-it-is) (power-up ordering of bricks and console selection rules) |
| errata and driver workarounds | [Hardware and firmware as shipped](#hardware-and-firmware-as-shipped-quoted-from-sysco) (the console baud conflict between the manual and the board block) and [open](#open) |
| board wiring | [What it is](#what-it-is) lists the external ports (four USB downstream, Ethernet, console, modem, display). The internal devices and their address windows are in sysco `platforms/l2/board-contract.md`. Unknown: which processor pins carry the serial lines and how the two USB controllers' interrupts reach the processor (that page's U9 and U21); would be settled by decoding the port and interrupt-controller writes against the MPC860 manual, or by a board schematic |

Checklist: complete

## Cold read

Last read at 87d92d76dd36 on 2026-12-24: 7 gaps fixed, 2 hardware-only, 1 model approximations listed below.

- QEMU has no L2 device of its own. The MIPS L1 models offer an `l2` chardev link that a companion process, including the shipped L2 programs under `qemu-ppc`, can serve (`docs/system/mips/sgi/hardware/l1-l2-link.rst`); the Altix machines model no L2 (`docs/system/ia64/altix3000.rst`, `altix330.rst`).
