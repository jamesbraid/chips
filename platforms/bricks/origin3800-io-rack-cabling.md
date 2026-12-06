# Origin 3800 I/O rack cabling: what the published figures show

This page records what the system diagram and the rack layout figures of the published Origin 3000 manuals show about which C-brick connector carries I/O, and where the first I-brick sits, and what they leave open. The rack rules, cable lengths and the plans for two to four compute racks are in [the size ladder](size-ladder.md#io-rack-rules).

Labels as in [AGENTS.md](../../AGENTS.md). The figures were rendered and read in an earlier pass and **not re-read for this page**, so every row is **inferred** at best (carried from a prior note; not re-read here), with the page references of that pass.

## Sources

- SGI, *System Cabling, SGI 3000 Series Systems*, preliminary classroom version `108-xxxx-PR2` (2000): Figure 1-2 (printed 1-6) and Table 2-1 (printed 2-19). Its section on I/O interface connections (printed 2-155) reads only "Information to be provided", so it has no I/O-rack cable table.
- SGI, *Origin 3000 Series Owner's Guide*, `007-4240-002`: Figure 12-9 (printed 222), with the rear panels in Figure 4-2 (printed 123, C-brick), Figure 5-3 (printed 132, I-brick) and Figure 6-2 (printed 141, P-brick).
- SGI, *Origin 3000 Series Technical Configuration Owner's Guide*, `007-4311-002`, Appendix C rack layouts (printed 94 to 97).

## What the figures show

| Question | Answer | Basis |
|---|---|---|
| Which C-brick connector carries I/O | The right-hand one, labelled XIO (II). The left one, LINK (NI), carries NUMAlink. | Figure 4-2 labels; the I/O cables in Figure 12-9 land on the right-hand connector |
| Which compute-rack C-brick an I/O brick reaches | One C-brick per I/O brick, one cable each. In the drawing the P-brick goes to the third C-brick from the top and the I-brick to the bottom C-brick (ninth from the top, above the power bays). | An example drawing with no rack or bay numbers: not a rule, not mappable to real racks |
| I-brick connector the cable uses | XIO 10, the right-hand one on the rear panel | Orientation match with Figure 5-3 (Fibre Channel bay on the right, XIO 10 at far right); the drawing itself prints no port label |
| P-brick connector the cable uses | XIO 10, the first of the two, between the first and second groups of PCI slots | Same orientation match, against Figure 6-2 |
| Bay of the first I-brick in an I/O rack | 20: the I-brick occupies units 20 to 23, the middle of five 4U positions (28, 24, 20, 16, 12). Only the middle position is labelled `I`; the other four read `I, P, X`. | Unit scale of the 128-processor and one-quadrant 512-processor layouts; the `I` is a layout rule, not a cable assignment |
| Second link of a dual-port I/O brick | Not drawn: each I/O brick shows one cable | Absence in the figure |

By the naming rule, the first I-brick of a 128-processor system's left I/O rack is `101i20`. That composes two figures; none prints it.

- `108-xxxx-PR2` Figure 1-2 draws the I/O rack with five 4U positions and the middle one (units 20 to 23) labelled `I`, which agrees with the configuration guide layout. It places I/O racks 101 and 102 (left) and 111 and 112 (right) at the ends of the first compute row, and 121, 122, 131 and 132 at the ends of the second. The other manuals' rack numbers differ ([size ladder disagreements](size-ladder.md#where-the-sources-disagree)).
- `108-xxxx-PR2` Table 2-1 gives the I/O cable as a 2 m cable from the C-brick XIO (II) port to the XIO 10 or XIO 11 port of an I-, P- or X-brick, in the same rack or an adjacent rack within 24 U. The table is titled "invalid information, needs updating", so the 24 U figure is unreliable.

## Not settled

- Which compute-rack C-brick, by rack and bay, a given I/O brick uses: none of the three documents prints a table of it, and the two C-bricks chosen in the example are not a rule.
- The Appendix C layouts show I/O rack contents without cables. `007-4311-002` printed 60 is blank, and the 512-processor figure on printed 59 was not read for cable detail.

## Sources

- The three documents above, by the printed pages named.
