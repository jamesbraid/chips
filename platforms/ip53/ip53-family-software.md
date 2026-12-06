# IP53 family software: the 2026 Linux IP35 patch series and the standalone diagnostics monitor

A 38-patch Linux series for the Bedrock machines and SGI's customer-diagnostics manuals say what public software expects of the IP53 family and which products SGI documented for offline diagnostics, but none of it gives a register specification, and a held diagnostics monitor appears to refuse an Origin 350.

Grades follow [AGENTS.md](../../AGENTS.md). Linux patches are public driver code, so their statements are **inferred** (software expectation) unless IRIX evidence confirms them; they are carried from a prior reading of the mail thread and were not re-read against a checkout here. The 2015 Linux IP35 tree is covered on [devices/pic](../../devices/pic/README.md) and [devices/ioc4](../../devices/ioc4/README.md); this page takes only what the 2026 series adds.

## The 2026 Linux series (38 patches, cover dated 2026-10-01, with a maintainer reply on 2026-10-02)

The cover says the series was tested on a Fuel and a Tezro, that no Origin 200 or 2000 (Hub) machine was available, and that both `ip27_defconfig` and `ip30_defconfig` built at each patch (author-reported). It adds Bedrock branches to the existing IP27 platform. It does not describe Origin 350 physical reset decoding, KSEG1 policy, PIC or IOC4 silicon revisions, PCI BAR sizing, IOC4 INTx wiring or a CPU reset vector.

| Area | What the series assumes | Patches |
|---|---|---|
| Hub or Bedrock | Detected at early boot by reading the local widget ID register through the local alias, before a NASID is known | 04 |
| Node address layout | Bedrock doubles the node address span against the Hub and puts the NASID one bit higher; Linux picks span and shift at run time. Node ID is `LB_REV_ID[39:32]` and system size is bits `[47:46]`; the mapped-kernel shift is derived from the hub widget ID | 07-09, 16 |
| Processors | Physical CPU IDs 0 to 3 across two processor interfaces: bit 0 selects A or B, bit 1 selects the interface. NMI, IPI and the real-time counter go to the owning interface block; the Bedrock NI reset is enabled for NMI | 13-14 |
| Memory | KLCONFIG bank entries are 1 GiB slots with sizes in MiB; Linux reserves the bottom 64 MiB of node 0 and loads the kernel at node offset `0x40000` (an OS policy and a PROM-ownership assumption, not a DRAM decode fact) | 11-12, 17 |
| Crossbar | The IP35 KLCONFIG crossbar type is `KLTYPE_PBRICK_XBOW`; the PXBow widget part is `0xd100` | 18, 22 |
| DMA | XBridge and PIC did not move data through the 64-bit direct mapping in the tested setting, so Linux uses a 2 GiB 32-bit direct window with software bounce buffers, also in PCI-X mode, where the author says IRIX does not. The 32-bit window carries no widget or attribute bits, so applying a Bridge 64-bit attribute encoding to it can target widget 0 | 20-21 |
| PIC registers | The PIC replicates Bridge and XBridge registers twice in its 16 MiB widget window, bus 1 at `0x800000`, and rejects 32-bit writes to half of the 64-bit registers. Config convention: the PIC at device 0, slots at devices 1 to 4; clears the write-request RAM; writes the full XIO interrupt address | 23-24 |
| IOC4 | Register block in BAR 0: serial core at `0x310`, UART registers at `0x380`, byte-bus device 0 at `0x80000`; separate serial and other interrupt banks. Built from historical IOC4 sources; no PCI device or function, BAR size or interrupt route given | 26 |
| Early console | On IP35 the early console is chosen between IOC3 and IOC4 by the KLCONFIG `uart_base`; the console-type field reads `0x0300fafa` on the Tezro path and cannot tell them apart. The pointer is taken in the raw node window for widget 15, because the usual node-window helper aliases widget 0 | 27, 37 |
| Clock | The M48T35-compatible IO9 clock uses a 1968 year base | 25 |
| L1 | Polled UART, asynchronous HDLC (RFC 1662 framing), request and response; reset, halt and power-off commands; Ethernet address from the board information area (underscores in stored assembly numbers become dashes in printed part numbers) | 28-29 |
| Board part number | Board-information component IDs are undocumented and vary by machine. Linux queries IDs 0 to 7, takes each part number and uses the first prefix that matches a known bridge-setup table (the added entry is the Fuel system board's `030-1707-` prefix). The cover states the multi-brick limit: the first recognised board part applies to every XBridge or PIC | 30 |
| Product naming | Origin or Onyx naming comes from the L1 brick type and KLCONFIG graphics presence; this is Linux policy, not a complete identifier list | 35 |

The 1968 base and the IOC4 offsets agree with the pages already on file; the series does not change any of them. What it gives that was not on file is the Bedrock address-layout and processor-interface routing assumptions and the 64-bit-only PIC register behaviour, all as software expectations.

## Standalone customer diagnostics ("sMDK") and what SGI documented

SGI's Customer Diagnostics manuals 007-4517-006 (2.5, IRIX 6.5.25) through 007-4517-011 (2.10, IRIX 6.5.30) each name `ws_field_diags_stand` as the offline-diagnostics install product, kept under `/stand/smdk`, and send the reader to product guides for the tests (printed pp. 1-3 of each). The product guides bound the scope: the Fuel guide says its diagnostics work only on Fuel workstations (007-4480-001 p. 111); the tower Tezro guide says only on Tezro workstations (007-4564-001 pp. 115-118); the rack guide has no offline-diagnostics chapter (007-4643-003 pp. 79-81); the Origin 350 server guide lists troubleshooting and no diagnostics chapter (007-4566-001). The Fuel guide lists CPU, cache, memory and I/O tests, the I/O tests covering the IO9, audio and I/O daughtercard; the tower guide's launcher tests CPU, cache, memory and IO9-related I/O, and skips the CPU test with more than one processor. **Established** as the manuals' statements. None documents Origin 350 support; a shared installer name and path do not show that one image runs on every workstation.

**The monitor's platform check (carried from a prior note; the monitor image is not held here, so not re-read; inferred).** The 6.5.26 Fuel package monitor (a 178,904-byte big-endian MIPS-IV ELF, SHA-256 `40f5c97c7987ae526ba3b1b4edab1e15ba77b654306145e867c60a4aff5a885c`, banner 6.211 dated 2004-09-23) compares a returned scalar at startup and accepts only `0x51`, `0x39` or `0x41`; any other value enters a report, delay and reset path, and execution continues into normal startup only if the reset returns. The query uses the local-controller routing word `0x0ffff006` with request number 3, the same function 6 and code 3 pair the PROM's brick-type request carries ([ip35-prom-l1-brick-class.md](../../questions/ip35-prom-l1-brick-class.md)). If the scalar is the same type character, `0x51` is the rack workstation (`Q`) and `0x39` the tower workstation (`9`), `0x41` (`A`) has no name on file, and the Origin 350's type `0x37` is not accepted. That chain (same request, same character) is **inferred**; the Origin 350's reply to this request was not observed. The package also holds `io9bt`, `iocfg` and `pbg` tools (IO9 test with node and port selection, XBridge and PIC-XBow inventory, a PIC-bridge diagnostic); their strings do not show correct operation on the IP53 topology. The older 6.124 monitor of the IRIX 6.5.17 package has no product check in its startup path but keeps a separate M or N mode check, and its package has `io8bt` and `iocfg` without `io9bt` or `pbg`.

## Firmware and diagnostic patch applicability (SGI release notes)

Read from the patch release notes in a community-uploaded collection of IRIX 6.5.30 patches; the collection's completeness and uploader are not authenticated. Carried from a prior note; not re-read here.

| Patch | Statement | Grade |
|---|---|---|
| 7208 | Applies to IP35 systems running IRIX 6.5.26m or later and lists Origin 350 and Onyx 350 among supported products; it carries the IP35 CPU PROM 6.211 (built Jan 25 2008, see [prom-md-config.md](../ip35/prom-md-config.md)) | established as the note's text; that a given machine had it installed is not shown |
| 7149 | System-controller firmware updates for IP35 systems on IRIX 6.5.24 to 6.5.30. Its package holds controller firmware, not the CPU PROM, so a community procedure that names 7149 as the carrier of PROM 6.211 is not supported by the package | established |
| SG0007114 | An IRIX 6.5.30 IP35 patch for the online network diagnostic (`olenet` version 2.5) that names "MIPS IRIX Internal Support Tools 3.15" as a prerequisite. The held Internal Support Tools disc is 2.7 (part 812-0640-011, July 2002, IRIX 6.5.9 to 6.5.17); no 3.15 media was found, and nothing says a newer version satisfies the prerequisite | established as the release-note requirement |

## Sources

- Linux MIPS list: the 38-patch "MIPS: SGI-IP27: add support for the IP35 (Bedrock hub) machines" series of 2026-10-01 and the 2026-10-02 reply (public mail; patch subjects as indexed in the cover).
- SGI Customer Diagnostics 2.5 to 2.10, 007-4517-006 to 007-4517-011, printed pp. 1-3; 007-4480-001 p. 111; 007-4564-001 pp. 115-118; 007-4643-003 pp. 79-81; 007-4566-001 contents.
- Held sMDK monitors (6.5.26 and 6.124 packages) as read in a prior note, not re-read here.
- SGI patch release notes 7208, 7149 and SG0007114 (community patch collection and public mirror).
