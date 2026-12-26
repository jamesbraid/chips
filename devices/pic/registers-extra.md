<!-- generated from devices/pic/registers-extra.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 b988dbb97e7e18378610580da77bd4d3677f5d603d1241b91314e3c8312223de -->

# PIC bits outside the census

Unit `pic_extra`, macro prefix `PIC`.
Default source: public SGI PIC register header (include/asm-ia64/sn/pci/pic.h, pinned linux-2.4.37 tree, GPL); SGI Altix PIC structure and PCI bridge provider (linux-5.3 pin, arch/ia64/include/asm/sn/pic.h, pcibr_provider.h, arch/ia64/sn/pci/pcibr/); public Linux and OpenBSD PIC driver flag tables; shipped IRIX 6.5.30 IP35 pcibr flag routine (static reading).

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `wid_stat` | 0x8 | r | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pic.h (struct pic) |
| `wid_err_upper` | 0x10 | r | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pic.h (struct pic) |
| `wid_int_upper` | 0x30 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pic.h (struct pic) |
| `wid_tst_pin_ctrl` | 0x70 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pic.h (struct pic) |
| `pci_err_upper` | 0xd0 | r | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pic.h (struct pic) |
| `buf_addr_match` | 0x300 | r | 64 | 32 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pic.h (struct pic) |
| `buf_flush_w_touch` | 0x400 | rw | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pic.h (struct pic) |
| `buf_flush_wo_touch` | 0x408 | rw | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pic.h (struct pic) |
| `buf_inflight` | 0x410 | rw | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pic.h (struct pic) |
| `buf_prefetch` | 0x418 | rw | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pic.h (struct pic) |
| `buf_total_pci_retry` | 0x420 | rw | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pic.h (struct pic) |
| `buf_max_pci_retry` | 0x428 | rw | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pic.h (struct pic) |
| `buf_max_latency` | 0x430 | rw | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pic.h (struct pic) |
| `buf_clear_all` | 0x438 | rw | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pic.h (struct pic) |
| `pcix_timeout` | 0x638 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pic.h (struct pic) |
| `pcix_read_buf_addr` | 0xa00 | r | 64 | 16 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pic.h (struct pic) |
| `pcix_read_buf_attr` | 0xa08 | r | 64 | 16 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pic.h (struct pic) |
| `pcix_write_buf_addr` | 0xb00 | r | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pic.h (struct pic) |
| `pcix_write_buf_attr` | 0xb08 | r | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pic.h (struct pic) |
| `pcix_write_buf_valid` | 0xb10 | r | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pic.h (struct pic) |
| `int_ate_mp` | 0x12000 | unknown | 64 | 1024 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pic.h (struct pic) |

### Register `wid_stat`

Widget status, the second word of the standard widget configuration block (`p_wid_stat`). Offset, width and name are the header definition. The SHub 1 PROM reads it once per bus while attaching the PIC and keeps bit 33, the bus mode (1 = PCI-X, from the accessor name `mode_get`; inferred); no other bit is used. The 2.4-era header's register list marks it read-only and no code read writes it. Layout: word `STATUS_REG`, where bit 33 is `pci_x_active`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 35:34 | `pci_x_speed` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |  |
| 33 | `pcix_mode` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e | Bus mode: 1 is PCI-X, 0 conventional PCI. The SHub 1 PROM keeps it as bit 0 of a speed-and-mode halfword in its bus record. |
| 31:24 | `llp_rec_cnt` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |  |
| 23:16 | `llp_tx_cnt` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |  |
| 15:12 | `rx_credit_cnt` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |  |
| 11:8 | `tx_credit_cnt` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |  |

### Register `wid_err_upper`

Widget error address, upper word (`p_wid_err_upper`); the lower word is the census register `bus_err`. Offset, width and name are the header definition. Access is the 2.4-era header's register list (read-only); no IRIX object or Altix driver reaches this register, so nothing confirms the direction or the behaviour. Layout: word `ERR_UPPER_REG`.

### Register `wid_int_upper`

Widget interrupt destination, upper word (`p_wid_int_upper`); the lower word is the census register `intr_dst_target_id`. Offset, width and name are the header definition. Access is the 2.4-era header's register list (read/write); no IRIX object or Altix driver reaches this register, so nothing confirms the direction or the behaviour. Layout: word `INT_DEST_UPPER_REG`.

### Register `wid_tst_pin_ctrl`

Test pin control (`p_wid_tst_pin_ctrl`), the one slot of the bridge-specific block between the response words and the address-lock error register. Offset, width and name are the header definition. Access is the 2.4-era header's register list (read/write); no IRIX object or Altix driver reaches this register, so nothing confirms the direction or the behaviour. Layout: word `TEST_PIN_CTRL_REG`.

### Register `pci_err_upper`

PCI bus error address, upper word (`p_pci_err_upper`); the lower word is the census register `pci_bus_addr`. Offset, width and name are the header definition. Access is the 2.4-era header's register list (read-only); no IRIX object or Altix driver reaches this register, so nothing confirms the direction or the behaviour. Layout: word `PCI_ERR_UPPER_REG`.

### Register `buf_addr_match`

Buffer address match registers: sixteen pairs, upper word then lower word, sixteen bytes per pair (`p_buf_addr_match[n].upper` and `.lower`). Offset, width and name are the header definition. Access is the 2.4-era header's register list (read-only); no IRIX object or Altix driver reaches this register, so nothing confirms the direction or the behaviour. Per pair the upper word is the layout `BUF_MATCH_UPPER_REG` and the lower word `BUF_MATCH_LOWER_REG`.

Array of 32 registers, stride 8.

### Register `buf_flush_w_touch`

Performance monitor block n, word 0 (`p_buf_count[n].flush_w_touch`): eight blocks of eight words, 0x40 bytes apart. The header comment marks them even-numbered buffers only; the 2.4-era header describes each counter (see the `BUF_*_REG` words). Offset, width and name are the header definition. Access is the 2.4-era header's register list (read/write); no IRIX object or Altix driver reaches this register, so nothing confirms the direction or the behaviour. Counter layout: word `BUF_FLUSH_W_TOUCH_REG`; a word write clears it.

Array of 8 registers, stride 64.

### Register `buf_flush_wo_touch`

Performance monitor block n, word 1 (`flush_wo_touch`). Offset, width and name are the header definition. Access is the 2.4-era header's register list (read/write); no IRIX object or Altix driver reaches this register, so nothing confirms the direction or the behaviour. Counter layout: word `BUF_FLUSH_WO_TOUCH_REG`; a word write clears it.

Array of 8 registers, stride 64.

### Register `buf_inflight`

Performance monitor block n, word 2 (`inflight`). Offset, width and name are the header definition. Access is the 2.4-era header's register list (read/write); no IRIX object or Altix driver reaches this register, so nothing confirms the direction or the behaviour. Counter layout: word `BUF_INFLIGHT_REG`; a word write clears it.

Array of 8 registers, stride 64.

### Register `buf_prefetch`

Performance monitor block n, word 3 (`prefetch`). Offset, width and name are the header definition. Access is the 2.4-era header's register list (read/write); no IRIX object or Altix driver reaches this register, so nothing confirms the direction or the behaviour. Counter layout: word `BUF_PREFETCH_REG`; a word write clears it.

Array of 8 registers, stride 64.

### Register `buf_total_pci_retry`

Performance monitor block n, word 4 (`total_pci_retry`). Offset, width and name are the header definition. Access is the 2.4-era header's register list (read/write); no IRIX object or Altix driver reaches this register, so nothing confirms the direction or the behaviour. Counter layout: word `BUF_TOTAL_RETRY_REG`; a word write clears it.

Array of 8 registers, stride 64.

### Register `buf_max_pci_retry`

Performance monitor block n, word 5 (`max_pci_retry`). Offset, width and name are the header definition. Access is the 2.4-era header's register list (read/write); no IRIX object or Altix driver reaches this register, so nothing confirms the direction or the behaviour. Counter layout: word `BUF_MAX_RETRY_REG`; a word write clears it.

Array of 8 registers, stride 64.

### Register `buf_max_latency`

Performance monitor block n, word 6 (`max_latency`). Offset, width and name are the header definition. Access is the 2.4-era header's register list (read/write); no IRIX object or Altix driver reaches this register, so nothing confirms the direction or the behaviour. Counter layout: word `BUF_MAX_LATENCY_REG`; a word write clears it.

Array of 8 registers, stride 64.

### Register `buf_clear_all`

Performance monitor block n, word 7 (`clear_all`). Offset, width and name are the header definition. Access is the 2.4-era header's register list (read/write); no IRIX object or Altix driver reaches this register, so nothing confirms the direction or the behaviour. The header says any access to it clears all seven counters of the same block.

Array of 8 registers, stride 64.

### Register `pcix_timeout`

PCI-X timeout (`p_pcix_timeout`), the eighth word of the PCI-X register block that follows the seven census registers. Offset, width and name are the header definition (the 2.4-era structure, the v5.3 structure and the register table agree on 0x638). The SGI register table puts the PCI-X timeout reload value here (`PCIX_READ_REQ_TOUT_REG`) and nothing at 0xf8, where the 2.4-era register list has a read-only entry. No direction is stated; nothing in the SN2 driver or the IRIX objects reaches this register.

### Register `pcix_read_buf_addr`

PCI-X read buffer n, address word (`p_pcix_read_buf_64[n].p_buf_addr`); the attribute word of the same buffer follows it. Offset, width and name are the header definition. Access is the 2.4-era header's register list (read-only); no IRIX object or Altix driver reaches this register, so nothing confirms the direction or the behaviour.

Array of 16 registers, stride 16.

### Register `pcix_read_buf_attr`

PCI-X read buffer n, attribute word (`p_buf_attr`). Offset, width and name are the header definition. Access is the 2.4-era header's register list (read-only); no IRIX object or Altix driver reaches this register, so nothing confirms the direction or the behaviour. Layout: word `PCIX_READ_BUF_ATTR_REG`.

Array of 16 registers, stride 16.

### Register `pcix_write_buf_addr`

PCI-X write buffer n, address word (`p_pcix_write_buf_64[n].p_buf_addr`); the attribute, valid and one unused word follow at eight-byte steps. Offset, width and name are the header definition. Access is the 2.4-era header's register list (read-only); no IRIX object or Altix driver reaches this register, so nothing confirms the direction or the behaviour.

Array of 8 registers, stride 32.

### Register `pcix_write_buf_attr`

PCI-X write buffer n, attribute word (`p_buf_attr`). Offset, width and name are the header definition. Access is the 2.4-era header's register list (read-only); no IRIX object or Altix driver reaches this register, so nothing confirms the direction or the behaviour. Layout: word `PCIX_WRITE_BUF_ATTR_REG`.

Array of 8 registers, stride 32.

### Register `pcix_write_buf_valid`

PCI-X write buffer n, valid word (`p_buf_valid`). Offset, width and name are the header definition. Access is the 2.4-era header's register list (read-only); no IRIX object or Altix driver reaches this register, so nothing confirms the direction or the behaviour. Layout: word `PCIX_WRITE_BUF_VALID_REG`.

Array of 8 registers, stride 32.

### Register `int_ate_mp`

Second copy of the internal translation entries with manual parity generation (`p_int_ate_ram_mp`); the census register `int_ate` is the automatic-parity copy. No IRIX routine reaches this range. Offset, width and name are the header definition; the 2.4-era register list stops short of the translation RAM, so no direction is stated, and nothing in the SN2 driver or the IRIX objects reaches it. What a write here does to the automatic-parity copy is unknown; a PIC specification would settle it.

Array of 1024 registers, stride 8.

## Words

| Word | Width | Grade | Source |
|---|---|---|---|
| `ARB_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_arb_u) |
| `BUF_CLEAR_ALL_REG` | 64 | established | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |
| `BUF_FLUSH_WO_TOUCH_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_flush_wo_touch_u) |
| `BUF_FLUSH_W_TOUCH_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_flush_w_touch_u) |
| `BUF_INFLIGHT_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_inflight_u) |
| `BUF_MATCH_LOWER_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_buf_lower_addr_match_u) |
| `BUF_MATCH_UPPER_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_buf_upper_addr_match_u) |
| `BUF_MAX_LATENCY_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_max_latency_u) |
| `BUF_MAX_RETRY_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_max_pci_retry_u) |
| `BUF_PREFETCH_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_prefetch_u) |
| `BUF_TOTAL_RETRY_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_total_pci_retry_u) |
| `BUS_TIMEOUT_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_bus_timeout_u) |
| `CMD_WORD_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_cmd_word_bus_err_u) |
| `CONTROL_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_control_reg_u) |
| `DEBUG_PORT_CTRL_REG` | 64 | established | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |
| `DEVICE_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_device_reg_u) |
| `DIR_MAP_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_dir_map_u) |
| `ERR_INT_VIEW_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |
| `ERR_LOWER_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_lower_bus_err_u) |
| `ERR_UPPER_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_upper_bus_err_u) |
| `ID_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_id_reg_u) |
| `INT_ADDR_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_addr_u) |
| `INT_DEST_LOWER_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_int_desc_lower_u) |
| `INT_DEST_UPPER_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_int_desc_upper_u) |
| `INT_DEVICE_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_device_u) |
| `INT_ENABLE_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |
| `INT_FORCE_ALWAYS_REG` | 64 | established | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |
| `INT_FORCE_PIN_REG` | 64 | established | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |
| `INT_HOST_ERR_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_host_err_u) |
| `INT_MODE_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_mode_u) |
| `INT_RESET_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |
| `INT_STATUS_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |
| `LINK_ERR_ADDR_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_addr_lkerr_u) |
| `LLP_CFG_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_llp_cfg_u) |
| `MAP_FAULT_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_map_fault_u) |
| `MULT_INT_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |
| `PCIX_DMA_ERR_ADDR_REG` | 64 | established | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |
| `PCIX_DMA_ERR_ATTR_REG` | 64 | established | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |
| `PCIX_ERR_ADDR_REG` | 64 | established | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |
| `PCIX_ERR_ATTR_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pcix_err_attr_u) |
| `PCIX_ERR_DATA_REG` | 64 | established | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |
| `PCIX_PIO_SPLIT_ERR_ADDR_REG` | 64 | established | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |
| `PCIX_PIO_SPLIT_ERR_ATTR_REG` | 64 | established | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |
| `PCIX_READ_BUF_ATTR_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_px_read_buf_attr_u) |
| `PCIX_READ_REQ_TOUT_REG` | 64 | established | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |
| `PCIX_TIMEOUT_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pcix_read_req_to_u) |
| `PCIX_WRITE_BUF_ATTR_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_px_write_buf_attr_u) |
| `PCIX_WRITE_BUF_VALID_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_px_write_buf_valid_u) |
| `PCI_ERR_LOWER_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pci_err_lower_u) |
| `PCI_ERR_UPPER_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pci_err_upper_u) |
| `RAM_PERR_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_ram_perr_u) |
| `REQ_TIMEOUT_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_pci_req_to_u) |
| `RESP_CLEAR_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_resp_clear_u) |
| `RESP_ERR_LOWER_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_pci_rbuf_err_lower_u) |
| `RESP_ERR_UPPER_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_pci_rbuf_err_upper_u) |
| `RESP_STATUS_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_resp_status_u) |
| `RRB_EVEN_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_even_resp_u) |
| `RRB_ODD_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_odd_resp_u) |
| `STATUS_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_stat_reg_u) |
| `TARG_FLUSH_REG` | 64 | established | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |
| `TEST_PIN_CTRL_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_test_pin_cntl_u) |
| `TYPE1_CFG_REG` | 64 | established | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_type1_cfg_u) |
| `WR_FLUSH_REG` | 64 | established | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |

### Word `ARB_REG`

Arbitration: request wait tick and enable, grant freeze, bridge high and low priority enables, and device-broke bits (names only).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:20 | `dev_broke` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_arb_u) |  |
| 17:16 | `req_wait_tick` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_arb_u) |  |
| 11:8 | `req_wait_en` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_arb_u) |  |
| 7 | `disarb` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_arb_u) | Named by the SGI header only; the revision-01 register table reserves bit 7. |
| 6 | `freeze_gnt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_arb_u) |  |
| 4:3 | `en_bridge_hi` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_arb_u) |  |
| 1:0 | `en_bridge_lo` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_arb_u) |  |

### Word `BUF_CLEAR_ALL_REG`

Performance block word 7 (0x438 and every 0x40 after): clears the counters of its block.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `value` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) |  |

### Word `BUF_FLUSH_WO_TOUCH_REG`

Performance counter, per even buffer block: flushes with no data used. A word write clears it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `notouch_cnt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_flush_wo_touch_u) |  |

### Word `BUF_FLUSH_W_TOUCH_REG`

Performance counter, per even buffer block: flushes after at least one data use. A word write clears it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `touch_cnt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_flush_w_touch_u) |  |

### Word `BUF_INFLIGHT_REG`

Performance counter, per even buffer block: bus clocks a request spent in flight. A word write clears it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `inflight_cnt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_inflight_u) |  |

### Word `BUF_MATCH_LOWER_REG`

Read response buffer address match, lower word.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `filled` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_buf_lower_addr_match_u) |  |
| 62 | `armed` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_buf_lower_addr_match_u) |  |
| 61 | `flush` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_buf_lower_addr_match_u) |  |
| 60 | `xerr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_buf_lower_addr_match_u) |  |
| 59 | `pkterr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_buf_lower_addr_match_u) |  |
| 58 | `timeout` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_buf_lower_addr_match_u) |  |
| 57 | `prefetch` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_buf_lower_addr_match_u) |  |
| 56 | `precise` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_buf_lower_addr_match_u) |  |
| 55:48 | `dw_be` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_buf_lower_addr_match_u) |  |
| 47:32 | `upp_addr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_buf_lower_addr_match_u) |  |
| 31:0 | `low_addr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_buf_lower_addr_match_u) |  |

### Word `BUF_MATCH_UPPER_REG`

Read response buffer address match, upper word: buffer state flags and the upper address and byte enables.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `filled` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_buf_upper_addr_match_u) |  |
| 30 | `armed` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_buf_upper_addr_match_u) |  |
| 29 | `flush` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_buf_upper_addr_match_u) |  |
| 28 | `xerr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_buf_upper_addr_match_u) |  |
| 27 | `pkterr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_buf_upper_addr_match_u) |  |
| 26 | `timeout` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_buf_upper_addr_match_u) |  |
| 25 | `prefetch` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_buf_upper_addr_match_u) |  |
| 24 | `precise` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_buf_upper_addr_match_u) |  |
| 23:16 | `dw_be` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_buf_upper_addr_match_u) |  |
| 15:0 | `upp_addr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_buf_upper_addr_match_u) |  |

### Word `BUF_MAX_LATENCY_REG`

Performance counter, per even buffer block: longest request latency in bus clocks. A word write clears it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `max_latency_cnt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_max_latency_u) |  |

### Word `BUF_MAX_RETRY_REG`

Performance counter, per even buffer block: largest retry count for one request. A word write clears it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `max_retry_cnt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_max_pci_retry_u) |  |

### Word `BUF_PREFETCH_REG`

Performance counter, per even buffer block: requests from the prefetcher. A word write clears it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `prefetch_cnt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_prefetch_u) |  |

### Word `BUF_TOTAL_RETRY_REG`

Performance counter, per even buffer block: PCI retries that matched the buffer tag. A word write clears it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `retry_cnt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_total_pci_retry_u) |  |

### Word `BUS_TIMEOUT_REG`

PIO retry control: retry hold-off and retry count for programmed I/O to the PCI bus. IRIX clears the low ten bits for one specific device pair (meaning unknown).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 20:16 | `pci_retry_hld` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_bus_timeout_u) |  |
| 9:0 | `pci_retry_cnt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_bus_timeout_u) |  |

### Word `CMD_WORD_REG`

Held Crosstalk command word. Same layout is used for the bus-side error word and the link-side error word (request FIFO overflow, unexpected response).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `didn` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_cmd_word_bus_err_u) |  |
| 27:24 | `sidn` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_cmd_word_bus_err_u) |  |
| 23:20 | `pactyp` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_cmd_word_bus_err_u) |  |
| 19:15 | `tnum` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_cmd_word_bus_err_u) |  |
| 14 | `coherent` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_cmd_word_bus_err_u) |  |
| 13:12 | `ds` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_cmd_word_bus_err_u) |  |
| 11 | `gbr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_cmd_word_bus_err_u) |  |
| 10 | `vbpm` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_cmd_word_bus_err_u) |  |
| 9 | `error` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_cmd_word_bus_err_u) |  |
| 8 | `barrier` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_cmd_word_bus_err_u) |  |

### Word `CONTROL_REG`

Widget control. Fields from the register structure plus the mask definitions in bridge.h for the bits the structure leaves reserved (bus, device and function number, parity enables, no-snoop and relaxed ordering). IRIX attach writes bits 55:48, 31:29 and 21 (README, "Registers whose use is established by reading the code" and "The bits 55:48 write in pic_attach2").

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `no_snoop` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/bridge.h (PIC_CTRL_ / PIC_ISR_ masks) | No-snoop control bit (PIC_CTRL_NO_SNOOP). Effect on PCI-X attributes is inferred from the name. IRIX attach clears bits 62:61. |
| 61 | `relax_order` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/bridge.h (PIC_CTRL_ / PIC_ISR_ masks) | Relaxed-ordering control bit (PIC_CTRL_RELAX_ORDER); effect inferred from the name. |
| 55:48 | `bus_num` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/bridge.h (PIC_CTRL_ / PIC_ISR_ masks) | Bus number field (PIC_CTRL_BUS_NUM). IRIX attach clears bits 55:48 and writes the caller value there (established); that it is the bus number the PIC presents in PCI-X attributes is inferred. |
| 47:43 | `dev_num` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/bridge.h (PIC_CTRL_ / PIC_ISR_ masks) | Device number field (PIC_CTRL_DEV_NUM). IRIX attach clears bits 47:40, which covers this field and the function field. |
| 42:40 | `fun_num` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/bridge.h (PIC_CTRL_ / PIC_ISR_ masks) | Function number field (PIC_CTRL_FUN_NUM). |
| 31 | `par_en_ate` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/bridge.h (PIC_CTRL_ / PIC_ISR_ masks) | Parity enable, translation RAM (PIC_CTRL_PAR_EN_ATE). IRIX attach sets bits 31:30 always. |
| 30 | `par_en_resp` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/bridge.h (PIC_CTRL_ / PIC_ISR_ masks) | Parity enable, response RAM (PIC_CTRL_PAR_EN_RESP). |
| 29 | `par_en_req` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/bridge.h (PIC_CTRL_ / PIC_ISR_ masks) | Parity enable, request path (PIC_CTRL_PAR_EN_REQ). IRIX attach sets it unless the revision is 1 (established). The public workaround list says revision A must not enable write-request RAM parity checking; tying the two is inferred (README, "Revision differences"). |
| 27:24 | `rst_pin_n` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_control_reg_u) | PCI reset pins, one bit per pin (name and the four-bit mask in bridge.h only). |
| 22 | `mem_swap` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_control_reg_u) | 1 enables memory byte swapping (SGI register table). Which lanes it swaps is in README, "DMA address attributes and byte placement". |
| 21 | `page_size` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_control_reg_u) | Translation page size: 0 is 4 KiB, 1 is 16 KiB; conventional PCI mode only (SGI register table). The Altix kernel sets it from its page size; IRIX attach sets it always. |
| 16 | `f_bad_pkt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_control_reg_u) | Force bad packet (name only). |
| 15:12 | `llp_xbar_crd` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_control_reg_u) | Link-layer crossbar credit count. |
| 11 | `clr_rllp_cnt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_control_reg_u) | Clear the receive link-layer counter. |
| 10 | `clr_tllp_cnt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_control_reg_u) | Clear the transmit link-layer counter. |
| 9 | `sys_end` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_control_reg_u) | System endianness: 1 big-endian, 0 little-endian (SGI register table; the little-endian SN2 PROMs clear it). |
| 5:4 | `pci_speed` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_control_reg_u) | PCI bus speed select input, read only (SGI register table). IRIX reads it through its speed accessor; the code values are not stated. |
| 3:0 | `widget_id` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_control_reg_u) | This widget number on the Crosstalk link (inferred from the name; IRIX attach merges the widget number into the register). |

### Word `DEBUG_PORT_CTRL_REG`

Debug port selection (0x70). The SGI register table gives this layout for the slot the SGI headers call test pin control (`TEST_PIN_CTRL_REG`, the Bridge-family form). No code read reaches the register; the table is the PIC's own design source.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `debug_sel_u` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) |  |
| 15:12 | `debug_m_u` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) |  |
| 11:4 | `debug_sel_l` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) |  |
| 3:0 | `debug_m_l` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) |  |

### Word `DEVICE_REG`

Per-device control. Bit 19 is swap_direct (README, "Device-register bit 19 (swap_direct)").

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29 | `en_virtual1` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_device_reg_u) | Named by the SGI header only; the revision-01 register table reserves bits 31:29. |
| 28 | `en_error_lock` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_device_reg_u) |  |
| 27 | `en_page_chk` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_device_reg_u) |  |
| 26 | `force_pci_par` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_device_reg_u) |  |
| 25 | `en_virtual0` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_device_reg_u) |  |
| 23 | `dir_wrt_gen` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_device_reg_u) |  |
| 22 | `dev_size` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_device_reg_u) |  |
| 21 | `real_time` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_device_reg_u) |  |
| 19 | `swap_direct` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_device_reg_u) | Byte swap of the 32-bit direct window. |
| 18 | `prefetch` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_device_reg_u) |  |
| 17 | `precise` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_device_reg_u) |  |
| 16 | `coherent` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_device_reg_u) |  |
| 15 | `barrier` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_device_reg_u) |  |
| 14 | `gbr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_device_reg_u) |  |
| 13 | `dev_swap` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_device_reg_u) |  |
| 12 | `dev_io_mem` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_device_reg_u) |  |
| 11:0 | `dev_off` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_device_reg_u) | Device offset, 12 bits. |

### Word `DIR_MAP_REG`

Direct map: relocates a 2 GiB PCI window onto Crosstalk. IRIX writes widget at 23:20, offset at 16:0 (in units of 2 GiB) and bit 17 only for a translation equal to 0x20000000.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:20 | `dir_w_id` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_dir_map_u) | Target widget number for the direct window. |
| 17 | `dir_add512` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_dir_map_u) | Add 512 MiB to the base; takes effect only when dir_off is 0 (SGI register table). |
| 16:0 | `dir_off` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_dir_map_u) | Window offset, 2 GiB units (bit 0 is Crosstalk address bit 31). |

### Word `ERR_INT_VIEW_REG`

Error interrupt view: records an error whether or not it is enabled. Cleared by any write to the interrupt reset register. The header structure has no bits 45:42 here; the SGI register table does, as in the status word.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 45 | `pcix_split_msg_pe` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |  |
| 44 | `pcix_split_emsg` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |  |
| 43 | `pcix_split_to` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |  |
| 42 | `pcix_unex_comp` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |  |
| 41 | `int_ram_perr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 40 | `bus_arb_broke` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 39 | `pci_x_req_tout` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 38 | `pci_x_tabort` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 37 | `pci_x_perr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 36 | `pci_x_serr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 35 | `pci_x_mretry` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 34 | `pci_x_mtout` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 33 | `pci_x_da_parity` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 32 | `pci_x_ad_parity` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 30 | `pmu_page_fault` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 29 | `unexpected_resp` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 28 | `bad_xresp_packet` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 27 | `bad_xreq_packet` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 26 | `resp_xtalk_error` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 25 | `req_xtalk_error` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 24 | `invalid_access` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 23 | `unsupported_xop` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 22 | `xreq_fifo_oflow` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 21 | `llp_rec_snerror` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 20 | `llp_rec_cberror` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 19 | `llp_rcty` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 18 | `llp_tx_retry` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 17 | `llp_tcty` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 15 | `pci_abort` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 14 | `pci_parity` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 13 | `pci_serr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 12 | `pci_perr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 11 | `pci_master_tout` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 10 | `pci_retry_cnt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |
| 9 | `xread_req_tout` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_err_int_view_u) |  |

### Word `ERR_LOWER_REG`

Widget error address, lower word: the address held when a bus-side error is logged; bits 47:32 repeat the upper word.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 47:32 | `upp_addr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_lower_bus_err_u) |  |
| 31:0 | `low_addr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_lower_bus_err_u) |  |

### Word `ERR_UPPER_REG`

Widget error address, upper word: the upper 16 address bits held when a bus-side error is logged. Held until the error group is cleared.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `upp_addr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_upper_bus_err_u) |  |

### Word `ID_REG`

Widget identification. Layout of the JTAG-style identification word: revision, part number, manufacturer. Bit 0 has no field in the header; the register table defines it as reading one. The compare value in the SHub 1 PROM for the low twelve bits is 0x049, and the Origin 3000 CPU PROM requires bit 0 set, which agrees (README, "What identifies a PIC").

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `rev_num` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_id_reg_u) | Part revision. IRIX attach accepts 1, 2 and 3 and names them A, B and C. The public header calls 1 revision A. |
| 27:12 | `part_num` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_id_reg_u) | Part number: 0xd102 for bus 0 and 0xd112 for bus 1 (SGI header macros PIC_WIDGET_PART_NUM_BUS0 and _BUS1, tested with manufacturer 0x24). The SGI register table gives the bus number as the second hex digit and puts the bus-1 block 0x800000 above bus 0. |
| 11:1 | `mfg_num` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_id_reg_u) | Manufacturer number, 0x24 (36). IRIX and the SHub 1 PROM both compare it against 36. |
| 0 | `lsb` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e | Always reads as one. |

### Word `INT_ADDR_REG`

Per-pin host address: 48-bit destination address and the 8-bit vector (bit position) in the host register.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 55:48 | `int_fld` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_addr_u) | Vector. |
| 47:0 | `int_addr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_addr_u) | Destination address. |

### Word `INT_DEST_LOWER_REG`

Interrupt destination, lower word: full destination address and the target widget. IRIX reads and writes target widget bits 51:48.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 51:48 | `target_id` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_int_desc_lower_u) |  |
| 47:32 | `upp_addr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_int_desc_lower_u) |  |
| 31:0 | `low_addr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_int_desc_lower_u) |  |

### Word `INT_DEST_UPPER_REG`

Interrupt destination, upper word: the high 16 bits of the host address plus the target widget.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:16 | `target_id` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_int_desc_upper_u) |  |
| 15:0 | `upp_addr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_int_desc_upper_u) |  |

### Word `INT_DEVICE_REG`

Interrupt device select: a two-bit device number every three bits, naming the device whose buffers a pin interrupt flushes. The SGI register table reserves the third bit (the PIC has four devices); the 2.4-era header declares three-bit fields, the Bridge-family form. IRIX attach writes 0x6db6db, which is device 3 in every field.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 22:21 | `int7_dev` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |  |
| 19:18 | `int6_dev` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |  |
| 16:15 | `int5_dev` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |  |
| 13:12 | `int4_dev` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |  |
| 10:9 | `int3_dev` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |  |
| 7:6 | `int2_dev` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |  |
| 4:3 | `int1_dev` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |  |
| 1:0 | `int0_dev` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |  |

### Word `INT_ENABLE_REG`

Interrupt enable: bit n enables the status bit n. The header says all bits are zero after reset. IRIX attach ORs in 0x00003eff7ffffe00 (bits 30:9, 39:32 and 45:41); bit 40 (arbitration failure) and the low byte stay clear.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 45 | `pcix_split_msg_pe` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/bridge.h (PIC_CTRL_ / PIC_ISR_ masks) | Enable for PCI-X split message parity error. |
| 44 | `pcix_split_emsg` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/bridge.h (PIC_CTRL_ / PIC_ISR_ masks) | Enable for PCI-X split error message. |
| 43 | `pcix_split_to` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/bridge.h (PIC_CTRL_ / PIC_ISR_ masks) | Enable for PCI-X split completion timeout. |
| 42 | `pcix_unex_comp` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/bridge.h (PIC_CTRL_ / PIC_ISR_ masks) | Enable for PCI-X unexpected completion. |
| 41 | `int_ram_perr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 40 | `bus_arb_broke` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 39 | `pci_x_req_tout` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 38 | `pci_x_tabort` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 37 | `pci_x_perr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 36 | `pci_x_serr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 35 | `pci_x_mretry` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 34 | `pci_x_mtout` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 33 | `pci_x_da_parity` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 32 | `pci_x_ad_parity` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 30 | `pmu_page_fault` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 29 | `unexpected_resp` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 28 | `bad_xresp_packet` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 27 | `bad_xreq_packet` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 26 | `resp_xtalk_error` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 25 | `req_xtalk_error` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 24 | `invalid_access` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 23 | `unsupported_xop` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 22 | `xreq_fifo_oflow` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 21 | `llp_rec_snerror` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 20 | `llp_rec_cberror` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 19 | `llp_rcty` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 18 | `llp_tx_retry` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 17 | `llp_tcty` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 15 | `pci_abort` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 14 | `pci_parity` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 13 | `pci_serr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 12 | `pci_perr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 11 | `pci_master_tout` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 10 | `pci_retry_cnt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 9 | `xread_req_tout` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |
| 7:0 | `int_state` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_enable_u) |  |

### Word `INT_FORCE_ALWAYS_REG`

Force-always register of one pin (0x180 to 0x1b8).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) | A write forces the pin interrupt. |

### Word `INT_FORCE_PIN_REG`

Force-with-pin register of one pin (0x1c0 to 0x1f8).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) | A write forces the pin interrupt. |

### Word `INT_HOST_ERR_REG`

Host error field: the bit position in the host interrupt register that an error sets.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `bridge_err_fld` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_host_err_u) |  |

### Word `INT_MODE_REG`

Interrupt mode: one bit per pin. IRIX attach writes zero.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `clr_pkt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_mode_u) | Per-pin mode bit named enable-clear-packet. IRIX attach writes zero. OpenBSD sets a pin's bit when it connects a handler, with a comment that the bit makes a high-to-low transition of that pin send an interrupt-clear packet (one code path shared by Bridge, XBridge and PIC: the driver author's statement, not a PIC measurement). The packet format and whether PIC revision 3 behaves so are unknown; a PIC specification or a bus capture of one pin release would settle it. |

### Word `INT_RESET_REG`

Interrupt reset: write only. A one at an error bit clears that bit and rearms the error registers; bit 6 clears the multiple-error indication. Bits 5:0 are group strobes, as on the Bridge family: the SGI register table names them and the status bits each clears, and IRIX attach writes 0x7f, all seven. Silicon behaviour is not measured.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 45 | `pcix_split_msg_pe` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/bridge.h (PIC_CTRL_ / PIC_ISR_ masks) | Clear PCI-X split message parity error. |
| 44 | `pcix_split_emsg` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/bridge.h (PIC_CTRL_ / PIC_ISR_ masks) | Clear PCI-X split error message. |
| 43 | `pcix_split_to` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/bridge.h (PIC_CTRL_ / PIC_ISR_ masks) | Clear PCI-X split completion timeout. |
| 42 | `pcix_unex_comp` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/bridge.h (PIC_CTRL_ / PIC_ISR_ masks) | Clear PCI-X unexpected completion. |
| 41 | `int_ram_perr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 40 | `bus_arb_broke` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 39 | `pci_x_req_tout` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 38 | `pci_x_tabort` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 37 | `pci_x_perr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 36 | `pci_x_serr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 35 | `pci_x_mretry` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 34 | `pci_x_mtout` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 33 | `pci_x_da_parity` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 32 | `pci_x_ad_parity` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 30 | `pmu_page_fault` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 29 | `unexpected_resp` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 28 | `bad_xresp_packet` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 27 | `bad_xreq_packet` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 26 | `resp_xtalk_error` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 25 | `req_xtalk_error` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 24 | `invalid_access` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 23 | `unsupported_xop` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 22 | `xreq_fifo_oflow` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 21 | `llp_rec_snerror` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 20 | `llp_rec_cberror` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 19 | `llp_rcty` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 18 | `llp_tx_retry` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 17 | `llp_tcty` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 15 | `pci_abort` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 14 | `pci_parity` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 13 | `pci_serr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 12 | `pci_perr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 11 | `pci_master_tout` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 10 | `pci_retry_cnt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 9 | `xread_req_tout` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 6 | `multi_clr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_rst_u) |  |
| 5 | `crp_grp_clr` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e | Group clear for status bits 29 and 22. |
| 4 | `resp_buf_grp_clr` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e | Group clear for status bits 28, 26 and 9. |
| 3 | `req_dsp_grp_clr` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e | Group clear for status bits 27 and 25 to 23. |
| 2 | `llp_grp_clr` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e | Group clear for status bits 21 to 17. |
| 1 | `page_fault_grp_clr` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e | Clear for the page fault status, bit 30. |
| 0 | `pci_grp_clr` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e | Group clear for status bits 15 to 10. |

### Word `INT_STATUS_REG`

Interrupt status: read only. Bits 7:0 are the live level of the eight interrupt pins. The remaining bits latch error conditions when the matching enable bit is set. Bits 45:42 are named in bridge.h but are reserved in the register structure. Bits 31, 16 and 8 have no PIC field (IRIX skips their error text on a PIC); bits 63:46 are reserved.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 45 | `pcix_split_msg_pe` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/bridge.h (PIC_CTRL_ / PIC_ISR_ masks) | PCI-X split message parity error. |
| 44 | `pcix_split_emsg` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/bridge.h (PIC_CTRL_ / PIC_ISR_ masks) | PCI-X split error message received. |
| 43 | `pcix_split_to` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/bridge.h (PIC_CTRL_ / PIC_ISR_ masks) | PCI-X split completion timeout. |
| 42 | `pcix_unex_comp` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/bridge.h (PIC_CTRL_ / PIC_ISR_ masks) | PCI-X unexpected completion. |
| 41 | `int_ram_perr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 40 | `bus_arb_broke` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) | Bus arbitration failure. |
| 39 | `pci_x_req_tout` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 38 | `pci_x_tabort` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 37 | `pci_x_perr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 36 | `pci_x_serr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 35 | `pci_x_mretry` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 34 | `pci_x_mtout` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) | PCI-X master timeout. |
| 33 | `pci_x_da_parity` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 32 | `pci_x_ad_parity` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 30 | `pmu_page_fault` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 29 | `unexpected_resp` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 28 | `bad_xresp_packet` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 27 | `bad_xreq_packet` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 26 | `resp_xtalk_error` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 25 | `req_xtalk_error` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 24 | `invalid_access` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 23 | `unsupported_xop` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 22 | `xreq_fifo_oflow` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 21 | `llp_rec_snerror` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 20 | `llp_rec_cberror` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 19 | `llp_rcty` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 18 | `llp_tx_retry` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 17 | `llp_tcty` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 15 | `pci_abort` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 14 | `pci_parity` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 13 | `pci_serr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 12 | `pci_perr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 11 | `pci_master_tout` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) | PCI master timeout (the field and its position are the header's). That it is recorded only when the enable bit is set is inferred (facts page, status bit 11); no source states the status rule. An unclaimed configuration cycle is the usual cause (inferred, README). |
| 10 | `pci_retry_cnt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 9 | `xread_req_tout` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) |  |
| 7:0 | `int_state` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_int_status_u) | Current level of interrupt pins 7 to 0 (active high for a pin driven low). |

### Word `LINK_ERR_ADDR_REG`

Link-side error address.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 47:32 | `upp_addr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_addr_lkerr_u) |  |
| 31:0 | `low_addr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_addr_lkerr_u) |  |

### Word `LLP_CFG_REG`

Link-layer configuration; valid on the first bus only (head 0).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 25:16 | `llp_maxretry` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_llp_cfg_u) |  |
| 15:10 | `llp_nulltimeout` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_llp_cfg_u) |  |
| 9:0 | `llp_maxburst` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_llp_cfg_u) |  |

### Word `MAP_FAULT_REG`

Page map fault address: PCI address bits 21:4 and device number of a translation that faulted. The revision-01 register table garbles the address field (it gives a one-bit field at bit 0 labelled as address bits 29:12, overlapping the device number); its reserved bits 31:22 and 3 and its device number at 2:0 agree with this layout from the SGI header.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21:4 | `pci_addr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_map_fault_u) |  |
| 2:0 | `pci_dev_num` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_map_fault_u) |  |

### Word `MULT_INT_REG`

Multiple interrupt: set when a condition recurs before it is cleared. Bit 6 of the reset register clears it. The header structure has no bits 45:42 here; the SGI register table does.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 45 | `pcix_split_msg_pe` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |  |
| 44 | `pcix_split_emsg` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |  |
| 43 | `pcix_split_to` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |  |
| 42 | `pcix_unex_comp` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e |  |
| 41 | `int_ram_perr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 40 | `bus_arb_broke` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 39 | `pci_x_req_tout` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 38 | `pci_x_tabort` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 37 | `pci_x_perr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 36 | `pci_x_serr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 35 | `pci_x_mretry` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 34 | `pci_x_mtout` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 33 | `pci_x_da_parity` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 32 | `pci_x_ad_parity` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 30 | `pmu_page_fault` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 29 | `unexpected_resp` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 28 | `bad_xresp_packet` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 27 | `bad_xreq_packet` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 26 | `resp_xtalk_error` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 25 | `req_xtalk_error` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 24 | `invalid_access` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 23 | `unsupported_xop` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 22 | `xreq_fifo_oflow` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 21 | `llp_rec_snerror` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 20 | `llp_rec_cberror` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 19 | `llp_rcty` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 18 | `llp_tx_retry` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 17 | `llp_tcty` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 15 | `pci_abort` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 14 | `pci_parity` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 13 | `pci_serr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 12 | `pci_perr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 11 | `pci_master_tout` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 10 | `pci_retry_cnt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 9 | `xread_req_tout` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |
| 7:0 | `int_state` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_mult_int_u) |  |

### Word `PCIX_DMA_ERR_ADDR_REG`

Address of a failed DMA request (0x630).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `err_addr` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) |  |

### Word `PCIX_DMA_ERR_ATTR_REG`

Attributes of a failed DMA request (0x628).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 52:49 | `event_code` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) |  |
| 48:45 | `op_index` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) | Entry in the operation table. |
| 44:39 | `cl_index` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) | Cache line index. |
| 38 | `ns` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) | No snoop. |
| 37:36 | `dev_num_l` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) | Low device number bits; the PIC supports devices 0 to 3. |
| 35 | `data64` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) |  |
| 34 | `rd_is_dword` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) | The request was a doubleword read. |
| 33:22 | `byte_cnt` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) |  |
| 21 | `ro` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) | Relaxed ordering. |
| 20:16 | `tag` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) |  |
| 15:8 | `bus_num` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) |  |
| 7:3 | `dev_num` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) |  |
| 2:0 | `fun_num` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) |  |

### Word `PCIX_ERR_ADDR_REG`

PCI-X bus error address (0x600); the write buffer address registers (0xb00 and every 0x20 after) use the same layout.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `err_addr` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) |  |

### Word `PCIX_ERR_ATTR_REG`

PCI-X error attribute (the 2.4-era offset list and the Altix structure differ on where it sits; IRIX reaches the bus error attribute at 0x608). This is the bus error attribute; the split-completion (0x620) and DMA-request (0x628) attributes have their own layouts, `PCIX_PIO_SPLIT_ERR_ATTR_REG` and `PCIX_DMA_ERR_ATTR_REG`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 48 | `dac` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e | Dual address cycle. |
| 47:44 | `bus_cmd` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pcix_err_attr_u) |  |
| 43:32 | `byte_cnt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pcix_err_attr_u) |  |
| 30 | `ns` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pcix_err_attr_u) |  |
| 29 | `ro` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pcix_err_attr_u) |  |
| 28:24 | `tag` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pcix_err_attr_u) |  |
| 23:16 | `bus_num` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pcix_err_attr_u) |  |
| 15:11 | `dev_num` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pcix_err_attr_u) |  |
| 10:8 | `fun_num` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pcix_err_attr_u) |  |
| 7:0 | `l_byte_cnt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pcix_err_attr_u) |  |

### Word `PCIX_ERR_DATA_REG`

PCI-X bus error data (0x610).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `err_data` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) |  |

### Word `PCIX_PIO_SPLIT_ERR_ADDR_REG`

Address of a failed PIO split request (0x618).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `err_addr` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) |  |

### Word `PCIX_PIO_SPLIT_ERR_ATTR_REG`

Attributes of a failed PIO split request (0x620).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 35:32 | `bus_cmd` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) |  |
| 30 | `ns` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) | No snoop. |
| 29 | `ro` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) | Relaxed ordering. |
| 28:24 | `tag` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) |  |
| 23:16 | `bus_num` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) |  |
| 15:11 | `dev_num` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) |  |
| 10:8 | `fun_num` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) |  |
| 7:0 | `l_byte_cnt` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) | Low byte of the byte count. |

### Word `PCIX_READ_BUF_ATTR_REG`

PCI-X read buffer attribute.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 47:44 | `bus_cmd` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_px_read_buf_attr_u) |  |
| 43:32 | `byte_cnt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_px_read_buf_attr_u) |  |
| 31 | `entry_valid` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_px_read_buf_attr_u) |  |
| 30 | `ns` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_px_read_buf_attr_u) |  |
| 29 | `ro` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_px_read_buf_attr_u) |  |
| 28:24 | `tag` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_px_read_buf_attr_u) |  |
| 23:16 | `bus_num` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_px_read_buf_attr_u) |  |
| 15:11 | `dev_num` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_px_read_buf_attr_u) |  |
| 10:8 | `fun_num` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_px_read_buf_attr_u) |  |
| 5:0 | `f_buffer_index` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_px_read_buf_attr_u) |  |

### Word `PCIX_READ_REQ_TOUT_REG`

PCI-X timeout (0x638).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `time_out` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) | Reload value of the timeout counter; zero is not a legal setting. |

### Word `PCIX_TIMEOUT_REG`

PCI-X read request timeout error pointer (read buffer structure and location). The 2.4-era offset list puts it in the low register page, but the Altix structure puts the PCI-X error group at 0x600 and up. The SGI register table has no register at 0xf8 and a reload value at 0x638 (`PCIX_READ_REQ_TOUT_REG`), so no PIC revision-01 register has this layout.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8:4 | `rd_buff_loc` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pcix_read_req_to_u) |  |
| 3:0 | `rd_buff_struct` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pcix_read_req_to_u) |  |

### Word `PCIX_WRITE_BUF_ATTR_REG`

PCI-X write buffer attribute.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 47:44 | `bus_cmd` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_px_write_buf_attr_u) |  |
| 43:32 | `byte_cnt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_px_write_buf_attr_u) |  |
| 31 | `entry_valid` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_px_write_buf_attr_u) |  |
| 30 | `ns` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_px_write_buf_attr_u) |  |
| 29 | `ro` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_px_write_buf_attr_u) |  |
| 28:24 | `tag` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_px_write_buf_attr_u) |  |
| 23:16 | `bus_num` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_px_write_buf_attr_u) |  |
| 15:11 | `dev_num` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_px_write_buf_attr_u) |  |
| 10:8 | `fun_num` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_px_write_buf_attr_u) |  |
| 5:0 | `f_buffer_index` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_px_write_buf_attr_u) |  |

### Word `PCIX_WRITE_BUF_VALID_REG`

PCI-X write buffer valid cache lines.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `wrt_valid_buff` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_px_write_buf_valid_u) |  |

### Word `PCI_ERR_LOWER_REG`

PCI bus error address, lower word, with the requester identity. IRIX reads it for the bus address of the error.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59:56 | `pci_xtalk_did` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pci_err_lower_u) |  |
| 53 | `pci_dac` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pci_err_lower_u) |  |
| 52 | `pci_dev_master` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pci_err_lower_u) |  |
| 51 | `pci_vdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pci_err_lower_u) |  |
| 50:48 | `pci_dev_num` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pci_err_lower_u) |  |
| 47:32 | `pci_uaddr_err` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pci_err_lower_u) |  |
| 31:0 | `pci_laddr_err` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pci_err_lower_u) |  |

### Word `PCI_ERR_UPPER_REG`

PCI bus error address, upper word, with the requester identity.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:24 | `pci_xtalk_did` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pci_err_upper_u) |  |
| 21 | `pci_dac` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pci_err_upper_u) |  |
| 20 | `pci_dev_master` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pci_err_upper_u) |  |
| 19 | `pci_vdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pci_err_upper_u) |  |
| 18:16 | `pci_dev_num` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pci_err_upper_u) |  |
| 15:0 | `pci_uaddr_err` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_pci_err_upper_u) |  |

### Word `RAM_PERR_REG`

Internal RAM parity error log: failing entry address and per-RAM error flags. The low bits follow the SGI register table; the 2.4-era header splits them as three bits for the translation RAM (18:16), eight for read responses (15:8) and eight for write requests (7:0).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 57:48 | `ate_err_addr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_ram_perr_u) |  |
| 40:32 | `rd_resp_err_addr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_ram_perr_u) |  |
| 31:24 | `wrt_resp_err_addr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_ram_perr_u) |  |
| 21 | `ate_err` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_ram_perr_u) |  |
| 20 | `rd_resp_err` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_ram_perr_u) |  |
| 19 | `wrt_resp_err` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_ram_perr_u) |  |
| 16 | `dbe_resp` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e | Which doubleword of the read response RAM was in error. |
| 15:0 | `dbe_req` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e | Which byte of the write request RAM was in error. |

### Word `REQ_TIMEOUT_REG`

Request timeout reload value. The timer ticks every 32 PCI clocks (960 ns at 33 MHz). IRIX writes 0x750 on revision 1 only.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `time_out` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_pci_req_to_u) |  |

### Word `RESP_CLEAR_REG`

Read response buffer clear: a write clears the contents of the selected buffer (header). The header does not say which bit value selects a buffer; a one is the natural reading (inferred).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `rrb_clear` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_resp_clear_u) |  |

### Word `RESP_ERR_LOWER_REG`

Response-buffer error address, lower word, with the device and buffer number.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 54:52 | `dev_num` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_pci_rbuf_err_lower_u) |  |
| 51:48 | `buff_num` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_pci_rbuf_err_lower_u) |  |
| 47:32 | `upp_addr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_pci_rbuf_err_lower_u) |  |
| 31:0 | `low_addr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_pci_rbuf_err_lower_u) |  |

### Word `RESP_ERR_UPPER_REG`

Response-buffer error address, upper word, with the device and buffer number of the failing entry.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `command` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e | Crosstalk command word of the failing response. |
| 22:20 | `dev_num` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_pci_rbuf_err_upper_u) |  |
| 19:16 | `buff_num` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_pci_rbuf_err_upper_u) |  |
| 15:0 | `upp_addr` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_pci_rbuf_err_upper_u) |  |

### Word `RESP_STATUS_REG`

Read response buffer status: one valid bit and one in-use bit per buffer.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `rrb_valid` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_resp_status_u) |  |
| 15:0 | `rrb_inuse` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_resp_status_u) |  |

### Word `RRB_EVEN_REG`

Read response buffer allocation, even devices. Buffers 0,2,...,14, four bits each: enable, 2-bit virtual channel, device-pair bit.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `buff_14_en` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_even_resp_u) |  |
| 30:29 | `buff_14_vdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_even_resp_u) |  |
| 28 | `buff_14_pdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_even_resp_u) |  |
| 27 | `buff_12_en` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_even_resp_u) |  |
| 26:25 | `buff_12_vdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_even_resp_u) |  |
| 24 | `buff_12_pdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_even_resp_u) |  |
| 23 | `buff_10_en` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_even_resp_u) |  |
| 22:21 | `buff_10_vdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_even_resp_u) |  |
| 20 | `buff_10_pdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_even_resp_u) |  |
| 19 | `buff_8_en` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_even_resp_u) |  |
| 18:17 | `buff_8_vdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_even_resp_u) |  |
| 16 | `buff_8_pdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_even_resp_u) |  |
| 15 | `buff_6_en` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_even_resp_u) |  |
| 14:13 | `buff_6_vdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_even_resp_u) |  |
| 12 | `buff_6_pdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_even_resp_u) |  |
| 11 | `buff_4_en` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_even_resp_u) |  |
| 10:9 | `buff_4_vdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_even_resp_u) |  |
| 8 | `buff_4_pdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_even_resp_u) |  |
| 7 | `buff_2_en` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_even_resp_u) |  |
| 6:5 | `buff_2_vdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_even_resp_u) |  |
| 4 | `buff_2_pdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_even_resp_u) |  |
| 3 | `buff_0_en` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_even_resp_u) |  |
| 2:1 | `buff_0_vdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_even_resp_u) |  |
| 0 | `buff_0_pdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_even_resp_u) |  |

### Word `RRB_ODD_REG`

Read response buffer allocation, odd devices. Buffers 1,3,...,15, four bits each.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `buff_15_en` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_odd_resp_u) |  |
| 30:29 | `buff_15_vdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_odd_resp_u) |  |
| 28 | `buff_15_pdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_odd_resp_u) |  |
| 27 | `buff_13_en` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_odd_resp_u) |  |
| 26:25 | `buff_13_vdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_odd_resp_u) |  |
| 24 | `buff_13_pdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_odd_resp_u) |  |
| 23 | `buff_11_en` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_odd_resp_u) |  |
| 22:21 | `buff_11_vdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_odd_resp_u) |  |
| 20 | `buff_11_pdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_odd_resp_u) |  |
| 19 | `buff_9_en` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_odd_resp_u) |  |
| 18:17 | `buff_9_vdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_odd_resp_u) |  |
| 16 | `buff_9_pdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_odd_resp_u) |  |
| 15 | `buff_7_en` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_odd_resp_u) |  |
| 14:13 | `buff_7_vdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_odd_resp_u) |  |
| 12 | `buff_7_pdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_odd_resp_u) |  |
| 11 | `buff_5_en` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_odd_resp_u) |  |
| 10:9 | `buff_5_vdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_odd_resp_u) |  |
| 8 | `buff_5_pdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_odd_resp_u) |  |
| 7 | `buff_3_en` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_odd_resp_u) |  |
| 6:5 | `buff_3_vdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_odd_resp_u) |  |
| 4 | `buff_3_pdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_odd_resp_u) |  |
| 3 | `buff_1_en` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_odd_resp_u) |  |
| 2:1 | `buff_1_vdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_odd_resp_u) |  |
| 0 | `buff_1_pdev` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_p_odd_resp_u) |  |

### Word `STATUS_REG`

Widget status. Bus-side status. Bits 35:33 carry the PCI-X mode report; the low byte is the live level of the miscellaneous PCI inputs.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 35:34 | `pci_x_speed` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_stat_reg_u) | PCI-X bus speed code, valid when the chip is not using an external clock (SGI register table). Code values unknown. |
| 33 | `pci_x_active` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_stat_reg_u) | 1 when the bus runs PCI-X, 0 for conventional PCI (SGI register table; the IRIX and SHub 1 PROM readers agree). |
| 31:24 | `llp_rec_cnt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_stat_reg_u) | Link-layer receive counter. |
| 23:16 | `llp_tx_cnt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_stat_reg_u) | Link-layer transmit counter. |
| 15:12 | `rx_credit_cnt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_stat_reg_u) | Receive credit count. |
| 11:8 | `tx_credit_cnt` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_stat_reg_u) | Transmit credit count. |
| 7:0 | `pci_misc_input` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_stat_reg_u) | Level of the PCI miscellaneous input pins (SGI header). The revision-01 register table reserves bits 7:0; which silicon revisions drive them is unknown. |

### Word `TARG_FLUSH_REG`

Target flush (0x50).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `status` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) |  |

### Word `TEST_PIN_CTRL_REG`

Test pin control: selects output function and value for the test pins. Diagnostic only. The header text says four test pins, while the layout has eight two-bit selectors and an eight-bit data field; which is right is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `tdata_out` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_test_pin_cntl_u) |  |
| 15:14 | `sel_tpin_7` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_test_pin_cntl_u) |  |
| 13:12 | `sel_tpin_6` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_test_pin_cntl_u) |  |
| 11:10 | `sel_tpin_5` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_test_pin_cntl_u) |  |
| 9:8 | `sel_tpin_4` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_test_pin_cntl_u) |  |
| 7:6 | `sel_tpin_3` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_test_pin_cntl_u) |  |
| 5:4 | `sel_tpin_2` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_test_pin_cntl_u) |  |
| 3:2 | `sel_tpin_1` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_test_pin_cntl_u) |  |
| 1:0 | `sel_tpin_0` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_test_pin_cntl_u) |  |

### Word `TYPE1_CFG_REG`

Type-1 configuration address bits: supplies the secondary bus and device number of a type-1 configuration cycle.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `bus_num` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_type1_cfg_u) |  |
| 15:11 | `dev_num` | established |  | SGI Linux platform code, linux-2.4.37 pin e0dbf803698f, include/asm-ia64/sn/pci/pic.h (typedef pic_type1_cfg_u) |  |

### Word `WR_FLUSH_REG`

Write request buffer flush of one device (0x240 to 0x258).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | SGI PIC register table pic_01_mmrs.pm (design revision 01) |  |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `ATE_ADDR_SHIFT` | 0xc | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pcibr_provider.h (PCI32_ATE_ADDR_SHFT) | Translation entry bit 12 is the lowest page-address bit; the kernel stores the page-aligned address in place with the low bits as flags, whatever the I/O page size. |
| `ATE_BARRIER` | 0x10 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pcibr_provider.h (PCI32_ATE_BAR) | Bit 4: barrier, requested for consistent (coherent-memory) mappings. |
| `ATE_COHERENT` | 0x2 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pcibr_provider.h (PCI32_ATE_CO, comment PIC ASIC ONLY) | Bit 1 of a translation entry on the PIC: coherent. The same bit position is the programmed-I/O bit on the TIOCP. |
| `ATE_ENTRIES` | 0x400 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pic.h (p_int_ate_ram[1024]); SAL 5.04 PROM pic_attach2 0xffb6d9c0 (entry count 0x400 stored in the bus record, loop at 0xffb6e5ac writes each entry 0) | Number of internal translation entries: the size of the pic.h array and of its 8 KiB window, and the count the IRIX and SHub 1 PROM attach clear. The SGI header and the Altix driver name no external entry RAM, which the IRIX accessors reach through the 0x80000 window on any chip type; whether the PIC has one is unknown (a PIC specification, or a write and read-back in that window on a PIC, would settle it). |
| `ATE_MSI` | 0x4 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pcibr_provider.h (PCI32_ATE_MSI) and pcibr_dma.c (pcibr_dmamap_ate32) | Bit 2: the mapping is for a message-signalled interrupt write. |
| `ATE_PREFETCH` | 0x8 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pcibr_provider.h (PCI32_ATE_PREF) and pcibr_dma.c | Bit 3: prefetch. The kernel clears it in PCI-X mode because prefetch is not supported there. |
| `ATE_TARGET_SHIFT` | 0x8 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pic.h (PIC_ATE_TARGETID_SHFT) and pcibr_dma.c | Shift of the target widget number in a PIC translation entry: the kernel ORs the hub's Crosstalk widget id left by 8. Entry bits from 12 up carry the page address (shift PCI32_ATE_ADDR_SHFT 12). |
| `ATE_VALID` | 0x1 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pcibr_provider.h (PCI32_ATE_V) | Bit 0 of an internal translation entry: valid. |
| `BUS1_OFFSET` | 0x800000 | established | SGI PIC register table pic_01_mmrs.pm (design revision 01); ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/pic_01_mmrs.pm sha256 7fb119208076f6004b12e9078e450cf15ada2e4d9b37507d332c1ff410e6a00e | The second PCI-X head repeats the whole register block this far above the first: every register from 0x0 to 0xbf0 is the same at this offset, with identical fields. |
| `CFG_TYPE0_BASE` | 0x20000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pic.h (p_type0_cfg_dev[8]) | Base of eight type-0 configuration windows of 0x1000 bytes each (eight functions of 0x100 bytes). Internal device n is reached through window n + 1 because the PIC takes device 0: the first device sits one window up. The kernel derives the internal device as PCI slot minus 1. |
| `CFG_TYPE1_BASE` | 0x28000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pic.h (p_type1_cfg) | Base of the 0x1000-byte type-1 configuration window. |
| `CONTROL_PAGE_SIZE_16K` | 0x200000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pcibr_provider.h (PCIBR_CTRL_PAGE_SIZE) and pcibr_provider.c (pcibr_bus_fixup) | Bit 21 of the control register: translation page size. The kernel clears it for 4 KiB I/O pages and sets it when its page size is 16 KiB or more. The shipped IRIX attach sets it unconditionally, which agrees with 16 KiB pages. |
| `DEVICE_SWAP_DIRECT` | 0x80000 | inferred | public SGI PIC register header (include/asm-ia64/sn/pci/pic.h, pinned linux-2.4.37 tree, GPL); SGI Altix PIC structure and PCI bridge provider (linux-5.3 pin, arch/ia64/include/asm/sn/pic.h, pcibr_provider.h, arch/ia64/sn/pci/pcibr/); public Linux and OpenBSD PIC driver flag tables; shipped IRIX 6.5.30 IP35 pcibr flag routine (static reading) | bit 19 of the device register (0x200 plus 8n), named swap_direct in the public PIC header. Set selects the address-preserving byte map for the 32-bit direct window; clear selects the lane-preserving map. The bit position comes from the public SN2 driver's byte-stream flag mapping onto this bit; no PIC measurement confirms the lane sense (README, "Device-register bit 19"; questions/README.md, PIC direct-window lane sense). A write of known bytes through the 32-bit direct window at each bit value on a PIC would settle it. |
| `DIRECT32_WINDOW_SIZE` | 0x80000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pcibr_dma.c (pcibr_dmatrans_direct32 rejects mappings above 1 << 31) | Size of the 32-bit direct window, PCI 0x80000000 to 0xffffffff. |
| `DIRECT64_ADDR_MASK` | 0xffffffffffff | established | IRIX 6.5.30 IP35 pcibr.o pcibr_dmatrans_addr at 0x3330 to 0x3340 (the 48-bit field is the address with bits 63:16 cleared); IRIX 6.5.30 IP35 kernel.o hub_dmatrans_addr at 0x277c (returns its input); XBridge 0.5 spec section 7.3.2 (64-bit address maps to the 48-bit Crosstalk address with no change) | Bits 47:0 of a 64-bit direct address are the Crosstalk address handed to the target widget; for memory it is the physical address the node gave the kernel, unchanged (the shipped hub translation routine returns its input). The XBridge statement is a sibling-part reference for the PIC (inferred). |
| `DIRECT64_ATTR_BARRIER` | 0x100000000000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pcibr_provider.h (PCI64_ATTR_BAR) and pcibr_dma.c (pcibr_dma_map_consistent) | Bit 56: barrier. Set for consistent mappings. |
| `DIRECT64_ATTR_PRECISE` | 0x400000000000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pcibr_provider.h (PCI64_ATTR_PREC); IRIX 6.5.30 IP35 pcibr.o attribute routine at 0x2228 | Bit 58: precise. The shipped IRIX kernel sets it only for a provider-specific precise request and clears it for no-precise or in PCI-X mode; the SCSI driver never asks. No SGI Altix provider code read sets it. |
| `DIRECT64_ATTR_PREFETCH` | 0x800000000000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pcibr_provider.h (PCI64_ATTR_PREF) | Bit 59 of a 64-bit direct address: prefetch. Cleared by the kernel in PCI-X mode. Used for streaming mappings. |
| `DIRECT64_ATTR_SWAP` | 0x80000000000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pcibr_provider.h (PCI64_ATTR_SWAP); IRIX 6.5.30 IP35 pcibr.o attribute routine at 0x2228 (stores of bit 55 for the byte-stream and word-value flags, chip types 1 and 2); XBridge 0.5 spec Table 87 | Bit 55: byte swap. The shipped IRIX kernel sets it for a byte-stream request and clears it for a word-value request, and keeps it in PCI-X mode. No SGI Altix provider code read sets it. |
| `DIRECT64_ATTR_TARGET_SHIFT` | 0x3c | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pic.h (PIC_PCI64_ATTR_TARG_SHFT) and pcibr_dma.c (pcibr_dmatrans_direct64) | Shift of the target widget number in a 64-bit direct PCI address. Same placement as the other PIC page, now also named by the SGI Altix provider. |
| `DIRECT64_ATTR_VIRTUAL` | 0x200000000000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pcibr_provider.h (PCI64_ATTR_VIRTUAL) and pcibr_dma.c | Bit 57: second virtual channel. In conventional PCI mode the kernel sets it for every function except function 0, so function 0 uses channel 0 and other functions channel 1. Not set in PCI-X mode. |
| `DIRECT64_ATTR_VIRTUAL1` | 0x40000000000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pcibr_provider.h (PCI64_ATTR_VIRTUAL1); IRIX 6.5.30 IP35 pcibr.o attribute routine at 0x2228; XBridge 0.5 spec Table 87 | Bit 54: defined next to the virtual-channel bit; no provider code read sets it, the shipped IRIX attribute routine never produces bits 54:48, and the XBridge specification lists 54:48 as unused. |
| `DIR_MAP_OFFSET_SHIFT` | 0x1f | established | SAL 5.04 PROM attach helper 0xffb6bd50 (direct-map offset = base >> 31); Bridge 4.0 section 4.3.3 Table 45 | Shift from the direct-map offset field to a Crosstalk address: the field counts 2 GiB units. The SHub 1 PROM programs nasid << 5 for a base of nasid << 36; the Origin 3000 direct-map set-up passes nasid << 33, so its field is nasid << 2. |
| `HOST_INTR_ADDR_MASK` | 0xffffffffffff | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pic.h (PIC_HOST_INTR_ADDR) | Mask of the destination address field of a per-pin interrupt address register, 48 bits. The kernel clears this field and ORs the new address in; the TIOCP uses a 54-bit field. |
| `INTR_FLUSH_WAIT_VALUE` | 0x10f | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pcibr_dma.c (sn_dma_flush) | The value the kernel's read-ordering flush waits to see at the memory word it armed as an interrupt target after forcing a pin interrupt. As a packet shape, 0x100 plus vector 0x0f, it matches the shape the shipped IRIX path is inferred to wait for; the kernel names no meaning for bit 8. |
| `INTR_PCIX_MASTER_TIMEOUT` | 0x400000000 | established | public SGI PIC register header (include/asm-ia64/sn/pci/pic.h, pinned linux-2.4.37 tree, GPL); SGI Altix PIC structure and PCI bridge provider (linux-5.3 pin, arch/ia64/include/asm/sn/pic.h, pcibr_provider.h, arch/ia64/sn/pci/pcibr/); public Linux and OpenBSD PIC driver flag tables; shipped IRIX 6.5.30 IP35 pcibr flag routine (static reading) | bit 34 of the interrupt status register (0x100), the PCI-X master timeout. Which bit a bus in PCI-X mode sets for an unclaimed configuration cycle is not stated by any source read (unknown; README, "Config read to an empty slot", Not settled, names the capture that would settle it) |
| `INTR_PCI_MASTER_TIMEOUT` | 0x800 | established | public SGI PIC register header (include/asm-ia64/sn/pci/pic.h, pinned linux-2.4.37 tree, GPL); SGI Altix PIC structure and PCI bridge provider (linux-5.3 pin, arch/ia64/include/asm/sn/pic.h, pcibr_provider.h, arch/ia64/sn/pci/pcibr/); public Linux and OpenBSD PIC driver flag tables; shipped IRIX 6.5.30 IP35 pcibr flag routine (static reading) | bit 11 of the interrupt status register (0x100) and of the error view (0x170). The view records a master timeout whether or not the enable bit is set; status records it only when bit 11 of the enable register (0x108) is also set. An unclaimed configuration cycle is the usual source (inferred, see devices/pic/facts-outside-census.md) |
| `INTR_RESET_MULTIPLE_CLEAR` | 0x40 | established | public SGI PIC register header (include/asm-ia64/sn/pci/pic.h, pinned linux-2.4.37 tree, GPL); SGI Altix PIC structure and PCI bridge provider (linux-5.3 pin, arch/ia64/include/asm/sn/pic.h, pcibr_provider.h, arch/ia64/sn/pci/pcibr/); public Linux and OpenBSD PIC driver flag tables; shipped IRIX 6.5.30 IP35 pcibr flag routine (static reading) | bit 6 of the reset register (0x110), the multiple-error clear. Bits 5:0 are the group strobes (`INT_RESET_REG`); bits 8:7 have no field. A one written at an error bit's own position clears that bit and rearms the error registers, and any write to 0x110 also clears the error view |
| `PCI32_DIRECT_BASE` | 0x80000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pcibr_provider.h (PCI32_DIRECT_BASE) and pcibr_dma.c (pcibr_dmatrans_direct32) | Start of the 2 GiB direct-mapped 32-bit window, offset from the base the direct-map register holds. Not used in PCI-X mode. |
| `PCI32_MAPPED_BASE` | 0x40000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pcibr_provider.h (PCI32_MAPPED_BASE, IS_PCI32_MAPPED) | Start of the translated 32-bit window: PCI addresses from here up to PCI32_DIRECT_BASE go through the internal translation entries, index (address minus base) shifted by the I/O page shift. |
| `PCI32_MAPPED_SWAP` | 0x20000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pcibr_provider.h (ATE_SWAPSHIFT 29, ATE_SWAP_ON) and pcibr_dma.c (pcibr_dmamap_ate32) | Bit 29 of a translated-window PCI address: the kernel sets it only when the device's Device register copy it was handed already has the swap bit (bit 19) set. |
| `PCIX_SPECIAL_CYCLE_BASE` | 0x40000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pic.h (p_pcix_cycle) | Eight-byte PCI-X special cycle window. No code read uses it. |
| `PCI_IACK_BASE` | 0x30000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, pic.h (p_pci_iack) | Eight-byte PCI interrupt acknowledge cycle window. No code read uses it. |
| `TNUM_INTR_PIN_BASE` | 0x18 | inferred | Bridge 4.0 section 7.3 (printed p.88); the PIC value is not in any source read | Transaction number of a pin interrupt write is this plus the device number on the Bridge; 0x1f is used for error interrupts. These are the Bridge's numbers, a hypothesis for the PIC: its command word has a `tnum` field (`CMD_WORD_REG` bits 19:15) but no source read gives the PIC's values. A PIC specification, or the `tnum` of a latched error command word read on a PIC, would settle it. |
| `TNUM_PCI_WRITE_BASE` | 0x10 | inferred | Bridge 4.0 section 7.3 (printed p.88); the PIC value is not in any source read | Transaction number of a PCI write is this plus the device number (0x10 to 0x17) on the Bridge. These are the Bridge's numbers, a hypothesis for the PIC: its command word has a `tnum` field (`CMD_WORD_REG` bits 19:15) but no source read gives the PIC's values. A PIC specification, or the `tnum` of a latched error command word read on a PIC, would settle it. |
| `TNUM_READ_MAX` | 0xf | inferred | Bridge 4.0 section 7.3 (printed p.88); the PIC value is not in any source read | Highest transaction number of a read request: the response buffer number, 0 to 15, on the Bridge. These are the Bridge's numbers, a hypothesis for the PIC: its command word has a `tnum` field (`CMD_WORD_REG` bits 19:15) but no source read gives the PIC's values. A PIC specification, or the `tnum` of a latched error command word read on a PIC, would settle it. |
