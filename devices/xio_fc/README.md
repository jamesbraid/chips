# Datasheet: SGI XIO Fibre Channel board (XT-FC-2P / X9-FC-2P family, Adaptec AIC-1160)

Also known as: XT-FC-2P (030-0927-00x, Origin 2000, Origin 200 and Onyx2), X9-FC-2P (013-2119-00x, Octane and Octane2
XIO slot), SGI XIO Fibre Channel board, Adaptec AIC-1160 / AHA-F950 core, IRIX `fcadp` driver, `xt_fc_2p` product.

Also searched as: `xt_fc_2p_O`, chip marking AIC-11606 (internal name "Emerald"), PCI `0x9004:0x1160`, "Fibre Channel
AIC-1160" in `hinv`, the `adpfc` code the `fcadp` driver is built from, unit `xio_fc`. Both internal names have a shipped basis:
"Emerald" is in the symbol `sh_setup_emerald_software` of the unstripped `fcadp` objects (6.5.30), and `adpfc` is the directory component of the build paths those objects carry (the source's own file names are not used here).

Status: **research draft, not independently reviewed.** This sheet records what
reverse engineering of the shipped IRIX driver (disassembly of the `fcadp` objects),
the public IRIX 6.5.7 source of that driver and public evidence establish about **SGI's native XIO Fibre Channel host adapter**,
a general SGI part used by any IRIX machine fitted with the board. The Discreet Stone
framestore is one consumer of it. There is no public programming manual for the
controller, so the register and command contract below is derived from the `fcadp` driver.

This is the native XIO board (Adaptec AIC-1160, IRIX `fcadp` driver). It is a
**different controller** from the QLogic PCI FC card that IRIX reports as "Fibre
Channel QL2200A"; the two are not interchangeable.

## Answers to common questions

Each row gives the short answer and the section that holds the evidence.

| Question | Short answer | Section |
|---|---|---|
| What must bank-4 register 0x63 read, and what makes attach fail before any microcode load? | Any byte whose value with the two low bits cleared is 0xbc, 0x2c, 0xfc or 0x6c (the two low bits are ignored). Anything else, including 0, makes the driver mark the controller dead and print "error -2 in getting config" | [Config collection](#config-collection-the-first-chip-access-after-attach--gates-before-any-reset), [register row 0x63](#chip-host-register-map-primary-window-bar-0) |
| What else can stop attach before the microcode load? | The pause acknowledge at 0x22 (an unbounded spin), the TCB-count probe (error -1), and nothing else: register 0x62 is write-only, the chip revision and ID are not tested. After config collection the init gates are the sequencer load check, the BIST byte and the RAM test | [Config collection](#config-collection-the-first-chip-access-after-attach--gates-before-any-reset), [Attach failure codes](#attach-failure-codes) |
| What produces "error -2 in getting config" for each `scsi_ctlr` node, and is a SEEPROM or config query involved? | The link-speed check on 0x63 only. The SEEPROM is read later. The controller and its `hinv` entry exist before the check, so each port prints it | [Attach failure codes](#attach-failure-codes) |
| What do the unsolicited-receive TCBs with control byte 0x21 = 1 ask the chip to do, and where is the completion handle? | Hold a receive buffer for a frame nobody asked for. Buffers: frame header at 0x24, next-TCB link at 0x44, payload at 0x58. Handle at 0x68 | [Unsolicited-receive TCBs](#unsolicited-receive-tcbs-control-byte-1) |
| What is the primitive TCB? | A separate 128-byte host block with its own layout (not one of those three, not in the ring), completed as handle 0 | [Primitive TCB](#primitive-tcb-loop-primitive-requests) |
| What makes "LIP READY" (0x25 bit 0) true, and what does a primitive completion look like? | The chip raises it when its mainline microcode is ready to hand over to the loop microcode. A primitive completes as a done-queue entry with handle 0 | [Order of events](#order-of-events-at-attach-and-on-a-lip), [Primitive TCB](#primitive-tcb-loop-primitive-requests) |
| When is the LIP TCB posted, and how is it delivered and completed? | After the three receive TCBs and the primitive request, only after LIP READY. It is copied into on-chip TCB RAM, not posted through the ring or the doorbell | [Order of events](#order-of-events-at-attach-and-on-a-lip), [LIP TCB delivery](#lip-tcb-delivery-execution-and-completion-what-the-chip-must-do) |
| What does the driver wait for between the LIP microcode start and its reset? | Nothing is polled. One 3-second timer, ended by the done-queue entry and its interrupt | [LIP TCB delivery](#lip-tcb-delivery-execution-and-completion-what-the-chip-must-do) |
| What does bit 0x02 of sequencer control 0x00 do? | Sequencer reset: start at program address 0. The driver writes 0x40 (run) then 0x42 | [Register row 0x00](#chip-host-register-map-primary-window-bar-0) |
| Which SEEPROM word 2 value means a media module? | Bit 8 (0x100) says the word is valid; bit 7 (0x80) picks current sensing over voltage sensing. 0x100 and 0x180 are both accepted; which one a real board carries is unknown | [Serial SEEPROM](#serial-seeprom-identity-store) |
| What must the response-block pointer and the residual block hold for a short transfer? | Pointer zero in single-buffer mode, the 3-byte residual at +8, and the done status 0x04 with an FCP_RSP underrun | [Short transfers](#short-transfers-worked-example) |
| What BAR types and sizes does a real AIC-1160 present? | BAR 0 and BAR 3 I/O, 256 bytes each; BARs 1 and 2 one 64-bit memory BAR of 4 KiB; none shown at 4 and 5 in the captured listing; 64 KiB expansion ROM | [PCI BARs of the chip](#pci-bars-of-the-chip) |

## Evidence and grading

Labels: the grade cells use **established** (a manual, public source or capture states it, or it
was read in the shipped driver or the IRIX source, where it shows what the driver needs from the
chip, not what the chip does), **inferred** and **unknown** (the text names what would settle it).
The one-letter marks left in older prose are **E** = established on the disassembled driver,
**I** = inferred and **U** = unknown. "Not re-read" on a row marks a grade carried over from
another reading. Two evidence classes
feed this sheet. Captured real-hardware behaviour (`hinv`, `/etc/ioconfig.conf`, kernel
syslog and board markings) reported by owners on public `comp.sys.sgi.*` newsgroups
establishes identity and IRIX-visible behaviour. `registers.toml` and its generated tables follow the same rule. Binary RE of the shipped `fcadp`
driver objects establishes the PCI front door, register map, firmware-load handshake
and command path.

Every statement rests on one of four things: the IRIX source (S1 below), the shipped 6.5.30 `fcadp` objects
(`hwutil.o:sh_loadnrun_lip`, `hwlip.o:sh_start_lip_sequencer`,
`hwconfig.o:sh_init_hardware`, `fcadp.o:fill_lip_tcb`, `fcadp.o:fcadp_ctlrinit` and
the routines named in place, each cited with its offset), a public document, or a
newsgroup capture. Where a fact is one that only the controller's source could settle
(a reason for a driver choice, a name for a register bit, how the chip itself behaves),
the sheet says so and marks it unknown or inferred with the binary read that would settle it.
Symbol names quoted below (for example `sh_load_sequencer`) and strings quoted from
the objects are what the shipped objects contain, cited as locators. Layouts are
described in prose in this sheet's own words. Names for register bits and fields that
do not appear in the objects are this sheet's role labels, not vendor names.

### Sources

| Tag | Source | Used for |
|---|---|---|
| U1 | comp.sys.sgi `4197CA17.AF164514@kpp.kiev.ua` | "2-port XIO FC card (AIC-1160) - copper"; `hinv`; `fcadp` loop-init syslog |
| U2 | comp.sys.sgi `3BE73104.DDD0B052@sgi.com`, `3BE7154D.6D18F0F3@structbio.vanderbilt.edu` | `/hw/module/N/slot/ioM/fibre_channel/pci/{0,1}/scsi_ctlr/0` hardware-graph paths |
| U3 | comp.sys.sgi `3A0602C2.9D1C6F58@al.com.au` | Octane (IP30) `hinv` with two `AIC-1160` controllers |
| U4 | comp.sys.sgi `3ADB3AC0.D64D9952@xiotech.com`, `lIEB6.468$g3.52088@news7.onvoy.net` | Board markings assy `030-0927003E`, FAB `034-0927-002 rev B`, "Adaptec AIC-11606", SOL 04-20-99; fabric-login behaviour |
| U5 | comp.sys.sgi `3fafc818.0304010217.1b59be6e@posting.google.com` | Marketing name "XT-FC-2P … 2 port Fibre Channel XIO controller for SGI Origin/Onyx2, DB9 copper" |
| U6 | comp.sys.sgi `nicoya-9688D8.14274812022006@shawnews…`, quoting SGI techpubs *Octane2 Duo Installation Guide* | XIO device map; device 13 = PCI module; FC board occupies an XIO quadrant |
| U9 | comp.sys.sgi `362276F0.10A8855F@csd.sgi.com`, `7psh8j$pos$1@nnrp1.deja.com`, `89sdal$42k$1@nnrp1.deja.com` | FC disks/LUNs presented as SCSI targets on an `AIC-1160` controller; multi-board use; O2000/O2100 |
| D1 | Discreet *Smoke 5.0 Installation Guide* pp. 103, 106 | "SGI XIO Fibre Channel board" in the Octane2 XIO slot for the R-series; `hinv` "AIC-1160, revision 2"; `xt_fc_2p_O` product |
| M1 | SGI *Fibre Channel PCI Option Board and XIO Option Board User's Guide*, part 007-3633-006 (techpubs; issues -005 and -006 are titled User's Guide, issues -002 to -004 Owner's Guide; later boards in 007-4240-001/-002). Table 1-4 (printed p. 10), printed pp. 10-17 | Marketing codes, board part numbers, supported platforms, required IRIX, connectors, the no-fabric and Class 3 / FC-AL-only limits. It does not name the controller chip and gives no registers |
| B1 | Shipped IRIX `fcadp` driver archive `usr/cpu/sysgen/IP30boot/fcadp.a` (6.5.30; cross-checked `IP27boot` and `IP35boot`), members `fcadp.o hwconfig.o hwutil.o hwintr.o hwtrans.o hwlip.o ulmutil.o` — ELF64 big-endian MIPS, not stripped. Disassembled clean-room. | PCI vendor/device match, BAR/PIO windows, bridge/DMA/interrupt path, chip register offsets, reset and firmware-load sequence, TCB command path, loop/login behaviour |
| S1 | Public IRIX 6.5.7 source of the `fcadp` driver and the `adpfc` chip-management code it is built from (register and bit names, constants, state machine); cited by function name | Names and meanings for registers and bits, init failure codes, the unsolicited and primitive TCB roles, the residual block, the SEEPROM word-2 test |
| B2 | Device-registration config `var/sysgen/master.d/fcadp` (`$Revision: 1.9 $`, readable config, not source) | Driver prefix `fcadp`, SCSI thread class and `scsi` dependency, default loop host-id tunable `fcadp_hostid = 125` |

The SGI user's guide for these boards (M1, part 007-3633-006; issues -002 to -004 are titled Owner's Guide) is a published SGI document
and anchors identity, part numbers, platforms and the loop-only limit. It gives
no registers and does not name the controller chip, so the chip identification
still rests on the driver and the newsgroup posts (U1, U4). No AIC-1160
programming document was found. The SGI printed manuals reference in U6 is the Octane2
install guide quoted verbatim by the poster. With no public register document, the
disassembled driver (B1) is the sole source for the register and command contract
below.

### Points the sections below depend on

- **Reset on attach.** The attach path (`fcadp_ctlrinit`, then `sh_initialize`, then
  `sh_prepare_config`) writes only the pause value 0x40 to host-control 0x22. The 0x43
  reset is issued only by the error-recovery routine `fc_reset_controller` (timeouts, LIP
  and reset requests). The chip comes up on first attach from a paused, never-reset
  state, with no 0x43 write before it.
- **Multi-segment TCB.** In list mode (0x0b) the driver zeroes 0x54; no scatter-gather
  count is written, and the list ends at the descriptor whose length byte 3 is 0x01.
  0x54 is a byte count only in single-buffer mode (0x08).
- **TCB 0x44** is the link to the next TCB slot in the driver's circular TCB queue, not
  a response buffer.
- **No byte-swapping of control blocks in the shipped driver.** `fc_swapctl`, and
  `ulm_swap8` which forwards to it, are empty 8-byte stubs in the shipped objects
  (IP27, IP30, IP35), because the driver is built with the big-endian-host swap
  disabled. Descriptor lists, TCBs, the LIP result and the 16-byte residual block are
  plain little-endian fields exactly as the chip wrote or reads them. Whether the host
  bridge swaps in hardware (the driver asks for byte-stream DMA mapping) is a host
  property, not a property of this driver.
- **No fabric.** The shipped driver has no fabric login, and the user's guide states the
  dual-channel XT-FC-2P and X9-FC-2P boards do not support fabric and run Class 3 and
  FC-AL only. The newsgroup anecdotes (U4, U9) that mention switches cannot override
  either.
- **Board identity.** XT-FC-2P (030-0927-00x) is the Origin 2000, Origin 200 and
  Onyx2 copper board. The Octane copper board is a separate code, X9-FC-2P
  (013-2119-00x), functionally identical and mechanically different. The optical
  dual-channel boards XT-FC-2POPT-B (013-4048-00x) and X9-FC-2POPT-B (013-4046-00x,
  Octane and Octane2) are different boards (LC connectors, 133 MHz, 200 MB/s, IRIX
  6.5.16 or later), not a DB-9 board with a media adapter. That they carry an AIC-1160
  is **not established**. This sheet describes the driver's `0x9004:0x1160` match and
  the copper boards the posts describe.
- **Two ports.** The driver attaches once per PCI function and keeps a separate state
  block for each, and the hardware graph shows two `scsi_ctlr` nodes (`pci/0`, `pci/1`,
  Bridge slot numbers). The IRIX source says the board
  carries two chips (see Composition).
- **Invalid WWN** only prints a warning and skips reading the media-type word; the
  port is still brought up (media type 0) and presents the invalid name.
- **LIP TCB layout.** The loop-map buffer address is at LIP-TCB offset 0x38, not 0x58,
  and the frame header starts at 0x08 (details in the LIP section).
- **TCB byte 0x07** (value 0x01 for a SCSI command) is inferred: it is a chip
  encoding, not the on-wire R_CTL (FCP_CMND is 0x06 on the wire).
- **BAR type.** The command-register value 0x55 only implies I/O and memory decoding.
  The `lspci` listing of an AIC-1160 card (see PCI BARs of the chip) shows BAR 0 and
  BAR 3 as I/O space, which settles it for the chip.
- Spot-checked: done-queue entry byte positions (the 6.5.30 back-end interrupt routine
  reads bytes 0, 1, 2, 3 directly), and the PLOGI/PRLI/ADISC codes. ADISC is issued
  only when a target's flag asks for it; the abort builder is a print stub and never
  fills a TCB. Register-to-bank assignments were sampled (bank 4 for the size-select,
  status-block, interrupt-enable and host-command registers) but not every row was
  re-verified.

## Product identity

| Item | Value | Label |
|---|---|---|
| Marketing name | XT-FC-2P (2-port Fibre Channel XIO controller, "for SGI Origin/Onyx2"), part number 030-0927-00x, for Origin 2000, Origin 200 GIGAchannel and Onyx2. X9-FC-2P (013-2119-00x) is the identical Octane variant | established (M1 Table 1-4); established (U5). IRIX product `xt_fc_2p_O` is from D1 and was not re-checked |
| Related optical boards (not covered by this sheet) | XT-FC-2POPT-B (013-4048-00x: Origin 2000, Onyx2, Origin 3000 X-brick) and X9-FC-2POPT-B (013-4046-00x: Octane, Octane2); LC connectors, 133 MHz, 200 MB/s, IRIX 6.5.16 or later | established for the product facts (M1); unknown for whether they use this chip |
| Bus | XIO | established (M1); established (U1/U5/U6) |
| Controller ASIC | Adaptec AIC-1160 (chip marking "AIC-11606") | established (U4) |
| Ports | 2, DB-9 copper; an optional pluggable optical media adapter (MIA) fits the DB-9 | established (M1); established (U1/U5) |
| Topology limits | Class 3 and FC-AL (arbitrated loop) only, as an L_Port; **no fabric / switch support** | established (M1 p. 13) |
| Required IRIX | IRIX 6.5 or later, or 6.4.1 with the June 1999 patch set | established (M1 p. 12) |
| IRIX `hinv` string | `Integral SCSI controller N: Version Fibre Channel AIC-1160, revision 2` (rev 1 also seen) | established (U1/U2/U3/U9) |
| IRIX driver | `fcadp` ("Adaptec Fibrechannel driver"; syslog `fcadp6 (0):`; nodes `fcadp3t1l0`) | established (U1/U4); established (B2) |
| PCI vendor : device ID | `0x9004 : 0x1160` (Adaptec : AIC-1160) | established (B1; identical in IP27/IP30/IP35) |
| Board assembly (one sample) | assy `030-0927003E`, FAB `034-0927-002 rev B`, build 04-20-99 | established for that sample (U4), inferred for the family |
| Host machines | XT-FC-2P: Origin 2000, Origin 200 GIGAchannel, Onyx2. X9-FC-2P: Octane. The guide lists Octane2 only with the optical X9-FC-2POPT-B, while a post and the Smoke guide (D1) tie Octane2 to the XIO FC board; which board an Octane2 carries is not settled here | established (M1) for the table; U1/U3/U9/D1 reports not reconciled with it. M1's introduction to the dual-channel XIO section names Octane2 among its systems, while Table 1-4 lists Octane2 only against the optical X9-FC-2POPT-B and the copper X9-FC-2P only against Octane. D1 (Smoke guide) and U3 (an Octane, IP30) show an AIC-1160 controller in `hinv`, and IP30 is both Octane and Octane2, so an AIC-1160 board does run in an Octane2 (established, D1). Whether D1's board was the copper or the optical one, and so whether the optical board carries this chip, is unknown; settled by the part number or `hinv -mv` board line from that Octane2, or a photograph of the optical board's controller |
| On-chip firmware | two sequencer microcode images shipped inside the driver and downloaded at init: a mainline image and a loop-init (LIP) image | established (B1) |
| Firmware version string on the board | — | unknown. The two sequencer images are the `sh_mainline_code` (3912 bytes) and `sh_lip_code` (1644 bytes) data objects of `hwutil.o` and `hwlip.o`; a printable-string scan of both (runs of five or more characters) finds no version text, and no driver routine reads a version from the chip. **Established** (absence, 6.5.30 IP27 objects). Settled by: the controller's own version register if a databook names one, or a dump of the firmware revision from a real board |

## Composition

The board is an **XIO→PCI bridge with the Fibre Channel controller(s) on PCI
behind it**, now confirmed from the driver (established, B1). `fcadp` is a pure PCI driver:
it registers through the IRIX `pciio` interface (`pciio_driver_register` with the
vendor/device key `0x9004 / 0x1160`), maps its register windows with
`pciio_piotrans_addr` / `pciio_pio_addr`, translates DMA addresses with
`pcibr_dmatrans_addr`, allocates Bridge read-response buffers with
`pcibr_rrb_alloc`, and connects its interrupt with `pciio_intr_alloc` /
`pciio_intr_connect`. The `pcibr_*` symbols are SGI's Bridge/XBridge-class PCI
bridge layer, so the controller sits on PCI behind an SGI Bridge reached over XIO;
IRIX's generic bridge code does the XIO↔PCI translation and the driver never
touches XIO directly (established, B1). This matches the hardware graph, which enumerates
the XIO widget as `fibre_channel` with two PCI devices under it (`pci/0`, `pci/1`,
IRIX's Bridge slot naming), each a `scsi_ctlr` (established, U2).

Each port is attached independently: `fcadpattach` runs once per PCI function (one chip per
port, see above),
allocating one ~1920-byte per-controller state block each (`kmem_zalloc(0x780, …)`),
so the two ports are two independent softc instances (established, B1). The driver also recognises an optical
media-interface adapter (MIA) module on a port (`sh_read_mia_type`; syslog
"Optical MIA attached", "MIA Fault or Optical Loss of Signal") — the DB-9 copper
boards take an optional pluggable optical MIA (established, B1/M1). The optical dual-channel
`-B` boards are different boards with LC connectors, not a DB-9 board plus MIA (M1).

**Two chips behind one Bridge.** A source comment in `fcadpattach` calls the XIO board's Bridge
"owned by the two fc chips", and the driver allocates read-response buffers for Bridge slots 0
and 1 on boards whose NIC part number begins `030-0927-` (the XT-FC-2P assembly). So the two ports
are two AIC-1160 chips, one per Bridge slot (software statement in the IRIX source: `fcadp_vmc`,
`fc_isxio`; the XIO board is recognised by a NIC label containing `FIBRE_CHANNEL`).

Still unknown: the exact SGI bridge revision used on each host board; and the XIO widget ID and XIO
address decode, which are a property of the host machine's bridge, not of this
board, and are supplied by the generic IRIX bridge layer rather than by `fcadp`
(unknown).

## How IRIX drives it (behaviour contract, not a register contract)

- Each FC port is a separate "Integral SCSI controller"; Fibre Channel is a SCSI
  transport, so attached drives appear as `Disk drive: unit M on SCSI controller
  N` and RAID LUNs as `RAID lun: unit M, lun L` (established, U9).
- The `fcadp` driver performs FC-AL loop init / LIP and per-target port login; it
  works against JBODs, FC RAID (Clariion-class) and hubs on an arbitrated loop (established,
  M1/B1; U1/U9 for what owners saw). It does **not** log in to a fabric: the shipped
  driver has no fabric login, and the user's guide says these boards do not support
  fabric (switches) and run Class 3 and FC-AL only (established, M1 p. 13, B1).
- Controller numbers are persisted in `/etc/ioconfig.conf`; `scsiha -lp <ctlr>;
  ioconfig -f /hw` rebuilds the graph (established, U2/U9).

## Register and command contract

Reverse-engineered from the shipped `fcadp` objects (B1). The AIC-1160 is a
**scripted-sequencer controller**: a microsequencer executes downloaded microcode
from an on-chip RAM, much as Adaptec's contemporary AIC-7xxx SCSI parts do, but
here adapted to Fibre Channel. The driver's event-string table names the chip's
internal blocks — a microcode engine the driver calls MTPE, a command/message
controller "CMC" that posts interrupts and runs DMA to and from PCI, send/receive
path blocks, a SERDES for the FC serial link, and the optical MIA — which fixes the chip's functional decomposition (established, B1).

### PCI front door

| Item | Value | Label |
|---|---|---|
| PCI vendor : device | `0x9004 : 0x1160` (the exact `pciio_driver_register` match key, `fcadp.o:fcadpinit`) | established (B1) |
| Chip revision | read from PCI config space and printed as "Adaptec AIC 1160 rev. %d found"; owners report revisions 1 and 2 | established (B1, U1/D1) |
| BAR type — **I/O space, not memory** | The chip's register windows are **I/O-space BARs** (the BAR's low bit is set), **not** memory BARs. The driver enables the chip by writing the PCI command register with **0x55** (I/O-space-enable 0x01 + bus-master 0x04 + memory-write-and-invalidate 0x10 + parity-response 0x40); **memory-space-enable (0x02) is deliberately never set** (`fcadp.o:fcadpattach`). IRIX enables only I/O space, so BARs that were memory BARs would stay disabled and the first register access would fault. The 0x55 command write is read from the driver and its source; the driver never reads the type bit, but a Linux `lspci` listing of an AIC-1160 card shows BAR 0 and BAR 3 as I/O (next subsection). | established for the 0x55 write (B1, IRIX source); established for the I/O type on the AHA-F950 card (same chip), inferred for the XIO board |
| PIO windows mapped | three 256-byte windows per function, mapped in `fcadp.o:fcadpattach`. Two are I/O-space PCI base-address registers and one is the chip's own PCI configuration space, requested as `pciio` spaces 7, 8 and 11: **space 7 is PCI config space** (not a BAR), **space 8 is BAR 0** and **space 11 is BAR 3** (the numeric arguments passed to the PIO mapping call). BAR 1 and BAR 2 exist on the chip but the driver zeroes them and never uses them (the IRIX source comments both writes as a workaround for a bug in the chip); IRIX still sizes all six BAR slots during enumeration. The driver stores the three pointers in a handle block at softc+0x80 in the order BAR 0, BAR 3, config (offsets 0, 8, 16). **BAR 0 (space 8) is the primary chip-register window**; **BAR 3 (space 11) is the sequencer-RAM window** (on-chip scratch RAM, TCB SRAM, scatter/gather RAM — "RAM" names what the window exposes, not a memory-space BAR); the third pointer is the chip's PCI config registers | established, including the BAR↔space mapping (B1) |
| PCI command / config setup at attach | `fcadp.o:fcadpattach` writes command register 0x55 (above), cache-line size 32 (128-byte lines), latency timer 0xf0 (240 clocks), and **OR-sets config register 0x40 bit 0x04 = Dual-Address-Cycle enable** (arms 64-bit PCI DMA addressing). It also writes 0 to BAR 1 and BAR 2 (the IRIX source comments both writes as a workaround for a chip bug; the bug is not described). Config 0x40 is a writable device-config register whose bit 0x04 enables 64-bit DMA. `sh_init_hardware` later ORs bit 0x02 into it (source name `CIP_RD_DIS`, commented as a workaround for a chip bug; what the bit does is unknown, settled by the chip databook) | established (B1) |
| DMA | kernel buffers are run through `kvtophys` then `pcibr_dmatrans_addr`; the chip DMAs to/from the resulting PCI bus addresses. Descriptor and queue addresses are carried as **8-byte little-endian** fields, and 64-bit addressing is armed (config 0x40 bit 0x04 Dual-Address-Cycle enable, and the 64-bit DMA flag on the bridge translation), so the DMA path is **64-bit** | established (B1) |
| Interrupt | one level-style interrupt per function via `pciio_intr_alloc`/`_connect`, handler `fcadpintr` | established (B1) |
| PCI error handling | the driver reads the PCI status register and logs master/target abort, parity and system-error bits (`hwintr.o` strings "PCI STATUS1 - …", "Signal Target Abort not set in PCI status register") | established (B1) |

#### PCI BARs of the chip

What a real AIC-1160 presents, from the `lspci -v` listing of an AHA-F950 card (AIC-1160 revision 02)
posted to the Linux kernel mailing list (2004-06-18, subject "Adaptec AHA-F950 FC card"). It is a
capture of the same chip, not of the XIO board, so it is established for that card and inferred for
the board; it agrees with the driver's use and with the kernel's I/O-only decode.

| BAR | Config offset | Type | Size | Driver use |
|---|---|---|---|---|
| 0 | 0x10 | I/O space | 256 bytes | primary register window (`PCIIO_SPACE_WIN(0)`) |
| 1 and 2 | 0x14, 0x18 | one 64-bit non-prefetchable memory BAR, occupying both slots | 4 KiB | none; the driver writes 0 to both |
| 3 | 0x1c | I/O space | 256 bytes | sequencer-RAM window (`PCIIO_SPACE_WIN(3)`) |
| 4 and 5 | 0x20, 0x24 | not shown in the captured AHA-F950 listing, so unknown on the real chip | none | none |
| Expansion ROM | 0x30 | ROM | 64 KiB | none |

IRIX source: `fcadpattach` (command 0x55, BAR 1 and 2 cleared, windows 0 and 3 mapped 256 bytes
each); register offsets `BASEA0` to `BASEA3`, `EXROMCTL` in the driver's register header.

### Chip host-register map (primary window, BAR 0)

Offsets below are on the primary register window (BAR 0, `pciio` space 8). Access
width is as the driver uses it: byte accessors do 8-bit loads/stores, "word"
accessors do **16-bit** loads/stores (`ulmutil.o` `inMemByte`/`outMemByte` =
`lbu`/`sb`, `inMemWord`/`outMemWord` = `lhu`/`sh`). The register file is
**bank-switched**: the byte at **0x2c** selects which of several overlapping register
sets is visible, so an offset can carry different functions in different banks. Offsets
are **established**; roles are read from the driver's use (routine cited). A note like "(bank 4)" gives the
bank the driver selects before touching that register.
The Grade column is filled for the rows re-read against one machine build's driver objects. The re-reads
used the IP27 build's `hwutil.o` (sha256 83eb65dcfc9d6c11952d35510edef5760be4b75c98eef9616cef191ad3fa87c4), `hwconfig.o`
(18482899c8e863765342a55a54f3e2b0c1a50813bc34e52fe3fecf0012d66057), `hwintr.o`
(4dd0c856b06b2435e1662b65c32f98da8f88a7608b8851fee81f13bef448f34c), `hwtrans.o`
(cc7d60e311f92945c548d6935f2e27b73e627bd0c87265625a37a2f1538f1ae2) and `hwlip.o`
(b2f699ebfb0a9546cd4a7b9ca812318440205c44685becc4bf25c87cef220df8); the first three are byte-identical in the IP30 and IP35
builds. Offsets that appear in a routine as an argument are decoded from the accessor's first argument, so "0x2c" below
means a store through the BAR 0 handle unless a row says BAR 3.

| Offset | Width | Role | Cite | Grade |
|---|---|---|---|---|
| 0x00 | 8 | Sequencer control. Bit names from the IRIX source: `0x80` PERRORDIS, `0x40` ALUMOVSEL1, `0x20` FAILDIS, `0x10` ALUMOVSEL0, `0x08` SAVSTKDEN, `0x04` STEP, **`0x02` SEQRESET**, `0x01` LOADRAM. The driver writes only three values: `0x01` (LOADRAM, enter RAM-load), `0x40` (the "run" value: ALUMOVSEL1 alone) and **`0x42` (run plus SEQRESET)**. **SEQRESET restarts the sequencer at program address 0**: the driver uses it exactly when it wants address 0 (mainline start; loop-image start when the start address is 0) and otherwise writes the 16-bit address register 0x02 twice (start-1, then start) after the `0x40` write. After loading the mainline microcode the driver writes `0x40` at the end of the load, then `0x42` in `sh_start_mainline_sequencer` ("always start at address 0"), then unpauses at 0x22. The driver never sets the other bits; what the name-only bits do is unknown | IRIX source `sh_load_sequencer`, `sh_start_mainline_sequencer`, `sh_start_lip_sequencer` (names `SEQCTL`, `SEQRESET`); `hwutil.o:sh_load_sequencer`, `sh_start_mainline_sequencer` | established (bit names and the three values written, in the order described, from the source and the 6.5.30 objects; that SEQRESET sets the program address to 0, from how the driver chooses between it and the address-register writes); unknown (effect of SEQRESET on the stack and flags; the unused bits) |
| 0x02 | 16 | Sequencer-RAM address pointer. Set to 0 before a transfer; **auto-advances on both write and read** (set once, stream the data port; set to 0 again, read back) | `hwutil.o:sh_load_sequencer` | established (set to 0 before and after the stream, and no per-word address write inside the stream or the read-back loop, in `sh_load_sequencer`; re-read); inferred (that the pointer advances on its own, which is the only way the streamed words can land at different addresses) |
| 0x14 | 16 | Sequencer-RAM data port — 16-bit microcode words streamed in and read back to verify | `hwutil.o:sh_load_sequencer` | established (one 16-bit store per code word in a loop, each word byte-swapped first, then four stores of zero after the image, then a 16-bit read per word compared against the image; re-read); inferred (the words being sequencer instructions) |
| 0x22 | 8 | **Host control.** Bit `0x04` = master interrupt enable (set enables the interrupt line, clear disables it); bit `0x40` = pause sequencer (poll the same bit for pause-ack); bit `0x80` = pause-at-top (poll for ack); unpause clears `0x40` and `0x80`. **Reset** is also driven here, but only on the error-recovery path: `sh_reset_chip` (called from `fc_reset_controller`, never from attach) sets the pause bit, waits for ack, then writes `0x43` (pause + FC-datapath reset bit `0x02` + chip-reset bit `0x01`); the chip-reset bit returns the sequencer, banks and internal state to power-on. Attach writes only `0x40` here (`sh_prepare_config`) | `hwutil.o:sh_enable_irq`/`sh_disable_irq`/`sh_pause_sequencer`/`sh_unpause_sequencer`/`sh_reset_chip`, `hwconfig.o:sh_prepare_config` | established (`0x04` set and cleared by the enable and disable routines, `0x40` and `0x80` polled by the two pause routines, unpause clears `0xc0`, reset writes `0x43` after a pause, attach writes `0x40`; all re-read); inferred (the effect named for the `0x02` and `0x01` bits of `0x43`: the driver only writes them) |
| 0x23 | 8 | Error-status register (parity / illegal-opcode flags). Read by the ISR on a hardware-error interrupt, and each bit raises its own error notice (see the grade) | `hwintr.o:sh_frontend_isr`, `sh_int_error` | established (read at two places in `sh_frontend_isr`, once when interrupt-status byte 1 has bit `0x40` set, and the byte is ORed into a softc error byte that `sh_int_error` tests bit by bit, one distinct notice per bit 0x01 to 0x80; no store to 0x23 in any of the five hardware objects; re-read); inferred (the bit-to-notice order, taken from the order of the notice strings: illegal sequencer opcode, sequencer parity, three datapath parity notices, RAM parity, memory-port parity, host-path parity); unknown (whether a read clears the register: no driver store clears it); established (IRIX 6.5.7 interrupt routine, the two reads of the register: both are guarded by the hardware-error interrupt bit, and the first carries the source comment that the register "is cleared by HW_ERR_INT", i.e. by the hardware-error interrupt event itself, so the driver copies it into its own error word first). That fits a register that goes away with the interrupt, not one that clears on being read; the source does not say which, and no driver store clears it, so whether a read alone clears it stays unknown. The driver never reads 0x23 without the hardware-error interrupt bit set. Settled by: a data book, or two back-to-back reads of 0x23 after a forced hardware error on a real board. |
| 0x24 | 8 | Interrupt-status byte 0; bit `0x08` = loop/attention interrupt. Handled bits are cleared by writing them back here | `hwutil.o:sh_interrupt_pending`, `hwintr.o:sh_frontend_isr` | established (re-read in the IP27 `hwintr.o` and `hwconfig.o`: `sh_get_configuration` stores `0xff` to 0x24 and to 0x25 before anything else, and `sh_frontend_isr` stores the bits it saw back to each register when non-zero, the 16-bit read of 0x24 being the only read; so a bit clears when 1 is written to it, which is what the IRIX source's name `CLRINT0` says too); inferred (write-one-to-clear as hardware behaviour: the driver only ever writes bits it has read set) |
| 0x25 | 8 | Interrupt-status byte 1. Source names: `0x80` PCI_ERR_INT, `0x40` HW_ERR_INT, `0x20` SW_ERR_INT, `0x10` SEQ_INT (done-queue completion), `0x08` EXT_INT (external interrupt pin, never acted on), `0x04` CRTC_HST_INT (host real-time-clock expiry, not a completion), `0x02` BRKINT (breakpoint), `0x01` SEQ_LIP_INT (**"LIP READY"**, see the loop bring-up handshake). Cleared by writing back here | `hwintr.o:sh_frontend_isr` | established (re-read, same evidence as 0x24 above; the bit names are the IRIX source's, and `sh_frontend_isr` runs with no bank select anywhere before it reads or clears 0x24 and 0x25, so the pair is visible in whichever bank the last non-interrupt code left selected, inferred to mean every bank) |
| 0x24 | 16 | Read as a 16-bit pair, the pending test masks with **0xff08** — all of byte 1 (0x25) plus bit `0x08` of byte 0 (0x24) | `hwutil.o:sh_interrupt_pending` | established (re-read: a single 16-bit read of 0x24 masked with `0xff08`; the routine selects no bank, and `fcadpintr` calls it to decide whether the interrupt is the chip's) |
| 0x28–0x29 | 8 | (bank 4) Host completion-reporting control; `0x29` bit `0x20` **arms completion/interrupt DMA posting**, set at init after the status-block address is programmed | `hwconfig.o:sh_init_hardware` | established (`0x29` written `0x20` under bank `0x44` in `sh_init_hardware`, right after the status-block address is stored, and again in `sh_reload_mainline_firmware`; that routine also writes `0x28` with `0x0a` and `0x29` with `0xa0` early, before it selects any bank; `sh_loadnrun_lip` does the same, and it runs both from the loop-attention interrupt routine, which has just selected bank 1 (`0x11`), and from the reload path; re-read, IP27 `hwutil.o` and `hwintr.o`); inferred (that the pair is visible in every bank: the same register carries the same `0x20` completion-posting bit when written under bank 4 at init and under bank 1 in the LIP path, so the bank cannot be what selects it; the decode itself is not shown); inferred (the role of bit `0x20`; the IRIX source names the pair the host real-time clock, `0x0a` the period, bit `0x80` its enable and `0x40` period mode, which fits the roughly 10 ms loop-failure timer the LIP load starts); unknown (what the period unit is; settled by the chip databook or a timed run) |
| 0x2a | 16 | **New-TCB producer index / command doorbell.** `sh_deliver_tcb` increments the driver's 16-bit posted-command count and writes it here; the chip then fetches the newly-posted TCBs | `hwtrans.o:sh_deliver_tcb` | established (`sh_deliver_tcb` adds 1 to the 16-bit count at control-block offset 0x82 and stores it with a 16-bit write at 0x2a; `sh_init_hardware` writes 0 there under bank `0x44`; re-read); inferred (the doorbell works in every bank: `sh_deliver_tcb` selects no bank, `sh_init_hardware` zeroes the register under bank 4 and then selects banks 2, 3 and 1 in that order, and `sh_start_sequencer` selects bank 1, so the normal posting path runs with bank 1 selected, not bank 4; the IRIX source's name for it is the host new-TCB queue offset; the chip's own decode is not shown) |
| 0x2c | 8 | **Register-bank select** (not a reset). **Eight banks**, selected by `0x00/0x11/0x22/0x33/0x44/0x55/0x66/0x77` (banks 0–7); e.g. `0x44`→bank 4 (DMA/clock/interrupt-enable), `0x11`→bank 1 (loop/SERDES), `0x22`→bank 2 (scatter/gather data port, host-DMA path). The named register sets live in banks 0–5; banks 6 and 7 carry only their own per-bank scratch cells (below) and have no distinct documented register set, but the RAM test still walks all eight | `hwconfig.o:sh_initialize`, throughout | established (bank codes `0x00`, `0x11`, `0x22`, `0x33`, `0x44`, `0x55` written as immediates, and the RAM test steps the code by `0x11` up to `0x77`; re-read); established (the `0xff` written at offset `0x2c` in `sh_setup_emerald_software` is a store through the BAR 3 handle, the second pointer in the softc handle block, not through BAR 0: the routine first stores 0 to BAR 0 offset `0x34`, then writes `0xff` to 22 BAR 3 offsets (`0x24`, `0x25`, `0x28`, `0x29`, `0x2c`, `0x2d`, `0x30`, `0x31`, `0x34`, `0x35`, `0x38`, `0x39`, `0x3c` to `0x3f`, `0x40`, `0x41`, `0x43`, `0x45`, `0x4e`, `0x4f`) and zero to `0x46`, `0x47` and `0x62`; those are sequencer scratch bytes, so no write of `0xff` to the bank select was seen; re-read); unknown (whether the two nibbles select banks separately: the error routine selects `0x22` before reading `0xe1`, while attach writes `0xe1` under `0x33`; settled by a hardware read of one banked register after a write of a code whose nibbles differ, none of which any held driver does) |
| 0x34 | 8 | Sequencer-scratch page select: chooses which 128-byte scratch-RAM page is visible through the sequencer-RAM window | `hwconfig.o:sh_init_1160_ram`, the `hwutil.o` software-setup routine | established (written 0 before every scratch-window access, and stepped 0, 1, 2 by the RAM test in `sh_init_1160_ram`, which writes 126 bytes of page 0 and 128 bytes of pages 1 and 2 through the window, then reads back 124 bytes of page 0 and 128 of the others; re-read); inferred (the 128-byte page size, from those counts) |
| 0x40–0x5f | 8/16 | **Per-bank scratch cells** (32 bytes). The RAM test writes and reads these under **all eight bank selects** (0x00…0x77) with incrementing and `0x55aa` patterns; they are backed in every bank | `hwconfig.o:sh_init_1160_ram` | established (`sh_init_1160_ram` selects each of the eight bank codes 0x00 to 0x77 in steps of 0x11, writes 32 bytes at 0x40 to 0x5f as bytes and again as 16-bit patterns, and reads them back; re-read) |
| 0x60–0x61 | 8 | (bank 2) **Scatter/gather-element RAM data port.** The RAM test resets the index at 0x8b to 0, writes 128 bytes (values 0…0x7f, then 0xa5) to 0x60 for each TCB slot, then reads 128 bytes back and compares — a chip that does not echo this fails the driver's RAM test (init failure −3). The port auto-advances through the selected TCB slot's 128-byte scatter/gather area | `hwconfig.o:sh_init_1160_ram` | established (bank `0x22` selected, TCB index written to 0x64, 0x8b written 0, then 128 byte writes to 0x60 and, after rewinding 0x8b, 128 byte reads, per TCB slot; re-read); inferred (auto-advance, because 128 writes go to one address) |
| 0x8b | 8 | (bank 2) Scatter/gather cache pointer — written 0 to rewind the 0x60 data port to the start of the current TCB's scatter/gather area before filling or reading | `hwconfig.o:sh_init_1160_ram` | established (written 0 before each 128-byte pass through 0x60 under bank `0x22`; re-read); inferred (the rewind role) |
| 0x63 | 8 | (bank 4) **Clock-generator / link-speed status — an attach-blocking gate.** At config collection the driver reads this register, masks off the low two bits (transmit-clock control) with `0xfc`, OR-s in `0x02`, and requires the result to be one of **0xbe (divisor 1), 0x2e or 0xfe (divisor 2), or 0x6e (divisor 4)**; any other value makes the routine return a failure and config collection fails (see the config-collection note below; the phrase "cannot find link speed" is not a string in the shipped objects). The top six bits are checked exactly; the two low bits are ignored on purpose (the source says they read back as 11b behind the hub when they should be 10b once the link is up). A read of 0 becomes 0x02 and is rejected. The register is the clock-generator control (`CLK_GEN_CTL`); source names for its bits: `0x80` 20-bit interface, `0x40` low frequency, `0x0c` clock-out select, `0x03` transmit-clock control (2 = use the reference clock; the driver later writes this back with the low bits forced to 2). The speed value the check stores (1, 2 or 4) is not used anywhere else in the driver. Which of the four values a real board returns is unknown | IRIX source and `hwconfig.o:sh_read_link_speed` | established (read under bank `0x44`; masked with `0xfc`, OR-ed with `0x02`, compared with `0xbe`, `0x2e`, `0xfe`, `0x6e`, which select a stored divisor, and any other value makes the routine return a failure code; source and objects agree); inferred (the divisor-to-baud-rate reading) |
| 0x64–0x65 | 16 | **TCB index** (16-bit): selects which on-chip TCB slot is exposed — both to the TCB-data bytes in the sequencer-RAM window (BAR 3) and to the bank-2 scatter/gather data port at 0x60 | `hwconfig.o:sh_init_1160_ram` | established (16-bit store of the slot number before each 0x60 pass and before each 128-byte pass through BAR 3 offsets 0x80 to 0xff; re-read); inferred (that the same index serves both) |
| 0x68–0x6b | 8 | **Serial-SEEPROM controller in bank 0** (command-driven, not bit-banged): `0x6a` = word address (8 bits), `0x6b` = opcode + start / busy status, `0x68`/`0x69` = read-data low/high (see the SEEPROM subsection) | `hwutil.o:sh_read_seeprom`, `sh_write_seeprom` | established (`sh_read_seeprom` and `sh_write_seeprom` save the bank select, select bank 0, pause the sequencer, then write 0x6a, write 0x6b with `0x61` for a read or `0x41`, `0x51` and `0x41` around a write, poll 0x6b, and read 0x68 and 0x69; re-read); inferred (the opcode meanings). The same four offsets are written again under bank `0x11` by `sh_initialize` (three configured bytes or `0xef`, 0, 0, then 0x6b) before it writes 0xd0, so they are not a SEEPROM interface in bank 1: there 0x68–0x6a hold the port's own AL_PA and 0x6b marks it valid (see [the registers around a LIP](#registers-touched-around-a-lip-decoded-bank-by-bank)) |
| 0x6a–0x6b | 16 | (bank 4) **New-TCB consumer index**: the chip's count of TCBs it has taken from the ring, 16 bits, which the driver compares with its own running count of posts. `sh_init_hardware` stores 0 here as a 16-bit write and stores 0 to the 16-bit register at 0x6c–0x6d (done-queue position) in the same place; `sh_clear_pre_lip_queues` zeroes these two and the doorbell at 0x2a again under bank 4 after a LIP. The same two offsets are the SEEPROM address and opcode cells in bank 0 (the row above), so the bank decides which is meant | `hwconfig.o:sh_init_hardware`, `hwutil.o:sh_clear_pre_lip_queues`, `sh_save_sequencer_state`, `sh_restore_pre_lip_queues` | established (16-bit stores of 0 to base+0x6a and base+0x6c under bank `0x44`, re-read; the IRIX source names them the sequencer new-TCB and done-TCB queue offsets); established (the driver reads 0x6a before it loads the loop image and, to resume I/O, counts it up to the saved post count, one TCB fetched per step); inferred (that the chip advances it that way) |
| 0x70–0x77 | 8 | (bank 4) **Status-block DMA address** — 8-byte PCI bus address of the host interrupt-status block | `hwconfig.o:sh_init_hardware` | established (`sh_init_hardware` selects bank `0x44` and calls `sh_output_paddr` with register offset 0x70, which stores eight consecutive little-endian bytes of the bus address of the driver's status block through the BAR 0 handle (its fourth argument, 0, takes the BAR 0 path); re-read) |
| 0x7c | 8 | (bank 4) Host-command register: parity-check enables, DMA-channel/hold controls (init default enables master + data parity checking) | `hwconfig.o:sh_initialize` | established (`0xc0` written under bank `0x44` by both `sh_initialize` and `sh_init_hardware`; the neighbouring byte 0x7d is written separately, a configured byte under bank `0x44` and `0xe0` later under bank `0x11`; re-read); inferred (the parity-check and DMA-hold reading of the bits: only the value is observed, so the "enables master and data parity checking" wording is a reading of the constant, not a decoded field) |
| 0x98–0x99 | 8 | (bank 4) Per-source interrupt-posting enable masks, initialised so loop and error sources post | `hwconfig.o:sh_init_hardware` | established (`0x98` written `0x08` and `0x99` written `0xe7` under bank `0x44` in `sh_init_hardware`; `sh_int_error` clears bit `0x40` of 0x99 on the memory-port parity path; re-read); inferred (that they are enable masks; the bank used by the `sh_int_error` access was not checked) |
| 0xa1–0xa3 | 8 | (bank 1) Loop-state status: `0xa1` bits `0x80` LIP received, `0x40` bypass received, `0x20` enable received, low nibble = loop-port state; read after a 0x24 bit-3 interrupt to classify the loop event | `hwintr.o:sh_backend_isr` | established (`sh_backend_isr` selects bank `0x11`, reads 0xa2 and tests bits `0x40` and `0x20`, reads 0xa1 and tests `0x40`, `0x20` and `0x80`, writes `0x40` or `0x20` back to 0xa1, compares the low nibble of 0xa1 with 9, and reads 0xa3 and 0xa7 on those paths; re-read); inferred (the names LIP, bypass and enable received, from the notices raised on those paths, and the nibble being a port state) |
| 0xd0 | 8 | (bank 1) Ordered-set / loop-primitive transmit control (LIP, idle) | `hwconfig.o:sh_initialize` | established (`sh_initialize` writes `0x80` under bank `0x11`, and `sh_check_loopfailure` writes `0xa8` or `0xaa` after setting bit `0x80` of 0xa0; re-read); inferred (the primitive names, taken from the constants the loop-failure path chooses between) |
| 0xe1 | 8 | (bank 3 for the writes, bank 2 for the error routine's read) Link-error / link control: loss-of-signal `0x01`, loss-of-sync `0x02`, link reset `0x20`, link enable `0x40` | `hwconfig.o:sh_initialize` | established (written `0x20` then `0x40` under bank `0x33` by `sh_initialize`; read by the error routine, OR-ed with a byte of sequencer scratch RAM, bit `0x01` then raising the "Loss of Signal" notice and bit `0x02` the "Loss of Synchronization" notice; re-read); inferred (the register names for the other uses). The error routine selects bank `0x22` immediately before its read, while the initialiser writes under `0x33` (established) |
| 0xeb | 8 | (bank 1) SERDES status: fault `0x10`, lock-not-in-use `0x08`; low 2 bits sense the optical-module (MIA) type | `hwconfig.o:sh_initialize`, `hwutil.o:sh_read_mia_type` | established (read under bank `0x11`; the error routine tests bit `0x10` and raises the "MIA Fault or Optical Loss of Signal" notice, and tests bit `0x08` only when bit `0x10` of `0xea` is set, raising "SERDES: controller link not usable"; init masks the low two bits twice; re-read); inferred (the names "fault" and "lock-not-in-use") |
| 0xf0 | 8 | (bank 0) **Host-configuration control** (source name `HST_CFG_CTL`): power-up initialisation writes `0x04`, the send payload-size code for 2048 bytes. The same offset is the send-buffer control in banks 1 and 5 (`0x02` at LIP load, see the bank table below) | `hwconfig.o:sh_initialize`, source | established (byte store of 4 under bank 0 right after the RAM test, 6.5.30 IP27 build, and the source names); inferred (that the code is a payload size: the source constant says so) |
| 0xfa–0xfb | 8 | (bank 4) **Receive payload size** (`0xfa`, source name `RPB_PLD_SIZE`: code 0 to 4 for 128 to 2048 bytes; the driver writes the code for 2048, 4) and **receive buffer control** (`0xfb`, written `0x80`). `0xfa` is written in `sh_initialize` and again in `sh_init_hardware` | `hwconfig.o:sh_initialize`, `sh_init_hardware`, `sh_find_payload_size` | established (byte stores seen in both routines; the code comes from a five-entry lookup of the configured payload size, which is 2048); inferred (the `0xfb` role, from its source name) |

The **sequencer-RAM window (BAR 3, space 11)** carries the sequencer's 128-byte
scratch-RAM pages (paged by register 0x34) and the on-chip TCB data bytes (TCB slot
indexed by register 0x64). The on-chip RAM test (`hwconfig.o:sh_init_1160_ram`) is
**wider than this window alone** — it exercises several RAM regions, and all of them
must echo their writes or the test fails (init failure −3). The regions and where each is
reached:

| RAM region | Reached through | Index | Pattern |
|---|---|---|---|
| Scratch-RAM pages | BAR 3 window | page select 0x34 | incrementing + `0x55aa` across 0x00–0x7e |
| Per-bank scratch cells | primary 0x40–0x5f under **all 8 banks** | bank select 0x2c | incrementing + `0x55aa`, 32 bytes/bank |
| TCB data | BAR 3 window (TCB bytes) | TCB index 0x64 | incrementing + `0x55aa`, 128 bytes/TCB |
| **Scatter/gather RAM** | **primary bank-2 port 0x60** | TCB index 0x64, rewind 0x8b | incrementing then `0xa5`, 128 bytes/TCB |
| Global cells | primary 0x38 | — | `0x55aa`, 8 bytes |
| Command-channel buffer | bank-4 data 0x20 | address 0x9e | `0x55aa`, 128 bytes |

The scatter/gather region (bank-2 register 0x60) is not part of the TCB-SRAM test through BAR 3; it is a distinct primary-window test and is the
step that fails if only the BAR 3 window is implemented. (A separate, earlier check:
config collection sizes the TCB count by writing the `0x66 dd 55 aa` pattern to the
TCB data **through the BAR 3 window** — that one touches only the BAR 3 window, which is
why the two checks must be kept distinct.) The queue base addresses and the done-queue
pass byte (next section) live in
this scratch RAM, **not** in primary registers: there is no "done-queue control register at 0x45"; offset 0x45 is scratch RAM in this window (the
done-queue pass byte), reached by selecting scratch page 0 with register 0x34 and
accessing the window at 0x45. The **config-space window (space 7)** carries the chip's
PCI configuration registers; the BIST byte, at "third window
+0x0f", is PCI config offset 0x0f (`hwconfig.o:sh_run_bist`), and the chip revision,
command and status bytes are read from the same config window. All three window maps
are established (B1).

**Endianness.** The chip is a little-endian PCI device. The driver byte-swaps
16-bit quantities on the register path — the microcode stream is swapped
word-by-word (`ULM_SWAP_SHORT`) on the way to the RAM port — while single-register
byte accesses are endian-neutral (established, B1). The driver reaches the two register windows with 8-bit and 16-bit accesses only; whether the chip takes a 32-bit access is unknown, settled by the chip data book or a probe of a real board. The control-block swap routines
(`ulm_swap8`, `fc_swapctl`) are **empty stubs in the shipped objects** (8 bytes each,
IP27, IP30 and IP35): descriptor lists, TCBs and the residual block are not swapped
before or after the chip. Treat them as plain little-endian fields in host memory
(established, B1). Why the build empties them is unknown (the build options of the shipped driver are not held; the 8-byte bodies are what the objects contain).
Whether the host bridge byte-swaps in hardware depends on the host, not on `fcadp`.

### Config collection (the first chip access after attach — gates before any reset)

Before any reset, SEEPROM read or microcode load, the driver collects configuration
once per PCI function with `hwconfig.o:sh_get_configuration`. This is the **first
register traffic the chip sees**, and two of its steps gate attach. The sequence is:

1. Pause the sequencer — poll the host-control register 0x22 for the pause-ack bit
   (0x40), writing the pause bit until it reads back set. The chip must return 0x40 on
   read-back here. The loop has no timeout (IRIX source, `sh_get_configuration`; the
   same loop is in the 6.5.30 object), so a chip that never acknowledges hangs attach instead of
   failing it.
2. Clear interrupt status — write 0xff to 0x24 and 0x25 — and clear the PCI error bits.
3. Select bank 4 (write 0x44 to 0x2c) and write **0x81 to the bank-4 size-select
   register 0x62** (bit 7 selects 8 scatter/gather elements of 16 bytes, the form the 64-bit
   address build uses; bits 1:0 = 1 select four scratch pages; no external-variable pages; the
   driver's own 32-bit-address build writes 0x41 instead, 16 elements of 8 bytes). The driver does
   **not** read 0x62 back, so no particular read value is required there.
4. Re-select bank 4 and **read the clock/link-speed register 0x63**. This is the gate:
   the driver masks the value with `0xfc`, OR-s `0x02`, and
   accepts only 0xbe / 0x2e / 0xfe / 0x6e. **A value of 0 is rejected** (0 →
   0x02) and the routine returns a failure (the phrase "cannot find link speed" is not a string in the shipped objects) — reported to the kernel as
   **"error -2 in getting config"** and, per `scsi_ctlr` node, **"Adapter fatal error —
   unuseable"**, with no microcode load, SEEPROM read or TCB attempted. The value is the
   source constant `CANT_FIND_LINK_SPEED` and the register is `CLK_GEN_CTL` (IRIX source,
   `sh_get_configuration`, `sh_read_link_speed`, `fcadp_ctlrinit`); established.
5. **Size the TCB count.** Config collection then writes a candidate last-TCB index to
   register 0x64/0x65, writes the four-byte pattern (0x66, 0xdd, 0x55, 0xaa) into the TCB
   data bytes **through the BAR 3 window**, reads it back, and steps down through
   candidate sizes until the pattern verifies (else "no SRAM"). This check touches only
   the BAR 3 window. The chip revision (config offset 0x08) is read here but is
   not a gate.

A fatal here (step 4) is purely the link-speed read — **not** a SEEPROM or config-query
failure. The SEEPROM read happens later, in the per-controller init below.

**A second, wider RAM test runs during reset-and-init (`sh_init_1160_ram`), and it is a
separate gate** that fails the whole init with **"initialization failure −3"** on any
RAM mismatch. Unlike
the TCB-count probe above, it is not confined to the BAR 3 window: it also tests the
per-bank cells under all eight banks and the **scatter/gather RAM through the primary
bank-2 data port at register 0x60** (rewound by 0x8b, TCB-indexed by 0x64) — see the RAM
test table in the register-map section. A chip with only the BAR 3 window backed
would pass config collection but fail here at the bank-2 0x60 scatter/gather test. All of
the RAM regions must echo their writes (established, B1; the 0x63 gate, the 0x62 = 0x81 write and the
bank-2 0x60/0x8b/0x64 scatter/gather test are read from the binary).

#### Attach failure codes

Every failure below makes `fcadp_ctlrinit` print the message, mark the controller dead and
return. The hardware-graph node and the `hinv` line for the port already exist at that point
(`fcadpattach` adds them before `fcadp_ctlrinit` runs), which is why a failed port still appears
in `hinv`. After that every control request to the port prints "Adapter fatal error -- unuseable"
and fails with an I/O error (IRIX source, `fcadpioctl`). Established from the IRIX source and
checked against the 6.5.30 objects (`sh_get_configuration`, `sh_read_link_speed`, `sh_run_bist`,
`fcadp_ctlrinit`).

| Message | Value | Raised by | Chip behaviour that causes it |
|---|---|---|---|
| `error -1 in getting config` | `NO_SRAM` | TCB-count probe | none of the five candidates echoes the 4-byte pattern 0x66 0xdd 0x55 0xaa through the BAR 3 TCB data bytes. The candidates are 1536, 1280, 1024, 768 and 512 TCBs less a fixed reserve of 4, so the index written to 0x64 is 1532, 1276, 1020, 764 or 508 and the count taken is that index plus one: 1533, 1277, 1021, 765 or 509 (established, `sh_get_configuration` in the 6.5.30 IP27 `hwconfig.o`, which subtracts 4 from each and adds 1 to the winner). `fcadp_ctlrinit` then caps the count at 512 and the unsolicited-receive count at 3, so the driver keeps 512 for the four larger candidates and 509 for the smallest |
| `error -2 in getting config` | `CANT_FIND_LINK_SPEED` | register 0x63 check | bank-4 0x63, masked with 0xfc and OR-ed with 0x02, is not 0xbe, 0x2e, 0xfe or 0x6e |
| `Error: initialization failure -1` | `CANNOT_LOAD_SEQUENCER` | microcode load | a word read back from the sequencer RAM port 0x14 differs from the word written |
| `Error: initialization failure -2` | `BIST_FAILED` | built-in self test | PCI config byte 0x0f has bit 0x80 (BIST capable) set; the driver sets bit 0x40, waits 2000 delay units (microseconds) and the low nibble of the byte is not zero (bit 0x01 microcode engine, 0x02 receive buffer, 0x04 send buffer). A chip that does not set bit 0x80 skips the test |
| `Error: initialization failure -3` | `RAM_TEST_FAILED` | `sh_init_1160_ram` | any RAM region in the table in the register-map section fails its echo test |

The probe order inside `sh_get_configuration` is: pause loop, clear 0x24 and 0x25, clear the PCI
error bits, select bank 4, write 0x62, read 0x63 (the -2 check), TCB-count probe (the -1 check),
read the chip revision. The chip revision at config 0x08 is stored but never tested, no chip
ID or revision register is read for a decision, and 0x62 is only written (value 0x81: eight 16-byte
scatter-gather elements, four scratch pages), never read back. Pause acknowledge at 0x22 is
checked only by the spin in step 1. In `sh_initialize` the order is: pause, RAM test (-3), BIST
(-2), set the transmit clock bits of 0x63, program the loop and SERDES registers, microcode load
and read-back (-1), start. So a model that wants the microcode download to happen needs only
the 0x63 byte, the pause acknowledge and the TCB pattern echo before it.

### Reset and firmware (sequencer) load

`fcadp.o:fcadp_ctlrinit` runs per controller: read the SEEPROM for the WWN and
board parameters, call `sh_initialize` to reset and bring up the chip, read the
MIA type, then start I/O. `hwconfig.o:sh_initialize` does **not** reset the chip: it
pauses it (`sh_prepare_config` writes `0x40` to host-control 0x22) and, on power-up
initialisation, runs `sh_init_1160_ram` to test/clear the internal RAM
(the `0x55aa`/`0xa5` patterns), invalidates the command-block table, and loads the
sequencer. The `0x43` reset exists only in error recovery (`fcadp.o:fc_reset_controller`, via
`hwutil.o:sh_reset_chip`). The microcode download (`hwutil.o:sh_load_sequencer`) is: disable
interrupts; write sequencer-control 0x00 = `0x01` and address 0x02 = `0`; stream
each 16-bit microcode word (byte-swapped) to the data port 0x14; reset the address
and read the words back through 0x14 to verify; write control 0x00 = `0x40` to run;
restore interrupts. The two microcode images are shipped **inside the driver**, as
static arrays: the mainline image `sh_mainline_code` (3912 bytes, `.data` of
`hwutil.o`) and the loop-init image `sh_lip_code` (1644 bytes, `.data` of
`hwlip.o`); `sh_reload_mainline_firmware` reloads the mainline image after a loop
event, and `sh_loadnrun_lip` swaps in the LIP image to drive a loop
initialisation, then restores mainline (established, B1).

### Queue and status-block setup (how the chip finds the rings)

This is the piece the command path was missing. The producer index at control-block
offset 0x82 only *counts* posted commands; the chip learns *where* the rings live from
addresses the driver writes at init. The controller software-setup routine in `hwutil.o`
(called from `sh_initialize`) programmes three host-memory regions and
`hwconfig.o:sh_init_hardware` a fourth. The ring **base addresses go into the sequencer's scratch RAM**, not into
primary registers: the driver selects scratch page 0 (register 0x34 = 0) and writes
each 8-byte little-endian PCI bus address into the sequencer-RAM window one byte at
a time (`sh_output_paddr`).

| Region | How the chip is told | Cite | Grade |
|---|---|---|---|
| **New-TCB ring base** | 8-byte host PCI address of the TCB ring written to scratch offset **0x1c** | software-setup in `hwutil.o` → `sh_output_paddr` | established |
| New-TCB ring stride / count | Entries are **128-byte TCBs**; the ring holds as many entries as the TCB count the driver keeps: the probed count (one more than the largest candidate index that echoes, 1533 down to 509) capped at 512 by `fcadp_ctlrinit`, so 512 on a board with at least 1021 TCBs of SRAM. The driver's ring slot wraps at that count, but the producer index (register 0x2a, control-block offset 0x82) does not: it is a 16-bit running count of posts (IRIX source `sh_deliver_tcb`, `fc_get_rrtcb`). The driver reads the chip's consumer index (bank-4 register 0x6a, zeroed at init) before it loads the loop image and, to resume I/O, counts it up until it equals the saved post count (`sh_save_sequencer_state`, `sh_restore_pre_lip_queues`), so it expects a 16-bit running count too; that the chip keeps one is inferred, and a read of 0x6a on a real board after more posts than the ring holds would settle it. With 509 slots the running count modulo the ring size drifts at 65536, so the chip is inferred to track ring position some other way, such as the next-TCB link, which that resume path follows | `fcadpattach` (allocates count × 128 bytes), `sh_init_hardware` | established |
| **Done-queue base** | 8-byte host PCI address of the done queue written to scratch offset **0x08** | software-setup in `hwutil.o` → `sh_output_paddr` | established |
| **Done-queue size** | Negative entry count (the negated TCB count) written to scratch offset **0x48** as one 16-bit store (IRIX source `sh_setup_emerald_software`; two's-complement, so the sequencer is inferred to count up to zero); entries are 4 bytes, one per TCB | software-setup in `hwutil.o` | established |
| **Done-queue pass byte** | Scratch offset **0x45** written `0xff` and read back — 0x45 is this scratch byte, not a primary register, reached through the sequencer-RAM window | `sh_setup_doneq` | established |
| **Host status block** | 8-byte host PCI address written to the bank-4 status-block DMA registers at **0x70–0x77** | `sh_init_hardware` | established |
| **Completion arming** | Bank-4 register **0x29 bit `0x20`** arms completion/interrupt DMA posting. With the done-queue scratch set up, the per-source masks at 0x98/0x99 enabled, and the master interrupt enable at 0x22 bit `0x04`, this is what lets the chip post completions and raise interrupts; a doorbell write to 0x2a then starts command fetch | `sh_init_hardware`, `sh_deliver_tcb` | established |

**Done-queue tag / toggle rule (exact).** Each 4-byte done-queue entry is
`{ TCB handle (2, little-endian), status (1), pass-count (1) }`. At setup every
entry's pass-count byte (+3) is initialised to **0xff**, and the driver holds an
expected pass value starting at **0**. The chip writes into the pass-count byte the
**number of laps it has made around the ring, modulo 256**, starting at 0 on the first
lap. The ISR consumes an entry while its pass-count **equals** the expected value; when
it reaches the end of the ring it bumps the expected value by one, so the chip's
0→1→2… lap counter and the driver's expected counter stay in step. The `0xff` sentinel
guarantees no not-yet-written slot matches the initial expected value 0. (Front-end and
back-end ISRs keep separate expected counters over the same ring.) This is **not** a
one-bit toggle — it is a wrapping lap counter (`hwintr.o:sh_frontend_isr`,
`sh_backend_isr`; established, B1).

**Status-block mirroring.** The host status block is an 8-byte area whose first two
bytes mirror interrupt-status bytes 0x24 and 0x25. When an interrupt condition arises
the chip DMAs those bytes into the block, so the ISR reads interrupt status from host
memory without a PCI read; it then clears handled bits by writing them back to the chip
at 0x24/0x25 and clears its host-memory copy. A separate sequencer transfer-count area
is DMA'd for residual computation (established, B1).

### Serial SEEPROM (identity store)

The board SEEPROM is read through a **command-driven controller** — four cells in the
bank-0 register set, not a bit-banged clock/chip-select/data-in/data-out interface
Offset **0x6a** takes the word address (one byte store; the driver passes the word number as a byte and the write routines accept 0 to 0x3f),
offset **0x6b** takes the opcode and start bit and reports busy, and offsets
**0x68/0x69** return the read-data low/high byte. A word read writes the address to
0x6a, writes the read opcode (`0x61`, read-opcode bits + start) to 0x6b, spins on the
busy bit (`0x01`) at 0x6b, then reads 0x68 and 0x69. The sequencer must be paused for
the access (`hwutil.o:sh_read_seeprom`, `sh_write_seeprom`; established, B1).

**Write sequence** (`hwutil.o:sh_write_seeprom`; the driver's own copy `fcadp.o:write_seeprom` issues the same cell writes, **established**, both read in full, byte accesses throughout). Pause the sequencer and select bank 0. Write-enable: store `0xc0` to 0x6a, then `0x41` to 0x6b, and poll bit `0x01` of 0x6b until clear. For each word: store the word number to 0x6a, the low data byte to 0x68 and the high byte to 0x69, then `0x51` to 0x6b, poll bit `0x01` until clear, then wait for a delay loop of 32767 iterations in `sh_write_seeprom` (50 microseconds in `write_seeprom`), because busy drops early (the IRIX source's comment). Write-disable: store 0 to 0x6a and `0x41` to 0x6b, and poll. The read opcode `0x61`, the write `0x51` and the enable and disable `0x41` differ in the three command-select bits `0x40`, `0x20` and `0x10` of 0x6b, with `0x01` the start bit; the enable and disable choice is carried in the address cell (`0xc0` enable, 0 disable). That these are the usual serial-EEPROM read, write and write-enable cycles is **inferred** from the shape. The driver's `write_seeprom` first clears a write-protect bit (bit 7 of PCI config byte `0x4a`) by a read-cycle of word `0x20`, a 3-microsecond gap, then the config store, and sets it again the same way after the write; the page's target-abort probe below is the step before that.

**Capacity.** Both write routines refuse a word number above `0x3f`, so the driver treats the part as 64 sixteen-bit words (**established**, `sh_write_seeprom` in the 6.5.30 `hwutil.o`: a compare against 64 before the first store). The IRIX source also has a helper that accepts only words `0x20` to `0x3f`, with a comment that the part is protected on the first chip revision; the shipped driver never calls it. The real part's size is unknown (the driver reads only words 0 to 6); a 64-word part matches both limits. A model that keeps more than 64 words has no source for them.

| SEEPROM word(s) | Contents | Cite | Grade |
|---|---|---|---|
| 0 | Control / speed word. The driver checks its **low nibble (`word0 & 0xF`) against the expected multi-host-speed value `0xF`**; if it differs it tries to **reprogram** the SEEPROM (logs "reprogramming adapter for multi-host uses"). A word 0 with low nibble `0xF` (e.g. `0x000F`) avoids the reprogram path; a word 0 of 0 drives it (below), which fails harmlessly but is noisy | `fcadp.o:fcadpattach` | established |
| 2 | Media-interface (MIA) sense word. The driver masks it with `0x180`: **`0x180` = current sensing, `0x100` = voltage sensing; both mean "a media module description is present" and both make the driver read the module type from the SERDES status**. Any other masked value (`0x000`, `0x080`) prints "WARNING: SEEPROM MIA information incorrect - media_type == 0x…". The warning is **not fatal**. What happens next depends on the whole word: a word of exactly zero leaves the media type at 0 and skips the module read; a word that is non-zero in other bits (for example `0x0080`) also warns **but still reads the module type**, by voltage sensing, because the driver keeps the raw word as its flag. The word is only looked at when the WWN in words 3–6 is valid. Current sensing sets configuration flag 0x04 (`CURRENT_SENSING`); voltage sensing is the absence of that flag | IRIX source `fcadp_ctlrinit`; `fcadp.o:fcadp_ctlrinit` (word-2 read at `0x507c`, mask/compare at `0x5084`–`0x5098`, the non-zero test of the raw halfword at `0x5134`) | established |
| 3–6 | **World-Wide Name** — 8 bytes (four 16-bit words) read starting at word 3, assembled most-significant-word first into the 64-bit port name. A WWN is **valid** when it is non-zero, not all-ones, and not the unprogrammed signature (top 60 bits `0x2000_0800_6900_000`). A WWN of 0 gets the warning "invalid wwname 0x0", the media-type word 2 is not read (media type stays 0), and bring-up continues regardless with that invalid port name, which targets may reject at login | `fcadpattach` (`sh_read_seeprom(…,3,4)`) | established |

**Media-sense note (what word 2 selects, and what "copper" and "optical" mean to the
driver).** The driver has no copper-versus-optical switch. Word 2 only says *which of two
samples of the SERDES status register to trust* (see the loop-phase register table):
bit 7 set picks the sample taken after the lock-to-reference bit is also set (current
sensing), bit 7 clear picks the earlier sample taken with only the sync-enable bit set
(voltage sensing); bit 8 says the word is meaningful at all. The two low bits of that sample
are the **media-module type: 0 = no module sensed, 1 = multimode optical, 2 = single-mode
optical, 3 = unknown** (`hwutil.o:sh_read_mia_type`; established for the codes, read from the code and
checked against the two `0xeb` reads and `&3` masks in `hwconfig.o:sh_initialize`). Only a
non-zero type prints "Information: Optical MIA attached(N)". A board with a sensed optical
module therefore has word 2 = `0x0100` or `0x0180` and a SERDES status whose low
two bits are 1 or 2 in the selected sample; a **copper (DB9) board** has the same word with the
low two bits 0 (the copper port has no sensed module, so type 0 and no "Optical MIA" line)
(inferred — the code cannot tell a copper port from an empty optical socket, and the XT-FC-2P
syslog quoted in U1 is not held with that line either way). **Which of `0x100` or `0x180` a
real copper or optical board's SEEPROM actually carries is unknown**; the driver is satisfied by
either, and neither value says copper or optical (the driver learns that only from the
two low bits of the SERDES status). A SEEPROM image dump from a real board
would settle it; a model that must satisfy IRIX can return `0x0180` (or `0x0100`) in word 2 with
a valid WWN and 0 in the SERDES media bits.

The **loop host-id is not stored in the SEEPROM.** The driver sets the host-id to an
invalid value at attach and the real AL_PA is settled during loop initialisation; the
only host-id input is the driver tunable `fcadp_hostid` (default 125, B2), used as the
preferred loop address (established, B1/B2).

**SEEPROM reprogram path and the "Signal Target Abort" check.** When word 0's low nibble
is wrong the driver enters its SEEPROM-write path (`fcadp.o:write_seeprom`). That path
begins by **deliberately provoking a PCI target abort**: it does a four-byte read of the
bank-0 register at **0x1c** (which the bus presents as two 16-bit accesses at 0x1c and
0x1e) expecting the chip to answer with a target abort, then reads the chip's PCI
configuration status byte (config offset 0x07) and requires the **Signal-Target-Abort bit
(0x08)** to have set — if not, it prints "Signal Target Abort not set in PCI status
register" and gives up on the write. A valid word 0 (low nibble 0xF) keeps this path from being entered; if it is entered, a read of
bank-0 register 0x1c has to raise a target abort and set config-status bit 0x08. This
diagnostic is only reached on the reprogram path, not during normal init (established, B1).

### Register names and sizes from the IRIX 6.5.7 driver source (established)

The IRIX 6.5.7 driver source names the registers this page decodes from the binary, and agrees with every offset and bit
read from the binary. The additions it makes:

| Register | Source names and bits |
|---|---|
| `0x22` host control | `0x80` pause at top of loop, `0x40` pause, `0x20` I/O page, `0x10` access token, `0x08` power down, `0x04` interrupt enable, `0x02` Fibre Channel block reset, `0x01` chip reset. The reset the driver issues writes `0x43`. |
| `0x23` error | bit names `0x80` CRPARERR, `0x40` MPARERR, `0x20` CMC_RAM_PERR, `0x10` DRHPARERR, `0x08` DSSPARERR, `0x04` DRCPARERR, `0x02` SQPARERR (sequencer parity), `0x01` ILLOPCODE (illegal opcode). All are error flags; the source gives no fuller expansion of the first six. |
| `0x24` / `0x25` post status | `0x24`: `0x08` loop attention; `0x25`: `0x80` PCI error, `0x40` hardware error, `0x20` software error, `0x10` sequencer interrupt, `0x08` external, `0x04` host real-time-clock expiry (CRTC_HST_INT, not a completion source), `0x02` break, `0x01` loop-initialisation interrupt. |
| `0x62` size select (bank 4) | bits 1:0 scratch pages (0 = 2, 1 = 4, 2 = 8, 3 = 16), bits 5:3 external-variable table size, `0x80` eight 16-byte scatter/gather elements, `0x40` sixteen 8-byte elements. The driver writes `0x81` (64-bit addresses) or `0x41`; the RAM test skips scratch page 3. |
| `0x63` clock generator control (bank 4) | the driver keeps bits 7:2 (mask `0xfc`; bit `0x40` is the low-frequency flag, `0x80` 20-bit mode, bits 3:2 clock out) and ORs in `0x02`, the full-reference-clock transmit setting. Source comment: the low two bits read back invalid behind the hub (the comment's wording), so the driver forces 2. |
| `0x7c` host command 0 (bank 4) | `0x80` master-parity check enable, `0x40` data-parity check enable, `0x02` dual interrupt request, `0x01` hold DMA channel. The init default `0xc0` enables both parity checks. |
| `0xa1` loop state (bank 1) | `0x80` LIP received, `0x40` loop-port bypass received, `0x20` loop-port enable received, `0x10` arbitration-F0 received, bits 3:0 port state (open-initialised is 9). `0xa4` is the arbitrated-loop time-out, default `0x60`; the source gives its unit as 154 ms per count in the register header and 154 us in the configuration structure, so the unit is unknown. |
| `0xd0` ordered-set control (bank 1) | `0x80` send ordered set continuously; the source also defines the values `0x28`, `0x29`, `0x2a`, `0x2b` for LIP F7,F7, LIP F8,F7, LIP F7 with AL_PA and LIP F8 with AL_PA. |
| `0xe1` link error status (bank 3 writes) | `0x01` loss of signal, `0x02` loss of sync time-out, `0x20` link reset, `0x40` link enable. |
| `0xea` / `0xeb` serdes control / status (bank 1) | control: `0x20` fault interrupt enable, `0x10` link-not-in-use interrupt enable, `0x08` lock to reference clock (low), `0x04` lock-reference enable, `0x02` sync enable, `0x01` loopback enable. Status: `0x10` fault, `0x08` link not in use. |

**Sequencer RAM size (established).** The driver's saved-state record for the sequencer program RAM is 4096 bytes
(2048 sixteen-bit words), which is the size the RAM load and save routines assume; the mainline image is 3912 bytes and
the loop-initialisation image 1644 bytes, so the two are swapped in rather than held together. Whether the silicon holds more is
unknown; a read of the part's documentation (no public programming manual exists) settles it. The sequencer-RAM
address auto-advances on both reads and writes in the driver's load and save loops (established).

### PCI class, XIO widget and bridge

| Item | Value | Grade |
|---|---|---|
| PCI class / subclass / prog-if | Held in the chip's PCI config space (offsets 0x0b/0x0a/0x09). The driver binds purely on the vendor/device key `0x9004 / 0x1160` (`pciio_driver_register`) and never reads the class, and the IRIX Bridge PCI layer enumerates and attaches by vendor/device, not class — so IRIX does not gate attach on the class value (the conventional Fibre Channel class is 0x0c / 0x04). The chip's actual class bytes are still not established from the driver | inferred that attach does not depend on it; unknown for the exact bytes — a config-space dump of real hardware settles them |
| XIO widget ID and address decode | A property of the host machine's XIO→PCI bridge, supplied by IRIX's generic bridge layer; `fcadp` never touches XIO or the widget directly | unknown — a host hardware-graph / widget-ID capture settles it |
| SGI bridge revision | Likewise a host-board property, not readable from `fcadp` | unknown — host bridge identification settles it |

### What the Octane PROM assigns to the XT-FC-2P (X9-FC-2P)

The board presents its two ports as PCI devices 0 and 1 behind the XIO Bridge, so the PROM treats them as slots 0 and 1. The chip
is the same AIC-1160, revision 1 or 2, as on the public card whose BARs were measured (BAR 0 I/O 256 bytes, BAR 1 and 2 a 64-bit
4 KiB memory region, BAR 3 I/O 256 bytes, 64 KiB ROM), so the PROM's arithmetic gives **inferred** placements: port 0 BAR 0 I/O
`0x200000`, BAR 1 memory `0x200000`, BAR 3 I/O `0x204000`, ROM `0x210000`; port 1 the same plus `0x200000` (BAR 0 `0x400000`,
BAR 3 `0x404000`, ROM `0x410000`); each command word gets 7. BAR 3 is left unassigned only if BAR 1 reads back zero (the walk
stops at the first absent BAR). Whether the XIO board's BAR 1 is present is unknown: the driver clears BARs 1 and 2 itself, which fits either. A config-space dump of a real XT-FC-2P before the kernel runs would
settle it. The full routine is in [the PROM assignment page](../../software/firmware/ip30/prom-pci-assignment.md).

### The same board on an Octane (IP30, IRIX 6.5.21)

Checked against the 6.5.21 IP30 kernel and `fcadp` archive (kernel SHA-256 `c5cb4521…`;
`usr/cpu/sysgen/IP30boot/fcadp.a`, 203,988 bytes, SHA-256 `6d8f8c6b…`).

| Question | Answer | Grade |
|---|---|---|
| Does the 6.5.21 IP30 driver take a different value list, mask or width at bank-4 0x63 than 6.5.30 IP27? | **No.** `hwconfig.o`, `hwutil.o`, `hwintr.o`, `hwlip.o`, `hwtrans.o` and `ulmutil.o` of the 6.5.21 IP30 archive have the same code bytes as the 6.5.30 IP30 and IP27 archives (only the compiler option note and the line table differ). `fcadp.o` matches the 6.5.30 IP30 build and differs from the IP27 build in one routine, `fcadp_mapbp` (frame size and register allocation; a DMA-mapping routine off the config path, not traced instruction by instruction). In every build `hwconfig.o:sh_read_link_speed` (text offset 0x2a4, 168 bytes) writes 0x44 to register 0x2c, does one byte read of 0x63, forms `(value & 0xfc) \| 0x02`, and accepts exactly 0xbe, 0x2e, 0xfe or 0x6e (stored divisors 1, 2, 2, 4); anything else returns 1 | established (disassembly; sections compared byte for byte) |
| Can "error -2 in getting config" come from anywhere else? | No. The only −2 return in `sh_get_configuration` (text offset 0, 676 bytes; at offset 0xe8) is the non-zero return of the link-speed routine; the TCB-count probe fails with −1. So a −2 means the byte read of BAR 0 + 0x63, after the 0x44 write to BAR 0 + 0x2c, returned a value outside the list | established |
| What touches widget offset `0xc00000` on an Octane? | The IP30 kernel's Bridge flash driver (`srflash_attach`), not `fcadp`. The Bridge map has registers at 0, type-0 config space for devices 0 to 7 at 0x20000, device PIO windows at 0x200000 (device 0, 2 MB), 0x400000 (device 1, 2 MB) and 0x600000 to 0xbfffff (1 MB each), and the external flash, two 2 MB chip selects, at 0xc00000. The driver registers for the Bridge widget identity (part 0xc002, manufacturer 0x36), so the kernel runs it for **every** Bridge, including this board's. It maps the register block; returns quietly unless Status bit 5 (PCI mode) is set; maps flash offset 0xc00000, size 8; sets Control bit 31 (flash write enable); stores 0x9090; reads the halfwords at offsets 0 and 2 and wants 0x00b0 and 0x66a8; on a mismatch repeats at 0xe00000; then clears Control bit 31 and gives up without a message. It sets up no fault handler. The 6.5.21 IP27 kernel has no such driver (no `srflash` symbol or string), so the board never touches the flash window on an Origin 2000 | established for the IP30 routine and the IP27 kernel; inferred that the 6.5.30 IP30 kernel does the same (not read). The faulting access in that probe is at physical address `0x19c00000`, which is widget 9's base (`0x19000000`) plus `0xc00000`; the faulting instruction (kernel text offset `0xd850c`) is the first load in that flash driver's attach routine, immediately after it stores `0x9090` (the flash read-identifier command) through its mapping of widget offset `0xc00000`. No `fcadp` code is on the path (established, from the disassembly of the 6.5.21 IP30 kernel; the access is the first load of that routine). |
| What must the board's Bridge do? | Real X9-FC-2P boards attach on Octanes (U3, D1) without a bus error, so on the real board either a flash is fitted or an empty select reads without faulting. The probe needs the reads of 0xc00000 and 0xe00000 and the 16-bit store to complete, and the reads must not be 0x00b0 / 0x66a8 (all ones passes). What the real board returns is not known | established for what the probe needs; unknown for the board. A read of flash offset 0 on a real X9-FC-2P settles it |

#### How the IRIX 6.5.21 kernel places the board's BARs

Read from the 6.5.21 IP30 kernel and the 6.5.21 Origin kernel (the Bridge slot set-up and address
allocator functions).

| Question | Answer | Grade |
|---|---|---|
| Where does the kernel allocate an I/O BAR? | From a per-Bridge pool, not from the device window. At Bridge attach it builds three pools: **I/O space starts at 0x200000, runs to about 0x10000000, in 1 MB units**; one memory range starts at 0x4000 and is 0xfc000 long in 16 KB units; the other 32-bit memory range starts at 0x200000 in 1 MB units. The pool is chosen from the BAR's recorded type. Every I/O BAR therefore takes a whole 1 MB unit, first fit, shared by all slots on the Bridge. Origin 2000 placements (BAR 0 = 0x200000, BAR 3 = 0x300000) follow from this | established (disassembly; the allocator and pool set-up are the same code in both kernels) |
| Does it keep an address firmware already assigned? | It tries. The slot set-up reads each BAR; if the command register's I/O-decode bit is set it takes the BAR's address as firmware's assignment and asks the pool to reserve it. Later, only a BAR whose recorded address is below its size (unassigned) is given a fresh allocation | established for the mechanism; unknown for what the reserved size is in practice and when the reserve is skipped |
| Does the kernel treat the AIC-1160 specially? | Yes: when it turns decoding on it enables bus master and **I/O decode only** for vendor 0x9004 device 0x1160, and I/O plus memory decode for other devices | established |
| What BARs does the real chip present? | See [PCI BARs of the chip](#pci-bars-of-the-chip): BAR 0 and BAR 3 I/O 256 bytes, BARs 1 and 2 one 64-bit memory BAR of 4 KiB, none shown at 4 and 5 in the captured listing, 64 KiB ROM. It agrees with the kernel's I/O-only decode | established for the chip (lspci of an AHA-F950 card); inferred for the XIO board |

#### The firmware-placed BAR 0 and the kernel's reserve

With command word 0x7 and BAR 0 reading 0x200001 / 0x400001, the 6.5.21 IP30 kernel's slot set-up masks the
type bit off, takes the lowest set bit of the address as the size (2 MB / 4 MB) and asks the I/O pool to
reserve that range; the range fits the pool, so the type bit is not what defeats the reserve (established). All slots
do this before any slot allocates its unassigned BARs (established). The reserve is made in the pool selected by the BAR's
recorded space code, passed as an argument: code 2 for an I/O BAR (the I/O pool, `0x200000` to about `0x10000000` in 1 MiB
units, first fit, size from the lowest set bit after the type bit is masked off, so `0x200001` reserves 2 MiB at `0x200000`) and
code 5 for 32-bit memory (established from the call arguments and the breakpoint run; space codes from the IRIX 6.5.7 PCI
header: 2 I/O, 4 memory, 5 32-bit memory, 6 64-bit memory). The 6.5.21 kernel passes the I/O reserve a stack value that nothing
sets on that path (`0xa8000000` in the traced run), so no pool matches and the failure is silent; the on-board Bridge's reserves,
which take the recorded-code path, got 5. The alignment is the pool unit (1 MiB for I/O); a range that already lies inside the
pool is not what defeats it. Whether a real board plus the
real PROM ends with the same BAR 0 / BAR 3 overlap is therefore not settled (unknown); a config-space dump of a
real board, or the pool and result of the reserve call in a run, settles it.

#### Firmware-placed BAR 0 and the 6.5.21 reserve defect

The 6.5.21 IP30 kernel reserves a firmware-placed I/O BAR using a space code read from a stack slot that nothing
initialises on the I/O path (the only other writer stores a memory-space code), so the reserve misses the I/O pool
and a later allocation of the unassigned BAR 3 can land on BAR 0; the 6.5.30 kernel passes the recorded code.
Established from both kernels and a breakpoint run. The IP30 PROM does place a slot 0 card's BAR 0 at 0x200000
(and BAR 3 at 0x204000 if BAR 1 sizes non-zero; [next subsection](#what-the-ip30-prom-does-with-a-pci-card-on-an-xio-bridge)), so the overlap needs a real XIO board
whose BAR 1 reads as absent: unknown, settled by a config-space dump of a real board. The kudzu repository's kernel I/O page names the slot set-up routines; the reserve defect itself is not written up there yet.

**Locators in the 6.5.21 IP30 kernel (established; kernel text base `0xa800000020004180`, addresses are kernel offsets).**

| What | Address | Note |
|---|---|---|
| `pcibr_slot_info_init` | `0x8f3b0` | records every BAR of every slot; the 6.5.30 kernel rewrote it (frame `0x270`) |
| Raw BAR value masked with -4 before use | `0x8f8b0` to `0x8f8bc` | bit 0 (the I/O type bit) never reaches the size |
| Address zeroed only when the command word's I/O-decode bit is clear | flag stored at `0x8fb08`, applied by a conditional move at `0x8f8cc` | command word `0x7` keeps the address |
| Size passed to the reserve | `0x8f8e0` to `0x8f910` | lowest set bit of the masked address (2 MB for `0x200000`, 4 MB for `0x400000`) |
| Reserve call to `pcibr_bus_addr_alloc` (`0x91928`) | `0x8f918` | its space-code argument is read from a stack slot at `0x8f914` |
| Space-code slot (stack slot `+0x1b8`) initialised once from the stack word at frame +0x38 | load at `0x8f620`, store at `0x8f628`; the constant 5 is stored to it at `0x8fa24` and `0x8fa34` on the 64-bit memory path (space 4 recorded at `0x8fa24`); the BAR type bit only picks the I/O path at `0x8f8b8` | nothing on the I/O path writes it; it holds residue of an earlier deeper call |
| Only other store to that slot is the constant 5 | `0x8fa34` | on the 64-bit-memory-BAR path, so a device with such a BAR (the on-board Bridge's) sets code 5 for its later BARs, I/O BARs included |
| The I/O path stores the correct code 2, but in a different slot (+0x238) | `0x8f8dc` | the reserve call does not read that slot |
| `pciio_device_win_alloc` and `rmalloc_reserve` | `0x96df4`, `0x18f494` | the reserve routine returns 0 on success and on failure alike, and the caller does not look at the result, so a failed reserve is silent |
| `pcibr_attach2` calls the slot-info routine for every slot, then the address-space routine for any | calls at `0x84740` and `0x84770` | so all firmware reserves precede every fresh allocation |
| `pcibr_slot_addr_space_init` | `0x903f4`; requests BAR 3's space with the constant 2 at `0x90930` | so BAR 3 is allocated from the I/O pool |
| 64-bit memory BAR in the slot-info routine | from `0x8f954`; type bits saved at `0x8f968`; type 4 handled at `0x8fa00`, `0x8fd0c` and `0x8f7d4` | a non-zero upper dword zeroes the recorded address; otherwise the BAR is treated as a 32-bit memory BAR (space 4) and BAR 2 is skipped (index advance at `0x8f7e4` to `0x8f800`) |
| Address-space routine allocates a memory BAR from space 4 if the type is 2, else space 5 | `0x90970` to `0x9098c` | 64-bit or not |
| Address-space routine sizes the expansion ROM | from `0x908a0` | allocates from space 5 when the ROM is present and unassigned |
| 6.5.30 `IP30boot/pcibr.o`: the space code is the one recorded for the BAR | offsets `0xbc70` to `0xbce4` | no read of an uninitialised slot, so a PROM-placed BAR 0 is protected |

A debugger run of the 6.5.21 kernel stopped at the allocator showed the on-board Bridge's reserves passing space code 5 and both of the FC board's reserves passing `0xffffffffa8000000`, and the stack word at frame +0x38 holding `0xa800000020ba4000` (established). That is kernel state, not a hardware value. The one open item is which earlier call leaves the residue: a write watchpoint on that stack address from `pcibr_attach2` to the first slot-info call would settle it. Unknown.

#### What the IP30 PROM does with a PCI card on an XIO Bridge

[The PROM's PCI assignment pass](../../software/firmware/ip30/prom-pci-assignment.md) has the branch-by-branch read. From the 6.5.30 IP30 PROM (SHA-256 `ee4722ca…`, routine at 0x1fc53218, started from the bridge set-up at
0x1fc52a38) and the 6.5-base PROM (SHA-256 `73bf1087…`, same routine at 0x1fc54560 to 0x1fc54a20). It runs for
every XBridge widget, and for a Bridge widget whose status bit 0x20 (PCI mode) is set, whether or not the
widget is the boot path (E). For each slot with a non-zero ID word it clears the command word, walks BARs at
offsets 0x10 to 0x24, and for each: clears it, sizes it with all-ones, rounds the running I/O or memory cursor up
to the slot's window granule (2 MB for slots 0 and 1, 1 MB for the rest) before the slot's first BAR, places the BAR at
the cursor rounded to the larger of its size and 0x4000, and advances the cursor (E). The walk **stops at the
first BAR that sizes to zero**, then sizes the expansion ROM, so BARs after an absent one are left unassigned
(E). After BAR 0 it writes the slot's Device register (window base = BAR 0 address >> 20) and finally ORs 7 into the command word (E).
Only the IOC3 ID (device 3, vendor 0x10a9) is special-cased (BAR 0 only); the class code is never read (E).
Hence a 256-byte I/O BAR 0 in slot 0 lands at 0x200000 and in slot 1 at 0x400000 (E). A 64-bit memory BAR is
recognised from the type bits read back after clearing (0x1fc534b8 to 0x1fc534c0): only its low dword is sized, the
upper dword is written 0 and the walk steps over it to the next BAR (0x1fc53554) (E). With the measured layout
(see above) slot 0 gets BAR 0 I/O 0x200000, BAR 1 memory 0x200000 (memory space is separate), BAR 3 I/O 0x204000
(I/O cursor after BAR 0, 0x4000 minimum alignment) and the 64 KiB expansion ROM address 0x210000, written with the
enable bit clear (E for the routine, I for the board, which has the same chip). The 6.5.21 kernel treats a placed
64-bit BAR like a 32-bit one and also steps over its upper half, so BAR 3 counts as assigned (E).

### Command / response path

Commands are **transfer control blocks (TCBs)** built in host memory and handed to
the chip by doorbell; completions come back as fixed-size entries the chip writes
into a **done queue** in host memory, flagged by an interrupt. The layout below is
from the IP30 objects and was cross-checked identical on IP27 and IP35: the command
doorbell offset, the producer-index location and the CDB offset match byte-for-byte,
with identical argument wiring in `fill_normal_tcb` (established, B1).

All offsets are from the start of the TCB (the block `fill_normal_tcb` fills through
the pointer the driver's command-block header carries). **Endianness matters and is
mixed**: the TCB's own control fields — the handle, the buffer addresses and the
transfer lengths — are stored **little-endian** by three helper routines that write
one byte at a time, low byte first (`fcadp.o:assign_int16`/`assign_int32`/
`assign_int64`), because the chip is a little-endian PCI device; but the embedded
FCP command fields that travel on the wire are stored in **big-endian / FC network
order** (the data length at 0x40 is written with an unaligned `swl`/`swr` pair, and
the SCSI CDB is copied through verbatim), exactly as Fibre Channel requires (established, B1).

#### TCB byte layout (built by `fcadp.o:fill_normal_tcb`)

The block carries, in order, a **32-byte FC frame header at 0x00–0x1f**, four TCB
control bytes at 0x20–0x23 (the data direction/class at 0x21 and the data-descriptor
mode at 0x23), a standard 32-byte FCP_CMND information unit at 0x24, and then a TCB
descriptor area with the DMA addresses and lengths. The frame-header image is 32 bytes
(the IRIX source's outbound frame-header structure, byte for byte the span the driver fills): OX_ID at 0x00, D_ID/AL_PA at 0x04,
R_CTL at 0x07, TYPE at 0x0f, F_CTL at 0x0e and 0x10–0x11, and a sequence-config byte at 0x1c (established, source structure; the
roles of the bytes the driver never stores are inferred from the field names). The FCP_CMND interpretation is anchored by the CDB landing at 0x30: an
FCP_CMND unit of FCP_LUN(8) + FCP_CNTL(4) + FCP_CDB(16) + FCP_DL(4) places its CDB at
0x30 only if the unit starts at 0x24, and every field the driver writes lines up with
that (LUN bytes at 0x24, a direction byte at 0x2f, CDB at 0x30, data length at 0x40).
The chip-control fields after 0x40 are written by the little-endian helpers and by the
scatter-gather mapper.

| Offset | Width / order | Field (meaning) | Cite / grade |
|---|---|---|---|
| 0x00 | 2, LE | **Originator exchange ID (OX_ID) = the TCB handle / command tag.** The same value is written again at 0x68 and echoed in the done-queue entry, so it is the chip's command identifier | `fill_normal_tcb` via `assign_int16`; established |
| 0x02 | 2 | Responder exchange ID (RX_ID), set to 0xffff (unassigned) on an outbound command | `fill_normal_tcb`; established |
| 0x04 | 3 | **Destination ID (D_ID)** of the target; on a loop its low byte (0x04) is the target AL_PA, looked up in the target-id→AL_PA table. The chip fills the source ID itself from its own loop address, so the TCB has no S_ID | `fill_normal_tcb`; established |
| 0x07 | 1 | **R_CTL byte** (chip encoding, not the wire value): **0x01** for a SCSI (FCP) command; 0x22 for a link-service request, 0x23 on the expected reply. The wire R_CTL of FCP_CMND is 0x06, so 0x01 is not the on-wire value. 0x22/0x23 match the real ELS values | `fill_normal_tcb`/`fill_plogi_tcb`; established that the bytes are written, inferred for their meaning |
| 0x09 | 1 | Frame delimiter: **0x05** = class-3 normal | `fill_normal_tcb`; established |
| 0x0e–0x11 | 4 | **F_CTL / TYPE.** 0x0e = F_CTL2 (0x29 for a SCSI command); **0x0f = FC-4 TYPE: 0x08 = FCP (SCSI), 0x01 = extended link service**; 0x10 = F_CTL0 (0x08); 0x11 = F_CTL1 | `fill_normal_tcb`; established for the stores at 0x0e (0x29), 0x0f (0x08) and 0x10 (0x08), re-read in the IP27 object; **the normal builder does not store at 0x11**, so F_CTL1's value for a SCSI command is whatever the block held before (unknown; settled by a capture of a command frame on the wire), and its name is inferred. The link-service builders (`fill_plogi_tcb`, `fill_adisc_tcb`) store a four-byte big-endian word at 0x10 to 0x13 (PLOGI constant `0x000100f4`): established that the word is written; the field split inside it is inferred |
| 0x13–0x15 | 3 | Sequence ID (0x13) and sequence count (0x14–0x15) | **inferred.** Re-read: `fill_normal_tcb` has no store to 0x13 to 0x15. The only store reaching 0x13 in the builders read is the link-service word above. The names follow the FC frame-header layout, not a store |
| 0x16–0x1b | 6 | Parameter field (0x16–0x19) and the target's buffer-to-buffer credit (0x1a–0x1b) | **inferred** (names from the source structure). The builders store neither; the source records that the login credit is deliberately not copied here because it does not work with the chip's workarounds |
| 0x1c | 1 | Loop open / fairness flags: **0x18** when host-unfair is set (open half-duplex), **0x40** otherwise (open half-duplex, arbitrate fair) | `fill_normal_tcb`; established |
| 0x21 | 1 | **TCB control byte — command-type discriminator.** 0x00 = SCSI read / no-data initiator command, **0x01 = unsolicited-receive buffer** (a posted receive TCB, below), **0x02 = SCSI write** (data-out direction bit), **0x0a = send-link-command / receive-link-reply** (every PLOGI / PRLI / ADISC). This is a primary way the sequencer tells a link service / receive buffer from a SCSI command | `fill_normal_tcb`/`fill_unsol_tcb`/`fill_plogi_tcb`; established |
| 0x23 | 1 | Data-descriptor mode: **0x08** = one directly-addressed data buffer, **0x0b** = scatter-gather list, **0x0c** = no data. Set by the mapper, overwriting an earlier value | `fcadp_map` / `fcadp_maplist`; established |
| 0x24 | 8, FC order | FCP_LUN. The driver writes the request's LUN bytes here (first two bytes from the SCSI request) | `fill_normal_tcb`; established that LUN data lands here, inferred for full 8-byte LUN form |
| 0x2c | 4 | FCP_CNTL. Byte at **0x2f** carries the transfer-direction control: **0x02 = read** (data to host), **0x01 = write** (data from host) | `fill_normal_tcb`; established for the 0x2f direction byte, inferred for the rest of FCP_CNTL |
| 0x30 | 16 | FCP_CDB — the SCSI CDB, `bcopy`'d in from the request, length taken from the request's CDB-length field. **Confirmed at 0x30 on IP27/IP30/IP35** | `fill_normal_tcb` `bcopy(dst=tcb+0x30, …)`; established |
| 0x40 | 4, **big-endian** | FCP_DL — the FCP data length, in FC network byte order (`swl`/`swr`) | `fill_normal_tcb`; established |
| 0x44 | 8, LE | **Next-TCB link:** PCI bus address of the next slot in the driver's circular TCB queue (`fc_next_rrtcb` returns a TCB slot, not a data or response buffer). The unsolicited and LIP TCBs carry the same link | `fill_normal_tcb` via `assign_int64`; established for the address, inferred that the chip uses it as a chain link |
| 0x4c | 8, LE | **Data DMA pointer.** For mode 0x08 it is the PCI bus address of the single data buffer; for mode 0x0b it is the PCI bus address of the scatter-gather list | `fcadp_map` / `fcadp_maplist` via `assign_int64`; established |
| 0x54 | 4, LE | **Transfer length** (byte count) for a single buffer (mode 0x08). In list mode (0x0b) the driver writes **zero** here; no entry count exists, and the list is terminated by the end flag in its last descriptor | `fcadp_map` / `fcadp_maplist` (`assign_int32` single, zero-store list); established |
| 0x58 | 8, LE | PCI bus address of the 256-byte FCP response / sense buffer (the driver's per-command sense area) | `fill_normal_tcb` via `assign_int64`; established |
| 0x60 | 4, LE | Data length (copy of the transfer length). The IRIX source names the field a transfer-ready count that the sequencer reuses, so the chip may overwrite it after the command is posted | `fill_normal_tcb` via `assign_int32`; established for the store, established for the source name, unknown for the sequencer's later use (settled by decoding the microcode or a capture of a completed TCB) |
| 0x64 | 1 | **Host-configuration byte** (per-TCB copy of the chip's host-configuration control register, source name `hst_cfg_ctl`). The driver writes **0x14** for a SCSI command and **0x11** for a link-service request (PLOGI, PRLI, ADISC): auto-load flag `0x10` plus a payload-size code in the low bits (4 = 2048 bytes, 1 = 256 bytes). The driver's own chip-register write of the same register uses code 4 | `fill_normal_tcb`, `fill_plogi_tcb` (source, and the 6.5.30 builders re-read); established for the values written and the source names; inferred for the on-chip effect (the sequencer's use of the byte is microcode behaviour: settled by decoding the microcode or a capture of the chip's payload size on a link-service frame) |
| 0x68 | 2, LE | TCB handle, repeated | `fill_normal_tcb` via `assign_int16`; inferred |

The sibling builders produce the link-service frames through the same mechanism:
`fcadp.o:fill_plogi_tcb` (N-port login), `fill_prli_tcb` (process login),
`fill_adisc_tcb`, `fill_abts_tcb` (abort), `fill_lip_tcb`, `fill_unsol_tcb` and
`fill_prim_tcb` (loop primitives). They differ in the FC/FCP framing bytes, not in the
posting or completion path; the link-service framing and the loop-discovery flow are
detailed in the link-service section below (established, B1).

#### Scatter-gather descriptor format

A scatter-gather descriptor is **16 bytes on a 16-byte stride**: an 8-byte
little-endian PCI bus address at +0, a 4-byte little-endian byte count at +8, then
**4 reserved bytes at +12**. The list has a **16-byte stride**
(not 12 bytes: the entry includes the reserved tail). Per entry the driver writes
only the first 12 bytes — the address with `assign_int64` and the count with
`assign_int32` — and does not write the reserved tail in the per-entry loop; the driver then calls the control-block swap routine over the list, but that routine
is an empty stub in the shipped objects, so nothing is reordered and the reserved bytes
come from the zero-initialised backing buffer. The **last descriptor is flagged** by setting the top byte of its
length word (entry byte +11, the most-significant byte of the little-endian count) to
`0x01`; real segment lengths are a page or less, so that high byte is free for the
end-of-list marker. For a single-segment transfer the descriptor is embedded in the
TCB at 0x4c/0x54 (mode 0x08). For a multi-segment transfer, `fcadp.o:fcadp_maplist`
walks the kernel address/length list, translates each segment through the PCI bridge
(`pcibr_dmatrans_addr`), writes the 16-byte descriptors into a separate list buffer,
and points the TCB at that list (mode 0x0b), zeroing the 0x54 word (there is no entry count; the end flag in the last descriptor terminates the list). The stride is the
size of the driver's scatter/gather descriptor (8 + 4 + 4
bytes), confirmed by the per-entry indexing in `fcadp.o:fcadp_maplist`/`fcadp_map`
and by the allocation size. DMA addresses are
real PCI-bus addresses produced by the Bridge DMA path, not raw physical addresses
(established, B1).

#### Posting: producer index and command doorbell

`hwtrans.o:sh_deliver_tcb` posts a built TCB. It reads a **16-bit producer index**
the chip keeps in the host-resident control block (at control-block offset 0x82),
increments it, masks it to 16 bits, writes the new value back to that location, and
writes the **same value to the command doorbell at register 0x2a** as a 16-bit
little-endian store (`outMemWord`). So the doorbell value handed to the chip is the
post-increment producer index, i.e. the count of commands ever posted modulo 2^16;
the chip consumes command blocks from a circular queue up to that index. This is
identical on IP27/IP30/IP35 (established, B1).

#### Done queue and consumer index

`hwutil.o:sh_setup_doneq` lays out the done queue in host memory and resets the
driver's expected pass counters. It initialises the queue entries by writing **0xff
into byte +3 and byte +7 of each 8-byte stride**, which makes each **done-queue entry
4 bytes** (the pass byte is at +3) with the initialisation loop unrolled by two. It
also writes 0xff to, and reads back, the done-queue pass byte at **sequencer
scratch-RAM offset 0x45** (reached through the sequencer-RAM window, not a primary
register — see the queue-setup section for the full mechanism and the exact pass-count
rule) (established, B1).

A done-queue entry, as read by `hwintr.o:sh_backend_isr`, is:

| Offset | Width | Field | Grade |
|---|---|---|---|
| 0x00 | 2, LE | Completed TCB handle (OX_ID) — the same tag written to TCB 0x00 | established |
| 0x02 | 1 | Completion status byte (see the code table below) | established |
| 0x03 | 1 | Pass byte. Initialised to 0xff; the chip writes the ring-lap number (mod 256) and the ISR consumes while it equals the expected value (full rule in the queue-setup section) | established |

The backend ISR pulls the handle out of entry bytes 0–1, stores it where the
completion layer reads it, advances the consumer, and calls `ulm_tcb_complete`
(established, B1).

**Completion status-byte codes** (entry byte 0x02; the sequencer sets them). For a
normal command these are transfer/frame outcomes; a LIP-TCB completion overloads a few
of the same values with loop-init meanings, and a successful LIP instead returns the
negotiated host AL_PA here.

| Code | Meaning (normal command) | Grade |
|---|---|---|
| 0x00 | Success, no error | established |
| 0x01 | Data overrun | established |
| 0x02 | Data underrun. The driver does not accept this as a short transfer: it logs "Error code 2" and fails the command with a hard error. A short transfer is reported as status 0x04 with the FCP_RSP underrun flag (see Short transfers) | established |
| 0x03 | TCB parity error | established |
| 0x04 | Error response — the target returned an FCP_RSP with status/sense (the driver then parses the response buffer) | established |
| 0x05 | Frame received out of order | established |
| 0x06 | Frame-format error | established |
| 0x07 | Count overflow (sequence ID / count / relative offset) | established |
| 0x08 | Frame came back undelivered — target not reachable (the "no device" case) | established |
| 0x09 / 0x0a | Bad start-of-frame / end-of-frame delimiter | established |
| 0x0b | Aborted | established |
| 0x0f | Primitive timed out | established |

For a LIP-TCB completion the same byte instead carries, on failure, 0x05 timeout,
0x06 non-participating, 0x07 hardware error, 0x09 old-port-state, 0x0a unexpected
close; on success it is the loop address the host negotiated (`fcadp.o:fc_lip_complete`,
`hwintr.o:sh_backend_isr`; established, B1).

#### Completion and the FCP response

`fcadp.o:ulm_tcb_complete` takes the completed handle, looks the command block up in
the driver's handle-indexed table (an inactive command is flagged by the low bit of
its table pointer), reads the command type, and dispatches on it. The type codes are
read straight out of the dispatch: **5 → SCSI** (`fc_scsi_complete`), 1 → LIP,
2 → ADISC, 3 → PLOGI, 4 → PRLI, 6 → unsolicited, 7 → ABTS (abort). Each has its own
completion routine (established, B1).

A command that completes cleanly needs none of this: the whole FCP_RSP path runs
**only when the completion status byte is 0x04 (error response)**. In that case
`fcadp.o:fc_scsi_complete` reads the FCP_RSP information unit the chip DMA'd into the
256-byte response/sense buffer (the `bzero(buf, 256)` before reuse fixes the buffer
size). It is a standard FCP_RSP IU:

| Response-buffer offset | Width / order | Field | Grade |
|---|---|---|---|
| 0x0a | 1 | FCP status flags (the FCP_STATUS byte). Bits the driver tests: **0x01 = response-length valid, 0x02 = sense-length valid, 0x04 = residual overrun, 0x08 = residual underrun** | established |
| 0x0b | 1 | SCSI status byte (passed up as the command's SCSI status; 0x28 = queue-full is handled specially) | established |
| 0x0c | 4, big-endian | FCP residual byte count. On underrun the driver takes this as the command residual; on overrun it is reported as a CDB/data-length mismatch | established |
| 0x10 | 4 | FCP sense-data length | established |
| 0x14 | 4 | FCP response-data length | established |
| 0x18… | — | Response-info then sense-info payload | established (the completion routine reads the byte at 0x1b; IP27 build `fcadp.o:fc_scsi_complete`, re-read); inferred (that it is the response code, and that the sense data follows the response info, from the standard unit layout) |
| 0x80 | 16 | **Adapter residual-info block.** The chip writes it little-endian and the driver reads it as written (its swap call is an empty stub in the shipped objects), so every field is plain **little-endian**: an 8-byte little-endian bus pointer to the current scatter-gather page at +0, a 3-byte little-endian current-segment residual (low byte first) at +8, and the current scatter-gather element index (high nibble) at +12. `hwutil.o:sh_get_residual_length` walks it plus the remaining scatter-gather entries to compute the untransferred byte count (derivation below), and **cross-checks it against the FCP_RSP residual**; a mismatch is a hard error. So the FCP_RSP residual is the primary figure and this block is the independent check — not a plain bytes-moved counter. The fields are plain little-endian as listed, with no per-unit byte reversal | established (the 8-byte value at +0x80, three single-byte loads at +0x88 to +0x8a and a byte load at +0x8c in `hwutil.o:sh_get_residual_length`, IP27 build; re-read); inferred (the roles of the pointer and the nibble, from how the routine uses them) |

#### How the driver turns the residual block into a byte count

Read in full from `hwutil.o:sh_get_residual_length` (6.5.30; the IP27 and IP30 copies have identical code) and its
one call site, `fcadp.o:fc_scsi_complete` at 0x54ac of the IP30 build.

**Call site (established).** Only the error-response path (status byte 0x04) gets here. The driver first sets the
command's residual from the FCP_RSP: on the underrun flag (0x08) the big-endian word at response +0x0c; on the overrun
flag (0x04) the CDB/data-length mismatch error; with neither flag, a hard error unless the response-length-valid (0x01) or sense-length-valid
(0x02) flag is set, then zero. It then calls the routine with four arguments: the adapter's state block, the response
buffer, the kernel address of the command's scatter-gather list buffer and that buffer's PCI bus address. A return of
zero leaves the FCP_RSP figure alone. A non-zero return that differs from it logs "residual mismatch A/B", stores result code 2 (a hard error) in the
command and reports the whole buffer as untransferred. In single-buffer mode (0x08) the list buffer is
not filled (inferred: only `fcadp_maplist`, used for list mode, writes descriptors there), so its contents mean nothing.

**Arithmetic (established, all 32-bit unsigned unless noted).**

1. `R` = the 3-byte residual at block +8 (low byte first). Byte +11 is not read.
2. `i` = the high nibble of byte +12 (stored back shifted down); the 16 bytes are zeroed on exit (`bzero` at 0x33dc).
3. If the 8 bytes at +0 are all zero, return `R`.
4. Otherwise `P` = the 64-bit little-endian value at +0 (`sh_convert`, 0x32b4), `L` = the list buffer's bus address,
   `base` = its kernel address. `off = ((P - 0x80 - L) mod 2^32) + 16*i`, `k = off / 16`, and the cursor is
   `base + 16*k - 16`, the descriptor before element `k`.
5. If the cursor descriptor's byte +11 (the end-of-list byte of a scatter-gather descriptor) is non-zero, return `R`.
6. Otherwise step forward one 16-byte descriptor at a time, adding each descriptor's 3-byte length (bytes +8 to +10)
   to `R`, and stop after adding the one whose byte +11 is non-zero. Return `R`.

The result is the current segment's remaining count plus the full length of every descriptor from element `k` to the
end of the list. The walk has no bounds check: a pointer that is not a position inside the command's own list makes it
read arbitrary host memory.

**Consequences of a bad pointer (established, derived from the arithmetic above).** Because the offset is truncated to 32 bits and then divided by 16, a pointer that is not a position inside the command's own list puts the cursor anywhere in a window of about 4 GiB around the list buffer, in memory the driver never wrote. In single-buffer mode the list buffer holds stale bytes from an earlier command, so a non-zero pointer there gives a bogus second figure: the walk first tests a stale byte +11, finds zero, then adds the 3-byte lengths of consecutive stale 16-byte slots until one has a non-zero byte +11. The sum then disagrees with the FCP_RSP residual and the driver fails the command with "residual mismatch". A pointer with its bytes reversed gives an unrelated index and a cursor far outside mapped memory, so the first byte +11 read faults; that fault is the routine's own dereference and says nothing about the chip or the Bridge. Which stale slots are reached depends on the data-buffer address and the list-buffer address, so the figure cannot be reproduced from the block alone.

**What the chip must write (the driver's need is established; what the silicon does is not).**

| Mode | Pointer at +0 | Grade |
|---|---|---|
| Single buffer (0x08) | Must be zero. Any non-zero value makes the walk read memory the driver never wrote. | established for the driver's need; unknown for what the chip writes here |
| List (0x0b) | The bus address of the list page after the one holding the descriptor in flight, `L + 0x80*n + 0x80`, with `i` the in-page index of the next descriptor | established for the arithmetic; inferred for the 0x80-byte page (eight descriptors), from the constant alone |
| A chip-internal scatter-gather cache address | Not used: the pointer is compared only against the list buffer's bus address | established |

For a short transfer in single-buffer mode the block is a zero pointer, the FCP_RSP residual in the 3 bytes at +8 and
a zero index nibble; a zero 3-byte residual also passes, because a zero return skips the comparison. Whether the
chip's own underrun figure is trustworthy when a frame is cut short is unknown; the driver treats the FCP_RSP figure as
primary.

#### Short transfers (worked example)

A host read of 2056 bytes of which the target sends 16 (underrun). Source: `fc_scsi_complete`,
`sh_get_residual_length` (IRIX source); the 6.5.30 call site matches (established).

1. **The completion status must be 0x04 (error response), not 0x02 (data underrun).** The driver's
   branch for status 0x02 is compiled out in the 6.5.7 source (a comment says the chip's underrun
   code is unreliable when a frame is cut short); status 0x02 falls into the generic error branch,
   logs "Error code 2" and fails the command with a hard error (the 6.5.30 object does the same:
   any status other than 0 and 4 takes the error branch). A model must therefore send the short
   transfer as an error response carrying an FCP_RSP.
2. **FCP_RSP (in the response buffer at TCB 0x58):** byte 0x0a flag bit 0x08 (residual underrun) set,
   byte 0x0b the SCSI status, the big-endian word at 0x0c = **2040** (0x000007f8). The driver
   takes 2040 as the command residual.
3. **Adapter residual block (response buffer +0x80), single-buffer mode:** the 8-byte pointer at
   +0 is **zero**; the 3-byte residual at +8 is **2040**, low byte first (`f8 07 00`); the high
   nibble of the byte at +12 is 0. The routine then returns 2040, equal to the FCP_RSP figure, so no
   mismatch is logged. A block of all zeros also passes: a zero result skips the comparison.
4. **List mode:** the pointer is the bus address of the 128-byte page of the descriptor list
   *after* the page that holds the segment in flight, the nibble at +12 is the index of the next
   descriptor in that page, and the residual at +8 is what is left of the segment in flight.
   Example: segment 0 in flight with 16 bytes done: +8 holds (length of segment 0 minus 16), the
   pointer is the list address plus 0x80 and the nibble is 1; the routine adds that residual to the
   lengths of segments 1 to the end and must again get 2040. A page is eight 16-byte descriptors
   (`SGEL_SIZE8`), which is why 0x80 is the page size.
5. The pointer is never a data-buffer address, a descriptor address or a chip scatter-gather cache
   address: the driver compares it only against the list's own bus address.

What the silicon writes into this block is microcode behaviour and stays unknown; the values above
are what the driver needs in order to accept the command.

TCB bookkeeping uses a free list (`fc_get_rrtcb`/`fc_next_rrtcb`), and the driver
guards against "TCB maximum count exceeded" and checksum/parity errors on TCBs
(established, B1). With the TCB layout, the producer/doorbell post, the done-queue entry format
and the FCP response fields above all mapped, the command path is mapped end to end — see the end-of-sheet items for what remains open.

### Interrupt-status register (0x24) and the host status block

The interrupt-status register at **0x24 is 16-bit** and is read whole by
`hwutil.o:sh_interrupt_pending` (`inMemWord`). "An interrupt is pending" is decided by
masking the register with **0xff08** — that is, the whole high byte (bits 8–15) plus
**bit 3** of the low byte count as real interrupt sources; the other low-byte bits are
ignored for the pending test (established, B1).

The chip also mirrors the status into a **two-byte status block in host memory** (the
address the driver hands it as the interrupt-status block, dereferenced in
`hwintr.o:sh_frontend_isr` from the control block's status pointer). The low mirror
byte corresponds to register 0x24 and the high mirror byte to 0x25. The front-end ISR
reads the mirror, accumulates the bits, acts on them, and **clears handled bits by
writing them back to the chip as byte writes to 0x24 and 0x25** (`outMemByte`). Reads
and writes to these registers go through the little-endian address swizzle the MMIO
accessors apply (halfword accesses XOR the address with 2, byte accesses with 3), so
the register file is seen little-endian from the big-endian host (established, B1).

Bits the ISRs actually test (meanings inferred from the branch each guards):

| Register.bit | Mask | What the driver does with it | Grade |
|---|---|---|---|
| 0x24 bit 3 | 0x0008 | **Loop / attention interrupt.** When set, the back-end ISR selects bank 1, reads the loop-state register at 0xa1 and raises loop events (below), plus sync-spindle/sync-clock events from 0xa2 | established |
| 0x25 bit 7 | 0x8000 | PCI error interrupt | established |
| 0x25 bit 6 | 0x4000 | Hardware error interrupt — the ISR reads and latches the error-status register at 0x23 | established |
| 0x25 bit 5 | 0x2000 | Software error interrupt | established |
| 0x25 bit 4 | 0x1000 | **Sequencer / completion interrupt** — this is the done-queue completion bit (**not** 0x25 bit 2, the host real-time-clock expiry, which is not a completion) | established |
| 0x25 bit 0 | 0x0100 | **`SEQ_LIP_INT`, "LIP READY"**: the mainline microcode is ready to be replaced by the loop-initialisation microcode, so the host may now deliver the LIP TCB. It is not a loop-state bit and not a done-queue entry. The back-end ISR sets its own "sequencer suspended" flag and, if a LIP is wanted, posts the LIP TCB (see the loop bring-up handshake and the order of events). The chip must raise this after the driver requests a LIP, or loop init times out | established (name and handling from the IRIX source; the chip-side trigger is microcode behaviour, unknown) |

**What actually gates the completion drain.** The front-end ISR does **not** gate the
done-queue drain on any status bit: it scans the done-queue pass bytes directly on
every interrupt (the driver deliberately avoids waiting for the completion bit, which
the hardware does not always post). When it finds entries it sets the sequencer /
completion bit (0x25 bit 4) in software and drains them. The chip posts 0x25
bit 4 and raises the interrupt when it writes a completion, but the driver harvests
the completion from the pass byte regardless. **0x24 bit 3 is a separate thing** — the
loop/attention interrupt, for link events, not completions (established, B1).

**Loop up / down / error.** The loop state is not read from the interrupt
high byte; it is decoded from the loop-state register at **0xa1** after a 0x24 bit-3
loop/attention interrupt: bit `0x80` = LIP received, bit `0x40` = bypass received (loop
**down** / port bypassed), bit `0x20` = enable received (loop **up** / on loop). The
back-end ISR passes these up as events `0x01` (LIP), `0x03` (bypass/loop-down) and
`0x04` (on-loop/loop-up). The event codes `0x2a`, `0x2b` and `0x05` are not loop up / down / error; they are **sync-spindle (0x2a)**, **sync-clock (0x2b)**
and **sequencer-ready-for-a-LIP-TCB (0x05)**; confirmed against the binary's
immediates and the strings "Spindle Sync" and "Clock Sync" in `hwintr.o`. Error notifications are a separate block of event
codes (parity, PCI abort, loss-of-signal and loss-of-sync, SERDES fault) raised from
the 0x25 error bits and from the link/SERDES status at 0xe1/0xeb; the back-end ISR
pauses the sequencer and reloads the mainline microcode on the recoverable ones (established, B1).

Register **0x23** is the error-status register (parity / illegal-opcode flags) the ISR
latches on a hardware-error interrupt; the `0x11` written to **0x2c** in the back-end
path is a bank select (bank 1 for the loop registers), not a reset; and **0x45** is the
done-queue pass byte in the sequencer scratch RAM, reached through the sequencer-memory
window, not a primary register. The driver's own `intr_state` software field takes the
values 0 (clear), 2 (loss of signal), 3 (reset-retry) and 4 (fatal) while handling these
events; that is driver state, not a hardware register (established, B1).

### Link-service and loop-discovery path (what finds the disks)

A SCSI round trip only reaches a disk once the loop has been initialised and each
target logged in. This section pins that path — the blocker set that stops IRIX from
finding its disks.

#### Telling a link service from a SCSI command

The outbound TCB does **not** carry the 1–7 numeric type code seen on completion
(5 = SCSI, 1 = LIP, 2 = ADISC, 3 = PLOGI, 4 = PRLI, 6 = unsolicited, 7 = ABTS). That
code is **driver software bookkeeping**: the driver keeps a per-command record indexed
by the handle (OX_ID), stamps it with the type when it issues the command, and reads it
back on completion by looking the returned handle up in its own table — the chip never
returns a type code. What the sequencer itself sees in the TCB is:

- the **control byte at 0x21**: `0x00`/`0x02` for a SCSI read/write initiator command,
  `0x0a` ("send link command, receive link reply") for every PLOGI / PRLI / ADISC;
- the **FC-4 TYPE at 0x0f**: `0x08` (FCP) for SCSI, `0x01` (extended link service) for
  the logins;
- the **R_CTL byte at 0x07**: `0x01` (SCSI command; a chip encoding, the wire value of FCP_CMND is 0x06) vs `0x22` (unsolicited control / ELS
  request); the expected reply frame is set up at TCB **0x26** with R_CTL `0x23`.

PLOGI, PRLI and ADISC build **identical TCB framing** (R_CTL 0x22, TYPE 0x01, control
0x0a); they differ only in the **ELS command code in the first payload byte** (written
big-endian in the top byte of the first word): **PLOGI = 0x03, PRLI = 0x20,
ADISC = 0x52**. The payload is pointed to by the data pointer at 0x4c with its length at
0x54, and the driver sets up an expected-reply frame header at 0x26 (target AL_PA,
R_CTL 0x23, TYPE 0x01, the same OX_ID) so the chip matches the returning accept. Each
expects back an ELS accept frame DMA'd into the response buffer: PLOGI returns the
target's service parameters and its port/node names (its WWN); PRLI returns the FCP
service parameters that confirm the target speaks FCP; ADISC returns the target's hard
address and port ID (used to detect a target that moved). `fcadp.o:fill_abts_tcb` is a
print-only stub in the shipped driver: an abort request reaches the TCB dispatch but
the builder fills nothing (established, B1).

#### Loop bring-up handshake (before the LIP map)

Loop initialisation is a handshake between four kinds of TCB. The next three subsections give
each kind and then the order they are used in.

#### Unsolicited-receive TCBs (control byte 1)

`fcadp.o:fill_unsol_tcb` (`fc_unsol_tcb_init`) builds these. The count is the chip's TCB count
divided by ten, capped at **3**, so a normal chip gets exactly three, with handles **1, 2 and 3**;
they are posted through the ordinary ring and doorbell (0x2a). The TCB is the 128-byte layout
with every frame-header field zero (the OX_ID at 0x00 stays 0) and:

| Offset | Value | Role |
|---|---|---|
| 0x21 | 1 | control byte: an unsolicited-receive buffer, not a command |
| 0x24 | 8-byte LE bus address | **frame-header buffer** (64 bytes, zeroed by the driver). The chip writes the received frame's header here in the 22-byte unsolicited-header order: S_ID bytes (0x00-0x02), a reserved byte, F_CTL (0x04-0x06), TYPE (0x07), DF_CTL, SEQ_ID, SEQ_CNT (2), OX_ID (2), RX_ID (2), parameter (4), R_CTL, delimiter |
| 0x44 | 8-byte LE bus address | link to the next TCB ring slot, as in every TCB |
| 0x58 | 8-byte LE bus address | **payload buffer** (2048 bytes, the receive payload size the driver programs); the driver reads the first word of it as the ELS command |
| 0x68 | 2-byte LE | **the TCB handle**; the completion entry carries this handle, not the 0x00 field |

The chip holds the three buffers and completes one only when a frame arrives that no outstanding
exchange claims (for example a PLOGI or LOGO from another port). The driver logs a frame it does
not recognise, restarts loop initialisation on a LOGO (ELS code 0x05) and ignores a PLOGI (0x03),
then re-posts the same handle with a fresh ring slot. A completion with status 0 means a good
frame; any other status is logged as an error on that handle. IRIX source `fill_unsol_tcb`,
`fc_unsol_complete`; the 6.5.30 objects store the same three addresses at 0x24, 0x58 and 0x44, the
handle at 0x68 and 1 at 0x21, and `fc_unsol_complete` reads the header from the 0x24 buffer and
the payload from the 0x58 buffer; established.

#### Primitive TCB (loop primitive requests)

This is a different object from the three receive TCBs. It is one 128-byte block in host memory
that is **not in the TCB ring**; it has TCB number 0 (the first TCB site is reserved for it), and
the driver writes its bus address once, at `sh_setup_emerald_software`, to scratch-RAM offset
**0x00** (`OS_TCB_ADDR`). It carries one request at a time (`fcadp.o:fill_prim_tcb`, IRIX source;
the objects store the same offsets):

| Offset | Field | Values the driver uses |
|---|---|---|
| 0x24 | arbitration request | 0x1f (none) for the LIP primitives, 0x41 for bypass and enable |
| 0x25 | destination AL_PA | 0 for a plain LIP, 0xff or a target's AL_PA for the reset variant; the target's AL_PA for bypass and enable |
| 0x26 | open primitive | 0x1f for LIP, 0x43 for bypass and enable |
| 0x27 | primitive to send | 0x10 (initialize) or 0x14 (initialize-reset), OR 0x40 when the host holds an AL_PA; 0x4c bypass, 0x4e enable, 0x4f enable-all |
| 0x28 | close primitive | 0x1f for LIP, 0x47 for bypass and enable |
| 0x29 | "first/last" flag | 0xff for LIP (a second action, the LIP TCB, follows); 0xf7 for bypass and enable (the only primitive) |
| 0x2a | extra control | 0x80 for LIP, 0x40 bypass, 0x20 enable |

It is **not announced through the doorbell**. The driver writes the PCI configuration byte
`HST_LIP_CTL_HI` at **config 0x4b**: bit 0x01 (request) the first time, then bit 0x02 (close)
the next time, alternating on each request so the chip sees a change. The chip then reads the
block from the address in scratch 0x00 and sends the primitive. Its completion is a done-queue entry
whose **handle is 0**: the driver clears config 0x4b to 0, then completes the primitive. The status
byte of that entry is checked only for bypass (must be 0x40) and enable (must be 0x20); for a LIP
primitive it is ignored. When the loop microcode takes over during a LIP, the driver
synthesises the handle-0 completion itself, so the chip does not have to post one then.
Source: `fill_prim_tcb`, `fc_lip`, `fc_bypass`, `sh_special_tcb`, `sh_backend_isr`,
`ulm_primitive_complete`; established. Scratch offsets: `PRIMITIVE_REQ` 0x46, `ARBI_REQ` 0x4a,
`LIP_PRIM` 0x4b, `DEST_PRIM` 0x4c in the mainline image.

#### Order of events at attach and on a LIP

1. `fcadp_ctlrinit`: config collection, SEEPROM read, `sh_initialize` (microcode loaded and
   started), then **the three unsolicited-receive TCBs posted** (handles 1-3), then interrupts
   enabled.
2. `fcadpattach` starts the 50 Hz poll and calls the LIP routine: it fills the **primitive TCB**
   (LIP, initialize), sets the "waiting for LIP READY" state, writes config 0x4b, and arms the
   3-second timer. Nothing yet posts the LIP TCB.
3. The chip raises **LIP READY** (0x25 bit 0). The back-end ISR marks the sequencer suspended
   and calls `perform_lip`, which fills the **LIP TCB** (TCB number *N* = the first TCB after the
   unsolicited ones, so 4) and hands it over by the special path
   (`sh_special_tcb` → `sh_loadnrun_lip`), not through the ring.
4. LIP completion and the mainline reload follow (next sections), then the driver probes targets.

The state machine in the hardware layer makes the order tolerant in one direction only. If LIP
READY arrives before the driver asks for a LIP (a LIP seen on the loop first), the driver just
records "suspended", and when it later fills the primitive TCB it raises the LIP-TCB step at once
without writing config 0x4b. If LIP READY arrives while a LIP is already being run, it only
re-sets the suspended flag. After any chip reset the receive TCBs are posted again first, then the primitive.
Established from the IRIX source (`fc_unsol_tcb_init`, `fc_lip`, `sh_special_tcb`,
`sh_backend_isr`, `perform_lip`, `fcadpattach`); the order of the register writes is
cross-checked against the objects.

**What makes LIP READY true.** The driver only shows what it expects: the chip raises it after it
has been asked for a loop initialisation (config 0x4b) and its mainline microcode has finished
sending the requested primitive, or (inferred, from the driver waiting for it after a received LIP) after the mainline microcode has seen a LIP on the loop. It is
a status bit raised by microcode, so what exactly satisfies it on silicon is **unknown**, would be
settled by decoding `sh_mainline_code` or by a capture of interrupt status 0x25 around a LIP on a
real board. A model that raises it after a config-0x4b write (and after a received LIP) gives
the driver what it needs.

So the chip holds the three control-byte-1 receive TCBs and does not complete handle 0 for them;
when the driver requests a LIP by writing config 0x4b, it sends the primitive and raises interrupt-status 0x25 bit 0x01 ("LIP READY") so the driver posts the LIP TCB. The LIP TCB then completes with the negotiated AL_PA and the loop-position map, as covered next (established, B1 and the IRIX source).

#### LIP and loop discovery

The driver runs FC-AL loop initialisation itself (`fcadp.o:perform_lip` →
`fill_lip_tcb`), delivered through the **special-TCB path rather than the normal
doorbell** — that path, not a TCB field, is what marks the request as a LIP: it swaps in
the loop-init microcode and runs it, and the driver tags its own software command record
as a LIP. The hardware LIP TCB uses a distinct layout from a SCSI/login TCB: its frame
header sets the destination loop address to 0xef, R_CTL 0x22, TYPE 0x01 and a
LIP-specific F_CTL2 of 0x38; it carries a selector telling the sequencer the valid
AL_PA list is in **scratch-RAM page 1** (the host fills it; it is not a loop-position table the microcode fills in, see the loop bring-up section); and it **names the loop-map result buffer
in a 64-bit host-address field at LIP-TCB offset 0x38** (not at the SCSI TCB's 0x58: the LIP TCB has its own layout, given in the next
subsection). The
host's preferred loop address is encoded as a bit position in the AL_PA bitmap from the
tunable `fcadp_hostid` (default 125, B2) or the previously held address. The chip DMAs a
**loop-position map** (up to 132 bytes) into that buffer.

`fcadp.o:fc_lip_complete` reads that map in one of two forms (**in the shipped big-endian
build the driver does not byte-swap the buffer** — the call list of `fc_lip_complete` has no
swap call and byte 0 is loaded directly; so the chip writes the map in logical byte order, inferred from the missing swap):

- **Position list (LIRP):** byte 0 is the device count N, and bytes 1…N are the present
  AL_PAs in loop-position order. Used when the loop reported positions.
- **Presence bitmap (LISA, the fallback when byte 0 is zero):** a 128-bit AL_PA-present
  bitmap begins at map offset 4 (16 bytes); the driver walks the set bits to synthesise
  the same count-prefixed list.

**The host's own AL_PA is not in the discovered-target list.** In the bitmap form the
driver explicitly clears its own loop position (the top bit of the first 64-bit word)
before walking the bitmap, and the position list likewise yields only other ports. The
host's own negotiated address is reported separately as the **completion status byte**,
not as a map entry — so the host's AL_PA appears in the LIP completion status
and the host is left out of the map the chip DMAs. The completion's status byte carries that
negotiated host AL_PA (unless it is one of the LIP error codes), from which the driver
sets its own host loop-id. Each present
AL_PA is converted to a SCSI target id through the fixed FC-AL arbitrated-loop-address
priority table (the AL_PA↔target-id mapping). The syslog "LIRP complete @ …: N devices,
host id H" / "LISA complete @ …" reports the two map forms.

Order of events for discovery: issue the LIP TCB → the chip drives the loop-init
phases and DMAs the position map → it posts a LIP completion (status = negotiated host
AL_PA) → the back-end ISR flags a valid loop address, records it, reloads the mainline
microcode and marks the map valid → the driver walks target ids 0…126, and for each
present target issues **PLOGI then PRLI** (and ADISC as needed) and a LUN-0 INQUIRY to
bring it into the SCSI graph. Loop state during all this is read from the loop-state
register at 0xa1 after a 0x24-bit-3 (attention) interrupt: LIP received `0x80`, bypass
`0x40`, enable/on-loop `0x20`, with the low nibble giving the loop-port state (the
loop-init "open" state is `0x09`). The driver also handles loss-of-signal/sync and
loop-primitive bypass/enable (established, B1). It has no fabric login or fabric-port handling.

SCSI then rides on top: each FC port is a separate "Integral SCSI controller", loop
disks appear as SCSI targets and RAID LUNs as LUNs, exactly as owners report (established, U9).
The generic contract a loop target must satisfy for the driver to log it in and accept
it as a disk is pinned in the next section. Product-specific INQUIRY vendor/product
strings are not a property of this HBA driver.

#### LIP TCB delivery, execution and completion (what the chip must do)

This is what the chip must do after the driver's "ready for LIP TCB" step. Nothing here is mainline command traffic: a LIP
TCB is **not** posted through the new-TCB ring and **not** announced with the producer
doorbell (0x2a). It is loaded straight into the chip's on-chip TCB RAM, the loop
microcode image replaces the mainline image, and the sequencer is started. The driver then
sleeps on a timer and a completion interrupt. All of it is `hwutil.o:sh_loadnrun_lip`
(entered from `hwtrans.o:sh_special_tcb` with the "deliver LIP TCB" function, itself called
by `fcadp.o:perform_lip` from the back-end ISR on the "ready for LIP" event); established, B1 for the
sequence and immediates; the stage names are this sheet's labels.

**Delivery path in one sentence.** The driver routine is called the "special TCB" path, but what the
chip sees is a byte copy of the 128-byte LIP TCB into on-chip TCB RAM slot *N* through BAR 3
offsets 0x80 to 0xff, with the TCB pointer at 0x64/0x65 set to *N* in every bank beforehand.
Nothing goes through scatter-gather RAM (bank-2 port 0x60 is not touched, and *N* = 4 is a TCB
index, not a scatter-gather index), the ring, the doorbell or a dedicated register. The
completion is one done-queue entry for handle *N* whose status byte is the host's AL_PA, plus an
interrupt; there is no separate host-AL_PA register read (IRIX source `sh_loadnrun_lip`,
`sh_backend_isr`; established).

**LIP TCB layout (128 bytes, as the chip receives it in TCB RAM; established, B1 `fill_lip_tcb`
stores; names are roles).**

| Offset | Size | Value the driver writes | Role |
|---|---|---|---|
| 0x00 | 4 | 132 | Size of the position map to return (a count, not a flag) |
| 0x04 | 1 | `0x11` | Host-configuration byte, the same field as SCSI TCB 0x64 (source name `hst_cfg_ctl`): auto-load `0x10` plus payload-size code 1 (256 bytes). What the microcode does with it is unknown; settled by decoding the loop image |
| 0x06 | 1 | bit 0 clear | "Resume I/O after the LIP" request; the driver never sets it here |
| 0x07 | 1 | 1 | Scratch page that holds the valid-AL_PA list (step 6) |
| 0x08–0x27 | 32 | frame header | Starts at 0x08 (not 0): X_ID words `ffff ffff` at 0x08–0x0b, destination AL_PA **0xef** at 0x0c, R_CTL **0x22** at 0x0f, delimiter **0x05** at 0x11, F_CTL byte **0x38** at 0x16, TYPE **0x01** at 0x17, sequence-config byte **0x02** at 0x24 |
| 0x2a–0x2b | 2 | 0 | Fabric-address preference (index, mask); not used by the driver |
| 0x2c–0x2d | 2 | (index, mask) or 0 | **Previously held AL_PA**: byte index into the LISA bitmap (`4 + p/8`) and bit mask (`0x80 >> p%8`), with p = 127 − host id; set when the driver already has an id |
| 0x2e–0x2f | 2 | (index, mask) or 0 | **Hard-assigned AL_PA** from the host-id tunable, same encoding; for the default 125, p = 2, so (0x04, 0x20) |
| 0x30–0x37 | 8 | port name | The board's WWN (SEEPROM words 3–6), copied from the driver's state |
| 0x38–0x3f | 8 | host address | **Map buffer** (bus address) |
| 0x44–0x4b | 8 | host address | Address of the next free new-TCB ring entry; the driver rewrites it into scratch 0x1c (the new-TCB pointer) when it reloads the mainline image, so I/O resumes after the LIP |
| 0x4c–0x7f | 52 | 0 | Reserved |

**Grade of the LIP TCB table.** Established, re-read in `fcadp.o:fill_lip_tcb` (IP27 build, sha256
`b6f2699ebfb0a9546cd4a7b9ca812318440205c44685becc4bf25c87cef220df`): the 128-byte clear, the 32-bit store
of 132 at +0, the single-byte stores of `0x11` at 0x04, 1 at 0x07, `0xff` at 0x08 to 0x0b, `0xef` at 0x0c, `0x22` at 0x0f, `0x05` at
0x11, `0x38` at 0x16, `0x01` at 0x17 and `0x02` at 0x24, the four computed single-byte stores at 0x2c to 0x2f, the 8-byte copy of
the board name to 0x30, and the two 64-bit address stores at 0x38 (the bus address of the driver's map buffer) and 0x44 (the bus
address of the entry the routine `fc_next_rrtcb` returns). Inferred: every role in the third column, the frame-header reading of
0x08 to 0x17 (the values match Fibre Channel header fields, the chip's use of them is not shown), and that 0x44 is the next free
new-TCB ring entry (the name says receive TCB; the ring reading comes from the driver's later write of that address to scratch
0x1c). Unknown: what the microcode does with the byte at 0x04.

The other bytes are zero. All byte-order statements about the map buffer and TCB are about
host memory as the big-endian CPU reads it; the driver performs no software byte swap on
either (`fc_swapctl` is an empty routine in the shipped build), so any byte-order swap is the
bridge's and the net layout is the same. The fields the driver relies on are the map-buffer
address, the next-ring address (to restore scratch 0x1c, which the mainline image
re-reads), and optionally the AL_PA preference fields.

**Order of the register traffic in `sh_loadnrun_lip` (established, B1; offsets in `hwutil.o` in
parentheses, and `hwtrans.o:sh_special_tcb` for the entry).** The TCB number *N* is the number of the driver's reserved LIP TCB: the first
TCB after the unsolicited receive TCBs, so **N = 4** (TCBs 1–3 are the
receive buffers, TCB 0 the primitive TCB). Mode/bank values below are the 0x2c selects.

1. Config byte `0x4b` (PCI config space) ← `0x00`: releases the sequencer from the
   host's LIP-primitive request (the earlier request wrote 1; see the handshake above). (`0x25a8`).
2. `0x28` ← `0x0a`; `0x29` ← `0xa0` (written with no bank select first; the table above lists
   them under bank 4, and the same pair is written here under bank 1, so it is inferred to be visible in every bank) — a host real-time-clock period and its enable (`0x80`), with the
   completion-posting bit `0x20` kept set. By its use it is a roughly 10 ms timer the driver
   polls at 0x25 bit 2 and clears by writing the bit back, to watch for loop failure while
   the sequencer is paused.
3. Pause the sequencer (0x22 ← pause, poll the ack, as everywhere) and write `0x00` to
   scratch page-0 byte `0x47`, the mainline image's link-error status byte (`0x25e8`). The
   loop image keeps the same byte at `0x45`, which the driver does not clear here (unknown — the
   microcode's own use).
4. For each of **six register banks in this order — 0, 2, 1, 5, 4, 3 — select the bank,
   quiesce that block's engine and write the 16-bit TCB pointer at 0x64/0x65 ← N**
   (`0x262c`–`0x2744`). The quiesce writes are: banks 0 and 2, `0x8c` ← 0 (host
   send/receive DMA control off); bank 1, `0xc4` ← 0, `0x6b` ← 0 (address-valid off), then `0xf0` ← 2 (clear the
   send-side frame buffer), `0xb6` ← `0xff`, `0xb7` ← `0xff`; bank 5, `0xc4` ← 0; bank 4,
   `0x8e` ← 0 (all DMA engines off), then `0x99` OR-ed with `0x40` (re-arm the hardware-error
   interrupt enable); bank 3, only the pointer. **These are not the scatter/gather port
   (0x60 / 0x8b) and not the doorbell** — the TCB pointer is written to every block.
5. Copy the 128-byte LIP TCB image to the TCB RAM window: **`N`-th TCB RAM slot, BAR 3
   offsets `0x80`…`0xff`, 128 byte writes** (`0x276c`–`0x2794`). *These bytes are the LIP
   TCB.* The window's slot is the one the 0x64 pointer selects, so the TCB is read
   back from the BAR 3 TCB-data bytes for index *N* (the same storage the config-collection
   size probe and the RAM test use).
6. Select scratch page 1 (0x34 ← 1), write **128 bytes to BAR 3 offsets `0x00`…`0x7f`**
   (`0x27b0`–`0x27e8`): the fixed ascending table of the 127 valid FC-AL AL_PAs
   (`0x00, 0x00, 0x01, 0x02, 0x04, 0x08, 0x0f, 0x10, 0x17 … 0xe8, 0xef`, `0x00` doubled at
   indexes 0 and 1); the 128 bytes in `hwutil.o`'s data are exactly this sorted set (checked byte by byte in the 6.5.30 IP27 object). This is the FC-AL valid-AL_PA list the loop microcode consults
   (the LIP TCB's page selector says "the list is in page 1"). **Page 1 does not hold a loop-position table the microcode fills in**: the host
   fills page 1 here; whether the microcode also scribbles on it is unknown. Then 0x34 ← 0
   (page 0).
7. If the loop image is not the one resident (`sh_load_sequencer` type 2): stream it as
   described in "Reset and firmware load" — **822 sixteen-bit words (1644 bytes) plus four
   zero padding words**, versus 1956 words (3912 bytes) for the mainline image — verify,
   `0x00` ← `0x40`. The images are told apart by length (established, B1; the sizes are the
   `.data` sizes of `sh_lip_code` and `sh_mainline_code`).
8. `0x29` ← `0x20`: the real-time timer is switched off again and completion/interrupt
   DMA posting stays armed (`0x2850`).
9. **Re-initialise the done queue (`sh_setup_doneq`)**: every host done-queue entry's
   pass byte ← `0xff`, the driver's consume position ← slot 0, expected pass ← 0, and
   scratch page-0 byte `0x45` ← `0xff` (read back). For the **mainline reload** this write lands on the mainline image's done-queue pass byte, and the driver restarts its own position at slot 0, pass 0, so the chip's write index and lap count must restart too (inferred: otherwise the driver could not consume what the chip posts). For the **LIP load** the same compiled offset is the loop image's link-error byte, not its pass byte (see the interrupt notes below), so nothing here shows that the loop image restarts its position: unknown; the driver relies only on the first entry the loop image posts carrying pass value 0.
10. Bank 1: `0xa0` AND-ed with `0xdf` (the "cannot be loop master until an AL_PA is held" bit
    cleared).
11. **Only if the driver sent a LIP primitive first** (its own "primitive sent" state flag; true
    for every attach-time and retry LIP): scratch page 0 `0x4a` ← `0x42` (arbitrate,
    participating, unfair), `0x4b` ← the primitive's second-word byte (`0x10` =
    initialise, non-participating; `0x50` participating; `0x14`/`0x54` for the reset
    variant), `0x4c` ← the destination AL_PA (0 for the plain LIP). These tell the loop
    microcode which LIP to put on the wire first (`hwlip.o:sh_send_lip_primitive_in_lip`,
    established, B1; the readings above are the driver's names, and what the microcode does with each value is unknown).
12. **Start the loop image** (`hwlip.o:sh_start_lip_sequencer`): `0x00` ← `0x40`, then
    - if the primitive was sent first: `0x00` ← **`0x42`** (reset program counter, start at the
      image's entry);
    - otherwise (a LIP seen on the wire during loop init): 16-bit writes of `0x09` then `0x0a`
      to the sequencer address register 0x02 (start at word 10 of the image).

    then unpause (0x22 AND-ed with `~0xc0`) and read 0x22 back. **This unpause starts the
    loop microcode running.**

**What the sequencer does with it, and the completion the driver expects (established for the
driver's expectations, B1; unknown for how the chip computes them).** The loop
microcode performs FC-AL loop initialisation (select master, fabric/previous/hard/soft
AL_PA claim using the three address preferences in the LIP TCB, position map), then:

1. DMA-writes the **loop-position map** (up to 132 bytes; the driver reads 128) to the host
   buffer named in the LIP TCB at offset `0x38`. Layout: see the discovery text above. The
   driver clears the first 20 bytes before the TCB is issued and reads the buffer **without any
   byte reordering**, so memory byte 0 is the position-list count N (zero selects the
   bitmap form), bytes 1…N the AL_PAs in loop order, or in the bitmap form 16 bytes at
   offset 4. Bitmap bit numbering (established, B1: `fc_lip_complete` copies 16 bytes from offset 4, masks the top bit of the first 8, and scans the second 8 then the first, counting target ids up from the low bit of the last byte): count
   bits from the most significant bit of byte 4 as position 0; position *p* stands for target
   id 127 − *p*, i.e. position 1 is id 126 = AL_PA 0x00 and position 127 is id 0 = AL_PA 0xef
   (through the fixed id-to-AL_PA table); position 0 (id 127) is ignored. The host's own AL_PA
   must not be in the list.
2. Writes **one done-queue entry**: the TCB number *N* in the first two bytes
   (little-endian), the **status byte = the host's negotiated AL_PA**, and the pass byte =
   the current lap number (0 on the first entry after step 9). The entry is consumed
   exactly like any other completion. The status is the host's AL_PA — the driver
   prefers the address its tunable names (default id 125, which the driver's fixed id-to-AL_PA table maps to **AL_PA 0x01**; the id is
   converted by the table in the discovery text) but accepts any valid AL_PA; it must not
   equal a target's AL_PA, and must not be one of the LIP error codes
   (`0x05`, `0x06`, `0x07`, `0x09`, `0x0a` — none is a valid AL_PA, so no collision) (established, B1;
   `fcadp.o:fc_lip_complete`, `hwintr.o:sh_backend_isr`).
3. Raises the completion interrupt: **interrupt-status 0x25 bit 4** (sequencer/completion),
   mirrored into the host status block if the status-block DMA is armed (established; see the
   interrupt-status table). Whether the real chip also needs the per-source enable at 0x99
   bit 4 set is unknown: the driver's init value for 0x99 does not have that bit, yet the driver
   treats 0x25 bit 4 as the completion interrupt. Settling test: a published AIC-1160 interrupt-enable table, or a read-back of 0x99 after init on a real board. The line is to be raised for the
   completion regardless. **An interrupt is mandatory here.** During the LIP phase
   the driver has no command in flight, and its 50 Hz missed-interrupt poll
   (`fcadp.o:fc_timeout_check`) only calls the interrupt routine when at least one SCSI/login
   command is outstanding — the LIP TCB is not counted. A done-queue entry without an
   interrupt is never seen and the driver times out (inferred from the poll's gate, the failure shows as
   "LIP TCB not completed").

**Settling test for how the chip computes the entry and the map (unknown, on-chip microcode behaviour).** Two routes. A binary read: the loop microcode image is a static array in the driver's loop object (`sh_lip_code`, 1644 bytes, 822 sequencer words); decoding the words that store the status byte needs the sequencer's instruction encoding, which no held or published document gives, so the first step is a published AIC-1160 sequencer reference (none is among the specifications held in this checkout). A capture: on any AIC-1160 board, run a loop initialisation against a loop with a known member list and a known hard-assigned address, and record the done-queue status byte, the 132 bytes at the map buffer and the interrupt-status byte, once with a unique soft address and once with a hard address already in use. Until then the status-byte-equals-AL_PA reading is the driver's expectation only.

**What the driver then does on seeing the entry (established, B1).** The back-end ISR notices
tcb number *N* ≠ 0 while loop init is in process, and: if it had sent a LIP primitive
first, **synthesises its own primitive completion** (so no TCB-0
completion is expected, and one that finds no primitive pending produces the "primitive
completed, but not active" notice); records the status byte as the host AL_PA unless it is one
of the LIP error codes; **reloads the mainline image** (`hwutil.o:sh_reload_mainline_firmware`: the `0x28`/`0x29` timer
writes again, pause, **done queue re-initialised a second time (slot 0, lap 0)**, the 8 bytes
from LIP-TCB `0x44` written back to scratch `0x1c`, the empty-queue heads set to `0xff`,
mainline stream-in and `0x00` ← `0x40` then `0x42`, and — when the status was a valid AL_PA —
bank 1 `0xa0` ← `0x5f` and `0x6b` ← 1 so the chip keeps the AL_PA it won); and calls the
completion routine, which reads the map and starts PLOGI/PRLI. The done
queue therefore restarts at slot 0, lap 0 a second time right after the LIP completion; the next
completion (a PLOGI or a receive buffer) lands in slot 0 with pass 0 again.

**What the driver waits for between the LIP start and a reset (the answer to "what is it
waiting on").** Nothing is polled or spun on. At `perform_lip` (and, if not already armed, at
the original primitive request) the driver arms a **single 3-second callout** (300 ticks,
`fcadp.o:perform_lip` `0x3ef4`) and returns. Three things can end the wait:

- *the completion above* — an interrupt followed by the front-end ISR scanning the **host
  done queue** (host memory, found through the done-queue base programmed at scratch 0x08)
  for an entry whose pass byte equals its expected value (0 for the first entry), then
  looking at the host **interrupt-status block** (host memory, mirrored from 0x24/0x25) and,
  only if that shows nothing, doing **one 16-bit PIO read of 0x24**  — the fall-back read when no work is found (established, B1; `hwintr.o:sh_frontend_isr`);
- *another ready-for-LIP, loop-failure or error interrupt* handled as usual;
- *the callout firing.* With the LIP TCB issued the message is "Loop init timeout: LIP TCB
  not completed"; if the TCB had not been issued yet it is "…LIP READY not received".
  The driver then **resets the chip** (pause, then 0x22 ← `0x43`), reinitialises it completely (RAM test, queue setup, microcode, SEEPROM-derived
  parameters) and re-sends a plain LIP; every sixth try it sends the reset-all variant. It
  gives up after **15 attempts when no SCSI command is waiting (60 if one is, 2 if the last
  failure was loss of signal)**, marks the port off line and fails queued commands — the
  "giving up [15]" message (established, B1; the 15, 60, 2 and six-try constants are compare immediates in `fcadp.o:fc_lip_error`; `fcadp.o:fc_lip_error`, `fc_lip_timeout`).

Between the loop microcode start and the reset, the driver reads only these things. It never
reads 0x24 or 0x25 by itself; both arrive through the host status block mirror (or the single
fall-back read of 0x24 above). Where a bit matters: 0x25 bit 4 is set by the driver itself when
the pass-byte scan finds an entry; 0x24 bit 3 (loop attention) leads to a read of the loop-state
register 0xa1 and status 0xa2/0xa3; a LIP received while the loop microcode is already running
(loop state open-init) makes the driver run the LIP-TCB load again with the saved TCB; a hardware
error interrupt (0x25 bit 6) makes it read the error register 0x23, the loop-port status, 0xeb and
the link-error scratch byte (scratch 0x45 in the loop image, 0x47 in the mainline image). The
offset lists of the two images differ: the loop image keeps its done-queue pass byte at scratch 0x43
and its link-error byte at 0x45 (mainline: pass byte 0x45, link-error byte 0x47). The driver's
done-queue reset during the LIP load is compiled with the mainline offsets, so on the loop image it
writes 0xff to what the loop image calls its link-error byte. Whether the loop microcode then
restarts its done-queue position is therefore not shown by that write (the inference in
step 9 above holds for the mainline reload only); what the driver relies on is only that the first entry the loop image posts carries
pass value 0 (IRIX source `sh_setup_doneq`, the two scratch-offset lists; established for the offsets, unknown
for the microcode's behaviour).

**Notes on the timing and the interrupt bits.** Interrupt-status 0x25 bit 2 is the **host
real-time-clock expiry** (step 2), not a completion source. The driver's own timer covers
*both* the READY interrupt and the TCB completion from the first LIP request, so the chip
has 3 s in total, not 3 s per phase. The status block mirror is only an optimisation: the
driver still works through the 0x24 PIO read without it.

#### Registers touched around a LIP, decoded bank by bank

These are the registers written around a LIP. Almost none of them is the LIP TCB:
the LIP TCB is the BAR 3 byte copy above. The bank-1 and bank-3 writes at `0xea`, `0xeb`,
`0xba`, `0xc4`, `0xc8`, `0xa4`, `0xd2` and `0xd3` are the **chip re-initialisation that follows
every loop-init timeout** (the reset to 0x22 = `0x43`, then the full bring-up again:
`hwconfig.o:sh_initialize` → `sh_init_hardware` at `0x10a0`–`0x1164` and `sh_initialize` at
`0xc44`–`0xdfc`), and the same registers are written on the first attach. The bank selects are
the 0x2c values (0x11 = bank 1 … 0x33 = bank 3). Grade: established for offsets, values and order
(binary); roles are established where the driver reads them back or branches on them and inferred where only
the register's use in the loop-init sequence suggests the role.

| Bank | Reg | Written / read by the driver | Role |
|---|---|---|---|
| 1 | 0xa0 | init: `0x4d` (request enable, participating) when the driver holds an AL_PA, else `0x0d`; LIP load: AND `0xdf`; after LIP: `0x5f`; loop-failure path: OR `0x80` | Loop-port-state-machine command. Bit `0x80` reset the state machine, `0x40` "I participate (hold an AL_PA)", `0x20` "loop master", low five bits the request (`0x0d` enable, `0x10` initialise, `0x1f` non-active). inferred |
| 1 | 0xa1 | read in the attention ISR | LPSM status 1 (LIP/bypass/enable received; low nibble the state, `0x09` = open-init). Already described above. established |
| 1 | 0xa4 | init: the driver's loop-init timeout setting, `0x60` | Loop-init watchdog; the time unit is unknown (two IRIX source comments disagree, 154 ms and 154 us per count; a chip databook or a timed hardware run would settle it). inferred |
| 1 | 0xc4 | init `0x08`; later AND `~0x08` (the end of `sh_initialize`); LIP load `0x00` (banks 1 and 5) | Send-frame-control command byte. Bit `0x08` = hand the loop-port state machine to the host (set until the link is brought up, then cleared), `0x20` repeat frame. inferred |
| 1 | 0xc8 | init `0x00` | Count of free receive buffers the send side may advertise. inferred |
| 1 | 0xd2 | init `0x00` | Arbitrated-loop latency timer (disabled; why the driver leaves it off is unknown). inferred |
| 1 | 0xd3 | init `0x00` | Acknowledge wait time (class 1/2 only). inferred |
| 1 | 0x68–0x6b, 0x6c–0x6f | 0x68–0x6a = the board's AL_PA (`0xef 00 00` before a real one is known, else the driver's chosen address) and 0x6b ← 1 "valid"; 0x6c–0x6f ← 0 (the second address, B; the byte at 0x6c is stored in the same run as 0x6d–0x6f, source names `OUR_AIDB0`–`OUR_AIDB_CFG`) | Own source address, A (0x68–0x6a, configuration byte 0x6b) and B (0x6c–0x6e, configuration byte 0x6f). 0x6b ← 0 at LIP load; ← 1 again after a good LIP. established for 0x68–0x6f (6.5.30 IP27 `hwconfig.o`, `sh_init_hardware`, byte stores under bank 1, and the source names) |
| 1 | 0xd0 | init `0x80` (continuous idles); only on the loop-failure recovery path the driver writes `0x80 + 0x28` (LIP F7,F7) or `0x80 + 0x2a` (LIP F7,AL_PS) | Ordered-set transmit control. established |
| 1 | 0xea | init sequence (below) ending `0x0a`, then OR `0x20` | **SERDES control.** `0x20` fault-interrupt enable, `0x10` lock-not-in-use interrupt enable, `0x08` lock to reference clock (low), `0x04` LRC enable, `0x02` sync enable, `0x01` internal loopback. established for the bits it sets and clears (B1); the bit names are this sheet's role labels (inferred) |
| 1 | 0xeb | read twice during init (`&3` each time); read in the error ISR for `0x10` and `0x08` | **SERDES status.** `0x10` fault, `0x08` lock-not-in-use, low 2 bits the media-module sense (above). **Keep 0x10 clear** or the error ISR reports "MIA Fault or Optical Loss of Signal" and resets. established |
| 1 | 0xf0 | `0x02` at LIP load and at mainline reload | Send-side frame buffer control: `0x02` = clear the buffer. inferred |
| 1 | 0xb6, 0xb7 | `0xff`/`0xff` at LIP load; `0x02`/`0x00` after (the mainline restart) | Sequencer-config bytes 0 and 2. `0x02` in 0xb6 = "disable full-duplex" (reason for the setting unknown). inferred |
| 3 | 0xe0 | read in the loop-failure check; `0x08` written back to clear | Receive-frame-control status A; `0x08` = link error latched. established |
| 3 | 0xe1 | `0x20` then `0x40` after the SERDES sequence; read in the error ISR (`0x01` loss of signal, `0x02` loss of sync), under bank `0x22` rather than `0x33` | Link-error status when read, link control when written: `0x20` link reset, `0x40` link enable. Already in the main table. established |
| 3 | 0xea | init `0x9e` | **Data-frame mask C** — which frame-header events the receive block flags for the sequencer (the value masks off sequence-initiative, end-of-sequence, last, first and context bits). inferred |
| 3 | 0xeb | init `0xc0` | **Data-frame mask D** (reserved bit and the F_CTL offset-present bit masked). inferred |
| 3 | 0xba | init `0xd4` | **Receive-frame-control mode**; `0x01` internal loopback, `0x10` hold, `0x04` clear; init value is the driver's default. inferred |
| 0,2 | 0x8c | `0x00` at LIP load | Host send (bank 2) and host receive (bank 0) DMA control; 0 = off. established |
| 5 | 0xc4 | `0x00` at LIP load and at reload | Send-frame-control command, second copy. established |
| 4 | 0x8e | `0x00` at LIP load | Completion/command DMA control; 0 = engines off. established |
| 4 | 0x99 | OR `0x40` at LIP load and at mainline reload (init value `0xe7`) | Interrupt-posting enables for status byte 1. `0x40` is the hardware-error interrupt, re-armed because the error ISR clears it. established |
| any | 0x64/0x65 | the LIP TCB number *N*, written to every bank in turn | TCB pointer. established |

**SERDES bring-up sequence (bank 1, `sh_initialize`, established):** clear the sync-enable bit if set;
sample 0xeb low two bits as the **voltage-sensing media type**; 0xea ← `0x02`; delay 1 ms;
0xea ← `0x0a`; delay 1 ms; sample 0xeb low two bits as the **current-sensing media type**; then
(bank 3) 0xe1 ← `0x20`, 0xe1 ← `0x40` (reset then enable the link) and (bank 1) 0xea ORed with
`0x20`. The per-board "which sample" choice is SEEPROM word 2 bit 7.

**Reset-side init values (established, B1):** bank 3 0xea = `0x9e`, 0xeb =
`0xc0`, 0xba = `0xd4`; bank 1 0xc8 = 0, 0xc4 = `0x08`, 0xa4 = `0x60`, 0x6d–0x6f = 0, 0xd3 = 0,
0xd2 = 0 — written in that order (`hwconfig.o:0x10a0`–`0x115c`). 0x6c is zeroed in the same run, before 0x6d to 0x6f (byte stores under bank 1; 6.5.30 IP27 `hwconfig.o`).

#### Reset and scratch-RAM layout

A chip reset (host-control register 0x22 written `0x43`; error recovery only, never on attach) returns the sequencer, register
banks and internal state to power-on (inferred: the driver treats the loaded microcode, the sequencer
scratch variables and the interrupt enables as lost), so after a reset the driver reloads the
microcode and reprogrammes the queue bases, status-block address and interrupt masks
(the full init sequence). The sequencer scratch RAM is paged: the driver selects a
**4-page** scratch layout (128 bytes per page) through the bank-4 size-select register
at 0x62, and the RAM test exercises pages 0–2 while **page 3 is reserved** (left for
firmware/BIOS expansion). Page 0 holds the queue-control variables (the ring bases,
done-queue pass byte and size described in the queue-setup section, all in its lower
half); **page 1 holds the valid-AL_PA list** the host loads for loop initialisation (the LIP
TCB points the sequencer at page 1 for it). The IRIX 6.5.7 driver source names the
sequencer-variable offsets in page 0 (established; the mainline sequencer image's table, each a byte or 16-bit pair): `0x00` the
address of the primitive TCB, `0x08` done-queue base, `0x1c` new-TCB pointer, `0x24`/`0x26` execute-queue head and tail,
`0x28`/`0x2a` send-queue head and tail, `0x2c`/`0x2e` empty-queue head and tail, `0x30` done-queue head, `0x34` scatter/gather
request head, `0x38` header-transfer head, `0x3c` start-send head, `0x40` start-receive head, `0x45` done-queue pass byte, `0x46`
primitive request, `0x47` link-error status (cleared to 0 at setup and read by the link-failure check), `0x48` queue size,
`0x4a` arbitration request, `0x4b` LIP primitive, `0x4c` destination primitive, `0x4e` residual-queue head, and `0x62` the TCB
checksum enable (written 0). So the **upper half** of page 0 (`0x40` to `0x7f`) holds the receive head, the pass byte,
primitive and link-error flags, queue size and primitive requests, with `0x50` to `0x61` and `0x63` to `0x7f` unnamed. The
loop-initialisation sequencer image uses a different table (`0x43` pass byte, `0x44` primitive request, `0x45` link-error status),
so the offsets move when that image is loaded. The driver saves and restores page 0 as one 128-byte block around a sequencer
image swap. Page 2 is exercised by the RAM test only; its contents are unknown (the sequencer program may use it) and a
sequencer RAM read of page 2 on a running board would settle it. Beyond the pages the driver also names offsets `0xa3`
(scatter/gather cache pointer) and `0xd7` (run status).

### What a loop target must present (general FC-AL target contract)

This is the HBA-side contract: what any Fibre Channel loop disk must return so the
driver logs it in and enumerates it as a SCSI disk. It is a property of the HBA driver,
true for any FC target, not of a particular drive. For a link-service TCB the chip DMAs
the reply frame into the buffer addressed by **TCB offset 0x58**, so the accept payloads
below land there (the outbound request payload sits at the buffer addressed by TCB
0x4c). An accept that fails a check is retried (PLOGI, up to two retries) or fails the
target with a hard error.

#### PLOGI accept (port login)

`fcadp.o:fc_plogi_complete` requires a good completion status and the first 32-bit word
of the reply to be a **link-service accept (0x02 in its top byte)**; a reject carries
0x01 in that byte, and the driver logs the reject reason code and explanation from reply
bytes +5 and +6. The accept is a 116-byte port-login payload:

| Reply offset | Bytes | Field | Grade |
|---|---|---|---|
| 0x00 | 4 | Link-service code — **0x02 (accept)** in the top byte; the driver gates login on this | established (`fcadp.o:fc_plogi_complete`, IP27 build, re-read: an unaligned word load of bytes 0 to 3, bytes +5 and +6 logged on reject, and a 0x74-byte copy of the whole reply) |
| 0x04 | 16 | Common service parameters: FC-PH version, buffer-to-buffer credit, common features, receive-data field size, max concurrent sequences, relative offset, error-detect timeout | inferred (the standard login-payload shape: the driver copies the 116 bytes whole and reads only the code word and bytes +5 and +6 on a reject, so it never reads this field) |
| 0x14 | 8 | **Port-name WWN** of the target | inferred (the standard login-payload shape: the driver copies the 116 bytes whole and reads only the code word and bytes +5 and +6 on a reject, so it never reads this field) |
| 0x1c | 8 | **Node-name WWN** of the target | inferred (the standard login-payload shape: the driver copies the 116 bytes whole and reads only the code word and bytes +5 and +6 on a reject, so it never reads this field) |
| 0x24 | 16 | Class-1 service parameters | inferred (the standard login-payload shape: the driver copies the 116 bytes whole and reads only the code word and bytes +5 and +6 on a reject, so it never reads this field) |
| 0x34 | 16 | Class-2 service parameters | inferred (the standard login-payload shape: the driver copies the 116 bytes whole and reads only the code word and bytes +5 and +6 on a reject, so it never reads this field) |
| 0x44 | 16 | Class-3 service parameters | inferred (the standard login-payload shape: the driver copies the 116 bytes whole and reads only the code word and bytes +5 and +6 on a reject, so it never reads this field) |
| 0x54 | 16 | Reserved | inferred (the standard login-payload shape: the driver copies the 116 bytes whole and reads only the code word and bytes +5 and +6 on a reject, so it never reads this field) |
| 0x64 | 16 | Vendor version | inferred (the standard login-payload shape: the driver copies the 116 bytes whole and reads only the code word and bytes +5 and +6 on a reject, so it never reads this field) |

For login to succeed the driver needs only the accept code and a good status; it stores
the whole payload (including the two WWNs) for later use but does **not** validate the
service parameters or WWNs at login time. The accept must carry the accept code; a real target also returns well-formed service
parameters and its WWNs, with the class-3 service parameters marked valid.

#### PRLI accept (process login — the FCP capability check)

`fcadp.o:fc_prli_complete` is stricter: it requires a good status, a **process-login
accept (code byte 0x02)** (0x01 = reject, logged with reason/explanation), **and** the
single FCP service-parameter byte at **reply offset 0x13 to equal 0x12** — the
target-function bit (0x10) plus the read-transfer-ready-disabled bit (0x02). The host
sent 0x22 (initiator function 0x20 + the same transfer-ready bit) and demands 0x12 back;
any other value is rejected as "incorrect service parameters" and the target fails. This
is what makes the target an FCP **disk** rather than just a logged-in port. The accept is
a 20-byte process-login payload:

| Reply offset | Bytes | Field | Grade |
|---|---|---|---|
| 0x00 | 1 | Link-service code — **0x02 (accept)**; the driver gates on this | established (the first byte of the reply is loaded and tested in `fc_prli_complete`, re-read; the 20-byte copy of the whole reply is also seen) |
| 0x01 | 1 | Page length | inferred (the standard process-login page shape: the driver copies 20 bytes whole and reads only the code byte, the byte at 0x13, and bytes +5 and +6 on a reject) |
| 0x02 | 2 | Payload length | inferred (the standard process-login page shape: the driver copies 20 bytes whole and reads only the code byte, the byte at 0x13, and bytes +5 and +6 on a reject) |
| 0x04 | 1 | Type code — **0x08 (FCP)** | inferred (the standard process-login page shape: the driver copies 20 bytes whole and reads only the code byte, the byte at 0x13, and bytes +5 and +6 on a reject) |
| 0x05 | 1 | Type-code extension | inferred (the standard process-login page shape: the driver copies 20 bytes whole and reads only the code byte, the byte at 0x13, and bytes +5 and +6 on a reject) |
| 0x06 | 2 | Flags: originator/responder process valid, establish image pair, response code | inferred (the standard process-login page shape: the driver copies 20 bytes whole and reads only the code byte, the byte at 0x13, and bytes +5 and +6 on a reject) |
| 0x08 | 4 | Originator process associator | inferred (the standard process-login page shape: the driver copies 20 bytes whole and reads only the code byte, the byte at 0x13, and bytes +5 and +6 on a reject) |
| 0x0c | 4 | Responder process associator | inferred (the standard process-login page shape: the driver copies 20 bytes whole and reads only the code byte, the byte at 0x13, and bytes +5 and +6 on a reject) |
| 0x10 | 3 | Reserved | inferred (the standard process-login page shape: the driver copies 20 bytes whole and reads only the code byte, the byte at 0x13, and bytes +5 and +6 on a reject) |
| 0x13 | 1 | **FCP service-parameter byte — must be 0x12** (target function 0x10 + read-transfer-ready-disabled 0x02) | established (`fcadp.o:fc_prli_complete`, IP27 build, re-read: a byte load at +0x13 compared with 0x12; the meanings of the 0x10 and 0x02 bits are inferred) |

#### ADISC accept (address discovery)

The driver issues ADISC but its completion handler `fcadp.o:fc_adisc_complete` is a stub
in the shipped driver — it does not parse the reply, so the ADISC accept content gates nothing. The ADISC payload nominally carries
the target's hard address, port and node WWNs and N_Port ID; none of it is checked here
(established, B1).

#### LUN-0 INQUIRY (accepting the target as a disk)

Once logged in, `fcadp.o:fcadpinfo` issues a standard 6-byte INQUIRY (opcode 0x12,
no vital-product-data, page 0) to LUN 0 and reads the standard inquiry data. The target
must:

- complete the command with good transport status **and SCSI status GOOD (0x00)**; and
- return an inquiry **byte 0** that is not a "device not present" peripheral qualifier.
  The driver checks `byte0 & 0xC0`: if it is 0x40 (peripheral qualifier 2 or 3 — the LUN
  type is known but no device is connected) and the LUN is not a failover candidate, the
  LUN is treated as not valid and skipped. A normal disk returns **byte 0 = 0x00**:
  device type 0x00 (direct-access block device) with peripheral qualifier 0 (connected).

The `fcadp` driver itself inspects only byte 0 here; it hands the full inquiry data to
the generic IRIX SCSI mid-layer, which reads the response-data format, additional-length
and the vendor / product / revision strings. No vital-product-data pages or unit serial
number are read at this stage. Any vendor/product string matching is done by upper-layer tools, not by this HBA driver. After LUN 0 the driver
enumerates the remaining LUNs. The AL_PA a target answers at must be one of the entries
in the standard FC-AL arbitrated-loop-address priority table (target id 0 maps to the
highest-priority AL_PA, descending); the driver converts between AL_PA and SCSI target id
through that fixed table (established, B1; binary-confirmed accept codes 0x02 and the 0x12 service
byte, INQUIRY opcode 0x12).

### Settled and open items

| Item | Status |
|---|---|
| PCI vendor/device, BAR/PIO windows, bridge/DMA/interrupt path | established |
| Primary register offsets and bit-level semantics for pause (0x22=0x40 on attach; reset 0x22=0x43 only on error recovery), bank select (0x2c), sequencer load, doorbell (0x2a), interrupt status (0x24/0x25) and enable (0x22 bit 0x04), SEEPROM | established |
| BAR type: BAR 0 and BAR 3 are **I/O-space** BARs, 256 bytes each (BARs 1 and 2 one 64-bit memory BAR of 4 KiB, none shown at 4 and 5 in the captured listing, 64 KiB ROM); the driver enables command register 0x55 (I/O + master, never memory-space 0x02); config 0x40 bit 0x04 arms 64-bit DMA | established for the writes; established for the chip's BARs (lspci of an AIC-1160 card), inferred for the XIO board |
| Config-collection gates (bank-4 0x63 link-speed must read 0xbe/0x2e/0xfe/0x6e, else "error -2 in getting config"; then TCB-count probe echoes 0x66dd55aa through BAR 3) | established |
| Init RAM test (`sh_init_1160_ram`) covers scratch pages (BAR 3), per-bank cells under all 8 banks, TCB data (BAR 3), **scatter/gather RAM at bank-2 register 0x60** (rewind 0x8b, index 0x64), global cells 0x38, command buffer bank-4 0x20/0x9e | established |
| SEEPROM word 0 low nibble must read 0xF (else reprogram path); a WWN at words 3–6 that is zero, all-ones or the unprogrammed signature only draws a warning and skips the media-type word | established |
| Loop bring-up handshake: three control-byte-1 receive TCBs (header buffer 0x24, payload buffer 0x58, handle at 0x68) held not auto-completed; the separate primitive TCB (handle 0, address in scratch 0x00) triggered by config 0x4b; chip must raise interrupt-status 0x25 bit 0x01 ("LIP READY") to make the driver post the LIP TCB | established |
| Window roles: BAR 0 = primary registers, BAR 3 = sequencer RAM (scratch/TCB/SG RAM), config space = PCI config | established |
| Queue and status-block setup: ring base addresses in sequencer scratch (new-TCB 0x1c, done-queue 0x08, size 0x48, pass byte 0x45), status block at 0x70–0x77, completion arming at 0x29 bit 0x20 | established |
| SEEPROM access (command controller at 0x6a/0x6b/0x68/0x69) and layout (control word 0, media sense 2, WWN words 3–6; host-id is a tunable, not in SEEPROM) | established |
| Remaining bit fields of lightly-used control registers in each bank | partly unknown. Settled by: the AIC-1160 databook, or microcode decode for the bits only the sequencer reads |
| TCB byte layout (handle, FCP_CMND with CDB at 0x30, FCP_DL at 0x40, next-TCB link at 0x44, data pointer at 0x4c, length at 0x54 for a single buffer only, sense at 0x58); the LIP TCB has its own layout | established (offsets + widths + endianness, IP27/IP30/IP35; byte 0x07 meaning inferred) |
| Scatter-gather descriptor format (16-byte stride: 8-byte PCI address + 4-byte length + 4 reserved; last entry flagged by length top byte = 1, no entry count; single vs list mode at 0x23) | established |
| Producer index and command doorbell (16-bit index at control-block 0x82, doorbell 0x2a) | established |
| Done-queue entry format (4-byte entry: handle, status, pass byte) and the exact pass-count rule (init 0xff; chip writes the ring-lap number mod 256; ISR consumes while pass == expected) | established |
| FCP response fields (SCSI status, validity flags, residual in the 256-byte response buffer) | established |
| Interrupt-status bits: pending mask 0xff08; 0x24 bit 3 = loop/attention; 0x25 bits = PCI/HW/SW/sequencer/ready-for-LIP; loop up/down decoded from the 0xa1 loop-state register (not from the event codes 0x2a/0x2b/0x05, which are sync/ready events) | established |
| FC-header byte roles (OX_ID 0x00, RX_ID 0x02, D_ID/AL_PA 0x04, R_CTL-encoding byte 0x07, delimiter 0x09, F_CTL/TYPE 0x0e–0x11, fairness 0x1c, control 0x21, mode 0x23) and the read/write direction byte at 0x2f | established |
| Link-service discrimination (control 0x0a + TYPE 0x01 + R_CTL 0x22; ELS code PLOGI 0x03 / PRLI 0x20 / ADISC 0x52; 1–7 dispatch is driver software keyed by handle) | established |
| Loop discovery (LIP map: LIRP count-list or LISA 128-bit bitmap at +4; status = negotiated AL_PA; AL_PA→target via the FC-AL priority table) | established |
| Completion status-byte codes (0x00 ok, 0x02 underrun, 0x04 error-response, 0x08 undelivered/no-device, 0x0b aborted, …; LIP overloads 5/6/7/9/0x0a) | established |
| Done-queue completion interrupt bit (0x25 bit 4); drain is by pass-byte scan, not gated on a status bit | established |
| LIP TCB delivery: loaded as 128 bytes into TCB RAM slot *N* (BAR 3 `0x80`…`0xff`) with the TCB pointer (0x64) aimed at every bank, valid-AL_PA list to scratch page 1, loop image (822 words) loaded, started by `0x00` ← `0x42` (primitive sent) or address `0x0a` (not), then unpause | established |
| LIP completion: map (count-then-AL_PAs, or bitmap) to the buffer at LIP-TCB `0x38` in logical byte order, one done-queue entry {*N*, host AL_PA, lap}, 0x25 bit 4 and an interrupt; done queue restarts at slot 0 / lap 0 at the loop start and again at the mainline reload | established for what the driver needs; inferred that the chip restarts its write position on the 0x45 ← `0xff` write |
| Whether the real chip needs 0x99 bit 4 to deliver the completion interrupt (the driver's init value for 0x99 lacks it) | unknown — a hardware run or the chip databook |
| Time unit of the loop-init watchdog (0xa4 = `0x60`; the IRIX source comments say both 154 ms and 154 us per count) and what the loop microcode does with each LIP-primitive code in scratch `0x4a`/`0x4b`/`0x4c` | unknown. Settled by: the controller's public databook for the watchdog unit and the primitive codes, or a timed loop-init on a real board with the watchdog set to two values; the driver gives only the stored values |
| SEEPROM word 2 value on real optical and copper boards (driver accepts `0x100` voltage sensing or `0x180` current sensing; neither says copper or optical) | unknown. Settled by: a dump of the SEEPROM from one real copper board and one real optical board (the driver only reads it) |
| Sequencer microcode semantics (what the downloaded code does on-chip) | unknown. Settled by: a published AIC-1160 sequencer instruction reference (none held), which would let `sh_mainline_code` and `sh_lip_code` be decoded |
| Fabric login | Not present in the driver; boards are Class 3 / FC-AL only per the user's guide (established, M1/B1) |
| Whether the -B optical boards use this controller | unknown. Settled by: the PCI vendor and device identifiers from a hinv or PCI listing of an optical -B board; the driver table already lists one identifier, so a board that reports the same pair is the same controller |
| Generic loop-target login contract (PLOGI accept code 0x02; PRLI accept + FCP service byte 0x12 at reply 0x13; ADISC not parsed; INQUIRY byte 0 = 0x00 for a disk, SCSI status GOOD) | established |

The command path is mapped end to end: the PCI identity, window map, reset and
firmware-load handshake, and interrupt wiring are established, and so are the TCB byte
layout, the scatter-gather descriptor format, the producer index and command doorbell,
the done-queue entry format and the FCP response fields (`fill_*_tcb`,
`fcadp_map`/`fcadp_maplist`, `sh_deliver_tcb`, `sh_setup_doneq`, `sh_backend_isr`,
`ulm_tcb_complete`, `fc_scsi_complete`). What remains open is the on-chip sequencer
behaviour (what the downloaded microcode does), the full per-bit decode of the
loop/error interrupt events, and the items marked unknown above.

## Related controllers

The QLogic PCI Fibre Channel controller that IRIX reports as "Fibre Channel QL2200A"
is a different family and is not this board.

## Scope

Establishes the board's identity, composition, PCI front door, chip register map,
reset and firmware-load handshake, and command, loop and login behaviour from binary
RE of the shipped driver. The command and completion path (TCB layout, scatter-gather
descriptors, producer/doorbell post, done-queue entries and the FCP response) is
mapped from the binary. Facts are graded established, inferred or unknown throughout; the remaining unknown items are
listed above.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Chip host register map (primary window, BAR 0)](README.md#chip-host-register-map-primary-window-bar-0), [registers.md](registers.md#constants) and [register names and sizes](README.md#register-names-and-sizes-from-the-irix-657-driver-source-established). |
| reset values | Unknown: power-on register values; the driver never reads one before writing and no AIC-1160 data book is held ([Reset and firmware sequencer load](README.md#reset-and-firmware-sequencer-load)); would be settled by the Adaptec AIC-1160 / AHA-F950 data book or a register dump after reset on a real board. |
| bring-up sequence | [Order of events at attach and on a LIP](README.md#order-of-events-at-attach-and-on-a-lip), [config collection](README.md#config-collection-the-first-chip-access-after-attach--gates-before-any-reset) and [reset and firmware sequencer load](README.md#reset-and-firmware-sequencer-load). |
| interrupts | [Interrupt status register 0x24 and the host status block](README.md#interrupt-status-register-0x24-and-the-host-status-block). |
| DMA and descriptor formats | [TCB byte layout](README.md#tcb-byte-layout-built-by-fcadpofill_normal_tcb), [scatter-gather descriptor format](README.md#scatter-gather-descriptor-format) and [queue and status block set-up](README.md#queue-and-status-block-setup-how-the-chip-finds-the-rings). |
| byte order | [How IRIX drives it](README.md#how-irix-drives-it-behaviour-contract-not-a-register-contract) (no control-block swapping in the shipped driver; fields are little-endian as the chip reads them) and [scatter-gather descriptor format](README.md#scatter-gather-descriptor-format). |
| error behaviour | [Attach failure codes](README.md#attach-failure-codes) and [completion and the FCP response](README.md#completion-and-the-fcp-response). |
| timing and ordering | [Posting, producer index and command doorbell](README.md#posting-producer-index-and-command-doorbell) and [done queue and consumer index](README.md#done-queue-and-consumer-index). |
| revision differences | No revision-dependent behaviour is read. The driver reads the chip revision (PCI config offset 0x08) during config collection, stores it and never tests it ([attach failure codes](README.md#attach-failure-codes)); `hinv` shows revision 1 and 2 ([product identity](README.md#product-identity)), and no behavioural difference between them is known (unknown; would be settled by a data book or a register comparison of a revision 1 and a revision 2 board). The IRIX source notes the first chip revision write-protects the lower half of the SEEPROM ([serial SEEPROM](README.md#serial-seeprom-identity-store)). Board variants XT-FC-2P and X9-FC-2P differ only mechanically ([product identity](README.md#product-identity)). |
| software expectations | [How IRIX drives it](README.md#how-irix-drives-it-behaviour-contract-not-a-register-contract), [what a loop target must present](README.md#what-a-loop-target-must-present-general-fc-al-target-contract) and [settled and open items](README.md#settled-and-open-items). |
| pixel formats and arithmetic | Not applicable: a Fibre Channel host adapter carries SCSI-FCP frames and no pixel data or pixel arithmetic. |
| algorithms | [LIP and loop discovery](README.md#lip-and-loop-discovery) and [how the driver turns the residual block into a byte count](README.md#how-the-driver-turns-the-residual-block-into-a-byte-count). |
| errata and driver workarounds | [Firmware-placed BAR 0 and the 6.5.21 reserve defect](README.md#firmware-placed-bar-0-and-the-6521-reserve-defect) (the driver and PROM defect on an Octane) and [settled and open items](README.md#settled-and-open-items). |
| board wiring | [Composition](README.md#composition) and [PCI class, XIO widget and bridge](README.md#pci-class-xio-widget-and-bridge). |

Checklist: complete

## Cold read

Last read at cb5c97047cc0 on 2026-12-24: 12 gaps fixed, 3 hardware-only, 13 model approximations listed below.

- Bank-4 0x63 reads `0xbe`; which accepted value a real board returns is unknown.
- Power-on and chip reset zero the registers, sequencer, scratch and TCB RAM (0x63 returns to `0xbe`; scatter/gather RAM, global cells and command buffer are not cleared); 0x23 always reads 0; pause acknowledges at once; any 0x22 write with bit 0 resets.
- PCI class `0x0c04`, INTA, revision 2 by default; BARs 4 and 5 absent; the memory BAR and ROM read all ones.
- SEEPROM is 256 words, word 2 is `0x0100`, default WWN `0x2100000000000001`; write opcodes and the bank-0 0x1c target abort are not modelled.
- Registers the model does not store (among them 0x6c, 0x8c, 0x8e, 0xa0, 0xa4, 0xc4, 0xea, 0xf0, 0xfa) read 0 and drop writes, so 0xea read-modify-write does not read back.
- Microcode is never run; a loop image is recognised by its 800 to 900 word length.
- LIP READY is raised on any non-zero write of config 0x4b; no primitive is sent or completed, so bypass and enable never finish; a LIP seen on the loop never occurs.
- LIP returns only the count-list map, in loop-ID order, with the host fixed at AL_PA `0x01`, ignoring the TCB's address preferences.
- The done queue restarts on a write of the size at scratch 0x48 or of `0xff` to page-0 0x45.
- The ring is fetched from the scratch 0x1c pointer with producer and consumer taken modulo the ring size, not from next-TCB links, so 0x6a does not read back as the running count the driver compares it with.
- Completion bit 0x25 `0x10` ignores the 0x98/0x99 masks; the real-time-clock bit 0x04, error and loop events are never raised by the device itself.
- PLOGI, PRLI and ADISC accept parameters are invented; no login state is kept; unsolicited-receive buffers are never completed.
- Short and long transfers complete with status 0x04 and an FCP_RSP, never the bare codes 0x01 or 0x02.
