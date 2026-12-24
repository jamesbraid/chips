# SGI-branded SCSI disk drives: write-cache default (one IBM DCHS04Y listing; other OEM parts unknown)

Question answered here: what write-cache setting (the write-cache-enable bit, WCE, in SCSI mode page `0x08`) did the
SGI-branded OEM drives ship with, and what does IRIX do about it. How the shipped 6.5.30 kernel's disk driver uses cache
commands is on [the IP35 kernel page](../../software/kernel/ip35/scsi-disk-write-cache.md); this page adds what IRIX source and fx
show, and the shipped default.

Also searched as: SGI disk drive, `SGI IBM DCHS04Y`, write cache enable, WCE, SCSI mode page 0x08, `fx` drive
parameters, "drive buffered writes", SYNCHRONIZE CACHE, FUA.

## Short answer

- **Shipped default: write cache off (WCE=0), inferred.** The one SGI-branded drive with a posted `fx` listing, an IBM DCHS04Y
  system drive in an O2, reads "Drive buffered writes disabled" (comp.sys.sgi.admin, 1999-10-04, message-id
  `37F8D2AB.245A6F08@brussels.sgi.com`, from an SGI systems engineer pasting `fx` 6.5 output; a 2001 user's listing of an
  unnamed drive, message-id `3B333158.8060108@brussels.sgi.com`, reads the same). A 2000 post from the same engineer
  (`38C4F0C4.10E17228@brussels.sgi.com`) presents write buffering as an option to turn on with `fx -x`, calling it dangerous for a
  journalling filesystem. These are one listing of one drive plus statements, not a survey. The three posts were re-read in the
  comp.sys.sgi.admin, comp.sys.sgi.hardware and comp.sys.sgi.misc Usenet archives held in the Library and the quotes match.
  The default is only as good as that one listing. **Inferred** for the shipped default; **unknown** for the specific Octane,
  Origin 300 and Fuel parts: no listing from one is held, and no OEM drive manual for them is held.
- **IRIX's disk driver and `fx` never turn it on or off by themselves, and never flush it.** Neither the IRIX 6.5.7 disk driver
  source nor the shipped 6.5.30 driver builds SYNCHRONIZE CACHE, FUA or DPO, or touches page `0x08`. The driver's only mode-page
  traffic is program-supplied (the pass-through sense and select requests) and its own sense of the control page (`0x0a`, queueing)
  and all pages (`0x3f`) at open. Established (IRIX source, the disk driver's request templates and its pass-through sense
  and select cases; shipped-binary confirmation on the kernel page above). Scope: a search of the 6.5.7 tree's kernel I/O code and
  command sources by opcode value and by name (flush cache, synchronize cache) found the opcode only as a name in the user-level
  SCSI pass-through library's tables, which no command in the tree calls (a search of the command sources for the literal `0x35` found
  only unrelated tables). A program that talks to the drive through the pass-through interface can send any command, so this says what IRIX's own driver,
  `fx` and the shipped commands do, not what third-party software might send.

CD-ROM drives (logical block length, MODE SENSE and MODE SELECT, what the PROMs and IRIX do with the INQUIRY text) are
on [the CD-ROM page](cdrom.md).

Tape drives are on [the tape target page](../scsi-tapes/README.md).

- **What the one posted listing also says.** The 1999 `fx` listing (comp.sys.sgi.admin, 1999-10-04, "Re: Fibre channel
  striping performance", by an SGI Belgium systems engineer) is `fx` version 6.5 of 1999-07-11 on the O2's IBM DCHS04Y
  system drive: "Drive buffered writes disabled" with command queueing enabled to a depth of 2; the poster says "the system
  drive is shipped with CTQ enabled". The 2000 post is comp.sys.sgi.hardware, 2000-03-07, "Re: HD write-cache enabling ?"
  (call write buffering via `fx -x`, then label, set, param, "rather dangerous for a journaling filesystem"). The 2001
  listing is comp.sys.sgi.misc, 2001-06-22, "Re: recommended disk drive parameters to set in fx"; it is a user's listing
  quoted in the post, the drive is not named, and it also reads "Drive buffered writes disabled". The 1999 and 2000 posts
  carry their author's disclaimer that they are personal views, not SGI's; the 2001 post has none. These are evidence of
  what shipped, not SGI documentation. Shipped default off stays **inferred** (one drive's listing plus statements).

## How the drive shows up

The Origin 200 base-I/O `hinv -mvvv` listing printed on [the IP27 tape identity page](../../platforms/ip27/scsi-tape-identity.md) lists the system disk (ID 1) as `SGI IBM  DCHS04Y`: INQUIRY vendor `SGI`, product the OEM's own name. It is the
same IBM model as the O2 drive in the listing above, so that one listing speaks for the Origin 200's stock disk too (inferred: same model name,
possibly different firmware).

## What `fx` does with the bit

IRIX source, the `fx` disk utility's SCSI parameter code:

- **Reads it.** `fx` senses the SCSI-2 caching page (`0x08`) as current, changeable and default values and prints the
  "parameters" display: "Drive buffered writes enabled" or "disabled" from WCE, "Drive readahead" from the read-cache-disable
  bit, prefetch lengths and the segment count. Established (IRIX source).
- **Writes it, only on the user's command.** The expert-mode drive-parameter editor asks "Write buffering" and writes the answer
  into WCE with a MODE SELECT of the caching page. The same editor also offers the queueing depth, which `fx` stores in the
  label; WCE is not stored in the label, only in the drive. Established (IRIX source).
- **Restore-defaults sends the manufacturer's defaults, not SGI's.** `fx` has a function that senses each supported page with the
  "default" page-control value and selects it back. Its own comment says the manufacturer defaults "might be different than the way SGI
  ships the drives", and the menu data deliberately gives no "create parameters" item so people do not end up with the
  manufacturer defaults by accident. So SGI set drive parameters at the factory, and a drive's default page is not guaranteed to
  equal the shipped state. No table of SGI values for any drive, and no per-vendor WCE default, exists in the source. Established for the code; the values are unknown from source.
- **Never sets WCE on its own during label or format.** No path in the code writes the caching page except that editor and the
  restore-defaults function above. Established, from the IRIX 6.5.7 source. The shipped 6.5.30 `fx` (`usr/bin/fx` and `stand/fx`) carries the same "Drive buffered writes %sabled" display string and the "Drive buffered writes" editor prompt, so the display and editor are present in the shipped build; its code paths were not decoded, so that the shipped build writes the page only from the editor and restore-defaults is the source reading carried over.

## What a drive does with writes

IRIX never flushes the drive cache (no SYNCHRONIZE CACHE, FUA or DPO from its own driver, `fx` or shipped commands) and acts on
WCE only through `fx`. A drive reporting WCE=1 with writes held in cache therefore has no flush point from the guest, so
WCE=1 is a departure from the inferred shipped state, which IRIX's own tools bring about only through `fx`: by choosing write
buffering in the expert editor (`fx -x`), or by restoring defaults on a drive whose default page sets WCE. The
visible effect of the bit is `fx`'s "Drive buffered writes" line, not boot behaviour. Established for the guest; the
drives' own page defaults remain unknown. The QEMU `scsi-hd` reports WCE=1 while its backend's write cache is on, and stores a guest MODE SELECT of the bit (`hw/scsi/scsi-disk.c`, read, not run). The backend cache starts on; a writethrough cache mode or the device's `write-cache=off` property turns it off (`block/block-backend.c`, `blockdev.c` and `hw/block/block.c` at `d21ddde88792`, read, not run), so by default a guest `fx` listing there says "enabled" where the inferred shipped state says disabled. No page under `docs/system/mips/sgi` mentions the write cache at that revision, so no QEMU manual page rates this; it is an approximation.

Unknown: the WCE default of the particular Octane, Origin 300 and Fuel OEM drive models, would be settled by an `fx` label, show,
param listing from a stock disk of each, or the OEM drive manuals.

Unknown: how a drive answers SYNCHRONIZE CACHE, FUA and DPO while WCE is 1. IRIX sends none, so IRIX does not settle it. Would be
settled by the OEM drive manual or the SCSI block command standard, neither of which is held.

Unknown: the values each drive model holds in the caching page's other fields, including the prefetch lengths and segment count
that `fx` prints. The field layout is in the OpenBSD mode-page database (`share/misc/scsi_modes`, inferred from software). The
values would be settled by an `fx` parameters listing from each model or the OEM drive manual.

## Mode page fields

The bit this page is about is in the caching mode page `0x08`: byte 2 bit 2 is WCE (write cache enable), bit 1 is MF
(multiplication factor) and bit 0 is RCD (read cache disable). **Established** by three sources that agree: the IRIX 6.5.7
disk header lays the byte out, on its big-endian ABI, as five reserved bits, then WCE, MF and RCD from the high bit down; the
OpenBSD mode-page database lists the byte as IC, ABPF, CAP, DISC, SIZE, WCE, MF, RCD from the high bit down; and Linux
`drivers/scsi/sd.c` reads them as `buffer[offset + 2] & 0x04` and `& 0x01`, at the `references/linux` pin `db2ddb871435`. The SCSI
command standard that defines the page is not held here, so no standard clause is cited. The control page `0x0a` and the
all-pages request `0x3f` are the ones IRIX senses at open (see Short answer). Whether each drive model's page layout matches is unknown; an `fx` parameter listing from one would settle it.

## Standard INQUIRY data layout

A standard INQUIRY answer (EVPD clear, page code 0) has these fields: byte 0 holds the peripheral qualifier in bits 7:5 and the peripheral device type in bits 4:0; bytes 8 to 15
the T10 vendor identification; bytes 16 to 31 the product identification; bytes 32 to 35 the product revision level; bytes 36 to 55 are vendor specific. The vendor, product and revision
fields are left-aligned ASCII padded with spaces. **Established** (SCSI Primary Commands - 3, T10/08-309r1, standard INQUIRY data format table, p. 158 of the ISO-edited final draft; the
page number is as the draft prints it and was not checked against the published standard). What bytes 36 to 55 held on the OEM drives SGI sold is **unknown**; a capture of one drive's standard INQUIRY data would settle it.
The SGI-branded drives report vendor `SGI` and the OEM's own product text ([how the drive shows up](#how-the-drive-shows-up)).

## Reset values

Unknown: the power-on value of WCE on each OEM drive model. The shipped default is inferred off (see Short answer),
and the drive's own default page may differ from what SGI shipped (see what `fx` does with the bit). Would be
settled by an `fx` parameters listing from a stock disk of each model, or the OEM drive manual.

Unknown: whether a WCE that a guest MODE SELECT sets survives a power cycle or bus reset (the saved page or only the current one).
Would be settled by the SCSI standard's mode page saving rules (not held here) or the OEM drive manual.

## Bring-up sequence

IRIX opens the drive, senses the control page and all pages, and never writes the caching page itself (established; see Short answer). A drive model needs no initialisation sequence beyond answering those senses.

## Errata and driver workarounds

None recorded. The two caveats on this page are that IRIX issues no flush (SYNCHRONIZE CACHE, FUA, DPO) and that
`fx`'s restore-defaults sends the manufacturer's defaults, not SGI's (both established, above).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Mode page fields](#mode-page-fields) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | Not applicable: a SCSI drive signals completion on the bus, and the interrupt belongs to the host adapter |
| DMA and descriptor formats | Not applicable: the drive has no host-memory DMA; the host adapter's DMA is on its own page |
| byte order | Not applicable: the bits this page covers are single bits in one byte |
| error behaviour | [What a drive does with writes](#what-a-drive-does-with-writes) |
| timing and ordering | [What a drive does with writes](#what-a-drive-does-with-writes) |
| revision differences | Unknown: the WCE default of each OEM drive model and firmware revision. A Library search for the IBM DCHS04Y and Ultrastar, Seagate Cheetah and Barracuda, Quantum Atlas and Fujitsu drive manuals found none; would be settled by an `fx` parameters listing from a stock disk of each model, or an OEM drive manual. The one listing held is under [Short answer](#short-answer) |
| software expectations | [Short answer](#short-answer) and [What `fx` does with the bit](#what-fx-does-with-the-bit) |
| pixel formats and arithmetic | Not applicable: a disk drive carries no pixel data |
| algorithms | Not applicable: the page covers one configuration bit, not a computation |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | Not applicable: this page covers drive firmware behaviour, not a board; the SCSI bus wiring is on each host board's page |

Checklist: complete

## Cold read

Last read at 31e299e75343 on 2026-12-24: 3 gaps fixed, 3 hardware-only, 3 model approximations listed below.

- QEMU `scsi-hd` by default starts with the write cache on (WCE=1 in its caching page reply), where the page infers the shipped default is off.
- QEMU's caching page reply sets only WCE and returns length 0x12, so the other fields read as unset, where the page leaves their values unknown.
- QEMU keeps a guest MODE SELECT's WCE in the block backend until the QEMU process exits: `scsi-hd`'s device reset does not restore the configured value (`hw/scsi/scsi-disk.c`, read, not run), and only a new process starts from it again. Whether a real drive keeps a changed WCE across a power cycle is unknown.
