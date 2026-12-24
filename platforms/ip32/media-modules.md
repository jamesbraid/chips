# O2 media modules: product configurations, camera connector, video routing and published frontend parts

What the published O2 manuals say about the media assemblies (Analog Audio, the Analog Video Option with the O2Cam connector, the Digital Video Option, the Digital Audio PCI board): their composition and external connections, the camera connector's signal classes, how MACE's video inputs and outputs are sourced, the sync roles, and and the chips the IRIX video driver probes over I2C. Related: [MACE base](mace-base.md), [CPU module connector](cpu-module-connector.md), [MACE video in](../../devices/mace_video_in/README.md), [MACE video out](../../devices/mace_video_out/README.md), [MACE I2C](../../devices/mace_i2c/README.md).

## Product configurations

The O2 publications describe the following product-level configurations:

| Assembly | Published composition and external connections | Notes |
|---|---|---|
| Entry O2 | Standard Analog Audio with stereo line, headphone, microphone, and rear 3.5 mm stereo line-output jack, separate from the internal speaker connection. ICE is integrated. | Standard on the entry system. |
| Analog Video Option | Decoder, encoder, and audio codec. Composite and S-video input/output plus a 68-pin camera/digital-video connector. Camera microphone audio is supported. | Adds optional analog video and camera input. |
| Digital Video Option | Two serial inputs, two BNC outputs, analog audio. No camera or analog video. | Separate option; the manuals present it as an alternative to the Analog Video Option. |
| Digital Audio PCI board | Optional 8-channel ADAT and stereo AES3 I/O with its own house-sync input. | Optional; separate from the media-module codec. |

The product descriptions use the names **Analog Audio**, **Analog Video
Option**, and **Digital Video Option**. The sources examined here do not
establish AV1 or AV2 as official option names. Those labels must not be used as
inventory names or as evidence of board compatibility.

The Technical Report presents the Analog Video Option and Digital Video
Option as alternatives for video I/O. The Digital Video Option datasheet says
that it occupies the digital media option slot, but the publications examined
do not identify a mechanical interlock or settle whether both assemblies can
be installed together. The manuals present the two video options as alternatives. That no chassis interlock is documented is not evidence that both can be fitted, and it is
not a claim that the chassis physically prevents another combination. A
matching published configuration or identified hardware observation would
settle whether both can be fitted.

## O2Cam connector and signals

The O2Cam attaches through the Analog Video Option's camera connector. The
hardware guide assigns separate camera data, data-clock, I2C, general-purpose
input/output, camera-microphone, and supply pins to the 68-pin connector. It
describes a byte-wide TTL camera stream with horizontal and vertical timing.
The pinout's extra data positions do not make the camera a ten-bit source.
The published mode is 640 by 480 square-pixel NTSC at 29.97 Hz, with
4:2:2 YCrCb bytes on a 24.5 MHz interface. The guide does not settle
progressive versus interlaced transport or field order.

The camera's record button drives the connector's GPI input low while pressed
and high while released. Camera settings and the activity LED use I2C. The
built-in microphone and preamplifier provide mono, single-ended line-level
audio. The connector's POS/NEG pin labels do not establish that the microphone
signal is differential. The codec input selection for camera audio, camera
I2C address, register meanings, initial LED state, and button interrupt route
remain unspecified by these sources; the IRIX driver gives the address and
registers ([O2Cam](#o2cam)).

An O2Cam must be connected before startup for the documented software
recognition behavior. That is a product requirement, not evidence for a
particular MACE presence bit, reset value, or hot-plug response. The Digital
Video Option has no O2Cam connector in its published product description.

## MACE video signal roles

The MACE video specification describes two external input selectors feeding
two physical MACE input ports:

| MACE-side input source | External alternative | Published selection method |
|---|---|---|
| Primary D1 | Analog decoder or general-purpose D1 | I2C selects the analog decoder source. The MACE video hardware-configuration register selects the external mux. |
| Secondary D1 | Digital camera or general-purpose D1 | The external mux choice is represented in the MACE video hardware-configuration register. |

The specification calls the two internal source groups AB and CD and gives
ports A through D as functional names for those sources. These are ASIC
functional labels, not documented board connector or net names. Linking the
Analog Video Option's camera connector to the secondary digital-camera source
is inferred from the matching product and ASIC descriptions. The actual board
net and mux device are not shown.
The specification does not name the analog decoder or show the O2 board's mux
parts, address straps, reset wiring, or exact nets. The camera and general-D1
alternatives are ASIC capabilities. This alone does not establish that every
O2 assembly populates both alternatives.

The MACE video block has two processing and input-DMA channels and one output
DMA stream. Each input channel can select an input source. The same source can
feed both channels. The single output stream can drive one D1 output or YUV
and alpha over two combined D1 outputs. One output port can share its data
with an analog encoder and add separate timing signals. The two output ports
must use the same video timing. The MACE specification's output port labels E
and F describe chip interfaces only. The product manuals examined do not map
them to named external connectors or establish that the Digital Video Option
is wired directly to either port.

The controller also provides sync signals to other components. Audio receives
one selected input horizontal-sync reference and the video-output
horizontal-sync reference. GBE receives a selectable start-of-field signal
from an input or the video output. These are control and timing connections.
They do not describe a direct MACE-to-GBE pixel path. The Digital Video Option
publishes its own genlock input/loopthrough. No source examined maps that
connector's electrical signals to the MACE external-sync pins, the GBE pixel
clock pins, or the GBE frame-lock input. The O2Cam 24.5 MHz interface, MACE's
free-running 27 MHz output timing, and GBE's display clock sources are separate
published functions. Do not treat their frequencies as interchangeable.

The MACE specification describes an I2C control interface for external codecs.
Its prose refers to two interfaces, but the register table supplies only one
register-bank map. The controller count and second-bank selection remain
unresolved here. Higher-level address detection is not implemented in the
controller. The specification does not identify the analog decoder or encoder
part, assign the camera or decoder to either I2C interface, give device
addresses, or connect a named connector to one bus; the IRIX driver
settles the parts and addresses ([below](#module-chips-and-how-irix-identifies-them)). GBE has separate
software-driven monitor and flat-panel I2C buses. That does not place a camera,
decoder, or codec on them. This page records only the published physical
purposes. The [MACE audio page](../../devices/mace_audio/README.md) owns codec
transactions and audio behavior, while the [GBE firmware page](../../software/firmware/ip32/prom-firmware-gbe.md) owns GBE's I2C interfaces. This page adds no
codec register or MACE register semantics.

## Digital Video Option boundaries

The Digital Video Option datasheet describes two independent serial digital
inputs and two 75-ohm BNC outputs. They support 8-bit or 10-bit CCIR
601/SMPTE 259M video in PAL or NTSC formats. The O2 Technical Report describes one full-bandwidth
video stream plus alpha on separate outputs. The outputs may instead carry
identical video or alpha data. A single DMA from main memory supplies the
IOE, which converts RGBA pixels to YCrCbA for the option board to serialize.
These statements establish the option's external capabilities, not a
board-level mapping to MACE's general-purpose D1 ports. The datasheet does not
identify the fitted serializers or deserializers, their revisions, or their
I2C addresses. Do not interpret two connectors as independently timed
programs. Signal assignment and timing belong to a separate controller
page.

The Technical Report maps analog genlock input and loopthrough plus GPI input
and output to the DB9 connector. GPI input is active low and optically
isolated. GPI output is active-low, open-collector, and optically isolated.
The report says output timing can free-run or lock to either digital input or
the option's house-sync input. The datasheet also names an internal reference. The
datasheet states that the option is compatible with all O2 systems and
occupies the digital media option slot. These descriptions do not specify the
option's internal component netlist or a complete electrical connection from
its genlock to MACE or GBE. The optional Digital Audio PCI board's house-sync
input is a separate connector. Do not use it to fill that gap.

## Module chips and how IRIX identifies them

Source: the IRIX 6.5.30 video driver `mvp.o`, SHA-256 `214b4dfbf57dcdc0dd7a71ff45ce79ae5ab09f2243076c6338436d9d684c5431` (the 6.5.22 object, `58ddaa521dd00da45dd276ae4fed4cf458ce112ee07b1966d764097e62477461`, has identical `.data` and `.rodata`). Addresses below are offsets in its `.text` or, where marked, `.data`. All of this is **established** as what the driver does, unless labelled otherwise.

The driver reaches every module chip through the [MACE I2C master](../../devices/mace_i2c/README.md) at physical `0x1f330000`: both of its board descriptors carry the pointer `0xbf330000` (`.data` `0x908` and `0x998`). Addresses are the 8-bit write byte the driver puts on the bus; a read sends that byte with bit 0 set.

The first board descriptor (`.data` `0x8f8`, the analog video module) lists six chips. The "number" and name are the driver's own.

| Write byte (7-bit) | Driver number and name | Probe read | Register range | `.data` |
|---|---|---|---|---|
| `0x88` (`0x44`) | 7185, "Video Encoder" | read with no subaddress (status byte) | `0x3a` to `0x7d` | `0x6a8` |
| `0x48` (`0x24`) | 7111, "Video Input Processor" | register `0x1f` | `0x00` to `0x1f` | `0x248` |
| `0x68` (`0x34`) | 5150, "VIVO Interface" | register `0x00` | `0x00` to `0x02`, read-only | `0x8a8` |
| `0xb6` (`0x5b`) | 182, "U2 Interface" | register `0x00` | `0x00`, read-only | `0x8d8` |
| `0x56` (`0x2b`) | 9001, "Digital Video Camera" | register `0x0e` (version) | `0x00` to `0x15` | `0x828` |
| `0x70` (`0x38`) | 9002, "Camera I/O Expander Bus" | read with no subaddress | `0x00` | `0x858` |

The second board descriptor (`.data` `0x988`) has one chip: 601, "601 Interface", at `0x40` (`0x20`), probed at register `0x00` (`.data` `0x968`). That it is the Digital Video Option is **inferred** from the name and from that option's CCIR 601 ports.

So the decoder is a Philips SAA7111 and the encoder a Philips SAA7185, not an SAA7121. The part identity is **inferred** from the driver's numbers 7111 and 7185, its register names and ranges, and addresses that match the two Philips specifications (decoder address-select low, encoder first address pair). The exact suffixes are unknown; a photograph of a module would settle them. The [O2 PROM](../../software/firmware/ip32/prom-firmware-video-i2c.md) drives the same two addresses.

Detection (`mvpavio_probe` at `0x6c74`):

1. Reset the I2C master (write 1 to its configuration register, wait, write 0 or 2; `0x8660`).
2. Read the probe register of every chip in the first board (`0x6968`, `0x6a3c`). A chip is present when the read completes, that is, every byte is acknowledged. The value read is stored but not compared with any expected ID.
3. If no chip answered, try the second board. A board with at least one answering chip is used; missing chips are only logged.
4. If neither answers, the driver reports no video-equipped A/V board, returns `ENODEV` (19) from its front-end initialisation (`0x6eb4`) and configures loopback only.

The driver reads no EEPROM and no strap: module and camera identity come only from which addresses acknowledge. The effects are:

| Answering chip | Recorded | `hinv` inventory state bits (`0xa104` to `0xa18c`) |
|---|---|---|
| encoder status read succeeds (`0x5038`) | analog module; revision 1 when status bits 7:5 are `100`, else 0 | 11:8 = 1; 15:12 = revision |
| `0x56` or `0x70` | camera attached | 19:16 = 1 |
| `0x68` | interface variant 1 | 27:24 = 1 |
| `0xb6` | interface variant 2 (wins if both answer) | 27:24 = 2 |

Bits 7:4 hold 4 (the driver's revision word at `.data` `0xa2c`) and bits 3:0 the unit number. What the `0x68` and `0xb6` chips physically are, and which O2 module revisions carry each, is **unknown**; a module schematic or board photograph would settle it.

Only the camera chips at `0x56` and `0x70` stand for the O2Cam, so an emulated O2Cam is one that acknowledges them. Its version register value is not checked by the probe.

The driver runs the bus at 400 kHz only when every answering chip allows it (chip flag bit 3, set on the decoder and encoder alone), and at 100 kHz otherwise (`0x6ac0` to `0x6ba8`).

## Module bring-up and control

Source: the same `mvp.o`. **Established** as driver behaviour. Chip register tables: [SAA7111](../../devices/saa7111/av-module.md), [SAA7185B](../../devices/saa7185/README.md). Bus transaction shapes: [MACE I2C on the O2 A/V module](../../devices/mace_i2c/av-module.md).

### Start-up order

After detection (`0x6d54`, then `0x5038`):

1. For each answering chip, in the order encoder, decoder, interface chip, camera, I/O expander, write its table. The interface chips have only read-only registers, so nothing is written to them. The `videotiming` boot variable (`ntsc` or `pal`) picks the column; NTSC otherwise.
2. Read the encoder status byte for the revision.
3. Without `videotiming`, select composite on the decoder and sense it, then S-video (`0x4a24`, `0x47bc`), and read the digital input's status (`0x46f0`).
4. Choose defaults not set by `videoinput`, `videooutput` and `videogenlock`: the input is the first present of digital, S-video, composite and camera, else composite with colour bars.
5. Pulse encoder register `0x6d`.

The driver writes no power-down, standby or reset register on any module chip, at start-up or unload.

### Input sense

| Input | How the driver tells signal and standard (`0x47bc`) |
|---|---|
| composite, S-video | decoder status `0x1f`: locked when bit 6 is clear (4 tries, 1 ms apart); bit 5 set is 60 Hz |
| digital | register `0x02` of the `0x68` chip: bit 1 set means a signal, bit 0 set means 625-line. With bit 1 clear or no `0x68` chip, a successful read of register `0x00` of the `0xb6` chip counts as present, standard unknown |
| camera | no access; a fixed timing |

### Digital Video Option

Its chip at `0x40` is only read, without a subaddress (`0x557c`): for input 1, bit 0 set means no signal and bit 1 clear means 625-line; bits 2 and 3 say the same for input 2. Input, output and genlock selection write nothing over I2C.

### O2Cam

The camera is the chip at `0x56`; every register read and write on it uses the bus. Its table at start-up (`.data` `0x6c8`), one column whatever the timing:

| Register | Driver name | NTSC | PAL | Read-back |
|---|---|---|---|---|
| `00` | control / status | `01` | `01` | bus |
| `01` | shutter speed | `00` | `00` | bus |
| `02` | gain | `80` | `80` | bus |
| `04` | red balance | `00` | `00` | bus |
| `05` | blue balance | `b4` | `b4` | bus |
| `06` | red saturation | `64` | `64` | bus |
| `07` | blue saturation | `46` | `46` | bus |
| `08` | gamma | `64` | `64` | bus |
| `15` | attributes | `02` | `00` | bus |

Registers `0x03` (brightness), `0x0e` (version), `0x10` to `0x14` (pixel count, line count, frame rate) are read-only to the driver, and `0x0f` is a master reset it does not write. The version value the camera returns is **unknown**: the driver does not check it.

The expander at `0x70` is loaded with `0x10`, sent as two bytes `0x00` `0x10` after the address; a port expander without subaddresses would end up holding `0x10`. Its bits 4, 5 and 6 are separate controls. Which of them is the camera LED is **unknown**; a board trace or a capture while the LED changes would settle it.

### User controls

The video library sends lists of up to five (chip, register, mask, value) entries through the driver (library `mvp.so`, SHA-256 `f27c4fb092655b855155dbd87e4002e021282f9fc6d8167d88e4ea2a5c23ec2c`, send at `0x414160`, fetch at `0x4144f0`; driver at `0x7e90`). The driver reads each register, from its copy or the bus as in the tables above, replaces the masked bits and writes the byte. The library's field table (`.data` `0x41f608`, index at `0x41f8a0`) covers:

| Chip | Registers |
|---|---|
| decoder `0x48` | every control field of `0x03` to `0x12`; reads of `0x1a` to `0x1c` |
| encoder `0x88` | the overlay table `0x42` to `0x59`, gains, levels, standard control, burst, subcarrier, caption bytes, triggers and blanking, `0x5a` to `0x7d` |
| camera `0x56` | bits 0 and 1 of `0x00`, `0x01` to `0x08`, `0x0e`, `0x0f`, `0x10` to `0x15` |
| expander `0x70` | bits 4, 5 and 6 |

## Published analog frontend candidates

Two retained manufacturer documents give the address choices of the decoder
and encoder families the driver names.

| Published component | Established address choices | What remains open for O2 |
|---|---|---|
| Philips SAA7111, preliminary data, 1996-10-30 | I2C write/read bytes `48/49` or `4a/4b`, selected by an address input. Seven-bit bus addresses are `24` or `25`. | Exact fitted variant/revision, strap, bus and board nets. |
| Philips SAA7185B, preliminary data, 1996-07-03 | With its serial interface selected, write/read bytes `88/89` or `8c/8d`. Seven-bit bus addresses are `44` or `46`. | Matching encoder suffix/revision, interface/strap and module wiring. |

These are public component facts. The driver uses `0x48` and `0x88` from
these choices.

## Evidence classes and unresolved board facts

| Fact | Class | Boundary |
|---|---|---|
| Entry systems include Analog Audio and ICE. Video I/O uses a named option. | Established | O2 Technical Report, pp. 25–26. This does not identify options installed on an individual machine. |
| Analog Video Option includes decoder, encoder, codec, analog jacks, and camera. | Established | O2 Technical Report, pp. 31–32. Hardware guide p. 99 confirms video is optional. Part identities are not named. |
| Digital Video Option lacks camera and analog-video connectors. Its audio description omits the rear 3.5 mm stereo line-output jack. The internal speaker is a separate connection. | Established | O2 Technical Report, pp. 26, 33. This does not establish mechanical exclusion. |
| MACE describes source selection, input and output DMA, and sync roles. | Established | MACE specification, pp. 11, 14–20. These are ASIC functions, not complete O2 board wiring. |
| The camera connector pin classes, button polarity, audio level/type, and published format/clock. | Established | Hardware guide, pp. 199–200, 210–211. It does not name the MACE input channel or codec node. |
| Digital option connector and signal capabilities. | Established | Digital Video datasheet, pp. 1–2. O2 Technical Report, pp. 32–33, 35–36. Device identities and MACE pin mapping remain unknown. |
| O2Cam uses MACE's secondary digital-camera source. | Inferred | The Technical Report p. 31 identifies its camera port. MACE pp. 15–16 describes a camera source. The board net is not shown. |
| The manuals present the two video options as alternatives. | Inferred | The Technical Report presents alternatives but does not prove a physical or electrical exclusion. |
| Digital Video Option connection to MACE general-purpose D1 inputs or outputs. | Unknown | No examined product source provides a board net map. Similar signal names are not enough to select this wiring. |
| I2C addresses, bus and detection of the module chips. | Established | IRIX `mvp.o`, [module chips](#module-chips-and-how-irix-identifies-them). A driver reading, not a board net list. |
| Decoder is a SAA7111 family part, encoder a SAA7185 family part. | Inferred | The driver's chip numbers, register maps and addresses. |
| Exact suffixes, the `0x68` and `0xb6` chips, mux nets/reset, and DVO-to-GBE routing. | Unknown | A module schematic or board photograph would settle them. |

The connections listed as unknown above are not settled by any public source; a board schematic or an identified-board measurement would settle them.

## Sources

Page numbers below are printed page numbers. The MACE specification pages
cited here contain specification prose, tables, and diagrams only. Embedded
source-code and HDL appendices were not read.

| Key | Source identity and retained copy | Pages used |
|---|---|---|
| H | SGI, *O2 Workstation Hardware Reference Guide*, `007-3275-003`, 250 pages. Printed page `n` is PDF page `n+16`. | 99, 199–200, 210–211 |
| T | SGI, *O2 Technical Report*, version 1.0, October 1997. | 25–27, 31–33, 35–36, 39 |
| D | SGI, *Silicon Graphics O2 Digital Video Option*, datasheet `1570 (08/99)`, `J10468`, two pages. | 1–2 |
| M | SGI, *MACE I/O ASIC Specification*, chip revision 2.0. Cover dated May 31, 1996. Video pages dated July 15, 1996. | 11, 14–21, 149–150 |
| P | Philips, *SAA7111*, preliminary data, 1996-10-30. | PDF/printed 6, 36–38, pin address select and I2C address tables. |
| E | Philips, *SAA7185B*, preliminary data, 1996-07-03. | PDF/printed 5, 9, 13, 22, serial interface/address tables. |
| G | [GBE firmware page](../../software/firmware/ip32/prom-firmware-gbe.md). It cites GBE ASIC spec rev. 1.1, July 18, 1996. | PDF pp. 3–4, 10, 36.  |

Public software cross-checks are limited to the exact files and search scope
below:

- **L.** Linux mainline commit `db2ddb87143519e20a95aa36c60b36107b736a58`.
  `arch/mips/include/asm/ip32/mace.h:88–92` leaves the video register map as a
  placeholder. Its I2C declarations are at `:249–260`. The O2 platform file,
  `arch/mips/sgi-ip32/ip32-platform.c:70–86`, registers audio. These are
  software expectations, not a board connection map.
- **O.** OpenBSD SGI commit `2df91d80c104636deeef8124252ddd5951b55fbf`.
  A search under `sys/arch/sgi` for camera, analog video, digital video, MACE
  video, O2Cam, decoder, and encoder names returned no matches. This does not
  establish absence from other public source.

The cited pages were read from the retained PDFs; no hardware photos, restricted source or assets were used.
