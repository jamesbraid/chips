# SCSI CD-ROM drives on SGI machines: logical block length and what the PROMs and IRIX do with it

Question answered: what logical block length does an SGI SCSI CD-ROM drive present, how do the stock PROMs and IRIX
read and set it, and does any shipped PROM or kernel treat a CD-ROM differently by its INQUIRY vendor and product text.

Also searched as: Toshiba XM-5401TA, XM-5701TA, XM-3501TA, MODE SELECT block descriptor, 512 or 2048 byte sectors, `c9`
vendor command, `scsicontrol`, `mediad`, `dp_secbytes`.

## Short answer

- The PROM boot path reads the volume header and `sash` from an SGI install CD with READ(10) counted in 512-byte
  blocks, because SGI discs carry an SGI volume header and a filesystem laid out in 512-byte units. A drive that
  answers in 2048-byte blocks makes the same block number land four times too far in. The guest-visible quantity is
  therefore the drive's current logical block length, not the medium's.
- The IP30 PROM does not rely on the drive powering up at 512 and does not set 512 unconditionally. It asks the drive
  its length with MODE SENSE and sends MODE SELECT to 512 only when the reported length differs; when the reply
  carries no usable length it assumes 512. Software expectation (disassembly, PROM Rev 4.17).
- Power-on length of the drives themselves is **inferred** only: 2048 for generic Toshiba XM drives, 512 where a
  jumper or cut trace forces it and for the XM-3501 SGI sold; **unknown** for the XM-5401TA, XM-5701TA and XM-6201TA
  (see [Power-on block length](#power-on-block-length)).

## Evidence base

- The stock IP30 PROM Rev 4.17 shipped with IRIX 6.5.30 (879,312 bytes, SHA-256
  `ee4722ca6f9b821ffadf156346c4d69bf5be71fc4b911cee75e36a1f51a49972`), read statically as big-endian MIPS64.
  Addresses below are file offset plus `0x1fc00000` and are locators only.
- The shipped IRIX 6.5.30 IP30 kernel (SHA-256 `607a432f441d15f747d34d593a115c691bf87bcd16275114be894db31fae125b`),
  read the same way; kernel addresses are link addresses without the `0xa800000000000000` prefix. The IP27 and IP35
  6.5.30 kernels are `567474674eaa` and `412a1aae553a`; 6.5.22 kernels of the same three platforms were read too.
- comp.sys.sgi posts: Dave Olson (SGI, wrote `scsicontrol`) 1995-04-17 "Re: New TOSHIBA CDs", 1995-07-03
  "Re: Third Party CD-ROM Compatibility?", 1996-02-24 "Re: HELP: Plextor CDROMs on INDY", 1998-11-13 "Re: CDROM not
  recognised :-("; Greg Douglas (reseller of SGI-branded Toshiba drives) 2000-03-30 "Re: Using a Sun CDROM drive on an
  Indy", 2000-12-31 "Re: Irix Install probs on a new disk", 2001-10-22 "Re: Help with Indigo R4000 CD SCSI",
  2004-07-06 "Re: Audio CD Problem on SGI Octane"; Ralf Beyer 2002-01-25 "Re: External CDR/CDRWs"; Marcus Herbert
  2001-07-20 "Re: SGI Indy & IRIX 6.2 install"; Christian Boehme 2000-07-19 "Re: DVD/CDROM drive with ISO9660
  media"; Robert Seastrom 1996-01-31 "Want to make an SGI CD-ROM drive work on a Mac? Here's how!"; Steve Welch
  1995-04-17 "Special Toshiba CD version required"; a 2003-05-21 post "Toshiba XM-6201 on SGI O2 problem."; question
  47 of the SGI hardware FAQ (last modified 2000-06-20). All are in the Library mail archive (root `usenet-comp`).
  Every drive fact from these is one person's report.
- Linux `drivers/scsi/sr_vendor.c` (`sr_set_blocklength`), NetBSD `sys/dev/scsipi/cd.c` (`cd_setblksize`, `cd_size`,
  `read_cd_capacity`) and NetBSD `sys/sys/bootblock.h` (`struct sgi_boot_devparms`); OpenBSD `sys/scsi/cd.c`
  (`cd_get_parms`, `sgi-is-alive-at-7.9` branch) and the OpenBSD 6.9 sgi `install69.iso`.
- Drive identities from real Origin hardware inventories: `TOSHIBA CD-ROM XM-5401TA` at ID 6 in the verbatim `hinv -v` of a running Origin 2000 printed in
  a published verbatim record (not reproduced here), and `TOSHIBA CD-ROM XM-5701TA` at ID 6 in the Origin 200 listing (also the DCHS04Y one) on [the IP27 tape identity page](../../platforms/ip27/scsi-tape-identity.md). Published boots: a Linux boot of an Indy's XM-5401TA (reported as type CD-ROM), and OpenBSD dmesgs of
  Origin 200s with an XM-6201TA (dmesgd entry 6924) and an XM-5701TA (dmesgd entry 7106); OpenBSD's CD-ROM driver
  attaches only CD-ROM or write-once types, so both are type 5 (inferred). Whether each drive came from SGI is not
  stated.
- No vendor drive manual for any Toshiba XM drive is held in the Library. The IP22 PROM is not held, so the Indy has
  no disassembled positive control.

## What the stock IP30 PROM does with a CD-ROM

Software expectation (disassembly of PROM Rev 4.17) unless a row says otherwise.

| # | Behaviour | Where |
|---|---|---|
| 1 | **Attach.** INQUIRY per target. Peripheral types 0, 4, 5 and 7 continue; any other type ends the attach with an error. TEST UNIT READY (six zero bytes) follows, retried a bounded number of times while not ready; only on success is MODE SENSE issued. | `0x1fc72744` to `0x1fc72844`; readiness at `0x1fc743a4` |
| 2 | **MODE SENSE(6)** CDB `1a 00 3f 00 fe 00` (all pages, 254 bytes). Reply byte 3 is the block descriptor length. If it is non-zero and the 24-bit block length at reply bytes 9 to 11 is non-zero, that is the unit's block length. Otherwise the PROM scans the mode pages for page code 3 and takes its bytes 12 and 13. Nothing found, or the command failed: **512**. | `0x1fc747e4` to `0x1fc74998`; default at `0x1fc74910` |
| 3 | **Use of the length.** Every transfer is scaled: a request of n bytes must be a whole number of blocks and becomes n divided by the length blocks; the other direction multiplies. A drive left at 2048 with no select is sent READ commands counted in 2048-byte blocks. | `0x1fc73174` to `0x1fc73188`; `0x1fc73a70` to `0x1fc73a9c` |
| 4 | **MODE SELECT(6).** CDB `15 10 00 00 0c 00` (PF set, 12-byte list); list `00 00 00 08 00 00 00 00 00 LL LL LL`: header and descriptor zero except descriptor length 8 and the 24-bit length in bytes 9 to 11. The sender runs MODE SENSE first and **sends nothing when the drive already reports the wanted length**. Otherwise it sends the select, re-senses, and reports failure if the length is still not the wanted one. | `0x1fc7499c` to `0x1fc74aa4` |
| 5 | **When it asks, at open.** The open path issues a request (code `0x6406`) that fills a `0x200`-byte buffer, then calls the sender through a set-block-size request (code `0x641d`), for any device type, with the wanted length taken from the halfword at offset `0x28` of that buffer, or **512 when that halfword is zero**. The first attempt can be followed by up to ten retries (eleven sends in all); each failure, the last included, prints "failed to set the blocksize to %x, retrying". The open continues either way and prints "success" whenever at least one attempt failed, even after the retries run out. Neither the request handler nor the sender tests the device type. | `0x1fc77784` to `0x1fc7788c`; handlers `0x1fc72f68` (`0x6406`) and `0x1fc72c30` (`0x641d`, continues at `0x1fc72fd0`) |
| 6 | **Recovery after an error.** After a failing command's sense handling and up to 40 further readiness attempts, a unit whose INQUIRY type is **5 only** is passed to the same sender with the length last held for the unit. The sender re-senses and re-selects only if the drive's length differs: this is the recovery after a bus reset or power cycle that returns the drive to its default. | `0x1fc737f4` to `0x1fc73888` |
| 7 | **Type 0 with a CD-ROM name.** A unit reporting type 0 whose identification text matches `TOSHIBA CD`, `SONY    CD` or `LMS     CD` over ten bytes is handled as a CD-ROM: REQUEST SENSE with a `0x40`-byte allocation, then a 10-byte command whose first byte is `c9` and bytes 1 to 5 zero (the routine never writes bytes 6 to 9), then INQUIRY again. The text is built from the INQUIRY vendor field with trailing spaces trimmed, a separator and the product field, trimmed again; read statically, a trimmed vendor cannot produce the padded `SONY    CD` or `LMS     CD` strings, so only the Toshiba string is expected to match (not tested by execution). A type-5 unit never takes this path. What `c9` does is **unknown**. | `0x1fc439e4` to `0x1fc43c4c`; commands at `0x1fc44a40`; text built at `0x1fc438a4` to `0x1fc43900` |
| 8 | **Probe range.** Controller index 0 probes targets 0 to 3, every other index 0 to 15, always skipping the adapter's own ID. The adapter ID defaults to 0 (a "Non-default scsihostid is %d" line is printed otherwise), so the first controller reaches 1 to 3 and a later one 1 and up. A found CD becomes a `cdrom` peripheral under its adapter. | `0x1fc4372c` to `0x1fc43828`, `0x1fc43704`; `cdrom` string at `0x1fc97648` |

Row 5 detail: offset `0x28` of the buffer is the sector-size field of an SGI volume header (`dp_secbytes` in NetBSD's
`struct sgi_boot_devparms`: `0x18` for the fields before the device-parameter block plus `0x10`), so the buffer reads
as a volume header. That it holds the device's first block, and what value a disc gives, is **inferred** and not shown:
an empty buffer gives 512 and so does a header that says 512. The 512 default, the request order and the retry count
(one attempt plus ten) are read from the code. Row 8: which controller index is the internal ISP (PCI device 0) and which
the external (device 1), and that a CD at ID 4 on the external one is named `scsi(1)cdrom(4)`, came from emulator runs,
not from the PROM; treat as unverified for hardware.

### The Usenet claim against the PROM

Olson, Douglas and Beyer say every ARCS PROM sends the block-size select "automatically". The IP30 PROM sends it only to
a drive that reports a length other than the one it wants, so the claim holds for drives that power up at 2048 and not
for a drive already at 512 (software expectation). Douglas's report that a jumpered-512 drive "gets confused" when sent
the switch does not follow from the IP30 PROM's logic, which would not send it. The Indy PROM may behave differently; it
is not held. The O2 PROM does send an unconditional select (next section), so the claim holds for the O2.

## What the IRIX 6.5.30 kernel's SCSI disk driver does

The IP30 kernel's SCSI disk driver contains the same parts as the PROM (software expectation, disassembly; call sites
read only, the conditions under which the kernel sends the select are not read, **unknown**):

- a MODE SENSE parse of the same shape, with the page-3 fallback, storing the length in the unit (routine at
  `0x200925bc`, store at `0x20092700`), called from open (`0x2008e70c`) when the unit is removable or a flag is set;
- a MODE SELECT sender with the identical CDB and 12-byte list, taking its length from the unit's stored length
  (`0x20092b20`), called from the write path (`0x2008fd70`) and from the command-retry path (`0x20091360`,
  `0x20091610`), not from open;
- a store of the volume-header halfword at offset `0x28` into the unit's length when it is non-zero (`0x2008f4a8`).

So IRIX re-applies the length it holds, as the PROM does; at open it only reads it.

## Power-on block length

Every drive fact below is a person's report, not a manual; nothing about a specific drive is better than inferred.

| Question | Answer | Rating |
|---|---|---|
| Power-on logical block length | **2048** for generic Toshiba XM33xx/3401B and later drives (Douglas: "the default is 2048 bytes/block"); **512** where a jumper, DIP switch or cut trace forces it (older XM-3201/3301/3401, Sun-firmware XM-4101B, Plextor, some PC-server drives). **512 for the XM-3501 that SGI sold** for the Indy and Indigo2: Olson says it powers up at 512, set by firmware; Toshiba support (relayed by Welch) says SGI's firmware differs in block size and identifies the drive "like a hard drive"; Seastrom's Indigo2 XM-3501TA comes up at 512 as a disk (type 0) and returns there on every bus reset. The later XM-5401TA, XM-5701TA and XM-6201TA answer as CD-ROMs in published Linux and OpenBSD boots, so they are not that disk-mode firmware. Their power-on length is not stated anywhere held. | inferred for 2048 and for 512-by-hardware (Olson-thread transcripts show "prev blksize = 2048" and "= 512" read back; jumper and trace reports from three posters); inferred for the XM-3501 at 512 (three reports, one SGI's own); observed for the XM-5401TA's type 5 (Linux boot), inferred for the other two (OpenBSD attach); that they are SGI-sold is inferred from the `TA` suffix; unknown for the later drives' power-on length. Beyer's 2001 statement that SGI-sold drives answer INQUIRY as a disk does not hold for them. |
| MODE SENSE reply shape | Header plus **one 8-byte block descriptor** with the current block length on the drives the posts discuss (Plextor, Toshiba); `scsicontrol` printed "prev blksize" from it. Newer MMC-2 drives may return no descriptor (Boehme: treated as obsolete); the PROM then assumes 512. | inferred for the drives (a value read back needs a descriptor or READ CAPACITY; NetBSD reads a descriptor and treats a zero descriptor length as none, so both shapes occur; Linux's block-length code never reads one); software expectation for what the PROM does with each shape; unknown for XM-5401 and XM-5701 |
| READ CAPACITY before and after MODE SELECT | Reports the **current** length and the last block in those units, so 2048 mode reports a quarter of the 512-mode block count. NetBSD calls READ CAPACITY first and, if the length is not 2048, sends MODE SELECT to 2048 and reads again; Linux does the same after its media check (`sr_set_blocklength` sends `15 10 00 00 0c`, an 8-byte descriptor with the 24-bit length, when the READ CAPACITY sector size is not 2048). The PROM path traced uses MODE SENSE, not READ CAPACITY. | inferred from NetBSD and Linux code, not from any SGI-drive reply; unknown for each Toshiba model |
| Reset to default on bus reset | The block length is a mode parameter, so a power cycle or bus reset returns it to the drive's saved or default value (recollection of the SCSI Primary Commands rules; that standard is not held here, so no clause is cited; a unit attention alone does not change it). The PROM re-applies its length after such an event for type-5 units (PROM row 6). Seastrom's Mac extension exists because his drive reverts on every bus reset. | inferred from the standard and one report; unknown for these drives |

Per drive:

- **XM-3201/3301/3401 (older):** 512 at power-on by cut trace, 2048 otherwise (inferred, Douglas 2001). They predate the
  ARCS PROM; Douglas says those SGIs do not send the switch.
- **XM-3401B generic firmware, XM-33xx:** switch accepted (inferred). A 3401B with IBM firmware is reported to choke when
  already at 512 and sent the switch (Douglas 2000).
- **XM-3501TA (Indigo2, SGI firmware):** reports as a disk at 512 after power-up and bus reset (inferred, one post). The
  stock IP30 PROM's type-0 CD-ROM name match (PROM row 7) is its handling of drives like this one (inferred).
- **XM-4101B (Sun firmware):** jumpered 512, reported to fail on an Indy because the PROM's switch confuses it (inferred,
  two posts by one person).
- **XM-5401, XM-5701:** the O2 and Origin 200 drives. Nothing drive-specific is held beyond "works on every ARCS machine"
  (inferred). The SGI-labelled TXM-570153 is said to differ from third-party units only in firmware.
- **XM-6201B:** one report of "Media not present" on an O2 (2003) and one of audio failing on an Octane with Sun firmware
  (2004); block behaviour not stated (unknown).
- Dave Olson 1995-04-17: the XM-3501 SGI sells "powers up with 512 byte blocks", set by firmware.

## What the INQUIRY vendor and product text does

All rows are disassembly of shipped binaries unless they say strings only. "Text" is the 8-byte vendor and 16-byte
product fields as INQUIRY returns them, padding included, unless a row says the PROM trims them. The Toshiba, Sony and LMS
strings are the same three 16-byte entries in every PROM that has them, and the code around them has the same shape in the
Octane, Origin 200/2000 and Origin 300/3000 base-I/O PROMs.

| Machine, PROM | Uses vendor or product text? | Toshiba text | Other text | Rating |
|---|---|---|---|---|
| Octane, Octane2 (IP30), PROM Rev 4.17 (6.5.30) | Only for a unit reporting type 0: trimmed text compared over ten bytes with the three CD names (PROM row 7, `0x1fc439e4`). A type-5 unit never reaches the compare. | Type 5: nothing special; MODE SENSE then, if the length differs, MODE SELECT to 512. Type 0 with `TOSHIBA CD`: REQUEST SENSE, 10-byte `c9`, INQUIRY again. | Type 5: identical. Type 0 with other text: handled as a disk, no `c9`, no CD-ROM name. | software expectation (disassembly) |
| Octane (IP30), 6.5-base PROM (SHA-256 `73bf108723ea`) | The same three strings are present (file offsets `0x1bb88`, `0x93430`). | not disassembled | not disassembled | inferred (strings only) |
| O2 (IP32), 6.5.30 PROM (SHA-256 `11230c353cb1`) | **No.** The image holds no `TOSHIBA`, `SONY` or `LMS` string and builds none by immediate loads. The per-target probe tests only the type: 0 disk, 1 tape, 5 CD-ROM, else "device type %u" (`0x8101e810` to `0x8101eaa8`; addresses assume the load base the image's call targets imply, so locators only). | Type 5: an unconditional MODE SELECT(6) `15 10 00 00 0c 00` with descriptor length 8 and block length `00 02 00` (512), sent at most twice, retried only on CHECK CONDITION, with no MODE SENSE first (`0x8101ea68` calling `0x81019ac4`). | identical whatever the text | software expectation (disassembly) |
| O2 (IP32), 6.5-base PROM (SHA-256 `820585bed598`) | No vendor, Sony or LMS string in the image. | not disassembled | not disassembled | inferred (string absence only) |
| Origin 200, Origin 2000 (IP29, IP27), IP27 PROM 6.156 | The CPU PROM (`ip27prom.payload.bin`) holds no SCSI device code (its SCSI strings are board-configuration messages, the rest compressed). The CD logic is in the base-I/O PROM (`io6prom.bin`, SHA-256 `bf341a718215`, the gzip decompression of `io6prom.payload.bin`, link base `0xc000000011c00000`). It has the IP30 structure: type 0 only, text compared over ten bytes with the three names (`0x11c3cd38` to `0x11c3cd74`), the `c9` routine at `0x11c3bca4` (REQUEST SENSE, then a 10-byte command with opcode `c9`, no data). The MODE SELECT sender at `0x11c24d58` returns without sending when the drive already reports the wanted length. Its error-recovery call is made only for INQUIRY type 5 (`0x11c248d4` to `0x11c248ec`); its open-path call (`0x11c2552c`) has no type test in the code read. | as IP30 | as IP30 | software expectation (disassembly) for `io6prom.bin` 6.156. The Origin 200's own base-I/O image is not held separately; that it is this one is inferred from one IP27 PROM payload serving both machines. Would be settled by a flash dump from an Origin 200 compared against `io6prom.bin`; none is held. |
| Origin 300, Origin 3000 (IP35), IP35 PROM 6.210 | The base-I/O PROM nested in `ip35prom.payload.bin` (`io7prom.bin`, SHA-256 `f903b3ce33b8`, link base `0xc000000013000000`) has the same structure: type-0 test `0x13098f18`, compare `0x130990c4` to `0x13099100` (strings at file offset `0x107dd0`), `c9` routine `0x13096cdc`, MODE SELECT sender `0x13051cd4` with its error-recovery call gated on type 5 (`0x130517b0` to `0x130517bc`) and an open-path call at `0x130524ac`. | as IP30 | as IP30 | software expectation (disassembly) for the IO7 PROM. Base-I/O PROMs of the Origin 350, Tezro and Fuel (IO9, Fuel's own) and the Origin 3000's IO8 are not held: unknown. |
| Indy, Indigo2 (IP22) | PROM not held. | unknown | unknown | unknown (Usenet posts only) |

### The `c9` vendor command

What `c9` does at the hardware level is **unknown**. Two shipped IRIX 6.5.30 programs also send it. `scsicontrol` has a
routine (`0x10002d14`, called from `0x100040d4`) that builds a 10-byte CDB with opcode `c9`, bytes 1 to 8 zero and byte 9 (the
control byte) `0x80`, or `0` when its argument is 1, sends it with no data phase, and on failure the caller prints "revert to
cdrom fails" (software expectation, disassembly of the 6.5.30 binary). The binary's usage text lists "-C (cdrom mode)"; which
option sets the argument was not traced, so that this routine is that option's only path is not shown. `mediad`'s CD-ROM device module sends `c9` for its Toshiba classes (`0x01cf3164`).
Together with Seastrom's 1996 post that a Toshiba XM-3501TA comes up as a disk until a program puts it "in CD-ROM mode",
the reading is **inferred**: `c9` switches a Toshiba drive from a disk personality (type 0, 512-byte blocks) to its CD-ROM
personality. The PROM sends it only to a unit already reporting type 0.

### IRIX 6.5.30 and 6.5.22

Kernels read: the installed IP27, IP30 and IP35 kernels of both releases. Userland read: `mediad` (`/usr/etc/mediad`,
SHA-256 `a2895dbbc296`), its CD-ROM device module under `/usr/lib` (`caecab09eef4`) and `/usr/sbin/scsicontrol`
(`02583d3b76a4`), from an installed 6.5.30 system disk. No installed 6.5.22 userland is held.

| Component | Use of the vendor or product text | Rating |
|---|---|---|
| SCSI disk driver, kernels of both releases | A substring search of the INQUIRY text for four names: `CDROM`, `CD-ROM`, `CD ROM`, `DVD-ROM`. No Toshiba, Sony or Matsushita drive name is matched in the CD-ROM path: the only `Toshiba` strings in the 6.5.30 IP30 and IP35 kernels are two company-name table entries; the IP27 kernel and all three 6.5.22 kernels have none. A separate lookup over four vendor names `TEAC`, `INSITE`, `IOMEGA  Io20S`, `SyQuest` compares at INQUIRY byte 8 (same four names in all six kernels; 6.5.30 IP30 routine `0xa800000020094694`, called at `0xa800000020095f1c` just before the type test); what its result changes was not traced. The text test has three call sites in each kernel (6.5.30 IP30 `0xa80000002008e890`, `0xa80000002009636c`, `0xa80000002009be78`). `TOSHIBA CD-ROM XM-5701TA` contains `CD-ROM` and passes; a text with none of the four names fails whatever the vendor. | software expectation (disassembly) for the four names, the three call sites in all six kernels and the vendor table; call-site behaviour read in the 6.5.30 IP30 kernel only; effect of the vendor lookup unknown |
| the same, what a pass changes | At the inquiry call site (`0x2009636c`) a unit reporting type 0 whose text passes is rewritten as a removable type-5 unit before the driver classifies it. At `0x2008e890` a pass stores a pointer to a kernel-global table in the unit (offset `0x480`) and a fail stores zero. At `0x2009be78` the result sets bit 0 of a per-unit flag byte. A unit already reporting type 5 is a CD-ROM either way; a type-0 unit with failing text stays a disk. | software expectation (disassembly) for what each site writes; what the table pointer and the flag bit then do is unknown |
| `mediad` 6.5.30 | Picks a device library by the kernel's inventory class and type (9, 5: SCSI CD-ROM), not by text; the CD-ROM module classifies the text itself (next row). Fallback names "Unknown CD-ROM Device" and "Unknown Device". The 1995 message "Unknown CDROM brand ... may not function" is absent from `mediad`, its client library and the CD-ROM module (absence of the strings; code read only at the selection and the module). An unlisted text gets the generic class and no warning. | software expectation (disassembly) |
| `mediad` CD-ROM module 6.5.30, `0x01cf2220` onward | Prefix match (`strncasecmp` over the prefix's length) of the raw text against eight prefixes: `TOSHIBA CD`, `TOSHIBA CD-ROM XM-5401`, `SONY    CD`, `MATSHITACD`, `HITACHI DVD-RAM`, `TOSHIBA DVD-ROM`, `MATSHITADVD-RAM`, `TEAC    CD-540E` (table at file offset `0x4000`). `TOSHIBA CD` with INQUIRY version 2 is refined to class 3 if it also matches the `XM-5401` prefix and class 2 if not; with another version it is class 1. `TOSHIBA CD-ROM XM-5701TA` is class 2 when its version byte is 2 (no XM-5701 entry). Classes 1 to 3 send vendor opcode `c4` in the routine at `0x01cf28ac` and `c9` at `0x01cf3164`; no other class reaches either. No match is class 0, which sends only standard commands: START STOP UNIT (`1b`) at `0x01cf2908`, MODE SENSE, READ CAPACITY. | software expectation (disassembly) for the table, classes and command bytes by class; **inferred** that the `0x01cf28ac` routine is the software eject; the INQUIRY version byte decides class 1 against 2 |

Consequences for a unit that reports type 5: no examined PROM keys behaviour on the vendor of a type-5 unit (vendor is
inert for boot, probe and block-size handling on every PROM held). The IRIX kernels match the vendor field against `TEAC`,
`INSITE`, `IOMEGA  Io20S`, `SyQuest` with an untraced effect. The text matters in two places under IRIX 6.5.30: the kernel
needs one of `CDROM`, `CD-ROM`, `CD ROM`, `DVD-ROM` in it if the unit ever reports type 0, and `mediad`'s CD-ROM module
turns a `TOSHIBA CD` text into vendor-command handling (`c4`, `c9`). Other real brand prefixes (`SONY    CD`,
`MATSHITACD`, `TEAC    CD-540E`) are also `mediad` classes with their own command sets.

## How OpenBSD handles the block length

OpenBSD's `cd_get_parms` takes the sector size from READ CAPACITY and sends no MODE SELECT (software expectation,
driver file). The OpenBSD sgi install CD carries a disklabel counted in 2048-byte sectors. After the Octane2 or Origin 200
PROM loads `bsd.rd` from the CD (selecting 512 on the way), the kernel's bus reset returns the drive to its power-on
length, so OpenBSD needs a drive that comes back at 2048: at 512 the label's partition does not fit the device and
mounting the CD fails (observed in emulator runs on 2026-11-14 against a modelled drive; guest-software behaviour, not a
drive measurement).

## Unknowns and what would settle them

- Unknown: whether SGI firmware on XM-5401/XM-5701 powers up at 512 or 2048; they answer as type 5, unlike the XM-3501TA's
  type 0. Settled by a captured INQUIRY, MODE SENSE and READ CAPACITY from a real XM-5401 or XM-5701 at power-on and after a
  switch, or a vendor drive manual for the XM series.
- Unknown: whether a unit attention after a media change resets the block length.
- Unknown: when the IRIX kernel sends its select (call sites known, conditions not read). On the emulator, IRIX 6.5.30's media daemon is what triggers selects: it sends MODE SELECT for 512 to each CD-ROM at boot and back to the length it found, and with the daemon disabled none reaches the drive (observed on the model, not on hardware). The disassembly above lists only standard commands for the daemon's generic class, so which of the daemon's paths or which kernel ioctl issues the select is not located; reading the daemon's CD-ROM module around its block-size handling would settle it.
- Observed on the model only: with the drive at 2048 and the daemon running, a raw read of a disc with neither an SGI volume header nor a known filesystem returns only its first quarter, because IRIX sizes the disc in 2048-byte sectors at open and counts that in 512-byte blocks after the daemon's select. Whether a real drive at 2048 does the same is inferred from the driver and daemon acting alike.
- Unknown: what the `0x200`-byte buffer holds at open on a CD, and so whether the length the PROM asks for is ever other
  than 512.
- Unknown: what `c9` does to a Toshiba or Sony drive reporting type 0, and what `c4` does to the Toshiba classes of `mediad`.
- Unknown: a real drive's reply to a block length other than 512 or 2048, to a MODE SELECT with PF clear or SP set, and to
  MODE SENSE after a refused MODE SELECT. Settled by the drive's published SCSI reference manual or a measurement.
- Would extend the vendor table: the IP22 PROM, the Origin 350, Tezro and Fuel base-I/O PROMs, and an installed 6.5.22
  `mediad` with its device library.
