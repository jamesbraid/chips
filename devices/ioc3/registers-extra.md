<!-- generated from devices/ioc3/registers-extra.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 bf0f537c529b92d40fc91a76f7ae782d67e8f6290c81ea03dd4ffb5bcac01ec9 -->

# IOC3 registers outside the census

Unit `ioc3_extra`, macro prefix `IOC3`.
Default source: shipped Origin 2000 kernel one-wire, parallel-port and keyboard routines, read in full.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `one_wire_ctl` | 0x30 | rw | 32 |  |  | unknown | established | shipped Origin 2000 kernel one-wire, parallel-port and keyboard routines, read in full |
| `plp_a_addr_hi` | 0x80 | rw | 32 |  |  | unknown | established | shipped Origin 2000 kernel one-wire, parallel-port and keyboard routines, read in full |
| `plp_a_addr_lo` | 0x84 | rw | 32 |  |  | unknown | established | shipped Origin 2000 kernel one-wire, parallel-port and keyboard routines, read in full |
| `plp_a_count` | 0x88 | rw | 32 |  |  | unknown | established | shipped Origin 2000 kernel one-wire, parallel-port and keyboard routines, read in full |
| `plp_ctl` | 0x8c | rw | 32 |  |  | unknown | established | shipped Origin 2000 kernel one-wire, parallel-port and keyboard routines, read in full |
| `plp_b_addr_hi` | 0x90 | rw | 32 |  |  | unknown | established | shipped Origin 2000 kernel one-wire, parallel-port and keyboard routines, read in full |
| `plp_b_addr_lo` | 0x94 | rw | 32 |  |  | unknown | established | shipped Origin 2000 kernel one-wire, parallel-port and keyboard routines, read in full |
| `plp_b_count` | 0x98 | rw | 32 |  |  | unknown | established | shipped Origin 2000 kernel one-wire, parallel-port and keyboard routines, read in full |
| `km_rx_kbd` | 0xa0 | r | 32 |  |  | unknown | established | shipped Origin 2000 kernel one-wire, parallel-port and keyboard routines, read in full |
| `km_rx_mouse` | 0xa4 | r | 32 |  |  | unknown | established | shipped Origin 2000 kernel one-wire, parallel-port and keyboard routines, read in full |
| `km_tx_kbd` | 0xa8 | w | 32 |  |  | unknown | established | shipped Origin 2000 kernel one-wire, parallel-port and keyboard routines, read in full |
| `km_tx_mouse` | 0xac | w | 32 |  |  | unknown | established | shipped Origin 2000 kernel one-wire, parallel-port and keyboard routines, read in full |

### Register `one_wire_ctl`

The 32-bit microlan control register the shipped IRIX one-wire access routine drives: it writes the pulse width shifted left 10 ORed with the sample time shifted left 2, polls bit 1 (done) with no limit, and returns bit 0 (the sampled line level). Only the lowest bit of the pulse and sample fields is recorded as a position.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `pulse` | established |  | shipped IRIX kernel binaries, per kudzu docs/nic.md | lowest bit of the pulse width field |
| 2 | `sample` | established |  | shipped IRIX kernel binaries, per kudzu docs/nic.md | lowest bit of the sample time field |
| 1 | `done` | established |  | shipped IRIX kernel binaries, per kudzu docs/nic.md | set when the operation has finished |
| 0 | `result` | established |  | shipped IRIX kernel binaries, per kudzu docs/nic.md | sampled line level |

### Register `plp_a_addr_hi`

### Register `plp_a_addr_lo`

### Register `plp_a_count`

### Register `plp_ctl`

### Register `plp_b_addr_hi`

### Register `plp_b_addr_lo`

### Register `plp_b_count`

### Register `km_rx_kbd`

### Register `km_rx_mouse`

### Register `km_tx_kbd`

### Register `km_tx_mouse`

## Words

| Word | Width | Grade | Source |
|---|---|---|---|
| `EBIR_FORMAT` | 32 | inferred | bit positions from the IRIX header; no shipped routine reads the register except a debug dump |
| `EISR_FORMAT` | 32 | established | shipped IRIX public source: the IOC3 header and the Ethernet interrupt routine; the shipped object stores 0x7fe003f to the enable register |
| `EMCR_FORMAT` | 32 | established | shipped IRIX public source: the IOC3 header and the Ethernet driver's init and reset routines; the shipped object stores the same 0xac start value |
| `ERCSR_FORMAT` | 32 | established | shipped IRIX public source: the IOC3 header and the Ethernet init routine |
| `ERPIR_FORMAT` | 32 | established | shipped IRIX public source: the IOC3 header and the receive-refill and interrupt routines |
| `ERX_ERR_FORMAT` | 32 | established | shipped IRIX public source: the IOC3 header and the receive routine |
| `ERX_W0_FORMAT` | 32 | established | shipped IRIX public source: the IOC3 header and the receive routine |
| `ETBR_L_FORMAT` | 32 | established | shipped IRIX public source: the IOC3 header and the Ethernet init routine |
| `ETCDC_FORMAT` | 32 | established | shipped IRIX public source: the IOC3 header and the counter-read routine |
| `ETCIR_FORMAT` | 32 | established | shipped IRIX public source: the IOC3 header and the transmit-reclaim routine |
| `ETCSR_FORMAT` | 32 | established | shipped IRIX public source: the IOC3 header and the Ethernet init routine |
| `ETX_BUFCNT_FORMAT` | 32 | established | shipped IRIX public source: the IOC3 header and the Ethernet transmit routine |
| `ETX_CMD_FORMAT` | 32 | established | shipped IRIX public source: the IOC3 header and the Ethernet transmit routine |
| `GPCR_S_FORMAT` | 32 | inferred | shipped IRIX kernel binaries, per kudzu docs/nic.md |
| `KM_CSR_FORMAT` | 32 | established | shipped IRIX public source: the IOC3 header and the keyboard and mouse driver; the shipped object stores 0xc00000 at attach and sets bit 18 or 19 per port |
| `KM_RD_FORMAT` | 32 | established | shipped IRIX public source: the IOC3 header and the keyboard and mouse driver; the public Linux keyboard driver at db2ddb871435 agrees |
| `MICR_FORMAT` | 32 | established | shipped IRIX public source: the IOC3 header and the MII read and write routines |

### Word `EBIR_FORMAT`

Buffer RAM index ebir (0x124): internal produce and consume positions of the transmit and receive buffers.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:23 | `rxbufcons` | inferred |  | bit positions from the IRIX header; no shipped routine reads the register except a debug dump |  |
| 22:14 | `rxbufprod` | inferred |  | bit positions from the IRIX header; no shipped routine reads the register except a debug dump |  |
| 12:8 | `txbufcons` | inferred |  | bit positions from the IRIX header; no shipped routine reads the register except a debug dump |  |
| 4:0 | `txbufprod` | inferred |  | bit positions from the IRIX header; no shipped routine reads the register except a debug dump |  |

### Word `EISR_FORMAT`

Bit assignment shared by the Ethernet interrupt status register eisr (0xf4, acknowledged by writing a one back) and the enable register eier (0xf8). Bit 16 is the only named source the driver leaves disabled. The hardware condition behind each source is inferred from its name.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 26 | `tx_par_err` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet interrupt routine; the shipped object stores 0x7fe003f to the enable register | transmit buffer RAM parity error; the driver reinitialises |
| 25 | `tx_mem_err` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet interrupt routine; the shipped object stores 0x7fe003f to the enable register | transmit PCI error; the driver reinitialises |
| 24 | `tx_defer_wrap` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet interrupt routine; the shipped object stores 0x7fe003f to the enable register | deferral counter wrapped; the driver reads the counter |
| 23 | `tx_coll_wrap` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet interrupt routine; the shipped object stores 0x7fe003f to the enable register | collision counter wrapped; the driver reads the counter |
| 22 | `tx_explicit` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet interrupt routine; the shipped object stores 0x7fe003f to the enable register | a descriptor that asked for an interrupt when done has completed |
| 21 | `tx_buf_uflo` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet interrupt routine; the shipped object stores 0x7fe003f to the enable register | transmit buffer RAM underflow; the driver reinitialises |
| 20 | `tx_giant` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet interrupt routine; the shipped object stores 0x7fe003f to the enable register | oversized transmit frame; counted only |
| 19 | `tx_lcol` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet interrupt routine; the shipped object stores 0x7fe003f to the enable register | late collision; counted only |
| 18 | `tx_ex_def` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet interrupt routine; the shipped object stores 0x7fe003f to the enable register | excessive deferral; counted only |
| 17 | `tx_rtry` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet interrupt routine; the shipped object stores 0x7fe003f to the enable register | transmit retry limit exceeded (excessive collisions); counted only |
| 16 | `tx_empty` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet interrupt routine; the shipped object stores 0x7fe003f to the enable register | transmit ring empty; the driver never enables it |
| 5 | `rx_par_err` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet interrupt routine; the shipped object stores 0x7fe003f to the enable register | receive buffer RAM parity error; the driver reinitialises |
| 4 | `rx_mem_err` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet interrupt routine; the shipped object stores 0x7fe003f to the enable register | receive PCI error; the driver reinitialises |
| 3 | `rx_buf_oflo` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet interrupt routine; the shipped object stores 0x7fe003f to the enable register | receive buffer RAM overflow; the driver reinitialises |
| 2 | `rx_oflo` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet interrupt routine; the shipped object stores 0x7fe003f to the enable register | receive overflow; the driver reinitialises the interface |
| 1 | `rx_thresh` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet interrupt routine; the shipped object stores 0x7fe003f to the enable register | receive threshold reached |
| 0 | `rx_timer` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet interrupt routine; the shipped object stores 0x7fe003f to the enable register | receive timer expired |

### Word `EMCR_FORMAT`

Layout of the Ethernet MAC control register emcr (0xf0). Bit meanings beyond the names are inferred from the names; the write order that enables the MAC is in the Ethernet page.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `rst` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet driver's init and reset routines; the shipped object stores the same 0xac start value | reset the Ethernet block; software writes it alone, waits for arb_diag_idle, then writes 0 |
| 21 | `arb_diag_idle` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet driver's init and reset routines; the shipped object stores the same 0xac start value | reads 1 when the Ethernet engine is idle; the reset routine polls it after setting rst |
| 20:18 | `arb_diag` | inferred |  | shipped IRIX public source: the bit name in the IOC3 header | arbiter diagnostic field |
| 17 | `loopback` | inferred |  | shipped IRIX public source: the bit name in the IOC3 header; no shipped routine sets it | internal loopback |
| 16 | `rxen` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet driver's init and reset routines; the shipped object stores the same 0xac start value | receiver enable |
| 15 | `rxdmaen` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet driver's init and reset routines; the shipped object stores the same 0xac start value | receive DMA enable |
| 14 | `txen` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet driver's init and reset routines; the shipped object stores the same 0xac start value | transmitter enable |
| 13 | `txdmaen` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet driver's init and reset routines; the shipped object stores the same 0xac start value | transmit DMA enable |
| 12 | `bufsiz` | inferred |  | shipped IRIX public source: the bit name in the IOC3 header and its use in the buffer-RAM probe | selects the larger buffer RAM size |
| 11 | `badpar` | inferred |  | shipped IRIX public source: the bit name in the IOC3 header; no routine reads it | bad parity seen |
| 9 | `rampar` | inferred |  | shipped IRIX public source: the bit name in the IOC3 header and its use in the buffer-RAM probe | buffer RAM parity enable |
| 8:3 | `rxoff` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet driver's init and reset routines; the shipped object stores the same 0xac start value | offset of the frame inside the receive buffer, in halfwords, counted from the buffer start |
| 2 | `paden` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet driver's init and reset routines; the shipped object stores the same 0xac start value | pad short transmitted frames |
| 1 | `promisc` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet driver's init and reset routines; the shipped object stores the same 0xac start value | receive every frame |
| 0 | `duplex` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet driver's init and reset routines; the shipped object stores the same 0xac start value | full duplex |

### Word `ERCSR_FORMAT`

Receive control and status ercsr (0xfc). The driver writes the receive threshold only.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `diag_oflo` | inferred |  | shipped IRIX public source: the IOC3 header defines the mask with a simulation-only comment; no routine uses it | simulation only |
| 30 | `rx_tmr` | inferred |  | shipped IRIX public source: the IOC3 header defines the mask with a simulation-only comment; no routine uses it | simulation only |
| 8:0 | `thresh` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet init routine | receive interrupt threshold, in buffers; the driver writes the buffer count divided by a tunable |

### Word `ERPIR_FORMAT`

Receive produce index erpir (0x110). The index is a byte offset into the receive ring in steps of 8 (ring entry size). The consume index ercir (0x10c) has the same 12-bit position and is advanced by hardware.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `arm` | established |  | shipped IRIX public source: the IOC3 header and the receive-refill and interrupt routines | arms the receive timer; the interrupt path writes it on every re-arm and the refill path writes the index without it |
| 11:0 | `produce` | established |  | shipped IRIX public source: the IOC3 header and the receive-refill and interrupt routines | byte offset of the next ring slot software will fill |

### Word `ERX_ERR_FORMAT`

Second word of a receive buffer: the MAC's receive status vector. The IRIX header gives each bit's vector name in its comment; only goodpkt, crcerr and codeerr are tested by the driver.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `carrier` | established |  | shipped IRIX public source: the IOC3 header and the receive routine | carrier event |
| 30 | `goodpkt` | established |  | shipped IRIX public source: the IOC3 header and the receive routine | frame is good; the driver drops any frame without it |
| 29 | `badpkt` | established |  | shipped IRIX public source: the IOC3 header and the receive routine | frame had an error |
| 28 | `longevent` | established |  | shipped IRIX public source: the IOC3 header and the receive routine | long event |
| 27 | `broadcast` | established |  | shipped IRIX public source: the IOC3 header and the receive routine | broadcast frame |
| 26 | `multicast` | established |  | shipped IRIX public source: the IOC3 header and the receive routine | multicast frame |
| 25:16 | `hilen` | established |  | shipped IRIX public source: the IOC3 header and the receive routine | high ten bits of the frame length |
| 14:12 | `lolen` | established |  | shipped IRIX public source: the IOC3 header and the receive routine | low three bits of the frame length |
| 3 | `invpreamb` | established |  | shipped IRIX public source: the IOC3 header and the receive routine | invalid preamble |
| 2 | `coderr` | established |  | shipped IRIX public source: the IOC3 header and the receive routine | coding error |
| 1 | `framerr` | established |  | shipped IRIX public source: the IOC3 header and the receive routine | framing error |
| 0 | `crcerr` | established |  | shipped IRIX public source: the IOC3 header and the receive routine | CRC error |

### Word `ERX_W0_FORMAT`

First word of a receive buffer, written by hardware, big-endian in memory. Software zeroes it when it posts the buffer and tests valid first.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `valid` | established |  | shipped IRIX public source: the IOC3 header and the receive routine | hardware has completed this buffer |
| 26:16 | `bytecnt` | established |  | shipped IRIX public source: the IOC3 header and the receive routine | frame length including the 4-byte CRC |
| 15:0 | `ipcksum` | established |  | shipped IRIX public source: the IOC3 header and the receive routine | partial IP checksum the driver finishes for TCP and UDP |

### Word `ETBR_L_FORMAT`

Transmit ring base low etbr_l (0x12c). The ring is aligned to its own size.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:14 | `base` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet init routine | ring base bits 31:14 |
| 0 | `ringsz` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet init routine | 0 for 128 descriptors, 1 for 512; the IRIX driver sets 1 |

### Word `ETCDC_FORMAT`

Transmit collision and deferral counters etcdc (0x120). The driver reads it when a wrap interrupt fires and at reset.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `defers` | established |  | shipped IRIX public source: the IOC3 header and the counter-read routine | deferral count |
| 15:0 | `collisions` | established |  | shipped IRIX public source: the IOC3 header and the counter-read routine | collision count |

### Word `ETCIR_FORMAT`

Transmit consume index etcir (0x130). The transmit produce index etpir (0x134) has the same 16-bit position. Both count bytes in steps of the 128-byte descriptor.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `idle` | inferred |  | shipped IRIX public source: the IOC3 header defines the mask next to the consume-index mask; no routine tests it, so the transmit-idle meaning comes from the name | transmitter idle |
| 15:0 | `consume` | established |  | shipped IRIX public source: the IOC3 header and the transmit-reclaim routine | byte offset of the next descriptor hardware will send |

### Word `ETCSR_FORMAT`

Transmit control and status etcsr (0x118): three 7-bit inter-frame gap fields.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `notxclk` | inferred |  | shipped IRIX public source: the bit name in the IOC3 header; no routine reads it | no transmit clock from the PHY |
| 22:16 | `ipgr2` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet init routine | second part of the receive-to-transmit gap |
| 14:8 | `ipgr1` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet init routine | first part of the receive-to-transmit gap |
| 6:0 | `ipgt` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet init routine | back-to-back inter-frame gap |

### Word `ETX_BUFCNT_FORMAT`

Second word of a transmit descriptor: how many bytes each of the three data sources supplies, in frame order inline, buffer 1, buffer 2.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30:20 | `b2cnt` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet transmit routine | bytes taken from buffer 2 |
| 18:8 | `b1cnt` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet transmit routine | bytes taken from buffer 1 |
| 6:0 | `d0cnt` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet transmit routine | bytes taken from the inline area |

### Word `ETX_CMD_FORMAT`

First word of a 128-byte transmit descriptor, big-endian in memory.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 26:20 | `chkoff` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet transmit routine | byte offset of the checksum field in the frame |
| 19 | `dochecksum` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet transmit routine | insert a TCP or UDP checksum |
| 18 | `b2v` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet transmit routine | buffer 2 pointer is valid |
| 17 | `b1v` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet transmit routine | buffer 1 pointer is valid |
| 16 | `d0v` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet transmit routine | inline data area holds frame bytes |
| 12 | `intwhendone` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet transmit routine | raise the explicit-completion interrupt when this descriptor is done |
| 10:0 | `bytecnt` | established |  | shipped IRIX public source: the IOC3 header and the Ethernet transmit routine | total frame length the driver supplies: payload plus the 14-byte Ethernet header, CRC not counted (that the MAC appends it is inferred) |

### Word `GPCR_S_FORMAT`

Layout of the general-purpose control set alias, gpcr_s (offset 0x34), as the shipped IRIX one-wire routine writes it. Before reading the address part the routine stores 0x200000 to the register address its caller passes, when that address is not null; with a null address it prints that it is bypassing the enable and goes on. The word is written whole, so bit 21 is the only bit the routine sets. That the store enables the one-wire path to the part is read from the routine's own message, and that a set alias leaves other bits alone is inferred from its name.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21 | `nic_enable` | inferred |  | shipped IRIX kernel binaries, per kudzu docs/nic.md |  |

### Word `KM_CSR_FORMAT`

Keyboard and mouse control and status km_csr (0x9c). Where a bit's role is only its name, the name is the only evidence.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23 | `m_clamp_three` | established |  | shipped IRIX public source: the IOC3 header and the keyboard and mouse driver; the shipped object stores 0xc00000 at attach and sets bit 18 or 19 per port | hold the mouse clock low after three received characters; the driver sets it at attach |
| 22 | `k_clamp_three` | established |  | shipped IRIX public source: the IOC3 header and the keyboard and mouse driver; the shipped object stores 0xc00000 at attach and sets bit 18 or 19 per port | hold the keyboard clock low after three received characters; the driver sets it at attach |
| 21 | `m_clamp_one` | inferred |  | shipped IRIX public source: the bit name in the IOC3 header; no routine sets it | hold the mouse clock low after one received character |
| 20 | `k_clamp_one` | inferred |  | shipped IRIX public source: the bit name in the IOC3 header; no routine sets it | hold the keyboard clock low after one received character |
| 19 | `m_to_en` | established |  | shipped IRIX public source: the IOC3 header and the keyboard and mouse driver; the shipped object stores 0xc00000 at attach and sets bit 18 or 19 per port | enable m_to as an interrupt cause |
| 18 | `k_to_en` | established |  | shipped IRIX public source: the IOC3 header and the keyboard and mouse driver; the shipped object stores 0xc00000 at attach and sets bit 18 or 19 per port | enable k_to as an interrupt cause; the driver sets it once a keyboard is found and clears it after a stuck-port recovery |
| 17 | `m_to` | established |  | shipped IRIX public source: the IOC3 header and the keyboard and mouse driver; the shipped object stores 0xc00000 at attach and sets bit 18 or 19 per port | same for the mouse port |
| 16 | `k_to` | established |  | shipped IRIX public source: the IOC3 header and the keyboard and mouse driver; the shipped object stores 0xc00000 at attach and sets bit 18 or 19 per port | keyboard port has been trying to send or receive too long; with k_to_en it raises the keyboard and mouse interrupt |
| 15 | `m_sm_idle` | inferred |  | shipped IRIX public source: the bit name in the IOC3 header | mouse state machine idle |
| 14 | `k_sm_idle` | inferred |  | shipped IRIX public source: the bit name in the IOC3 header | keyboard state machine idle |
| 13 | `sim_mode` | inferred |  | shipped IRIX public source: the bit name in the IOC3 header; no routine sets it | clock times eight, for simulation |
| 12 | `emm_mode` | inferred |  | shipped IRIX public source: the bit name in the IOC3 header; no routine sets it | emulation mode |
| 11 | `m_pull_clk` | established |  | shipped IRIX public source: the IOC3 header and the keyboard and mouse driver; the shipped object stores 0xc00000 at attach and sets bit 18 or 19 per port | pull the mouse clock line low; same use as the keyboard bit |
| 10 | `m_pull_data` | inferred |  | shipped IRIX public source: the bit name in the IOC3 header | pull the mouse data line low |
| 9 | `m_clk` | inferred |  | shipped IRIX public source: the bit name in the IOC3 header | state of the mouse clock line |
| 8 | `m_data` | inferred |  | shipped IRIX public source: the bit name in the IOC3 header | state of the mouse data line |
| 7 | `k_pull_clk` | established |  | shipped IRIX public source: the IOC3 header and the keyboard and mouse driver; the shipped object stores 0xc00000 at attach and sets bit 18 or 19 per port | pull the keyboard clock line low; the interrupt routine sets it for 1.6 ms to unstick a port, then clears it |
| 6 | `k_pull_data` | inferred |  | shipped IRIX public source: the bit name in the IOC3 header | pull the keyboard data line low |
| 5 | `k_clk` | inferred |  | shipped IRIX public source: the bit name in the IOC3 header | state of the keyboard clock line |
| 4 | `k_data` | inferred |  | shipped IRIX public source: the bit name in the IOC3 header | state of the keyboard data line |
| 3 | `m_lcb` | inferred |  | shipped IRIX public source: the bit name in the IOC3 header; no routine reads it | line control bit of the last mouse write |
| 2 | `k_lcb` | inferred |  | shipped IRIX public source: the bit name in the IOC3 header; no routine reads it | line control bit of the last keyboard write |
| 1 | `m_wrt_pend` | established |  | shipped IRIX public source: the IOC3 header and the keyboard and mouse driver; the shipped object stores 0xc00000 at attach and sets bit 18 or 19 per port | mouse port is transmitting or resetting |
| 0 | `k_wrt_pend` | established |  | shipped IRIX public source: the IOC3 header and the keyboard and mouse driver; the shipped object stores 0xc00000 at attach and sets bit 18 or 19 per port | keyboard port is transmitting or resetting; the driver polls it before a write |

### Word `KM_RD_FORMAT`

Keyboard receive km_rx_kbd (0xa0) and mouse receive km_rx_mouse (0xa4). Up to three characters received since the last read; slot 0 is the oldest. A write goes to 0xa8 (keyboard) or 0xac (mouse) and carries the byte in bits 7:0. That a read empties the register is the drivers' expectation (inferred): both read it repeatedly until no valid bit is set.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `valid0` | established |  | shipped IRIX public source: the IOC3 header and the keyboard and mouse driver; the public Linux keyboard driver at db2ddb871435 agrees | first character valid |
| 30 | `valid1` | established |  | shipped IRIX public source: the IOC3 header and the keyboard and mouse driver; the public Linux keyboard driver at db2ddb871435 agrees | second character valid |
| 29 | `valid2` | established |  | shipped IRIX public source: the IOC3 header and the keyboard and mouse driver; the public Linux keyboard driver at db2ddb871435 agrees | third character valid |
| 28 | `oflo` | established |  | shipped IRIX public source: the IOC3 header and the keyboard and mouse driver; the public Linux keyboard driver at db2ddb871435 agrees | a fourth character arrived before the read |
| 27 | `mouse` | inferred |  | shipped IRIX public source: the bit name in the IOC3 header; the drivers pick the port by register, not by this bit | 0 if from the keyboard, 1 if from the mouse |
| 26 | `frame_err0` | established |  | shipped IRIX public source: the IOC3 header and the keyboard and mouse driver; the public Linux keyboard driver at db2ddb871435 agrees | framing or parity error in the first character |
| 25 | `frame_err1` | established |  | shipped IRIX public source: the IOC3 header and the keyboard and mouse driver; the public Linux keyboard driver at db2ddb871435 agrees | framing or parity error in the second character |
| 24 | `frame_err2` | established |  | shipped IRIX public source: the IOC3 header and the keyboard and mouse driver; the public Linux keyboard driver at db2ddb871435 agrees | framing or parity error in the third character |
| 23:16 | `data0` | established |  | shipped IRIX public source: the IOC3 header and the keyboard and mouse driver; the public Linux keyboard driver at db2ddb871435 agrees | first (oldest) character |
| 15:8 | `data1` | established |  | shipped IRIX public source: the IOC3 header and the keyboard and mouse driver; the public Linux keyboard driver at db2ddb871435 agrees | second character |
| 7:0 | `data2` | established |  | shipped IRIX public source: the IOC3 header and the keyboard and mouse driver; the public Linux keyboard driver at db2ddb871435 agrees | third character |

### Word `MICR_FORMAT`

MII management control micr (0x148). Read data is in midr_r (0x14c) and write data in midr_w (0x150), 16 bits each.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11 | `busy` | established |  | shipped IRIX public source: the IOC3 header and the MII read and write routines | transaction in progress |
| 10 | `readtrig` | established |  | shipped IRIX public source: the IOC3 header and the MII read and write routines | start a read |
| 9:5 | `phyaddr` | established |  | shipped IRIX public source: the IOC3 header and the MII read and write routines | PHY address |
| 4:0 | `regaddr` | established |  | shipped IRIX public source: the IOC3 header and the MII read and write routines | PHY register number |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `GPCR_S_MICROLAN_ROUTE_BIT` | 0x200000 | inferred | public mainline Linux IOC3 header; names not re-read in this import | Pin-control bit 21: routes the MicroLAN engine to GPIO pin 8. Nothing on the one-wire bus works until it is set. |
| `GPCR_S_NIC_ENABLE_WORD` | 0x200000 | inferred | Linux arch/mips/include/asm/sn/ioc3.h: GPCR_MLAN_EN is 0x00200000, enabling the one-wire control register on pin 8. That the IRIX one-wire routine stores exactly this word to gpcr_s was not re-read from the kernel binary | The value the one-wire routine stores to gpcr_s. |
| `GPPR_LIGHTBAR_RED_PIN` | 0x1 | inferred | public mainline Linux LED and multifunction drivers (Octane system board only) | Pin 1, red fault lamp, active high. |
| `GPPR_LIGHTBAR_WHITE_PIN` | 0x0 | inferred | public mainline Linux LED and multifunction drivers (Octane system board only) | Pin 0, white lamps. Polarity not measured. |
| `GPPR_MEANINGFUL_MASK` | 0x1ff | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Pin data bits 8:0. Pins 0 to 8 are the meaningful ones on Origin base I/O. |
| `GPPR_MICROLAN_PIN` | 0x8 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Pin the MicroLAN engine drives when pin-control bit 21 is set. |
| `GPPR_PHY_RESET_PIN` | 0x5 | inferred | public mainline Linux IOC3 header (field name) | Pin 5, ethernet PHY reset. |
| `GPPR_UARTA_MODESEL_PIN` | 0x7 | inferred | public mainline Linux IOC3 header (field name); one public OpenBSD header differs | Pin 7, selects RS-232 or RS-422 for port A. |
| `GPPR_UARTB_MODESEL_PIN` | 0x6 | inferred | public mainline Linux IOC3 header (field name); one public OpenBSD header differs | Pin 6, selects RS-232 or RS-422 for port B. |
| `INT_OUT_COUNT_MASK` | 0xffff | inferred | public mainline Linux IOC3 header (encoding and field position); behaviour from IRIX Device Driver Programmer's Guide 007-0911-180, ch. 6 | Bits 15:0, the interval count. The hardware tick is 7.8 microseconds; the count converts as COUNT + 1 ticks. |
| `INT_OUT_DIAG_BIT` | 0x40000000 | inferred | public mainline Linux IOC3 header names it; no public source defines its behaviour | Bit 30, named diagnostic mode. Behaviour unknown. |
| `INT_OUT_MODE_HIGH` | 0x4 | inferred | public mainline Linux IOC3 header (encoding and field position); behaviour from IRIX Device Driver Programmer's Guide 007-0911-180, ch. 6 | Mode field 100: drive the output high. |
| `INT_OUT_MODE_LOW` | 0x0 | inferred | public mainline Linux IOC3 header (encoding and field position); behaviour from IRIX Device Driver Programmer's Guide 007-0911-180, ch. 6 | Mode field 000: drive the output low. |
| `INT_OUT_MODE_MASK` | 0x70000 | inferred | public mainline Linux IOC3 header (encoding and field position); behaviour from IRIX Device Driver Programmer's Guide 007-0911-180, ch. 6 | Bits 18:16, the mode field. |
| `INT_OUT_MODE_ONE_PULSE` | 0x5 | inferred | public mainline Linux IOC3 header (encoding and field position); behaviour from IRIX Device Driver Programmer's Guide 007-0911-180, ch. 6 | Mode field 101: one high pulse of three ticks (23.4 microseconds), then low. |
| `INT_OUT_MODE_PULSE_TRAIN` | 0x6 | inferred | public mainline Linux IOC3 header (encoding and field position); behaviour from IRIX Device Driver Programmer's Guide 007-0911-180, ch. 6 | Mode field 110: repeated high pulses. The guide truncates the period to a multiple of 7.8 microseconds. |
| `INT_OUT_MODE_SQUARE` | 0x7 | inferred | public mainline Linux IOC3 header (encoding and field position); behaviour from IRIX Device Driver Programmer's Guide 007-0911-180, ch. 6 | Mode field 111: toggle the output at each interval. The guide truncates the toggle interval to a multiple of 23.4 microseconds; a full cycle is twice the interval. |
| `INT_OUT_PIN0_ROUTE_BIT` | 0x100000 | inferred | public mainline Linux IOC3 header (encoding and field position); behaviour from IRIX Device Driver Programmer's Guide 007-0911-180, ch. 6 | Pin-control bit 20 (register 0x34 set, 0x38 clear): routes the interrupt-output block to GPIO pin 0. |
| `INT_OUT_PULSE_TICKS` | 0x3 | inferred | Linux arch/mips/include/asm/sn/ioc3.h (INT_OUT_TICKS_PER_PULSE); the Device Driver Programmer's Guide 007-0911-180, ch. 6 was a secondary reading, not re-read here | Ticks in one pulse: 23.4 microseconds. |
| `INT_OUT_STATE_BIT` | 0x80000000 | inferred | public mainline Linux IOC3 header (field name) | Bit 31, the current output state, read back. |
| `INT_OUT_TICK_NS` | 0x1e78 | inferred | Linux arch/mips/include/asm/sn/ioc3.h (INT_OUT_NS_PER_TICK is 30 ns times 260; the Device Driver Programmer's Guide 007-0911-180, ch. 6 was a secondary reading, not re-read here) | Hardware tick of the interrupt-output timer, in nanoseconds (7.8 microseconds). |
| `PORT_CTL_CARRIER_REQ_BIT` | 0x40000 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Bit 18: post a receive record when carrier detect changes. |
| `PORT_CTL_CTS_REQ_BIT` | 0x80000 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Bit 19: post a receive record when clear-to-send changes. |
| `PORT_CTL_FLOW_CTL_BIT` | 0x20000 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Bit 17: hardware flow control. |
| `PORT_CTL_HIGH_WATER_MASK` | 0x1ff | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Bits 8:0, the receive high-water mark in entries. |
| `PORT_CTL_QUAD_SPEED_BIT` | 0x100000 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Bit 20: quadruple speed. |
| `PORT_CTL_RING_DMA_EN_BIT` | 0x10000000 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Bit 28: enables ring DMA for the port. |
| `SIO_CR_ARBITER_IDLE_BIT` | 0x400000 | inferred | public Linux and OpenBSD IOC3 headers; field positions not re-read in this import | Bit 22, arbiter idle. Read-only and diagnostic. |
| `SIO_CR_REQUESTER_MASK` | 0x380000 | inferred | public Linux and OpenBSD IOC3 headers; field positions not re-read in this import | Bits 21:19, which internal master wants the PCI bus. Read-only and diagnostic. |
| `SIO_CR_RESET_BIT` | 0x1 | inferred | public mainline Linux IOC3 header (field name) | Bit 0: resets the SuperIO block. |
| `SIO_CR_SER_A_BASE_MASK` | 0xfe | inferred | public mainline Linux IOC3 header (field name SIO_CR_SER_A_BASE) | Bits 7:1, port A's SuperIO byte offset divided by 8. Port A's UART is at 0x178, so the field holds 0x2f. |
| `SIO_CR_SER_B_BASE_MASK` | 0x7f00 | inferred | public mainline Linux IOC3 header (field name SIO_CR_SER_B_BASE) | Bits 14:8, port B's SuperIO byte offset divided by 8. Port B's UART is at 0x170, so the field holds 0x2e. |
| `SIO_CR_STROBE_MASK` | 0x78000 | inferred | public Linux and OpenBSD IOC3 headers; field positions not re-read in this import | Bits 18:15, the byte-bus strobe length. |
| `SIO_IR_SRC_A_CARRIER` | 0x10 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Port A carrier-detect changed. |
| `SIO_IR_SRC_A_CTS` | 0x20 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Port A clear-to-send changed. |
| `SIO_IR_SRC_A_PCI_ERR` | 0x100 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | PCI error on port A's DMA. |
| `SIO_IR_SRC_A_RX_FULL` | 0x2 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Port A receive ring full: a level that falls once software makes room. |
| `SIO_IR_SRC_A_RX_HIGH` | 0x4 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Port A receive high-water mark reached: a level that follows the waiting count. |
| `SIO_IR_SRC_A_RX_TIMER` | 0x8 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Port A receive timer expired. |
| `SIO_IR_SRC_A_TX_DONE` | 0x80 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Port A explicit transmit completion. |
| `SIO_IR_SRC_A_TX_EMPTY` | 0x1 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Port A transmit ring empty: a level, set while ring DMA runs and nothing is left to send. |
| `SIO_IR_SRC_A_UART` | 0x40 | inferred | public mainline Linux IOC3 header (level mask names this bit as level-following) | Port A pass-through of the 16550's own interrupt. A level: writes to it do nothing. |
| `SIO_IR_SRC_B_CARRIER` | 0x2000 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Port B carrier-detect changed. |
| `SIO_IR_SRC_B_CTS` | 0x4000 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Port B clear-to-send changed. |
| `SIO_IR_SRC_B_PCI_ERR` | 0x20000 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | PCI error on port B's DMA. |
| `SIO_IR_SRC_B_RX_FULL` | 0x400 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Port B receive ring full. |
| `SIO_IR_SRC_B_RX_HIGH` | 0x800 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Port B receive high-water mark reached. |
| `SIO_IR_SRC_B_RX_TIMER` | 0x1000 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Port B receive timer expired. |
| `SIO_IR_SRC_B_TX_DONE` | 0x10000 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Port B explicit transmit completion. |
| `SIO_IR_SRC_B_TX_EMPTY` | 0x200 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Port B transmit ring empty (port A's bit moved 9 up). |
| `SIO_IR_SRC_B_UART` | 0x8000 | inferred | public mainline Linux IOC3 header (level mask); names not re-read in this import | Port B pass-through of the 16550's own interrupt. A level: writes to it do nothing. |
| `SIO_IR_SRC_KBD` | 0x400000 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Shared keyboard and mouse interrupt, bit 22. Latched: write one to clear. |
| `SIO_IR_SRC_PP_PASSTHRU` | 0x40000 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Parallel port pass-through interrupt, bit 18. Follows its sub-block's level. |
| `SIO_IR_SRC_PP_PCI_ERR` | 0x200000 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | PCI error on the parallel port's DMA, bit 21. Bits 19 and 20 are its two DMA contexts. |
| `SIO_IR_SRC_RT_IN_PULSE` | 0x10000000 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Real-time interrupt input pulsed, bit 28. |
| `SIO_IR_SRC_RT_OUT_PULSE` | 0x8000000 | inferred | public Linux and OpenBSD IOC3 headers; names not re-read in this import | Real-time interrupt output emitted a pulse, bit 27. |
