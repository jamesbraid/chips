# TVO open questions

Every unknown of the [TVO unit](README.md) with the smallest test. No hardware was contacted; each physical read needs the repository
owner's agreement first, and none is proposed: every row names a document, capture or software route that needs no hardware.

| # | Unknown | Smallest test | Route class |
|---|---|---|---|
| 1 | What the breakout box does with each command byte (0x98, 0x99, 0x9a, 0x9b, 0xa0, 0xa2, 0xa3, 0xa4), and the meaning of the zero or one byte after the length | the box's operating firmware, not in any held package (`vbob` ships only boot and flash images); or a bus capture | missing source |
| 2 | How the board configures itself with no logic download, and its clock programming | a netlist, board photograph or configuration-device dump of part 030-1511; for the clock words, the video-output chip's PLL register description, or a trace of the diagnostic's option clock routine against a model | missing source |
| 3 | Whether a TVO fits an Onyx2 IR2 pipe | an Onyx2 or DG5-2 hardware guide table of option boards, or a capture with option type 3 on an IR2 pipe | missing document |
| 4 | Which Onyx 3000 pipe of the published two-pipe capture carries the option | the full `hinv -vm` of that post (the held lines omit the option record) | missing capture |
| 5 | The meaning of data format codes 3 to 9. The values the format loader writes to the pixel mux low bits are recorded in [registers.md](registers.md); what they select is inferred | the X module's data-format request caller and the format table it reads (`konal.so` is stripped and position-independent; its strings `DataFormat` and `GetDataFormat` are at `.rodata` offsets `0x189960`, `0x18e028`, `0x18e038`; the callers were not located) | software now |
| 6 | Whether the 625-line load fails. Partly settled (established, strings of the X module `konal.so` against the 6.5.30 media): the module carries the name `HDGVO_720x576_5994i.vfo`, and the media's 625-line file is `HDGVO_720x576_50i.vfo`, so an exact-name open of the module's string finds no file; the module's other ten names match the media's other ten files. Whether the module opens that string, or maps it to the real file first, is not read | a trace of a 625-line `hdgvo` load, or the module's load routine (stripped; the string is at `.rodata` offset `0x197a14`, reached through the global pointer table, not yet followed to its caller) | software now |
| 7 | Who sends the reply request (display request 92; the [monitor-data read](guest-software.md#request-80-monitor-data-read) is request 80) and what the reply bytes mean | the X module's callers of the VBOB reply request (`konal.so` is stripped; not located) | software now |
| 8 | The part name of the controller at 0xa000 ([it matches the PCF8584](guest-software.md#controller-register-selects-and-the-pcf8584-match)) | a board photograph or netlist | missing document |
| 9 | Whether the serial channel rides in the TMDS cables | the cable pinout of the TVO output, or the board's schematic | missing document |
| 10 | Which Discreet release's `hdgvo` preview opens which channel, and what it does with no option | read the Inferno 6.2.5 video classes; the program binary is not among the media examined | missing binary |
| 11 | The `TOI` option's role inside the box (TMDS to SDI conversion is inferred from the guide) | the box's service guide or the TOI part's documentation | missing document |
| 12 | Whether the HD GVO output locks to anything the host can read | no shipped software reads lock or error bits for the TVO; the X server lock handler reads video chip 1 only | none needed |
| 13 | The VPro option port controller's register set, and a driver for the XT-HDIO (identity only is on its own page) | the controller's datasheet or a driver | missing document |
| 14 | What device answers the monitor-data read at 7-bit address 0x4d | the box's operating firmware or a cable pinout | missing source |

Tried and empty: a string search of the shipped IRIX 6.5.30 trees (kernel, X modules, tools, firmware and format files) for
`TVO` and `HDGVO` finds the board only in `gfxinfo`, `gfxinit`, `setmon`, `ircombine`, `irsaudit`, the four X modules, the microcode and the format files, never in the
kernel or `hinv`. The Library search for TVO and HD GVO documents found only 007-4264-002, 007-4636-001 and 007-4243-003.

Whether the TVO and DM5 reach one receiving device is inferred, not shown. Evidence both ways: the DM5 never sends the TVO's
`0xa4` pairs (2, 8), (4, 8), (2, 9) and (4, 0x0a), nor its `0x9a` and `0xa3` commands; the TVO path never sends `0x9d` or `0xa9`;
the flag byte differs; and the published flashing note says the box carries different firmware for the two products. The `0xa0` and
`0xa4` values the DM5 sends agree with the TVO's where both send them (compared case by case). The byte counts of the nine TVO
packets and the ten DM5 requests agree with their length bytes (recomputed). Both send `0xa1`: the TVO's comes from the host before an HD GVO
format load (`konal.so` 0x1465bdc) with the DM5's values. Established.
