# Origin 350 (IP53) board: identity, observed populations, and what is still unmeasured

The Origin 350 compute module is an IP53 node board (a Bedrock, two or four R16000 processors, DIMMs) with one PIC and, in the base module, one IO9 base I/O card; this page records what published documents, public drivers and the shipped IP35 PROM settle about it, and what no held source measures. IP53 is a hardware expression of the IP35 software platform; the Onyx 350, Tezro and Onyx4 hosts use the same board family, see [product-configurations.md](product-configurations.md), [onyx350-fitment.md](onyx350-fitment.md) and [onyx4-fitment.md](onyx4-fitment.md).

Grades follow [AGENTS.md](../../AGENTS.md): **established**, **observed**, **software expectation**, **inferred**, **approximation**, **unknown**. A published `hinv` or PROM-console capture is established for the machine that printed it and inferred for any other. A public driver's behaviour is a software expectation, not a measurement of the board.

## What the guide fixes

SGI, *Origin 350 Server System User's Guide*, 007-4566-001 (2003), printed pp. 69-70, 75-76, 114-120.

| Fact | Grade |
|---|---|
| The compute board is called IP53 (p. 114). It carries two or four MIPS processors, R16000, soldered to the board; the guide gives 4 MiB of secondary cache per processor for the base module (pp. 114-116). | established |
| The board has a serial ID EEPROM holding component information (p. 114, figure 3-3 on p. 115). The guide gives no EEPROM part, contents, bus route or address, and defines no board-ID register. | established (existence); contents unknown |
| The base module carries one IO9 in bus 1, slot 1 behind the PIC; the guide's diagram shows the PIC serving two PCI buses (pp. 69-70, 119). The IO9 holds an IOC4, "NVRAM and time-of-day clock" (pp. 119-120, figure 3-2 on p. 113). | established |
| A base configuration is one compute module with two or four processors and at least 1 GiB of memory (pp. 75-76). | established |
| An L1 controller manages the module over its own console connector. It is reached through Bedrock's local register block, not through the IOC4 (inferred from the Bedrock and L1 pages, not stated by the guide). | inferred |

## Observed populations

These are published listings, each established only for its own machine. None is a raw register read, and none prints a board ID word, a flash image or an EEPROM dump. The listings themselves are not re-read here.

| Machine as printed | Processors and cache | Memory | Board and IO9 labels | PROM |
|---|---|---|---|---|
| One-module Origin 350 | two R16000 rev 2.1, 600 MHz, 4 MiB secondary cache, slices A and C | 2 GiB in banks 0, 1, 4, 5 of 512 MiB | Bedrock rev 2 at 200 MHz, XIO widget 15 an "IXBRICK" bridge; no board or IO9 part numbers printed | not stated |
| Same machine after an owner's processor-module swap | four R16000 rev 2.1, 700 MHz, 8 MiB cache at 350 MHz, tap `0xa` | not stated | Bedrock rev 2, 200 MHz | not stated |
| Four-module Origin 350 | four R16000 rev 2.1, 700 MHz, 4 MiB cache, tap `0xc`, per module | 1 GiB on the first module (two 512 MiB banks) | node board `IP53_4CPU` part 030-1868-001 rev C; widget-15 board `2U_INT_53` 030-1809-003 rev A in the 2010-10-22 `hinv -mv` capture and rev B in the 2009-12-12 `hinv -vm` capture (both print the node board and IO9 identically); IO9 030-1771-005 rev A on two modules | 6.210 on every module |
| Two-module Origin 350 | 700 MHz, 4 MiB | not stated | IO9 030-1771-005 rev A | 6.211 on both |
| A different owner's Origin 350 booted under OpenBSD | one R16000 shown, rev 3.0 as OpenBSD derives it, 1 GHz, 16 MiB L2 | 2 GiB | Bedrock rev 3, PIC rev 3 | not stated |
| Onyx 350 and Tezro | see [onyx350-fitment.md](onyx350-fitment.md) and [product-configurations.md](product-configurations.md) | | IO9 030-1771-006 rev A appears only in Onyx 350 lists | |

- The one-module and four-module rows differ in processor speed, cache and IO9 part. They are not one board and must not be blended.
- A single CPU line in a driver's boot output does not show the board carries one processor.
- The two-processor 600 MHz machine is the strictly captured minimal tuple. The four-processor 700 MHz, 4 MiB tuple is the one the guide's base configuration supports; it was captured inside a four-module system, so a standalone module of that kind is inferred.

## Board identity word

- **OpenBSD (software expectation).** SGI port at `2df91d80c104`, `sys/arch/sgi/sgi/ip27_machdep.c` lines 164-185 and `ip27.h` lines 43-46: it reads an aligned word at offset `0x4000000` of the remote Hub-special window, takes bits 15:12 and treats the value 2 as Origin 350. The driver's comment calls the location the 16-bit identification register of Synergy 0, read through the remote Hub interface (lines 166-185 of that file); `ip27.h` lines 43-46 give the subtype values C-brick 0, Origin 350 2, Fuel 4 and Origin 300 8. The driver calls the location "Synergy"; the name does not identify a part. Established for what that driver does. That OpenBSD identified a real Origin 350 as such in a published boot makes it **inferred** that the board answered with product nibble 2 (the boot output was not re-read here); every other bit of the word, its reset value, access width and whether the local form (`+0x14000000`) answers on this board are **unknown**.
- **PROM (established, 6.210).** The shipped PROM reads the same word at `0x9000000034000000 + (nasid << 33)` (and at `0x9000000014000000` in the expected-record builder) and chooses by bits 15:12: `0x2000` selects its table entry `0x30 + low nibble`, `0x4000` selects `0x20 + low nibble`, `0x8000` selects `0x10 + low byte`. See [the speed table](../../software/firmware/ip35/ip35-prom-cpu-config-table.md) and [the validator page](../../software/firmware/ip35/prom-cpu-config-validator.md). That the Origin 350 is class `0x2000` rests on the OpenBSD reading above, so it is **inferred**.
- The Origin 300 (IP45) word reads `0x8001` and does not transfer to IP53.

## Boot flash and the reset fetch

- Public chip evidence is Bedrock's patent US 6,751,698 B1: a 16 MiB logical flash built from two 8 MiB parts, reached through the local and remote boot windows, with separate chip selects and a 16-bit data path (PDF p. 67 figure, p. 88 text). The Linux SN1 header names a 128 MiB local boot window with a 32 MiB selection stride. All of this is on [boot-flash.md](../../software/firmware/ip35/boot-flash.md).
- Nothing public names the flash part fitted to an IP53, its chip-select wiring, command set, the reset-fetch flash byte or the factory contents. A flash update payload is not a dump of a board's persistent flash. No published Origin 350 capture holds reset-time flash contents, CPU disable records or a cold-boot environment listing. **Unknown.**
- The Origin 300 flash facts (two-processor `DisableB` and `DisableD` records, address folding, reset board word `0x8001`) belong to IP45 and are not IP53 facts.
- What the PROM does around the reset window is on [ip35-reset-window.md](../../questions/ip35-reset-window.md) and [ip35-prom-cache-staging.md](../../questions/ip35-prom-cache-staging.md). The held IP35 PROM 6.210 (container sha256 `d74b4b7ef9c11c66692019db9af698104595be7a0573a86feae8a83441921318`) packages a Config word for a 400 MHz, 1 MiB part, which is not the 600 MHz, 4 MiB board above: a firmware image of that build is not evidence of what a given board's flash holds. 6.211 (container sha256 `daed215f0e3b4ccd1a654e16a1e810fdf608a13509f51e3706906272ee4e727a`) is shipped in an IRIX 6.5.30 patch and is observed on Origin 350 modules in published lists.

## Processor records the PROM compares

- The PROM keeps three sources for a node's CPU configuration word: the 80-byte record in flash, the node board's EEPROM text record, and a table keyed by the board ID word. After diagnostics it compares the flash record with the EEPROM-or-table record field by field and prints a mismatch notice. The comparison and both producers are on [the validator page](../../software/firmware/ip35/prom-cpu-config-validator.md).
- No held source gives the Origin 350's raw EEPROM bytes, the board ID word beyond its product nibble, or a PSC table row for a 600 MHz or 700 MHz, 8 MiB module. The only 700 MHz, 200 MHz rows in the PROM table are rows 10 (`0x569cad85`, 8 MiB), 17 (`0x549bad85`, 4 MiB), 18 (`0x549cad85`), 19 (`0x549dad85`) and 26 (`0x589bad85`); which board selector reaches any of them is unknown. The table has no 1 GHz row (all of this from [the speed table page](../../software/firmware/ip35/ip35-prom-cpu-config-table.md)).
- IRIX 6.5.30 `flash(1M)` carries a second, separate table of 29 configuration rows, used when the board EEPROM text is missing. Its 700 MHz, 4 MiB tuple has two rows with stored selection 2; the 700 MHz, 8 MiB row used for an Origin 350 elsewhere has selection 0; a public Fuel update transcript ties selection 2 to the Fuel, and nothing ties selection 0 to the IP53. The updater has no row for 600 MHz, 4 MiB or for 1 GHz, 16 MiB. The updater binary is not held in this tree and was not re-read. [The speed table page](../../software/firmware/ip35/ip35-prom-cpu-config-table.md) both give its size as 115,384 bytes but quote different sha256 values, so the identity of the analysed binary is unsettled. **Inferred** at best.
- The IP35 PROM's early start-up check (writing flash `+0x64` to CP0 Config and comparing the readback) is on [ip35-board-class-and-flash-record.md](../../questions/ip35-board-class-and-flash-record.md). It shows the PROM's write and read-back, not the electrical reset state or the writable mask of an R16000.
- The processor identification printed by the PROM is a direct 64-bit CP0 PRId read with no mask or adjustment; see [r16000](../../devices/r16000/README.md). A Tezro capture prints `f50` for four processors; with PROM 6.210 the payload length and banner match the held image, so reading `f50` as the full word is inferred.

## IO9 and PCI

The placement of the IOC4 (configuration device 1), ISP12160 (3) and BCM5701 (4) behind PIC head 0, the interrupt inputs 0, 2 and 3, and the device-2 question are on [ip35-io9-pci-wiring.md](../../questions/ip35-io9-pci-wiring.md) and [pic-option-connector-map.md](../ip35/pic-option-connector-map.md). Additions from public drivers:

- **PIC heads.** Public Linux (`arch/mips/include/asm/sn/pic.h` and `arch/mips/pci/pci-sgipic.c`, commit `9f613a321ea0`) and OpenBSD place head 0 at the widget base and head 1 at `+0x800000`, each with its own PCI bus; PIC is configuration device 0 and the first external device is at `+0x21000`. Both consumers need full 64-bit PIC register accesses. Software expectation; the registers are on [the PIC page](../../devices/pic/README.md).
- **Interrupt routing, two consumers.** Linux subtracts one from the root configuration device, uses that slot as the PIC input and writes it into the three-bit selector field at `0x120`; OpenBSD derives the input from device and pin (A and C give the device, B and D give the device xor 4) and also writes the selector. They agree for pin A and give inputs 0, 2 and 3 for devices 1, 3 and 4. This is two software policies; no source measures the IO9 trace from an endpoint's INTA to a PIC input. Wiring **unknown** (INTB and INTD unknown). For the device at PCI ID 2 (logical device 1, configuration window 2) the two policies give: INTA and INTC to PIC input 1, INTB and INTD to input 5 (software expectation, from `pcibr_intr_bits` in the IRIX 6.5.30 Bridge driver and the OpenBSD rule above; **inferred** for the board). Whether the traces carry INTB to INTD to those inputs is **unknown**, would be settled by an IO9 schematic or an interrupt-line read-back of a multi-function card in that slot.
- **Interrupt destination width.** A published OpenBSD bring-up account says truncating the PIC interrupt destination to 32 bits lost interrupts and the full 64-bit write fixed it (one report, not a measurement). The destination is a guest-programmed XIO address, not a fixed constant.
- **IOC4 console.** Serial windows at BAR `+0x380`, `+0x388`, `+0x390`, `+0x398`; byte-bus select 0 at `+0x80000`. OpenBSD uses UART A as console on a real Origin 350. Which port a stock PROM chooses, and the L1 console route, are separate and unknown. Serial-DMA control `0x310` selects DMA or PIO output in the IRIX console writer: the shipped IP35 IOC4 serial object tests `(value & 0x50000000) == 0x10000000` for its DMA branch and otherwise polls UART A's line-status bit `0x20` at `+0x385` and writes at `+0x380` (see [the IOC4 reading](../../devices/ioc4/readings/IP35-sduart.a-sio_ioc4.o.md), which grades it inferred).
- **ISP12160 revision.** Revision `0x06` on the Origin 350 OpenBSD capture. One PCI function with two SCSI channels. Which channel serves the internal disks and which the external VHDCI connector is not stated by any held source.
- **Clock and NVRAM** are on [origin350-io9-nvram-clock.md](origin350-io9-nvram-clock.md). **PROM start-up of the IO9's devices** is on [prom-baseio-io9-init.md](../../software/firmware/ip35/prom-baseio-io9-init.md).
- **BCM5701.** See [notes-ip53.md](../../devices/bcm5701/notes-ip53.md).

## XIO and NUMAlink attachments (product statements only)

None of these fixes a widget number, crossbar port, credit or interrupt route.

- Onyx 350: one 2U base module joins an InfiniteReality pipe through Crosstown2 XIO (007-4632-001, pp. 48-49, 53). A captured customised listing shows KTOWN2 and GE16-4 at widget `0xa`; that widget belongs to that capture alone.
- Tezro tower: VPro on the PCI-riser path (007-4564-001, pp. 35, 38-39); a published four-processor listing shows V12 at widget `0xc`, an inventory address and not a port.
- Tezro rack: VPro on the first enclosure's riser path (007-4643-003, p. 32); an optional processorless second enclosure over NUMAlink, with four PCI/PCI-X slots (pp. 21, 24-30, 57), whose board and ASICs are not identified.
- Onyx4 G2 (graphics-only I/O brick, two pipes, XIO host link) and G2N (two or four CPUs, up to eight DIMMs, no boot I/O, NUMAlink) (007-4634-002, pp. 1-2, 20). G2 and G2N share an exterior; appearance does not identify the internals.

## Diagnostic applicability

SGI, *Online Diagnostics*, 108-0286-007 revision 007, Table 1-1 (printed pp. 1-2) lists availability by IP type. It names IP35 (the SGI 3000 family) and IP45 (the SGI 300 family) and has no IP53 or Origin 350 column. It lists the memory test for IP27, IP34, IP35 and IP45, and the Ethernet test and the PCI-bridge locator for IP34, IP35 and IP45; the PCI-inventory tool is described as a viewer, not a pass/fail test. The full IP35 column, read from rendered pages of revision 005 (PDF pp. 12-13, `108-0286-005`) and from revision 007 (PDF pp. 12-13): applicable in both revisions are `bridgeloc`, `oldisk`, `olenet`, `olgsn`, `olmem`, `olpci`, `olperi`, `olrti`, `olrtr` (IP35 only), `olsio`, `oltape`, `olusb`, `olvht`, `olvst`, `pandora` and `torpedo`. `grizzly` is applicable in 005 and absent from 007, which says the stress test is no longer available from Internal Support Tools 2.5.1; `olcdrom` is applicable in 007 and absent from 005; `linktest` is not applicable to IP35 in either (IP27, IP29 and IP31 only). That is 17 of 18 tests in each revision. Established as what the manuals' tables say; it is availability, not a pass on any machine. The MDK-based field diagnostics (`108-0162-003`, `-004`) are a different family: neither online-diagnostics revision lists an MDK test, and the held Internal Support Tools 2.7 package manifest tags `cpu.mdk`, `memory.mdk` and `MDK_router_sso` for IP27, IP29 and IP31 (software expectation, from the manifest, not run). Whether the other MDK programs list IP35 is unknown; would be settled by reading the availability tables of those two manuals. So a diagnostic's IP35 listing is family-level evidence, not qualification of the IP53 board, its PIC heads, the IOC4 or the IO9 Ethernet controller. The installed field diagnostics package is `field_diags_irix` 1.8 from Internal Support Tools 2.7 (part 812-0640-011, July 2002, IRIX 6.5.9 to 6.5.17 per its media record); a later patch for IRIX 6.5.30 on IP35 (Internal Support Tools 3.15) carries a newer Ethernet diagnostic that looks up both the `ef` and `tg` graph names, and a separate IP35 system-controller patch carries L1, L2 and IO9/IO10 firmware only. No package or release note held names IP53, PIC or IOC4 support. The packages were not re-read here.

## Unknown, and what would settle it

| What | Route |
|---|---|
| Raw CP0 Config reset word, PRId, writable mask of the Origin 350's R16000 | a published revision specification, or a raw register read tied to the same board's flash (needs the owner's agreement) |
| Board ID word beyond bits 15:12; reset value; local-form response | a raw read on a labelled board, or a public schematic |
| Fitted flash parts, reset decode, factory flash contents | a labelled board photograph or schematic, plus a board-matched dump |
| Node-board EEPROM bytes and the PSC record the PROM reads | a published dump or a board-matched capture of the PROM's two 80-byte records |
| PIC revision on each captured board; both head IDs | a revision-labelled PCI-X capture |
| IO9 interrupt traces to PIC inputs; PCI device 2 on an Origin 350 IO9 | a part-labelled IO9 schematic or full PCI configuration dump |
| IO9 revision `-005` against `-006` differences | published part-labelled inventories |

## Sources

- SGI, *Origin 350 Server System User's Guide*, 007-4566-001; *Onyx 350 Visualization System User's Guide*, 007-4632-001; *Tezro* tower and rack guides 007-4564-001 and 007-4643-003; *Onyx4 UltimateVision User's Guide*, 007-4634-002; *Online Diagnostics*, 108-0286-007.
- US 6,751,698 B1 (Bedrock).
- Public Linux Origin 350 port `9f613a321ea0` (`pic.h`, `pci-sgipic.c`); OpenBSD SGI `2df91d80c104` (`ip27_machdep.c`, `ip27.h`, `xbridge.c`, `iof.c`).
- Published Origin 350, Onyx 350 and Tezro `hinv` and PROM-console listings on public forums and a public hardware-inventory article; the OpenBSD/sgi bring-up articles, part 5, with its Origin 350 `dmesg`.
- The two forum posts that carry the `2U_INT_53` revision rows: the 2010-10-22 `hinv -mv` listing at <https://nekonomicon.irixnet.org/forum/14/16724207/1.html> (rev A) and the 2009-12-12 `hinv -vm` listing at <https://nekonomicon.irixnet.org/forum/14/16722385/1.html> (rev B). Neither carries an L1 reply or EEPROM bytes.
- IP35 PROM 6.210 and 6.211 as listed in [prom-images.md](../../software/firmware/prom-images.md).
