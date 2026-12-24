# DM5 open questions

Every unknown of the [DM5 unit](README.md) with the smallest test. No hardware was contacted; each physical read needs the repository owner's agreement first.

| # | Unknown | Smallest test | Route class |
|---|---|---|---|
| 1 | What each command byte (0x98, 0x99, 0x9b, 0x9d, 0xa0, 0xa1, 0xa2, 0xa4, 0xa9) does inside the box, and the meaning of the combination block words in the payloads | the box's operating firmware, not in any held package; or a capture of the option port | missing source |
| 2 | Whether the control chip behind the DVI cables is the same device the HD GVO packets reach | the box's service documentation | missing document |
| 3 | Which of the dash numbers `030-1781-003`, `-004` and `-005` (resellers' lists, [identity](README.md#1-identity-and-role)) a given DM5 carries, and what differs between them; the SGI document that names the board | a published `hinv -m` or box photograph with the label | missing capture |
| 4 | The mapping from `dmconf`'s twelve formats to the block word that selects standard or high definition | read `dmconf`'s format table | software now |
| 5 | What the option card's clock part registers 0 and 5 select (the probe writes 0x10 or 0x20 to register 0 and flips bit 5 of register 5 by channel, so they route the port; whether the identity read of register 0 sees the same register is unknown) | the card's schematic or a port capture | missing document |
| 6 | Which Tezro, Fuel and Onyx 350 systems accept the DM5 | the DM5 compatibility list the guide refers to; not published in the guide | missing document |
| 7 | Which Discreet release's `dm5` preview needs which `dmconf` state, and what it does with no box | read Flame 9.x's video classes; the program binary is not among the media examined | missing binary |
| 8 | The probe's expected reply length rule (5 read as 10) | the box's firmware | missing source |
| 9 | Whether the VBOB reports lock or error through the reply read | only the presence probe and its drain read a reply; nothing reads one after a loader request; the reader exists in the kernel | none needed |

Tried and empty: a string search of the shipped IRIX 6.5.22 and 6.5.30 trees for `DM5` and `Denali` finds them only in the VPro kernel driver (`odyssey.a` and the IP30 kernel that links it), the VPro X module, and the tools `gfxinfo`, `gfxinit`, `sgcombine` and `dmconf`; no Video Library module and no `hinv` line.

Whether the TVO and DM5 reach one receiving device is inferred, not shown. Evidence both ways: the DM5 never sends the TVO's
`0xa4` pairs (2, 8), (4, 8), (2, 9) and (4, 0x0a), nor its `0x9a` and `0xa3` commands; the TVO path never sends `0x9d` or `0xa9`;
the flag byte differs; and the published flashing note says the box carries different firmware for the two products. The `0xa0` and
`0xa4` values the DM5 sends agree with the TVO's where both send them (compared case by case). The byte counts of the nine TVO
packets and the ten DM5 requests agree with their length bytes (recomputed). Both send `0xa1`: the TVO's comes from the host before an HD GVO
format load (`konal.so` 0x1465bdc) with the DM5's values. Established.
