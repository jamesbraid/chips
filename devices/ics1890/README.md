# ICS1890 Ethernet PHY (Octane base I/O)

The ICS1890 is Integrated Circuit Systems' 10Base-T/100Base-TX PHYceiver, the
Ethernet transceiver on the Octane and Octane2 base I/O board (inferred: neither
the datasheet nor a public driver names that board; the public Linux `meth.c` driver
names this part, identifier `0x0015F42`, for the O2's MACE Ethernet, which agrees with
the identity register below). The IOC3 Ethernet controller reaches it through the MII
management port. The register contract is
in `devices/ics1890/registers.toml` and its reference page is `devices/ics1890/registers.md`.

Also searched as: ICS1890, ICS1889, ICS1892, "PHYceiver", "Octane Ethernet PHY", "Octane2 base I/O PHY",
"10/100 PHY on the IOC3 MII".

## Source

*ICS1890 10Base-T/100Base-TX Integrated PHYceiver*, Integrated Circuit Systems,
document revision G, dated 1997-10-21 (publication label `ICS1890RevG 10/21/97`).
The datasheet has 66 pages, and the printed page numbers match the PDF page
numbers. Each fact in the defs unit cites the page it came from.

## Which part, and how it is identified

The part answers two MII identifier registers, which the datasheet gives as
register 2 and register 3:

- Register 2 reads `0x0015`, the low 16 bits of the Integrated Circuit Systems
  OUI (datasheet p. 23).
- Register 3 reads `0xf423` (datasheet p. 24). Its model field, bits 9 to 4, is 2,
  which the datasheet names ICS1890. Model 1 is the ICS1889, a different part with
  the same layout. Its revision field, bits 3 to 0, is 3, which the datasheet
  calls the "1890 J release and above". Revision 2 is the first general release.

Both identifier registers reset to the ICS OUI. Writes to them are accepted only
after the command override bit (bit 15 of register 16, datasheet p. 29) is set,
and the datasheet describes this as the way a system vendor can substitute its own
OUI. The defs unit records the identifier values and the register 16 bit, but not
the substitution procedure in full.

## Address on the Octane

The address comes from the LED pin connections (register 16 bits 10 to 6,
datasheet p. 29), so a board sets it in hardware and software can only read it.
The datasheet does not say which address a given board uses.

One PHY answers at MII address 1 on one Octane2 (established, below). Three public Octane boot logs print address 1
with identity `0x15f42` (model 2, revision 3), established for what they show (see Address on the Octane, below).
Which address the other Octane boards strap, and whether the Octane2 part has that identity, is **unknown** here.
The route that settles the other boards is a read of registers 2 and 3 on a board, or a
public Octane boot log that prints the PHY address and identifier, kept with its source. The datasheet
values above show what the part reports by default, which is consistent with
model 2, revision 3, but do not show what an Octane board's part does.

Observed on one Octane2 (IP30 board `030-1467-001` revision B, PROM 4.17, read only from the PROM Command Monitor
after firmware initialisation, 2026-10-27 or 28): the IOC3 MII management control register (offset `0x148`) held
`0x21` and the MII read data register (offset `0x14c`) held `0x7809` (`dump -w -x` on `0xbf600148`, two words).
With the register layout on the IOC3 page, `0x21` is register 1 in bits 4:0, PHY address 1 in bits 9:5 and busy
clear, so the PROM's last MII read was register 1 of address 1, and something answered with `0x7809`. That is this
part's Status reset value with the link down, but any 10/100 PHY with auto-negotiation and no link reads the same,
so the word shows an address and not the part. A kernel booted afterwards logged an Ethernet link failure, which
fits the link-down status. It is a read after firmware initialisation, not a reset value, and no identity register
was read. The raw console capture is in the durable evidence store (`octane2-reference-reads-20261027`). Transfer of
the address to other Octane boards, and of any of this to the Octane2's other revisions, is unknown.

IRIX does not depend on the address. The `if_ef` probe in the IP30 6.5.30 kernel (`IP30/unix`, sha256 `607a432f441d15f747d34d593a115c691bf87bcd16275114be894db31fae125b`; probe at
`0xa8000000200bea94`, read in full) tries MII addresses 0 to 31 in turn, forms `(register 2 << 12) | (register 3 >> 4)` and keeps the first address whose value is
`0x15f41`, `0x15f42`, `0x15f43`, `0x181441`, `0x20005c0` or `0x20005c1`. `0x15f42` is this part's identity (model 2) and `0x15f41` and `0x15f43` are its neighbours with
the revision nibble dropped. So the kernel accepts the part wherever it answers and learns the address from the scan (established: it shows what
IRIX tolerates, not where the board straps the part).

Three public linux-mips posts print this identity at MII address 1, with link up at 100 Mb/s on each. Each is
**established** for what it shows on the machine it names:

- Thiemo Seufer, 2005-07-09 (`20050709093403.GB1586@hattusa.textio`): dual 195 MHz R10000 Octane, frontplane
  `030-0891-003`, HEART E, Bridge C, Linux 2.6.12-ip30, half duplex.
- Aaron Walker, 2005-08-11 (`42FB71D4.9040408@gentoo.org`): an IP30 with no board revision given, Linux-MIPS CVS
  20050703, full duplex.
- Joshua Kinard, 2019-06-26 (`060345a6-bef2-ec17-e264-eccda29f5c8b@gentoo.org`): dual R14000 Octane, HEART F, Bridge D,
  Linux 4.18.20-mipsgit, with the console in a base64 text attachment.

All three print the vendor word `0x15f42`, model 2, revision 3. The Linux ioc3-eth driver prints the vendor field as
`(id1 << 12) | (id2 >> 4)`, which includes the model bits and is not an OUI, and its `meth.h` names `0x0015f42` as
ICS1890, so the printed word is registers 2 and 3 of `0x0015` and `0xf423`. These are Octane boards, not the Octane2
read above, which agrees on the address only. Transfer of the identity to the Octane2 board is **unknown**: its PHY
package and straps are not described.
Of the public OpenBSD captures, the one at miod.online.fr (OpenBSD 4.3-beta, SGI story part 4) has no Ethernet attachment line and
establishes neither the address nor the identity.

The Origin 200 and Origin 300 use other PHYs, the DP83840A and DP83843, which
[devices/dp83843/README.md](../dp83843/README.md) covers. Their identities differ from this part's.

## Reserved bit in the extended control register

Register 16 bit 4 is reserved for ICS use. Its read value is unspecified, and the
datasheet says it may be zero or one. Writes must use zero, and a write of one may
stop the part from operating correctly (datasheet p. 29). The defs unit records
this as established and leaves the read value unknown. A driver or a model should
not rely on either value on read; the one place software does is the stock diagnostic described next.

Established: the stock IP30 IDE `enet` register test compares register 16 against a value with bit 4 set (it expects `0x0058`;
an emulator that returned `0x0048` failed it, mask `0xffff`), so the shipped diagnostic reads the reserved bit as one on the part it
was written for. That is a firmware expectation seen on an emulator run, not a measured PHY value, and the datasheet's "zero or one"
still stands for the part. The same test also exercises IOC3 and PHY internal loopback at 10 and 100 Mb/s and waits for the PHY's reset to clear.

## Register map

`devices/ics1890/registers.toml` now carries every MII register 0 to 31 from the revision G datasheet (pages 17 to 35): the
IEEE registers 0 to 6 (control, status, the two identifier words, the auto-negotiation advertisement, link partner ability and
expansion), the ICS registers 16 to 19 (extended control, QuickPoll detailed status, 10Base-T operations and extended control 2)
and the two reserved ranges, 7 to 15 and 20 to 31. Each field has its bits, default and access class from the datasheet's tables:

- The `ro` mask holds the bits the tables mark RO, the `rsvd` mask the reserved bits (RW/0, RW/1 or always-zero), and the `cor` mask
  the latch-high bits (page 18: an LH bit shows the current state only on a second read). Latch-low bits (Status bit 2, QuickPoll bit 0) are not clear-on-read and
  carry no mask; their rule is in each field's doc. The progress monitor in QuickPoll bits 13:11 latches both ways and returns to the
  arbitration state machine's current value on a read, so it is not in `cor`.
- CW bits (command override writable) are not in `ro`: a write takes effect only after register 16 bit 15 is set, and any
  write consumes it. SC bits (reset, restart auto-negotiation, command override) clear themselves.
- Reset values are stated only where the default column gives one for every bit: Status `0x7809`, the identifier words,
  the link partner and expansion registers `0x0000`, and the advertisement `0x01e1` for the software-priority mode (in that mode bits 12:5 take the Status register's ability bits at power-up; in hardware-priority mode the DPXSEL and 10/100SEL pins enable one ability instead, p. 26, so `0x01e1` is the default column, not a pin-independent value). Control, extended control, QuickPoll, 10Base-T
  operations and extended control 2 depend on pins (the PHY address at control bit 10, the LED address pins, NOD/REP and HW/SW) or have
  bits with no default, so their reset is left unknown and the per-bit defaults are in the field docs.

### Public headers and datasheet text

- Linux `include/uapi/linux/mii.h` (Library checkout `db2ddb87143519e20a95aa36c60b36107b736a58`) agrees with registers 0 to 6 bit for
  bit, including the identifier layout; its names (`MII_BMCR`, `BMSR_*`, `ADVERTISE_*`, `LPA_*`, `EXPANSION_*`) are cited as the
  public names. Its 1000BASE-T and later bits that fall on this part's reserved bits are not ICS1890 bits. The public `meth.c`
  driver's ICS1890 identifier `0x0015F42` agrees with registers 2 and 3 (established).
- NetBSD `sys/dev/mii` ICS PHY register header (pin `07004b2a9dac`) names registers 16 to 19 and mostly agrees (PHY address mask
  `0x07c0`, scrambler test, invalid error code test, stream cipher disable, the QuickPoll bits, jabber and polarity, the auto-power-down
  bit). It disagrees with the datasheet in five places, listed with their routes under
  [Open questions](#open-questions); the map follows the datasheet.
- The datasheet's own prose cross-references disagree with its register tables in three places (established, datasheet text): the control register text
  puts the QuickPoll data-rate bit at `17:14` (the table, and the pin descriptions, say bit 15), the QuickPoll text heads
  the auto-negotiation complete bit as bit 5 (the table says bit 4, and the overview says `17:4`), and the register 19
  text names the transmitted-fault source as `4:15` (the table puts remote fault at register 4 bit 13). The map follows the
  tables, which agree with each other, with the NetBSD names for registers 16 to 19, and with the datasheet's own
  duplex and speed pin descriptions (`17:14` duplex, `17:15` speed).

## Reset

- A hardware reset needs RESET held low for at least two clock cycles; while it is low the part is in low
  power mode. When it is released the PHY address is latched into register 16 and the reset runs to completion
  (established, ICS1890 revision G datasheet, overview, printed p. 3).
- A software reset is a one written to register 0 bit 15. The bit clears itself when the reset is complete, within
  500 ms, and the control register accepts no other command until then (established, printed pp. 3 and 19;
  [registers.md](registers.md#register-control)).
- Reset timing: the power-on reset completes within 20 microseconds of VDD reaching 4.5 V; a hardware reset
  isolates the part within 200 ns, needs a pulse of at least 80 ns and leaves the part ready within 640 ns after
  release (established, electrical timing, printed p. 61).
- In low power mode every register keeps its value except the latching status bits, which return to their
  defaults (established, printed p. 3).
- Reset values: Status `0x7809`, the identifier words and the link-partner and
  expansion registers `0x0000` are fixed; the advertisement is `0x01e1` in software-priority mode and pin-selected in hardware-priority mode (above). The pin-dependent registers have no single reset value; see the
  Register map section and Open questions.

## Bring-up sequence

Reset, by pin or by register 0 bit 15, then either force speed and duplex in register 0 or leave
auto-negotiation enabled and poll Status bit 5 (complete) and then bit 2 (link) (established, datasheet
auto-negotiation section, printed pp. 7 to 9). Writes to the command-writable bits need the register 16 bit 15
override set first, and any write consumes it (established, printed p. 29).

## Interrupts

Not applicable: the datasheet's pin list has no interrupt output. Status is read by polling registers 1 and 17
(the QuickPoll detailed status register).

## Error behaviour

- Status bit 1 (jabber detect) latches high and clears on a status read or reset. Status bit 4 (remote fault)
  also latches high, but it stays set until the fault goes away and the register is read, or until reset
  (established, datasheet pp. 18 and 21 to 22; [registers.md](registers.md#register-status)). A latch-high bit
  shows the current state on the second consecutive read (established, datasheet p. 18).
- The jabber function stops the transmitter after a maximum-length packet's time and asserts collision; it can
  be disabled with the jabber-inhibit bit (established, printed p. 16).
- The 10Base-T receive-pair polarity is detected from link pulses and corrected automatically, and the result
  is reported in register 18 (established, printed p. 16).
- A command to a non-existent register is ignored (established); what a read of one returns is under Open
  questions.

## Timing and ordering

The reset waits above and the register 16 override-then-write rule are the ordering constraints the datasheet
states. The datasheet gives no time for the link to come up after a forced-mode write; unknown, would be settled
by a part measurement.

## Revision differences

The identifier model field separates the ICS1890 (model 2) from the ICS1889 (model 1), and the revision field
separates revision 2, the first general release, from revision 3, the "1890 J release and above" (established,
datasheet p. 24). Which revision an Octane or O2 board carries is under Open questions.

## Algorithms

Auto-negotiation resolves the common abilities in this order, highest first: 100Base-TX full duplex,
100Base-T4, 100Base-TX half duplex, 10Base-T full duplex, 10Base-T half duplex (established, ICS1890 revision G
datasheet, priority resolution table, printed p. 8). The part does not support 100Base-T4 (register 1 bit 15 and
register 4 bit 9 are permanently zero, printed pp. 21 and 25), so it resolves only the other four modes. The
progress monitor in register 17 bits 13 to 11 reports how far the arbitration state machine got.

## Errata and driver workarounds

The held datasheet carries no errata list. The only public discrepancy record is the five places where the NetBSD
register header and the datasheet disagree, under Open questions; the map follows the datasheet. No Octane
driver workaround is recorded here as a register contract. The IRIX Ethernet driver also has a workaround for a link partner
without auto-negotiation that keeps this part from completing it; it is described on the [IOC3 page](../ioc3/README.md) (driver
comment, established) and was not re-derived here. Whether the part really misbehaves that way is unknown; the release
note the driver comment cites is not held, and a part measurement would settle it.

## Software expectations

The public Linux `meth.c` driver names this part's identifier `0x0015F42` for the O2's MACE Ethernet, and the
IP32 PROM names the same value `ICS1890-0` and the model-1 value `ICS1889-0` (established; the PROM
routine is described in `software/firmware/ip32/prom-firmware-arcs.md`). The IRIX IOC3 Ethernet driver's accept list
for PHY identities is on the [IOC3 page](../ioc3/README.md).

The IP30 6.5.30 kernel (see Address on the Octane for the file) also carries a table of per-identity register writes that
the Ethernet driver applies after the probe. Each entry names an identity, an optional revision and unit, a register, a
mask and a value, and the routine at `0xa8000000200bf3a0` read-modify-writes `(old & ~mask) | (value & mask)`. The ICS1890
entry (identity `0x15f42`, also applied to `0x15f43`) sets bit 5 of register 18, the 10Base-T operations jabber-inhibit
bit, for any revision (established, table at `0xa800000020426840` read as data; which bit that is comes from this
page's register map). The DP83840 entry sets bit 5 of register 23 in the same way. For this part the driver's mode
routine, `ef_phymode`, which is separate from the identity scan, takes link speed and duplex from register 17 bits 15
and 14, the same QuickPoll bits the public NetBSD and OpenBSD drivers read (established, IP30
`usr/cpu/sysgen/IP30boot/if_ef.o`, sha256 `fea4df21fb80f8d76322748a4c285164851e6c8ad83cfed09ee2b8109af014a1`, `.text` offsets `0x115c` to `0x1178`). Neither public driver writes
register 18 bit 5 or register 19 bit 10; they write register 19 as `0x0006` (OpenBSD) or `0x0001` (NetBSD). The
datasheet calls bits 3 to 1 reserved, so the OpenBSD value sets reserved bits 2 and 1. Bit 0 is the automatic
100Base-TX power-down, default 1 ([registers.md](registers.md#register-extended_control2)), so the OpenBSD value clears it.

## Board wiring

- The MII address is set by the LED pins at reset (register 16 bits 10 to 6) and is read-only afterwards
  (established, datasheet p. 29). The Octane and O2 strapping is not held; see Open questions. The IP30 `if_ef` identity scan reads registers 2 and 3 (read in full), and the IP32 PROM's naming routine takes the identifier it is given; neither reads register 0 or 16, so neither shows the strap. The IP32 PROM's own PHY management cycles (the set-up routine named in the PROM page) were not decoded for which registers they read; decoding them is the route to a register 0 or 16 value on an O2, and a boot log that prints them is the route on an Octane.
- The IOC3 reaches the PHY through its MII management port. The IOC3 page records the PHY seen on each board
  (`devices/ioc3/boards.md`). The three public Octane posts report this part at address 1 (see Address on the Octane);
  the Octane2 read above is the only address read directly.
- The PHY reset line is IOC3 GPIO pin 5 (established). In the IP30 6.5.30 kernel (`IP30/unix`, sha256 above)
  the `if_efattach` routine calls a short routine at `0xa8000000200bea24` that writes 0 to the pin 5 register (IOC3
  offset `0x54`), writes `0x20` to the GPIO control register (offset `0x34`), waits 10 microseconds, writes 1 to pin 5 and
  waits 500 microseconds (established for the sequence: read in full). The same sequence is in the IP35 build described on
  the [IOC3 page](../ioc3/README.md), and its public Linux and OpenBSD headers name pin 5 the PHY reset. That the pin
  drives this part's RESET input, and its polarity at the part, are inferred; the Octane schematic would settle them.
  The part's reset needs only RESET low for two clock cycles, so the 10 microsecond pulse satisfies it
  (established, datasheet printed p. 3), and 500 microseconds is a margin the datasheet does not require.

## Open questions

- **Registers 7 to 15 and 20 to 31.** The datasheet lists them as reserved by IEEE and by ICS and says a command to a
  non-existent register is ignored. It does not say whether a read returns zeros, ones or high impedance, or whether these count
  as existing. Route: a part read, or a later datasheet revision.
- **The public NetBSD header against the datasheet.** The ICS PHY register header names register 18 bit 15 as a remote jabber
  bit and bit 4 as a loopback bit, register 19 bit 10 as a force-remote-fault bit and bit 1 as a 10Base-T auto power-down, and
  labels register 16 bit 15 as disabling command register overwrites. The datasheet calls register 18 bits 15 and 4 reserved
  (RW/0 and RW/1), register 19 bit 10 a transmitted remote fault status and bits 3:1 reserved, and bit 15 of register 16 the
  override that enables CW writes. The map follows the datasheet. Register 19 is largely explained by the header itself: its chip
  matrix marks bit 1 (10Base-T auto power-down) for the ICS1892 only, labels the 0x0400 row, for the ICS1890, 'Xmitted Remote Fault
  status' (the `ECR2_FORCERF` comment calls the same mask 'force transmit of rem fault'), and the driver writes the 10Base-T power-down
  bit only for the ICS1892. Register 18 bits 15 and 4 and the sense of register 16 bit 15 have no such matrix and stay open. Route: an
  ICS1892 or ICS1893 datasheet (none is held), or a part read.
- **Register 19 bit 10 access.** The table says RW/0 while the text calls it a status bit that reflects the transmitted link
  code word. The map treats it as a status field. What software should assume: write zero to the bit (the RW/0 rule) and read
  it only as the transmitted remote fault status; no public or IRIX driver written for this part writes or reads it, so
  nothing depends on the other reading. Whether a write of one sticks stays unknown. Route: a part read.
- **Reset of the pin-dependent registers.** Control bit 10 defaults to 1 only at PHY address 0; register 16 bits 10:6 follow the
  LED pins; register 19 bits 15:14 mirror the NOD/REP and HW/SW pins; register 17 bits 15:14 follow the pins and bit 3 has no
  default. The datasheet does not say which pins the Octane or the O2 strap. Route: a board description or a boot log that prints
  the PHY address and control value.
- **The time a read takes to clear latched bits.** The datasheet says a latching bit reads as the current state on the second
  read in succession. It gives no timing and does not say whether a read of register 17 or 1 clears all latches of that register at
  once. The map's `cor` mask assumes a read clears each latch-high bit it names. Route: a part measurement.
- **The address the Octane and O2 boards use.** Observed as 1 on one Octane2 and in three public Octane posts (Address on the
  Octane above). Other Octane revisions and the O2 are unknown, and so is the Octane2 part's identity. Route: a read of MII registers 2 and 3 at
  that address through the IOC3 (or the O2's MACE) on a board, or a published boot log that prints them.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | [Reset](#reset) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | Not applicable: the datasheet pin list has no interrupt output |
| DMA and descriptor formats | Not applicable: the part has no bus-master or descriptor interface |
| byte order | Not applicable: management accesses are 16-bit words shifted serially with no memory view |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: a network transceiver carries no pixel data |
| algorithms | [Algorithms](#algorithms) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at c00fd4a6e64b on 2026-12-24: 5 gaps fixed, 6 hardware-only, 13 model approximations listed below.

- Register 16 bit 4 reads one in every state; the page says the read value is unspecified.
- Register 16 resets to 0x0058 at address 1; the page leaves the reset unknown.
- Register 17 reads 0x8000 just after reset with the backend link up (speed follows control bit 13); the page leaves the reset unknown (bit 3 has no default, bits 15 and 14 follow pins).
- Register 18 resets to 0x0010; the page leaves the reset unknown.
- Register 19 resets to 0x4001; the page leaves the reset unknown (bits 15 and 14 follow pins).
- Registers 7 to 15 and 20 to 31 read 0xffff; the page says unknown.
- Reserved bits with unspecified read values read zero (register 16 bits 14:11 and 1, register 18 bits 15 and 13:6, register 19 bits 12:11, 9:5 and 3:1).
- A software reset completes at once; the page says within 500 ms.
- Negotiation completes 100 ms after reset release or a restart, against a synthetic partner advertising 0x01e1; the page gives no delay.
- A register 16 write that sets bit 15 while override is armed consumes the old override and does not arm again; the page does not order the two effects.
- Power-down release clears latched history (Status 0x0012, expansion 0x0010, QuickPoll 0x07e6); the page says only that it resets all error conditions.
- Polarity correction, squelch, jabber generation and the electrical tests are not modelled, and selecting their control bits logs unimplemented; the page describes polarity correction as automatic.
- The o2 machine attaches the part at MII address 8; the page leaves the O2's address unknown, and the QEMU manual page says published O2s report a DP83840.
