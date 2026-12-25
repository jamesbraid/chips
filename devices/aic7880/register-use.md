# AIC-7880 registers, bits and messages used by the O2's software

Which chip registers, bits and SCSI message bytes the O2's sequencer programs and host drivers use. It is the list a model
needs before it can refuse an access as unused. Register names and offsets are chip offsets as in
[registers.md](registers.md).

"No" on this page means the whole program, or every host access of the driver, was decoded and none does it. It says
nothing about other drivers (Linux, OpenBSD, NT) or other PROM releases.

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
