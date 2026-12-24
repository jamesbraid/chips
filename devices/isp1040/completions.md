# ISP1040 completions, absent targets and the ql driver's init sequence

This page records what the IRIX `ql` driver (the QLogic ISP1040 driver, `hinv` name QL1040B) does with
each completion the chip posts, how it finds out which SCSI targets exist, and which mailbox commands and
register accesses it makes while it initialises the chip. The miniroot's driver is the same `ql` driver
linked into the install kernel, so the sequence below is what the miniroot sends. The chip's register
and mailbox contract is in [devices/isp1040/README.md](README.md) and
[devices/isp1040/registers.md](registers.md).

Two kinds of statement are mixed here and kept apart:

- **Established**: what the shipped driver does, read from the IRIX 6.5.7 driver
  source and checked against the relocatable `ql` kernel objects of IRIX 6.5.30 and the 6.5 base
  release, which differ from the source in a few places that are named below.
- **Inferred** or **unknown**: what a real ISP1040 does. No hardware capture of a completion for an
  absent target is held. A model run shows the model's behaviour, not the chip's.

## Short answers

| Question | Answer | Rating |
| --- | --- | --- |
| What the driver treats as "no such target" | Completion code `INCOMPLETE` (1) with state-flags bit `GOT_TARGET` (0x200) clear and status-flags bit `0x40` set | Established (driver expectation) |
| What the chip posts for an absent target | Not captured. Most likely that same entry. Another entry also works, because the driver drops the target on any failed INQUIRY | Inferred |
| Is `GOT_BUS` (0x100) tested | No. The driver never reads it | Established |
| Is `0x40` the bit the driver tests | Yes. The driver header names it a timeout flag, and the driver reports it as a selection timeout | Established |
| Is `0x40` set only for missing targets | Unknown for the chip. The driver reads it only in the `INCOMPLETE` path | Unknown |
| Does a target scan need a mailbox command | No. The driver sends an INQUIRY to each target number and keeps those that answer | Established |
| Does IRIX program a parameter that changes timeout reporting | No. `0x45` and `0x4a` are sent, but neither concerns it | Established |
| Mailbox commands sent at init | The table under "Init sequence" | Established |
| Residuals | Reported in the status entry and copied by the driver; short transfers count as success | Established |

## Status entry as the driver reads it

The driver pre-fills every response slot with handle `0xDEAD` and stops reading at the first slot that
still holds it. A slot is therefore "new" only when the chip has overwritten the handle. The handle the
chip echoes is the one the driver wrote into the request: the request slot number in the low 12 bits, with
the channel in bit 12. The driver recovers port from bit 12, target from bits 11 to 8 and slot index from
bits 7 to 0 of the echoed handle (inferred from how it indexes its per-target tables). Those widths are
the driver's own packing, not a chip field.

The status entry is 64 bytes. The fields the driver uses are, by the offsets the public drivers use on the
wire:

| Wire offset | Field | Use in the driver |
| --- | --- | --- |
| `0x04` | handle | request lookup |
| `0x08` | SCSI status | copied to the command's SCSI status |
| `0x0a` | completion code | the main switch |
| `0x0c` | state flags | tested for `GOT_TARGET` (0x200) and, for the DMA-error case, `TRANSFER_COMPLETE` (0x4000) |
| `0x0e` | status flags | tested for `0x40` |
| `0x12` | sense length | sense copy |
| `0x14` | residual, 32 bits | copied for every completion before the switch |
| `0x18` onward | reserved, then sense data | sense copy |

The driver's own structure lists completion, SCSI status, status flags and state flags in a different
order from the wire layout above, because the driver reads the entry through a big-endian view of what
the chip wrote in little-endian 16-bit words, and the Bridge's control-stream DMA swaps 32-bit words
(inferred). Anyone comparing the driver's structure against the public drivers must apply that swap, or
they will read the state flags where the status flags are and the reverse.

### Completion codes and flag bits

Completion codes the driver names: 0 `COMPLETE`, 1 `INCOMPLETE`, 2 `DMA_ERROR`, 3 `TRANSPORT_ERROR`,
4 `RESET_OCCURRED`, 5 `ABORTED`, 6 `TIMEOUT`, 7 `DATA_OVERRUN`, 8 `COMMAND_OVERRUN`, 9 `STATUS_OVERRUN`,
0xA `BAD_MESSAGE`, 0xB `NO_MESSAGE_OUT`, 0xC `EXT_ID_FAILED`, 0xD to 0x13 the message-failure codes
(IDE, abort, reject, no-op, parity, device reset, identify), 0x14 `UNEXPECTED_BUS_FREE`, 0x15
`DATA_UNDERRUN`, then a few more up to 0x21.

State flags: `GOT_BUS` 0x100, `GOT_TARGET` 0x200, `SENT_CDB` 0x400, `TRANSFERRED_DATA` 0x800,
`GOT_STATUS` 0x1000, `GOT_SENSE` 0x2000, `TRANSFER_COMPLETE` 0x4000.

Status flags: `DISCONNECT` 0x01, `SYNCHRONOUS` 0x02, `PARITY_ERROR` 0x04, `BUS_RESET` 0x08,
`DEVICE_RESET` 0x10, `ABORTED` 0x20, `TIMEOUT` 0x40, `NEGOTIATION` 0x80.

The driver header names the 0x40 status flag as a timeout, and the driver reads it as the selection-timeout
bit. The NetBSD header names the same value `RQSTF_TIMEOUT`. The Linux driver never reads the status flags.

## What the driver does with each completion

Established from the driver's completion handler (source, and the 6.5.30 object's dispatch table).

| Completion code | Driver result | Notes |
| --- | --- | --- |
| 0 `COMPLETE`, 0x15 `DATA_UNDERRUN` | success | Underrun is not an error here. The standalone PROM-era driver says the same: it happens on every MODE SENSE |
| 1 `INCOMPLETE` | selection timeout if `GOT_TARGET` is clear **and** status-flag `0x40` is set. Otherwise a hard error with a console message | Timeout path prints "Selection timeout" unless a bus scan is running, in which case it is silent |
| 2 `DMA_ERROR` | hard error. The 6.5.7 source accepts it with a message if `TRANSFER_COMPLETE` is set in a 64-bit build. The 6.5.30 object fails it either way | |
| 4 `RESET_OCCURRED` | attention result, plus a marker request to the chip | |
| 5 `ABORTED` | attention result, plus a device marker | |
| 6 `TIMEOUT` | command-timeout result | The command layer retries attention and command-timeout results up to twice, and busy up to eight times |
| anything else | hard error | |

The driver's result codes are `GOOD` 0, `TIMEOUT` 1, `HARDERR` 2, `CMDTIME` 5 and `ATTN` 7. The
selection-timeout result is the same 1 the SCSI layer uses for a target that does not answer.

## Absent targets and selection timeout

- The driver recognises an absent target as `INCOMPLETE` with `GOT_TARGET` (0x200) clear and status
  flag 0x40 set. It does not compare the whole state-flags word with a value, and it does not test
  `GOT_BUS`. A chip that reports state flags 0 and one that reports `GOT_BUS` alone are treated the
  same, as long as 0x40 is set. Established.
- If the entry is `INCOMPLETE` with `GOT_TARGET` clear but 0x40 clear, the driver prints a hard-error
  message and fails the command with a hard-error result. This is noisy but harmless during a scan. The
  scan code (next section) treats any failed INQUIRY as "no target", so the target is dropped either way,
  the scan continues and the driver does not reset the controller. Established.
- Targets 2 to 15 therefore do not need a particular completion to be found absent. They need any
  completion that is not a good INQUIRY. A target that returns `INCOMPLETE` with state flags 0 and no 0x40
  bit is dropped, with a "HARD ERROR" line per target on the console. Established.
- What a real ISP1040 posts for a selection that gets no response is not captured. The pattern the driver
  expects, `INCOMPLETE` with the target never reached and the timeout status flag set, is also what the
  Linux and OpenBSD drivers key on (Linux: `INCOMPLETE` with `GOT_TARGET` clear is a bad target, and with
  `GOT_BUS` clear a no-connect; OpenBSD: `INCOMPLETE` without `GOT_TARGET` is a selection timeout).
  The shipped driver's silence on a populated scan makes it likely the real chip sets 0x40. Inferred.
- Whether a real chip sets `GOT_BUS` for a selection that gets no response is inferred from Linux's two
  cases. IRIX does not depend on it.
- Whether 0x40 is set only for a missing target is unknown. A completed command with 0x40 set would be
  harmless to IRIX, since the bit is read only on the `INCOMPLETE` path. It would be settled by a capture
  of status entries from a real chip over a scan with a mix of present and absent targets and over
  a command that really times out on the bus.
- The driver sends no setting that changes how selection timeout is reported. It sets the selection
  timeout length with mailbox `0x31` (250, which the driver's own comment calls milliseconds; a shorter
  75 is defined and never used) and the retry count with `0x32` (count 0, delay 0). The two later
  commands, `0x45` (system parameters, Fast Memory Enable set) and `0x4a` (firmware features, bit
  0x0002, named LVD-notify by NetBSD), concern memory timing and the LVD bus-mode notice. Established.
- Timeout unit: the `0x31` value is described as milliseconds by the IRIX comment. The public drivers
  do not state a unit. Established as the IRIX expectation; not independently confirmed for the chip.

## How the driver learns which targets exist

No mailbox command reports which targets are present. The bus scan walks target numbers 0 to 15, skips
the host adapter's own SCSI id (the driver's default is 0 on this class of machine and 7 on the
Everest, and is a tunable), and sends each one a 6-byte INQUIRY to LUN 0 with an allocation length of 64
and a 10 second command timeout. A target is present only if the command completes good, its SCSI
status is good, and the peripheral-qualifier bits of the first INQUIRY byte are not "not supported"
(top bits 0x40). A present target is then probed on LUNs 1 to 7. Established.

In the 6.5.30 object the scan begins by finding the bus mode (see the register section), and sets the
driver's bus-scan host flag (0x20), which silences the "Selection timeout" message for the duration.
Before the scan the driver sets the selection timeout (`0x31`) and retry count (`0x32`) and puts the
retry count back afterwards.

So mailbox `0x3a` plays no part in discovering targets. `0x3a` is "set reset delay parameters": mailbox 1
is the bus-0 reset delay in seconds, mailbox 2 the bus-1 delay (0 on this one-channel part), three
mailboxes out and three back. The driver sends the value of its bus-reset-delay tunable, default 1.
This establishes the operands of `0x3a`, which the main page lists as unknown. It is the only init
command that the Linux and OpenBSD init paths do not send. Established (driver); no meaning is known
for the chip beyond the name.

## Request target and LUN encoding

In the request entry the driver packs the channel in the top bit of the target byte, the target number
in the low seven, and the LUN in the following byte. On the wire that is the 16-bit word at offset `0x08`
equal to target in the high byte and LUN in the low byte (the Linux driver's layout). So a request for
target 1 LUN 0 carries target 1, LUN 0 and channel 0. Command and continuation entries use the type
codes 9 and 0xA when the driver builds 64-bit-address entries (2 data segments in the command entry,
5 per continuation); status is type 3 and marker type 4. Established for the driver; the byte
placement above is inferred through the same word swap as for status.

## Residuals

The residual is a 32-bit count at wire offset `0x14`. The driver copies it for every completion, whatever
the code, and a short transfer reported as underrun (0x15) or as a plain completion is a success.
The allocation lengths the driver and its disk layer send during bring-up are:

- INQUIRY: 64 bytes (the standard inquiry data of most disks is shorter, so a residual is normal).
- READ CAPACITY(10): 8 bytes, which a disk fills exactly. No residual.
- MODE SENSE(6) in the block-size probe: 254 bytes. In the queue-parameter probe: the size of the queue
  parameter page plus 12.

Whether a given disk returns fewer bytes than the allocation depends on the disk. For INQUIRY and MODE
SENSE the target normally returns less than the allocation, so a status entry with a non-zero residual is
expected. Established for the allocation lengths, inferred for the disk behaviour.

## Init sequence

All of this is the 6.5.30 object's order, which matches the 6.5.7 source except where noted. Numbers
are the mailbox opcodes.

1. The driver allocates its queues, sets chip parameters and connects the interrupt on PCI interrupt
   line A (see [the head E option-slot page](../../platforms/ip35/origin300-head-e-option-slots.md)) before touching the chip.
2. Firmware load. Interface control is set to RISC-interrupt-enable plus soft reset, then host command
   register commands reset (0x1000), release (0x3000) and write-BIOS-enable (0x9000). Then the SRAM
   parity step: command 0xA100, pause, a short sequence of writes into RISC and DMA registers (r3, r4,
   r8, r9, rar1 and four instruction words into the control-DMA address counter registers `0x2c` to
   `0x32`), release, then mailbox 1 = 0x0016 with mailbox 0 = `0x02` `EXECUTE_FIRMWARE`, set host
   interrupt, and a poll of mailbox 0 for 0x4000 for up to 4000 ms. Then 32 `0x05` `READ_RAM_WORD`
   commands from RISC address 0x1000, checking the host command register's parity-error bit (0x400).
   If parity fails, parity checking is turned off by a chip reset.
3. Interrupts are enabled (interface control 0x6).
4. `0x06` `MAILBOX_REGISTER_TEST`: eight mailboxes out with `0x1111`..`0x7777` in 1 to 7, eight back. The
   driver does not compare the echoed values.
5. Bus config 1 is set to 0x44 (128-byte burst threshold plus burst enable), semaphore cleared, RISC
   paused and released.
6. 1040: `0x04` `WRITE_RAM_WORD` for each firmware word (mailbox 1 = address, mailbox 2 = data), load
   address 0x1000. The 6.5.30 image is the version word 0x0837 (2.55) of length 0x2b87 words, the 6.5
   base image 2.26 of length 0x2bda. The 6.5.7 source's header carries 4.55 of length 0x2b6b, which is not
   what the 6.5.30 object loads. Other chips load by `0x09` `LOAD_RAM_64` in the 6.5.30 object. Then `0x02`
   `EXECUTE_FIRMWARE` with mailbox 1 = 0x1000. `0x08` `ABOUT_FIRMWARE` is sent only if a "show config"
   tunable is set.
7. Reset and bring-up (`ql_reset_interface`): all response slots are marked 0xDEAD; interface control
   cleared; RISC paused; soft reset and poll for reset done; for the 1040, control-DMA (`0x22`) and
   data-DMA (`0x42`) control registers written with reset-interrupt, clear-FIFO and clear-channel;
   poll mailbox 0 until it is no longer 4 (busy), up to 1000 ms; parity step undone; bus config 1 = 0x44;
   semaphore cleared; release; BIOS enable; interrupts enabled. On an Origin 200 board (the driver's
   private flag) it writes the GPIO enable register `0xb6` = 0x01 and data `0xb4` = 0, then waits
   100 ms.
8. The command sequence after that, in order:

| Order | Opcode | Name | Operands |
| --- | --- | --- | --- |
| 1 | `0x02` | EXECUTE_FIRMWARE | start address 0x1000 |
| 2 | `0x37` | SET_BUS_CONTROL_PARAMETERS | mailbox 1 = data-DMA burst enable << 1, mailbox 2 = command-DMA burst enable << 1 |
| 3 | `0x34` | SET_CLOCK_RATE | 60 on the 1040 |
| 4 | `0x53` | INIT_RESPONSE_QUEUE_64 | depth 256, queue address, out pointer |
| 5 | `0x52` | INIT_REQUEST_QUEUE_64 | same |
| 6 | `0x18` | BUS_RESET | only when reset-on-boot applies (default on for IP27, off for IP30), mailbox 1 = reset delay, mailbox 2 = channel |
| 7 | `0x30` | SET_INITIATOR_SCSI_ID | channel in bit 7, id in low bits |
| 8 | `0x31` | SET_SELECTION_TIMEOUT | 250; mailbox 2 is the second channel's value, uninitialised on a one-channel part |
| 9 | `0x32` | SET_RETRY_COUNT | count 0, delay 0 |
| 10 | `0x33` | SET_TAG_AGE_LIMIT | 8 |
| 11 | `0x35` | SET_ACTIVE_NEGATION_STATE | 0x30 (REQ/ACK and data bits) |
| 12 | `0x36` | SET_ASYNC_DATA_SETUP_TIME | 9 |
| 13 | `0x5a` | SET_DATA_RECOVERY_MODE | 2 |
| 14 | `0x3a` | SET_RESET_DELAY_PARAMETERS | bus-0 reset delay (default 1), bus-1 0 |
| 15 | `0x45` | SET_SYSTEM_PARAMETERS | Fast Memory Enable = 1 |
| 16 | `0x4a` | SET_FIRMWARE_FEATURES | 0x0002 |

Established for the driver's order and operands. The driver then marks the chip initialised and accepts
responses.

Commands the driver never sends at init: `0x01` `LOAD_RAM` and `0x1f` `GET_FIRMWARE_STATUS` (the second
is built only in a debug driver), and `0x28` `GET_TARGET_PARAMETERS` on a 1040 (it is used by an ioctl
and, on non-1040 parts, by the bus-mode check). Sent later: `0x38` `SET_TARGET_PARAMETERS` and `0x39`
`SET_DEVICE_QUEUE_PARAMETERS` while the driver configures a target, `0x16` `ABORT_DEVICE` on a queue
error, and `0x31` and `0x32` again around the scan.

The only command in this list absent from the Linux and OpenBSD init paths is `0x3a`, so a chip model that implements the
public drivers' command set and answers any other opcode with mailbox 0 = `0x4001` (invalid command, `MBOX_STS_INVALID_COMMAND`
in the driver header) returns that value to the `0x3a` command at step 14 (IRIX source, `ql_reset_interface` init list and
`ql_service_mbox_interrupt`; established for what the driver sends, inferred for which opcode a given model rejects). What the
driver then does with a `0x4001` reply is under "Mailbox completion handling" below. The public
Linux init list is `0x45`, `0x34`, `0x4a`, `0x32`, `0x36`, `0x35`, `0x5a`, `0x37`, `0x33`, `0x31`. A chip
implementation checked only against those two drivers sees `0x3a` first from IRIX.

## Mailbox completion handling

- The driver writes mailboxes 1 to 7 first and mailbox 0 last, sets the host interrupt through the
  host command register, then sleeps on a semaphore for up to 10 seconds, unless it is in interrupt,
  dump, watchdog or early-parity context, in which case it polls. Firmware download commands use the
  semaphore path, so they need a delivered interrupt.
- The interrupt handler tells a mailbox event from a queue notification by the semaphore register: bit 0
  set means mailbox 0 holds a posted status; clear means the response-queue in-pointer in mailbox 5 has
  moved. It writes its out pointer back to mailbox 5 and clears the RISC interrupt with host command
  `0x7000`. Responses are processed only after the chip is initialised.
- Mailbox 0 = `0x4000` is "command complete". In the 6.5.30 object any other value of 0x8000 or below that
  is not an async code (0x4001 included, "invalid command") prints "mailbox_service_interrupt error.
  Mailbox0=%x", does not copy the mailboxes (results stay zero), and still marks the command done, so the
  caller sees success with zeroed results. The 6.5.7 source copies the mailboxes for 0x4000..0x7fff but
  marks done only for exactly 0x4000, so an invalid-command reply leaves the caller to time out. The two
  differ. The 6.5.30 object and 6.5 base object also differ from each other: the base object prints
  "Invalid mailbox command: 0x%x" instead.
- Async codes 0x8001 to 0x800e go through a jump table (bus reset, system error, and so on). A system
  error resets the interface and flushes outstanding commands.
- A command that never completes prints "Mailbox timeout" with mailbox 0, the interface status, semaphore
  and host command registers read live (the 6.5.30 text includes the opcode). Reading that line: an
  interface-status RISC-interrupt bit (0x4) set with semaphore bit 0 set and mailbox 0 = 0x4000 means
  the chip posted a completion and the interrupt was not taken. All clear means the chip did not post
  anything.

Whether a mailbox 0 of `0x4000` seen after a timeout is the timed-out command's own completion or a value
left by an earlier command cannot be told from the driver. The driver zeroes only its saved copy, not the
chip register, before each command and writes mailbox 0 last, so a real chip's mailbox 0 keeps its
previous value until it posts the next. Whether a real chip clears mailbox 0 on command write is
unknown. It would be settled by reading mailbox 0 on a real chip immediately after a write to the host
command register and before the firmware answers. Unknown.

## Bus-mode and GPIO register accesses (0xf6, 0xb4, 0xb6)

The register `0xf6` is the SCSI differential-control pins register in the SXP register bank. Reading it
means: pause the RISC with host command `0x2000` and poll for the pause bit (0x20) for up to 10000 tries
of 100 us, set bit 0x8 of bus config 1 (PCI offset `0x06`) to select the SXP bank, read `0xf6`, restore
bus config 1, release with `0x3000` and poll for the pause bit to clear. A timeout in either poll returns
failure. On the ISP1040 and 1240 the bus is differential if bit 0x0200 is set and single-ended if the
value is 0. On the 1080 and 1280, bit 0x1000 means LVD and bit 0x0800 means high-voltage differential.
Established. The driver's header lists a differential bit at 0x0100, which disagrees with the code's
0x0200 test for the 1040. The code is what runs.

Timing differs by release. The 6.5.7 source reads `0xf6` in attach, once per channel, before the
inventory entry is added. The 6.5.30 object reads it from the bus scan's mode check (for the 1040 and
1080) and in attach only for the MSCSI-B board. So in 6.5.30 on a 1040 the `0xf6` read comes after the
init command list above and just before the first INQUIRY. The GPIO data register `0xb4` is read once
per channel in attach. The RISC-window accesses before the driver gives up are those of the firmware step
(pause, release, and the parity-test registers above).

## Unknown

- What a real ISP1040 posts, byte for byte, for a selection that no target answers, and whether `GOT_BUS`
  is set. Would be settled by a capture of status entries over a scan with present and absent targets.
- Whether status flag 0x40 appears on a completed command (for a target that responds, as opposed to a missing
  one). Unknown for the chip: the driver reads the bit only on the `INCOMPLETE` path, so a set bit on a
  completed command is invisible to IRIX. Would be settled by a capture of status entries from a real chip
  over a scan with present and absent targets, plus a command that really times out on the bus.
- Whether the chip's mailbox 0 is cleared when a command is written. Would be settled by reading mailbox
  0 right after the write on a real chip.
- Meaning of `0x3a` beyond its operands. Would be settled by the chip documentation or a measured bus
  reset delay with different values.
