# IP35 IOC3 Ethernet address: which source IRIX 6.5.30 uses and the IO8 board-record layout

On the Origin 300 and the Fuel the IOC3's Ethernet address does not come from the IOC3. IRIX asks the I/O brick's controller: the Origin 300
reads a text field of the IO8 board information area, the Fuel sends the controller's system-serial request, which its controller answers with the address
(section 3). This page records the route
selection, the byte layout of the board information area, and what stays unknown.

Grades: **established** (read in full in a shipped binary or a published page), **observed** (a published capture), **inferred**,
**unknown**. Method: `objdump` of the IRIX 6.5.30 IP35 objects `if_ef.o`, `eeprom.o`, `l1_command.o` and `kernel.o`; the Origin 300
guide `007-4498-002` printed pp. 181-182 (PDF pp. 207-208); sysco's L1 pages. Nothing was run. No source file names are used.

## Does any PROM or IRIX check the SGI prefix (08:00:69)?

Also searched as: OUI check, MAC prefix, "bad ethernet address", "non-sgi ethernet address", `eaddr_ok`, IP30, IP27, IP35, IP53, Octane, Origin 200, Tezro.

- **IP27 base I/O PROM and IP30 PROM (IOC3 `ef` driver):** the open routine of the PROM's network driver compares only the **first byte** with `0x08` and otherwise
  prints "ef0: bad ethernet address %s" and fails the open. Established for the 6.5.7 source; the same string is present in the shipped IO6 image and in the IP30 image
  (the compare in those binaries was not re-read, so for them it is a software expectation).
- **IP35 and IP53 base I/O monitor, BCM5701 (`tg`) driver:** compares all three bytes with `08:00:69` and refuses the interface with "Base I/O interface has a
  non-sgi ethernet address" ([../../software/firmware/ip35/prom-baseio-io9-init.md](../../software/firmware/ip35/prom-baseio-io9-init.md)). The IOC3 `ef` string is also present in that image; its compare was not read (unknown).
- **IRIX kernels:** the IOC3 Ethernet driver (`ef`) checks nothing beyond the NIC's own CRC-8 and CRC-16, which the NIC read (`nic_get_eaddr`) verifies, in the kernel and
  in the PROM library alike. The three-byte test (`08:00:69` or Cabletron `00:00:1d`) is in the older SEEQ-based driver of the IP12, IP20 and IP22 boards
  ([ip20 Ethernet](../ip20/ethernet.md)). Searched for OUI constants in the whole 6.5.7 tree (positive control: it finds that test and the PROM's `0x08` compare).
  Established for the source; kernels of 6.5.30 not re-read for this.

## 1. Route selection in `ef_ioc3eaddr` (`if_ef.o` 0x738)

| Step | What the code does | Grade |
| --- | --- | --- |
| 1 | Prints the IOC3's hardware-graph path with the `%v` format and searches it for the text `Ibrick` and then the text `pci/4`. | established |
| 2a | If either text is missing, it reads the IOC3's one-wire port (`nic_get_eaddr`, window +0x30 and GPIO set +0x34); a failure prints "nic_get_eaddr failed" and returns 5. | established |
| 2b | If both are present and the board class (bits 15:12 of the word at `0x9000000014000000`) is not `0x4000`: `ibrick_mac_addr_get(nasid, buf)` with nasid = bits 39:33 of the IOC3 window address, then `mactoh(buf, out)`. | established |
| 2c | If both are present and the class is `0x4000` (Fuel): `iobrick_get_sys_snum` (L1 request 8, "system serial number") into a 17-byte buffer. If byte 2 of the string is `:` the first 17 characters are taken and every third one (the colons) dropped; otherwise the first 12 characters are taken. The 12 hex digits go to `mactoh`. | established |
| 3 | On a 2b or 2c failure it prints "using OSLoadOptions", takes the value of the kernel option `OSLoadOptions` and passes that string to `mactoh`; if the option is absent it prints "OSLoadOptions not set. Could not get MAC address." and returns 5. | established |

The kernel holds the path text `Ibrick/xtalk/15/pci/4/ioc3` (`kernel.o` 0x4fdd8), the IOC3 at widget 15, bus 0, device 4. So on an Origin
300 the IOC3 takes route 2b. That the Fuel's IOC3 path also reads `Ibrick/...` is **inferred**: the IP35 PROM maps the Fuel's brick-type
letter `A` to `I` ([the Fuel L1 page](../../devices/l1/fuel-l1-brick-type.md)) and the kernel has no Fuel-specific path text. If it did
not, the Fuel would take the one-wire route 2a. The IO9 machines (Origin 350, Onyx 350, Tezro) have no IOC3: their Ethernet is a BCM5701 that
reads its own address (the kudzu repository's IP35 `tg` driver page).

On the Origin 300 and the Fuel the one-wire part of the IOC3 is therefore not read by IRIX on the normal path. Whether an IO8 or a Fuel
IO carries a one-wire part is **unknown**: no shipped software depends on it. Routes tried: the IRIX route selection above (one-wire only for a path
without `Ibrick`), the PROM (`nic_get_eaddr` and `nic_eaddr` exist in the PROM only as the Ethernet NIC test messages near `0x1fc88dc0`; the boot path does not read an
address, and the BaseIO monitor only checks the 08:00:69 prefix, see [the BaseIO page](../../software/firmware/ip35/prom-baseio-io9-init.md)), and the L1 firmware, which
holds the address in an I2C EEPROM on both machines (section 2 and section 3), so a one-wire part is not needed to produce it.

## 2. What `ibrick_mac_addr_get` reads (`eeprom.o` 0x1444)

It calls `iobrick_eeprom_read(desc, nasid, 0x400, 0)` with a descriptor holding a chassis-area buffer and a board-area buffer. The
`0x400` flag makes the reader open the brick's L1 (request 6; the L1 side is in the sysco repository's board-records page), read the chassis information area and then the board information area (BIA) of one
EEPROM record, and parse both (`read_chassis_ia` 0x21a8, `read_board_ia` 0x274c). The EEPROM component number it passes
(`nonpeer_iobrick_eeprom_read` 0x2d1c) is 0 for board class `0x4000`; for other classes it is 4 when the brick's L1 type letter is one of
`0`, `7`, `8`, `9`, `E`, `Q`, `V`, and 1 otherwise. Which of these an Origin 300 selects depends on the type letter the I/O brick reports,
which was not decoded; sysco names component 1 as the Origin 300 L1's IO8 record. **inferred** for the Origin 300 component.

The parser (`read_board_ia`, `eeprom_decode_*_fields` 0x22b4 to 0x2580) walks the raw area as follows. Every field after the header is an
IPMI-style type/length byte (bits 5:0 length, `0xC0 | n` for n bytes of 8-bit text) followed by that many data bytes. Established.

| Raw offset | Content | Notes |
| --- | --- | --- |
| 0 | format version | version 0 or 1 selects the sequential layout below; 2 or more selects tagged fields (see after the table) |
| 1 | area length in 8-byte units | zero makes the parser fail |
| 2 | language code | |
| 3 to 5 | manufacturing date | converted by `eeprom_xlate_board_mfr_date`, not decoded here |
| 6 on | four type/length fields: manufacturer, product name, serial number, part number | |
| next | one plain byte, skipped (the file-identifier byte of the standard layout) | `00` in every capture |
| next | SGI group: one type/length field, two plain bytes, one type/length field | the captures hold `c2 5f` plus a revision letter (a two-character text, underscore then letter), then `01 02`, then `c2 30 30` (text `00`) |
| next | three type/length fields (the parser's "crypt" group) | the example holds three 4-byte binary fields |
| next | first network field: type/length then the text | **the Ethernet address**: the whole field is copied, NUL-terminated |
| next | second network field | copied, not used by `ibrick_mac_addr_get` |
| last byte | area checksum, all bytes sum to zero modulo 256 | |

`ibrick_mac_addr_get` returns success only when the parser saw a network group and its first byte is nonzero; it copies `length & 0x3f`
bytes of the first network field to the caller's buffer. In version 2 and later each group after the SGI group is preceded by a field whose
first data byte is a tag: 0 crypt group, 1 crypt then network group, 2 end of fields, 3 a configuration group of ten fields. The parser takes one tagged group and then stops (it goes straight to the checksum), and a tag above 3 prints a message and stops too. Established (code read in `read_board_ia` and the config-group routine).

**Observed example.** The Origin 300 guide prints the L1 `eeprom` command output for a sample node board and IO8 (PDF p. 208). The IO8
board information area there is 80 bytes (header length byte `0x0a`, format byte `0x00`), manufacturer `CELESTICA`, product `IO8`, a
six-character serial, part number `030_1673_003`, three binary fields, and then at offsets 0x40 to 0x4c the type/length byte `0xcc` and twelve ASCII
hex digits, an address in SGI's 08:00:69 block; `0xc1` (end of fields) follows, then a pad byte and the checksum `0x6c`. I re-summed all 80
bytes of this transcription and the 72 bytes of the node record: both are zero modulo 256 and both lengths equal the length byte times
eight, which supports the digits. The Ethernet address is 12 hex digits without separators, not the colon form.

**What follows the part number (observed, 19 board records in one forum thread plus the guide's IO8 and node records; layout established from the parser).** The thread is Nekonomicon thread 16725883; its records are Fuel node boards, Odyssey, XIO, PIMM, IO9 and IP59 node boards. Every one continues `00 c2 5f <letter> 01 02 c2 30 30`, as does the guide's IO8. The `00` is the skipped plain byte. `c2 5f <letter>` is a two-character text field, and the letter is the board revision (A through H appear). The two plain bytes are `01 02` in every record. The last text field holds `00`. Then come the crypt fields and, on IO8 and Fuel MAC records, the network field. Read as the parser does, the SGI group is one type/length field, two plain bytes and one type/length field. What the two plain bytes mean is **unknown**; nothing the IP35 kernel reads for the station address depends on them (software expectation, `eeprom.o` of the IP35 kernel). A writer that emits the skipped byte, a type/length revision text, two plain bytes and a type/length text parses identically whatever the revision text's length, because every field is length-framed.

**Version 2 (observed once, established from the parser).** One capture, the IP59 node board, has format byte `02`. After the SGI group it carries the tag field `01 03`, then ten fields: seven four-byte binary fields (the sixth and seventh hold 200 and 1000), then three text fields (`6_5_20`, `6__132`, `1_26_05`), then `c1` and the checksum. The tag and the ten-field count are read from the routine; the meaning of the values is unknown beyond the two numbers looking like clock rates in MHz (inferred, one capture).

**A Fuel's MAC record (observed in two captures).** The same thread prints a Fuel's `MAC` record: manufacturer `NA`, product `MAC ADDRESS`, serial and part `NA`, the skipped byte, revision text `NA`, plain bytes `01 02`, text `NA`, three crypt fields of `ff ff ff ff`, then a network field of twelve digits in the SGI block (08:00:69:10:40:CA and 08:00:69:0B:C3:C2) and an empty second network field before `c1`. So a shipped Fuel's EEPROM holds the digits in this layout; the digits are per unit.

The L1 1.44.0 writer that sysco read copies a 12-character setting over a placeholder at BIA offset 0x42 of its own record layout (the
area at EEPROM 0x18, 0x58 bytes). The guide's older record has the area at EEPROM 0x30 and the text at 0x41. The two are different record
layouts and are not reconciled: **unknown** which layout a given board carries. A reader should parse by structure as IRIX does, not
by fixed offset.

## 3. What the Fuel's controller answers to request 8 (established, L1 1.44.0 package 1)

The Fuel asks for "the system serial number" as a request code, but the reply is not a serial: the Fuel's controller
(board type `A`, the type the PROM maps `IP34` to) installs a hook that answers request 8 with the Ethernet address text from a dedicated I2C EEPROM
named `MAC` (the controller's record 1: bus selector 2, wire address `0xa0`, 512 bytes). The twelve hex digits (no separators) are returned for the
zero argument the handler passes; the colon form `xx:xx:xx:xx:xx:xx` sits in a second buffer and is not returned to this request. The text is loaded once per
controller start and the EEPROM wins over the controller's stored copy (setting `0x68`). The Origin 300's controller (type `4`) installs no such hook, so
its request 8 returns the stored system serial and IRIX takes the board-area route of section 2. Addresses, strings, the default image and the error
paths: the sysco repository's `software/firmware/l1/serial-number-requests.md`, section "Request 8 on a Fuel returns the Ethernet address".

Consequences for the IRIX code of section 1: route 2c always gets the twelve-digit form from this controller, so the colon branch (byte 2 equal to `:`) and the
"first 12 characters" fallback for a longer string are not reached with L1 1.44.0 (inferred: the 1.48.1 package differs in 42 bytes of the whole body, which was
not compared at this hook). An unprogrammed or invalid EEPROM leaves the text empty, request 8 answers -104, and IRIX falls to `OSLoadOptions` (step 3).
The EEPROM's own area layout is the sequential type/length layout of section 2 (the controller's default image has the placeholder at area offset `0x41`
of a board area at EEPROM `0x18`, 0x58 bytes, checksum at EEPROM `0x6f`), so a host that reads it structurally gets the same digits.

### IO8 board identity and the IOC3 one-wire reader

- Observed (owner inventory and L1 `serial all` captures): the IO8 board is part `030-1673-003`, reported at revisions E, F and G. Revision F
  appeared beside XBridge revision 2 in one capture.
- Software expectation (stock IP35 PROM image, call at `0xc00000001fc43370`): a generic board-information discovery routine, not a Bridge
  one-wire reader. Its "Laser" text comes from an L1 EEPROM-area request `0x0006` on the inferred IP45 branch, and `0xc00000001fc433b0` can save
  the text converted to a numeric identity candidate. Production `ef` takes its station address from the IO8 board-information area via L1
  request `0x0006`, component 1, area 2.
- Software expectation (loaded BASEIO PROM): its diagnostic caller passes the IOC3 MicroLAN (base + `0x30`) and GPIO (base + `0x34`) registers
  to a one-wire Ethernet-address reader that accepts a custom DS2501 `0x91` branch with Read Memory `0xf0 00 00` CRC checks. On diagnostic failure
  it returns status `0x7f` without consulting L1 or `OSLoadOptions`.
- Inferred: the Origin 200 station address part is on the IOC3 MicroLAN, separate from the Bridge identity connection; SGI's Origin 2000
  BaseIO diagram draws separate IOC3 and Bridge NICs with no family code or page payload. Unknown: a real IO8's identity-part route and whether
  it has one; would be settled by an identified revision-2 drawing or a register or ROM capture.

## 4. What stays unknown

| Question | Grade | Best reading |
| --- | --- | --- |
| Which EEPROM component an Origin 300 IO8 returns | inferred | component 1; the guide's `eeprom` listing shows an IO8 record with the layout of section 2 |
| What a shipped Fuel's MAC EEPROM holds | observed (layout), unit-specific (digits) | the layout above; the digits are per unit |
| Whether the IO8 or a Fuel IO carries an IOC3 one-wire part | unknown, only the board can answer | approximation: none consulted, because IRIX never reads it on the normal path |
