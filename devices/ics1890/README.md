# ICS1890 Ethernet PHY (Octane base I/O)

The ICS1890 is Integrated Circuit Systems' 10Base-T/100Base-TX PHYceiver, the
Ethernet transceiver on the Octane and Octane2 base I/O board (inferred: neither
the datasheet nor a public driver names that board; the public Linux `meth.c` driver
names this part, identifier `0x0015F42`, for the O2's MACE Ethernet, which agrees with
the identity register below). The IOC3 Ethernet controller reaches it through the MII
management port. The register contract is
in `devices/ics1890/registers.toml` and its reference page is `devices/ics1890/registers.md`.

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

Which MII address the Octane's PHY answers at, and whether it reads back identity
`0x15f42` (model 2, revision 3), is **unknown** here. An earlier version of this page
recorded it as observed in three public Linux boot captures, but those captures are
not held in this repository and could not be re-read, so the claim rested only on a
note from another project. The route that settles it is a public Octane boot log
that prints the PHY address and identifier, kept with its source. The datasheet
values above show what the part reports by default, which is consistent with
model 2, revision 3, but do not show what an Octane board's part does. Transfer of
any such address to the Octane2 is likewise unknown.

The Origin 200 and Origin 300 use other PHYs, the DP83840A and DP83843, which
[devices/dp83843/README.md](../dp83843/README.md) covers. Their identities differ from this part's.

## Reserved bit in the extended control register

Register 16 bit 4 is reserved for ICS use. Its read value is unspecified, and the
datasheet says it may be zero or one. Writes must use zero, and a write of one may
stop the part from operating correctly (datasheet p. 29). The defs unit records
this as established and leaves the read value unknown. A driver or a model should
not expect either value on read.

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
  the advertisement `0x01e1` and the link partner and expansion registers `0x0000`. Control, extended control, QuickPoll, 10Base-T
  operations and extended control 2 depend on pins (the PHY address at control bit 10, the LED address pins, NOD/REP and HW/SW) or have
  bits with no default, so their reset is left unknown and the per-bit defaults are in the field docs.

## Cross-checks

- Linux `include/uapi/linux/mii.h` (Library checkout `db2ddb87143519e20a95aa36c60b36107b736a58`) agrees with registers 0 to 6 bit for
  bit, including the identifier layout; its names (`MII_BMCR`, `BMSR_*`, `ADVERTISE_*`, `LPA_*`, `EXPANSION_*`) are cited as the
  public names. Its 1000BASE-T and later bits that fall on this part's reserved bits are not ICS1890 bits. The public `meth.c`
  driver's ICS1890 identifier `0x0015F42` agrees with registers 2 and 3.
- NetBSD `sys/dev/mii` ICS PHY register header (pin `07004b2a9dac`) names registers 16 to 19 and mostly agrees (PHY address mask
  `0x07c0`, scrambler test, invalid error code test, stream cipher disable, the QuickPoll bits, jabber and polarity, the auto-power-down
  bit). It disagrees with the datasheet in five places, listed with their routes in
  [the ICS1890 question page](../../questions/ics1890.md); the map follows the datasheet.

## What stays open

The QEMU model's behaviour for registers 7 to 15 and 20 to 31 (reads `0xffff`), the part's response to a non-existent register, the
address the Octane and O2 boards use and the five public-header conflicts are in
[the question page](../../questions/ics1890.md). No physical part was read.
