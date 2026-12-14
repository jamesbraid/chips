# Broadcom BCM5701 gigabit Ethernet controller on the IO9

Also searched as: bcm570x, BCM5700 family, Tigon3 (the "tg" or "bge" driver in IRIX), if_tg.

The BCM5701 is one part of Broadcom's Tigon3 family (BCM570x: BCM5700, BCM5701, BCM5703, BCM5704 and BCM5704S), which IRIX drives with its `tg` driver, Linux with `tg3` and OpenBSD with `bge`. It is the single-port 10/100/1000 Ethernet MAC with an integrated PHY that sits on the Origin 350, Onyx 350 and Tezro IO9 board (PCI `14e4:1645`) and as option cards in the Origin 300's head E. This page records what a driver for it needs: identity, the station-address route, the PHY, what IRIX's `tg` driver programs (reset polls, interrupt handling, byte-swap choices, coalescing), and the quirks of the B5 revision in PCI-X. The `tg` driver also accepts the BCM5704 and BCM5704S; their differences are on [the BCM5704 page](../bcm5704/README.md). The register map itself is Broadcom's programmer's guide; this page does not repeat it. Its constants are in [devices/bcm5701/registers.md](registers.md), generated from [devices/bcm5701/registers.toml](registers.toml). The dual-MAC sibling is on [the BCM5704 page](../bcm5704/README.md).

Sources, each cited where used:

- `57XX-PG105-R`, Broadcom BCM57XX Host Programmer Interface Specification, 2008-01-29 ("PG105"). Cited by section and table; its Tables 2, 61, 175 to 177, 372 and 383, the "Byte Swapping" chapter and the initialisation list are the ones read.
- The shipped IRIX 6.5.30 `if_tg.o` boot objects for the IP35 (sha256 `0dec82e929558ac27fa2a9fdc826db90f6dabd4142fa07dd8a7bc95233d92bce`), IP27 and IP30, disassembled routine by routine: attach, reset, init, interrupt, enable and disable, shutdown, coalescing, the station-address and EEPROM routines, the PHY register routines, the PCI configuration accessors and the device-id table. The reset, swap, DMA-flag and id-table logic is the same in all three objects at shifted addresses (compared for this page), so statements about the Origin 200 (IP27) and Octane (IP30) paths follow from the same code. No IRIX source for the tg kernel driver is held (the 6.5.7 tree has the Alteon Tigon driver only). Two IRIX 6.5.7 headers and the bridge driver were read for the meaning of the DMA flags the driver passes (cited as IRIX source, with the function named). The shipped `/etc/config/tgconfig.options` file names the user-settable parameters.
- Linux `drivers/net/ethernet/broadcom/tg3.c` and `tg3.h` (mainline `db2ddb87143`) and OpenBSD `sys/dev/pci/if_bge.c`, `if_bgereg.h` (`50f3b2c16c5b`).
- The captured boot listings of an Origin 350 and the existing [IO9 wiring question](../../questions/ip35-io9-pci-wiring.md).

## Short answer

| Question | Answer | Grade |
|---|---|---|
| PCI ids | vendor `0x14e4`, device `0x1645`; IRIX also requires an SGI subsystem id (vendor `0x10a9`, device `0x8010`, `0x8011` or `0x8012` for this device) | software expectation (id table in the shipped object); which of the three the IO9 carries unknown |
| Chip revision on the IO9 | chip id `0x0105` ("B5", from bits 31:16 of the config dword at `0x68`); PCI revision byte `0x15` in the OpenBSD capture | observed (capture); conflicts with PG105, see below |
| Station address route | the chip's boot code fills the first MAC address registers at BAR `+0x410` from the board's serial EEPROM after reset; IRIX reads them back and never reads the EEPROM for it | software expectation (code), consistent with PG105 Initialization step 52 and the MAC address chapter; EEPROM contents on the IO9 unknown |
| NVRAM interface | none: PG105 marks the whole NVRAM register block "not applicable to BCM5700 or BCM5701"; IRIX skips its NVRAM strap register for device `0x1645` | software expectation |
| PHY | integrated, at MII address 1; IRIX hard-codes address 1 in its MII command, PG105 gives every PHY register as `PHY_Addr = 0x1`, the OpenBSD capture shows the PHY at address 1 | observed |
| Swap configuration IRIX uses | misc host control word swap on (`0xba`), no DMA byte or word swaps in the mode word (cleared with mask `0x36` on the BCM5701; the BCM5704 parts differ, see below); the PIC DMA flags carry the byte order | software expectation for the writes; why that works is inferred |
| Buffer descriptor and frame layout | one 64-bit store for each buffer address (high half at offset 0); no separate frame-data swap; the driver never builds a frame header; the station address is read from `0x410`/`0x414` | software expectation, see [Descriptors, frame data and the station address](#descriptors-frame-data-and-the-station-address-in-irix) |
| What the PHY must present | MII busy bit clears, BMSR link bit, auxiliary status bits 15 and 10:8 after negotiation; MAC status bits 3 and 4 must be write-one-to-clear latches | software expectation for the driver, see [What the IRIX driver needs from the PHY](#what-the-irix-driver-needs-from-the-phy) |
| What does the DMA read/write control word (config `0x6c`) decode to as byte and word swaps? | It holds none: config `0x6c` carries the PCI read and write command codes, the read boundary and the watermarks, and the memory-read-multiple bit. IRIX writes `0x765b0480` (conventional PCI) or `0x764b0080` (PCI-X): write command 7 in bits 31:28, read command 6 in bits 27:24, memory-read-multiple `0x400000`. The data swaps are in misc host control (config `0x68`: `0xba`, word swap on, byte swap off) and the mode control word (`0x6800`, swap bits `0x36` cleared). A value near `0x76ffffff` is not what the driver writes: the low 24 bits can be replaced from a per-board record word at run time, so an all-ones decode of them as swap bits is wrong. Source of the two constants: `tg_init_card` in the IP35 `if_tg.o` (6.5.30 base set, sha256 `0dec82e9...2bce`): base `0x76400080` built at `0xab38` and `0xab40` (`0x76000080` from `0xab30` for devices other than `0x1645`), conventional PCI adds `0x1b0400` (`0xab6c` to `0xab74`) giving `0x765b0480`, PCI-X adds `0x80000` and `0x30000` (`0xb2f0` to `0xb300`) giving `0x764b0080`, an optional nonzero record word at softc `+1944` replaces the low 24 bits (`0xab78` to `0xab98`), and the config write at offset `0x6c` is the call at `0xabb8` | software expectation (the two constants and the clears); the record word's value per board unknown |
| Interrupt acknowledge | the driver claims an interrupt only if the Updated bit of the host status block is set, writes 1 to interrupt mailbox 0 (`0x204`) to mask, and writes 0 to unmask; no status tag, no PCI state read | software expectation (code) |
| Firmware mailbox at SRAM `0xb50` | written `0x4b657654` after the reset, polled up to 750 times at 1 ms for `0xb49a89ab`; the register at `0x5034` is polled alongside for boot progress codes | software expectation (code); that SRAM does not read zero after reset is not stated by PG105 |
| Coalescing IRIX programs | host coalescing mode `0x502`; with the default `coal_mode` option (adaptive) the card starts at receive 28 us and 2 frames; with fixed mode, 900 us and 130 frames receive, 4500 us and 64 frames send at the standard MTU | software expectation (code and the shipped options file) |
| Rings | standard receive ring, jumbo ring enabled only above a 1500-byte MTU, mini ring disabled, one send ring of 512 entries and one receive return ring of 2048 entries, send BDs in host memory | software expectation |
| B5 quirks | forced 32-bit DMA reads (GRC mode bit 15) in OpenBSD, and receive-buffer alignment in PCI-X; IRIX applies neither | software expectation (the public drivers apply them); whether the IO9 needs them unknown |

## Identity

PG105 Table 2 lists the BCM5701 as device `0x1645` with these revisions (PCI revision byte, chip id in config `0x68` bits 31:16, PHY core): A0 `0x08`, `0x0000`, BCM5402 C0; A2 `0x12`, `0x0002`; A3 `0x15`, `0x0003`; B5 `0x25`, `0x0105`, BCM5402 C2. Linux `tg3.h` names the same chip ids (A0 `0x0000`, B0 `0x0100`, B2 `0x0102`, B5 `0x0105`) and OpenBSD `if_bgereg.h` has them identically.

The OpenBSD boot capture of an Origin 350 prints the IO9's controller as revision `0x15` with chip id `0x105` ("BCM5701 B5"). PG105 would pair `0x15` with the A3 chip id `0x0003` and B5 with `0x25`. The two sources disagree on the PCI revision byte of a B5. Which is right is unknown. A driver should key quirks on the chip id read from config `0x68`, as IRIX does (it keeps the high half as the chip revision), and never on the PCI revision byte.

The IRIX id table (five rows in the object's data, identical in the IP27, IP30 and IP35 objects) accepts only these four-tuples of vendor, device, subsystem vendor and subsystem device: `14e4:1645` with `10a9:8010`, `10a9:8011` and `10a9:8012`; `14e4:1648` with `10a9:8013` (BCM5704C); `14e4:16a8` with `10a9:8014` (BCM5704S). A controller without an SGI subsystem pair is refused. Each row carries a flag byte that the driver copies into its per-card record: nonzero (`8012` and `8014`) means a fibre part and the driver brings up the fibre PHY routine; zero (`8010`, `8011`, `8013`) selects the copper routine. So SGI's own tg card is a BCM5701 in three variants (two copper, one fibre) or a BCM5704C (copper) or BCM5704S (fibre); software expectation from the table. The only captured controller is the IO9's B5 above; which row an IO9, Origin 200 or Octane card carries is unknown (the subsystem dword was not captured). Three further flag bytes in each row are read only by the copper PHY routine and were not decoded. The subsystem pair on the IO9 is not recorded in any capture held. The model reports revision `0x00`, which no driver here rejects.

## PCI-X and the bus

The part has PCI 2.2 and PCI-X 1.0 interfaces and a 64-bit data path. PCI state (config `0x70`) bit 2 clear means PCI-X (PG105 Table 177, `tg3` and IRIX agree; PG105's Table 61 states the opposite condition for its two DMA control values, so its labels there are suspect). `tg3` refuses a 5700-to-5704 part with no PCI-X capability even on a conventional bus, so a model must present one. IRIX reads the state dword and branches on bit 2 to choose the DMA control word (below). Which mode each IO9 head runs is open.

## Station address and EEPROM

The board has a serial EEPROM that holds the firmware boot code, MAC address, VPD and PXE code; the chip reads it after reset (PG105, device overview). PG105 says the MAC address registers at `0x410` onward "are usually initialized with a default MAC address extracted from the NIC's NVRAM when it is first powered up", and that software may overwrite them.

IRIX does exactly that read. After reset it writes `0x4b657654` to the NIC SRAM firmware mailbox at `0xb50` and waits up to 750 ms for the boot code to leave its complement, `0xb49a89ab`, there (the polls are in [the bring-up section](#bring-up-polls-and-timeouts)). It then reads the eight bytes at BAR `+0x410` and `+0x414`, optionally masks them against two override words in its record, and uses the last six bytes. It writes the address into all four slots (`0x410` to `0x42c`) and seeds the transmit backoff register `0x438` with the sum of the six bytes. IRIX never reads the SRAM address mailbox at `0xc14` and never uses the EEPROM or NVRAM interface for the address. Its EEPROM read routine runs only from the driver's ioctl entry point. That routine picks the NVRAM interface (`0x7000` command, `0x7010` data, arbitration at `0x7020`, done bit polled 1000 times at 10 us) when the NVRAM strap byte it read at attach (`0x7014`, read for every part except the 5701) says the part has flash or a buffered EEPROM, and the serial EEPROM registers (`0x6838` address, `0x683c` data, done bit 30 polled up to 20000 times at 1 us) otherwise. The OpenBSD capture shows the address in SGI's `08:00:69` block.

The public drivers differ from IRIX here. Linux `tg3` reads the address from NIC SRAM `0x0c14` (high half `0x484b` marks it valid) and `0x0c18`, then from NVRAM at offset `0x7c` (`0xcc` for the second MAC of a BCM5704, `0x10` for a BCM5906), then from the registers at `0x410`. Its NVRAM read uses the NVRAM interface when the part has one flagged, and the serial EEPROM registers (`0x6838`, `0x683c`, 1000 tries at 1 ms) for the 5700 and 5701. OpenBSD `bge` does the same chain: SRAM `0x0c14`, then the NVRAM interface only on a BCM5906, then the EEPROM through `0x6838`/`0x683c` at offset `0x7e`. The offset `0x7e` is therefore a byte offset into the board's serial EEPROM, the first of the six address bytes after a two-byte signature at `0x7c`, reached through the EEPROM address and data registers on a 5701, not through the NVRAM command interface (software expectation, `tg3_get_device_address`, `bge_get_eaddr`).

For a driver: wait for the boot-code handshake, read `0x410`/`0x414`, and fall back to a registry value if the EEPROM is blank. Whether an EEPROM is fitted on every IO9 is unknown ([IO9 page](../../platforms/sn2/io9-board.md) lists it as open); the capture and IRIX's behaviour show the Origin 350's has a valid address.
The IRIX driver reads the eight bytes at `0x0410` to `0x0417` individually. Through the Origin Bridge path they return two zero padding bytes then the six octets: `0x0410` holds zero in its upper half and the first two octets in its lower half, and `0x0414` holds the final four. The driver does not check validity: all-zero bytes register a zero address and are written into the four filter slots (software expectation).

## Descriptors, frame data and the station address in IRIX

Read from the shipped IRIX 6.5.30 IP35 `if_tg.o` (sha256 above), a 64-bit big-endian kernel object: routines `tg_fill_common_internal` (receive buffer posting), `tg_send` (transmit descriptors), `tg_get_macaddr`, `tg_open`, `tg_reset_card` and `tg_init_card`. No IRIX source for this driver is held, so every item below is read from machine code and is a software expectation only for the routines named. Broadcom's layouts are PG105 Figure 50 (receive buffer descriptor), Tables 110 and 111 (send descriptor) and the "Byte Swapping" chapter.

**Buffer address: one 64-bit store, high half at offset 0.** The driver stores each buffer address with a single doubleword store (`sd`) at descriptor offset 0, for receive and for transmit descriptors alike. It never writes two 32-bit halves. A big-endian CPU puts the upper 32 bits at offset 0x00 and the lower 32 bits at offset 0x04, so memory holds the address as a big-endian 64-bit number (PG105 Table 110). The value stored is what the interface's DMA map returns for the buffer's physical address (the driver calls the kernel's physical-address routine, then the per-interface DMA map's address routine), not the physical address itself. A model that reads the address as two 32-bit words must take the word at offset 0 as the high half and must see the same bytes the CPU stored; a pair of 32-bit stores and one 64-bit store are indistinguishable in memory but not in a model that treats the descriptor as a doubleword. Software expectation.

**Receive descriptor (32 bytes, standard ring 512 entries, jumbo ring 256).** Per PG105 Figure 50. IRIX writes: address at `0x00`; ring index as a 16-bit value at `0x08`; length as a 16-bit value at `0x0a` (the buffer size, 1646 bytes on the standard ring, less the 0 to 127 bytes skipped to align the start to 128); flags as a 16-bit value at `0x0e` (0 on the standard ring, `0x20` on the jumbo ring); and a 32-bit word at `0x1c` (the opaque area), taken from the previous low half of the address field. The type halfword at `0x0c` and the checksum, error and VLAN fields are not written when a buffer is posted. A second array, private to the driver, keeps the buffer pointer for each slot. Software expectation.

**Transmit descriptor (16 bytes, 512 entries).** Per PG105 Table 111. IRIX writes the address at `0x00`, the fragment length as a 16-bit value at `0x08`, flags as a 16-bit value at `0x0a`, and zero at `0x0c`. The VLAN halfword at `0x0e` is not written. One descriptor is used for each mbuf fragment of the frame. Software expectation.

**Swap bits for descriptors and frames.** Descriptors and frame data take separate bits in the mode control register `0x6800`: PG105 gives byte swap non-frame data bit 1, word swap non-frame data bit 2, byte swap data bit 4 and word swap data bit 5. IRIX never sets any of them for the BCM5701 (the reset routine clears `0x36`, and no other routine sets them). It does set all four, together, for the two BCM5704 device ids when the PCI state register (config `0x70`) bit 2 reads conventional PCI, and clears them in PCI-X. It never treats frames and descriptors differently. The DMA read/write control word written to config `0x6c` (values above) holds command codes, boundaries and watermarks; it has no swap fields, so it is not where a frame swap lives (software expectation, `tg3.h` `DMA_RWCTRL_*`). Software expectation for the writes.

**Names the public drivers use for these bits (software expectation).** The mode-control bits are `BYTESWAP_NONFRAME` (`0x2`), `WORDSWAP_NONFRAME` (`0x4`), `BYTESWAP_DATA` (`0x10`) and `WORDSWAP_DATA` (`0x20`); "data" governs frame payload and "nonframe" the descriptors and status block. Linux `tg3` sets `WORDSWAP_DATA | BYTESWAP_DATA | WORDSWAP_NONFRAME` on every host and adds `BYTESWAP_NONFRAME` on a big-endian host, and its comment says the on-chip processors run big-endian. The public drivers write config `0x68` as one composite (`ENDIAN_WORDSWAP | CLEAR_INTA | MASK_PCI_INTR | INDIRECT_ACCESS`, the BSD `bge` driver's init constant) with `ENDIAN_BYTESWAP` clear, so the indirect register and memory windows present a 32-bit value the right way round on a big-endian host. The BSD driver's transmit producer mailbox is `BGE_MBX_TX_HOST_PROD0_LO` at `0x0304`; the chip reports transmit progress through the TX consumer index in the DMA'd status block, not a register. Which mailbox the IRIX `tg` driver uses is not recorded here.

**What the chip does to frame data with no swap bit set.** PG105's "Byte Swapping" chapter, Tables 102 and 103, give the chip's default: it holds a frame as a big-endian doubleword with the first frame byte in the top byte lane, and a 64-bit PCI data phase carries that doubleword unchanged. On a 32-bit PCI bus the two 32-bit halves go out low half first, so the half that holds frame bytes 4 to 7 crosses the bus before the half with bytes 0 to 3. All four data transforms (neither bit, byte, word, both) permute the bytes inside each aligned 8-byte group; none of them can leave a constant 8 bytes at the end of different frames. A repeated 8-byte tail is therefore not a swap; it means the chip was given a descriptor that points at the wrong data or length. IRIX relies on the PIC passing 64-bit data with byte positions preserved (see [the PIC page](../pic/README.md)); that composition is inferred.

**The driver never builds a frame header.** `tg_send` stores only descriptors and counters; it points each descriptor at the mbuf data it was handed. The destination, source and type fields are put there by the generic Ethernet output layer using the address given to the Ethernet attach call in `tg_open`. The device MAC therefore reaches guest memory only through that address: if the interface address is all zero, no frame carries the device MAC and the MAC appears nowhere in RAM. Software expectation for `tg_send`'s stores; the output layer's behaviour is inferred.

**Station address: registers `0x410` and `0x414`, nothing else.** `tg_open` calls `tg_get_macaddr` before it attaches the interface to the Ethernet layer. That routine copies eight bytes from BAR `+0x410` (a block copy, so the access widths are whatever the kernel copy routine uses: a model should accept doubleword and byte reads there), combines them with a value word and a mask word from the driver record (`(read & ~mask) | (value & mask)`; both are zero unless the driver's configuration sets them), and uses bytes 2 to 7: the low half of the `0x410` word and all of the `0x414` word. `tg_init_card` then writes that address into all four address slots (`tg_setmacaddr`). The object has no reference to the SRAM mailbox at `0x0c14`/`0x0c18` or its `0x484b` tag (no such constant appears), to the EEPROM or NVRAM block for this purpose (the EEPROM routine is reached only from an ioctl), or to any PROM, environment or system address routine: the imported kernel routines contain none. Attach also reads the 256-byte VPD through the address and data registers at BAR `+0x50` and `+0x54` (completion flag in bit 15 of the address halfword) and parses keyword fields into a four-digit value; none of that reaches the interface address. The only SRAM word it reads at attach is the boot-code handshake at `0xb50`, and each pass of that wait also reads BAR `+0x5034`, continuing on `0xffffffff`, 1, 5, 21 or 29 and failing the reset on any other value. So a model seeds the address into `0x410`/`0x414` after every reset's boot-code handshake; seeding the mailbox alone has no effect on IRIX. Software expectation. Each PCI function of a dual-port device is a separate driver instance: it reads the address from its own function's BAR and keeps its own cached copy (a configuration step can refresh that copy, and later initialisation writes the copy into all four filter slots). The driver derives no function's address from another function or from a machine-wide value (software expectation, from a 2026-09-10 read of the IP27 6.5.30 object; carried to this page without a second reading).

## PHY

The integrated PHY (BCM5402 core: C0 on A-steppings, C2 on B5, per PG105 Table 2) answers at MII address 1 through the MI communication register at `0x44c`. IRIX's read command word is `0x28200000` or'd with the register number in bits 20:16 (start, read, PHY address 1). PG105's PHY chapters give every register as `PHY_Addr = 0x1`. The PHY identifier registers 2 and 3 read `0x0020` for the high half; PG105 lists no 5701 value for register 3 and `tg3.h` names `0x60008110`, so the low half is a software expectation. IRIX never reads registers 2 and 3 in any of its PHY routines (checked over the copper bring-up, negotiation and link-state routines). It uses the standard registers 0, 1, 4, 5 and 9 and the vendor registers `0x10`, `0x18`, `0x19`, `0x1a` and `0x1b`, so a driver need not read the identifier. IRIX turns MAC auto-polling of the PHY off (bit 4 of the MI mode register `0x454`) around each MII access and restores it, and writes `0xc0000` to the MI mode register at init.

## What the IRIX driver needs from the PHY

From `tg_init_phy`, `tg_init_copper_phy`, `tg_init_copper_link`, `tg_neg_copper_link`, `tg_link_state_up`, `tg_get_link_state`, `tg_wait_link_settled`, `tg_resolve_flow_ctrl`, `tg_link_state_changed`, `tg_watchdog` and `tg_phy_reg_rd` in the same object. Software expectation for what the driver does; the model-side consequences are software expectations.

- **MII access.** A read writes `0x28200000 | register << 16` to `0x44c` and polls bit 29 (busy) for up to 50 passes of 1 ms; it takes the low 16 bits of the register as data and does not test the fail bit (bit 28). A timeout returns error 62. The driver turns auto-polling off (`0x454` bit 4) around the access and back on afterwards.
- **No completion value is polled in `0x10`, `0x18`, `0x1a` or `0x1b`.** On every PHY (re)initialisation the driver writes MAC status `0x404` with `0x18`, writes PHY register `0x18` with 2, reads register `0x1a` twice and ignores both values (only a failed read matters), writes register `0x1b` with `0xffff` (`0xfffd` only in an interrupt-driven link mode that IRIX does not select), reads register `0x10` and writes it back with bit 1 set or cleared according to a per-interface option. No value is written back for verification, so these registers can be plain storage.
- **Negotiation.** Only when BMSR (register 1, read twice) already shows bit 2 (link), the driver writes ANAR (4) with the advertised 10/100 modes and pause bits (bits 10 and 11), GTCR (9) with the 1000 Mb/s advertisement, ANLPAR (5) with 0, and BMCR (0) with bit 12 (auto-negotiation enable) set, plus bit 9 (restart) when restarting. It then reads register `0x19` every 10 us for up to 500 ms until bit 15 (auto-negotiation complete) is set (a read of `0xffff` has bit 15 set and so also ends the wait); then re-reads BMSR bit 2. A PHY that never shows link gets no negotiation writes from this routine.
- **Speed and duplex** come from register `0x19` bits 10:8 when BMCR bit 12 is set: 1 is 10 half, 2 is 10 full, 3 is 100 half, 5 is 100 full, 6 is 1000 half, 7 is 1000 full. Flow control resolves from ANAR and ANLPAR bits 10 and 11. The values `0x8700` for `0x19` and `0x4fe1` for ANLPAR seen in an emulator trace are consistent with this and are model output, not hardware.
- **What makes it run the whole sequence again.** Once the interface is running (driver state 2, set at the end of init), a periodic watchdog (about once a second in the emulator trace) calls `tg_link_state_changed`, which reads MAC status `0x404`, acknowledges by writing `0x18`, and reports a change when bit 3 or bit 4 (configuration and sync change) was set. A reported change calls `tg_init_phy`, the sequence above, unless a per-interface flag byte that only an ioctl sets is nonzero. `tg_wait_link_settled` also writes `0x18` and then expects bit 12 (link-state changed) to read clear within 500 us. These status bits must therefore be write-one-to-clear latches that set only on a real event. A model that stores the written `0x18` and returns it re-runs the PHY bring-up every second, which is the behaviour reported from the emulator. The status block's link-changed flag (word 0 bit 1) re-initialises the PHY only in link mode 0; `tg_init_card` selects mode 1, so IRIX ignores that flag.

## What IRIX's driver programs

All offsets are BAR offsets (the driver maps the 64 KiB standard window, PCI state bit 8 clear). Values are what the object writes; names are PG105's (tg3's where PG105 gives no name).

**Reset.** The steps, in the order IRIX performs them (IRIX source `tg_reset_card`; software expectation): config `0x68` is written `0xbb`; the PCI cache line size, latency timer, subsystem vendor id and PCI-X command register are saved; bit 0 of the misc configuration register `0x6804` (core clock reset) is set and the driver waits 100 us; config `0x68` is written `0xba`; the command register is read and memory space and bus master (bits 1 and 2) are set if missing; after 400 us bit 0 of `0x6804` must read clear (one check, not a poll: if it is still set the driver reports that the global reset did not clear and fails). The saved configuration is then restored, with the PCI-X command halfword written back with bit 1 (relaxed ordering) cleared (PG105 step 11). Config `0x68` is written `0xba` again, the memory arbiter (`0x4000`) gets bit 1, the swap group of the mode register `0x6800` is set or cleared (below) and the boot-code handshake follows.

The driver reaches the PCI configuration space through two accessor routines that swizzle the offset for a big-endian host: byte offsets are exclusive-ored with 3, halfword offsets with 2, dword offsets are untouched. The offsets visible in the disassembly (decimal 15, 14, 46 and 64) are therefore config `0x0c` (cache line size), `0x0d` (latency timer), `0x2c` (subsystem vendor id) and `0x42` (PCI-X command register). An earlier version of this page read the last as `0x40`.

**Mode and swap words.**

| Register | IRIX | Notes |
|---|---|---|
| config `0x68` misc host control | `0xba`: indirect access (bit 7), clock control read-write (5), PCI state read-write (4), endian word swap (3), mask interrupt (1; cleared to enable interrupts) | endian byte swap (bit 2) and register word swap (bit 6) never set |
| `0x6800` mode control | bits `0x36` cleared at reset for every part but the two BCM5704 ids (`0x1648`, `0x16a8`), which set all four on a conventional PCI bus and clear them in PCI-X (reset routine, branch on config `0x70` bit 2); later `|= 0x10030000`: host stack-up (bit 16), host send BDs (bit 17), flow-control attention interrupt (bit 28); the copper PHY routine separately ORs bit 26 (interrupt on MAC attention) | no byte or word swap of data or non-frame data; bit 15 (force 32-bit PCI) not set |
| `0x6804` misc configuration | bits 7:1 set to `0x42` (a prescaler of 66, so the `0x680c` timer ticks per microsecond at 66 MHz) | PG105 step 32 says write 65 |
| config `0x6c` DMA read/write control | conventional PCI `0x765b0480`, PCI-X `0x764b0080` (read command 6, write command 7, memory-read-multiple bit `0x400000` set for device `0x1645`; read boundary 128 only in conventional mode; watermark fields as encoded, their byte meanings not checked against PG105) | PG105 Table 61: `0x763f000f` and `0x761b000f` (see the note below on which is which). IRIX sets memory-read-multiple, as `tg3` does on the 5700 and 5701, but not assert-all-byte-enables (`0x800000`), which it sets only for the 5704 and 5800 parts; the low byte is `0x80` in both values where PG105 has `0x0f`. A record word can replace the low 24 bits |
| `0x6808` local control | `|= 0x9008`: attention interrupts (bit 3), GPIO 1 output enable and output high | no other GPIO |
| `0x4000` memory arbiter | `|= 2` | |

PG105's initialisation steps 15 and 16 and `tg3`/OpenBSD (all hosts: word swap for data and non-frame data, byte swap for data; big-endian hosts add non-frame byte swap) set the DMA swap bits for every host. What IRIX does differs by part and is set out in [the swap section](#byte-order-and-the-swap-group). For a little-endian host behind an address-preserving PIC window the `tg3`/OpenBSD little-endian set (mode word `0x34`, misc host control `0x08` word swap) is the expectation, and it is unverified on this board (rule R in the PIC discussion).

**Buffer manager and pools.** Mbuf pool base `0x4408 = 0x8000`, length `0x440c = 0x18000` (5704 parts `0x10000`), DMA descriptor pool base and length `0x442c`, `0x4430` both `0x2000`. Watermarks come from record defaults: `0x4410 = 0x80`, `0x4414 = 0x20`, `0x4418 = 0xa0`, `0x504 = 4`, `0x4434 = 5`, `0x4438 = 10`, receive BD thresholds `0x2c18 = 0x2c1c = 4`. Then `0x4400 |= 6` (enable and attention enable) with a poll of the register's bit 1 that exits when it reads 0, retrying 1 ms up to ten times, then warning and failing the init. PG105 and `tg3` poll for the enable bit to read 1; the two polarities disagree and the reason is unknown (the register's documented behaviour and the unreconciled polarity are in [the buffer-manager notes](notes-ip53.md)). A driver should follow PG105. The FTQs are reset (`0x5c00` written all ones, then zero).

**Rings and status.** Receive standard RCB at `0x2450`: 64-bit host address, then `0x05ee0000` (maximum frame 1518, flags 0), NIC address `0x6000`. Jumbo RCB at `0x2440`: host address, maximum length 0 and flags 0 when the MTU exceeds 1500 or 2 (disabled) otherwise, NIC address `0x7000`. Mini RCB `0x2460`: flags 2 (disabled). Send RCBs live in NIC memory from `0x100` (sixteen of 16 bytes; all disabled with flags 2, ring 0 enabled with the host ring address, `0x02000000` meaning 512 entries, NIC address `0x4000`); receive return RCBs from `0x200` (ring 0: host address, `0x08000000` meaning 2048 entries; the others disabled). The send, send-NIC and receive producer mailboxes (`0x26c`, `0x274`, `0x27c`, `0x304`, `0x384`) are cleared. Statistics and status block host addresses go to `0x3c30` and `0x3c38`, their NIC addresses to `0x3c40 = 0x300` and `0x3c44 = 0xb00`, and the statistics tick to `0x3c28 = 1000000`.

**Coalescing.** `0x3c00` is cleared and polled to zero (20 passes of 1 ms), the during-interrupt registers `0x3c18` to `0x3c24` are zeroed, and `0x3c00` is written `0x402` (enable plus clear-ticks-on-send-BD) then, because the chip id is not in the `0x70xx`/`0x71xx` families, `|= 0x100` (status block size field 10b, 32 bytes): final `0x502`. The tick and frame registers are set by the driver's coalescing routine from two sets of values. At a standard MTU the driver copies its `coal_mode` option into a per-card byte, and the shipped `/etc/config/tgconfig.options` file defaults `coal_mode` to adaptive. In adaptive mode the card starts at receive ticks 28 us, receive frames 2, send frames 128 and send ticks 14 (the routine writes the larger of the two tick values to both tick registers `0x3c08` and `0x3c0c`) and the driver moves the values at run time (the ceilings and steps of that adaptation were not decoded; IRIX 6.5.30 is also seen programming 42 and 56 us ticks and a maximum of 2 or 3 descriptors, which fits adaptation steps; software expectation). Fixed mode with the options file's zero parameters uses the second set: receive ticks `0x3c08 = 900`, receive max frames `0x3c10 = 130`, send ticks `0x3c0c = 4500`, send max frames `0x3c14 = 64`; with an MTU above 1500 the driver forces the byte to zero (fixed) and uses 336, 32, 256 and 32. Units are microseconds and frames. Earlier versions of this page called the adaptive path dead code; it is the default at a standard MTU (software expectation, `if_tgattach`, the coalescing routine, the shipped options file). The user-settable parameters in `tgconfig.options` are the coalescing mode, frame and tick overrides for receive and send, MAC address mask and override, receive and send checksum offload, interrupt CPU, send queue size, auto-negotiation, link preference, flow control and two large-packet options; they are set from the `tgconfig` command.

**Block enables, in IRIX's order.** Receive list placement `0x2010 = 0x109`, statistics control `0x2014 = 1`, statistics enable `0x2018 = 0x3fffff`; send data initiator statistics `0xc08 = 3`, `0xc0c = 0xffffff`; the host coalescing enable above; then receive data completion `0x3000 = 6`, receive list placement mode `0x2000 = 2`, receive list selector `0x3400 = 2`, MAC mode `0x400 = 0xe00000` then `|= 0xd800` (transmit, receive and frame-header engines, statistics enable and clear), mailbox DMA `0x6400 = 2`, write DMA `0x4c00` and read DMA `0x4800` both `0x3fe`, receive data and BD completion `0x2800 = 6`, `0x2c00 = 6`, `0x2400 = 0x12`, send `0x1000 = 2`, `0x1400`, `0x1800`, `0x1c00` all 6, send data initiator `0xc00 = 2`, free-buffer `0x3800 = 2`, MAC transmit mode `0x45c = 2`, receive mode `0x468` written 2, 1 (reset), then 2, MI mode `0x454 = 0xc0000`, LED control `0x40c = 0`, MI status `0x450 = 1`. MAC receive MTU `0x43c` is 1518 (`0x5ee`) or 9018 (`0x233a`) with jumbo, transmit lengths `0x464 = 0x2620`, receive rule config `0x500 = 8` and sixteen receive rules zeroed. The read and write DMA values equal what `tg3` writes (all error attentions enabled).

**Interrupts.** Enable: config `0x68` unmasks (bit 1 clear), the interrupt mailbox low word `0x204` is written 0, and if the status block's updated flag is set `0x6808 |= 4` forces an interrupt. Disable: mask, `0x204 = 1`, same check. The handler is in [its own section](#interrupt-acknowledge).

## Bring-up polls and timeouts

Every poll in IRIX's reset and init path, with the write that precedes it and the limit (IRIX source `tg_reset_card`, `tg_init_card`, the MII routines; software expectation, same logic in the IP27, IP30 and IP35 objects). Delays are the driver's microsecond-delay calls, so each limit is a minimum wait, longer on a slow host.

| Poll | Write before it | Exit and limit | On timeout |
|---|---|---|---|
| Core clock reset (`0x6804` bit 0) | `|= 1`, then 100 us | one read after a further 400 us; bit must be clear | prints that the global reset did not clear, init fails with -1 |
| Boot progress (`0x5034`) and firmware mailbox (SRAM `0xb50`) | `0xb50 = 0x4b657654`, written after the reset | each pass reads `0x5034` first: a value equal to the last one is skipped, a new value must be `1`, `5`, `0x15` or `0x1d` or the driver prints a firmware load failure with the code and returns -1; then the mailbox is read and the loop ends when it equals `0xb49a89ab`. At most 750 passes, 1 ms between passes | prints that the firmware did not initialise, -1 |
| Buffer manager (`0x4400` bit 1) | `|= 6` | exits when bit 1 reads **clear** (the polarity PG105 and `tg3` read the other way); ten reads, 1 ms apart | warns that the enable bit did not clear, init fails |
| Host coalescing (`0x3c00`) | writes 0 | exits when the register reads zero; 20 passes of 1 ms | prints that the mode register did not clear, init fails |
| MII command (`0x44c`, busy bit `0x20000000`) | the command word: write `0x24200000`, read `0x28200000`, each or'd with the register in bits 20:16 (data in the low half for a write); PHY address 1 is in the word. The MI auto-poll bit (`0x454` bit 4) is cleared first with 45 us settle and restored with another 45 us | busy clear, 50 reads of 1 ms | a failed write prints a warning; a failed read returns the timeout error (62) to its caller |
| Copper auto-negotiation | PHY register `0x19` bit 15 | 10 us steps up to 500000 us | the link is reported down |
| Block disable at shutdown | the block's enable bit cleared, one block at a time | enable bit reads clear, 1 us steps, 2000 passes (4000 for the read and write DMA engines) | continues to the next block |

The progress poll starts from a remembered value of `0xffffffff` (software expectation, `tg_reset_card` disassembly), so a register that reads `0xffffffff` counts as unchanged and the loop goes on to the mailbox; `0xffffffff` is therefore what a model that reports no progress can present, but it is the driver's seed and not a documented chip reset value.

PG105 step 17 writes the mailbox before the reset and then waits; IRIX writes it after. That still works because the boot code's first instruction runs 20 to 50 ms after the reset (PG105 p. 224), long after IRIX's write, so the order difference is harmless (inferred). PG105 allows the boot code 1 s from flash and 10 s from a serial EEPROM; IRIX waits 0.75 s plus read time, so a part with a slow EEPROM could fail where PG105 would wait. The progress codes of `0x5034` are the receive processor's hardware breakpoint register in Linux `tg3.h`; the codes IRIX accepts are what the boot code writes as it advances, and a register that reads zero (as a model that never programs it does) is reported as "progress code 0x0".

**What each driver does when the mailbox never answers (software expectation).** Linux `tg3` polls the mailbox up to 100000 times at 10 us, then
returns success and prints "No firmware running" once (`tg3_poll_fw`, mainline `db2ddb87143`; the 2.6.33-rc5 history tree reads the same). OpenBSD `bge` polls
up to ten times the timeout constant at 10 us and continues; it prints "firmware handshake timed out" only when it does not believe the EEPROM is absent (`if_bge.c`
around line 3460, `50f3b2c16c5b`; the source comment expects the wait to fail with no serial EEPROM fitted). Both public drivers therefore bring the interface up on a part
with no boot code. IRIX `tg` does not: its reset fails after 750 ms and the interface does not attach (table above; observed on a model run of IRIX 6.5.30 with the handshake unsatisfied, which attached no adapter).

Whether SRAM `0xb50` reads zero after a reset is not stated by PG105: it says the device's internal memory "remains unchanged after reset" (p. 161), so a read before the boot code answers returns whatever was last written, here the magic value, never zero (software expectation from the manual, not observed). IRIX treats any value other than the complement as not ready. No other SRAM word is read in IRIX's reset or init routines (only `0xb50`, plus the `0x5034` register read), and no later step depends on a value from another SRAM word, so a model that answers other SRAM reads however it likes cannot change a retry: the retry decision is the poll above (software expectation for the read sites in these routines, inferred for the rest of the driver, which was not read in full).

## Interrupt acknowledge

IRIX's handler (IRIX source `tg_intr`; software expectation) takes the card's lock and returns at once unless the card is running. It claims the interrupt only if bit 0 (Updated) of the first word of the host-memory status block is set. It then writes 1 to the low word of interrupt mailbox 0 (`0x204`, masking the card), clears the Updated and error bits in the host copy of the status word, services a link change if bit 1 is set (rereads the PHY and rewrites the status word as `(word & ~2) | 1`), then processes the receive return ring, the standard and jumbo ring consumers and the send consumer. Each pass rereads mailbox `0x204` to flush the write and loops while Updated is set again. When it leaves it writes 0 to `0x204` (unmask) and reads it back. If no event was handled it counts a spurious interrupt. It never reads the PCI state register's interrupt bit and never uses a status tag: tagged status (misc host control bit 9) is never enabled. That is the BCM5700-style procedure in PG105 "Interrupt Procedure (BCM5700 only)" (acknowledge by writing a nonzero value to mailbox 0, clear Updated, process, write 0, flush, force an interrupt if Updated is set again).

The other drivers acknowledge differently. Linux `tg3` writes 1 to the same mailbox low word `0x204` at entry (flushed), and in tagged mode saves the status block's tag; it echoes the tag back by writing `tag << 24` to that same mailbox at the end of polling (`tg3_int_reenable`), not inside the handler. It reads the PCI state interrupt-not-active bit only when the tag is unchanged or Updated is clear. The tagged procedure is in PG105 p. 294 (tag in bits 31:24 of the mailbox). A model that supports IRIX needs only the mailbox mask, the Updated bit and the force-interrupt bit (`0x6808` bit 2); one that supports `tg3` also needs the tag.

## Byte order and the swap group

The card holds descriptors, statistics and payload internally in big-endian 64-bit units (PG105 Byte Swapping chapter, pp. 231 to 240). With the word-swap and byte-swap data bits both clear the first byte on the wire is on the top byte lane of the 64-bit bus; with both set the 64-bit bus is a little-endian view; on a 32-bit bus with no swap the two 32-bit halves of a doubleword are exchanged. The driver chooses the card's swap bits, and IRIX chooses them per part together with a flag that makes the host bridge swap or not.

**The guard and the group (software expectation, `tg_reset_card`).** After the reset IRIX sets the four swap bits of the mode register `0x6800` (`0x36`: byte and word swap of non-frame data, byte and word swap of data) if and only if the card's device id is `0x1648` or `0x16a8` (BCM5704C or BCM5704S) **and** bit 2 of the PCI state dword (config `0x70`, read once at attach: bit 2 set means conventional PCI mode) is set. Otherwise it clears the same four bits. That makes the swap group a function of the part and the bus mode, not an inversion of one condition:

| Part and bus | `0x6800` swap bits | Bridge byte-stream flag |
|---|---|---|
| BCM5701, any bus | clear | not added |
| BCM5704, 5704S in conventional PCI | set (`0x36`) | added (`0x1000`) |
| BCM5704, 5704S in PCI-X | clear | not added |

The group is written only at reset. The only other writes to `0x6800` in the object are the PHY routine's `|= 0x04000000` and three `|=` operations in init (`0x20000`, `0x10000000`, `0x10000`) that touch none of the swap bits, and nothing clears them afterwards; a BCM5701 therefore ends at `0x10030000` and a 5704 in conventional PCI at `0x10030036`, each plus bit 26 once the copper PHY routine has run (the 5701 value agrees with a live trace of the modelled 5701 whose mode writes were 0, `0x20000`, `0x10020000`, `0x10030000`, with no `0x36`). The earlier claim on this page that IRIX clears the swap bits for every part but the 5704 was wrong for the 5704 in PCI-X, which also clears them.

**The bridge side (software expectation for the flags, `if_tgattach`).** The driver builds its per-card DMA flag word: `0x02000000` (virtual channel 1) for a BCM5701 and any other part that is not a 5704 or 5800, and `0x01000000` or `0x02000000` for function 0 or 1 of a 5704 or 5704S. When the PCI state saved at attach has bit 2 set (conventional PCI) it also ORs in `0x1000`, the byte-stream flag of the PCI connection interface. Every address-mapping call then adds command-and-64-bit (`0x50`) and the buffer-map allocation adds `0x61`. In IRIX's bridge driver the default is the word-values swap and the byte-stream flag turns on the device byte swap (IRIX source, the bridge DMA-map code and the PCI interface header). This puts the swap choices in step: on a 5704 in conventional PCI the card swaps and the bridge swaps back, on a 5701 and on a 5704 in PCI-X neither swaps. The net effect, inferred from the code and PG105's tables, is a verbatim byte stream in memory on every path. The [PIC page](../pic/README.md) quotes flag words `0x2000050` and `0x2000061` and says neither byte-stream nor word-values is requested; that holds for the BCM5701 and non-5704 parts and leaves out the `0x1000` and the 5704 channel bits.

**Descriptors and payload.** The driver builds descriptors with ordinary big-endian stores in PG105's layout, and does no software reversal of descriptor or payload words. A receive buffer descriptor is 32 bytes with the 64-bit host address first, a halfword index at `+8`, the length at `+10`, flags at `+14` and an opaque word at `+28`. A send descriptor has the 64-bit address at `+0`, then a length and flags word. The status block halfwords are read at the positions PG105 gives (send consumer `+0x10`, receive producer `+0x12`, standard and jumbo consumers `+8` and `+0xa`), which means the driver relies on descriptors and the status block reaching memory as 32-bit and 64-bit big-endian values (software expectation for the code). Whether the bridge delivers 64-bit values unchanged in each configuration is the bridge's contract and is not settled here (see [the PIC page](../pic/README.md)). Payload bytes are verbatim: the driver hands the stack the frame as received, with no software swap anywhere on the data path (software expectation for the absence of a swap; the byte lanes on the wire follow from the card and bridge swaps above, inferred).

Misc host control is `0xba` on every part: the endian word-swap bit (3) is on and the endian byte-swap bit (2) is off. These are separate from the mode-register DMA swap group above, and IRIX does not change them with the part. Linux on a big-endian host sets the same value without the clock-control bit, and sets the mode-register group to `0x36`; little-endian hosts use `0x34`.

## Target access byte and word swap

How a host's own register and on-chip-memory accesses (PCI target accesses, as opposed to the chip's DMA) see the chip's storage. The chip holds data internally as a 64-bit big-endian memory. Source: PG105 "Byte Swapping", printed pp. 232 to 234, Figures 91 to 95 (established for each figure; the guide describes the BCM57XX family, not one revision).

- The two controls are misc host control (config `0x68`) bit 3, Enable Endian Word Swap, and bit 2, Enable Endian Byte Swap. They are separate from the four DMA swap bits in mode control `0x6800`.
- 64-bit phase, no swap (Figure 91): internal byte 0 (the most significant) appears on PCI byte 7, byte 7 on PCI byte 0. Natural for 64-bit fields such as a host address, confusing for 32-bit ones.
- 32-bit phase, no swap (Figure 92): of an 8-byte field the first four bytes sit in the high word, but a 32-bit access at `+0` returns the low word (internal bytes 4 to 7) and `+4` returns the high word. The guide's worked example is a ring control block: with the bit clear, a 32-bit read at its `0x08` returns the NIC ring address, not the length and flags the big-endian layout puts there.
- 32-bit phase, word swap set (Figure 93): `+0` reaches the high word (internal bytes 0 to 3), `+4` the low word. This is the setting that reads on-chip structures in their documented order.
- 32-bit phase, byte swap (Figure 94) reverses the bytes inside each word; with word swap also set (Figure 95) both effects combine. The guide says byte swap is for big-endian hosts whose bus path presents PCI data little-endian, and that some big-endian systems already do this in their PCI-to-memory interface.
- Unknown: a 64-bit target access with word swap set. The pages draw no figure and give no rule; do not extend the 32-bit rule by analogy. Would be settled by a Broadcom document covering 64-bit target phases with the bit set, or a measurement of an 8-byte target access to a known 8-byte field with the bit set.

## NIC memory near `0x600`

PG105's NIC memory map (Table 82, printed p. 171) has the send RCBs at `0x100`, the receive return RCBs at `0x200`, the statistics block from `0x300` to `0xaff` (2 KB), the status block at `0xb00` (80 bytes), the software "general communication" area from `0xb50` to `0xfff` (1 KB, which holds the firmware mailbox first), nothing mapped from `0x1000` to `0x1fff`, and DMA descriptor memory from `0x2000` (established). So `0x600` is inside the statistics block. IRIX zeroes it with 512 consecutive word writes from SRAM `0x300` up to `0xaff` (through the BAR window at `0x8300`, window base 0), also zeroes the 80-byte host copy of the status block, and puts the statistics and status NIC addresses `0x300` and `0xb00` in `0x3c40` and `0x3c44`; Linux `tg3` zeroes the same range. No IRIX routine read in reset or init reads SRAM in the `0x5d8` to `0x60c` range, so which software issued a descending read sequence there in a model trace is unknown. The hardware, as a statistics block, would return what the chip's statistics engine last stored.

## Doorbell-to-completion latency

Also searched as: transmit doorbell to receive completion, loopback or NAT reply latency, BCM5701 completion time, status block update delay.

How long after software rings the send mailbox a returned frame (a MAC loopback frame or a reply) shows in the receive return ring and status block. The chip has no published doorbell-to-completion latency, and no Bedrock, PIC or PCI-X figure for the IO9 path was found: the DMA terms below are **unknown**. What can be stated is a sum of terms.

- **When a receive is reported (established, PG105 pp. 62 to 63, 296 and 453 to 454).** A status-block update, and the interrupt if enabled, occurs when the number of receive return BDs filled since the last update reaches the receive max coalesced BD register (`0x3c10`), or when the receive tick timer (`0x3c08`, 1 us units) has expired and a frame has been written to host memory since the last update. The timer reloads after every status-block update whatever its cause, not after a frame; a zero tick register leaves only the count, a zero count register leaves only the timer. With "clear ticks on BD events" (host coalescing mode bits, p. 296) the receive counter starts after a receive BD event and the send counter after a send BD event. On an idle ring, where the timer expired long ago, a lone frame is reported as soon as its DMA completes; a frame arriving within a tick period of the last update waits out the remainder. A send consumer index advances when the frame's data has crossed the PCI bus, not when it has left on the wire (p. 453).
- **What IRIX programs (software expectation).** The coalescing values are in [the coalescing paragraph](#what-irixs-driver-programs): with the default adaptive mode the receive tick starts at 28 us (the run-time adaptation was not decoded), with fixed mode and the default parameters up to 900 us when fewer than 130 frames have arrived. Earlier text here quoted 900 us for every case; adaptive mode is the default.
- **What Linux assumes (software expectation, `tg3_run_loopback`).** It rings the send mailbox, waits 10 us, then up to 35 times forces a coalescing update and waits 10 us, testing the send consumer and receive producer indices. Its comment allows 350 us "on some 10/100 Mbps devices"; a gigabit loopback frame is expected within the first passes (inferred from the wording). Its default coalescing is receive 50 us and 5 frames, send 150 us and 53 frames; PG105's initialisation list recommends 150 us and 10 frames.
- **Wire time (established arithmetic, IEEE 802.3: 8-byte preamble, 12-byte gap).** `8 x (frame bytes + 20) / rate`: 0.67 us for a 64-byte frame at 1 Gb/s, 6.72 us at 100 Mb/s; 12.3 us for a 1518-byte frame at 1 Gb/s, 123 us at 100 Mb/s. A MAC loopback frame passes the MAC at line rate (inferred); a peer adds its turnaround and a second wire time.
- **Sum (inferred shape).** Completion is the send-BD and frame read DMA, plus wire time out, plus any peer, plus wire time in, plus the receive DMA write, plus the return-BD and status DMA, plus the coalescing wait. For a lone frame on an idle ring the wait is zero.

What would settle the DMA terms: timestamps of the mailbox write and the status-block index change from software that reads the processor interface's real-time counter on both sides of a MAC loopback frame, on a real IO9 BCM5701.

## Quirks of the B5 in PCI-X

Public drivers carry these for the 5701; the first two name the B5 or PCI-X explicitly. None of them is in the IRIX object read, and none is evidence about the IO9's own bridge.

- OpenBSD sets the mode word's force-PCI-32 bit (bit 15) on a B5 (chip id `0x0105`): "BCM5701 B5 have a bug causing data corruption when using 64-bit DMA reads, which can be terminated early and then completed later as 32-bit accesses, in combination with certain bridges." Software expectation.
- OpenBSD, for any 5701 in PCI-X, marks receive buffers as needing alignment because "data corruption has been observed in the first few bytes of some received packets"; `tg3` likewise drops the two-byte IP alignment pad on receive for a 5701 in PCI-X. Software expectation.
- `tg3` follows every register write of a 5701 with a read-back ("back to back register writes can cause problems on these chips"), and for a 5701 in PCI-X probes by writing dummy words to SRAM; if the read-back is wrong (tested for A0, B0, B2 and B5) it switches to indirect register writes through the config-space window and forces the PCI-X target workaround. The probe checks the chip, not the IO9 board. Software expectation.
- `tg3` and PG105 clear PCI-X relaxed ordering after every reset; IRIX does too. Software expectation for IRIX; established by PG105.

IRIX applies none of the first three on this part (the force-PCI-32 bit is clear in its mode word, buffers are as the PIC flags dictate, writes are not flushed in the init routine). Either the IO9's PIC path does not trigger the errata or the IRIX driver has the bug; no source settles it. The NT design's first-pass rule (conventional PCI only, refuse DMA a head cannot place) avoids the PCI-X cases.

## What a Windows NT driver should do

- Match `14e4:1645` and do not require the SGI subsystem pair; key quirks on the chip id.
- Wait for the firmware mailbox handshake before touching rings; read the address from `0x410`.
- Use the little-endian swap set only if the PIC window is address-preserving; otherwise reproduce IRIX's (misc host control `0xba`, mode word swaps clear on the BCM5701). Decide once the PIC lane rule is settled, and test with a loopback frame.
- Poll `0x4400` for the enable bit to read 1 (PG105), not 0 (IRIX's loop).
- A model of the 5701 for IRIX must let `0x5034` read one of the progress codes `1`, `5`, `0x15` or `0x1d` (or hold a value) before the mailbox handshake can complete; a register that reads zero fails the IRIX poll at once. The driver's previous-value variable starts at -1, so a register reading `0xffffffff` counts as unchanged and the poll carries on; that is an acceptable value, zero is not (software expectation, IRIX `tg` reset routine). `0xffffffff` is the driver's seed, not a documented chip reset value.
- Any coalescing value works; PG105's own recommendation is far lower latency than IRIX's fixed set.

## Reset values

Broadcom's guide (PG105) gives an "Init" column, bit by bit, in every register table; those are the chip's reset values and are not repeated here (the registers the IRIX driver relies on are in [registers.md](registers.md)). Established, PG105 register tables, for the registers the guide fills in; a blank Init cell (for example the buffer manager mode register's bits 4 to 1, `0x4400`) means the guide states none. Two reset facts that matter to a model, both from the guide and the drivers:

- The NIC's internal memory "remains unchanged after reset" (PG105 p. 161), so SRAM `0xb50` keeps the mailbox magic until the boot code replaces it ([Bring-up polls and timeouts](#bring-up-polls-and-timeouts)).
- The boot code runs 20 to 50 ms after reset (PG105 p. 224). Until it has run, the first MAC address registers at `0x410` are not yet loaded.

## Error behaviour

PG105 Table 40 (printed p. 106) defines the status word in the host status block: bit 0 Updated (set by the chip each time it DMAs the block), bit 1 Link State Changed, bit 2 Error. Error is the OR of the flow attention register (`0x3c48`), the MAC attention (MAC status `0x404`), the DMA read and write status and MSI status, and the two on-chip processors' attention bits. A driver clears Updated each time it reads the block. Established (PG105). IRIX's handler clears the Updated and error bits in its copy and services link changes; see [Interrupt acknowledge](#interrupt-acknowledge). The buffer manager also raises an internal attention on error when `Attn_Enable` is set, but the guide does not say what causes a buffer manager error ([notes](notes-ip53.md#buffer-manager-registers-established-pg105-p-467)). Unknown: which error conditions a real IO9 chip raises under which fault, and whether IRIX reads the individual status registers after an error. Would be settled by decoding the handler's error branch in `if_tg.o` (not done) and a fault-injection run on a real chip.

## Multicast hash

PG105 pp. 168 to 169 (Table 81): the receive filter keeps a 128-bit multicast hash table in four registers, `0x470` (most significant 32 bits) to `0x47c`. For each multicast destination address, compute the standard Ethernet CRC-32 of its six bytes, take the low seven bits of the complement of the CRC (the guide's sample code uses `~crc & 0x7f`), use bits 6:5 to choose the register (0 is `0x470`) and bits 4:0 as the bit to set. The hash registers are ignored in promiscuous mode, and setting all four to all ones accepts every multicast and broadcast frame. Established (PG105). Linux `tg3` (`calc_crc`, `~crc & 0x7f`) and OpenBSD `bge` (raw little-endian CRC and `0x7f`, the same bit) agree. IRIX's `tg` driver's own use of the table was not decoded.

## Board wiring

The BCM5701 is the single Gigabit Ethernet port of the IO9 (Origin 350, Onyx 350, Tezro). On the Origin 350 it sits at logical device 3 of the PIC's first bus and raises logical interrupt input 3; on the Altix IX-brick it is at device 4 with the same PIC pin rule (`d - 1`). The details and their grades are on [the IO9 page](../../platforms/sn2/io9-board.md#pci-position) and [the IO9 wiring question](../../questions/ip35-io9-pci-wiring.md). The PHY is at MII address 1 ([PHY](#phy)). Whether an EEPROM is fitted on every IO9 is open ([Station address and EEPROM](#station-address-and-eeprom)).

## Boards and SGI part numbers

Established (SGI user's guide and manual page).

- 007-4571 "SGI IRIS Release 2 Gigabit Ethernet Board" carries one BCM5701. The `tg(7M)` manual lists single-port SGI parts 9210283 (copper)
  and 9210284 (fibre). The user's guide 007-4571-001 (printed p. 1) lists supported systems: Octane, Octane2, Origin 200, Origin 2000 and Onyx2
  (both with an XIO adapter), Origin 300, Onyx 300, Origin 3000, Onyx 3000 and Fuel. It gives one board in an Origin 200 two-CPU system and
  one per module in four-CPU and GIGAchannel systems (Table 1-4, p. 8), and describes "32-/64-bit, 33-/66-MHz PCI" and "32-/64-bit,
  66-/133-MHz PCI-X" interfaces (pp. 2, 4) and "PCI/data/address 32-bit and 64-bit" (Table A-1, p. 29). It says nothing about byte order or
  the width the board runs at in a given system, and neither do the IRIX 6.5.30 `tg(7M)`, `tgconfig(1M)`, `tgcmd(1M)` and `ethernet(7)` pages
  or release notes.
- 007-4324 "SGI IRIS Release 2 Dual-Port Gigabit Ethernet Board" carries one BCM5704 or BCM5704S. Inferred: the two ports are two PCI
  functions of one multifunction device, not two devices behind a PCI-to-PCI bridge (the IRIX id table flags per-function virtual channels).
  Unknown: the mapping of subsystem ids `0x8010` to `0x8014` to board part numbers; would be settled by a VPD or hardware dump, or the held
  manuals 007-4324 and 007-4326.
- IRIX registers on the raw Broadcom vendor `0x14e4` and device `0x1645`, `0x1648` or `0x16a8`, not an SGI primary vendor. At attach it reads
  the subsystem vendor and device and requires the full four-tuple, so a generic Broadcom card passes the primary filter and is rejected at
  attach. The subsystem vendor is at config `0x2C` and the subsystem device at `0x2E` (standard PCI). The bge `BGE_PCI_SUBSYS` macro labels
  `0x2C`, but `if_bge.c` reads it as a dword and takes the low half as vendor, and `BGE_PCI_SUBVID` is mislabelled the same way (established
  standard PCI plus software expectation, public bge).

## Send descriptor flags

Source: PG105 Tables 29 and 30, printed pp. 94 to 95 (established). A send descriptor is 16 bytes: 64-bit host address at `+0`, length (high half) and flags (low half) at `+8`, VLAN tag in the low half of the word at `+0xc`. Flags: bit 0 TCP/UDP checksum insert, bit 1 IP checksum insert (set only on the descriptor whose buffer holds the IP header), bit 2 packet end, bit 3 IP fragment, bit 4 last IP fragment, bit 6 VLAN tag insert (tag from the descriptor, set in the first descriptor of the packet), bit 7 coalesce now (the send consumer index updates as soon as the buffer is in NIC memory), bits 8 and 9 CPU pre- and post-DMA hooks (normally 0), bit 12 insert source address, bits 14:13 which of the four MAC addresses (meaningful only with bit 12), bit 15 do not append CRC. Bits 5 and 11:10 are reserved, to be 0. The guide marks bits 0, 3, 6, 9, 12, 13 to 14 and 15 as needing to be set in every descriptor of a packet to take effect. The UDP checksum engine does not span IP-fragmented frames. The chip does not validate the length; a zero length may raise a PCI bus error, so a driver must never post one.

Source address replacement (established from the same pages): with bit 12 set the chip overwrites the six source bytes at Ethernet header offsets 6 to 11 with the MAC address in the slot chosen by bits 14:13. The slots are the register pairs at `0x410`/`0x414`, `0x418`/`0x41c`, `0x420`/`0x424` and `0x428`/`0x42c`. The frame length does not change. With bit 12 clear, software supplies the whole header, which is what Linux `tg3` does for ordinary packets. No mailbox command, MAC transmit mode bit or global station-address mode enables replacement; mode control `HOST_SEND_BDS` only chooses whether send rings are in host or NIC memory.

## Standard and jumbo receive rings

Rating: established from PG105 unless marked. Page numbers are PG105's.

- Ring selection (pp. 50, 91, 92, 120): a frame no longer than the standard ring's `Max_Len` takes a standard-ring descriptor, and a longer one
  consumes a jumbo-ring descriptor. The jumbo RCB's own length half plays no part. IRIX writes the standard ring's `Max_Len` = `0x05EE` (1518).
- Jumbo RCB length/flags word (Table 341, p. 438): the upper half is unused for the jumbo ring; the lower half bit 1 is
  `RCB_FLAG_RING_DISABLED` and bit 0 is `RCB_FLAG_USE_EXT_RECV_BD` (selects the 64-byte extended descriptor, Table 33, p. 96). Init column: both 0,
  so the ring starts enabled with 32-byte descriptors.
- Initial jumbo RCB in the public drivers (software expectation). OpenBSD `bge` writes a zero length with `RCB_FLAG_RING_DISABLED` and
  `RCB_FLAG_USE_EXT_RX_BD` set (flags `3`) at initialisation, with the comment that the ring stays disabled until the MTU needs it
  (`if_bge.c` around line 2050, `50f3b2c16c5b`). Linux `tg3`, as of the 2.6.33-rc5 history tree, writes a placeholder length constant
  (`RX_JUMBO_MAX_SIZE`, `0xdeadbeef`, marked as a to-do in the header) with the extended-descriptor flag when jumbo frames are enabled and
  `BDINFO_FLAGS_DISABLED` otherwise; mainline `db2ddb87143` writes the ring size there instead. No driver depends on the length half, which agrees with the
  manual's statement that the jumbo ring ignores it. Older Linux trees were not read.
- Software expectation (reported from a trace of IRIX's writes, not rechecked in the disassembly): the jumbo producer mailbox is `0x0274`
  (`MAILBOX_RCV_JUMBO_PROD_IDX + 4`), IRIX posts 255 jumbo buffers at attach and again after `mtu 9000`, its jumbo descriptors are 32-byte with the
  buffer address, index, a 9146-byte length and the jumbo flag preset, and a completed jumbo receive carries flag `0x0020`. Conflict: the
  "Rings and status" reading above (from the driver disassembly) has IRIX writing the jumbo RCB flags 0 when the MTU exceeds 1500 and 2
  (disabled) otherwise, which is hard to square with posting 255 jumbo buffers at attach under a disabled ring. Recheck the jumbo RCB stores in
  `tg_init_card` before relying on either. Unknown (stated without a page): a frame longer than the posted jumbo buffer is dropped rather than
  truncated, as for the standard ring.
- Descriptor shortage: `nicNoMoreRXBDs` is "number of times NIC ran out of the Receive Buffer Descriptors", updated by the Receive List Placement
  state machine (Table 49, p. 110). It sits at statistics-block SRAM offset `0x0898` within `0x0300` to `0x0AFF` (Table 54, p. 114); all
  statistics are eight bytes (p. 107). Unknown: what the chip does with the frame when its host ring is empty, and whether one counter serves both
  rings; would be settled by a capture of the counters against a driver that stops replenishing one ring. Pages 281, 394 and 470 concern the
  on-chip mbuf pool, not host rings: received bytes go to that pool first (p. 120, Fig. 47 p. 117), the pool is 96 KB or 64 KB on the BCM5704
  (Table 62, p. 150), and an mbuf carries 80 or 120 bytes of a chain, not a frame (pp. 151, 394).
- Receive MAC Mode (`0x468`) bit 1 Enable has Init 0 and "controls whether the Receive MAC state machine is active"; it "remains 1 when read"
  until halted (Table 268, p. 391). Inferred: a frame arriving before the driver sets it is not stored, because the chip cannot hold one for a
  stopped receiver; the manual does not state the consequence. Open: a later trace of IRIX's guest writes reports four writes to `0x468` per
  bring-up pass (enable, reset alone, enable, enable with flow control), ending `0x6` on the successful pass and `0x4` on an abandoned one, whereas
  the reading above has three writes (2, 1, 2). The disassembly was not rechecked here.
- Coalescing: IRIX programs 28, 42 or 56 microseconds of receive ticks and a maximum of 2 or 3 descriptors (traced IRIX 6.5.30 boot; software
  expectation), so the adaptive path reaches at least those values. Under the guide's timer rule a lone frame on an idle ring is reported at once, and
  one arriving within the budget of the last update waits for the tick (inferred). The four during-interrupt registers `0x3C18` to `0x3C24` are used in
  place of the four main ones while Interrupt Mailbox 0 is nonzero or the interrupt is masked (pp. 454-455; established). The page above says IRIX
  zeroes them; that disassembly reading is the better evidenced.

## DMA placement by part and bus mode

Written from PG105 tables and IRIX code; no hardware measurement.

- PG105 `MODE_CTL` bits 5 and 4 word- and byte-swap frame data, and bits 2 and 1 non-frame data, "when DMAing [it] across the PCI bus" (Table 429,
  p. 503). Tables 102 to 109 (pp. 235-237) place frame bytes on the bus for every combination at both bus widths, and Tables 112 to 115 (pp. 239-240)
  give the send descriptor's host layout for each non-frame combination. Established.
- BCM5701, or a BCM5704 with PCI State bit 2 clear (slot swap clear, all four chip swaps clear): with no swaps the first wire byte goes on PCI byte 7 of
  each doubleword (Tables 102 and 103). Established for 32-bit phases: frames land with the two 32-bit halves of every doubleword exchanged, and IRIX's
  descriptors (address high half first; Length and Flags in the third word, Table 115 layout) reach the chip exchanged against what it needs with no
  swaps (Table 112). IRIX applies no correction.
- Unknown for 64-bit phases, because the documents conflict. The IRIX Device Driver Programmer's Guide's word-values order is not conditioned on
  width and gives the same exchanged result. The Bridge specification applies Appendix A to DMA through Table 36 and gives whole-doubleword reversal
  (Table 80), which would deliver intact frames. The width an Origin 200 slot gives the card is unknown: the chip samples `REQ64` at reset (pp. 207,
  721; PCI State bit 4, Table 177), the Bridge does not drive `REQ64#` at reset without external hardware, and no held board document says whether it
  is fitted. IRIX reads the state dword but never tests bit 4 (software expectation).
- BCM5704 or 5704S with PCI State bit 2 set (slot swap set, all four chip swaps set): byte stream at the Bridge puts the wire's first byte on PCI byte
  0 (Tables 108 and 109), and the big-endian descriptor layout IRIX writes equals Table 115. Frames and descriptors arrive intact at either width.
  Established.
- 64-bit ring address and word swap (software expectation): IRIX writes each ring's 64-bit host address as one doubleword store into a register pair (for
  example `0x2450` and `0x2454`) with misc host control word swap on. Linux `tg3` sets word swap on every host but writes each pair as two 32-bit stores
  (lines 17745 to 17749 and 10260 to 10263 at `db2ddb871435`). With word swap set a 32-bit access at `+0` of an eight-byte field reaches the high word
  (PG105 Figure 93, p. 234). The IRIX provider's direct-64 form is the master widget at bits 63:60 ORed with attribute bits and the 48-bit address; the
  BCM driver requests a 64-bit command-channel translation (barrier, bit 56) and, for parts other than the BCM5704 and 5704S, a virtual-channel-1
  request (bit 57). For a ring at `0xc10000` that is `0xa3000000_00c10000` (target A, virtual, barrier). The target-access swap rules are in
  [target access byte and word swap](#target-access-byte-and-word-swap).

## MII management register fields and start gating

Software expectation (public `tg3` plus IRIX). `MI_COMM` (`0x044c`): command in bits 27:26 (`0x04000000` write, `0x08000000` read), PHY address in 25:21,
register in 20:16, data in 15:0 and Start/Busy in bit 29 (`0x20000000`); the read command word above is that layout with PHY address 1. It is the only
path to the integrated PHY. Inferred (a proposed contract from the public Broadcom specification and a trace): a transaction starts only when the write has
bit 29 set, so a write with bit 29 clear that merely changes the command field is inert and the next write with bit 29 set is the trigger. Unknown: what
the chip does with command values `00` and `11`; would be settled by Broadcom errata or a measurement on a real part.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md) (identity and IRIX constants) and Broadcom's PG105, which holds the full map |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up polls and timeouts](#bring-up-polls-and-timeouts) and [What IRIX's driver programs](#what-irixs-driver-programs) |
| interrupts | [Interrupt acknowledge](#interrupt-acknowledge) |
| DMA and descriptor formats | [Descriptors, frame data and the station address in IRIX](#descriptors-frame-data-and-the-station-address-in-irix) and [Send descriptor flags](#send-descriptor-flags) |
| byte order | [Byte order and the swap group](#byte-order-and-the-swap-group) and [Target access byte and word swap](#target-access-byte-and-word-swap) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Doorbell-to-completion latency](#doorbell-to-completion-latency) and [Bring-up polls and timeouts](#bring-up-polls-and-timeouts) |
| revision differences | [Identity](#identity) |
| software expectations | [What IRIX's driver programs](#what-irixs-driver-programs) and [What the IRIX driver needs from the PHY](#what-the-irix-driver-needs-from-the-phy) |
| pixel formats and arithmetic | Not applicable: a network controller moves frames and carries no pixel data |
| algorithms | [Multicast hash](#multicast-hash) |
| errata and driver workarounds | [Quirks of the B5 in PCI-X](#quirks-of-the-b5-in-pci-x) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Not known

| What | What would settle it |
|---|---|
| The PCI revision byte of a B5 (`0x15` in the capture, `0x25` in PG105) | another capture, or a configuration read of an IO9 controller |
| Whether an EEPROM is fitted on every IO9 and what the address block holds | the boot-code handshake and `0x410` read on a physical IO9, or a board parts list |
| Why IRIX's buffer-manager poll waits for bit 1 to clear | PG105 errata, or a trace of the register on a model of the chip |
| Whether the B5 data-corruption errata affect the IO9's bridge | a DMA stress test through the model of that bridge, or SGI's field notes |
| The 64-bit data-phase and lane behaviour of this chip behind the PIC on a little-endian CPU | the PIC lane question (rule R) |
| The ceilings and steps of IRIX's adaptive coalescing | decoding the receive and send adaptation routines (not done) |
| What the three other flag bytes of each device-id row select in the copper PHY routine | decoding that routine's use of them (not done) |
| Which software read NIC SRAM in descending order from `0x60c` to `0x5d8` in an earlier model trace | the trace's caller; not in IRIX's reset or init routines |
| Which subsystem id row an IO9, Origin 200 or Octane card carries | a configuration dump of offsets `0x2c` to `0x2f` |
| Whether the bridge delivers 64-bit descriptor values unchanged on each IRIX path | the PIC page's byte-lane question |
| The latency of the DMA terms from mailbox write to status update | a real-time-counter measurement on an IO9 |
