# Sequential-access SCSI targets: the command contract a tape driver needs

Also searched as: SCSI tape, SSC, sequential-access, `st`, `mt`, TEST UNIT READY, READ BLOCK LIMITS, filemark, BLANK CHECK, ARCHIVE Python.

Mode: **no-spec** for the Origin 200's drive: no SSC or SPC standard text and no drive data sheet is held. The contract below is what three
unrelated public drivers (OpenBSD `sys/scsi/st.c` with `scsi_tape.h` and `scsi_all.h`; NetBSD `sys/dev/scsipi/st.c`; Linux
`drivers/scsi/st.c` with `include/scsi/scsi_proto.h`) require of a target, so every fact in the command and mount sections is **established** (rated inferred for
the Origin 200's drive until a capture exists). The IRIX sections say what the IRIX 6.5.7 tape driver source states (established for that source). Which drive sits on the Origin 200 and what IRIX makes of its identity is on
[platforms/ip27/scsi-tape-identity.md](../../platforms/ip27/scsi-tape-identity.md). Disks and CD-ROMs are on [scsi-disks](../scsi-disks/README.md).

A tape is a sequential-access target: no block address to seek to. The medium has a current position; records are written and read in
order; filemarks separate data sets; the end of recorded data is distinct from the physical end of medium. Most of the command set exists
to manage that position.

## Identity a guest keys on

- Peripheral device type is the low five bits of INQUIRY byte 0. Sequential-access is `0x01` (`T_SEQUENTIAL` in OpenBSD, attributed there to
  SSC-3; `TYPE_TAPE` in Linux). Type 0 is a disk and 5 a CD-ROM; only type 1 makes a guest load its tape driver.
- INQUIRY carries an 8-byte vendor identification, a 16-byte product identification and a 4-byte product revision, space-padded ASCII.
  Removable-medium is reported here too.
- READ BLOCK LIMITS and MODE SENSE tell the initiator the block geometry. A target that answers INQUIRY correctly but returns nonsense block
  limits or an empty mode parameter block is detected and then fails to mount.

## Commands

| Opcode | Command | What drivers use it for |
|---|---|---|
| `0x00` | TEST UNIT READY | Readiness before and during use; media-present and not-ready are reported here. |
| `0x01` | REWIND | Return to beginning of tape; on close-with-rewind and `mt rewind`. |
| `0x03` | REQUEST SENSE | Read sense after any check condition; filemark, end-of-data, end-of-medium and errors come back through the sense key and information field. |
| `0x05` | READ BLOCK LIMITS | Minimum and maximum block length; OpenBSD runs it at mount and stores the limits. |
| `0x08` | READ(6) | One or more records, or a byte count, fixed or variable per the fixed bit. |
| `0x0a` | WRITE(6) | Write records, fixed or variable. |
| `0x10` | WRITE FILEMARKS | Write one or more filemarks. |
| `0x11` | SPACE | Move over records, filemarks, or to end of data, by a signed count. |
| `0x12` | INQUIRY | Device type, vendor, product, revision, removable bit. |
| `0x15` | MODE SELECT | Switch fixed and variable and set block size and density. |
| `0x19` | ERASE | Erase from the current position. |
| `0x1a` | MODE SENSE | Mode parameter header and block descriptor (density code, block length, write-protect and buffered-mode bits), and mode pages. |
| `0x1b` | LOAD/UNLOAD | Byte 4 bit 0 selects load (`1`) or unload (`0`); bit 1 (`0x02`) is retension, which OpenBSD issues for `mt retension`. |
| `0x1e` | PREVENT/ALLOW MEDIUM REMOVAL | Lock and unlock the door around a session. |
| `0x2b` | LOCATE | Position to a logical object counted from beginning of tape; Linux issues it (as `SEEK_10`) for `mt seek` and NetBSD for its locate ioctls. |
| `0x34` | READ POSITION | Current logical position; Linux and NetBSD use it, OpenBSD does not. |

Rating for the table: established (the three drivers), read in each driver's tree.

### Which opcodes IRIX issues

IRIX's `mt` does not build commands; it makes tape ioctls and the kernel tape driver issues every command. Read in the IRIX 6.5.7 tape driver
(its opcode list and each command builder). The 6.5.30 tape driver object (`tpsc.o`, IP35 kernel build set) was checked for the opcode it stores in each
command builder: every opcode in the table below appears, plus RESERVE (`0x16`) and RELEASE (`0x17`) builders that the 6.5.7 source does not have (see the last row).
**established** for 6.5.7, **established** for the guest.

| Opcode | IRIX issues it | When |
|---|---|---|
| `0x00` TEST UNIT READY | yes | Readiness checks on open and before motion. |
| `0x01` REWIND | yes | Rewind ioctl and close on a rewind device. |
| `0x03` REQUEST SENSE | not by the tape driver | The SCSI host-adapter layer fetches sense; the tape driver reads the returned sense. |
| `0x05` READ BLOCK LIMITS | yes | On each open; an error is ignored. |
| `0x08` / `0x0a` READ(6) / WRITE(6) | yes | Fixed or variable per the device minor number. |
| `0x0c` SEEK BLOCK | yes, SCSI-1 drives only | Seek ioctl when the drive's INQUIRY version is below 2 and the table entry has no fast-seek flag. |
| `0x10` WRITE FILEMARKS | yes | Weof ioctl, and one at close after writing. |
| `0x11` SPACE | yes | Records, filemarks, setmarks, and end of data, forward and back. |
| `0x12` INQUIRY | by the SCSI layer | Drive identification; the tape driver keeps the result. |
| `0x15` MODE SELECT | yes | On open (errors ignored), after load, and for block size, density, compression, audio and similar ioctls; PF bit set when the INQUIRY version is above 1; always a block descriptor of 8 bytes with buffered mode set. |
| `0x19` ERASE | yes | `mt erase`. |
| `0x1a` MODE SENSE | yes | On open, before the mode select, and on each state check; page 0 plus vendor and compression pages for drives whose table entry needs them. |
| `0x1b` LOAD/UNLOAD | yes | Load, unload, offline and retension (bit 1). |
| `0x1e` PREVENT/ALLOW MEDIUM REMOVAL | yes, only when the table entry has the prevent flag | Prevent on an exclusive open, allow on close. The ARCHIVE Python DDS-1 and DDS-2 entries carry the flag; the generic entry for an unrecognised drive does not, so IRIX never issues it to one. |
| `0x2b` LOCATE | yes, SCSI-2 and later | Seek and partition ioctls. |
| `0x34` READ POSITION | yes, SCSI-2 and later | Block-number queries for status and seek. |
| `0x4d` LOG SENSE | yes | A diagnostic ioctl only. |
| `0x02` REQUEST BLOCK ADDRESS | yes, SCSI-1 drives only | The block-number query where READ POSITION is not used. |
| `0x0e` vendor locate | yes, one vendor's drives only | Not a DAT. |
| LOG SELECT | no | Not built by the tape driver in either version. |
| `0x16` RESERVE, `0x17` RELEASE | not in 6.5.7; builders exist in the 6.5.30 driver object | The 6.5.7 source has a command-name table slot for each but no builder. The 6.5.30 object has a builder for each, reachable from its ioctl routine (disassembly of `tpsc.o`, established). Unknown: which ioctl or drive entry calls them; would be settled by tracing the callers of those builders in `tpsc.o` |

Short-form READ POSITION reply (Linux sets CDB byte 1 to 1 to ask for the drive's own block position unless the logical position is wanted, and NetBSD's header comment says the same for the low bit; IRIX sets byte 1 bit 0 only for
drives with a fast-seek capability or in audio mode, so a target must accept byte 1 = 1 as well as 0; Linux and NetBSD request 20 bytes, and IRIX's request length is its position buffer size, not checked; no reading of the three drivers or IRIX found a request for the 32-byte long form, which a standard would select with service action 6 in the low five bits of byte 1; that standard is not held, so that mapping is inferred): byte 0 bit 7 is beginning of partition, bit 6 end of partition, bit 2 block position unknown;
byte 1 is the partition number; bytes 4 to 7 are the first-block location, big-endian. IRIX reads those fields from the reply and sets its
at-beginning-of-tape and early-warning state from bits 7 and 6; Linux treats bit 7 with partition 0 as beginning of tape and bit 2 as an error; NetBSD
treats bit 2 as position unknown. Established (IRIX 6.5.7 source, Linux `st.c` `get_location`, NetBSD `st.c` `st_rdpos`).

READ POSITION and LOCATE depend on the version byte of INQUIRY, so a target that reports a SCSI-1 version is addressed with the older seek command instead. **established**
(6.5.7 source).

## Mount sequence (OpenBSD `st_mount_tape`)

In order: LOAD (a failure aborts the mount unless a quirk skips it), TEST UNIT READY, READ BLOCK LIMITS (stores minimum and maximum), MODE SENSE
page 0 whose block descriptor yields the density code, the current block size and, from the device-specific byte, the write-protect and
buffered-mode bits; an unconditional MODE SELECT (it re-reads the mode page, always sends a block descriptor and sets the buffered-mode bit;
a failure prints "cannot set selected mode" and aborts the mount); and PREVENT/ALLOW MEDIUM REMOVAL with errors ignored. A target that rejects
MODE SELECT does not mount, and one that rejects LOAD does not mount unless a quirk skips LOAD. **established** (verified in the OpenBSD tree; NetBSD and Linux orders differ in detail and are not
reproduced here).

## Fixed versus variable records

READ(6) and WRITE(6) carry a fixed bit. Set: the transfer length counts blocks of the length in the mode block descriptor. Clear: one
variable-length record of the byte count in the command is transferred, and a residual reports any length mismatch. Which one a guest uses is
the guest's choice: the fixed bit is set per command, and a fixed transfer counts blocks of the length the mode block descriptor reports.
IRIX's generic table entry for an unrecognised drive has no variable-length capability (drive identity page; established for the 6.5.7 table).
DDS drives are commonly variable-block by default; what the Origin 200's drive reports is **unknown** (see its page).

## Mode pages a guest may read

IRIX reads page 0 (the header and block descriptor) on open and, for drives whose table entry asks for them, vendor and compression pages (see the opcode table above). Which other pages the IRIX tools read or require (a target that answers a page the driver then needs, such as the medium partition page `0x11` for a drive with the partition capability) is not established here; it would be settled by reading the mode-sense call sites in the IRIX 6.5.7 tape driver source and `tpsc.o`, or by running `mt` and `oltape` against a target that refuses each page in turn. The generic entry the Origin 200's drive gets has no partition capability, so it needs no partition page.

## Boundary conditions and sense

Filemarks, end-of-data and end-of-medium are check conditions with specific sense, not errors. In fixed-format sense, byte 2 carries the
sense key in the low four bits and three flags in the high bits: `0x80` filemark, `0x40` end-of-medium, `0x20` incorrect-length indicator
(`SSD_FILEMARK`, `SSD_EOM`, `SSD_ILI` in OpenBSD). The information field (bytes 3 to 6, valid bit `0x80` in byte 0) carries the residue: blocks
not transferred in fixed mode, bytes in variable mode.

| Condition | Sense key | Flag | ASC / ASCQ |
|---|---|---|---|
| Filemark read or spaced over | NO SENSE (`0x0`) | filemark | `0x00` / `0x01` |
| End of data reached | BLANK CHECK (`0x8`) | none | `0x00` / `0x05` |
| Beginning of medium reached spacing backwards | BLANK CHECK (`0x8`) | none | `0x00` / `0x04` |
| Physical end of medium | MEDIUM ERROR (`0x3`) | end-of-medium | `0x00` / `0x02` |
| Record length differs from the request | NO SENSE (`0x0`) | incorrect length | `0x00` / `0x00` |

The early-warning and write-overflow forms are not rows here: early warning is NO SENSE with the end-of-medium flag, and a write that
could not complete is VOLUME OVERFLOW with the flag (see the paragraph below). Unknown: their ASC/ASCQ codes, which this page does not give; would be settled by the SSC sense code table or a capture.

The filemark, end-of-data and incorrect-length rows are what all three drivers key on. **established**. The other rows are where the
drivers diverge (reading of the drivers; only OpenBSD re-checked here):

- Beginning of medium: OpenBSD's sense interpreter recognises it only as BLANK CHECK `0x00`/`0x04` on a SPACE, and reads NO SENSE plus the
  end-of-medium flag as a pending end-of-medium that makes the next transfer return end-of-file. NetBSD has no beginning-of-medium case and
  treats an end-of-medium flag on a space as end-of-medium or an I/O error. Linux excludes backward spaces from its
  end-of-medium-is-acceptable rule when the flag is set and reads BLANK CHECK as end-of-data.
- End of medium: none of the three keys on the sense key and all key on the flag, but they differ on which key they then accept. Linux counts
  filemarks written at end of medium only under NO SENSE or RECOVERED ERROR and needs VOLUME OVERFLOW to size an undone variable-mode write.
  NetBSD, without early warning, turns any end-of-medium flag into an I/O error. OpenBSD accepts NO SENSE, RECOVERED ERROR, MEDIUM ERROR or VOLUME
  OVERFLOW. The three forms a target can report are early warning with the data written (NO SENSE plus the flag), a write that could not
  complete (VOLUME OVERFLOW plus the flag), and a read or space past the end (MEDIUM ERROR plus the flag).

### What IRIX accepts

Read in the IRIX 6.5.7 tape driver's sense interpreter; the 6.5.30 interpreter was not compared (see below the table). **established** for 6.5.7.
IRIX keys on the sense key first, then on the filemark, end-of-medium and incorrect-length flags and the residue; a check condition is an error only
when the residue cannot be handed back as a short transfer.

| Condition | Target reports | IRIX does |
|---|---|---|
| Filemark | NO SENSE plus the filemark flag, residue valid | Remembers it was at a filemark and returns the residue as a short count (zero bytes for a read that hit it); not an error. |
| End of data on a read or forward space | BLANK CHECK, no filemark flag (the additional sense code is not tested in this path) | Remembers end of data. A read with a residue smaller than the request returns short; a residue equal to or above the request is an out-of-space error. No residue is not an error, and the error comes on the next command. A space-to-end-of-data that ends here is a success. |
| Beginning of medium spacing backwards | BLANK CHECK on a backward command | Treated as beginning of tape; the direction, not ASCQ `0x04`, decides. |
| Early warning | NO SENSE plus the end-of-medium flag | Remembers early warning, not physical end. A write with a residue below the request length returns short; a residue equal to the request is an out-of-space error; no residue means the write took and the error is deferred. For a read the residue may equal the request. |
| End of medium on a write that could not complete | VOLUME OVERFLOW plus the end-of-medium flag | Remembers early warning. A write residue up to the request length is returned as a short write; no residue with a deferred report is an out-of-space error. For ordinary drive types (the older QIC, 8 mm and similar) it also marks physical end of medium; for DAT it is early warning only. |
| MEDIUM ERROR with end-of-medium and ASC/ASCQ `0x00`/`0x02` | MEDIUM ERROR plus the end-of-medium flag, ASC/ASCQ `0x00`/`0x02` | Accepted as end of medium only for a listed set of DLT, STK, NTP and similar drives; for any other type, including DDS, it is an unrecoverable media error and an I/O error. |
| Incorrect length, valid residue | NO SENSE plus the ILI flag | Negative residue (record longer than the request) is an error, `ENOMEM`; positive residue is a short read. |
| NO SENSE with none of the flags | | Reports "check condition with unknown cause" and carries on. |

For a DDS drive, then, IRIX's accepted forms are NO SENSE plus the filemark, end-of-medium or ILI flag, and BLANK CHECK (ASC/ASCQ `0x00`/`0x05`, which the other drivers also expect)
for end of data, with a valid information field. IRIX treats MEDIUM ERROR with the end-of-medium flag as an unrecoverable media error for a DDS drive, not as physical end of tape.
The Origin 200's recorded drive, `Python 02779-XXX`, matches no table entry and so takes the generic entry ([drive identity page](../../platforms/ip27/scsi-tape-identity.md)); an
unrecognised drive takes the same sense paths as the DDS entries, except where the paragraphs above name a per-entry flag. What the real drive reports for these conditions is unknown. Unknown: whether the 6.5.30 sense interpreter (`ctchkerr` in `tpsc.o`) matches 6.5.7 line by line; it would be
settled by tracing its sense-key and flag branches against the table above.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | Not applicable: a SCSI tape target has no host-visible registers; the command set is in [Commands](#commands) |
| reset values | Unknown: the default block size, density code and mode parameters the Origin 200 drive reports after a reset, and the block limits it reports through READ BLOCK LIMITS; would be settled by a capture of READ BLOCK LIMITS and MODE SENSE against the drive, or its manual |
| bring-up sequence | [Mount sequence](#mount-sequence-openbsd-st_mount_tape) |
| interrupts | Not applicable: a SCSI target signals completion on the bus, and the interrupt belongs to the host adapter |
| DMA and descriptor formats | Not applicable: the drive has no host-memory DMA; the host adapter's DMA is on its own page, the [ISP1040 page](../isp1040/README.md) for the QLogic controllers of the Origin 200 and the BaseIO |
| byte order | Not applicable: the command fields are bytes and big-endian multi-byte counts as the SCSI standards print them |
| error behaviour | [Boundary conditions and sense](#boundary-conditions-and-sense); IRIX's handling is in [What IRIX accepts](#what-irix-accepts) |
| timing and ordering | Order: [Mount sequence](#mount-sequence-openbsd-st_mount_tape). Unknown: how long LOAD, REWIND, LOCATE, SPACE and ERASE take on the Origin 200 drive, and whether a buffered-mode write is reported complete before it reaches the medium; would be settled by timing a capture from the drive, or its manual |
| revision differences | Unknown: the DDS generation of the Origin 200 drive, see [the drive identity page](../../platforms/ip27/scsi-tape-identity.md); would be settled by the drive's own manual or an INQUIRY capture of it |
| software expectations | [Identity a guest keys on](#identity-a-guest-keys-on), [Commands](#commands) and [Which opcodes IRIX issues](#which-opcodes-irix-issues) |
| pixel formats and arithmetic | Not applicable: a tape drive carries no pixel data |
| algorithms | [Fixed versus variable records](#fixed-versus-variable-records) |
| errata and driver workarounds | [Boundary conditions and sense](#boundary-conditions-and-sense): the three drivers differ on beginning and end of medium |
| board wiring | Not applicable: this page covers target behaviour; the Origin 200 drive's SCSI channel is on the [drive identity page](../../platforms/ip27/scsi-tape-identity.md#where-the-drive-sits-on-the-origin-200), and the Origin 2000 and Onyx2 board's controllers are on the [BaseIO page](../baseio/README.md#chips-on-the-board) |

Checklist: complete

## Cold read

Last read at 31e299e75343 on 2026-12-24: 10 gaps fixed, 5 hardware-only, 8 model approximations listed below. Partial: whether the 32-byte READ POSITION long form uses service action 6; the Library search found no SSC text and returned degraded results.

- Reset: the model resets to variable mode, block size 0 and density 0; the drive's reset values are unknown.
- Version and revision: the model reports INQUIRY version 2 and by default a revision from the QEMU hardware version; the drive's version and revision are unknown.
- Variable mode: the model starts variable, which the drive identity page says IRIX's generic entry does not support.
- Mode pages: the model answers pages 0x00, 0x01, 0x0f, 0x10, 0x11 and 0x3f and refuses others; the drive's pages and the pages IRIX reads are unknown.
- Block limits: the model reports minimum 1, maximum 0xffffff and granularity 0; the drive's limits are unknown.
- End of medium: the model never sets the end-of-medium flag or VOLUME OVERFLOW; the drive's early-warning and overflow forms are unknown.
- Beginning of medium: the model reports BLANK CHECK 00/04 on a backward space (the OpenBSD form); the drive's form is unknown.
- Timing: motion completes at once and no buffered-write delay is modelled; the drive's timing is unknown.
