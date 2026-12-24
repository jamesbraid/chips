# Published specifications held

Each is cited by title, document number and revision. The PDF is committed under `references/documents/specs/`; its
text extraction is in the uncommitted `root/spec/` for searching (made with pypdf; the three scanned
specifications have no text layer, so their extraction is character recognition output and digits in it are
unreliable: read register tables from the page image). "Registers transcribed" says whether this repository
(or its census inputs) holds the register map as data.

| Chip | Title | Document number | Revision | Pages | Committed file | Text in `root/spec/` | Registers transcribed |
|---|---|---|---|---:|---|---|---|
| Bridge | Bridge ASIC Specification | none printed | 4.0 (for Rev D silicon; cover dated 26 April 1998, most page footers read 27 March 1997) | 178 | [bridge-asic-specification-rev4.0.pdf](specs/bridge-asic-specification-rev4.0.pdf) | `bridge-rev4.0.txt` (OCR) | yes: address map (printed pages 16 to 18) and the register field tables, not the address mapping chapter: [bridge-asic-specification-rev4.0.registers.md](specs/bridge-asic-specification-rev4.0.registers.md) |
| XBridge | XBridge ASIC Specification | none printed | 0.5 (for Rev A silicon; cover dated 11 June 1998, page footers read 1 October 1998) | 254 | [xbridge-asic-specification-rev0.5.pdf](specs/xbridge-asic-specification-rev0.5.pdf) | `xbridge-rev0.5.txt` (OCR) | yes: crossbar and PCI bridge address maps, the identification registers and the XBridge-only register fields, not the fields shared with Bridge: [xbridge-asic-specification-rev0.5.registers.md](specs/xbridge-asic-specification-rev0.5.registers.md) |
| Xbow | Crossbow ASIC Specification | none printed | 12.0 | 134 | [crossbow-asic-specification-rev12.0.pdf](specs/crossbow-asic-specification-rev12.0.pdf) | `crossbow-rev12.0.txt` (OCR) | address map, printed pages 73 to 76: [crossbow-asic-specification-rev12.0.registers.md](specs/crossbow-asic-specification-rev12.0.registers.md) |
| CRIME | CRIME 1.5 Specification | none printed | 0.3 (2 June 1997) | 236 | [crime-1.5-specification-rev0.3.pdf](specs/crime-1.5-specification-rev0.3.pdf) | `crime-1.5-rev0.3.txt` | CPU interface and memory controller map, printed pages 5-25 and 6-30: [crime-1.5-specification-rev0.3.registers.md](specs/crime-1.5-specification-rev0.3.registers.md); tables 5-7, 6-12, 7-1, 7-2, 7-3, 7-15 also in `tools/config/inventory-config.json` |
| GBE | GBE ASIC spec | none printed | 1.1 (18 July 1996) | 50 | [gbe-specification.pdf](specs/gbe-specification.pdf) | `gbe.txt` | partial: register map in `tools/config/inventory-config.json` |
| MACE | MACE I/O ASIC Specification | none printed | chip revision 2.0 (31 May 1996) | 196 | [mace-specification.pdf](specs/mace-specification.pdf) PDF pages 50, 67, 77, 85-119, 134-137 reprint SGI source code (driver or sample code), so clean-room implementers skip them; PDF pages 144-146 may contain source, so treat them as source. | `mace.txt` | register tables (PCI, audio, ISA, PS/2, I2C, timers, Ethernet, video, external ISA): [mace-specification.registers.md](specs/mace-specification.registers.md) |
| VICE | VICE Design Specification | 099-0123-003 | 003 | 307 | [vice-design-specification-099-0123-003.pdf](specs/vice-design-specification-099-0123-003.pdf) | `vice-099-0123-003.txt` | no |

Not held, so these chips are no-spec: Hub, Bedrock, HEART, PIC, TIOCP, IOC3, IOC4. Public drivers and patents
that describe parts of them are in [published-sources.md](published-sources.md). Where a chip has a spec the
census runs spec-backed (diff against the spec); otherwise it runs no-spec (inventory from the binaries).

The Bridge and XBridge scans carry a confidentiality banner on every page. They are published SGI manuals and are cited
like the other held specifications: by title, revision, section and printed page. Their census runs spec-backed
(`tools/configs/bridge.json`), comparing the offsets the code reaches with the transcribed address maps.

A spec revision here is the one that was held; the Bridge, XBridge and Crossbow revisions differ in silicon, so
a Bridge fact is not an XBridge fact until the XBridge specification or a binary path for XBridge says so.
