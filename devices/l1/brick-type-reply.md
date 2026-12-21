# L1 request 3: rack, slot and brick type, and where the type byte comes from

What the L1 answers to request code 3 (rack, bay and brick type) on the local general task, how the firmware decides the type byte from board-record names, what the IP35 PROM does with the answer, and the routing and port-speed requests that sit beside it. The PROM's classifier, banners and node-board names are already on [the PROM brick-class question page](../../software/firmware/ip35/ip35-prom-l1-brick-class.md); this page adds the controller side and the parts that page does not cover.

Evidence. L1 firmware from patch SG0007149 `l1.bin` (1.48.1, sha256 prefix `536bfa4c6d02`): the first ("Base 1MB") EST image read with Capstone's M68K 040 mode (file offset = address - `0xffdfff98`), and the "MIPS 2MB" image (file offset `0x1dfb5c`, address = file offset - `0x1dfb88` + `0xffe00000`), spot-read at the sites named below. The PROM is IP35 PROM 6.210 (unpacked segment sha256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`, load address `0x1fc00000`), read with the MIPS objdump. Grades follow [AGENTS.md](../../AGENTS.md). Nothing was run.

## Request 3 and its reply (established)

- The PROM sends request code 3 with function (task) 6 to local address `0x0ffff000`, or in some branches `0x4ffff000` (wrapper `0x1fc44ba4`; see "Routing" below). The L1 request handler for the local general task is registered for address `0x0ffff006` (`0xffe11d54` in the first image, `0xffe140a4` in the "MIPS 2MB" image).
- The reply is status 0 and two integers (PROM parse `0x1fc63b24`, wrapper `0x1fc44c60`): the first is `(rack << 6) | slot` with a 10-bit rack and a 6-bit slot, the second the type byte. The PROM splits the first integer at `0x1fc4e684` to `0x1fc4e6a4` (shift right 6, mask `0x3ff`; low six bits). The firmware builds it in the same shape (`0xffe12006` to `0xffe1201a`: accessor 1 shifted left 6, or-ed with accessor 2). A parse failure makes the PROM wrapper return -112, a failed send -100 and a failed request build -103 (`0x1fc44c38`, `0x1fc44c9c`, `0x1fc44ca4`).
- Request code 2 enters the same handler as code 3 (jump table at `0xffe11f38`, entries 2 and 3 equal); only code 3 appends the type integer (compare `moveq #3` at `0xffe12044`).
- The type integer is the cached identity byte (`0x300002cc` in the first image, `0x300008cc` in the "MIPS 2MB" image), after two rewrites (first image `0xffe12054` to `0xffe12090`, "MIPS 2MB" image `0xffe143a8` to `0xffe143dc`):

| Cached byte | Condition | Reply byte |
|---|---|---|
| `0x38` | a state byte (`0x300002ce`; `0x300008ce`) equals 4 | `0x37` |
| `0x3d` | the configuration word indexed `0x2a` plus the transport index of the requesting channel is zero | `0x23` |
| anything else | | unchanged |

The state byte is written with 1, 2, 3, 4 or 5 by several routines of the "MIPS 2MB" image (writers at `0xffe75da0`, `0xffe5e502`, `0xffe5e5f0`, `0xffe5e7ce`, `0xffe61458` carried from a prior note; the setter and getter at `0xffe76014` to `0xffe76034` were re-read). What 4 means (the note rules out "four processors") and which writer runs before a query are **unknown**. The configuration word's meaning is **unknown**; the helper returns zero for indices outside `0x2a` to `0x31` (carried, not re-read).

## Where the cached type comes from (established for the two images read)

At start-up the L1 reads a board record through reserved selector `0xff`, compares it with a list of literals in order and stores the type for the first match. If nothing matched (cache still the sentinel `0x3f`) it repeats with selector `0xfe` and a second list. Selectors `0xfe` and `0xff` are reserved descriptors, not component numbers. Which physical record each reads is **unknown**.

First image, selector `0xff` list (compares at `0xffe55674` to `0xffe557dc`, length-checked compare routine at `0xffe7d444`):

| Record text | Type | | Record text | Type |
|---|---|---|---|---|
| `IP35` | `0x43` `C` | | `NIPWR` | `0x26` `&` |
| `KCARL1` | `0x47` `G` | | `NPWR` | `0x4e` `N` |
| `IP34` | `0x41` `A` | | `RPWR` | `0x52` `R` |
| `POWERON` | `0x54` `T` | | `TWPWRIN` | `0x36` `6` |
| `X2PWR` | `0x59` `Y` | | `WS_INT_53` | `0x39` `9` |
| | | | `2U_INT_53` | `0x37` `7` |

Selector `0xfe` list (`0xffe55818` to `0xffe5595e`): `ROUTER` `0x52`, `PBRICK` `0x50`, `IBRICK` `0x49`, `XBRICK` `0x58`, `X2BRICK` `0x59`, `PXBRICK` `0x23`, `IP45` `0x34`, `PEBRICK` `0x25` (with `PEBRICK5V` setting a flag byte), `2U_INT_53` `0x37`. A type of `0x25` also searches selectors `0xfd` and `0xfc` for `BIC` (`0xffe5596e` to `0xffe559c6`; not traced further). When no selector matched, a configuration selector 9 supplies the type (jump table at `0xffe55a14`, not dumped).

The "MIPS 2MB" image has the same `TWPWRIN`, `WS_INT_53` and `2U_INT_53` compares for selector `0xff` (`0xffe75bea` to `0xffe75c42`, literals at `0xffe7641f`, `0xffe76427`, `0xffe76431`) and the same selector `0xfe` fallback for `2U_INT_53` (`0xffe75da8`). The two product names are the ones public hinv captures print for the interface board of an Origin 350 (`2U_INT_53`, part 030-1809-003) and of a Tezro tower (`WS_INT_53`, part 030-1881-007) (observed in public captures, carried from a prior note; not re-read here). So the 2U board name gives type `0x37` and the workstation board name gives `0x39`; `0x36` comes from a different seven-byte record `TWPWRIN`. The type `0x38` is not produced by a literal in the first image's lists; a separate classification in the "MIPS 2MB" image sets it after an EEPROM read (`0xffe5e5a2`, carried, not re-read). The same branch writes 4 to the state byte at `0x300008ce` after a successful selector-2 read, and the request-3 handler rewrites a cached `0x38` to `0x37` when that byte is 4 (static reading of that image; inferred). Which reply results depends on EEPROM record contents nobody has measured, and whether the analysed image is the L1 revision of any captured module is unknown. Whether the Origin 350, Onyx 350 and Tezro L1s run either image, and so reply with these bytes, is **unknown**: the container holds five 68k images ([../../software/firmware/l1-sysco/firmware-images.md](../../software/firmware/l1-sysco/firmware-images.md)), and no capture of the reply bytes of these machines is held.

Public Linux and OpenBSD supply only partial agreement, from prior notes and not re-read here: the Linux ia64 SN `l1.h` names `0x36` `L1_BRICKTYPE_TWISTER` ("IP53 & ROUTER"), `0x34` IP45, `0x35` IP41, `0x23` PX and `0x3d` IX (linux-mips `c9bace5bce3ea330dec7696e4bf54b2f48b5cba8`, lines 12 to 20: a software consumer's names and values, not a reset value); the OpenBSD SGI port encodes the destination controller class in the top four bits of the address word (L1 0, L2 1, L3 2, C-brick 3, I/O brick 4; local general task `0x0ffff006` or `0x4ffff006`) and selects the I/O-brick controller for its Ethernet-address read only on a C-brick; and a public Linux IP35 patch series maps type `'7'` to Origin 350 or Onyx 350, `'9'` to Tezro deskside and `'Q'` to Tezro rack (patches 28 and 35 of that series; the series' later numbering, patches 35/38 of version 1 and 41/53 of version 2, also names `'8'` "SGI Onyx 350" for the graphics blade and gives `'7'` "SGI Origin 350", or "SGI Onyx 350" when a node has a graphics-class board, a naming heuristic for a 2U boot module with graphics elsewhere). Those are software expectations (see [host-link.md](host-link.md)); none of the three names the bytes `0x37`, `0x38`, `0x39` and `0x51` as replies of a specific machine's L1.

## What the PROM does with the type

The classifier at `0x1fc68ba0` (maps `0x37 0x38 0x39 0x30 0x51` to classes 1 to 5) is on [the question page](../../software/firmware/ip35/ip35-prom-l1-brick-class.md). Further PROM facts, established by reading 6.210:

- **The type byte is also normalised before use as a brick letter.** `0x1fc4ecf8(nasid, ...)` returns the type read by request 3 (it returns the second output of `0x1fc4e494`), and five callers pass it straight to `0x1fc4ec80` (`0x1fc43444`/`0x1fc4344c`, `0x1fc48ae8`/`0x1fc48af0`, `0x1fc4b654`/`0x1fc4b65c`, `0x1fc4d828`/`0x1fc4d830`, `0x1fc672d8`/`0x1fc672e0`). A sixth call, at `0x1fc5e4cc`, passes the type output of `0x1fc4e494` directly (`lw 8(sp)`), not through `0x1fc4ecf8`. The full caller list for `0x1fc4ec80` is `0x1fc4344c`, `0x1fc48af0`, `0x1fc4b65c`, `0x1fc4d830`, `0x1fc5e4cc` and `0x1fc672e0`. `0x1fc4ec80` subtracts `0x26` and, for results below 52, jumps through the table of 64-bit code addresses at `0x1fc6e868`; other inputs return unchanged. The table is one row per input from `0x26` (`&`) to `0x59` (`Y`); every other row returns the input:

| Input | Output |
|---|---|
| `0x37`, `0x38`, `0x39`, `0x51` | `0x3d` `=` (the I/O-brick letter) |
| `0x30` `0` | `0x56` `V` |
| `0x34` `4`, `0x41` `A` | `0x49` `I` |
| `0x45` `E` | `0x23` `#` |
| `0x59` `Y` | `0x58` `X` |
| `0x26` `&` | `0x4e` `N` |

The routine's input is the L1 type letter and its output the module-id letter class, not a widget part: the type read comes out of `0x1fc4ecf8` and then goes in. The listing above settles this for these call sites; a widget-part reading is the only alternative.

- **Which controller it asks.** `0x1fc4e494` builds the target `0x0ffff000` or `0x4ffff000` (constants at `0x1fc4e5c4`/`0x1fc4e5c8` and `0x1fc4e57c`/`0x1fc4e584`). It reads bits 15:12 of the node's board word at `0x9000000034000000 + (nasid << 33)`: class `0x4000`, or a classifier result of 3 (Tezro, type `0x39`), always gives `0x0ffff000` (`0x1fc4e4dc`, `0x1fc4e4f0`). The remaining branches depend on the selector argument and the class `0x8000`; they were read but not reduced to a table. For every branch the request is code 3, function 6, answered by the same parser.
- **Port speed (request `0x000a`).** `0x1fc4e0ac` sends code `0x0a` function 6 to `0x0ffff000` and reads two integers (`0x1fc4e134` to `0x1fc4e148`). It returns 400 when the first integer is zero and 600 otherwise (`li 400` / `li 600` with `movz` at `0x1fc4e154` to `0x1fc4e160`), and -100, -103 or -112 for the same failures as above. The second integer is read and not used by this routine. The PROM string "Found link to I/O module %M set to %dMhz.  Expected %dMhz" is at `0x1fc8547d`; the caller that prints it was not traced. This is the controller-side contract of the `L1_REQ_PORTSPEED` code in [README.md](README.md): the L1 answers integer 0 when the stored port-speed bits of its settings record are clear; the reply is computed from those bits, not measured (see [the link rate check](../../software/firmware/ip35/prom-io-link-rate-check.md#what-the-l1-side-does-with-request-0xa-established-for-l1-firmware-1440)).

## What the L1 of each IP53 product replies

Answered from the firmware and the captures held; no reply was measured.

| Product | Reply byte | Basis |
|---|---|---|
| Origin 350 (headless) | `0x37` `7` | The `2U_INT_53` board record selects `0x37` at start-up (first and "MIPS 2MB" images, above) and the request-3 rewrite touches only `0x38` and `0x3d`, so the cached byte goes out unchanged. A real Origin 350's `brick` command prints `type: Chimera Server` (published Nekonomicon capture, thread 16719032), the label the firmware ties to `0x37` ([text commands](text-commands.md)). Software expectation (firmware logic) with an observed label |
| Onyx 350 and Origin 350 with graphics (V10 or V12) | `0x38` `8`, or `0x37` when the state byte is 4 | The firmware's subtype branch (`0xffe5e57c` to `0xffe5e5a2` in the "MIPS 2MB" image) keeps the server type when bit 4 of a board record byte or a first flag is set, and otherwise stores `0x38` and prints " - ChiBlade Type set"; what sets those two inputs was not traced. The published post says a real Origin 350 turns into `type: Chimera Blade` when a V10 is inserted (thread 16719032), which ties the blade case to graphics being present (inferred). A published PROM console of an Origin 350 with an Odyssey graphics module prints `8-brick attached to module 001c01`, three times (Just Enough Architecture, "O350 / Chimera Stuff"), which is the letter the PROM got from request 3 (inferred: the print routine was not traced). So the reply for that product is `0x38` unless the state byte is 4, which that capture shows it was not. Observed (console) with inferred decoding |
| Tezro deskside | `0x39` `9` | The `WS_INT_53` board record selects `0x39`; a Tezro tower's verbose PROM boot prints `9-brick attached` three times (thread 3613 of the IRIX network forum). Observed (console), inferred as the reply |
| Tezro rack | `0x51` `Q` | The firmware's workstation-mode branch (`0xffe5e61e` to `0xffe5e648`) stores `0x51` after a configuration test and prints " - RMWS Type set"; a real rack module's `brick` prints `type: Rackmount WS` (thread 16719032). Software expectation (firmware logic) with an observed label |

The state byte's meaning is still not read: it becomes 4 when the "MIPS 2MB" branch's second record read returns nonzero (`0xffe5e5d6` to `0xffe5e5f0`; whether nonzero means failure or success was not settled), so it follows the board's EEPROM contents, not the product (inferred). A model that answers `0x38` for a graphics-bearing Onyx 350 agrees with the capture above; one that answers `0x37` agrees only with the state-4 case, and nothing held shows that case on any Onyx 350.

## Sources

- Patch SG0007149 `l1.bin` (1.48.1, sha256 prefix `536bfa4c6d02`): first image `0xffe11d54` to `0xffe12090`, `0xffe55604` to `0xffe5596e`; "MIPS 2MB" image `0xffe143a8` to `0xffe143dc`, `0xffe75bea` to `0xffe75dc4`.
- IP35 PROM 6.210 (sha256 prefix `554924380189`): `0x1fc44ba4`, `0x1fc4e0ac`, `0x1fc4e494`, `0x1fc4ec80`, `0x1fc4ecf8`, `0x1fc6e868`.
- Public hinv captures of an Origin 350 and a Tezro tower, a public Tezro rack discussion, Linux ia64 SN `l1.h`, OpenBSD SGI port `l1.h` and `l1.c` and a public Linux IP35 patch series: all carried from a prior note and not re-read here.
