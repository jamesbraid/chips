# mace_i2c

MACE two-wire bus interface: the configuration and reset register, its alias, the control and status register and the data register. Offsets are from the block base (constant BASE).

Source: published MACE 2.0 I/O ASIC specification (printed pages 149 to 156, 181, and the pin list on pages 186 and 195; pages 151 to 156 carry the example source of the bus engine, described in [Engine behaviour](#engine-behaviour-from-the-specifications-example-source)).

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).

Also searched as: MACE I2C, two-wire bus, IIC, the video-port I2C master, the bus the PROM uses to set up the video decoder and encoder, VINO I2C.

The transaction shapes the O2 A/V module's chips see from the IRIX video driver are on [MACE I2C on the O2 A/V module](av-module.md).

Page numbers below are printed pages of the MACE I/O ASIC Specification, chip revision 2.0 (cover dated May 31, page footers July 16 1996). The shipped IRIX driver's detailed register walk is in [the MACE video page](../mace_video_out/mace-video.md#two-wire-bus-interface); this page gives the behaviour.

## Reset values

Established (pages 150 and 151, tables 77 to 79): control and status bits 0 to 7 reset to 0; data resets to 0; configuration bits 0 to 3 reset to 0 and bits 4 and 5, the sampled data and clock lines, have no fixed reset value (marked X). Established (page 150, table 76): `+0x08` is labelled reserved, typed RW, bits 5:0, and described as an alias of the configuration register, so it reads and writes the same bits and has the same reset. No held software touches it. A warm entry is not a cold reset: the shipped register test resets the block through configuration bit 0 first and then expects zeros (established, the standalone diagnostic).

The specification gives configuration bit 0 as a level, "reset active" when 1 and inactive when 0 (page 151, table 79), and does not say whether the engine acts on the level or on the rising edge. It also does not say what a reset through bit 0 leaves in the other configuration bits (fast mode, overrides): the standalone test requires control to read zero afterwards, does not read data, and writes configuration to 0 before the reset, so it says nothing about whether the reset clears bits 3:1 (unknown). Settled by writing configuration bits 3:1, pulsing bit 0 and reading the register back, on a part. The same test never writes bit 0 back to 0, and then sets and clears control bits 1 and 2 and configuration bits 1 to 3 with read-back: software expects the registers to stay writable while bit 0 is 1 (established as the test's expectation, IRIX 6.5.7 source and the [6.5.30 test](../mace_video_out/mace-video.md#the-register-test-in-the-standalone-diagnostics)). The QEMU model takes the rising edge of bit 0 as the reset, clears control and data, and clears configuration only on a cold reset; that is a model choice, not a hardware fact.

## Bring-up sequence

Established (page 149): to transmit, software reads control bit 0 (not idle); if the bus is idle it goes straight to sending, otherwise it writes 0 to bit 0 to request the bus and waits for idle, giving up after 400 microseconds. It then writes 0 to the direction bit for a write, sets the last-byte bit (0 for the last byte, 1 for more) and writes each byte to the data register, and reads the status bits afterwards for failure. A byte is sent by the write to the data register; a read cycle is started by reading it.

Established (IRIX video driver and PROM, read in full): the driver first writes configuration bit 0 to reset the interface, waits, then writes bit 1 for 400 kHz or 0 for 100 kHz. A register write is control `0x5` and the chip address, wait for transfer done and acknowledge, the register number, control `0x1` and the data byte. A register read is a write of the address and register number, the address again with the read bit, control `0x3`, wait, read the data register, control `0x0`. It polls transfer status up to 200 times between bytes. The PROM does the same in its video timing set-up ([PROM page](../../software/firmware/ip32/prom-firmware-video-i2c.md#the-mace-i2c-controller-as-the-code-drives-it-established-for-the-bits-tested)).

Established (pages 151 to 156, the example source): the engine has no repeated START. After an acknowledged byte with the hold bit set it waits for the next byte and sends it with no new START, and any other end of a byte goes to STOP, so a write followed by a read is two separate transactions. The configuration-register extensions (fast mode, pin overrides) are not in that source, and no control or configuration field asks for one (tables 77 and 79). Unknown: whether the revision 2 silicon ever issues one; IRIX's register read releases the bus after the register number, so it shows a STOP by design. Would be settled by a bus trace of a byte sent with hold set, then a control rewrite and a second byte. The QEMU model is an untimed functional approximation of this engine: it completes each data byte synchronously, has no repeated START, no wire timing, no sampling of the lines (bits 4 and 5 of configuration are not driven from the bus) and rejects the pin overrides. It is not a hardware statement; a bus trace of a write followed by a read, and a read of configuration bits 5:4 with a slave holding a line low (the part should read 0, table 79), would tell the model from the part.

## Byte order

Established (page 170): the CRIME to MACE link is big-endian 64-bit. Established (page 150): every register is 8-byte spaced; configuration holds bits 5:0, control bits 7:0 and data bits 7:0. Established: IRIX reaches the block with doubleword loads and stores, so a register's value sits in the low byte of the 64-bit word, i.e. byte 7 on the big-endian bus (inferred from that use). Unknown: what a narrower access does and whether a word, halfword or byte access reaches the same register; would be settled by a read of `0x1f330017` against `0x1f330010` on hardware. The standalone diagnostic's header defines 32-bit accessors at the register address plus 4 (IRIX 6.5.7 source), but the diagnostic does not use them.

The Linux header places control and data at `+0x08` and `+0x10`; the specification and IRIX place them at `+0x10` and `+0x18`. No Linux driver reads the structure ([MACE coverage](../mace/coverage.md#linux-i2c-offsets-no-conflict-the-structure-is-unused-established)).

## Error behaviour

Established (page 150): control bit 5 reads 1 when no acknowledge was received for the last byte, bit 7 reads 1 for a bus error, bit 4 reads 1 while a transfer is in progress. The specification says collision (arbitration loss) detection is in hardware, and that address recognition, retry after a collision and remote reset are not (page 149). No interrupt reports any of them.

Established (IRIX driver): after each byte it waits for bit 4 to clear, then bit 5 to read 0, up to 200 polls, and returns a distinct code on poll timeout and on a bus error; before a transfer it checks bit 7.

Established (pages 151 to 156, the example source; see [Engine behaviour](#engine-behaviour-from-the-specifications-example-source)): bit 7 is set when, while the engine is sending a bit, the data line read back differs from the bit it drives; it stays set until force idle (control bit 0 written 0) or reset clears it. Bit 5 is the acknowledge slot's data-line level, so 1 means no acknowledge. It is set to 1 on every state-clock while force idle is active (which includes the first after a reset), and loaded from the data line at each acknowledge slot. A stuck line that does not make the read-back differ is not detected. That the final silicon behaves as the example source is inferred: it is the VINO-identical core without the fast-mode and override logic.

Established: the control table's sense is the one to build (0 write, 1 read); the IRIX video driver and the PROM send every byte with bit 1 clear. The data register text says a write starts a write cycle "if bit 1 of the control register is 1"; the VINO Design Specification carries the same sentence beside the same control table (099-8937-001 version 2.0, tables 21 and 22, printed pages 24 and 25), so it is inherited wording. The example source latches every data write as a byte to send whatever the direction bit says; with the direction set to read it sends all ones, so a write with bit 1 set does not start a different cycle (established as the source's behaviour, inferred for the silicon). Unknown: what the silicon does on a data write with bit 1 set; would be settled on a part by doing one and watching the bus.

## Timing and ordering

Established (pages 149 and 151): standard mode is 100 kHz and fast mode 400 kHz, selected by configuration bit 1. These are the specification's stated rates for the silicon and govern this page; the roughly 65 kHz that the example source's divider gives (see [Engine behaviour](#engine-behaviour-from-the-specifications-example-source)) is that older core's rate, which has no fast-mode logic. Unknown: whether the silicon's divider, or its input clock, differs from the example source so that standard mode really is 100 kHz; would be settled by measuring the clock-line period on an O2 in each mode. The interface is two 8-bit registers (page 149). The VINO Design Specification (099-8937-001 version 2.0, printed page 13), whose interface this block is stated to match, has a data access trigger one single-byte transfer with no queue and completion found by polling; that carries over to MACE by the page-149 statement (inferred). The MACE text gives no clock-by-clock phase for status changes. Control bit 2 held at 1 keeps the bus for the next byte after an acknowledged sent byte; 0 on the final byte releases it. A received byte always ends in STOP (the engine never drives acknowledge, see Engine behaviour), so hold has no effect on a read. Writing 0 to bit 0 forces idle and writing 1 has no effect.

Established (example source): bit 4 rises from the data write strobe itself, so it is already high when software's first poll follows the write, and falls when the byte and its acknowledge phase finish, or, for a read, when the received byte is ready. IRIX's wait only waits while the bit is already high.

## Engine behaviour from the specification's example source

Established as the content of the specification (pages 151 to 156, July 16 1996, the example source of the bus engine); inferred where it is applied to the revision 2 silicon, because the source has no configuration register, pin override or fast-mode logic ("speed" is only named in a port comment). It is the engine shared with the Indy VINO controller.

- **Clock.** A counter divides the input clock by 128 to make the state clock, and each bit takes four states, so the bit rate is the state clock divided by four. At a 33.3 MHz input that is about 65 kHz, close to the 64 kHz the VINO specification gives; it does not match the 100 kHz and 400 kHz of the MACE text, and which governs the silicon is covered under [Timing and ordering](#timing-and-ordering). The 33.3 MHz is the MACE PCI clock ([timer page](../mace_timer/README.md), established there); that this block's engine runs from it is inferred. Unknown: how fast mode (configuration bit 1) changes this; the source has no such logic.
- **Byte sequencing.** A byte read starts when the direction bit is set to read, not when data is read. A read of the data register then returns the byte already fetched and starts the next read cycle while the direction stays read, which matches the data register's "a read initiates a new read cycle". A data write is latched whatever the direction; with the direction set to read the bits sent are all ones.
- **START and STOP.** START is generated only from idle with both lines high and a byte waiting. The engine waits for the clock line to be high before each bit, so a slave holding the clock low delays it (clock stretching is honoured).
- **Acknowledge.** The master never drives the data line low in the acknowledge slot, so after a received byte it sees the line high and ends in STOP; a read is one byte per transaction. After a sent byte, a slave acknowledge with the hold bit set keeps the bus and waits for the next byte; no acknowledge, or the hold bit clear, sends STOP, so a NACK ends the transaction even with the hold bit set.
- **Force idle and reset.** Reset or writing 0 to control bit 0 sets force idle at once, releases both lines and returns the engine to idle without generating a STOP. Force idle clears on a state clock once the byte sequencer and bit machine are both idle. Reset clears the received byte, and the acknowledge status reads 0 only until the first state clock, when force idle sets it to 1.
- **Bus error.** After a read-back mismatch the machine stays in the error state until force idle or reset.
- **Data read value.** The received-byte register takes the data line level at the sampling point of every bit, including bits the engine itself sent, so a data read after a write returns what was seen on the bus.
- **Status bits.** Control bit 0 is 1 whenever the bit machine is not idle. Bit 4 is 0 only when a read byte is ready and not yet read, or when a write byte has been taken and none is pending; otherwise 1. That the example source's outputs are the Table 77 bits is inferred from their meanings.

## Revision differences

Established (page 151): the configuration register's four writable bits (reset, fast mode and the two pin overrides) are marked new extensions over the VINO interface, which this block is described as functionally identical to (page 149). Control and data match VINO's (page 150). Unknown: any difference between MACE 1.0 and 2.0 in this block (the IRIX 6.5.7 PROM's two-wire code and standalone two-wire test check no revision); would be settled by a MACE 1.0 specification or a hardware read. The bug list on page 167 covers only the PCI host bridge.

## Software expectations

Established (IRIX 6.5.7 source, the Indy VINO video diagnostic, which drives the same two-register interface): reading a register of the VINO camera controller is force bus idle, control `0x5` (hold set and write direction; bit 0 is written one, which has no effect), the chip address (`0x56`, or `0xae` for the other camera type) and a wait for transfer done and acknowledge, the register number (`0x0e` is the version register) and the same wait, control `0x0` and force idle, control `0x5`, the chip address with bit 0 set, control `0x3` and a wait for transfer done, then one data read and control `0x0`; the diagnostic expects `0x10` from the version register. NetBSD's `macereg.h` (lines 75 to 85) names the two-wire aperture and OpenBSD's `macebus.h` (lines 30 to 121) declares the block's placement; neither defines a second controller or an endpoint (established). IRIX video and audio drivers and the PROM use control and data as above; the audio driver reaches the same bus ([video page](../mace_video_out/mace-video.md#two-wire-bus-interface)). The standalone register test and its pass criteria are in [the same section](../mace_video_out/mace-video.md#the-register-test-in-the-standalone-diagnostics). Linux has no driver for this block; the Linux SGI I2C code drives the Indy VINO controller.

## Errata and driver workarounds

No erratum is published for this block. Driver behaviour: the IRIX reset routine returns without writing when a driver flag is set; the transfer loops use bounded polls (200) rather than waiting forever. The data register disagreement above is a specification inconsistency, not a workaround.

## Board wiring

Established: there is one bus. The chapter says the chip has two I2C interfaces for external codecs (page 149), but the pin list has a single set, data out and in (`IICDout_N`, `IICDin_N`) and clock out and in (`SCLO_N`, `SCLI_N`) (pages 186 and 195), and there is one register block (pages 150 and 181). Each line having separate out and in pins means the open-drain driver is off chip (inferred). On the O2 the PROM and IRIX address two chips on this bus, at 8-bit write addresses `0x48` (registers 0 to 0x1f) and `0x88` (registers 0x3a to 0x7d) (established, [PROM page](../../software/firmware/ip32/prom-firmware-video-i2c.md#the-chips-and-tables-inferred-meaning-established-layout)); the chip at `0x48` is a video decoder numbered 7111 and the one at `0x88` a video encoder numbered 7185 (established, IRIX 6.5.7 source, the IP32 PROM's chip tables), taken to be the Philips SAA7111 and SAA7185 (inferred). The [SAA7111A](../saa7111/README.md) page covers the decoder family. The GBE display buses are separate and are on [the GBE page](../gbe/README.md).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | Not applicable: the specification defines no interrupt for this block. The peripheral interrupt status table (printed page 125, bits 0 to 31) and the sixteen-slot CRIME interrupt map (page 179) list no two-wire source, and the two-wire chapter (pages 149 to 151) describes only polled status bits |
| DMA and descriptor formats | Not applicable: the block is a programmed I/O byte interface with one data register and no bus master (page 149) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: the bus carries register bytes, no pixel data |
| algorithms | Not applicable: the block has no filter, hash or CRC; only a byte shifter |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at eae4dce72f20 on 2026-12-24: 1 gaps fixed, 6 hardware-only, 16 model approximations listed below.

- Reset: the model resets on the rising edge of configuration bit 0 and keeps configuration bits 0 and 1 as written through that warm reset; only a cold reset clears them. Partial: whether a reset through bit 0 clears configuration bits 3:1 on a part.
- Configuration reads: bits 5 and 4 read 1 whenever the read succeeds, and the read fails while a transfer owns the bus. Partial: whether bits 5:4 read 0 with a slave holding a line low.
- Pin overrides: a configuration write with bit 3 or 2 set fails with a bus error and sets the sticky error; no line is driven.
- Timing: no wire timing, and the fast-mode bit is stored with no effect. Partial: whether standard mode runs at 100 kHz on the silicon.
- Repeated START: none. A DATA read after a write-direction START fails with a bus error and a STOP. Partial: whether revision 2 silicon issues a repeated START.
- Force idle: writing control bit 0 as 0 on an owned bus ends the transfer through the bus end-of-transfer call; the page's engine releases the lines with no STOP.
- Acknowledge status: bit 5 reads 0 after reset, force idle leaves it unchanged, and it is not loaded from the line after a received byte, where the page's engine sets it to 1 under force idle and loads the data line at each acknowledge slot.
- Transfer busy: bit 4 is set only while the model is busy inside an access, so a guest never reads it as 1.
- Read-ahead: a DATA read fetches its byte at the read, not from an earlier read cycle.
- Hold on receive: with hold set, the next receive acknowledges the previous byte and the transfer continues. A control write with direction receive, hold clear and bit 0 set, while an acknowledge is pending, ends the transfer.
- NACK with hold: a NACK on an address or a sent byte keeps the selection when hold is set.
- Bus error: bit 7 is set by DATA protocol misuse, a refused override write, an incompatible endpoint or a failed bus call, never by a read-back mismatch, because the lines are not sampled.
- DATA write with the direction bit set to read: refused as a protocol misuse with a bus error, where the example source latches the byte. Partial: what the silicon does with such a write.
- Access width: any access other than an aligned doubleword is a bus error with no side effect. Partial: whether a narrower access reaches the register on a part.
- Revision: the model implements revision 2.0 only. Partial: any MACE 1.0 difference in this block; a library search for a 1.0 specification returned no hit.
- Endpoints: no machine maps the block, and the only endpoint is the qtest fixture, which stands for no O2 part. The decoder at 0x48 and the encoder at 0x88 are not modelled.
