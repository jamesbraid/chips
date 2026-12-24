# DP83840A and DP83843 Ethernet transceivers

The Ethernet controller on the Origin 200 and Origin 300 base I/O boards reaches its
10/100 Mb/s transceiver only through the MII management registers. The Origin 200 carries
a DP83840A. The Origin 300 IO-8 board carries a DP83843. This page records the published
facts about the two parts that this repository does not already hold, and what is still
unknown. `devices/dp83843/registers.toml` holds the register fields of BMCR, BMSR, ANER, LBR, 10BTSCR, PCSR and PHYCTRL (generated reference
`devices/dp83843/registers.md`); ANAR, ANLPAR, ANNPTR, PHYIDR1 and PHYIDR2, PHYSTS, MIPSCR, MIPGSR, DCR, FCSCR and RECR are described only in the sections below and have no register entry. The DP83840A register map is summarised in
[DP83840A on the Origin 200](#dp83840a-on-the-origin-200); this repository has no machine-readable
register file for it.

Also searched as: DP83840, DP83840A, DP83843, DP83843BVJE, PHYTER, `nsphy`, `nsphyter`, "ethernet PHY",
"MII transceiver", "10/100 transceiver".

Each fact carries one of the labels used across this repository. **Established** means
the datasheet or a public driver states it, with the citation. **Inferred** means a reasoned
reading of established facts or of a public driver. A printed line from a published boot log of real hardware, cited by its source, is also established. **Unknown** means not settled, with the route that
would settle it.

## Sources

- **DP83843 datasheet, revision B** (TI publication SNLS021B), cited as `DP83843 revision B datasheet, PDF p. N
  (printed p. M)`. The chip page for the IOC3 already cites this document for the reserved
  register ranges. The page numbers were re-read against the PDF: the PDF page is the printed page plus one
  (register map Table 5 on PDF p. 46, BMCR Table 6 on pp. 47 to 48, BMSR Table 7 on pp. 48 to 49, ANER Table 12 on
  p. 53, LBR Table 21 on pp. 59 to 61, 10BTSCR Table 22 on p. 61, loopback prose in section 3.10 on p. 34).
- **DP83840A datasheet, version A** (National Semiconductor, literature number SNLS006A), held in the
  Library (`misc/theretroweb.com_chip_documentation_dp83840avce-67a4e1341449e807271366.pdf`), cited by
  section and printed page. Its register map is section 4.0 (printed p. 42) and the reset rules are
  section 3.10.3 and the timing table in section 8.9.
- **OpenBSD sgi mailing list, "Origin 300 with NUMA link"**, Maurice Janssen, 2014-02-12.
  The post quotes a boot log from a real Origin 300. The same post is already a source for
  the [IOC3 page](../ioc3/README.md), which carries the Origin 300 supplement.
- **OpenBSD MII device table** (`sys/dev/mii/miidevs`), for the model numbers of the National
  Semiconductor PHYs. Re-read at the OpenBSD pin `7011342f6a72`: `DP83840` is model 0, `DP83843` model 1 and `DP83815` model 2 under the National Semiconductor OUI
  (`miidevs`, lines 274 to 276). The facts that depend on them stay inferred.

## Identity and placement

- **The Origin 300 IO-8 transceiver is a DP83843 at MII address 1.** Observed: the boot log
  quoted in the mailing-list post shows `iec0` attached under the IOC3 and the transceiver
  answering at `phy 1`, with the line `nsphyter0 at iec0 phy 1: DP83843 10/100 PHY, rev. 0`.
  The OpenBSD driver name `nsphyter` belongs to the DP83843 part, not to the DP83840A.
- **The identity registers read as PHYIDR1 `0x2000`, PHYIDR2 `0x5C10` on the DP83843 at
  revision 0.** Inferred. PHYIDR1 is the OUI's upper bits and is the same for both parts. In
  PHYIDR2 the model field is bits 9 to 4, and the DP83843 model is 1 where the DP83840 is 0,
  so the same OUI decodes to `0x5C10` for the DP83843 and to `0x5C0x` for the DP83840 family.
  This relies on the OpenBSD model constants (re-read, see Sources) and on the datasheet's PHYIDR2 layout, so the value is the arithmetic of those two.
- **The IRIX probe accepts this identity.** `ef_phyprobe`, described in the
  [IOC3 page](../ioc3/README.md), accepts the two values `0x20005c0` and `0x20005c1`, which are PHYIDR1 followed by PHYIDR2
  with its revision nibble dropped. Those are the model-0 and model-1 identities, so the probe takes the
  DP83843 as well as the DP83840 family. Established: the accept list comes from the IOC3 page's
  reading of the probe, and the mapping of its values onto model numbers is inferred.
- **Which part the page describes.** The source is the DP83843BVJE datasheet (TI SNLS021B), which identifies PHY model 1 and
  revision field 0 (established). It does not say which package or silicon a given board carries, so revision 0 is a property of
  the part's identification, not a measurement of any board's package. The Fuel base I/O board uses the same PHYTER as the
  Origin 300 IO-8 (established: the Fuel base I/O firmware reads out all 32 registers, see the IOC3 page).
- **The Origin 200 DP83840A** answers at MII address 31 and reads as revision 1; see
  [DP83840A on the Origin 200](#dp83840a-on-the-origin-200).

## Autonegotiation restart

The DP83843 datasheet describes the restart in these terms. Each is established unless noted.

- BMCR bit 9 (restart autonegotiation) is read and written, and self-clears (PDF p. 48,
  printed p. 47). It reads one until the PHY initiates autonegotiation, then clears.
- A restart suppresses link pulses until a break-link timer of about 1.5 seconds expires
  (PDF p. 31, printed p. 30). A renegotiation request halts transmit data and link pulses for
  that interval.
- Completing negotiation takes roughly 2 to 3 seconds as a general estimate (PDF p. 31). The
  datasheet does not say whether that estimate includes the break-link interval.
- Software clearing bit 9 after the request does not cancel negotiation (Table 6).

**Unknown:**
- When bit 9 clears relative to the break-link interval. The datasheet allows it to clear when
  the request is accepted, or to hold through the break-link interval and clear when link pulses
  start. Route: read BMCR and BMSR before the restart, immediately after it, near 5 ms after it,
  across break-link expiry, and after negotiation completes, on a DP83843 of the board's revision,
  with the partner, cable and timestamps recorded.
- Whether disabling autonegotiation while a restart is pending cancels the break-link interval,
  and when a forced link becomes valid. Route: the same capture, with autonegotiation disabled at
  two points, once during break-link and once after negotiation starts.

## Forced mode and link status

- With BMCR bit 12 (autonegotiation enable) clear, bit 13 selects the forced speed and bit 8
  the forced duplex (PDF pp. 47 to 48, printed pp. 46 to 47, Table 6).
- BMSR bit 5 (autonegotiation complete) and bit 2 (link status) report different conditions.
  A forced link can be valid without a completed autonegotiation (PDF pp. 48 to 49, printed
  pp. 47 to 48, Table 7).
- BMSR bit 2 latches a link loss low until software reads the register (PDF p. 49, printed p. 48).
- The link-validity criteria are left to the implementation (PDF p. 49).
- **Unknown:** the settling time of the link after a forced-mode write, and the bit 5 readback
  after autonegotiation is disabled during a pending restart. No public page gives either.

## Loopback

- Setting BMCR bit 14 (loopback) sets LBR bits 5 (Twister loopback) and 4 (10 Mb/s ENDEC
  loopback) automatically (PDF p. 34, printed p. 33, and Table 21, PDF p. 60, printed p. 59).
- Writing either value to BMCR bit 14 returns the LBR 100 Mb/s data-path field, bits 9 to 7,
  to normal operation (PDF p. 34).
- **Unknown:** whether LBR bits 5 and 4 stay set after BMCR loopback is written back to zero.
  The datasheet does not give their readback then. Route: an LBR readback on a physical part
  after a loopback write of one and then of zero.
- **Unknown:** whether BMCR loopback cancels a pending restart request. The datasheet does not
  say. Route: write BMCR restart, then BMCR loopback within the break-link interval, and read BMCR and
  BMSR across the next 4 seconds on a physical part.
- **Conflict:** the loopback prose (section 3.10, PDF p. 34) names a Dig_Loop bit 6 of LBR that a BMCR loopback
  write clears. Table 21 (PDF p. 60) marks bit 6 reserved, read only, reads as 0. Both are in the same datasheet
  revision and neither is settled, so bit 6 has no field in `devices/dp83843/registers.toml`.
  **Unknown:** whether bit 6 stores a write. Route: write `0x0040` to LBR on a physical part and read it back.
- LBR bits 9 to 7 (100_DP_CTL) select 0 normal, 1 CorePhy loopback, 3 normal fibre; the other values are reserved. They reset
  to 3 when the FXEN strap is true and 0 otherwise (Table 21, PDF p. 60; section 3.10, PDF p. 34; established).

## Register 8 and the other reserved addresses

Register `0x08` (the IEEE link-partner next-page register, ANLPNPR) does not exist on this part: the datasheet's register map
(Table 5, PDF p. 46) lists `08h` to `0Fh` and `1Ah` to `1Fh` as reserved, and the link partner's next-page contents are read from
register 5 (ANLPAR) once next-page exchange is in use (Table 11, PDF pp. 50 to 52; established). The datasheet states no read value
for the reserved addresses; zero is inferred from the way every reserved bit inside a defined register reads as zero (**unknown**
for the addresses themselves, settled by one read of register 8 on a physical part). The Fuel base I/O firmware's read-out of all
32 registers is on the [IOC3 page](../ioc3/README.md).

## Isolate and power down

- BMCR bit 10 (isolate) cuts the part off from the MII data inputs and outputs, but serial
  management still answers and the TD outputs keep sending idles or link pulses (PDF p. 34,
  printed p. 33, section 3.9; Table 6, PDF p. 48, printed p. 47). Link signalling therefore
  continues while isolate is set.
- Isolate resets to one only when the PHY address latches `00000`, and otherwise to zero. After
  reset only software changes it (PDF p. 48, printed p. 47; section 2.4.2 on PHYAD). The board's
  part answers at address 1 in the boot log quoted above, so the rule gives zero there. That
  reading is inferred from the observed address, not read from a board's strap pins.
- BMCR bit 11 (power down) stops the part transmitting or receiving on an active network and
  disables Wake-on-LAN and receive reaction (PDF p. 47, printed p. 46, Table 6).
- **Unknown:** what a restart request does while power down is set. The datasheet does not
  define whether bit 9 reads back one, or whether negotiation completes, in that state. Route: a
  BMSR and BMCR readback on a physical part after a restart with power down set.

## Registers 16h to 19h, strap bits and the mode readback

Fields, access and reset values of the four registers are in `registers.toml`; this section holds what does not fit a
field.

- **PCSR (16h).** Table 20 (PDF pp. 57 to 59, printed pp. 56 to 58; established). All bits are read-write except
  CIM_STATUS (bit 4, read only) and FEFI_EN (bit 14), which reads zero and ignores writes while BMCR bit 12 is set
  and reads one and ignores writes while PHYCTRL bit 5 (FX_EN) is set. The datasheet does not say which rule wins when both are set, and fibre mode needs autonegotiation off. **Unknown:** the bit 14 readback with both set. Route: a PCSR read on a physical part with FX_EN and autonegotiation both set. Bits 14 and 5 are the strap-latched bits;
  CIM_DIS (bit 5) latches the complement of the THIN/REPEATER strap. For a node strap the register resets to
  `0x0020` (inferred: this board's strap is not held). The register holds descrambler, transmit-test and
  error-code controls for the 100 Mb/s path; a driver that only does MII management never touches it.
- **LBR (17h).** Bit 14 (BP_STRETCH, bypass of LED stretching) is the one bit above the bypass range; bits 13 to 10
  are bypass bits and bits 9 to 7 the 100 Mb/s data-path control (established, Table 21). Bit 12 is driven internally
  while PHYCTRL bit 5 is set.
- **10BTSCR (18h).** Bits 15, 14 and 13 are read only; bits 12 and 11 are the serial-mode straps; bit 9 enables
  AUI/TPI autoswitch and bit 5 selects AUI (established, Table 22, PDF pp. 61 to 62).
- **PHYCTRL (19h).** Bits 4 to 0 hold the PHY address latched from the PHYAD pins, bit 9 the repeater strap and
  bit 5 the fibre strap (established, Table 23, PDF pp. 62 to 63). A latched address of zero sets BMCR isolate;
  writing zero to the field afterwards does not. Whether the part moves to the newly written address on the MII is
  inferred from the field being read-write (the datasheet states no effect); a read of 19h on the board would settle
  it.
- LBR bits 13 to 7, 10BTSCR bits 12 and 11, PHYCTRL bits 9 and 5 and PCSR bits 14 and 5 are the strap-latched bits
  (established). The board's straps are not verified, so their reset values on the Origin 300 are unknown.
- **What the part does with them set.** The datasheet defines each as a mode change and never says the link goes
  down: 4B5B or scrambler bypass moves symbols or unscrambled data to the MII; the serial bits select 10 Mb/s serial
  MII (not supported at 100 Mb/s); repeater makes CRS follow receive activity only; fibre mode needs autonegotiation
  off; AUI selection and autoswitch choose the AUI port (all established). What BMSR link status reads in those modes
  is not stated: unknown; a read of BMSR and PHYSTS on a part with each strap set would settle it. The QEMU model
  reports the link down whenever any of the bypass, serial, autoswitch, AUI, repeater or fibre bits is set, because it
  models none of those modes. That is inferred, not part behaviour. No Origin software is known to set any of
  them.
- 10BTSCR bit 7 reads one in full-duplex or repeater mode (established, Table 22).

## Reset values

- BMCR has no single reset value: Table 6 (PDF pp. 47 to 48, printed pp. 46 to 47) gives a per-bit default (established). Bits 15, 14, 11, 9, 7 and 6:0 reset to zero; bit 10 (isolate) resets to one when the PHY address latches `00000` and to zero otherwise; bits 13 (speed), 12 (autonegotiation enable) and 8 (duplex) are strap-set. Section 3.1.2 (PDF p. 29) says the AN0 and AN1 pins do not affect BMCR, which conflicts with the table's text; the datasheet does not reconcile them, so the strap-set bits are unknown here (route: a BMCR read on the board before any write).
- BMSR resets to `0x7849` with no link and no completed negotiation (established, PDF pp. 48
  to 49). That value has bit 6, preamble suppression, set.
- ANER resets to `0x0004` (established, PDF p. 53, printed p. 52). Bit 2, next-page capability,
  is permanently one.
- LBR and 10BTSCR reset to zero in the nominal table for copper, nibble-mode straps (established
  for the table; the strap-dependent bits above are not covered by that reading).
- ANNPTR (register 7) resets to `0x2001` on the DP83843BVJE, not the `0x2801` its register table gives.
  The table's default has MP (bit 13) one, TOG_TX (bit 11) one and CODE one; the part's User Information
  entry 7.6 says the toggle bit initialises to zero whatever ANAR bit 11 holds (established, DP83843
  revision B datasheet, Table 13 on PDF p. 54 and section 7.6 on PDF p. 44, printed pp. 53 and 43).
  The combination of the two into `0x2001` is inferred.
- ANAR (`04h`) resets from the AN0 and AN1 straps (Table 3, printed p. 29, PDF p. 30). Both at mid level gives
  `0x01e1`, all four modes advertised; both low gives `0x0061`, and the other pairs give other values. The
  board's AN pin levels are unknown, so the ANAR reset is unknown here.
- PHYIDR1 and PHYIDR2 are fixed identity values, not reset-dependent; see Identity and placement.

## DP83840A on the Origin 200

- **Placement.** Observed: 31 published Origin 200 boot captures all print
  `nsphy0 at iec0 phy 31: DP83840 10/100 PHY, rev. 1`, and the nine with a second controller print
  `nsphy1 at iec1 phy 31`. The part answers at MII address 31, not 1 (OpenBSD attach lines, kept in the
  Origami boot-log archive `dmesgd-ip27`).
- **Identity.** The datasheet's PHYIDR1 default is `0x2000` (OUI `080017h`) and PHYIDR2 is OUI bits 19 to 24
  in bits 15 to 10, model 0 in bits 9 to 4 and a revision field in bits 3 to 0 whose default is 1
  (established, DP83840A datasheet, sections 4.4 and 4.5). That is `0x5C01`, matching the model and revision
  OpenBSD prints. The silicon revision register (16h) defaults to `0001h` (section 4.12).
- **Register map** (established, DP83840A datasheet section 4.0, printed p. 42): `00h` BMCR, `01h` BMSR,
  `02h` and `03h` PHYIDR1 and PHYIDR2, `04h` ANAR, `05h` ANLPAR, `06h` ANER, `07h` to `0Fh` reserved,
  `12h` DCR, `13h` FCSCR, `14h` reserved (the datasheet says not to read or write it), `15h` RECR, `16h` SRR,
  `17h` PCR, `18h` LBREMR, `19h` PAR, `1Bh` 10BTSR, `1Ch` 10BTCR; `10h`, `11h`, `1Ah` and `1Dh` to `1Fh`
  are reserved. The DP83843 moves these: its `17h` is the loopback and bypass register and `18h` the 10BASE-T
  status and control register, where the DP83840A has the PCS configuration at `17h` and the loopback, bypass
  and receiver-error mask at `18h`. A driver that sets bits in `17h` or `18h` therefore means different things on
  the two boards. The DP83843 also has PHYSTS, MIPSCR and MIPGSR at `10h` to `12h`, where the DP83840A reserves `10h` and `11h` and has DCR at `12h`, and a PCS register at `16h` and a PHY control register at `19h`, where the DP83840A has SRR and PAR.
- **Reset.** The hardware reset needs a positive pulse, the internal reset takes 500 microseconds (T1,
  section 8.9), and the first serial transaction must wait at least 500 microseconds after reset (T3).
  A software reset by BMCR bit 15 returns every register to its default, re-latches the strap pins and reads
  one until done; the datasheet says to start it no sooner than 500 microseconds after power-up or the end of
  hardware reset and to wait another 500 microseconds before the next serial access (established, sections
  3.10.3, 4.2 and 8.9).
- **Strap pins.** The scrambler bypass, 4B5B bypass and several other pins latch into LBREMR bits 12 to 14,
  PCR and PAR at reset (established, DP83840A datasheet pin descriptions), so those reset values depend on the
  Origin 200 board's straps, which this repository does not hold. LBREMR bit 10 is reserved but also pin-latched (pin 49), and
  PAR bit 11 latches pin 47 (sections 4.14 and 4.15, printed pp. 52 to 54).
- **Reset values of the other registers** (established, DP83840A datasheet sections 4.2 to 4.6 and 4.17, printed pp. 43 to 47 and 56). BMCR
  bits 13 (speed), 12 (autonegotiation enable) and 8 (duplex) default to one and the rest to zero, except isolate, which is one only
  when the PHY address latches `00000`; the AN0 and AN1 pins also act on bits 12 and 13. With the nominal pins that is `0x3100`.
  BMSR resets to `0x7849`: the four 10 and 100 Mb/s abilities (bits 14 to 11), preamble suppression (bit 6), autonegotiation ability (bit 3) and extended
  capability (bit 0) are permanently one, link and completion are zero. ANAR resets to `0x01e1` (100BASE-TX full and half duplex, 10BASE-T full and half duplex, selector 00001),
  ANER resets to `0x0000` (section 4.8, printed p. 49), PHYIDR1 `0x2000` and PHYIDR2 `0x5C01`. 10BTCR (`1Ch`) resets to `0x80b9`, taking its undefined (X) bits as zero. The sums are inferred arithmetic on the established per-bit defaults.
- **PAR (`19h`)** (section 4.15, printed pp. 54 to 55; established). Bits 4 to 0 are the PHY address latched from the PHYAD pins and are read-write; bit 11 (DIS_CRS_JAB) latches pin 47;
  bit 8 (FEFI_EN) is read-write; bit 10 (autonegotiation status), bit 7 (duplex), bit 6 (speed, one for 10 Mb/s) and bit 5 (carrier integrity status) are read only. Bits 15 to 12 and 9 are reserved.
  So the register reports operating speed and duplex only through bits 7 and 6, and those are valid only with link or a completed negotiation.
- **Unknown: what the Origin 200 PROM's power-on transceiver test compares.** The QEMU manual page says it checks BMCR, `17h` and `1Ch` against the datasheet
  defaults, reads BMSR, ANLPAR and ANER before writing BMCR, and expects a BMSR of `0x7809` under a mask; the datasheet default is `0x7849`. No Origin 200 PROM reading is held in
  this repository. Route: read the IP27 base I/O PROM's transceiver diagnostic and record its expected values and masks.

- **Static defaults of registers `17h` and `18h`.** Established for each bit (DP83840A datasheet sections 4.13 and 4.14, printed pp. 50 to 53). In the PCS configuration register `17h` the non-strap bits that reset to one are NRZI_EN (bit 15) and F_LINK_100 (bit 6); every other writable bit resets to zero, except REPEATER (bit 12) and CIM_DIS (bit 5), which are latched from pin 47, and the reserved bits 10:8, 3 and 0, whose default is listed as "X". In the loopback, bypass and receiver-error mask register `18h` the non-strap bits that reset to one are BAD_SSD_EN (bit 15) and LBK_XMT_DS (bit 5); BP_4B5B, BP_SCR and BP_ALIGN (bits 14:12) are latched from pins 100, 1 and 99, and LB[1:0] (bits 9:8) show a default of `<00>`. Bit 11 (10BT_LPBK, 10BASE-T ENDEC loopback) defaults to zero and is read-write (section 4.14, printed p. 52, PDF p. 53). With every pin-latched bit taken as zero and the reserved bits as zero, the registers read `0x8040` and `0x8020`. Inferred: that is the arithmetic of the table's defaults, not an observed readback.
- **The pin-latched bits do not reach `0x8040` for either repeater setting.** Inferred from the same tables: bit 12 is one in repeater mode and bit 5 (CIM_DIS) is one in node/switch operation, both from the REPEATER pin, so a repeater strap gives `0x9040` and a node strap `0x8060`. `0x8040` is neither. The real value on the Origin 200 board depends on pin 47 and on the three bypass pins, whose levels this repository does not hold (see "Strap pins" above). Would be settled by an Origin 200 capture of registers `17h` and `18h` after reset, or the board schematic.

## Interrupts

- **DP83843:** registers `11h` (MIPSCR, INTEN bit 1 and the test-interrupt bit 0) and `12h` (MIPGSR, MINT bit
  15) implement the MII interrupt. Sources are link change, jabber, remote fault, autonegotiation complete and
  any counter reaching half full. MINT clears on read, and a read clears PHYSTS bit 8 as well (established,
  DP83843 revision B datasheet, Tables 14 to 16, PDF pp. 55 to 56, and the paragraph above Table 15).
- **DP83840A:** the register map in section 4.0 has no interrupt control or status register. The part signals
  through its status bits and LEDs only (inferred from the map).
- **Board use.** The IO-8 and Origin 200 PROMs and the IRIX base I/O driver read the PHY by polling the
  management port; this repository records no use of the PHY interrupt output. Unknown whether the interrupt pin
  is wired on either board; would be settled by the board schematic or a PROM trace that writes MIPSCR.

## DMA and descriptor formats

Not applicable: the part has no bus-master or descriptor interface. Its data path is the MII, and it is
configured only through the serial management port.

## Byte order

Not applicable: management accesses are 16-bit words shifted serially, and the part has no memory-mapped
view. The IOC3's byte rules for its MII data register are on the [IOC3 page](../ioc3/README.md).

## Error behaviour

- The DP83843 counts false carrier events (FCSCR, `14h`) and receive errors (RECR, `15h`) in 16-bit counters
  that roll over at `FFFFh`, clear on read and are readable and writable, and counts isolate events (each carrier integrity transition to link unstable) in DCR
  (`13h`) (established, DP83843 revision B datasheet, Tables 17 to 19, PDF p. 57). The counters are
  the clause 30 attributes the datasheet names.
- PHYSTS (`10h`, Table 14, PDF pp. 55 to 56; established) also reports link (bit 0), speed (bit 1, one for 10 Mb/s) and duplex (bit 2, one for full), valid only with a valid link
  and, with autonegotiation enabled, a completed negotiation; loopback status (bit 3, one while BMCR loopback is on); reset in progress (bit 4); autonegotiation complete (bit 5);
  autonegotiation enabled (bit 9, strap, read only); and device ready (bit 11, one when the part is ready to transmit). The datasheet gives no timing for bit 11:
  **unknown**, settled by reading PHYSTS across reset and link-up on a physical part.
- PHYSTS carries latched receive-error, false-carrier, carrier-integrity and page-received flags that clear
  on the read of the matching counter register or ANER, and a remote-fault bit that clears on a BMSR read or
  reset (established, Table 14, PDF pp. 55 to 56).
- The DP83840A has DCR, FCSCR and RECR at `12h`, `13h` and `15h` (established, DP83840A datasheet section
  4.0).

## Algorithms

Autonegotiation resolves the common abilities in the fixed order 100BASE-TX full duplex, 100BASE-TX half
duplex, 10BASE-T full duplex, 10BASE-T half duplex (established, DP83843 revision B datasheet, printed p. 29, PDF p. 30, Auto-Negotiation Priority Resolution). Nothing else on the part is a computation the host depends on.

## Revision differences

- The two parts differ in model number (0 and 1) and in the register map above. The DP83843BVJE's own
  reset readback differs from its table for ANNPTR (see Reset values).
- DP83840A revision 1 is the only revision seen on Origin 200 (31 captures, established). The silicon revision
  register defaults to 1 on the datasheet's part.
- DP83843 revision 0 is the only revision seen on Origin 300 (one capture, established). Revisions beyond it are
  unknown.

## Errata and driver workarounds

DP83843BVJE User Information (revision B datasheet section 7, printed pp. 42 to 44; established, vendor
published):
- 7.1: the link LED does not light in forced 100 Mb/s good-link mode unless the descrambler is in sync or
  bypassed. Data still transmits.
- 7.2: forcing 10 Mb/s while the partner sends 100BASE-TX idles can read as a valid link (BMSR bit 2). The
  workaround is to autonegotiate and advertise only 10BASE-T.
- 7.3: repeater use with a coaxial interface, and 10 Mb/s serial or nibble repeaters, are not supported.
- 7.6: the next-page toggle bit initialises to zero. Do not set ANAR bit 11 when a next-page exchange will
  follow, or negotiation never completes.
- 7.7: the burst spacing from the base page to the first next page can reach 28 ms against the 22.3 ms limit
  in IEEE 802.3 clause 28. The datasheet says it causes no functional problem.
- 7.8: after both ends exchange 100 Mb/s abilities, a partner that then sends no idles leaves the part sending
  100 Mb/s idles. The recovery is to force 10 Mb/s or restart negotiation with reduced abilities.
- 7.10: a particular invalid receive pattern can leave the receiver stuck until link is broken. No workaround.
- 7.4 and 7.5 are board design items (BGREF and TWREF resistor values and magnetics).
No Origin software is known to apply any of these. Unknown whether the Origin 300 firmware or IRIX touch ANAR
bit 11, which would settle whether 7.6 affects them.

## Board wiring

- The PHY sits behind the IOC3's MII management port and is reached by MII address: 31 on the Origin 200
  base I/O board and 1 on the Origin 300 IO-8 board (established, boot captures above). The Origin 300 PROM's
  MII helpers use the single fixed address 1 (established, from the PROM readings summarised on the
  [IOC3 page](../ioc3/README.md)).
- The IO-8 external PHY reset is a GPIO line of the IOC3, pin 5, driven by the IRIX `ef_phyunreset`; the
  [IOC3 page](../ioc3/README.md) holds the sequence (established; that the line is the PHY reset is
  inferred there). Which board nets the DP83843
  straps (PHY address, bypass, repeater) are tied to is not held here; would be settled by the IO-8 schematic.
  Unknown: whether the pin 5 line is the PHY's reset input and its polarity at the part (inferred only from the driver's
  `ef_phyunreset` name); would be settled by the IO-8 schematic or a capture of the pin and the PHY reset input on a matching
  IO-8 board and PHY revision.
- The Fuel base I/O firmware's PHY register expectations are on the IOC3 page.

## Software expectations

IRIX probes the PHY by identity through `ef_phyprobe` (see the IOC3 page), and OpenBSD's `nsphy` and `nsphyter`
drivers attach by the same model numbers. The `nsphy` driver (DP83840A) also read-modifies-writes register `17h` on every media change, setting the
carrier integrity monitor disable bit among others (`sys/dev/mii/nsphy.c`, `MII_MEDIACHG`, openbsd-sgi
`2df91d80c104`). The `nsphyter` driver (DP83843) reads PHYSTS (`10h`) for speed and duplex once negotiation
completes and never writes `17h` (`sys/dev/mii/nsphyter.c`, same revision). Both are established as driver
behaviour; neither is a hardware spec for the registers beyond them.

## Firmware diagnostics on the Origin 300 and Fuel base I/O

What the base I/O PROM expects of the PHY. Every item is established: the PROM's own tables and code, not a measurement of a part.

- **Address.** The IP35 base I/O PROM 6.210 MII helpers never vary the address field. The read helper (`0xc0000000130679e4`) ORs the fixed word `0x420` into the IOC3 MII management register and the write helper (`0xc0000000130676f0`) ORs `0x20`; these decode as read or write, PHY address 1, register 0. Address 1 is the only address the firmware asks for, which agrees with the observed `phy 1` above. OpenBSD and IRIX instead scan all 32 addresses and take the first that answers, so neither forces 31 or 1.
- **Identity checks.** The PROM's `enet_phy_reg` power-on diagnostic compares PHYIDR2 and the silicon revision register against tables for the transceivers it calls "IO7" and only warns on a mismatch; it does not fail the test. A DP83840A identity (`0x5c01`) or a silicon revision register of zero reads as unsupported to it: IP35 PROM 6.210 prints `PHY Silicon Revision Register value 0x0000 is not supported for IO7 by this diag!` (established; printed on boots of the QEMU model, in the Origami boot-log archive). The identity it is calibrated for is the DP83843's `0x5c10`, revision field 0 (inferred: the warning text names the rejected values, and the real board's OpenBSD capture prints revision 0). The silicon revision register is `16h` on the DP83840A (`0001h`, section 4.12), and that the check reads `16h` is inferred from that name. On the DP83843 `16h` is PCSR, which resets to `0x0020`; whether the check accepts that value is unknown. Route: the PROM's `enet_phy_reg` value table, or a boot log from a DP83843 board that shows the warning or its absence. PHYIDR1 is `0x2000` on both parts.
- **Reset values it checks.** For the Fuel base I/O board it expects register `0x17` (LBR) to read zero and register `0x18` (10BTSCR) to read zero under mask `0xc77f`. The mask leaves out 10BTSCR bits 13 to 11 (the AUI/TPI status and the two serial-mode straps) and bit 7 (the full-duplex or repeater mode readback). Whether the board's straps give those values is not verified; the datasheet's nominal copper, nibble-mode table gives them.
- **Loopback test.** The `enet_tw_loop` diagnostic writes BMCR `0x2100` (autonegotiation off, 100 Mb/s, full duplex, no BMCR loopback bit) and then ORs `0x20` into register `0x17`. On the DP83843 that is `LBR_TW_LBEN` (Twister loopback enable, bit 5; OpenBSD `nsphyterreg.h` names register `0x17` `MII_NSPHYTER_LBR`, "loopback and bypass"), so the test's frames loop back inside the PHY. On the DP83840A, register `0x17` is the PCS configuration register and bit 5 is the carrier integrity monitor disable, which OpenBSD's `nsphy` sets on every media change, so the same write selects no loopback there. Register `0x18` is the DP83840A's loopback-select storage and the DP83843's 10BTSCR, plain storage with no loopback function. Neither OpenBSD driver ever writes LBR; only this diagnostic does, so the DP83843 loopback selection has no OS-driver corroboration.
- **Autonegotiation restart readback.** The Fuel `io8bt` diagnostic writes BMCR `0x7300` (loopback, 100 Mb/s, autonegotiation enable, restart, full duplex), delays 5 ms and compares the whole readback with `0x7300`. It therefore expects restart bit 9 still set 5 ms after the write with loopback selected. The part's datasheet does not say whether bit 9 holds that long (see Autonegotiation restart); the board revision of the part the diagnostic was captured against is not recorded.

## Bring-up sequence

Software reset by BMCR bit 15, a wait of at least 500 microseconds, then autonegotiation by BMCR bits 12 and 9,
reading BMSR bit 5 and bit 2 for completion and link (established, datasheets for both parts; DP83840A
section 3.10.3 and DP83843 section 5.3, printed p. 37). On the parts the link comes up when a partner answers; with no cable it stays
down, and reading BMSR starts nothing (the datasheet gives a status read only the latched-low link clear, and the
remote-fault clear, BMSR bit 4, Table 7). The Origin 200 power-on diagnostic reads the status registers before it writes
BMCR and expects the no-link state (established, from the Origin 200 power-on diagnostic).

The QEMU model has no cable, so it invents link in two ways the parts do not have: a BMSR read with
autonegotiation enabled starts a 2 second timer after which link reads up, and a BMCR write that neither isolates nor
restarts negotiation brings link up at once. Both are approximations that keep the diagnostic's no-link read and still
let a Linux driver see a link; they are not part behaviour. On the DP83843 a restart request instead runs the timed
break-link and negotiation sequence in Autonegotiation restart.

## Timing and ordering

The DP83843's software reset takes about 5 microseconds, and section 5.3 (printed p. 37, PDF p. 38) asks
drivers to wait 500 microseconds before the next serial access. Its BMCR table (Table 6, printed p. 46, PDF p. 47)
says the reset bit reads one for about 1.2 ms and that reset finishes once negotiation has begun or forced mode
is entered. **Unknown:** which of the two governs the bit 15 readback. Route: read BMCR bit 15 on a physical
DP83843 at 0, 500 microseconds and 1.2 ms after a reset write.

The reset waits above, the 1.5 second break-link interval after a restart and the 2 to 3 second negotiation
estimate in Autonegotiation restart are the only timings. The datasheets do not state a total from reset to a
usable link beyond them.

## Not on this page

- Bit-level DP83840A register definitions beyond the map and reset rules above; the datasheet holds them.
- Anything read from the IO-8 boot firmware's own register accesses. Those are the IOC3 page's
  business, and the IOC3 page grades them separately.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [DP83840A on the Origin 200](#dp83840a-on-the-origin-200) and [registers.md](registers.md) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts) |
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

Last read at 31e299e75343 on 2026-12-24: 10 gaps fixed, 4 hardware-only, 26 model approximations listed below.

- DP83843 BMCR resets to `0x3100` (copper, node, autonegotiation on at 100 Mb/s full duplex); the strap-set bits depend on the AN0/AN1 pins. Partial: the board's BMCR strap-set bits 13, 12 and 8 (route: BMCR read before any write).
- DP83843 ANAR resets to `0x01e1`, the both-mid strap row. Partial: the board's AN0 and AN1 levels.
- DP83843 LBR, 10BTSCR, PHYCTRL and PHYSTS (`0x0200`) resets use a copper node profile with nibble-mode serial straps. Partial: the board's strap-latched bits (route: schematic, or a capture of registers `10h` and `17h` to `19h` after reset).
- Reserved addresses `08h` to `0fh`, `1ah` to `1fh` and `1ch` read zero and drop writes. Partial: whether reserved addresses read zero (route: one read of register `08h` on a physical part).
- DP83840A DCR, FCSCR, RECR, SRR and 10BTSR (`12h`, `13h`, `15h`, `16h`, `1bh`) are not modelled and read zero.
- DP83840A `17h` and `18h` are plain storage, reset to `0x8040` and `0x8020` with pin-latched bits as zero, and BMCR and ANAR assume nominal AN pins. Partial: pins 47, 100, 1 and 99 and the AN pin levels (route: Origin 200 capture of `17h` and `18h` after reset, or the board schematic).
- DP83840A register `19h` reads only the address; the speed, duplex and autonegotiation status bits (PAR bits 10, 7, 6 and 5) read zero.
- DP83840A link comes up after a 2 second virtual timer started by the first BMSR read, or at once on a non-isolating BMCR write; there is no cable. Partial: link settling time after a forced-mode write.
- DP83843 restart: break-link for 1.5 s with bit 9 set, bit 9 clears at its end, and negotiation completes 3.5 s after the write. Partial: when bit 9 clears relative to break-link, and whether the 2 to 3 s estimate includes break-link.
- A BMCR write that enables autonegotiation without restart completes negotiation at once. Partial: whether the datasheet's autonegotiation pages (printed pp. 29 to 31 and 46 to 48) settle this; they do not say.
- Clearing autonegotiation enable during a pending restart forces link up at once to the BMCR speed and duplex. Partial: whether disabling autonegotiation cancels break-link, and when a forced link is valid.
- The negotiated result is held until reset, restart or autonegotiation disable, and an ANAR write applies at the next negotiation. Partial: when an ANAR write takes effect (printed p. 29 gives no update point).
- Reset completes at once: BMCR bit 15 never reads one, and the part reads absent (`0xffff`, writes dropped) while held in reset. Partial: the reset duration (section 5.3 gives about 5 microseconds and a 500 microsecond wait; Table 6 gives about 1.2 ms) and the bit 15 readback.
- The IO-8 GPIO5 line holds the DP83843 in reset while low, so the reset is active low. Partial: whether pin 5 is the PHY reset input and its polarity at the part.
- A software write to the PHYCTRL address field moves the answering MII address, and reset restores the configured one. Partial: whether a software write moves the address (the page marks this inferred).
- LBR bits 5 and 4 stay set after BMCR loopback is cleared. Partial: their readback after loopback is cleared.
- LBR bit 6 drops writes. Partial: whether bit 6 stores a write (route: write `0x0040` to LBR and read it back on a physical part).
- Bypass, serial, autoswitch, AUI, repeater and fibre settings take the link down and invalidate the held result. Partial: the BMSR and PHYSTS link status in each of those modes.
- Interrupt sources are link change and autonegotiation completion only; jabber, remote fault and counter half-full never fire, and the test-interrupt bit raises the flag on every access.
- Clearing INTEN leaves a raised pending flag in place. Partial: no datasheet rule for this (MIPSCR, printed p. 55).
- DCR, FCSCR and RECR never increment, and the PHYSTS error, carrier-integrity, remote-fault and page-received bits read zero.
- PHYSTS bit 11 (device ready) is set with link up and not isolated. Partial: ready timing across reset and link-up.
- PCSR bit 14 reads zero while autonegotiation is set, even with FX_EN also set. Partial: the value with both set (the datasheet gives both rules and no precedence).
- ANAR bit 11 (reserved) reads zero and drops writes, so the next-page toggle failure in erratum 7.6 cannot occur.
- The Origin 200 PROM power-on test is modelled against the datasheet BMSR `0x7849`, not its expected `0x7809` mask. Partial: whether the PROM mask covers bit 6.
- The partner always advertises `0x01e1`, never faults and sends no next pages, so ANNPTR's toggle never changes.
