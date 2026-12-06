# L1 console and L1-to-L2 connectors of the IP53 family

Which rear-panel connector of an Origin 350, Onyx 350, Tezro and Onyx 4 host reaches the L1 controller as the operator console, which is the USB connector that joins the L1 to an optional L2, and which are ordinary serial ports. The guides separate the three; none describes the electrical route inside the module.

Evidence is published SGI manuals only, graded per [AGENTS.md](../../AGENTS.md). Page numbers are the printed numbers; the Origin 350, Onyx 350, Tezro tower and Tezro rack pages were re-read for this page. The Onyx 4 row is carried from a prior note and was not re-read.

| Product and manual | What the manual states (established) | Not stated |
|---|---|---|
| Origin 350, *Server System User's Guide*, 007-4566-001, pp. 51 to 52, Figure 1-30 | Attach a PC with a null-modem serial cable to the CONSOLE port of the base compute module. The system console shows L1 status and accepts L1 commands at 38,400 baud, 8 data bits, no parity, 1 stop bit, hardware flow control (RTS/CTS). The drawing labels CONSOLE and L1 PORT as separate connectors. | That L1 PORT carries the operator console, or that the two connectors are interchangeable. |
| Onyx 350, *Visualization System User's Guide*, 007-4632-001, p. 51 (Table 3-1), p. 62 (Figure 3-6 and text), p. 53 (Figure 3-2) | The base module's L1 console port is a DB-9 serial port, "console and diagnostic port", that connects a system console to the L1 controller. The USB type B "L1 port" connects the L1 to an optional L2. Serial ports 0 to 4 are separate DB-9 RS-232/RS-422 ports. The block diagram shows a PIC ASIC on the PCI path and lists the L1's system console and L1-to-L2 USB connections. | PIC revision, which head the PIC serves, its registers or its interrupt routes; identical wiring for every configuration. |
| Tezro tower, *Visual Workstation Hardware User's Guide: Tower Configuration*, 007-4564-001, pp. 32 to 33, Figure 2-7 | The I/O daughtercard has "one L1 diagnostic port (USB-B)" and "one console port (DB9)" besides two DB-9 serial ports. The figure labels them L1 PORT, IOIOI 1, IOIOI 2 and CONSOLE. | The route from the DB-9 console port to the L1. |
| Tezro rack, *Visual Workstation Hardware User's Guide: Rackmount Configuration*, 007-4643-003, pp. 24 to 25 | Each enclosure has a DB-9 console port described as "console and diagnostic port" that connects a system console to the L1 controller, and a USB type B L1 port that "is not used". The first enclosure also has serial port 1; the serial daughtercard (serial ports 2 to 4, PS/2) is not offered in the second enclosure. | PIC revision, widget or head ownership, registers, interrupts. |
| Onyx4 UltimateVision, *User's Guide*, 007-4634-002, printed pp. 1, 2, 20 and 23 (carried, not re-read) | G2N is a compute brick without boot I/O that attaches to a host over NUMAlink; G2 attaches over XIO; IO9 sits in the host boot module at bus 1, slot 1. | A console connector for a particular host: use the host's own guide. |

What this means for a model of the L1 endpoint, read as inference from the above: the operator console is a DB-9 connector to the L1 on Origin 350, Onyx 350 and both rack enclosures of a Tezro, distinct from the USB-B connector to an L2 and from the ordinary serial ports. For the Tezro tower the guide labels the same connector classes without saying how the console reaches the L1. The manuals do not establish that a UART on an IOC4 or the PIC takes part in the console path; that is **unknown**, and the IOC4 and PIC pages cover those chips' own registers.

For the host side of the L1 link (the node's own 16550-style port) see [README.md](README.md) and [host-link.md](host-link.md); for the L2 side see [../l2/README.md](../l2/README.md).

## Sources

- SGI 007-4566-001 (Origin 350 Server System User's Guide) printed pp. 51 and 52.
- SGI 007-4632-001 (Onyx 350 Visualization System User's Guide) printed pp. 51, 53, 62.
- SGI 007-4564-001 (Tezro Tower Configuration) printed pp. 32 and 33.
- SGI 007-4643-003 (Tezro Rackmount Configuration) printed pp. 24 and 25.
- SGI 007-4634-002 (Onyx4 UltimateVision User's Guide), carried from a prior note.
