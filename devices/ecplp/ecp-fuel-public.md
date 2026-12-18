# Fuel parallel port: who owns the ECP FIFO, and what public drivers expect of an ECP test-mode FIFO

The Fuel's ECP FIFO is a byte register in the IOC3's SuperIO aperture, separate from the IOC3's own parallel DMA registers; the
public drivers expect a test-mode FIFO to return bytes in the order written, and no public source says what a write to a
full test-mode FIFO does.

Grades follow [AGENTS.md](../../AGENTS.md). A statement of what a public driver does is read from that file at the version
named (**established** as a statement about the driver); what it implies about the Fuel's hardware is **inferred**. This page
does not repeat the register layout or the rule for byte positions inside a word, which are on
[the IOC3 coverage page](../ioc3/coverage.md) (its first section) and
[the chip page](../ioc3/README.md); the controller part that the Fuel's board photographs show is on
[the TL16PIR552 page](../tl16pir552/README.md). The IRIX parallel-port driver object `ecpplp.o` is read on the chip pages.

## 1. Who owns the FIFO

| Fact | Grade | Source |
|---|---|---|
| The Fuel has one 25-pin parallel connector that supports EPP and ECP modes. The guide does not name the controller. | established (manual) | SGI, *Fuel Visual Workstation Hardware User's Guide*, 007-4480-001, printed pages 28 and 125 (PDF pages 48 and 145) |
| The Linux IOC3 header defines parallel DMA registers as 32-bit words at IOC3 offsets `0x80` to `0x98` (buffer address high and low, a count and flags word, a control word, and the same three for the second context), and defines the byte registers `pp_dcr`, `pp_dsr`, `pp_data`, `pp_ecr`, `pp_cfgb` and `pp_fifa` in the SuperIO structure that starts at `0x20000`. In that C layout the ECP trio sits at `0x20159` to `0x2015b`. The generic byte-bus device-select windows start at `0x80000`, so the FIFO is not in one of them. | established (driver header) | Linux `arch/mips/include/asm/sn/ioc3.h` at `db2ddb871435`: the DMA words and the SuperIO structure around its `pp_` fields, `IOC3_SIO_BASE`, and the byte-bus comment block |
| The Linux offsets differ from IRIX's by an exclusive-or with 3 inside each 32-bit word, so IRIX's FIFO, configuration B and extended control registers are `0x20158`, `0x20159` and `0x2015a`. | established (agreement of the IRIX driver and the header) | [IOC3 coverage](../ioc3/coverage.md) |
| An IOC3 with a SuperIO chip attached supplies a serial and a parallel port. The Linux commit that added the IOC3 MFD driver (`mfd: ioc3: Add driver for SGI IOC3 chip`, `0ce5ebd24d25`, 2020-01-09) says so in its message ("It also supports connecting a SuperIO chip for serial and parallel interfaces"), and OpenBSD's IOC3 attach enables both a parallel child and the SuperIO block for the default IP35 case (the case that includes the Fuel): `ioc_attach` in `sys/arch/sgi/pci/ioc.c` and the `IOCDEV_LPT` and `IOC3_IRQ_LPT` ("parallel port passthrough") definitions in `iocreg.h`, at `7011342f6a72`. | the OpenBSD part established as driver behaviour; the Linux commit message read in the Linux tree at `0ce5ebd24d25` (established as that driver's statement; it names the SuperIO chip, not the Fuel) | |
| So the FIFO is owned by the SuperIO function behind the IOC3, not by the IOC3's DMA engine, and a Fuel's parallel transfer uses both: bytes through the FIFO register and descriptors through the DMA words. | inferred | the register split above; no source states the Fuel's wiring |
| The part: public photographs of a revision B Fuel board show a TL16PIR552, which has a 16-byte ECP FIFO ([the TL16PIR552 page](../tl16pir552/README.md)). Whether a revision G board uses it, or any other part, is not shown. | inferred for revision G (board similarity, not established; see the part page) | no readable schematic or chip marking of revision G is held |

## 2. What public drivers expect of an ECP test-mode FIFO

These are expectations of generic PC-style ECP controllers, not measurements of the IOC3 on a Fuel.

- **NetBSD** `sys/dev/ic/atppc.c`, `atppc_detect_fifo` (the file's own comment says the probe is taken directly from FreeBSD), at
  `07004b2a9dac`. It puts ECR in PS/2 mode with the service interrupt masked (line 498), sets the control register for the
  reverse direction (499), enters test mode (501), flushes by reading the FIFO until the ECR empty bit is set, up to 1024
  reads (504 to 517), then writes the bytes `0, 1, 2, ...` one at a time and reads ECR after each write, recording the
  service-interrupt threshold and stopping when the full bit is set; the count written is the depth (524 to 537). It then
  changes the direction, rewrites ECR with test mode while the FIFO still holds data (544 to 550), and reads every byte back,
  failing unless each equals the byte written in the same order (553 to 560); it also fails if the empty bit is set before
  the last byte (569 to 574). `sys/dev/ic/atppcreg.h` puts the FIFO and configuration A at base `+0x400`, configuration B at
  `+0x401` and ECR at `+0x402` (lines 43 to 47) and defines test mode as the ECR value `0xd0` (mode 6 in bits 7:5, plus bit 4).
- **Linux** `drivers/parport/parport_pc.c` at `db2ddb871435`, `parport_ECP_supported`. It writes ECR with SPP mode (comment
  "Reset FIFO", line 1596) and then test mode (1597) and writes `0xaa` while the ECR full bit is clear, up to 1024 times, to
  find the depth (1598 to 1599). The write-threshold probe reads the FIFO without looking at the byte (1617 to 1622). The read
  threshold probe re-enters through PS/2 mode (comment "Reset FIFO and enable PS2", 1636), reverses the direction, enters test
  mode again and writes `0xaa` at most the measured depth (1638 to 1645). It never compares returned bytes.
- **What both settle:** a test-mode FIFO is expected to return bytes in the order written, and software treats the ECR full
  bit as "stop writing". **What neither settles:** both stop before writing to a full FIFO (NetBSD checks full after each write,
  Linux before each), so neither shows what a write to an already full FIFO does. The NetBSD probe re-enters test mode with data
  queued but does not compare data across the PS/2 transition, so the reset effect of a mode change on stored bytes is not
  shown either; Linux calls its mode writes FIFO resets but does not read them back. For a TL16PIR552 the datasheet states that in
  test mode the FIFO does not stop when full or empty and its address counters wrap, and that reads return bytes in the order
  written, but not which byte survives a write to a full FIFO ([TL16PIR552 page](../tl16pir552/README.md)); that is the
  datasheet for that part, not a measurement of a Fuel.

## Not settled

See [the part page's revision G section](../tl16pir552/README.md#revision-g-and-the-ecp-fifo-owner): the part and wiring of a revision G board, the FIFO
depth, reset and status behaviour on the fitted part, and what a write to a full test-mode FIFO does.

## Sources

- SGI, *Fuel Visual Workstation Hardware User's Guide*, 007-4480-001, printed pages 28 and 125.
- Linux `arch/mips/include/asm/sn/ioc3.h` and `drivers/parport/parport_pc.c` at `db2ddb87143519e20a95aa36c60b36107b736a58`.
- NetBSD `sys/dev/ic/atppc.c` and `atppcreg.h` at `07004b2a9dac23a1cdd33b76dc45b65be56c6f1f`.
- OpenBSD `sys/arch/sgi/pci/ioc.c` and `iocreg.h` at `7011342f6a72`.
- Linux commit `0ce5ebd24d25` (`mfd: ioc3: Add driver for SGI IOC3 chip`, 2020-01-09), message read in the Linux tree.
