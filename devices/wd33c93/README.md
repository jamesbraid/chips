# WD33C93 / WD33C93A SCSI controller on the Indigo

The SCSI controller of the Indigo, both the R3000 board (IP12) and the R4000 board (IP20), is a Western Digital WD33C93-family
part behind the HPC1. The CPU does not map it directly: it sees an address port and a data port in the HPC1 window, and the
HPC1's SCSI DMA channel moves bulk data through the same chip without CPU help. This page covers the chip's register file as
the IRIX R4000 Indigo driver and the 4.0.5D PROM drive it, the reset and detection sequences, the command and status codes
they use, and how the interrupt and the DMA channel meet the chip. The register layout, grades and `ro` masks are in
[`registers.toml`](registers.toml); the generated reference is `registers.md`. The HPC1 side (DMA channel registers,
descriptors, byte order) belongs to the [HPC1 page](../hpc1/README.md); this page only records what the SCSI
driver does to that channel.

Also searched as: WD33C93, WD33C93A, WD33C93B, WD93, `wd93` driver, Indigo SCSI, IP12 and IP20 SCSI, `sc0`, Western Digital SCSI bus interface controller.

Labels follow [AGENTS.md](../../AGENTS.md): **established** is stated by the data sheet, **software expectation** is read from a
shipped object, the PROM or a public driver, **inferred** is reasoned, **unknown** is unsettled. Nothing was measured on a board. Reset values come from the data sheet,
so they hold for the part, not for any board measurement.

## Sources

- **Western Digital, WD33C93A Data Sheet and Application Notes, November 1990** (held in the Library): the register map
  (section 6.1), register descriptions (6.2), reset conditions (6.3), command list (7.1), advanced features (7.3), status codes
  (6.2.19), the Select-and-Transfer command phase table, and application notes E018-A (the 20 MHz clock change), E062-B (differences between the 33C93, the 33C93A
  and the 33C93B) and E043-A. Citations below name the section.
- **IRIX 6.5 IP20 boot objects**: `wd93.o` (the driver; function names are its own symbols, addresses are `.text` offsets in the
  object as linked for relocation) and `kernel.o` (`wd93_init`, `wd93_resetbus`, `wd93_go`, `wd93dma_flush`, `wd93_int_present`
  and the `scuzzy` table).
- **PROM 070-8116-004**, SGI Version 4.0.5D Rev A, sha256 `e6e1f1ed...ba97f82f`; addresses in the `0xbfc00000` window. The
  4.0.5G Rev B image (070-8116-005, sha256 `ae35c097...d939bd`) was compared against it in the review (see the review section); the SCSI routines are the same
  except for data addresses and the SCSI DMA descriptor stride. Addresses below are 4.0.5D unless marked.
- **NetBSD** `sys/dev/ic/wd33c93.c`, `wd33c93reg.h`, `sys/arch/sgimips/hpc/wdsc.c` and `hpcreg.h` (public drivers, used for
  names, the HPC1 offsets and the revision probe). A public NetBSD boot capture of an R3000 Indigo (IP12) reports "WD33C93A SCSI,
  rev=0" and a 200 ns synchronous period at offset 12 for a disk; nothing equivalent was seen for the R4000 board.
- Notes from other projects were not used for any fact.

## Where it sits and how the CPU reaches it (software expectation)

Both ports are single bytes in the HPC1 window (physical `0x1fb80000`), on a 4-byte stride, in the second least significant byte
lane of the big-endian word. A big-endian CPU addresses them as:

| Port | Offset in the HPC1 window | Physical address | Read | Write |
|---|---|---|---|---|
| address / auxiliary status | `+0x122` | `0x1fb80122` | auxiliary status register | address register |
| data | `+0x126` | `0x1fb80126` | selected register | selected register |

Sources: the `scuzzy` table in `kernel.o` (first two words of entry 0 are the kernel addresses `0xbfb80122` and `0xbfb80126`) and the
same two words in the PROM's own table at `0xbfc52f80`, which the PROM copies into each controller structure (`0xbfc12f88` to `0xbfc12fb4`) at offsets `0x150`
and `0x154` (kernel: `0x188` and `0x18c`); NetBSD maps the same bytes as the HPC1 device register block `0x11f` plus 3 and
plus 4 + 3. NetBSD's controller probe reads the 32-bit word at the address port and takes bits 15:8 on an HPC1 (bits 7:0 on an
HPC3), which fixes the lane. Every shipped access seen is a byte access (`lbu` and `sb` through the two pointers in `wd93.o` and
the PROM); no halfword or word access to either port was seen. The HPC1 endian register at `+0xc0` is the HPC1 page's concern;
the lane above is the one a big-endian CPU uses and the one the PROM and IRIX use.

The two ports and the lane of the INT2 registers differ (INT2 registers sit in the least significant lane, `+3`), so a model must
not give the HPC1 window one common byte lane.

## Indirect register access (established)

The chip has 28 internal registers behind two external ports (data sheet 6.1 and 6.2.2). Software writes a register index to the
address port, then reads or writes the data port. Rules a model must follow:

- **The index auto-increments** after each data-port access, except that it stays put when the selected register is the data
  register (`0x19`), the command register (`0x18`) or the auxiliary status register. The data sheet states this; IRIX and the PROM
  depend on it in the following places: `handle_intr` (`0x3c70`) selects the target LUN register and reads the data port twice to get
  the LUN and the command phase; it then selects the source ID register and reads twice to get the source ID and the SCSI
  status; `wd93_dma` (`0x51f0`) writes the 24-bit transfer count with one index write and three data writes; `startwd93` (`0x2e90`) loads
  up to 12 CDB bytes the same way; the reset tail writes source ID (`0x16`), then control (`0x01`) and timeout (`0x02`) with one
  more index write between them.
- **A read of the address port returns the auxiliary status register** (data sheet 6.2.1), which may be read at any time. IRIX
  and the PROM poll it for bit 4 (command in progress) clear before every command write and for bit 7 (interrupt) set to wait
  for a command to finish.
- Reading an undefined register returns all ones (data sheet 6.1 note 2); the Indigo software never relies on it.
- Registers `0x01` to `0x16` and the command register are cleared by the Reset command (data sheet 6.3.2). The own ID register is not: the command samples it
  and leaves it as written. A hardware reset (the chip's master-reset
  pin, 6.3.1) clears the own ID register, the ES, ER and DSP bits of the source ID register and the SCSI status register, sets INT,
  clears LCI, PE, DBR, BSY and CIP, and leaves registers `0x01` to `0x15`, source ID bits 3:0 and the command register unaffected;
  application note E062-B item 23 says the original 33C93 cleared all registers on a hard reset. The own ID register is only sampled
  at a Reset command.
- A qtest can discriminate: a write of index `0x03` followed by three data writes puts the bytes in `cdb[0..2]`; a read of the
  data port after selecting `0x19` twice reads the same register twice (no increment).

## Register summary

Offsets are internal indexes. The toml file has the fields, grades and `from` for each; this list is the one-line role and what a
qtest can check.

| Index | Name | Role | qtest hook |
|---|---|---|---|
| port | `aux_status` | INT, LCI, BSY, CIP, PE, DBR | reset reads `0x80`; INT clears on a status read |
| `0x00` | `own_id` | bits 2:0 bus ID, bit 3 EAF, bit 4 EHP, bit 5 EIH (A rev E/F) or RAF (B), bits 7:6 clock select | all eight bits read back; hard reset clears it |
| `0x01` | `control` | DMA mode, IDI, EDI, HHP, HA, HSP | cleared by Reset command; IRIX writes `0x2d` or `0x8d` |
| `0x02` | `timeout` | selection timeout; 0 disables it | select to an absent target ends with `0x42` only when non-zero |
| `0x03`-`0x0e` | `cdb[12]` | CDB bytes for Select-and-Transfer | auto-increment |
| `0x0f` | `target_lun` | LUN out, target status in | holds the status byte after status `0x16` |
| `0x10` | `command_phase` | progress of Select-and-Transfer | `0x00` after a missed selection |
| `0x11` | `sync_transfer` | offset and period | IRIX loads a per-target value before each command |
| `0x12`-`0x14` | `transfer_count[3]` | MSB first | auto-increment; bytes not transferred after an abort |
| `0x15` | `dest_id` | target to select, data direction | written at each command start |
| `0x16` | `source_id` | reselection enable, who selected | cleared by either reset; the drivers then write `0x80` when disconnect is allowed |
| `0x17` | `scsi_status` | interrupt cause | read clears INT; the chip holds it until read |
| `0x18` | `command` | bits 6:0 command code, bit 7 SBT (single byte transfer) | write with INT set sets LCI and is ignored |
| `0x19` | `data` | FIFO port | polled for DBR in programmed phases |
| `0x1a` | `queue_tag` | WD33C93B only | write sticks only on a B |

Own ID bit 5 is unused on the original A part, EIH (enable immediate halt) on A revisions E and F, and RAF on the B; bits 7:6 select the clock divisor, 2 meaning divide by four: the data sheet's table (6.2.3) lists 16 MHz for it, and application note E018-A raised the guaranteed maximum input clock to 20 MHz, so 16 to 20 MHz. The data sheet's soft-reset note says EAF is bit 4, which disagrees with its own register figure and every other mention. IRIX and the PROM write `0xa8`: clock select 2, bit 5 and EAF.
The command register's SBT bit makes an information-transfer command move exactly one byte whatever the transfer count says, and the chip leaves the counter alone (data sheet 6.2.20); `0xa0` is Transfer Info with SBT.

Reset values: registers `0x01` to `0x16` read zero after a Reset command (own ID keeps what the driver wrote; index `0x03` is an exception, see the revision paragraph below), `0x17` reads `0x00` or `0x01` (see below), the command
register reads zero, and the auxiliary status register reads `0x80` after a hardware reset (data sheet 6.3.1 and 6.3.2). These are
**established for the part**. After a power-on hard reset the registers `0x01` to `0x15` are unaffected, so their power-on value is
unknown; the PROM never depends on one because it issues a Reset command before using any of them.

## Controller presence test (software expectation)

Both the PROM (`0xbfc1307c`, loop at `0xbfc13084`) and `wd93_earlyinit` (`0x10e8`) confirm the chip is present before touching it otherwise: for
`n` = 0 to 7, write index `0x00`, write `n` to the data port, write index `0x00` again, read the data port, and require it to
equal `n`. Any mismatch means no controller. IRIX then prints "wd93: controller %d not present at addr %x" (only when its
`showconfig` flag is set) and the PROM prints "sc%d: controller not present at addr %x". The values only exercise the ID field,
bits 2:0, so a model that stores all eight bits or masks to the defined bits passes. The test runs with the chip in whatever
state it powered up in: the address port write alone selects own ID.

## Reset sequence and the reset-complete status (software expectation)

IRIX `wd93reset` (`0x2a74`) and the PROM's reset routine (`0xbfc147e4`) are the same sequence. In order:

1. Poll the auxiliary status register until CIP (bit 4) is clear.
2. **First call only:** select index `0x11` and read the sync-transfer register. IRIX discards the byte. The PROM saves it and the
   destination-ID register into its RAM if the sync value was non-zero (`0xbfc14850` to `0xbfc14898`); that keeps a boot
   device's negotiated setting across the reset (inferred from the code; no string says it).
3. Write own ID (index `0x00`): clock select 2 in bits 7:6, plus bits `0x28` (EAF and bit 5) when the caller wants advanced
   features, ORed with the host SCSI ID (environment variable `scsihostid`, 0 to 7; IRIX defaults to 0). The value is `0xa8 | id`, or `0x80 | id`
   when the caller asks for a plain reset. EAF is what makes the Reset command return status `0x01` instead of `0x00`.
4. If the auxiliary status register shows INT, select index `0x17` and read it (clears the pending interrupt).
5. Write index `0x18` and the Reset command code (0).
6. Wait for INT (IRIX `wait_scintr` at `0x5070`, PROM `0xbfc168cc`, called with a count of 1000). Phase one: while auxiliary status bit 4 (CIP) is set, delay 1 microsecond and count, up to 1000.
   Phase two: the count is not reset, and the limit becomes 1000 / 8 = 125. While the count is below 125, read auxiliary status bit 7 (INT); if it is set, select `0x17`, read the status and return it; otherwise delay 8
   microseconds, count and read again. So INT must be visible within at most 125 reads of the auxiliary status register after the command write, fewer by one for each microsecond CIP stayed set, and about 1 ms of
   guest time. If it does not appear, select `0x17`, read the status anyway and return it with bit `0x1000` set. One more path: if bit 6 (LCI) and bit 7 are both set when phase two starts, the routine selects `0x18`, reads the command register back, selects `0x17` and discards the status, then selects `0x18` and rewrites the saved command, and restarts the wait with the count at zero.
7. **Error message.** If the returned value has `0x1000` set, i.e. INT never rose within the 1 ms window, print
   "sc%d controller didn't reset correctly" (PROM, string at `0xbfc4d6d0`, loaded at `0xbfc14940`, printed through the call at `0xbfc1494c` with the controller number as the argument) or "wd93 controller %d
   didn't reset correctly" (IRIX, string at `.rodata+0x180`, printed at `0x2b58`). It is the only condition that prints it. The
   status value is not compared against anything before the message; the message does not mean a wrong status.
8. Compare the status (with the `0x1000` flag removed) with **`0x01`**. If equal, the chip has advanced features: it is a
   WD33C93A or B. The driver picks Control `0x2d` (burst DMA; `0x8d` if its burst flag is clear), reads index `0x03` and stores
   the byte. A byte below 11 records chip type 4, otherwise 8; both types turn on the advanced CDB-size mode. Anything other than
   `0x01` (including `0x00`, and a timeout) is treated as a plain WD33C93: Control `0x8d`, chip type 2, no advanced
   features afterwards.
9. Write source ID (index `0x16`) with `0x80` if disconnects are allowed for the controller, otherwise `0`. Select index `0x01` and
   write Control; IRIX then writes the timeout register (`0x40`; `0x20` if its clock-select byte is zero) as the next data write,
   using the auto-increment. The PROM writes timeout through a helper at `0xbfc126fc`, which writes `0x40`, or `0x08` when
   its flag argument is nonzero (the reset routine passes zero).

What a model must do: after the guest writes command 0, show INT (auxiliary status bit 7) on the very next read of that register or within the 125-read budget above, without holding CIP set for more than a few microseconds; the first
status read then returns `0x01` when own ID bit 3 was set at the time of the command, `0x00` when it was clear, and drops INT. The own ID register must still read what was written. If the model has no INT by the 125th read the
guest prints the message, reads status `0x00` and demotes the chip to plain mode. A model that never raised INT would send both programs to
the error message; one that returned another status would silently demote the chip to plain mode. A qtest can discriminate:
own ID `0xa8`, command 0, INT set, status 1; own ID `0x80`, command 0, status 0.

Selection timeout unit (established, data sheet 6.2.5): register value = period in ms times the input clock in MHz (at the CLK pin, no divisor) divided by 80, rounded up. `0x40` is 256 ms at 20 MHz and 320 ms at 16 MHz. Zero disables the timeout.

Index `0x03` after the Reset: IRIX stores this byte as the chip's revision (`wd93reset`, IP12 5.3 `wd93.o 0x2a0c`, `sb` to the info structure at `+4`; the IP12 5.3 `wd93hinv`, `0xbc0`, passes it to the inventory as the unit field, which the shipped header documents as the microcode revision for A and B parts) and `hinv` prints it. Published `hinv` captures show what the parts return with the driver's own ID `0xa8` (RAF set): a WD33C93A prints `revision 9` and a WD33C93B `revision C` or `D` (see below), so the A part does **not** read zero here: the data sheet's "registers cleared by reset" does not cover index `0x03` (**observed** with own ID `0xa8`; that bit 5 is what makes the byte non-zero is **inferred**, since the data sheet calls bit 5 unused on the A and is silent on index `0x03`; **inferred** that the bytes are 9, 12 and 13, the `%X` format `hinv` prints the field with is in `sbin/hinv` but its call site was not traced). The type threshold agrees: below 11 is type 4 (A), 11 and above type 8 (B). NetBSD's `rev=0` on an R3000 Indigo is then a read without RAF (inferred from its own comment).

## Chip revision detection (software expectation for the sequence; revision values inferred)

| Probe | WD33C93 | WD33C93A | WD33C93B |
|---|---|---|---|
| Reset status | `0x00` | `0x00` with EAF clear, `0x01` with EAF set | same as the A |
| Index `0x03` after Reset with own ID bit 5 set | zero | 9 (observed in `hinv`) | 12 (rev C) or 13 (rev D) (observed as `C`, `D`; IRIX test: 11 or more) |
| Queue tag register (`0x1a`) write/read-back (NetBSD only) | n/a | does not stick | sticks |
| Status `0x01` after Reset | not reachable | yes | yes |

IRIX and the PROM test only the first two rows. They do not use the queue-tag test, the B's fast SCSI bit or its tag
messages. A model should answer as the variant it is configured for (status `0x01`; index `0x03` after a Reset with own ID bit 5 set reads 9 for the A, 12 or 13 for the B; no queue tag register on an A). **Which part boards carry (counted from published Usenet `hinv` snippets on 2026-11-27; the snippets are not kept in this repository, so the counts are second-hand and graded inferred):** R3000 Indigos report A revision 9 (39 of 97 snippets that print a variant) or B revision C or D (58); R4000 Indigos report B in 95 of 95: revision C 69, D 26, never A. The pairing with the audio revision and the board revision is on the [IP12 platform page](../../platforms/ip12/README.md#parts-that-vary-between-boards-settled-as-far-as-software-shows). Whether an R4000 board could carry an A is open; the field-service parts list names only B-class parts for the R4000 board (inferred, [board revisions](../../platforms/ip12/board-revisions.md)). The 4.0.5D PROM
and IRIX run on both an A and a plain part, and the IRIX driver chooses its CDB-size mode from status `0x01` alone (`startwd93`
writes the CDB length into own ID only when the chip type has bit 2 or 3 set).

## Commands the IRIX driver and the PROM issue

All commands are written to index `0x18`. Software expectation unless noted; the others in the data sheet's list were never seen issued.

| Code | Command | Where |
|---|---|---|
| `0x00` | Reset | both, reset sequence |
| `0x04` | Disconnect | IRIX `handle_intr` after status `0x41` (`0x40b4`) |
| `0x06` | Select with ATN | IRIX `do_select` (`0x4fc4`), PROM `0xbfc167e4`; device probe: expects status `0x11`, then `0x8e` |
| `0x08` | Select with ATN and Transfer | IRIX `setdest` (`0x2df4`), `wd93_transfer` (`0x2d8c`); PROM `0xbfc14c58` and `0xbfc14cdc` |
| `0x20`, `0xa0` | Transfer Info, optionally single byte | IRIX `ack_msgin`, `do_trinfo`, PROM `0xbfc164e0` |
| `0x03` | Negate ACK | IRIX, through the last-command-ignored retry routine: `wd93abort` `0x2130`, `0x2214`, `ack_msgin` `0x241c`, `do_trinfo` `0x2750`, `do_inquiry` `0x2890` (call-site argument in the delay slot, software expectation) |
| `0x02` | Assert ATN | IRIX `handle_extmsgin` `0x4664` (software expectation) |
| `0x01` | Abort | IRIX `ack_msgin` `0x23cc` and `do_trinfo` `0x2668` (software expectation), not a timeout path; the data sheet requires the host to keep servicing the data register until the interrupt after an Abort, which `ack_msgin` does |

The PROM and IRIX always use the combination command; the initiator-only driver never uses the target-mode commands, Translate
Address, Reselect, or Select without ATN. A model needs the commands above to boot; the rest can be errors (status `0x40`) until a guest needs them.

**Last-command-ignored.** The data sheet says the chip needs about 7 microseconds between a read of the SCSI status register
and a write of a command. IRIX's `wd93cmd_lci` (`0x53b8`) writes the command, waits for CIP, tests LCI, and on a set LCI with INT
pending reads the status register and writes the command again; `wait_scintr` has the same recovery. A model that sets LCI when a
command is written while INT is set will exercise it; one that does not will never take the path (harmless).

## Select-and-Transfer in the driver, step by step

For a normal command `startwd93` (`0x2e90`) does, in order: transfer count to zero (index `0x12`, three zero writes) for no data, or
`wd93_dma` loads the count; sync transfer register (the per-target value, initially `0x20`); own ID with the CDB length
when the chip has advanced features; CDB bytes into index `0x03` onward; command phase `0x00`; the HPC1 DMA channel is programmed
and started when there is data (see below); then `setdest` writes the destination ID (target, with bit 6 for data in), the target
LUN register, and finally command `0x08`.

The interrupt handler `handle_intr` (`0x3c70`) then waits for CIP and BSY clear, reads LUN, command phase, source ID and status
(by auto-increment as above) and acts on the status. The values it compares are in the toml `STATUS_` constants; the main ones
are `0x16` (complete; the target status is in the LUN register), `0x21` (save data pointers, resume with command phase `0x41`),
`0x85` (disconnect), `0x81`/`0x80` (reselect), `0x41` (unexpected disconnect), `0x42` (select timeout), `0x43`/`0x44` (parity),
`0x47` (bad status), `0x48` to `0x4f` (unexpected phase) and `0x8f`/`0x8e` (REQ for message in or out). A status of `0x00` after a
command is treated as a spurious controller reset and sends the driver through `handle_reset`.

Status codes (established by the data sheet, 6.2.19; the names are the driver header's). The high nibble is the group and the low three bits of the `0x18`, `0x48`
and `0x8x` families are the requested bus phase (bit 2 message, bit 1 command or data, bit 0 input; 0 data out, 1 data in, 2 command, 3 status, 6 message out, 7 message in):

| Status | Meaning |
|---|---|
| `0x00`, `0x01` | Reset done, without or with advanced features |
| `0x11` | Select done, now an initiator |
| `0x16` | Select-and-Transfer done; target status in the LUN register |
| `0x18` to `0x1f` | Transfer Info (not message-in) done; the low bits name the next phase |
| `0x20` | Transfer Info for a message-in byte paused with ACK held |
| `0x21` | Save-data-pointers message arrived during Select-and-Transfer |
| `0x27` | Reselected during Select-and-Transfer by the wrong ID or LUN (advanced mode only) |
| `0x40` | Invalid command |
| `0x41` | Unexpected disconnect |
| `0x42` | Selection timed out |
| `0x43`, `0x44` | Parity error, ATN not asserted, asserted |
| `0x47` | Bad status byte (parity) during Select-and-Transfer |
| `0x48` to `0x4f` | Unexpected phase requested (`0x4a` command, `0x4b` status, `0x4e` message out, `0x4f` message in) |
| `0x80`, `0x81` | Reselected; `0x81` is advanced mode, with the source ID and Identify byte readable |
| `0x85` | Disconnect occurred |
| `0x88` to `0x8f` | REQ with a new phase (`0x8e` message out, `0x8f` message in) |

The driver's command phase register values (index `0x10`) are `0x00` no selection, `0x10` selected, `0x20` Identify sent, `0x30` to `0x3c` command bytes going out, `0x41` save data pointers, `0x42` disconnect message received,
`0x43` target disconnected, `0x44` reselected, `0x45` Identify received, `0x46` data done, `0x50` status received and `0x60` command complete (software expectation, driver header).

## Interrupt path

IRIX registers `wd93intr` as the handler for INT2 local 0 bit 2, vector 2 (`wd93_init` in `kernel.o`; see
[platforms/ip20/interrupts.md](../../platforms/ip20/interrupts.md) and [devices/int2](../int2/README.md)). The handler reads the
auxiliary status register and calls `handle_intr` only if bit 7 is set. It acknowledges by reading the SCSI status register, which drops INT
and so the INTRQ line. No shipped code writes an INT2 register to acknowledge the SCSI interrupt (software expectation, from the INT2 page); the
level therefore follows the chip's INT bit (inferred; the HPC1's part in gating or latching the line is HPC1-page material and
unread). HPC1's SCSI DMA channel raises no separate interrupt for IRIX: wd93.o registers only vector 2. DMA completion shows up as the
chip's own status (`0x16`, a transfer count of zero, or a phase change).

The PROM does not use interrupts for SCSI; it polls bit 7 of the auxiliary status register.

## The HPC1 SCSI DMA channel (what the SCSI driver does to it)

Offsets are from the HPC1 window; names are NetBSD's `hpcreg.h`. The kernel's `scuzzy` table holds the channel register addresses in
this order: address port, data port, then `+0x94` (control), `+0x88` (byte count and flags), `+0x8c` (current buffer pointer),
`+0x90` (next descriptor pointer), `+0x98` (DMA config), `+0x9c` (device FIFO pointer). The PROM table at `0xbfc52f80` has the same
entries.

- **Start** (`wd93_go`, `kernel.o 0x4550`): write the physical address of the first descriptor to `+0x90`, then write `0x90` (active
  and data in, device to memory) or `0x80` (active, data out) to `+0x94`. `wd93_dma` loads the chip's transfer count first, so
  the chip is armed before the channel runs; the chip itself starts the data phase after the Select-and-Transfer command.
  Control bits per NetBSD: `0x01` reset (channel and external controller), `0x02` flush, `0x10` direction, `0x80` active.
- **Chip side:** Control register DMA mode field is 1 (burst demand-mode) when IRIX's burst flag is set and 4 (single-byte) otherwise.
  In burst mode the chip raises DRQ while its 12-byte FIFO has data or room, and the HPC1 answers with DACK and a read or write cycle on
  the data register. A model only needs the HPC1 channel to move bytes between memory and the data register at the rate the chip
  asks; the datasheet and the HPC1 page decide the handshake.
- **Stop and flush** (`wd93dma_flush`, `kernel.o 0x46e4`): for a read, set `+0x94` bit 1 and poll `+0x94` bit 7 until it clears
  (up to 512 reads), warn if it does not; the stop path writes zero to `+0x94`, and the driver then repairs its descriptor list
  from the residue (the transfer count read back from the chip). The PROM's version (`0xbfc2780c`) is the same loop and prints "SCSI DMA in progress bit never cleared"
  on failure.
- **Reset the chip and the bus** (`wd93_resetbus`, `kernel.o 0x4500`; PROM `0xbfc275d8`): write 1 to `+0x94`, wait 25 microseconds,
  write 0. NetBSD describes bit 0 as "reset DMA channel and external controller" and its controller probe, after the same pulse,
  reads the auxiliary status register and expects exactly `0x80`. So the pulse acts as the chip's master reset (own ID zero, status
  zero, INT set); whether it also drives SCSI RST on the bus is **inferred** from the driver name and the data sheet's suggestion
  to wire RST into the reset, and is not shown by any shipped read.
- The IRIX kernel and the 4.0.5G PROM index descriptors at a 16-byte stride; the 4.0.5D PROM indexes them at 12 bytes (`0xbfc27638`, `n * 12`, against `n << 4`
  in `kernel.o` `wd93_go` `0x4550` and 4.0.5G `0xbfc2d1a8`). Both write the entry address to the next-descriptor register, so the stride is a software
  choice and a model must follow each entry's own next-pointer word, not assume a size (inferred: the hardware's use of that word is the HPC1 page's). In the kernel the words at entry offsets `+0` and `+4` are the count (low 13 bits, flags above) and the
  buffer address, which `wd93dma_flush` edits to account for the residue. The HPC1 page owns the descriptor layout.

## What a model needs to boot the PROM and IRIX

- The two ports with the lane and auto-increment above, byte access only.
- Reset (command and hardware): status `0x01` with EAF, `0x00` without, INT within about 1 ms, registers cleared as listed.
- Select-with-ATN against a present and an absent target: `0x11` then `0x8e` for a present one; for an absent one, with the timeout
  register zero no interrupt (the PROM's probe times out after 250 ms and gives up), with a non-zero timeout status `0x42`.
  The PROM writes timeout `0x40` after its reset, so absent targets give `0x42` on a real part.
- Select-with-ATN-and-Transfer with phase tracking, the command phase register, the transfer count and the HPC1 DMA channel; status
  `0x16` with the status byte in the LUN register. The chip sends the Identify message `1r000ttt` itself (r is source ID bit 7, ttt the
  target LUN register) and then a 6, 10 or 12 byte CDB chosen from the command group in CDB byte 1 (groups 0, 1 and 5; for another
  group in advanced mode the own ID register's low four bits give the length, software expectation: IRIX writes it); the command phase
  steps `0x10`, `0x20`, `0x30` + n, `0x46` when the count reaches zero, `0x47` at the start of status, `0x50`, `0x60` (data sheet 7.6.1,
  printed p. 29; the group rule is established, the own ID length rule for other groups is the driver's use).
- Disconnect and reselect (`0x85`, `0x81`) so IRIX's overlapped I/O works; the PROM does not need them.
- LCI behaviour for a command written with INT set.

## Open questions

- **Whether an R4000 board can fit a WD33C93A, and which board revision fits which variant.** Settled in part (2026-11-27): published `hinv` captures show R4000 Indigos with a WD33C93B (revision C 69, D 26 of 95) and R3000 Indigos with either; the IRIX driver reads index `0x03` after a Reset with own ID `0xa8` as the revision and `hinv` prints it. Open: no capture records the board revision beside the chip, and no capture shows an A on an R4000 board. Route: a capture with `hinv` and the board id word, or a parts list.
- **The board's clock frequency.** IRIX and the PROM write clock select 2 (16 to 20 MHz) and a selection timeout of `0x40`, which
  is 256 ms at 20 MHz and 320 ms at 16 MHz. No shipped code names the crystal. The HP-1 schematic (held in the Library) wires the chip's CLK pin to a net named `CLK.20`, which suggests 20 MHz (inferred from the net name; the oscillator was not traced). Route: trace that net, or a timing measurement.
- **Exact revision bytes.** `hinv` prints 9, C and D; the driver stores one byte and the shipped header calls it the microcode revision. That the bytes are 9, 12 and 13 is inferred from the print format. Route: a debugger read of the info structure or a capture of the raw byte, or the WD33C93B data sheet, not held.
- **Whether the HPC1 SCSI control bit 0 pulse also asserts SCSI RST on the bus.** NetBSD says it resets "the channel and the external
  controller"; IRIX calls the routine `wd93_resetbus`. The effect on the chip (status zero, INT set) is read from NetBSD's
  probe only. The HPC1 page records the same as unknown. Route: the HPC1 specification, or a bus measurement.
- **How the HPC1 gates and latches the chip's interrupt request into INT2 local 0 bit 2.** The HPC1 page says only that the line reaches the interrupt controller as local source 2 and that the HPC1 raises none of its own for SCSI; any gating is unknown. Route: the HPC1 specification, or reading INT2 local 0 status with the chip's interrupt masked.
- **Byte access under little-endian CPU mode and with halfword or word accesses.** Every shipped access is a byte at the big-endian
  lane `+2`; the HPC1 page puts the ports in bits 15:8 of the words at `+0x120` and `+0x124`, with the `+0x121` and `+0x125` byte addresses under little-endian CPU mode (software expectation, from NetBSD's probe and the header). What the other bits of those words read, and halfword access, are unknown. Route: the HPC1 specification, or a read on a board.
- **Driver flag bytes.** The `scuzzy` table's byte at offset `0x20` (`0x60`) is ORed with the chip type into the driver's flags byte. Bit 5 (`0x20`) tells the driver the DMA map is kept across disconnects, so it advances the map after a partial transfer instead of reloading it; bit 6 (`0x40`) says the PROM understands synchronous SCSI, so on halt the driver turns synchronous mode off per target rather than resetting the chip (software expectation, driver header and source; neither changes anything the chip sees). The per-controller word beside it is still undecoded.

## Register map

The register file is the data sheet's (section 6.1): an auxiliary status port plus indexes `0x00` to `0x1a`, in "Register summary" above and in
[`registers.toml`](registers.toml). The CPU-side addresses are in "Where it sits and how the CPU reaches it".

## Reset values

"Register summary" gives them: the data sheet's reset conditions (sections 6.3.1 and 6.3.2) for the part, established, and the status after a Reset
command in "Reset sequence and the reset-complete status". The power-on value of registers `0x01` to `0x15` is unknown (see the paragraph
after the register summary).

## Interrupts

"Interrupt path": the chip's INT bit follows the status register, the IRIX handler on INT2 local 0 bit 2 acknowledges it by reading the status
register, the PROM polls (software expectation). How the HPC1 gates the line is under Open questions.

## DMA and descriptor formats

"The HPC1 SCSI DMA channel (what the SCSI driver does to it)": the channel registers, the descriptor stride and the start and flush sequences
(software expectation). The descriptor layout itself belongs to the HPC1 page.

## Byte order

The ports are single bytes in the second lane of the big-endian HPC1 word (see "Where it sits and how the CPU reaches it", software expectation).
The chip has no multi-byte fields except the 24-bit transfer count, written most significant byte first (the register summary and `registers.toml`).
Behaviour under little-endian CPU mode and with wider accesses is under Open questions.

## Error behaviour

The status codes the driver acts on are in "Select-and-Transfer in the driver, step by step": `0x42` selection timeout, `0x43` and `0x44`
parity, `0x47` bad status, `0x48` to `0x4f` unexpected phase and `0x00` spurious reset (software expectation, `handle_intr`). The chip's own
meaning of each code is the data sheet's status table (section 6.2.19, established), tabulated above.

## Timing and ordering

Index-before-data ordering, the roughly 7 microsecond gap between a status read and the next command write, and the reset-wait budget are in "Indirect
register access", "Commands the IRIX driver and the PROM issue" (Last-command-ignored) and "Reset sequence and the reset-complete status"
(established for the data sheet's gap; software expectation for the driver's bounds).

## Revision differences

"Chip revision detection": the plain WD33C93, the A and the B, told apart by the Reset status and index `0x03` (software expectation for the
probe; the differences between the parts are in the data sheet's application note E062-B, established).

## Errata and driver workarounds

The data sheet's application note E062-B lists the differences between the 33C93, 33C93A and 33C93B (cited in Sources). The driver-side
workarounds are the Last-command-ignored retry (`wd93cmd_lci` and `wait_scintr`) and the reset-complete timeout that demotes the chip to plain
mode, both under the sections above (software expectation).

## Software expectations

"What a model needs to boot the PROM and IRIX", with the commands in "Commands the IRIX driver and the PROM issue" and the step-by-step
Select-and-Transfer in "Select-and-Transfer in the driver, step by step".

## Board wiring

The chip sits behind the HPC1 on the Indigo (R3000 IP12 and R4000 IP20): the HPC1 window ports, the `scuzzy` table, INT2 local 0 bit 2 for the
interrupt and the HPC1 SCSI DMA channel for bulk data (see the sections above). The board's crystal frequency and the HPC1's interrupt gating
are under Open questions.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Reset sequence and the reset-complete status](#reset-sequence-and-the-reset-complete-status-software-expectation) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA and descriptor formats](#dma-and-descriptor-formats) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: a SCSI controller carries no pixel data |
| algorithms | Not applicable: the chip performs no computation the host depends on beyond the phase state machine the data sheet defines |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Evidence check: objects, PROMs and data sheet

Examined revision `05015b92`. Independent re-read against the shipped objects and sources: `wd93.o` and `kernel.o` of the 6.5 IP20 boot directory disassembled with relocations; the 4.0.5D and 4.0.5G PROMs freshly disassembled and compared with absolute addresses and data offsets masked; the data sheet text; the public IRIX header and NetBSD files. Nothing ran on a board or in an emulator.

Confirmed: the two ports at `+0x122` and `+0x126` (`scuzzy` words `0xbfb80122`, `0xbfb80126`, the same two words and six more in the PROM table at `0xbfc52f80`, copied to controller offsets `0x150` and `0x154`; NetBSD's probe takes bits 15:8 for an HPC1); the presence test (PROM entry `0xbfc1307c`, `wd93_earlyinit` `0x10e8`, indexes 0 to 7); the reset sequence in both PROM `0xbfc147e4` and `wd93reset` `0x2a74` (own ID `0xa8 | id` or `0x80 | id`, read of index `0x17` when INT is up, command 0, wait with count 1000, flag `0x1000`, status compared with 1, Control `0x2d` or `0x8d`, timeout `0x40` or `0x20`, source ID `0x80`); the failure message strings and call sites; index `0x03` read and the below-11 test giving chip type 4 or 8; commands `0x00`, `0x04`, `0x06`, `0x08`, `0x20`, `0xa0` and the 250 ms select wait (count `0x3d090` microseconds); statuses `0x11` and `0x8e` for the device probe; Control bit layout (`0x2d` is burst DMA, IDI, EDI, HSP; `0x8d` is single-byte DMA); timeout arithmetic (`0x40`, 256 ms at 20 MHz); the interrupt (`wd93_init` calls `setlclvector(2, wd93intr, 0)`, and the public header defines the SCSI bit as `0x04` of local I/O 0 with vector 2); reset values from the data sheet; the aux status value `0x80` after a hardware reset.

Wrong, fixed in the review commit: the Reset command clears registers `0x01` to `0x16`, not `0x00` (own ID is sampled and kept); the register file's own ID text claimed the presence test needs all eight bits, but it only writes 0 to 7; commands `0x01`, `0x02` and `0x03` were graded inferred although the value written to the command register is the retry routine's call argument, which is read directly (and Abort is issued by `ack_msgin` and `do_trinfo`, not on a timeout path); the PROM string-print site is the call at `0xbfc1494c`, the `0xbfc14940` instruction only loads the address; the reset wait's budget is shared between its two phases, which the page now states; the descriptor size is 16 bytes only in the kernel and 4.0.5G, 12 bytes in the 4.0.5D PROM.

4.0.5G (software expectation, by comparison): the reset routine (`0xbfc17564`, flag test at `0xbfc176a4`), the wait routine, the presence test, the select probe, the table copy and the DMA reset pulse (`0xbfc2d148`, a 25 microsecond pulse of the channel's control register) are instruction for instruction the 4.0.5D code. The measured differences are data addresses (the string is at `0xbfc51180`, the port table at `0xbfc59e20`) and the DMA descriptor stride (`n << 4` at `0xbfc2d1d4` against `n * 12` at `0xbfc27658` to `0xbfc2766c`), plus a different descriptor-list allocator (4.0.5D `0xbfc276a0`, 4.0.5G `0xbfc2d208`) and flush wrapper (4.0.5D `0xbfc27774`, 4.0.5G `0xbfc2d29c`). Those DMA differences belong to the HPC1 contract and were not decoded further. The other code in the SCSI region sits at a constant offset of `+0x2d80` from its 4.0.5D address.

What the model must produce to avoid "sc%d controller didn't reset correctly": after the guest writes command 0 to the command register, INT (auxiliary status bit 7) must be set on a read within the 125-read budget in step 6 above, counting one for each microsecond that CIP was seen set; the following status read must return `0x01` (own ID bit 3 set) or `0x00` and clear INT. The routine does not look at the status value before printing: the message means INT never rose. A model that raises INT synchronously in the command write satisfies both programs.

Grades unchanged but unverified here: the NetBSD capture of an R3000 Indigo ("WD33C93A, rev=0") was not re-read; whether the HPC1 control pulse drives SCSI RST stays inferred; the hardware-reset claim that registers `0x01` to `0x15` are unaffected is the data sheet's, not a measurement.
