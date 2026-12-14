# Sequential-access SCSI targets: the command contract a tape driver needs

Also searched as: SCSI tape, SSC, sequential-access, `st`, `mt`, TEST UNIT READY, READ BLOCK LIMITS, filemark, BLANK CHECK, ARCHIVE Python.

Mode: **no-spec** for the Origin 200's drive: no SSC or SPC standard text and no drive data sheet is held. The contract below is what three
unrelated public drivers (OpenBSD `sys/scsi/st.c` with `scsi_tape.h` and `scsi_all.h`; NetBSD `sys/dev/scsipi/st.c`; Linux
`drivers/scsi/st.c` with `include/scsi/scsi_proto.h`) require of a target, so every fact is a **software expectation** (rated inferred for
the Origin 200's drive until a capture exists). Which drive sits on the Origin 200 and what IRIX makes of its identity is on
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

Rating for the table: software expectation (the three drivers), read in each driver's tree. None of the opcodes is tied to IRIX by this
page; which ones IRIX's tools issue is unknown (see the Origin 200 page).

## Mount sequence (OpenBSD `st_mount_tape`)

In order: LOAD (a failure aborts the mount unless a quirk skips it), TEST UNIT READY, READ BLOCK LIMITS (stores minimum and maximum), MODE SENSE
page 0 whose block descriptor yields the density code, the current block size and, from the device-specific byte, the write-protect and
buffered-mode bits; an unconditional MODE SELECT (it re-reads the mode page, always sends a block descriptor and sets the buffered-mode bit;
a failure prints "cannot set selected mode" and aborts the mount); and PREVENT/ALLOW MEDIUM REMOVAL with errors ignored. A target that rejects
LOAD or MODE SELECT does not mount. **software expectation** (verified in the OpenBSD tree; NetBSD and Linux orders differ in detail and are not
reproduced here).

## Fixed versus variable records

READ(6) and WRITE(6) carry a fixed bit. Set: the transfer length counts blocks of the length in the mode block descriptor. Clear: one
variable-length record of the byte count in the command is transferred, and a residual reports any length mismatch. Which one a guest uses is
the guest's choice, recorded in the mode parameters. DDS drives are commonly variable-block by default; what the Origin 200's drive reports is
**unknown** (see its page).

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

The filemark, end-of-data and incorrect-length rows are what all three drivers key on. **software expectation**. The other rows are where the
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

What IRIX accepts for each condition is **unknown**; a capture of its tools against a drive, or against any target that reports each form,
would settle it.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | Not applicable: a SCSI tape target has no host-visible registers; the command set is in [Commands](#commands) |
| reset values | Unknown: the default block size, density code and mode parameters the Origin 200 drive reports after a reset; would be settled by a capture of READ BLOCK LIMITS and MODE SENSE against the drive, or its manual |
| bring-up sequence | [Mount sequence](#mount-sequence-openbsd-st_mount_tape) |
| interrupts | Not applicable: a SCSI target signals completion on the bus, and the interrupt belongs to the host adapter |
| DMA and descriptor formats | Not applicable: the drive has no host-memory DMA; the host adapter's DMA is on its own page |
| byte order | Not applicable: the command fields are bytes and big-endian multi-byte counts as the SCSI standards print them |
| error behaviour | [Boundary conditions and sense](#boundary-conditions-and-sense) |
| timing and ordering | [Mount sequence](#mount-sequence-openbsd-st_mount_tape) |
| revision differences | Unknown: the DDS generation of the Origin 200 drive, see [the drive identity page](../../platforms/ip27/scsi-tape-identity.md); would be settled by the drive's own manual or an INQUIRY capture of it |
| software expectations | [Identity a guest keys on](#identity-a-guest-keys-on) and [Commands](#commands) |
| pixel formats and arithmetic | Not applicable: a tape drive carries no pixel data |
| algorithms | [Fixed versus variable records](#fixed-versus-variable-records) |
| errata and driver workarounds | [Boundary conditions and sense](#boundary-conditions-and-sense): the three drivers differ on beginning and end of medium |
| board wiring | Not applicable: this page covers target behaviour; the SCSI bus wiring is on each host board's page |

Checklist: complete
