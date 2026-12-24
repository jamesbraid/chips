# O2 MACE PS/2 keyboard and mouse ports

The MACE I/O ASIC has two PS/2 serial ports, one for a keyboard and one for
a mouse. Each port is an IBM PS/2 auxiliary-device interface. The register
offsets, widths and bit meanings live in `devices/mace_ps2/registers.toml`; this page
covers what the specification says in prose, the interrupt levels, and the
open questions.

Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown.

Sources:

- **[mace]** SGI, *MACE I/O ASIC Specification*, chip revision 2.0, July 16,
  1996. Stored as `references/documents/specs/mace-specification.pdf`. Page
  numbers are the printed ones.
- Public Linux driver `drivers/input/serio/maceps2.c` at `c339f4010dea`, the pinned `references/code/linux`
  revision, which was re-read for the software expectations below. The open sequence (`0x21` then `0x1a`), the 50 us
  write poll and the receive-full read are also in the copy at `db2ddb87143519e20a95aa36c60b36107b736a58`. These
  show what software expects. They do not prove hardware behaviour.

## Address map and serial frame

- The keyboard and mouse share a 64 KiB slice of the peripheral controller at
  `0x1f320000`. Address bit 5 selects the port: zero is the keyboard bank at
  `0x1f320000` and one is the mouse bank at `0x1f320020` (established,
  [mace] 181, tables 92 and 93).
- Within a bank, address bits 4:3 select the register. Existing registers repeat
  through the rest of the block (established, [mace] 181, the general rule for the MACE block map).
- Each serial stream is 11 bits: a start bit of zero, eight data bits least
  significant first, odd parity, and a stop bit of one (established, [mace] 139,
  table 69). The auxiliary device supplies the serial clock, and the port
  shifts out on its falling edge (established, [mace] 141). The external clock
  line is open-collector, and the port's clock-enable output can inhibit it
  (established, [mace] 141).
- The auxiliary device polls the clock at 100 microsecond intervals, so software
  must allow settling time after it changes clock enable (established, [mace] 141).
  The specification does not give a full clock period. The clock frequency and
  bit timing are unknown. The attached device supplies the clock, so a logic-analyser
  capture of the clock and data lines with a keyboard on an O2 would settle the
  frequency; the port's own limits are not in the held specification, whose pin list
  (printed pages 184 to 195) has no timing table.

- The four registers are defined on 64-bit aligned boundaries and are read or written with 64-bit programmed I/O. Every bit the specification does not define reads as zero (established, [mace] 140, table 70). What a narrower access does is unknown (see Unknown); byte, halfword and word reads and writes of each register from the PROM monitor on an O2 would settle it.


## Receive, transmit and flow control

- The port does not start another inbound stream until the receive buffer has
  been cleared and no output byte is waiting (established, [mace] 140).
- Setting the inhibit-after-transmit bit releases the clock after the next
  stream is sent (established, [mace] 141). The bit and its effect are in the
  defs.
- A timeout exists in the transmit-enable description, and the specification
  says its zero state disables it. It does not say how long the timeout is.
  The timeout is unknown.
- The receive and transmit procedure sections of the specification are
  placeholders (established, [mace] 142). The procedures that tie the bits
  together are therefore not given (see Unknown).

## Interrupt requests

- The port requests an interrupt when its transmit buffer is empty and transmit
  interrupts are enabled (established, [mace] 141).
- It requests an interrupt when its receive buffer is full and receive
  interrupts are enabled (established, [mace] 141).
- The two causes are summed into one request per port in the peripheral status
  register. Keyboard requests use bit 9, keyboard poll bit 10, mouse requests
  bit 11 and mouse poll bit 12. The four bits are read only and the status table
  lists all four in the slot 5 group (established, [mace] 125 and 179); whether
  the poll bits take part in the slot 5 request is below.
- The poll bits are the unmasked, non-interrupt version of the request.
  The specification does not say how the port's local enables affect them.
  Reading them as the OR of the transmit-empty and receive-full conditions is
  inferred from that description, so a poll bit can be set with both
  interrupt enables clear.
- Masking a peripheral source does not clear the device condition behind it
  (inferred from [mace] 147, which clears the timer condition separately; the specification does not state it).

- Whether the two poll bits (10 and 12) also feed the slot 5 request is not stated. The specification lists all four bits in the slot 5 group, but its interrupt-handler example says the polled versions exist so that the hard clock handler can service the keyboard and mouse without taking their interrupts ([mace] 133 to 134, section 5.7.1), which reads as the poll bits not raising a request on their own. Rating: inferred from that example; **unknown** in the table text. A read of the CRIME slot 5 source with only a poll bit set (both port interrupt enables clear, a byte waiting) would settle it.


## Software expectations

These come from the public Linux driver. They are inferred expectations, not
hardware evidence.

- The driver waits for the transmit buffer to report empty before it writes a
  byte. It reads the receive buffer when the receive-full condition is set.
  Reading the receive buffer clears that condition well enough for the next
  byte to arrive.
- The driver asserts and then releases the controller reset before it enables
  reception.
- A transmit buffer on an idle, initialised port becomes empty after reset.
  This is what the driver expects. The specification's reset table prints the
  transmit-empty bit as zero (see below).

## Send and reply sequence in the IRIX and NetBSD drivers

Established, not hardware contract. Two independent drivers send a byte the same way, and the IRIX one also shows
how it waits for the device's reply. Sources: **[irix]** the 6.5.30 O2 keyboard and mouse object
`IP32/usr/cpu/sysgen/IP32boot/mhpckm.o` (`outb` `0x1154`, `pckm_sendok` `0x13d0`, `_pckm_pollcmd` `0x11e4`, `pckm_intr` `0xef4`,
`pckm_flushinp` `0x1430`, `pckm_enable_interrupt` `0x1710`), read from the disassembly; **[netbsd]** `sys/arch/sgimips/mace/macekbc.c`
(`macekbc_send_devcmd`, `macekbc_intr`, `macekbc_poll_data1`), NetBSD `07004b2a9dac`.

- Send (established, from both drivers' code): read Control and save it, wait for the port to be idle, write Control `0`, wait 100 us,
  write the byte to the Transmit Buffer, then write Control back as the saved low byte ORed with `0x12` (bit 1 transmit enable and bit 4 clock enable). In IRIX all of
  that is `outb` (`0x1154`): the Control write of `0`, the 100 us delay (`0x1198`) and the write-back (`a2 | 0x12 | saved`, with `a2` zero at its only caller,
  `_pckm_pollcmd` at `0x1230`). The idle wait is the separate helper `pckm_sendok` (`0x13d0`), which `outb` calls between the save and the Control write: it
  polls Status (`+0x18`) every 2 us until bit 2 (transmission in progress) and bit 5 (reception in progress) are both clear, giving up after 20834 polls (the count is loaded at `0x13e0` and `us_delay(2)` is called at `0x13e8`: about 42 ms of delay plus the reads) and
  returning either way. NetBSD's `macekbc_send_devcmd` does the same steps inline and waits for bit 3 (transmit buffer empty) for up to 1 000 polls
  of 10 us, as Linux does. The 100 us matches the specification's statement that the
  device polls the clock at 100 us intervals. NetBSD's comment calls the Control write of `0` "disable TX/RX, inhibit clock", so bit 4
  clear is the inhibit and the device starts clocking once it is set again; this is the sequence a PS/2 host uses to request a send
  (inferred: the specification's procedure sections are placeholders).
- Reply (established, from the IRIX code): after a command the driver polls Status for bit 4 (receive buffer full) up to 400 times at 250 us
  intervals, then reads the Receive Buffer. A reply of `0xfe` (resend), or no reply in 400 polls, makes it send the command again, at most two more times. A reply of `0xff` is
  ignored and polling goes on. When a global `mace_rev` is non-zero and resends remain, a set Status bit 6 on the reply
  makes it discard the byte (one more read of the Receive Buffer) and resend. The `mace_rev` is the revision flag questioned in
  [questions/mace-register-conflicts.md](../../questions/mace-register-conflicts.md); on revision 0 the driver instead uses the
  buffer value shifted right by one with bit 7 taken from Status bit 6. The driver's comment says why: a first-revision part takes the
  line-control bit as the start bit of the next character, so the real start bit is read as data bit 0, the top data bit is lost and,
  when it was 1, shows as the parity flag (established, public IRIX source).
- Receive-full clears on the read (established): the IRIX interrupt handler loops on Status bit 4, reading the Receive Buffer
  each time, and `pckm_flushinp` drains stale input the same way (up to 25 000 reads); both would never end if the read did not
  clear the bit. NetBSD's interrupt handler reads once per interrupt.
- Errors: the IRIX interrupt handler tests Status bits 7:6 (`& 0xc0`) before each read, counts them (`pckm_parity`) and, by
  two global flags (`mhkm_reset`, `mhkm_print`), either re-initialises both ports (`pckm_reinit`) or prints
  `<port> error - status 0x..`. It never clears the bits itself, so whether the flags clear on the read is still unknown.
- Enable: `pckm_enable_interrupt` sets Control bit 3 (receive interrupt enable) on both ports and ORs `0xa00` (bits 9 and 11, the keyboard and mouse
  requests) into the MACE ISA interrupt mask. The transmit-interrupt enable (bit 2) is never set by IRIX.
- Both drivers wait for the port to go idle before they write the Transmit Buffer. When IRIX's poll budget runs out it sends anyway,
  and no other source says what the port does with a write into a busy buffer. No driver read here depends on a byte arriving
  while one is already waiting.
- Both drivers leave Control bit 1 set after a send and then expect the reply to arrive; neither clears it. Either reception works with
  transmit enabled and idle, or the part clears the bit itself after the frame; no source says which.

## Reset

- Control resets to `0x10` (established, [mace] 141).
- The status register's reset table gives clock enabled a reset of one, and
  transmit empty a reset of zero. It leaves the clock level unfixed
  (established, [mace] 142).
- Transmit empty reads 1 after reset (inferred), against the table's 0. The design source printed in the
  specification defaults it to 1, with a comment showing the earlier value 0
  (see [Design source in the specification](#design-source-in-the-specification)), and the drivers expect 1,
  so the table is most likely stale. The PROM's sends do not depend on it: before each one it polls for the bit
  at most 0x5162 times and then sends anyway (established, PROM 4.18 wait routine `0x8101f97c`, called from the
  send routine `0x8101fa9c`; see the
  [PROM 4.18 keyboard driver](../../software/firmware/ip32/prom-firmware-keyboard.md#send-and-retry-established)).
  A status read right after power-on on a part would confirm it.
- The receive buffer and its status alias reset to zero (established, [mace] 140).
  The status table resets status bit 1, which the alias mirrors at bit 9, to
  one (established, [mace] 142). The two tables conflict on bit 9 after reset.
  Which level the silicon takes is unknown (the design source has no alias); the same status read would settle it.
- Status bit 0 has no lasting power-up value: the design source's status default covers it, but the source then
  reloads it from the clock input pin through flip-flops on every chip clock ([mace] 143 to 144; inferred for the
  chip). It reads the line. Unknown: which level an idle line reads, since that depends on the polarity of the board's buffer; a
  status read on an O2 with a keyboard attached and idle, before any control write, would settle it.

## Design source in the specification

Printed pages 142 to 146 ([mace] section 6.5) carry the hardware description source of one PS/2 port in a hardware
description language. What it says is established as printed; that the shipped chip matches it is
inferred, since the source carries edited defaults (a commented-out earlier value) and a register order that
disagrees with table 70. Read in full, it answers several questions the tables leave open:

- Defaults: status resets to `0x08` (transmit buffer empty set) and control to `0x10`. The status default does not
  decide bit 1 (clock enabled): the source drives that bit from the clock-output logic, which gives 1 under the
  control default, as in the table. The commented value beside the transmit-empty default is false, so the table's
  reset of 0 for that bit matches an earlier revision of the source.
- Receive: the receive-full flag is cleared by a read of the receive buffer and by nothing else, and set when the
  stop bit has been sampled whether or not the frame had an error, so a bad frame is stored and flagged. The parity
  and framing flags are rewritten at every received frame (parity starts at 1 and takes the exclusive-or of the data
  bits and the parity bit, so odd parity gives 0; framing is the inverse of the stop bit), so they describe the last
  frame and no read or write clears them.
- Transmit: a write of the transmit buffer clears transmit-empty and starts nothing by itself; a frame starts from idle
  only when the buffer is full and transmit enable (control bit 1) is set, ahead of a receive start. After the
  eight data bits, odd parity and the stop bit, the machine waits for the device's line-control bit (the data line pulled
  low on a clock edge) before setting transmit-empty again. The source has no write guard: a write while a frame
  is shifting acts on the shifter, which the source does not define (unknown; a double write on a part, as in the
  smallest test below, would settle it).
- Interrupts: the port has a transmit request (transmit-interrupt enable and transmit-empty), a receive request
  (receive-interrupt enable and receive-full) and their OR. All are levels, so the transmit cause clears by writing
  the transmit buffer and the receive cause by reading the receive buffer. No timeout counter exists in the source;
  the "timeout" in the table's transmit-enable text has no counterpart there (inferred).
- Clock gating: the source's internal clock-enable term is the inverse of (control bit 4, or receive buffer full with
  no frame being sent and a condition, not explained, on the data line or the term's own value, or inhibit-after-transmit with no frame
  being sent), and status bit 1 is the inverse of that term ([mace] 144). The source still calls bit 4 "clock
  inhibit"; only its default was changed to 1. Taken literally, the receive start needs the term true, so nothing
  would be received with bit 4 set, although the table and the drivers receive that way. The printed equation
  therefore does not match the shipped behaviour (inferred); do not take clock-gating polarity from it. The table's
  sense of bit 4 (1 enables) wins.
- Control bit 7: an I/O mode that switches the pins to software control (bit 0 drives the clock output, bit 1 the data
  output, status bit 1 reads the data input) and keeps the state machine idle. The register table defines bits 5:0
  only; whether the shipped chip keeps the mode is unknown (a manufacturer test feature; a write of `0x80` on a part,
  reading the lines, would settle it).
- Register order: the source numbers the registers transmit 0, receive 1, status 2, control 3, while table 70, the
  Linux structure and the IRIX and NetBSD drivers put control at `0x10` and status at `0x18`. The table and the
  drivers win (established for the table, established for the drivers); the source's numbering is a
  conflict in the document, not a second layout.

## Data format and byte order

- Every register is a 64-bit word on the big-endian CRIME-MACE bus (established, [mace] 170, section 10.1.1.1). The
  transmit and receive buffers use the low byte of the word, and the receive word's bits 15:8 repeat the status
  byte (established, [mace] 140 and 142).
- On the wire a byte is sent least significant bit first with odd parity (see Address map and serial frame), so
  bit order inside the buffers is the byte's natural order and no swap exists.

## Bring-up sequence

The specification gives no start-up sequence (its procedure sections are placeholders, [mace] 142). Software does:

- Linux `maceps2_open` (established): write control with the clock-inhibit-after-transmit and reset bits
  (`0x21`), wait 100 microseconds, then write control with receive clock enable, transmit enable and receive
  interrupt enable (`0x1a`). It never sets the transmit interrupt enable.
- IRIX `pckm_attach` and `pckm_enable_interrupt` (established): read the peripheral controller's ring-base
  register to set a revision flag (see Revision differences), set the receive
  interrupt enable (bit 3) on both ports and add the keyboard and mouse request bits to the MACE ISA interrupt mask.
- NetBSD `macekbc` follows the send sequence above and waits for transmit-buffer-empty (established).

## DMA

Not covered by a ring: the peripheral controller's eight ring buffers serve audio and serial channels only
(established, [mace] 122, table 52, and table 60), and the PS/2 chapter defines no DMA control. Every byte moves by
programmed I/O.

## Error behaviour

- Status bit 6 is the parity error flag and bit 7 the framing error flag (established, [mace] 142). The table text does
  not say what is done with a frame that has an error, whether it is stored in the receive buffer, or when the flags
  clear; the design source stores it and rewrites both flags at the next frame (inferred for the chip, see
  [Design source in the specification](#design-source-in-the-specification)).
- IRIX counts the flags in its interrupt path and either reinitialises both ports or prints a message, and never
  clears them itself (established, see the send and reply section above). Linux ignores both flags and hands
  every received byte up (established, `maceps2.c`).
- Writes while the transmit buffer is busy are not defined by the specification or its design source (see Unknown).

## Revision differences

- The specification (revision 2.0) describes one PS/2 interface and its PS/2 chapter has no revision notes
  (established for the document, [mace] 139 to 142).
- IRIX tests bit 4 of the peripheral ring-base register at attach and calls the result a MACE revision. With the flag
  set, a set status bit 6 on a reply byte makes it discard the byte and resend. With the flag clear, it rebuilds the
  receive byte from the buffer shifted right by one and status bit 6 as bit 7 (established; see
  [the MACE page](../mace/README.md#what-identifies-the-chip-and-its-revision) for the open question about that bit).
- The driver's comment (established) is the only account of what differs: a first-revision part mis-frames the
  receive byte as above. Which MACE revisions take each path, and whether the part really behaves so, is unknown; would be
  settled by a PS/2 register capture from a first-revision O2 or a MACE 1.0 specification (not held). Linux and NetBSD
  read status only for receive-full and transmit-empty and take no revision path.

## Timing and ordering

- The auxiliary device polls the clock at 100 microsecond intervals, so a clock-enable change needs at least that
  settling time (established, [mace] 141). Software uses 100 microseconds after the control write of zero (see send
  sequence), polls status every 2 to 10 microseconds for idle (IRIX, NetBSD) or 50 microseconds (Linux), and every
  250 microseconds for a reply (IRIX) (established).
- The clock period and bit timing are not published (see Unknown).

## Errata and driver workarounds

- The specification has no PS/2 bug list; its only bug list covers the PCI host bridge of revision 0 ([mace] 167).
- IRIX's revision-flag branch (Revision differences) is the one revision-dependent workaround. Linux and NetBSD add none
  (established).

## Board wiring

- The keyboard bank is at `0x1f320000` and the mouse bank at `0x1f320020`; the interrupt requests are ISA status bits
  9 and 11, which join CRIME slot 5 (established, [mace] 125, 179 and 181). Linux binds them to its keyboard and mouse
  interrupt numbers (established).
- Both external connectors are 6-pin mini-DIN with the same pinout: pin 1 data, pin 3 ground, pin 4 +5 V power, pin
  5 clock, pins 2 and 6 reserved (established, SGI *O2 Workstation Hardware Reference Guide*, 007-3275-002, 1996,
  appendix A, table A-4, printed page 184). The port is isolated from the 5 V interface by an external
  open-collector buffer (established, [mace] 139), and the clock is an open-collector signal (established, [mace]
  141).
- Unknown: the pull-up resistors and where the clock-enable output gates the clock line on the board; would be
  settled by an O2 motherboard schematic (not held; no held guide shows the board circuit).

## Unknown

- The clock frequency and the bit-level timing of the serial stream. A logic-analyser capture of a keyboard
  on a real O2 would settle them; the held specification has no pin timing table.
- Whether the transmit-enable timeout the table mentions exists: the design source has none (inferred). The IRIX
  20834-poll idle wait is the driver's patience, not the part's timeout. Would be settled by setting transmit
  enable with the buffer empty and the device silent, then watching whether the bit clears by itself.
- What a narrower access than 64 bits does, and what a read or write in the
  wrong direction does. Smallest test: byte, halfword and word reads of every register and a write to the
  read-only receive and status registers, from the PROM monitor on a real O2, recording the data returned
  and any bus error.
- Whether the shipped chip clears the parity and framing flags only at the next frame, as the design source does.
  A received bad frame on a part, then reads of status with the line idle, would settle it.
- Whether a part reads transmit-empty as 1 at power-up, as the design source does, or 0, as the reset table prints
  (see Reset). A status read before any control write would settle it.
- Which level status bit 0 reads with the clock line idle (see Reset).
- Revision-specific reset behaviour of the port. Would be settled by status and control reads straight
  after reset on a first-revision O2, or a MACE 1.0 specification (not held).
- How software tells the two causes apart: the peripheral status register has one request bit per port, so it reads the
  port's own status bits 3 and 4. The design source clears the causes by writing the transmit buffer and reading the
  receive buffer (inferred for the chip).
- What happens to a byte that arrives while one is waiting, and what a transmit
  write does while the buffer is busy. The specification's procedure sections do
  not give these and no driver read here depends on either. Smallest test: with the
  keyboard attached, leave the receive buffer full (type a key, do not read), then
  type a second key, read the buffer and Status twice, and write the Transmit
  Buffer twice in a row with a status read between; record what each read returns.
  Receive-full clearing on the read is established above.
- What happens when reset is asserted during a frame in flight. Smallest test: hold a key so the device is
  mid-frame, write control `0x20`, then `0x10`, and read status, control and the receive buffer, with the
  lines on a logic analyser.
- Whether a register or width the specification does not define causes a bus
  error. The specification defines no fault for these accesses. The same width test as above, plus reads of
  the unused slots in the bank, would settle it.
- The host's inhibit and resume sequence on the clock line, as a hardware
  contract. The send sequence of two drivers is above; the IBM PS/2 electrical
  or protocol source that would confirm it is not in the repository.
- Whether the receive word's bits 15:8 show the status from before or after a read clears receive-full. Smallest test: with a byte waiting, read the receive word and then status, on a real O2, and compare bit 4 of each.
