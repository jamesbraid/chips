# Visual Workstation 320 and 540: the SCSI controller

Which SCSI part the Windows NT 4.0 and Windows 2000 software and the firmware expect, how they drive it, and what an
emulated machine must supply. Grades as in the [repository rules](../../AGENTS.md) and the [platform README](README.md#sources-by-origin).
Everything below was read from the shipped SGI install media (the NT 4.0 install CD, Disk 1, and its recovery-disc twins),
the SGI NT 4.0 and Windows 2000 setup tables, PROM 1.0006 and 1.1005, and the 540 owner's guide. No QLogic programming
manual for these parts is held, so register facts beyond what the binaries do rest on the public Linux driver family.

## Answer

- The SCSI controller is a **stock QLogic part, not an SGI ASIC**: the single-channel Ultra2 (LVD, 16-bit) ISP1080, PCI
  `1077:1080`. SGI's firmware binds only that part (1.1005), and shipped the QLogic NT 4.0 miniports for it and for the
  dual-channel ISP1240 (`1077:1240`) on the install CD. No SGI-specific miniport, INF or PCI subsystem match exists for SCSI.
  Established (all of it read directly, below).
- It is **not on the system board's specification list**. The 540 guide's system-board table (table A-5) names no SCSI
  port, yet the same guide says the three internal Ultra2 bays "connect to the system board" through SCA connectors and that
  the machine "has an Ultra2 SCSI controller". Both can hold if the controller is a QLogic ISP1080 card on a PCI slot or an
  on-board ISP1080 that the table omits. The guide does not say which, and the firmware cannot tell the two apart (it sees a
  PCI function either way). Unknown; "option PCI card" is an inference. The 320 side was not re-read
  here: the platform README's "option card" row for the 320 stands as it was.
- A 540 or 320 with no SCSI part boots from IDE; the firmware lists IDE and SCSI factory boot entries separately.
- An emulated machine can use an existing QLogic ISP model with a new `1077:1080` identity (and `1077:1240`), no option ROM,
  and no SGI-specific behaviour. What it must supply is listed [at the end](#what-an-emulator-needs).

## What was already in this repository

| Page | What it said about SCSI before this one |
|---|---|
| [README](README.md) | One table row: SCSI is a PCI option card (inferred), and a Linux note that is not confirmed here (see [open items](#open-items)) |
| [boot-path.md](../../software/firmware/visws/boot-path.md#boot-devices-and-drivers-11005) | PROM 1.1005 registers a `ql1080` driver for `1077:1080` only; register use "not traced"; the ARC names `scsi(2)disk(0)...` |
| [firmware.md](../../software/firmware/visws/firmware.md) | Release-note facts: QLogic adapter limit raised 4 to 8 (1.0004), QLogic 2100 Fibre Channel card (1.0005), `scsi()` replacing `multi()` (1.1002), ql1240 messages gone (1.1003) |
| [nt-hal.md](../../software/visws/nt-hal.md) | The PROM binds only an ISP1080, "a PCI card in an option slot" (inferred) |
| [devices/isp1040](../../devices/isp1040/README.md), [devices/isp12160](../../devices/isp12160/README.md) | Register contracts for two other QLogic parts. Neither is the ISP1080 or ISP1240 |

There is no `devices` page for the ISP1080 or ISP1240, and no register definitions. This page is written as a platform
page for that reason. Nothing in the register contracts of the two existing pages was changed: the ISP1080 is not either
of those parts, and a sibling chip is not evidence ([rules](../../AGENTS.md#labels)).

## Which parts, and what each source says

| Part | PCI id | NT 4.0 miniport on the SGI install CD | Windows 2000 setup table | PROM 1.0006 | PROM 1.1005 |
|---|---|---|---|---|---|
| ISP1020 (older single-channel Fast/Ultra) | `1077:1020` | `ql10wnt.sys` (stock NT file) | `ql10wnt` | not bound | not bound |
| ISP1080 | `1077:1080` | `ql1080.sys` | `ql1080` | bound (record at `1.0006@0xf27570`), node name `QL1080` | bound, node name `QL1080` |
| ISP1240 (dual channel) | `1077:1240` | `ql1240.sys` | `ql1240` | bound (record at `1.0006@0xf29e00`), nodes `QL1240/0` and `QL1240/1` | not bound; no ql1240 strings at all |
| ISP2100 (Fibre Channel) | `1077:2100` | none on the CD | `ql2100` (stock) | special case in the PCI scan only | special case in the PCI scan only |

Sources, all established as statements of that file: the NT 4.0 text-setup table (`TXTSETUP.SIF`) marks `ql1040.sys`,
`ql1080.sys`, `ql1240.sys` and the SCSI-driver entries `ql1240` and `ql1080` with the comment "Added by SGI", and maps the
service names to the adapter identifiers `QL1240/0` and `QL1080` (the strings the firmware's hardware tree reports) in its
`[Map.SCSI]` section; the Windows 2000 SP4 setup table lists all of `ql1080`, `ql10wnt`, `ql1240` and `ql2100` stock, with
`PCI\VEN_1077&DEV_1080`, `DEV_1240`, `DEV_1020` and `DEV_2100&SUBSYS_00011077` in its hardware-id lists.
The text-setup table also lists a `ql1040.sys` that is not a file anywhere on the CD (only `ql10wnt.sys` is): a dead entry.
Windows 2000 needs nothing from SGI for SCSI; its in-box drivers match the same ids. Whether the in-box 2000 files are the
same builds as the SGI NT 4.0 ones was not compared.

The ids `QL1240/0` and `QL1080` are the node names the PROM publishes, so the NT 4.0 text-mode setup picks the miniport by
matching them. That the installer matches the firmware's name for the adapter to `[Map.SCSI]` is inferred from the table's
shape (the matching code was not read). It means the PROM and the install CD agree on those two names exactly.

### The NT 4.0 miniports (established: file headers, strings, install files)

| | `ql1080.sys` | `ql1240.sys` |
|---|---|---|
| Size | 40,032 bytes | 38,144 bytes |
| SHA-256 | `7dcda5aa2f2393f4e9b5918bce247ca10286785a56ae62e9de67bfeba0e939f4` | `d35a387f96591176c2f6acc8f6b448e757586a6eb753ac054fe6356b9e90956e` |
| Vendor string | QLogic Corporation, version `1.14R2.13.14` | QLogic Corporation, version `1.03R2.04` |
| Link time (PE header) | 1998-10-30 | 1997-10-24 |
| Embedded RISC firmware banner | "ISP1240 Firmware Version 02.13" | "ISP1240 Firmware Version 02.04" |
| PCI id compared | `10771080` (vendor then device, as text) | `10771240` |
| SCSI buses reported to the port driver | 1 | 2 |
| Default maximum scatter/gather list written by the INF | `0x41` (65 segments) | `0xff` (255 segments) |
| Start type, group | boot start, "SCSI Miniport" | boot start, "SCSI Miniport" |

The install files (`Oemsetup.inf`, `Txtsetup.oem`, `Readme.txt`) are QLogic's own: provider "Microsoft", no SGI string, and
the only registry value written is `MaximumSGList`. The readme says NT 4.0 supports up to 256 segments of 4096 bytes (1 MiB)
and that the default without the registry value is 64 KiB transfers. Both files also exist on the install CD as plain
drivers under `I386\`. The ISP1080 driver's firmware banner says "ISP1240": the one RISC firmware family covers the 1x80 and 1x40
parts, and the ISP1080 driver carries it. The banner text was decoded once from 16-bit-swapped storage and the decode
rechecked against the raw bytes.

## PROM drivers

PROM 1.0006 contains a `ql1080.c` driver and a `ql1240.c` driver (strings; each registers a PCI record with its
vendor and device id, an attach routine and a remove routine). PROM 1.1005 contains the `ql1080` driver only (established:
no ql1240 string survives in the unpacked main and data modules; the removal is listed in the release notes' "ql1240
messages removed" row, firmware.md). Details of the attach, read in both images (`1.0006@0xf29e90` for ql1240;
`1.1005@0x11218aa`, `0x11219e7`, `0x112171e` for ql1080), established:

1. Interrupt line and pin: if config byte `0x3c` (interrupt line) is zero the PROM writes 10; if byte `0x3d` (interrupt pin)
   is zero it writes 1. Both are read back.
2. PCI command: OR `0x15` (I/O space, bus master, memory-write-and-invalidate). The memory-space bit is **not** set.
   Expansion ROM base (`0x30`) bit 0 is cleared. Latency timer (`0x0d`) and cache line size (`0x0c`) both get `0x40`.
3. The ISP is reset and probed over **port I/O** (16-bit `in`/`out` from the adapter's base): write `1` to `+0x08`
   (soft reset), then `0x1000` (reset RISC), `0x3000` (release RISC) and `0x9000` to the host command register at `+0xc0`
   with a short delay after each, then read mailbox 0 (`+0x70`) up to 2000 times until it reads zero. The names of the three
   host commands are inferred from the public Linux driver family (reset RISC, release RISC, disable BIOS); the values and
   order are read from the code.
4. The check that the chip is alive and is an ISP: mailbox 0 reads `0`, mailbox 1 (`+0x72`) reads `0x4953`, mailbox 2
   (`+0x74`) reads `0x5020` or `0`, mailbox 3 (`+0x76`) reads `0x2020`, mailbox 4 (`+0x78`) reads `1`. That is "ISP  " in
   mailboxes 1 to 3 with mailbox 4 equal to 1. Any other value fails the adapter. Established for this driver; the
   mailbox-2 "or zero" is as the compare is written.
5. The driver then allocates one 4 KiB block (the second ring starts `0xc00` bytes in), downloads firmware and reads the
   target list; the register level of those steps was not traced in the PROM. The adapter's names `QL1080`, `QL1240/0` and
   `QL1240/1` are strings in the data module; that they are the hardware-tree node names is inferred from the setup table's use of them.

The firmware's boot entries for SCSI use `scsi(2)disk(0)rdisk(0)partition(1)` and `(2)` (labels "Windows 2000 SCSI Default" and
"WinNT 4.0 SCSI Default"), against `scsi(0)` for the IDE channels. Which controller ordinal the PROM gives a QLogic card
(here 2) after the IDE channels is established as a string; how the PROM counts when only one IDE channel exists (the 540) is
unknown.

The SCSI part is **not** touched by the Lithium special case in the PCI scan: that case (a per-device Lithium word altered
when a QLogic `1077:2100` Fibre Channel function is seen, [prom-console-path.md](../../software/firmware/visws/prom-console-path.md))
names only device `0x2100`. So a SCSI card needs no bridge-window tweak (established that none is made for it).

PROM 1.0002 carries the text "ISP1040" and a "MAILBOX REGISTER TEST" string in its uncompressed part. Only the strings were
seen; they show a QLogic diagnostic exists in the image, not that an ISP1040 is on a board (unknown).

## What the NT 4.0 miniport does (read for register use)

Read from the INIT section's find-adapter routine in full and by a scan of every register access call in the rest. Offsets
are from the base the port driver maps.

- **Configuration space.** `ScsiPortGetBusData` reads the first 64 bytes. It sets command bits `0x14` (bus master and
  memory-write-and-invalidate; bit 0 and bit 1 are left as the HAL's resource assignment set them), clears bit 0 of the
  expansion ROM base (`0x30`), and writes the whole 64 bytes back at offset 0. It never reads or writes the interrupt line
  or pin. Established.
- **Which range.** It uses the **second** access range the HAL reports for the device (index 1) and treats it as memory when
  the range is flagged memory. With register access through `ScsiPortReadRegisterUshort` and `WriteRegisterUshort`
  (memory-style), the driver cannot work on a port-I/O range; so the device must present a memory BAR as its second BAR and
  the resource list must put it second. Established for the driver; that the second range is PCI BAR 1 follows from NT
  listing a device's BARs in order (inferred), and agrees with an ISP1080 that has BAR 0 as I/O and BAR 1 as memory (public
  Linux driver family: inferred).
- **Registers touched** (16-bit accesses; offsets collected from the call sites): `+0x04`, `+0x06`, `+0x08`, `+0x0a`, `+0x0c`,
  mailboxes `+0x70` to `+0x7e`, host command `+0xc0`, and writes at `+0xcc` and `+0xce`; reads at `+0xf2`. That is the
  bus-configuration, interface-control, interface-status, semaphore, mailbox and host-command layout the existing ISP1040
  contract lists at the same offsets ([devices/isp1040](../../devices/isp1040/README.md)). The offsets `+0xcc`, `+0xce` and
  `+0xf2` have no entry there and are not named by any source held (unknown). The scan took the nearest preceding address
  arithmetic to each access, so an offset reached through a computed pointer could be missed; treat the list as the minimum.
- **Mailbox opcodes issued** (call-site immediates, with the number of input and output mailboxes): `0x01`, `0x02`, `0x04`,
  `0x10`, `0x11`, `0x15`, `0x17`, `0x18`, `0x1a`, `0x30`, `0x31`, `0x32`, `0x35`, `0x36`, `0x37`, `0x38`, `0x39`, `0x45`, `0x4a`,
  `0x5a`. Their roles (load RAM, execute firmware, queue initialisation, abort, bus reset, start queue, initiator id,
  selection timeout, retry count, negative-state, data-setup time, PCI parameters, target and device-queue parameters) are the
  conventional ones of the public QLogic driver family and were **not** re-checked against a held source here: inferred. The
  existing ISP1040 page already records `0x18`, `0x31`, `0x32` and `0x38` as established there.
- **Firmware.** The driver downloads its own RISC firmware (the ISP1240-family image above) into the chip; a model does not
  have to contain firmware, it has to implement the load and execute commands the driver issues. Established that the image
  is carried in the driver; that it is loaded by the load-RAM command is inferred from the symbol names the driver keeps
  (`_LoadRiscCode`, `_risc_code01`) and the opcode list.
- **Serial EEPROM.** The driver reads 128 words through the NVRAM register (`+0x0e`, bit-banged) and accepts the contents
  only if the first four bytes are "ISP " (`0x49 0x53 0x50 0x20`). Otherwise it uses built-in defaults (initiator id 7, bus-reset delay 5, selection timeout 250 (`0xfa`)).
  Established for those three (read from the INIT section's default block); the other default fields were not decoded. An empty or echo-only EEPROM is therefore enough.
- **Port driver limits.** Bus master, scatter/gather, 32-bit addresses (no 64-bit address flag set in what was read), maximum
  transfer length `0xffffff`, up to 255 physical breaks (set from the `MaximumSGList` registry value plus one, clamped), one bus
  (1080) or two (1240), initiator id taken from the EEPROM or defaults. Established for the fields read; field names follow
  the NT 4.0 port-driver configuration structure's layout (inferred from offsets).
- **Interrupts.** The driver takes the interrupt vector and level the HAL assigns and registers one interrupt routine. It does
  not touch the PCI interrupt-line register, and it does not set an interrupt mode. NT's HAL fills the line register with an
  ordinal and maps it back to a Cobalt interrupt entry ([README](README.md#sources-by-origin), [interrupts.md](interrupts.md)):
  nothing SCSI-specific. Which entries a card in a given slot receives is the same slot map as any other card, and is only
  partly known (README: "which bus a SCSI card sits on" is unknown).

### Anything SGI-specific?

Looked for and **not found**:

- no SGI string or SGI branding in either miniport, their INFs or readmes;
- no PCI subsystem id match in the install files (the Windows 2000 setup table has a subsystem match for the Fibre Channel
  card only, a stock row);
- no call into a VW HAL routine from the miniports (their imports are the port-driver calls only);
- the PROM's attach differs from NT's only in the defaults it writes for interrupt line and pin (a PROM service so that a
  card the scan found has a usable line before the HAL assigns its own) and in using port I/O.

What SGI did add is the **integration**: the NT 4.0 text setup knows the two miniports, so a SCSI system disk can be chosen
at the first screen without a driver floppy, and the PROM carries native drivers so that the loader can read the boot
partition from SCSI before NT runs. Release notes for the driver pack (named in [nt-drivers.md](../../software/visws/nt-drivers.md))
carry QLogic card instructions that were not read in full here.

## Option ROM and BIOS expectations

- The PROM does not need an option ROM for this part. It has its own driver; it clears the card's ROM enable bit.
- The PCI scan notes any expansion ROM it finds and runs the legacy-BIOS (real-mode) task only if one is found or the
  `DosBoot` variable begins with `y` ([boot-path.md](../../software/firmware/visws/boot-path.md#legacy-bios-and-the-acpi-tables), established).
  A retail ISP1080 card ships with an x86 ROM, so a real card could make the PROM run the V86 task. Whether SGI's cards or
  the 540's on-board part had that ROM enabled is unknown. For an emulated card the safe choice is **no ROM**, which keeps the
  V86 task out of the boot.

## What an emulator needs

1. **PCI identity**: vendor `0x1077`, device `0x1080` (single channel), class mass-storage/SCSI. The PROM binds on vendor and
   device alone and NT 4.0 on the text `10771080`; revision and subsystem ids are not tested by any binary read. The ISP1240
   variant would be `0x1240` with two buses (optional: the 1.1005 firmware and the Windows 2000 setup path do not need it,
   and 1.0006's ql1240 driver is the only user besides the NT 4.0 `ql1240.sys`).
2. **BARs**: BAR 0 port I/O (the PROM uses it), BAR 1 memory (NT uses it). Both must decode the same 256-byte register file
   (as the existing model's "memory BAR is an alias of the I/O BAR"). Size probing must work. No expansion ROM BAR content.
3. **Registers**: the offsets above, with `+0x08` soft reset, `+0xc0` host commands (`0x1000`, `0x3000`, `0x9000` and the rest of
   the public set), mailbox 0 reading zero a short time after a reset, the signature in mailboxes 1 to 4 at reset
   (`0x4953`, `0x5020`, `0x2020`, `1`), the semaphore and interrupt-status registers, and the NVRAM register returning a
   serial-EEPROM-shaped stream (an all-ones or absent EEPROM selects the driver defaults).
4. **Mailbox commands** of the list above, including firmware load and execute, request and response queue initialisation,
   bus reset, and the set-parameter commands the driver issues once during start-up, returning success.
5. **DMA**: 32-bit bus master, with the Lithium bridge's PCI memory window ([Lithium](../../devices/lithium/README.md)) in
   front of main memory; SCSI DMA through the bounce-buffer path noted in the HAL when a buffer is high
   ([hal-requirements.md](../../software/visws/hal-requirements.md)).
6. **Interrupt**: one level-triggered PCI interrupt through the slot's Lithium pin, following the pin-to-Cobalt map in
   [interrupts.md](interrupts.md). The PROM's defaults for line (10) and pin (1) apply only when the scan leaves them zero.
7. **Placement**: the card sits on a PCI bus behind a Lithium bridge. Which bus is open; devices 0 to 3 on bridge B and the
   slot rows of bridge A both carry interrupt pins ([README](README.md)). Pick a device number with an interrupt pin wired.

**Can the existing emulator model serve?** The emulator tree this repository's machines use has one QLogic ISP model with two parts,
the ISP1040 (`1077:1020`, one channel) and the ISP12160 (`1077:1216`, two channels), written for the MIPS boards.
It already has what the list needs structurally (I/O BAR 0 and an aliased memory BAR 1, mailbox register file, the "ISP  "
post-reset signature in mailboxes 1 to 4, a bit-banged NVRAM register, request and response queues, load and execute
firmware). It has no `1077:1080` or `1077:1240` part. The cheapest route is a third part entry for the 1080 with one channel
and the ISP1040's register contract, then a check against the NT 4.0 install and the PROM probe sequence above. Three
questions need a test rather than a source: whether the 1080's PCI revision or the NT driver's bus-width setup needs a
distinct mailbox answer; whether `+0xcc`, `+0xce` and `+0xf2` need any value other than zero; and which mailbox opcodes
beyond the ISP1040 set the ISP1080 firmware returns data for. None has a held source.

## Open items

- The 320 side: whether the 320 has an on-board ISP1080 at all (the platform README says option card). Settles with: the 320
  owner's guide's SCSI appendix, or any 320 PROM hardware-inventory capture with SCSI present.
- The README note that "the kernel's QLogic driver has an MMIO setting keyed to this platform" was not found while writing
  this page: the public Linux qla1280 driver in the tree searched here defines memory-mapped I/O for every board and carries no
  per-platform switch. The source of that sentence is unknown; it is not repeated here.
- Registers `+0xcc`, `+0xce`, `+0xf2`: purpose unknown. Settles with: a QLogic ISP1080 or ISP1x80 data sheet, or a full read of
  the miniport's find-adapter and reset routines with the chip's host-command definitions.
- The mailbox opcode roles above (inferred) and each opcode's exact input and output counts. Settles with: reading the call
  sites in full against NetBSD `ispreg.h` and Linux `qla1280.h`.
- Whether the PROM's SCSI numbering gives a card ordinal 2 on a 540 (one IDE channel). Settles with: a 540 firmware inventory
  or a PROM trace that prints the tree.
- Windows 2000: the in-box `ql1080.sys` build against the NT 4.0 one. Settles with: the Windows 2000 CD file and its version string.
- The register-level behaviour of the PROM's firmware download and target scan. Settles with: tracing `1.1005@0x1121ad7`
  onwards and the queue code it calls.
- The release-note text about the QLogic card in the driver pack. Settles with: reading the pack's release note in full.
