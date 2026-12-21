# Fuel L1 firmware: how the reply to request 0x0003 gets its rack, bay and brick-type letter

The Fuel/PE/Origin 300 L1 package builds the reply to the local request `0x0003` from a stored rack and bay and from a stored
brick-type letter that it sets at start-up from the node board's name, and for the board name `IP34` that letter is `A`.

Method: Capstone (ColdFire) disassembly of package 1 of the IRIX 6.5.30 L1 container (`l1.bin`, 15,988,636 bytes, sha256
`c355c542554a41b23b69dca4c201c566e8352e8f9fb870d2365c74cdd8ab0c0f`): offset `0xefdd0`, 982,412 bytes, sha256
`0c969f9e98c73826495dc37bff685b3403e248993ba92194a288333d9d42b2f4`, label "Fuel/PE/O300 1MB image", version 1.44.0, build stamp
`20060717182038`, header words `load 0xffe00000`; the code body starts 44 bytes into the package and is mapped at `0xffe00000`.
The same package of the IRIX patch 7149 container (sha256 `536bfa4c6d0240b7afbc25bef94e160bdf1a675016c35e68ec52e1bfb1b451f9`,
version 1.48.1, package sha256 prefix `38ee84025c55df1e`) was compared byte for byte: every range below is identical in 1.48.1
(the two bodies differ in 42 bytes in all). Nothing was run. The request code table and the host side are on
[the chip page](README.md#request-codes-sent-to-the-brick-controller-ip35-l1_commando); how the IP35 PROM uses the reply is
on [the Fuel PROM paths page](../../software/firmware/ip35/prom-fuel-class-paths.md) and
[the PROM brick-class page](../../software/firmware/ip35/ip35-prom-l1-brick-class.md).

## 1. The reply to request `0x0003` (software expectation, 1.44.0 and 1.48.1)

[The request 3 page](brick-type-reply.md) reads the same reply path in the "Base 1MB" package (package 0) and the "MIPS 2MB"
package of 1.48.1. This page reads the **Fuel/PE/Origin 300** package (package 1), the one whose label names the Fuel. The two
agree in kind (the packed rack and bay, the two rewrites of the stored letter, the board-name list with `IP34` giving `A`) and
differ in addresses: the stored letter is at `0x300002f8` here and at `0x300002cc` in package 0. Where this page repeats a fact from that page, the point is
that it holds in this package.

- **Entry.** The general request handler starts at `0xffe11e18`. The dispatch table at `0xffe11f38` (codes 0 to `0x11`, entry
  `0xffe11f2e`) sends both code 2 and code 3 to `0xffe11ffc`; the compare at `0xffe12044` lets only code 3 go on to the type
  letter and sends code 2 to the end of the handler at `0xffe13dd0`. Code 1 goes to `0xffe11fe8`.
- **First integer: rack and bay.** `0xffe11ffc` to `0xffe12018` call the stored-setting getter `0xffe59590` twice. Selector 2
  returns the low six bits of byte `+2` of the stored record that the pointer at `0x300003a8` addresses (the bay); selector 1
  returns bits 23:14 of that record's first word (the rack), `0xffe5972c` and `0xffe59716`. The reply's first integer is
  `(rack << 6) | bay`, appended at `0xffe12030` to `0xffe1203a` through `0xffe388ec`. This is the packed form the PROM splits
  back into bay (bits 5:0) and rack (bits 15:6).
- **Second integer: the type letter.** After the compare at `0xffe12044` the handler takes the stored letter `d2`, the byte at
  `0x300002f8` that the getter `0xffe557b4` returns (read at entry, `0xffe11e2c`), as the value to append, with two
  substitutions: stored `8` with the byte at `0x300002fa` equal to 4 becomes `7` (`0xffe12078` to `0xffe12088`), and stored `=`
  with a zero table value (the value `0xffe547d0` gave at `0xffe11ed8`) becomes `#` (`0xffe1206a` to `0xffe12074`). The letter
  is appended at `0xffe121f4`.
- **Software expectation: the board-name matcher sets the letter.** The routine at `0xffe55254` (called once from `0xffe105a0`) compares
  the first bytes of the board name it was given with a list and stores one letter at `0x300002f8`. The cases read, in order:
  `IP35` gives `C`; `KCARL1` gives `G`; **`IP34` gives `A` (`0x41`, strncmp of four bytes with the text at `0xffe55be8`,
  store at `0xffe55322`)**; `POWERON` gives `T`; `X2PWR` gives `Y`; `NIPWR` gives `&`; `NPWR` gives `N`; `RPWR` gives `R`; `TWPWRIN`
  gives `6`; `WS_INT_53` gives `9`; `2U_INT_53` gives `7` (`0xffe5542c`); `PBRICK` gives `P`; `IBRICK` gives `I`; `XBRICK` gives `X`; `X2BRICK` gives `Y`; `PXBRICK` gives
  `#`; `IP45` gives `4`; `PEBRICK` and `PEBRICK5V` give `%`. The `ROUTER` case (compare at `0xffe5546c`) and the part of the routine after
  `0xffe55598` (a second `2U_INT_53` test, the `BIC` name, and one branch that stores `?` at `0xffe556da`) were not decoded. The board name pointer comes from `0xffe6bc04` (not read).
- **Software expectation: the console type-name parser has no `ip34` name.** The routine at `0xffe60ab8` (two callers, `0xffe146a4` and
  `0xffe146da`, which store the result through the setter `0xffe58758` with selectors 9 and `0x10`) accepts either one
  letter (the accepted set is `# % & = A G I J K N P R X Y`, upper-cased by `0xffe7d4c0`, and `A` is in it) or one of the
  names `ip35` (`C`), `ip37` (`3`), `ip45` (`4`), `ip41` (`5`), `twister` (`6`), `vortix` (`@`), `opus` (`O`), `gemini` (`B`),
  `nl4r` (`D`), `nl4s` (`S`), `T1` (`1`), `T2` (`2`) and `T` (`T`); anything else returns `?` (`0x3f`). So a Fuel's letter can be
  typed as the single letter `A` but not by the name `ip34`. The name strings are at `0xffe61196` to `0xffe611d5`. This is a
  statement about this table, not about the rest of the image. The selectors' targets were read only for selector `0x10` (a byte
  at `+0x47` of the record at `0x300003a8`); what selector 9 stores was not.

## 2. What follows for a Fuel

| Statement | Grade | Basis |
|---|---|---|
| For a node board whose name starts `IP34`, the firmware's stored letter after start-up is `A`, so the reply to request 3 carries `A` as its second integer, unless a console command stored another letter. | inferred | the matcher and the reply path are read; that a Fuel board's name text starts `IP34`, and that no later store changes the byte, are not shown |
| The IP35 PROM expects `A` (upper case) from a Fuel: its type conversion maps `A` and `4` to `I`, and a lower-case `a` (the public Linux header's value for `L1_BRICKTYPE_IP34`, `0x61`) is outside the range it converts. | established for the PROM routine; inferred for what a Fuel sends | [the PROM paths page](../../software/firmware/ip35/prom-fuel-class-paths.md), item 3 |
| The same mechanism gives `4` for `IP45`, which agrees with a public Origin 300 console line that prints "4-brick". | observed for the Origin 300; inferred for the link to the matcher | the capture is cited on [the brick-class page](../../software/firmware/ip35/ip35-prom-l1-brick-class.md) |
| A real Fuel controller returns rack, bay and `A` for request 3, with the rack and bay it was configured with. | unknown | no frame captured on a Fuel; a public Fuel `l1cmd ver` capture reports 1.48.1 (carried from a prior note; not re-read here) |
| The Fuel controller's stored rack and bay are rack 1, bay 1 on the two public Fuel PROM captures that print them. | observed (PROM output), not a controller reply | carried from a prior note; not re-read here |

## Not settled

- The reply bytes, the stored rack and bay and the stored letter of a physical Fuel controller. See
  [the Fuel L1 type question](../../questions/fuel-l1-type-reply.md).
- The text of the board name a Fuel's EEPROM holds, and what the console command at `0xffe146da` (selector `0x10`) and the
  setter at `0xffe557c4` (one caller, `0xffe79a0c`, not read) change.
- The meaning of the byte at `0x300002fa`, which only the `8` to `7` substitution reads.

## Sources

- IRIX 6.5.30 `usr/cpu/firmware/sysco/l1.bin`, package 1 (1.44.0), and IRIX patch 7149 `l1.bin`, package 1 (1.48.1): checksums above.
- Linux `arch/ia64/include/asm/sn/l1.h` at `641358e48ce9` (`L1_BRICKTYPE_IP34` = `0x61`, `L1_BRICKTYPE_IP45` = `0x34`).
- IP35 PROM 6.210 (sha256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`), `0x1fc4ec80`.
