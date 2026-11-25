# O2: what sets the CPU's byte order at reset, and whether firmware can change it

Question. On the O2 (IP32), where do the R5000, RM5200, RM7000 and R10000/R12000 get their byte order and mode bits at reset: CRIME, the PROM, or a serial stream? Can firmware choose little-endian for the next reset without changing hardware? Did SGI ever run the O2 little-endian?

Sources, in the repository's evidence order. (1) The public IRIX source tree (`irix-657m-src`): `irix/kern/sys/crime.h`, the O2 PROM's first-stage loader `stand/arcs/IP32prom/sloader/sl_csu.s` and its `1_NOTES`. (2) The shipped PROM 4.18 (image sha256 `11230c35…`, IRIX 6.5.30 media): the first-stage Config accesses were re-read for this page at flash `0xbfc0063c` and `0xbfc00650` (file offset `0x100` higher); the rest rests on [prom-sloader.md](prom-sloader.md), [prom-r5000.md](prom-r5000.md) and [prom-post1.md](prom-post1.md). (3) *CRIME 1.5 Specification*, revision 0.3 (2 June 1997): pin summary (section 2.1), section 5.3, CPU interface control register (table 5-9), chapter 8 "System Initialization and Reset", section 9.2.5, and the revision notes. This specification describes the R10000/R12000 board only; it mentions the R5000 as a case CRIME 1.1 supported. (4) *NEC VR5000 User's Manual* (200104 edition, chapters 10 and 15.11; the manual the O2 pages use for Config bit numbers) and the *QED RM7000 data sheet*, revision 1.2 (boot-time mode stream, `BigEndian` pin). (5) *MIPS R10000 Microprocessor User's Manual*, version 2.0, chapter 8 (reset sequences, table 8-1) and section 14.14 (Config). Nothing was read from a physical machine.

Grades: **established**, **inferred**, **unknown**, as in [AGENTS.md](../../AGENTS.md). No little-endian O2 capture is held, so nothing here is observed.

## Short answers

| Question | Answer | Grade |
|---|---|---|
| R10000/R12000: where do the mode bits come from? | A 64-bit word in a serial ROM on the CPU module. CRIME clocks it out (`MODE_CLK` out, `MODE_DIN` in) at power-on and at every cold reset and delivers it to the CPU over SysAD. | established (CRIME 1.5 spec, chapter 8; R10000 manual 8.2, 8.3) |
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

- The processor side is documented: the R5000 reads a 256-bit boot-mode stream after `VCCOk`. Bit 8 `EndBit` gives the byte order. "Logically ORed with the `BigEndian` signal", which "allows the system to change the processor addressing mode without rewriting the mode ROM". If the pin is to decide, the ROM bit is programmed 0; if the ROM is to decide, the pin is grounded (VR5000 manual 10.3, 15.11, the pin table). "Software cannot change the endianness of the System interface." The RM7000 data sheet (rev 1.2) has the same mode bit 8 and pin. Established.
- A warm reset does not re-read the stream (same manuals). Established.
- CRIME 1.5 still lists a `Big_Endian` input pin that tells it which protocol the CPU speaks. That signal, and where the R5000 module gets its `BigEndian` and `ModeIn`, are board facts the held specifications do not give. **Unknown**; the route that would settle it is a schematic or module drawing of the R5000 and RM7000 CPU modules.
- The CRIME control register's byte-order bit is read-only in the 1.5 spec. For CRIME 1.1 to 1.4 it is the same register in the same header the kernel and PROM use; the read-only status of the older chips is **inferred** from that.

## 3. What the shipped PROM does

- The first-stage reset path (4.18 and 4.8) writes Config exactly once on its way in: it clears the K0 field (bits 2:0), ORs in 3 for cached noncoherent, and leaves every other bit as read (flash `0xbfc0063c` read, `0xbfc00650` write; file offsets `0xbfc0073c` and `0xbfc00750`, both re-read for this page). Established.
- No code in 4.8 or 4.18 reads Config bit 15 on the live path or writes any byte-order control; no PROM routine flips byte order ([prom-r5000.md](prom-r5000.md), a search of every Config read site; no Config-read site in the first stage tests bit 15, re-checked for this page). Established for 4.8 and 4.18; the other sixteen images were not read.
- So a processor that came up little-endian would run this big-endian PROM with wrong data byte order. Instruction fetch is unaffected because it is by word. Nothing in the PROM notices. Established that it does not check; the consequence is inferred.
- The PROM does have a hand-off for a program that wants to take over without a cold reset: a program that leaves a marker word and an entry address at the start of RAM and then triggers a soft reset or NMI is jumped to ([prom-sloader.md](prom-sloader.md), "Warm path"). That path keeps the byte order the CPU came up with. It is not a way to change it.

## 4. Evidence that SGI ran the O2 little-endian

- None in the held sources. The shared `endian` PROM command (the Indy and Indigo2 serial-EEROM byte-order writer) is excluded from the O2 build by its own conditional (`stand/arcs/lib/libsk/cmd/endian_cmd.c`), and the O2 PROM source's notes (`stand/arcs/IP32prom/1_NOTES`) record that it needed stand-in definitions and "may be" changed or left out. The O2 PROM has no such command. Established.
- CRIME's own design records point the other way. The specification's revision 0.2 notes (14 May 1997, from a design review of 30 April 1997) list "Remove Support for Little Endian" among the open items; the CRIME-to-MACE interface carries data "byte ordered in big-endian format" with no support for switching (spec 4.3.1.1). The earlier chip's `Big_Endian` pin shows that little-endian was at least a designed-in option for CRIME. Established as to what the documents say; the design intent is inferred.
- The R10000 manual notes that the load-linked address register is a read/write scratch register "used for NT compatibility", and the first-stage PROM uses it as its start-reason register. That is a hint at NT-era thinking, not evidence of an NT port: **inferred**, weak. An NT start-up that writes the warm-path marker is speculation on [prom-sloader.md](prom-sloader.md) and is not read in any source.
- The 1995 Usenet statement from SGI's John R. Mashey about "most SGI machines" having the little-endian machinery NT needs predates the O2 (it is on the [IP22 page](../ip22/reset-byte-order.md)) and names Indigo2, Indy and Indigo; it does not name the O2.

## What remains unknown

- How the R5000, RM52xx and RM7000 modules wire `ModeIn`, `ModeClock` and `BigEndian`, and whether the mode ROM is rewritable. Route: CPU module schematic or a continuity record; a physical read is not proposed.
- Whether CRIME 1.1 to 1.4 offer any software-writable byte-order control. Route: a CRIME 1.1 specification, not held.
- The part number and programmability of the R10000 module's mode ROM.
- The other sixteen PROM images' first-stage Config handling (inferred identical).
- Whether SGI built or tested any little-endian O2 hardware or software. None is held.

Sibling pages: [IP22 and IP24](../ip22/reset-byte-order.md), [IP30 (Octane)](../ip30/reset-byte-order.md).
