# DMediaPro DM8 PCI audio option

## Identification (read this first)

**The DM8 is a commercial off-the-shelf audio design, not an SGI ASIC board.** Grade: controller **established**; "an M-Audio
Revolution 7.1 under an SGI name" **inferred** (strong). Other names: DM8, "Iris Audio Processor: version MAD" (the `mad` driver), the ICE1724 (Envy24HT) audio controller, an M-Audio Revolution 7.1 under an SGI name, and the audio function in Tezro tower captures, placed behind the PCI-to-PCI bridge (inferred, [Tezro bridge](../../platforms/ip35/tezro-ti-bridge.md)). Chip detail: [devices/ice1724](../ice1724/README.md). The evidence, in order of weight:

1. **Established.** The IRIX 6.5.30 driver for it, `mad_dd.o` (IP35 build, SHA-256
   `905a72a73b0351378bc32c265ddae66b4f9f696b31e0eb9d65993acba78c1518`), registers for PCI vendor `0x1412`, device `0x1724` in
   `mad_init` (`0x0`: `li a0,5138`, `li a1,5924`). `1412:1724` is the VIA/IC Ensemble ICE1724 (Envy24HT) in the public PCI ID
   list (pci.ids 2026.09.23).
2. **Established.** The SGI note *Important Note SGI DMediaPro DM8 PCI Audio Operation*, 007-4077-001 (2004), p. 2, shows the
   Linux enumeration of the board as `Multimedia audio controller: IC Ensemble Inc ICE1724 [Envy24HT] (rev 01)` and a loaded
   module `mad_dd`. The IRIX side reports it as `Iris Audio Processor: version MAD revision 1, number x` (same note, p. 2).
3. **Established.** `mad_create_subsys` (`0x1e4`) reads PCI config `0x2e` (sub-device ID, 2 bytes) and tests it against `0x3630`
   (`0x28c`..`0x294`). `1412:3630` is "M-Audio Revolution 7.1" under the ICE1724 entry in the public PCI ID list; the Linux driver's
   constant for the same card is `VT1724_SUBDEVICE_REVOLUTION71 = 0x12143036` (`revo.h`, Linux 7.2-rc7).
4. **Established.** The code that follows for that match is the public Revolution 7.1 hardware recipe: GPIO bit-banged serial
   control of two converters on chip selects 5 and 6 with chip addresses 1 and 3, a mute line on GPIO 22, an I2C EEPROM at `0xa0`.
   The function names carry the vendor's board name: `mad_init_revolution` (`0x2b2c`) and the table `mad_revo_logtolin`
   (`0x1fa8`). Detail: [devices/ice1724](../ice1724/README.md).
5. **Inferred.** Converters: AKM AK4381 (chip 1, front pair) and AK4355 (chip 2, six channels) match the public driver's
   programming of that board (see [ak4381](../ak4381/README.md), [ak4355](../ak4355/README.md)); the
   input converter AK5380 is unknown: it is named only in secondary reviews of the retail card ([ak5380](../ak5380/README.md)).

What is **not** established: the actual DM8 board's EEPROM and PCI config contents (no capture), whether SGI changed any
component, and the SGI manufacturing part number (none found in the SGI documents read). If the DM8's sub-device ID were not
`0x3630` the driver would take the AC'97 path instead, which gives a two-channel analog output; the manual's eight-channel
IRIX output list (below) argues against that, so the match is expected but unmeasured.

## Common questions, answered

- **What are the Tezro ICE1724 card's subsystem ID, EEPROM contents and converter parts?** The Tezro card is the same part the IRIX `mad` driver serves on the DM8. **Unknown** for the card's own subsystem vendor, EEPROM image and fitted converters. The driver's only board test is the subsystem device half at config `0x2e` against `0x3630`; on a match it runs the Revolution 7.1 recipe (AKM AK4381 front and AK4355 six-channel converters on GPIO-bit-banged serial chip selects 5 and 6, mute on GPIO 22) and otherwise four AC'97 register writes. That the recipe ran shows the driver took that path, not what the board holds. Settled by a configuration-space dump (words `0x00` to `0x3f`) and the 19 EEPROM bytes of a real card, or a board photograph. Detail: [Tezro ICE1724 questions](../../questions/tezro-ice1724.md).
- **What does the DM8 EEPROM image contain?** **Unknown** (no capture of a DM8 or Tezro card's EEPROM exists, and the public Revolution 7.1 driver carries no image of its own: it reads the card's). What software reads is 19 bytes (I2C address `0xa0`, word addresses 0 to `0x12`; absent when CCS13 bit 7 is clear), and by the public driver's layout (**inferred**, established): bytes 0 to 3 subsystem IDs, 4 size, 5 version, 6 to 9 the values copied to CCS04 to CCS07, 10 to 12 the GPIO direction (CCS18), 13 to 15 the GPIO write mask (CCS16 and CCS1F), 16 to 18 the GPIO data (CCS14 and CCS1E). The IRIX `mad_set_eeprom` (`0x2f54`, read in full) stores all of bytes 6 to 18: bytes 6 to 9 one byte each to CCS04 to CCS07, bytes 10 to 12 as one 24-bit word to CCS18, bytes 13 and 14 as a halfword to CCS16 and byte 15 to CCS1F, then bytes 16 and 17 as a halfword to CCS14 and byte 18 to CCS1E, with a 10 microsecond delay after the CCS18 and CCS1F stores (established). Register detail: [ice1724 page](../ice1724/README.md). The QEMU model carries **inferred** (its source says so): a 19-byte image with subsystem pair `0x1412:0x3630`, size and version bytes `0x13 0x02`, byte 6 = `0x43`, bytes 7 to 9 = `0x80 0x01 0x01`, and GPIO bytes chosen to leave the converter lines idle and unmuted. The only bytes the IRIX driver's behaviour constrains are byte 6 bits 1:0 = 3 (eight analog outputs) and the EEPROM-present strap; the rest, including the crystal bit, is an implementer choice with no evidence behind it (see the crystal answer below).
- **Which Fuel slot does the audio card take, and which way do its DMA words go?** Placement: in the one real Fuel inventory held (an owner-fitted M-Audio Revolution 7.1, the same part, adapter `1412:1724`), the ICE1724 lists at `PCI slot 2`, between the onboard QLogic controller (widget 15, device 1) and a FireWire board at `PCI slot 3`. The adapter lines follow widget order, bus E (widget 14) first, then bus F (widget 15) by ascending device: gigabit card (device 1), SAS board (device 2), then the QLogic (device 1), ICE1724 (device 2), FireWire (device 3), and the onboard IOC3 and USB (devices 4 and 5). Read that way the audio card is on bus F at device 2 and the SAS board is the second bus E card, not the other way round. Inferred from the listing order of one machine; the page [Fuel board](../../platforms/ip34/fuel-board.md#pci-option-slots) carries the slot table. It does not follow that the DM8 itself must use that slot: a 33 MHz card works in either bus. DMA order: `Mem_to_PCI_DMA` in the IP35 `mad_dd.o` (`0x1364`) asks the bridge's DMA address call for each buffer with flags `0x2020`, the data-transfer flag plus the "word values" flag (`0x2000`), so the bridge keeps 32-bit values intact for the little-endian controller; it never asks for byte-stream order. Established (the driver's request, read in full); the flag meaning is the installed header's. Sample words in the buffers are therefore little-endian dwords from the controller's side, big-endian values from the CPU's side. The unit the card's rings count in is on the [ICE1724 page](../ice1724/README.md#interleaved-and-stereo-dma).
- **Where only the board can answer.** The DM8's own vendor half of the subsystem ID, its EEPROM image and its crystal are not in any held document or capture. Best reading: device half `0x3630` (established: the driver's one test and the Revolution 7.1 recipe it runs), vendor half `0x1412` (inferred: the controller's default and the public list), and an EEPROM like the retail Revolution 7.1's (inferred: the public driver reads the card's own, so no image exists to copy). The model's stand-in image below is that approximation.
- **What are the DM8 subsystem IDs?** The device half is `0x3630`, the value the driver tests at config `0x2e` (established; the public ID list pairs `1412:3630` with the M-Audio Revolution 7.1). The vendor half (config `0x2c`) is **unknown** for the DM8 itself: the driver never reads it, and no capture is held. Settled by any published configuration dump of a DM8. With no EEPROM answering, the controller keeps its datasheet default `0x1412:0x1724` (see [the ICE1724 page](../ice1724/README.md)), and the driver's `0x3630` test then fails, so it takes the AC'97 path (**inferred**: the datasheet default plus the driver's test); the QEMU model presents `0x1724` as the subsystem device in that case and `0x3630` with the stand-in EEPROM.
- **What crystal frequency does the DM8 use?** **Unknown** for XIN1. The chip takes 24.576 or 49.152 MHz on XIN1 (CCS04 bits 7:6 = `00` or `01`; `1x` is reserved, so with bit 7 clear bit 6 is the select), and the board's EEPROM byte 6 decides; the driver's no-EEPROM default writes `0x40`, which selects 49.152 MHz. The driver sets the 128x bit for rates of 120 kHz and above, which does not discriminate: the datasheet forces that bit at 176.4 kHz whichever crystal XIN1 is, and the driver applies one rule to 176.4 and 192 kHz. XIN2 is 22.5792 MHz (**inferred** fitted, from the 44.1 kHz-family rate codes). Settled by a board photograph of the crystal markings or a CCS04 read. The QEMU model's stand-in EEPROM uses byte 6 = `0x43` (49.152 MHz); neither value has board evidence; see the EEPROM image answer above.

## Product facts

All from 007-4077-001 unless stated. **Established** as SGI's published statements.

- Name: "SGI DMediaPro DM8 PCI audio option card" (p. 1). Half-size PCI board (p. 1).
- Rear panel, left to right (p. 2 to 3): Surround Center L/R (silver, channels 7/8, IRIX only), Surround L/R (black, channels 5/6,
  IRIX only), Center/Subwoofer (orange, channels 3/4, IRIX only), Front L/R / Phones (green), Line In (blue, stereo), Mic In
  (pink, mono, TRS, electret power).
- Line out: dynamic range 106 dB typical, 1.26 V rms maximum, response +0.8/-3.0 dB, 20 Hz to 80 kHz. Mic in: 90 dB,
  1.45 V rms maximum. Line in: 105 dB (p. 3).
- Rates (kHz): 8, 11.025, 16, 22.05, 32, 44.1, 48, plus 96 and 192 on IRIX only. Playback 24-bit PCM up to 192 kHz (48 on Linux),
  record 24-bit up to 96 kHz (48 on Linux) (p. 3).
- Hosts "tested": Onyx4, Origin 350, Onyx 350 (p. 1). Single card on SGI Linux systems; IRIX takes one or two, needs IRIX 6.5.21
  or later (pp. 1, 4). "Recommended that it not be installed in other SGI systems" (p. 1).
- No digital connector is listed. The driver has a digital output interface (below); with no connector on the panel it is
  inferred to be unpopulated.
- Troubleshooting says to check the default input and output settings in the audio panel when two are installed (p. 4).

Machine support, graded separately:

| Machine | Evidence | Grade |
|---|---|---|
| Origin 350 / Onyx 350 / Onyx4 | tested hosts in 007-4077-001 p. 1 | established (SGI statement) |
| Tezro rackmount | media options list names "DMediaPro DM8 Audio I/O PCI option", 007-4643-003, p. 34; the slot diagram (Figure 3-3) marks "Bus 2, slot 1" with "(optional audio)" under it, p. 42 | established (SGI statement) |
| Tezro tower | options list "8-channel Digital Audio I/O board", 007-4564-001, p. 42. The text does not say DM8. | inferred that this is the DM8 (eight channels, same era) |
| Fuel | the hardware guide (007-4480-001, pp. 39 and 42) lists a "Digital Audio I/O board"; it does not name DM8. A Fuel owner's hinv with `Iris Audio Processor: version MAD revision 1, number 1` and the post's subject "DM8 audio card" (Usenet message-id `V1UGh.52430$Da4.30732@newsfe6-gui.ntli.net`) | 13 of 36 published Fuel hinv captures show MAD revision 1 (the table in [audio-drivers.md](../../software/kernel/audio-drivers.md), **established** as a count), and one [real Fuel's inventory](../../platforms/ip34/fuel-board.md#pci-option-slots) shows it for an owner-fitted M-Audio Revolution 7.1. **Inferred** that a DM8 ran in a Fuel (the post above; the MAD line names the audio processor, not the card); SGI support: **unknown** |
| Octane/Octane2 | `mad_dd.o` is in the IP30 build; the DM8 note does not list it | unknown: the driver carries a probe, nothing says SGI supported the board there. No MAD line appears in 29 Octane and 3 Octane2 captures of the published hinv corpus (the table in [audio-drivers.md](../../software/kernel/audio-drivers.md)), which shows no use but is not evidence of absence. The held Octane (007-3435-004) and Octane2 (007-4207-002, 2000 to 2002) owner's guides predate the board (2004) and name no digital-audio option board, so their silence does not decide it. Settling test: an Octane or Octane2 option list dated after 2004 (none held), or a capture from an owner who installed one |

## What the IRIX driver expects (`mad_dd.o`, IP35 build)

Register-level tables and byte-lane rule: [devices/ice1724](../ice1724/README.md). Summary, all **established** unless marked:

- **Probe.** `1412:1724`; attach at `mad_attach` (`0x14c`) maps BAR0 32 bytes and BAR1 128 bytes, sets latency timer all ones,
  PCI priority 1, then `mad_create_subsys`.
- **Revision.** Config byte `0x08` is placed in the hinv entry (revision 1 expected, see above).
- **Setup order** (`mad_create_subsys`): register the error handler, create the hardware-graph character device (the object's strings include `MAD%d`, `audio` and `mad_subsys`), add the inventory entry, read the EEPROM and copy it to the controller (or `0x40` to the configuration
  byte if no EEPROM), read the configuration (`0x414`), then run `mad_init_revolution` (Revolution path) or write four AC'97 registers
  (otherwise), and on both paths call `mad_set_rate(48000)` (`0x368`..`0x3e4`).
- **Interrupts.** None. No interrupt allocation or connection is imported by the object. Position is polled.
- **DMA.** Three streams. Analog capture at BAR1 `0x20`/`0x24`, multichannel analog playback at `0x10`/`0x14`, digital output at
  `0x40`/`0x44`; start/stop through BAR1 `0x18` with a software shadow. Capture samples are shifted right by 8 after reading.
  A buffer is translated with the Bridge's DMA address call; address limits are not established.
- **Rates.** `mad_set_rate` (`0x2268`) clamps and maps to a code in BAR1 `0x01`, sets the "128x" bit in BAR1 `0x02` for 120 kHz and
  above, pulses BAR1 `0x05` bit 7, and reprograms both converters with speed-dependent registers. The rate code is always written; the rest, converter writes included, runs only when CCS05 bit 7 (the I2S converter flag, EEPROM byte 7) is set (`0x22bc`, `0x22e4`), with the converters muted around it and the earlier mute state restored after.
- **Clocks.** One crystal master clock, named "Internal Clock" (`CrystalMclk`), one clock generator. No external clock sync
  appears (**inferred** from the absence of other master-clock strings; the driver has strings for none).
- **Interfaces** (strings at `0x6f10`..`0x7020`): Analog In (Line In, Microphone), Analog Out (Line Out), AES Out (AES Output).
  Physical-interface parameters: sample rate, master clock, gain, gain reference, wordsize, channels. The channel count for
  analog out is 8 when the configuration byte's low two bits are 3, otherwise 2 (`0x4a8`..`0x4c4`).
- **Timestamps.** The driver has no hardware time counter: `mad_enable_ust`, `mad_disable_ust`, `mad_reset_ust` and
  `mad_set_ust_offset` are 8-byte stubs, and `mad_get_hw_mscust` (`0x1340`) returns a software frame count plus a host time.
- **Errors.** `mad_error_handler` (`0x4d0`) prints "DMA Write/Read Error" or "PIO Write/read error" with the PCI address.
- **Mute.** `mad_gpio_mute` (GPIO 22); soft mute through converter register 1 (`mad_i2s_mute`, `0x2a88`, read in full): it sets or clears bit 0 of chip 1 register 1 and bit 1 of chip 2 register 1 from shadow bytes and writes both through `mad_gpio_write_spi_register`. After `mad_init_revolution` and the first `mad_set_rate`, chip 1 register 1 therefore holds `0x02` (de-emphasis off, unmuted) at 48 kHz and chip 2 register 1 `0x01` (un-reset, unmuted).
- **Digital output.** `mad_read_configuration` sets the driver's digital-output flag from CCS07 bit 0 (`0x478`..`0x49c`), and `mad_start_subsys` (`0x650`) and `mad_create_interfaces` (`0xa44`) create the digital output only when it is set. CCS07 is EEPROM byte 9; with no EEPROM it keeps its datasheet reset `0x01`, so the flag is set.

## Chips on the board

| Part | Role | Revision | Source | Grade |
|---|---|---|---|---|
| VIA/IC Ensemble ICE1724 (Envy24HT) | PCI audio controller | 1 (PCI revision) | driver probe; 007-4077-001 p. 2; hinv post | established |
| AKM AK4381 | front stereo DAC | not given | driver sequence vs public driver | inferred |
| AKM AK4355 | six-channel DAC | not given | same | inferred |
| AKM AK5380 | line/mic ADC | not given | secondary reviews only; no software path | unknown. Settled by: a photograph of the board's converter package marking, or a parts list; no driver reads the ADC, so no binary route exists |
| 24Cxx-style I2C EEPROM at 8-bit address `0xa0` | board configuration | not given | `mad_read_eeprom` (`0x2d50`) | established as a device at that address; part unknown. `mad_read_eeprom` reads 19 bytes at word addresses 0 to 0x12 through `mad_i2c_read`, which writes the device address (CCS10) and one byte address (CCS11) and reads the data (CCS12). The controller has only that one 8-bit address register and no burst transfers, so the part takes a one-byte address: a 24C01 to 24C16 class device, and the datasheet names a 24C02 (**inferred**). The exact part needs a photograph of the board's EEPROM marking or a parts list |

## Checks against the controller datasheet

The preliminary ICE1724 datasheet ([chip page](../ice1724/README.md#vendor-datasheet-facts)) settles the register layout
and the controller's clock and DMA rules. Applied to this board:

- **Inferred.** The DM8 uses the Envy24HT, not the Envy24PT. The PT part is limited to 96 kHz and 16 GPIO in the public driver's
  handling. The DM8 note lists 192 kHz playback, so the HT is the match.
- **Inferred.** The front pair sits on `PSDOUT0` and the three pairs for the six-channel converter on `PSDOUT1` to `PSDOUT3`. This
  follows the datasheet's slot-to-pin table; no schematic confirms it.
- **Inferred.** The input converter, if it is the AK5380, samples only from 4 to 96 kHz. Records at 176.4 and 192 kHz would then have no
  valid converter data, although the controller runs every stream at one rate.
- **Inferred.** The DM8 has no S/PDIF output connector, so the transmitter is probably not fitted, though the IRIX driver exposes a digital
  output stream whenever CCS07 bit 0 is set. The datasheet's presence bit in CCS07 would settle it on a real board.
- **Unknown.** The XIN1 crystal. The datasheet allows 24.576 or 49.152 MHz on XIN1 (CCS04 bits 7:6) and 22.5792 MHz on XIN2. The IRIX driver copies the system
  configuration byte (CCS04) from EEPROM byte 6, so the board's EEPROM decides it; the driver's no-EEPROM default writes `0x40` (`mad_create_subsys` `0x34c`), which selects
  49.152 MHz. The driver's setting of the 128x bit for 120 kHz and above (`0x22f4`) does not discriminate: the datasheet forces it at 176.4 kHz on either crystal, and 192 kHz needs either the 49.152 MHz crystal or the 128x clock with 24.576 MHz, so both crystals fit. The QEMU model's stand-in EEPROM selects 49.152 MHz; neither choice has board evidence.
- **Inferred.** XIN2 (22.5792 MHz) is fitted: the driver's 44.1 kHz family uses rate codes 8 to 12 (`mad_set_rate`, table in [devices/ice1724](../ice1724/README.md)), and the datasheet
  routes codes `1000` to `1011` to XIN2 (the table's code 12, 176.4 kHz, is outside that range; its source clock is not stated).
- **Subsystem id, summary.** The device half (config `0x2e`) is tested for `0x3630` and nothing else of the subsystem is read (established); the vendor half, the EEPROM image
  (bytes 0 to 3 are the subsystem ids in the public driver, bytes 6 to 18 feed CCS04 to CCS1F) and the subsystem vendor are **unknown**: no published capture or document of a DM8's
  EEPROM exists in the retained sources, and the public Revolution 7.1 driver carries no EEPROM image of its own to borrow (`sound/pci/ice1712/revo.c` reads the card's EEPROM).

## Unknowns and what would settle them

| Unknown | Route |
|---|---|
| The DM8's own PCI config (sub-vendor, sub-device, revision) and EEPROM image | none in software; any published `lspci -vv`/EEPROM dump of a DM8; a hinv `-vm` capture of a DM8 would give the revision only |
| ICE1724 DMA size unit (resolved in the ICE1724 notes): the playback count is dwords less one, as the datasheet says and as the driver's zeroing call implies. Left open here: a measured buffer wrap on a DM8 would confirm it | A measured buffer wrap on a DM8 |
| ICE1724 soft-reset effect on this chip (the sibling part's datasheet differs) | A measurement on a DM8; no published source for this chip |
| Converter register field meanings | Answered on [the AK4381](../ak4381/README.md#register-map) and [AK4355](../ak4355/README.md#register-map) pages from the held AKM datasheets (MS0152-E-00 and MS0063-E-01). What stays open is whether the DM8 fits those parts at all, rated inferred above |
| SGI part number, and whether SGI changed anything | SGI parts lists, or a board photograph |
| Whether SGI supports the board on Fuel and Octane (driver present, board unlisted) | an SGI option list naming the DM8 for either; for Octane also a hinv capture that shows the MAD line. Fuel captures with the line exist (13 of 36), but the line does not name the card |
| The AC'97 path's board | none in these media; could be an earlier or other-OEM board |

## Behaviour checklist

The board has no ASIC of its own, so its behaviour is its controller's plus the converter wiring; the rows point at the controller page where that holds.

| Section | Answer |
|---|---|
| register map | [ICE1724 registers](../ice1724/registers.md) and, for the converters, [AK4381](../ak4381/README.md#register-map) and [AK4355](../ak4355/README.md#register-map) |
| reset values | [Reset and power](../ice1724/README.md#reset-and-power) and [the converters' reset values](../ak4381/README.md#reset-values) |
| bring-up sequence | [What the IRIX driver expects](#what-the-irix-driver-expects-mad_ddo-ip35-build) (setup order) |
| interrupts | [What the IRIX driver expects](#what-the-irix-driver-expects-mad_ddo-ip35-build) (none; position is polled) and [ICE1724 interrupts](../ice1724/README.md#interrupts) |
| DMA and descriptor formats | [What the IRIX driver expects](#what-the-irix-driver-expects-mad_ddo-ip35-build) (three streams) and [ICE1724 DMA](../ice1724/README.md#interleaved-and-stereo-dma) |
| byte order | [Windows and byte lanes](../ice1724/README.md#windows-and-byte-lanes) |
| error behaviour | [ICE1724 error behaviour](../ice1724/README.md#error-behaviour) and the driver's error handler in [What the IRIX driver expects](#what-the-irix-driver-expects-mad_ddo-ip35-build) |
| timing and ordering | [What the IRIX driver expects](#what-the-irix-driver-expects-mad_ddo-ip35-build) (rate change order) and [ICE1724 converter timing](../ice1724/README.md#converters-on-the-gpio-port-revolution-path) |
| revision differences | Unknown: whether SGI changed the board between revisions, and the board's own PCI revision beyond the controller's revision 1; would be settled by SGI parts lists or a board photograph, or a `hinv -vm` capture of another DM8 (see [Chips on the board](#chips-on-the-board) and [Unknowns](#unknowns-and-what-would-settle-them)) |
| software expectations | [What the IRIX driver expects](#what-the-irix-driver-expects-mad_ddo-ip35-build) |
| pixel formats and arithmetic | Not applicable: an audio board with no pixels; the sample word layout is on [the ICE1724 page](../ice1724/README.md#interleaved-and-stereo-dma) |
| algorithms | [Output gain table](../ice1724/README.md#output-gain-table) and the rate table on [the ICE1724 page](../ice1724/README.md#converters-on-the-gpio-port-revolution-path) |
| errata and driver workarounds | [Checks against the controller datasheet](#checks-against-the-controller-datasheet) and [ICE1724 datasheet defects](../ice1724/README.md#datasheet-defects-and-the-working-reading-for-each) |
| board wiring | [Product facts](#product-facts) (rear panel) and [GPIO pins and the converter bus](../ice1724/README.md#gpio-pins-and-the-converter-bus) |

Checklist: complete

## Cold read

Last read at 31e299e75343 on 2026-12-24: 6 gaps fixed, 8 hardware-only, 3 model approximations listed below.

- The EEPROM image is a 19-byte stand-in the model writes with subsystem `0x1412:0x3630`, size and version bytes `0x13 0x02`, byte 6 `0x43` and byte 9 (CCS07) `0x01`, so IRIX creates a digital output the board has no listed connector for; no board image is held.
- With no EEPROM answering, the model presents subsystem device `0x1724` and the driver takes the AC'97 path; the page leaves the no-EEPROM subsystem unknown.
- The model's stand-in EEPROM selects the 49.152 MHz XIN1 crystal; the board's crystal is unknown.
