# DM5 placement: hosts, the VBOB, cabling

## 1. Hosts

| Host | What is known | Grade |
|---|---|---|
| Octane2 with VPro V12 | the VPro board is in the Octane2's XIO graphics position; the DCD is a daughterboard on the V12; the DM5 needs both. The V10 is not enough ("a V12 (or higher)") | established (007-4515-001 p. 1, 007-4480-001 p. 35 via the VPro notes) |
| Fuel, Tezro (tower and rackmount), Onyx 350 InfinitePerformance | the VPro notes record the DCD as available on the V12 of these systems (Tezro rackmount guide p. 32, Onyx 350 guide pp. 5 and 73-79). No held document says the DM5 is offered for each; the DM5 guide says not every VPro workstation may be upgraded | established (the DCD); unknown (the DM5 on each) |
| Systems with no DCD | a VPro without the Dual Channel Display option cannot use the DM5 | established (007-4515-001 p. 1) |
| Onyx2, Onyx 3000 and Onyx 350 InfiniteReality | the DM5 is a VPro option; those pipes use the TVO (HD GVO) instead | established (the boards differ; see the TVO unit) |

There is no slot, widget number or XIO position for the DM5 itself: it sits in the VBOB, a 2U chassis shipped for a rack or the table top.

## 2. Cabling (007-4515-001 pp. 5-7, established)

1. White 2-meter DVI cable: DCD DVI (L) to DM5 `DVI IN 0`.
2. Black 2-meter DVI cable: DCD DVI (R) to DM5 `DVI IN 1`.
3. For genlock: a BNC from the genlock "T" connector (nearest DVI (L)) to the VBOB's "Timing Out"; the other side of the "T" is terminated with 75 ohms.
4. DVI-to-HD15 cable (DCD kit): DM5 `DVI OUT` to the workstation monitor.
5. Video: from the VBOB's HD OUT or SD OUT BNCs; an external reference goes to the VBOB's HD or SD genlock BNCs with the other connector terminated.

The original 13W3 monitor connector of the VPro board is covered and not used with the DCD. The VBOB must be powered before the output
starts; if it was not, the graphics must be restarted (`stopgfx`, `startgfx`) and the output restarted with `dmconf`.

## 3. Identity records and the probe

| Record | Value | Grade |
|---|---|---|
| The option card's identity | register 0 of the two-wire device at 7-bit address 0x1f of the option port; a low nibble of 3 means a dual-channel card (`odsyInitDBE`, re-read in IRIX 6.5.30 `odyssey.a`). The clock part the probe switches uses the same address on the same port, so it is the same device (inferred) | software expectation |
| Control chip presence | a probe on the option port: three bytes 2, 0, 0x40 to 0xee, then a reply whose first byte is 10; the result is a word in the kernel's board record. Sequence in [the interfaces](README.md#2-interfaces) | software expectation (re-read) |
| `gfxinfo` text | "DM5 attached to Dual Channel %d"; the guide prints "DM5 connected to port 0" | software expectation; established |
