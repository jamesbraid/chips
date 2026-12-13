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
