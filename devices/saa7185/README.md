# Philips SAA7185B video encoder (O2 analog video output)

The digital video encoder of the O2's analog video module, I2C write address `0x88` on the [MACE I2C master](../mace_i2c/README.md). Also called the DENC2-M6, and `ENC` or 7185 in the IRIX driver. That the fitted part is the B version is **inferred**: the driver takes status bits 7:5 = `100` as revision 1, and `100` is the data sheet's version code. How the module is detected and driven is on [O2 media modules](../../platforms/ip32/media-modules.md#module-bring-up-and-control). The [SAA7121](../saa7121/README.md) page covers a different encoder, on the Visual Workstation.

## Bus behaviour

From the Philips SAA7184/SAA7185B preliminary specification of 3 July 1996, pages 9, 13 and 22 (**established**):

- Write is address, subaddress, data, with subaddress auto-increment. Every register is write-only.
- A read (`0x89`) takes no subaddress and returns the one status byte: `VER` in bits 7:5 (`100`), closed-caption odd and even field done in bits 4 and 3, field sequence counter in bits 2:0 (bit 0 is low in odd fields). Bit 4 clears when `0x67` or `0x68` is written and bit 3 when `0x69` or `0x6a` is written; each sets once its bytes have been encoded (page 22).

The IRIX driver agrees: it reads the chip only this way (to probe it and to find the revision) and answers every register read from its own copy of what it wrote.

## Reset, formats and timing

From the same specification (**established**):

- Reset (`RES` low) aborts any bus transfer, puts every digital I/O pin in input mode and sets register `0x3a` to `0x1f`, `0x61` to `0x06`, and `0x6c` and `0x7a` to `0x00`. It does not change the other registers (page 9).
- The pin list has no interrupt output and the chip is not a bus master.
- The I2C slave takes transfers at up to 400 kbit/s (page 9). The pixel master clock `LLC` is 27 MHz.
- Pixel input is CCIR 601 levels as 8-bit multiplexed Cb, Y, Cr (CCIR 656) on the MPEG port, or on the video port either that or 16-bit Y with multiplexed Cb and Cr (pages 9 and 10).
- `VER` is `100` for the current version and changes with any version that has a different programming model.

## Registers IRIX loads

Source: IRIX 6.5.30 `mvp.o`, SHA-256 `214b4dfbf57dcdc0dd7a71ff45ce79ae5ab09f2243076c6338436d9d684c5431`; table at `.data` `0x268`, chip descriptor `.data` `0x6a8`. **Established** as what the driver writes. It writes the column for the timing in force in ascending order, in auto-increment runs (`0x92ec`), skipping the reserved `0x3b` to `0x41` and `0x74` to `0x76`.

| Register | Driver name | NTSC | PAL | Read-back |
|---|---|---|---|---|
| `3a` | input port control | `1f` | `1f` | copy |
| `42` | osd lut y0 | `6b` | `6b` | copy |
| `43` | osd lut u0 | `00` | `00` | copy |
| `44` | osd lut v0 | `00` | `00` | copy |
| `45` | osd lut y1 | `22` | `22` | copy |
| `46` | osd lut u1 | `ac` | `ac` | copy |
| `47` | osd lut v1 | `0e` | `0e` | copy |
| `48` | osd lut y2 | `03` | `03` | copy |
| `49` | osd lut u2 | `1d` | `1d` | copy |
| `4a` | osd lut v2 | `ac` | `ac` | copy |
| `4b` | osd lut y3 | `f0` | `f0` | copy |
| `4c` | osd lut u3 | `c8` | `c8` | copy |
| `4d` | osd lut v3 | `b9` | `b9` | copy |
| `4e` | osd lut y4 | `d4` | `d4` | copy |
| `4f` | osd lut u4 | `38` | `38` | copy |
| `50` | osd lut v4 | `47` | `47` | copy |
| `51` | osd lut y5 | `c1` | `c1` | copy |
| `52` | osd lut u5 | `e3` | `e3` | copy |
| `53` | osd lut v5 | `54` | `54` | copy |
| `54` | osd lut y6 | `a3` | `a3` | copy |
| `55` | osd lut u6 | `54` | `54` | copy |
| `56` | osd lut v6 | `f2` | `f2` | copy |
| `57` | osd lut y7 | `90` | `90` | copy |
| `58` | osd lut u7 | `00` | `00` | copy |
| `59` | osd lut v7 | `00` | `00` | copy |
| `5a` | chroma phase | `aa` | `aa` | copy |
| `5b` | gain u | `81` | `82` | copy |
| `5c` | gain v | `bd` | `b6` | copy |
| `5d` | gain u/black level | `3c` | `2d` | copy |
| `5e` | gain v/blank level | `3a` | `3f` | copy |
| `5f` | X-Col_Select | `3a` | `3f` | copy |
| `60` | cross color reduction | `00` | `00` | copy |
| `61` | standard control | `15` | `06` | copy |
| `62` | burst amplitude | `ee` | `ce` | copy |
| `63` | subcarrier 0 | `1f` | `cb` | copy |
| `64` | subcarrier 1 | `7c` | `8a` | copy |
| `65` | subcarrier 2 | `f0` | `09` | copy |
| `66` | subcarrier 3 | `21` | `2a` | copy |
| `67` | cc odd field first | `00` | `00` | copy |
| `68` | cc odd field second | `00` | `00` | copy |
| `69` | cc even field first | `00` | `00` | copy |
| `6a` | cc even field second | `00` | `00` | copy |
| `6b` | encod ctrl/ cc line | `11` | `15` | copy |
| `6c` | recv port control | `6c` | `6c` | copy |
| `6d` | rcm/ cc mode | `00` | `00` | copy |
| `6e` | h trigger 0 | `9a` | `ae` | copy |
| `6f` | h trigger 1 | `60` | `60` | copy |
| `70` | fsc res mode/ v trigger | `c2` | `82` | copy |
| `71` | begin mp request | `00` | `00` | copy |
| `72` | end mp request | `80` | `80` | copy |
| `73` | msbs mp request | `00` | `00` | copy |
| `77` | begin rcv2 out | `00` | `00` | copy |
| `78` | end rcv2 out | `00` | `00` | copy |
| `79` | msbs rcv2 out | `00` | `00` | copy |
| `7a` | field length | `0c` | `70` | copy |
| `7b` | first active line | `11` | `06` | copy |
| `7c` | last active line | `03` | `35` | copy |
| `7d` | msbs field control | `20` | `20` | copy |

The [O2 PROM](../../software/firmware/ip32/prom-firmware-video-i2c.md) also writes this chip, from its own table.

### Fields the drivers change

Bit positions from the specification, pages 13 and 16 to 21 (**established**).

| Register | Fields | What the loaded values mean |
|---|---|---|
| `3a` | 7 colour bars from the overlay table; 4 CCIR 656 on the video port; 3:0 input data is straight binary (not two's complement), for video-port Y, video-port Cb/Cr, MPEG-port Y, MPEG-port Cb/Cr | `1f` encodes the input, `80` colour bars |
| `61` | 6 DACs down; 5 PAL switch inverted; 4 7.5 IRE set-up; 3 subcarrier from a decoder's real-time control; 2 standard chroma bandwidth; 1 PAL; 0 858 clocks per line (else 864) | bit 3 is the analog genlock bit |
| `6b` | 7:6 input port select; 5 `CREF` polarity; 4:0 closed-caption line | both timings select the MPEG port only |
| `6d` | 3:2 `RCM1` signal; 1:0 closed-caption enable for even (bit 1) and odd (bit 0) fields | the "`0x6d` pulse" enables odd-field captioning and then turns it off |
| `70` | 7:6 subcarrier phase reset (`00` none or from the decoder, `01` every 2 lines, `10` every 8 fields, `11` every 4 fields); 5 standard vertical blanking; 4:0 vertical trigger | NTSC resets every 4 fields, PAL every 8 |

## Accesses after start-up

| Write | When | Address |
|---|---|---|
| `0x3a` = `0x1f` (image) or `0x80` (colour bars), then the `0x6d` pulse. A black output writes nothing | output selection, when it changes | `0x4bcc` |
| `0x61` bit 3 set and `0x70` bits 7:6 cleared (analog genlock); otherwise `0x61` bit 3 cleared and `0x70` bits 7:6 from the table; then the `0x6d` pulse | genlock selection, when it changes | `0x4cb0` |
| `0x6d` with bit 0 set, then with bits 1:0 clear (the "`0x6d` pulse") | start-up, output, genlock and timing changes | `0x48ec` |
| whole table again for the new timing, then the `0x6d` pulse | output timing change | `0x4e40` |

Individual fields are also reachable through the driver's [control interface](../../platforms/ip32/media-modules.md#user-controls).

## Unknown

The power-on register values beyond the few the data sheet gives as reset defaults, and which module connectors the encoder's outputs drive. A module schematic would settle the second.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers IRIX loads](#registers-irix-loads) |
| reset values | [Reset, formats and timing](#reset-formats-and-timing); Unknown: the power-on value of the registers a reset leaves alone; would be settled by a data sheet that lists them |
| bring-up sequence | [Start-up order](../../platforms/ip32/media-modules.md#start-up-order) |
| interrupts | Not applicable: the pin list has no interrupt output |
| DMA and descriptor formats | Not applicable: the chip is not a bus master |
| byte order | [Bus behaviour](#bus-behaviour): registers are single bytes and the subaddress auto-increments |
| error behaviour | Unknown: the response to a subaddressed read or to a write to an undefined subaddress; would be settled by a Philips application note or a later data sheet |
| timing and ordering | [Reset, formats and timing](#reset-formats-and-timing) and [Accesses after start-up](#accesses-after-start-up) |
| revision differences | [Reset, formats and timing](#reset-formats-and-timing) (`VER`) and the [detection table](../../platforms/ip32/media-modules.md#module-chips-and-how-irix-identifies-them) |
| software expectations | [Registers IRIX loads](#registers-irix-loads) and [Bus behaviour](#bus-behaviour) |
| pixel formats and arithmetic | [Reset, formats and timing](#reset-formats-and-timing) |
| algorithms | Not applicable: the encoding and filtering act on the analog output only, which no software reads back |
| errata and driver workarounds | Unknown: no erratum sheet is held and no driver workaround is named; would be settled by a Philips errata sheet |
| board wiring | [Module chips](../../platforms/ip32/media-modules.md#module-chips-and-how-irix-identifies-them); Unknown: which module connectors the outputs drive; would be settled by a module schematic |

Checklist: complete

## Cold read

Last read at 5fc579d8 on 2026-12-25: 3 gaps fixed, 2 hardware-only, 0 model approximations listed below.

QEMU `sgi-origami` has no model of this chip: nothing answers at `0x88` on its MACE I2C bus.
