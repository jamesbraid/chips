<!-- generated from devices/isp1040/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 d65d34962266b268b6e4a152619e0f9a94232153b124a1099d45eb6dc8759d79 -->

# QLogic ISP1040 family SCSI host adapter (PCI 1077:1020), register and mailbox contract

The single-channel QLogic SCSI host adapter on the BaseIO and BaseIO-G boards (PCI 1077:1020), as the public drivers use it. Grades say how each item was derived: established means the public driver file or the published standard states it, and inferred means agreeing driver code, a driver's own default, or a reading of the drivers' use of a value. No QLogic programming manual for this part is held here, so the register contract rests on driver agreement, and the reset state of every register is unknown unless a row says otherwise. The bus-reset and selection timing values are the driver's requests, not measured chip behaviour.

Unit `isp1040`, macro prefix `ISP1040`.
Default source: public Linux qla1280, OpenBSD qlw and NetBSD isp drivers (pins in references/documents/INDEX.md).

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `id_l` | 0x0 | r | 16 |  |  | unknown | established | Linux qla1280 driver header device register layout |
| `id_h` | 0x2 | r | 16 |  |  | unknown | established | Linux qla1280 driver header device register layout |
| `cfg_0` | 0x4 | r | 16 |  |  | unknown | established | Linux qla1280 driver header device register layout; qla1280 driver hardware revision test |
| `cfg_1` | 0x6 | rw | 16 |  |  | unknown | established | Linux qla1280 driver header device register layout |
| `ictrl` | 0x8 | rw | 16 |  |  | unknown | established | Linux qla1280 driver header device register layout and its use in qla1280 driver |
| `istatus` | 0xa | r | 16 |  |  | unknown | established | Linux qla1280 driver header device register layout |
| `semaphore` | 0xc | rw | 16 |  |  | unknown | established | Linux qla1280 driver header device register layout |
| `nvram` | 0xe | rw | 16 |  |  | unknown | established | Linux qla1280 driver header device register layout |
| `flash_data` | 0x10 | rw | 16 |  |  | unknown | inferred | Linux qla1280 driver header and OpenBSD qlw driver header, both naming the flash data word |
| `flash_address` | 0x12 | rw | 16 |  |  | unknown | inferred | Linux qla1280 driver header and OpenBSD qlw driver header, both naming the flash address word |
| `mailbox` | 0x70 | rw | 16 | 8 |  | unknown | established | Linux qla1280 driver header device register layout (mailbox 0 at 0x70); OpenBSD QLW_MBOX_BASE_PCI |
| `hccr` | 0xc0 | rw | 16 |  |  | unknown | established | IRIX 6.5.7 standalone and kernel driver headers (host command and control register); Linux qla1280 |

### Register `id_l`

Low half of the identity word. The reset value is not stated by any source.

### Register `id_h`

High half of the identity word. The reset value is not stated by any source.

### Register `cfg_0`

Configuration 0. Its low four bits hold the hardware revision. Linux compares that revision with the 1040A value only, to decide whether to set the FIFO threshold. Linux does not use it to name the part.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3:0 | `hw_revision` | established |  | Linux qla1280 driver header device register layout; qla1280 driver hardware revision test | Hardware revision, the low four bits of bus configuration 0; Linux compares it with the 1040A value. It is read as the PCI revision ID plus one (inferred: the Linux and OpenBSD part tables line up one apart; no source states it). Not the PCI revision byte the PROM prints after Rev. |

### Register `cfg_1`

Configuration 1: FIFO threshold, burst enable and the register-bank select, written by the drivers at start-up. IRIX writes 0x44 (burst enable and a 128-byte extended threshold).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:4 | `extended_fifo` | established |  | IRIX 6.5.7 standalone driver header, bus configuration 1 notes | Extended FIFO control: 1, 2, 3 or 4 mean a 16, 32, 64 or 128 byte burst threshold, and 0 defers to the low field. |
| 3 | `sxp_select` | established |  | IRIX 6.5.7 kernel driver header (the ISP1040 SXP bank select); NetBSD isp driver header | ISP1040 register-bank select: set shows the SXP bank in the window at 0x80 to 0xbf, clear the RISC bank. Linux names bit 0 for this and never uses it. What the window holds is not described by any held source. |
| 2 | `burst_enable` | established |  | IRIX 6.5.7 driver headers (CONF_1_BURST_ENABLE); NetBSD and Linux name the same bit | Bus burst enable. |
| 1:0 | `fifo_control` | established |  | IRIX 6.5.7 standalone driver header, bus configuration 1 notes | FIFO control, the original ISP1020's burst-size field: with the extended field zero, 0 to 3 mean an 8, 16, 32 or 64 byte threshold. |

### Register `ictrl`

Bus interface control. It holds the soft reset bit, the interrupt enables and the flash BIOS controls.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 9 | `flash_upper` | inferred |  | Linux qla1280 driver header device register layout and its use in qla1280 driver | Upper flash bank select. Named by Linux only |
| 8 | `flash_enable` | inferred |  | Linux qla1280 driver header device register layout and its use in qla1280 driver | Flash BIOS read and write enable. Named by Linux only |
| 2 | `risc_int_enable` | established |  | IRIX 6.5.7 standalone driver header (ICR_ENABLE_RISC_INT); Linux qla1280 | RISC interrupt enable. The drivers set it with the interrupt enable |
| 1 | `int_enable` | established |  | IRIX 6.5.7 standalone driver header (ICR_ENABLE_ALL_INTS); Linux qla1280 | Interrupt enable. The drivers set it at start-up |
| 0 | `soft_reset` | established |  | IRIX 6.5.7 standalone driver header (ICR_SOFT_RESET) and its reset routine; Linux qla1280 | Soft reset of the adapter. The drivers set it and then poll until it reads clear |

### Register `istatus`

Interface status. Bit 2 is the RISC interrupt and bit 1 the PCI interrupt; bit 3 is a SXP error interrupt named by IRIX. The interrupt line follows these bits; other bits and the reset value are unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3 | `sxp_error_int` | established |  | IRIX 6.5.7 standalone driver header (BUS_SXP_ERR_INT) | SXP error interrupt (NetBSD calls it SXP interrupt pending). Named by the headers; no IRIX driver reads it. |
| 2 | `risc_int` | established |  | IRIX 6.5.7 standalone driver header (BUS_ISR_RISC_INT) and interrupt routine; Linux qla1280 | RISC interrupt request: a mailbox result or a response-queue entry is waiting. Cleared by host command 0x7000. |
| 1 | `pci_int` | inferred |  | Linux qla1280 interrupt handler; NetBSD isp driver header (BIU_ISR_IPEND) | Global interrupt pending (Linux calls it the PCI interrupt). IRIX does not name it; the conditions that set it are unknown. |

### Register `semaphore`

Semaphore register. Bit 0 is the mailbox-result lock: set means mailbox 0 holds a posted status, and the interrupt handler writes 0 to release it. Bit 1 is named by IRIX and its meaning is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `status` | unknown |  | IRIX 6.5.7 standalone driver header (BUS_SEMA_STATUS) | Named by IRIX; what sets or clears it is unknown. A vendor programming manual would settle it. |
| 0 | `lock` | established |  | IRIX 6.5.7 standalone driver header (BUS_SEMA_LOCK) and interrupt routines; Linux qla1280 | Mailbox-result lock: set while a mailbox result or asynchronous event waits in the mailboxes. |

### Register `nvram`

Serial NVRAM interface register. Linux names its clock, select, data-out and data-in bits.

### Register `flash_data`

Flash BIOS data. Linux and OpenBSD both name it for this part. The NetBSD driver assigns the same offset to request-queue pointers for a later chip generation, so the naming rests on two drivers and is not confirmed by a manual.

### Register `flash_address`

Flash BIOS address. The same naming and the same two-driver footing as the flash data word.

### Register `mailbox`

Eight 16-bit mailbox registers, mailboxes 0 to 7 at 0x70 to 0x7e. Mailbox 0 carries the opcode of each command. The other mailboxes carry its operands and results, and their meaning is given per opcode below.

Array of 8 registers, stride 2.

### Register `hccr`

Host command and control. A write takes a command from bits 15:12: 1 reset the RISC, 2 pause, 3 release, 5 set host interrupt, 7 clear the RISC interrupt, 9 write-BIOS enable, A SRAM parity enable, E force a parity error. A read returns state flags. The firmware load, the interrupt acknowledge and the parity check go through it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:12 | `command` | established |  | IRIX 6.5.7 driver headers (HCCR_CMD_*) | Command on write (see the register doc); not stored. |
| 10 | `parity_error` | established |  | IRIX 6.5.7 kernel driver header (HCCR_SRAM_PARITY_ERROR_DETECTED_1040) | SRAM parity error detected, read, ISP1040. The ISP1240 family uses bit 11. |
| 7 | `host_int` | established |  | IRIX 6.5.7 driver headers (HCCR_HOST_INT) | Host interrupt set, read. |
| 6 | `risc_reset` | established |  | IRIX 6.5.7 driver headers (HCCR_RESET) | RISC in reset, read. |
| 5 | `risc_paused` | established |  | IRIX 6.5.7 driver headers (HCCR_PAUSE) | RISC paused, read. |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `ASYNC_BUS_RESET` | 0x8001 | established | Linux qla1280 driver header MBA_BUS_RESET and qla1280 driver; NetBSD isp driver header ASYNC_BUS_RESET | Asynchronous event: a bus reset. Linux reads the bus number from bit 0 of mailbox 6. The event shows that a reset happened; whether the firmware posts it for a reset the host itself requested is unknown. |
| `BUSES` | 0x1 | inferred | OpenBSD qlw PCI attach sets one bus for each ISP1040 revision | SCSI channels per chip. The ISP1040 has one; the two-channel part is a different chip. |
| `DRIVER_SELECTION_TIMEOUT_DEFAULT` | 0xfa | inferred | Linux qla1280 driver nvram defaults; NetBSD isp driver defaults; OpenBSD qlw driver defaults | The value every driver uses when the NVRAM is not valid, and programs with the selection-timeout command. It is the driver's own default, not a chip default: no source states what the chip uses when it is never programmed. |
| `ENTRY_TYPE_COMMAND_A64` | 0x9 | established | IRIX source, ql_standalone header ET_COMMAND under 64-bit operation | Entry type of a command with 64-bit data segments: two segments of low address, high address and length from entry offset 40 in the chip's layout (the PROM's memory image has each 32-bit word byte-reversed). The continuation type is 0x0a with five segments. |
| `ENTRY_TYPE_STATUS` | 0x3 | established | IRIX source, ql_service_interrupt | Entry type of a response (status) entry. The PROM reports an error and drops the entry when the type differs or the header flags carry busy (0x02), bad header (0x04) or bad payload (0x08). |
| `OP_ABOUT_FIRMWARE` | 0x8 | established | IRIX source, ql_init_isp | Report the firmware version in mailboxes 1 and 2. The PROM sends it after starting the firmware and only prints the result. |
| `OP_BUS_RESET` | 0x18 | established | Linux qla1280 driver header MBC_BUS_RESET; NetBSD isp driver header MBOX_BUS_RESET; OpenBSD qlw driver header QLW_MBOX_BUS_RESET; IRIX source, qlreset and ql_set_bus_reset | Reset one SCSI bus. Mailbox 1 carries a delay and mailbox 2 the bus number. The delay's unit, seconds, is what IRIX asks for: its standalone driver header gives 1 second and its kernel tunable is documented in seconds (default 1); the PROM driver loads mailbox 1 only. Linux sleeps for that many seconds after the command completes, and OpenBSD delays for the same count. NetBSD raises any value below 2 to 2. Whether the firmware starts no SCSI activity on that bus for the delay is inferred from the drivers waiting it out before they issue commands; no firmware document states it. |
| `OP_DUMP_RAM` | 0x3 | established | IRIX source, diag_scsi_dma | Dump RISC RAM to host memory with a 32-bit address; same mailbox layout as the load. The PROM's SCSI DMA diagnostic dumps 64 words from RISC address 0x7f00. |
| `OP_DUMP_RAM_64` | 0xa | inferred | Linux qla1280 driver header MBC_DUMP_RAM_A64_ROM; qla1280 driver selects it for 64-bit DMA builds | Dump RAM with 64-bit DMA addresses. The pair of the 64-bit load opcode above. |
| `OP_EXEC_FIRMWARE` | 0x2 | established | IRIX source, ql_init_isp | Start the loaded firmware at the address in mailbox 1 (0x1000). |
| `OP_GET_TARGET_PARAMS` | 0x28 | established | Linux qla1280 driver header MBC_GET_TARGET_PARAMETERS and qla1280 driver; NetBSD mailbox table mask 0x03 in and 0x4f out; OpenBSD qlw driver | Read a target's negotiated transfer parameters. Mailbox 1 names the target: Linux puts the target in the high byte and sets bit 7 for bus 1. The results come back in mailboxes 0 to 3 and 6, by NetBSD's output mask. Which field each of those mailboxes carries is inferred from the set-target-parameters layout, not stated by a driver. |
| `OP_INIT_REQUEST_QUEUE_64` | 0x52 | established | IRIX source, ql_init_isp (standalone driver) | Set up the request queue with a 64-bit address: mailbox 1 entry count, mailbox 2 address bits 31:16, mailbox 3 bits 15:0, mailbox 4 in-pointer, mailbox 6 bits 63:48, mailbox 7 bits 47:32. The Origin 2000-family PROM sends it with a non-zero high address. |
| `OP_INIT_RESPONSE_QUEUE_64` | 0x53 | established | IRIX source, ql_init_isp (standalone driver) | Set up the response queue with a 64-bit address, same layout as the request form but mailbox 5 is the out-pointer. The Origin 2000-family PROM sends it before the request queue. |
| `OP_LOAD_RAM` | 0x1 | established | IRIX source, diag_scsi_dma (standalone driver) | Load RISC RAM from host memory with a 32-bit address: mailbox 1 RISC address, mailbox 2 host address bits 31:16, mailbox 3 bits 15:0, mailbox 4 word count. The PROM sends it only in its SCSI DMA diagnostic (0x7000 words starting at RISC address 0x1000, from the Bridge direct window with host address bit 31 set) and, in the Octane PROM, to download the firmware. |
| `OP_LOAD_RAM_64` | 0x9 | inferred | Linux qla1280 driver header MBC_LOAD_RAM_A64_ROM; qla1280 driver selects it for 64-bit DMA builds | Load RAM with 64-bit DMA addresses. Linux picks this opcode, not the 32-bit load, when its build uses 64-bit DMA addresses. IRIX names a different pair, 0x50 and 0x51, and does not send either. |
| `OP_MAILBOX_REG_TEST` | 0x6 | established | IRIX source, ql_init_isp and diag_mbox_test | Mailbox register test. The PROM loads mailboxes 1 to 7 (bring-up, mailbox 7 zero on the second run) or 1 to 5 (power-on diagnostic) with 0x1111, 0x2222 and so on, and requires them back unchanged with 0x4000 in mailbox 0. Mailbox 5 at 0x7a is plain storage here because no queue exists yet. |
| `OP_READ_RAM_WORD` | 0x5 | established | IRIX source, ql_init_isp and diag_scsi_mem | Read one RISC RAM word: mailbox 1 address in, mailbox 2 data out. |
| `OP_SET_RESET_DELAY_PARAMS` | 0x3a | established | Linux qla1280 driver header MBC_SET_RESET_DELAY_PARAMETERS; NetBSD isp driver header MBOX_SET_RESET_DELAY_PARAMS; NetBSD mailbox table mask 0x07; IRIX source, ql_set_reset_delay_parameters | Set the SCSI bus-reset delay parameters as a configuration write. Mailbox 1 is bus 0's delay and mailbox 2 bus 1's, in seconds (IRIX kernel driver, ql_set_reset_delay_parameters, default 1 from its tunable; sent in the common reset path with no test of the part). The PROM driver never sends it. What the firmware does with the value is unknown. |
| `OP_SET_RETRY_COUNT` | 0x32 | established | Linux qla1280 driver header MBC_SET_RETRY_COUNT and qla1280 driver; NetBSD mailbox table mask 0xc7 | Set the selection retry count and delay. Mailbox 1 is the count and mailbox 2 the delay for bus 0; mailboxes 6 and 7 carry the same pair for bus 1. Whether the firmware retries a failed selection itself, and how many attempts a count gives, is unknown; NetBSD sets the count to zero because it wants selection failures reported at once, which implies that a non-zero count makes the firmware retry on its own. |
| `OP_SET_SELECTION_TIMEOUT` | 0x31 | established | Linux qla1280 driver header MBC_SET_SELECTION_TIMEOUT and qla1280 driver; NetBSD mailbox table mask 0x07; OpenBSD qlw driver; IRIX source, ql_init_isp, ql_set_defaults and ql_set_selection_timeout | Set the selection timeout. Mailbox 1 carries bus 0's value and mailbox 2 bus 1's value. A one-bus part uses only mailbox 1; the drivers leave mailbox 2 unspecified then, so a guest must not read it back as a bus-1 value. The unit is milliseconds: IRIX's driver header defines the default as 250 ms and its debug message prints the value in mS. The PROM driver sends mailbox 1 only, once per adapter, with the default; the kernel driver sends one value per bus. The default is also the SCSI-2 recommended selection time-out, in the same unit. |
| `OP_SET_TARGET_PARAMS` | 0x38 | established | Linux qla1280 driver header MBC_SET_TARGET_PARAMETERS; NetBSD isp driver header MBOX_SET_TARGET_PARAMS; NetBSD mailbox table mask 0x4f | Set a target's transfer parameters. Named here because the read-back opcode uses the same layout. The field meanings are not repeated in this unit. |
| `OP_VERIFY_CHECKSUM` | 0x7 | established | IRIX source, ql_init_isp; NetBSD mailbox table output mask 0x07 | Verify the loaded image. Mailbox 1 is the start address (0x1000). Outputs are mailboxes 0 to 2; mailbox 0 is the status (0x4000 on success) and mailbox 2 the 16-bit sum of the words loaded, which the PROM compares with its own sum. The IRIX 11,190-word image sums to zero, so mailbox 2 reads 0x0000 after a complete load. |
| `OP_WRITE_RAM_WORD` | 0x4 | established | IRIX source, ql_init_isp and diag_scsi_mem | Write one RISC RAM word: mailbox 1 address, mailbox 2 data. No DMA is involved. The Origin 2000-family PROM and the IRIX kernel driver download the whole image this way, one command per word. |
| `PCI_REV_1040` | 0x2 | inferred | OpenBSD qlw PCI attach revision table | PCI revision ID that OpenBSD maps to the plain ISP1040 (read with PCI_REVISION of the class word). OpenBSD sets the clock to 60 MHz for revision two and above. |
| `PCI_REV_1040A` | 0x3 | inferred | OpenBSD qlw PCI attach revision table | PCI revision ID that OpenBSD maps to the ISP1040A. OpenBSD clears the FIFO setting on this part, which it calls busted. |
| `PCI_REV_1040B` | 0x4 | inferred | OpenBSD qlw PCI attach revision table | PCI revision ID that OpenBSD maps to the ISP1040B. |
| `PCI_REV_1040C` | 0x5 | inferred | OpenBSD qlw PCI attach revision table, which also maps every higher value to the 1040C | PCI revision ID that OpenBSD maps to the ISP1040C. OpenBSD's table is the only source here for this mapping. The revision-two label on SGI inventory output names a letter and version, not this byte: if OpenBSD's table is right, that label cannot be the PCI revision, since revision two maps to the plain ISP1040 there. |
| `SCSI2_SELECTION_ABORT_US` | 0xc8 | established | ANSI X3.131-1994 (SCSI-2) timing table, selection abort time; public copy read | SCSI-2 selection abort time, in microseconds: the maximum time a target or initiator takes from being selected to asserting BSY, so that it does not assert BSY after a selection was aborted. This is not the selection time-out. |
| `SCSI2_SELECTION_TIMEOUT_MS` | 0xfa | established | ANSI X3.131-1994 (SCSI-2) timing table, selection time-out delay, recommended; public copy read | SCSI-2 recommended selection time-out delay: how long a device should wait for a BSY response before starting its time-out procedure. The standard calls this a recommended period, not a requirement. The drivers' 250 default matches this value. |
| `STATE_GOT_BUS` | 0x100 | established | Linux qla1280 driver header SF_GOT_BUS; NetBSD isp driver header RQSF_GOT_BUS; OpenBSD qlw driver header QLW_STATE_GOT_BUS | State flag: the command reached the bus. |
| `STATE_GOT_SENSE` | 0x2000 | inferred | Linux qla1280 driver header SF_GOT_SENSE; NetBSD isp driver header RQSF_GOT_SENSE | State flag: sense data came back. Named by two drivers; the condition under which firmware sets it is not stated by any source here. |
| `STATE_GOT_TARGET` | 0x200 | established | Linux qla1280 driver header SF_GOT_TARGET and qla1280 driver; NetBSD isp driver header RQSF_GOT_TARGET and isp driver; OpenBSD qlw driver header QLW_STATE_GOT_TARGET | State flag: the target answered selection. For an incomplete completion with this bit clear, Linux reports DID_BAD_TARGET when got-bus is set and DID_NO_CONNECT when it is clear, and NetBSD reports a selection timeout. That a command to an absent target completes incomplete with got-target clear is inferred from this classification; no capture is held. |
| `STATUS_COMP_INCOMPLETE` | 0x1 | established | Linux qla1280 driver header CS_INCOMPLETE; NetBSD isp driver header RQCS_INCOMPLETE; OpenBSD qlw driver header QLW_IOCB_STATUS_INCOMPLETE | Completion status incomplete. For a selection that found no device the state flags below say how far the command got. |
| `STATUS_COMP_RESET` | 0x4 | established | Linux qla1280 driver header CS_RESET; NetBSD isp driver header RQCS_RESET_OCCURRED; OpenBSD qlw driver header QLW_IOCB_STATUS_RESET | Completion status reset: a bus reset destroyed the command. All three drivers handle it as a destroyed command and report it as a reset. Whether the firmware sends it for a command that had not yet been selected is inferred, not stated. |
| `STATUS_ENTRY_COMP_STATUS_OFFSET` | 0xa | established | Linux qla1280 driver header struct response; OpenBSD qlw driver header struct qlw_iocb_status | Byte offset of the 16-bit completion status in a status entry. The entry's header is four bytes. |
| `STATUS_ENTRY_SENSE_LENGTH_OFFSET` | 0x12 | established | Linux qla1280 driver header struct response (req_sense_length); OpenBSD qlw driver header struct qlw_iocb_status (sense_len) | Byte offset of the 16-bit sense length. Linux reads it to decide how many sense bytes to trust. |
| `STATUS_ENTRY_STATE_FLAGS_OFFSET` | 0xc | established | Linux qla1280 driver header struct response; OpenBSD qlw driver header struct qlw_iocb_status | Byte offset of the 16-bit state flags in a status entry. |
| `STATUS_ENTRY_STATUS_FLAGS_OFFSET` | 0xe | established | Linux qla1280 driver header struct response; OpenBSD qlw driver header struct qlw_iocb_status | Byte offset of the 16-bit status flags in a status entry. |
| `STATUS_FLAG_SELECTION_TIMEOUT` | 0x40 | inferred | NetBSD isp driver header RQSTF_TIMEOUT, read by the NetBSD driver for a transport error only | Status flag: a timeout. Only the NetBSD header names it, and that driver reads it for a transport error rather than for a missing target. Whether the firmware sets it for an absent target is not established by any source held here. |
