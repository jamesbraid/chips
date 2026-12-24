# IOC3 on each board: functions, interrupt input, revision, PHY, configuration space

How the same chip differs from board to board. Register detail is on [the chip page](README.md); the Ethernet fields are on
[the Ethernet page](ethernet.md). Labels follow [AGENTS.md](../../AGENTS.md). Facts marked "carried" were stated by an internal
hardware summary whose underlying capture or table was not re-read here; they are graded **inferred** for that reason.

## Which functions a board enables, and which Bridge input its SuperIO interrupt uses

IRIX 6.5.30 does not read the PCI subsystem identity (Linux does; see "Board identities by PCI subsystem" on the chip page).
It keeps an eight-bit enable word per IOC3 and sets it from the board's record. Bit meanings, from the IOC3 header's
sub-device list and the attach tests on the chip page: 0 Ethernet, 1 generic I/O, 2 one-wire, 3 keyboard and mouse, 4 serial
port A, 5 serial port B, 6 parallel port, 7 real-time interrupt. Bits 1 and 2 are not tested on the attach path of the
objects read. The word comes from the routine that matches the board part prefix. **Established** (IRIX 6.5.30 IP27 kernel
disassembly for the routines, prefixes and words; the header for the bit names, which is **inferred** to be the same list in 6.5.30).

| Board | Part prefixes | IOC3 PCI device and IRIX word | Functions enabled | SuperIO interrupt, Bridge input |
|---|---|---|---|---|
| Origin 200 system board | 030-1025-, 030-1244-, 030-1291-, 030-1308-, 030-1389- | device 2, `0xff` | all eight | 3 |
| Origin 2000 BaseIO | 030-1124-, 030-1023- | device 2, `0xb7` | Ethernet, generic I/O, one-wire, ports A and B, real-time | 4 |
| Origin 2000 / Onyx2 BaseIO-G | 030-0734- | device 2, `0xbf` | as BaseIO plus keyboard and mouse | 4 |
| MediaIO daughtercard | 030-0880- | device 6, `0x7a` | generic I/O, keyboard and mouse, ports A and B, parallel; no Ethernet | 6 |
| MENET | 030-0873- | devices 0 to 2 `0x31`, device 3 `0x01` | Ethernet, ports A and B (device 3: Ethernet only) | 4, 5, 6 for devices 0 to 2; none for device 3 |
| Cad Duo PCI card | 030-1155- | the card's slot, `0x09` | Ethernet, keyboard and mouse | the slot's line B rule below |
| Dual-serial PCI card | 030-1657-, 030-1664- | the card's slot, `0x30` | ports A and B | the slot's line B rule below |
| Origin 3000 I-brick base I/O | path contains `Ibrick/xtalk/15/pci/4` | path match, `0x91` | Ethernet, port A, real-time (bits 0, 4, 7) | not examined |
| Origin 300 IO-8 | 030-1673- (Linux) | XBridge device 4 | no IRIX word read; Linux's fall-through enables Ethernet and PS/2 only | 0 |
| Octane system board | 030-0887-, 030-1467- (Linux) | Bridge device 2, IRIX word `0x7f` | IRIX: all but the real-time bit (Ethernet, generic I/O, one-wire, PS/2, ports A and B, parallel), set by the platform startup code with no part-prefix match (IP30 kernel call, `li a2,127`); Linux enables Ethernet, ports A and B, PS/2 and the lightbar | 4 |

Sources and ratings by column:

- **Words and prefixes.** Established for Origin 200, BaseIO, BaseIO-G, MIO, MENET, the two PCI cards and the I-brick path
  (attach and board-record routines of the IP27 kernel, read as stores of the word per matched prefix; the `0x91` path match
  is in `ioc3_attach`, which is why the Open list no longer lists it). The Origin 300 and Octane rows give Linux's per-identity population, established; what IRIX enables there is **unknown** from the objects read (the IP35 and IP30 attach code builds the word
  from the same routines, not re-read for this table).
- **`0x91` is selected by the path `Ibrick/xtalk/15/pci/4`.** That is the IOC3 on PCI device 4 behind XBridge widget 15 of an
  Origin 3000 I-brick (IO7 base I/O). **Established** from the shipped IRIX 6.5.30 kernel objects: the path string is in the
  `ioc3.o` of each of the IP27, IP30 and IP35 builds (file offsets `0x3350`, `0x2f10` and `0x34f8`), and `ioc3_attach` in the IP27
  build (`0x338`) compares the vertex path name against it and, on a match, stores the mask `0x91` and a second flag byte the
  I-brick tests (IRIX 6.5.7 source has no I-brick code, so this rests on the binary alone; the string positions were rechecked, the
  store sequence was read in the disassembly, not re-read for this edit);
  that the bits mean Ethernet, port A and real-time interrupt rests on the header's list (**inferred**). A mask of `0x91` also
  makes `ioc3_intb_needed` true (`0x91 & 0xfa` is non-zero), so that chip allocates its second interrupt.
- **Interrupt line rule.** IRIX allocates the Ethernet interrupt on PCI line A. The second (SuperIO) interrupt takes line B when
  the chip is not in a dual-slot arrangement and Ethernet is enabled, otherwise line A (**established**, IRIX 6.5.7 source). The shipped 6.5.30
  object adds one case: a chip whose identity string contains `030-1657-` or `030-1664-`, the Ethernet-less dual-serial card, also takes
  line B (**established**, the IP27 object's `ioc3_attach`; line 2 there is inferred to be line B), so for that card the 6.5.7 source and the
  6.5.30 object differ and the shipped behaviour is line B. The
  Bridge maps line A of slot n to input n and line B to input n xor 4 (`pcibr_intr_bits`, **established**, IRIX 6.5.7 source,
  and Linux's default `slot ^ 4`). Where a board's record declares a second slot the SuperIO interrupt uses that slot's input
  instead; that is how the inputs 3, 4 and 6 above arise.
- **Input numbers.** IRIX 6.5.7 source sets them in the board callbacks (device 2 hosts slot 4 for the BaseIO, slot 3 for the Origin 200 board; devices 0 to 3 host slots 4 to 7 for MENET; the Octane system board's startup code hosts slot 4 for device 2, and the shipped IP30 kernel makes that call with those arguments), established as IRIX's expectation. Established, agreeing across sources: Linux overrides the second line's input to 3 for the
  Origin 200 system board, 4 for BaseIO and BaseIO-G and the Octane system board, and 6 for the MediaIO; it leaves MENET and the
  base I/O boards of Origin 300 and later at the default `slot ^ 4`, which is 0 for device 4 (`pci-xtalk-bridge.c` at
  `db2ddb871435`). OpenBSD's choice for an on-board chip (the first empty slot after devices 0 to 2, so input 3 on the Origin
  200) agrees (carried). **Unknown:** the real board wiring. Only a board wiring drawing or an interrupt trace on hardware
  settles it, and nothing in IRIX depends on the physical input beyond the software mapping above.
- **Ethernet interrupt.** PCI line A of the IOC3's slot, so Bridge input equal to the device number (2 on Origin 200, BaseIO and
  Octane; 4 on the XBridge boards). **Inferred** from the mapping rule and the line allocation.
- **Origin 300 IO-8 wiring.** The board exposes two interrupt sources. The Ethernet's PCI INTA at `00:04.0` reaches Hub-side
  physical interrupt pin 4 of the head-F bridge; the SuperIO interrupt output, which covers the serial and parallel side,
  reaches pin 0. The XBridge owns each pin's status and sends the set and optional clear crosstalk writes to the target and
  pending-bit address the guest programmed. The board fixes neither a Bedrock pending-bit number nor a destination processor.
  **Inferred** from the mapping rule (the SuperIO input is 0, as the table above records); no board drawing is held.

- **Which routine sets which word** (IRIX 6.5.30 IP27 kernel, established, read from the strings' positions: each routine's prefix strings are contiguous and in the order its registration code steps through them; the pairs agree with Linux's prefix table wherever Linux has the prefix). The Bridge-board-record callbacks are `sn00_vmc` (the five Origin 200 system-board prefixes registered together by `init_all_devices`: device 2 word `0xff`, SuperIO second slot 3), `io6_vmc` (`030-0734-`, `030-1023-`, `030-1124-`: device 2 word `0xbf` when the record matches `030-0734-`, `0xb7` otherwise, second slot 4), `mio_vmc` (`030-0880-`: device 6 word `0x7a`, no second slot) and `menet_vmc` (`030-0873-`: devices 0 to 2 `0x31`, device 3 `0x01`, second slots 4 to 7 for devices 0 to 3). The IOC3's own board record is read by `pci_ioc3_enet_vmc` (`030-1155-`, word `0x09`) and `pci_ioc3_sio_vmc` (`030-1657-`, `030-1664-`, word `0x30`). `init_all_devices` registers a sixth string, `030-1252-`, with a different routine that sets no IOC3 word; the PROM types that prefix as a PCI board.
- **Where the PROM keeps its prefix table.** The IP27 PROM payload shipped with IRIX 6.5.30 holds the board part prefixes the classifier at `0x1fc41538` compares against as sixteen-byte, NUL-padded strings from `0x1fc70fe8` (`030-1250-`, `030-1252-`, `030-0734-`, `030-1124-`, `030-0872-`, `030-1243-`, `030-1281-`, `030-0873-` and on to `030-0956-` at `0x1fc71108`). The classifier forms each pointer as a constant base plus a multiple of sixteen starting at offset `0x3000` from it (established, disassembly; the table is a PROM list, separate from the kernel's callbacks above).
- **IRIX names a PCI card's vertex `pci/N` whatever its board record holds.** The Cad Duo's Ethernet card and the dual-serial card both sit under `.../xtalk_pci/pci/1` on the model; the dual-serial card's dash number, revision and name reach only the `hinv -mv` text, not the path (established, IRIX 6.5.30; observed on the model).
- **When the chip's own record is read.** `ioc3_attach` reads the IOC3's own one-wire record, and so reaches the two PCI-card rows, only when the chip's hardware-graph path contains neither `baseio` nor `menet`; a BaseIO's or a MENET's IOC3s are described only by their Bridge's record (established).
- **Which interrupt the SuperIO function takes.** `ioc3_intb_needed` is true when the word has any bit of `0xfa` set, that is any function but Ethernet and bit 2; only then does `ioc3_attach` allocate the second (SuperIO) interrupt. What bit 2 means is unknown: the parallel-port object `ecpplp.o` has a `plpwtimeout` routine (inventory row only; its bit 2 use was not read), which is where to look. The MENET's device 3 case is on [the MENET page](../menet/README.md). Where the Bridge-record routine declared a second slot (`pcibr_hints_dualslot`), IRIX takes it from the second slot's line, Bridge pin the second slot's number; otherwise from line B of the chip's own slot, except that a chip with no Ethernet and no dual-serial identity string takes line A (the 6.5.30 object; the 6.5.7 source gives line A to every chip without Ethernet, see the line rule above). Line B reaches pin `slot ^ 4` (Linux `bridge_probe` default mapping). The dual-slot pins agree with Linux's overrides for the Origin 200 board (pin 3) and BaseIO (pin 4) and with its `slot ^ 4` default for MENET (established).
- **Where Linux and IRIX disagree.** Linux's `drivers/mfd/ioc3.c` gives BaseIO-G (`0xc300`) and the Origin 200 system board no parallel port, gives the Cad Duo fall-through no serial ports, and treats every unmatched identity, including IO7, IO8 and IO9, as a Cad Duo. IRIX's words are what an IRIX guest brings up; Linux's populations are narrower (established).


## PCI revision and the PHY

- **The PCI revision byte** is the low byte of configuration word `0x08`. IRIX keeps it, reports it in the hardware inventory
  and does one thing with it: revision 0 disables transmit checksum offload, because the 4.4 specification's revision 0 part
  leaves the transmit checksum uncomplemented (**established**, IRIX 6.5.7 source; the 6.5.30 object keeps the byte, read on
  the chip page). Behaviour of any other revision difference is **unknown**; the specification would settle it.
- **Observed revisions.** All 31 published OpenBSD boot captures of Origin 200 machines print the IOC3 as revision 1 with a
  128 KB buffer RAM (**established** for those machines, established). A published MENET PROM listing is carried as showing revision
  1 for every IOC3 on that board, and the Origin 300 IO-8 as revision 1 (**inferred**, carried). A part marked silicon revision
  C reports PCI revision 1 (carried; the two numbers are different scales). A PCI revision 0 part existed: the PROM's
  configuration diagnostic records `0xff000000` for configuration word `0x08` of such a part (carried). An Octane2 chip reads revision 1 ([Octane2 register reading](README.md#octane2-register-reading)). Revisions of classic Octane and
  Origin 2000 BaseIO chips: **unknown**, settled by a published `hinv -v` or boot capture of those machines.
- **PHY by board.** The driver finds the PHY by scanning addresses 0 to 31 and reading identifier registers 2 and 3; the
  IRIX 6.5.30 probe accepts the identifiers listed on the chip page.
  - Origin 200: National DP83840A at MII address 31, revision 1. **Established** (not read from a register map: all 31 Origin 200
    captures in the public OpenBSD dmesg archive's IP27 entries, for example numbers 6884, 6890, 7011, 7370 and 7371, print
    the PHY line at address 31, 19 with the full description string and 12 with a shorter one). Every capture is one OpenBSD
    boot, so the address is what that driver's scan found, not a board strap read.
  - Origin 300 IO-8 and the IP35 PROM path: a DP83843 at address 1, revision 0 (published OpenBSD capture of an Origin 300,
    **established** for that machine; the PROM helper hard-codes address 1, read on the chip page). Register map:
    [../dp83843/registers.md](../dp83843/registers.md).
  - Octane: ICS1890 revision 3 at address 1 in three published Linux captures (carried; transfer to the other Octane revisions
    **inferred**). Register map: [../ics1890/](../ics1890/README.md).
  - Origin 2000 BaseIO: an MC34440 PHY drawn on the board block diagram of the Origin and Onyx2 theory of operations
    (007-3439-002, figure of the BaseIO board; carried); no capture names its address. **Unknown:** the address; would be settled by a published boot capture of an Origin 2000 BaseIO.
  - CadDuo (030-1155-, a PCI card): **unknown.** No boot log of a machine with the card fitted names its PHY. A parts
    seller lists the card with 10/100 Ethernet ([SGI Depot parts list](http://sgidepot.co.uk/sgidepot/partsspares.html), a
    seller's claim, **inferred**). Would be settled by an OpenBSD or Linux boot log with a CadDuo attached, showing the PHY
    line under its `iec`.
  - DP83840A registers (National Semiconductor datasheet, version A, section 4.0 Registers, printed page 41): `0x00` basic mode
    control, `0x01` basic mode status, `0x02`/`0x03` PHY identifier, `0x04` advertisement, `0x05` link partner ability, `0x06`
    auto-negotiation expansion, `0x12` disconnect counter, `0x13` false carrier counter, `0x15` receive error counter, `0x16`
    silicon revision, `0x17` PCS configuration, `0x18` loopback, bypass and receive error mask, `0x19` PHY address, `0x1b`
    10BASE-T status, `0x1c` 10BASE-T control; the rest are reserved, and `0x14` must not be accessed. **Established** (published
    datasheet). The vendor registers' field meanings are in that datasheet's register descriptions and are not copied here.

## Configuration space and the chip window

- **What IRIX touches.** Configuration words `0x04`, `0x08`, `0x0c`, `0x40` and `0x44` only (the census on the chip page).
  **Established** for the shipped objects searched.
- **Window alias.** The IOC3 header lays the register window out so that window offsets `0x00` to `0x18` repeat the
  configuration header: identity, status and command, revision, latency, base address, then the low and high error address at
  `0x14` and `0x18`, with the interrupt status register following at `0x1c`. On an Octane2 window `0x00` to `0x10` read the
  configuration words (**established**) and `0x14` read `0x00500010` while configuration `0x14` read 0 ([Octane2 register reading](README.md#octane2-register-reading)); the error-address record format is the one in the next bullet.
- **Error address word.** Bit 0 valid, bits 4:1 the master that faulted, bit 5 more than one error, bits 31:6 address bits.
  Master numbers: 0 and 1 serial A transmit and receive, 2 and 3 serial B, 4 parallel, 8 Ethernet transmit descriptor read, 9
  and 10 transmit buffer 1 and 2 reads, 11 receive descriptor read, 12 receive buffer write. **Established** (IRIX header);
  5 to 7 and 13 to 15 are unnamed (**unknown**, silicon only).
- **`0x20` to `0x3f`.** No IRIX or OpenBSD routine reads them. Linux's Bridge driver does not pass these reads through: it
  returns the board's subsystem identity at `0x2c` (vendor `0x10a9` in the low half), the value `0x00000100` at `0x3c` (interrupt
  pin A, line 0), zero for everything else outside `0x00` to `0x10` and `0x40` to `0x44`, and ignores writes to `0x14` to
  `0x3f` and from `0x48` up (**established** as Linux's behaviour). The chip itself, on an Octane2, reads 0 at `0x14` and `0x18`, the
  base address value at `0x1c` and a repeat of `0x00` to `0x1f` at `0x20` to `0x3f` ([Octane2 register reading](README.md#octane2-register-reading)). **Unknown:** what writes there do and whether other boards' chips read the same; settled by configuration accesses on hardware.
