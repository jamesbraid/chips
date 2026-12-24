# SAA7111 on the O2 analog video module

The registers the O2's IRIX video driver loads into its video decoder, I2C write address `0x48`. Module identification, bring-up order and input selection are on [O2 media modules](../../platforms/ip32/media-modules.md#module-bring-up-and-control).

Source: IRIX 6.5.30 `mvp.o`, SHA-256 `214b4dfbf57dcdc0dd7a71ff45ce79ae5ab09f2243076c6338436d9d684c5431`. The table is at `.data` `0x48`, its chip descriptor at `.data` `0x248`. Register fields are in the Philips SAA7111 preliminary specification of 30 October 1996, pages 36 to 38. The values are **established** as what the driver writes.

## Initial values

The driver writes the column for the timing in force, in ascending register order, using the subaddress auto-increment across consecutive registers (`0x92ec`). It never writes `0x00`, `0x01`, `0x0f`, `0x13` to `0x19` or `0x1a` to `0x1f`. "copy" means a later read of the register returns the driver's own last written value without touching the bus; "bus" means it reads the chip.

| Register | Driver name | NTSC | PAL | Read-back |
|---|---|---|---|---|
| `02` | analog input control 1 | `df` | `df` | copy |
| `03` | analog input control 2 | `23` | `24` | copy |
| `04` | analog input control 3 | `00` | `98` | copy |
| `05` | analog input control 4 | `00` | `d4` | copy |
| `06` | horizontal sync start | `eb` | `eb` | copy |
| `07` | horizontal sync stop | `e0` | `e0` | copy |
| `08` | sync control | `88` | `88` | copy |
| `09` | luminance control | `82` | `81` | copy |
| `0a` | luminance brightness | `7f` | `84` | bus |
| `0b` | luminance contrast | `4b` | `49` | bus |
| `0c` | chrominance saturation | `44` | `38` | bus |
| `0d` | chroma hue control | `fe` | `f8` | bus |
| `0e` | chrominance control | `01` | `02` | copy |
| `10` | format/delay control | `c7` | `c7` | copy |
| `11` | output control 1 | `0c` | `0c` | copy |
| `12` | output control 2 | `81` | `81` | copy |

## Accesses after start-up

Apart from the genlock pulse, the driver skips a write that would not change the last value written.

| Access | When | Address |
|---|---|---|
| `0x02` and `0x09`: composite clears bits 2:0 of `0x02` and bit 7 of `0x09`; S-video sets them | input selection | `0x4a24` |
| bus read of status `0x1f`, up to 4 times 1 ms apart, until `HLCK` (bit 6) is clear; `FIDT` (bit 5) set means 60 Hz | timing sense | `0x47bc` |
| `0x0e` with `CDTO` (bit 7) set, written every time | genlock pulse | `0x48ec` |
| whole table again for the new timing, with the selected input's `0x02` and `0x09` bits | timing change | `0x4e40` |

The same registers are also reachable field by field through the driver's control interface ([controls](../../platforms/ip32/media-modules.md#user-controls)).

The data sheet makes `0x02` to `0x12` readable and writable, `0x1a` to `0x1c` and `0x1f` read-only, and asks for `0x00` to be written as 0 before it is read.
