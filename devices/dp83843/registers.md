<!-- generated from devices/dp83843/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 a6f3d43214672876d57f33793a3a7582aaf024392400b739430b75a18c04c311 -->

# National DP83843 PHYTER 10/100 Mb/s transceiver, MII registers (Origin 300 IO-8)

The MII management registers of the DP83843 transceiver on the Origin 300 IO-8 board. The IOC3 Ethernet controller reaches the part through its MII port, so only the registers a guest can read or write through that port are here. Offsets are MII register numbers, one per 16-bit register. The registers below are the ones the DP83843 datasheet, revision B, describes with bit meanings or reset values; the rest of the register map is not transcribed. The DP83840A that the Origin 200 carries is a different part with its own bit meanings for registers 0x17 and 0x18, and it is not described by this unit. Grades say how each item was derived from the datasheet; none of it was measured on a board, and reset values are unknown unless stated.

Unit `dp83843`, macro prefix `DP83843`.
Default source: DP83843 revision B datasheet.

Every item has a grade: established, observed, software expectation, inferred, approximation or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| mii | register index | MII management registers, addressed by register number through the controller's MII port. |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `bmcr` | 0x0 | rw | 16 |  | mii | unknown | inferred | DP83843 revision B datasheet, basic mode control register; register number from Table 5, PDF p. 46 (printed p. 45) |
| `bmsr` | 0x1 | r | 16 |  | mii | 0x7849 | inferred | DP83843 revision B datasheet, basic mode status register; register number from Table 5, PDF p. 46 (printed p. 45) |
| `aner` | 0x6 | r | 16 |  | mii | 0x4 | inferred | DP83843 revision B datasheet, autonegotiation expansion register; register number from Table 5, PDF p. 46 (printed p. 45) |
| `pcsr` | 0x16 | rw | 16 |  | mii | unknown | established | DP83843 revision B datasheet, 100 Mb/s PCS configuration and status register, PDF pp. 57-59 (printed pp. 56-58), Table 20; register number from Table 5, PDF p. 46 (printed p. 45) |
| `lbr` | 0x17 | rw | 16 |  | mii | 0x0 (DP83843 revision B datasheet, loopback register, PDF pp. 59-61 (printed pp. 58-60), Table 21) | established | DP83843 revision B datasheet, loopback register, PDF pp. 59-61 (printed pp. 58-60), Table 21 |
| `btscr` | 0x18 | rw | 16 |  | mii | 0x0 (DP83843 revision B datasheet, 10BASE-T status and control register, PDF pp. 61-62 (printed pp. 60-61), Table 22) | established | DP83843 revision B datasheet, 10BASE-T status and control register, PDF pp. 61-62 (printed pp. 60-61), Table 22 |
| `phyctrl` | 0x19 | rw | 16 |  | mii | unknown | established | DP83843 revision B datasheet, PHY control register, PDF pp. 62-63 (printed pp. 61-62), Table 23; register number from Table 5, PDF p. 46 (printed p. 45) |

### Register `bmcr`

Basic mode control. Table 6 gives a per-bit default, not one reset value: bits 15, 14, 11, 9, 7 and 6:0 reset to zero, bit 10 to one only when the PHY address latches 00000, and bits 13, 12 and 8 are strap-set (the datasheet also says in section 3.1.2 that the AN pins do not affect BMCR, which it does not reconcile), so the whole-register reset is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 14 | `loopback` | established |  | DP83843 revision B datasheet, PDF p. 48 (printed p. 47), Table 6 | Loopback. Setting it also sets LBR bits 5 and 4 (see the lbr register). What clearing it does to those LBR bits is not stated. |
| 13 | `speed_100` | established |  | DP83843 revision B datasheet, PDF pp. 47-48 (printed pp. 46-47), Table 6 | Forced speed select, used only when autonegotiation is disabled: one for 100 Mb/s, zero for 10 Mb/s. |
| 12 | `an_enable` | established |  | DP83843 revision B datasheet, PDF pp. 47-48 (printed pp. 46-47), Table 6 | Autonegotiation enable. Clearing it makes bits 13 and 8 select the forced speed and duplex. |
| 11 | `power_down` | established |  | DP83843 revision B datasheet, PDF p. 47 (printed p. 46), Table 6 | Power down. Minimum-power mode: the part cannot transmit or receive on an active network, does not do Wake-on-LAN, and does not react to received data while set. Reset default zero. |
| 10 | `isolate` | established |  | DP83843 revision B datasheet, PDF p. 48 (printed p. 47), Table 6, and section 3.9, PDF p. 34 (printed p. 33) | Isolate from the MII. While set the part ignores TXD, TX_EN and TX_ER, and its MII outputs (TX_CLK, RX_CLK, RX_DV, RX_ER, RXD, COL, CRS) are high impedance. Serial management still answers, and the TD outputs keep sourcing idles or link pulses. Reset default is one only when the PHY address latches 00000, otherwise zero; the datasheet gives no other reset rule. After reset only software changes it. |
| 9 | `restart_an` | established |  | DP83843 revision B datasheet, PDF p. 48 (printed p. 47), Table 6 | Restart autonegotiation. Read and write; it reads one until the PHY initiates autonegotiation and then clears, and clearing it by software does not stop that negotiation. With autonegotiation disabled (bit 12 clear) it has no function and should be cleared. The datasheet does not state the time of that clear relative to the break-link interval, which is an open question on the chip page. |
| 8 | `duplex` | established |  | DP83843 revision B datasheet, PDF pp. 47-48 (printed pp. 46-47), Table 6 | Forced duplex, used only when autonegotiation is disabled: one for full duplex, zero for half. |
| 7 | `collision_test` | established |  | DP83843 revision B datasheet, PDF p. 48 (printed p. 47), Table 6 | Collision test. When set, COL asserts within 512 bit times of TX_EN asserting and deasserts within 4 bit times after TX_EN deasserts. Reset default zero. |

### Register `bmsr`

Basic mode status, read only. The reset value is the one the datasheet gives with no link and no completed autonegotiation, not a value read from a running part.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `preamble_suppression` | established |  | DP83843 revision B datasheet, PDF pp. 48-49 (printed pp. 47-48), Table 7 | Preamble suppression capability. Permanently one. |
| 5 | `an_complete` | established |  | DP83843 revision B datasheet, PDF pp. 49 (printed p. 48), Table 7 | Autonegotiation complete. Reports a finished negotiation. It is separate from link status: a forced-mode link can be up with this bit clear. |
| 2 | `link_status` | established |  | DP83843 revision B datasheet, PDF pp. 49 (printed p. 48), Table 7 | Link status, meaning a valid 10 or 100 Mb/s link. It latches low on a link loss and stays low until software reads the register. The datasheet leaves the link-validity criteria to the implementation. |

### Register `aner`

Autonegotiation expansion, read only. The reset value is the datasheet's value with no completed negotiation.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2 | `next_page_able` | established |  | DP83843 revision B datasheet, PDF p. 53 (printed p. 52) | Next-page capability. Permanently one. |

### Register `pcsr`

100 Mb/s PCS configuration and status. Every bit resets to zero except FEFI_EN (bit 14) and CIM_DIS (bit 5), which are latched from straps, and the read-only CIM_STATUS (bit 4), which reads zero. CIM_DIS latches the complement of the THIN/REPEATER strap, so a node strap gives one and the register reads 0x0020 (inferred: the board's strap is not held). The register is the PCS block of the 100 Mb/s path; none of it is needed for the MII management traffic a driver does.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `single_sd` | established |  | DP83843 revision B datasheet, PDF p. 57 (printed p. 56), Table 20 | Single-ended signal detect enable. Reset zero. |
| 14 | `fefi_en` | established |  | DP83843 revision B datasheet, PDF p. 57 (printed p. 56), Table 20 | Far end fault indication mode, latched from a strap at reset. Read only and forced to zero while BMCR autonegotiation enable is set, and read only and forced to one while PHYCTRL FX_EN is set. |
| 13 | `descr_to_rst` | established |  | DP83843 revision B datasheet, PDF p. 57 (printed p. 56), Table 20 | Reset the descrambler time-out counter. Reset zero. |
| 12 | `descr_to_sel` | established |  | DP83843 revision B datasheet, PDF p. 58 (printed p. 57), Table 20 | Descrambler time-out select: one is 2 ms, zero is 722 microseconds. Reset zero. |
| 11 | `descr_to_dis` | established |  | DP83843 revision B datasheet, PDF p. 58 (printed p. 57), Table 20 | Descrambler time-out disable. Reset zero. |
| 10 | `ld_scr_sd` | established |  | DP83843 revision B datasheet, PDF p. 58 (printed p. 57), Table 20 | Load the scrambler seed continuously. Reset zero. |
| 9 | `tx_quiet` | established |  | DP83843 revision B datasheet, PDF p. 58 (printed p. 57), Table 20 | 100 Mb/s transmit true quiet mode. Reset zero. |
| 8:7 | `tx_pattern` | established |  | DP83843 revision B datasheet, PDF p. 58 (printed p. 57), Table 20 | 100 Mb/s transmit test pattern: 0 normal, 1 FEFI pattern, 2 a 1.28 microsecond period pattern, 3 a 160 ns period pattern. Reset zero. |
| 6 | `f_link_100` | established |  | DP83843 revision B datasheet, PDF p. 58 (printed p. 57), Table 20 | Force a good 100 Mb/s link, a diagnostic. Reset zero. |
| 5 | `cim_dis` | established |  | DP83843 revision B datasheet, PDF p. 58 (printed p. 57), Table 20 | Carrier integrity monitor disable: one for node or switch operation, zero for repeater operation. Latched at reset as the complement of the THIN/REPEATER strap; software may write it afterwards. |
| 4 | `cim_status` | established |  | DP83843 revision B datasheet, PDF p. 59 (printed p. 58), Table 20 | Carrier integrity monitor status: one for an unstable link. Read only, reset zero. |
| 3 | `code_err` | established |  | DP83843 revision B datasheet, PDF p. 59 (printed p. 58), Table 20 | Selects the RXD code reported with RX_ER for code errors: 5h when one, 6h when zero. Reset zero. |
| 2 | `pme_err` | established |  | DP83843 revision B datasheet, PDF p. 59 (printed p. 58), Table 20 | Selects the RXD code reported with RX_ER for premature end errors: 4h when one, 6h when zero. Reset zero. |
| 1 | `link_err` | established |  | DP83843 revision B datasheet, PDF p. 59 (printed p. 58), Table 20 | One reports link errors as 3h on RXD with RX_ER set. Reset zero. |
| 0 | `pkt_err` | established |  | DP83843 revision B datasheet, PDF p. 59 (printed p. 58), Table 20 | One reports packet errors (722 microsecond time-out) as 2h on RXD with RX_ER set. Reset zero. |

### Register `lbr`

Loopback register. Reset zero is the value in the nominal table for copper, nibble-mode straps. Bits 13 to 7 are bypass bits that the datasheet marks strap-dependent, so the reset of those bits on a board depends on its straps; the board's straps are unverified. Bit 6 is a digital loopback selection that the register table marks reserved and read only, which conflicts with the loopback prose (section 3.10, PDF p. 34); whether the bit works is unknown, the route is on the chip page, and it has no field here.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 14 | `bp_stretch` | established |  | DP83843 revision B datasheet, PDF p. 59 (printed p. 58), Table 21 | Bypass LED stretching: one makes the LEDs follow the internal value. Reset zero. |
| 13 | `bp_4b5b` | established |  | DP83843 revision B datasheet, PDF p. 59 (printed p. 58), Table 21 | Bypass 4B5B encoding and 5B4B decoding. Latched from the SYMBOL strap at reset; software may write it afterwards. |
| 12 | `bp_scr` | established |  | DP83843 revision B datasheet, PDF p. 60 (printed p. 59), Table 21, and PHYCTRL bit 5, PDF p. 63 (printed p. 62) | Bypass scrambler and descrambler. Latched from the SYMBOL or FXEN strap at reset. While PHYCTRL FX_EN is set the part drives it internally. |
| 11 | `bp_rx` | established |  | DP83843 revision B datasheet, PDF p. 60 (printed p. 59), Table 21 | Bypass the receive functions (descrambler and symbol decoding). Latched from the SYMBOL strap at reset. |
| 10 | `bp_tx` | established |  | DP83843 revision B datasheet, PDF p. 60 (printed p. 59), Table 21 | Bypass the transmit functions (symbol encoder and scrambler). Latched from the SYMBOL strap at reset. |
| 9:7 | `data_path_100` | established |  | DP83843 revision B datasheet, PDF p. 60 (printed p. 59), Table 21; BMCR interaction in section 3.10, PDF p. 34 (printed p. 33) | 100 Mb/s data-path control (100_DP_CTL). 0 normal, 1 CorePhy loopback, 3 normal fibre, the other values reserved. Reset is 3 when the FXEN strap is true and 0 otherwise. Writing BMCR loopback (either value) returns the field to 0, which the datasheet calls normal operation. |
| 5 | `tw_loopback` | established |  | DP83843 revision B datasheet, PDF p. 60 (printed p. 59), Table 21 | Twisted-pair (Twister) loopback enable. The datasheet says BMCR loopback sets it automatically. |
| 4 | `endec_10_loopback` | established |  | DP83843 revision B datasheet, PDF p. 60 (printed p. 59), Table 21 | 10 Mb/s ENDEC loopback enable. The datasheet says BMCR loopback sets it automatically. |

### Register `btscr`

10BASE-T status and control. Reset zero is the nominal-table value for copper, nibble-mode straps, with the strap-dependent serial bits 12 and 11 left out.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13 | `aui_tpi` | established |  | DP83843 revision B datasheet, PDF pp. 61-62 (printed pp. 60-61), Table 22 | Current TREX operating mode chosen by the autoswitch function: one for AUI, zero for TPI. Read only. |
| 12 | `rx_serial` | established |  | DP83843 revision B datasheet, PDF pp. 61-62 (printed pp. 60-61), Table 22 | 10BASE-T receive serial mode (one) or nibble mode (zero). Latched from the SERIAL10 strap at reset; software may write it afterwards. Serial mode is not supported at 100 Mb/s. |
| 11 | `tx_serial` | established |  | DP83843 revision B datasheet, PDF pp. 61-62 (printed pp. 60-61), Table 22 | 10BASE-T transmit serial mode (one) or nibble mode (zero). Latched from the SERIAL10 strap at reset; software may write it afterwards. |
| 10 | `pol_ds` | established |  | DP83843 revision B datasheet, PDF pp. 61-62 (printed pp. 60-61), Table 22 | Polarity detection and correction disable. Reset zero. |
| 9 | `autosw_en` | established |  | DP83843 revision B datasheet, PDF pp. 61-62 (printed pp. 60-61), Table 22 | AUI or TPI autoswitch enable. The datasheet says to keep autonegotiation off when it is on. Reset zero. |
| 8 | `lp_ds` | established |  | DP83843 revision B datasheet, PDF pp. 61-62 (printed pp. 60-61), Table 22 | Link pulse disable: one ignores received link pulses and forces a good link. Reset zero. |
| 7 | `full_duplex_or_repeater_readback` | established |  | DP83843 revision B datasheet, PDF p. 61 (printed p. 60), Table 22 | Heartbeat disable (HB_DS), reset zero. The part ignores it in full duplex and it reads back one in full-duplex or repeater mode. In other modes it holds what was written. |
| 6 | `ls_sel` | established |  | DP83843 revision B datasheet, PDF pp. 61-62 (printed pp. 60-61), Table 22 | Low squelch threshold select for long cables. Reset zero. |
| 5 | `aui_sel` | established |  | DP83843 revision B datasheet, PDF pp. 61-62 (printed pp. 60-61), Table 22 | AUI interface select (one) or TPI (zero). Reset zero. |
| 4 | `jab_ds` | established |  | DP83843 revision B datasheet, PDF pp. 61-62 (printed pp. 60-61), Table 22 | Jabber disable, effective in 10BASE-T full duplex or TREX loopback. Reset zero. |
| 3 | `thin_sel` | established |  | DP83843 revision B datasheet, PDF pp. 61-62 (printed pp. 60-61), Table 22 | Drives the THIN pin as a general purpose select. Reset zero. |
| 2 | `rx_filt_ds` | established |  | DP83843 revision B datasheet, PDF pp. 61-62 (printed pp. 60-61), Table 22 | TPI receive filter disable. Reset zero. |

### Register `phyctrl`

PHY control. Bits 4:0 latch the PHYAD pins at reset, bit 9 the REPEATER strap and bit 5 the FX_EN strap; the other defined fields reset to zero and bits 15, 14 and 10 are reserved and read as zero. On an Origin 300 IO-8 board the address field reads 1 (observed, from the boot log on the chip page); with the repeater and fibre straps low, as a copper node, the register reads 0x0001 (inferred: those straps are not held).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13:12 | `tw_eqsel` | established |  | DP83843 revision B datasheet, PDF p. 62 (printed p. 61), Table 23 | TWISTER equalization select: 3 off, 2 on, 1 adaptive, 0 full adaptive. Reset zero. |
| 11 | `tw_blw_ds` | established |  | DP83843 revision B datasheet, PDF p. 62 (printed p. 61), Table 23 | TWISTER baseline wander feedback disable. Reset zero. |
| 9 | `repeater` | established |  | DP83843 revision B datasheet, PDF p. 63 (printed p. 62), Table 23 | Repeater mode (one) or node mode (zero), latched from the REPEATER strap at reset. In repeater mode CRS follows receive activity only and the 10BASE-T heartbeat disable reads one. |
| 8:7 | `led_txrx_mode` | established |  | DP83843 revision B datasheet, PDF p. 63 (printed p. 62), Table 23 | LED_TX and LED_RX function select. Value 3 makes LED_TX the interrupt output (active high); 2 shows carrier integrity status on LED_TX and the interrupt is active high; 1 shows carrier integrity status on LED_TX; 0 is normal. Reset zero. |
| 6 | `led_dup_mode` | established |  | DP83843 revision B datasheet, PDF p. 63 (printed p. 62), Table 23 | LED_FDPOL function: one shows polarity reversal in 10BASE-T and full duplex in 100BASE-TX; zero shows full duplex in every mode. Reset zero. |
| 5 | `fx_en` | established |  | DP83843 revision B datasheet, PDF p. 63 (printed p. 62), Table 23 | Fibre mode enable, latched from the FX_EN strap at reset and writable afterwards. While set, autonegotiation must be off and FEFI_EN and BP_SCR are driven internally. |
| 4:0 | `phyaddr` | established |  | DP83843 revision B datasheet, PDF p. 63 (printed p. 62), Table 23 | PHY address, latched from the PHYAD pins at reset. A latched address of 0 sets BMCR isolate, but writing zero here later does not. That a software write here moves the address the part answers at is inferred: the datasheet marks the field read-write without stating the effect. |
