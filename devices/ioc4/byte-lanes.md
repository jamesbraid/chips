# IOC4 byte lanes: where byte-wide registers sit for a big-endian and a little-endian host

Question. Which IOC4 registers depend on the byte lane a processor access uses, and how does a little-endian
processor reach them when the shipped IRIX code on a big-endian processor uses plain offsets? Ratings follow
[AGENTS.md](../../AGENTS.md): **software expectation**, **inferred**, **unknown** (established is kept for a hardware specification page, a capture or a measurement; none held for the IOC4 chip). **Observed** and **approximation** are as in [AGENTS.md](../../AGENTS.md). No source here measures a lane on silicon.

## Short answer

| Part of the BAR | Lane-dependent? | Big-endian host (IRIX, PROM, OpenBSD) | Little-endian host | Rating |
|---|---|---|---|---|
| UART blocks `0x380` to `0x39f` (byte registers) | yes | 16550 register `r` of UART `n` at `0x380 + 8n + r`, byte access | the same register at `0x380 + 8n + (r XOR 3)`, byte access | software expectation (layouts); inferred (the rule that fixes the lane) |
| Byte bus window `0x80000` to `0xfffff` (clock and NVRAM, see [the byte bus page](bytebus-clock.md)) | yes | natural offsets, byte access | offset XOR 3, byte access | software expectation for the big-endian side; the XOR inferred |
| ATA task file `0x100` to `0x11c` and device control `0x120` | yes, in a different way | each register is the low byte of a 32-bit slot (the data register the low halfword); IRIX loads the whole word and masks | byte access at the slot base `0x100 + 4i` (halfword for the data register), or a 32-bit access | software expectation (Linux accesses); inferred (lane) |
| Everything else (interrupt, control, GPIO, keyboard and mouse, serial ring, shadow, ATA DMA block, `0x24`) | no | 32-bit access at the plain offset | 32-bit access at the plain offset, value unchanged | software expectation as what both drivers do |

One rule covers the three lane-dependent rows. On a little-endian host a byte at address `a` reaches the lane that a
big-endian host reaches with `a XOR 3`, and a halfword the lane of `a XOR 2` (this is the PIC lane rule in
[the PIC page](../pic/facts-outside-census.md#processor-pio-byte-lanes-what-the-irix-6530-ip35-kernel-does) seen from the
other side). Apply it to a task-file register at big-endian byte `4i + 3` and it lands at `4i + 0`, which is where
SGI's Linux reads it (below). **Inferred**: no source states the rule for the IOC4.

On an Altix (SHub host, little-endian Itanium behind a PIC, base card or enclosure) shipped SGI Linux applies this rule through its register structures with plain loads and stores and no byte swap; see [the PIC page](../pic/facts-outside-census.md#processor-pio-byte-lanes-what-the-irix-6530-ip35-kernel-does) for the grades.

## 16550 registers: SGI's Linux layout against IRIX's (software expectation)

| 16550 register | IRIX offset in the UART block | SGI Linux field and offset | Relation |
|---|---|---|---|
| 0 receive buffer, transmit holding, divisor latch low | `+0` | `rbr`, `thr`, `dll` at `+3` | XOR 3 |
| 1 interrupt enable, divisor latch high | `+1` | `ier`, `dlm` at `+2` | XOR 3 |
| 2 interrupt identification, FIFO control | `+2` | `iir`, `fcr` at `+1` | XOR 3 |
| 3 line control | `+3` | `lcr` at `+0` | XOR 3 |
| 4 modem control | `+4` | `mcr` at `+7` | XOR 3 |
| 5 line status | `+5` | `lsr` at `+6` | XOR 3 |
| 6 modem status | `+6` | `msr` at `+5` | XOR 3 |
| 7 scratch | `+7` | `scr` at `+4` | XOR 3 |

Both layouts put UART `n` at `0x380 + 8n`. The Linux layout is the IRIX one with each group of four bytes reversed.

- IRIX side. The IRIX 6.5.30 development header `usr/include/sys/PCI/ioc4.h` declares the UART block in natural
  16550 order (receive, enable, identification, line control, modem control, line status, modem status, scratch) and
  gives the two clock constants (see [the UART clock page](uart-clock.md)). The IP35 kernel object agrees:
  `set_baud_ti` (`sio_ioc4.o` in `sduart.a`, sha256 `e68b526b...` for the archive, `0x83c`) reads line control at `+3`, sets
  its top bit, stores the divisor low byte at `+0` and the high byte at `+1`, and restores line control. The IP35 PROM
  6.210 serial set-up (`0x1fc45624`) does the same: `0x80` to `+3`, the divisor to `+1` and `+0`, then `+3` again, `0` to
  the enable register at `+1`, 3 to modem control at `+4` and 7 to FIFO control at `+2`. Software expectation (routines read in full).
- Linux side. SGI's Linux v5.3 `drivers/tty/serial/ioc4_serial.c` (`struct ioc4_uartregs`, lines 254 to 274) lists the
  eight bytes in the order line control, interrupt identification or FIFO control, enable or divisor high, receive or
  transmit or divisor low, scratch, modem status, line status, modem control. The 2.4 SN2 header
  `include/asm-ia64/sn/ioc4.h` (lines 572 to 591) has the same order. The driver reaches them with `readb` and `writeb` on the
  field addresses and no offset arithmetic (`ioc4_serial.c` lines 726 to 730, 851 to 872). Software expectation as what SGI's
  driver does on a little-endian host; Altix machines shipped with it.

Reading together (**inferred**): the chip's lane assignment is fixed. Register 3 (line control) is on the least
significant data lane and register 0 on the most significant, and the two hosts differ only in which address reaches a
lane. Under the PIC rule a big-endian byte at `a` and a little-endian byte at `a XOR 3` are the same lane, which is the
table above.

Cross-check, not a source: an out-of-tree Linux IP35 port branch (2015, commit `9f613a321ea0`) runs SGI's unmodified
`ioc4_serial.c` with Linux's little-endian field order on a big-endian processor. Its `mangle-port.h` XORs every byte
port offset with 3 and every halfword offset with 2 on that platform (`__swizzle_addr_b`, `__swizzle_addr_w`), which turns
the Linux offsets back into the IRIX ones. That is the same relation in the other direction. The branch's history
(commit `088c8133f37f`, "PIO accesses need mangling") shows it was brought up against hardware, but no test log is held,
so it counts as a software expectation.

## ATA task file and device control

- IRIX `ide.o` for vendor halfword `0x10a9`: register `i` of the command block is the 32-bit word at `0x100 + 4i`;
  the byte and halfword accessors load the word and mask it, and the store forms write a whole word. The control block
  is `0x120`. See the [ATA section of the chip page](README.md#ata-controller-software-expectation-offsets-inferred-roles).
  Software expectation. So on a big-endian host the register value is the low 8 bits of the word (the data register the low 16).
- SGI's Linux uses `i * 4` slots (`sgiioc4_init_hwif_ports`, v5.3 `drivers/ide/sgiioc4.c` lines 92 to 106; 2.4 `drivers/ide/pci/sgiioc4.c`
  line 154) with the IDE core's byte accessors for the task file (`readb` and `writeb`, v5.3 `drivers/ide/ide-io-std.c`
  lines 32 to 40) and halfword accesses for the data register. On Itanium that is a byte at the slot's own address. Software expectation as what
  the driver does. Combined with the IRIX word reading, the register is on the least significant lane
  (**inferred**).
- The interrupt block at `0x0`, the DMA block at `0x140` and the keyboard registers are 32-bit accesses in both
  drivers (`readl` and `writel`; IRIX `lw` and `sw`).
- Not lane-dependent but byte-order-dependent: the 16-byte list entries that both the IRIX packet path and SGI's Linux build in memory. Linux stores each word through `cpu_to_be32` (v5.3 `sgiioc4.c`, 2.4
  `sgiioc4.c`); how those bytes reach the chip is the DMA question answered in
  [the DMA numbering section](README.md#ioc4-behind-a-pic-how-its-dma-bytes-are-numbered-public-linux). It follows the Device
  register swap bits, not the PIO lane rule.

## What a little-endian operating system should do

- Reach the UART block and the byte bus with byte accesses only (IRIX and Linux use nothing else) at offset XOR 3 from
  the IRIX table.
- Reach the task file with word accesses, or with a byte or halfword access at the slot base, never with an XOR. A model
  that implements lanes physically gets this without a special case; one that applies "byte accesses XOR 3" to the whole BAR
  breaks the task file.
- Leave 32-bit registers at their plain offsets with their values unchanged.
- A model test for the lane rule: write 3 to UART 0 line control through byte offset `0x383 XOR 3 = 0x380` and read it
  back at `0x380`; write a non-palindromic pattern to the byte bus the same way; write the task-file sector count by a byte
  at `0x108` and read it by a 32-bit load at `0x108`.

## Unknown

- Whether the chip accepts anything but byte accesses in the UART and byte bus windows. Neither driver tries.
- What the three upper bytes of a task-file word read as, and whether a byte store at a slot's other three addresses is
  decoded. IRIX reads the whole word and masks, so nothing shows they are zero.
- The Itanium host's own lane presentation (that a byte at `a` reaches lane `a mod 4`) is inferred from the host being
  little-endian and from the PIC page's rule, not read from SHub code.
- Any lane behaviour of the ring and shadow registers on a little-endian host other than as 32-bit values. Both drivers
  use whole words, so no software depends on it.

## Sources

- IRIX 6.5.30 development header `usr/include/sys/PCI/ioc4.h` (sha256 `23f3366a...`); IP35 `kernel.o`, `sduart.a`
  (`sio_ioc4.o`), `ide.o` and PROM image `ip35prom.img` 6.210 (hashes in `tools/config/inventory-root.sha256`).
- SGI Linux v5.3 (`4d856f72c10e`): `drivers/tty/serial/ioc4_serial.c`, `drivers/ide/sgiioc4.c`, `drivers/ide/ide-io-std.c`.
- SGI Linux 2.4 SN2 tree (`8ef7d46c94d5`): `include/asm-ia64/sn/ioc4.h`, `drivers/ide/pci/sgiioc4.c`.
- Out-of-tree Linux IP35 port, 2015: `arch/mips/include/asm/mach-ip35/mangle-port.h`.
