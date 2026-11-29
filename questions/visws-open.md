# SGI Visual Workstation 320 and 540: open questions

Open points from the Cobalt, Lithium and platform pages ([platform](../platforms/visws/README.md),
[Cobalt](../devices/cobalt/README.md), [Lithium](../devices/lithium/README.md)). The only register-level source held is
the public Linux platform code; no BIOS image, NT driver or chip specification is held ([sources](../references/visws-sources.md)).
Each entry: question, routes tried, next route.

## Which Lithium bridge is bus 0

[missing source] Linux 2.6 takes bridge B's bus-number word as the PIIX4's bus and bridge A's as the other; the 2.4
scan reads only bridge B's word and scans bus 0 and that bus. An SGI engineer's post says "the second PCI bus,
normally bus one". Routes tried: all Linux versions read in full; no boot log with the printed bus numbers found in the
held news and mail archives. The NT HAL registers bridge B first and gives each handler the lowest unused PCI bus number, then writes that number into the bridge's bus-number word, so under NT bridge B is bus 0 and bridge A bus 1 (established for the HAL, second reading in [nt-hal.md](../software/visws/nt-hal.md#pci-numbering-and-resource-assignment)). What the firmware leaves in those words before an OS runs, and which numbering Linux sees, remain open. Next: a boot log from a real machine; a firmware read of those words.

## Cobalt timer pending bit

[missing source] Linux 2.2 and 2.4 clear the timer interrupt pending bit on every tick; 2.5 to 3.14 never do. Either the
pending bit self-clears or the later kernels never ran correctly. Routes tried: read the start-up and interrupt code of
every version. Next: a real machine, or the NT HAL's timer routine.

Update: the NT HAL's tick handlers (`halborg.dll` 1.3 `0x80014150`, `0x80014331`; the other builds by instruction search) write `0xfffffffd` to the status
register on every tick, so NT clears the bit itself, as Linux 2.2 and 2.4.37.11 do (`time.c` line 590). 2.6.23 and 2.6.39 acknowledge by masking and
rewriting the Cobalt entry and never touch the status register; with a level input that rewrite would re-deliver at once if the bit stayed set, so the bit or the line
drops on mask or acknowledge (inferred). Whether the bit clears with no software action at all is still unknown: the shipped software never leaves it
alone, and only a read of `+0x20` after a 2.6 tick, with the entry masked and unmasked in between, would show it
([Cobalt timer section](../devices/cobalt/README.md#timer-rate-reload-on-write-and-the-pending-bit)).

## Cobalt interrupt controller: in-service tracking, reset state, identification field

[missing source] Whether the controller keeps a per-line in-service state, whether it is enabled at reset, and where the
identification field of its id word lies. Linux's mask-before-EOI and enable-once sequence hides all three. Next: PROM or HAL,
or a boot log (the kernel prints the id word before and after enabling).

## Board type probe cannot return the 540's value

[missing source] The type expression masks the byte at port `0xfb2` with the port number, so after the shift the result can
never be 1; the 540 branch is unreachable as written (inferred from the text, same in 2.2 and 3.14). Next: a boot log
from a 540, or the PROM's own board-id use.

## PCI interrupt map for Lithium bridge B

[missing source] The 2.6 map sends bridge B's shared pins to lines 4 to 9 (the base of bridge A), with duplicate lines, and
leaves lines 13 to 15 unused; the 2.4 map is not in any tree held. Which pins really reach which Cobalt lines is unknown. Next: the NT HAL's
interrupt table; a card in a bus-B slot on a real machine, if any exist.

## Memory controller and frame buffer placement

[missing source] No Windows or Linux code programs bank decode: the NT HAL touches only the ECC enable, the page-policy bit and the error registers, and takes the graphics banks from firmware memory descriptors ([nt-hal.md](../software/visws/nt-hal.md#memory-banks-and-the-graphics-split)); the frame buffer's position is the first special-memory descriptor large enough. How banks decode and what the sixteen firmware-side bank registers hold are still unknown. Next: the PROM's memory programming, the specification.

## 320 revision 5 legacy interrupts in 2.6

[missing source] The 2.2 kernel disables the Super I/O's UART 1 interrupt on 320 revision 5, whose legacy devices reach
Cobalt directly; the 2.6 code drops that and the direct wiring. How revision 5 works in 2.6 is unknown. Next: a rev 5
machine running 2.6, or the 2.4 code for that board.

## Lithium: errors, type 1 decode across two bridges, the rest of the audio register file

[missing source] No code reads an error register; how configuration cycles pick a bridge, what the bridges decode for
memory and I/O, and the audio words other than the DMA control, configuration, pointer and counter registers (now confirmed by the NT driver) are unknown. The HAL gives each bridge a 64 MiB PCI memory window starting at PCI address `0x80000000` and an I/O half of `0x0000` to `0x7fff` or `0x8000` to `0xffff` (inferred from its static records, [nt-hal.md](../software/visws/nt-hal.md#pci-numbering-and-resource-assignment)), but no code says how the bridge decodes them. Next: PROM, the Lithium specification.

## Processor table producer

[missing source] The kernel reads a processor count and table at low physical memory that firmware leaves; nothing says
what writes them or when. Next: a PROM or the boot loader (also unknown, the memory-size field comes from it).
