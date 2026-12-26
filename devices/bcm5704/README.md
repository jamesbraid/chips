# Broadcom BCM5704 dual-MAC gigabit Ethernet controller (candidate for the Altix 330's "Broadcom Dual GigE"), under tg3

The Altix 330's two Gigabit Ethernet ports are one dual-function Broadcom part. SGI's board guide prints no number; a SUSE certification listing for an Altix 330 names the BCM5704. The BCM5704 (copper, `14e4:1648`) and BCM5704S (SerDes, `14e4:16a8`) belong to Broadcom's Tigon3 family (BCM570x, with the BCM5700, BCM5701 and BCM5703), which Linux drives with `tg3`, OpenBSD with `bge` and IRIX with `tg`; the family's first member on SGI hardware is on [the BCM5701 page](../bcm5701/README.md). Mode: **no-spec for the 330**; that the onboard part is a BCM5704 is **inferred**, the copper C variant is **inferred** from the twisted-pair ports, and its PCI ids and stepping are **unknown**. The Altix 330 guide labels one base I/O
part "Broadcom Dual GigE" and prints no part number (`p.76@007-4790-001`). A boot console of a real 330 shows a
two-function device at that position and nothing about the chip. This page records what that evidence allows, why the
BCM5704 is the best-supported part, what the `tg3` driver needs from a BCM5704, and what separates it from the BCM5701
the Altix 350 side carries. Where the 330's part is not a BCM5704 the answer changes in the ways the candidate list
below says.

Broadcom's *BCM57XX Host Programmer Interface Specification* is held (`57XX-PG105-R`, 2008-01-29); it is the register
reference for the whole family. This page does not repeat it: it records identity, which chip variants fit the 330, and
the driver's probe contract. Cited by printed page; the PDF page is the printed page plus 65.

Sources, each cited where used:

- `57XX-PG105-R`, Broadcom, 2008-01-29 ("PG105"). Table 1 p.3 to p.4 (family features), Table 2 pp.5 to 7 (revision
  levels, device ids), "Dual MAC Modes of Operation" p.25.
- Linux `c339f4010dea` (current mainline, 2026-10-28): `drivers/net/ethernet/broadcom/tg3.c` and `tg3.h`. Cited as
  `path@c339f4010dea`.
- The debian-ia64 list post "Has anyone ever got Debian to install on an SGI Altix?", message-id
  `64028F45-B91F-4490-A8F2-DB35EC4BF796@chiark.greenend.org.uk` (2005-08-26): the kernel log of an Altix 330 running
  SUSE's 2.6.8 kernel. Cited as "the 330 console".
- SUSE YES Certified bulletin 100633, "SGI Altix 330", 2008-03-05 (`suse.com/nbswebapp/yesbulletin/100633.htm`).
- SGI, *Altix 330 System User's Guide*, `007-4790-001`, for the ports and buses.
- `pci.ids` version 2026.09.23. The three labels and the 330's other parts are on
  [the Altix 330 onboard devices page](../../platforms/sn2/altix-330-onboard-devices.md): **established**, **inferred**, **unknown**.

## Short answer

| Question | Answer | Rating |
|---|---|---|
| What the 330 console shows | one PCI device, bus `0000:02`, device 1, two functions (`02:01.0` INTA and `02:01.1` INTB); no driver line | established |
| Vendor | `14e4` (Broadcom) | inferred from the figure's label "Broadcom"; no id was printed |
| Part | BCM5704: SUSE's Altix 330 certification names it; copper BCM5704C, since both ports are twisted pair ([below](#copper-or-serdes-and-what-a-real-330-has-printed)) | inferred |
| BCM5704C ids | `14e4:1648`; PCI revisions `0x00` to `0x03` (A0 to A3) and `0x10` (B0); chip ids `0x2000` to `0x2003`, `0x2100` | established for the chip (`p.6@PG105`, Table 2); that the 330 carries it is inferred |
| BCM5704S ids | `14e4:16a8` (boot code 3.04 and later; earlier boot code reports `1648`); `pci.ids` also lists `1649` as "BCM5704S_2" and `tg3` matches it | established for `16a8` and the boot-code rule (`p.7@PG105`, note e) and for `1649` as the post-reset default (`p.301@PG105`, Table 136); established for the driver's match |
| Driver | `tg3`, one instance per function | established |
| What differs from the BCM5701 | the part is a dual-MAC chip with two PCI functions, an integrated transceiver (copper) and a real NVRAM interface; the driver reads the function number from the PCI-X status register and finds its sibling function | established, rows below |

## What the real 330 showed

From the 330 console (the ACPI interrupt lines of the SUSE 2.6.8 kernel; the log names no Ethernet driver because the
module list was cut):

```
ACPI: PCI interrupt 0000:02:01.0[A]: no GSI
ACPI: PCI interrupt 0000:02:01.1[B]: no GSI
```

- Bus `02` device 1, functions 0 and 1, interrupt pins INTA and INTB. The kernel prints one line per function that
  has an interrupt pin. A dual-function device on one IDSEL, A and B, is the layout of a dual-MAC controller: each MAC
  is one function with its own INT pin.
- The figure puts the part on the 66 MHz PCI bus ("B1", `p.76@007-4790-001`). It is therefore probably in conventional
  PCI mode, not PCI-X, on that bus: the 133 MHz PCI-X bus (B0) carries the SAS controller instead.
- The console does not say which device this is. The two lines would also fit any other part with two functions
  at one IDSEL.

## Why the BCM5704 is the leading candidate

SUSE YES Certified bulletin 100633 (SGI Altix 330, 2008-03-05, SLES 9 SP4) lists "20 Broadcom NetXtreme BCM5704 Gigabit" with
driver `tg3.ko` in its 16-CPU tested configuration. It does not say whether those are onboard ports or cards, copper or
SerDes, or which PCI ids, so the onboard part stays **inferred**. The other evidence agrees.

The family table lists exactly three dual-MAC lines: BCM5704C and BCM5704S, BCM5714C and BCM5714S, BCM5715C and
BCM5715S (`p.4@PG105`, Table 1 continued, "Dual MAC Transceivers"). All present two PCI functions. Evidence for choosing
among them:

- The board is a 2005 design on a 66 MHz PCI bus. The BCM5704 is a PCI and PCI-X part (PCISTATE reports the bus
  mode, below); the BCM5714 and BCM5715 are the same generation and are not excluded, because their bus support is not
  read here. This is an argument from product era, inferred.
- SGI's Linux platform code and kernel configuration for these machines build `tg3`; the Altix 330 update of
  `sn2_defconfig` (message `20051202171441.GB10211@lnx-holt.americas.sgi.com`, 2005-12-02, Robin Holt) turns on the
  Fusion SAS driver and leaves `TIGON3=y` as it was. It names no chip.
- The Altix 350's IO9 side carries a BCM5701 on a PCI-X card (see below). A different Broadcom family on the 330 is
  not unreasonable, since the two machines have different boards.
- The SGI Altix XE240 (an x86 server) lists "Broadcom NetXtreme BCM5704 Gigabit" with `tg3.ko` in SUSE YES
  bulletin 85896 (2006-09-11). It shows SGI's use of the part in the period, not the 330.

- The Broadcom UNDI network driver in the SHub 1 PROM (`drv_b57undi64.efi`, version 8.1.1, copyright 2000 to 2005, a member
  of the type `0x22` archive of `shub1snprom.bin` 10.54 build 70399, [efi.md](../../software/firmware/snprom/efi.md#1-the-container))
  carries a table of 31 Broadcom ids (`14e4`): the 5700 to 5705 family (including `1648` BCM5704C and `16a8` BCM5704S), and
  later single-MAC parts. It has none of the dual-MAC BCM5714 and BCM5715 ids (`1668`, `1669`, `1678`, `1679`). A PROM
  built for the 330 therefore has network boot for a BCM5704 and none for a 5714 or 5715. That is a weak argument for the
  5704 (the same image serves other machines and a 330 need not boot from the network): **inferred**. Table read as bytes
  at offset `0x251f0` of the member file; the code is read [below](#the-shub-1-proms-undi-driver).

Conclusion: **inferred**, BCM5704, the copper C. The exact ordering number is **unknown**. What settles it is any of: an `lspci -nn`
line from a 330; the `tg3` probe line (`Tigon3 [partno(...) rev 2000 PHY(...)]`); a board manual or bill of materials.

## Copper or SerDes, and what a real 330 has printed

- Both onboard ports are 10BASE-T/100BASE-TX/1000BASE-T twisted pair on RJ-45 (`p.82@007-4790-001`, Table 3-2 on
  `p.85`, `p.137`): established. The BCM5704C has copper transceivers built in and the BCM5704S has SerDes outputs
  (`p.23@PG105`), so the part is taken to be the C: inferred, since a SerDes part with an external copper PHY would
  give the same connectors and no board drawing is held.
- PCI revision and subsystem ids of a 330: **unknown**. No `lspci` line and no `tg3` probe line from a 330 was found
  in the Library, the held linux-ia64 list archive, the held forum mirrors or two public web searches (2026-12-25).
  An `lspci -nnvv` from any 330 would settle it.

## The bus at PIC head 1

- SGI's figure labels B1, the bus with the Broadcom part, "66MHz PCI", and B0 "133MHz PCIX" (`p.74` and
  `p.76@007-4790-001`): established as the label. That the head runs conventional PCI at 66 MHz is **inferred** from
  it; a PIC picks the mode from what is on the bus ([PIC page](../pic/facts-outside-census.md#pci-or-pci-x-mode-of-a-head-and-where-software-reads-it)).
  Software sees the mode in PIC widget status `+0x08` bit 33 (0 for PCI) and in the part's `PCISTATE` bit 2.
- Bus width: **unknown**. Table 1 (`p.3@PG105`) gives the BCM5704 32 and 64-bit conventional PCI (the chip's own
  section, `p.23`, says 32-bit), and the guide prints no width for B1. `PCISTATE` bit 4 or `lspci -vv` on a 330 would
  settle it.
- `tg3` takes its PCI-X paths only when `PCISTATE` bit 2 is clear (function number from the PCI-X status register,
  maximum read size, DMA control value), so on a conventional head none of them runs (established as `tg3`'s code).

## Candidate ids if the 330's part is not a BCM5704C

| Part | PCI ids | Dual MAC | Source |
|---|---|---|---|
| BCM5704C | `14e4:1648` | yes | `p.6@PG105`, Table 2 |
| BCM5704S (SerDes, fibre) | `14e4:16a8`, or `1648` with old boot code, and `1649` ("5704S_2") | yes | `p.6` and `p.7@PG105`, note e; `pci.ids` |
| BCM5714C, 5714S | `14e4:1668`, `14e4:1669` | yes | `p.7@PG105` |
| BCM5715C, 5715S | `14e4:1678`, `14e4:1679` | yes | `p.7@PG105` |

The two-function layout and `INTA`/`INTB` are common to all of them. The 330's ports are copper ([above](#copper-or-serdes-and-what-a-real-330-has-printed)).

## What `tg3` needs from a BCM5704 (the contract that holds for the C and the S parts)

Everything below is from `tg3.c@c339f4010dea`; line numbers are that file's. Established unless marked.
BCM57XX register semantics (offsets in the memory BAR) are in the programmer's guide and shared with the BCM5701; only
what differs or must be present for the 5704 is listed here.

### Identity and PCI resources

- Device ids matched: `1648`, `16a8` and `1649` for the BCM5704 (the ids table, lines 245 to 265). The driver then
  reads the chip revision from PCI config `0x68` (`MISC_HOST_CTRL`) bits 31:16 and decodes the ASIC family from
  it. For the 5704 the family code is `0x02` and the full ids are `0x2000` (A0), `0x2001`, `0x2002`, `0x2003`, `0x2100` (B0)
  (`tg3.h`, lines 147 to 150 and 201 to 202). The 5701 family code is `0x00` (A0 `0x0000`, B0 `0x0100`, B2 `0x0102`, B5 `0x0105`).
- Memory BAR 0 holds the register file; the driver maps whatever the BAR holds and does not read its size. PG105 (printed p. 203, Figures 77 and 78) gives a 64 KB block in standard mode, so the BAR's first programmable bit is bit 16 (probe mask `0xffff0000`), type 64-bit memory (type bits `10`), non-prefetchable; flat mode asks for 32 MB (p.202; the label on Figure 79, p.204, says 2M for `0x02000000`, which is 32 MB). IRIX assumes the standard mode (it maps the 64 KB window, PCI state bit 8 clear). Established for the chip family; the guide does not give a separate 5704 figure. It also needs bus-master enable and memory enable in the command register. Other BARs are unused.
- PCI-X capability: for the 5700 to 5704 and the 5780 class the driver fails the probe with `Cannot find PCI-X capability,
  aborting` if the capability is missing, even on a conventional PCI bus (`tg3_get_invariants`, line 16606). The
  PCI-X mode flag is set when `TG3PCI_PCISTATE` (config `0x70`) bit 2 (conventional PCI mode) is **clear**. On a 66 MHz
  conventional PCI bus a model reports bit 2 set, bit 3 (high speed bus) set, and bit 4 (32-bit bus) clear or set by width.
  Whether the 330's bus is PCI or PCI-X mode is inferred conventional (figure); the width is unknown.
- Function number: `pci_fn` is `PCI_FUNC(devfn)`, but for a 5704 in PCI-X mode the driver takes it from the low three bits
  of the PCI-X status register (`tp->pcix_cap + PCI_X_STATUS`, line 16756). A model in PCI-X mode must report the
  function number there.
- Dual-MAC control: config `0xb8` (`TG3PCI_DUAL_MAC_CTRL`; `p.346@PG105`, Table 194): bit 2 is "which MAC am I", bits 1:0 the
  channel mask. Bits 31:3 read zero. Bit 2 is hardwired (0 for MAC0, 1 for MAC1) and read-only; bits 1:0 reset to `00` (both channels enabled) and
  PCI configuration writes cannot change them, only firmware can; Table 195 (`p.346@PG105`) maps bit 2 and bits 1:0 to the PCI function number. So a function 0 reads `0x0` and a function 1 reads `0x4`
  until firmware changes the channel field (established for the chip; what the 330's boot code programs is unknown, see the last table). The driver reads it through the memory BAR, not config space (`tr32`, `tg3_get_device_address`), so BAR 0
  offset `0xb8` must show the same value. It uses bit 2 to pick the NVRAM station-address offset (below). The dual-MAC modes of the chip are on `p.25@PG105`, Figure 8: both
  MACs as functions 0 and 1; only A as function 0; only B, answering as function 0; or one config space with two BARs.
  The 330 console shows two functions at one slot, which fits the first mode (both MACs enabled, each its own config space and BAR) and not the BAR-XBAR mode (one function) or the single-MAC modes; that is a reading of an unidentified two-function device, so it is inferred for the 330 and says nothing about the dual-MAC control value of a BCM5704 specifically. Established for the modes.
- Sibling function: `tg3_find_peer` (line 16113) looks for another function in the same device slot; if there is none the
  driver treats the chip as a single-port 5704 (`pdev_peer == pdev`). It uses the peer for aux power sequencing and
  not for traffic.

### Reset, firmware handshake, NIC memory

The chip reset and its firmware handshake are the same as the BCM5701's, and are not repeated:
`tg3_chip_reset` (line 9150) and `tg3_poll_fw` wait for `NIC_SRAM_FIRMWARE_MBOX` (`0x0b50`) to read the one's complement
of the magic `0x4b657654`. If it never does, the driver prints "No firmware running" once and carries on. The NIC SRAM
signature word at `0x0b54` is `0x4b657654` ("KevT"); when present the driver reads the hardware configuration word at
`0x0b58`, the PHY id word at `0x0b74` and the MAC address mailbox at `0x0c14`/`0x0c18`. Established.

### What differs from the BCM5701 in the driver

| Item | BCM5701 | BCM5704 | Rating |
|---|---|---|---|
| Functions | one | two (dual MAC), each its own config space and BAR | established for the chip (`p.25@PG105`) |
| Interrupt pin | INTA | INTA for function 0, INTB for function 1 | established for the chip (PG105 "PME, INTA": MAC A's INTA is on INTA, MAC B's on INTB); the 330 console shows INTA and INTB on its two functions, which fits but does not identify the part |
| ASIC family code in `MISC_HOST_CTRL` bits 31:28 | `0x0` | `0x2` | established (`tg3_asic_rev`, `tg3.h` line 3447) |
| Station address source | NIC SRAM mailbox (`0x0c14`, high half `0x484b`), then NVRAM offset `0x7c`, then the MAC address registers | the same chain, but the NVRAM offset is `0xcc` when `DUAL_MAC_CTRL` bit 2 is set; the driver takes the NVRAM lock first and resets the NVRAM interface if it cannot | established (`tg3_get_device_address`, line 17107) |
| NVRAM | none: the driver uses the serial EEPROM path (`GRC_EEPROM_*`) only | `NVRAM_CMD`/`NVRAM_CFG1` interface, flash or EEPROM; the driver takes an arbitration lock (`NVRAM_SWARB`: set `SWARB_REQ_SET1`, wait up to 160 ms for `SWARB_GNT1`) before reading | established (`tg3_nvram_init`, line 15066; `tg3_nvram_lock`, line 3131) |
| NVRAM vendor decoding | n/a | `NVRAM_CFG1` bit `FLASHIF_ENAB` chooses flash or EEPROM; for a 5704 the driver assumes the Atmel AT45DB0x1B page size whatever the vendor field says | established (`tg3_get_nvram_info`) |
| Transceiver | `p.5@PG105` Table 2 pairs the 5701 with a BCM5402 PHY core | integrated for the C part, PHY id `0x60008190` (`TG3_PHY_ID_BCM5704`); the S part is SerDes with no copper PHY | established for the id; established for the table entries (`p.5` and `p.6@PG105`) |
| PHY address on the MII | 1 | 1, per function (each MAC has its own MII management interface) | established (`tg3_mdio_init`, line 1531) |
| Firmware | `tigon/tg3.bin` mandatory for the A0 stepping only (`tg3_open` fails without it) | `tigon/tg3_tso.bin` for TSO only; when missing the driver disables TSO and continues. SLES 9 and RHEL 5.11 [build it in](#tg3-in-sles-9-and-rhel-511) | established for current mainline (`tg3_open`, line 11803) |
| Mbuf pool size | 96 KB pool | 64 KB pool (`BUFMGR_MB_POOL_SIZE`) | established (line 10182) |
| PCI-X read request size | not touched | the driver sets maximum read to 2 KB and clears the split count in the PCI-X command word | established (line 10598) |
| DMA control register | bit `1<<23` set too, where it means assert-all-byte-enables (`tg3.c` line 17504) | bit `1<<23`, here a PCI-X workaround, set in PCI-X mode, with a read watermark of 7; `TG3PCI_CLOCK_CTRL & 0x1f` of 6 or 7 selects the one-DMA-at-once workaround | established (`tg3_test_dma`, line 17419) |
| SerDes parts | n/a | the S part adds hardware auto-negotiation (`MAC_SERDES_CFG`, SG_DIG registers) | established |

The Altix 350 side has only a BCM5701 (and that is itself inferred: the IO9 and IO10 Ethernet parts are unknown, the
Origin 350's IO9 shows `14e4:1645` in public boot captures; see
[the Altix 350 base I/O page](../../platforms/sn2/altix-350-base-io.md#ethernet-and-the-pci-wiring)).

## Dual-MAC control on the 330

`DUAL_MAC_CTRL` (`0xb8`) holds the MAC id in bit 2 (hardwired, read-only) and the channel control in bits 1:0: `00`
both MACs, `01` MAC B only, `10` MAC A only, `11` one function with a second BAR (XBAR). Bits 31:3 read 0, bits 1:0
reset to `00`, and configuration writes cannot change them (`p.26` and `p.346@PG105`, Tables 11, 12, 194 and 195):
established. The boot code sets the field from the NVRAM hardware-configuration word at `0xc8` (`p.26@PG105`):
established. Only `00` shows two functions, and the 330 console shows two, so a 330 reads `0x0` in function 0 and
`0x4` in function 1: **inferred** (it rests on the part being a BCM5704). The other bits of the `0xc8` word, and its
value on a 330, are **unknown**: PG105 leaves the NVRAM map to a Broadcom application note that is not held
(`p.88@PG105`), and `tg3` does not read the word. That note or an NVRAM dump of a 330 would settle it.

## NVRAM

- Parts: the chip takes SPI flash or a serial EEPROM; Broadcom's example board shows an AT45DB011B flash or an
  AT24C64 EEPROM (`p.23` to `p.24@PG105`): established for the chip. The 330's part and size are **unknown**.
- Registers: command `0x7000` (bit 3 done, 4 doit, 5 write, 7 first, 8 last), address `0x700c`, read data `0x7010`,
  configuration `0x7014` (bit 0 flash, bit 1 buffered, both strapped; bit 31 the old EEPROM interface), software
  arbitration `0x7020` (`p.549` to `p.555@PG105`): established.
- Contents the guests read: the magic `0x669955aa` at offset 0; `0x4` and `0xc` for the boot code version and `0x94`
  for the older version form; station addresses at `0x7c` and `0xcc`; VPD, 256 bytes at `0x100`
  (`tg3_read_bc_ver`, `tg3_get_device_address`, `tg3.h`, Linux `db2ddb871435`): established as `tg3`'s reads. The
  PROM driver reads the magic and the two addresses ([below](#the-shub-1-proms-undi-driver)).
- The rest of the layout (boot code, directory, checksums, hardware configuration) and every value on a 330 are
  **unknown**. An `ethtool -e` dump of each function on a 330 would settle it.

## Station addresses

Each function has its own address registers at `0x410`, loaded from NVRAM when the part is first powered
(`p.167@PG105`): established. In the NVRAM, MAC A's copy is at `0x7c` and MAC B's at `0xcc`: the first word's low
half holds octets 0 and 1, the second word octets 2 to 5.

| Reader | Order | Rating |
|---|---|---|
| `tg3` | SRAM mailbox `0x0c14`/`0x0c18` (high half `0x484b`), then NVRAM `0x7c` or `0xcc` by `0xb8` bit 2, then registers `0x410` | established as `tg3`'s code |
| PROM UNDI driver | registers `0x414`, `0x410`; NVRAM `0x7c` or `0xcc` only when `0x414` reads 0; no mailbox read | established as its code |
| IRIX `tg` | registers `0x410` of its own function | established as its code |

What a 330's two addresses are, and whether they are consecutive, is **unknown**. The `ifconfig` output or NVRAM dump
of a 330 would settle it.

## Reset of one function

Whether a core-clock reset of one function (`0x6804` bit 0) disturbs the other is **unknown**: no sentence in PG105
was found either way. Inferred that it does not: each MAC has its own configuration space, BAR and `0x6804`
(`p.25@PG105`; `p.505` gives each function a module-id bit there), and `tg3` resets a function without touching or
telling its peer. The two functions do share the NVRAM arbiter (MAC A wins; `p.28@PG105`), the three GPIO pins
(`p.26`) and bits 8 and 11 to 15 of the PCI status register: established. `tg3` takes the NVRAM lock and resets
without releasing it, expecting the reset to drop its own request (`tg3_chip_reset`, `nvram_lock_cnt = 0`):
inferred from the driver. A reset of one function on a 330 while the other's registers and traffic
are watched would settle the question.

## The SHub 1 PROM's UNDI driver

`drv_b57undi64.efi` (161,280 bytes, SHA-256 `4f1913a291b48ee041109635f9fca2ee864506e2d425d96c7915ac0ceafda433`), from
the type `0x22` archive of `shub1snprom.bin` 10.54 build 70399. Addresses are image base `0x400000` plus RVA. Read
with the retools Ghidra export; the waits, the size probe and the `0xb8`/address sequence were checked in the
disassembly, the rest is from the decompiler and is **inferred** where marked. It was not run.

The adapter routine at `0x416300` (called from `0x402180`, `0x4075c0` and `0x41e020`; which is the EFI start entry
was not traced):

1. Configuration reads of `0x00`, `0x3c`, `0x68`, `0x2c`, `0x0c`, `0x14`, `0x10`, `0x70`, `0x04`; the id must be in the
   table at `0x42e5f0`. It writes the command register, `0x68` and mode control `0x6800` (inferred).
2. Reads `0xb8` for bit 2 (BCM5704 only).
3. NVRAM set-up (`0x415fc0`): reads `0x7014`. With flash and buffered both set it uses the AT45 264-byte page
   translation and takes the size as 128 KB; otherwise it probes the size (`0x413840`).
4. Reads registers `0x414` and `0x410`, then NVRAM only if `0x414` is 0 ([station addresses](#station-addresses)).
5. Reads NIC SRAM through configuration registers `0x7c` and `0x84`: the signature at `0xb54`, and if it is
   `0x4b657654` the words `0xb58`, `0xd38` and `0xb74`.
6. Reads PHY registers 2 and 3 through `0x44c`. Only the id `0x60010140` changes the outcome; otherwise the PHY id
   comes from SRAM `0xb74`, or a fixed default without the signature (inferred).

The initialise routine at `0x417cc0` resets the core (`0x413960`): signature to SRAM `0xb50`, NVRAM lock, `0x6804 =
0x4000001`, then a poll of `0xb50` for `0xb49a89ab`.

**On a failed read** nothing is reported: every wait falls through and the value in the register is used.

| Wait | Bound | On expiry |
|---|---|---|
| NVRAM grant, `0x7020` bit 9 (`0x4108a0`) | 25,000 polls of 10 us | reads anyway |
| NVRAM done, `0x7000` bit 3 (`0x410ba0`) | 100,000 polls of 10 us (inferred: the delay routine raises its 5 to 10) | takes `0x7010` as it is |
| Boot code, SRAM `0xb50` (`0x413960`) | 80,000 polls of 10 us | carries on |
| MDIO busy, `0x44c` bit 29 (`0x40f5a0`) | 5,000 polls of 10 us | returns 0 (inferred) |
| NVRAM size probe (`0x413840`) | **none** | see below |

The size probe reads offset 0; without the magic there it takes 64 KB. With the magic it reads `0x1000`, `0x2000` and
so on until the magic appears again, with no upper bound: established. A part or model whose addresses do not wrap at
its size, and that holds the magic once, hangs the driver there unless flash and buffered are set in `0x7014`. The
routines return success whatever the reads gave; `0x416300` fails only for an unlisted id (inferred: the
configuration read wrapper returns 0 always). Whether the 330's PROM connects the driver at boot is unknown; a boot
with a PCI access trace of the model would settle what it touches.

## `tg3` in SLES 9 and RHEL 5.11

Read from `tg3.ko` in the distributions' ia64 kernel packages. All three carry the TSO firmware inside the module
(symbols `tg3TsoFwText`, `tg3Tso5FwText`, `tg3FwText`; no `tigon/` file name): established.

| Kernel package | `tg3` version | `tg3.ko` SHA-256, first 16 digits |
|---|---|---|
| SLES 9 SP3, `kernel-sn2-2.6.5-7.244` | 3.37 | `3a899f427d86e029` |
| SLES 9 SP4, `kernel-sn2-2.6.5-7.308` | 3.79b | `b1c9cd29ce8382b5` |
| RHEL 5.11, `kernel-2.6.18-398.el5` | 3.123 | `0916da47aeb5d955` |

Upstream `tg3` leaves firmware TSO off by default on a 5704, to be enabled with `ethtool` (`tg3_init_one` in Linux
v2.6.12, v2.6.18 and v3.4, which bracket these versions): established for upstream, **inferred** for the three
distribution builds. `ethtool -k` in each guest would settle it.

### PHY identification order

`tg3_phy_probe` (line 15551) reads MII `PHYSID1` and `PHYSID2` from PHY address 1 and forms
`id = (PHYSID1 << 10) | ((PHYSID2 & 0xfc00) << 16) | (PHYSID2 & 0x03ff)`; it accepts the id if `id & 0xfffffff0` is
a known id. For the BCM5704 that is `0x60008190`, which a model produces with `PHYSID1 = 0x0020` and
`PHYSID2 = 0x6190` ORed with a low-nibble revision (checked arithmetically against the driver's formula). If the MII
read fails or the id is unknown the driver falls back to the id in NIC SRAM (word `0x0b74`) and then to a table keyed by
PCI subsystem id; a 5704 whose id fails all three makes the probe fail with `-ENODEV`. Established.

## What IRIX's `tg` driver does for the BCM5704 and BCM5704S

The shipped IRIX 6.5.30 `if_tg.o` objects (IP27, IP30 and IP35, same logic in all three; routines read: attach, reset, init and the id table) accept the BCM5704C as `14e4:1648` with SGI subsystem id `10a9:8013` (copper) and the BCM5704S as `14e4:16a8` with `10a9:8014` (fibre), so IRIX knows both parts only behind an SGI subsystem pair. Where the driver treats them differently from the BCM5701 (established, IRIX `tg_reset_card`, `tg_init_card`, `if_tgattach`; the register details are on [the BCM5701 page](../bcm5701/README.md#byte-order-and-the-swap-group)):

| Item | BCM5701 | BCM5704, BCM5704S |
|---|---|---|
| DMA swap group in the mode register `0x6800` (`0x36`) | cleared | set in conventional PCI mode (config `0x70` bit 2 set), cleared in PCI-X mode |
| Bridge byte-stream flag (`0x1000`) | not added | added in conventional PCI mode |
| Bridge virtual-channel flag | `0x02000000` | `0x01000000` for function 0, `0x02000000` for function 1 |
| DMA read/write control, config `0x6c` | conventional PCI `0x765b0480`, PCI-X `0x764b0080` | `0x76800080` plus `0x1b0400` in conventional PCI (`0x769b0480`) or plus `0x181200` and `0x30000` in PCI-X (`0x769b1280`); includes assert-all-byte-enables (`0x800000`); the per-card parameter `dma_rw_ctrl` (set from the `tgconfig` command; the driver logs "Setting dma_rw_ctrl") replaces the low 24 bits when nonzero |
| Mbuf pool length `0x440c` | `0x18000` | `0x10000` |
| NVRAM strap `0x7014` | not read | read at attach, low byte kept. It is the NVRAM configuration register (`NVRAM_CFG1`); bit 0 set (flash interface enabled) sends the driver's ioctl EEPROM read through the NVRAM command interface (arbitration request `2` to `0x7020`, wait for grant `0x200` for up to 1000 passes of 20 us, address to `0x700c`, command `0x198` to `0x7000`, poll done bit `0x8` up to 1000 passes of 10 us, data from `0x7010`, then release with `0x20`); bit 0 clear sends it through the serial EEPROM registers (`0x6838`, `0x683c`). Bit 1 (buffered mode) selects the Atmel page translation: address becomes `(address / 264) << 9 + address % 264`, the same translation `tg3` applies to an AT45DB0x1B. The vendor field is not decoded (established, `if_tgattach`, `tg_read_eeprom`) |
| PHY | integrated copper | the copper part uses the copper routine; the `10a9:8014` S part uses the fibre routine |

The station address is read from the registers at `0x410` as on the BCM5701, once per function from that function's own BAR with its own cached copy ([BCM5701 page](../bcm5701/README.md#descriptors-frame-data-and-the-station-address-in-irix)); the `0xcc` NVRAM offset below is `tg3`'s, not IRIX's. The swap decision does not depend on which function a 5704 is; the function selects the virtual-channel flag. IRIX takes the function number from the device's connection record, one byte the attach routine stores in the driver's per-card record, and not from the PCI-X status register as `tg3` does in PCI-X mode; function 1 gets `0x02000000` and any other value `0x01000000` (established, IP35 `if_tgattach`). The attach routine reads config `0x70` once, keeps it, and tests bit 2 of that copy to decide the byte-stream flag above; it does not read the PCI-X status register for the function number.

Descriptor layout and the station-address route are the same as for the BCM5701: see [the BCM5701 page](../bcm5701/README.md#descriptors-frame-data-and-the-station-address-in-irix).

## What the model for a 330 should not assume

- That it is the same device as the Altix 350's BCM5701: different family code, two functions, NVRAM, an integrated PHY.
- That the 330 reports `14e4:1648`: only inferred.
- That the part is a BCM5704C because the ports are copper: that is inferred.

## Family behaviour shared with the BCM5701

The register file, reset values, status block, interrupt acknowledge, descriptors, byte-swap groups and multicast hash are the BCM57XX family's and are written once on [the BCM5701 page](../bcm5701/README.md). For this part:

- Reset values: Broadcom's guide (PG105) gives an "Init" column per register ([BCM5701 reset values](../bcm5701/README.md#reset-values)). The boot-code handshake after reset is the BCM5701's ([Reset, firmware handshake, NIC memory](#reset-firmware-handshake-nic-memory)).
- Interrupts: each function raises its own pin, INTA for function 0 and INTB for function 1 (established for the chip by PG105 "PME, INTA"; the 330 console shows the same two pins on an unidentified two-function device). The claim, mask and acknowledge sequence is the family's ([Interrupt acknowledge](../bcm5701/README.md#interrupt-acknowledge)); `tg3` additionally uses the status tag in tagged mode. Established for `tg3`, established for the registers by PG105.
- DMA, descriptors and error attention: the same as the BCM5701 ([descriptors](../bcm5701/README.md#descriptors-frame-data-and-the-station-address-in-irix), [error behaviour](../bcm5701/README.md#error-behaviour)). The 5704 in PCI-X mode needs the DMA read/write control values in [What differs from the BCM5701](#what-differs-from-the-bcm5701-in-the-driver).
- Byte order: the card holds descriptors and payload big-endian internally; the swap groups IRIX sets for the 5704 are in [What IRIX's `tg` driver does](#what-irixs-tg-driver-does-for-the-bcm5704-and-bcm5704s) and the full rule on [the BCM5701 page](../bcm5701/README.md#byte-order-and-the-swap-group).
- Multicast hash: the same 128-bit table and CRC rule ([multicast hash](../bcm5701/README.md#multicast-hash)). Each MAC has its own register file and BAR (PG105 Table 11, "each MAC has its own config space and independent BAR registers") and the hash registers sit in that file at `0x470` to `0x47c`, so each function has its own 128-bit table and filters only its own frames (inferred from Table 11 and the register map; PG105 has no sentence about a per-function table). IRIX writes each function's table through that function's own BAR.
- Timing: the NVRAM arbitration wait (160 ms) is in the table above; other waits are the BCM5701's ([Bring-up polls and timeouts](../bcm5701/README.md#bring-up-polls-and-timeouts)).

## Revision differences

PG105 Table 2 lists the 5704C stepping A0 to A3 (chip ids `0x2000` to `0x2003`) and B0 (`0x2100`) with PCI revisions `0x00` to `0x03` and `0x10` (established, `p.6@PG105`). The 5704S needs boot code 3.04 or later to report device id `0x16a8`; earlier boot code reports `0x1648` ([Short answer](#short-answer); established, `p.7@PG105`, note e). Linux keys its workarounds on the chip id (below), not the PCI revision byte (established, `tg3.c@c339f4010dea`). Which stepping the 330's part is: unknown.

## Errata and driver workarounds

Software expectations from Linux `tg3`; no vendor errata sheet is held.

- A0 in PCI-X mode: `tg3` sets the PCI state "retry same DMA" bit after reset and flags a PHY bug for A0 (`TG3_PHYFLG_5704_A0_BUG`).
- All A steppings: `tg3` sets the ADC-bug PHY flag.
- B steppings: `tg3` sets bits 26, 28 and 29 of the MSI data register "to enable some hardware fixes".
- 5704S: `tg3` sets the SerDes drive level to 1.2 V unless the pre-emphasis bit is set, and uses hardware auto-negotiation.
- DMA control: a 5704 behind a 40-bit-DMA-bug bridge gets a less restrictive one-DMA workaround bit; otherwise a clock-control value of 6 or 7 selects the one-DMA-at-once workaround ([DMA control register row above](#what-differs-from-the-bcm5701-in-the-driver)).
- IRIX applies no stepping workaround to the 5704 (established, IP35 object read for every load of the saved chip id). It also never writes the SerDes configuration register (`0x590`) that `tg3` uses for the 5704S drive level: `tg_init_fiber_phy` was read in full and no routine in the IP27, IP30 or IP35 object addresses that offset (a search of every load and store displacement). The driver keeps config `0x68` bits 31:16 in its record and tests them once, in `tg_init_card`: only the `0x70xx` and `0x71xx` families (not the 5701 or 5704) skip setting the status block size bit of host coalescing mode. No other routine reads the stepping; the workarounds it has depend on the device id (5701, 5704, 5704S) and the PCI state bits, not the A0 to B0 steppings.
- Unknown: which steppings the Altix 330 or the Origin boards fit. Would be settled by a configuration dump of the chip id.

## Board wiring

The 330's part sits at bus `02` device 1 with INTA and INTB on the two functions ([What the real 330 showed](#what-the-real-330-showed)); the full placement and unknowns are on [the Altix 330 page](../../platforms/sn2/altix-330-onboard-devices.md#where-the-parts-sit). IRIX's `tg` id table accepts the BCM5704C and S only behind the SGI subsystem ids `10a9:8013` and `10a9:8014` (established); no Origin board's subsystem id was read from hardware, and what separates the two ids on a board is unknown (a configuration dump of an Origin board with the part would settle it). The PHY sits at MII address 1 of each MAC. No GPIO assignment is documented for the 330; it would be settled by the board manual or a register dump.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Identity and PCI resources](#identity-and-pci-resources); the family map is Broadcom's PG105, summarised on [the BCM5701 page](../bcm5701/README.md) |
| reset values | [Family behaviour shared with the BCM5701](#family-behaviour-shared-with-the-bcm5701) |
| bring-up sequence | [Reset, firmware handshake, NIC memory](#reset-firmware-handshake-nic-memory) |
| interrupts | [Family behaviour shared with the BCM5701](#family-behaviour-shared-with-the-bcm5701) |
| DMA and descriptor formats | [What differs from the BCM5701 in the driver](#what-differs-from-the-bcm5701-in-the-driver) |
| byte order | [What IRIX's `tg` driver does for the BCM5704 and BCM5704S](#what-irixs-tg-driver-does-for-the-bcm5704-and-bcm5704s) |
| error behaviour | [Family behaviour shared with the BCM5701](#family-behaviour-shared-with-the-bcm5701) |
| timing and ordering | [What differs from the BCM5701 in the driver](#what-differs-from-the-bcm5701-in-the-driver) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [What `tg3` needs from a BCM5704](#what-tg3-needs-from-a-bcm5704-the-contract-that-holds-for-the-c-and-the-s-parts) and [What IRIX's `tg` driver does](#what-irixs-tg-driver-does-for-the-bcm5704-and-bcm5704s) |
| pixel formats and arithmetic | Not applicable: a network controller moves frames and carries no pixel data |
| algorithms | [Family behaviour shared with the BCM5701](#family-behaviour-shared-with-the-bcm5701) (multicast hash) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Not known

| What | What would settle it |
|---|---|
| Exact part (5714C and 5715C are not excluded), PCI revision, subsystem ids | `lspci -nnvv` of a 330; the `tg3` probe banner; a board manual |
| Whether the bus runs conventional PCI or PCI-X at that slot, and the width | the same `lspci -vv` (PCI-X status) and `PCISTATE` |
| The two station addresses, the NVRAM part and its contents, including word `0xc8` | `ethtool -e` of each function on a 330 |
| Whether a core reset of one function disturbs the other | a reset of one function on a 330 with the other watched |
| Whether the two MACs are in the "both functions" mode on every 330 | the same `lspci` on several units (the console shows one unit, and shows two functions of an unidentified part) |
| Which GPIO pins the 330's board uses (power, PHY reset, LED) | the board manual, or reads of `0x6808` (local control) and the GPIO bits after the board's firmware has run, on a real 330 |
| The channel field (bits 1:0) of `0xb8` after the 330's boot code, inferred `00` | a read of offset `0xb8` on a real 330 |

Not yet independently reviewed.

## Cold read

Last read at 2968f71f4f19 on 2026-12-24: 2 gaps fixed, 6 hardware-only, 6 model approximations listed below.

- Chip stepping: the QEMU model fixes chip id `0x2003` (A3); the page says the 330's stepping is unknown.
- Subsystem id: `model=bcm5704` defaults to `10a9:8013` (copper); the page says no 330 or Origin subsystem id was read.
- Function 1 interrupt pin: the model writes INTA (`0x01`) in config space for both functions; the page gives INTB for function 1 from PG105.
- Dual-MAC control at `0xb8`: the model has no such register; the offset is generic storage, so function 1 reads `0x0`, not `0x4`, and the read-only bits can be written.
- PCI-X function number: with the `pci-x` property set, the PCI-X status word carries no function number, which `tg3` reads for a 5704.
- NVRAM: the model has no NVRAM interface or arbiter (`0x7000` to `0x7024`), only the BCM5701 serial EEPROM, so `tg3` is never granted the NVRAM lock.
