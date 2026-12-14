# mace_i2c

MACE two-wire bus interface: the configuration and reset register, its alias, the control and status register and the data register. Offsets are from the block base (constant BASE).

Source: published MACE 2.0 I/O ASIC specification (printed pages 149 to 151 and 181).

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).

Also searched as: MACE I2C, two-wire bus, IIC, the video-port I2C master, the bus the PROM uses to set up the video decoder and encoder, VINO I2C.

Page numbers below are printed pages of the MACE I/O ASIC Specification, chip revision 2.0, July 16 1996. The shipped IRIX driver's detailed register walk is in [the MACE video page](../mace_video_out/mace-video.md#two-wire-bus-interface); this page gives the behaviour.

## Reset values

Established (pages 150 and 151, tables 77 to 79): control and status bits 0 to 7 reset to 0; data resets to 0; configuration bits 0 to 3 reset to 0 and bits 4 and 5, the sampled data and clock lines, have no fixed reset value (marked X). The configuration alias at `+0x08` shows the same bits; its reset is not given separately. A warm entry is not a cold reset: the shipped register test resets the block through configuration bit 0 first and then expects zeros (software expectation, the standalone diagnostic).

## Bring-up sequence

Established (page 149): to transmit, software reads control bit 0 (not idle); if the bus is idle it goes straight to sending, otherwise it writes 0 to bit 0 to request the bus and waits for idle, giving up after 400 microseconds. It then writes 0 to the direction bit for a write, sets the last-byte bit (0 for the last byte, 1 for more) and writes each byte to the data register, and reads the status bits afterwards for failure. A byte is sent by the write to the data register; a read cycle is started by reading it.

Software expectation (IRIX video driver and PROM, read in full): the driver first writes configuration bit 0 to reset the interface, waits, then writes bit 1 for 400 kHz or 0 for 100 kHz. A register write is control `0x5` and the chip address, wait for transfer done and acknowledge, the register number, control `0x1` and the data byte. A register read is a write of the address and register number, the address again with the read bit, control `0x3`, wait, read the data register, control `0x0`. It polls transfer status up to 200 times between bytes. The PROM does the same in its video timing set-up ([PROM page](../../platforms/ip32/prom-firmware-video-i2c.md#the-mace-i2c-controller-as-the-code-drives-it-established-for-the-bits-tested)).

Unknown: how to issue a repeated START; the specification's procedure releases the bus between transfers and gives no combined write then read. Would be settled by a real O2 bus trace of the IRIX register read, or the MACE hardware description.

## Byte order

Established (page 170): the CRIME to MACE link is big-endian 64-bit. Established (page 150): every register is 8-byte spaced; configuration holds bits 5:0, control bits 7:0 and data bits 7:0. Software expectation: IRIX reaches the block with doubleword loads and stores, so a register's value sits in the low byte of the 64-bit word, i.e. byte 7 on the big-endian bus (inferred from that use). Unknown: what a narrower access does and whether a halfword or byte access reaches the same register; would be settled by a read of `0x1f330017` against `0x1f330010` on hardware, and no held code does it.

The Linux header places control and data at `+0x08` and `+0x10`; the specification and IRIX place them at `+0x10` and `+0x18`. No Linux driver reads the structure ([MACE coverage](../mace/coverage.md#linux-i2c-offsets-no-conflict-the-structure-is-unused-established)).

## Error behaviour

Established (page 150): control bit 5 reads 1 when no acknowledge was received for the last byte, bit 7 reads 1 for a bus error, bit 4 reads 1 while a transfer is in progress. The specification says collision (arbitration loss) detection is in hardware, and that address recognition, retry after a collision and remote reset are not (page 149). No interrupt reports any of them.

Software expectation (IRIX driver): after each byte it waits for bit 4 to clear, then bit 5 to read 0, up to 200 polls, and returns a distinct code on poll timeout and on a bus error; before a transfer it checks bit 7.

Unknown: which condition sets bit 7 (arbitration loss, a stuck line or a protocol error) and when bits 5 and 7 clear; would be settled by the MACE hardware description or a bus test with a deliberately stuck data line. The specification gives no cause or lifetime.

Unknown: the data register text says a write starts a write cycle "if bit 1 of the control register is 1" but the control table says bit 1 set means read. The write case is the only disagreement. This page follows the control table (0 write, 1 read); it would be settled by a hardware write with bit 1 set.

## Timing and ordering

Established (pages 149 and 151): standard mode is 100 kHz and fast mode 400 kHz, selected by configuration bit 1; the 400 microsecond idle wait above; the interface is two 8-bit registers (page 149). The VINO Design Specification (099-8937-001 version 2.0, printed page 13), whose interface this block is stated to match, has a data access trigger one single-byte transfer with no queue and completion found by polling; that carries over to MACE by the page-149 statement (inferred). The MACE text gives no clock-by-clock phase for status changes. Control bit 2 held at 1 keeps the bus for the next byte; 0 on the final byte releases it. Writing 0 to bit 0 forces idle and writing 1 has no effect.

Unknown: how many bus clocks after a data write bit 4 rises, and whether it always rises before software's first poll; would be settled by a bus trace. IRIX's wait only waits while the bit is already high.

## Revision differences

Established (page 151): the configuration register's four writable bits (reset, fast mode and the two pin overrides) are marked new extensions over the VINO interface, which this block is described as functionally identical to (page 149). Control and data match VINO's (page 150). Unknown: any difference between MACE 1.0 and 2.0 in this block; would be settled by a MACE 1.0 specification or a hardware read. The bug list on page 167 covers only the PCI host bridge.

## Software expectations

IRIX video and audio drivers and the PROM use control and data as above; the audio driver reaches the same bus ([video page](../mace_video_out/mace-video.md#two-wire-bus-interface)). The standalone register test and its pass criteria are in [the same section](../mace_video_out/mace-video.md#the-register-test-in-the-standalone-diagnostics). Linux has no driver for this block; the Linux SGI I2C code drives the Indy VINO controller.

## Errata and driver workarounds

No erratum is published for this block. Driver behaviour: the IRIX reset routine returns without writing when a driver flag is set; the transfer loops use bounded polls (200) rather than waiting forever. The data register disagreement above is a specification inconsistency, not a workaround.

## Board wiring

The specification says the chip has two I2C interfaces for external codecs (page 149), but prints one register set and one SD/SC pin pair; whether a second bus exists is unknown, and would be settled by the MACE pin list or an O2 schematic. On the O2 the PROM and IRIX address two chips on this bus, at 8-bit write addresses `0x48` (registers 0 to 0x1f) and `0x88` (registers 0x3a to 0x7d) (software expectation, [PROM page](../../platforms/ip32/prom-firmware-video-i2c.md#the-chips-and-tables-inferred-meaning-established-layout)); that they are the video decoder and encoder is inferred from the Visual Workstation's [SAA7111A](../saa7111/README.md) and [SAA7121](../saa7121/README.md) at the same two addresses. The GBE display buses are separate and are on [the GBE page](../gbe/README.md).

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
