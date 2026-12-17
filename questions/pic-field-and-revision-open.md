# PIC fields and revisions: open points

Open after adding the field layouts and the revision table to [devices/pic/README.md](../devices/pic/README.md).
Each entry: question, routes tried, next route.

## PCI-X error group location

[missing source] SGI's 2.4-era PIC header lists the PCI-X error address, attribute, data and read-request-timeout registers
at 0xe0 to 0xf8, while its own structure, SGI's v5.3 `struct pic` and the IRIX code (0x600 to 0x630) place them at 0x600
and up, with the timeout at 0x638. Routes tried: both headers, the IRIX census, which reaches no site at `+0xe0` to `+0xf8` on a PIC in the three images it covers (the 2.4 SN2 error
code reaches the group through the fields at 0x600, and the 0xe0 macro names are used by nothing in that tree; the SN2 SAL runtime was not searched). Next: a PIC datasheet, or a read of 0xe0 to
0xf8 on a running chip (needs the repository owner's approval; the registers are read-only error holders, but the PIC
page's rules on physical reads apply).

## Which silicon revision an Altix PIC is

[missing source] The SN2 Linux provider never reads the identification register and the SN2 PROM reading (inferred) compares only the low
twelve bits and the part number. No manual states a revision. Routes tried: Linux v5.3 provider files, the SN2 PROM
reading, the Altix 350 guides. Next: a boot log from an Altix 350 that prints the widget identification, or the PROM's
bridge discovery output.

## Whether SN2 firmware applies the revision-1 workarounds

[missing source] The Linux kernel does not apply the erratum workarounds that IRIX and the 2.4-era driver apply on revision 1.
A revision 1 part on an Altix would need firmware to apply them. Routes tried: Linux v5.3 files. Next: read the SN2 PROM's
bridge setup for the response-buffer constant 0xf000f and the 0x750 timeout, with a PROM image.

## What the SN2 PROM page calls part 0xd112

Resolved. Part 0xd112 is the PIC's second bus, not the TIOCP: the SGI header names it so, IRIX `pic_attach2` accepts both 0xd102 and 0xd112
as PIC, and the SN2 PROM's accessors classify them as type 2 (PIC) and 0xe000 and 0xe010 as type 3 (TIOCP)
([PIC page](../devices/pic/README.md), [SN2 PROM boot sequence](../software/firmware/snprom/boot-sequence.md)). The remaining
point, that the TIOCP numbers 0xe000 and 0xe010 rest on IRIX use alone, is inferred.

## Reset values

[missing source] Only the interrupt enable register has a stated reset (zero, header comment). The control, request-timeout and Device 0 to 3
registers have values inferred from the PROM's self-test and the sibling XBridge specification, in
[the PIC page](../devices/pic/README.md); a sibling is a hypothesis, so the generated tables keep every other reset unknown. Which bits of Control
and Device(n) are writable is unknown. A PIC datasheet, or a read of a PIC no firmware has touched, would settle them.

## Control bit 21: the I/O page size or unknown

[software now] The IRIX attach sets control bit 21 unconditionally (devices/pic/README.md, attach step 7). The page reads it
as the I/O page size, 16 KiB when set, inferred from the SN2 Linux provider's use of the same bit. The Origin and Altix
comparison table grades the page-size row established, which is stronger than the inferred reading in the body.

- Reading A: bit 21 selects the 16 KiB I/O page. The Linux name is established in devices/pic/registers-extra.md
  (`CONTROL_PAGE_SIZE_16K`); that the IRIX attach's bit has the same meaning is inferred from it.
- Reading B: the meaning of bit 21 is unknown. Only the attach sets it.

Routes tried: the SN2 provider files, the IRIX attach routine. Next: the IRIX `pcibr.o` code that reads or writes bit 21
for a page-size choice, if any; otherwise a read of the bit's effect in an I/O mapping test.

## Width of the flush mask at record +2744

[software now] devices/pic/README.md calls the mask at record +2744 a "byte-wide word". The attach stores it with a 4-byte
store (`sw` at 0x854 of `pic.o`, the readings file) and the flush routine ANDs it with byte constants (0xd0, 0xcc, 0x88).

- Reading A: a 4-byte field, since the attach stores it with a word store. The byte-wide tests are then a choice of the code.
- Reading B: a byte-wide field, with the word store writing bits above the byte that nothing here reads.

Routes tried: the attach readings and the flush readings. Next: trace the source register of the store at 0x854 and the
load width at the flush's mask test (`0x13b4`).
