# SGI-branded SCSI disk drives: write-cache default (IBM, Seagate, Quantum OEM parts in Octane, Origin 300, Fuel, O2)

Question answered here: what write-cache setting (the write-cache-enable bit, WCE, in SCSI mode page `0x08`) did the
SGI-branded OEM drives ship with, and what does IRIX do about it. How the shipped 6.5.30 kernel's disk driver uses cache
commands is on [the IP35 kernel page](../../software/kernel/ip35/scsi-disk-write-cache.md); this page adds what IRIX source and fx
show, and the shipped default.

## Short answer

- **Shipped default: write cache off (WCE=0), inferred.** The one SGI-branded drive with a posted `fx` listing, an IBM DCHS04Y
  system drive in an O2, reads "Drive buffered writes disabled" (comp.sys.sgi.admin, 1999-10-04, message-id
  `37F8D2AB.245A6F08@brussels.sgi.com`, from an SGI systems engineer pasting `fx` 6.5 output; a 2001 user listing,
  message-id `3B333158.8060108@brussels.sgi.com`, reads the same). A 2000 post from the same engineer
  (`38C4F0C4.10E17228@brussels.sgi.com`) presents write buffering as an option to turn on with `fx -x`, calling it dangerous for a
  journalling filesystem. These are one listing of one drive plus statements, not a survey. The messages were recorded earlier
  in this project and not re-opened for this page. **Inferred** for the shipped default; **unknown** for the specific Octane,
  Origin 300 and Fuel parts: no listing from one is held, and no OEM drive manual for them is held.
- **IRIX never turns it on or off by itself, and never flushes it.** Neither the IRIX 6.5.7 disk driver source nor the shipped
  6.5.30 driver builds SYNCHRONIZE CACHE, FUA or DPO, or touches page `0x08`. The driver's only mode-page traffic is
  program-supplied (the pass-through sense and select requests) and its own sense of the control page (`0x0a`, queueing) and all
  pages (`0x3f`) at open. Established (IRIX source, the disk driver's request templates and its pass-through sense and select
  cases; shipped-binary confirmation on the kernel page above).

## How the drive shows up

A published Origin 200 `hinv -mvvv` lists the system disk as `SGI IBM  DCHS04Y`: INQUIRY vendor `SGI`, product the OEM's own name. It is the
same IBM model as the O2 drive in the listing above, so that one listing speaks for the Origin 200's stock disk too (inferred: same model name,
possibly different firmware).

## What `fx` does with the bit

IRIX source, the `fx` disk utility's SCSI parameter code:

- **Reads it.** `fx` senses the SCSI-2 caching page (`0x08`) as current, changeable and default values and prints the
  "parameters" display: "Drive buffered writes enabled" or "disabled" from WCE, "Drive readahead" from the read-cache-disable
  bit, prefetch lengths and the segment count. Established.
- **Writes it, only on the user's command.** The expert-mode drive-parameter editor asks "Write buffering" and writes the answer
  into WCE with a MODE SELECT of the caching page. The same editor also offers the queueing depth, which `fx` stores in the
  label; WCE is not stored in the label, only in the drive. Established.
- **Restore-defaults sends the manufacturer's defaults, not SGI's.** `fx` has a function that senses each supported page with the
  "default" page-control value and selects it back. Its own comment says the manufacturer defaults "might be different than the way SGI
  ships the drives", and the menu data deliberately gives no "create parameters" item so people do not end up with the
  manufacturer defaults by accident. So SGI set drive parameters at the factory, and a drive's default page is not guaranteed to
  equal the shipped state. No table of SGI values for any drive, and no per-vendor WCE default, exists in the source. Established
  for the code; the values are unknown from source.
- **Never sets WCE on its own during label or format.** No path in the code writes the caching page except that editor and the
  restore-defaults function above. Established for the IRIX 6.5.7 source (shipped `fx` binary not re-read).

## What a drive model should do

Report WCE=0 and make every write durable before GOOD, unless the model keeps its acknowledged writes safe another way, because
IRIX has no flush to rely on. WCE=1 is a departure from the shipped state, which only IRIX users who ran `fx -x` and chose
write buffering ever had. Software expectation for the guest; the drives' own page defaults remain unknown.

Unknown: the WCE default of the particular Octane, Origin 300 and Fuel OEM drive models, would be settled by an `fx` label, show,
param listing from a stock disk of each, or the OEM drive manuals.
