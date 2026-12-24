# TVO placement: pipes, systems, cabling, identity

All of this is read from published documents and captures, or from what the shipped software does. No hardware was used.

## 1. On the pipe

| Fact | Value | Grade |
|---|---|---|
| Position | a daughterboard on the DG5-2. The DG5 is "always placed in the rightmost graphics board slot in each board set (pipe)" of a G-brick; the option rides on it | established (007-4264-002 p. 43) |
| Pipe types | the DG5-2 of an InfiniteReality3 and an InfiniteReality4 pipe. The IR4 addendum lists the DG5 of at least two channels | established (007-4264-002 p. 43; IR4 addendum, [gbrick.md](../../platforms/bricks/gbrick.md)) |
| Not DG5-8 | the diagnostic refuses "DG5-8 + TVO"; the X module requires a two-channel display board | established |
| Not first-generation Onyx | the combination checker refuses a TVO on class 0 targets | established |
| IR2 on an Onyx2 | the guides held list DG5-2 options for the Onyx 3000 graphics guide only; no source says a TVO fits an Onyx2 IR2 pipe. The GVO option reads identity option type 6 (established: the firmware takes bits 21-19 at `0x0c01dd38`, and its option table at file offset 0x41618 gives type 6 to the GVO ids 0xc6, 0xc7 and 0xe6); no Onyx2 identity word is held, so the Onyx2 reading of this value is unverified | unknown (TVO on Onyx2) |

## 2. By host

| Host | What is known | Grade |
|---|---|---|
| Onyx 3000 series (G-brick) | Table 2-1 lists the TVO (HD-GVO) daughterboard for the DG5-2. A published two-pipe IR3 Onyx 3000 listing titled "with HD-GVO" puts one pipe behind the I-brick (`Ibrick/xtalk/11`, Ktown2 part 030-1593-001 rev H) and one behind the X-brick; which pipe carries the option is not stated in the lines held | established (007-4264-002); established (title only) |
| Onyx 350 | a published IR4 capture lists a Ktown2 and GE16-4 at `IXbrick/xtalk/10` and `gfxinfo` printing "TVO option detected", one TVO record part 030-1511-004 rev C, DG5-2 030-1242-001 rev K and two RM11 boards, one channel at 1920x1200. The owner says the pipe sat in a G-brick | established ([onyx350-fitment.md](../../platforms/ip53/onyx350-fitment.md)) |
| Onyx2 | see above | unknown |
| Octane2, Fuel, Tezro | a VPro host has no InfiniteReality display generator; the VPro counterpart is the DM5 on its Dual Channel Display option | established (the boards differ) |

The widget through which the pipe attaches is the Ktown2, not the TVO: the TVO has no widget of its own and no PIO window.

## 3. Cabling

- **Established** (007-4636-001 steps 10 and 3): the VBOB is connected to the DG5-2/TVO board set with **TMDS cables** (plural in the guide; no count is given).
- **Established** (007-4243-003 p. 8, p. 9): the VBOB takes an optional dual-link TMDS input, outputs dual-link serial digital SD and HD on BNC connectors, and has HD and SD genlock BNCs; the DVI option is "sometimes included" when bought with HD GVO or DM5.
- **Established** (007-4636-001): a VBOB shipped from manufacturing, or spares for the DMediaPro DM5, carry firmware for the DM5; a spare for HD GVO must be flashed. VBOB 013-2746-004 or later when shipped as an HD GVO spare. The flash runs through the DM3's LVDS link (the XT-DIGVID) or through the TMDS cables alone, 15 to 20 minutes.
- **Inferred:** the serial control channel to the box (display-bus 0xa000, slave 0xee for writes, 0xef for reads) travels in the TMDS cables' DDC wires, because the same bus carries the monitor's DDC channel on the base board and the published procedure flashes the box through the TMDS cables with no other control cable. Not shown by any held source.

## 4. Identity records

| Record | Value | Grade |
|---|---|---|
| Identity word, bits 21-19 | 3 | established; inferred for the example word `f9191002` (bits 21-19 decode to 3; the capture it came from is unknown, see below) |
| Option mask (as reported to the X module) | 0x40; the firmware's id table has a separate board-type mask, 0x7e | established |
| One-wire name and part | TVO; 030-1511-XXX (rev C, dash 004 seen) | established |
| `gfxinfo` | "TVO option detected" (also in the published flashing note) | established (007-4636-001 p. 1) |
| Hardware inventory (`hinv`) | no line | established |
| Marketing code | "TVO (HD-GVO) daughterboard" | established (007-4264-002 p. 43) |
| VBOB part | 013-2746-004 or greater for HD GVO spares | established (007-4636-001 p. 1) |

- **Unknown: which capture the word `0xf9191002` came from.** The reverse-engineering notes attribute it to an Onyx 350
  capture (the entry above). A second note attributes `0xf9191002` and `0xf9391002` to an Onyx 3000 capture, pipes 0
  and 1; the second word's bits 21-19 decode to 7, not 3, so if that attribution is right pipe 1 carries a different option (inferred from the decode; the option 7 meaning is not held). The word is left out of any contract until a capture says which. Settled by the full `hinv -vm` or `gfxinfo -vv` text
  of each source capture.

