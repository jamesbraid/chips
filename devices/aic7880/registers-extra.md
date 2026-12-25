<!-- generated from devices/aic7880/registers-extra.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 d2baac2f4b6229c1dfc7b353eacdcc0acd2154e71c369ddd5f13d89f936922d1 -->

# Adaptec AIC-7880 SCSI controller on the O2: identity and storage sizes

The PCI identity of the AIC-7880 and the sizes of its register block, SCB array, queues, sequencer RAM and FIFOs. The names are our own; the values come from the cited AIC-7870 data book, applied to the AIC-7880 as its sibling, and from the public Linux driver's PCI ID table.

Unit `aic7880_limits`, macro prefix `AIC7880_LIMIT`.
Default source: Adaptec AIC-7870 Data Book (sibling, applied to AIC-7880).

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `DATA_FIFO_BYTES` | 0x100 | inferred | Adaptec AIC-7870 Data Book, PDF p. 174 (printed 5-12); sibling | data FIFO capacity, 32 quad words |
| `PCI_DEVICE_ID` | 0x8078 | established | Linux drivers/scsi/aic7xxx (Library checkout db2ddb87143519e20a95aa36c60b36107b736a58), the PCI ID table (AIC7870 is 0x7078, AIC7880 is 0x8078); Adaptec AIC-7870 Data Book, PDF p. 108 (printed 4-39), which gives 0x7078 for the AIC-7870 | PCI device ID the public ID table and the shipped driver's registration give the AIC-7880: the AIC-7870 book's 0x7078 with the high byte 0x80; the same sources also list 0x8178 for a board with this chip family, and a published O2 hinv lists device 0x8078 for both onboard chips |
| `PCI_VENDOR_ID` | 0x9004 | established | Linux drivers/scsi/aic7xxx (Library checkout db2ddb87143519e20a95aa36c60b36107b736a58), the PCI ID table (every entry carries vendor 0x9004); Adaptec AIC-7870 Data Book, PDF pp. 106-107 (printed 4-37 to 4-38) | PCI vendor ID of the chip, 0x9004 (Adaptec); the VENDORID register reads it |
| `QUEUE_ENTRIES_EXTERNAL` | 0xff | inferred | Adaptec AIC-7870 Data Book, PDF pp. 149 and 155 (printed 4-80 and 4-86); sibling | queue-in and queue-out FIFO depth with RAMPSM set |
| `QUEUE_ENTRIES_INTERNAL` | 0x10 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 149 and 155 (printed 4-80 and 4-86); sibling | queue-in and queue-out FIFO depth with RAMPSM clear |
| `QUEUE_IN_EMPTY_FILL` | 0xff | established | Windows NT aic78xx.sys, the host queue-in clear routine (disassembly in full) | value the NT driver fills all 256 bytes of its host-memory queue-in array with when it is cleared; an entry holds an SCB index, so 0xff marks no entry |
| `REGISTER_BLOCK_BYTES` | 0x100 | inferred | Adaptec AIC-7870 Data Book, PDF p. 57 (printed 3-3); sibling | size of the device register block, offsets 0x00 to 0xff; 0xc0 to 0xff are reserved |
| `RESET_DELAY_ROUNDS` | 0xfa0 | established | Windows NT aic78xx.sys, the delay routine called by the bus-reset routine (disassembly of both in full) | sequencer excursions the NT driver counts after a SCSI bus reset before it continues: the delay has no time source and ends when its round counter reaches this value |
| `SCB_DOORBELL_SCRATCH_OFFSET` | 0x41 | established | Windows NT aic78xx.sys, the host enqueue routine (disassembly in full) | scratch RAM byte the NT driver increments by one, as the last store of enqueueing an SCB, after it has written the SCB array entry and the queue-in byte; scratch RAM offset 0x41 |
| `SCB_PAGES_EXTERNAL_MAX` | 0x100 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 63-64 (printed 3-9 to 3-10); sibling | SCB pages addressable with external SRAM, the most an eight-bit SCBPTR reaches |
| `SCB_PAGES_INTERNAL` | 0x10 | inferred | Adaptec AIC-7870 Data Book, PDF pp. 63-64 (printed 3-9 to 3-10); sibling | SCB pages in the internal array, with RAMPSM clear |
| `SCB_PAGE_BYTES` | 0x20 | inferred | Adaptec AIC-7870 Data Book, PDF p. 63 (printed 3-9); sibling | size of one SCB page, the window at 0xa0 to 0xbf |
| `SCRATCH_RAM_BYTES` | 0x40 | inferred | Adaptec AIC-7870 Data Book, PDF p. 59 (printed 3-5); sibling | scratch RAM size, at device offsets 0x20 to 0x5f |
| `SCSI_FIFO_BYTES` | 0x10 | inferred | Adaptec AIC-7870 Data Book, PDF p. 88 (printed 4-19); sibling | SCSI FIFO capacity; SSTAT2 SFCNT reads 16 when full |
| `SEQUENCER_WORDS` | 0x200 | inferred | Adaptec AIC-7870 Data Book, PDF p. 4 (printed 1-5); sibling | instruction RAM size in words |
| `SEQUENCER_WORD_BITS` | 0x1d | inferred | Adaptec AIC-7870 Data Book, PDF p. 4 (printed 1-5); sibling | bits in one instruction word |
| `SEQUENCER_WORD_BYTES` | 0x4 | inferred | Adaptec AIC-7870 Data Book, PDF p. 99 (printed 4-30); sibling | bytes written to SEQRAM per instruction word; SEQADDR steps after every fourth |
