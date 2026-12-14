# IP27 PROM 6.156 on a one-processor Origin 200: what it asks the module controller, and what stored state it needs

Question. Does the PROM need the module system controller to answer before it reaches the System Maintenance Menu, which requests does it send and what replies does it tolerate, and what must the node flash, the controller's own store, the clock NVRAM and the one-wire records hold?

Image: `ip27prom.img`, SGI Version 6.156 built 11:27:56 AM Nov 18, 2003 (image sha256 `0dbd5d5f7027e380383ce81523e1f614d58343ca82e07ec48bb4740b287eba0e`; the unpacked payload's is `c2c69bf33c375b43ec7ac511fab41ddf595be1b6838ae717e58a9a1273437fdd`; [the image list](../../references/prom-images.md)); the payload follows a 4096-byte container header, so a payload address `a` is at file offset `a - 0x1fc00000 + 0x1000`. Addresses are payload addresses. Grades: **established** is read in the listing, **inferred** is a reasoned reading, **unknown** has what would settle it. Items marked "carried" come from an earlier reading of the same image that this pass did not repeat; the rest were re-read here (strings by address, the `0x37` compare, the controller-store loop and the two deadlines). Nothing was run on hardware.

## Answer

1. **The PROM does not refuse to boot without a controller, but each exchange it makes can cost seconds.** Every controller exchange is one packet written to I2C address `0x08`, a repeated start and a read of the reply, and a closing start to address `0x7f`. A refused address returns an error at once; a controller that accepts the address and never completes costs up to one second per wait (deadline argument 1,000,000, a microsecond count, inferred for the unit). Callers discard or tolerate failures (below). Carried; the constants are 1,000,000 (`lui` and `ori` at `0x1fc58318` and `0x1fc58320`) and 5,000,000 (`0x1fc58310` and `0x1fc58324`, the node-lock wait that precedes each exchange, whose failure is ignored).
2. **Requests, in the order the one-processor boot sends them (carried, from a trace of this image run on an emulated machine, plus the listing; a model run shows what the PROM asks for, not what a real controller does):** sixteen one-byte reads from the controller's EEPROM at I2C `0x57`; `dsp` followed by eight blanks and then `dsp P 0 M 0 ` (partition and module numbers; reply ignored); `rsw` (the DIP-switch word; the text `*** MSC DIP switches unavailable` at `0x1fc5ed68` is the failure message); `pwr q` (a positive reply means a cold power-on; an error or zero is taken as not cold); a second `rsw`; `ver` (a controller counts as a console candidate only if the reply is a well-framed `ok`); per progress code, `dsc 1 <digit>` then `dsc 2 <digit>` from the lead processor only; and `acp <selector> ` plus up to 86 characters for console output, with the reply parsed as a hexadecimal count. The traffic after progress code `0x4b` and the base I/O stage that shows the menu were not read: **unknown**.
2a. **Detail of the request sequence** (**software expectation**: observed in a trace of this image run to progress code
   `0x4b` on an emulated one-processor machine, with the PROM's addresses read in the listing; a model run shows what the PROM
   asks for, not what a real controller answers).
   - The `dsp` display line is `P%2d M%2d` (partition and module numbers from the cached store bytes), sent as `dsp P 0 M 0 `;
     the earlier `dsp` carries eight blanks. The payload has only two `dsp` senders, both in node bring-up (`0x1fc58e34`,
     `0x1fc58e68`).
   - The first `rsw` is in the node bring-up routine and the second in the console-selection routine; `ver` is sent between
     progress codes `0x1a` and `0x1c` as the probe of the controller as a console candidate; a third `rsw` follows after
     progress code `0x54` with no `ver` in the traced window, so an earlier candidate settled the console on that pass
     (inferred). `get` (console input poll) was not sent in the traced window.
   - `dsc 1 <hex digit>` then `dsc 2 <hex digit>` are sent for the progress codes `0x0e`, `0x0f`, `0x57`, `0x58`, `0x59`,
     `0x52`, `0x56`, `0x53`, `0x54` seen in the window, only by the node's lead processor (the lead test returns true for slice
     A always, read), so a one-processor node sends them from slice A. The progress routine `0x1fc57384` has 27 call sites;
     it sets the progress code and, for the lead processor, calls the display routine `0x1fc3bc04`, which sends the two `dsc`
     exchanges through `0x1fc38f98`; no caller or intermediate routine tests the result.
   - `acp 0 ` and console text (here "... Starting PROM Boot process..") is sent once after progress code `0x52`.
   - Progress codes are not monotonic in time; earlier-numbered codes also appear after later ones.
   - The base I/O stage that produces the System Maintenance Menu on a base Origin 200 is the smaller build carried inside
     the IP27 payload (banner time 11:05:48 in captures). Its controller traffic and the kernel's controller traffic during
     the IRIX boot to a serial login were not read: **unknown**; a traced run through the menu and the IRIX boot settles both.
   - The reply bytes were not traced (receive events not enabled), so everything above grades the requests only.
   - The deadline argument is `1,000,000` against the PROM's microsecond counter (one second per wait; unit inferred); the
     node-local lock is taken first with a `5,000,000` deadline and its failure is ignored.
3. **What a reply must look like.** A request is a length byte, the command characters and a checksum byte that makes length plus characters plus checksum zero modulo 256; the reply is checked the same way. A reply of 96 bytes or more, or whose byte count differs from length plus two, returns -112; a bad sum -111 (carried, exchange routine `0x1fc541c0`). `dsp` and `dsc` replies are discarded; a failed `rsw` or `pwr q` is taken as unavailable or not cold. **The `acp` reply must advance the output:** a count of 0, an unparseable count or one larger than the characters sent leaves the queue unchanged and the PROM sends the same characters again, so a controller that answers `acp` with 0 loops the console output forever (carried; read in the flush routine `0x1fc19e08`, not exercised on hardware). Whether a well-formed `err cmd` reply is tolerated like a transport failure is **inferred** (one negative code is returned for both).
4. **Failure codes of the exchange and transfer routines** (**established**, read in the listing of `0x1fc541c0` and
   `0x1fc5435c`; datasheet-cited, not re-derived here). A write that moves a byte count other than length plus two
   returns -100. A refused address (status bit 3 set after the address byte) returns -3 at once. A bus error, lost
   arbitration or addressed-as-slave status (mask `0x16`) returns -2. A wait for the controller chip's completion flag
   that outlasts the deadline returns -6, -7 or -9 depending on the phase. -10 comes from the setup path before the
   transfer (branch at `0x1fc543c8`). -11 and -4 come from the bus-claim helper `0x1fc3978c` (called at `0x1fc543ac`)
   and are passed through unchanged: -11 is the branch at `0x1fc397bc` taken when `0x1fc05ea8` returns 0 (bit 0 of the
   word at `0x100000a8` set and the value at `0x1fc569a8` below 5; what that condition means is **unknown**), and -4 is
   the path at `0x1fc3994c` reached from the helper's wait loop (`0x1fc398b8`). There is no retry in the exchange routine
   or the per-command wrappers; each caller decides. A controller that refuses the address therefore costs nothing,
   and a bus that never completes costs up to one second per wait.
5. **How the console output flush uses the reply** (**established**, `0x1fc19e08`, `0x1fc541c0`, `0x1fc53f34`,
   `0x1fc57afc`). The flush keeps a 128-byte output ring and, while characters are pending, builds `acp <selector> ` plus
   up to 86 characters and makes one exchange. A negative return from the exchange, or from the reply parser (branch at
   `0x1fc19f30`), ends the flush with that code and leaves the queue unchanged. Otherwise the reply text is read as a
   hexadecimal count (the number parser at `0x1fc57afc`, base 16); a negative or unparseable count, or one larger than the
   number of characters sent, leaves the queue unchanged, otherwise the queue advances by the count, and the loop
   repeats while characters remain.

## Stored state

| Store | What the PROM needs (established unless marked) | What it repairs |
|---|---|---|
| Controller store, 2048 bytes (I2C `0x50` to `0x57`, one byte per transaction) | The cache routine at `0x1fc582e8` reads store addresses `0x700` to `0x70f` (loop bounds `0x700` and `0x710` at `0x1fc58304` and `0x1fc58308`) and copies each byte into a cache whether or not the transfer worked, so a failed read leaves stack contents there. The PROM requires `0x37` in byte `0x700` (see the correction below the table). The text `Bad magic number in NVRAM` is at `0x1fc6c540`. What the other fourteen bytes mean to the PROM is **unknown**. | The inventory log in `0x000` to `0x6ff` is written by the PROM and never read back (carried). |
| Node flash, 1 MiB | The payload at offset 0 and a configuration block at `+0x60` whose text `ip27conf` sits at `0x1fc00068` (flash offset `0x68`). The PROM reads the word at physical `0x10000090` (flash offset `0x90`) and branches on it being nonzero; that this is the block's machine-type word through the Hub boot window is inferred. Whether the PROM checks the payload sum or the block magic when booting from this flash is **unknown** for 6.156 (carried; the text `PROM checksum is incorrect` exists but its caller was not read). The IRIX 6.5.7 IP27 PROM source (software expectation; an earlier build than 6.156) lays the block out as follows: clock time constant (`+0x60`), R10000 mode (`+0x64`), magic `ip27conf` (`+0x68`), CPU, hub and RTC frequencies (`+0x70`, `+0x78`, `+0x80`), ECC enable (`+0x88`), flash-PROM cycle count (`+0x8c`), machine type (`+0x90`: 0 for SN0, 1 for SN00), checksum adjustment (`+0x94`), flash write count (`+0x98`), flash write enable (`+0x9c`, 0 read as 1), PROM version and revision (`+0xa0`, `+0xa4`) and configuration type (`+0xa8`, bit 0 for the 12-processor, 4-I/O configuration). That makes the word at `+0x90` the machine-type field (established in the source, inferred for 6.156). Start-up copies the PROM text to RAM and requires its byte sum to be 0 modulo 256, else prints "PROM checksum is incorrect"; the checksum adjustment word is what makes it so. | The environment log (the last two 64 KiB sectors): if neither sector header holds the log magic, the PROM writes one; an erased log therefore needs working flash program and erase (carried, routine `0x1fc0ab68`). What it does when the program fails is unknown. |
| Clock NVRAM (M48T35-class, 32 KiB) | Nothing: a blank part is accepted. | The PROM reinitialises its environment and inventory on the first pass and expects the contents to persist across a reset, or the same repair repeats (carried). |
| One-wire records (Bridge system-board record, IOC3 Ethernet NIC) | A readable 64-byte record, or a failure the PROM formats into the inventory string (`NIC:Not present on interface`, `CRC failure reading interface` and similar, strings near `0x1fc72420`; carried); that each failure path is non-fatal for a serial boot was not followed to the end: **unknown**. | None. |
| Hub one-wire (PIMM record) | Nothing for the boot. With no usable `Serial:` field the PROM prints `using BaseIO nic` (string at `0x1fc5f298`) and substitutes the base I/O board's identity (carried). The IRIX 6.5.7 source agrees (software expectation): a failed read, an all-zero or all-one value, with no environment override, falls back to the base I/O board's value, and with no base I/O either prints "no BaseIO, using random value" and builds one from the slot number and the real-time clock. A Bridge record with no network-interface data is taken as a base I/O board; an unrecognised part prints a "weird" I/O board message unless an environment variable disables the check. | The substitution itself. |

**Correction to the controller-store row.** The value the PROM requires in controller-store byte `0x700` is `0x37`
(**established**, read in the 6.156 payload). Three sites compare against the immediate `0x37`: the cache-fill routine
`0x1fc3a748` loads the cached byte (`lbu` from the cache at global-pointer offset `0x7098`), sets `0x37` in `$a2` and
branches away unless the two are equal (the neighbouring `slti` instructions at `0x1fc3a740` and `0x1fc3a750` are the
bounds `0x700` and `0x710` of the loop, not the compare); `0x1fc3d16c` loads the same cached byte and
compares it with `0x37`; and `0x1fc3d2cc` reads store byte `0x700` directly (through the reader at `0x1fc3d138`),
`xori`s it with `0x37` and returns `-0x7c` (-124) when it differs, `0` when it matches. The pairing of that -124
return with the text "Bad magic number in NVRAM" (`0x1fc6c540`) is **inferred** (the text and the return value are
both in the same module, the table lookup was not followed). So a store whose byte `0x700` is not `0x37` returns the
bad-magic error and a controller store that does not answer leaves stack contents in the cache, which would fail the test
at the first two sites too (inferred) (the cache fill copies the byte whether or not the transfer succeeded, `0x1fc58388`).
The controller-store loop reads store addresses `0x700` to `0x70f` one byte per transaction, each as I2C address
`0x50 + (store address >> 8)` with word address `store address & 0xff`, so the reads are `0x57` word addresses 0 to 15.

**Clock NVRAM first pass.** On a blank 32 KiB part the PROM prints "NVRAM checksum is incorrect: reinitializing.", writes
its default environment and updates the cell at `0x4bc`; a second pass accepts the contents. The first pass also prints
"WARNING: hardware inventory is invalid. Reinitializing... Writing 2 records" and the second does not (**observed** in model
boot logs of 2026-10-09 and 2026-10-31, i.e. PROM behaviour under a model). The image must persist across reset and warm
restart within a run or the warning and rewrite repeat. Cells the freshly initialised image carries nonzero are `0x3883`
(the year-base cell, 1), `0x4bc` (109) and the bytes `0x7ff9` to `0x7fff` (clock registers); what they mean to the PROM is
not stated by the datasheet.

**One-wire failure texts, and the PIMM identity path.** The payload carries the PROM's own failure strings that it formats
into the inventory line: `NIC:Not present on interface;Laser:unreadable;`, `NIC:Failure reading interface;Laser:unreadable;`,
`NIC:CRC failure reading interface;Laser:unreadable;`, `NIC:Mfg part with redirection loop;Laser:unreadable` and
`NIC: page A data not available`, strings at `0x1fc72420` to `0x1fc72788` (the range starts at the match-ROM message "nic_match_rom:
couldn't see presence pulse during match rom command" and ends at "NIC:Can't access part;Laser:unreadable;", verified),
plus the MAC read messages "No presence pulse from NIC" and "Failed to find readable MAC NIC" (read as text only; the code
paths were not followed, so that each is non-fatal for a serial boot is **unknown**; a run with each record absent
settles it). The Ethernet address the machine presents must be in SGI's `08:00:69` block (**inferred**, resting on the
project's rule for synthetic identities and not on a located PROM read: immediate compares against `0x69` were searched and
the ones found, `0x1fc2f2cc`, `0x1fc3d660` and `0x1fc42c94`, are unrelated). The PIMM (Hub) identity path: the routine
at `0x1fc562cc` (called from code the node bring-up routine reaches, branch at `0x1fc5a014`) reads the Hub's manufacturing
string, looks for the `Serial:` field and converts the text after it with the base-16 number parser `0x1fc57afc` (delay slot
sets `0x10`); a failed read, a result of 0 or a result of all ones takes the branch that prints `using BaseIO nic`
(`0x1fc5f298`, verified) and substitutes the base I/O identity (**established** for the branch structure, datasheet-cited
for the addresses). Which of the three cases a model boot takes when a PIMM record is attached is **unknown**; tracing the
return value and the string seen by `0x1fc562cc` settles it.

**Unknown, with what would settle each.** A boot with the controller absent, and one with each one-wire record absent, run against this image on a model, settle the "tolerated" readings above; the real controller's reply forms for each command need a published module-controller description or a capture of its console side; whether the flash block's checksum is verified needs the PROM's copy-to-memory step read.

## Flash configuration block: stock words and what an Origin 200 image changes

**Established** (byte comparison of the stock 6.156 payload and a flash image for an Origin 200; the payload is
908,752 bytes, `0xdddd0`, and its byte sum is 0 modulo 256). Offsets from the block base `0x60`, big-endian, field names
as in the IRIX layout in the Node flash row above:

| Offset | Field | Stock 6.156 payload | Origin 200 image |
|---|---|---|---|
| `+0x00` | time constant | `0xb` | `0xb` |
| `+0x04` | processor mode word | `0x1211a785` | same |
| `+0x08` | magic `ip27conf` | present | present |
| `+0x10` | processor clock, Hz | 180,000,000 | same |
| `+0x18` | Hub clock, Hz | 90,000,000 | same |
| `+0x20` | real-time clock, Hz | 1,250,000 | same |
| `+0x28` | error correction | 1 | 1 |
| `+0x2c` | flash read cycles | 8 | 15 |
| `+0x30` | machine type | 0 | 1 |
| `+0x34` | checksum adjustment | 0 | `0xf5` |
| `+0x38` | flash program count | 0 | 0 |
| `+0x3c` | flash write cycles | 1 | 4 |
| `+0x40`, `+0x44` | PROM version, revision | 6, 156 | same |
| `+0x48` | configuration flags | 0 | 0 |

An Origin 200 flash therefore differs from the stock payload in exactly four words, at flash offsets `0x8c`, `0x90`,
`0x94` and `0x9c` (read-cycles 15, machine type 1, adjustment, write-cycles 4), which are the IRIX SN00 build values
(machine type 1, cycle 15, write 4; the stock words are the SN0 values 0, 8, 1). The adjustment word is chosen so the
block's byte sum is unchanged modulo 256: the three words add 7 + 1 + 3 = 11, and `0xf5` = 256 - 11. The whole payload's
byte sum stays 0. A different processor module changes the mode word, processor clock and the cycle counts the same
way. What reads them: the cycle counts are read by the "raise PROM access speed" step (progress codes `0x0e` and `0x0f`;
**inferred**); the machine-type word is read by the PROM as the word at physical `0x10000090` (a branch on nonzero,
**established** for the read, **inferred** that this is flash offset `0x90` through the Hub boot window; LED register
placement, slot decoding and display lines depend on it) and the IRIX kernel tests for exactly 1. The value 1 for an
Origin 200 is derived from Origin 200 flash images and matches IRIX's SN00 machine type. The `ip27conf` text occurs a
second time at payload offset `0xdd7f0` (verified: addresses `0x1fc00068` and `0x1fcdd7f0`); no compare of that constant
appears in the CPU PROM listing (the `lui`/`ori` forms were searched), so the magic's reader is **unknown**. Whether the
PROM verifies the payload byte sum or the block magic when booting from flash is **unknown** for 6.156 (the "PROM checksum
is incorrect" texts exist in the embedded checking code; the step to read is "Copying PROM code to memory").

**Environment log.** The log initialisation routine `0x1fc0ab68` reads both log sector headers (magic `0x504c4f47` at header
offset `0x10`); if either holds it, it continues from that one; if neither does it builds a header (magic, format 1,
sequence one higher than the last it saw) and programs the sector through the Hub flash controller, so an erased log is
acceptable only if flash program and erase work. The text "Could not flash sectors" is at `0x1fc6fc21`; what the PROM does
when programming fails was not read (**unknown**). The log holds PROM variables that later stages read and must persist
across resets within a run (inferred; the cost of a log rebuilt on every boot to later stages is not read). A freshly
initialised sector 14 has the header words at offsets `0x10` (magic), `0x14` (format 1) and `0x18` (sequence 1) and every other
byte `0xff`.

## Sources

- SGI IP27 PROM 6.156, the routines and strings named above.
