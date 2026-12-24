# VIA/IC Ensemble ICE1724 (Envy24HT) PCI audio controller

Also known as: Envy24HT, VT1724, the DM8's audio controller, the "Iris Audio Processor: version MAD" in hinv, the Tezro and Origin 350 PCI audio card, PCI `1412:1724`.

Mode: **no-spec** (the driver-derived facts below come from the binary; the vendor datasheet in the section after them gives the register layout and reset values; the public Linux `sound/pci/ice1712` driver, Linux 7.2-rc7 `envy24ht.h`,
`ice1724.c` and `revo.c`, was read after the binary and only for names and conflicts). The part is not an SGI chip. It is
the controller of the SGI DMediaPro DM8 PCI audio option, see [devices/dm8/README.md](../dm8/README.md) for the board,
and [software/kernel/audio-survey.md](../../software/kernel/audio-survey.md) for where it sits among the audio options.

Source of every fact below: the IRIX 6.5.30 driver object `mad_dd.o` of the IP35 build
(`IP35/usr/cpu/sysgen/IP35boot/mad_dd.o`, SHA-256 `905a72a73b0351378bc32c265ddae66b4f9f696b31e0eb9d65993acba78c1518`),
disassembled with relocations; addresses are offsets in its `.text`. The IP27 and IP30 builds carry a different build of the
same driver (SHA-256 `d9e547d6...` and `4875d7f8...`); their registration call has the same two constants, nothing else was
compared.

## Identification

- **Established** (driver code; the public ID list names the part). `mad_init` (`0x0`) calls the PCI driver registration with vendor `0x1412` (loaded as 5138) and device
  `0x1724` (5924) and no flags. `0x1412:0x1724` is the ICE1724/VT1720 Envy24HT/PT in the public PCI ID list (pci.ids 2026.09.23).
- **Established** for the driver code; **established** for the printed line (hinv post and 007-4077-001 p. 2). The hinv line the driver's inventory entry produces is `Iris Audio Processor: version MAD revision N`.
  `mad_create_subsys` (`0x1e4`) reads PCI config byte `0x08` (the revision, size 1) and passes it as the state of an
  inventory entry of class 10 and type 7 (`0x2ec`..`0x300`). A user's hinv from a Fuel with the DM8 shows `revision 1`
  (Usenet message-id `V1UGh.52430$Da4.30732@newsfe6-gui.ntli.net`), and the SGI DM8 note shows the Linux enumeration of the
  same board as `ICE1724 [Envy24HT] (rev 01)` (007-4077-001, p. 2). Revision 1 is therefore the controller revision the driver
  was written against.
- **Established.** Sub-device check: `mad_create_subsys` reads config `0x2e` (size 2) and compares it with `0x3630`
  (`0x28c`..`0x294`). Equal sets the per-device "Revolution" flag (offset 5528 of the device record) to 1; unequal leaves it 0
  and the AC'97 setup path at `0x3a4`..`0x3d8` runs instead. `1412:3630` is "M-Audio Revolution 7.1" in the public PCI ID
  list; the same value is `0x12143036` in the Linux driver's `revo.h` (the Linux constant holds the EEPROM byte order: Linux builds `0x12143036` as `swab16(vendor) << 16 | swab16(device)` from vendor `0x1412` and device `0x3630`, `ice1724.c` lines 2256-2273 at commit `db2ddb87143519e20a95aa36c60b36107b736a58`, and its EEPROM path reads EEPROM bytes 0 to 3 little-endian into the same value; which EEPROM bytes land in which half of config `0x2c` the datasheet does not say, and IRIX compares only the 16-bit value at config `0x2e` with `0x3630`, never the vendor half; established). The
  IRIX driver never tests the sub-vendor word.
- **Established** (datasheet p. 3-5, PCI2C). With no EEPROM the subsystem word at config `0x2c` keeps its default `0x17241412`: subsystem vendor `0x1412`, subsystem device `0x1724`. The register text says "same as vendor ID" for that case, which would give `0x1412` for both halves; the default-value line is taken (it equals vendor and device IDs of the part). **Established:** the IRIX driver then fails its `0x3630` check and takes the AC'97 path ([AC'97 variant](#the-ac97-variant-inferred-to-be-unused-by-the-dm8)).
- **Unknown:** what the DM8's own EEPROM and config space read. No capture is held; a read of a real card's configuration space and EEPROM would settle it. See the questions in
  [questions/README.md](../../questions/README.md).

## Windows and byte lanes

- **Established.** `mad_attach` (`0x14c`) maps two windows through the Bridge PCI window call: window space 8 at offset 0, 32
  bytes (BAR0), and space 9 at offset 0, 128 bytes (BAR1), both with the flag word 8192. The sizes equal the public driver's
  controller-register (CCS) block of 0x20 bytes and multitrack block (MT) of 0x80 bytes. It also writes config byte `0x0d`
  (latency timer) with all ones (truncated to a byte), and sets the PCI priority to 1.
- **Established.** Every byte access in the driver is at `offset ^ 3` and every halfword access at `offset ^ 2`; words
  are at the offset. This is a big-endian CPU reading little-endian registers in the lane arrangement the IRIX PCI
  window gives; read the tables with the register offset, not the address.
- **Established.** The IRIX driver uses no interrupt (the chip has one, `INTA#`; see [Interrupts](#interrupts)). The driver imports no interrupt allocation or connect call (the import list holds
  only the PIO window, DMA address translation, PIO flush read and error registration calls). The DMA position is read from the
  device by `mad_update_dev` (`0x105c`).

## PCI configuration space: base address registers

What the part returns when software writes all ones to each base address register and reads it back (the size probe IRIX does
through the PCI bridge driver; also searched as ICE1724 BAR2, BAR3, config `0x18`, `0x1c`):

| Config offset | Reads back | Meaning | Grade |
|---|---|---|---|
| `0x10` (BAR0) | `0xffffffe1` | 32-byte I/O window (bits 31:5 writable, bits 4:1 zero, bit 0 reads 1); the datasheet says the 32 bytes include the UARTs and game port (p. 3-4), and no byte map for the game port is given (unknown) | established (IC Ensemble datasheet 0.91, pp. 3-4 and 3-5) |
| `0x14` (BAR1) | `0xffffff81` | 128-byte I/O window (bits 31:7 writable, bits 6:1 zero, bit 0 reads 1) | established (same pages) |
| `0x18`, `0x1c` (BAR2, BAR3) | `0x00000000` | not implemented: the datasheet's configuration table (p. 3-1) lists both offsets as unused and gives no read value, so the answer is the PCI base specification's rule that an unimplemented register is hardwired to zero | inferred |

Software that finds a zero read-back skips the register (that is what the base specification asks of bus enumerators). A read
of the real part would settle the inference; none is held.

## Controller registers (BAR0, "CCS")

| Offset | Width | Access in `mad_dd.o` | Label |
|---|---|---|---|
| `0x04` | byte | `mad_read_configuration` (`0x414`) reads bits 1:0; `mad_set_eeprom` (`0x2f54`) writes EEPROM byte 6 here; with no EEPROM `mad_create_subsys` stores `0x40` (`0x34c`) | established (code read); role "system configuration, bits 1:0 = number of stereo DACs less one" **inferred** from the public header and the driver's use: value 3 sets the analog output channel count to 8, 0..2 to 2 (`0x4a8`..`0x4c4`) |
| `0x05` | byte | read: bit 7 sets the per-device "I2S converter" flag (`0x464`..`0x474`); written from EEPROM byte 7 | established (code read); role inferred (AC'97 configuration byte) |
| `0x06` | byte | written from EEPROM byte 8 | established (code read); role inferred (I2S features) |
| `0x07` | byte | read: bit 0 sets the "digital output present" flag (`0x478`..`0x48c`); written from EEPROM byte 9 | established (code read); role inferred (S/PDIF configuration) |
| `0x10` | byte | I2C device address, written `0xa0` (`mad_i2c_read`, `0x2ce4`) | established; role inferred |
| `0x11` | byte | I2C byte address | established; role inferred |
| `0x12` | byte | I2C data, read | established; role inferred |
| `0x13` | byte | bit 7 tested (EEPROM present, `0x2d58`); bit 0 polled for busy | established (code read); role inferred |
| `0x14` | half | GPIO data bits 15:0, read and written (`mad_gpio_read` `0x2768`, `mad_gpio_write` `0x2790`) | established (code read); role inferred |
| `0x16` | half | GPIO write mask bits 15:0, from EEPROM bytes 13 and 14 | established (code read); role inferred |
| `0x18` | word | GPIO direction (24 bits), from EEPROM bytes 10 to 12 | established (code read); role inferred |
| `0x1e` | byte | GPIO data bits 22:16 | established (code read); role inferred |
| `0x1f` | byte | GPIO write mask bits 22:16, from EEPROM byte 15 | established (code read); role inferred |

Order matters in `mad_set_eeprom`: stores to `0x04`, `0x05`, `0x06`, `0x07`; then `0x18`; a 10 microsecond delay; then `0x16`
and `0x1f`; another 10 microsecond delay; then `0x14` and `0x1e`. The delays come from the delay-slot placement of the
`us_delaybus(10)` calls (`0x2fe0`, `0x301c`): the store in the slot runs first, the delay after.

The mapping "EEPROM bytes 6..18 go to these registers" equals the public driver's `ICE_EEP2_*` table. The EEPROM itself is at
I2C address `0xa0`; `mad_read_eeprom` (`0x2d50`) returns "absent" when bit 7 of `0x13` is clear, reads bytes 0..3 and
treats an all-ones first word as "blank", then reads bytes 4 to 18. **Established**: byte index, the blank test and the final
copy. The meaning of bytes 0..3 (the subsystem IDs in the public driver) is **inferred**.

## Multitrack registers (BAR1, "MT")

| Offset | Width | Access | Label |
|---|---|---|---|
| `0x01` | byte | sample rate code written by `mad_set_rate` (`0x2268`) | established (code read). The codes the function selects (`0` for 48 kHz, `4` for 32 kHz, `2` for 12 kHz, `11` for 88.2 kHz) equal the public driver's rate table; the full table is below. |
| `0x02` | byte | bit 3 set for rates at or above 120000 Hz, cleared below (`0x22f4`..`0x2318`) | established (code read); "128x master clock" role **inferred** from the public name |
| `0x05` | byte | bit 7 set, 10 microsecond delay, cleared during a rate change (`0x2324`..`0x236c`) | established (code read); role (a converter reset line) **inferred** |
| `0x10` | word | start address of the playback buffer, mode 1 (`0xf80`..`0xf88`) | established (code read); role inferred (public name `PLAYBACK_ADDR`) |
| `0x14` | word | playback size, written with the dword count less one (`0xf90`..`0xf98`) | established (code read, `mad_start_dma` read in full); the count is dwords less one (see Unit, below) |
| `0x18` | byte | DMA control. The driver keeps a shadow byte (offset 5496 of the device record) and writes it here at start and stop: bit 0 for mode 1, bit 1 for mode 0, bit 7 for mode 3 | established (code read); the datasheet names bit 0 interleaved/PDMA0 playback, bit 1 RDMA0 record, bit 7 S/PDIF out/PDMA4 (p. 4-20). The other engine bits, never written by IRIX: bit 2 RDMA1, bits 4, 5, 6 PDMA1, PDMA2, PDMA3 (valid only when MT19 frees them: 11b, above 01b, above 00b); bit 3 reads 0 |
| `0x19` | byte | burst/active streams: written 0 when the analog output has 8 channels, 3 otherwise (`0xf68`..`0xf7c`, `0xfe8`..`0xfec`) | established (code read); role inferred |
| `0x20` | word | capture buffer address, mode 0 (`0xf2c`..`0xf34`) | established (code read); role inferred (`CAPTURE_ADDR`) |
| `0x24` | half | capture size, dword count less one (`0xf3c`..`0xf4c`) | established (code read); role inferred |
| `0x40` | word | S/PDIF output buffer address, mode 3 (`0xfac`..`0xfb4`) | established (code read); role inferred (`PDMA4_ADDR`) |
| `0x44` | half | S/PDIF output size, dword count less one (`0xfbc`..`0xfcc`) | established (code read); role inferred |

Stream modes (`mad_start_dma`, `0xe48`, selects on the mode word at offset 704): 0 is the analog capture stream, 1 the analog
output stream, 3 the digital output stream. Mode 2 does not appear. The shadow of `0x18` is written to the hardware in the common
tail (`0xecc`..`0xee0`). The stop routine (`mad_stop_dma`, `0xff0`) clears the stream's bit in the shadow and writes it back.

Position: `mad_update_dev` (`0x105c`) reads, for mode 0, the capture-size register `MT+0x24` through a PIO flush read
(`0x10f4`..`0x1104`); for mode 1, `MT+0x10`; for mode 3, `MT+0x40` (`0x1298`, `0x12d8`), subtracts the buffer start and shifts
right by 2. Capture samples are then arithmetic-shifted right by 8 in place (`0x117c`, `0x11dc`), so the buffer holds 24-bit
samples in 32-bit words. **Established** for the reads and the shift, **inferred** for "current address register" semantics.

The DMA buffer address passed to these registers is the Bridge's bus-address translation of the kernel buffer
(`Mem_to_PCI_DMA`, `0x1364`, flags `0x2020`). The ring size and alignment are not established.
The address limit: the datasheet never mentions dual-address cycles, so 32-bit buffer addresses are **inferred**. Two
public drivers agree. OpenBSD applies its 28-bit DMA limit only to the non-HT Envy24 (`envy.c` at the OpenBSD pin `7011342f6a72`: the limit is defined at line 1835 and tested at line 1859). FreeBSD creates a
32-bit DMA tag for the HT part (`envy24ht.c` on the main branch, lines 2420 to 2432, `BUS_SPACE_MAXADDR_32BIT`). These are software expectations.

## Converters on the GPIO port (Revolution path)

The driver's Revolution path programs two serial-control converters by bit-banging GPIO. The GPIO bit assignments below are
the same as the public `revo.h`; the **bit-banging itself is established from the binary**.

- GPIO bit 1 is the serial clock, bit 3 the data out, bits 4, 5, 6 the chip selects (active low), bit 22 the mute line
  (`mad_gpio_write_bit` `0x27b8`, `mad_gpio_assert_cs` `0x29e8`, `mad_gpio_deassert_cs` `0x2a34`, `mad_gpio_mute` `0x2a64`).
  `deassert` ORs `0x70` into the GPIO word. Chip 1 asserts bit 5, chip 2 asserts bit 6. **Established.**
- A register write (`mad_gpio_write_spi_register`, `0x28d8`): data low, clock high; assert select; send the 8-bit word
  `(chip-address << 6) | 0x20 | (register & 0x1f)` most significant bit first, then the 8-bit value the same way, each bit as
  clock low, 1 microsecond, data, 1 microsecond, clock high, 1 microsecond; deassert. The chip address is 1 for chip 1 and 3 for
  chip 2 (`0x28c4`, `0x28cc`: `0x40` and `0xc0`). The function also stores the value in a shadow table at offsets 5497 and 5502
  of the device record (`0x29d8`, `0x29e0`). **Established.**
- **Rate to code table (established, `mad_set_rate` `IP35boot/mad_dd.o` 0x2268, 1280 bytes, read in full).** The routine returns at once when the
  request equals the rate it last set (the word at record +0x15a0). Otherwise it snaps the request to the first row below whose
  limit is above it (rows are tested in order), then writes the code at register `0x01`:

  | requested rate below (Hz) | snapped to (Hz) | code |
  |---:|---:|---:|
  | 8800 | 8000 | 6 |
  | 10312 | 9600 | 3 |
  | 11512 | 11025 | 10 |
  | 14000 | 12000 | 2 |
  | 19025 | 16000 | 5 |
  | 23025 | 22050 | 9 |
  | 28000 | 24000 | 1 |
  | 38050 | 32000 | 4 |
  | 46050 | 44100 | 8 |
  | 56000 | 48000 | 0 |
  | 76100 | 64000 | 15 |
  | 91076 | 88200 | 11 |
  | 136200 | 96000 | 7 |
  | 184200 | 176400 | 12 |
  | (everything above) | 192000 | 14 |

  Code 13 is not produced. The table equals the public driver's rate table entry for entry (48000 is 0, 24000 is 1, 12000 is 2,
  9600 is 3, 32000 is 4, 16000 is 5, 8000 is 6, 96000 is 7, 44100 is 8, 22050 is 9, 11025 is 10, 88200 is 11, 176400 is 12, 192000
  is 14, 64000 is 15). The snapping limits are not in the public driver. A snapped value outside the exact table cannot occur; the routine's fallback for it returns 0 without writing.
- Chip 1 takes registers 0 to 4 (`mad_init_revolution`, `0x2b2c`; values `0x0c`, `3`, `0`, `0xff`, `0xff`, then `0x0f` to
  register 0). Chip 2 takes registers 0 to 10. The rate-dependent registers are chip 1 register 1 (`3`, `11` or `19` for rates
  below 60000, below 120000 and above) and chip 2 register 2 (`14`, `30` or `46`). The attenuation registers are chip 1 registers
  3 and 4 and chip 2 registers 4 to 9, loaded from the shadow table (`mad_set_rate`, `0x23c0`..`0x24d0`). **Established**.
- **Initial register values (established, `mad_init_revolution` 0x2b2c read in full; each call is `mad_gpio_write_spi_register(ctx,
  chip, register, value)` and the value is the call's delay-slot load).** Chip 1: register 0 `0x0c`, 1 `0x03`, 2 `0x00`, 3 `0xff`,
  4 `0xff`, then register 0 again `0x0f`. Chip 2, in order: register 1 `0x02`, 0 `0x06`, 2 `0x0e`, 3 `0x01`,
  4 to 9 `0xff` each, 10 `0x00`, then register 1 again `0x03`. The function ends with `mad_i2s_mute(ctx, 0)` and
  `mad_gpio_mute(ctx, 0)`.
- **Mute line polarity (established for the driver, inferred for the board).** `mad_gpio_mute(ctx, m)` writes GPIO 22 as
  `m == 0` (`0x2a64`, `sltiu a2,a1,1`): 1 when unmuting, 0 when muting. The public Linux `revo.h` (commit
  `db2ddb87143519e20a95aa36c60b36107b736a58`) says the same: bit 22 `0 = all mute, 1 = normal operation`. `mad_i2s_mute` (0x2a88)
  sets bit 0 of chip 1 register 1 and bit 1 of chip 2 register 1 to mute and clears them to unmute, taking each value from the shadow
  byte (5498 and 5503) and writing it to the converter through `mad_gpio_write_spi_register` (`0x2ab0`, `0x2acc`, `0x2afc`, `0x2b1c`).
  Init ends unmuted, so after it chip 1 register 1 holds `0x02` and chip 2 register 1 holds `0x01` (**established**, code read).
- **Converter reset polarity (established).** The reset pulse sets MT 0x05 bit 7, waits 10 microseconds and clears it
  (`mad_set_rate`, 0x2324 to 0x236c). Linux's `revo_i2s_mclk_changed` does the same and its comment calls the set state "assert PRST# to
  converters", so bit 7 set asserts the active-low reset (`revo.c`, same commit). Whether the DM8's board wires it so is **inferred**.
  The converters' own reset bit (bit 0 of register 0, AKM's RSTN, inferred from the AK4381 and AK4355 pages) is written `0x0c` and `0x06` first (bit 0 clear) and `0x0f` to chip
  1 at the end: chip 1 is released from reset by the last write; chip 2 register 0 is never written with bit 0 set in this function.
- Which parts these are is **inferred**: chip 1 matches the AKM AK4381 (stereo, two attenuation registers, double and quad speed
  bits in register 1) and chip 2 the AKM AK4355 (six attenuation registers, speed bits in register 2), which is exactly
  the pair the public driver programs on the 1412:3630 card with chip addresses 1 and 3. See [../ak4381](../ak4381/README.md)
  and [../ak4355](../ak4355/README.md). No code in the driver names either part.
- The analog gain code maps a 0..255 level through the table `mad_revo_logtolin` (`0x1fa8`, 256 bytes in `.data`) into
  those attenuation registers (`mad_set_i2s_analog_gain`, `0x1b84`); the contents are under [Output gain table](#output-gain-table).
- There is no code path that writes a converter for the analog input. The analog input gain range the driver reports is fixed.
  This agrees with the public pages' ADC (see [../ak5380](../ak5380/README.md)) being a no-control-interface part, and with the
  Usenet report that the input level cannot be changed on this card (hinv post above).

## The AC'97 variant (inferred to be unused by the DM8)

If the sub-device check fails, `mad_create_subsys` writes AC'97 registers `0x18`, `0x1a`, `0x0e` and `0x1c` (`mad_ac97_write`,
`0x306c`) through MT bytes `0x04` (index), `0x05` (command/status) and halfword `0x06` (data), polling status bits `0x30` and `0x08`
before and bit `0x20` after, 65536 loops each. **Established** (code read). Which board takes this path is **unknown**; the DM8
manual's connector list (mic, line in, three line outs, headphone) is the Revolution 7.1 shape. A photograph or schematic of the card that carries an AC'97 codec would settle it.

## Tezro placement

On the Tezro tower the controller is inferred to sit behind the TI PCI2050 at IO9 bus 0 device 2, as
device 2 of the secondary bus; the bridge driver's behaviour, the exact multi-master condition (two or
more bus masters behind the bridge) and the interrupt swizzle are in
[questions/tezro-ice1724.md](../../questions/tezro-ice1724.md). The driver imports no interrupt
call and never writes the interrupt mask or status registers, whose reset state masks every source.

Evidence behind the placement (inferred, published `hinv` listings; nothing here was observed on a machine):

- Twelve Tezro listings print both `104c:ac28` and `1412:1724` at "PCI slot 2". Only two of them also print a board list for the IO9
  buses: one puts an IOC4 at IO9 bus 0 device 1 and a PCI serial board at bus 1 device 2 (so bus 1 device 2 is taken, and no listing
  prints the bridge's own position), the other has the same bus-1 board list. A third bus must therefore hold the controller, and the
  PCI2050 is the only PCI-to-PCI bridge listed. The slot printed for a function behind a bridge is its device number on the secondary
  bus, because the IRIX bridge driver passes the scan index as the slot (inferred from the listing and the driver).
- **Unknown:** whether the controller is the only device behind the bridge, the secondary-bus IDSEL wiring, and which board (interface
  board or I/O daughtercard) carries the bridge and the controller. A Tezro board schematic or a configuration dump of the bridge's
  secondary bus would settle it. The tower guide shows analog audio jacks on the I/O daughtercard (second-hand).
- Five Tezro listings show an SGI RAD controller (`10a9:0005`, hinv revision 13.0) beside a MAD line; all five also list the bridge and the
  controller, so RAD does not replace the bridge path. A sixth listing prints a RAD line with neither. Unknown whether RAD and the
  ICE1724 are two audio devices on one machine or two onboard-audio variants; would be settled by the board lists of those listings.
- Onyx 350 listings print `1412:1724` with no bridge: there it is the optional DM8 card, so the ID alone does not imply the bridge.
- All twelve Tezro listings print `MAD revision 1`, which is the controller's configuration revision byte (established as listing text).
- The IRIX bridge driver writes a child's latency timer as `max_lat * 8` when that is non-zero and below 256, else `0x20`, and only when
  the timer currently reads 0; it skips this for vendor `10a9` device 3 and for device 5 of any vendor (established, `pciio_ppb.o`
  in the 6.5.30 IP35 build). The PCI2050 is a conventional PCI bridge with no PCI-X support in its manual (TI SCPS053B), so the IO9 head
  it sits on would run conventional PCI (inferred); the multi-master check on the bridge page then blocks the bridge's children if a
  second bus master sits behind it and the tuning override is zero.

## Vendor datasheet facts

Source: IC Ensemble, *ICE1724 PCI Multi-Channel Audio Controller (Envy24HT)*, preliminary, running footer "Rev. 0.91, 11/05/01"
(one page reads "Rev. 0.9"), 68 pages, marked confidential. The copy is a third-party one from the ALSA project's manual archive.
Page numbers below are the printed ones ("datasheet p."). The register layout, access types and reset values are in
`devices/ice1724/registers.toml`, which generates [devices/ice1724/registers.md](registers.md). This section holds the facts that do not fit a
register table. Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown.

The VIA VT1720 datasheet (Envy24PT, rev. 1.0, 2004) is a sibling part. It is named below only where it is noted as a sibling statement.
A sibling statement is never **established** for this chip; where the page leans on one it says so and rates it **inferred**.

### Package and bus

- **Established.** 128-pin PQFP, 3.3 V supply, 5 V tolerant I/O (datasheet pp. ii, 1-10).
- **Established.** A PCI 2.2 bus master with burst mode. The data path is 32 bits (`AD[31:0]`); DMA address registers use bits 31 to 2.
- **Established.** Memory-write-and-invalidate is disabled and cache-line size is not supported.
- **Inferred.** 64-bit buffer addresses are unsupported: the datasheet never mentions dual-address cycles.
- **Unknown.** The PCI commands the bursts use. A PCI bus trace of a DMA burst on a real card would settle it.
- **Established.** `INTA#` is open drain. `REQ#` and `GNT#` are the only arbitration pins (p. 2-3).
- **Established.** The two register windows are I/O-space BARs.
- **Established.** CCS registers take byte, word and dword access. The datasheet gives no widths for MT registers. Drivers use byte, word and
  dword accesses at the map offsets; that is an expectation from the public driver, so the rule itself is unknown. A read and write of an MT register at each width on a real part would settle it.

### Reset and power

- **Established.** "Default Value" is the value after PCI `RST#` (pp. 3-7, 4-3).
- **Established.** D3hot to D0 resets the whole chip, configuration space included (p. 3-7): the PCI header (command register, base address registers, interrupt line) goes back to its reset values as well as the CCS and MT registers, so a guest that powers the card down and up must size and assign the BARs again. (Asked by the Tezro model; the datasheet words are "the whole chip", not a list of registers.)
- **Established.** D2 and D3hot power down the blocks selected by CCS1C. A write of D1 (`01`) is not supported; the response is not stated.
- **Unknown.** What CCS00 bit 7 (soft reset) leaves untouched, and whether the strapped bits reset. The datasheet says nothing about it.
  The VT1720 sibling states that its soft reset keeps the PCI configuration registers, CCS00 and CCS04 to CCS07, rereads the EEPROM and
  pulses `PRST#` (VT1720 datasheet p. 27). That is a different chip, so it stays unknown here; the sibling reading is a working guess
  only (**inferred**). The bit's write-1-then-write-0 use matches the VT1720 text and the public Linux driver, but whether it self-clears is not stated for this chip. Would be settled by a later Envy24HT datasheet or a soft reset on a real part.

### MPU-401 UART and power down (CCS0A to CCS0E, CCS1C)

- **Established** (datasheet pp. 4-6, 4-7). The MIDI UART has a 32-byte FIFO in each direction. CCS0A and CCS0B are read-only counts of valid bytes in the transmit and receive FIFOs (bits 4:0; bits 7:5 reserved). CCS0C is the data register. CCS0D is the command and status register: the datasheet gives it no bit definitions, so the command set and status bits are unknown. The public Linux driver (`envy24ht.h`) names bit 0 UART mode, bit 1 TX empty, bit 2 TX full, bit 3 RX empty and bit 4 RX full; it writes bit 0 (`0x01`) once at attach to select UART mode and later tests only TX empty (when draining the output), and sends no standard MPU-401 reset or `3F` command (established, `ice1724.c` attach and `vt1724_midi_output_drain`).
- **Established.** CCS0E sets the interrupt watermarks. Bit 5 selects which one a write sets (1 receive high, 0 transmit low); bits 4:0 are the level, 0 to 31; both reset to 0. The sources are CCS02 bits 7 and 5 (see Interrupts).
- **Established** (p. 4-9). CCS1C stops clocks: bit 7 XIN1 crystal oscillator, bit 5 XIN2, bit 4 I2C clock, bit 3 MIDI clock, bit 2 S/PDIF clock, bit 0 multi-channel I2S serial clock; bits 6 and 1 reserved. Reset is 0, everything running. What a register access does while its block's clock is stopped is not stated (unknown; a real part would settle it).
- **Established.** The IRIX driver's controller-register table above lists no access to any of these registers.

### Interrupts

- **Established.** One interrupt pin, `INTA#`. The sources are MPU-401 receive and transmit (CCS02 bits 7 and 5) and the multi-channel
  macro (CCS02 bit 4) (pp. 4-3, 4-4). MT00 sets when an engine's terminal count reaches zero, and bit 3 sets when any underrun or overrun
  flag is set (pp. 4-12, 4-22). Writing 1 clears a flag.
- **Inferred.** The macro bit is the OR of the unmasked MT00 bits, and `INTA#` is asserted while any unmasked CCS02 bit is set. The datasheet
  does not draw this logic.
- **Inferred.** A masked source does not latch into MT00. The wording suggests this; nothing states it.
- **Expectation (public Linux driver, inferred here).** The driver unmasks only the multi-channel source and MIDI on demand. It keeps the
  FIFO-error source masked because it caused continual interrupts. It acknowledges MT00 by writing back the value it read, and it ignores a
  transmit interrupt that comes with every playback.

### Clocks

- **Established.** XIN1 takes 24.576 MHz (CCS04 bits 7:6 = `00`) or 49.152 MHz (`01`); `1x` is reserved, so with bit 7 clear bit 6 is the select (p. 4-4). XIN2 takes 22.5792 MHz.
- **Established as drawn (figures 4-3 and 4-4, pp. 4-15, 4-16).** The 256x master clock comes from XIN1 through a divider chain with ratios 1, 2, 3, 4, 6, 8, 10 and 12 when the rate code is below `1000` or above `1011`, from XIN2 (22.5792 MHz) through ratios 1, 2, 4 and 8 for the codes `1000` to `1011`, or from `SPMCLKIN` (pin 111; MT01 bit 4 set, p. 4-12) in slave mode. A further divide by two gives the 128x clock when MT02 bit 3 is set.
  `PBCLK` is 256x or 64x fs, `PSYNC` is fs and `PMCLK` is 256x or 128x fs. The figures were read as images, so the ratio lists are as drawn.
- **Inferred** (arithmetic on the figure's ratio lists and the MT01 rate codes, p. 4-14; the figures do not print a code-to-ratio table). The 256x clock is the crystal divided by the one ratio that gives 256 x fs. XIN1 at 24.576 MHz: code 7 (96 kHz) divides by 1, 0 (48k) by 2, 1 (24k) by 4, 2 (12k) by 8, 4 (32k) by 3, 5 (16k) by 6, 3 (9.6k) by 10, 6 (8k) by 12. XIN2: code 11 (88.2k) by 1, 8 (44.1k) by 2, 9 (22.05k) by 4, 10 (11.025k) by 8. Code 14 (192 kHz) is 49.152 MHz by 1, or 24.576 MHz by 1 with the 128x output (MT02 bit 3), as the register text says. Code 15 (64 kHz) needs 49.152 MHz by 3: no ratio on the 24.576 MHz list gives it, and the figure as drawn does not show a path for it from 49.152 MHz either, so the 64 kHz path is unknown.
- **Established as drawn** (figure 4-3, p. 4-15). With CCS04 bit 6 set, XIN1 passes through a divide-by-two stage before the ratio list, except for one rate-select condition the figure prints as `MT01[3:0] = 08h`. That code selects the XIN2 chain, so the label cannot be meant for XIN1; it is probably `0Eh`, the 192 kHz code (**inferred**, a figure typo). With bit 6 clear XIN1 goes to the ratio list directly.
- **Established** (p. 4-13). Code 12 is 176.4 kHz and "forces to 128X mode only" (MT02 bit 3); code 15 is 64 kHz; the codes not listed, which include 13, are "reserved". **Unknown.** The clock path for code 12. Linux sets the 128x master-clock bit (MT02 bit 3) for every rate above 96 kHz, and 128 x 176.4 kHz is 22.5792 MHz, the XIN2 frequency. The figure cannot supply that clock: the ratio list above sends codes above 1011 from XIN1, no XIN1 ratio gives 256 x 176.4 kHz (45.1584 MHz), and the 128x output is a divide by two of the 256x clock, so neither chain yields 22.5792 MHz. The same halving would give code 14 only 12.288 MHz from a 24.576 MHz crystal, against the register text, so the figure may not hold for the 128x cases. A clock measurement on a real part, or a later datasheet's code 12 path, would settle it. **Unknown.** What code 13 selects (neither the IRIX driver nor Linux writes it) and the 64 kHz clock path. Would be settled by a later datasheet or a clock measurement on a real part.
- **Established.** Every stream, record and S/PDIF output included, runs at one rate (p. 4-1).
- **Established.** In slave mode the highest accepted master clock is 256x. AC'97 needs 512x.

### Interleaved and stereo DMA

- **Established.** Streams are 32-bit unpacked words, left justified. A 24-bit sample occupies bits 31 to 8 (p. 4-18).
- **Established.** Interleaved playback fetches four sample times per burst, so one 8-channel burst is 32 data cycles. The chip buffers
  12 sample times of 8 channels at 24 bits, so the first fill needs three bus requests (p. 4-18).
- **Established.** In I2S mode the interleaved slots feed the output pins in pairs: slots 1 and 2 to `PSDOUT0`, 3 and 4 to `PSDOUT1`,
  5 and 6 to `PSDOUT2`, 7 and 8 to `PSDOUT3` (table 4-3, p. 4-19).
- **Established.** MT19 sets how many channels are interleaved, which frees PDMA1 to PDMA3 (p. 4-20).
- **Established.** Each engine's buffer is one contiguous ring. There are no scatter-gather lists. The count register reloads its original
  value when it reaches zero, so the buffer wraps (p. 4-19).
- **Inferred.** The buffer limits the field widths imply, assuming the dword unit: about 2 MiB for the interleaved engine and 256 KiB for
  the stereo engines.
- **Unknown.** Whether the terminal count reloads after zero, and what its register reads back. The datasheet does not say. A read of a terminal-count register on a real part after the count runs out would settle it.
- **Unknown.** The record burst length. The playback stereo burst is eight cycles, and record is assumed to match (inferred). A bus trace of a record burst would settle it.
- **Unknown.** The converter output while a stream is stopped, and what stopping mid-buffer does to the address and the count. A measurement of the converter output on a real board would settle it.
- **Unit (resolved).** The datasheet gives the playback and record counts as dwords less one (pp. 4-19, 4-22). `mad_start_dma` (`0xe48`, read in full) zeroes the buffer with a byte length of `count << 2` and stores `count - 1` in the count register of whichever stream it starts (`0xf48`, `0xf94`, `0xfc8`), so the driver's count is in dwords and the register unit is dwords less one (**established**). That the zeroed length is the whole buffer is **inferred** from the call's argument. Linux (`ice1724.c`, lines 827 to 829 at the commit named under the public-driver cross-check), OpenBSD (`envy.c`, line 2137) and FreeBSD
  (`envy24ht.c`, lines 2082 to 2083) all write dwords less one.
- **Inferred.** The IRIX driver never writes a terminal-count register and polls the position instead. The notes show no such write.
- **Established.** Start and stop are read-modify-write only; the datasheet insists (p. 4-20). Pause and resume are in MT1B (p. 4-21).
- **Established.** Reading the RDMA0 pointer is only valid after at least two sample frames have elapsed (p. 4-22).

### Routing, peak meters and S/PDIF

- **Established.** The routing register (MT2C) works only in I2S mode and adds at most one sample time of delay (p. 4-25).
- **Inferred.** The IRIX driver never writes MT2C, so default routing (every output from DMA) applies there.
- **Established.** Peak meter: a read of MT3F returns the peak of the selected stream and clears it (p. 4-28).
- **Established.** The S/PDIF transmitter sample-rate field sets itself from MT01 in master mode and takes a software value in slave mode (p. 4-27).
- **Inferred.** The IRIX driver does not use the S/PDIF channel status (MT3C); the notes show no access.

### GPIO pins and the converter bus

- **Established.** 23 GPIOs. Each is bidirectional with a weak pull-up and 8 mA drive (p. 4-8).
- **Established.** A GPIO data bit takes a write only while its write-mask bit is 0. The mask resets to all ones. The pin table lists every GPIO as bidirectional with a pull-up (pp. 2-3, 2-4), so an input bit with nothing driving it reading 1 is **inferred**; the register text says only that a bit reads the pin.

- **Established for outputs, inferred for inputs (datasheet p. 4-8, CCS14; p. 4-10, CCS1E).** When a GPIO bit's direction is output, a read returns the last value written. The datasheet does not say what an input bit reads; the pin level is the natural reading (inferred).
- **Established.** GPIO 0 is the AC-link or I2S strap at reset, with AC-link as the default (p. 2-4). GPIO 3 is the EEPROM-present strap, with present as the default (p. 2-4).

- **Established (datasheet pp. 4-5, 4-6, 4-12, 4-17).** The pins that carry reset-time or reset-control state: GPIO 0 is pin 50 and CCS05 bit 7 reflects its power-up level in reverse polarity (p. 4-5); `SPDTX` is pin 92 and CCS07 bit 6 reflects it during reset in reverse polarity: a pull-down on the pin reads as bit 6 set, meaning the internal S/PDIF output is implemented (p. 4-6). Whether the DM8 board pulls the pin down is **unknown**; the card's schematic or a read of CCS07 on a real card would settle it. `SPMCLKIN` is pin 111 (MT01 bit 4, p. 4-12); `PRST#` is pin 105 and MT05 bit 7 asserts it when written to one (p. 4-17).
- **Established.** GPIO direction bit 2 is forced to input while the test-enable pin (`TESTEN#`) is active (p. 4-9).
- **Expectation (public Linux board table, inferred for the DM8).** GPIO 1 is the converter serial clock, GPIO 3 the data out, GPIO 5 and 6
  the active-low chip selects of the two converters (GPIO 4 is a third select, below), and GPIO 22 the mute line. The DM8 board wiring is not documented; see [devices/dm8/README.md](../dm8/README.md).
- **Established (converter datasheets, not the ICE1724).** The converter frame is 16 bits: two chip address bits, a fixed write bit, a
  five-bit register address and eight data bits, most significant bit first. Converters take no reads. A write is latched on the rising
  clock edge and takes effect when the select rises. The minimum clock period is 200 ns. The converters ignore writes while their power-down
  pin is low or master clock is absent. The idle levels of the clock and select between frames are not stated.
- **Inferred.** The MT05 bit 7 pulse resets the converters in I2S mode, and the converter reset pins are wired to `PRST#`. The datasheet
  does not say this. Both drivers rewrite every converter register after the pulse.
- **Expectation (public Linux Revolution board table; IRIX use observed).** GPIO 1 (mask `0x02`) is CCLK, idle high. GPIO 2 (`0x04`) is CDIN, serial data in, unused. GPIO 3 (`0x08`) is CDOUT. GPIO 4 (`0x10`) is CS0, the ADC chip select on the 5.1 board only, deasserted high with the other selects. GPIO 5 (`0x20`) is CS1, the front DAC (AK4381). GPIO 6 (`0x40`) is CS2, the surround DAC (AK4355). GPIO 22 is mute: 0 mutes everything, 1 is normal. IRIX drives bits 1, 3, 5, 6 and 22 and deasserts bit 4 high with the rest. The AK5380 has no control port, which is why bit 4 is not an ADC select on the 7.1 board (inferred). Unknown: whether the DM8 wires GPIO 4 to anything; a DM8 schematic or a board photograph would settle it.

### I2C port and EEPROM

- **Established.** The controller is the only I2C master. It does no multi-byte bursts. `SCLK` runs at about 31.25 kHz only during a transfer,
  and is tri-stated when idle. `SDA` is bidirectional (p. 4-8).
- **Established.** CCS13 bit 7 mirrors the GPIO 3 strap at reset. A board with no EEPROM leaves it 0, and the driver then uses defaults.
- **Established.** Device address `1010000` is reserved for the configuration EEPROM; a 24C02 is named (p. 4-7).
- **Unknown.** NAK handling, error reporting, and what a read does when no device answers. An I2C bus trace on a real board, with and without the EEPROM, would settle it.
- **Expectation (public Linux driver, inferred here).** The EEPROM layout is:

  | Bytes | Contents |
  |---|---|
  | 0 to 3 | Subsystem IDs, read little-endian. An all-ones first word means blank. |
  | 4 | Size in bytes. The driver falls back to 32 when this is under 6 and rejects it above 32. |
  | 5 | Version, 1 or 2. |
  | 6 to 9 | Values for CCS04 to CCS07. |
  | 10 to 12 | CCS18 direction. |
  | 13 to 15 | GPIO write mask: CCS16 (13, 14) and CCS1F (15). |
  | 16 to 18 | GPIO data: CCS14 (16, 17) and CCS1E (18). |

### AC'97 port

- **Established.** The datasheet defines the AC'97 port: MT04 to MT06, and CCS05 bit 1 for split or packed slots. MT04 is listed as "bits 6:0 read/write" only. AC'97 register numbers are even (`0x18`, `0x1a`, `0x0e`, `0x1c` in the IRIX driver), so whether bit 0 is stored or ignored is unknown; a register read-back on a real part would settle it.
- **Inferred.** The DM8 is an I2S design, so the AC'97 path is not used on it.

### Datasheet defects and the working reading for each

Each is something a reader must settle. The working reading is the one the rest of this page uses.

| Defect | Working reading |
|---|---|
| Table 3-1 puts the subsystem ID mask at 0x40; the register section puts it at 0x42. | 0x42, bit 7. |
| PCI command bit 8 is read-write in the table but "hardwired to 0" in the text. | Reads 0, writes ignored. |
| PCI status bits 10:9 are labelled `10b`; the text and the reset value say `01b`. | `01b`. |
| The class code is shown as 16 bits; the header field is 24 bits with a programming interface. | Programming interface 0. |
| MT10, MT20, MT30, MT40, MT50, MT60 and MT70 say "dword units" for bits 31:2. | Byte address, dword aligned. Drivers store it unshifted. |
| MT20 is described as the playback base; it is a record register. | Typo. |
| MT1C is listed at 1C-1D but its field is 18:0. | Laid out over 1C to 1E, which holds 19 bits. |
| MT04 to MT06 are "valid only in AC-link mode", yet both drivers use MT05 bit 7 in I2S mode. | Bit 7 works in I2S mode. The sibling datasheet says so; inferred here. |
| The pin table names "ICE1712". | Copy error. |
| CCS04 bits 7:6: the datasheet says `00` is 24.576 MHz; a comment in the public Linux driver says 22.5692 MHz (a typo for 22.5792, the XIN2 value). | 24.576 MHz. |
| CCS13 bit 7 "default 1" against a printed reset of 00. | Follows the GPIO 3 strap: `80` on a board with an EEPROM. |
| The S/PDIF transmitter presence bit is "CCS07 bit 0" in the pin table and "bit 6" in the register text. | Bit 6. |
| The interrupt line register is headed with the capability pointer's name. | Offset 3Ch, as Table 3-1 shows. |
| Table 3-1 lists "hardware configuration control" at config offset 0x60 and no register section describes it; the pin table cites bit 7 of PCI61, the second byte of that dword. | Config byte 0x61 bit 7 reflects the GPIO 0 strap in reverse polarity (pin table, p. 2-4); CCS05 bit 7 carries the same strap. The other bytes of the dword are unknown. |

## Unassigned bytes: CCS 0x1b and MT 0x17 (writes from 32-bit stores)

Question: does the chip ignore writes to CCS `0x1b` and MT `0x17`, the fourth byte of 32-bit writes to the 24-bit CCS18 (GPIO direction) and MT14 (playback
count) registers? What the driver sends is established; what the chip does is inferred; the read value is unknown.

- **Established.** The driver has no byte store to either offset. `mad_set_eeprom` (`0x2f54`) packs EEPROM bytes 10 to 12 into bits 23:0
  of one word and stores it with a single word store at CCS `0x18` (`0x2fe4`), so the byte that lands on CCS `0x1b` is zero. `mad_start_dma` (`0xe48`) stores
  `count - 1` with a single word store at MT `0x14` (`0xf98`), so MT `0x17` carries bits 31:24 of `count - 1`, zero for any buffer under 64 MiB. Word stores keep the
  register's byte order; only byte and halfword accesses use the offset-xor-3 and xor-2 lanes.
- **Established (datasheet).** The ICE1724 datasheet (preliminary Rev. 0.91, 2001-11-05) makes CCS18 a 24-bit register with bits 22:0 defined (p. 4-9),
  allows byte, word or dword CCS access (p. 4-3), and defines MT14 with bits 18:0 used (p. 4-19). It has nothing at CCS `0x1b` or MT `0x17` and states neither a
  write effect nor a read value.
- **Public driver.** Linux `ice1724.c` reads the GPIO direction with a dword access and masks the playback size to 24 bits when it reads it; it writes the playback size
  as a halfword plus a byte at `+2` (24 bits) and leaves a commented-out dword store, so Linux never writes `+3` either. This agrees with the 24-bit reading but does not
  state the chip's behaviour.
- **Inferred.** The chip ignores the write: a lane with no storage has nothing to update, and the value written is zero, which is the reset value of anything that might
  sit there, so nothing the driver does can tell. A model should accept and discard the byte, and log it.
- **Unknown.** What the two bytes read back. Would be settled by a read on a real part, or a datasheet revision that defines the lanes.
- **Established (datasheet Tables 4-1 and 4-2).** CCS offsets `0x03`, `0x08`, `0x09`, `0x0f`, `0x1b` and `0x1d` are unassigned. MT offsets `0x08` to `0x0f`, `0x17`, `0x1f`, `0x28` to `0x2b`, `0x38` to `0x3b`, `0x48` to `0x4f`, `0x58` to `0x5f`, `0x68` to `0x6f` and `0x78` to `0x7f` are unassigned, while MT `0x07` (the high byte of MT06), `0x1d` and `0x1e` (MT1C) and `0x27`, `0x37`, `0x47`, `0x57`, `0x67` and `0x77` (the high bytes of the 16-bit terminal counts) belong to registers. Inferred: unassigned CCS bytes read 0. Unknown: the read value of the unassigned MT bytes and any write effect; a read on a real part or a datasheet revision would settle it.
- **Citation convention.** Printed page numbers of the Envy24HT datasheet map to PDF pages by adding 20 in chapter 3 and 28 in chapter 4 (page 4-3 is PDF page 31). The VT1720 datasheet is cited by PDF page.

## Error behaviour

- **Established (datasheet p. 4-21).** MT1A holds one flag per DMA channel: bit 0 interleaved playback (PDMAi/PDMA0) underrun, bits 1 and 2 record engines 0 and 1 overrun, bits 4 to 6 stereo playback 1 to 3 underrun (valid only while MT19 enables that pair), bit 7 S/PDIF output underrun. Writing 1 clears a flag. Any flag sets MT00 bit 3 and, with the mask bit set in MT03, raises `INTA#` (see [Interrupts](#interrupts)).
- **Established (datasheet p. 3-3).** PCI status bit 13 sets on a master abort and bit 12 on a received target abort, each cleared by writing 1; bit 15 sets on a detected parity error even when parity checking is off. The chip never signals a target abort (bit 11 hardwired 0), and `SERR#` and `PERR#` response are not implemented (bits 14, 8 read 0; command bits 8 and 6 hardwired 0).
- **Established.** `mad_error_handler` (`0x4d0`) only prints "DMA Write/Read Error" or "PIO Write/read error" with the PCI address; MT1A and the interrupt mask are not in the driver's access list above, so an underrun goes unreported on IRIX.
- **Unknown.** What the chip does to a stream after an underrun or overrun (stop, keep going, repeat), what the I2C master reports when no device answers (see [I2C port and EEPROM](#i2c-port-and-eeprom)), and what PCI bytes a master abort leaves in a capture buffer. Would be settled by a measurement on a real part; the datasheet is silent.

## Revision differences

- **Established (hinv post, 007-4077-001 p. 2).** The DM8's controller reports PCI revision 1; the driver was written against it ([Identification](#identification)).
- **Established (datasheet p. 3-3).** The revision ID register (config `0x08`) has default `000Xh`; the datasheet does not say what X is for the preliminary part.
- **Unknown.** Whether silicon other than revision 1 differs in registers or timing. Would be settled by a later vendor datasheet for the Envy24HT or a capture from another board; none is held (the Library has revision 0.91 only).

## Output gain table

Established (IRIX 6.5.30 IP35 `mad_dd.o`, SHA-256 above): `mad_revo_logtolin` is a 256-byte table in the `.data` section at offset `0x1fa8`. `mad_set_i2s_analog_gain` (`0x1b84`, read in full) takes the register value that the kernel's DSP gain helper returns for a requested gain, adds `0x9f` modulo 256, uses the sum as the index and writes the byte to chip 1's attenuation registers 3 and 4 (one per channel, at most two). Chip 2 does not use the table: its registers 4 to 9 (channels 3 to 8) get that sum, `(value + 0x9f) & 0xff`, directly. The helper is `kdsp_db_gain_to_regval`, which lives in the kernel's `kdsp.a`, not in `mad_dd.o`. Read as machine code it clamps the requested gain to a per-control range held in a descriptor, takes the offset from the range minimum, adds the control's register base and a one-step adjustment, and reverses the result when the control's direction flag and the request disagree; the DM8 output descriptor's range values were not read, so the dB step per register value is unknown (established; route: read the descriptor `mad_dd.o` registers for the I2S gain control). The contents, indexed by that sum (row is the high nibble; bytes checked against the object's `.data`):

```
00: 00 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01
10..90: every entry 01
a0: 01 01 01 01 01 02 02 02 02 02 02 02 02 02 02 03
b0: 03 03 03 03 03 04 04 04 04 05 05 05 05 06 06 06
c0: 07 07 08 08 09 09 0a 0a 0b 0b 0c 0d 0e 0e 0f 10
d0: 11 12 13 14 15 17 18 1a 1b 1d 1e 20 22 24 26 28
e0: 2b 2d 30 33 36 39 3c 40 44 48 4c 51 55 5a 60 66
f0: 6c 72 79 80 87 8f 98 a1 aa b5 bf cb d7 e3 f1 ff
```

Index 0 is silence and index 255 is `0xff`. Above about index 0xa0 the values rise geometrically, about 6 percent per step near the top. Inferred, from the converter datasheets: the AK4381's attenuation register is linear in amplitude (`20 log10(ATT / 255)`), so a table that grows exponentially with level turns a roughly logarithmic volume knob into that register. The AK4355's register is a 0.5 dB step count instead ([AK4355 page](../ak4355/README.md#audio-data-and-arithmetic)); the driver does not feed this table to chip 2, which gets the offset value as is (established).

## Questions

Register layout, access types and reset values come from the vendor datasheet (see `devices/ice1724/registers.toml`). Still unknown: the
read side effects the datasheet leaves out, the soft-reset effect on this chip, the MPU-401 command bits (established only, above), what rate code 13 selects, the clock path for code 15, and the DM8's own EEPROM image and subsystem IDs. See [questions/README.md](../../questions/README.md).

## Register and DMA facts in the public drivers

Everything the IRIX path touches is established against the vendor datasheet on this page. The table adds, for each fact, where three independent public drivers put it. The drivers are established: they show what software does, not what the chip must do. Revisions:

- Linux v7.2-rc7, commit `db2ddb87143519e20a95aa36c60b36107b736a58`: `sound/pci/ice1712/ice1724.c` and `envy24ht.h`.
- OpenBSD source tree commit `50f3b2c16c5b81fa50407d5f5df8eef3f9471450`: `sys/dev/pci/envy.c` v1.90 and `envyreg.h` v1.20. One driver serves both Envy24 and Envy24HT; the HT branches are cited.
- FreeBSD commit `dbf51f8ed0a5bda749dd20aedca67ddcdfe70980`: `sys/dev/sound/pci/envy24ht.c` and `envy24ht.h` (SHA-256 `24e034e8ad68ecec267ac8a8ce5f03c564c62ec7729cbf5673c93626b923fb59` and `7cdf5dde996999439123462dba897e044e6a50857fdf8735b65fe7b85e74ff13`).

| Fact | Linux | OpenBSD | FreeBSD |
|---|---|---|---|
| CCS BAR0 / MT BAR1 | `ice1724.c:2498-2499` | `envyreg.h:23-24` (config `0x10`, `0x14` for HT) | `envy24ht.h:36-37` |
| CCS04 to CCS07 from EEPROM bytes 6 to 9 | `envy24ht.h:20-23`, `ice1724.c:2346-2349` | `envyreg.h:88-92`, `envy.c:1444-1456` | `envy24ht.h:138-143` |
| I2C CCS10 to CCS13, EEPROM device `A0`, busy bit 0, EEPROM-present bit 7 | `envy24ht.h:95-101`, `ice1724.c:2215-2244` | `envyreg.h:69-76` (`0x50` shifted left 1) | `envy24ht.h:47-58` |
| GPIO data `14`/`1E`, mask `16`/`1F`, direction `18` | `envy24ht.h:103-110`, `ice1724.c:174-215` | `envyreg.h:50-58`, `envy.c:1099-1160` | `envy24ht.h:180-184` |
| Interrupt mask polarity (1 = masked) | `ice1724.c:2361` | `envy.c:1497-1500` | `envy24ht.c:2374-2375` |
| MT status write-1-to-clear | `ice1724.c:437` (read), `ice1724.c:467` (write `outb(mtstat, ...IRQ)`) | `envy.c:2014` | `envy24ht.c:1226` |
| Rate code table (0 = 48k ... 15 = 64k, code 13 unused) | `ice1724.c:578-581` | `envy.c:216-225` | `envy24ht.h:100-117` |
| MCLK 128x bit (MT02 bit 3) above 96 kHz | `ice1724.c:599-615`, `envy24ht.h:132` | `envy.c:1925-1930` | `envy24ht.c:1070-1077` |
| Playback address MT10, count MT14, terminal count MT1C | `envy24ht.h:146-173` | `envyreg.h:131-133` | `envy24ht.h:122-124` |
| Capture MT20/MT24/MT26 | `envy24ht.h:174-176` | `envyreg.h:139-141` | `envy24ht.h:130-132` |
| DMA start/stop MT18: bit 0 playback, bit 1 capture (S/PDIF out bit 7: Linux and IRIX mode 3, not defined by the OpenBSD header) | `envy24ht.h:148-155` | `envyreg.h:134-136` | `envy24ht.h:126-128` |
| Count register reads the remaining dwords (position = size - remaining - 1) | `ice1724.c:844-860` | `envy.c:2044` | `envy24ht.c:1983` |
| Active streams / burst MT19 = 4 minus stereo pairs | `ice1724.c:758-760` | `envyreg.h:137`, `envy.c:1499` | none |

Conflicts among the three, resolved in favour of the vendor datasheet: Linux's comment on CCS04 bits 7:6 (`envy24ht.h:50-52`, 22.5692 or 16.9344 MHz, which are the Envy24 values) disagrees with the datasheet and FreeBSD (`envy24ht.h:60-63`, 24.576 or 49.152 MHz). Linux's `GPIO_DIRECTION` comment (`envy24ht.h:105-107`) and its use of offset `0x1E` as GPIO data (`:109`) differ in wording only. OpenBSD's I2C and GPIO rows match the datasheet layout.

Related public-driver facts from the same old section, with their cites (not in the table because each is a single fact):

- Both BARs are I/O space in all four public sources: Linux `ice1724.c:2498-2499` with port-relative accessors at `envy24ht.h:39`, OpenBSD `envy.c:1725` with `PCI_MAPREG_TYPE_IO` and `envyreg.h:24`, FreeBSD `envy24ht.h:36-37`, and the datasheet pp. 3-4 and 3-5.
- DMA size unit is dwords minus one: Linux `ice1724.c:827-829` (`(bytes >> 2) - 1`), OpenBSD `envy.c:2137` (`bufsz / 4 - 1`), FreeBSD `envy24ht.c:2082-2083` (`len / 4 - 1`), and the datasheet p. 4-19.
- DMA addresses are 32 bits: OpenBSD creates 32-bit DMA tags for the part (`envy.c:1857` applies a 28-bit limit only to non-HT) and FreeBSD uses `BUS_SPACE_MAXADDR_32BIT` (`envy24ht.c:2418-2432`).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md) |
| reset values | [Reset and power](#reset-and-power) and the defaults in [registers.md](registers.md) |
| bring-up sequence | [Converters on the GPIO port](#converters-on-the-gpio-port-revolution-path) and the EEPROM copy order in [Controller registers](#controller-registers-bar0-ccs) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [Interleaved and stereo DMA](#interleaved-and-stereo-dma) and [Multitrack registers](#multitrack-registers-bar1-mt) |
| byte order | [Windows and byte lanes](#windows-and-byte-lanes) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Interleaved and stereo DMA](#interleaved-and-stereo-dma) (start and stop order), [Converters on the GPIO port](#converters-on-the-gpio-port-revolution-path) (serial timing and reset pulse) and [Controller registers](#controller-registers-bar0-ccs) (EEPROM copy delays) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Windows and byte lanes](#windows-and-byte-lanes), [Controller registers](#controller-registers-bar0-ccs) and [Tezro placement](#tezro-placement) |
| pixel formats and arithmetic | Not applicable: an audio controller with no pixels; the sample word layout is under [Interleaved and stereo DMA](#interleaved-and-stereo-dma) |
| algorithms | [Output gain table](#output-gain-table) and the rate table in [Converters on the GPIO port](#converters-on-the-gpio-port-revolution-path) |
| errata and driver workarounds | [Datasheet defects](#datasheet-defects-and-the-working-reading-for-each) and [Unassigned bytes](#unassigned-bytes-ccs-0x1b-and-mt-0x17-writes-from-32-bit-stores) |
| board wiring | [GPIO pins and the converter bus](#gpio-pins-and-the-converter-bus) and [Tezro placement](#tezro-placement) |

Checklist: complete

## Cold read

Last read at 31e299e75343 on 2026-12-24: 13 gaps fixed, 11 hardware-only, 21 model approximations listed below. Partial: code 12 clock path (the figure's chains cannot supply 22.5792 MHz).
- Soft reset (CCS00 bit 7) keeps CCS04 to CCS07 as the VT1720 sibling does, but unlike it reloads no EEPROM and does not hold the chip in reset; the bit does not self-clear.
- EEPROM image is Revolution-shaped and invented beyond the subsystem pair; the 49.152 MHz crystal and GPIO bytes have no board evidence.
- CCS07 bit 6 is held at 0, so the model reports no S/PDIF transmitter on the DM8.
- PRST# (MT05 bit 7) reaches no converter; the PDN pin wiring is unknown.
- Every complete converter frame is accepted; writes are not ignored while PDN is low.
- Converter CCLK and select idle high, which the datasheet does not state (Linux expectation).
- Rate code 13 (1101) keeps the previous rate.
- MT01 bit 4 is ignored; the crystal and the 128x/256x ratio do not change timing, and the code 12, 13 and 15 clock paths are not modelled.
- Terminal-count registers read zero, are write-only, and reload and repeat.
- Undefined bytes inside a wider access (MT14 bits 31:24, CCS1B) read 0, ignore writes and are not logged.
- MT register access width: any 1-to-4-byte access is served in one step.
- Underrun and overrun flags are set only by a failed bus transfer; pacing never underruns, a failed playback fetch plays silence and a failed record write is lost.
- I2C transfers complete at once; a transfer to a silent address is logged, CCS12 is left alone, and there is no NAK.
- GPIO input bits read 1 (the pull-up); the input level is inferred only.
- CCS1C bit 0 stops every DMA engine; register access while a clock is stopped is not modelled.
- PCI D1 is refused and the I/O BARs close outside D0, so D2 and D3hot register answers are not modelled.
- MT3C resets to 0000 where the datasheet gives x000 (the register file lists the reset as unknown).
- The ac97 variant's codec is a zero-reset register file with codec ID 0 only; its part is unknown.
- The AC'97 index ignores MT04 bit 0 (decode is (MT04 & 0x7e) >> 1).
- MT2C routing stores its value with no effect, the MPU-401 UART does nothing, and peak meters read zero, against the established MT3F read.
- A masked MT00 source does not latch, so an event while masked is lost (inferred; nothing states it).
