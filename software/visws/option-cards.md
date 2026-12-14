# Visual Workstation 320 and 540: the SD1100 and DA1100 option cards

What SGI's manuals and the shipped Windows software pin down about the two option cards of the Visual Workstation pair: the
SD1100 serial digital video interface (540 only) and the DA1100 digital audio card (both models). Short version: **the SD1100 is
not a PCI device and has no driver of its own**; the digital media pack's jack and video drivers detect it through one I2C byte
and route its four SDI channels through the four video channel windows. **The DA1100 is a 32-bit PCI card whose driver (`sgirad`)
is on a separate CD that is not held**. The card is SGI's PCI Digital Audio Board with a RAD1 audio ASIC, so its register contract is
[devices/rad1](../../devices/rad1/README.md); its Windows-side PCI revision, class, subsystem ids and interrupt are not recorded anywhere we hold.

**Grades** follow [the directory README](README.md): *established* (read in full from a shipped binary, or stated by a published
document), *software expectation* (what shipped software assumes), *inferred* (reasoned, reasoning given), *unknown* (with the
route that would settle it). *Observed* is not used: no first-hand capture of either card is held. No approximation is proposed.
Addresses are virtual addresses in the named image. Names are the strings and symbols the binaries carry; nothing is copied.

## Short answers

| Question | Answer | Grade |
|---|---|---|
| SD1100: which bus? | A proprietary "AV (Advanced Visualization)" board connector on the 540 system board, separate from the six PCI slots and from the flat-panel option connector. No PCI ID exists to model. | established (SD1100 guide p. 27; 540 guide Figure 2-6, p. 23, pp. 89 to 95) |
| SD1100: how does software find it? | A one-byte I2C expander at write address `0x40` behind the I2C master that `sgijack.sys` maps at `0xff005000`. User mode treats a successful read of that byte as "digital option board present". | established (`sgival.dll` `ProbeForDigitalOptionBoard`); that the expander sits on the card is inferred |
| SD1100: does it have its own driver? | No. The guide says the system detects the card automatically. The jack driver `sgijack.sys` and the video driver `sgilivid.sys` carry the SDI jack names and channel windows whether or not the card is fitted. | established |
| SD1100: which windows and interrupts? | The same four video channel windows (`0xf8000000` to `0xfb000000`) and levels 16 to 19 as the analogue path; two input channels, two output channels, shared with the analogue jacks. | established for the windows ([video-io.md](video-io.md)); that the SDI jacks use them is inferred |
| DA1100: which bus? | 32-bit PCI, half size, universal signalling voltage, any PCI slot (three on the 320, six on the 540). Plus a cable to an internal video sync header on the system board. | established (DA1100 guide pp. 1 to 5, 63) |
| DA1100: PCI IDs? | Not read from any DA1100. The public PCI ID list gives SGI `10a9:0005` as "RAD Audio"; the card is the PCI Digital Audio Board design 030-1441-001 and its ASIC is marked RAD1 (see [DA1100 identity](#da1100-identity)). | inferred (document, photograph and driver binary agree); unknown for the VW card's revision, subsystem ids and class |
| DA1100: driver? | `sgirad.sys` (kernel), `sgirad.dll` (user), `oemsetup.inf` and control-panel files, on the Digital Audio Installation CD. Not in any pack held. The tray program opens `\\.\SgiRad1` to see whether it is present. | established for the names and the device name; the files themselves are not held |

## Sources and what was read

| Source | Used for |
|---|---|
| *Silicon Graphics SD1100 Serial Digital Video Interface Card Owner's Guide*, 007-3866-001 (1999), read in full | connectors, formats, slot, control-panel behaviour |
| *Silicon Graphics DA1100 Digital Audio Card Owner's Guide*, 007-3873-001 (1999), read in full | slots, connectors, clocks, sample formats, software file list |
| 320 and 540 owner's guides, 007-3701-001 and 007-3882-001 | slot counts and voltages (540 table A-5, p. 159), SD1100 installation (540 pp. 89 to 99), SD1100 panel drawing (p. 172) |
| *Audio/Video User's Guide*, 007-3870-001 | which options each model takes (p. 3 to 5), the jack list, genlock and signal-present controls (chapter 3) |
| *PCI Digital Audio Board Installation Guide*, 007-3502-003 | the connector set of SGI's own PCI audio board, compared with the DA1100 |
| Digital Media Software 5.2.2 for Windows NT 4.0 (`SGIDMediaSW522nt4.exe`): `sgijack.sys` (19,664 bytes, sha256 `d6c9d4a6…1fdf1a00`), `sgilivid.sys` (17,648 bytes, `ecdedddb…59a3af`), `sgival.dll` (66,320 bytes, `90ed79ac…ec8419`), `SgiTray.exe` (24,848 bytes, `fed4e4b4…f6cb3`), all with their `.dbg` and `.pdb` symbol files | what the drivers and libraries do for the SDI jacks and the audio card |
| The same pack for Windows 2000, the 1999 builds on Recovery CD-2, the Supplemental Software Kit 5.1 for Windows 2000, the Cobalt Graphics 5.2.4 packs, the NT 4.0 install disc's INF files | searched for a card driver, INF or PCI vendor 10a9 entry; none found (see [No driver for either card](#no-driver-for-either-card)) |

## SD1100

### What the manuals state

- **Position.** The card "occupies the proprietary AV (Advanced Visualization) slot on the Silicon Graphics 540 motherboard"
  (SD1100 guide, p. 27). The 540 guide's interior drawing labels a separate "SD1100 connector" beside the "option adapter connector"
  used by the flat-panel interface, and installation hooks the card's I/O panel over the chassis, behind a support post and over a fan, then pushes it
  into that connector (540 guide pp. 92 to 94). It has its own I/O blank panel; it takes no PCI slot. The 320 has no such connector:
  the Audio/Video guide lists the SD1100 only under the 540 (p. 5).
- **Connectors**, all BNC (guide p. 1, 540 guide p. 95): SDI channel 1 in and out, SDI channel 2 in and out, GPI in and GPI out, reference video
  in and reference video loop-through.
- **Chip path.** The guide's preface says the four SDI channels connect directly to the Cobalt I/O coprocessor, which does the format conversion and
  the DMA in and out of memory (preface, p. iii).
- **Signals.** Two 10-bit serial inputs and two outputs, CCIR 601 525 and 625 (SMPTE 259M). The two outputs can be combined to carry a
  4:2:2:4 signal: a jack set to carry "Alpha" sends the stripped alpha in the Y component, a jack set to "Program" sends the RGB image
  converted to YCrCb (guide pp. 10 to 11, 28). Reference video is an analogue black-burst input with a loop-through and is the
  genlock source for the outputs. SDTI payloads (SMPTE 305M) are carried at 856 by 525 and 862 by 625 words, "all horizontal pixels except for pixels 720 and 721"
  (guide p. 27).
- **Video path.** Capture at 29.97 or 25 frames per second with arbitrary clipping; arbitrary output placement; arbitrary downscaling on input; hardware
  Mitchell-filter conversion between square (640 by 486, 768 by 576) and non-square (720) pixels on input and output; 8-bit and 10-bit
  YCrCb in nominal range; RGBA at 8 bits per component or 16 bits (5551) through hardware colour-space conversion (guide pp. 27 to 28).
- **Link to the on-board video.** SDI 1 out is linked to the composite and S-Video outputs, so all three carry the same video (guide p. 3).
- **No audio.** The card has no audio connection and uses the on-board analogue audio or a DA1100; both provide video clock synchronisation
  and the DA1100 also takes a proprietary "K-Sync" system (guide p. 28).
- **Software.** Nothing is installed from the card's own media. After the card is fitted "the system automatically detects the card" and
  the control panels, Video for Windows and QuickTime settings gain five jacks: Serial Digital 1 In, 2 In, 1 Out, 2 Out and Reference In (guide pp. 4 to 5).
  The Audio/Video guide calls the same board a "DV100 Serial Digital Video Card" in three places (pp. 67 to 71); the same guide's option list names the SD1100, so this is treated as a
  naming slip (inferred).

### What the shipped software does (Digital Media Software 5.2.2, NT 4.0)

All entries are established from the named function unless marked.

- **Presence probe.** `sgival.dll` `entry` (`0x60062ea3`) calls `ProbeForDigitalOptionBoard` (`0x6006b0be`), which reads control `0xcf`
  through `HardwareGetCtrlValue` (`0x6006afcc`) and returns true when that read succeeds. Control `0xcf` is the whole of the
  expander register at I2C write address `0x40` (`_digital_in_bits`, table base `0x6006f2e0`; the `0xcf` entry at `0x6006f334`: mask `0x3f`, shift 0).
  The read goes through the jack driver's get-register control (IOCTL `0x222a80`, [analog-video-option.md](analog-video-option.md#driver-interface)).
  `sgijack.sys` maps 0x20 bytes at `0xff005000` with `MmMapIoSpace` (call at `0x12328`) and stores the mapping at `0x13998`. The IOCTL `0x222a80`
  dispatch is at `0x10fbb`. `sgival.dll`'s `HardwareGetCtrlValue` sends `{0x40, reg, 0xff, 0x00}` by `DeviceIoControl` on that IOCTL.
  The handler (`DispatchAnVid` `0x10f9a`, `AnVidchipsGetValue` `0x121cc`, NT 4.0 build) was traced on 2026-11-29: with analogue hardware present it reads the expander over the I2C master (write address `0x40`, read address `0x41`), and without hardware, or with `ForceOptionBoard`, it answers the cached byte `0x02` and the probe succeeds ([analog-video-option.md](analog-video-option.md#presence-and-load)). When the probe fails the
  library builds a smaller jack table: 8 jacks, 2 inputs. When it succeeds it builds 16 jacks and 4 inputs, with the
  SDI inputs and outputs, the reference input and the dual-link outputs. The control panel logs "SDI_IN jack exists, serial digital option
  present" or "SDI option not here" from the same result.
- **`ForceOptionBoard`.** It is a firmware environment variable, read with `HalGetEnvironmentVariable` in `DriverEntry` and true when its text starts with `y` (not a registry value; the UTF-16 string is the name passed to the HAL). When set, a read of the expander is answered from the driver's cached byte `0x02` (board version 0, no I2C access), so the card looks present to `ProbeForDigitalOptionBoard` and the SDI jacks appear without hardware. Established as code (`AnVidchipsGetValue` `0x121cc`, `DriverEntry`, NT 4.0 build; same in the 1999 build); a real card's byte is unknown.
- **Why the expander is probably on the card (inferred).** The three analogue chips and the expander share one I2C master. The expander is the only one whose read the
  library uses to decide the option exists, its register is named "digital in signal sense", and the kernel driver files its upper two bits as the version of an `SD1100` registry key
  ([analog-video-option.md](analog-video-option.md#presence-and-load)). A read of an absent card's address would fail to acknowledge, which is what the probe tests. The
  driver does not know the card by any identifier other than this byte, and no document gives a schematic. Settling it needs a board photograph or a read of the
  address on a 540 without the card.
- **Signal sense.** `HardwareGetSignalPresent` (`0x6006b0d6`) takes the expander byte and tests bit pairs for three jacks: bits 1:0 for jack 2 (SDI 1 in),
  bits 3:2 for jack 3 (SDI 2 in), bits 5:4 for jack `0xb` (reference in). For each pair: even bit set gives state 0; both clear gives state 2; odd bit alone gives state 1
  (established as code). The analogue decoder's own sense in `valUpdateAnalogSignalPresent` (`0x6006d144`) uses the same three states, with status bit 0 clear
  giving 0 and bit 5 choosing 1 or 2, and the control panel shows "NTSC, PAL or None", so state 0 is no signal (inferred from the panel's three values); which of 1 and 2 is NTSC is also inferred (state 1 is
  60 Hz if the decoder's field-frequency status bit has the polarity of the Philips part it appears to be; not checked against a datasheet). The upper two bits are the board version and the lower six are
  these three pairs (established as the mask, `0x3f`).
- **Expander byte and the Video Control panel's asterisks.** The shipped NT 4.0 panel, run against a model whose expander byte could be set, put an asterisk after SDI 1 in, SDI 2 in and Reference in when the byte was 0 and none when it was `0x15` (observed on the model, 2026-11-29; no real card's byte has been read). `0x15` is `01b` in all three pairs, so every pair has its even bit set and the decode above gives state 0 for all three jacks, against state 2 for byte 0; the panel draws the asterisk for state 2 and not for state 0 (inferred from those two runs; the meaning the panel gives the asterisk was not read). Whether a real card with no input connected returns `0x15` is unknown; a read of the expander on a real 540 with the card would settle it.
- **Jack numbering with the card fitted.** From the assignments in `entry` (`0x60062ea3`): jack 0 composite in, 1 S-Video in, 2 SDI 1 in, 3 SDI 2 in, 4 composite out, 5 S-Video out, 6 SDI 1 out, 7 SDI 2 out,
  8 to 10 the three dual-link outputs, `0xb` reference in, `0xc` to `0xf` the four sync outputs. Without the card jacks 0 and 1 are the inputs, 2 and 3 the outputs and 4 to 7 the sync outputs. The
  numbers are established; the pairing of each number with the vendor's jack names follows the order of the driver's device list and is inferred.
- **Which channel each jack uses.** `_jnJackToChannel` (option set `0x6006eb74`, analogue set `0x6006e964`) is indexed by jack and holds an index into the video driver's device list,
  `SGILIVI1`, `SGILIVI2`, `SGILIVO1`, `SGILIVO2` (`_pucDeviceName`, `0x60061114`), so 0 is input window `0xfa000000`, 1 is `0xfb000000`, 2 is output window `0xf8000000` and 3 is `0xf9000000`
  ([video-io.md](video-io.md#the-channels)). With the card fitted the values for jacks 0 to 8 are 0, 0, 0, 0, 2, 2, 2, 3, 3; without it, jacks 0 to 3 hold 0, 0, 2, 2 (established as table
  contents). Nothing maps to index 1. The consequence, inferred, is that **all four inputs (composite, S-Video, SDI 1, SDI 2) are sources of the single first input channel**, selected by the video-in
  source field (bits 5:4 of channel register 2, [video-io.md](video-io.md#channel-configuration-register-2)), and that composite, S-Video and SDI 1 outputs share the first output channel with SDI 2 out on the second. That fits
  the guide's statement that SDI 1 out, composite out and S-Video out always carry the same picture; whether the second input window is ever used by this software is not shown by these tables.

- **Source codes for genlock and the sync word.** Tables indexed by jack (option set `0x6006e9f4` to `0x6006eb34`, analogue set `0x6006e824` to `0x6006e964`):

  | Table | comp in | S-Video in | SDI 1 in | SDI 2 in | comp out | S-Video out | SDI 1 out | SDI 2 out | ref in (`0xb`) |
  |---|---|---|---|---|---|---|---|---|---|
  | genlock source | 3 | 3 | 1 | 2 | 0 | 0 | 0 | 0 | 4 |
  | video out source | 3 | 3 | 1 | 2 | 0 | 0 | 0 | 0 | 0 |
  | graphics framelock source | 3 | 3 | 1 | 2 | 5 | 5 | 5 | 6 | 4 |
  | ksync source | 3 | 3 | 1 | 2 | 5 | 5 | 5 | 6 | 4 |
  | audio sync 0 source | 2 | 2 | 0 | 1 | 0 | 0 | 0 | 0 | 3 |
  | audio sync 1 source | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 |

  Without the card the genlock and video-out tables hold 3 for the two analogue inputs and 0 elsewhere, the framelock and ksync tables 3, 3, 5, 5 for jacks 0 to 3 (inputs, then
  outputs), and audio sync 0 holds 2, 2; the audio sync 1 table is uninitialised data, so zero. The four sync output jacks (`0xc` to `0xf` with the card, 4 to 7 without) use, in order,
  the ksync, audio sync 0, audio sync 1 and graphics framelock tables (`ChangeSyncSource`, `0x6006c8ec`). Established as contents and as which function reads which table.
  Reading: a source of **1 is SDI 1 in, 2 is SDI 2 in, 3 is the analogue decoder (composite or S-Video), 4 is the reference input**, and **5 and 6 are the timing of output channel 1 and output channel 2**; 0 is internal or none. The output
  genlock source is the field at bits 4:2 of output register 2 (`ProgramLiChannelOutConfigRegisters`, `0x1314c`), and `SetConfigGenlock` (`0x600683a4`) fills it from the genlock table, or with 5 when an output is
  told to lock to the other output. That is inferred from names and from where each value is consumed. The port source for groups E and F of the sync word comes from a different function,
  `JackToOutputPortSource` (`0x60068270`), which yields 4 or 5 for a jack on output channel 1 and 6 or 7 for output channel 2, the low bit set when the jack's dual-link field is 1. The close-time values (E to 4, F to 6,
  [video-io.md](video-io.md#the-global-sync-word-register-0x11)) equal the plain output 1 and output 2 values; the load-time value 7 for both is not one that function produces for a plain jack (inferred: a startup state).
- **GPI.** The two GPI jacks have no jack device of their own. The video driver reports a change of input bit 16 with messages `0x20` to `0x22` and sets
  the output "general-purpose output" through bit 30 of the global sync word ([video-io.md](video-io.md#the-global-sync-word-register-0x11)). That these are the GPI in and out of the card is inferred.
- **Routing modes** the library offers once the card is present (strings in `sgival.dll`): passthrough from composite in or SDI in to SDI out, from SDI in to composite or S-Video out;
  loopback from SDI out; "duallink" outputs (composite and SDI, S-Video and SDI, SDI and SDI) that carry program on one jack and alpha on the other. These are the user-mode view of the sources above.

### What is unknown for the SD1100

| Item | Route that would settle it |
|---|---|
| The connector's signals and which bus it carries (a local bus, the I2C master, the channel pixel ports), and which ASIC decodes the four channel windows | a board photograph, a service manual or schematic; Lithium or Cobalt documentation ([questions/visws-video-open.md](../../questions/visws-video-open.md)) |
| The SDI receiver, serialiser, reclocker and genlock parts | a sharper photograph of the four square 28 to 32 pin ICs on board 030-1337 or a board in hand; nothing in the drivers names them. A 1080-pixel third-party photograph of the board was re-read on 2026-11-29: the four package markings cannot be read at that size (about three pixels per character), so no part number is recorded |
| Whether the expander's upper two bits are a board revision, and what value the shipped card returns | a capture of the `SD1100\Version` registry value from a 540 with the card |
| The pixel clock, the ten-bit packing and the format numbers used by the SDI channels (shared with the analogue path) | [questions/visws-video-open.md](../../questions/visws-video-open.md) items 2 and 4 |
| The reference input's black-burst lock behaviour and the genlock delay unit beyond "CCIR 601 clock cycles" (guide p. 9) | no shipped software or published source depends on more |
| What the `4, 6, 7` source codes of the sync word mean exactly | decoding the destination fields of the sync word against a model's timing; the table readings above are the best present evidence |

## DA1100

### What the manuals state

- **Bus and slots.** A "32-bit PCI card", half size, universal PCI voltage, installable in any of the three PCI slots of the 320 or the six of the 540
  (guide pp. 1 to 4, 63). On the 540 slots 1 to 4 are the 5 V and universal 64-bit slots and 5 and 6 the 3.3 V and universal slots (540 guide p. 72). More than one card may be fitted; the
  control panel numbers them 1 to 3 (320) or 1 to 6 (540) and has a "blink optical output" button to find a card.
- **Connectors.** One DB15 on the bracket with a breakout cable (red coaxial AES-3id input, blue coaxial AES-3id output, two interchangeable video reference
  loop-through BNCs), two ADAT optical connectors (EIAJ RCZ-6901, 12.8 Mbps, one in, one out), and a video sync connector on the card edge for a cable to the
  system board (guide pp. 1, 16 to 19, 64 to 65). This is the connector set of SGI's own PCI Digital Audio Board (007-3502-003 Figure 1-1) minus the feature connector.
- **Internal video sync.** The 320 has one internal video sync connector near the bottom edge of the board; the 540 has one next to each of its top five PCI slots
  (guide pp. 2 to 5). The control panel's "Internal Video Sync Master" is one global choice among composite and S-Video in and out, and with an SD1100 also reference in and
  the four SDI jacks (pp. 30 to 32). In the guide's 320 example the single connector serves card 1 only (p. 46).
- **Audio.** ADAT 8 channels of 24 bits in and out; AES 2 channels (24-bit professional AES3-1997 or consumer IEC 958 / S-PDIF, selectable); AES may use the optical
  connectors instead of the coaxial ones, which then disables ADAT (pp. 23 to 29). Sample rates 32.00 kHz (AES only), 44.10 and 48.00 kHz "including high quality VCXO jitter attenuation". The card runs from its own
  crystals, from a video reference (internal or external), from an AES11 clock on its AES input, or from the ADAT optical input, and outputs AES11-1992 grade 2 clocks (pp. 63 to 64).
- **Host model.** The card appears to Windows NT as audio devices of the multimedia driver: five WAVE playback and five WAVE record devices per card by default, with the logical devices
  reconfigurable as mono, stereo or 8-channel (pp. 10 to 11, 59 to 61). Sample formats: 20 and 24 bit left-justified in four bytes with zero-filled low bits, or packed in three bytes; 16 bit; 8 bit unsigned (Appendix B, p. 67 to 68). The driver supports
  UST and MSC time stamps for the Digital Media SDK (p. 63). A workaround "start all active channels" holds queued buffers until the last device starts (p. 61).
- **Software to install** from the Digital Audio Installation CD (p. 6): `oemsetup.inf`, `sgirad.dll` (user-level driver), `sgirad.sys` (kernel-level driver), `sgiradmp.exe` (meter panel),
  `sgiradcp.exe` (control panel), `sgiradpi.dll` (shared library), `sgiradcp.cpl`, `sgiradmp.cpl` and `Readme.rtf`. It installs through the Multimedia Devices "Add" list and is
  listed as "Audio for SGI Digital Audio X.X" (1.1 for the first release). Updates "can be downloaded from the Supportfolio".
- **K-Sync.** The SD1100 guide says the DA1100 "also supports the SGI proprietary high-resolution K-Sync synchronization system" (p. 28). The DA1100 guide does not mention it.

### What the shipped software shows

- `SgiTray.exe` (24,848 bytes): `radHardwarePresent` (`0x40190c`) opens `\\.\SgiRad1` for reading and treats any valid handle as "a Digital Audio Card is installed";
  `radSoftwarePresent` (`0x401944`) looks for two files in the system directory. The tray menu then offers "Digital Audio Control Panel" (`sgiradcp.exe`) and "Digital Audio Meter Panel" (`sgiradmp.exe`).
  So the kernel driver names its first device `SgiRad1` (established; a second card is presumably `SgiRad2`, inferred).
- The video control panel and Video Abstraction Layer (`sgival.dll`, `sgivcp.exe`) carry a "KSync" jack and "Ksync Output" sync source, and the table of its source codes is in the SD1100 section above. Its
  existence in the analogue-only table means K-Sync output needs no SD1100.
- Nothing else in the pack touches the card. No PCI vendor or device ids appear in any string of the pack's drivers or libraries.

### DA1100 identity

**Verdict: the DA1100 is SGI's PCI Digital Audio Board, assembly 030-1441-001, and carries a RAD1.** Nobody has read a PCI identity from a
DA1100, so the silicon identity is **inferred**, from a document, a photograph and the IRIX driver binary, which agree and share no author. The board design match is **established**.

| Evidence | What it shows | Grade |
|---|---|---|
| IRIX *PCI Digital Audio Board Installation Guide* 007-3502-003, Table 1-2 (printed p. 8) | Lists assembly `030-1441-001` as one of the four boards the guide covers: "designed for the Silicon Graphics 320 and 540 Windows NT systems but is compatible with all IRIX-based platforms if the required software is installed". Its warning on the same page bars the other two early boards (030-0950-001 and -002) from the 320 and 540. | established (document) |
| A third-party photograph of a DA1100 in a 540 (1280 by 960) | Silkscreen "ASSY NO: 030-1441-001 REV A", so the DA1100 is that assembly. One photograph, read twice. | inferred |
| Same photograph, U18 | "LSI L2A0470 / RAD1 REV B / SGI (c) 1996 / 099-0142-002 / J 9843 / KOREA", the part marking of the Octane's RAD1. | inferred (one photograph; no second source or register read) |
| Same photograph, silkscreen "RADICAL (c) Copyright 1997 Silicon Graphics" | "RADICAL" is the name the IRIX `rad_dd` driver gives the board variant it selects when the PCI revision's high nibble is 13: `rad_vl_write_MUX_SEL_RADICAL` and `rad_vl_set_clockgen_RADICAL` are local function symbols, and `radical_default_aes_pro_subcode` is a string, in the IP27, IP30, IP32 and IP35 objects ([devices/rad1](../../devices/rad1/facts-outside-registers.md)). The driver's branch label and the board's silkscreen are the same word, so the card is the board 13 variant. | inferred (name match) |
| Connector and feature match across the two guides, below | One DB15 with a breakout cable, two ADAT optical connectors, AES-3id in and out, two video reference loops, ADAT and AES sharing the optical jacks. | established (both documents) |

Feature match between the DA1100 guide (007-3873-001) and the board guide (007-3502-003):

| Feature | DA1100 guide | Board guide | Same? |
|---|---|---|---|
| Bus and size | 32-bit PCI, half size, universal voltage (p. 63) | half-size PCI board (p. 2); Table 1-2 bars the early 030-0950 boards from the 320 and 540 "to prevent serious physical damage", which fits them being 5 V only (inferred); SGI's parts index, record 296, calls 030-1441-001 "3.3 or 5 volt" | yes |
| Bracket connectors | one DB15, two ADAT optical (pp. 1, 16 to 19) | breakout cable on one DB15, ADAT optical in and out (Figure 1-1, p. 2) | yes |
| Breakout cable | red AES-3id in, blue AES-3id out, black and green video reference loop BNCs, the loops interchangeable (pp. 16 to 17) | coaxial digital in (red), out (blue), two video ref loops (green, black) (Figure 1-3, p. 10); DB15 pinout: pin 2 digital in, 9 digital out, 3 and 5 video reference (Table 3-2, p. 19) | yes |
| AES | AES3-1997 professional and IEC 958 consumer, two channels, 24-bit, AES11 grade 2 sync in and out (p. 64) | AES3 professional and IEC 958 consumer, two channels, 24-bit, AES11 grade 2 (10 ppm) (Table 3-1, p. 18) | yes |
| ADAT | 8 channels, 24-bit, 12.8 Mbps, EIAJ RCZ-6901 connector (p. 65) | 8 channels, 24-bit, 12.8 Mbps, "SHARP multimode plastic fiber" connector (Table 3-1, p. 18) | yes; connector named differently |
| Optical jacks shared by ADAT and AES | selecting AES on the optical jack disables ADAT (pp. 23 to 29) | the same rule (p. 15) | yes |
| Rates | 32 kHz (AES only), 44.1 and 48 kHz with VCXO jitter attenuation (p. 64) | input 32 to 48 kHz continuous, output 32, 44.1 and 48 kHz, jitter attenuation at 44.1 and 48 (Table 3-1, p. 18) | yes |
| Video sync | locks to external video reference, or to the system's internal video sync through a six-pin cable (pp. 1, 63) | locks to video reference; a feature connector used only on Origin 200 media-ready servers (pp. 2, 3, 9) | close; see below |
| Time stamps | UST and MSC for the Digital Media SDK (p. 63) | not stated | the IRIX driver carries the UST counter ([devices/rad1](../../devices/rad1/README.md)) |

The one open comparison is the card-edge six-pin header (silkscreen P3, "video sync connector" in the DA1100 guide) against the board guide's
"feature connector". Both carry a cable to the host that synchronises the card, and Table 1-2 puts no Origin 200 restriction on 030-1441-001 (it does
on the other three). Whether P3 is the feature connector is **unknown**; the IP27 build of the IRIX driver is the only one carrying the
"feature connector not detected" message, and where it tests for it has not been traced.

The markings of the card's other chips are not recorded in this repository and are not graded here. The register-side coverage of the PCI-card model, and the delta from the Octane and Origin uses of the same chip, are in
[devices/rad1, the DA1100 as a card on the Visual Workstation's PCI host](../../devices/rad1/facts-outside-registers.md#the-da1100-as-a-pci-card-on-the-visual-workstations-host).

### What is unknown for the DA1100

| Item | Route that would settle it |
|---|---|
| PCI revision (`0xd0` inferred), subsystem ids and class code (vendor and device inferred `10a9:0005`; ASIC identity inferred, see above) | `oemsetup.inf` or `sgirad.sys` from the Digital Audio Installation CD (not held; checked again 2026-11-29: the held Digital Audio Option 1.0 CD is IRIX software and carries only the IRIX RAD driver module); a PCI configuration dump of a card |
| Interrupt pin, whether the Windows driver uses interrupts, and DMA differences from IRIX | the Windows driver or a PCI configuration dump; the IRIX driver imports no interrupt call, which says nothing about `sgirad.sys`. The slot wiring on the host side is known ([nt-hal.md](nt-hal.md)) |
| Whether the card-edge six-pin header is the board guide's feature connector | the board's schematic, or the IP27 driver's feature-connector test |
| The video sync cable's signals and how a card learns the field timing | the board's schematic or service guide; the RAD register file's sync status words are the receiving side only |
| K-Sync's signal and register use | nothing held states it; a DA1100 or SD1100 service document |

The audio survey already records the DA1100 as "inferred to be the same part family" as the PCI Digital Audio Board ([software/kernel/audio-survey.md](../kernel/audio-survey.md)). This page adds one more reason:
the DA1100 guide's connector set (ADAT in and out, AES-3id coax in and out, two video reference loops), sample rates, VCXO clock, AES11 and UST/MSC support are what the RAD register file describes, and the
user-mode driver is named `sgirad`. The chip marking and the board guide support the RAD1 identification (see the verdict above); the PCI identity stays inferred from the IRIX driver, as no Windows file or capture names it.

## No driver for either card

Searched, by file name and by every ASCII and UTF-16 string, for `sgirad`, `10a9`, `ven_10`, `SD1100`, `DA1100` and "digital audio card": the Digital Media Software 5.2.2 packs for NT 4.0 and for
Windows 2000 (104 files in each of two cabinets), the Cobalt Graphics 5.2.4 packs for both (33 files each), the Supplemental Software Kit 5.1 for Windows 2000 (222 software files and the two firmware files), the
112 SGI members of the NT 4.0 install and recovery discs that carry the 1999 builds of the same drivers, and the install discs' INF files. By member list only, from the disc images' directory listings: install discs 3 and 5 (third-party applications:
network management, browser, anti-virus, X server, file sharing, graphics tools), disc 4 (two application installers) and disc 2's `opt` directory (a 3D optimiser and runtime, from its
setup script). The only hits are `SgiTray.exe` (`sgirad` file and device names), `sgijack.sys` (the `\SD1100` registry key), the online Audio/Video guide in the kit (a PDF whose bookmarks name the DA1100 panels) and the 540
owner's guide in the kit's help files. There is no INF for either card and no file with `sgirad` in its name. The SD1100 needs none; the DA1100's driver is on its own CD. Routes tried; next: the Digital Audio
Installation CD, or an SGI support download of the Digital Audio Card software (none held; the guide's address `support.sgi.com/nt` is retired). Checked again on 2026-11-29: the SGI320WinNT disc images and the three InstallShield packs hold no file with `sgirad` in its name (the Digital Media 5.2.2 NT 4.0 pack was unpacked in full for this); a held "Digital Audio Option 1.0" CD is IRIX installable software (its inventory names the IRIX `rad_dd` module and audio libraries), not the Windows driver; the public Linux 2.4.37.11, 2.6.23 and 2.6.39 trees carry only the Visual Workstation's onboard audio (`vwsnd.c`), the frame buffer and the Lithium and Cobalt headers, with no video-channel, I2C-master, SD1100 or RAD code (positive control: `LI_PCIA_VADDR` is found in `asm-i386/lithium.h`).

## Datasheet stub proposal

A proposed stub for a model author: one row per fact, in the six ratings the model documents use. "Approximation" is a model choice and none is proposed here.

| Item | Rating | Basis |
|---|---|---|
| SD1100 present on the 540 only, in a proprietary board connector, not PCI | established | SD1100 guide p. 27; 540 guide Figure 2-6 |
| Connector set and signal formats of the SD1100 | established | SD1100 guide pp. 1, 3, 27 to 28 |
| SD1100 detection by a read of the expander byte at I2C write address `0x40` | software expectation (the read); inferred (the address link through the `0xff005000` mapping) | `sgival.dll` `ProbeForDigitalOptionBoard`; `sgijack.sys` mapping at `0x12328` |
| The expander is on the SD1100, not the system board | inferred | probe use plus the registry key name |
| Expander byte: bits 5:0 signal sense in three pairs, bits 7:6 board version | software expectation | `sgival.dll` `HardwareGetSignalPresent`, `sgijack.sys` `AnVidStoreOptionBoardInfoInRegistry` |
| NTSC against PAL meaning of sense states 1 and 2 | inferred | decoder status polarity |
| Four SDI channels share the four video windows, input channel 0 selects among four sources | inferred | `_jnJackToChannel` tables |
| Genlock and sync source codes 0 to 6 as above | software expectation (use); inferred (meaning) | tables read by `SetConfigGenlock`, `ChangeSyncSource` |
| SDI receiver, serialiser, genlock parts, pixel clock | unknown | no document or driver names them |
| DA1100: 32-bit universal PCI, half size, three slots on the 320, six on the 540 | established | DA1100 guide pp. 1 to 5, 63 |
| DA1100 connectors, sample rates, clocks, WAVE device model | established | DA1100 guide |
| DA1100 is the PCI Digital Audio Board design, assembly 030-1441-001 | established | 007-3502-003 Table 1-2 (p. 8); silkscreen on the board photograph; the connector and feature match above |
| DA1100 audio ASIC is a RAD1 (LSI L2A0470, "RAD1 REV B") | inferred (legible marking in one photograph; the board guide's RAD hinv line and the "RADICAL" silkscreen agree) | U18 marking on the 030-1441-001 board photograph; [DA1100 identity](#da1100-identity) |
| DA1100 is board 13, PCI revision `0xd0` | inferred | "RADICAL" silkscreen against the driver's board 13 label; a supported card in an Origin 3000 or Onyx 3000 is 030-1649-001 or 030-1441-001 (Table 1-2 bars the 030-0950 boards there) and those captures report 13.0, but they do not say which of the two it was; no capture shows the raw byte |
| DA1100 PCI id `10a9:0005` | inferred | public PCI ID list, `sgirad` name, connector set, RAD1 marking, IRIX driver registration |
| DA1100 kernel device name `\\.\SgiRad1` | software expectation | `SgiTray.exe` `radHardwarePresent` |
| DA1100 register file | inferred (same ASIC as the IRIX audio boards; Windows driver not held) | [devices/rad1](../../devices/rad1/README.md) |
| DA1100 interrupt, class and subsystem ids, K-Sync signal | unknown | driver not held |
| Internal video sync header on the system board: one on the 320, five on the 540 | established (document); unknown (signals) | DA1100 guide pp. 2 to 5 |
