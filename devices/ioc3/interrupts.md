# IOC3 interrupts: the two outputs and how each status bit is acknowledged

What the chip raises, what software writes to quiet it, and the evidence for each bit. Register offsets and the routine-level
reading of IRIX's enable path are on [the chip page](README.md#interrupt-registers-0x1c-0x20-0x24-established); the Ethernet
block's own status and enable pair (`0xf4`, `0xf8`) is in [ethernet.md](ethernet.md#mac-control-and-interrupt-bits).
Ratings are the six in [AGENTS.md](../../AGENTS.md). A driver is established, not a measurement of the chip, and
no IOC3 specification is held.

## Two outputs, not one

The chip does not advertise itself as a PCI multifunction device, so nothing in configuration space says it has two interrupt
outputs. OpenBSD 7.9's `sys/arch/sgi/pci/ioc.c` (pin `2df91d80c10`, lines 391-445) says so in a comment and acts on it.
**Established.**

- The Ethernet block uses PCI interrupt pin A, with a handler at network priority.
- The SuperIO block (serial, parallel, keyboard and mouse, the real-time pulse pins) uses a second pin with a handler at
  terminal priority: pin D for an on-board chip that also has Ethernet, pin B for an add-in chip that has Ethernet, pin A for a
  chip with no Ethernet.
- Mainline Linux likewise registers a second interrupt for the base I/O boards instead of sharing one (`drivers/mfd/ioc3.c`).
- The `0x1c` status register has no Ethernet bit, which is the register-level reason the two outputs are separate.

Which Bridge input the second output reaches is a board property, in [boards.md](boards.md#which-functions-a-board-enables-and-which-bridge-input-its-superio-interrupt-uses).
For the on-board chip OpenBSD uses the index of the first empty slot directly (devices 0 to 2 occupied, so input 3 on an
Origin 200), and Linux reaches the same input through its per-board override keyed on the board part number read over the
Bridge one-wire. The two guests agree for that board, so a model needs no divergence between them. **Established**;
the physical wiring stays **unknown**, as boards.md records.

Each output is a level. The SuperIO output asserts while any bit is set in both the status register and the enable mask and
drops when the intersection empties, so it follows every write to either register and every event that sets or clears a
status bit (the IP27 and IP35 builds of IRIX AND `0x1c` with their own shadow of the enabled bits; the IP30 build and the source's other branch AND it with a read of `0x20`; established).

The two enable addresses are one mask behind two aliases: write-one-to-set at `0x20`, write-one-to-clear at `0x24`. IRIX (the IP30 build's pending routine and the source's other branch) and Linux read
the set address, so it reads back the live mask (established). No source reads the clear address for its value, so what `0x24` returns is **unknown**;
it would be settled by a read on hardware. The pin-control set and clear pair (`0x34`, `0x38`) is the same shape and no
driver reads either for its value either (an Octane2 reads the control word at both, see [Octane2 register reading](README.md#octane2-register-reading)): OpenBSD reads the set address once, straight after writing the MicroLAN enable
bit, and discards the result (`ioc.c` lines 193-195), which reads as a flush of a posted write (inferred). Returning the live
word from all four addresses is the conservative reading, because a driver that samples the mask breaks if they return
zero and none depends on reading zero.

## Writing the status register acknowledges

The status register is not read-only. Evidence that a written one clears a latched bit, each **established**:

- The IP30 standalone register diagnostic's table lists the register with a writable mask of `0xffffffff` and a default of 0
  (IRIX 6.5.7 source, the IP30 diagnostic's IOC3 register header, lines 67-69). Reset value 0 is therefore also the table's value
  (the table's defaults were not shown to be measured; see the chip page's reset section).
- The IRIX core driver writes all ones to it at attach (the kernel's IOC3 core driver, line 586), and the SN0 serial diagnostic writes
  `0xffffffff` (the PROM library's serial diagnostic, line 554).
- The IRIX PS/2 driver writes the keyboard bit (`SIO_IR_KBD_INT`) to it in three places, each immediately before enabling the
  source (the kernel's IOC3 PS/2 driver, lines 482, 874 and 1099); its comments call the write clearing and acknowledging.
- The IRIX parallel driver writes the two DMA-context bits (`SIO_IR_PP_INTA`, `SIO_IR_PP_INTB`) directly to clear them
  (the kernel's parallel-port driver, lines 1420 and 1458).
- OpenBSD 7.9 writes the register's own read-back value into it at attach (`ioc.c` lines 382-385, after clearing the enables)
  and writes the serviced bits back before re-enabling them in its handler (lines 794-798). The idiom only makes sense for
  write-one-to-clear.

OpenBSD's SuperIO handler, as a sequence to test against: read status and enable, AND them and return if empty; write the
pending bits to the clear address; for each sub-device with pending bits run its handler, then write those bits to the
status register and to the set address (`ioc.c` lines 774-803). OpenBSD enables only the serial pass-through bit for each
port and lets its 16550 driver work the byte-wide registers (`ioc_intrbits`, lines 728-742), so a working pass-through path
is enough for an OpenBSD console without any of the DMA ring engine. **Established.**

## Which bits a write clears

Mainline Linux states the split for the bits it handles. `drivers/mfd/ioc3.c` (Linux `db2ddb871435`, lines 28-33 and 81-85)
defines a level mask holding exactly serial port A at bit 6 and serial port B at bit 15, installs the level handler for those
two and the edge handler for every other source, keyboard bit 22 included. IRIX independently writes bit 22 to acknowledge it.

| Bits | Behaviour | Rating and basis |
|---|---|---|
| 6, 15 (serial pass-through) | Follow the 16550's interrupt output; a write cannot clear them. The real acknowledge is the 16550 register read the `com` driver performs | **Established**, stated outright by Linux's level mask |
| 22 (keyboard and mouse) | Latched; write-one-to-clear | **Established**: Linux's edge handler, IRIX writes it to acknowledge |
| 18 (parallel pass-through) | Follows its sub-block's level like the serial pass-throughs | **Inferred** from the order of operations in IRIX's parallel driver, which quiets the port's own service interrupt (extended control register) before writing this bit, the step a latched bit would not need; OpenBSD's serial path follows the same order. No header states it |
| 19, 20 (parallel DMA contexts) | Latched; written directly to clear | **Established**, the parallel-port driver as above |
| 0, 9 (transmit ring empty) | Level: set while ring DMA is on and nothing is left to send; a write can clear the bit without the handler seeing it | **Inferred** from the Linux ring-serial driver (`drivers/tty/serial/ioc3_serial.c` in the `linux-mips` tree at `c9bace5bce3e`, lines 1448-1464, 1577-1581 and 1603: its race comment says the bit may be cleared by a write, it reloads the pending word after a call that may have written, and it stops the bit by masking it). Whether the part gates it on ring DMA is **unknown** |
| 2, 11 (receive high water) | Level: follows whether the receive ring holds the mark's worth of entries; falls when software consumes below the mark | **Inferred**: IRIX 6.5.30's ring console enables it and never writes a one to it, which only works if it falls by itself (measured on an emulated machine, not hardware) |
| 1, 10 (receive ring full) | Level or latch not known | **Unknown**; no guest we run enables it; would be settled by enabling it on hardware with a full ring and reading it after software makes room |
| every other bit | Latched; write-one-to-clear | **Inferred**: nothing contradicts it and nothing states it |

The `SIO_IR_SRC_A_RX_FULL` description in `registers-extra.toml` calls receive ring full a level; no source backs that, so follow this table.

A write of a one to a level-following bit does nothing and the bit follows its source.

Bit meanings from bit 0: transmit ring empty, receive ring full, receive high-water, receive timer expired, carrier-detect
change, clear-to-send change, 16550 pass-through, explicit transmit completion, DMA PCI error for serial port A; bits 9 to 17
repeat them for port B; 18 to 21 are the parallel pass-through, two DMA contexts and a PCI error; 22 is the shared keyboard
and mouse; 27 the real-time output pulse and 28 the real-time input pulse (`SIO_IR_*`, IRIX header).
