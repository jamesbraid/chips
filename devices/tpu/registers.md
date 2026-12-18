<!-- generated from devices/tpu/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 162d70e78801a8cf2afed4e789ef8d8108ea662a9434ed7a6806ea9c09b81408 -->

# SGI Tensor Processing Unit (TPU) XIO board: widget, address translation, DMA and sequencer registers

Offsets, widths and field positions are the shipped register header; the driver objects read in full confirm every register the driver touches. The header gives names and masks, not behaviour: where a bit's effect is not shown by driver code it is unknown. Reset values are unknown throughout (the driver writes values after its own reset pulse; it reads no register before writing). Access letters record what the driver does, not what the hardware allows. The board is a Crosstalk widget with 32-bit widget registers, each at the odd word of an 8-byte slot (big-endian low word), and 64-bit sequencer registers.

Unit `tpu`, macro prefix `TPU`.
Default source: shipped register header and shipped driver objects, read in full.

Every item has a grade: established, observed, software expectation, inferred, approximation or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `id` | 0x4 | r | 32 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `status` | 0xc | r | 32 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `err_upper_addr` | 0x14 | r | 32 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `err_lower_addr` | 0x1c | r | 32 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `control` | 0x24 | rw | 32 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `req_timeout` | 0x2c | r | 32 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `intdest_upper_addr` | 0x34 | w | 32 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `intdest_lower_addr` | 0x3c | w | 32 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `err_cmd_word` | 0x44 | r | 32 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `llp_cfg` | 0x4c | r | 32 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `tflush` | 0x54 | rw | 32 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `nic` | 0x5c | rw | 32 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ede` | 0x64 | r | 32 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `int_status` | 0x104 | r | 32 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `int_enable` | 0x10c | r | 32 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `int_status_reset` | 0x114 | w | 32 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `int_addr` | 0x134 | w | 32 | 7 |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `sense` | 0x184 | r | 32 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `leds` | 0x18c | rw | 32 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `att_config` | 0x80004 | rw | 32 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `att_diag` | 0x8000c | rw | 32 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `att_entry` | 0x80400 | rw | 64 | 128 |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `dma_config0` | 0x100000 | rw | 64 | 2 |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `dma_config1` | 0x100008 | rw | 64 | 2 |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `dma_status` | 0x100010 | r | 64 | 2 |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `dma_diag_mode` | 0x100018 | rw | 64 | 2 |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `dma_perf_timer` | 0x100020 | rw | 64 | 2 |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `dma_perf_count` | 0x100028 | rw | 64 | 2 |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `dma_perf_config` | 0x100030 | rw | 64 | 2 |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_risc_i_opcode` | 0x3002e0 | rw | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_risc_mode` | 0x3002e8 | rw | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_x_risc_sadr` | 0x3002f0 | rw | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_coef_bs` | 0x3002f8 | rw | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_coef_inc` | 0x300300 | rw | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_coef_init` | 0x300308 | rw | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_data_bs` | 0x300310 | rw | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_sa_blk_inc` | 0x300318 | rw | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_sa_blk_size` | 0x300320 | rw | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_sa_blk_init` | 0x300328 | rw | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_status` | 0x300330 | r | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_samp_init` | 0x300338 | rw | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_vect_init_inc` | 0x300340 | rw | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_vect_init` | 0x300348 | rw | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_vect_inc` | 0x300350 | rw | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_error_mask` | 0x300358 | rw | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_lba_blk_size` | 0x300360 | rw | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_loop_cnt` | 0x300368 | rw | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_diag_reg` | 0x300370 | r | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_source` | 0x300378 | r | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_pipe_in_bus` | 0x300380 | rw | 64 | 8 |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_r_risc_sadr` | 0x3003c0 | rw | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_samp_inc` | 0x3003c8 | rw | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_o_line_size` | 0x3003d0 | rw | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_i_mask` | 0x3003d8 | rw | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_t_flag` | 0x3003e0 | rw | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_b_flag` | 0x3003e8 | rw | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_diag_part` | 0x3003f0 | rw | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_jmp_cnd` | 0x3003f8 | rw | 64 |  |  | unknown | established | shipped register header and shipped driver objects, read in full |
| `ldi_inst` | 0x300400 | rw | 64 | 128 |  | unknown | established | shipped register header and shipped driver objects, read in full |

### Register `id`

Widget identification: revision, part number and manufacturer number. The driver registers for part 0xc202, manufacturer 0x24, and reads the revision nibble to tell the first ASIC revision (0) from later ones. Bit 0 is set in the header's revision-0 value, as in other Crosstalk widgets.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `rev` | established |  | shipped register header and shipped driver objects, read in full | revision; 0 in the first ASIC, nonzero in the later "Plus" board as the late driver classifies it |
| 27:12 | `part` | established |  | shipped register header and shipped driver objects, read in full | 0xc202 |
| 11:1 | `mfg` | established |  | shipped register header and shipped driver objects, read in full | 0x24; the standard widget header gives bits 11:1, this unit's own header mask covers 10:1, and 0x24 fits either |
| 0 | `one` | inferred |  | shipped register header and shipped driver objects, read in full | set in the revision-0 value the header builds; the standard widget id format has a constant one here (a hypothesis from the format, not read from this board) |

### Register `status`

Crosstalk widget status. The shipped driver only copies it into a register dump (the TPU_REGS ioctl); no code branches on any bit.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `llp_rec_cnt` | established |  | shipped register header and shipped driver objects, read in full |  |
| 23:16 | `llp_tx_cnt` | established |  | shipped register header and shipped driver objects, read in full |  |
| 15:12 | `tx_credit_cnt` | established |  | shipped register header and shipped driver objects, read in full |  |
| 11:10 | `rx_credit_cnt` | established |  | shipped register header and shipped driver objects, read in full |  |
| 6 | `llp_bitmode_8` | established |  | shipped register header and shipped driver objects, read in full |  |
| 5 | `ldi_enable` | established |  | shipped register header and shipped driver objects, read in full |  |
| 4:0 | `pending` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `err_upper_addr`

Error address, upper part (bits 47:32 of the address in the low 16 bits). Read only in the register dump.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `addr` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `err_lower_addr`

Error address, lower 32 bits. Read only in the register dump.

### Register `control`

Crosstalk widget control. The driver pulses soft_reset (set, clear, read back) to stop the sequencer, writes the widget id nibble, and at attach writes xbar_credit (default 4, or the DRIVER_ADMIN value; the installation guide says 3), tag_mode, sys_end and max_trans = 31 while clearing every other bit but the id. The boot firmware writes the id nibble, and in the Origin 3000 firmware tag_mode and max_trans = 31 as well.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `llp_xbar_credit` | established |  | shipped register header and shipped driver objects, read in full |  |
| 20 | `soft_reset` | established |  | shipped register header and shipped driver objects, read in full |  |
| 19 | `tag_mode` | established |  | shipped register header and shipped driver objects, read in full |  |
| 18 | `gbr_mode` | established |  | shipped register header and shipped driver objects, read in full |  |
| 17 | `wr_resp_mode` | established |  | shipped register header and shipped driver objects, read in full |  |
| 16 | `force_bad_pkt` | established |  | shipped register header and shipped driver objects, read in full |  |
| 11 | `clr_rllp_cnt` | established |  | shipped register header and shipped driver objects, read in full |  |
| 10 | `clr_tllp_cnt` | established |  | shipped register header and shipped driver objects, read in full |  |
| 9 | `sys_end` | established |  | shipped register header and shipped driver objects, read in full |  |
| 8:4 | `max_trans` | established |  | shipped register header and shipped driver objects, read in full |  |
| 3:0 | `widget_id` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `req_timeout`

Request time-out value. Read only in the register dump; the driver never writes it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `value` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `intdest_upper_addr`

Interrupt destination, upper word, for the widget (DMA error) interrupt: vector, target widget id and address bits 47:32. Written by the interrupt connect callback for that interrupt.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `vector` | established |  | shipped register header and shipped driver objects, read in full |  |
| 19:16 | `target_id` | established |  | shipped register header and shipped driver objects, read in full |  |
| 15:0 | `addr_upper` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `intdest_lower_addr`

Interrupt destination, lower 32 address bits, for the widget (DMA error) interrupt.

### Register `err_cmd_word`

Error command word (low word of a 64-bit register). The header places a 32-bit data-enable field above bit 31, so that field is in the word at offset 0x40; the driver never reads it. Read only in the register dump.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `didn` | established |  | shipped register header and shipped driver objects, read in full |  |
| 27:24 | `sidn` | established |  | shipped register header and shipped driver objects, read in full |  |
| 23:20 | `pactyp` | established |  | shipped register header and shipped driver objects, read in full |  |
| 19:15 | `tnum` | established |  | shipped register header and shipped driver objects, read in full |  |
| 14 | `coherent` | established |  | shipped register header and shipped driver objects, read in full |  |
| 13:12 | `ds` | established |  | shipped register header and shipped driver objects, read in full |  |
| 11 | `gbr` | established |  | shipped register header and shipped driver objects, read in full |  |
| 10 | `vbpm` | inferred |  | shipped register header and shipped driver objects, read in full | the header's macro for this bit is malformed (unbalanced parenthesis); the position is read from the pattern of its neighbours |
| 9 | `error` | established |  | shipped register header and shipped driver objects, read in full |  |
| 8 | `barrier` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `llp_cfg`

LLP configuration. Read only in the register dump.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 25:16 | `max_retry` | established |  | shipped register header and shipped driver objects, read in full |  |
| 15:10 | `null_to` | established |  | shipped register header and shipped driver objects, read in full |  |
| 9:0 | `max_burst` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `tflush`

Target flush. The header defines an empty mask and the driver never touches it.

### Register `nic`

Number-in-a-can (serial identification chip) access register. Software bit-bangs it to read the board's identification string, which carries Part, Name and Laser tokens; the PROM stores the string in the KLCONFIG record and the kernel matches the Part token to classify the board. The bit-level protocol is the same register used by other Crosstalk boards and is not re-derived here.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:10 | `bmp` | established |  | shipped register header and shipped driver objects, read in full |  |
| 9:2 | `offset` | established |  | shipped register header and shipped driver objects, read in full |  |
| 1 | `data_valid` | established |  | shipped register header and shipped driver objects, read in full |  |
| 0 | `data` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ede`

Error data enable. Read only in the register dump.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `value` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `int_status`

Interrupt status. aux_int_0 is the sequencer barrier interrupt, aux_int_1 the sequencer error interrupt and aux_int_2 the DMA channel error interrupt, each delivered through its own aux address register; the other defined bits are widget and DMA errors reported through the widget interrupt destination. Bits 3 to 6 are never used by the driver.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30 | `link_reset` | established |  | shipped register header and shipped driver objects, read in full |  |
| 29 | `unexp_resp` | established |  | shipped register header and shipped driver objects, read in full |  |
| 28 | `bad_xrsp_pkt` | established |  | shipped register header and shipped driver objects, read in full |  |
| 27 | `bad_xreq_pkt` | established |  | shipped register header and shipped driver objects, read in full |  |
| 26 | `resp_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 25 | `req_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 24 | `bad_addr` | established |  | shipped register header and shipped driver objects, read in full |  |
| 23 | `uns_xop` | established |  | shipped register header and shipped driver objects, read in full |  |
| 22 | `xreq_oflow` | established |  | shipped register header and shipped driver objects, read in full |  |
| 21 | `llp_rec_sn_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 20 | `llp_rec_cb_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 19 | `llp_rr_cnt_int` | established |  | shipped register header and shipped driver objects, read in full |  |
| 18 | `llp_tx_retry` | established |  | shipped register header and shipped driver objects, read in full |  |
| 17 | `llp_tr_cnt_int` | established |  | shipped register header and shipped driver objects, read in full |  |
| 14 | `xlate_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 13 | `dma1_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 12 | `dma0_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 9 | `xrd_req_to` | established |  | shipped register header and shipped driver objects, read in full |  |
| 8 | `xwr_req_to` | established |  | shipped register header and shipped driver objects, read in full |  |
| 6 | `aux_int_6` | established |  | shipped register header and shipped driver objects, read in full |  |
| 5 | `aux_int_5` | established |  | shipped register header and shipped driver objects, read in full |  |
| 4 | `aux_int_4` | established |  | shipped register header and shipped driver objects, read in full |  |
| 3 | `aux_int_3` | established |  | shipped register header and shipped driver objects, read in full |  |
| 2 | `aux_int_2` | established |  | shipped register header and shipped driver objects, read in full |  |
| 1 | `aux_int_1` | established |  | shipped register header and shipped driver objects, read in full |  |
| 0 | `aux_int_0` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `int_enable`

Interrupt enable. The driver never writes it and the three aux interrupts it relies on fire without it, so the reset value or the board default enables at least aux_int_0 to aux_int_2. The header's mask for this register excludes link_reset and the seven aux bits. Same bit layout as int_status.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30 | `link_reset` | established |  | shipped register header and shipped driver objects, read in full |  |
| 29 | `unexp_resp` | established |  | shipped register header and shipped driver objects, read in full |  |
| 28 | `bad_xrsp_pkt` | established |  | shipped register header and shipped driver objects, read in full |  |
| 27 | `bad_xreq_pkt` | established |  | shipped register header and shipped driver objects, read in full |  |
| 26 | `resp_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 25 | `req_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 24 | `bad_addr` | established |  | shipped register header and shipped driver objects, read in full |  |
| 23 | `uns_xop` | established |  | shipped register header and shipped driver objects, read in full |  |
| 22 | `xreq_oflow` | established |  | shipped register header and shipped driver objects, read in full |  |
| 21 | `llp_rec_sn_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 20 | `llp_rec_cb_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 19 | `llp_rr_cnt_int` | established |  | shipped register header and shipped driver objects, read in full |  |
| 18 | `llp_tx_retry` | established |  | shipped register header and shipped driver objects, read in full |  |
| 17 | `llp_tr_cnt_int` | established |  | shipped register header and shipped driver objects, read in full |  |
| 14 | `xlate_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 13 | `dma1_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 12 | `dma0_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 9 | `xrd_req_to` | established |  | shipped register header and shipped driver objects, read in full |  |
| 8 | `xwr_req_to` | established |  | shipped register header and shipped driver objects, read in full |  |
| 6 | `aux_int_6` | established |  | shipped register header and shipped driver objects, read in full |  |
| 5 | `aux_int_5` | established |  | shipped register header and shipped driver objects, read in full |  |
| 4 | `aux_int_4` | established |  | shipped register header and shipped driver objects, read in full |  |
| 3 | `aux_int_3` | established |  | shipped register header and shipped driver objects, read in full |  |
| 2 | `aux_int_2` | established |  | shipped register header and shipped driver objects, read in full |  |
| 1 | `aux_int_1` | established |  | shipped register header and shipped driver objects, read in full |  |
| 0 | `aux_int_0` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `int_status_reset`

Interrupt status reset: writing a bit acknowledges it. The driver writes the full defined mask at attach, 1 to acknowledge the barrier interrupt, 2 for the sequencer error interrupt and the saved status for the widget and channel error interrupts, so aux bits are writable here although the header's mask for this register excludes them. Same bit layout as int_status.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30 | `link_reset` | established |  | shipped register header and shipped driver objects, read in full |  |
| 29 | `unexp_resp` | established |  | shipped register header and shipped driver objects, read in full |  |
| 28 | `bad_xrsp_pkt` | established |  | shipped register header and shipped driver objects, read in full |  |
| 27 | `bad_xreq_pkt` | established |  | shipped register header and shipped driver objects, read in full |  |
| 26 | `resp_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 25 | `req_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 24 | `bad_addr` | established |  | shipped register header and shipped driver objects, read in full |  |
| 23 | `uns_xop` | established |  | shipped register header and shipped driver objects, read in full |  |
| 22 | `xreq_oflow` | established |  | shipped register header and shipped driver objects, read in full |  |
| 21 | `llp_rec_sn_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 20 | `llp_rec_cb_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 19 | `llp_rr_cnt_int` | established |  | shipped register header and shipped driver objects, read in full |  |
| 18 | `llp_tx_retry` | established |  | shipped register header and shipped driver objects, read in full |  |
| 17 | `llp_tr_cnt_int` | established |  | shipped register header and shipped driver objects, read in full |  |
| 14 | `xlate_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 13 | `dma1_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 12 | `dma0_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 9 | `xrd_req_to` | established |  | shipped register header and shipped driver objects, read in full |  |
| 8 | `xwr_req_to` | established |  | shipped register header and shipped driver objects, read in full |  |
| 6 | `aux_int_6` | established |  | shipped register header and shipped driver objects, read in full |  |
| 5 | `aux_int_5` | established |  | shipped register header and shipped driver objects, read in full |  |
| 4 | `aux_int_4` | established |  | shipped register header and shipped driver objects, read in full |  |
| 3 | `aux_int_3` | established |  | shipped register header and shipped driver objects, read in full |  |
| 2 | `aux_int_2` | established |  | shipped register header and shipped driver objects, read in full |  |
| 1 | `aux_int_1` | established |  | shipped register header and shipped driver objects, read in full |  |
| 0 | `aux_int_0` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `int_addr`

Auxiliary interrupt destination, one per aux interrupt (0 to 6, stride 8). Holds address bits 47:32 in bits 23:8 (address bits 31:24 are not carried) and the vector in bits 7:0; the target widget is not in this register. The driver programs 0 (barrier), 1 (sequencer error) and 2 (channel error), and leaves 3 to 6 at the invalid value 0x00ffffff written at attach.

Array of 7 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:8 | `addr` | established |  | shipped register header and shipped driver objects, read in full |  |
| 7:0 | `vector` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `sense`

User definable sense pins, eight external test pins. Read only in the register dump.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `pin` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `leds`

User definable enable for the eight external test pins (the header names them LED drivers). The driver writes 0xffffff00 at attach to gate a constant zero onto the pins, and the privileged external-test ioctl writes an arbitrary pattern.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:8 | `select` | established |  | shipped register header and shipped driver objects, read in full |  |
| 7:0 | `pin_enable` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `att_config`

Address translation configuration: page size code and a per-DMA-engine enable. The driver writes both enables and the page size code of the run before loading the table.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5 | `enable_1` | inferred |  | shipped register header and shipped driver objects, read in full | likewise for DMA engine 1 |
| 4 | `enable_0` | inferred |  | shipped register header and shipped driver objects, read in full | name from the header; that it enables translation for DMA engine 0 is a reading of the name and the init order |
| 2:0 | `page_size` | established |  | shipped register header and shipped driver objects, read in full | 0 16 KB, 1 64 KB, 2 256 KB, 3 1 MB, 4 4 MB, 5 16 MB, 6 64 MB, 7 256 MB; the driver accepts only codes 0 to 5 |

### Register `att_diag`

Address translation diagnostic. The driver writes 0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `parity_force` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `att_entry`

Translation table, 128 entries, one per page of the run. Entry i translates the TPU-side address range [i * page size, (i + 1) * page size). The driver writes the page's DMA address OR valid for each page of the run and zeroes the entries after the run and at attach. The page_addr field is bits 47:14, so 16 KB is the smallest granule.

Array of 128 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 53:50 | `pe` | inferred |  | shipped register header and shipped driver objects, read in full | parity bits by the header's naming (it uses PE for parity error elsewhere); the driver leaves them 0 |
| 49 | `valid` | established |  | shipped register header and shipped driver objects, read in full |  |
| 48 | `ro` | inferred |  | shipped register header and shipped driver objects, read in full | read-only page flag by name; the driver never sets it |
| 47:14 | `page_addr` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `dma_config0`

DMA engine configuration 0 (engine 0 base 0x100000, engine 1 base 0x200000, same layout). The driver writes 0x100000 at attach and later rewrites bits 19:16 with the target widget of the interrupt, so DMA data follows the same path as the interrupt. Bit 20 is the coherent-transaction bit by the driver author's comment.

Array of 2 registers, stride 1048576.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 20 | `coherent` | inferred |  | shipped register header and shipped driver objects, read in full | name from a driver source comment; the shipped objects write the bit and the header does not name it |
| 19:16 | `target_id` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `dma_config1`

DMA engine configuration 1. Initialised and updated exactly like dma_config0; what the two registers separate (read and write direction is the obvious guess) is unknown.

Array of 2 registers, stride 1048576.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 20 | `coherent` | inferred |  | shipped register header and shipped driver objects, read in full | name from a driver source comment |
| 19:16 | `target_id` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `dma_status`

DMA engine status, read by the interrupt handlers and returned to the user after each run. Field names are the header's; the bit effects are not exercised by driver code.

Array of 2 registers, stride 1048576.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 26 | `xlate_oob` | established |  | shipped register header and shipped driver objects, read in full |  |
| 25 | `xlate_inv` | established |  | shipped register header and shipped driver objects, read in full |  |
| 24 | `xlate_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 22 | `prot_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 21 | `wr_req_to` | established |  | shipped register header and shipped driver objects, read in full |  |
| 20 | `rd_req_to` | established |  | shipped register header and shipped driver objects, read in full |  |
| 19 | `pbuf_uflow` | established |  | shipped register header and shipped driver objects, read in full |  |
| 18 | `xpkt_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 17 | `pbuf_oflow` | established |  | shipped register header and shipped driver objects, read in full |  |
| 16 | `resp_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 13 | `stale_pkt` | established |  | shipped register header and shipped driver objects, read in full |  |
| 12 | `ppg_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 11:8 | `pbuf_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 7:4 | `credit_cnt` | established |  | shipped register header and shipped driver objects, read in full |  |
| 3:0 | `req_out` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `dma_diag_mode`

DMA engine diagnostic mode. The driver writes 0 at attach.

Array of 2 registers, stride 1048576.

### Register `dma_perf_timer`

DMA engine performance timer, reset to 0 before each run. The driver and its debug code treat one tick as 10 ns (the debug output computes MB/s from words and ticks).

Array of 2 registers, stride 1048576.

### Register `dma_perf_count`

DMA engine performance counter, reset to 0 before each run; counts 8-byte words moved (the debug output multiplies by 8). Engine 0 is the host-to-TPU direction and engine 1 the TPU-to-host direction by the driver's statistics names.

Array of 2 registers, stride 1048576.

### Register `dma_perf_config`

DMA engine performance configuration. The driver writes 0x1d at attach and before every run; the fields are not decoded anywhere.

Array of 2 registers, stride 1048576.

### Register `ldi_risc_i_opcode`

Sequencer register 0 (register address 92). Host loaded instruction. Cleared by the driver at attach; every run writes 0xfff to it before the boot sequence.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `msw` | established |  | shipped register header and shipped driver objects, read in full |  |
| 31:0 | `lsw` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_risc_mode`

Sequencer register 1 (register address 93). Mode and barrier control of the sequencer's two data ports. Cleared by the driver at attach and before each run; the fields are the header's, and no driver code sets any of them.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `s_risc_mode` | established |  | shipped register header and shipped driver objects, read in full |  |
| 62:59 | `x_risc_opcode` | established |  | shipped register header and shipped driver objects, read in full |  |
| 58:55 | `x_risc_i_code` | established |  | shipped register header and shipped driver objects, read in full |  |
| 54 | `x_port_bit` | established |  | shipped register header and shipped driver objects, read in full |  |
| 53 | `r_port_bit` | established |  | shipped register header and shipped driver objects, read in full |  |
| 52 | `s_reset_msk` | established |  | shipped register header and shipped driver objects, read in full |  |
| 51:50 | `s_sel_tp` | established |  | shipped register header and shipped driver objects, read in full |  |
| 48 | `barrier_r_done` | established |  | shipped register header and shipped driver objects, read in full |  |
| 47 | `barrier_x_done` | established |  | shipped register header and shipped driver objects, read in full |  |
| 46 | `barrier_single_cycle` | established |  | shipped register header and shipped driver objects, read in full |  |
| 45 | `barrier_risc` | established |  | shipped register header and shipped driver objects, read in full |  |
| 44 | `barrier_interrupt` | established |  | shipped register header and shipped driver objects, read in full |  |
| 43 | `barrier_clear_select` | established |  | shipped register header and shipped driver objects, read in full |  |
| 42 | `barrier_cnd_select` | established |  | shipped register header and shipped driver objects, read in full |  |
| 41 | `barrier_lsp_pend` | established |  | shipped register header and shipped driver objects, read in full |  |
| 40 | `barrier_lsp` | established |  | shipped register header and shipped driver objects, read in full |  |
| 39:32 | `barrier_status_code` | established |  | shipped register header and shipped driver objects, read in full |  |
| 31:24 | `s_c_done_code` | established |  | shipped register header and shipped driver objects, read in full |  |
| 21:0 | `x_risc_blk_size` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_x_risc_sadr`

Sequencer register 2 (register address 94). Start address of the transmit port plus test controls. The driver sets read_back here (and p_override in the flag register) while it reads the instruction memory back.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 60:32 | `x_risc_s_adr` | established |  | shipped register header and shipped driver objects, read in full |  |
| 31 | `s_par_force_lsp` | established |  | shipped register header and shipped driver objects, read in full |  |
| 30 | `s_par_force_i` | established |  | shipped register header and shipped driver objects, read in full |  |
| 29 | `s_read_back` | established |  | shipped register header and shipped driver objects, read in full |  |
| 28 | `s_loop_back` | established |  | shipped register header and shipped driver objects, read in full |  |
| 20 | `s_iee` | established |  | shipped register header and shipped driver objects, read in full |  |
| 19:16 | `s_par_force_x` | established |  | shipped register header and shipped driver objects, read in full |  |
| 15:0 | `s_x_port_off` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_coef_bs`

Sequencer register 3 (register address 95). Coefficient block size and two jump codes.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:56 | `s_bk_dmp_code` | established |  | shipped register header and shipped driver objects, read in full |  |
| 53:32 | `s_coef_bs_2` | established |  | shipped register header and shipped driver objects, read in full |  |
| 29:22 | `s_jump_code_7` | established |  | shipped register header and shipped driver objects, read in full |  |
| 21:0 | `s_coef_bs_1` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_coef_inc`

Sequencer register 4 (register address 96). Coefficient incrementer.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 60:32 | `s_coef_inc_2` | established |  | shipped register header and shipped driver objects, read in full |  |
| 28:0 | `s_coef_inc_1` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_coef_init`

Sequencer register 5 (register address 97). Coefficient initial value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 60:32 | `s_coef_init_2` | established |  | shipped register header and shipped driver objects, read in full |  |
| 28:0 | `s_coef_init_1` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_data_bs`

Sequencer register 6 (register address 98). Data block size.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:56 | `s_x_pen_code` | established |  | shipped register header and shipped driver objects, read in full |  |
| 53:32 | `s_data_bs_2` | established |  | shipped register header and shipped driver objects, read in full |  |
| 21:0 | `s_data_bs_1` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_sa_blk_inc`

Sequencer register 7 (register address 99). Start address block incrementer.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 60:32 | `s_sa_blk_inc_2` | established |  | shipped register header and shipped driver objects, read in full |  |
| 28:0 | `s_sa_blk_inc_1` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_sa_blk_size`

Sequencer register 8 (register address 100). Start address block size.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 60:32 | `s_sa_blk_size_2` | established |  | shipped register header and shipped driver objects, read in full |  |
| 28:0 | `s_sa_blk_size_1` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_sa_blk_init`

Sequencer register 9 (register address 101). Start address block initial value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 60:32 | `s_sa_blk_init_2` | established |  | shipped register header and shipped driver objects, read in full |  |
| 28:0 | `s_sa_blk_init_1` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_status`

Sequencer register 10 (register address 102). Status readback; the driver reads it in every sequencer interrupt and returns it to the user. The header defines one status layout beside register 15 and no layout of its own for this register, so applying it here is a reading of the header; the driver never tests a bit. Eight memories A to H carry two parity bits each.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `diag_set` | established |  | shipped register header and shipped driver objects, read in full |  |
| 60 | `wrt_err_inst` | established |  | shipped register header and shipped driver objects, read in full |  |
| 59 | `r_warning` | established |  | shipped register header and shipped driver objects, read in full |  |
| 58 | `x_warning` | established |  | shipped register header and shipped driver objects, read in full |  |
| 57 | `x_fifo_overflow` | established |  | shipped register header and shipped driver objects, read in full |  |
| 56 | `x_fifo_underflow` | established |  | shipped register header and shipped driver objects, read in full |  |
| 55 | `r_fifo_overflow` | established |  | shipped register header and shipped driver objects, read in full |  |
| 54 | `r_fifo_underflow` | established |  | shipped register header and shipped driver objects, read in full |  |
| 53 | `pc_overflow` | established |  | shipped register header and shipped driver objects, read in full |  |
| 52:49 | `xmit_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 48 | `lsp_in_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 47 | `rd_err_inst` | established |  | shipped register header and shipped driver objects, read in full |  |
| 46 | `inst_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 45 | `r_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 44 | `x_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 43 | `force_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 42 | `disable_parity` | established |  | shipped register header and shipped driver objects, read in full |  |
| 41 | `cpf_done` | established |  | shipped register header and shipped driver objects, read in full |  |
| 40 | `bulk_mem_dump_ready` | established |  | shipped register header and shipped driver objects, read in full |  |
| 39 | `input_opcode_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 38 | `input_ieee_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 37 | `input_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 36 | `u_mem_odd_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 35 | `mem_a_upper_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 34 | `mem_a_lower_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 33 | `mem_b_upper_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 32 | `mem_b_lower_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 31 | `mem_c_upper_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 30 | `mem_c_lower_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 29 | `mem_d_upper_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 28 | `mem_d_lower_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 27 | `mem_e_upper_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 26 | `mem_e_lower_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 25 | `mem_f_upper_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 24 | `mem_f_lower_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 23 | `mem_g_upper_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 22 | `mem_g_lower_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 21 | `mem_h_upper_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 20 | `mem_h_lower_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 19:17 | `fp_a_overflow_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 16:14 | `fp_b_overflow_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 13 | `fx_add_overflow_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 12 | `port_1_overflow_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 11 | `port_2_overflow_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 10:0 | `sm_status` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_samp_init`

Sequencer register 11 (register address 103). Receive sample initial value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 60:32 | `r_samp_init_2` | established |  | shipped register header and shipped driver objects, read in full |  |
| 28:0 | `r_samp_init_1` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_vect_init_inc`

Sequencer register 12 (register address 104). Receive vector initial incrementer.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 60:32 | `r_vect_init_inc_2` | established |  | shipped register header and shipped driver objects, read in full |  |
| 28:0 | `r_vect_init_inc_1` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_vect_init`

Sequencer register 13 (register address 105). Receive vector initial value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 60:32 | `r_vect_init_2` | established |  | shipped register header and shipped driver objects, read in full |  |
| 28:0 | `r_vect_init_1` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_vect_inc`

Sequencer register 14 (register address 106). Receive vector incrementer.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 60:32 | `r_vect_inc_2` | established |  | shipped register header and shipped driver objects, read in full |  |
| 28:0 | `r_vect_inc_1` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_error_mask`

Sequencer register 15 (register address 107). Error interrupt mask, cleared by the driver; same layout as the status register. The header's mask for it omits diag_set.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `diag_set` | established |  | shipped register header and shipped driver objects, read in full |  |
| 60 | `wrt_err_inst` | established |  | shipped register header and shipped driver objects, read in full |  |
| 59 | `r_warning` | established |  | shipped register header and shipped driver objects, read in full |  |
| 58 | `x_warning` | established |  | shipped register header and shipped driver objects, read in full |  |
| 57 | `x_fifo_overflow` | established |  | shipped register header and shipped driver objects, read in full |  |
| 56 | `x_fifo_underflow` | established |  | shipped register header and shipped driver objects, read in full |  |
| 55 | `r_fifo_overflow` | established |  | shipped register header and shipped driver objects, read in full |  |
| 54 | `r_fifo_underflow` | established |  | shipped register header and shipped driver objects, read in full |  |
| 53 | `pc_overflow` | established |  | shipped register header and shipped driver objects, read in full |  |
| 52:49 | `xmit_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 48 | `lsp_in_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 47 | `rd_err_inst` | established |  | shipped register header and shipped driver objects, read in full |  |
| 46 | `inst_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 45 | `r_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 44 | `x_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 43 | `force_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 42 | `disable_parity` | established |  | shipped register header and shipped driver objects, read in full |  |
| 41 | `cpf_done` | established |  | shipped register header and shipped driver objects, read in full |  |
| 40 | `bulk_mem_dump_ready` | established |  | shipped register header and shipped driver objects, read in full |  |
| 39 | `input_opcode_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 38 | `input_ieee_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 37 | `input_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 36 | `u_mem_odd_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 35 | `mem_a_upper_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 34 | `mem_a_lower_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 33 | `mem_b_upper_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 32 | `mem_b_lower_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 31 | `mem_c_upper_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 30 | `mem_c_lower_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 29 | `mem_d_upper_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 28 | `mem_d_lower_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 27 | `mem_e_upper_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 26 | `mem_e_lower_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 25 | `mem_f_upper_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 24 | `mem_f_lower_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 23 | `mem_g_upper_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 22 | `mem_g_lower_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 21 | `mem_h_upper_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 20 | `mem_h_lower_pe` | established |  | shipped register header and shipped driver objects, read in full |  |
| 19:17 | `fp_a_overflow_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 16:14 | `fp_b_overflow_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 13 | `fx_add_overflow_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 12 | `port_1_overflow_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 11 | `port_2_overflow_err` | established |  | shipped register header and shipped driver objects, read in full |  |
| 10:0 | `sm_status` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_lba_blk_size`

Sequencer register 16 (register address 108). Block size and jump-code bytes.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:48 | `s_lba_blk_size` | established |  | shipped register header and shipped driver objects, read in full |  |
| 47:40 | `s_j_3` | established |  | shipped register header and shipped driver objects, read in full |  |
| 39:32 | `s_j_2` | established |  | shipped register header and shipped driver objects, read in full |  |
| 31:24 | `s_j_1` | established |  | shipped register header and shipped driver objects, read in full |  |
| 23:16 | `s_j_0` | established |  | shipped register header and shipped driver objects, read in full |  |
| 15:8 | `s_jump_code_3` | established |  | shipped register header and shipped driver objects, read in full |  |
| 7:0 | `s_jump_code_2` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_loop_cnt`

Sequencer register 17 (register address 109). Loop counter for the instruction queue plus jump and branch controls.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `s_loop_cnt` | established |  | shipped register header and shipped driver objects, read in full |  |
| 31 | `s_loop_sel_1` | established |  | shipped register header and shipped driver objects, read in full |  |
| 30 | `s_loop_sel_2` | established |  | shipped register header and shipped driver objects, read in full |  |
| 28 | `s_manual` | established |  | shipped register header and shipped driver objects, read in full |  |
| 27:20 | `s_jump_code_1` | established |  | shipped register header and shipped driver objects, read in full |  |
| 19:12 | `s_jump_code_0` | established |  | shipped register header and shipped driver objects, read in full |  |
| 11:6 | `s_b_branch_addr_0` | established |  | shipped register header and shipped driver objects, read in full |  |
| 5:0 | `s_a_branch_addr_0` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_diag_reg`

Sequencer register 18 (register address 110). Diagnostic readback.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `value` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_source`

Sequencer register 19 (register address 111). Timer and barrier source, read in the barrier interrupt and returned to the user as the timer word. The barrier status bits repeat the barrier bits of register 1 shifted down by 32.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `timer` | established |  | shipped register header and shipped driver objects, read in full |  |
| 30:25 | `ibar_stat` | established |  | shipped register header and shipped driver objects, read in full |  |
| 24 | `pend_hold_src` | established |  | shipped register header and shipped driver objects, read in full |  |
| 23 | `ibar_wait_src` | established |  | shipped register header and shipped driver objects, read in full |  |
| 22 | `lsp_barrier_src` | established |  | shipped register header and shipped driver objects, read in full |  |
| 21 | `pend_src` | established |  | shipped register header and shipped driver objects, read in full |  |
| 20 | `risc_src` | established |  | shipped register header and shipped driver objects, read in full |  |
| 19 | `single_cycle_src` | established |  | shipped register header and shipped driver objects, read in full |  |
| 18 | `x_done_src` | established |  | shipped register header and shipped driver objects, read in full |  |
| 17 | `r_done_src` | established |  | shipped register header and shipped driver objects, read in full |  |
| 16 | `barrier_r_done` | established |  | shipped register header and shipped driver objects, read in full |  |
| 15 | `barrier_x_done` | established |  | shipped register header and shipped driver objects, read in full |  |
| 14 | `barrier_single_cycle` | established |  | shipped register header and shipped driver objects, read in full |  |
| 13 | `barrier_risc` | established |  | shipped register header and shipped driver objects, read in full |  |
| 12 | `barrier_interrupt` | established |  | shipped register header and shipped driver objects, read in full |  |
| 11 | `barrier_clear_select` | established |  | shipped register header and shipped driver objects, read in full |  |
| 10 | `barrier_cnd_select` | established |  | shipped register header and shipped driver objects, read in full |  |
| 8 | `barrier_lsp` | established |  | shipped register header and shipped driver objects, read in full |  |
| 7:0 | `barrier_status_code` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_pipe_in_bus`

Sequencer registers 20 to 27 (register addresses 112 to 119): input pipe start address and block size, eight buses. The header builds a value from a byte address (shifted right by 3, so the unit is 8-byte words) and a block size. Cleared by the driver.

Array of 8 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 60:32 | `start_addr` | established |  | shipped register header and shipped driver objects, read in full |  |
| 21:0 | `blk_size` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_r_risc_sadr`

Sequencer register 28 (register address 120). Receive block size and start address (the header calls this register the receive block size).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:56 | `s_c_done` | established |  | shipped register header and shipped driver objects, read in full |  |
| 55:48 | `s_bk_dmp` | established |  | shipped register header and shipped driver objects, read in full |  |
| 47:32 | `s_rcv_blk_size` | established |  | shipped register header and shipped driver objects, read in full |  |
| 28:0 | `r_risc_s_adr` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_samp_inc`

Sequencer register 29 (register address 121). Receive sample increment.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 60:32 | `r_samp_inc_2` | established |  | shipped register header and shipped driver objects, read in full |  |
| 28:0 | `r_samp_inc_1` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_o_line_size`

Sequencer register 30 (register address 122). Receive output line size.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 60:32 | `r_o_line_size_2` | established |  | shipped register header and shipped driver objects, read in full |  |
| 28:0 | `r_o_line_size_1` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_i_mask`

Sequencer register 31 (register address 123). Port offsets, warning masks and host barrier controls. The driver writes host_barrier_disable at attach and before each run; the other fields are the header's.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:48 | `s_r_port_off` | established |  | shipped register header and shipped driver objects, read in full |  |
| 47 | `s_angle_mem` | established |  | shipped register header and shipped driver objects, read in full |  |
| 46:43 | `s_par_force_r` | established |  | shipped register header and shipped driver objects, read in full |  |
| 42 | `s_r_wrn_msk` | established |  | shipped register header and shipped driver objects, read in full |  |
| 41 | `s_x_wrn_msk` | established |  | shipped register header and shipped driver objects, read in full |  |
| 39 | `s_host_barrier_pend` | established |  | shipped register header and shipped driver objects, read in full |  |
| 38 | `s_host_barrier_disable` | established |  | shipped register header and shipped driver objects, read in full |  |
| 37 | `s_host_barrier_logic_cnd` | established |  | shipped register header and shipped driver objects, read in full |  |
| 36 | `s_host_barrier_ibar_wait` | established |  | shipped register header and shipped driver objects, read in full |  |
| 35 | `s_host_barrier_lsp_barrier` | established |  | shipped register header and shipped driver objects, read in full |  |
| 34 | `s_host_barrier_single_cycle` | established |  | shipped register header and shipped driver objects, read in full |  |
| 33 | `s_host_barrier_x_done` | established |  | shipped register header and shipped driver objects, read in full |  |
| 32 | `s_host_barrier_r_done` | established |  | shipped register header and shipped driver objects, read in full |  |
| 28:0 | `s_add_line_count` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_t_flag`

Sequencer register 32 (register address 124). Flag register T. The driver clears it and otherwise never writes it; same layout as the B flag.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `lsp_bp_rst` | established |  | shipped register header and shipped driver objects, read in full |  |
| 14 | `jmp_rst` | established |  | shipped register header and shipped driver objects, read in full |  |
| 13 | `c_err_stat_clear` | established |  | shipped register header and shipped driver objects, read in full |  |
| 12 | `r_sys_go` | established |  | shipped register header and shipped driver objects, read in full |  |
| 11 | `risc_barrier_set` | established |  | shipped register header and shipped driver objects, read in full |  |
| 10 | `chain_go` | established |  | shipped register header and shipped driver objects, read in full |  |
| 9 | `boot` | established |  | shipped register header and shipped driver objects, read in full |  |
| 8 | `p_override` | established |  | shipped register header and shipped driver objects, read in full |  |
| 7 | `diag_stat_clear` | established |  | shipped register header and shipped driver objects, read in full |  |
| 6 | `err_stat_clear` | established |  | shipped register header and shipped driver objects, read in full |  |
| 5 | `sys_go` | established |  | shipped register header and shipped driver objects, read in full |  |
| 4 | `advance_adr` | established |  | shipped register header and shipped driver objects, read in full |  |
| 3 | `b_interrupt_clear` | established |  | shipped register header and shipped driver objects, read in full |  |
| 2 | `p_reset` | established |  | shipped register header and shipped driver objects, read in full |  |
| 1 | `timer_stat_clear` | established |  | shipped register header and shipped driver objects, read in full |  |
| 0 | `timer_start` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_b_flag`

Sequencer register 33 (register address 125). Flag register B, the driver's control register. Bits are strobes or levels written in sequence: attach pulses sys_go then chain_go with p_override held; a run writes boot with p_override and then boot, r_sys_go and 0; the interrupt handlers set and clear one clear bit each (read-modify-write, set then toggle off).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `lsp_bp_rst` | established |  | shipped register header and shipped driver objects, read in full |  |
| 14 | `jmp_rst` | established |  | shipped register header and shipped driver objects, read in full |  |
| 13 | `c_err_stat_clear` | established |  | shipped register header and shipped driver objects, read in full |  |
| 12 | `r_sys_go` | established |  | shipped register header and shipped driver objects, read in full |  |
| 11 | `risc_barrier_set` | established |  | shipped register header and shipped driver objects, read in full |  |
| 10 | `chain_go` | established |  | shipped register header and shipped driver objects, read in full |  |
| 9 | `boot` | established |  | shipped register header and shipped driver objects, read in full |  |
| 8 | `p_override` | established |  | shipped register header and shipped driver objects, read in full |  |
| 7 | `diag_stat_clear` | established |  | shipped register header and shipped driver objects, read in full |  |
| 6 | `err_stat_clear` | established |  | shipped register header and shipped driver objects, read in full |  |
| 5 | `sys_go` | established |  | shipped register header and shipped driver objects, read in full |  |
| 4 | `advance_adr` | established |  | shipped register header and shipped driver objects, read in full |  |
| 3 | `b_interrupt_clear` | established |  | shipped register header and shipped driver objects, read in full |  |
| 2 | `p_reset` | established |  | shipped register header and shipped driver objects, read in full |  |
| 1 | `timer_stat_clear` | established |  | shipped register header and shipped driver objects, read in full |  |
| 0 | `timer_start` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_diag_part`

Sequencer register 34 (register address 126). Diagnostic compare. The driver writes 0xdeadbeefcafefeed here at attach and before each run; the value is a pattern, not a field layout.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `value` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_jmp_cnd`

Sequencer register 35 (register address 127). Jump condition masks.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:56 | `s_j_7` | established |  | shipped register header and shipped driver objects, read in full |  |
| 55:48 | `s_j_6` | established |  | shipped register header and shipped driver objects, read in full |  |
| 47:40 | `s_j_5` | established |  | shipped register header and shipped driver objects, read in full |  |
| 39:32 | `s_j_4` | established |  | shipped register header and shipped driver objects, read in full |  |
| 31:24 | `s_jump_code_6` | established |  | shipped register header and shipped driver objects, read in full |  |
| 23:16 | `s_jump_code_5` | established |  | shipped register header and shipped driver objects, read in full |  |
| 15:8 | `s_jump_code_4` | established |  | shipped register header and shipped driver objects, read in full |  |
| 7:0 | `s_timer_code` | established |  | shipped register header and shipped driver objects, read in full |  |

### Register `ldi_inst`

Sequencer instruction memory: 64 instructions of two 64-bit words, upper word first (element 2i is the upper word of instruction i, element 2i + 1 the lower word); register addresses 128 to 255. Layout of the two words is the LDI_INST_UPPER and LDI_INST_LOWER words below. The driver fills every instruction with the barrier-wait instruction at attach and loads instruction 0 with a bootstrap DMA before a run; reading instruction memory needs read_back in the x_risc_sadr register and p_override in the B flag.

Array of 128 registers, stride 8.

## Words

| Word | Width | Grade | Source |
|---|---|---|---|
| `LDI_INST_LOWER` | 64 | established | shipped register header (instruction word macros) |
| `LDI_INST_UPPER` | 64 | established | shipped register header (instruction word macros); driver objects build exactly two instructions |

### Word `LDI_INST_LOWER`

Lower word of a sequencer instruction.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `host_addr` | established |  | shipped register header (instruction word macros) | host (TPU-side translated) byte address shifted right by 3, an 8-byte word number |
| 31:0 | `block` | established |  | shipped register header (instruction word macros) | block length in 8-byte words |

### Word `LDI_INST_UPPER`

Upper word of a sequencer instruction; only bits 30:0 are defined (the header masks the stored word with 0x7fffffff). The register-address field overlays the low byte; instructions that carry an LSP opcode use its low 4 bits instead (the header gives the opcode the same shift as the register address).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30:27 | `icode` | established |  | shipped register header (instruction word macros); driver objects build exactly two instructions | instruction class, see the ICODE constants |
| 26:25 | `xsel` | established |  | shipped register header (instruction word macros); driver objects build exactly two instructions | destination select of a DMA instruction: 0 pipe, 1 coefficient, 2 data, 3 instruction memory |
| 24:8 | `mask` | established |  | shipped register header (instruction word macros); driver objects build exactly two instructions | 17-bit barrier and status mask; bit positions match the barrier bits of the source register |
| 7:0 | `reg_addr` | established |  | shipped register header (instruction word macros); driver objects build exactly two instructions | sequencer register address for register-load and DMA-reset instructions |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `ATT_PAGE_16K` | 0x0 | established | shipped register header and shipped driver objects, read in full | page size code |
| `ATT_PAGE_16M` | 0x5 | established | shipped register header and shipped driver objects, read in full | page size code |
| `ATT_PAGE_1M` | 0x3 | established | shipped register header and shipped driver objects, read in full | page size code |
| `ATT_PAGE_256K` | 0x2 | established | shipped register header and shipped driver objects, read in full | page size code |
| `ATT_PAGE_256M` | 0x7 | established | shipped register header and shipped driver objects, read in full | page size code defined by the header; the driver rejects it |
| `ATT_PAGE_4M` | 0x4 | established | shipped register header and shipped driver objects, read in full | page size code |
| `ATT_PAGE_64K` | 0x1 | established | shipped register header and shipped driver objects, read in full | page size code |
| `ATT_PAGE_64M` | 0x6 | established | shipped register header and shipped driver objects, read in full | page size code defined by the header; the driver rejects it |
| `ATT_REGS_OFFSET` | 0x80000 | established | shipped register header and shipped driver objects, read in full | address translation block |
| `ATT_SIZE` | 0x80 | established | shipped register header and shipped driver objects, read in full | translation table entries |
| `DMA0_REGS_OFFSET` | 0x100000 | established | shipped register header and shipped driver objects, read in full | DMA engine 0 block |
| `DMA1_REGS_OFFSET` | 0x200000 | established | shipped register header and shipped driver objects, read in full | DMA engine 1 block |
| `ICODE_BARRIER_WAIT` | 0xa | established | shipped register header and shipped driver objects, read in full | instruction class used by the driver: fills unused instruction memory; waits for the barrier and interrupts the host |
| `ICODE_BLOCK` | 0x1 | established | shipped register header and shipped driver objects, read in full | instruction class name from the header |
| `ICODE_CPF` | 0x2 | established | shipped register header and shipped driver objects, read in full | instruction class name from the header |
| `ICODE_C_WRITE` | 0xb | established | shipped register header and shipped driver objects, read in full | instruction class name from the header |
| `ICODE_DMA` | 0x6 | established | shipped register header and shipped driver objects, read in full | instruction class name from the header |
| `ICODE_DMA_RESET` | 0x8 | established | shipped register header and shipped driver objects, read in full | instruction class used by the driver: the bootstrap load of instruction memory and registers |
| `ICODE_I_DMA_CTR` | 0xc | established | shipped register header and shipped driver objects, read in full | instruction class name from the header |
| `ICODE_JUMP2` | 0x3 | established | shipped register header and shipped driver objects, read in full | instruction class name from the header |
| `ICODE_JUMP3` | 0x4 | established | shipped register header and shipped driver objects, read in full | instruction class name from the header |
| `ICODE_L_SREG` | 0x5 | established | shipped register header and shipped driver objects, read in full | instruction class name from the header |
| `ICODE_MIS_CLK` | 0x7 | established | shipped register header and shipped driver objects, read in full | instruction class name from the header, which also gives it the name PIPE_CLK |
| `ICODE_NOP` | 0x9 | established | shipped register header and shipped driver objects, read in full | instruction class name from the header |
| `ICODE_OPCODE` | 0x0 | established | shipped register header and shipped driver objects, read in full | instruction class name from the header |
| `ICODE_R_SEL` | 0xe | established | shipped register header and shipped driver objects, read in full | instruction class name from the header |
| `ICODE_TST` | 0xf | established | shipped register header and shipped driver objects, read in full | instruction class name from the header |
| `ICODE_X_SEL` | 0xd | established | shipped register header and shipped driver objects, read in full | instruction class name from the header |
| `IM_BIT_B_INTERRUPT` | 0xc | established | shipped register header and shipped driver objects, read in full | bit number in the instruction mask field (field bit 0 is instruction bit 8); the driver uses X_DONE on the bootstrap and B_INTERRUPT with RISC on the barrier-wait |
| `IM_BIT_CLEAR_SELECT` | 0xb | established | shipped register header and shipped driver objects, read in full | bit number in the instruction mask field (field bit 0 is instruction bit 8); the driver uses X_DONE on the bootstrap and B_INTERRUPT with RISC on the barrier-wait |
| `IM_BIT_CND_SELECT` | 0xa | established | shipped register header and shipped driver objects, read in full | bit number in the instruction mask field (field bit 0 is instruction bit 8); the driver uses X_DONE on the bootstrap and B_INTERRUPT with RISC on the barrier-wait |
| `IM_BIT_LSP_ENABLE` | 0x8 | established | shipped register header and shipped driver objects, read in full | bit number in the instruction mask field (field bit 0 is instruction bit 8); the driver uses X_DONE on the bootstrap and B_INTERRUPT with RISC on the barrier-wait |
| `IM_BIT_RISC` | 0xd | established | shipped register header and shipped driver objects, read in full | bit number in the instruction mask field (field bit 0 is instruction bit 8); the driver uses X_DONE on the bootstrap and B_INTERRUPT with RISC on the barrier-wait |
| `IM_BIT_R_DONE` | 0x10 | established | shipped register header and shipped driver objects, read in full | bit number in the instruction mask field (field bit 0 is instruction bit 8); the driver uses X_DONE on the bootstrap and B_INTERRUPT with RISC on the barrier-wait |
| `IM_BIT_SINGLE_CYCLE` | 0xe | established | shipped register header and shipped driver objects, read in full | bit number in the instruction mask field (field bit 0 is instruction bit 8); the driver uses X_DONE on the bootstrap and B_INTERRUPT with RISC on the barrier-wait |
| `IM_BIT_X_DONE` | 0xf | established | shipped register header and shipped driver objects, read in full | bit number in the instruction mask field (field bit 0 is instruction bit 8); the driver uses X_DONE on the bootstrap and B_INTERRUPT with RISC on the barrier-wait |
| `INST_MEM_COUNT` | 0x40 | established | shipped register header and shipped driver objects, read in full | sequencer instructions |
| `LDI_BOOT_BLOCK` | 0xa4 | established | shipped register header and shipped driver objects, read in full | words fetched by the bootstrap DMA: 36 register words plus 128 instruction words |
| `LDI_BOOT_REG_ADDR` | 0x5c | established | shipped register header and shipped driver objects, read in full | register address where the bootstrap DMA lands, the first of the 36 loadable sequencer registers |
| `LDI_REGS_OFFSET` | 0x300000 | established | shipped register header and shipped driver objects, read in full | sequencer block |
| `LSP_IO_LBA` | 0x3 | established | shipped register header and shipped driver objects, read in full | opcode name from the header; the driver never issues one and the header does not say what any does |
| `LSP_IO_LCA` | 0x1 | established | shipped register header and shipped driver objects, read in full | opcode name from the header; the driver never issues one and the header does not say what any does |
| `LSP_IO_LMA` | 0x7 | established | shipped register header and shipped driver objects, read in full | opcode name from the header; the driver never issues one and the header does not say what any does |
| `LSP_IO_LRA` | 0x5 | established | shipped register header and shipped driver objects, read in full | opcode name from the header; the driver never issues one and the header does not say what any does |
| `LSP_IO_LSA` | 0x2 | established | shipped register header and shipped driver objects, read in full | opcode name from the header; the driver never issues one and the header does not say what any does |
| `LSP_IO_NOP` | 0x0 | established | shipped register header and shipped driver objects, read in full | opcode name from the header; the driver never issues one and the header does not say what any does |
| `LSP_IO_PAR` | 0x4 | established | shipped register header and shipped driver objects, read in full | opcode name from the header; the driver never issues one and the header does not say what any does |
| `LSP_IO_SBA` | 0x9 | established | shipped register header and shipped driver objects, read in full | opcode name from the header; the driver never issues one and the header does not say what any does |
| `LSP_IO_SCA` | 0x8 | established | shipped register header and shipped driver objects, read in full | opcode name from the header; the driver never issues one and the header does not say what any does |
| `LSP_IO_SMA` | 0xa | established | shipped register header and shipped driver objects, read in full | opcode name from the header; the driver never issues one and the header does not say what any does |
| `LSP_IO_SRA` | 0xb | established | shipped register header and shipped driver objects, read in full | opcode name from the header; the driver never issues one and the header does not say what any does |
| `LSP_IO_SST` | 0xf | established | shipped register header and shipped driver objects, read in full | opcode name from the header; the driver never issues one and the header does not say what any does |
| `STATE_IDLE` | 0x1 | established | shipped register header and shipped driver objects, read in full | driver device state; not a hardware value |
| `WIDGET_MFGR_NUM` | 0x24 | established | shipped register header and shipped driver objects, read in full | Crosstalk widget manufacturer number |
| `WIDGET_NIC` | 0x5c | established | shipped register header and shipped driver objects, read in full | offset of the number-in-a-can register |
| `WIDGET_PART_NUM` | 0xc202 | established | shipped register header and shipped driver objects, read in full | Crosstalk widget part number; the driver registers for it and the boot firmware matches it |
| `XSEL_COEF` | 0x1 | established | shipped register header and shipped driver objects, read in full | xsel field value name from the header; INST is used by the bootstrap DMA |
| `XSEL_DATA` | 0x2 | established | shipped register header and shipped driver objects, read in full | xsel field value name from the header; INST is used by the bootstrap DMA |
| `XSEL_INST` | 0x3 | established | shipped register header and shipped driver objects, read in full | xsel field value name from the header; INST is used by the bootstrap DMA |
| `XSEL_PIPE` | 0x0 | established | shipped register header and shipped driver objects, read in full | xsel field value name from the header; INST is used by the bootstrap DMA |
| `XTK_REGS_OFFSET` | 0x0 | established | shipped register header and shipped driver objects, read in full | widget register block |
