# Tezro widgets: what sits at widget 0, 11, 12, 13 and 15, how many PICs a board has, and what the TI bridge carries

Question. On the Tezro (and the Origin 350 and Onyx 350 that share its node board), what part is widget 0, what are the
second PIC's part and crossbar, how many PICs does a one-processor board have, and what is behind the TI PCI-to-PCI bridge?
This page extends [tezro-widget-11.md](../../questions/tezro-widget-11.md), [tezro-io-topology.md](../../questions/tezro-io-topology.md)
and [tezro-ti-bridge.md](../../questions/tezro-ti-bridge.md), and adds what the owner's guides and the IX-brick guide say about a
PIC's own structure. It repeats nothing those pages settled. Slot and device numbers are in
[pic-option-connector-map.md](pic-option-connector-map.md).

Method: the guides 007-4377-001 (IX-brick, printed p. 67 and Figure 6-2), 007-4564-001 (Tezro tower, printed pp. 29, 32, 37 to 38),
007-4643-003 (Tezro rackmount, printed pp. 27 and 32) and 007-4566-001 (Origin 350, printed pp. 113 and 119 to 120), read as text
and as the rendered figure; the already-recorded PROM readings and published captures. No new binary was read and nothing was run.

## What a PIC contains, from the IX-brick figure. Established (guide figure), with the reading below inferred

Figure 6-2 of the IX-brick guide draws each PIC ASIC as one chip with **XIO ports labelled by letter and an internal "Port F"
that carries the two PCI buses**. The three PICs of an IX-brick are chained: the middle one has ports A and B facing the two
Crosstown2 XIO host connectors and ports C and D facing the other two PICs; each outer PIC faces the middle one on its own port D.
The guide says the three chips "support two XIO ports and six PCI-X buses".

Reading (**inferred**): the port letters are the hexadecimal crossbar link numbers 8 to 15 that the PROM walks (a letter names a
link, not a function: the IX-brick chains its PICs over ports C and D, where the Tezro hangs graphics on link 12). The Tezro facts
on record fit that reading with no exception:

| Port | Link | What the Tezro captures show there |
|---|---|---|
| A | 10 | the Bedrock ("HUB attached as widget 0xa", "link 10 is master") |
| B | 11 | the second PIC ("Found PIC at ...0b000000") |
| C | 12 | the VPro graphics board (graphics board at widget 12 in all thirteen inventory records) |
| D | 13 | the second XIO slot's DM3 video board (widget 13 in two records); the Tezro guide has two XIO slots, p. 29 |
| F | 15 | the PIC's own PCI bridge ("IXBRICK Bridge ... widget 15") |

So, on that reading (**inferred**), a PIC is an XIO crossbar with its PCI bridge on link 15, and the crossbar part the PROM calls
"XBOW Rev 3, on CBrick" at widget 0 is that PIC's crossbar face. The figure is of an Altix brick, where the PIC's host ports go to
SHub chips rather than a Bedrock, so only the PIC's own structure carries over. The shipped crossbar header glosses part `0xd100` as "PIC"
([devices/xbow/family.md](../../devices/xbow/family.md)), which is the only place a part number names a PIC, and the PROM waives the
link-15 presence check for exactly that part. Both are consistent with the reading; neither proves it.

## Answers

1. **Widget 0's part on a Tezro. Unknown among `0x0000`, `0xd000` and `0xd100`; `0xd100` is the supported reading (inferred).**
   Nothing new in the PROM or kernel separates them (the dispatcher accepts all three). The guide figure adds that a PIC is itself a multi-port XIO crossbar, which makes a separate classic crossbar chip ahead of it
   unlikely (inferred).
   An IRIX hardware-graph listing cannot settle it: the kernel names the crossbar vertex generically (`xtalk/0/xbow` in its
   strings), not by part. What settles it is a verbose PROM capture that prints widget 0's identification word, or the part
   number in a published diagnostic transcript. Not asked of hardware.
2. **The second PIC's part. Established that it is a PIC part; which of `0xd102` and `0xd112` is unknown.** The PROM prints
   "Found PIC" only for part `0xd102` or `0xd112` with manufacturer `0x24`, and does so at widget 11 (public capture).
   Either part is accepted on either head, so the PROM cannot tell which this is.
3. **The second PIC's crossbar. Inferred: it has one, behind link 11, and the host never addresses it as a widget 0.**
   The guide figure shows every PIC with its own port set, and an outer PIC reaches its host through its own port D into
   the neighbour's port. By that pattern the second PIC's uplink is its own port toward the first PIC's port B, and the host sees
   only the PCI bridge at widget 11. The PROM's explicit link 10 and 11 handling (`0x1fc4d65c`, recorded in the widget 11 page)
   would be where a second crossbar showed; whether it runs on a Tezro is still unknown. Settled by: a verbose PROM capture of
   the crossbar diagnostic on a two-PIC tower, or a board photograph naming the chips.
4. **PIC count on a one-processor Tezro. Inferred: one, at widget 15.** The one-processor tower interface board has four PCI-X
   slots in two buses and one XIO slot (007-4564-001 pp. 29 and 38); two buses are one PIC's two heads. The rackmount Tezro, a
   one-node enclosure with two buses of two slots and the PIC on a riser, shows the same count (007-4643-003 p. 32; Figure 2-4 on p. 27 draws one PIC). The two- and four-processor tower has eight slots in four buses (p. 38), which is two PICs, and
   its inventory shows widgets 11 and 15. No one-processor inventory record was found; the thirteen records are two- and
   four-processor boards.
5. **What the TI bridge carries. Inferred, and narrowed: it is the tower's I/O daughtercard side of the IO9, most likely the audio.**
   New: bus 1 of the tower has exactly one slot (the IO9), whereas bus 1 of the Origin 350 and the rackmount Tezro has two. On
   those boards device 2 of head 0 is the second slot (see the connector map); on the tower it is free, and it is the tower, not
   the IO9 part, that carries the bridge (existing captures). The tower guide calls the I/O daughtercard "an extension of the IO9"
   (p. 32), carrying the audio jacks, serial ports and PS/2 ports, and the rackmount guide shows audio as an optional card in bus 2
   instead. Together this places a bridge on the interface board's bus 1 where the second slot would be, feeding the daughtercard's
   audio. That the audio chip is the only thing behind it, and the chip's secondary-bus device numbers, stay **unknown**
   ([tezro-ti-bridge.md](../../questions/tezro-ti-bridge.md) has the IRIX enumeration path and what to look for).
6. **The other widgets. Established.** Widget 12 is the graphics board in all thirteen inventory records and the Origin 350 riser has a
   V12 slot (007-4566-001 p. 120; that this slot is widget 12 is **inferred**: the guide numbers no widgets); widget 13 appears in two records as a video board; widgets 8, 9, 10 (the Bedrock), and
   14 are never listed.

## What stays unknown

| Item | Route that would settle it |
|---|---|
| Widget 0 part | a verbose PROM capture that prints widget 0's identification word on a Tezro or an Origin 350 |
| Second PIC's part code and whether it has a visible crossbar | the same capture's link 11 words, or a board photograph |
| One-processor PIC count | one published inventory of a one-processor tower |
| Everything behind the TI bridge | an IRIX listing of `pci-x/0/2/`, or a published board photograph |

No physical read is proposed.
