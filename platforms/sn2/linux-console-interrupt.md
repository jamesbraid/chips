# SN2 console interrupt: what mainline Linux 2.6.5, 2.6.18 and 3.2 do

Question. A guest on an Altix 350 or a Prism takes its console through SAL calls and the shared vector `0xe9`
(`SGI_UART_VECTOR`, SHub event bit 20). In what order do the old kernels acknowledge the SHub bit, ask the PROM for the
console status and drain the UART, and what does a model have to do for them to work? Read from the public mainline trees at
`v2.6.5`, `v2.6.18` and `v3.2` (`arch/ia64/sn/kernel/irq.c`, `drivers/char/sn_serial.c` in 2.6.5,
`drivers/serial/sn_console.c` in 2.6.18, `drivers/tty/serial/sn_console.c` in 3.2, and the SAL header). Nothing was run.
The SLES 9 (2.6.5 based) and RHEL 5.11 (2.6.18 based) vendor kernels carry patches that were not read, so what follows is
**established** for the mainline trees and **inferred** for the vendor kernels.

## Order of events on one console interrupt (established, 2.6.18; the same shape in 2.6.5)

1. The generic interrupt code calls the chip's acknowledge first. `sn_ack_irq` reads `SH_EVENT_OCCURRED`, masks it with the
   set of interrupt bits and writes that mask to the alias register `SH_EVENT_OCCURRED_ALIAS`, which clears those bits. In 2.6.5 the
   same routine builds the mask bit by bit for the UART (bit 20), IPI and the two II sources. So the SHub bit is cleared
   **before** the UART is drained.
2. The handler `sn_sal_interrupt` runs. Its first act is the SAL call `SN_SAL_CONSOLE_INTR` (`0x02000027`) with the status
   request. The 2.6.5 comment says this call is what hands the interrupt back to the PROM, because the PROM does not
   intercept UART interrupts itself. It then calls the receive routine if the status has the receive bit (2) and the transmit routine
   if it has the transmit bit (1).
3. After the handler, `sn_end_irq` reads `SH_EVENT_OCCURRED` again. For vector `0xe9` only, if bit 20 is set, the CPU
   sends itself an IPI on `0xe9` so the driver looks again ("an interrupt from the UART that the driver missed").

So the UART source is not cleared by the alias write: the alias write precedes, and the PROM's status and receive calls
clear the source afterwards (what the PROM does inside those calls is **unknown**).

## A re-latch while the UART line is still asserted

If bit 20 is set again when `sn_end_irq` looks, the kernel takes one more pass, once per end of interrupt. The loop ends when the
status call returns nothing pending. It does not hang on its own: the receive routine drains input through SAL calls, and
the transmit routine, finding nothing to send, turns the transmit interrupt off with `SN_SAL_CONSOLE_INTR`. A model that
keeps the line asserted after the SAL calls have drained it would produce a storm of one pass per IPI, not a lock-up in
the acknowledge. Inferred from the code; no run.

## What the kernel turns on, and the 60 Hz timer (established, 2.6.18 and 3.2)

- Switching to interrupts requests `0xe9`, sets the port's irq to it and enables **only the receive interrupt**
  (`SN_SAL_CONSOLE_INTR`, mask 2). The transmit interrupt (mask 1) is only ever disabled, never enabled. Transmit goes
  out through SAL calls (`SN_SAL_CONSOLE_XMIT_CHARS` `0x0200002a` buffered, `SN_SAL_CONSOLE_PUTB` `0x02000028` raw), so no
  transmit-empty condition is needed from the model by the kernel. Whether the PROM expects a transmit-empty re-raise when a
  mask is written again with the same value is not shown by this code: **unknown**.
- The polling timer callback does its work only while the port's irq is 0. Once the interrupt is granted it neither
  transmits nor re-arms itself, so it recovers nothing in interrupt mode.

## printk and "Resetting SCSI BUS" with no UART access (established, 3.2)

`printk` reaches the console through `sn_sal_console_write`. It never uses the buffered transmit call: it puts the text out
raw through `SN_SAL_CONSOLE_PUTB` (adding a carriage return before each newline), after first flushing anything in the serial
core's transmit buffer raw. Zero UART accesses while output is missing therefore means `PUTB` was never called. The write
path waits when the port lock is held by another CPU: it re-checks every 125 ms for up to 150 tries, restarting the count whenever the buffer head or tail
moves, and then writes anyway. A console lock held elsewhere, or deferred printing, also explains silence; neither is
shown to apply to a given run.

## Why 3.2.x storms vector 0xe9 (established, 3.2; the fix commit read)

The 3.2 SN interrupt code installs the chip (`irq_set_chip`) but no flow handler, so every SN interrupt keeps the default
`handle_bad_irq`: nothing runs the chip's acknowledge and nothing makes the status call, so the SHub bit is never
cleared. That the interrupt then repeats is the reported symptom, not something run here (inferred). Mainline commit `48e30fa0738b` ("genirq fixup for SGI/SN", February 2012) adds
`irq_set_handler(..., handle_level_irq)` for the console vector when it switches to interrupts, for device
interrupts at fixup, and for the I/O interface, TIO, PCI ASIC and TIOCA error vectors. It first appears in v3.4. A Debian
3.2.78 kernel is a stable 3.2 tree; its tag was not held, so it is assumed not to carry the fix.
