# Intel 8255x Ethernet controllers (82557, 82558, 82559, 82551; "eepro100", "e100", PRO/100)

The 8255x family is Intel's PCI 10/100 Ethernet controller line. Linux drives it with `eepro100` (old) and
`e100`; Windows with the Intel PRO/100 drivers. An Intel 82557 is the onboard Ethernet of the SGI Visual
Workstation 320 (see [the board page](../../platforms/visws/interrupts.md) and [the NT driver reading](../../software/visws/ethernet-and-usb-input.md)).
This page records the system control block (SCB) interrupt contract that a model of the chip has to keep.

## Source

*Intel 8255x 10/100 Mbps Ethernet Controller Family Open Source Software Developer Manual*, Revision 1.3,
January 2006 (first issued January 2003 as revision 1.0). Intel publishes it as a PDF; the copy read has
SHA-256 `0c5d54f6e3b215fc49b875c7e1a2a9c36244136a58aa93fa3d7d8c0326b417fa` (341 pages). Page numbers below are the
manual's printed ones. Public Linux `drivers/net/ethernet/intel/e100.c` is used to check the register names.
No chip was read. The manual does not carry the 82557-only differences everywhere; where a bit is "not in the 82557"
it says so.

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
| Whether bit 24 reads back as written is not stated in the manual. Linux reads byte 3, ORs in SI and writes it back to raise a software interrupt, noting that the mask and software-interrupt bits share one register (`e100_watchdog`); the Windows PRO/100 and SGI drivers treat a byte 3 value of 1 as "masked". Both rely on M reading back. | software expectation; inferred for the chip |
| Bits 31 to 26 are per-source masks (CX, FR, CNA, RNR, ER, FCP), present from the 82558 on and reserved in the 82557 (p. 37). | established |

## Interrupt status and acknowledge byte (SCB byte 1)

| Fact | Grade |
|---|---|
| **Status bits are latched and are cleared only by a host acknowledge.** Writing 1 to a set status bit acknowledges it; writing 1 to a clear bit is ignored; writing 0 does nothing (pp. 34 to 35). | established |
| **The interrupt line is level-triggered and stays asserted until every pending status bit is acknowledged.** The manual says the chip "supports latched level triggered interrupts" and that the line is PCI compliant and level-triggered (p. 35; section 8.4, p. 137). A new event while the line is already asserted does not cause an additional interrupt (p. 34). Acknowledging does not have to clear every bit in one write. | established |
| Status bit 10 of the status word (byte 1 bit 2, value `0x04`) is `SWI`, the software-interrupt status bit. It is set after SI is written and is cleared by acknowledging it; "setting the corresponding bit in the SCB Status word de-asserts the interrupt line" (p. 35; section 8.4, p. 137). Linux names it `stat_ack_sw_gen`. | established |
| How many PCI clocks pass between the last acknowledge write and INTA# falling is not given. | unknown: would be settled by a logic-analyser capture of INTA# on a real card |

## Model needs

An 8255x model needs: byte 3 bit 1 reading 0; bit 0 held and reading back as written; a masked software interrupt
kept pending and delivered when the mask clears; a single 32-bit write that carries mask bit and acknowledge byte
accepted; and INTA# asserted while any unacknowledged status bit remains and the mask is clear.

## Register window

Software expectation, from Linux `e100.c` (`struct csr`) and checked against the 82557 data sheet's description of eight control/status registers. The window starts with the SCB: status byte at `0x00`, interrupt status and acknowledge byte at `0x01`, command byte at `0x02`, interrupt-control byte at `0x03`, general pointer at `0x04`. Then the PORT register at `0x08` (dword), the flash control word at `0x0c`, the EEPROM control bytes at `0x0e` and `0x0f`, the MDI control dword at `0x10` and the early receive DMA count at `0x14`. Per-bit definitions are in the manual (rev 1.3), which is not held; the SCB bytes the interrupt contract needs are above. Unknown: the full per-bit map. Would be settled by the open-source developer manual, which the Library does not hold, or by reading `e100.c`'s bit definitions line by line (not done).

## Reset values

Established (data sheet, Table 8, printed p. 38): a hardware reset resets all internal registers; a software reset (PORT write of `0`) resets all internal registers except the PCI configuration registers; a selective reset (PORT write of `2`) keeps configuration and loses all other setup; a self test (PORT write of `1` with an address) runs a selective reset first and a software reset after. After reset the chip is in an operational default state but cannot transmit or receive until a Configure command is issued (section 5.2). The PCI device ID is `0x1229` and vendor `0x8086`, revision 02h for the 82557C, with the subsystem fields zero unless an EEPROM supplies them (section 8.2, p. 53). Unknown: individual CSR reset values. Would be settled by the developer manual or a register read on a real chip.

## Bring-up sequence

Software expectation (Linux `e100_hw_init`, `e100_up`). Allocate the receive and command lists, then: selective reset, wait 20 microseconds, software reset, wait 20 microseconds, mask the interrupt line (it is unmasked after reset). Run the PORT self test with a host buffer address, wait 10 ms and check the signature and result words. Initialise the PHY, load the command-unit and receive-unit base addresses (SCB commands with a zero base), load microcode where the stepping needs it, then run Configure and Individual Address Setup commands, dump and reset the statistics counters, and leave interrupts masked. After that the driver sets the multicast list, starts the receive unit, requests the interrupt and unmasks. The chip does not answer PCI configuration cycles until it has read its EEPROM after reset; it retries them (data sheet section 8.3, p. 54).

## DMA and descriptor formats

Software expectation (Linux `e100.c`). Everything is a list in host memory linked by 32-bit bus addresses.

- A command block (CB) has a 16-bit status (`0x8000` complete, `0x2000` ok), a 16-bit command (opcode in the low bits, `0x2000` interrupt on completion, `0x4000` suspend, `0x8000` end of list), a 32-bit link to the next CB, then a payload. Opcodes: `0` no-op, `1` individual address setup, `2` configure, `3` multicast setup, `4` transmit, `5` microcode, `6` dump, with `0x08` and `0x10` flag bits on transmit.
- A transmit CB's payload is a transmit buffer descriptor array address, a byte count, a threshold, a descriptor count and one inline buffer descriptor (address and size).
- A receive frame descriptor (RFD) is a 16-bit status, a 16-bit command, a 32-bit link, a 32-bit RBD pointer, a 16-bit actual size and a 16-bit size, followed by the frame.
- The configure payload is 22 bytes of bit fields (FIFO limits, DMA maximums, promiscuous, broadcast disable, multicast-all, flow control and others).

## Byte order

Established (data sheet pin description): the chip uses little-endian byte ordering on the PCI bus, AD0 to AD7 carrying the least significant byte. Descriptors are little-endian words in host memory (Linux declares the fields `__le16` and `__le32`); the chip has no swap control. A big-endian host swaps in software or through its bridge's byte-lane rules. Software expectation for the descriptors.

## Error behaviour

- A CB or RFD's status word carries completion and ok bits; the chip posts the status of the command and receive units in SCB status bytes and raises the interrupt causes in byte 1 (interrupt contract above). Established for the SCB (manual); the per-status error bits of a CB were not recorded here. Unknown, would be settled by the developer manual.
- The receive unit goes to "no resources" when it runs out of RFDs (`0x08` in the SCB status byte, Linux `rus_no_res`) and must be restarted by the driver. Software expectation.

## Timing and ordering

Software expectation. Ordering that matters: write a command byte, not the whole command word, so the interrupt-control byte is not disturbed (SCB layout, above); acknowledge by writing the status byte back; the chip raises an interrupt after a CB marked interrupt-on-completion completes. Linux waits for the SCB command byte to read zero (the previous command accepted) before it writes the general pointer and the next command. The delay from the last acknowledge to INTA# falling is unknown ([Interrupt-status byte](#interrupt-status-and-acknowledge-byte-scb-byte-1)).

## Revision differences

- The 82557C (section 8.2) presents revision `0x02` whatever its EEPROM holds, and can have its device and vendor id and subsystem id loaded from EEPROM words `0x0a` to `0x0c` (data sheet p. 53). The data sheet marks the registers that changed from the 82557B.
- Later parts (82558, 82559, 82551, ICH LAN) add the per-source interrupt masks and the 82559-specific features; the interrupt page notes bits that are "not in the 82557". Linux selects microcode by stepping; the D102E microcode contains fixes for B-step inline receive bugs. Software expectation.

## Algorithms

The chip filters multicast with a perfect-match list, not a hash: the Multicast Setup command carries a byte count followed by that many bytes of six-byte addresses (up to 64 addresses in Linux), and the Configure command's multicast-all bit accepts every multicast frame. Software expectation (Linux `e100_multi`, `e100_set_multicast_list`). The chip also keeps on-chip statistical counters it dumps to host memory on a Dump Statistical Counters command (data sheet Table 10 lists them).

## Errata and driver workarounds

Software expectations from Linux `e100.c`; no vendor errata sheet is held.

- 82557 (all steppings up to D100 C): after a link change the driver issues a multicast command "to workaround a 557 lock up".
- ICH LAN parts at 10 Mbit half duplex need a software workaround for a transmit hang.
- ICH parts load no microcode; 82559 D101M and D101S and 82551 load CPUSaver microcode; the D102E image also carries B-step inline-receive fixes and must load.
- The PRO/100 and SGI drivers read byte 3 of the SCB as "masked" ([Interrupt-control byte](#interrupt-control-byte-scb-byte-3-command-word-bits-31-to-24)).

## Board wiring

On the Visual Workstation 320 the 82557 sits on Lithium bridge A at device 3 and raises INTA to interrupt line 3 ([Visual Workstation interrupt routing](../../platforms/visws/interrupts.md#the-path)). The MII connects to a PHY on the board; which PHY, and the board's EEPROM contents and LED wiring, are unknown. A photograph of the board or the NT driver's INF would settle the PHY. See also the NT driver reading ([Ethernet and USB input](../../software/visws/ethernet-and-usb-input.md)).

## Software expectations

The SGI NT driver (`sgincen5.sys`) and the Intel builds test interrupt delivery at start-up by setting the software-interrupt bit, waiting up to 0.5 s for the interrupt routine to clear a flag, then restoring byte 3. They return "not mine" from the interrupt routine when byte 3 is non-zero. Details and addresses: [Ethernet and USB input](../../software/visws/ethernet-and-usb-input.md#1-the-8255x-system-control-block-byte-3-and-interrupt-delivery).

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
