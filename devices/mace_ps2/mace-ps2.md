# O2 MACE PS/2 keyboard and mouse ports

The MACE I/O ASIC has two PS/2 serial ports, one for a keyboard and one for
a mouse. Each port is an IBM PS/2 auxiliary-device interface. The register
offsets, widths and bit meanings live in `devices/mace_ps2/registers.toml`; this page
covers what the specification says in prose, the interrupt levels, and the
open questions.

Grades follow [AGENTS.md](../../AGENTS.md): **established** (a published document
states it, with the page), **inferred** (a reasoned reading, with the
reasoning) or **unknown**.

Sources:

- **[mace]** SGI, *MACE I/O ASIC Specification*, chip revision 2.0, July 16,
  1996. Stored as `references/documents/specs/mace-specification.pdf`. Page
  numbers are the printed ones.
- Public Linux driver `drivers/input/serio/maceps2.c` at
  `c339f4010dea`, the pinned `references/code/linux` revision, which was re-read
  for the software expectations below. These show what software expects. They do
  not prove hardware behaviour.

## Address map and serial frame

- The keyboard and mouse share a 64 KiB slice of the peripheral controller at
  `0x1f320000`. Address bit 5 selects the port: zero is the keyboard bank at
  `0x1f320000` and one is the mouse bank at `0x1f320020` (established,
  [mace] 181, tables 92 and 93).
- Within a bank, address bits 4:3 select the register. Existing registers repeat
  through the rest of the block (established, [mace] 122 and 181).
- Each serial stream is 11 bits: a start bit of zero, eight data bits least
  significant first, odd parity, and a stop bit of one (established, [mace] 139,
  table 69). The auxiliary device supplies the serial clock, and the port
  shifts out on its falling edge (established, [mace] 141). The external clock
  line is open-collector, and the port's clock-enable output can inhibit it
  (established, [mace] 141).
- The auxiliary device polls the clock at 100 microsecond intervals, so software
  must allow settling time after it changes clock enable (established, [mace] 141).
  The specification does not give a full clock period. The clock frequency and
  bit timing are unknown.

- The four registers are defined on 64-bit aligned boundaries and are read or written with 64-bit programmed I/O. Every bit the specification does not define reads as zero (established, [mace] 140, table 70). What a narrower access does is unknown (see Unknown).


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
- The two causes are summed into the peripheral status group. Keyboard
  requests use bit 9, keyboard poll bit 10, mouse requests bit 11 and mouse
  poll bit 12. The four bits are read only and feed CRIME interrupt slot 5
  (established, [mace] 125 and 179).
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

Software expectation, not hardware contract. Two independent drivers send a byte the same way, and the IRIX one also shows
how it waits for the device's reply. Sources: **[irix]** the 6.5.30 O2 keyboard and mouse object
`IP32/usr/cpu/sysgen/IP32boot/mhpckm.o` (`outb` `0x1154`, `pckm_sendok` `0x13d0`, `_pckm_pollcmd` `0x11e4`, `pckm_intr` `0xef4`,
`pckm_flushinp` `0x1430`, `pckm_enable_interrupt` `0x1710`), read from the disassembly; **[netbsd]** `sys/arch/sgimips/mace/macekbc.c`
(`macekbc_send_devcmd`, `macekbc_intr`, `macekbc_poll_data1`), NetBSD `07004b2a9dac`.

- Send (software expectation, from both drivers' code): read Control and save it, wait for the port to be idle, write Control `0`, wait 100 us,
  write the byte to the Transmit Buffer, then write Control back as the saved low byte ORed with `0x12` (bit 1 transmit enable and bit 4 clock enable). In IRIX all of
  that is `outb` (`0x1154`): the Control write of `0`, the 100 us delay (`0x1198`) and the write-back (`a2 | 0x12 | saved`, with `a2` zero at its only caller,
  `_pckm_pollcmd` at `0x1230`). The idle wait is the separate helper `pckm_sendok` (`0x13d0`), which `outb` calls between the save and the Control write: it
  polls Status (`+0x18`) every 2 us until bit 2 (transmission in progress) and bit 5 (reception in progress) are both clear, giving up after 20834 polls (about a quarter of a second) and
  returning either way. NetBSD's `macekbc_send_devcmd` does the same steps inline and waits for bit 3 (transmit buffer empty) for up to 1 000 polls
  of 10 us, as Linux does. The 100 us matches the specification's statement that the
  device polls the clock at 100 us intervals. NetBSD's comment calls the Control write of `0` "disable TX/RX, inhibit clock", so bit 4
  clear is the inhibit and the device starts clocking once it is set again; this is the sequence a PS/2 host uses to request a send
  (inferred: the specification's procedure sections are placeholders).
- Reply (software expectation, from the IRIX code): after a command the driver polls Status for bit 4 (receive buffer full) up to 400 times at 250 us
  intervals, then reads the Receive Buffer. A reply of `0xfe` (resend), or no reply in 400 polls, makes it send the command again, at most two more times. A reply of `0xff` is
  ignored and polling goes on. When a global `mace_rev` is non-zero and resends remain, a set Status bit 6 on the reply
  makes it discard the byte (one more read of the Receive Buffer) and resend. The `mace_rev` is the revision flag questioned in
  [questions/mace-register-conflicts.md](../../questions/mace-register-conflicts.md); on revision 0 the driver instead uses the
  buffer value shifted right by one with bit 7 taken from Status bit 6. The driver's comment says why: a first-revision part takes the
  line-control bit as the start bit of the next character, so the real start bit is read as data bit 0, the top data bit is lost and,
  when it was 1, shows as the parity flag (software expectation, public IRIX source).
- Receive-full clears on the read (software expectation): the IRIX interrupt handler loops on Status bit 4, reading the Receive Buffer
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
- The specification's reset table and the driver's expectation disagree
  about the transmit-empty bit after reset. Which one the silicon does is
  unknown. The QEMU model resets transmit empty to 1, as the drivers expect; that is a model choice, not a
  hardware fact. A status read right after reset on a part would settle it.
- The receive buffer and its status alias reset to zero (established, [mace] 140).
  The status table resets status bit 1, which the alias mirrors at bit 9, to
  one (established, [mace] 142). The two tables conflict on bit 9 after reset.
  Which level the silicon takes is unknown; the model takes the status table's side (bit 9 reads 1), a model
  choice, and the same status read would settle it.
- The reset behaviour of the external device clock line at power-up is
  unknown.

## Data format and byte order

- Every register is a 64-bit word on the big-endian CRIME-MACE bus (established, [mace] 170, section 10.1.1.1). The
  transmit and receive buffers use the low byte of the word, and the receive word's bits 15:8 repeat the status
  byte (established, [mace] 140 and 142).
- On the wire a byte is sent least significant bit first with odd parity (see Address map and serial frame), so
  bit order inside the buffers is the byte's natural order and no swap exists.

## Bring-up sequence

The specification gives no start-up sequence (its procedure sections are placeholders, [mace] 142). Software does:

- Linux `maceps2_open` (software expectation): write control with the clock-inhibit-after-transmit and reset bits
  (`0x21`), wait 100 microseconds, then write control with receive clock enable, transmit enable and receive
  interrupt enable (`0x1a`). It never sets the transmit interrupt enable.
- IRIX `pckm_attach` and `pckm_enable_interrupt` (software expectation): read the peripheral controller's ring-base
  register to set a revision flag (see Revision differences), set the receive
  interrupt enable (bit 3) on both ports and add the keyboard and mouse request bits to the MACE ISA interrupt mask.
- NetBSD `macekbc` follows the send sequence above and waits for transmit-buffer-empty (software expectation).

## DMA

Not covered by a ring: the peripheral controller's eight ring buffers serve audio and serial channels only
(established, [mace] 122, table 52, and table 60), and the PS/2 chapter defines no DMA control. Every byte moves by
programmed I/O.

## Error behaviour

- Status bit 6 is the parity error flag and bit 7 the framing error flag (established, [mace] 142). The text does not
  say what is done with a frame that has an error, whether it is stored in the receive buffer, or when the flags clear
  (unknown).
- IRIX counts the flags in its interrupt path and either reinitialises both ports or prints a message, and never
  clears them itself (software expectation, see the send and reply section above). Linux ignores both flags and hands
  every received byte up (software expectation, `maceps2.c`).
- Writes while the transmit buffer is busy are not defined by the specification (see Unknown).

## Revision differences

- The specification (revision 2.0) describes one PS/2 interface and its PS/2 chapter has no revision notes
  (established for the document, [mace] 139 to 142).
- IRIX tests bit 4 of the peripheral ring-base register at attach and calls the result a MACE revision. With the flag
  set, a set status bit 6 on a reply byte makes it discard the byte and resend. With the flag clear, it rebuilds the
  receive byte from the buffer shifted right by one and status bit 6 as bit 7 (software expectation; see
  [the MACE page](../mace/README.md#what-identifies-the-chip-and-its-revision) for the open question about that bit).
- The driver's comment (software expectation) is the only account of what differs: a first-revision part mis-frames the
  receive byte as above. Which MACE revisions take each path, and whether the part really behaves so, is unknown; would be
  settled by a PS/2 register capture from a first-revision O2 or a MACE 1.0 specification (not held). Linux and NetBSD
  read status only for receive-full and transmit-empty and take no revision path.

## Timing and ordering

- The auxiliary device polls the clock at 100 microsecond intervals, so a clock-enable change needs at least that
  settling time (established, [mace] 141). Software uses 100 microseconds after the control write of zero (see send
  sequence), polls status every 2 to 10 microseconds for idle (IRIX, NetBSD) or 50 microseconds (Linux), and every
  250 microseconds for a reply (IRIX) (software expectation).
- The clock period and bit timing are not published (see Unknown).

## Errata and driver workarounds

- The specification has no PS/2 bug list; its only bug list covers the PCI host bridge of revision 0 ([mace] 167).
- IRIX's revision-flag branch (Revision differences) is the one revision-dependent workaround. Linux and NetBSD add none
  (software expectation).

## Board wiring

- The keyboard bank is at `0x1f320000` and the mouse bank at `0x1f320020`; the interrupt requests are ISA status bits
  9 and 11, which join CRIME slot 5 (established, [mace] 125, 179 and 181). Linux binds them to its keyboard and mouse
  interrupt numbers (software expectation).
- Both external connectors are 6-pin mini-DIN with the same pinout: pin 1 data, pin 3 ground, pin 4 +5 V power, pin 5
  clock, pins 2 and 6 reserved (established, SGI *O2 Workstation Hardware Reference Guide*, 007-3275-002, 1996,
  appendix A, table A-4, printed page 184). The data and clock are the open-collector lines of the port.
- Unknown: the pull-up resistors and where the clock-enable output gates the clock line on the board; would be
  settled by an O2 motherboard schematic (not held; no held guide shows the board circuit).

## Unknown

- The clock frequency and the bit-level timing of the serial stream.
- The length of the transmit-enable timeout. The IRIX 20834-poll idle wait is
  the driver's patience, not the part's timeout.
- What a narrower access than 64 bits does, and what a read or write in the
  wrong direction does.
- When the parity and framing error flags are cleared.
- The reset level of the transmit-empty bit at power-up (see Reset).
- Revision-specific reset behaviour of the port.
- How an interrupt is acknowledged. The specification folds the transmit-empty
  and receive-full causes into one request bit per device and does not say how
  software tells them apart or clears them.
- What happens to a byte that arrives while one is waiting, and what a transmit
  write does while the buffer is busy. The specification's procedure sections do
  not give these and no driver read here depends on either. Smallest test: with the
  keyboard attached, leave the receive buffer full (type a key, do not read), then
  type a second key, read the buffer and Status twice, and write the Transmit
  Buffer twice in a row with a status read between; record what each read returns.
  Receive-full clearing on the read is a software expectation above.
- What happens when reset is asserted during a frame in flight.
- Whether a register or width the specification does not define causes a bus
  error. The specification defines no fault for these accesses.
- The host's inhibit and resume sequence on the clock line, as a hardware
  contract. The send sequence of two drivers is above; the IBM PS/2 electrical
  or protocol source that would confirm it is not in the repository.
