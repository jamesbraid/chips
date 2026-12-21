# IP35 BaseIO monitor: how it validates each node's CPU configuration record

After the CPU PROM has started the machine, the BaseIO monitor inside the IP35 PROM image builds an expected 80-byte CPU configuration record for every node, compares it with the record in the node's boot flash, and prints "CPU configuration values mismatch" for each node that differs; this page records the code path, the three producers of the expected record, and the board-EEPROM area format the first producer reads.

The CPU PROM's own use of the flash record and the speed table is on [the speed-table page](ip35-prom-cpu-config-table.md) and [../../../platforms/ip35/reset-mode-bits.md](../../../platforms/ip35/reset-mode-bits.md). That page already records which nine offsets are compared; this page adds the code, the widths, the producers and the area parser.

Grades follow [AGENTS.md](../../../AGENTS.md). Everything below is read from the BaseIO monitor in IP35 PROM 6.210, the gzip ELF at container offset `0x8cbb0` (decompressed sha256 `f903b3ce33b86c286f168ba43395f36a0073c24b1d4e703adce240f683b8c2d7`, loaded at `0xc000000013000000`, container sha256 `d74b4b7ef9c11c66692019db9af698104595be7a0573a86feae8a83441921318`). The image has no symbols; routines are named by address. Each routine named was disassembled in full (objdump over the loaded segment) unless marked "scanned". Only 6.210 was read.

## Short answers (processor speed table, 1 GHz word, configuration block, absent processors)

Also searched as: IP35 CPU speed table, R16000 1 GHz, CpuCfg0Reg, flash `0x60`, `ip27conf`, Origin 350, Tezro, IP53, IP59, "CPU failed early init".

| Question | Answer | Grade | Details |
|---|---|---|---|
| Does PROM 6.210 hold a 1 GHz R16000 row, or anything that fixes a 1 GHz word and clock? | No. The table (29 rows of 16 bytes, selector of 64 words) ends at 900 MHz in 6.210 and 6.211; no 1 GHz clock constant, word `0x4aedb385` or text exists | established | [speed table](ip35-prom-cpu-config-table.md) |
| What decides the word for a part not in the table? | the flash record at `flash + 0x64` (the only source used before RAM exists), then the board EEPROM text record (`CpuCfg0Reg`, `CpuSpeed`, `HubSpeed`), then the live CP0 Config; the table is the last resort. The L1 plays no part | established | same page; [reset mode bits](../../../platforms/ip35/reset-mode-bits.md) |
| What is the 1 GHz word? | inferred as `0x4aedb385` (SysClkDiv 9, tap 0x15, SCClkDiv 5, SCSize 5) from the 700 to 900 MHz rows and the captured tap; no raw read of a 1 GHz module's `flash + 0x64` or `CpuCfg0Reg` is held | inferred, unknown for the raw value | settled by a read of that word on a 1 GHz module |
| Where is the configuration block and what are its fields? | 80 bytes at flash `0x60`: `+0x00` 0x15, `+0x04` mode word, `+0x08` the text `ip27conf`, `+0x10` CPU clock in Hz, `+0x18` bus clock in Hz, `+0x20` 1,250,000, `+0x28` ECC enable, `+0x2c` flash timing, `+0x30` machine type (0, 1 or 2), `+0x34` checksum adjustment, `+0x3c` write timing. The check compares `+0x00`, `+0x04`, `+0x08`, `+0x10`, `+0x18`, `+0x28`, `+0x2c`, `+0x30`, `+0x3c` | established | [boot flash](boot-flash.md#cpu-configuration-block-at-0x60) |
| How does the mismatch check build its reference? | the validator below: the expected record comes from the board EEPROM text record (first producer), then the table lookup fallback; the block is copied from `0x9000000038000060 + (node << 33)` | established | this page |
| How is POD mode entered and what does its Config report print, including the tap? | debug switches (L1 `debug 0x8`, `0x10`, `0x18`), any unexpected exception, or a console prompt; the `cfg` command prints the flash record with the tap and the live Config decoded only to the cache clock divisor and DDR bit, never a tap | established | [POD mode](ip35-prom-pod-mode-and-live-config.md) |
| Where do the records that disable absent processors A to D live? | in the environment store at flash `0x9e0100`, one 64-byte slot per absent position: byte 0 is 0x10, `Disable` at +1, the position letter at +8, the text `32: CPU failed early init.` at +0x10; slot 0 at `0x9e0100`, slot 1 at `0x9e0140` | observed for the first two slots, inferred for the stride | [boot flash](boot-flash.md#environment-records-that-disable-absent-cpus) |

## The configuration editor's tap rules

Also searched as: "invalid tap setting for this CPU type", "undefined tap setting", "WARNING : invalid tap %d for R10K/R12K/R14K", SCClk tap, tap accept list, R16000 tap.

The same BaseIO monitor holds an interactive editor that builds a processor Config0 word by prompting for each field ("CPU  R10K/R12K R14K R16K R18K", "Scache size in MB", "PClk/SysClk Divisor code", "SCClk Tap" and so on). Its prompt and error strings are at file offsets `0xed8a0` to `0xedaa8` of the decompressed monitor; the code that uses them is the routine at `0x130c4e20` to `0x130c5d50`, which builds the string pointers as a base plus a constant (so a search for the strings' own addresses finds nothing). The routine keeps the processor type in a register (0, 1 and 2 are accepted and any other value prints "Unsupported CPU type %d"; that 0, 1 and 2 are R10K/R12K, R14K and R16K is inferred from the order of the prompt).

The tap rule is read from the code at `0x130c52e8` to `0x130c5340` and `0x130c5800` to `0x130c593c`, and from a 26-entry jump table at `0x130eab80` (virtual `0xc0000000130eab80`):

| CPU type | Entered tap | Result |
|---|---|---|
| R10K/R12K, R14K | 0 to 5, 8 to 13 | accepted; the low four bits go to Config0 bits 28:25 |
| R10K/R12K, R14K | 6, 7, 14, 15 | "undefined tap setting 0x%x" |
| R10K/R12K, R14K | 17 and above | "invalid tap setting for this CPU type" |
| R10K/R12K, R14K | 16 or negative | not applied; the current value is shown again |
| R16K | 0 to 5, 8 to 13, 16 to 21, 24 to 29 | accepted; bits 3:0 go to Config0 bits 28:25 and bit 4 goes to bit 22 |
| R16K | 6, 7, 14, 15, 22, 23, 30, 31 | "undefined tap setting 0x%x" (the table sends each of these to one handler) |
| R16K | 32 and above | not applied; the current value is shown again |

Established (code and table read). So the printed tap `0x15` (21) of a 1 GHz R16000 is accepted by the editor, and only the R16K path ever writes bit 22; the flash updater never writing bit 22 fits this. The warning "invalid tap %d for R10K/R12K/R14K" has its own reference at `0x130c5c10`, reached from the check at `0x130c5aec` (value 32 or more); the path into that check was not traced, so when it fires is **unknown**, settled by tracing the callers of `0x130c5aec`. Nothing in this editor tests PRId. No check of Config0 against the processor's own PRId was found in the CPU PROM either; the CPU PROM's early check only compares the flashed word with the read-back word (above).

## The scan and the warning (established)

- The scan loop is in the routine around `0x130e1fb0` to `0x130e2080`. It requires the node-descriptor table's first word to be `0x58464552`, then walks 128 halfword entries starting at descriptor `+0x80`; an entry of `0xffff` is skipped. For each node number it calls the validator `0x130d6808`. A zero return counts a mismatch: the first one prints a leading blank line, every one prints `*** Module %M CPU configuration values mismatch.` (string `0x130ed480`, output helper `0x130e46a4`), and after the last node a summary prints "The CPU configuration values from board EEPROM/PSC did not match on %d module(s). Please reflash the PROM image on the above listed module(s)." (string `0x130ed4b8`).
- The loop continues past a mismatch; the warning does not stop the monitor.

## The validator `0x130d6808` (established)

1. Call `0x130d66bc` to fill an 80-byte expected record at the stack top. If it returns zero, call the table lookup `0x130d6550` instead (the "PSC fallback"); if that also returns zero, the validator returns 0.
2. Copy 80 bytes from `0x9000000038000060 + (node << 33)` to the stack at `+0x50` (copy helper `0x130e6744`). That is the node's flash configuration block at flash offset `0x60`, read through the remote boot window; no field is changed on the way.
3. Compare the two records, in this order, returning 0 on the first difference and 1 when all are equal:

| Record offset | Width | Compare site |
|---|---|---|
| `+0x00` | 32 | `0x130d685c` |
| `+0x04` | 32 | `0x130d6874` |
| `+0x08` | 64 | `0x130d688c` |
| `+0x10` (CPU clock, Hz) | 64 | `0x130d6898` |
| `+0x18` (hub clock, Hz) | 64 | `0x130d68a0` |
| `+0x28` | 32 | `0x130d68a8` |
| `+0x2c` | 32 | `0x130d68b0` |
| `+0x30` (machine class) | 32 | `0x130d68b8` |
| `+0x3c` | 32 | `0x130d68c0` |

So the CPU and hub clocks are compared as full 64-bit values, and the word at `+0x34` (checksum adjustment), `+0x38` and `+0x40` onward are not compared.

## The expected record: three producers (established)

`0x130d66bc` first asks the area reader `0x130c3630` (mode `0x100`, the "EEPROM" reader). If it returns nonzero the helper returns zero. On zero it calls `0x130c3570`, which fixes the constant fields and takes the rest from the text the area decoded to:

| Field | Source in `0x130c3570` |
|---|---|
| `+0x00` | `0x15` |
| `+0x04`, `+0x10`, `+0x18` | the text parser `0x130c30ec` (see below) |
| `+0x08` | ASCII `ip27conf` |
| `+0x20` | `0x1312d0` (64-bit) |
| `+0x28` | 1 |
| `+0x2c`, `+0x3c` | `0x10` |
| `+0x34` | 0 |
| `+0x30` | machine class from the 64-bit word at `0x9000000014000000` (the local board ID word, not shifted by node), bits 15:12: `0x4000` gives 2, `0x8000` gives 1, anything else gives 0 |

The text parser `0x130c30ec` reads `DataValid:Yes;HubModeBits:...;CpuCfg0Reg:...;CpuCfg1Reg` to `CpuCfg3Reg`, `HubSpeed`, `CpuSpeed`, `MinIrixVer`, `MinPromVer`, `MinL1Ver` (format strings at `0x1310aea0` to `0x1310af80`, key names at `0x131168c0`). It keeps `CpuCfg0Reg` (hexadecimal) in `+0x04` and the two speeds (decimal MHz, multiplied by one million) in `+0x18` (hub) and `+0x10` (CPU). The other keys are required but not stored. This is the same key set the CPU PROM's parser reads (see the speed-table page).

Producer 2, the PSC fallback `0x130d6550` (established): it reads the board word at `0x9000000034000000 + (node << 33)` and selects an index by bits 15:12 exactly as the CPU PROM's `0x1fc1f3a0` does (`0x2000`: `0x30 + low nibble`; `0x4000`: `0x20 + low nibble`; `0x8000`: `0x10 + low byte`; otherwise the first low nibble from the bottom that is not `0xf`). It indexes a 64-entry signed-word selector table (`-1` means no row) and copies the 16-byte row it selects into the record: row word to `+0x04`, CPU clock to `+0x10`, hub clock to `+0x18`, row bytes 12, 13, 14 to `+0x2c`, `+0x30`, `+0x3c`, and constants `0x15`, `ip27conf`, `0x1312d0`, 1 and 0 as above. The BaseIO selector table (`0x13164490`) and the 29 rows (`0x13164590`) are byte-identical to the CPU PROM's (checked: selector table at CPU PROM offset `0x151f20`, rows at `0x152020`); the contents are on the speed-table page. A selector `-1` returns zero and the validator reports a mismatch.

Record "producers" therefore differ in what they put in `+0x30`: the area route derives it from the board ID word (0, 1 or 2 as in the table above); the table route copies row byte 13. A row can disagree with its own board class; the validator compares whichever it got.

## The board-EEPROM area format the first producer reads (established for the code; field meanings inferred)

The area reader `0x13057b58` requests data from the node's board EEPROM through the system controller (the L1) in 64-byte chunks into a 128-byte buffer. It returns 1 if the request builder `0x130d83ac` or the response parser `0x130d80b8` fails, or if the stream helper `0x130d82cc` returns nonzero, and 0 otherwise. The request frame is the L1 request layout of [devices/l1/host-link.md](../../../devices/l1/host-link.md): a task 6 request whose arguments are a component number, an area number (1 or 2 in the callers), a byte offset and a length; the L1's own answer and the area bytes it returns are the controller's side and are not in this image. Two callers matter:

- **Area 1 (chassis area, `0x13059ba4`).** Copies bytes 0 to 3, then a first field (descriptor byte at `+3`, low six bits give its length, data from `+4`) and a second field (descriptor at `+4+n`, same rule). Byte `+1` times 8 is the area's extent; the sum of all bytes over the extent must be zero modulo 256 or it returns 3; byte 1 equal to zero returns 1. A nonzero result from the reader returns 1 without parsing. The caller then looks up the key `OverrideNIC`. This path does not parse a CPU record.
- **Area 2 (`0x130598e8`, mode `0x100`).** Same extent byte and checksum rule (status 1 for zero extent, 3 for a bad sum). If byte 0 is below 2 it takes a legacy header path (two prefix parsers `0x13057a68` and `0x130579cc`, then sets context flags). From byte 2 on, it walks tagged fields: each is a descriptor byte, whose low six bits are the payload length, followed by the payload. The first payload byte selects an action: 0 or 1 set context flags at `+0x4a`/`+0xb3` and call small handlers; 2 continues; **3 sets the context validity byte at `+0x60` and calls the ten-field decoder `0x130576c0`**; any other value prints a message. The decoder stores ten consecutive (descriptor, payload) pairs: descriptor bytes at context `+0x61`, `+0x68`, `+0x70`, `+0x78`, `+0x80`, `+0x88`, `+0x90`, `+0x98`, `+0xa1`, `+0xaa` and payloads at `+0x64`, `+0x6c`, `+0x74`, `+0x7c`, `+0x84`, `+0x8c`, `+0x94`, `+0x99`, `+0xa2`, `+0xab`. It does not check that field lengths fit the declared extent.
- The formatter `0x1305a104` turns the context into the text above: with `+0x60` clear it emits `DataValid:No;`; otherwise `DataValid:Yes;` followed by the keys in the order `HubModeBits`, `CpuCfg0Reg`, `CpuCfg1Reg`, `CpuCfg2Reg`, `CpuCfg3Reg`, `HubSpeed`, `CpuSpeed`, `MinIrixVer`, `MinPromVer`, `MinL1Ver`, loading the first seven payloads as 32-bit words from `+0x64`, `+0x6c`, `+0x74`, `+0x7c`, `+0x84`, `+0x8c`, `+0x94` and the last three as byte strings (checked for the first two words and the prefix; the remaining loads were scanned, not read in full).
- **Inferred:** because the decoder fills ten slots in order and the formatter prints ten keys in order, binary field n is the n-th key: hub mode bits, four CPU configuration words, hub speed, CPU speed, then the three minimum-version strings. The speeds are decimal MHz in the text, so the payload words are MHz integers (200 and 700 for a 200 MHz hub and a 700 MHz CPU), converted to Hz by the text parser. The binary layout of a real board's area 2 and the discriminator value its bytes carry are **unknown**: no held capture or published document shows a real node board's EEPROM bytes. A published Origin 300 guide (007-4498-002, printed pp. 181-182, Examples C-11 and the node board information area) shows an IP45 node-board EEPROM sample; it does not describe an IP53 CPU extension.

A record shape the PROM was seen to accept (software expectation: the PROM 6.210 image run on a model with a synthetic 128-byte area; it shows what the firmware's decoder tolerates, not what a factory EEPROM holds). The area's first byte is `2` and byte 1 is its extent in 8-byte units, padding and checksum included. The prefix is the usual board-information fields (manufacturer, name, serial, part, a file-id byte, revision, one binary byte and a two-character text field), then a binary field with descriptor `0x01` and payload `3`, which selects the ten-field decoder, then the ten fields in the order of the formatter keys above. A descriptor's top two bits are a class: numeric fields carried descriptor `0x04` (a big-endian 32-bit word) and version strings `0x03`, both class zero, and a field with no payload is the descriptor `0x00`. The decoder accepted zero-length class-zero fields for seven of the ten (hub mode bits, three of the four CPU configuration words and the three minimum versions), marked the context valid, and all nine compared record fields matched with no mismatch warning. That the same run also needed a chassis area first is observed: with only a board area supplied the PROM stopped before the board-area decode, because the chassis-area read (area 1, above) had failed. Whether a zero-length field behaves the same with an empty-identity prefix on other board classes is unknown; would be settled by the same PROM run with that prefix.

If the area reader fails or the context's validity byte stays clear, the formatter yields no record and the validator falls to the table. So on a board whose EEPROM lacks a type-3 CPU field, the comparison is against a selector row, and a 700 MHz module whose selector reaches only a 400 MHz row (the Origin 350 board word class `0x2000` reaches rows 24 and 25, both 400 MHz, 1 MB) reports a mismatch against its 700 MHz flash record. Whether a real Origin 350 module takes that route is **unknown**; no held capture shows the PROM's two records on one.

## Where this sits

- The selector read at `0x9000000034000000` and the flash block at `0x9000000038000060` use the remote (node-shifted) boot-window forms; the machine-class read at `0x9000000014000000` is the local form. Both are the Bedrock local-block view described on [ip35-board-word-and-config-block.md](ip35-board-word-and-config-block.md).
- On an update path, IRIX 6.5.30 `flash(1M)` has its own two sources for the same record (a driver request that returns the board EEPROM text, and its own embedded table); see [origin350-board.md](../../../platforms/ip53/origin350-board.md).

## Unknown

| What | Route |
|---|---|
| Which route a real Origin 350 module takes, and its two records | a capture of the monitor's record dump on a labelled board |
| Real board EEPROM area-2 bytes and the discriminator value | a published EEPROM dump of an IP53 node board |
| Whether 6.211 changes any of this | reading the 6.211 BaseIO monitor |

## Sources

- IP35 PROM 6.210, container and BaseIO monitor as above; CPU PROM payload sha256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b` for the selector-table comparison.
- SGI, *Origin 300 System with NUMAlink Module User's Guide*, 007-4498-002, printed pp. 181-182.
