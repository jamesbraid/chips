# Which L1 package an Origin 3800 C-brick and R-brick can run

Question: the 1.44.0 L1 firmware is a composite of seven packages. Which of them can a multi-rack Origin 3800 compute brick (C-brick) or router brick (R-brick) run? Short answer: packages 0 and 2 contain both personalities; package 1, 3 and 5 do not; which of the two a given brick holds in its flash is unknown.

Labels as in [AGENTS.md](../../AGENTS.md). Source: the IRIX 6.5.30 `l1.bin` composite, sha256 `c355c542554a41b23b69dca4c201c566e8352e8f9fb870d2365c74cdd8ab0c0f`; addresses are of the ColdFire packages loaded at `0xffe00000`. The installers and the selector below were read by disassembly. No fitted controller was read.

## Packages (established)

The container holds seven packages. Five are ColdFire images that print a label and a string of brick letters (a data item immediately after a routine, at the offset shown, in the first copy; each ColdFire package carries a second copy `0x70000` higher):

| Index | Label | Letters printed with it | Offset in package body |
|---|---|---|---|
| 0 | `Base 1MB image` | `CIPXYN&?RG` | `0x79b47` |
| 1 | `Fuel/PE/O300 1MB image` | `%4A?` | `0x79a6b` |
| 2 | `MIPS 2MB image` | `CIPXYN&%6780VQE9A?RG` | `0xa39e9` |
| 3 | `Legacy 2MB image` | `5O#=?` | `0xa8b69` |
| 5 | `2MB image` | `O5#=?` | `0xaaa9a` |

Indexes 4 and 6 are ARM Linux images. Only the packages whose string holds `C` and `R` contain a C-brick and an R-brick personality. That the string is the list of letters the image can run as is **inferred** from its position and content; the code that reads it was not located. The X-brick page ([topology](xbrick.md#topology)) records the same L1 release's personality for the X-brick.

## How a package picks its personality (established, package 2)

A package does not pick between packages; the updater put one in flash, and the program inside chooses a personality letter at start-up.

1. A selector (`0xffe75a68`) reads one board record (argument `0xff`) and compares its name with a list of strings by length-limited compare: `IP35` gives `C`, a six-character name gives `G` (G-brick), further names give `A`, `T`, `Y`, `&`, `N`, `6`, `9` and `7`, and `RPWR` gives `R`. The records are the power-board record at I2C `0xa4` and the logic-board record at `0xa8` ([X-brick page](xbrick.md#topology), established there).
2. If the letter is still `?` it reads the second record (argument `0xfe`); `ROUTER` gives `R`, and other names give `P` and further letters.
3. If it is still `?` it reads stored setting 9 (`0xffe7a420`) and keeps it when it is in the table of valid letters, otherwise `?`.
4. A switch on the letter (`0xffe4a40a`, table at `0xffe4a42c`) calls the installer: `C` at `0xffe4b574`, `R` at `0xffe693d0`, `G` at `0xffe78234`, `&`, `I`, `N`, `P`, `X` and `Y` at `0xffe4c7dc`, `?` the unknown personality at `0xffe68f3c`. Any other letter prints `The '<name>' brick type is not supported in this image!`.

Range 2 puts a front wrapper before this switch for `% 6 7 9 A`; range 0's string has none of those letters. Package 0 has the same C and R installers (C at `0xffe45504`, R at `0xffe4a330`).

## The serial first letter (established for package 2, inferred for 0)

Each installer sets a byte at offset `0xc` of the personality record: the first letter the L1 requires of the system serial number, 0 meaning no requirement.

| Package | Personality | Byte at `+0xc` | Where |
|---|---|---|---|
| 2 | C-brick | `L` (`moveq #0x4c`) | store at `0xffe4b58c` |
| 2 | router | cleared | `0xffe693e8` |
| 2 | G-brick, I/O bricks | cleared | `0xffe7824c`, `0xffe4c7f4` |
| 0 | C-brick | `L` | store at `0xffe4551c` |
| 0 | router | cleared | `0xffe4a348` |

Package 0's router installer is identified by position and layout (it is laid out like the C-brick's, after a registration chain) rather than by a jump table, so it is **inferred**. An R-brick therefore accepts any serial in the L1's checks and a C-brick requires a serial beginning with `L`. Which L1 commands read the byte was not followed here. A prior note read the `R` of the serial-letter set `L M N P R` as coming from package 3's `O` personality, not from the router (inferred; carried from a prior note, not re-read here).

## What is not settled

- Whether a real Origin 3800 C-brick or R-brick L1 board carries 1 MB or 2 MB flash, and so package 0 or 2. The labels `Base` against `MIPS`, and that only package 2 knows the letters `6 7 8 0 V Q E 9`, suggest the original boards ran package 0; that is a naming argument. A `brick` or `version` capture from one L1 settles it. **Inferred.**
- The Origin 350 IP53 board (letter `7`) is only in package 2, so package 2 is the one package that holds both the 3800 and the 350 personalities.
- Package 1's letters are `%4A?` (PE-brick, IP45, Fuel boards) and include neither `C` nor `R`, so a 3800 brick cannot run it (inferred from the letter string and the selector's letter table).

## Sources

- L1 firmware 1.44.0, IRIX 6.5.30 composite, sha256 above: packages 0 and 2, routines at the addresses given. An earlier note gave the package 0 addresses `0x3c` too high; the ones here are checked against function entry points.
