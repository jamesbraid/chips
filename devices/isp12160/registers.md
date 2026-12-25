<!-- generated from devices/isp12160/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 2fb2e82a3b5d0e16e8a9229792591273e1043d0c73d8f29b2d032b65cfa93952 -->

# QLogic ISP12160 dual-channel Ultra3 SCSI host adapter (PCI 1077:1216), host registers, mailbox protocol and queue entry formats

The two-channel QLogic SCSI host adapter on the Origin 300 IO-8 board and the Origin 350 IO9 board (PCI 1077:1216). No vendor programming manual is held, so the host register map, mailbox protocol and queue entry formats rest on the IRIX source and shipped controller object and on three public drivers that agree. Grades say how each item was derived: established means the IRIX source or shipped object and at least one public driver state it, or a vendor document does; inferred means one source only, a name without a use, or a reading of a value's meaning; reset values are unknown throughout. The RISC firmware is not described here.

Unit `isp12160`, macro prefix `ISP12160`.
Default source: QLogic ISP12160A data sheet (1999); QLogic QLA12160 hardware installation guide (2001); IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; IRIX 6.5 Octane SCSI driver object; Linux qla1280, NetBSD isp and OpenBSD qlw drivers (pins in references/documents/INDEX.md); stock PROM 6.210 SCSI diagnostic.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| dma_bank | byte |  |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `id_l` | 0x0 | r | 16 |  |  | unknown | inferred | Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header (the first 16-bit register of the bus block, named id_l or BIU_ID_LO) |
| `id_h` | 0x2 | r | 16 |  |  | unknown | inferred | Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header |
| `cfg_0` | 0x4 | r | 16 |  |  | unknown | inferred | Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; Linux and NetBSD read its low four bits as the hardware revision of the ISP1040 family |
| `cfg_1` | 0x6 | rw | 16 |  |  | unknown | established | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object ql_reset_interface; OpenBSD qlw and NetBSD isp (burst, FIFO threshold and bank select) |
| `ictrl` | 0x8 | rw | 16 |  |  | unknown | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header |
| `istatus` | 0xa | r | 16 |  |  | unknown | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header |
| `semaphore` | 0xc | rw | 16 |  |  | unknown | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header |
| `nvram` | 0xe | rw | 16 |  |  | unknown | established | Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header |
| `flash_data` | 0x10 | rw | 16 |  |  | unknown | inferred | Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header |
| `flash_address` | 0x12 | rw | 16 |  |  | unknown | inferred | Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header |
| `mailbox` | 0x70 | rw | 16 | 8 |  | unknown | established | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header |
| `hccr` | 0xc0 | rw | 16 |  |  | unknown | established | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object ql_download_fw and ql_reset_interface; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header |
| `gpio_data` | 0xcc | rw | 16 |  |  | unknown | inferred | Linux qla1280 driver header; OpenBSD qlw driver header |
| `gpio_enable` | 0xce | rw | 16 |  |  | unknown | inferred | Linux qla1280 driver header; OpenBSD qlw driver header |
| `cdma_cfg` | 0x80 | rw | 16 |  | dma_bank | unknown | established | OpenBSD qlw (QLW_CDMA_CFG_1080); NetBSD isp (CDMA_CONF at DMA bank offset 0x20 from the 0x60 base); IRIX 6.5 Bedrock-class controller object ql_reset_interface |
| `cdma_control` | 0x82 | rw | 16 |  | dma_bank | unknown | established | NetBSD isp (CDMA_CONTROL); IRIX 6.5 Bedrock-class controller object ql_reset_interface |
| `ddma0_cfg` | 0xa0 | rw | 16 |  | dma_bank | unknown | inferred | OpenBSD qlw (QLW_DDMA_CFG_1080); NetBSD isp (DDMA_CONF) |
| `ddma0_control` | 0xa2 | rw | 16 |  | dma_bank | unknown | established | NetBSD isp (DDMA_CONTROL); IRIX 6.5 Bedrock-class controller object ql_reset_interface |
| `ddma1_cfg` | 0xc0 | rw | 16 |  | dma_bank | unknown | inferred | IRIX 6.5 Bedrock-class controller object ql_reset_interface writes the same burst bit at this offset in bank 3; the data sheet calls the DMA controller triple-channel |
| `ddma1_control` | 0xc2 | rw | 16 |  | dma_bank | unknown | inferred | IRIX 6.5 Bedrock-class controller object ql_reset_interface |

### Register `id_l`

Low half of the identity word. Reset value and contents are not stated by any source read; no driver uses it.

### Register `id_h`

High half of the identity word. Same footing as the low half.

### Register `cfg_0`

Configuration 0. For the ISP1040 family its low four bits are a revision. No source says what they hold on the ISP12160, and no driver reads them there.

### Register `cfg_1`

Configuration 1: burst enable, PCI FIFO threshold and the register bank select. IRIX writes 0x44 here (burst and the 128-byte threshold) with the RISC paused, after a reset.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 9:8 | `bank_select` | inferred |  | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object ql_reset_interface; OpenBSD qlw and NetBSD isp (burst, FIFO threshold and bank select) | Selects what the 0x80 to 0xff window shows: 0 the RISC registers and HCCR, 3 the DMA channel registers (IRIX, OpenBSD and NetBSD agree), 1 and 2 the two SCSI processor banks. IRIX's header and NetBSD name banks 1 and 2 in opposite order, so which bus each serves is unknown. |
| 6:4 | `fifo_threshold` | established |  | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object ql_reset_interface; OpenBSD qlw and NetBSD isp (burst, FIFO threshold and bank select) | PCI FIFO threshold: 1 is 16 bytes, 2 is 32, 3 is 64 and 4 is 128 (OpenBSD and NetBSD constants). IRIX writes 4. |
| 2 | `burst_enable` | established |  | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object ql_reset_interface; OpenBSD qlw and NetBSD isp (burst, FIFO threshold and bank select) | Global bus burst enable. IRIX, OpenBSD, NetBSD and Linux set it. |

### Register `ictrl`

Bus interface control: soft reset and interrupt enables.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2 | `risc_int_enable` | established |  | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | RISC interrupt enable. OpenBSD enables interrupts with 0x6 (global and RISC); IRIX sets only this bit with reset during download. |
| 1 | `int_enable` | established |  | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Global interrupt enable (named ENABLE_ALL_INTS in IRIX and NetBSD). |
| 0 | `soft_reset` | established |  | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Soft reset. Set it, then poll until it reads zero (OpenBSD waits up to 100 ms; Linux up to 5 s). IRIX writes 5 (reset and RISC interrupt enable) at the start of firmware download. |

### Register `istatus`

Bus interface status: pending interrupt sources.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 14 | `pci_64bit_slot` | inferred |  | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Linux (PCI_64BIT_SLOT) and IRIX (BUS_ISR_PCI_64_SLOT) both name bit 14 as the 64-bit slot indicator. Neither driver acts on it for this part, and what it reads on the IO9 or IO-8 is unknown. |
| 2 | `risc_int` | established |  | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | RISC interrupt pending: a mailbox completion, an asynchronous event or a response queue update. Cleared by the host command that clears the RISC interrupt. |
| 1 | `pci_int` | established |  | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Interrupt pending (global). |

### Register `semaphore`

Mailbox semaphore. The RISC sets bit 0 when it owns the mailbox registers for a completion or asynchronous event; the host reads it in the interrupt handler and writes zero to release the registers.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `status` | inferred |  | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Named by OpenBSD and IRIX; neither reads it. The board diagnostic's expectation of 0x3 after a second write is not explained by any driver. |
| 0 | `lock` | established |  | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Set while the mailbox registers hold a completion or an asynchronous event. Clear means the interrupt is a response queue update. |

### Register `nvram`

Serial NVRAM bit-bang interface: clock bit 0, chip select bit 1, data out bit 2 (host to NVRAM), data in bit 3. OpenBSD reads a 256-byte image with the Microwire read command 6 and a 10-bit address phase.

### Register `flash_data`

Flash BIOS data (named by Linux and OpenBSD). The firmware-less host driver here does not use it.

### Register `flash_address`

Flash BIOS address. Same footing as the data word.

### Register `mailbox`

Eight 16-bit mailbox registers at 0x70 to 0x7e. Mailbox 0 carries the opcode in and the status out. Mailbox 4 doubles as the request queue in-pointer (host writes) and out-pointer (chip updates), and mailbox 5 as the response queue out-pointer (host writes) and in-pointer (chip updates); both survive between commands, so a command that does not use them must not write them.

Array of 8 registers, stride 2.

### Register `hccr`

Host command and control register in the default bank. A write carries a command in bits 15:12 (see the HC_ constants) and, for some, a data bit in bit 0. A read returns status bits: host interrupt set (bit 7), RISC reset in progress (bit 6) and RISC paused (bit 5).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `host_int` | established |  | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object ql_download_fw and ql_reset_interface; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Read: a host-to-RISC interrupt (a mailbox command) is pending. Set by command 5, cleared by the RISC or by command 6. |
| 6 | `risc_reset` | established |  | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object ql_download_fw and ql_reset_interface; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Read: RISC reset in progress. IRIX polls it clear for up to 1 s after a reset and release. |
| 5 | `risc_paused` | established |  | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object ql_download_fw and ql_reset_interface; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Read: RISC paused. IRIX polls it set after a pause command. |
| 0 | `bios_enable` | inferred |  | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object ql_download_fw and ql_reset_interface; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Data bit of the BIOS command (0x9): the IRIX source, OpenBSD and NetBSD send the command with it clear, Linux ORs it into a larger write, and the shipped IRIX controller object does not send it. IRIX's header names the command write-BIOS-enable and the BSDs and Linux name it disable, so the polarity is not settled. |

### Register `gpio_data`

General purpose I/O data. Named by Linux and OpenBSD. Linux writes the SCSI termination controls here on the parts after the ISP1040 (bus 0 control in bits 3:2, bus 1 control in bits 1:0, auto-termination support in bit 7); no IRIX driver uses it.

### Register `gpio_enable`

General purpose I/O output enable. Linux writes 0x8f here (bit 7 and bits 3:0) before setting the termination controls. Same footing.

### Register `cdma_cfg`

Command DMA channel configuration, visible only with cfg_1 bank select 3. Bit 1 enables bus bursts (OpenBSD and IRIX set it); bit 0 is the direction, bit 2 interrupts to the RISC and bit 3 SXP-to-DMA (NetBSD and Linux names).

### Register `cdma_control`

Command DMA channel control. IRIX writes 0xe (clear channel 8, clear FIFO 4, reset interrupt 2) to it during reset; bit 0 starts a transfer and bit 4 suspends (NetBSD).

### Register `ddma0_cfg`

Data DMA channel 0 configuration, bank 3 only. Same bits as the command channel. Inferred because only the two public drivers, which share ancestry, touch it: IRIX sets the burst bit in the command channel and in the register at 0xc0 and leaves this one alone.

### Register `ddma0_control`

Data DMA channel 0 control, bank 3 only. IRIX writes 0xe during reset.

### Register `ddma1_cfg`

Data DMA channel 1 configuration, bank 3 only. Neither OpenBSD nor NetBSD touches it; IRIX does. That it is the second data channel (one per SCSI bus) is inferred from the data sheet's three channels.

### Register `ddma1_control`

Data DMA channel 1 control, bank 3 only. IRIX writes 0xe during reset.

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `BUSES` | 0x2 | established | QLogic ISP12160A data sheet (1999), first page: dual-channel Ultra3 SCSI; IRIX 6.5 Octane SCSI driver object sends per-bus commands for a part with more than one bus | SCSI channels per chip. The ISP1040 has one; this part has two, each a separate SCSI bus with its own selection timeout, reset delay and target state. |
| `BUS_RESET_DELAY_DEFAULT_S` | 0x5 | established | QLogic QLA12160 hardware installation guide (DC8151101-00 C, 2001), PDF page 21 (printed A-5), Fast!UTIL setting "SCSI bus reset delay" | Default SCSI bus reset delay in seconds, per bus, in the Fast!UTIL NVRAM setting of the QLA12160 board. The guide says that after a bus reset the firmware starts no SCSI activity for the set number of seconds. That is an established statement about the setting. Whether the 0x0018 mailbox value starts the same hold-off is inferred (see OP_BUS_RESET). |
| `BUS_RESET_DELAY_MAX_S` | 0xf | established | QLogic QLA12160 hardware installation guide (DC8151101-00 C, 2001), PDF page 21 (printed A-5) | Largest SCSI bus reset delay the Fast!UTIL setting accepts, in seconds, per bus. |
| `CMD_CDB_LENGTH_OFFSET` | 0xa | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | 16-bit CDB length. |
| `CMD_CDB_OFFSET` | 0x14 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | Twelve CDB bytes. |
| `CMD_CONTROL_FLAGS_OFFSET` | 0xc | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | 16-bit control flags: bit 1 head-of-queue tag, bit 2 ordered tag, bit 3 simple tag, bit 5 read, bit 6 write, bit 8 disable auto sense, bit 13 stop queue on check condition (IRIX, Linux and OpenBSD agree on the low bits); bit 7 is reserved in IRIX but named no-fast-post by OpenBSD. |
| `CMD_LUN_OFFSET` | 0x8 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | Command entry byte 8 is the LUN and byte 9 the target, with the bus number in bit 7 of the target byte (OpenBSD packs the pair as one 16-bit field, bus then target then LUN). |
| `CMD_SEGMENTS_OFFSET` | 0x20 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | First data segment of the 32-bit form (address, length, 8 bytes each); in the 64-bit form the first segment starts at 0x28 (low address, high address, length, 12 bytes each) after eight reserved bytes. |
| `CMD_SEGMENT_COUNT_OFFSET` | 0x12 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | 16-bit total data segment count of the command, over all its entries. |
| `CMD_TIMEOUT_OFFSET` | 0x10 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | 16-bit timeout in seconds; OpenBSD rounds a non-zero request up to one second. |
| `CONTROLLER_PROGRAM_WORDS` | 0x361d | inferred | IRIX 6.5 Bedrock-class controller object: the separate ISP12160 controller program it carries is 27,706 bytes, and the program's image header word at index 3 is this value | Length in 16-bit words of the controller program the IRIX 6.5 Bedrock-class object downloads to this part, read from zero-based image word 3. The value is the length of one shipped program. It is established, not a chip fact, and says nothing about the RAM the chip has. |
| `CONT_SEGMENTS_OFFSET` | 0x4 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | First segment of a continuation entry in the 64-bit form (the 32-bit form has four reserved bytes first, so its first segment starts at 8). |
| `DRIVER_SELECTION_TIMEOUT_DEFAULT` | 0xfa | inferred | IRIX 6.5 Octane SCSI driver object: per-bus record defaults for device 0x1216 | Selection timeout the Octane driver stores in its per-bus record and then programs with the selection-timeout command. It is the driver's own default, not a chip default. |
| `ENTRY_HANDLE_OFFSET` | 0x4 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | 32-bit command handle, returned unchanged in the status entry. |
| `ENTRY_HDR_COUNT_OFFSET` | 0x1 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | Header byte 1 is the entry count of the command (the entry plus its continuations); byte 0 is the type, byte 2 a system-defined byte and byte 3 the entry flags (continuation 1, busy 2, bad header 4, bad payload 8). |
| `ENTRY_SIZE` | 0x40 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | Every queue entry is 64 bytes; the request and response queues are arrays of them. |
| `ENTRY_TYPE_COMMAND` | 0x1 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | Command entry with 32-bit data segments: four segments in the entry. |
| `ENTRY_TYPE_COMMAND_A64` | 0x9 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | Command entry with 64-bit data segments: two segments in the entry. The type IRIX uses. |
| `ENTRY_TYPE_CONTINUATION` | 0x2 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | Continuation entry with 32-bit segments: seven per entry. |
| `ENTRY_TYPE_CONTINUATION_A64` | 0xa | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | Continuation entry with 64-bit segments: five per entry. |
| `ENTRY_TYPE_MARKER` | 0x4 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | Marker entry: synchronises the firmware's view of a target after a reset (modifier 0 LUN, 1 target, 2 all). |
| `ENTRY_TYPE_STATUS` | 0x3 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | Status entry, the response to a command. |
| `FIRMWARE_LOAD_ADDRESS` | 0x1000 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | RISC RAM address at which every source loads and starts the image (image header word 2 in the Linux file; OpenBSD and NetBSD hard-code it). |
| `HC_BIOS` | 0x9000 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | The BIOS command; the IRIX source, OpenBSD and NetBSD send it with the data bit clear after a reset so that the RISC runs from RAM, and Linux ORs it into one write with reset and release. The shipped IRIX controller object does not send it. Polarity naming is disputed (see hccr.bios_enable). |
| `HC_CLR_HOST_INT` | 0x6000 | established | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Clear the host-to-RISC interrupt. |
| `HC_CLR_RISC_INT` | 0x7000 | established | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Clear the RISC-to-host interrupt, after releasing the semaphore. |
| `HC_PAUSE_RISC` | 0x2000 | established | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Pause the RISC; wait for the paused bit. |
| `HC_RELEASE_RISC` | 0x3000 | established | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Release the RISC from pause or reset. |
| `HC_RESET_RISC` | 0x1000 | established | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Reset the RISC. |
| `HC_SET_HOST_INT` | 0x5000 | established | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Raise the host-to-RISC interrupt: the last step of issuing a mailbox command. |
| `MARKER_MODIFIER_OFFSET` | 0xa | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | Marker entry modifier byte; LUN at 8 and target at 9 as in a command. |
| `MBA_BUS_MODE_CHANGE` | 0x800e | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Asynchronous: SCSI bus mode transition (LVD to single-ended or back). |
| `MBA_BUS_RESET` | 0x8001 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Asynchronous: SCSI bus reset; mailbox 6 bit 0 is the bus (Linux). |
| `MBA_EXEC_TIMEOUT_RESET` | 0x8006 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Asynchronous: execution timeout reset. |
| `MBA_FAST_POST` | 0x8020 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Asynchronous: fast-posted completion; mailboxes 1 and 2 hold the low and high halves of the command handle. Used only when the fast posting feature is on. |
| `MBA_REQ_QUEUE_WAKEUP` | 0x8005 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Asynchronous: request queue has room again. |
| `MBA_REQ_TRANSFER_ERROR` | 0x8003 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Asynchronous: request queue transfer error. |
| `MBA_RSP_TRANSFER_ERROR` | 0x8004 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Asynchronous: response queue transfer error. |
| `MBA_SYSTEM_ERROR` | 0x8002 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Asynchronous: system error. |
| `MBS_BUSY` | 0x4 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Mailbox 0 reads 4 for a moment after reset; poll until it changes (Linux and IRIX), then mailboxes 1 to 3 hold the product string and mailbox 4 holds 1. |
| `MBS_CMD_ERROR` | 0x4005 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Command error. |
| `MBS_COMPLETE` | 0x4000 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Command complete. |
| `MBS_HOST_IF_ERROR` | 0x4002 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Host interface error. |
| `MBS_INVALID` | 0x4001 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Invalid command. |
| `MBS_PARAM_ERROR` | 0x4006 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Command parameter error. |
| `MBS_TEST_FAILED` | 0x4003 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Test failed (register test, checksum). |
| `OP_ABORT_DEVICE` | 0x16 | inferred | IRIX 6.5 Bedrock-class controller object, which constructs this request and calls the recovery helper that issues it; the Linux qla1280 driver header names the same opcode | Abort device: abort the outstanding requests for one LUN on one target of one channel. Mailbox 1 packs the channel in bit 15, the target in bits 14:8 and the LUN in bits 7:0. Mailboxes 2 and 3 are zero. The object does not expose a request handle, so this command takes the packed selector and no handle. It is separate from the command abort and target reset opcodes. |
| `OP_ABOUT_FIRMWARE` | 0x8 | established | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Report the firmware version: mailboxes 1 to 3 return major, minor and sub-minor, and mailbox 6 attributes (OpenBSD prints it). |
| `OP_BUS_RESET` | 0x18 | inferred | IRIX 6.5 Bedrock-class controller object (the request it builds); mailbox placement matches Linux qla1280's bus reset (driver header and bus-reset routine) (see the ISP1040 unit's OP_BUS_RESET) | Reset one SCSI channel. Mailbox 1 carries a byte the request builder reads from that channel's state; the IRIX kernel driver source sends the channel's bus-reset delay in seconds there (default 1 from a tunable), so seconds is the inferred unit. Mailbox 2 carries the channel number. The delay's meaning is inferred from the ISP1040 unit's reading (seconds, starting a hold-off on the bus), and the 6.5 Octane driver object sends the same command once per bus with the delay in mailbox 1 and the bus number in mailbox 2. Whether the firmware refuses or holds commands for that hold-off, and whether it posts an asynchronous reset event for a reset the host requested, are unknown. |
| `OP_DUMP_RAM` | 0x3 | established | IRIX 6.5 SCSI driver source; Linux qla1280, NetBSD isp and OpenBSD qlw driver headers; stock PROM 6.210 SCSI diagnostic prepares it against this chip | Dump RISC RAM to host memory with a 32-bit address: the pair of OP_LOAD_RAM with the same mailbox layout (Linux sends it in a debug build only). |
| `OP_DUMP_RAM_A64` | 0xa | inferred | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | The 64-bit dump counterpart, named by Linux only; the operand layout is taken to be the load's. |
| `OP_EXEC_FIRMWARE` | 0x2 | established | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Start the loaded firmware. Mailbox 1 is the start address, 0x1000 for the image all sources load. Reply status in mailbox 0 only. The RISC runs out of RAM after a reset and release with the BIOS command, so a reset then execute restarts firmware already in RAM (IRIX does this on a controller reset without reloading). |
| `OP_GET_FIRMWARE_STATUS` | 0x1f | established | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Mailbox 2 returns the number of requests the firmware can hold outstanding (OpenBSD clamps it to 512). |
| `OP_INIT_REQ_QUEUE` | 0x10 | established | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Set up the request queue with a 32-bit address: mailbox 1 entry count, mailboxes 2 and 3 the address high and low halves, mailbox 4 the initial in-pointer. OpenBSD sends this form; the 64-bit form below is what IRIX, Linux and NetBSD send for this part. |
| `OP_INIT_REQ_QUEUE_A64` | 0x52 | established | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Request queue with a 64-bit address: mailbox 1 entry count (IRIX 0x100), mailbox 2 address bits 31:16, mailbox 3 bits 15:0, mailbox 4 the initial in-pointer (IRIX passes its current index), mailbox 6 bits 63:48, mailbox 7 bits 47:32. |
| `OP_INIT_RSP_QUEUE` | 0x11 | established | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Set up the response queue with a 32-bit address: mailbox 1 entry count, mailboxes 2 and 3 the address, mailbox 5 the initial out-pointer. IRIX's mailbox routine skips mailbox 4 for this command; the reason is inferred: mailbox 4 holds the request queue pointer. |
| `OP_INIT_RSP_QUEUE_A64` | 0x53 | established | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Response queue with a 64-bit address: same layout, with mailbox 5 the initial out-pointer and mailbox 4 left alone. IRIX issues this before the request queue; Linux issues the request queue first. |
| `OP_LOAD_RAM` | 0x1 | established | IRIX 6.5 SCSI driver source (firmware download by DMA); Linux qla1280, NetBSD isp and OpenBSD qlw driver headers; stock PROM 6.210 SCSI diagnostic prepares it against this chip | Load RISC RAM from host memory with a 32-bit address: mailbox 1 RISC address, mailbox 2 host address bits 31:16, mailbox 3 bits 15:0, mailbox 4 word count. The shipped IRIX object does not send it for this part (it sends the 64-bit form at 0x09). The words are 16-bit little-endian in host memory, as the chip reads them. |
| `OP_LOAD_RAM_A64` | 0x9 | established | IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Load RISC RAM from host memory with a 64-bit address: mailbox 1 RISC address, mailbox 2 address bits 31:16, mailbox 3 bits 15:0, mailbox 4 word count, mailbox 6 bits 63:48, mailbox 7 bits 47:32. Linux and NetBSD send it and the shipped IRIX object uses it for this part (it uses word-by-word writes only for the ISP1040). The IRIX source names a different 64-bit load opcode, 0x50, which the shipped object does not send. |
| `OP_NOP` | 0x0 | established | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | A no-op: the first command after a reset, to check that the RISC answers (OpenBSD, IRIX source). |
| `OP_READ_RAM_WORD` | 0x5 | established | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Read one RISC RAM word: mailbox 1 address in, mailbox 2 data out. |
| `OP_REGISTER_TEST` | 0x6 | established | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Wrap test: mailboxes 1 to 7 come back unchanged. IRIX and Linux send 0x1111 to 0x7777 or 0xaaaa, 0x5555, 0xaa55, 0x55aa, 0xa5a5, 0x5a5a, 0x2525. |
| `OP_SET_CLOCK_RATE` | 0x34 | established | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Mailbox 1 is the clock in MHz. IRIX sends 80 for the ISP12160 (and 100 for the 1080 and 1280, 60 for the 1040 and 1240); OpenBSD and NetBSD send 100 for the ISP12160, so the part's accepted range is not settled. |
| `OP_SET_DATA_OVERRUN_RECOVERY` | 0x5a | inferred | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | IRIX sends it with mailbox 1 equal to 2; OpenBSD and Linux name it. The values are not described by any source read. |
| `OP_SET_FIRMWARE_FEATURES` | 0x4a | established | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Mailbox 1 is a feature word. IRIX sends 0x322 to every part but the ISP1040 (2 there); OpenBSD sends 2 (LVD notify) only when its NVRAM asks, and NetBSD sends 4 (32-bit RIO) for this part. The feature word in Linux's NVRAM image names bit 0 fast posting, bit 1 LVD transition reports, bit 5 disable synchronous backoff, bit 8 disable reselection fairness; that the mailbox word has the same layout is inferred, and the meaning of IRIX's bit 9 is unknown. |
| `OP_SET_INITIATOR_ID` | 0x30 | established | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Mailbox 1 is (bus << 7) \| initiator id. |
| `OP_SET_PCI_CONTROL` | 0x37 | inferred | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | IRIX sends it with mailboxes 1 and 2 both 2 (one per bus); Linux names it and sends nothing. What the value selects is unknown. |
| `OP_SET_SELECTION_TIMEOUT` | 0x31 | inferred | Linux qla1280 (its driver header and controller set-up code, a driver for the QLA12160 as well), and the NetBSD isp and OpenBSD qlw drivers; IRIX 6.5 Octane SCSI driver object for device 0x1216 | Set the selection timeout. Mailbox 1 is bus 0's value and mailbox 2 is bus 1's, as the three public drivers write them and the Octane driver writes them for this device. Unit milliseconds with a driver default of 250: IRIX's driver header states this for the family and its kernel driver sends one value per bus (the source predates this part, so for the 12160 itself it is inferred). The chip's own default when never programmed is unknown. |
| `OP_SET_SYSTEM_PARAMETER` | 0x45 | inferred | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | IRIX sends it with mailbox 1 equal to 1; Linux names it. What the parameter is is unknown. |
| `OP_VERIFY_CHECKSUM` | 0x7 | established | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Verify the loaded image: mailbox 1 is the start address. The image's 16-bit words sum to zero modulo 65536 (checked on both the public and the IRIX image); OpenBSD, NetBSD and Linux send it, IRIX does not. |
| `OP_WRITE_RAM_WORD` | 0x4 | established | IRIX 6.5 SCSI driver source; IRIX 6.5 Bedrock-class controller object; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header | Write one RISC RAM word: mailbox 1 address, mailbox 2 data. OpenBSD, NetBSD and (for the ISP1040) IRIX load the whole image this way, one command per word. |
| `PCI_BUS_WIDTH_BITS` | 0x40 | established | QLogic ISP12160A data sheet (1999), first page: "64-bit bus master" | Width of the PCI host interface, and so of the data phases the part runs as a bus master, per the data sheet. Whether the board wires the 64-bit lines on each slot or bus is a separate question and is not settled here. |
| `PCI_CLOCK_MHZ` | 0x42 | established | QLogic ISP12160A data sheet (1999), first page: "66-MHz, 64-bit PCI host bus interface" (the /66 version; a /33 version also exists) | PCI clock the data sheet gives for the host interface. The data sheet's own claim; no capture or driver states the clock the board runs. |
| `PCI_DEVICE_ID` | 0x1216 | established | hinv and OpenBSD boot capture of an Origin 350 IO9 board (questions/ip35-io9-pci-wiring.md); IRIX 6.5 Octane SCSI driver object compares device 0x1216 | PCI device ID of the ISP12160 under vendor 0x1077. The capture lists it as 0x12161077 on the IO9 board, and the Octane driver object handles this device as well as the ISP1040's 0x1020. |
| `QUEUE_ENTRIES_IRIX` | 0x100 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | Entries in each queue IRIX configures (256 of 64 bytes, a 0x4000-byte area each). |
| `STATUS_COMPLETION_OFFSET` | 0xa | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | 16-bit completion code: 0 complete, 1 incomplete, 2 DMA error, 4 reset, 5 aborted, 6 timeout, 7 data overrun, 0x15 data underrun, 0x1c queue full, 0x1f wide negotiation failed, 0x20 synchronous negotiation failed. |
| `STATUS_FLAGS_OFFSET` | 0xe | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | 16-bit status flags: bit 0 disconnect, 1 synchronous, 2 parity error, 3 bus reset, 4 device reset, 5 aborted, 6 timeout, 7 negotiation (IRIX header names). |
| `STATUS_RESIDUAL_OFFSET` | 0x14 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | 32-bit residual transfer length. |
| `STATUS_SCSI_STATUS_OFFSET` | 0x8 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | 16-bit SCSI status; bit 9 (0x200) says sense data is valid in the entry. |
| `STATUS_SENSE_LENGTH_OFFSET` | 0x12 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | 16-bit sense length. |
| `STATUS_SENSE_OFFSET` | 0x20 | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | Thirty-two bytes of sense data. |
| `STATUS_STATE_FLAGS_OFFSET` | 0xc | established | IRIX 6.5 SCSI driver source; Linux qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header; IRIX 6.5 Bedrock-class controller object | 16-bit state flags: bit 8 got bus, 9 got target, 10 sent CDB, 11 transferred data, 12 got status, 13 got sense, 14 transfer complete. |
