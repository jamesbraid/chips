# AIC-7880 registers, bits and messages used by the O2's software

Which chip registers, bits and SCSI message bytes the O2's sequencer programs and host drivers use. It is the list a model
needs before it can refuse an access as unused. Register names and offsets are chip offsets as in
[registers.md](registers.md).

"No" on this page means the whole program, or every host access of the driver, was decoded and none does it. It says
nothing about other drivers (Linux, OpenBSD, NT) or other PROM releases.

## Accesses asked about

| Access | Used? | Where (all established) |
|---|---|---|
| `SXFRCTL0` `DFPEXP` (bit 6), `SCAMEN` (bit 2) | no | every write by either sequencer program and either driver was decoded; none sets them |
| `SXFRCTL1` bit 7 (`BITBUCKET`) | yes, host only | set in the data-overrun path and then restored: IRIX `him.o` `0x5b4` and `0x5dc`; PROM `0x8101b3b8` and `0x8101b3f4` |
| `SXFRCTL1` bit 6 (`SWRAPEN`) | no | |
| `SIMODE0` `ENSELINGO` (bit 4), `ENSWRAP` (bit 3), `ENDMADONE` (bit 0) | no | the sequencer never touches `SIMODE0`; the drivers write only 0 and the value they read before writing 0 |
| `SIMODE1` `ENATNTARG` (bit 6), `ENPHASECHG` (bit 1) | no | no write by any of the four sets them |
| `DFCNTRL` bit 7 | no | see [DFCNTRL values](#dfcntrl-values); the drivers write only `0x01` |
| Host writes to `DSCOMMAND1` (`DSLATTIME`, `0x85`) | no | neither driver reads or writes `0x85` |
| Message `0x05`, initiator detected error | yes, host only | IRIX `him.o` `0xf14`; PROM `0x8101bc0c` |
| Message `0x09`, message parity error | yes, host only | IRIX `him.o` `0x1b1c`; PROM `0x8101c4e8` |

## The IRIX sequencer program

The IRIX 6.5.30 IP32 interface module (`adphim.a`, member `him.o`, symbol `Seq_01`) holds a 1,708-byte image, 427
instructions, SHA-256 `b8c18a7a66b0d3d6f0e8fa288ada8c6767a01858bc50d4452c708aa365c9a1b0` (established). The bytes also
match the sequencer array in the public IRIX 6.5.7 source. The loader patches no byte of this program (established:
`Ph_LoadSequencer` at `him.o` `0x1c8` copies the array; the per-target patch offset for this program is 0 in the source).

The listing comes from `retools/tools/ucode/ucodedis.py --isa aic7xxx`; all 427 words decode. Addresses below are
instruction numbers in hex. In the instruction set an immediate of 0 means "use the accumulator", so
`and DFCNTRL, ALLZEROS, A` writes 0.

### Registers the list asked about

| Register | Offset | Sequencer use (all established) |
|---|---|---|
| `SCSISEQ` | `0x00` | writes `0x5a` (005, 053) and `0x12` (059); tests bit 6 `ENSELO` (00a) |
| `SXFRCTL0` | `0x01` | read-modify-write only: or `0x18` (051), or `0x08` (0f4), or `0x02` (133), or `0x1a` (13f), or `0x20` `FAST20` (145), and `0xf7` (0ed), and `0xdf` (171) |
| `SXFRCTL1` | `0x02` | not touched |
| `SCSISIGI` read, `SCSISIGO` write | `0x03` | write `0xf0` (033); write `SCSISIGI` and `0xe0` (167); read the phase bits into the accumulator (168); test bit 6 (0b5) |
| `SCSIRATE` | `0x04` | written from a per-target scratch byte (146) and with 0 (170); compared with `0x8f` (073, 084); bit 7 tested (0bd) |
| `SSTAT0` read, `CLRSINT0` write | `0x0b` | clear writes `0x20` (024) and `0x40` (05c); status reads test `0x40` (008, 054, 05b), `0x20` (009, 023), `0x04` (089, 08b), `0x01` (0bc) |
| `SSTAT1` read, `CLRSINT1` write | `0x0c` | clear writes `0x08` (021, 058), `0x20` (052), `0x40` (074, 07e, 082), and `SSTAT1` or `0x40` (0ec); status reads test `0x10` (08a, 0bb, 0bf), `0x01` (0be, 165), `0x04` (166), `0x09` (174), `0x08` (175) |
| `SIMODE0` | `0x10` | not touched |
| `SIMODE1` | `0x11` | read-modify-write only: and `0xf7` (006, 172), or `0x08` `ENBUSFREE` (022, 05a) |
| `SBLKCTL` | `0x1f` | not touched |
| `SEQCTL` | `0x60` | not touched |
| `DFCNTRL` | `0x93` | see [DFCNTRL values](#dfcntrl-values) |
| `QINFIFO` | `0x9b` | read into `SCBPTR` (00f) |
| `DSCOMMAND0`, `DSCOMMAND1` (`DSLATTIME`), `0x86`, `HCNTRL` | `0x84` to `0x87` | not touched |
| reserved | `0x8f` | not touched; the two loops that fill `0x88` upward stop before it (15f, 18f) |

### Every other register it touches

| Register | Offset | Reads | Writes (value) |
|---|---|---|---|
| `SCSIID` | `0x05` | 04e, 04f | 04e (keeps low nibble), 04f (ors in the target from `SCB` byte 0) |
| `SCSIDATL` | `0x06` | 0d0, 115, 137, 164, 173 (the last four discard the byte, which takes it off the bus) | 067, 075, 0e9 (identify, scratch `0x39`), 06b (tag message, scratch `0x3c`), 0f3 (`SCB` byte 4) |
| `STCNT` | `0x08` to `0x0a` | 0fe, 100, 102; and copied by 0a3, 114 | 087 (low byte, `SCB` byte 2); 0ae and 163 (all three, from `HCNT`) |
| `SCSIBUSL` | `0x12` | 02a, 02b, 03b, 03c, 044, 0d3, 10a to 10e, 11e, 122, 129 | none |
| `SHADDR` | `0x14` to `0x17` | 12c, 12e, 130, 132; and copied by 113 | none |
| `SELID` | `0x19` | 02c | none |
| scratch | `0x20` to `0x2f` | 142 (one byte per target) | none |
| scratch | `0x30` to `0x33` | 13e | none |
| scratch | `0x34` to `0x40` | yes | yes (working variables) |
| scratch | `0x46` to `0x55` | 00c, 01d, 0d9 | 019, 01e, 0db |
| scratch | `0x56` to `0x59` | 0e0 to 0e2, 19e (copied to `HADDR`) | 0e0, 0e2 |
| `ACCUM`, `SINDEX`, `DINDEX`, `SINDIR`, `DINDIR`, `ALLONES`, `ALLZEROS` | `0x64` to `0x6d` | internal | internal |
| `FUNCTION1` | `0x6e` | 062, 119, 144 | 13d (`SCB` byte 0) |
| `HADDR` | `0x88` to `0x8b` | 094, 15c | 0ac, 12c to 132, 155, 15e, 17f to 184, 18e, 1a6 |
| `HCNT` | `0x8c` to `0x8e` | 094, 09a, 0ae, 163 | 0ac, 156 (`0x08`), 157 (0), 15e, 1a7, 1a8 (0) |
| `SCBPTR` | `0x90` | 010, 011, 02f, 031 | 00f, 017, 01d, 02e, 044, 04c, 055, 1aa |
| `INTSTAT` | `0x91` | none | `0x01` (07b, 17b), `0x02` (0e3), `0x11` (08f), `0x21` (028, 169), `0x31` (0ca, 107), `0x41` (0d4, 10f, 124), `0x51` (0e7), `0x61` (16f), `0x71` (135), `0x81` (048, 0e8), `0x91` (049) |
| `DFSTATUS` | `0x94` | 09d (`0x01`), 09e (`0x10`), 159, 18a, 198 (`0x08`) | none |
| `DFDAT` | `0x99` | 15e, 160, 18e | 195 |
| `QINCNT` | `0x9c` | 00e | none |
| `SCB` | `0xa0` to `0xbf` | yes | yes |

It touches no other register. In particular it never writes `QOUTFIFO` (`0x9d`): a completion is an `INTSTAT` write of
`0x02` (0e3) after the program has moved the result to host memory.

### DFCNTRL values

| Value written | Addresses |
|---|---|
| 0 | 050, 08c |
| `0x3d` | 088 |
| scratch `0x39`, built as `0x39` or `0x3d`, and `0xbf`, or `0x40` if scratch `0x34` is non-zero (0b4 to 0b9) | 0ba |
| `0x01` | 192 |
| old value and `0xc7` | 09f, 0c7, 152 |
| old value or `0x01` | 0a1 |
| old value or `0x0d` | 158, 189 |
| old value and `0xf7` | 15a, 18b, 199 |
| old value or `0x0a` | 197 |

No write sets bit 7. Reads at 09c, 0a0 and 153 test `0x04`, `0x08` and `0x38`.

### Indirect accesses

`SINDIR` and `DINDIR` reach the register named by `SINDEX` and `DINDEX` and then add one. The tables above include what
they reach. The index values are bounded by the code (established): the copy routine at 147 to 14d moves 3 to 7 bytes
between `SCB`, scratch, `STCNT`, `SHADDR`, `HADDR` and `HCNT`; the loop at 127 to 12a stores `SCSIBUSL` into scratch
`0x35` to `0x38`; the loops at 15e and 18e store `DFDAT` into `0x88` to `0x8e`, `0x88` to `0x8b` or `0xa0` to `0xbb`;
the loop at 195 sends scratch `0x3b` to `DFDAT`.

## The PROM sequencer program

PROM 4.18 (`ip32prom.image`) holds a 1,696-byte program, 424 instructions, at image offset `0x629d0` (address
`0x810596d0`), SHA-256 `41a35ffa9d41e9651705312d7257816fe872eaa27e81c503f5fdcbc36f2181ac` (established). The bytes match
the sequencer array in the public IRIX 6.5.7 standalone source.

It is the IRIX program with three instructions removed, at IRIX addresses 099, 09a and 0a1 (established: with branch
targets moved to match, all 424 remaining words are identical). Removed are a copy of `HCNT` into `SCB` bytes 16 to 18
(099, 09a) and `DFCNTRL` or `0x01` (0a1). So everything in the IRIX tables holds for the PROM program, except that row of
[DFCNTRL values](#dfcntrl-values) and the reads of `HCNT` at 09a. Subtract 2 from an IRIX address from 09b to 0a0 and 3
from one from 0a2 up to get the PROM address.

## Host drivers

The IRIX driver is the interface module `adphim.a` (`him.o`, `himd.o`, `himdopt.o`) under `adp78.o`. Its chip accesses
all go through `osm_inbyte` and `osm_outbyte`, 328 call sites, each traced to a register or a scratch byte; `adp78.o` and
the debugger module read only scratch bytes. The PROM driver (4.18) reaches the chip through `0x81025860` (read byte)
and `0x81025868` (write byte), 322 call sites, plus a few direct accesses at adapter set-up and in its polling loop. All established. The CPU address of
a chip register is its offset exclusive-or 3; the offsets below are chip offsets.

In the address columns a plain number is in IRIX `him.o`; `d:` is `himd.o` and `o:` is `himdopt.o`. PROM addresses omit the
leading `0x8101`, except those written in full. "old" is the value just read.

### Registers the list asked about, IRIX

| Register | Reads | Writes (value at address) |
|---|---|---|
| `SCSISEQ` `0x00` | 2454, o:b24 | 0 at 348, 3d8, 7f0; `0x01` `SCSIRSTO` at 7bc; old and `0xb7` at 2468 |
| `SXFRCTL0` `0x01` | 98c, 1ab8, 1c3c, 1c64, 25c4, 2d5c, 2e3c, 2e5c, 2ec8, 2f20 | `0x80` at 98; `0x12` at 3fc; old or `0x02` and `0xdf` at 9a4; old and `0xf7` at 1b10, 1c50; old or `0x08` at 1b2c, 1c74; old or `0x1a` at 25d4; old and `0xdf` at 2d70; old and `0xdf`, or old or `0x20` `FAST20`, at 2e80 |
| `SXFRCTL1` `0x02` | 5a0, eac, 1ac8, 2524, 26c4 | `0x06`, `0x07`, `0x26` or `0x27` at 424; old or `0x80` at 5b4; saved value at 5dc; old and `0xdf` at ec4, 1ae0, 26dc; old or `0x20` at ed8, 1af0; old and `0xe7` or the timeout select at 253c (`PH_Set_Selto`, which nothing calls) |
| `SCSISIGI` / `SCSISIGO` `0x03` | 53c, ab8, adc, af8, b60, b90, bac, e3c, f1c, f30, 1130, 199c, 2330, 27c4, 27d8, 2854 | 0 at 9dc; old and `0xe0` at 594; old or `0x01` at ad0, b84; saved value at b24, bd8; `0xa0` at e34, 1aac, 1c24, 23fc; `0xb0` at 16e4, 19cc; `0xe0` at 15e4, 1778; `0xf0` at dbc, 16a4, 1be4, 1df0, 201c, 203c, 2358, 23d0 |
| `SCSIRATE` `0x04` | none | 0 at ff4, 1158, 1200, 1e40, 2604; `0x80` at 1d84, 1f70, 2080; a computed rate at 149c, 22e4 |
| `CLRSINT0` `0x0b` | none | `0xff` at 3e4 |
| `SSTAT1` / `CLRSINT1` `0x0c` | 31c, 38c, 5c0, 640, 87c, 27f0, 2834, 2860, d:1f0 | `0x04` at 284c, 2874; `0x08` at cac, 2610; `0x20` at 378, 800; `0x40` at 1aa0, 1c30, 2158, 2218, 2408; `0x44` at ee4; `0x88` at 2488; `0xff` at 3f0 |
| `SIMODE0` `0x10` | 77c | 0 at 798; the value read at 77c at 818 |
| `SIMODE1` `0x11` | 788, 9b0, 25e0 | `0xa4` at 43c; 0 at 7a4; the value read at 788 at 824; old and `0xd7` at 9c4; old and `0xf7` at 25f4 |
| `SBLKCTL` `0x1f` | 1a4 | old and `0x3f` at 1b8 |
| `SEQCTL` `0x60` | d:5c8 | `0x32` at 74; `0x81` at 1e8, 25c; `0x80` at 24c, 2b4; old and `0xf7` at d:5dc |
| `DFCNTRL` `0x93` | none | `0x01` at 430, 25b8 |
| `QINFIFO` `0x9b` | 6e4, o:23c, o:288, o:a24 | SCB numbers at o:e8, o:21c, o:248, o:268, o:294, o:a48 |
| `0x84`, `0x85`, `0x87` | `HCNTRL` `0x87` only | `HCNTRL` `0x87`, to pause, unpause and enable interrupts; `0x84` and `0x85` are not touched |
| `0x86` `DSPCISTATUS` | 270c | `0x80` at 8c |
| `0x8f` | none | none |

`QINFIFO` is read in two ways: to drain the queue on an abort (6e4), and to take entries off and put them back when an
entry is added at the head (`o:`).

### Registers the list asked about, PROM

| Register | Reads | Writes (value at address) |
|---|---|---|
| `SCSISEQ` `0x00` | ce38, e340 | 0 at b080, b0fc, b5e4; `0x01` at b5d0; old and `0xb7` at ce48 |
| `SXFRCTL0` `0x01` | b7f8, c480, c994, c9b8, cfa0, d510, d5c0, d5ec, d658, d688 | `0x80` at adb4; `0x12` at b120; old or `0x02` at b808; old and `0xf7` at c4dc, c9a4; old or `0x08` at c4fc, c9c8; old or `0x1a` at cfb0; old and `0xdf` at d520; old and `0xdf`, or old or `0x20` `FAST20`, at d6b4 |
| `SXFRCTL1` `0x02` | b3a4, bbc0, c490, cef0, d060 | `0x06` with configured bits 5:3 at b158; old or `0x80` at b3b8; saved value at b3f4; old and `0xdf` at bbd4, c4a4, d070; old or `0x20` at bbe8, c4b8; old and `0xe7` or a timeout select at cf08 |
| `SCSISIGI` / `SCSISIGO` `0x03` | b088, b308, b444, ba9c, bc28, bc3c, bd38, c41c, cc98, d0b0, d0c4, d120 | old and `0xe0` at b394, d15c; `0xa0` at b4f8, ba94, c474, c97c, cd44; `0xb0` at c2b4, c44c; `0xe0` at b484, c0cc, c354; `0xf0` at b4b4, b898, c288, c7a4, c890, c954, ca00, ccd4, ccfc |
| `SCSIRATE` `0x04` | none | 0 at bb50, bd60, bda0, c6f0, cfd8; `0x80` at c75c; a computed rate at c144, c814, c92c, cbbc |
| `CLRSINT0` `0x0b` | none | `0xff` at b108 |
| `SSTAT1` / `CLRSINT1` `0x0c` | ae14, b04c, b068, b3c8, b3dc, b67c, d0d8, d100, d144, `0x810246dc` | `0x04` at d118; `0x08` at b960, cfe4; `0x20` at b060, b5f0; `0x40` at b504, c468, c988, cae4, cbf0, cd50; `0x44` at bbf4; `0x88` at ce6c; `0xff` at b114 |
| `SIMODE0` `0x10` | b584 | 0 at b5a4; the value read at b608 |
| `SIMODE1` `0x11` | b594, b814, cfbc | `0xa4` at b170; 0 at b5b0; the value read at b614; old and `0xd7` at b824; old and `0xf7` at cfcc |
| `SBLKCTL` `0x1f` | ad34, c608 | old and `0x3f` at ad44 |
| `SEQCTL` `0x60` | `0x81024a28` | `0x32` at ad90; `0x81` at ae88, aef8; `0x80` at aeec, af4c; old and `0xf7` at `0x81024a38` |
| `DFCNTRL` `0x93` | none | `0x01` at b164, cf94 |
| `QINFIFO` `0x9b` | d9c0, da14, e200 | SCB numbers at d844, d99c, d9cc, d9f4, da20, e220 |
| `0x84`, `0x85`, `0x87` | `HCNTRL` `0x87` only | `HCNTRL` `0x87`; set-up writes `0x01` (chip reset) at a12c and `0x04` (pause) at a134; `0x84` and `0x85` are not touched |
| `0x86` `DSPCISTATUS` | none | `0x80` at ada8 |
| `0x8f` | none | none |

The PROM set-up routine also writes PCI configuration space (command, cache line size and latency timer, `0xa268`),
which is not the device register `0x85`.

### Other registers the drivers touch

| Register | IRIX | PROM |
|---|---|---|
| `SCSIID` `0x05` | writes the adapter's ID at 50; reads at d:a8 | writes it at ac68 |
| `SCSIDATL` `0x06` | writes only (messages); never reads | writes messages; reads at b48c, b4c0, b82c, b8a0, bb58, c0d4, c290, c35c, c3fc, c95c, ccdc, cd0c, cd6c, d164 |
| `STCNT` `0x08` to `0x0a` | saves and restores it around an extended message (20b4 to 21a4) | the same (ca68 to cc24) |
| `SCSIBUSL` `0x12` | reads at b70, fb0, 1578, 160c, 184c, 1940, 1c84, 2344 | reads at b46c, baf8, c06c, c0ec, c1f8, c3e0, c534, ccac |
| `BRDCTL` `0x1d`, `SEECTL` `0x1e` | 14c to 184 and f8 to 194 (termination and EEPROM pins) | ace8 to ad1c and ac88 to ad28 |
| scratch `0x20` to `0x5f` | per-target rates, masks and queues | the same |
| `SEQRAM` `0x61`, `SEQADDR` `0x62`, `0x63` | program load and verify; restarts the sequencer at address 0 or 2 | the same, and address 3 at b524 |
| `BRKADDR1` `0x68` | `0x80` at 80 and d:5bc | `0x80` at ad9c and `0x81024a18` |
| `SCBPTR` `0x90`, `SCBCNT` `0x9a` | queue and abort work | the same |
| `INTSTAT` `0x91` | read | read |
| `ERROR` / `CLRINT` `0x92` | reads at d:370, d:5e4; writes `0x01`, `0x02`, `0x04`, `0x07`, `0x08`, `0x0f`, `0x10`, `0x1f` | writes `0x1f` at a1a4 and 9d98; `0x01`, `0x02`, `0x04`, `0x08`, `0x0f` elsewhere |
| `DFSTATUS` `0x94` | reads at o:960, o:978 | reads at e0c0 |
| `QINCNT` `0x9c` | reads | reads |
| `SCB` `0xa0` to `0xbf` | abort, sense and overrun work | the same |

Neither driver touches `SSTAT0` `0x0b` (as a read), `SHADDR`, `HADDR`, `HCNT`, `DFDAT`, `QOUTFIFO` or `QOUTCNT`.

### SCSI bus signals and the pause

Neither driver touches `SCSIDATL`, `SCSIBUSL` or `SCSISIGO` with the sequencer running (established).

- IRIX: every such access is below `PH_IntHandler_abn`. That handler runs its body only for a pausing interrupt, and
  `PH_ReadIntstat` sets `HCNTRL` `PAUSE` before reading `INTSTAT` and leaves it set in that case (`him.o` `0x2bc4`,
  `0x2c00`). The sequencer is released at the end of the handler.
- PROM: the polling routine pauses the chip (`0x81019c88`) before it reads `INTSTAT` and calls the handler, and unpauses
  after it (`0x81019cec`). The one access outside the handler, a `SCSISIGI` read at initialisation, runs while the chip
  is still held paused from set-up (`0x8101a134`).

`QINFIFO` host reads happen with the sequencer paused too: the abort path calls `PH_Pause` first, and the head insert
runs from the interrupt handler.

## Message-out bytes

Sequencer addresses here are IRIX instruction numbers.

| Byte | Message | Sent by | Where |
|---|---|---|---|
| `0x80` or `0xc0` plus LUN | identify | both sequencers | IRIX 067, 075, 0e9 |
| `0x20` to `0x22`, then a tag | queue tag | both sequencers | IRIX 06b, 075 |
| `0x06`, `0x0d` | abort, abort tag | both sequencers (`SCB` byte 4) and the IRIX driver | sequencer IRIX 0f3, PROM 0f0; IRIX `him.o` `0xf5c` |
| `0x05` | initiator detected error | both drivers | IRIX `0xf14`; PROM `0x8101bc0c` |
| `0x07` | message reject | both drivers | IRIX `0x1c5c`, `0x2414`; PROM `0x8101b510`, `0x8101c9b0`, `0x8101cd5c` |
| `0x08` | no operation | both drivers | IRIX `0xf70`; PROM `0x8101bc20` |
| `0x09` | message parity error | both drivers | IRIX `0x1b1c`; PROM `0x8101c4e8` |
| `0x01` and its bytes | synchronous or wide transfer request | both drivers | IRIX `0x2130`, `0x2228`; PROM `0x8101cac8`, `0x8101cc00` |

- The sequencer's only other source is `SCB` byte 4. It overwrites that byte with `0x06` or `0x0d` (0f0, 0f2), or sends
  what the host put there when control bit 3 is set and the segment count is 0. The abort paths of both drivers put only
  `0x06` or `0x0d` in the segment pointer word that holds the byte (established for the values; PROM `0x8101e328` to
  `0x8101e338`; inferred that the PROM word is that field).
- No driver write of `SCSIDATL` or of an abort message is `0x0c` (bus device reset) (established).
- The PROM's message-out routine (`0x8101ba4c`) sends only `0x05` or `0x08` (established).
- `0x05` is what the driver answers when the target asks for a message with attention raised and no negotiation or abort
  is pending; with attention low it answers `0x08` (established).
- `0x09` is sent when the target goes to message out in the middle of an extended message. The driver clears `SPIOEN`,
  writes `SCSIDATL`, and then sets `SPIOEN` (`him.o` `0x1b10` to `0x1b2c`), so the byte is on the bus before the handshake
  starts (established for the order; inferred for what the chip does with it).
