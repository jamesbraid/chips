# QLogic ISP12160 SCSI host adapter

Also searched as QLA12160, ISP1216 (the banner of its firmware), QL12160 and `ql`; the controller on the Origin 300 IO-8 and Origin 350 IO9 boards.

The ISP12160 is QLogic's dual-channel Ultra3 (Ultra160) SCSI host adapter. The ISP12160A data sheet calls it Ultra3 and the Linux driver header says QLA12160 (Ultra3). It sits on the Origin 300 IO-8 board and on the
Origin 350 IO9 board, PCI vendor `0x1077`, device `0x1216`. On a captured Origin 350 the OpenBSD boot output
lists it at logical device 2 of the IO9's PIC (configuration window 3, PCI device 3 in the QEMU model), revision `0x06` ([the IO9 PCI wiring question](../../questions/ip35-io9-pci-wiring.md)).
The host registers, mailbox opcodes, queue entry offsets and bus constants are in [devices/isp12160/registers.md](registers.md), generated from
[devices/isp12160/registers.toml](registers.toml). Each item there carries its grade and its source. This page explains how
they fit together and in what order a driver uses them. The sibling
single-channel part is in [isp1040.md](../isp1040/README.md). It is a different chip with its own register layout, and
nothing in the ISP1040 register contract transfers to this one.

## What the contract rests on

No QLogic programming manual for this part is held. The ISP12160A data sheet (four pages, no register map) and the QLA12160 hardware installation guide give the bus width, clock, channel count and the NVRAM setting ranges. The register map, the mailbox protocol and the queue entry formats come from programs that drive the part or its direct relatives:

- the IRIX SCSI driver source (6.5.7: the QLogic SCSI driver header, the kernel QLogic SCSI driver), which covers the ISP1040, ISP1240, ISP1080 and ISP1280 and predates the ISP12160 (no `0x1216` in it);
- the shipped IRIX 6.5.30 IP35 controller object `ql.o` (sha256 `6d95ec4c32d288ce31a4ab38142db0154c22189736df282ae2ae393e7e22e23a`), which adds the ISP12160 and was read here routine by routine;
- Linux `qla1280.c` and `qla1280.h` (mainline `db2ddb87143`), OpenBSD `sys/dev/ic/qlw.c`, `qlwreg.h` and `pci/qlw_pci.c` (`50f3b2c16c5b`), and NetBSD `sys/dev/ic/isp.c`, `ispreg.h`, `ispmbox.h` (`07004b2a9dac`).

A fact is established when the IRIX source or object and at least one public driver state it. The three public drivers share ancestry, so their agreement alone is weaker; where a value rests on them alone it is inferred. No source states a register reset value: every reset value is unknown.

## Host registers and banks

Sixteen-bit registers in the chip's little-endian view, in the memory BAR (OpenBSD tries PCI BAR `0x14` and falls back to the I/O BAR at `0x10`). The default bank, in order: `0x00` and `0x02` identity words, `0x04` configuration 0, `0x06` configuration 1, `0x08` interface control (soft reset bit 0, interrupt enable bit 1, RISC interrupt enable bit 2), `0x0a` interface status (interrupt pending bits 1 and 2, bit 14 the 64-bit slot indicator), `0x0c` semaphore, `0x0e` NVRAM bit-bang, `0x10` and `0x12` flash BIOS data and address, `0x70` to `0x7e` the eight mailboxes, `0xc0` the host command and control register (HCCR), `0xcc` and `0xce` GPIO. Everything else the drivers touch lies in a banked window.

Configuration 1 bits 9:8 select what the `0x80` to `0xff` window shows: 0 the RISC register file and HCCR, 3 the DMA channel registers, and 1 and 2 the two SCSI processor (SXP) banks. IRIX's header, OpenBSD and NetBSD agree on 3; IRIX and NetBSD name banks 1 and 2 in opposite order, so which bus each SXP bank serves is unknown here. The DMA bank holds the command channel at `0x80`/`0x82` (configuration, control) and data channel 0 at `0xa0`/`0xa2`. IRIX also writes `0xc0`/`0xc2` in that bank, which fits the data sheet's "triple-channel DMA controller" with the third channel serving the second bus; neither BSD driver touches it. To enable bursts a driver sets bit 1 of the channel configuration registers with the RISC paused and the bank selected (OpenBSD sets two, the command channel and data channel 0. IRIX resets all three channel controls, with `0xe` written to `0x82`, `0xa2` and `0xc2`, but sets the burst bit only in the configuration registers at `0x80` and `0xc0`, not `0xa0`; the source and the 6.5.30 object agree).

The IRIX source declares its register block with each pair of 16-bit registers swapped within the 32-bit word: the register the chip calls `0x0a` is reached at `0x08` on the big-endian host, and the HCCR at `0xc2`. That is the big-endian CPU's view of a little-endian register file behind an address-preserving window. It is the same open lane question as the PIC's little-endian mode (see [the PIC page](../pic/README.md)) and says nothing about what a little-endian CPU must do (inferred; unknown for the little-endian case).

HCCR: a write carries a command in bits 15:12 (`0x1000` reset RISC, `0x2000` pause, `0x3000` release, `0x5000` set host interrupt, `0x6000` clear host interrupt, `0x7000` clear RISC interrupt, `0x9000` the BIOS command with bit 0 as its data bit); a read returns host interrupt set (bit 7), RISC reset in progress (bit 6) and RISC paused (bit 5). The IRIX 6.5.7 source, OpenBSD and NetBSD send the BIOS command with bit 0 clear after a reset; Linux ORs it into one write with reset and release (`0xb000`) and its comment says that lets the RISC execute out of RAM. The shipped 6.5.30 IP35 object sends no `0x9000`: no instruction in it loads that value, and the commands it writes to the HCCR are reset, pause, release, set host interrupt, clear RISC interrupt and `0xa100` (a parity command). IRIX's header calls the command write-BIOS-enable and the other three call it disable, so the polarity of the bit is unsettled.

## Mailbox protocol

Issue a command: write the opcode to mailbox 0 and the operands to the mailboxes it uses, then write `0x5000` to HCCR. The RISC answers with a RISC interrupt (interface status bit 2) and the semaphore (bit 0) set: mailbox 0 then holds `0x4000` for complete or one of `0x4001` to `0x4006` for an error, and the output mailboxes hold the results. The host reads them, writes zero to the semaphore, and writes `0x7000` to HCCR. Asynchronous events arrive the same way with a `0x8xxx` code in mailbox 0 (bus reset `0x8001`, system error `0x8002`, queue transfer errors `0x8003` and `0x8004`, queue wake-up `0x8005`, timeout reset `0x8006`, bus mode change `0x800e`, fast-posted completion `0x8020`). A RISC interrupt with the semaphore clear is a response queue update. After a reset and release mailbox 0 reads `0x0004` (busy) until the boot code has run; then mailboxes 1 to 4 read `0x4953`, `0x0000` or `0x5020`, `0x2020` and `1`, which OpenBSD and Linux check. Command timeouts in the four drivers run from 100 ms (NetBSD's default) to 20 s (Linux); IRIX waits at least 10 s. A command can be run polled: OpenBSD does so during attach. Unknown: whether a mailbox command written while the previous result is still held is refused or overwrites it. The QEMU model of this part refuses it, and its manual page cites no source for that; a trace on a real part would settle it.

Mailbox 4 doubles as the request queue pointer pair (the host writes the in-pointer, the chip updates the out-pointer, both at `0x78`) and mailbox 5 as the response queue pointer pair (`0x7a`: the chip updates in, the host writes out). They survive between commands, so a command that does not use them must not load them: IRIX's mailbox routine skips mailbox 4 for the response-queue init (`0x53`), set-retry-count (`0x32`) and set-target-parameters (`0x38`), and mailbox 5 for the 64-bit RAM load (`0x09`) and `0x38`. The skips are read from the code; that it protects the request pointer is inferred. The queue pointers are therefore mailbox registers, not a separate bank.

Commands a driver needs, in the order the sources send them (operand layouts are in the generated page):

1. Reset and bring up: soft reset in interface control and wait for it to clear; configuration 1 to `0x44` (burst, 128-byte threshold) with the RISC paused; semaphore to 0; HCCR reset, release and, in the sources that send it, the BIOS command; wait for mailbox 0 to leave busy; check the product string; no-op (`0x00`) and the register wrap test (`0x06`).
2. Firmware (below), then `0x02` execute at `0x1000`, `0x08` about-firmware (version in mailboxes 1 to 3) and `0x1f` firmware status (mailbox 2 is the outstanding request limit; OpenBSD clamps it to 512).
3. IRIX, for this part: set PCI control `0x37` (mailboxes 1 and 2 both 2; Linux's qla1280 sends the same value and comments mailbox 1 as the data DMA channel burst enable and mailbox 2 as the command DMA channel burst enable, inferred from those comments alone), set clock rate `0x34` (IRIX 80, the BSDs 100), the two queues, then per bus bus reset `0x18`, initiator id `0x30`, selection timeout `0x31`, retry count `0x32`, tag age `0x33`, active negation `0x35`, async data setup `0x36`, data overrun recovery `0x5a`, reset delay `0x3a`, and once system parameter `0x45` and firmware features `0x4a`. OpenBSD and NetBSD send the parameters and the per-target values (`0x38`, `0x39`) first, then the queues, then reset the buses. No source constrains the order.
4. Queues: `0x53` response queue then `0x52` request queue in IRIX (256 entries each) and NetBSD, the reverse in Linux. The 64-bit address goes in mailboxes 2, 3, 7 and 6 (bits 31:16, 15:0, 47:32, 63:48).

The init-control block the NT design asks about does not exist for this part: the parallel SCSI chips have none in host memory. Initialisation is the mailbox commands above plus the two queue-init commands. The Fibre Channel parts of the family have an init block; none of the SCSI paths read here uses one.

## Queue entries

Both queues are arrays of 64-byte entries. IRIX uses the 64-bit address entry types (command type 9, continuation type `0xa`) and 256 entries per queue (a `0x4000`-byte area each). The 32-bit types (1 and 2) exist and OpenBSD uses them; the response type is 3 either way. Offsets are in the generated page; the shape is:

- Header, 4 bytes: type, entry count, a system byte, flags (continuation 1, busy or full 2, bad header 4, bad payload 8). Command and status entries carry a 32-bit handle at 4.
- 64-bit command entry: LUN byte at 8, target byte at 9 (bus number in bit 7), CDB length at 10, control flags at 12 (tag bits 1 to 3, read `0x20`, write `0x40`), timeout in seconds at 16, total segment count at 18, 12 CDB bytes at 20, 8 reserved bytes, then two segments of (low address, high address, length) from 40. A continuation holds five such segments from 4. The 32-bit entry has four segments of (address, length) from 32 and its continuation seven from 8.
- Status entry: SCSI status at 8 (bit 9 sense valid), completion code at 10, state flags at 12, status flags at 14, sense length at 18, residual at 20, 32 sense bytes at 32.
- Marker entry (type 4): modifier at 10 (0 LUN, 1 target, 2 all), LUN and target as in a command. Send one after a bus reset.

Everything is little-endian in memory as the chip reads it. The IRIX source lays its C structures out in the big-endian host's view with fields reversed within each 32-bit word, and the shipped object byte-reverses every 64-byte entry per 32-bit word on the way out and on the way in (three call sites in the request builder, two in the interrupt handler). That is how a big-endian host built little-endian entries for an address-preserving DMA path; a little-endian host builds the Linux layout directly. The object treats the firmware image the same way: it copies it to a buffer and byte-swaps each 16-bit word before the DMA.

Completion codes and flags (`0` complete, `1` incomplete, `2` DMA error, `4` reset, `5` aborted, `6` timeout, `7` overrun, `0x15` underrun, `0x1c` queue full) agree across IRIX, Linux and OpenBSD. The handle is the driver's own 32-bit tag and comes back unchanged. Unknown: which phase bits (state flags `0x0100` to `0x4000`) a completed command reports, and whether a zero-data or short transfer sets its data-phase bits; a status capture from a real part would settle it.

## Firmware: loading, and the licence of the public image

The chip keeps no microcode; the host loads it. Every source loads at RISC address `0x1000` and starts it with `0x02`. There are two ways: OpenBSD and NetBSD write RAM one word at a time with `0x04` and verify with `0x07`; Linux and the IRIX object (for this part) DMA the image with the 64-bit load `0x09`, Linux in chunks and IRIX in one transfer of the whole image. The IRIX object's ISP1040 path uses word writes.

Image header, as read in all the images here (zero-based 16-bit word indexes): word 0 is `0x0804`, word 1 `0x1041`, word 2 zero, word 3 the length in 16-bit words, word 4 zero, then a copyright banner and the code. The IRIX image reads `0x0804 0x1041 0x0000 0x361d 0x0000` and the OpenBSD one `0x0804 0x1041 0x0000 0x36c9 0x0000`, so the length is word 3 in both and matches the file size (13,853 words is 27,706 bytes). What words 0 and 1 mean is not stated by any source held. The load address is not in this image header. Linux's `12160.bin` puts a six-byte header of its own ahead of the image: the version bytes 10, 4, 42, a zero byte, then `0x1000` as a little-endian word (word 2 of the file, which `qla1280.c` reads as the start address); the image follows at byte 6 (established, `firmware/qlogic/12160.bin.ihex` in the Linux history and the qla1280 firmware loaders). The 16-bit words of each ISP12160 image read here sum to zero modulo 65536 (checked on the IRIX image and the public one), which is what the verify-checksum command is expected to check.

- The IRIX 6.5.30 IP35 object carries three images, for the ISP1040, the ISP1080 family and this part. The ISP12160 one is 27,706 bytes (13,853 words, length word `0x361d`), banner "ISP1216 Firmware Version 10.04", load address `0x1000`. It is SGI's copy and is not committed or redistributable here.
- The public image is firmware 10.04.41 (10:30 Mar 21, 2003) in OpenBSD and NetBSD (`sys/dev/microcode/isp/asm_12160.h`) and 10.04.42 (15:44 Apr 18, 2003) in Linux's `qlogic/12160.bin` (14,025 words, length word `0x36c9`; 14,022 of the 14,025 words equal the BSD copy). It is a later build than IRIX's. That the public build runs on an IO9's chip is expected (Linux and the BSDs run it on this chip family), not observed.

Licence of the public image. The Linux firmware repository's `WHENCE` lists `qlogic/12160.bin` (with `1040.bin` and `1280.bin`) as "Licence: Redistributable. See LICENCE.qla1280 for details", SPDX BSD-3-Clause. Ben Hutchings added that in commit `a817a9b8707153ac723ddb1a534f451ff78c9ee8` (2015-10-18), whose message says the files had been available from QLogic's ftp site under a BSD-ish licence. `LICENCE.qla1280` is the three-clause BSD text with QLogic's copyright for 1995 to 2000: redistribution in source or binary form is permitted if source redistributions keep the notice and disclaimer and binary ones reproduce them in the documentation, and the author's name is not used to endorse derived products. The BSD source files carry the identical text in the header of `asm_12160.h`. Linux's earlier `firmware/WHENCE` (before that commit) read "Allegedly GPLv2+, but no source visible". Established: the terms as published in those headers and in `LICENCE.qla1280` permit redistribution with notices. Not established: the original publication by QLogic beyond the 2015 commit message. A project that ships the image reproduces the notice. The IRIX image is SGI's and carries no such licence.

## Microcode carried in the CPU PROMs

Added to answer whether the Origin and Fuel PROMs carry QLogic microcode and how they load it. Grades are this repository's; the
QEMU manual-page rating for what a stock PROM carries or relies on is *software expectation*. Nothing was run and no hardware was read.

**Yes: the I/O firmware is inside the base I/O image each CPU PROM nests.** The IP27 PROMs 6.11 and 6.156 and the IP35 PROMs 6.210 and 6.211
each hold a gzip stream of the base I/O PROM in their payload (payload offsets `0x66370` in 6.11, `0x75e00` in 6.156, `0x8bbb0` in 6.210 and
6.211; the IO6 PROM's whole payload is such a stream). Inflated, each image carries its own copy of QLogic RISC microcode, in the vendor's array
form: a branch word (`0x0078` for the ISP1020 and ISP1240 arrays, `0x0804` for the ISP1216 one), then `0x1041`, zero, the length in 16-bit words, zero, a banner
string, and the code, big-endian, the words summing to zero modulo 65536 (checked for the ISP1020, ISP1240 and ISP1216 arrays). The ISP2200 image's banner `02.00.35` is present, but the image has no `0x1041` header word, so its length and word sum were not located: a zero sum for it is **unverified**. Checked on the image files for the other three (a measurement of the files, not of the chip); the images are not committed.

| PROM | Inflated image offset of the array | Banner | Length (words) |
|---|---|---|---|
| IP27 6.11 | `0x9c8c8` | ISP1020 Firmware Version 02.26 | `0x2bda` |
| IP27 6.156 | `0xa9aa0` | ISP1020 Firmware Version 02.55 | `0x2bb6` |
| IP35 6.210 | `0x13ad60`, `0x140478`, `0x1473f0`, and the Fibre Channel image, banner at `0x14dfc5` | ISP1020 02.55, ISP1240 08.03, ISP1216 10.04, ISP2200 02.00.35 | `0x2b87`, `0x37b5`, `0x3537`, not read |
| IP35 6.211 | the same four, 40 bytes earlier (the Fibre Channel banner at `0x14df9d`) | the same | the same |

- **The part's own image is among them.** The ISP12160 image in IP35 6.210 and 6.211 is "ISP1216 Firmware Version 10.04", 13,623 words (`0x3537`), loaded
  at RISC address `0x1000` if the PROM's driver follows every source above (its call was not read). The IRIX 6.5.30 kernel object's copy of the same banner is 13,853 words, so the PROM and the kernel copies of the 10.04 banner differ in length. Observed on the image files; why is unknown, settled by diffing the two arrays word for word (the images are not committed, so this needs the binaries).
- **The older images also hold a QLogic self-test image.** "ISP1020 Self Test Firmware Version 01.00" sits in the 6.11, 6.156 and IO6 images beside the
  ISP1020 one. The 6.5.30 Octane PROM image carries the ISP1020 02.55 array twice and the self-test image once.
- **The IP27 ISP1020 array is the one in the source tree.** The 11,190-word (`0x2bb6`) array in the standalone-driver header equals the 6.156 image word for word
  over the first `0x2bb6` words; the banner inside says 02.55 (established on the image file).

**How the PROM loads it.** The IP27 base I/O PROM's driver, whose source is in the tree, does the following, and the 6.156 image carries the matching messages:
soft-reset the chip (the interface control register's soft-reset bit, a delay, then the RISC reset and release commands, then the BIOS-enable write);
run the mailbox register test (command `0x0006`, mailboxes 1 to 7 loaded with `0x1111` to
`0x7777`, each compared on return); set the bus configuration register; then load the image. The source also has a block that polls mailbox 0 for zero after the reset and starts the chip's own firmware, but it is compiled only with a `SOFT_RESET` option the source leaves commented out, so the mailbox-0 poll is not in the source's default sequence (whether the IP27 image was built with the option is unknown). The source offers two loads: one transfer by DMA
(command `0x0001`, risc address in mailbox 1, the DMA address halves in mailboxes 2 and 3, the length in mailbox 4) and one word at a time (command
`0x0004`, mailbox 1 the address, mailbox 2 the word). The 6.156 image carries the **word-at-a-time** failure string ("WRITE RAM WORD Command Failed") and no DMA-load
string; the source selects the DMA load only for the IP30 build, so for the IP27 PROM it loads word by word (the string and the source agree). It then verifies: it sums the words as it writes them and compares the sum with the chip's verify-checksum command
(`0x0007`; the image has "ISP Firmware Checksum mismatch: theirs, mine"), executes the firmware at the load address (command `0x0002`, the
image carries "EXECUTE FIRMWARE Command Failed") and asks the chip about the firmware (`0x0008`). The image also has the read-back message
("Firmware Data Mismatch"); the source reads the words back one at a time only when the checksums differ, so a model that gets the checksum right never sees it. Established for the source and the strings; the image's
exact order of calls was not traced instruction by instruction, so the order is **inferred** from the source.

The IP35 base I/O image carries a different driver ("qlfc_load_firmware failed", "Verify Checksum Command Failed", "RESET: starting firmware at address"), with
messages for a load, a verify and an execute, and a Fibre Channel path. Whether its ISP12160 load is the word-at-a-time or the 64-bit DMA load, and its order
of calls, were **not read**; the likely reading is the IRIX object's DMA load above (*inferred*, from the shared firmware source). The checksum the chip
verifies is the 16-bit word sum of the whole array including the leading branch word, zero modulo 65536 (checked on the ISP1020, ISP1240 and ISP1216 arrays).

**What a model needs.** A QLogic model has to accept the chip's own sequence: soft reset, mailbox register test, load at `0x1000`, verify checksum, execute, about-firmware.
The checksum rule above is the one the images satisfy. Whether the chip requires the self-test to finish before the first mailbox command is **unknown**.

## Channels and bus resets

Two channels, each a separate SCSI bus with its own selection timeout, reset delay and target state. The data sheet
gives the count and the drivers use it. The IRIX IP30 driver sends its per-bus reset command once for each bus, with
the delay in mailbox 1 and the bus number in mailbox 2, which is also how Linux `qla1280.c` lines 2552-2556 build it for the QLA12160. It sends its selection-timeout command with bus 0's value in
mailbox 1 and bus 1's in mailbox 2. The IP35 controller object builds its bus-reset request with the channel in
mailbox 2 and a byte it reads from the channel's state in mailbox 1.

The QLA12160 installation guide gives the Fast!UTIL "SCSI bus reset delay" as 0 to 15 seconds per bus, default 5,
and says that after a bus reset the firmware starts no SCSI activity for that many seconds. That is a software-expectation
statement about the setting. Taking the mailbox-1 value of command `0x0018` as the same hold-off, and the unit as
seconds, is inferred from the ISP1040 drivers. Whether the chip refuses, holds or fails commands during that time,
whether it posts an asynchronous reset event for a reset the host asked for, and whether one channel's reset quiets
the other channel, are all unknown.

The selection-timeout unit is milliseconds (inferred; see "What stock software requests" below). IRIX's SCSI driver header (source release 6.5.7, which predates this part but whose kernel driver is the multi-channel ancestor of the shipped 6.5.30 object) defines the default as 250 ms and the kernel driver sends command `0x31` with bus 0's value in mailbox 1 and bus 1's in mailbox 2 (IRIX source, `ql_set_selection_timeout`; established for what the driver asks, inferred that the shipped object does the same). The Linux qla1280 driver (`qla1280.c` line 2046) uses 250 too. What the chip does when that command is never sent is unknown.

The bus-reset mailbox 1 byte that the shipped controller object reads from the channel's state is the channel's bus-reset delay in seconds: in the IRIX kernel driver source, `ql_set_bus_reset` sends the channel's `Bus_Reset_Delay` in mailbox 1 and the channel number in mailbox 2, and that field comes from the kernel tunable `ql_bus_reset_delay`, whose master file gives 1 and says seconds. The same value goes to the reset-delay parameters command `0x3a` as bus 0's delay in mailbox 1 and bus 1's in mailbox 2, once at start-up. Established for the source, inferred that the 6.5.30 object matches it. Whether the firmware holds bus activity for the period is unknown (see above).

Whether the stock PROM overlaps the waits of several controllers, or what it programs for this part's selection timeout, was not read for the ISP12160: the standalone PROM driver in the source tree drives the ISP1040 only (device `0x1020`). For the ISP1040 the PROM walks adapters strictly one after the other with no overlap, see [the ISP1040 page](../isp1040/README.md).

## NVRAM

A 256-byte serial NVRAM (Microwire read command 6, 10-bit address phase in OpenBSD) holds an `ISP ` signature, a version byte, the bus configuration and per-target settings for both buses, subsystem ids at 250 to 253 and a byte checksum at 255 (all bytes sum to zero). OpenBSD's `qlw_nvram_1080` and Linux's `struct nvram` agree on every offset read: flags at 5, ISP configuration at 16, termination at 17, firmware features at 20, bus 0 at 24 (112 bytes: configuration 1, reset delay, retry count, retry delay, configuration 2, selection timeout at 30, queue depth at 32, 16 targets of 6 bytes from 40) and bus 1 at 136. No NVRAM read was found in the IRIX routines read; the object takes its parameters from its own defaults and the system's per-device configuration strings. A driver can ignore the NVRAM and send its own parameters. Whether the IO9 or IO-8 fits a valid NVRAM is unknown.

## What the Octane software does not do

The Octane PROM does not drive this part. Its SCSI attach routine accepts PCI vendor `0x1077` with device `0x1020`
only, and device `0x1216` does not appear in its image. Resets and selection timeouts in that PROM therefore carry
no channel word. The IP30 kernel's SCSI driver does handle device `0x1216`. It compares the device ID with both
`0x1020` and `0x1216` when it sets a controller's defaults.

## SCSI CD-ROM behind this part

A guest that boots a Linux 2.6.18 kernel (RHEL 5.11) or 2.6.5 (SLES 9) from a CD on this adapter and prints "Unable to identify CD-ROM format" is not reporting a failed READ TOC. The words come from the ISO 9660 filesystem mount (`isofs_fill_super`, label `out_unknown_format`, public Linux 2.6.18 and 2.6.5): the mount read sectors `start+16` to `start+99` and found no ISO primary volume descriptor, where `start` is the session start the CD driver reports. `cdrom.c` itself prints nothing like it. Established, from the public tree.

Where `start` comes from, and the READ TOC fields tested (`sr_cd_check` in the SCSI CD driver, `sr_get_last_session`, public 2.6.18; the same command layout in 2.6.5): when the media-change check sees a new disc the driver sends READ TOC (opcode `0x43`) with a 12-byte allocation length and the value `0x40` in CDB byte 9, that is the older SCSI-2 position for "format 1, multisession information" (the MMC position, byte 2 low bits, is left zero). It then tests, in the 12 returned bytes:

- the TOC data length in bytes 0 and 1: below `0x0a` means "drive does not support multisession" and the offset is forced to 0;
- byte 6, the first track number of the last session: `1` or less discards the start address and uses 0;
- bytes 8 to 11, big-endian, the start address of the last session: otherwise this is the sector offset added to 16 for the volume-descriptor search.

The disc-type tests in `cdrom.c` read per-track entries with READ TOC format 0: bit `0x04` of the control nibble (low half of byte 5 of the track descriptor) says "data track"; a disc with no such track is classed audio, a different failure from this one. A target that ignores the byte-9 format field and returns the plain TOC (format 0) gives byte 6 = track number 1 and a first-track address of 0, which also ends in offset 0. Unknown: which of these a given guest's failing run hit. It would be settled by capturing the first READ TOC command's CDB and its 12 returned bytes and comparing bytes 0 to 1, 6 and 8 to 11 against a plain SCSI CD on another adapter.

## Semaphore

Read as the interrupt discriminator above and written to zero to release the mailbox registers. The SCSI section of the Origin 300 IO-8 board test writes the semaphore while it is already set and then expects
bits 0 and 1 to read back as `0x3`; the test's own message labels bit 1 "busy". This page asserts only what the test needs: after those
two writes bit 1 reads as set. That is the diagnostic's expectation (established), not a chip fact. OpenBSD and IRIX name bit 1
"status" but neither reads it, and no source states a rule for when the chip sets or clears it, so a model must not invent one: storing
bits 0 and 1 as written satisfies the test.

## Host-bus facts for a Windows NT driver

- The part is a PCI bus master with 64-bit data and dual-address-cycle support (data sheet). Linux and IRIX name interface status bit 14 as the 64-bit slot indicator. Whether the IO-8 or IO9 wires the upper lanes, and so what bit 14 reads there, is unknown.
- IRIX uses the 64-bit queue and load commands only; a driver restricted to 32-bit DMA addresses can use the 32-bit forms, as OpenBSD does.
- PCI configuration: OpenBSD sets memory-write-invalidate, parity and SERR in the command register, a latency timer of `0x80` and a cache line size of `0x10`, and clears the expansion ROM enable. Those are driver choices, not stated chip requirements.

## PCI configuration

Software expectations unless marked: the Origin 300 IO-8 board diagnostic `io8bt` writes these registers and requires them to read back, which states what the diagnostic expects, not a measured chip fact. A model run traced its configuration cycles; that is not independent evidence.

- Command (`0x04`): the diagnostic writes `0x156` (SERR enable, parity-error response, memory write and invalidate, bus master, memory space) and requires all five bits back, so the part implements them. Memory write and invalidate and parity response are corroborated by the data sheet (page 2: PCI cache commands supported; page 1: PCI 2.1 compliance). The other Command bits are unobserved. Inferred.
- Cache line size and latency timer (`0x0c`): the diagnostic writes `0xf8ff` and requires it back, so the latency timer is implemented. Its width is unknown, because the test writes zeros in the low three bits. A configuration dump after an all-ones write to that byte would settle it.
- Power management: capability pointer `0x44` and a version 1 power-management capability with a zero next pointer; the diagnostic writes `0x100` (event enable, state D0) to the control word at `0x48` and requires it back. The data sheet (page 2) claims the minimum capabilities of revision 1.0 and describes the states D0 to D3, with D3 entered by software (hot) or by removing power (cold). Whether the part advertises event support is unknown.
- Status reset word `0x02b0` is a compatibility choice taken from public configuration captures of same-revision functions. The word and capability bytes of an Origin 300 IO-8 after reset are unknown; a raw configuration dump taken after a PCI reset would settle them.
- The data sheet gives a 64-bit, 66 MHz or 33 MHz PCI interface with dual-address cycles. Whether the IO-8's on-board bus carries the upper 32 lanes is unknown ([Host-bus facts](#host-bus-facts-for-a-windows-nt-driver)).

## Reset

Unknown: no source states a register reset value (see "What the contract rests on"); would be settled by the vendor's programming manual, which is not held (the Library has the 1999 data sheet, four pages with no register map), or by reading every register on a chip before firmware writes it. What the drivers depend on after reset is in [Mailbox protocol](#mailbox-protocol): `0x44` in configuration 1 with the RISC paused, semaphore 0, mailbox 0 leaving busy, and the chip's PCI configuration in [PCI configuration](#pci-configuration).

## Revision differences

- The captured Origin 350 chip reports PCI revision `0x06` ([the IO9 wiring question](../../questions/ip35-io9-pci-wiring.md)). No other revision of the ISP12160 is held.
- The ISP12160A (33 and 66 MHz versions) is "host-software compatible with the ISP12160" and pin compatible with the ISP12160 and ISP1280 (data sheet, page 1). Which one the SGI boards fit is unknown; would be settled by reading the marking on a board or a PCI revision capture from each board.
- Linux treats the ISP10160 and ISP12160 alike (`IS_ISP1x160`): they use the Ultra3 target-parameter layout with a parallel-protocol-request enable, where the ISP1040 and ISP1080 use the older layout. Established.

## Errata and driver workarounds

- Linux sets the FIFO threshold to 4 for this part (3 for the ISP1040), enables DMA arbitration between the two channels with bit 13 of configuration 1, and sets the "fast memory enable" parameter. Its comment says the values were found by testing on ISP12160s and that the vendor header is unreliable, so no source states the meaning. Established.
- The BIOS command after reset is sent by IRIX 6.5.7, OpenBSD and NetBSD with bit 0 clear, by Linux as part of one `0xb000` write, and not at all by the shipped 6.5.30 IP35 object ([Host registers and banks](#host-registers-and-banks)). A model must accept all three.
- The IRIX burst-size workaround for the ISP1040B dump-RAM bug is on [the ISP1040 page](../isp1040/README.md#errata-and-driver-workarounds); no source says the ISP12160 has the same bug.

## Board wiring

One chip with two SCSI channels sits at PCI device 1 on head F of the Origin 300 IO-8 and of the Fuel's IO-8 ([Fuel board](../../platforms/ip34/fuel-board.md), public captures), and at logical device 2 of the IO9's PIC on the Origin 350 (configuration window 3; see [the IO9 PCI wiring question](../../questions/ip35-io9-pci-wiring.md)). The interrupt input follows the IRIX software rule for the device number ([the interrupt-input rule](../../platforms/ip35/origin300-head-e-option-slots.md#2-the-interrupt-input-rule); the pin-level wiring is not documented). GPIO registers `0xcc` and `0xce` drive the SCSI terminators in Linux (`gpio_enable`, `gpio_data`: bus 0 control in bits 3:2, bus 1 control in bits 1:0, auto-termination support in bit 7); which of these the SGI boards wire is unknown, and would be settled by the IO-8 or IO9 schematic or an IRIX `ql` attach trace.

## What stock software requests of the controller, beyond the register contract

**Selection timeout (`0x31`).** No ISP12160 document or capture states what the command does. Linux `qla1280.c` (db2ddb87) lines 2281 to 2284, NetBSD
`isp.c` (07004b2a) lines 1266 to 1269 and OpenBSD `qlw.c` (50f3b2c1) lines 353 to 355 write mailbox 1 for bus 0 and mailbox 2 for bus 1, and `qlw.c`
handles this chip (`QLW_GEN_ISP12160`, line 201); the cited lines have no part-specific branch. Everything about it for this part is inferred from the
[ISP1040 evidence](../isp1040/README.md): the operand layout (the part has two buses, so both operands are meaningful); the unit (milliseconds, default
250, one attempt; the ISP1040 page grades the unit inferred and the chip's own default unknown); that completion comes no earlier than the programmed value;
and that a bus reset completes a command in selection with the reset status. Unknown: whether zero means no wait and whether queue initialisation leaves a
waiting command alone.

**RAM load and dump, checksum.** The stock base-I/O PROM 6.210 SCSI diagnostic prepares flat load RAM (`0x0001`) and dump RAM (`0x0003`) against this part
in its DMA test (disassembly and a live debugger trace; established); an implementation that rejects both answers invalid-command `0x4001` and the
diagnostic prints "SCSI failed diag ... Failed SCSI DMA test". This supersedes any reading of those opcodes as unobserved on this part. The 16-bit address
field does not prove all 65,536 words are populated, so the physical RAM size and reset contents are unknown, as are the DMA-failure result and partial-transfer
behaviour. Checksum (`0x0007`) takes a start address in mailbox 1; the image length is image word 3 (zero-based, the fourth word; see the image header above); the sum
of that many 16-bit words modulo 65,536 comes back in mailboxes 1 and 2 and the command succeeds only if it is zero. The IRIX 6.5.30 object carries a
separate 27,706-byte ISP12160 program of `0x361d` words whose header word 3 is also `0x361d` (established; no program bytes are recorded
here). The completion code for a malformed length or range is unknown; a firmware description or a trace of the command with a bad length on a real part would settle it.

**Missing-target status flags (established).** IRIX validates the status-flag word of a completion for an
absent target: an incomplete completion with the got-target state flag clear is a selection timeout only when selection-timeout bit `0x0040` is set in the
status flags, and otherwise a hard error for every absent target it scans ([the ISP1040 completions page](../isp1040/completions.md#absent-targets-and-selection-timeout),
IRIX 6.5.7 source and the 6.5.30 objects; the ISP12160 branch of the 6.5.30 IP35 object was not read separately). An emulated Origin 200 with this adapter
as a plug-in showed the same two outcomes. This is one consumer's requirement, not a hardware measurement: what real silicon reports in this word, how long it takes
and what it leaves in the residual field are open, settled by a capture of status entries over a bus scan with absent targets.

**Abort device and bus reset requests.** The selected IRIX object builds abort device (`0x0016`) with mailbox 1 holding channel in bit 15, target in bits
14:8 and LUN in bits 7:0 and mailboxes 2 and 3 zero (scope: outstanding requests for one LUN on one target and channel, a bounded reading of the explicit
selector, since the object exposes no request handle), and bus reset (`0x0018`) with mailbox 1 a byte read from the channel's state and mailbox 2 the channel
number (the object alone does not name the mailbox-1 value or its units). The bus-reset shape matches Linux's mailbox placement. Abort device differs from
command abort (`0x0015`, which carries a handle) and from target reset (`0x0017`, whose reviewed Linux selector omits the LUN). Whether the hold-off is per
channel is unknown for the part itself; a reset of one channel quieting the other is not established. A QLogic firmware description, or a bus trace that resets one channel and then sends a command to the other during the delay, would settle it.

**Semaphore busy bit.** The held QLogic documents (the 1999 ISP12160A data sheet, four pages, and the ISP1000, ISP1020B/1040B, ISP1040B, ISP1040C, ISP1080,
ISP10160A, ISP1240 and ISP1280 data sheets) contain no register-level semaphore description and none of them contains the word "semaphore"; a scoped Library
search of the project documents and technical publications found no QLogic technical manual. The board test fails a model that answers `0x1` with "Testing
bus semaphore register busy bit (2^1). Tried to write semaphore when it was already set", so the test needs bit 1 to read back set (it calls it busy; see Semaphore above for what this page asserts). Unknown: the chip's rule for bit 1; would be settled by a QLogic technical manual with the register definition or a register read on a real part.

**PCI configuration.** What remains unknown is the physical reset word and capability bytes: a raw configuration capture after IO-8 PCI reset
would replace the compatibility selection (Status word `0x02b0`, pointer `0x44` at offset `0x34`, capability at `0x44` with ID `0x01`, power-management
version 1 and a zero next pointer, the remaining capability bytes unobserved). The Command bits other than the five the diagnostic requires (I/O space,
special cycles, VGA palette snoop, wait-cycle control and fast back-to-back) are unobserved. The event enable in the power-management word may be held
without the capability advertising event support (PCI makes it read-only on a function reporting none); the data sheet claims only the minimum power
management of revision 1.0 and the D0, D3 hot and D3 cold states. Two mailing-list configuration captures for same-revision functions would settle it.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Host registers and banks](#host-registers-and-banks) and [registers.md](registers.md) |
| reset values | [Reset](#reset) |
| bring-up sequence | [Mailbox protocol](#mailbox-protocol) |
| interrupts | [Mailbox protocol](#mailbox-protocol) and [Semaphore](#semaphore) |
| DMA and descriptor formats | [Queue entries](#queue-entries) |
| byte order | [Queue entries](#queue-entries) and [Host registers and banks](#host-registers-and-banks) |
| error behaviour | [Channels and bus resets](#channels-and-bus-resets) and [Queue entries](#queue-entries) |
| timing and ordering | [Channels and bus resets](#channels-and-bus-resets) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [What the Octane software does not do](#what-the-octane-software-does-not-do) and [Microcode carried in the CPU PROMs](#microcode-carried-in-the-cpu-proms) |
| pixel formats and arithmetic | Not applicable: a SCSI controller moves bytes and carries no pixel data |
| algorithms | [Firmware: loading, and the licence of the public image](#firmware-loading-and-the-licence-of-the-public-image): the image's 16-bit words sum to zero and the driver checks that with the checksum command. The RISC computes the sum over RAM; the driver sees only the result (established) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Not known

- Reset values of every register, the chip's NVRAM defaults, and the contents of the two identity words.
- Set-PCI-control (`0x37`) is the burst enable for the data and command DMA channels, bit 1 of each operand (inferred from the Linux qla1280 comments alone); set-system-parameter (`0x45`) carries the NVRAM's ISP parameter word unchanged (inferred: Linux sends it from NVRAM, one driver only; its bits are unknown). Unknown: the bits of that word, bit 9 of IRIX's firmware features word, and the unit and range of the clock-rate operand (IRIX 80, the BSDs 100, Linux 40 and only on the older ISP1x40 parts, so a clock in MHz is inferred, not stated). A vendor programming manual, or reading what the firmware does with each, would settle them.
- Which SXP bank is which bus, and the SXP register layout for this part (no driver needs it while the firmware drives the bus). Settled by a vendor manual, or by selecting each bank on a part with a device on one bus only and reading the SXP status.
- Whether the public firmware, a later build than IRIX's, behaves on an IO9; IRIX's own image is the only one known to run on that board.
- Whether the IO-8 on-board bus carries the 64-bit lines to this part.
- The chip's reset value and capability bytes in PCI configuration space, and the width of its Latency Timer (the
  diagnostic's writes are recorded under PCI configuration).
- The semaphore busy rule.
- What the firmware does with `0x3a` (reset delay parameters; its operand layout is in Channels and bus resets), the chip's selection timeout
  when unprogrammed, and whether a non-zero bus-reset delay holds bus activity on the chip itself. A firmware description, or a bus trace
  of a command sent during a non-zero delay, would settle them.
- The selection-retry count, and whether the firmware retries a selection on its own.
- The register and DMA byte lanes on a little-endian CPU behind the PIC; that settles with the PIC lane question.

## Cold read

Last read at c00fd4a6e64b on 2026-12-24: 6 gaps fixed, 2 hardware-only, 16 model approximations listed below.

- Selection timeout: the model's unprogrammed default is 250 ms; the chip's own default is unknown.
- Selection timeout: the model completes at exactly the programmed value; the page says no earlier than.
- Selection: one attempt, no retries; whether the firmware retries is unknown.
- Bus-reset hold: the model holds commands on that bus for the delay; whether the chip holds them is unknown.
- RAM: the model has 65,536 words, all populated, and refuses spans past the end; the RAM size is unknown.
- Flat load and dump RAM transfers always succeed in the model; the DMA failure result is unknown.
- Execute firmware (`0x02`): the model answers complete and runs no firmware.
- Mailbox command while a result is held: the model refuses it and keeps the result; what the chip does is unknown.
- BIOS command `0x9000` is accepted and does nothing; its effect on where the RISC runs from is unknown.
- PCI Status resets to `0x02b0`; the cold reset word is unknown.
- Power management: version 1 capability with the PME enable bit held; whether the part advertises event support is unknown.
- Command bits beyond the five the diagnostic needs: special cycles, VGA palette snoop, wait-cycle control and fast back-to-back are read-only and the rest writable in the model; unobserved on the part.
- Latency Timer: all eight bits writable in the model; the width is unknown.
- Bus configuration 0 reads zero in the model; its contents are unknown.
- Missing target: the model sets the 0x0040 timeout status bit for an absent target; what the chip reports is unknown.
- Completion phase bits: the model derives them from what each request did; which bits the chip reports is unknown.
