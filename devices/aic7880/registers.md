<!-- generated from devices/aic7880/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 930ad8616d2c201c7690578de2d32462c5237eac35f80756d4049c2370362a3e -->

# Adaptec AIC-7880 SCSI controller on the O2: PCI configuration and device registers

The O2 onboard SCSI controller's complete register map: the PCI configuration registers, the SCSI, scratch RAM, sequencer, host, SCB and data FIFO device registers, and the sequencer instruction layout. Offsets, widths, access, reset values and fields come from the cited Adaptec AIC-7870 data book, applied to the AIC-7880 as its sibling, with the public Linux register file for what the book does not print. Every item is inferred until an AIC-7880 book or a measurement settles it; the PCI IDs are established as the identity of this part.

Unit `aic7880`, macro prefix `AIC7880`.
Default source: Adaptec AIC-7870 Data Book (sibling, applied to AIC-7880).

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| aic7880_wr | byte | Write-only registers that share an offset with a readable register in the default space: SCSISIGO, CLRSINT0, CLRSINT1, NONE, DINDIR and CLRINT. |
| aic7880_haddr_high | byte | The high host address bytes, which answer at offsets 0x88 to 0x8b when DSLATTIME HADDLDSEL is 1; the default space holds the low host address there. |
| aic7880_pci_config | byte | PCI configuration space: byte offsets from the start of the function's configuration header, 0x00 to 0x41 defined. |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `scsiseq` | 0x0 | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 72, 73, 64 (printed 4-3, 4-4, 3-10); sibling |
| `sxfrctl0` | 0x1 | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 74, 75, 58 (printed 4-5, 4-6, 3-4); sibling |
| `sxfrctl1` | 0x2 | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 75, 76, 58 (printed 4-6, 4-7, 3-4); sibling |
| `scsisigi` | 0x3 | r | 8 |  |  | unknown | inferred | Adaptec AIC-7870 Data Book, PDF pp. 77, 58, 64 (printed 4-8, 3-4, 3-10); sibling |
| `scsirate` | 0x4 | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 79, 58 (printed 4-10, 3-4); sibling |
| `scsiid` | 0x5 | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 80, 58 (printed 4-11, 3-4); sibling |
| `scsidatl` | 0x6 | rw | 8 |  |  | unknown | inferred | Adaptec AIC-7870 Data Book, PDF pp. 81, 58 (printed 4-12, 3-4); sibling |
| `scsidath` | 0x7 | rw | 8 |  |  | unknown | inferred | Adaptec AIC-7870 Data Book, PDF pp. 81, 58 (printed 4-12, 3-4); sibling |
| `stcnt` | 0x8 | rw | 8 | 3 |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 82, 58 (printed 4-13, 3-4); sibling |
| `sstat0` | 0xb | r | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 84, 58 (printed 4-15, 3-4); sibling |
| `sstat1` | 0xc | r | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 86, 87, 58 (printed 4-17, 4-18, 3-4); sibling |
| `sstat2` | 0xd | r | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 88, 58 (printed 4-19, 3-4); sibling |
| `sstat3` | 0xe | r | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 89, 58 (printed 4-20, 3-4); sibling |
| `scsitest` | 0xf | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 90, 58 (printed 4-21, 3-4); sibling |
| `simode0` | 0x10 | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 91, 58 (printed 4-22, 3-4); sibling |
| `simode1` | 0x11 | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 92, 58 (printed 4-23, 3-4); sibling |
| `scsibusl` | 0x12 | r | 8 |  |  | unknown | inferred | Adaptec AIC-7870 Data Book, PDF pp. 93, 58 (printed 4-24, 3-4); sibling |
| `scsibush` | 0x13 | r | 8 |  |  | unknown | inferred | Adaptec AIC-7870 Data Book, PDF pp. 93, 58 (printed 4-24, 3-4); sibling |
| `shaddr` | 0x14 | r | 8 | 4 |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 93, 58, 59 (printed 4-24, 3-4, 3-5); sibling |
| `seltimer` | 0x18 | r | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 94, 59, 65 (printed 4-25, 3-5, 3-11); sibling |
| `selid` | 0x19 | r | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 95, 59 (printed 4-26, 3-5); sibling |
| `sleepctl` | 0x1c | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 152, 61, 69 (printed 4-83, 3-7, 3-15); sibling |
| `brdctl` | 0x1d | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 163, 63, 69 (printed 4-94, 3-9, 3-15); sibling |
| `seectl` | 0x1e | rw | 8 |  |  | unknown | inferred | Adaptec AIC-7870 Data Book, PDF pp. 161, 162, 63 (printed 4-92, 4-93, 3-9); sibling |
| `sblkctl` | 0x1f | rw | 8 |  |  | unknown | inferred | Adaptec AIC-7870 Data Book, PDF pp. 96, 97, 59 (printed 4-27, 4-28, 3-5); sibling |
| `scratch` | 0x20 | rw | 8 | 64 |  | unknown | inferred | Adaptec AIC-7870 Data Book, PDF pp. 59, 128 (printed 3-5, 4-59); sibling |
| `seqctl` | 0x60 | rw | 8 |  |  | 0x90 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 98, 60 (printed 4-29, 3-6); sibling |
| `seqram` | 0x61 | rw | 8 |  |  | unknown | inferred | Adaptec AIC-7870 Data Book, PDF pp. 99, 60 (printed 4-30, 3-6); sibling |
| `seqaddr0` | 0x62 | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 99, 60 (printed 4-30, 3-6); sibling |
| `seqaddr1` | 0x63 | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 99, 60 (printed 4-30, 3-6); sibling |
| `accum` | 0x64 | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 100, 60 (printed 4-31, 3-6); sibling |
| `sindex` | 0x65 | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 100, 60 (printed 4-31, 3-6); sibling |
| `dindex` | 0x66 | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 101, 60 (printed 4-32, 3-6); sibling |
| `brkaddr0` | 0x67 | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 101, 60 (printed 4-32, 3-6); sibling |
| `brkaddr1` | 0x68 | rw | 8 |  |  | 0x80 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 102, 60 (printed 4-33, 3-6); sibling |
| `allones` | 0x69 | r | 8 |  |  | 0xff | inferred | Adaptec AIC-7870 Data Book, PDF pp. 102, 60 (printed 4-33, 3-6); sibling |
| `allzeros` | 0x6a | r | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 102, 60 (printed 4-33, 3-6); sibling |
| `flags` | 0x6b | r | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 103, 60 (printed 4-34, 3-6); sibling |
| `sindir` | 0x6c | r | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 103, 60 (printed 4-34, 3-6); sibling |
| `function1` | 0x6e | rw | 8 |  |  | unknown | inferred | Adaptec AIC-7870 Data Book, PDF pp. 104, 60 (printed 4-35, 3-6); sibling |
| `stack` | 0x6f | r | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 105, 60 (printed 4-36, 3-6); sibling |
| `dsvendid0` | 0x80 | r | 8 |  |  | 0x4 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 131, 61 (printed 4-62, 3-7); sibling |
| `dsvendid1` | 0x81 | r | 8 |  |  | 0x90 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 131, 61 (printed 4-62, 3-7); sibling |
| `dsdevid0` | 0x82 | r | 8 |  |  | 0x78 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 132, 61 (printed 4-63, 3-7); sibling |
| `dsdevid1` | 0x83 | r | 8 |  |  | 0x80 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 132, 61 (printed 4-63, 3-7); sibling |
| `dscommand` | 0x84 | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 133, 134, 61 (printed 4-64, 4-65, 3-7); sibling |
| `dslattime` | 0x85 | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 135, 61, 68 (printed 4-66, 3-7, 3-14); sibling |
| `dspcistatus` | 0x86 | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 136, 61 (printed 4-67, 3-7); sibling |
| `hcntrl` | 0x87 | rw | 8 |  |  | 0x5 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 137, 138, 61 (printed 4-68, 4-69, 3-7); sibling |
| `lhaddr` | 0x88 | rw | 8 | 4 |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 139, 61, 68 (printed 4-70, 3-7, 3-14); sibling |
| `hcnt` | 0x8c | rw | 8 | 3 |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 140, 61 (printed 4-71, 3-7); sibling |
| `rsvd_8f` | 0x8f | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 140, 130 (printed 4-71, 4-61); sibling |
| `scbptr` | 0x90 | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 153, 63 (printed 4-84, 3-9); sibling |
| `intstat` | 0x91 | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 141, 142, 61 (printed 4-72, 4-73, 3-7); sibling |
| `error` | 0x92 | r | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 144, 61 (printed 4-75, 3-7); sibling |
| `dfcntrl` | 0x93 | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 145, 146, 61 (printed 4-76, 4-77, 3-7); sibling |
| `dfstatus` | 0x94 | r | 8 |  |  | 0x21 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 147, 148, 61 (printed 4-78, 4-79, 3-7); sibling |
| `dfwaddr` | 0x95 | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 157, 63 (printed 4-88, 3-9); sibling |
| `rsvd_96` | 0x96 | rw | 8 |  |  | unknown | inferred | Adaptec AIC-7870 Data Book, PDF p. 158 (printed 4-89); sibling |
| `dfraddr` | 0x97 | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 159, 63 (printed 4-90, 3-9); sibling |
| `rsvd_98` | 0x98 | rw | 8 |  |  | unknown | inferred | Adaptec AIC-7870 Data Book, PDF pp. 160, 63 (printed 4-91, 3-9); sibling |
| `dfdat` | 0x99 | rw | 8 |  |  | unknown | inferred | Adaptec AIC-7870 Data Book, PDF pp. 160, 63 (printed 4-91, 3-9); sibling |
| `scbcnt` | 0x9a | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 153, 154, 63 (printed 4-84, 4-85, 3-9); sibling |
| `qinfifo` | 0x9b | rw | 8 |  |  | unknown | inferred | Adaptec AIC-7870 Data Book, PDF pp. 155, 63, 69 (printed 4-86, 3-9, 3-15); sibling |
| `qincnt` | 0x9c | r | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 156, 63 (printed 4-87, 3-9); sibling |
| `qoutfifo` | 0x9d | r | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 149, 61, 63 (printed 4-80, 3-7, 3-9); sibling |
| `qoutcnt` | 0x9e | r | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 150, 61 (printed 4-81, 3-7); sibling |
| `sfunct` | 0x9f | rw | 8 |  |  | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 151, 61 (printed 4-82, 3-7); sibling |
| `scb` | 0xa0 | rw | 8 | 32 |  | unknown | inferred | Adaptec AIC-7870 Data Book, PDF pp. 63, 64, 153 (printed 3-9, 3-10, 4-84); sibling |
| `hhaddr` | 0x88 | rw | 8 | 4 | aic7880_haddr_high | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 140, 61, 68 (printed 4-71, 3-7, 3-14); sibling |
| `vendorid` | 0x0 | r | 16 |  | aic7880_pci_config | 0x9004 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 106, 107, 62 (printed 4-37, 4-38, 3-8); sibling |
| `deviceid` | 0x2 | r | 16 |  | aic7880_pci_config | 0x8078 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 108, 62 (printed 4-39, 3-8); sibling |
| `command` | 0x4 | rw | 16 |  | aic7880_pci_config | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 109, 110, 62 (printed 4-40, 4-41, 3-8); sibling |
| `status` | 0x6 | rw | 16 |  | aic7880_pci_config | unknown | inferred | Adaptec AIC-7870 Data Book, PDF pp. 111, 112, 62 (printed 4-42, 4-43, 3-8); sibling |
| `devrevid` | 0x8 | r | 8 |  | aic7880_pci_config | unknown | inferred | Adaptec AIC-7870 Data Book, PDF pp. 113, 62 (printed 4-44, 3-8); sibling |
| `proginfc` | 0x9 | r | 8 |  | aic7880_pci_config | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 113, 62 (printed 4-44, 3-8); sibling |
| `subclass` | 0xa | r | 8 |  | aic7880_pci_config | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 114, 62 (printed 4-45, 3-8); sibling |
| `baseclass` | 0xb | r | 8 |  | aic7880_pci_config | 0x1 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 114, 62 (printed 4-45, 3-8); sibling |
| `cachesize` | 0xc | rw | 8 |  | aic7880_pci_config | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 115, 116, 62 (printed 4-46, 4-47, 3-8); sibling |
| `lattime` | 0xd | rw | 8 |  | aic7880_pci_config | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 117, 62 (printed 4-48, 3-8); sibling |
| `hdrtype` | 0xe | r | 8 |  | aic7880_pci_config | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 118, 62 (printed 4-49, 3-8); sibling |
| `baseadr0` | 0x10 | rw | 32 |  | aic7880_pci_config | 0x1 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 119, 62 (printed 4-50, 3-8); sibling |
| `baseadr1` | 0x14 | rw | 32 |  | aic7880_pci_config | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 120, 62 (printed 4-51, 3-8); sibling |
| `exromctl` | 0x30 | rw | 32 |  | aic7880_pci_config | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 121, 122, 62 (printed 4-52, 4-53, 3-8); sibling |
| `intlinsel` | 0x3c | rw | 8 |  | aic7880_pci_config | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 123, 62 (printed 4-54, 3-8); sibling |
| `intpinsel` | 0x3d | r | 8 |  | aic7880_pci_config | 0x1 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 124, 62 (printed 4-55, 3-8); sibling |
| `mingnt` | 0x3e | r | 8 |  | aic7880_pci_config | 0x8 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 125, 62 (printed 4-56, 3-8); sibling |
| `maxlat` | 0x3f | r | 8 |  | aic7880_pci_config | 0x8 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 126, 62 (printed 4-57, 3-8); sibling |
| `devconfig` | 0x40 | rw | 8 |  | aic7880_pci_config | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 127, 128, 62 (printed 4-58, 4-59, 3-8); sibling |
| `devstatus` | 0x41 | r | 8 |  | aic7880_pci_config | unknown | inferred | Adaptec AIC-7870 Data Book, PDF pp. 129, 62 (printed 4-60, 3-8); sibling |
| `scsisigo` | 0x3 | w | 8 |  | aic7880_wr | 0x0 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 78, 58, 64 (printed 4-9, 3-4, 3-10); sibling |
| `clrsint0` | 0xb | w | 8 |  | aic7880_wr | unknown | inferred | Adaptec AIC-7870 Data Book, PDF pp. 83, 58 (printed 4-14, 3-4); sibling |
| `clrsint1` | 0xc | w | 8 |  | aic7880_wr | unknown | inferred | Adaptec AIC-7870 Data Book, PDF pp. 85, 58 (printed 4-16, 3-4); sibling |
| `none` | 0x6a | w | 8 |  | aic7880_wr | unknown | inferred | Adaptec AIC-7870 Data Book, PDF pp. 103, 60 (printed 4-34, 3-6); sibling |
| `dindir` | 0x6d | w | 8 |  | aic7880_wr | unknown | inferred | Adaptec AIC-7870 Data Book, PDF pp. 104, 60 (printed 4-35, 3-6); sibling |
| `clrint` | 0x92 | w | 8 |  | aic7880_wr | unknown | inferred | Adaptec AIC-7870 Data Book, PDF pp. 143, 61 (printed 4-74, 3-7); sibling |

### Register `scsiseq`

SCSI sequence control. Each bit enables one hardware selection or reselection sequence, or drives SCSI RESET#. A SCSI bus reset clears every bit except SCSIRSTO. The register reads back, so software can set and clear bits without a scratch copy.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `temodeo` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 72, 73, 64 (printed 4-3, 4-4, 3-10); sibling | 0 makes ENSELO start a selection out; 1 makes it start a reselection out |
| 6 | `enselo` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 72, 73, 64 (printed 4-3, 4-4, 3-10); sibling | starts a selection (initiator) or reselection (target) sequence; SSTAT0 reports the wait for BSY; cleared by the sequencer, a SCSI bus reset or a hard reset; a successful selection does not clear it |
| 5 | `enseli` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 72, 73, 64 (printed 4-3, 4-4, 3-10); sibling | lets the logic answer a selection by an initiator; sets SSTAT0 SELDI and TARGET |
| 4 | `enrseli` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 72, 73, 64 (printed 4-3, 4-4, 3-10); sibling | lets the logic answer a reselection by a target; sets SSTAT0 SELDI and clears TARGET |
| 3 | `enautoatno` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 72, 73, 64 (printed 4-3, 4-4, 3-10); sibling | asserts ATN during a selection out; ATN clears on a one written to CLRATNO or at bus free, and a zero written here does not clear it |
| 2 | `enautoatni` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 72, 73, 64 (printed 4-3, 4-4, 3-10); sibling | asserts ATN after a reselection; ATN clears as for ENAUTOATNO |
| 1 | `enautoatnp` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 72, 73, 64 (printed 4-3, 4-4, 3-10); sibling | asserts ATN on a parity error in data in, message in or status in, only with SXFRCTL1 ENSPCHK set; ATN clears as for ENAUTOATNO |
| 0 | `scsirsto` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 72, 73, 64 (printed 4-3, 4-4, 3-10); sibling | drives SCSI RESET# while set; software clears it with a zero write; the only bit a SCSI bus reset does not clear |

### Register `sxfrctl0`

SCSI transfer control 0. The book's table gives six writable bits: DFON, DFPEXP, CLRSTCNT, SPIOEN, SCAMEN and CLRCHN. The public Linux register file adds FAST20 at bit 5 for the Ultra parts, which the AIC-7870 book calls not used.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `dfon` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 74, 75, 58 (printed 4-5, 4-6, 3-4); sibling | digital filtering of the incoming REQ# and ACK#; the filter period follows the SCSIRATE rate and DFPEXP (12.5 to 25 ns above 5 MB/s, 50 to 75 ns at or below) |
| 6 | `dfpexp` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 74, 75, 58 (printed 4-5, 4-6, 3-4); sibling | raises the minimum filter period from 50 to 62.5 ns at or below 5 MB/s; no effect above it |
| 5 | `fast20` | established |  | IRIX 6.5.30 IP32 adphim.a, him.o, Ph_ClearFast20Reg (whole function read): clears this bit with the per-target Ultra enable byte in scratch RAM (offset 0x30, Linux ULTRA_ENB), the byte-lane swapped accesses at +2 and +0x33; Linux drivers/scsi/aic7xxx/aic7xxx.reg@db2ddb87143519e20a95aa36c60b36107b736a58 (FAST20 0x20 in SXFRCTL0) and aic7xxx.h, where AHC_AIC7880_FE adds AHC_ULTRA to the AIC-7870 features | Ultra (20 MHz) transfer enable, set for targets that run Ultra rates. Established as the shipped O2 driver's and the public Linux driver's use of this chip; the AIC-7870 book calls bit 5 not used, and what the bit does inside the chip is not documented here. The IRIX function is guarded by a per-adapter flag whose meaning was not read. |
| 4 | `clrstcnt` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 74, 75, 58 (printed 4-5, 4-6, 3-4); sibling | writing 1 zeroes STCNT and SHADDR; self-clearing and always reads back as zero |
| 3 | `spioen` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 74, 75, 58 (printed 4-5, 4-6, 3-4); sibling | automatic PIO: each SCSIDATL access triggers one transfer; must stay set for the whole PIO transfer; SCSIEN or SDMAEN override it |
| 2 | `scamen` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 74, 75, 58 (printed 4-5, 4-6, 3-4); sibling | SCAM level 1 protocol support: gives full control of the bus signals and enables the CLKOUT timer in SELTIMER; selection time-outs then do not assert RST# |
| 1 | `clrchn` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 74, 75, 58 (printed 4-5, 4-6, 3-4); sibling | writing 1 clears the SCSI FIFO and the synchronous offset counter and resets the transfer control logic, leaving STCNT and SHADDR alone; self-clearing |

### Register `sxfrctl1`

SCSI transfer control 1. Holds the bit-bucket and wrap controls, the parity check enable, the selection timer and its interval, active negation and the termination power enable. Every bit reads zero after reset.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `bitbucket` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 75, 76, 58 (printed 4-6, 4-7, 3-4); sibling | initiator mode only: read and discard bus data, or drive zeros on writes, with no stops on FIFO full or empty |
| 6 | `swrapen` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 75, 76, 58 (printed 4-6, 4-7, 3-4); sibling | lets STCNT wrap past zero so a transfer can exceed 24 bits; SWRAP status is set at each wrap |
| 5 | `enspchk` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 75, 76, 58 (printed 4-6, 4-7, 3-4); sibling | enables SCSI parity checking in selection, reselection and information transfer; an error sets SSTAT1 SCSIPERR, and with it clear SCSIPERR reads zero |
| 4:3 | `stimesel` | inferred | t256=0, ms128=1, ms64=2, ms32=3 | Adaptec AIC-7870 Data Book, PDF pp. 75, 76, 58 (printed 4-6, 4-7, 3-4); sibling | selection time-out interval. The book prints 00 as `256 s` (checked on the page image, printed page 4-7); the public Linux driver and Adaptec's IRIX interface header give 256 ms, so `256 s` is taken as a misprint (inferred). The AIC-7880's measured interval is unknown. |
| 2 | `enstimer` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 75, 76, 58 (printed 4-6, 4-7, 3-4); sibling | enables the hardware selection timer; on expiry SEL is released and SSTAT1 SELTO is set; when clear, SEL stays on until the sequencer clears it |
| 1 | `actnegen` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 75, 76, 58 (printed 4-6, 4-7, 3-4); sibling | enables active negation on REQ, ACK and the data outputs during information transfer |
| 0 | `stpwen` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 75, 76, 58 (printed 4-6, 4-7, 3-4); sibling | drives the termination power control output to the level DEVCONFIG STPWLEVEL selects; also usable as a general-purpose control bit |

### Register `scsisigi`

SCSI control signal read: the state of the bus signals on the pins, gated to the internal bus and not latched. The write side of the same offset is SCSISIGO. The book gives no reset value (init xx).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `cdi` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 77, 58, 64 (printed 4-8, 3-4, 3-10); sibling | state of CD# on the SCSI bus |
| 6 | `ioi` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 77, 58, 64 (printed 4-8, 3-4, 3-10); sibling | state of I/O# on the SCSI bus |
| 5 | `msgi` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 77, 58, 64 (printed 4-8, 3-4, 3-10); sibling | state of MSG# on the SCSI bus |
| 4 | `atni` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 77, 58, 64 (printed 4-8, 3-4, 3-10); sibling | state of ATN# on the SCSI bus |
| 3 | `seli` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 77, 58, 64 (printed 4-8, 3-4, 3-10); sibling | state of SEL# on the SCSI bus |
| 2 | `bsyi` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 77, 58, 64 (printed 4-8, 3-4, 3-10); sibling | state of BSY# on the SCSI bus |
| 1 | `reqi` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 77, 58, 64 (printed 4-8, 3-4, 3-10); sibling | state of REQ# on the SCSI bus |
| 0 | `acki` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 77, 58, 64 (printed 4-8, 3-4, 3-10); sibling | state of ACK# on the SCSI bus |

### Register `scsirate`

SCSI rate: the synchronous data-phase rate and the maximum REQ/ACK offset. An offset of zero selects asynchronous transfer. The rates in the book's table are for a 40 MHz input clock T; the clock of the O2's controller is not established. Every bit resets to zero.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `widexfer` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 79, 58 (printed 4-10, 3-4); sibling | 16-bit transfers happen on the bus only when this bit and SBLKCTL SELWIDE are both set |
| 6:4 | `sxfr` | inferred | mhz10=0, mhz8=1, mhz6_7=2, mhz5_7=3, mhz5=4, mhz4_4=5, mhz4=6, mhz3_6=7 | Adaptec AIC-7870 Data Book, PDF pp. 79, 58 (printed 4-10, 3-4); sibling | synchronous rate select: REQ#/ACK# width and period for a 40 MHz clock (2T/4T to 2T/11T and 4T/8T to 4T/11T); below 3.6 MB/s use asynchronous mode. In the public Linux rate table the Ultra rates are values 0, 1 and 2 with SXFRCTL0 FAST20 set (20, 16 and 13.4 MB/s; established) |
| 3:0 | `sofs` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 79, 58 (printed 4-10, 3-4); sibling | synchronous offset; 0 is asynchronous; 1 to 8 are valid for wide transfers and 1 to 15 for narrow; applies to data phases only |

### Register `scsiid`

SCSI ID: the other device's ID in the upper nibble and this controller's own ID in the lower nibble, for selection and reselection in either role. Reset clears both nibbles.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:4 | `tid` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 80, 58 (printed 4-11, 3-4); sibling | the other device's ID: the target during a selection out or reselection in, the initiator during a selection in or reselection out |
| 3:0 | `oid` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 80, 58 (printed 4-11, 3-4); sibling | this controller's own ID in the same sense |

### Register `scsidatl`

SCSI latched data, low byte: the read/write latch for automatic or manual PIO. Access drives ACK (initiator) or REQ (target). In 8-bit mode only this register is used. The value after reset is unknown (init xx) until the first REQ/ACK in. Bit n holds data line n.

### Register `scsidath`

SCSI latched data, high byte, for 16-bit transfers; write or read it before SCSIDATL. The value after reset is unknown (init xx). Bit n holds data line n+8.

### Register `stcnt`

SCSI transfer count, three byte registers at 0x08 to 0x0a, least significant byte first (element n holds bits 8n+7 to 8n of the 24-bit count). In initiator mode it is loaded with the number of ACKs to send, in target mode the number of REQs. It counts down once per transferred byte. A load of zero means a count of 16777216 when SXFRCTL1 SWRAPEN is set and zero when it is clear. Reset clears it.

Array of 3 registers, stride 1.

### Register `sstat0`

SCSI status 0. Any bit may be read at any time, enabled in SIMODE0 or not; an enabled set bit asserts SCSIINT, except TARGET, which is status only. The write side of the same offset is CLRSINT0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `target` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 84, 58 (printed 4-15, 3-4); sibling | this controller is a target; valid only after a selection or reselection completes and before bus free |
| 6 | `seldo` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 84, 58 (printed 4-15, 3-4); sibling | a selection out or reselection out succeeded; cleared at bus free or by CLRSELDO; wakes the sequencer |
| 5 | `seldi` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 84, 58 (printed 4-15, 3-4); sibling | this controller was selected (TARGET set) or reselected (TARGET clear); cleared at bus free or by CLRSELDI; wakes the sequencer |
| 4 | `selingo` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 84, 58 (printed 4-15, 3-4); sibling | selection or reselection started after a won arbitration and waiting for BSY; cleared on SELDO or by CLRSELINGO |
| 3 | `swrap` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 84, 58 (printed 4-15, 3-4); sibling | STCNT counted from 0x000000 to 0xffffff with SWRAPEN set; cleared by CLRSWRAP |
| 2 | `sdone` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 84, 58 (printed 4-15, 3-4); sibling | STCNT is zero with SWRAPEN clear, SDMAEN or SPIOEN set and the last transfer finished; also set by SPIORDY; cleared by loading a nonzero STCNT, setting SWRAPEN or clearing SDMAEN |
| 1 | `spiordy` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 84, 58 (printed 4-15, 3-4); sibling | automatic PIO ready: set at the leading edge of REQ (initiator) or ACK (target); cleared by the SCSIDATL access, by CLRSPIORDY or by clearing SPIOEN |
| 0 | `dmadone` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 84, 58 (printed 4-15, 3-4); sibling | HDONE AND SDONE: the transfer has completely finished; wakes the sequencer |

### Register `sstat1`

SCSI status 1. All bits clear through CLRSINT1 except PHASEMIS and SCSIPERR; any bit may be read at any time.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `selto` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 86, 87, 58 (printed 4-17, 4-18, 3-4); sibling | selection or reselection timed out with the hardware timer enabled |
| 6 | `atntarg` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 86, 87, 58 (printed 4-17, 4-18, 3-4); sibling | target mode: the initiator asserted ATN; latched until ATN drops or CLRATNO is written |
| 5 | `scsirsti` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 86, 87, 58 (printed 4-17, 4-18, 3-4); sibling | another device asserted RST# on the SCSI bus; stays set until CLRSCSIRSTI |
| 4 | `phasemis` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 86, 87, 58 (printed 4-17, 4-18, 3-4); sibling | initiator mode: the phase sampled with the last REQ differs from the phase in SCSISIGO; qualified by REQINIT; cleared by writing the matching phase or by clearing REQINIT |
| 3 | `busfree` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 86, 87, 58 (printed 4-17, 4-18, 3-4); sibling | BSY and SEL both negated for 400 ns; latched; starts at zero and follows the bus after 400 ns |
| 2 | `scsiperr` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 86, 87, 58 (printed 4-17, 4-18, 3-4); sibling | parity error on incoming information transfer, sampled at the leading edge of REQ (initiator) or ACK (target); wide data checks the upper byte in the data phase only; reads zero while ENSPCHK is clear |
| 1 | `phasechg` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 86, 87, 58 (printed 4-17, 4-18, 3-4); sibling | the bus phase changed to one that differs from SCSISIGO; not qualified by REQ |
| 0 | `reqinit` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 86, 87, 58 (printed 4-17, 4-18, 3-4); sibling | initiator mode: set on the leading edge of REQ in asynchronous mode (or with synchronous offset count above one); cleared on the leading edge of an outgoing ACK |

### Register `sstat2`

SCSI status 2: the state of the SCSI FIFO.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `overrun` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 88, 58 (printed 4-19, 3-4); sibling | synchronous initiator read: another REQ arrived at the maximum offset before an ACK; cleared with CLRCHN |
| 4:0 | `sfcnt` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 88, 58 (printed 4-19, 3-4); sibling | bytes in the SCSI FIFO: 0 is empty, 16 is full |

### Register `sstat3`

SCSI status 3: the synchronous transfer counters. Do not read it unless transfers are stopped.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:4 | `scsicnt` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 89, 58 (printed 4-20, 3-4); sibling | difference between the offset count and the FIFO count; used by the hardware to prevent FIFO overrun |
| 3:0 | `offcnt` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 89, 58 (printed 4-20, 3-4); sibling | current synchronous offset count |

### Register `scsitest`

SCSI test control: forces test modes in the SCSI module.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `dataloop` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 90, 58 (printed 4-21, 3-4); sibling | loops data from the data FIFO through the SCSI FIFO to SCSIBUSL/H, or from SCSIDATL/H to the FIFO, with the bus isolated |
| 2 | `rqakcnt` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 90, 58 (printed 4-21, 3-4); sibling | inverts the meaning of DIRECTION for STCNT reads so the REQ/ACK counter can be read |
| 1 | `cntrtest` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 90, 58 (printed 4-21, 3-4); sibling | STCNT and SELTIMER count down at the input clock rate and SHADDR counts up |
| 0 | `cmode` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 90, 58 (printed 4-21, 3-4); sibling | forces a stage-to-stage carry in STCNT, SHADDR and SELTIMER |

### Register `simode0`

SCSI interrupt mask 0. Each set bit lets the matching SSTAT0 status assert SCSIINT on IRQA#.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `enseldo` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 91, 58 (printed 4-22, 3-4); sibling | SELDO status |
| 5 | `enseldi` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 91, 58 (printed 4-22, 3-4); sibling | SELDI status |
| 4 | `enselingo` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 91, 58 (printed 4-22, 3-4); sibling | SELINGO status |
| 3 | `enswrap` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 91, 58 (printed 4-22, 3-4); sibling | SWRAP status |
| 2 | `ensdone` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 91, 58 (printed 4-22, 3-4); sibling | SDONE status |
| 1 | `enspiordy` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 91, 58 (printed 4-22, 3-4); sibling | SPIORDY status |
| 0 | `endmadone` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 91, 58 (printed 4-22, 3-4); sibling | DMADONE status |

### Register `simode1`

SCSI interrupt mask 1. Each set bit lets the matching SSTAT1 status assert SCSIINT on IRQA#.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `enseltimo` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 92, 58 (printed 4-23, 3-4); sibling | SELTO status |
| 6 | `enatntarg` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 92, 58 (printed 4-23, 3-4); sibling | ATNTARG status |
| 5 | `enscsirst` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 92, 58 (printed 4-23, 3-4); sibling | SCSI reset status |
| 4 | `enphasemis` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 92, 58 (printed 4-23, 3-4); sibling | PHASEMIS status |
| 3 | `enbusfree` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 92, 58 (printed 4-23, 3-4); sibling | bus-free status |
| 2 | `enscsiperr` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 92, 58 (printed 4-23, 3-4); sibling | latched SCSI parity error status |
| 1 | `enphasechg` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 92, 58 (printed 4-23, 3-4); sibling | PHASECHG status |
| 0 | `enreqinit` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 92, 58 (printed 4-23, 3-4); sibling | REQINIT status |

### Register `scsibusl`

SCSI data bus, low byte: reads the data lines directly, not latched. Bit n is data line n. The value after reset is unknown (init xx).

### Register `scsibush`

SCSI data bus, high byte: reads data lines 15 to 8 directly. The value after reset is unknown (init xx).

### Register `shaddr`

SCSI-side host address, four bytes at 0x14 to 0x17, least significant byte first (element n holds address bits 8n+7 to 8n). Loaded when the host address at 0x88 to 0x8b is written with HADDLDSEL 0. Counts up while STCNT counts down; saved by the Save Data Pointers message; cleared by reset and by CLRSTCNT.

Array of 4 registers, stride 1.

### Register `seltimer`

Selection time-out timer and SCAM timer monitor. The description and the table call it read-only (7 bits); the bit summary and the box title print R/W.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `clkout` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 94, 59, 65 (printed 4-25, 3-5, 3-11); sibling | SCAM timer for the driver: runs while SXFRCTL0 SCAMEN is set; the 40 MHz input divided to a 102.40 microsecond period |
| 5 | `stage6` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 94, 59, 65 (printed 4-25, 3-5, 3-11); sibling | divide by 2 output |
| 4 | `stage5` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 94, 59, 65 (printed 4-25, 3-5, 3-11); sibling | divide by 2 output |
| 3 | `stage4` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 94, 59, 65 (printed 4-25, 3-5, 3-11); sibling | divide by 2 output |
| 2 | `stage3` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 94, 59, 65 (printed 4-25, 3-5, 3-11); sibling | divide by 10 output |
| 1 | `stage2` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 94, 59, 65 (printed 4-25, 3-5, 3-11); sibling | divide by 256 output |
| 0 | `stage1` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 94, 59, 65 (printed 4-25, 3-5, 3-11); sibling | divide by 256 output |

### Register `selid`

Selection and reselection ID. Holds the ID of the device that selected or reselected this controller on the last such phase. Bits 2:0 read zero.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:4 | `selid` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 95, 59 (printed 4-26, 3-5); sibling | ID of the selecting or reselecting device, decoded from the bus bits |
| 3 | `onebit` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 95, 59 (printed 4-26, 3-5); sibling | set when one bit was on the lower eight data lines during selection; zero when two were |

### Register `sleepctl`

Sleep control. The sequencer sets SLP bits to sleep until a chosen status wakes it; the host disables sleeping with SLEEPDIS. SLP bits clear when the awaited status occurs and on any host write to HCNTRL.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `sleepdis` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 152, 61, 69 (printed 4-83, 3-7, 3-15); sibling | prevents the sequencer from entering sleep; the next instruction runs without delay |
| 1 | `slp1` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 152, 61, 69 (printed 4-83, 3-7, 3-15); sibling | wake on DMADONE or PHASEMIS |
| 0 | `slp0` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 152, 61, 69 (printed 4-83, 3-7, 3-15); sibling | wake on SELDO or SELDI |

### Register `brdctl`

Board control: reads and writes external board logic on the memory port, only while SEECTL SEEMS is set and EXTARBACK# is asserted. BRDSTB and BRDCS drive their pins inverted.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:5 | `brddat` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 163, 63, 69 (printed 4-94, 3-9, 3-15); sibling | board data: outputs while BRDRW is clear, reads of the pins while it is set |
| 4 | `brdstb` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 163, 63, 69 (printed 4-94, 3-9, 3-15); sibling | board strobe: pin MD4 is driven low while set |
| 3 | `brdcs` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 163, 63, 69 (printed 4-94, 3-9, 3-15); sibling | board chip select: pin MD3 is driven low while set |
| 2 | `brdrw` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 163, 63, 69 (printed 4-94, 3-9, 3-15); sibling | board read/write: clear makes BRDDAT outputs and drives the read/write pin low |
| 1:0 | `brdctl` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 163, 63, 69 (printed 4-94, 3-9, 3-15); sibling | always read zero; writes are ignored |

### Register `seectl`

Serial EEPROM control on the memory port. The reset value depends on the EXTARBACK# and EXTARBREQ# pins and is not a fixed value. SEERDY doubles as an 800 ns timer after each write.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `extarback` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 161, 162, 63 (printed 4-92, 4-93, 3-9); sibling | level of pin EXTARBACK#; read only |
| 6 | `extarbreq` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 161, 162, 63 (printed 4-92, 4-93, 3-9); sibling | level of pin EXTARBREQ#; read only |
| 5 | `seems` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 161, 162, 63 (printed 4-92, 4-93, 3-9); sibling | requests the memory port for the serial EEPROM or board logic; the port is reconfigured once EXTARBACK# is granted |
| 4 | `seerdy` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 161, 162, 63 (printed 4-92, 4-93, 3-9); sibling | 800 ns after each write to this register, and after the memory port access is granted for the first write; read only |
| 3 | `seecs` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 161, 162, 63 (printed 4-92, 4-93, 3-9); sibling | serial EEPROM chip select |
| 2 | `seeck` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 161, 162, 63 (printed 4-92, 4-93, 3-9); sibling | serial EEPROM clock (MD2) |
| 1 | `seedo` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 161, 162, 63 (printed 4-92, 4-93, 3-9); sibling | serial EEPROM data out (MD1) |
| 0 | `seedi` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 161, 162, 63 (printed 4-92, 4-93, 3-9); sibling | serial EEPROM data in (MD0); read only |

### Register `sblkctl`

SCSI block control: the diagnostic LED, auto flush and wide selection. Bits 7 and 6 reset to one and bit 5 to zero; SELWIDE follows the WIDEPS# input at reset, so the reset value of the register depends on the board and is not recorded here.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `diagleden` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 96, 97, 59 (printed 4-27, 4-28, 3-5); sibling | LED# follows DIAGLEDON instead of the OR of SELINGO, SELDI and SELDO; reset value 1 |
| 6 | `diagledon` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 96, 97, 59 (printed 4-27, 4-28, 3-5); sibling | with DIAGLEDEN set, asserts LED#; reset value 1 |
| 5 | `autoflushdis` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 96, 97, 59 (printed 4-27, 4-28, 3-5); sibling | stops the SCSI-hardware autoflush of the data FIFO to host memory on PHASEMIS or SDONE; FIFOFLUSH then flushes by hand |
| 3 | `selbusb` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 96, 97, 59 (printed 4-27, 4-28, 3-5); sibling | reads zero; writes have no effect |
| 1 | `selwide` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 96, 97, 59 (printed 4-27, 4-28, 3-5); sibling | configures one 16-bit channel; clear configures one 8-bit channel with the upper lines terminated internally; initialised at reset from the WIDEPS# input, then writable |

### Register `scratch`

Scratch RAM, 64 dual-ported bytes at 0x20 to 0x5f. The sequencer may read-modify-write in one access; the host does a read or a write per access. Byte odd parity is stored and checked when DSCOMMAND MPARCKEN is set, and every used location must be written after power-up to set its parity. The contents are firmware convention, not chip registers.

Array of 64 registers, stride 1.

### Register `seqctl`

Sequencer control: error detection and clock mode. Resets to 0x90, PERRORDIS and FASTMODE set.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `perrordis` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 98, 60 (printed 4-29, 3-6); sibling | set disables detection of sequencer RAM parity errors; reset value 1 |
| 6 | `pausedis` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 98, 60 (printed 4-29, 3-6); sibling | set disables the PAUSE bit's pause; pauses from interrupts and errors still happen; SCSI interrupts, an illegal opcode or a sequencer RAM parity error reset it; the host may not write it |
| 5 | `faildis` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 98, 60 (printed 4-29, 3-6); sibling | set disables the parity and PCI error status interrupts; clear makes them raise BRKADRINT and pause the sequencer |
| 4 | `fastmode` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 98, 60 (printed 4-29, 3-6); sibling | set divides the input clock by four for the sequencer, clear by five; reset value 1 |
| 3 | `brkadrinten` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 98, 60 (printed 4-29, 3-6); sibling | lets the breakpoint status drive IRQA#; with it clear BRKADRINT still sets but IRQA# stays off |
| 2 | `step` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 98, 60 (printed 4-29, 3-6); sibling | run one instruction then pause again; stays set until software clears it |
| 1 | `seqreset` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 98, 60 (printed 4-29, 3-6); sibling | writing 1 clears the sequencer RAM address pointer so execution restarts at zero; self-clearing; the sequencer must be paused first |
| 0 | `loadram` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 98, 60 (printed 4-29, 3-6); sibling | lets SEQRAM read or write the sequencer RAM; clear for normal operation, and clear it before switching between reads and writes |

### Register `seqram`

Sequencer RAM data port: one byte at the address SEQADDR selects. A program is loaded by writing the start address to SEQADDR then a stream of bytes, least significant byte of each word first; the address increments after every fourth byte and the byte index clears when SEQADDR is written. The instruction RAM is 512 words (see the parameter unit). The value after reset is unknown (init xx).

### Register `seqaddr0`

Sequencer RAM address, low byte: the address that executes on the next clock edge; also the load start address. Cleared by RST# and CHIPRST.

### Register `seqaddr1`

Sequencer RAM address, high bit.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `seqaddr8` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 99, 60 (printed 4-30, 3-6); sibling | address bit 8 |

### Register `accum`

Accumulator: the sequencer's temporary register for arithmetic and logic. Cleared by reset.

### Register `sindex`

Source index: temporary register or indirect address of the source operand. Cleared by reset.

### Register `dindex`

Destination index: temporary register or indirect address of the destination operand. Cleared by reset.

### Register `brkaddr0`

Break address, low byte: the diagnostic breakpoint compare value. Cleared by RST# and CHIPRST.

### Register `brkaddr1`

Break address, high bit, and the breakpoint disable. Resets to 0x80: breakpoints disabled.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `brkdis` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 102, 60 (printed 4-33, 3-6); sibling | set disables the break-on-compare feature; clear enables it; reset value 1 |
| 0 | `brkaddr8` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 102, 60 (printed 4-33, 3-6); sibling | break address bit 8, compared with BRKADDR0 |

### Register `allones`

All ones: a source port that reads 0xff, for logical and arithmetic functions.

### Register `allzeros`

All zeros: a source port that reads 0x00, for logical and arithmetic functions. The write side of the same offset is NONE.

### Register `flags`

Flags: the sequencer's zero and carry flags. Bits 7:2 read zero.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `zero` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 103, 60 (printed 4-34, 3-6); sibling | the zero flag |
| 0 | `carry` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 103, 60 (printed 4-34, 3-6); sibling | the carry flag |

### Register `sindir`

Source index indirect: a read returns the byte at the address in SINDEX, then increments SINDEX. Usable only by the sequencer, not by the host.

### Register `function1`

Function 1: a write supplies a three-bit value in bits 6:4, and a read returns that value decoded into one bit position of eight (value n sets bit n). Lets sequencer code test or build a single bit in one instruction. The book gives no reset value (init xx).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6:4 | `fun1dat` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 104, 60 (printed 4-35, 3-6); sibling | write side: the value to decode; the read side returns bit n of the byte set for value n |

### Register `stack`

Stack: the sequencer's return stack read one byte per access, low byte then high byte of each entry, newest entry first. Four entries: eight reads restore the read pointer, which advances after each high-byte read. Reads zero after reset.

### Register `dsvendid0`

Device-space vendor ID, low byte: the PCI vendor ID 0x9004 read without pausing the sequencer, once I/O or memory decode is enabled.

### Register `dsvendid1`

Device-space vendor ID, high byte.

### Register `dsdevid0`

Device-space device ID, low byte: 0x78 in every product code in the sources.

### Register `dsdevid1`

Device-space device ID, high byte. The AIC-7870 book gives 0x70 and says the value may be changed by a metal change or loaded after reset from the IDDAT pin. The public Linux driver and the shipped IRIX driver bind the AIC-7880 to device ID 0x8078, so 0x80 is recorded here.

### Register `dscommand`

Device-space command. Bits 3:0 are read-only copies of four PCI COMMAND bits (bit 0 MASTEREN, bit 1 MWRICEN, bit 2 PERRESPEN, bit 3 SERRESPEN, that is COMMAND bits 2, 4, 6 and 8); bits 7:4 are read/write. The public Linux register file names the same offset DSCOMMAND0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `cachethen` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 133, 134, 61 (printed 4-64, 4-65, 3-7); sibling | the PCI master uses DFCACHETH instead of DFTHRSH to decide when to request the bus, for cache-line transfers |
| 6 | `dparcken` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 133, 134, 61 (printed 4-64, 4-65, 3-7); sibling | enables byte parity checking in the internal data path; a fault sets ERROR DPARERR and BRKADRINT |
| 5 | `mparcken` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 133, 134, 61 (printed 4-64, 4-65, 3-7); sibling | enables odd-parity checking on scratch RAM, QINFIFO, QOUTFIFO and SCB array reads; a fault sets ERROR MPARERR and BRKADRINT |
| 4 | `extreqlck` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 133, 134, 61 (printed 4-64, 4-65, 3-7); sibling | holds EXTARBREQ# asserted once it is asserted, for semaphore-style access to a shared memory port |
| 3 | `dsserrespen` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 133, 134, 61 (printed 4-64, 4-65, 3-7); sibling | read-only copy of COMMAND SERRESPEN |
| 2 | `dsperrespen` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 133, 134, 61 (printed 4-64, 4-65, 3-7); sibling | read-only copy of COMMAND PERRESPEN |
| 1 | `dsmwricen` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 133, 134, 61 (printed 4-64, 4-65, 3-7); sibling | read-only copy of COMMAND MWRICEN |
| 0 | `dsmasteren` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 133, 134, 61 (printed 4-64, 4-65, 3-7); sibling | read-only copy of COMMAND MASTEREN |

### Register `dslattime`

Device-space latency timer: a read-only view of the configuration latency timer, plus the host address page select HADDLDSEL in the two low bits. A write affects only HADDLDSEL. The register table prints it read-only; the bit summary and the description make HADDLDSEL read/write. The public Linux register file names the same offset DSCOMMAND1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:2 | `dslatt` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 135, 61, 68 (printed 4-66, 3-7, 3-14); sibling | read-only copy of the configuration LATTIME bits 7:2 |
| 1:0 | `haddldsel` | inferred | low=0, high=1 | Adaptec AIC-7870 Data Book, PDF pp. 135, 61, 68 (printed 4-66, 3-7, 3-14); sibling | selects what offsets 0x88 to 0x8b address: the low host address and SHADDR, or the high host address. Values 2 and 3 are reserved, and a read of 0x88 to 0x8b with them returns the last value on the internal bus. |

### Register `dspcistatus`

Data FIFO threshold select, with a read-only view of six PCI status bits. Power-on reset forces the threshold select to zero. Writes change only bits 7 and 6. The public Linux register file uses the offset for other registers on other chips.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:6 | `dfthrsh` | inferred | bytes16=0, pct50=1, pct75=2, pct100=3 | Adaptec AIC-7870 Data Book, PDF pp. 136, 61 (printed 4-67, 3-7); sibling | threshold select for the FIFO start and stop levels that DFSTATUS DFTHRSH reports: FIFO-to-memory starts at 16 bytes, 50, 75 or 100 percent full; memory-to-FIFO at full less 24 bytes, 50, 75 or 100 percent empty |
| 5 | `dsdpr` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 136, 61 (printed 4-67, 3-7); sibling | live mirror of the PCI status bit data parity reported |
| 4 | `dsdpe` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 136, 61 (printed 4-67, 3-7); sibling | live mirror of the PCI status bit detected parity error |
| 3 | `dssse` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 136, 61 (printed 4-67, 3-7); sibling | live mirror of the PCI status bit signaled system error |
| 2 | `dsrma` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 136, 61 (printed 4-67, 3-7); sibling | live mirror of the PCI status bit received master abort |
| 1 | `dsrta` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 136, 61 (printed 4-67, 3-7); sibling | live mirror of the PCI status bit received target abort |
| 0 | `dssta` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 136, 61 (printed 4-67, 3-7); sibling | live mirror of the PCI status bit signaled target abort |

### Register `hcntrl`

Host control. RST# or a CHIPRST write sets it to 0x05: the sequencer is requested paused and chip reset is acknowledged. A write that changes PAUSE is not complete until a read returns the written value. A write to HCNTRL clears the SLP bits in SLEEPCTL.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `powrdn` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 137, 138, 61 (printed 4-68, 4-69, 3-7); sibling | power down: removes the clock and SCSI inputs, suppresses IRQA# and limits device access to host-only registers; quiesce transfers and pause first; cannot be set while clearing PAUSE |
| 4 | `swint` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 137, 138, 61 (printed 4-68, 4-69, 3-7); sibling | software interrupt on IRQA# when INTEN, MASTEREN and a decode enable are set and POWRDN is clear; leaves INTSTAT alone |
| 3 | `hcntrl3` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 137, 138, 61 (printed 4-68, 4-69, 3-7); sibling | spare read/write bit with no hardware function |
| 2 | `pause` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 137, 138, 61 (printed 4-68, 4-69, 3-7); sibling | write: request a latched pause; read: pause acknowledge. Host access to registers the sequencer normally uses opens once the acknowledge is set |
| 1 | `inten` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 137, 138, 61 (printed 4-68, 4-69, 3-7); sibling | lets active INTSTAT causes assert IRQA#, when the PCI command MASTEREN bit is also set |
| 0 | `chiprst` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 137, 138, 61 (printed 4-68, 4-69, 3-7); sibling | write 1 resets the chip as RST# does, leaving PCI configuration space alone; read: chip reset acknowledge, set after a write or RST# until cleared by a zero write |

### Register `lhaddr`

Low host address, four bytes at 0x88 to 0x8b (selected when DSLATTIME HADDLDSEL is 0), least significant byte first (element n holds address bits 8n+7 to 8n). The low 32 bits of the memory address of the data moved to or from the data FIFO; counts up per byte; issued on AD[31:0] in the address phase. Writing it also loads SHADDR. Cleared by CHIPRST and RST#. Load only while HDMAEN is clear; after loading write FIFORESET, which takes the starting byte offset from bits 2:0.

Array of 4 registers, stride 1.

### Register `hcnt`

Host count, three bytes at 0x8c to 0x8e, least significant byte first (element n holds bits 8n+7 to 8n): the number of bytes still to move between host memory and the data FIFO. Counts down per byte; transfers are inhibited at zero. Loading a nonzero count clears HDONE. Cleared by reset.

Array of 3 registers, stride 1.

### Register `rsvd_8f`

Reserved, the fourth byte of the host count: always reads zero and writes are ignored. A read of any other unassigned device address returns the last value on the internal data bus, except this one.

### Register `scbptr`

SCB page select latch. All eight bits read back as written (a write of 0xff reads 0xff) whether or not external SRAM is selected and however much is fitted. Selects one 32-byte page for the SCB window and for SCBCNT-addressed accesses. Reset is zero.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `scbval` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 153, 63 (printed 4-84, 3-9); sibling | the selected SCB page; at most 16 pages internally and 256 with external SRAM |

### Register `intstat`

Interrupt status. The sequencer writes these causes and the host reads them without pausing the sequencer; the host may write only with the sequencer paused. SEQINT, SCSIINT and BRKADRINT pause the sequencer at once; CMDCMPLT does not. Bits 3 to 0 clear individually through CLRINT. Reset clears it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:4 | `intcode` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 141, 142, 61 (printed 4-72, 4-73, 3-7); sibling | code the sequencer stores in the same write that sets SEQINT; valid only while SEQINT is set. The codes are sequencer program convention, not chip behaviour |
| 3 | `brkadrint` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 141, 142, 61 (printed 4-72, 4-73, 3-7); sibling | breakpoint match with breakpoints enabled, or an error: illegal opcode, sequencer RAM parity, data-path parity or memory parity; forces PAUSE |
| 2 | `scsiint` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 141, 142, 61 (printed 4-72, 4-73, 3-7); sibling | SCSI reset, parity error, selection time-out or unexpected bus free, when enabled in SIMODE0 or SIMODE1; pauses the sequencer at once |
| 1 | `cmdcmplt` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 141, 142, 61 (printed 4-72, 4-73, 3-7); sibling | a command completed and its SCB ID was posted to the queue-out FIFO; the sequencer keeps running |
| 0 | `seqint` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 141, 142, 61 (printed 4-72, 4-73, 3-7); sibling | the sequencer needs the driver; it stops at once, with no instruction after the write that sets it |

### Register `error`

Error status, the read side of offset 0x92: errors that stop normal operation. All but the PCI error pause the sequencer through BRKADRINT. CLRPARERR clears SQPARERR, MPARERR and DPARERR; a CHIPRST write clears ILLOPCODE; RST# clears every latched bit. PCIERRSTAT clears only when the PCI status causes clear. The book prints no ILLSADDR or ILLHADDR bits (the public Linux register file names bits 1 and 0 that way for other chips).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `pcierrstat` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 144, 61 (printed 4-75, 3-7); sibling | OR of the six PCISTATUS bits 5:0 |
| 5 | `mparerr` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 144, 61 (printed 4-75, 3-7); sibling | odd-parity error in QINFIFO, QOUTFIFO, scratch RAM or the SCB array; needs DSCOMMAND MPARCKEN |
| 4 | `dparerr` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 144, 61 (printed 4-75, 3-7); sibling | odd-parity error in the internal data path; needs DSCOMMAND DPARCKEN |
| 3 | `sqparerr` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 144, 61 (printed 4-75, 3-7); sibling | parity error in the sequencer control store; needs SEQCTL PERRORDIS clear |
| 2 | `illopcode` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 144, 61 (printed 4-75, 3-7); sibling | an undefined sequencer instruction was fetched |

### Register `dfcntrl`

Data FIFO control. Bits 5 and 4 enable SCSI and SCSI-block DMA, bit 3 enables host DMA, bit 2 selects the direction, bit 1 flushes the FIFO and bit 0 resets it, and bits 1 and 0 self-clear. The enable bits read back as the hardware acknowledge: a cleared enable must read back clear before the transfer is guaranteed stopped. Cleared by RST# and CHIPRST.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `wideodd` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 145, 146, 61 (printed 4-76, 4-77, 3-7); sibling | no effect except in a wide transfer with an odd byte count: holds the last byte until the next transfer so scatter/gather continuity is kept; do not use a manual FIFOFLUSH with it set |
| 5 | `scsien` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 145, 146, 61 (printed 4-76, 4-77, 3-7); sibling | SCSI transfer enable (read: acknowledge): transfers between the bus and the SCSI FIFO |
| 4 | `sdmaen` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 145, 146, 61 (printed 4-76, 4-77, 3-7); sibling | SCSI DMA enable (read: acknowledge): transfers between the SCSI block and the data FIFO |
| 3 | `hdmaen` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 145, 146, 61 (printed 4-76, 4-77, 3-7); sibling | data FIFO DMA enable (read: acknowledge): lets the PCI host interface move data; set host address, host count and the FIFO first; clearing halts without losing data, status or count |
| 2 | `direction` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 145, 146, 61 (printed 4-76, 4-77, 3-7); sibling | 1: PCI memory (or the sequencer) to the FIFO and the FIFO to the SCSI side; 0: the SCSI side to the FIFO and the FIFO to PCI memory; changes only with all enables clear |
| 1 | `fifoflush` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 145, 146, 61 (printed 4-76, 4-77, 3-7); sibling | flush: forces the remaining bytes of a bus-to-memory transfer out; no effect while FIFOEMP; reads 1 while a flush is pending; during sequencer writes it makes a partial quad word visible |
| 0 | `fiforeset` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 145, 146, 61 (printed 4-76, 4-77, 3-7); sibling | forces the FIFO status to empty and loads the byte offset pointers from LHADDR bits 2:0; write it after loading LHADDR0 |

### Register `dfstatus`

Data FIFO status. Resets to 0x21: FIFOQWDEMP and FIFOEMP set. MREQPEND is a pending need, not a PCI request in flight.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `dfcacheth` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 147, 148, 61 (printed 4-78, 4-79, 3-7); sibling | enough space (memory to FIFO) or data (FIFO to memory) for one more cache-line transfer of the CACHESIZE size |
| 5 | `fifoqwdemp` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 147, 148, 61 (printed 4-78, 4-79, 3-7); sibling | the FIFO holds no complete 64-bit quad word; a partial word of one to seven bytes does not clear it; forced set by FIFORESET, CHIPRST and RST# |
| 4 | `mreqpend` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 147, 148, 61 (printed 4-78, 4-79, 3-7); sibling | the host block needs a PCI transfer; the bus request is still subject to other conditions |
| 3 | `hdone` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 147, 148, 61 (printed 4-78, 4-79, 3-7); sibling | the host count reached zero and the last host transfer finished, including bytes held in the host block |
| 2 | `dfthrsh` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 147, 148, 61 (printed 4-78, 4-79, 3-7); sibling | the stored quad word count equals the level selected by DSPCISTATUS bits 7:6; FIFO status only, needs neither PCI decode and mastering nor HDMAEN |
| 1 | `fifofull` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 147, 148, 61 (printed 4-78, 4-79, 3-7); sibling | every byte location holds data; forced clear by FIFORESET, CHIPRST and RST# |
| 0 | `fifoemp` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 147, 148, 61 (printed 4-78, 4-79, 3-7); sibling | no data bytes are stored; forced set by FIFORESET, CHIPRST and RST# |

### Register `dfwaddr`

Data FIFO write address: the write pointer, in 64-bit quad word units; increments on the high byte of a quad word written through DFDAT or moved by the data path. Bit 7 reads the cache threshold look-ahead status.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `cachethla` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 157, 63 (printed 4-88, 3-9); sibling | cache threshold look-ahead status (read only): data or space for the cache size plus 16 bytes |
| 5:0 | `dfwaddr` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 157, 63 (printed 4-88, 3-9); sibling | write pointer; bit 5 is the roll-over bit used to tell full from empty |

### Register `rsvd_96`

Reserved address: reads zero after RST# or CHIPRST, otherwise the previous read value of the internal bus.

### Register `dfraddr`

Data FIFO read address: the read pointer, in quad word units; increments on the high byte of a quad word read through DFDAT or moved by the data path. Bit 7 reads the stored-data-high status.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `dfsdh` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 159, 63 (printed 4-90, 3-9); sibling | stored data high (read only): the stored level is full less 16 bytes |
| 5:0 | `dfraddr` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 159, 63 (printed 4-90, 3-9); sibling | read pointer; bit 5 is the roll-over bit |

### Register `rsvd_98`

Reserved address: reads zero after RST# or CHIPRST, otherwise the previous read value. The book's register table prints the queue-in FIFO here; its description and bit summary place QINFIFO at 0x9b.

### Register `dfdat`

Data FIFO port, one byte per access: a write stores one byte at the write address and a read takes one from the read address. Load the host address and write FIFORESET first. The value after reset is unknown (init xx).

### Register `scbcnt`

SCB byte counter. With SCBAUTO clear the window offset selects the byte and the counter is unused. With SCBAUTO set the counter replaces the window offset, advances once per completed byte access and wraps within the 32-byte page. Reset is zero.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `scbauto` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 153, 154, 63 (printed 4-84, 4-85, 3-9); sibling | the counter supplies the SCB window offset; PCI writes may then be four bytes wide |
| 4:0 | `scbcnt` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 153, 154, 63 (printed 4-84, 4-85, 3-9); sibling | byte offset within the 32-byte page; bits 4:2 pick the double word and bits 1:0 the byte |

### Register `qinfifo`

Queue-in FIFO: the host writes the SCB IDs of new commands and the sequencer removes them. 16 entries with internal SCB RAM and 255 with external SRAM (RAMPSM); a write when full and a read when empty are ignored. With RAMPSM clear bits 7:4 read zero. The table prints the address as 0x98 in one place and 0x9b in another; the descriptions and the bit summary use 0x9b, as does the public Linux register file. The table gives reset 00 where the bit definitions give x.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `qin` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 155, 63, 69 (printed 4-86, 3-9, 3-15); sibling | SCB ID; valid only while QINCNT is nonzero |

### Register `qincnt`

Queue-in count: the entries in QINFIFO (range 1 to 255; zero is empty). With RAMPSM clear, bits 7:5 only show roll-over of bits 4:0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `qincnt` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 156, 63 (printed 4-87, 3-9); sibling | entries in the queue-in FIFO |

### Register `qoutfifo`

Queue-out FIFO, the host read side: the sequencer writes the SCB ID of each completed command and the host reads and removes it, without pausing the sequencer. 16 entries with internal SCB RAM and 255 with external SRAM; a write when full and a read when empty are ignored. With RAMPSM clear bits 7:4 read zero. The register table prints the address as 0x9c in one place, which is QINCNT's; the description, the SCB table and the bit summary use 0x9d, as does the public Linux register file.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `qout` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 149, 61, 63 (printed 4-80, 3-7, 3-9); sibling | SCB ID; valid only while QOUTCNT is nonzero |

### Register `qoutcnt`

Queue-out count: the entries in QOUTFIFO (range 1 to 255; zero is empty), readable without pausing the sequencer. With RAMPSM clear, bits 7:5 only show roll-over of bits 4:0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `qoutcnt` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 150, 61 (printed 4-81, 3-7); sibling | entries in the queue-out FIFO |

### Register `sfunct`

Special function: selects blocks for test. Bits 7:5 only have meaning with a bit in 4:0 set, and may be used as software flags when 4:0 are zero. Cleared by reset.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:5 | `sfunct` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 151, 61 (printed 4-82, 3-7); sibling | special function select or software flags |
| 4 | `testram` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 151, 61 (printed 4-82, 3-7); sibling | stress test of the sequencer RAM |
| 3 | `testhost` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 151, 61 (printed 4-82, 3-7); sibling | selects the host block for test |
| 2 | `testseq` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 151, 61 (printed 4-82, 3-7); sibling | selects the sequencer block for test |
| 1 | `testfifo` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 151, 61 (printed 4-82, 3-7); sibling | selects the data FIFO block for test |
| 0 | `testscsi` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 151, 61 (printed 4-82, 3-7); sibling | selects the SCSI block for test |

### Register `scb`

SCB window: 32 byte positions of the page that SCBPTR selects, at 0xa0 to 0xbf. Sequencer accesses are byte wide. Host reads are byte wide. Host writes are byte wide in either SCBAUTO mode, and a full four-byte write is accepted only with SCBAUTO set, filling four successive positions. Host access needs a paused sequencer or the automatic access pause. Internally 16 pages exist, with external SRAM up to 256. Byte odd parity is kept and checked with DSCOMMAND MPARCKEN (and DEVCONFIG EXTSCBPEN for external SRAM). The contents are driver and firmware convention.

Array of 32 registers, stride 1.

### Register `hhaddr`

High host address, four bytes at 0x88 to 0x8b when DSLATTIME HADDLDSEL is 1, least significant byte first. The high 32 bits of a 64-bit address; a 32-bit page register. When nonzero and DEVCONFIG DACEN is set the chip issues dual address cycles; when zero it issues single address cycles. With DACEN clear it is general-purpose storage. Cleared by CHIPRST and RST#.

Array of 4 registers, stride 1.

### Register `vendorid`

PCI vendor ID: 0x9004, the compressed characters A D P. Read at any time in configuration space.

### Register `deviceid`

PCI device ID. The AIC-7870 book gives 0x7078 and says the high byte may be changed by a metal change or loaded after reset from the IDDAT pin. The public Linux driver and the shipped IRIX driver bind the AIC-7880 to 0x8078, which is recorded here.

### Register `command`

PCI command. A write of zero logically disconnects the chip from PCI transactions other than configuration accesses. Bits 9, 7, 5 and 3 read zero: the chip supports no fast back-to-back master cycles, wait control, VGA snooping or special cycles. Every writable bit is inactive after RST#. DSCOMMAND bits 0 to 3 are read-only copies of the writable bits MASTEREN, MWRICEN, PERRESPEN and SERRESPEN (COMMAND bits 2, 4, 6 and 8).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 9 | `mfbtben` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 109, 110, 62 (printed 4-40, 4-41, 3-8); sibling | master fast back-to-back enable; always reads zero, not supported |
| 8 | `serrespen` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 109, 110, 62 (printed 4-40, 4-41, 3-8); sibling | SERR# on address parity errors, with PERRESPEN also set; the chip never asserts SERR# as a master |
| 7 | `waitctlen` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 109, 110, 62 (printed 4-40, 4-41, 3-8); sibling | wait control enable; always reads zero, not supported |
| 6 | `perrespen` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 109, 110, 62 (printed 4-40, 4-41, 3-8); sibling | parity error response: PERR# on data parity errors; also needed for DPE or DPR to raise an interrupt |
| 5 | `vsnoopen` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 109, 110, 62 (printed 4-40, 4-41, 3-8); sibling | VGA snoop enable; always reads zero, not supported |
| 4 | `mwricen` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 109, 110, 62 (printed 4-40, 4-41, 3-8); sibling | lets the master issue Memory Write and Invalidate, under the cache line conditions |
| 3 | `spcycen` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 109, 110, 62 (printed 4-40, 4-41, 3-8); sibling | special cycle enable; always reads zero, not supported |
| 2 | `masteren` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 109, 110, 62 (printed 4-40, 4-41, 3-8); sibling | bus master enable |
| 1 | `mspaceen` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 109, 110, 62 (printed 4-40, 4-41, 3-8); sibling | memory space enable: the device registers and the external ROM respond through the BASEADR1 and EXROMCTL mappings |
| 0 | `ispaceen` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 109, 110, 62 (printed 4-40, 4-41, 3-8); sibling | I/O space enable: the device registers respond through the BASEADR0 I/O mapping |

### Register `status`

PCI status. The book numbers these bits 31 to 16 of the doubleword at 0x04; the numbers here are within the halfword at 0x06. A write of one to a status bit clears it, and RST# clears them all. DSEL timing is fixed at medium. The book's register table gives the low byte reset as 00 while its bit list gives TFBTBC (bit 7 here) as 1, so the reset value is 0x0200 or 0x0280 and is not recorded.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `dpe` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 111, 112, 62 (printed 4-42, 4-43, 3-8); sibling | detected parity error |
| 14 | `sse` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 111, 112, 62 (printed 4-42, 4-43, 3-8); sibling | signaled system error |
| 13 | `rma` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 111, 112, 62 (printed 4-42, 4-43, 3-8); sibling | received master abort; the chip does not retry |
| 12 | `rta` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 111, 112, 62 (printed 4-42, 4-43, 3-8); sibling | received target abort; the chip does not retry |
| 11 | `sta` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 111, 112, 62 (printed 4-42, 4-43, 3-8); sibling | signaled target abort: bad data width, BASEADR1 equal to EXROMCTL with EXROMEN set, access during SEEMS, access with POWRDN set, or an address parity error |
| 10:9 | `dst` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 111, 112, 62 (printed 4-42, 4-43, 3-8); sibling | DEVSEL# timing; fixed value 1, medium; read only |
| 8 | `dpr` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 111, 112, 62 (printed 4-42, 4-43, 3-8); sibling | data parity reported: the master saw or asserted PERR# with PERRESPEN set |
| 7 | `tfbtbc` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 111, 112, 62 (printed 4-42, 4-43, 3-8); sibling | target fast back-to-back capable; read only |

### Register `devrevid`

Device revision ID. The AIC-7870 book gives 0x01 and says revision changes are metal only. A public console capture of an O2 shows an AIC-7880 revision 0x00, so no value is recorded.

### Register `proginfc`

Programming interface: 0x00, not VGA compatible.

### Register `subclass`

Sub class: 0x00, SCSI bus controller.

### Register `baseclass`

Base class: 0x01, mass storage controller.

### Register `cachesize`

Cache line size in doublewords. 0 disables the cache-line commands. Valid sizes are 4, 8, 16 and 32 doublewords; other values default to the next lower valid size. Bits 1:0 read zero. Reset clears it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5:0 | `cdwdsize` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 115, 116, 62 (printed 4-46, 4-47, 3-8); sibling | cache double word size, bits 5:2 writable |

### Register `lattime`

Master latency timer in PCI clocks, in steps of four: bits 1:0 read zero. Reset clears it. Bits 7:2 are shown read-only in DSLATTIME.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `latt` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 117, 62 (printed 4-48, 3-8); sibling | latency timer, bits 7:2 writable |

### Register `hdrtype`

Header type: 0x00, a single-function type 0 header.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `mfdev` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 118, 62 (printed 4-49, 3-8); sibling | multifunction device; always zero |
| 6:0 | `htype` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 118, 62 (printed 4-49, 3-8); sibling | header type; always zero |

### Register `baseadr0`

Base address 0: where the device registers appear in I/O space, on 256-byte boundaries. Bits 7:2 always read zero and bit 1 is reserved. Resets to 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:8 | `ibmadr` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 119, 62 (printed 4-50, 3-8); sibling | I/O base map address bits 31:8, read/write |
| 0 | `ispaceind` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 119, 62 (printed 4-50, 3-8); sibling | I/O space indicator; always one |

### Register `baseadr1`

Base address 1: where the device registers appear in memory space, on 4096-byte boundaries within the low 32 bits. Bits 11:0 always read zero (the book names bits 11:4 MEMADR[07:00]). Resets to zero. An access when it equals EXROMCTL with EXROMEN set gets a target abort. Software must not use instructions that move data across 32-bit boundaries.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:12 | `mbmadr` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 120, 62 (printed 4-51, 3-8); sibling | memory base map address bits 31:12, read/write (the book names them MEMADR[27:08]) |
| 3 | `prefetch` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 120, 62 (printed 4-51, 3-8); sibling | prefetchable; always zero |
| 2:1 | `mspactyp` | inferred | anywhere32=0, below1m=1, anywhere64=2 | Adaptec AIC-7870 Data Book, PDF pp. 120, 62 (printed 4-51, 3-8); sibling | memory space access type; always zero: locate anywhere in 32-bit space |
| 0 | `mspaceind` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 120, 62 (printed 4-51, 3-8); sibling | memory space indicator; always zero |

### Register `exromctl`

External ROM control: the expansion ROM base, up to 64 KiB, and its enable. Bits 15:11 always read zero, fixing the ROM at 64 KiB. Resets to zero. The description prints the writable bits as 31-15 and the always-zero bits as 14-11 while the bit diagram shows 31-16 and 15-11, which is recorded here.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `mbaxrom` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 121, 122, 62 (printed 4-52, 4-53, 3-8); sibling | mapped base address of the external ROM bits 20:5, read/write on 64 KiB steps |
| 0 | `exromen` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 121, 122, 62 (printed 4-52, 4-53, 3-8); sibling | external ROM enable; needs COMMAND MSPACEEN; clear MSPACEEN while writing it |

### Register `intlinsel`

Interrupt line select: the system interrupt number the driver is told the IRQA# pin uses. Reset clears it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `intls` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 123, 62 (printed 4-54, 3-8); sibling | 0 to 15: interrupt numbers of a dual 8259 setup; 255: no connection or unknown |

### Register `intpinsel`

Interrupt pin select: 1, the chip uses IRQA#.

### Register `mingnt`

Minimum grant, in 0.25 microsecond units: 8.

### Register `maxlat`

Maximum latency, in 0.25 microsecond units: 8. The summary diagram (PDF 67) prints bit 27 as one, the description diagram (PDF 126) as zero, which would read 0; the table and the description text say 8.

### Register `devconfig`

Device configuration: mode selection. Reset to zero by RST# only; CHIPRST leaves it alone. Bit 7 is a read/write bit with no assigned function in the book; the public Linux driver names it SCBRAMSEL (it writes it on non-Ultra2 chips), and the public register layout reads this offset as a 32-bit word. The book numbers 0x41 DEVSTATUS in the same doubleword.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `deconfig7` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 127, 128, 62 (printed 4-58, 4-59, 3-8); sibling | read/write bit with no assigned function in the book (named DECONFIG there; SCBRAMSEL in the Linux driver) |
| 6 | `mrdcen` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 127, 128, 62 (printed 4-58, 4-59, 3-8); sibling | enables the master to issue Memory Read commands; clear converts them to Memory Read Line |
| 5 | `extscbtime` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 127, 128, 62 (printed 4-58, 4-59, 3-8); sibling | double (2x) external SCB cycle time for external SRAM |
| 4 | `extscbpen` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 127, 128, 62 (printed 4-58, 4-59, 3-8); sibling | check odd byte parity on external SCB reads, with RAMPSM set and a 9-bit SRAM; do not set with 8-bit SRAM; cleared by RST# |
| 3 | `berren` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 127, 128, 62 (printed 4-58, 4-59, 3-8); sibling | forces even parity generation to test the parity logic in the data path |
| 2 | `dacen` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 127, 128, 62 (printed 4-58, 4-59, 3-8); sibling | lets the master issue dual address cycles using HHADDR; with HHADDR zero only single address cycles are used |
| 1 | `stpwlevel` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 127, 128, 62 (printed 4-58, 4-59, 3-8); sibling | level of STPWCTL when active: clear is high, set is low; not affected by CHIPRST |
| 0 | `difactnegen` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 127, 128, 62 (printed 4-58, 4-59, 3-8); sibling | differential active negation enable: lets the SCSI interface drive external differential parts directly |

### Register `devstatus`

Device status, the second byte of the doubleword at 0x40: the book numbers its bits 10 to 8. The values depend on the board (the RAMPS#, EXTARBACK# and PCI voltage pins at reset), so no reset value is recorded. The book says bits 7:3 read zero; the public Linux driver names bit 4 (configuration bit 12) REXTVALID, read on Ultra parts to check the external precision resistor, so the AIC-7880 may keep a bit there.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2 | `mportmode` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 129, 62 (printed 4-60, 3-8); sibling | memory port mode: 1 single-user (EXTARBACK# asserted at reset), 0 multi-user (book bit 10) |
| 1 | `rampsm` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 129, 62 (printed 4-60, 3-8); sibling | RAM present mode: 1 external SRAM holds the SCBs (RAMPS# asserted at reset), 0 the 16 internal pages (book bit 9) |
| 0 | `volsense` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 129, 62 (printed 4-60, 3-8); sibling | PCI voltage: 0 for 3.3 V, 1 for 5 V (book bit 8) |

### Register `scsisigo`

SCSI control signal write, the write side of offset 0x03. Only the signals appropriate to the current mode (initiator, target or SCAM) reach the bus. The three upper bits are the phase expected on the next REQ in initiator mode. Every bit is cleared by chip reset, SCSI bus reset and bus free.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `cdo` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 78, 58, 64 (printed 4-9, 3-4, 3-10); sibling | target mode: drives CD#; initiator mode: the CD# level expected on the next REQ#; SCAM mode: drives CD# |
| 6 | `ioo` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 78, 58, 64 (printed 4-9, 3-4, 3-10); sibling | target mode: drives I/O#; initiator mode: the I/O# level expected on the next REQ#; SCAM mode: drives I/O# |
| 5 | `msgo` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 78, 58, 64 (printed 4-9, 3-4, 3-10); sibling | target mode: drives MSG#; initiator mode: the MSG# level expected on the next REQ#; SCAM mode: drives MSG# |
| 4 | `atno` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 78, 58, 64 (printed 4-9, 3-4, 3-10); sibling | initiator mode: writing 1 asserts ATN#, writing 0 has no effect; cleared by CLRATNO in CLRSINT1; unused in target mode |
| 3 | `selo` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 78, 58, 64 (printed 4-9, 3-4, 3-10); sibling | writing 1 asserts SEL#; also negates it; drives SEL# in SCAM mode |
| 2 | `bsyo` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 78, 58, 64 (printed 4-9, 3-4, 3-10); sibling | writing 1 asserts BSY#; also negates it; with DIAGLEDEN clear it lights the LED output |
| 1 | `reqo` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 78, 58, 64 (printed 4-9, 3-4, 3-10); sibling | target mode: drives REQ#; no effect in initiator mode; SCAM mode: drives REQ# |
| 0 | `acko` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 78, 58, 64 (printed 4-9, 3-4, 3-10); sibling | initiator mode: drives ACK#; no effect in target mode |

### Register `clrsint0`

Clear SCSI interrupt 0, the write side of offset 0x0b. A one written to a bit clears the matching SSTAT0 interrupt bit; a zero has no effect.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `clrseldo` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 83, 58 (printed 4-14, 3-4); sibling | clears SELDO |
| 5 | `clrseldi` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 83, 58 (printed 4-14, 3-4); sibling | clears SELDI |
| 4 | `clrselingo` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 83, 58 (printed 4-14, 3-4); sibling | clears SELINGO |
| 3 | `clrswrap` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 83, 58 (printed 4-14, 3-4); sibling | clears SWRAP |
| 1 | `clrspiordy` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 83, 58 (printed 4-14, 3-4); sibling | clears SPIORDY |

### Register `clrsint1`

Clear SCSI interrupt 1, the write side of offset 0x0c. A one written to a bit clears the matching SSTAT1 interrupt bit; a zero has no effect.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `clrseltimo` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 85, 58 (printed 4-16, 3-4); sibling | clears SELTO |
| 6 | `clratno` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 85, 58 (printed 4-16, 3-4); sibling | initiator mode: clears the ATN# that software or an automatic mode set; target mode: clears ATNTARG |
| 5 | `clrscsirsti` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 85, 58 (printed 4-16, 3-4); sibling | clears SCSIRSTI |
| 3 | `clrbusfree` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 85, 58 (printed 4-16, 3-4); sibling | clears BUSFREE |
| 2 | `clrscsiperr` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 85, 58 (printed 4-16, 3-4); sibling | clears SCSIPERR |
| 1 | `clrphasechg` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 85, 58 (printed 4-16, 3-4); sibling | clears PHASECHG |
| 0 | `clrreqinit` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 85, 58 (printed 4-16, 3-4); sibling | clears REQINIT |

### Register `none`

No destination, the write side of offset 0x6a: a write changes no location and the byte is discarded.

### Register `dindir`

Destination index indirect: a write goes to the address in DINDEX, then DINDEX increments. Usable only by the sequencer, not by the host.

### Register `clrint`

Clear interrupt, the write side of offset 0x92. A one written to a bit clears the matching INTSTAT cause; the bits self-clear and read zero, and the sequencer cannot write this register. Reset forces every clear bit active.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `clrparerr` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 143, 61 (printed 4-74, 3-7); sibling | clears SQPARERR, MPARERR and DPARERR and the latched interrupts of the PCISTATUS bits; the PCI status bits stay set |
| 3 | `clrbrkadrint` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 143, 61 (printed 4-74, 3-7); sibling | clears BRKADRINT; a cause from a breakpoint or sequencer error must be cleared at its source first; ILLOPCODE clears only through CHIPRST or RST# |
| 2 | `clrscsiint` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 143, 61 (printed 4-74, 3-7); sibling | clears SCSIINT |
| 1 | `clrcmdint` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 143, 61 (printed 4-74, 3-7); sibling | clears CMDCMPLT |
| 0 | `clrseqint` | inferred |  | Adaptec AIC-7870 Data Book, PDF pp. 143, 61 (printed 4-74, 3-7); sibling | clears SEQINT |

## Words

| Word | Width | Grade | Source |
|---|---|---|---|
| `SEQ_ALU_INSTRUCTION` | 32 | inferred | Linux drivers/scsi/aic7xxx (Library checkout db2ddb87143519e20a95aa36c60b36107b736a58), the sequencer download code; the opcode map from the same driver tree's assembler opcode table; instruction RAM 512 words of 29 bits, Adaptec AIC-7870 Data Book PDF p. 4 (printed 1-5); sibling |
| `SEQ_BRANCH_INSTRUCTION` | 32 | inferred | Linux drivers/scsi/aic7xxx (Library checkout db2ddb87143519e20a95aa36c60b36107b736a58), the sequencer download code; the opcode map from the same driver tree's assembler opcode table; instruction RAM 512 words of 29 bits, Adaptec AIC-7870 Data Book PDF p. 4 (printed 1-5); sibling |

### Word `SEQ_ALU_INSTRUCTION`

One sequencer instruction word in the layout the public driver downloads to the pre-Ultra2 parts: 29 bits used, written to SEQRAM as four bytes, least significant first. The ALU and shift forms (opcodes 0 to 7). Bits 31:29 are not used. The public Linux download code rewrites BMOV (6) to AND with 0xff on chips without a command channel, which the AIC-7880 feature set lacks, and rejects MVI16 (7), so neither is downloaded for this chip.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 28:25 | `opcode` | inferred | or=0, and=1, xor=2, add=3, adc=4, rol=5, bmov=6, mvi16=7 | Linux drivers/scsi/aic7xxx (Library checkout db2ddb87143519e20a95aa36c60b36107b736a58), the sequencer download code; the opcode map from the same driver tree's assembler opcode table; instruction RAM 512 words of 29 bits, Adaptec AIC-7870 Data Book PDF p. 4 (printed 1-5); sibling | operation |
| 24 | `ret` | inferred |  | Linux drivers/scsi/aic7xxx (Library checkout db2ddb87143519e20a95aa36c60b36107b736a58), the sequencer download code; the opcode map from the same driver tree's assembler opcode table; instruction RAM 512 words of 29 bits, Adaptec AIC-7870 Data Book PDF p. 4 (printed 1-5); sibling | return after the operation |
| 23:16 | `destination` | inferred |  | Linux drivers/scsi/aic7xxx (Library checkout db2ddb87143519e20a95aa36c60b36107b736a58), the sequencer download code; the opcode map from the same driver tree's assembler opcode table; instruction RAM 512 words of 29 bits, Adaptec AIC-7870 Data Book PDF p. 4 (printed 1-5); sibling | destination register address |
| 15:8 | `source` | inferred |  | Linux drivers/scsi/aic7xxx (Library checkout db2ddb87143519e20a95aa36c60b36107b736a58), the sequencer download code; the opcode map from the same driver tree's assembler opcode table; instruction RAM 512 words of 29 bits, Adaptec AIC-7870 Data Book PDF p. 4 (printed 1-5); sibling | source register address |
| 7:0 | `immediate` | inferred |  | Linux drivers/scsi/aic7xxx (Library checkout db2ddb87143519e20a95aa36c60b36107b736a58), the sequencer download code; the opcode map from the same driver tree's assembler opcode table; instruction RAM 512 words of 29 bits, Adaptec AIC-7870 Data Book PDF p. 4 (printed 1-5); sibling | immediate operand; for the shift and rotate form the shift control; for BMOV the byte count |

### Word `SEQ_BRANCH_INSTRUCTION`

One sequencer instruction word of the branch forms (opcodes 8 to 15), in the pre-Ultra2 download layout: the branch address takes the destination field's bits, nine bits for 512 words. Bits 31:29 are not used.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 28:25 | `opcode` | inferred | jmp=8, jc=9, jnc=10, call=11, jne=12, jnz=13, je=14, jz=15 | Linux drivers/scsi/aic7xxx (Library checkout db2ddb87143519e20a95aa36c60b36107b736a58), the sequencer download code; the opcode map from the same driver tree's assembler opcode table; instruction RAM 512 words of 29 bits, Adaptec AIC-7870 Data Book PDF p. 4 (printed 1-5); sibling | branch kind |
| 24:16 | `address` | inferred |  | Linux drivers/scsi/aic7xxx (Library checkout db2ddb87143519e20a95aa36c60b36107b736a58), the sequencer download code; the opcode map from the same driver tree's assembler opcode table; instruction RAM 512 words of 29 bits, Adaptec AIC-7870 Data Book PDF p. 4 (printed 1-5); sibling | branch target word address |
| 15:8 | `source` | inferred |  | Linux drivers/scsi/aic7xxx (Library checkout db2ddb87143519e20a95aa36c60b36107b736a58), the sequencer download code; the opcode map from the same driver tree's assembler opcode table; instruction RAM 512 words of 29 bits, Adaptec AIC-7870 Data Book PDF p. 4 (printed 1-5); sibling | source register address |
| 7:0 | `immediate` | inferred |  | Linux drivers/scsi/aic7xxx (Library checkout db2ddb87143519e20a95aa36c60b36107b736a58), the sequencer download code; the opcode map from the same driver tree's assembler opcode table; instruction RAM 512 words of 29 bits, Adaptec AIC-7870 Data Book PDF p. 4 (printed 1-5); sibling | comparison value or test mask |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `PHASE_MASK` | 0xe0 | inferred | Adaptec AIC-7870 Data Book (sibling, applied to AIC-7880) | SCSISIGI and SCSISIGO bits CD, IO and MSG, which give the bus phase |
| `P_COMMAND` | 0x80 | inferred | Adaptec AIC-7870 Data Book (sibling, applied to AIC-7880) | command phase |
| `P_DATAIN` | 0x40 | inferred | Adaptec AIC-7870 Data Book (sibling, applied to AIC-7880) | data in phase |
| `P_DATAOUT` | 0x0 | inferred | Adaptec AIC-7870 Data Book (sibling, applied to AIC-7880) | data out phase in SCSISIGI or SCSISIGO bits 7:5 |
| `P_MESGIN` | 0xe0 | inferred | Adaptec AIC-7870 Data Book (sibling, applied to AIC-7880) | message in phase |
| `P_MESGOUT` | 0xa0 | inferred | Adaptec AIC-7870 Data Book (sibling, applied to AIC-7880) | message out phase |
| `P_STATUS` | 0xc0 | inferred | Adaptec AIC-7870 Data Book (sibling, applied to AIC-7880) | status phase |
| `STACK_SIZE` | 0x4 | inferred | Adaptec AIC-7870 Data Book (sibling, applied to AIC-7880) | return stack entries read through STACK; the Linux register file's constant of the same name; the book's byte table shows four entries |
