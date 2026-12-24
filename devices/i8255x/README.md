# Intel 8255x Ethernet controllers (82557, 82558, 82559, 82551; "eepro100", "e100", PRO/100)

The 8255x family is Intel's PCI 10/100 Ethernet controller line. Linux drives it with `eepro100` (old) and
`e100`; Windows with the Intel PRO/100 drivers. An Intel 82557 is the onboard Ethernet of the SGI Visual
Workstation 320 (see [the board page](../../platforms/visws/interrupts.md) and [the NT driver reading](../../software/visws/ethernet-and-usb-input.md)).
This page records the system control block (SCB) interrupt contract that a model of the chip has to keep.

## Sources

- *Intel 8255x 10/100 Mbps Ethernet Controller Family Open Source Software Developer Manual*, Revision 1.3,
  January 2006 (first issued January 2003 as revision 1.0; the cover reads "Revision 1.3, January 2006"). Library copy:
  `datasheets/intel-8255x-open-source-sw-dev-manual-r1.3-200601.pdf`, SHA-256
  `25380343c521f411c4ab10d4d1fc615941f42ab5604a153847977d855fc89e65`, 175 PDF pages (re-read 2026-12-17: hash and cover
  checked against the held file). Page numbers below are its printed ones. Two other copies of the same revision were read
  earlier and their bytes differ from the Library copy: a 341-page copy (SHA-256
  `0c5d54f6e3b215fc49b875c7e1a2a9c36244136a58aa93fa3d7d8c0326b417fa`, no longer held, read for the SCB interrupt bytes) and an
  Internet Archive snapshot of Intel's download address (SHA-256
  `66fc8feab0e57ca6743c857da26bc05f184641cfcbab21c69115510c9323ac76`, 175 pages). The printed numbering of the tables cited
  here is the same in the snapshot, so those citations were rechecked there; they were not re-compared page by page against
  the 341-page copy. The per-bit CSR map below does not rest on it. The manual does not carry the 82557-only differences
  everywhere; where a bit is "not in the 82557" it says so.
- *Intel 82557 Fast Ethernet PCI Bus Controller*, data sheet, order number 644346-004, October 1996 (Library:
  `datasheets/intel-82557-ethernet.pdf`, SHA-256 `8b475fb33f6a2713f7cb2a4fbeb1e57cebac7e5389e4fd26fc2fb7475ecd4205`,
  57 pages), cited as "data sheet" with its printed page or section. Reset values, device identification and byte order below come from it.
- Public Linux `drivers/net/ethernet/intel/e100.c` (Library checkout `db2ddb87143519e20a95aa36c60b36107b736a58`), for
  register names and the bit values a driver uses.
- The QEMU `hw/net/eepro100.c` model (sgi-origami `d21ddde88792`, the revision read for this page; the file is unchanged from the earlier pin `723f3c0df35a`), only to compare with the contract below.

No chip was read.

## SCB layout

The SCB is the first two dwords of the register window (manual p. 33, Table 12): the status word at offset 0 (byte 0
status of the command and receive units, byte 1 the interrupt status and acknowledge byte), the command word at
offset 2 (byte 2 command, byte 3 interrupt control), and the general pointer at offset 4. The manual advises
byte-wide accesses to the SCB, so that a command write does not disturb the interrupt-control byte (p. 33).

## Interrupt-control byte (SCB byte 3, command word bits 31 to 24)

| Fact | Grade |
|---|---|
| **Bit 25 `SI` (software interrupt) is write-only in effect.** Writing 1 generates an interrupt, writing 0 has no effect, **and reads of this bit always return 0**. So SCB byte 3 bit 1 reads 0 whatever was written. (Manual p. 37, Table 14.) | established |
| **Bit 24 `M` (mask) holds off the interrupt pin.** While 1 the chip does not assert INTA#. M takes precedence over bits 31 to 26 and over SI: writing 1 to both SI and M produces no interrupt (p. 37). | established |
| **A masked software interrupt is held, not lost.** The software-interrupt request waits while M is set; when M is cleared the interrupt propagates to the host (section 8.4, p. 137). | established |
| Whether bit 24 reads back as written is not stated in the manual. Linux reads byte 3, ORs in SI and writes it back to raise a software interrupt, noting that the mask and software-interrupt bits share one register (`e100_watchdog`); the Windows PRO/100 and SGI drivers treat a byte 3 value of 1 as "masked". Both rely on M reading back. Would be settled by writing M (byte 3 = 1) on a real 8255x and reading byte 3 back (hardware-only). | unknown (the manual is silent); inferred from the drivers |
| Bits 31 to 26 are per-source masks (CX, FR, CNA, RNR, ER, FCP), present from the 82558 on and reserved in the 82557 (p. 37). | established |

## Interrupt status and acknowledge byte (SCB byte 1)

| Fact | Grade |
|---|---|
| **Status bits are latched and are cleared only by a host acknowledge.** Writing 1 to a set status bit acknowledges it; writing 1 to a clear bit is ignored; writing 0 does nothing (pp. 34 to 35). | established |
| **The interrupt line is level-triggered and stays asserted until every pending status bit is acknowledged.** The manual says the chip "supports latched level triggered interrupts" and that the line is PCI compliant and level-triggered (p. 35; section 8.4, p. 137). A new event while the line is already asserted does not cause an additional interrupt (p. 34). Acknowledging does not have to clear every bit in one write. | established |
| Status bit 10 of the status word (byte 1 bit 2, value `0x04`) is `SWI`, the software-interrupt status bit. It is set after SI is written and is cleared by acknowledging it; "setting the corresponding bit in the SCB Status word de-asserts the interrupt line" (p. 35; section 8.4, p. 137). Linux names it `stat_ack_sw_gen`. | established |
| How many PCI clocks pass between the last acknowledge write and INTA# falling is not given. | unknown: would be settled by a logic-analyser capture of INTA# on a real card |

## Model needs

An 8255x model needs: byte 3 bit 1 reading 0; bit 0 reading back as written (unknown; the manual is silent, see the interrupt-control byte); a masked software interrupt
kept pending and delivered when the mask clears; a single 32-bit write that carries mask bit and acknowledge byte
accepted; and INTA# asserted while any unacknowledged status bit remains and the mask is clear.

The QEMU `hw/net/eepro100.c` model keeps the acknowledge (write-one-to-clear), the held software interrupt and the mask
rule: a write to byte 3 raises the software-interrupt status bit when bit 1 is set, and a later clear of M delivers it.
It differs in one place: it stores byte 3 as written and returns it on a read, so a read after a write of SI reads bit 1 as
one where the manual says zero (p. 37, Table 14). A driver that reads byte 3 and writes it back, as Linux does, then
raises a second software interrupt it did not ask for. The Visual Workstation machine wraps the model's register reads and
clears that bit on a read (`hw/i386/sgi/sgi-i82557.c`). The model's per-source mask test covers only status bits 7 to 4: status bits 3 to 0 (MDI, SWI, the reserved bit 1, FCP) pass
whatever byte 3 holds, so the ER and FCP masks (byte 3 bits 3 and 2) have no effect, a model approximation that no guest here depends on.

## Register window

The window is the control/status register block, six dwords, I/O or memory mapped (data sheet section 5.3.1 and Table 9,
printed p. 39; established). It starts with the SCB: status byte at `0x00`, interrupt status and acknowledge byte at `0x01`,
command byte at `0x02`, interrupt-control byte at `0x03`, general pointer at `0x04`. Then the PORT register at `0x08`, the flash control word at
`0x0c`, the EEPROM control bytes at `0x0e` and `0x0f`, the MDI control dword at `0x10` and the early receive DMA byte count at `0x14`
(Linux `struct csr`, checked against Table 9; established for the offsets). Bit meanings below are software expectations from Linux `e100.c`
unless the data sheet is named; a bit the driver never uses is left out rather than guessed.

| Register | What the driver relies on | Grade |
|---|---|---|
| Status byte `0x00` | RU state field `0x3c`: `0x08` no resources, `0x10` ready. The driver does not name the CU state bits. The manual (Table 13, printed p. 36) gives CU status in bits 7:6 (0 idle, 1 suspended, 2 low-priority-queue active, 3 high-priority-queue active) and RU status in bits 5:2 (0 idle, 1 suspended, 2 no resources, 4 ready, the rest reserved), bits 1:0 reserved. | established (manual) for the driver use |
| Status/acknowledge byte `0x01` | `0x04` software interrupt, `0x10` RU not ready, `0x20` CU left active, `0x40` frame received, `0x80` CU command done. The driver treats `0x00` as "not ours" and `0xff` as "card absent". Bit 3 is unnamed in the driver; the manual names it MDI (status word bit 11, set when an MDI cycle ends and only if MDI control bit 29 enables it), and bit 0 FCP (word bit 8, flow-control pause, 82558 and later; Table 13, printed p. 35). | established for the acknowledge rules above |
| Command byte `0x02` | RU command in the low nibble: `0` no-op, `1` start, `6` load RU base. CU command in the high nibble: `0x10` start, `0x20` resume, `0x40` dump address, `0x50` dump statistics, `0x60` load CU base, `0x70` dump and reset statistics. The driver waits for the byte to read zero before the next command. | established |
| Interrupt-control byte `0x03` | `0x01` mask all, `0x02` raise a software interrupt. Other bits are in the contract above. | established (manual) for the values |
| PORT `0x08` | Low nibble selects the function: `0` software reset, `1` self test, `2` selective reset. For the self test the other bits carry the host address of an eight-byte area holding a signature word and a result word (the driver writes `1` ORed with the start of its DMA block, clears the signature, sets the result to all ones, waits 10 ms and takes a zero result with a non-zero signature as a pass); that the address field is bits 31 to 4 is inferred from the block's alignment. Data sheet Table 8 (printed p. 38) names the same commands and adds a PORT dump. | established for the reset effects; inferred for the address field |
| Flash control `0x0c` | Not used by Linux. The 82557 data sheet says the register enables writes to an external flash (Table 9); the developer manual's register map (Table 11, printed p. 32) marks the lower word at offset `0x0c` reserved. Bits unknown. | unknown |
| EEPROM control `0x0e` | `0x01` serial clock, `0x02` chip select, `0x04` data in to the EEPROM, `0x08` data out from it. Byte `0x0f` is unused by the driver. The driver bit-bangs the serial protocol, checking that the words sum to `0xBABA`. | established |
| MDI control `0x10` | Data in bits 15 to 0, PHY register in bits 20 to 16, PHY address in bits 25 to 21, write command `0x04000000`, read command `0x08000000`, ready bit `0x10000000`. The driver polls ready before and after each command. | established |
| Early receive count `0x14` | Not used by Linux. Read-only; it mirrors the internal receive DMA byte count: bits 10:3 hold the count (8-byte granularity, bits 2:0 read 0), bits 13:11 are reserved and zero; the manual does not describe bits 31:14 (manual section 6.3.6, Table 27, printed pp. 51 to 52). It reloads with the next receive buffer's size and counts down as the DMA passes frame bytes (same section). | established (manual) for the fields named; unknown for bits 31:14, which the manual does not describe; a register read on a real part would settle them (hardware-only) |
| Offset `0x18` | Not used by Linux. Outside the 82557's six-dword window (Table 9, printed p. 39), and the developer manual says the early receive interrupt register is not present on the 82557 (section 6.3.7, printed p. 52). The data sheet's text (section 5.3.1, printed p. 38) names an "Early Receive Interrupt Byte Control register" among eight registers; Table 9 also has eight, so that is the byte count register at `0x14` (inferred). Byte lanes holding the early receive interrupt byte (not on the 82557), the flow-control threshold and Xon/Xoff bytes and a PMDR byte (manual Table 28, printed p. 52). The early receive byte is a length X in 8-byte units; zero disables the early interrupt, otherwise the chip interrupts about X units before the end of a length-typed frame and reports it in an "ER bit in the SCB" (manual section 6.3.7, printed pp. 52 to 53); the status word table (Table 13) lists no ER bit, so which status bit carries it is unknown, and a register read on an 82558 or later part with the early interrupt enabled would settle it. The other three bytes are not described here. | established that they exist (manual); unknown for bits |

The MDI control dword also has an interrupt-enable bit 29 (the chip raises the SCB status MDI interrupt when a read or write ends) and a two-bit opcode in bits 27:26, `01` write and `10` read (manual Table 26, printed p. 50; established). Unknown: the per-bit meaning of the 82557 flash control word and of byte `0x0f`, which the manual's EEPROM control register (bits 23:16 only) does not define. A read of those bytes on a real chip would settle them.

## Reset values

Established (data sheet, Table 8, printed p. 38): a hardware reset resets all internal registers; a software reset (PORT write of `0`) resets all internal registers except the PCI configuration registers; a selective reset (PORT write of `2`) keeps configuration and loses all other setup; a self test (PORT write of `1` with an address) runs a selective reset first and a software reset after. After reset the chip is in an operational default state but cannot transmit or receive until a Configure command is issued (section 5.2). The PCI device ID is `0x1229` and vendor `0x8086`, revision 02h for the 82557C, with the subsystem fields zero unless an EEPROM supplies them (section 8.2, p. 53). Unknown: individual CSR reset values. Would be settled by the developer manual or a register read on a real chip.

## Bring-up sequence

Established (Linux `e100_hw_init`, `e100_up`). Allocate the receive and command lists, then: selective reset, wait 20 microseconds, software reset, wait 20 microseconds, mask the interrupt line (it is unmasked after reset). Run the PORT self test with a host buffer address, wait 10 ms and check the signature and result words. Initialise the PHY, load the command-unit and receive-unit base addresses (SCB commands with a zero base), load microcode where the stepping needs it, then run Configure and Individual Address Setup commands, dump and reset the statistics counters, and leave interrupts masked. After that the driver sets the multicast list, starts the receive unit, requests the interrupt and unmasks. The chip does not answer PCI configuration cycles until it has read its EEPROM after reset; it retries them (data sheet section 8.3, p. 54).

## DMA and descriptor formats

Established (Linux `e100.c`). Everything is a list in host memory linked by 32-bit bus addresses.

- A command block (CB) has a 16-bit status (`0x8000` complete, `0x2000` ok), a 16-bit command (opcode in the low bits, `0x2000` interrupt on completion, `0x4000` suspend, `0x8000` end of list), a 32-bit link to the next CB, then a payload. Opcodes: `0` no-op, `1` individual address setup, `2` configure, `3` multicast setup, `4` transmit, `5` microcode, `6` dump, with the `0x08` (flexible mode) and `0x10` (CRC supplied from frame memory, not computed by the controller) flag bits on transmit.
- A transmit CB's payload is a transmit buffer descriptor array address, a byte count, a threshold, a descriptor count and one inline buffer descriptor (address and size).
- A receive frame descriptor (RFD) is a 16-bit status, a 16-bit command, a 32-bit link, a 32-bit RBD pointer, a 16-bit actual size and a 16-bit size, followed by the frame.
- The configure payload is 22 bytes of bit fields (FIFO limits, DMA maximums, promiscuous, broadcast disable, multicast-all, flow control and others).

## Byte order

Established (data sheet pin description): the chip uses little-endian byte ordering on the PCI bus, AD0 to AD7 carrying the least significant byte. Descriptors are little-endian words in host memory (Linux declares the fields `__le16` and `__le32`); the chip has no swap control. A big-endian host swaps in software or through its bridge's byte-lane rules. Established for the descriptors.

## Error behaviour

- A CB or RFD's status word carries completion and ok bits; the chip posts the status of the command and receive units in SCB status bytes and raises the interrupt causes in byte 1 (interrupt contract above). Established for the SCB (manual). Linux tests only the complete (`0x8000`) and ok (`0x2000`) bits of a CB or RFD status.
  The manual's tables give the rest (established, manual Revision 1.3). Transmit command block: C (bit 15) means the transmit DMA finished with the frame, not that it reached the wire; OK (bit 13) is always set with C; U (bit 12) means an underrun happened on this or an earlier frame since the last status update, and the transmit underrun counter also counts it; bits 11:0 are zero (printed p. 83). Receive frame descriptor status (Table 52, printed pp. 101 to 102): bit 11 CRC error in an aligned frame, bit 10 alignment error, bit 9 out of buffer space, bit 8 DMA overrun failure to get the bus, bit 7 frame too short (under 64 bytes with CRC), bit 5 type frame (type/length field 0 or above 1500), bit 4 receive error (RX_ER seen during the frame, which also bumps the CRC error counter), bit 2 no address match, bit 1 individual-address mismatch (set for multicast and broadcast), bit 0 receive collision on the 82557 and 82558 and a TCO indication on later parts; bits 12, 6 and 3 are reserved. Bits 11, 10, 8, 7 and 4 can be set only in the save-bad-frames mode.
- The receive unit goes to "no resources" when it runs out of RFDs (`0x08` in the SCB status byte, Linux `rus_no_res`) and must be restarted by the driver. Established.

## Timing and ordering

Established. Ordering that matters: write a command byte, not the whole command word, so the interrupt-control byte is not disturbed (SCB layout, above); acknowledge by writing the status byte back; the chip raises an interrupt after a CB marked interrupt-on-completion completes. Linux waits for the SCB command byte to read zero (the previous command accepted) before it writes the general pointer and the next command. The delay from the last acknowledge to INTA# falling is unknown ([Interrupt-status byte](#interrupt-status-and-acknowledge-byte-scb-byte-1)).

## Revision differences

- The 82557C (section 8.2) presents revision `0x02` whatever its EEPROM holds, and can have its device and vendor id and subsystem id loaded from EEPROM words `0x0a` to `0x0c` (data sheet p. 53). The data sheet marks the registers that changed from the 82557B. Established (data sheet, as cited above).
- Later parts (82558, 82559, 82551, ICH LAN) add the per-source interrupt masks and the 82559-specific features; the interrupt page notes bits that are "not in the 82557". Linux selects microcode by PCI revision: `0x08` (82559 D101M) and `0x09` (D101S) load optional CPUSaver images, and `0x0f` and `0x10` (82551) load the D102E image, which also fixes B-step inline receive bugs, and fail initialisation without it, whatever the stepping within those revisions. ICH parts and every other revision, including `0x0c` to `0x0e`, load none (Linux `e100_request_firmware`). Established.

## Algorithms

The chip filters multicast with a perfect-match list, not a hash: the Multicast Setup command carries a byte count followed by that many bytes of six-byte addresses (up to 64 addresses in Linux), and the Configure command's multicast-all bit accepts every multicast frame. Established (Linux `e100_multi`, `e100_set_multicast_list`). The chip also keeps on-chip statistical counters it dumps to host memory on a Dump Statistical Counters command (data sheet Table 10 lists them).

## Errata and driver workarounds

Software expectations from Linux `e100.c`; no vendor errata sheet is held.

- 82557 (PCI revisions `0x00` to `0x02`, steppings D100 A to C): every 2 seconds, link change or not, the driver reissues the Configure and Multicast Setup commands "to workaround a 557 lock up" (`e100_watchdog`, `e100_set_multicast_list`).
- ICH LAN parts at 10 Mbit half duplex need a software workaround for a transmit hang.
- Microcode loads depend on the PCI revision ([Revision differences](#revision-differences)).
- The PRO/100 and SGI drivers read byte 3 of the SCB as "masked" ([Interrupt-control byte](#interrupt-control-byte-scb-byte-3-command-word-bits-31-to-24)).

## Board wiring

On the Visual Workstation 320 the 82557 sits on Lithium bridge A at device 3 and raises INTA to interrupt line 3 (inferred from software; [Visual Workstation interrupt routing](../../platforms/visws/interrupts.md#the-path)). The MII connects to a PHY on the board; which PHY, and the board's EEPROM contents and LED wiring, are unknown. A photograph of the board or the NT driver's INF would settle the PHY. See also the NT driver reading ([Ethernet and USB input](../../software/visws/ethernet-and-usb-input.md)).

## Software expectations

Inferred from software, from the held driver builds: the SGI NT driver (`sgincen5.sys`) and the Intel builds test interrupt delivery at start-up by setting the software-interrupt bit, waiting up to 0.5 s for the interrupt routine to clear a flag, then restoring byte 3. They return "not mine" from the interrupt routine when byte 3 is non-zero. Details and addresses: [Ethernet and USB input](../../software/visws/ethernet-and-usb-input.md#1-the-8255x-system-control-block-byte-3-and-interrupt-delivery).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register window](#register-window) and [SCB layout](#scb-layout) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupt-control byte](#interrupt-control-byte-scb-byte-3-command-word-bits-31-to-24) and [Interrupt status and acknowledge byte](#interrupt-status-and-acknowledge-byte-scb-byte-1) |
| DMA and descriptor formats | [DMA and descriptor formats](#dma-and-descriptor-formats) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) and [Model needs](#model-needs) |
| pixel formats and arithmetic | Not applicable: a network controller moves frames and carries no pixel data |
| algorithms | [Algorithms](#algorithms) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at d24b4d56c5cb on 2026-12-24: 13 gaps fixed, 8 hardware-only, 13 model approximations listed below.

- Byte 3 bit 1 (SI) reads back as written; the page says it reads 0. Only the Visual Workstation wrapper clears it on reads.
- Byte 3 bit 0 (M) reads back as written; the page leaves read-back unknown.
- A 32-bit write at SCB offset 0 stores the bytes but does not acknowledge, raise a software interrupt or re-evaluate the interrupt line; the model logs "missing". The page's model needs require that write to be accepted.
- The mask test covers status bits 7 to 4 only, so the ER and FCP masks (byte 3 bits 3 and 2) have no effect.
- CSR reset values are zero, except MDI control, which is set to PHY address 1; the page calls CSR reset values unknown.
- The PORT self test reports a pass at once, without the internal selective and software resets that Table 8 says it runs.
- PORT dump (command 3) is not implemented and logs "missing".
- Each selective reset rewrites the EEPROM's MAC address, ID, PHY id and checksum words (and word 5 as 0x0100 on the 82557B and C); the page calls the board's EEPROM contents unknown.
- MDI answers only PHY address 1 and returns fixed PHY register defaults; the page calls the board's PHY unknown.
- A 32-bit write to offset 0x0c takes bits 23:16 as the EEPROM control byte and does not act on bits 15:0; the page calls the flash bits unknown.
- The early receive count at 0x14 is not modelled: reads return the last value written, not a DMA byte count.
- Offsets 0x1c and 0x1d (general control, general status) are answered, status reading 0x07, though Table 9 gives the 82557 window as six dwords.
- The model's `i82557c` presents revision 0x03; the page says the 82557C presents 0x02 (data sheet section 8.2).
