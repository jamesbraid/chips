# NEC µPD720101 USB 2.0 host controller (the Altix 330's "NEC USB Host Controller"), under ohci-pci and ehci-pci

Also searched as: NEC USB OHCI/EHCI, NEC USB Host Controller, uPD72010x, `ohci-pci`, `ehci-pci`.

The µPD720101 is NEC's three-function USB 2.0 host controller (two OHCI cores and one EHCI core), and the working identification of the Altix 330's USB host. Mode: **partly spec-backed**. NEC's data sheet for the µPD720101 is held (`S16265EJ4V0DS`, 4th edition, June 2004). It
describes the chip's structure, pins and port routing, and carries no register map and no PCI ids: both are in the
µPD720101 user's manual `S16336EJ4V0UM` (public; read in full for the PCI configuration, EHCI register and root-hub
chapters, see Sources), which this page cites by printed page. The register interface behind those functions is the published
OpenHCI 1.0a and EHCI 1.0 interface; the OpenHCI specification is held and used on
[the Lucent OHCI page](../lucent_ohci/README.md); the EHCI specification (revision 1.0, held) is read only for the USBCMD fields, the register defaults and the queue head layout cited below (the NEC
manual's EHCI chapter restates the register fields).

**Interrupt pins by function (NEC uPD720101, also searched as upd720100, 1033:0035 and 1033:00e0).** OHCI core 1 (function 0) reads
interrupt pin 1 and drives INTA0; OHCI core 2 (function 1) reads pin 2 and drives INTB0; the EHCI core (function 2) reads pin 3
and drives INTC0. These are the register's reset values and the data sheet's pin assignments (established, data sheet p.3; the
user's manual's configuration tables, pp. 36 to 52, see below). The data sheet's block-diagram remark says INTB0 and INTC0 "can
be shared with INTA0 through BIOS setting" but marks it "(Planning)" and no register or strap for it is documented, so whether a
part can be strapped to share is **unknown**; the Altix 330 shows three separate pins (established). A serial ROM can change the
subsystem ids, and nothing in the held text lets it change the interrupt pin.

The part is the "NEC USB Host Controller" that Figure 3-4 of the Altix 330 guide draws on a 33 MHz PCI segment behind a
PCI bridge, with two USB 2.0 ports (`p.76@007-4790-001`; the faceplate has "two USB type A ports", `p.70`). The other
base I/O parts and the ratings used here (**established**, **inferred**, **unknown**) are on
[the Altix 330 onboard devices page](../../platforms/sn2/altix-330-onboard-devices.md).

Sources, each cited where used:

- NEC *µPD720101 USB2.0 Host Controller* data sheet, `S16265EJ4V0DS` (4th edition, June 2004). Cited as
  `p.N@S16265EJ4V0DS` by printed page; the PDF page is the printed page plus 1 (the first data sheet page, the feature list, is p.1).
- NEC *µPD720101 USB2.0 Host Controller User's Manual*, `S16336EJ4V0UM`, 4th edition, September 2004. Cited as
  `p.N@S16336EJ4V0UM` by printed page. Not in the Library cache; read from the public copy at
  `bitsavers.informatik.uni-stuttgart.de/components/nec/_dataSheets/uPD720101-um_200409.pdf`, SHA-256
  `e905a4342aa303d16e5231f1192147fcc83c542ba149f716cea42f7ac27ee17b`. The fifth edition was not read.
- Linux `db2ddb871435` (mainline, committed 2026-08-09): `drivers/usb/host/ohci-pci.c`, `ohci-hcd.c`, `ohci.h`,
  `ehci-pci.c`, `ehci-hcd.c`, `include/linux/pci_ids.h`, `include/linux/usb/ehci_def.h`. Cited as `path@db2ddb871435`.
- The debian-ia64 list post "Has anyone ever got Debian to install on an SGI Altix?", message-id
  `64028F45-B91F-4490-A8F2-DB35EC4BF796@chiark.greenend.org.uk` (2005-08-26): the kernel log of an Altix 330. Cited as
  "the 330 console".
- `pci.ids` version 2026.09.23.

## Short answer

| Question | Answer | Rating |
|---|---|---|
| What the 330 console shows | one PCI device, bus `0000:d0`, device 2, three functions: `d0:02.0` INTA, `d0:02.1` INTB, `d0:02.2` INTC | established |
| Part | µPD720101: a three-function chip, two OHCI cores and one EHCI core, INTA/INTB/INTC in that order | established for the chip (`p.2` and `p.3@S16265EJ4V0DS`); inferred that the 330 carries it (the match is exact on three functions, three pins, 33 MHz PCI and the NEC name; no id was printed) |
| Predecessor with the same structure | µPD720100A (EHCI revision 0.95, parallel IRQ out support) | established as a comparison row (`p.3@S16265EJ4V0DS`); not excluded for the 330 |
| PCI ids | OHCI functions `1033:0035`; EHCI function `1033:00e0` ("uPD72010x USB 2.0 Controller") | established as `pci.ids` entries for the chip family; inferred for the 330 (no id was printed); established for the Linux quirk match |
| Class codes | OHCI `0x0c0310`, EHCI `0x0c0320` (Linux binds by class) | established |
| Ports | 2 to 5, set by a field in config space (five by default); the 330 has two; the Onyx 350's "4-port USB card" has four | established for the range, for the 330's count (`p.70@007-4790-001`) and for the Onyx 350 card's count (guide `007-4632-001`, printed p. 47; that the four are this chip's EHCI ports is inferred) |
| Port routing | EHCI sees every port; OHCI #1 takes ports 1, 3, 5 and OHCI #2 ports 2, 4 | established (`p.3@S16265EJ4V0DS`) |
| Interrupts | INTA = OHCI #1, INTB = OHCI #2, INTC = EHCI | established (`p.3@S16265EJ4V0DS`); observed on the 330 as A, B, C. Whether the part can be strapped to share pins is unknown (see the paragraph under the title) |
| NEC quirks in Linux | one OHCI quirk (restart on unrecoverable error) for `1033:0035`; one EHCI setting (`need_io_watchdog = 0`) for vendor NEC | established |
| PCI revisions, BAR sizes of the chip | OHCI revision `0x43` with a 4 KB BAR; EHCI revision `0x04` with a 256-byte BAR | established for the chip (the user's manual, tables below) |
| What a 330 would still have to show | that its part is a µPD720101 and not a 720100A (no id was printed), the subsystem ids (the chip loads them from a serial ROM, default `1033:0035` and `1033:00e0`), and the enabled port count | Unknown: would be settled by `lspci -nnvv` and `/sys/bus/usb/devices/usb*/maxchild` of a 330 |
| What `ohci-pci` and `ehci-pci` need | class codes `0x0c0310` and `0x0c0320`, a memory BAR per function, one INTx pin per function, OpenHCI and EHCI register behaviour; nothing NEC-specific beyond the two quirks above | established (sections below) |

## What the real 330 showed

From the 330 console (the ACPI interrupt lines of the SUSE 2.6.8 kernel; the module list was cut before any USB driver):

```
ACPI: PCI interrupt 0000:d0:02.0[A]: no GSI
ACPI: PCI interrupt 0000:d0:02.1[B]: no GSI
ACPI: PCI interrupt 0000:d0:02.2[C]: no GSI
```

Three functions of one device on bus `d0`, interrupt pins A, B and C. The chip's data sheet maps the three pins to
functions in the same order (INTA0 to OHCI #1, INTB0 to OHCI #2, INTC0 to EHCI; `p.3@S16265EJ4V0DS`). That fit of
function count, pin order, vendor and bus speed (the chip is a 32-bit, 33 MHz PCI part, `p.1`; the figure puts the NEC on a
33 MHz segment) is why the µPD720101 is the working identification. Nothing printed names the chip, so the rating is
inferred. The function numbers also tell us which function is which: INTC on function 2 is the EHCI core, the one
Linux's `ehci-pci` binds to by class code; functions 0 and 1 are OHCI.

The driver messages for these functions were not in the capture, so no revision, port count or clock is observed.

## What the data sheet establishes (`S16265EJ4V0DS`)

- Three host controller cores on one PCI interface: two OHCI cores for full and low speed and one EHCI core for high
  speed, a root hub with up to five downstream ports shared by all three, 3.3 V, 144-pin package (`p.1`).
- Compliant with USB 2.0, OpenHCI 1.0a and EHCI 1.0 (`p.1`). The µPD720100A is EHCI 0.95 (`p.3`).
- Number of ports configurable from 2 to 5 (`p.1`); the PCI interface block: "The number of enabled ports is set by bit
  in configuration space" (`p.3`).
- Port routing: OHCI #1 handles ports 1, 3 and 5; OHCI #2 handles ports 2 and 4; EHCI handles all five at high speed (`p.3`).
- Legacy support for all downstream ports, with no parallel IRQ out (unlike the 720100A) (`p.1` and `p.3`). Legacy
  support here is the keyboard and mouse emulation of the BIOS era; the `SMI0` pin carries the SMI of each OHCI and EHCI
  core (`p.3`).
- PCI power management 1.1: the `PME0` pin carries the wakeup of each core (`p.1`, `p.3`).
- Clock: "System clock frequency should be set from system software (BIOS) or EEPROM" (`p.1`); a 30 MHz crystal or a
  48 MHz clock input; the serial EEPROM pins are `SRCLK`, `SRMOD`, `SRDTA` (`p.5`). The choice is `EXT2.Clock_sel` (config
  `0xe4` bit 5), which resets to 0, the 30 MHz crystal, and can be loaded from the serial ROM (established, `p.41@S16336EJ4V0UM`),
  so a board that uses the crystal needs no software write. Linux has no code for it (no NEC clock programming in the host
  drivers read). A model that powers up with the clock already running is the same thing to the guest. Established
  for the absence of Linux code; which clock input the 330 board wires, and whether its PROM or serial ROM sets `Clock_sel`, is **unknown**.
- The data sheet gives no PCI configuration space, no BARs and no device ids; those are in the user's manual `S16336E`
  (named on `p.1`; read, see "The user's manual" below).

## PCI identity

- `1033:0035` is "OHCI USB Controller" and `1033:00e0` is "uPD72010x USB 2.0 Controller" in `pci.ids`. Linux's `pci_ids.h`
  calls `0x0035` `PCI_DEVICE_ID_NEC_USB` ("PCI-USB Host", `include/linux/pci_ids.h`, line 714) and has no name for
  `0x00e0`. The "x" in the `pci.ids` name covers both the 720100 and the 720101, so the ids do not separate the two chips.
  Established as list entries; the revision ids that would separate them are **unknown**.
- The data sheet's block diagram remarks that INTB0 and INTC0 "can be shared with INTA0 through BIOS setting", marked
  "(Planning)" (`p.2@S16265EJ4V0DS`). The 330 console shows three distinct pins, A, B and C, so the board does not share them. Established.
- Both Linux drivers bind by class code, not id: `ohci-pci.c` matches `PCI_CLASS_SERIAL_USB_OHCI` (`0x0c0310`) and
  `ehci-pci.c` matches `PCI_CLASS_SERIAL_USB_EHCI` (`0x0c0320`) (`ohci-pci.c` line 298; `ehci-pci.c` line 397). A model
  must present those class codes.
- Each function has one memory BAR with the operational registers directly mapped ("operational registers direct-mapped
  to PCI memory space", `p.1`); the sizes are in the user's manual (see below): 4 KB for each OHCI core, 256 bytes for the EHCI core.
- Two OHCI functions and an EHCI function in one PCI device means two companion controllers: the EHCI `HCSPARAMS` has
  `N_CC` = 2 and `N_PORTS` equal to the enabled port count (established, `p.76@S16336EJ4V0UM`).
  `N_PCC`, the ports per companion controller, is set by the `Port No` field of `EXT1`: 3, 2, 2 and 1 for five, four, three and
  two enabled ports (established, same page; the 330's two ports give 1). Linux checks
  only that `N_CC * N_PCC >= N_PORTS` when `N_CC * N_PCC` is non-zero (`ehci-pci.c`, line 287, with the product masked to four bits), and the check only changes anything
  for Genesys parts; nothing breaks if a model gets `N_PCC` wrong for NEC, but the port-ownership handoff
  (`PORT_OWNER`) must put port 1 with function 0 and port 2 with function 1 for the companion routing the data sheet gives.
  The manual also sets `HcRhDescriptorA.NDP` per core from the same field (below).

## What the Linux drivers do with a NEC part

OHCI (`ohci-pci.c`, `ohci-hcd.c`, `ohci.h`):

- Match `1033:0035` in the quirk table and run `ohci_quirk_nec` (`ohci-pci.c`, lines 129 to 148, 219 to 221): sets
  `OHCI_QUIRK_NEC` and a worker `ohci_restart`.
- The only use of the flag is in the interrupt handler: when `HcInterruptStatus & OHCI_INTR_UE` (unrecoverable error) is set
  with the quirk, the driver masks that interrupt (`HcInterruptDisable = UE`) and schedules a restart instead of halting
  the controller as it does for every other part (`ohci-hcd.c`, lines 887 to 925). The comment calls it a workaround for
  "a silicon bug in some NEC chips used in Apple's PowerBooks" and "allegedly lost interrupts". A model never raising
  `UE` never sees the quirk. Established; whether the 720101 has the bug is **unknown**.
- Everything else is plain OpenHCI 1.0a: the driver reads `HcRhDescriptorA` for the port count (`RH_A_NDP`, line 508),
  runs a host-controller reset and waits for `HCR` to clear, then checks `HcFmInterval` and `HcPeriodicStart` are non-zero;
  zero after the reset makes it retry once with a reset quirk and then fail setup with `-EOVERFLOW` (`ohci-hcd.c`,
  lines 640 to 653). `HcRhDescriptorA.NDP` reports only that core's ports, set by the `Port No` field of `EXT1`: OHCI 1 / OHCI 2 are
  3 / 2 for five ports, 2 / 2 for four, 2 / 1 for three and 1 / 1 for two (established, Table 4-31, `p.67@S16336EJ4V0UM`).
  A `HcRhPortStatus` register past the core's `NDP` reads `0xffffffff` (`p.70@S16336EJ4V0UM`, Table 4-33).
- The data sheet lists legacy support as a chip feature (`p.1`). At setup the Linux OHCI driver (established, `ohci-hcd.c`) checks the
  interrupt-routing bit (`HcControl.IR`); if set it asks for ownership (`OCR`) and waits up to five seconds for the bit to
  clear (`ohci-hcd.c`, lines 472 to 492). A model that starts with the bit clear skips the handoff.

EHCI (`ehci-pci.c`, `ehci-hcd.c`):

- `ehci-pci.c` line 265 handles `PCI_VENDOR_ID_NEC` together with Intel and AMD: `need_io_watchdog = 0`, which turns off
  the driver's I/O watchdog timer (it exists for chips that lose interrupts). That is the only NEC special case.
- `ehci_run` writes `CMD_RUN` before the root hub reports connections, with a comment that "Philips, Intel, and maybe
  others need CMD_RUN before the root hub will detect new devices (why?); NEC doesn't" (`ehci-hcd.c`, lines 609 to 613); the
  driver does it for every part, so a model that works only after `CMD_RUN` is fine.
- The driver reads `SBRN` from config `0x60` (a model returns `0x20` for USB 2.0) and, when the device is not
  wake-capable, config `0x62` (`PORT_WAKE`) (`ehci-pci.c`, lines 308 to 326). Read-only in the model.
- The EHCI controller walks asynchronous and periodic schedules by DMA, with 32-bit pointers unless `HCCPARAMS` bit 0
  (64-bit capability) is set; the driver enables 64-bit DMA only on a 64-bit capable chip. The chip's `HCCPARAMS` bit 0 is 0, so
  its schedules use 32-bit pointers and `CTRLDSSEGMENT` is unused (established, `p.77` and `p.83@S16336EJ4V0UM`).
- The EHCI core on a chip with companion controllers hands low-speed and full-speed ports to the OHCI cores through
  `CONFIGFLAG` and `PORT_OWNER`; Linux does this with its standard companion code. Established.

## Differences from the Altix 350

The 350's base I/O pages list no USB host controller on the IO9 or IO10; the only USB on a 350 module is the L1 port,
which belongs to the system controller and is not a PCI function ([the 350 page](../../platforms/sn2/altix-350.md)). So
the 330's NEC part is new to this repository. The SHub 1 PROM image the 350 page read types two USB host ids for its
configuration records, `11c1:5801` and `11c1:5802` (Lucent), and none of NEC's
([the 350 base I/O page](../../platforms/sn2/altix-350-base-io.md), "typing table"); that table is of PROM 4.43 and the
330 console shows SAL 4.30, so whether the 330's PROM records the NEC part in its configuration graph is **unknown**.
The Lucent OHCI on the Origin 300 IO-8 board is a different vendor and a single OHCI core
([lucent_ohci](../lucent_ohci/README.md)).

## What the IP35 boot firmware does with the EHCI function

Read from the I/O PROM image inside IP35 PROM 6.210 (the gzip image at container offset 0x8cbb0, load address
`0xc000000013000000`, strings only; no code was read): its USB stack is OHCI-only. It carries `usb_ohci_*` and `ohci_bus_attach`
routines, the message "USB (OHCI interface)" and a keyboard and mouse class driver, and no string naming EHCI, a companion
controller or a configuration flag (the same scan finds the OHCI strings, so the scan works). **Inferred:** the PROM never writes
the EHCI CONFIGFLAG register, so a NEC part reaches IRIX with CONFIGFLAG at its reset value. That value is 0 (established, user's
manual p. 84, in the table below; it agrees with the EHCI specification), which routes every port to the companion OHCI cores
until a driver sets it (the Linux EHCI driver writes `FLAG_CF` itself when it starts, `ehci_run` in `ehci-hcd.c@db2ddb871435`,
line 632, established).
The PROM's PCI device table settles the same question from code. In IP35 PROM 6.210's I/O monitor the table of PCI drivers is keyed by vendor and device number. Its USB entries are the Lucent/AT&T parts `11c1:5801` and `11c1:5802`, an OPTi part `1045:c861` and the NEC OHCI function `1033:0035`, and all four name the same attach routine (`0xc000000013075044`, load address `0xc000000013000000`; those four 24-byte entries run from `0xc000000013125ad8` to `0xc000000013125b37`, the last at `0xc000000013125b20`). There is no entry for the NEC EHCI function `1033:00e0`, and the image holds no other occurrence of that pair. So no PROM code maps the EHCI registers, writes `CONFIGFLAG`, or claims or releases the controller through the extended capability that carries the legacy-support handoff (`USBLEGSUP`): the PROM never leaves the EHCI function owned by firmware, and IRIX, with no EHCI driver, never sets `CONFIGFLAG` either, so every port stays routed to the OHCI companions at the part's reset value 0. Established (the table read in full; the attach routine is identified by its four OHCI ids, not by tracing it). Whether the generic enumerator touches the function's configuration space beyond ID, BAR sizing and the command register was not traced; nothing in this table suggests it does (unknown).
This is for the IO9 and the Onyx 350 USB card; the PROM image above is the Origin 350/Onyx 350 build's.

### The user's manual: EHCI BAR size, `HCCPARAMS`, `HCSPARAMS`, `CONFIGFLAG` (established)

*uPD720101 USB2.0 Host Controller User's Manual*, S16336EJ4V0UM, fourth edition, September 2004. Page numbers are the printed ones. Nothing was run.

| Item | Value | Page |
|---|---|---|
| EHCI memory BAR (config offset `0x10`) | memory space, 32-bit type, not prefetchable; bits 7:4 read as zero, so the window is **256 bytes** (the OHCI functions' BAR has bits 11:4 zero: 4 KB) | Table 4-23, p. 52 (OHCI: Table 4-6, p. 36) |
| `CAPLENGTH`, `HCIVERSION` | `CAPLENGTH` `0x20`; the manual prints `10h` for the version field and "Complies with Enhanced HCI R1.0" (p. 76). `HCIVERSION` is a 16-bit BCD value at BAR + 2 in EHCI, so the manual's `10h` is read as the same version as `0x0100`; inferred, since the printed form is one byte | p. 76 |
| `HCSPARAMS` | `N_PORTS` 5, `PPC` 1, port routing rules 1, `N_PCC` 3, `N_CC` 2, no indicators, no debug port; the port count follows the `Port No` field of the PCI `EXT1` register (5, 4, 3 or 2 ports), and `PPC` follows `EXT1` bit 21. Per `Port No` (`N_PORTS`, `N_PCC`): 5 (5, 3), 4 (4, 2), 3 (3, 2), 2 (2, 1). Value for the five-port default: `0x00002395`; four ports `0x00002294`, two ports `0x00002192` | p. 76; `EXT1` Table 4-10, p. 40 |
| `HCCPARAMS` (BAR + `0x08`) | **`0x0000e806`**: 64-bit addressing 0, programmable frame list 1, asynchronous park 1, isochronous scheduling threshold 0, `EECP` `0xe8` | p. 77 |
| `HCSP_PORTROUTE` | `0x01010`: ports 1, 3 and 5 to OHCI 1; ports 2 and 4 to OHCI 2 | p. 77 |
| `CONFIGFLAG` (BAR + `0x20 + 0x40` = `0x60`) | `CF` bit 0, reset **0**; reset by hardware only on auxiliary power-on or a host controller reset; 0 routes each port to its companion OHCI, 1 routes all ports to the EHCI | p. 84 |
| EHCI configuration space | vendor `0x1033`, device `0x00e0`, revision `0x04` ("Version 1.0"), class `0x0c0320`, subsystem vendor `0x1033` and subsystem id `0x00e0` (both loadable from a serial ROM, writable while `ID_Write_Enable` is set), `Cap_ptr` `0x40` (power management), interrupt pin **3 (INTC)**, `Min_Gnt` `0x10`, `Max_Lat` `0x22`, `SBRN` `0x20`, `FLADJ` `0x20`, `USBLEGSUP` at `0xe8` reset `0x00000001` | pp. 48 to 50 |
| OHCI configuration space | device `0x0035`, revision `0x43`, class `0x0c0310`, subsystem `1033:0035` (both loadable from a serial ROM, writable while `ID_Write_Enable` is set); interrupt pin 1 (INTA) for OHCI 1 and 2 (INTB) for OHCI 2; header type `0x80` (multifunction) on OHCI 1 and `0x00` on OHCI 2 and the EHCI; `Cap_ptr` `0x40` (power management); `Min_Gnt` `0x01`, `Max_Lat` `0x2a` | pp. 33 to 47 (OHCI 1 p. 34, OHCI 2 p. 43) |
| `EXT1` and `EXT2` (config `0xe0`, `0xe4`; the OHCI 1 and EHCI copies are the same register) | `EXT1`: `Port No` bits 2:0, reset 5 (valid values 2 to 5); `Legc_mode` bit 3; `ID_Write_Enable` bit 7; `PPC_setting` bit 21, reset 1; the other fields are NEC private and must keep their reset values. `EXT2`: `Ehci_mask` bit 0 (1 disables the EHCI function; NEC recommends it when the EHCI is unused), `Clock_sel` bit 5 (0 is the 30 MHz crystal, 1 the 48 MHz oscillator), reset 0. Every `EXT1` field except `ID_Write_Enable` can be loaded from the serial ROM before configuration access starts | Tables 4-10 and 4-11, pp. 40 to 41; Tables 4-26 and 4-27, pp. 55 to 56 |
| Operational registers at reset (EHCI, offsets from BAR + `0x20`) | `USBCMD` `0x00080b00` (interrupt threshold `0x08`, park count 3, park enable 1, the rest 0); `USBSTS` `0x00001000` (halted); `USBINTR`, `FRINDEX`, `CTRLDSSEGMENT` 0 (the last read-only); `PERIODICLISTBASE` and `ASYNCLISTADDR` not specified (`XXh`); `CONFIGFLAG` 0; each valid `PORTSC` `0x00002000` (port owner 1, port power 0, no device, disabled). A `PORTSC` of a port the `Port No` field leaves out reads `0xffffffff`. NEC private registers sit at BAR + `0xec` and `0xf0` and the serial-ROM registers `I2C_CMD`, `I2C_WND0` and `I2C_WND1` at `0xf4`, `0xf8` and `0xfc`; software must not touch the private ones | Table 4-34, p. 75; pp. 78 to 88 |

The interrupt pins INTA, INTB and INTC belong to OHCI 1, OHCI 2 and the EHCI in that order, read from the manual's
configuration tables as well as the data sheet. The IRIX 6.5.30 IP35 objects hold no EHCI driver (no `ehci` string in any `IP35boot` object, and `usb.a` is OHCI-only), so IRIX
makes no `HCCPARAMS` or `CONFIGFLAG` access of its own on these machines. What a fitted part's power-on `EXT1`, serial-ROM contents and the subsystem id read on an
Origin 350, Onyx 350 or Tezro IO9 stay **unknown**: the defaults above are the part's own, and a board's serial ROM may differ.

## Register map

- **OHCI functions:** the OpenHCI 1.0a operational registers, `00h` HcRevision to `54h` and up for the port status
  registers, as listed on [the Lucent OHCI page](../lucent_ohci/README.md#register-map) (established, OpenHCI 1.0a,
  Table 7-1).
- **EHCI function:** capability registers at the BAR base (`CAPLENGTH` `0x20`, `HCIVERSION` `0x0100`, `HCSPARAMS`,
  `HCCPARAMS` `0x0000e806`, `HCSP_PORTROUTE`) and operational registers from `0x20`, with `CONFIGFLAG` at `0x60` (see the
  table in "The user's manual" above; established, user's manual pp. 76 to 84). The bit layout below is Linux's `ehci_def.h` for every EHCI controller (established), checked against the NEC manual's register tables (pp. 78 to 88, established), with the differences noted in the table. The `USBCMD` row was also checked against Intel *Enhanced Host Controller Interface Specification for Universal Serial Bus*, revision 1.0 (12 March 2002; Library `datasheets/intel-ehci-specification-1.0.pdf`), Table 2-9 (printed pp. 18 and 19): bits 23:16, 11, 9:8, 7, 6, 5, 4 and 3:2 are as the row states and bit 15 is reserved there, so the per-port change event enable is Linux's later-revision name. The other registers' bit layouts have not been compared with the specification.

  | Register (offset from BAR + `0x20`) | Bits (Linux) |
  |---|---|
  | `USBCMD` (`+0x00`) | 23:16 interrupt threshold, 15 per-port change event enable (Linux; reserved and read-only in the NEC manual, so not implemented), 11 asynchronous park enable with 9:8 park count, 7 light reset (not supported, reads 0), 6 interrupt on async advance doorbell, 5 asynchronous schedule enable, 4 periodic schedule enable, 3:2 frame list size (1024, 512 or 256 elements), 1 host controller reset, 0 run/stop |
  | `USBSTS` (`+0x04`) | 15 asynchronous schedule status, 14 periodic schedule status, 13 reclamation, 12 halted, 5 interrupt on async advance, 4 host system error, 3 frame list rollover, 2 port change detect, 1 error interrupt, 0 transfer interrupt |
  | `USBINTR` (`+0x08`) | enable bits for the `USBSTS` bits 5:0 |
  | `PORTSC` n (`+0x44 + 4 * (n - 1)`) | 22:20 wake enables, 19:16 port test control, 13 port owner (companion controller owns the port), 12 port power, 11:10 line status, 8 port reset, 7 suspend, 6 force resume, 5 over-current change, 4 over-current active, 3 port-enable change, 2 port enable, 1 connect-status change, 0 current connect status |
  | `CONFIGFLAG` (`+0x40`, BAR + `0x60`) | 0 configured flag |

  The NEC manual's `USBSTS`, `USBINTR`, `PORTSC` and `CONFIGFLAG` bits match this table; its `PORTSC` also has wake-enable bits 22:20 as listed and reserved bits 31:23 (pp. 80 to 88).
- **Legacy keyboard and mouse registers.** When the `LEGC` pin is high the chip carries the OpenHCI legacy-support registers at OHCI 1 memory offsets `0x100` (`HceControl`), `0x104` (`HceInput`), `0x108` (`HceOutput`) and `0x10c` (`HceStatus`), and can intercept I/O ports `0x60` and `0x64` (`Legc_mode` in `EXT1` chooses whether through the OHCI 1 I/O BAR). Established for the chip (pp. 88 to 91); whether the Altix 330 ties `LEGC` high is **unknown** and no held IA-64 or IRIX software uses it; would be settled by the 330 board schematic or `HcRevision` bit 8 on a 330.
- **PCI configuration:** per function in the user's manual, Tables 4-6 (OHCI) and 4-23 (EHCI), pp. 36 and 52.
- **Port count a model should present.** The chip's EHCI `N_PORTS` follows the `Port No` field of the PCI `EXT1` register
  (5, 4, 3 or 2), five by default (user's manual p. 40 and p. 76; established). A model has to pick one: two matches the
  Altix 330, four the Onyx 350 card. The QEMU `nec-ehci` model presents four root ports and `nec-ohci` two per OHCI function,
  following the Onyx 350 card (QEMU manual page `nec-usb-hcd`, approximation). It differs from the chip in port routing, which the
  guest can see: the chip's `HCSP_PORTROUTE` gives OHCI 1 the odd ports and OHCI 2 the even ones (`0x01010`), where QEMU's
  companion link gives the first OHCI ports 1 and 2 and the second ports 3 and 4. Its `HCSPARAMS` matches the chip's four-port value `0x2294`: `nec-ehci.c` sets the port-power and routing-rule bits itself, and the `N_CC` and `N_PCC` counts appear once both companions register (read from source; the `usb-nec-hcd-test` qtest asserts those bits and the `0x22` companion byte, not run).
- This repository has no `registers.toml` for the part.

## Reset values

Established for the chip from the user's manual: `CONFIGFLAG` resets to 0, only on auxiliary power-on or a host controller reset; the
PCI revision, class code, subsystem ids, interrupt pins, `EXT1` and `EXT2` and BAR sizes have the reset values in the manual
tables above, and so do the EHCI operational registers (`USBCMD` `0x00080b00`, `USBSTS` `0x00001000`, `PORTSC` `0x00002000`; the
table row "Operational registers at reset"). `PERIODICLISTBASE` and `ASYNCLISTADDR` are unspecified (`XXh`). The OHCI operational
registers reset as the OpenHCI specification says, as on the Lucent OHCI page, except `HcRhDescriptorA.NDP` and the legacy bit of
`HcRevision`, which follow `Port No` and the `LEGC` pin. A host controller reset restores the operational registers (not the PCI
configuration) and hands every port back to the companion controllers (`p.78@S16336EJ4V0UM`). The `USBCMD`, `USBSTS`,
`CONFIGFLAG` and powered-off `PORTSC` values agree with the EHCI specification's defaults for a controller with park
capability and port power control (established, Intel EHCI revision 1.0, printed pp. 18, 21, 25 and 26). The specification's
`HCIVERSION` default is `0x0100` (printed p. 14); that the chip's manual means this by its `10h` is inferred (table above). What a board's serial ROM loads
into `EXT1`, `EXT2` and the subsystem ids at power-on is **unknown**; would be settled by a read of those registers on a board.

## Bring-up sequence

- **OHCI:** the OpenHCI 1.0a initialisation order on [the Lucent OHCI page](../lucent_ohci/README.md#reset-and-bring-up),
  with Linux's reset, `HcFmInterval` and `HcPeriodicStart` checks and the optional ownership handoff described under
  "What the Linux drivers do with a NEC part" (established).
- **EHCI:** Linux sets `CMD_RUN` before the root hub reports connections and then writes `CONFIGFLAG` to route every
  port to the EHCI core (established, `ehci-hcd.c` as cited above). The clock input is chosen by `EXT2.Clock_sel`;
  see "What the data sheet establishes".

## Interrupts

Three pins: INTA0 to OHCI #1, INTB0 to OHCI #2, INTC0 to the EHCI core; the pins read as interrupt pins 1, 2 and 3 in
configuration space (established, data sheet p. 3 and the user's manual configuration tables, pp. 36 to 52); the 330
console shows the three separate (established). Event bits are the OpenHCI ones on the Lucent page for the OHCI cores and
the EHCI specification's for the EHCI core (revision 1.0 is held; its event bits were not compared for this page). `SMI0` and `PME0` carry each core's SMI and wakeup (established,
data sheet p. 3).

## DMA and descriptor formats

- **OHCI:** the HCCA, endpoint descriptor and transfer descriptor formats on
  [the Lucent OHCI page](../lucent_ohci/README.md#host-memory-structures) (established, OpenHCI 1.0a).
- **EHCI:** a queue transfer descriptor is `next`, `alt next`, a token (data toggle bit 31, length in bits 30:16,
  interrupt on complete bit 15, error counter, PID, and status bits for active, halt, data buffer error, babble,
  transaction error, missed micro-frame, split state and ping), then five buffer pointers and five high halves; a queue
  head is `next`, two information words (endpoint, speed, head, toggle control, hub address and port, split masks),
  `current` and an overlay of the transfer descriptor, 32-byte aligned (established, Linux `ehci.h` at
  `db2ddb871435`; the queue head layout and its 32-byte alignment (head link pointer bits 31:5) are also in EHCI revision 1.0, Figure 3-7, printed p. 46). Pointers are 32-bit because `HCCPARAMS` bit 0 is 0.

## Byte order

No held source states the part's byte order. Linux handles descriptors through its `__hc32` type, little-endian
unless a big-endian-descriptor option is set (established). The Altix 330 is little-endian IA-64, so no swap
arises there (inferred).

## Error behaviour

OHCI: condition codes in the transfer descriptor and the unrecoverable-error event, as on the Lucent page. EHCI: the
token's halt, babble, data buffer error and transaction error bits (established, Linux). The Linux OHCI
workaround for NEC unrecoverable errors is under "What the Linux drivers do with a NEC part".

## Timing and ordering

The frame interval comes through the specifications' own registers. The crystal or clock input must be running before the
controller is used (`p.1`). Established for the chip from the user's manual: PCI reset must stay active at least 1 ms after the
supply is stable and at least 100 µs after the PCI clock starts (`p.141@S16336EJ4V0UM`); the system clock is 30 MHz (crystal) or
48 MHz (oscillator) within 500 ppm, 100 ppm recommended, duty 40 to 60 percent (`p.140`); a serial-ROM page write takes about 2 ms
and a sequential read about 5 ms, the next command waits at least 12 and 15 ms, and PCI configuration reads wait more than 5 ms after
a sequential read starts (`p.126`). The chip's timing between a `PORTSC` reset and its enable is the USB 2.0 reset sequence, which
the manual defers to the USB specification. The Altix 330's own start-up timing is **unknown**; would be settled by a board schematic.

## Revision differences

The PCI revisions are OHCI `0x43` and EHCI `0x04` (EHCI 1.0), and the earlier µPD720100A is EHCI 0.95 with a parallel
IRQ output (established, user's manual and data sheet p. 3). Which one the Altix 330 carries is unknown (see Not known).

## Errata and driver workarounds

Linux's two NEC cases: restart on an OHCI unrecoverable error for `1033:0035`, and the EHCI I/O watchdog off for vendor
NEC (established; see "What the Linux drivers do with a NEC part"). The held data sheet carries no errata list.

## Software expectations

What the guest software needs from the part (established, Linux `ohci-pci`, `ehci-pci`):

- class codes `0x0c0310` (OHCI) and `0x0c0320` (EHCI), a memory BAR on each function and one interrupt pin per function;
- OpenHCI 1.0a register behaviour on the two OHCI functions, including a host-controller reset that clears `HCR`, and non-zero `HcFmInterval` and `HcPeriodicStart` afterwards;
- EHCI 1.0 behaviour: `CMD_RUN` and `CONFIGFLAG` writes, `HCCPARAMS` extended capability pointer `0xe8` for the legacy-support handoff, `PORT_OWNER` routing of low and full speed ports to the OHCI companions;
- no NEC-specific action beyond the two quirks under "What the Linux drivers do with a NEC part".

The IRIX 6.5.30 IP35 objects hold no EHCI driver, so IRIX makes no EHCI access of its own on these machines.

## Board wiring

On the Altix 330 the part sits on a 33 MHz PCI segment behind a bridge (bus `d0`, device 2), with two USB type A ports
and INTA, INTB and INTC unshared (see the Short answer table and "What the real 330 showed").

On the Onyx 350 the part, if it is this chip, is the "4-port USB card" the base module's guide lists among its factory
PCI boards (`007-4632-001`, printed p. 47; established for the card, inferred for the chip). A published Onyx 350
inventory lists `1033:0035` twice and `1033:00e0` once in one group printed "PCI slot 2", with two OHCI USB controllers
(established). The user's manual section above gives only the chip's own defaults for pins and ports, so whether the card
straps four ports, its serial ROM contents and its interrupt wiring are unknown; an `lspci -vv` of the card would settle
them. The IO9 carries no USB host in any held source. The QEMU `nec-usb-hcd` manual page models the card with four ports.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA and descriptor formats](#dma-and-descriptor-formats) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: a USB host controller carries no pixel data |
| algorithms | Not applicable: the schedule walk is fixed by the OpenHCI and EHCI specifications and the part adds no computation |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Not known

| What | What would settle it |
|---|---|
| Whether the part is a µPD720101 or a µPD720100/A | `lspci -nnvv` of a 330 (revision ids, EHCI `HCIVERSION` 0x0100 versus 0x0095) |
| Subsystem ids and serial-ROM contents of the 330's part (the revisions and BAR sizes of the chip are in the manual tables above) | the same `lspci -vv` |
| Enabled port count and which ports are wired out | `/sys/bus/usb/devices/usb*/maxchild` of a 330; `HCSPARAMS` |
| The 330's `EXT1` `Port No` value, which fixes `N_PORTS`, `N_PCC` and each OHCI core's `NDP` through the manual's tables | `HCSPARAMS` and `HcRhDescriptorA` of a 330 (`ohci-pci` debugfs, `ehci_dbg`) |
| Which clock input the 330 wires and whether anything writes `Clock_sel` (reset 0 selects the 30 MHz crystal) | the board's schematic, or the 330 PROM's PCI initialisation of this device (no 330 PROM image is held; the IP35 PROM never touches the EHCI function), or the board's serial-ROM contents |

Not yet independently reviewed.

## Cold read

Last read at d24b4d56c5cb on 2026-12-24: 4 gaps fixed, 5 hardware-only, 6 model approximations listed below. Partial: whether the NEC user's manual's `HCCPARAMS` `0x0000e806` (with `EECP` `0xe8`), `EXT1` `Port No` reset of 5 (and so the five-port `HCSPARAMS` `0x00002395`) and table page numbers are transcribed correctly here; the manual is not held in the Library and no held driver or log states these values.

- Port count: `nec-ehci` presents four root ports and `nec-ohci` two per function; the chip defaults to five, the 330 has two, and whether the Onyx card's part straps four is unknown.
- Port routing: QEMU's companion link takes contiguous ranges (first OHCI ports 1 and 2), where the chip routes ports 1, 3 and 5 to OHCI 1.
- Capabilities: `HCCPARAMS` EECP is `0x68` (`hcd-ehci-pci.c`) against the chip's `0xe8`, so the legacy-support register at `0xe8` is not where the model points; the low byte is `0x80`, not `0x06`.
- Port power: the model sets `PORTSC_PPOWER` at reset (`hcd-ehci.c`, line 927); the chip resets port power to 0 (`PORTSC` `0x2000`).
- Missing registers: `EXT1`, `EXT2`, the serial-ROM registers and the legacy keyboard and mouse registers are absent (QEMU manual, "Model limits"), so `Clock_sel`, `Ehci_mask` and `Legc_mode` are not modelled.
- Onyx interrupt wiring: the model ORs INTA and INTC on input 1 and puts INTB on input 5; the page calls that board's INTB wiring unknown.
