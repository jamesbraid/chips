# O2: what sets the CPU's byte order at reset, and whether firmware can change it

Question answered: where the R5000, RM5200, RM7000 and R10000/R12000 in the O2 (IP32) get their byte order and mode bits at reset (CRIME, the PROM or a serial stream), whether firmware can choose little-endian for the next reset without changing hardware, and whether SGI ever ran the O2 little-endian.

Sources, in the repository's evidence order. (1) The public IRIX source tree (`irix-657m-src`): `irix/kern/sys/crime.h`, the O2 PROM's first-stage loader `stand/arcs/IP32prom/sloader/sl_csu.s` and its `1_NOTES`. (2) The shipped PROM 4.18 (image sha256 `11230c35…`, IRIX 6.5.30 media): the first-stage Config accesses were re-read for this page at flash `0xbfc0063c` and `0xbfc00650` (file offset `0x100` higher); the rest rests on [prom-sloader.md](prom-sloader.md), [prom-r5000.md](prom-r5000.md) and [prom-post1.md](prom-post1.md). (3) *CRIME 1.5 Specification*, revision 0.3 (2 June 1997): pin summary (section 2.1), section 5.3 (processor interface assumptions), the CPU interface control register in the section 5.9 register map (table 5-9), chapter 8 "System Initialization and Reset", section 9.2.5, and the revision notes. This specification describes the R10000/R12000 board only; it mentions the R5000 as a case CRIME 1.1 supported. (4) *NEC VR5000 User's Manual* (200104 edition, chapters 10 and 15.11; the manual the O2 pages use for Config bit numbers) and the *QED RM7000 data sheet*, revision 1.2 (boot-time mode stream, `BigEndian` pin). (5) *MIPS R10000 Microprocessor User's Manual*, version 2.0, chapter 8 (reset sequences, table 8-1) and section 14.14 (Config). Nothing was read from a physical machine.

Grades: **established**, **inferred**, **unknown**, as in [AGENTS.md](../../AGENTS.md). No little-endian O2 capture is held, so nothing here is observed.

## Short answers

| Question | Answer | Grade |
|---|---|---|
| R10000/R12000: where do the mode bits come from? | A 64-bit word in a serial ROM on the CPU module. CRIME clocks it out (`MODE_CLK` out, `MODE_DIN` in) at power-on and at every cold reset and delivers it to the CPU over SysAD. | established for the R10000 (CRIME 1.5 spec, chapter 8; R10000 manual 8.2, 8.3); the spec only anticipates the R12000 sequence is identical |
| R10000/R12000: which bit is the byte order? | Mode bit 15 (`MemEnd`, 1 = big-endian), which the CPU copies to Config bit 15. In the ROM the word is stored bit-reversed, so ROM bit 0 is SysAD bit 63 and the byte order is ROM bit 48. | established; the ROM bit number is arithmetic on the spec's "bit 0 read is SysAD bit 63" rule |
| R5000, RM52xx, RM7000: where do the mode bits come from? | The processor reads its own boot-mode stream on its `ModeIn` pin (bit 8 is byte order), and the byte order is that bit **ORed with the processor's `BigEndian` input pin**. Where the O2's module wires either is not in any held document. | established for the processor's behaviour; unknown for the board wiring |
| Is there a firmware-writable byte-order control? | None found. CRIME's byte-order bit (control register bit 8) is read-only, and CRIME has no data-out pin for the mode ROM. The PROM never writes any byte-order control and never reads the CPU's. | established for CRIME 1.5 and the PROM; unknown for CRIME 1.1 to 1.4 and the board's `BigEndian` strap |
| Can firmware choose little-endian for the next reset with no hardware change? | No path is known. For the R10000/R12000 there is no write path to the ROM at all. For the R5000 family the only candidate is the `BigEndian` pin or the ROM, and nothing held shows software reaching either. | established that no held source, spec or PROM does it; unknown whether an undocumented path exists |

## 1. R10000 and R12000 (CRIME 1.5)

- CRIME reads a serial ROM on the CPU board as part of the power-on and cold reset sequences. It holds 64 bits, "stored in big-endian bit format" so that humans can read it: ROM bit 0 is SysAD bit 63 of the mode word, bit 1 is bit 62, and so on. CRIME drives `MODE_CLK` and receives `MODE_DIN`; it has no pin that writes the ROM. Spec 8.5, pin list. Established.
- The mode word goes to the processor over SysAD: CRIME drives it, then asserts the grant, then the response-valid pulse (R10000 manual 8.2 and 8.3, which also say a cold reset can "alter the mode bits"). Established.
- The spec's mode-bit table 8-1 gives the recommended values, including bit 15 `MemEnd` = 1 (big-endian), `Kseg0CA` 3, `SCSize` 1 MB. Config bits 24:0 are taken straight from the mode bits at reset, so Config bit 15 (`BE`) is the mode bit (R10000 manual 14.14). Established.
- CRIME gets the byte order from the mode stream. The spec's `Big_Endian` input pin note says CRIME "now gets the Big Endian information as part of the R10K/R12K mode stream", so that pin "could be eliminated". The CPU interface control register bit 8, "Endianness", is read-only with no reset value; 1 = big-endian. Established (table 5-9; [devices/crime](../../devices/crime/README.md)).
- Cold reset can be started by software: control register bit 11 ("reset system with power-on reset", set by software or the watchdog, cleared by hardware). The spec says CRIME then performs the same sequence as a power-on reset, which includes loading the mode word (8.1, 8.3). The PROM and the kernel both use that store (first-stage loader, the hard-reset routine; [prom-sloader.md](prom-sloader.md)). Established. Soft reset (bit 10) is "NOT USED IN CRIME 1.5" and loads no mode word. Established.
- Who can change the ROM: the figure in chapter 8 shows a serial ROM with a programming-voltage pin and a chip-enable, the shape of a one-time-programmable configuration part. Whether the part on any shipped board can be rewritten in circuit is not stated. Inferred that it cannot be changed from software, since CRIME has no write pin; **unknown** what part is fitted.

So for an R10000 or R12000 module, byte order is set by the module's ROM, and software cannot alter the stream. Replacing the ROM is a hardware change.

## 2. R5000, RM52xx and RM7000 (CRIME 1.1 era)

The CRIME 1.5 spec is the only CRIME specification held. It says (section 9.2.5) the R10000 start-up "involves a protocol involving the SysAD bus rather than dedicated pins as in the R4x000 and R5K implementations", and (chapter 8, revision notes) that CRIME 1.1 supported a warm reset for the R5000 which 1.5 does not. So for these processors the stream is read by the CPU from its own `ModeIn`, not delivered by CRIME. Established for the spec's statement; inferred for the O2 module wiring.

- The processor side is documented: the R5000 reads a 256-bit boot-mode stream after `VCCOk`. Bit 8 `EndBit` gives the byte order. "Logically ORed with the `BigEndian` signal", which "allows the system to change the processor addressing mode without rewriting the mode ROM". If the pin is to decide, the ROM bit is programmed 0; if the ROM is to decide, the pin is grounded (VR5000 manual 10.3, 15.11, the pin table). "Software cannot change the endianness of the System interface"; the manual mentions only the reverse-endian bit, which reinterprets byte order inside the processor and leaves the interface alone. The RM7000 data sheet (rev 1.2) has the same mode bit 8 and pin. Established.
- A warm reset does not re-read the stream (same manuals). Established.
- CRIME 1.5 still lists a `Big_Endian` input pin that tells it which protocol the CPU speaks. That signal, and where the R5000 module gets its `BigEndian` and `ModeIn`, are board facts the held specifications do not give. **Unknown**; the route that would settle it is a schematic or module drawing of the R5000 and RM7000 CPU modules.
- The CRIME control register's byte-order bit is read-only in the 1.5 spec. For CRIME 1.1 to 1.4 it is the same register in the same header the kernel and PROM use; the read-only status of the older chips is **inferred** from that.

## 3. What the shipped PROM does

- The first-stage reset path (4.18 and 4.8) writes Config exactly once on its way in: it clears the K0 field (bits 2:0), ORs in 3 for cached noncoherent, and leaves every other bit as read (flash `0xbfc0063c` read, `0xbfc00650` write; file offsets `0x73c` and `0x750`, both re-read for this page). Established. The PROM does not touch only K0, though: the cache initialiser later clears `SE` (bit 12) at `0xbfc01b3c`, and on the RM7000 branch also bit 3 at `0xbfc01a64`; the POST code sets and clears `SE` ([prom-r5000.md](prom-r5000.md) tabulates every write). None touches bit 15, a read-only status bit on the R5000 (VR5000 manual, Config register fields). Established for 4.18 (and 4.8 for the K0 write).
- No code in 4.8 or 4.18 reads Config bit 15 on the live path or writes any byte-order control; no PROM routine flips byte order ([prom-r5000.md](prom-r5000.md), a search of every Config read site; no Config-read site in the first stage tests bit 15, re-checked for this page by listing every Config read in both images and the instructions after each). Established for the sites listed; absence from the whole image rests on that scan, and the one raw copy of Config in the firmware (a diagnostic save, not interpreted) is not followed further. Both images only; the other sixteen images were not read.
- So a processor that came up little-endian would run this big-endian PROM with wrong data byte order. Instruction fetch is unaffected because it is by word. Nothing in the PROM notices. Established that it does not check; the consequence is inferred.
- The PROM does have a hand-off for a program that wants to take over without a cold reset: a program that leaves a marker word and an entry address at the start of RAM and then triggers a soft reset or NMI is jumped to ([prom-sloader.md](prom-sloader.md), "Warm path"). That path keeps the byte order the CPU came up with. It is not a way to change it.

## 4. Evidence that SGI ran the O2 little-endian

- None in the held sources. The shared `endian` PROM command (the Indy and Indigo2 serial-EEROM byte-order writer) is excluded from the O2 build by its own conditional (`stand/arcs/lib/libsk/cmd/endian_cmd.c`), and the O2 PROM source's notes (`stand/arcs/IP32prom/1_NOTES`) record that it needed stand-in definitions and "may be" changed or left out. The O2 PROM has no such command. Established.
- CRIME's own design records point the other way. The specification's revision 0.2 notes (14 May 1997, from a design review of 30 April 1997) list "Remove Support for Little Endian" among the open items; the CRIME-to-MACE interface carries data "byte ordered in big-endian format" with no support for switching (spec 4.3.1.1). The earlier chip's `Big_Endian` pin shows that little-endian was at least a designed-in option for CRIME. Established as to what the documents say; the design intent is inferred.
- The R10000 manual notes that the load-linked address register is a read/write scratch register "used for NT compatibility", and the first-stage PROM uses it as its start-reason register. That is a hint at NT-era thinking, not evidence of an NT port: **inferred**, weak. An NT start-up that writes the warm-path marker is speculation on [prom-sloader.md](prom-sloader.md) and is not read in any source.
- The 1995 Usenet statement from SGI's John R. Mashey about "most SGI machines" having the little-endian machinery NT needs predates the O2 (it is on the [IP22 page](../ip22/reset-byte-order.md)) and names Indigo2, Indy and Indigo; it does not name the O2.

## 5. The R5000 mode stream in full, what the CRIME specification says about CRIME 1.1, and the module words

Added to answer what each O2 module type's mode stream holds, how the R5000 stream is laid out, whether CRIME 1.1 wired `Big_Endian`,
and which CRIME revision dropped little-endian support. Documents only. Grades as above, with the QEMU manual-page rating after each
(*established* for a published specification, *software expectation* for the stock PROM or IRIX, *inferred*, *unknown*). Nothing was
run and no hardware was read.

**The R5000 stream.** 256 bits read serially through `ModeIn`, clocked at SysClock divided by 256, bit 0 first, reserved bits scanned as zero.
Defined bits (VR5000 User's Manual, Table 10-1): 0 reserved; 1 to 4 block-write data pattern; 5 to 7 SysClock multiplier (2 to 8);
**8 `EndBit`**, 1 big-endian, ORed with the `BigEndian` pin; 9 and 10 non-block-write mode; 11 timer-interrupt disable; 12 secondary-cache
enable; 13 and 14 output-driver strength; 15 secondary-cache SRAM protocol; 16 and 17 secondary-cache size (512 KB, 1 MB, 2 MB); 18 Count
update rate; 20, 33 and 37 must be set on early silicon; 38 enables the 2.5 multiplier (VR5000A); 39 to 255 reserved and zero. The RM5271
data sheet's Table 4 has the same byte-order bit 8, the multiplier at bits 7:5 with a half-integer mode at bit 20, bits 17:16 as
system-configuration identifiers visible in Config. Established for those two parts, *established*; the O2's IDT R5000 and RM52xx parts have no
manual held here, so that their streams match is **inferred** (same core family), *inferred*. The processor data sheets say
the stream "could also be generated by the system interface ASIC" instead of a low-cost EPROM (RM5271 data sheet, Boot-Time Options): so
the source of an O2 module's stream is a board fact the processor documents leave open.

**What the O2's modules carry.** For the R10000 and R12000 the specification constrains the word: SysClkDiv 0 or 1, SCBlkSize 1 (32-word
blocks), PrcReqMax 3 (four outstanding requests) and CohPrcReqTar 0 (CRIME 1.5 section 5.3), plus the byte-order bit at mode bit 15 set for
big-endian (existing sections). Established, *established*. The actual 64-bit word of each module type, and the R5000, RM52xx and RM7000
module streams, are in no held document: **unknown**, *unknown*. Route: a module's ROM contents, the CPU-module schematic, or an
SGI hardware reference that lists the mode word per module (none held).

**CRIME 1.1 and the `Big_Endian` pin.** The specification calls the 17 pins "removed from CRIME 1.1 because no R5K/RM7K support": the R5000
system-bus check lines, `ValidIn`, `ValidOut`, `ExtRqst`, the secondary-cache control lines and `ColdReset_n` (section 5.2.4.2, printed
pp. 5-8 and 5-9). `Big_Endian` is not on that list and is still in the 1.5 pin list (printed p. 2-5), where a note says it "could be eliminated" because
CRIME now reads the byte order from the R10000 mode stream. So CRIME 1.1 had the pin: **inferred** (by omission from the removed-pin list),
*inferred*. How a CRIME 1.1 board wired it is **unknown**. The specification's reset chapter says CRIME 1.1 supported a warm reset for the
R5000 that 1.5 drops (section 8.1, established, *established*), and CRIME 1.1 had a cold-reset pin to the processor that 1.5 removed, so CRIME 1.1
probably sequenced the R5000's resets while the R5000 read its mode stream itself (section 2 above): *inferred*. CRIME 1.1 has ID `0xA`, revision 1; "Petty Crime" was revision
0 (specification, register ID table).

**Which revision removed little-endian support.** The specification's own revision notes list "Remove Support for Little Endian" as an
action item in the notes of the 30 April 1997 design review, recorded under version 0.2 (section 9.3), next to "remove reference to R5K / RM7K".
So the removal was planned as a CRIME 1.5 design change, relative to the CRIME 1.1 part the specification calls "the present part". Established for what the notes say,
*established*. The item is not marked done (the word OPEN on the line above belongs to the flow-control item), and the 1.5 register map still defines the read-only endianness bit (control register bit 8, 0 = little,
1 = big) and keeps the `Big_Endian` pin, so what a CRIME 1.5 does for a little-endian processor is **unknown**, not known to be unsupported.
Whether CRIME 1.2 to 1.4 exist as parts: nothing held says.

**The only possible authentic route for the O2.** A little-endian O2 needs a module whose mode stream says so: for an R5000-family module,
`EndBit` 0 in a rewritten mode ROM, or the `BigEndian` pin tied low with `EndBit` 0; for an R10000 module, a ROM word with bit 15 clear,
which CRIME 1.5 reads and delivers over SysAD (section 1). Neither is software-writable (above). Whether the CRIME 1.5 datapath then works is
unknown. That the owner's module has a replaceable ROM is a hobbyist report for another module (the existing table); the module photograph
is deferred. *Inferred* for the route, *unknown* for its outcome.

## What remains unknown

- How the R5000, RM52xx and RM7000 modules wire `ModeIn`, `ModeClock` and `BigEndian`, and whether the mode ROM is rewritable. Route: CPU module schematic or a continuity record; a physical read is not proposed.
- Whether CRIME 1.1 to 1.4 offer any software-writable byte-order control. Route: a CRIME 1.1 specification, not held.
- The part number and programmability of the R10000 module's mode ROM.
- The other sixteen PROM images' first-stage Config handling (inferred identical).
- Whether SGI built or tested any little-endian O2 hardware or software. None is held.

Sibling pages: [IP22 and IP24](../ip22/reset-byte-order.md), [IP30 (Octane)](../ip30/reset-byte-order.md).
