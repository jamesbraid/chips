# L1 text-command service: the `brick` and `version` commands

What the L1's command interpreter service does with a command string that arrives as an IRouter message, and the exact text the plain `brick` and `version` commands return in the 1.48.1 firmware. Transport and message layout are in [irouter-chunk-transport.md](irouter-chunk-transport.md).

Evidence. Patch SG0007149 `l1.bin` (1.48.1, sha256 prefix `536bfa4c6d02`), first ("Base 1MB") EST image, decoded with Capstone's M68K 040 mode; file offset = address - `0xffdfff98`. The client is IRIX `l1cmd` (6.5.30, 251,576 bytes, sha256 prefix `9184e7789998`), whose strings show it links the same IRouter library as the kernel; its command-line code was not read. Grades follow [AGENTS.md](../../AGENTS.md). Nothing was run.

## The service (established)

- The command interpreter is IRouter service 3 on the local L1, address `0x0ffff003`: type 0 (L1), rack and bay all ones, service 3. It matches task 3 of the request address word in [host-link.md](host-link.md#target-address-word). The setup function `0xffe1af30` registers destination `0x0ffff003` twice, at `0xffe1afa2` and `0xffe1b038`, with the numbers 1 and 2 (a second registration, probably for a second transport; not traced).
- Its own address as a message source is `((rack & 0x3ff) << 6 | (slot & 0x3f)) << 12 | 3` (`0xffe1b128` to `0xffe1b146`). That the two input fields are the rack and slot the brick reports is inferred from the same `(rack << 6) | slot` word in the request-3 reply ([brick-type-reply.md](brick-type-reply.md)); the record they come from was not traced.
- Request: the message must carry exactly two descriptors (`0xffe1bac4` to `0xffe1bace` tests the count byte); the command text is the data of the second. Anything else gives no text and the interpreter is not called.
- Response: a scalar descriptor with the command status, then one string descriptor per output string (loop `0xffe1bb3a` to `0xffe1bb66`), with transport status 0 (`0xffe1bbd6`). A `brick` or `version` response is therefore two descriptors: scalar 0 and one NUL-terminated string, `0a 01 LLLL 00000034` (type `0x0a`, fragment index 1, length including the NUL, offset `0x34`). Fragment indexes count from 1, and `IRouterMakePacket` numbers them that way (`irouter.o` `0x580`).
- A command record (read for `version`, file offset `0x20150`): +0 pointer to the name, with aliases separated by `|`; +0x28 pointer to the handler; +0x3c pointer to the one-line description. Other offsets in the record are zero for this command and were not read for others.

## `version` (established)

Name string `version|ver` at `0xffe2378d`, handler `0xffe3b87c`, description "return the current firmware image version" (`0xffe23799`). The handler ignores its arguments, allocates a 128-byte buffer and returns status 0. It formats

```text
%s %s (Image %c), Built %2.2s/%2.2s/%4.4s %2.2s:%2.2s:%2.2s
```

with the product label `L1` (`0xffe3bd5f`), the version string `1.48.1` (`0xffe7a48b`) and the build digits `20070122113334` (`0xffe7a47c`) taken as month (offset 4), day (6), year (0), hour (8), minute (10), second (12). It then appends four spaces and `[` (`0xffe3bd9e`), the image label `Base 1MB image` (`0xffe79ad0`), `]` and a newline. The reply text for the image letter A is therefore

```text
L1 1.48.1 (Image A), Built 01/22/2007 11:33:34    [Base 1MB image]
```

and the same with `B`. The letter is `A` when the words at `0x300008f4` and `0x300008fc` are equal and `B` otherwise (`0xffe3b8a6` to `0xffe3b8bc`); what those words are and their power-on values were not traced. The text is 67 bytes plus the NUL (descriptor length 68); the inner response is 104 bytes and fits one reply chunk. The date and time are build constants, not read from a clock. The other images in the container carry their own build times and labels ([../../software/firmware/l1-sysco/firmware-images.md](../../software/firmware/l1-sysco/firmware-images.md)).

## `brick` (established for the no-argument form)

Handler `0xffe14464`. Its argument count selects a jump-table case; the no-argument case (`0xffe144c0` onward) prints the brick's identity. The text is built by `sprintf` in pieces:

| Piece | Format or value | Where |
|---|---|---|
| head | `rack: %03d, slot: %02d, partition: ` with rack from accessor 1 and slot from accessor 2 | `0xffe23f8c`, `0xffe144ee` |
| partition | `N/A, ` when the type byte is `0x44` or `0x52` (`brick partition` on a router or I/O brick is refused; for an I/O brick the 1.44.0 package's own text is `INFO: can't set partition on I/O brick (it is acquired from attached C-brick)`); otherwise `none, ` for 0, `?, ` for 255 or more, `%d, ` for 1 to 254 | `0xffe23fb0` to `0xffe23fc1`, `0xffe1451c` to `0xffe14574` |
| `type: ` | literal | `0xffe23fc6` |
| prefix | for type `0x31` or `0x32` only: `T1-` or `T2-`, then the name of the second type byte (`0xffe55b88`) | `0xffe23fcd`, `0xffe145a6` to `0xffe145e8` |
| name | label for the type byte, table below | `0xffe61018` |
| flash | ` [1MB flash]` for selector 1, ` [2MB flash]` for 2, ` [?MB flash]` otherwise; the selector is the byte at `0x300002cf` | `0xffe23fd2` to `0xffe23fec`, `0xffe14612` |
| tail | `%s, serial:%s, source: %s\n`, with the flash text, the serial string and the source text | `0xffe2400f`, `0xffe14670` |
| source | selector word at `0x300002d4`: 1 `EEPROM\n`, 2 `NVRAM\n`, anything else `OTHER\n` | `0xffe23ff9` to `0xffe24008`, `0xffe1463e` |

The source texts already end in a newline, so the output ends in two. A null serial pointer prints as `(null)`: the formatter's `%s` case tests the pointer (`0xffe7b3b8`) and substitutes the string at `0xffe7b8e3`; an empty string stays empty. Accessor 1 returns a 10-bit rack (bits 23:14 of a record word, `0xffe5a142`), accessor 2 a 6-bit slot (low six bits of byte 2 of the record at `[0x30000384]`, `0xffe5a158`), and accessor `0xe` the partition number.

Name table (function `0xffe61018`, index = type byte - `0x23`, 60 jump-table entries, read target by target). It names 29 types, listed below. Every other index in the range, including `A`, `G`, `I`, `N`, `P`, `R`, `T`, `X`, `1` and `2`, and any type outside it, goes to `0xffe612b6`, which prints the raw type byte with `%c` (format at `0xffe6160f`); so a router (`R`) prints as the letter `R`.

| Type | Char | Name | | Type | Char | Name |
|---|---|---|---|---|---|---|
| `0x23` | `#` | `PX` | | `0x45` | `E` | `2UPX` |
| `0x25` | `%` | `PE` | | `0x46` | `F` | `Opus TIO` |
| `0x26` | `&` | `P0 N` | | `0x48` | `H` | `Opus IP65` |
| `0x30` | `0` | `CGN Voyager` | | `0x4a` | `J` | `PA` |
| `0x33` | `3` | `C (IP37)` | | `0x4b` | `K` | `IA` |
| `0x34` | `4` | `C (IP45)` | | `0x4c` | `L` | `Dorado` |
| `0x35` | `5` | `C (IP41)` | | `0x4f` | `O` | `Opus` |
| `0x36` | `6` | `C (Twister)` | | `0x51` | `Q` | `Rackmount WS` |
| `0x37` | `7` | `Chimera Server` | | `0x53` | `S` | `NL4 Snooper` |
| `0x38` | `8` | `Chimera Blade` | | `0x56` | `V` | `CG Voyager` |
| `0x39` | `9` | `Chimera WS` | | `0x59` | `Y` | `X2` |
| `0x3d` | `=` | `IX` | | `0x5e` | `^` | `TIO Test Card` |
| `0x40` | `@` | `C (Vortix)` | | `0x42` | `B` | `Gemini` |
| `0x43` | `C` | `C (IP35)` | | `0x44` | `D` | `NL4R` |
| `0x3f` | `?` | `Unknown` | | | | |

The label strings are at file offsets `0x615b7` (Chimera WS), `0x615c2` (Chimera Server) and `0x615df` (Rackmount WS) among others. The name is copied into a static buffer at `0x30002718` and returned.

So for the three IP53-family types, plain `brick` prints, for example, `rack: 001, slot: 01, partition: none, type: Chimera WS [?MB flash], serial:(null), source: OTHER` when the flash selector, serial and source selector are all unset. That composition is arithmetic from the table above, not a captured output. The first value that real hardware prints is known only from a public capture (below).

Other forms of `brick` (strings at `0xffe2402a` to `0xffe24094`, handler cases not read): it can change the stored type ("brick type changed (nvram) (takes effect on next L1 reboot/power cycle)", "brick psuedo type changed ...", and an error "ERROR: can't change brick type."). That they are argument forms is inferred from the strings.

## What a real machine printed (established from a public capture)

A public Tezro rack discussion prints `rack: 001, slot: 01, partition: none, type: Rackmount WS [2MB flash], serial:NGLxxx, source: EEPROM` and, for another module in the same rack, `rack: 001, slot: 02, partition: none, type: Chimera Server [2MB flash], serial:NRTxxx, source: EEPROM` (serials masked in the post; Nekonomicon thread 16719032). This shows the fields and the labels on a machine with a 2 MB flash image and an EEPROM identity; it does not name the L1 revision, the board each line belongs to or any default. The 2 MB flash and EEPROM values are not what an unset selector prints (`?` and `OTHER`), so the selectors are set from real state; their sources are **unknown**.

## Releases

`version|ver` and the `rack: %03d` format are present in every held image from IRIX 6.5.12 (1.4.1). The Chimera labels first appear at IRIX 6.5.19 (1.18.3) and `Rackmount WS` at 6.5.21 (1.22.2), by string search only. Their handlers were not compared.

## Sources

- IRIX patch SG0007149 `l1.bin` 1.48.1, first EST image: addresses above.
- IRIX 6.5.12 to 6.5.30 `l1.bin` files: string search.
- IRIX 6.5.30 `/usr/sbin/l1cmd` (strings only).
- SGI L1 and L2 Controller Software User's Guide, 007-3938-006, printed pp. 55 to 56 (carried from a prior note; not re-read here): `brick` as a location and type query, no output layout.
- Public forum capture cited above (established for that machine only).
