<!-- generated from devices/ics1890/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 f9dd692e33556c0ea4ff9ee1d73b6d3f6d2da193f6b3201bf2b676b95772354c -->

# ICS1890 10Base-T/100Base-TX PHYceiver, MII management registers (Octane base I/O)

The MII management registers 0 to 31 of the ICS1890 Integrated PHYceiver, the Ethernet transceiver on the Octane and Octane2 base I/O board (the public Linux meth driver also lists its identifier for the O2's MACE Ethernet). The IOC3 Ethernet controller reaches the part through its MII port. The map is the ICS1890 revision G datasheet's register tables in full: the basic IEEE registers 0 to 6, the reserved ranges 7 to 15 and 20 to 31, and the ICS registers 16 to 19. Offsets are MII register numbers, one per 16-bit register. Access letters in the docs are the datasheet's: RO read only, CW command override writable (a write takes effect only after bit 15 of register 16 is set), RW/0 reserved, write zero only, RW/1 reserved, write one only, RW read/write, SC self clearing, LH latching high and LL latching low. The ro mask carries the RO bits, the rsvd mask the reserved bits that no write reaches (RW/0, RW/1 and RO), and the cor mask the latching-high (LH) bits. CW bits sit in neither mask even when the datasheet calls them reserved: they take a write once the command override bit is set. Page 18 says an LH bit shows the current state only on a second read, and the text for the Status register and QuickPoll bits 10:6 says a read clears them. Latching-low bits are not clear-on-read and carry no mask. Grades say how each item was derived from the datasheet; none of it was measured on a board. Reset values are the datasheet's default column; a bit whose default is a pin or is blank leaves the register's reset unknown.

Unit `ics1890`, macro prefix `ICS1890`.
Default source: ICS1890 revision G datasheet.

Every item has a grade: established, observed, software expectation, inferred, approximation or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| ics1890_mii | register index | MII management registers, addressed by register number through the controller's MII port. |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `control` | 0x0 | rw | 16 |  | ics1890_mii | unknown | established | ICS1890 revision G datasheet, control register (register 0), PDF p. 19 (printed p. 19) |
| `status` | 0x1 | r | 16 |  | ics1890_mii | 0x7809 (ICS1890 revision G datasheet, PDF p. 21 (printed p. 21) (default column: hex 7, 8, 0, 9)) | established | ICS1890 revision G datasheet, status register (register 1), PDF p. 21 (printed p. 21) |
| `physid1` | 0x2 | rw | 16 |  | ics1890_mii | 0x15 (ICS1890 revision G datasheet, PHY identifier register (register 2), PDF p. 23 (printed p. 23)) | established | ICS1890 revision G datasheet, PHY identifier register (register 2), PDF p. 23 (printed p. 23) |
| `physid2` | 0x3 | rw | 16 |  | ics1890_mii | 0xf423 (ICS1890 revision G datasheet, PHY identifier register (register 3), PDF p. 24 (printed p. 24)) | established | ICS1890 revision G datasheet, PHY identifier register (register 3), PDF p. 24 (printed p. 24) |
| `autoneg_advertisement` | 0x4 | rw | 16 |  | ics1890_mii | 0x1e1 (ICS1890 revision G datasheet, PDF p. 25 (printed p. 25) (default column: hex 0, 1, E, 1); on power-up in software-priority mode bits 12:5 take the values of the Status register, in hardware-priority mode with ANSEL the one bit matching DPXSEL and 10/100SEL is enabled (p. 26)) | established | ICS1890 revision G datasheet, auto-negotiation advertisement register (register 4), PDF p. 25 (printed p. 25) |
| `autoneg_link_partner` | 0x5 | r | 16 |  | ics1890_mii | 0x0 (ICS1890 revision G datasheet, PDF p. 27 (printed p. 27) (default column: every bit 0)) | established | ICS1890 revision G datasheet, auto-negotiation link partner ability register (register 5), PDF p. 27 (printed p. 27) |
| `autoneg_expansion` | 0x6 | r | 16 |  | ics1890_mii | 0x0 (ICS1890 revision G datasheet, PDF p. 28 (printed p. 28) (default column: every bit 0)) | established | ICS1890 revision G datasheet, auto-negotiation expansion register (register 6), PDF p. 28 (printed p. 28) |
| `reserved_ieee` | 0x7 | rw | 16 | 9 | ics1890_mii | unknown | established | ICS1890 revision G datasheet, management register set list (registers 7-15, reserved by IEEE), PDF p. 17 (printed p. 17) |
| `extended_control` | 0x10 | rw | 16 |  | ics1890_mii | unknown | established | ICS1890 revision G datasheet, extended control register (register 16), PDF p. 29 (printed p. 29) |
| `quickpoll` | 0x11 | r | 16 |  | ics1890_mii | unknown | established | ICS1890 revision G datasheet, QuickPoll detailed status register (register 17), PDF p. 30 (printed p. 30) |
| `tenbaset_operations` | 0x12 | rw | 16 |  | ics1890_mii | unknown | established | ICS1890 revision G datasheet, 10Base-T operations register (register 18), PDF p. 32 (printed p. 32) |
| `extended_control2` | 0x13 | rw | 16 |  | ics1890_mii | unknown | established | ICS1890 revision G datasheet, extended control register 2 (register 19), PDF p. 34 (printed p. 34) |
| `reserved_ics` | 0x14 | rw | 16 | 12 | ics1890_mii | unknown | established | ICS1890 revision G datasheet, management register set list (registers 20-31, reserved by ICS), PDF p. 17 (printed p. 17) |

### Register `control`

Basic control, register 0. Reset values are 0x3000 with the PHY address non-zero and 0x3400 with the PHY address zero: bit 10 (isolate) defaults to 1 only at address 0, so the register's reset is left unknown here. Bits 6:0 are reserved, always read zero. Linux names it MII_BMCR and the bits BMCR_*. In the QEMU model the reset bit is handled as a command, and bit 9 self-clears.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `reset` | established |  | ICS1890 revision G datasheet, PDF p. 19 (printed p. 19) | Reset, RW/SC: 1 resets the part and every status and control register to its default. The bit stays set, and writes to this register are refused, until the reset completes within 500 ms and the bit clears itself. |
| 14 | `loopback` | established |  | ICS1890 revision G datasheet, PDF p. 19 (printed p. 19) | Loop back: 1 tristates the transmit and receive circuits and returns the MII transmit data path to the receive path within 512 bit times of TXEN to RXDV. Collision detection is off unless collision test is set. Default 0. |
| 13 | `data_rate` | established |  | ICS1890 revision G datasheet, PDF p. 19 (printed p. 19) | Data rate: 1 selects 100 Mb/s, 0 selects 10 Mb/s. Meaningless while auto-negotiation is enabled or in hardware-priority mode (pins set the speed). Default 1. |
| 12 | `autoneg_enable` | established |  | ICS1890 revision G datasheet, PDF p. 19 (printed p. 19) | Auto-negotiation enable: 1 enables auto-negotiation and ignores data rate and duplex; 0 takes them from bits 13 and 8, or from the DPXSEL and 10/100SEL pins in hardware-priority mode, where the ANSEL pin controls auto-negotiation instead. Default 1. |
| 11 | `power_down` | established |  | ICS1890 revision G datasheet, PDF p. 19 (printed p. 19) | Power-down: 1 isolates the transmit output and the MII, except the management interface, and enters a low-power mode. Clearing it powers the logic up and resets all error conditions. Default 0. |
| 10 | `isolate` | established |  | ICS1890 revision G datasheet, PDF p. 19 (printed p. 19) | Isolate: 1 isolates the data paths from the MII (TXCLK, RXCLK, RXDV, RXER, RXD0 to 3, COL and CRS high impedance; TXD0 to 3, TXEN and TXER ignored); the management interface is unaffected. Default 0 when the PHY address is above 0 and 1 at address 0. |
| 9 | `restart_autoneg` | established |  | ICS1890 revision G datasheet, PDF p. 19 (printed p. 19) | Restart auto-negotiation: 1 restarts it. The bit clears when the restart starts (datasheet text, p. 20; the table lists it only as RW). No effect if auto-negotiation is disabled. Default 0. |
| 8 | `duplex_mode` | established |  | ICS1890 revision G datasheet, PDF p. 19 (printed p. 19) | Duplex mode: 1 full duplex, 0 half duplex. Meaningless while auto-negotiation is enabled, in hardware-priority mode, or in loopback. Default 0. |
| 7 | `collision_test` | established |  | ICS1890 revision G datasheet, PDF p. 19 (printed p. 19) | Collision test: 1 asserts the collision signal within 512 bit times of TXEN and releases it within 4 bit times of TXEN falling, to test the collision circuit in loopback. Default 0. |
| 6:0 | `reserved` | established |  | ICS1890 revision G datasheet, PDF p. 19 (printed p. 19) | Reserved for future IEEE standards: always 0 (RO); writes have no effect. |

### Register `status`

Basic status, register 1, a 16-bit read-only register. Bits 14:7 are CW: they read back as the datasheet's defaults but a write after the command override bit can change them (the datasheet says bits 10:7 should be set only as IEEE 802.3 allows). Latching: bit 4 and bit 1 are latch-high and a read clears them; bit 2 is latch-low and stays 0 through the next read after a link failure. Linux names it MII_BMSR and the bits BMSR_*; its BMSR_ESTATEN, BMSR_100HALF2 and BMSR_100FULL2 names fall on the reserved bits 8, 9 and 10 here.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `t4_capable` | established |  | ICS1890 revision G datasheet, PDF p. 21 (printed p. 21) | 100Base-T4: permanently 0, not supported (RO). |
| 14 | `tx_full_duplex` | established |  | ICS1890 revision G datasheet, PDF p. 21 (printed p. 21) | 100Base-TX full duplex capable (CW). Default 1. |
| 13 | `tx_half_duplex` | established |  | ICS1890 revision G datasheet, PDF p. 21 (printed p. 21) | 100Base-TX half duplex capable (CW). Default 1. |
| 12 | `t_full_duplex` | established |  | ICS1890 revision G datasheet, PDF p. 21 (printed p. 21) | 10Base-T full duplex capable (CW). Default 1. |
| 11 | `t_half_duplex` | established |  | ICS1890 revision G datasheet, PDF p. 21 (printed p. 21) | 10Base-T half duplex capable (CW). Default 1. |
| 10:7 | `reserved_ieee` | established |  | ICS1890 revision G datasheet, PDF p. 21 (printed p. 21) | Reserved by IEEE (CW): read 0; may be set with command override, only as IEEE 802.3 allows. |
| 6 | `mf_preamble_suppression` | established |  | ICS1890 revision G datasheet, PDF p. 21 (printed p. 21) | Management-frame preamble suppression: permanently 0; frames must carry a preamble (RO). |
| 5 | `autoneg_complete` | established |  | ICS1890 revision G datasheet, PDF p. 21 (printed p. 21) | Auto-negotiation complete (RO): 1 once negotiation finished and registers 4, 5 and 6 are valid. |
| 4 | `remote_fault` | established |  | ICS1890 revision G datasheet, PDF p. 21 (printed p. 21) | Remote fault (RO, latch-high): a remote fault was detected by auto-negotiation; stays set until the fault goes away and the register is read, or reset. |
| 3 | `autoneg_ability` | established |  | ICS1890 revision G datasheet, PDF p. 21 (printed p. 21) | Auto-negotiation ability (RO): defaults to 1, able to negotiate. |
| 2 | `link_status` | established |  | ICS1890 revision G datasheet, PDF p. 21 (printed p. 21) | Link status (RO, latch-low): 1 when the link monitor has a valid link. A failure clears it and it stays 0 through the next read of the register. |
| 1 | `jabber_detect` | established |  | ICS1890 revision G datasheet, PDF p. 21 (printed p. 21) | Jabber detect (RO, latch-high): jabber seen; set until the register is read. |
| 0 | `extended_capability` | established |  | ICS1890 revision G datasheet, PDF p. 21 (printed p. 21) | Extended capability (RO): permanently 1, the part has an extended register set. |

### Register `physid1`

PHY identifier, first word: the low 16 bits of the 24-bit OUI. All bits are CW: they read as the Integrated Circuit Systems OUI at reset and a write takes effect only after the command override bit of register 16 is set, so each write needs that bit set first. Linux names it MII_PHYSID1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `oui_bits_3_18` | established |  | ICS1890 revision G datasheet, PDF p. 23 (printed p. 23) | OUI bits 3 to 18, in the order the datasheet's bit map gives them. The datasheet shows the full OUI as octets 00 A0 BE. |

### Register `physid2`

PHY identifier, second word: OUI bits 19 to 24, the model number and the revision number. Reset value is the ICS1890 identity. All bits are CW, as for register 2. Linux names it MII_PHYSID2; its meth driver names the whole 22-bit identifier 0x0015F42 for the ICS1890 and 0x0015F41 for the ICS1889.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:10 | `oui_bits_19_24` | established |  | ICS1890 revision G datasheet, PDF p. 24 (printed p. 24) | OUI bits 19 to 24. Bit 19 of the OUI is bit 15 of the register. |
| 9:4 | `model_number` | established | model_number (ics1889=1, ics1890=2) | ICS1890 revision G datasheet, PDF p. 24 (printed p. 24) | Manufacturer's model number. Value 2 is the ICS1890 and value 1 is the ICS1889, a different part. |
| 3:0 | `revision_number` | established | revision_number (ics_internal_release=0, first_alpha_customer_samples=1, first_general_release=2, ics1890_j_release_and_above=3) | ICS1890 revision G datasheet, PDF p. 24 (printed p. 24) | Revision number, incremented on each significant silicon revision. |

### Register `autoneg_advertisement`

Auto-negotiation advertisement, register 4: the abilities this end offers its link partner. Bit 15, bit 14 and bit 9 are RO and read 0 (next page not supported, 100Base-T4 not supported); bits 12:10 are reserved CW; bits 4:0 are CW. Linux names it MII_ADVERTISE and bits ADVERTISE_*; the reset 0x01e1 is the four 10/100 abilities plus the 802.3 selector (the model advertises the same).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `next_page` | established |  | ICS1890 revision G datasheet, PDF p. 25 (printed p. 25) | Next page: permanently 0, not capable of sending next pages (RO). |
| 14 | `reserved_ieee_14` | established |  | ICS1890 revision G datasheet, PDF p. 25 (printed p. 25) | Reserved by IEEE: always 0 (RO). |
| 13 | `remote_fault` | established |  | ICS1890 revision G datasheet, PDF p. 25 (printed p. 25) | Fault indication to the link partner: management sets it to send the remote fault bit in the transmitted base link code word (RW). Default 0. Register 19 bit 4 can force the same bit at power-up. |
| 12:10 | `taf_reserved` | established |  | ICS1890 revision G datasheet, PDF p. 25 (printed p. 25) | Technology ability field bits A7 to A5, reserved by IEEE (CW); keep 0. |
| 9 | `taf_100base_t4` | established |  | ICS1890 revision G datasheet, PDF p. 25 (printed p. 25) | Technology ability A4, 100Base-T4: permanently 0, not supported (RO). |
| 8 | `taf_100base_tx_fd` | established |  | ICS1890 revision G datasheet, PDF p. 25 (printed p. 25) | Technology ability A3, 100Base-TX full duplex (RW). Default 1. |
| 7 | `taf_100base_tx_hd` | established |  | ICS1890 revision G datasheet, PDF p. 25 (printed p. 25) | Technology ability A2, 100Base-TX half duplex (RW). Default 1. |
| 6 | `taf_10base_t_fd` | established |  | ICS1890 revision G datasheet, PDF p. 25 (printed p. 25) | Technology ability A1, 10Base-T full duplex (RW). Default 1. |
| 5 | `taf_10base_t_hd` | established |  | ICS1890 revision G datasheet, PDF p. 25 (printed p. 25) | Technology ability A0, 10Base-T half duplex (RW). Default 1. |
| 4:0 | `selector` | established | selector (ieee_802_3=1, ieee_802_9=2) | ICS1890 revision G datasheet, PDF p. 25 (printed p. 25) | Selector field (CW): default IEEE 802.3 (00001). Change it only as IEEE allows. |

### Register `autoneg_link_partner`

Auto-negotiation link partner ability, register 5: what the partner advertised. Read only; valid only once the Status register's auto-negotiation complete bit (or its QuickPoll copy) is set. Linux names it MII_LPA and the bits LPA_*.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `next_page` | established |  | ICS1890 revision G datasheet, PDF p. 27 (printed p. 27) | Next page: 1 when the partner supports next-page exchange. The part does not act on it. |
| 14 | `reserved_ieee_14` | established |  | ICS1890 revision G datasheet, PDF p. 27 (printed p. 27) | Reserved by IEEE: always 0. |
| 13 | `remote_fault` | established |  | ICS1890 revision G datasheet, PDF p. 27 (printed p. 27) | Remote fault: set when the partner reported a fault in its link code word. |
| 12:10 | `taf_reserved` | established |  | ICS1890 revision G datasheet, PDF p. 27 (printed p. 27) | Technology ability field bits A7 to A5, reserved by IEEE. |
| 9 | `taf_100base_t4` | established |  | ICS1890 revision G datasheet, PDF p. 27 (printed p. 27) | Partner supports 100Base-T4. |
| 8 | `taf_100base_tx_fd` | established |  | ICS1890 revision G datasheet, PDF p. 27 (printed p. 27) | Partner supports 100Base-TX full duplex. |
| 7 | `taf_100base_tx_hd` | established |  | ICS1890 revision G datasheet, PDF p. 27 (printed p. 27) | Partner supports 100Base-TX half duplex. |
| 6 | `taf_10base_t_fd` | established |  | ICS1890 revision G datasheet, PDF p. 27 (printed p. 27) | Partner supports 10Base-T full duplex. |
| 5 | `taf_10base_t_hd` | established |  | ICS1890 revision G datasheet, PDF p. 27 (printed p. 27) | Partner supports 10Base-T half duplex. |
| 4:0 | `selector` | established | selector (ieee_802_3=1, ieee_802_9=2) | ICS1890 revision G datasheet, PDF p. 27 (printed p. 27) | Selector field the partner signalled: 00001 for an IEEE 802.3 partner, 00010 for an 802.9 partner, other codes undefined. |

### Register `autoneg_expansion`

Auto-negotiation expansion, register 6, a read-only register. Bits 15:5 are reserved and CW (always 0): the table's CW class puts them outside the masks, although the prose calls the contents permanently zero. Bits 4 and 1 are latch-high. Linux names it MII_EXPANSION and the bits EXPANSION_*: its EXPANSION_MFAULTS is bit 4 and EXPANSION_NPCAPABLE is bit 3 here.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:5 | `reserved` | established |  | ICS1890 revision G datasheet, PDF p. 28 (printed p. 28) | Reserved by IEEE (CW): always 0. |
| 4 | `parallel_detection_fault` | established |  | ICS1890 revision G datasheet, PDF p. 28 (printed p. 28) | Parallel detection fault (RO, latch-high): more than one allowed technology detected a valid link. |
| 3 | `link_partner_next_page_able` | established |  | ICS1890 revision G datasheet, PDF p. 28 (printed p. 28) | Link partner next-page able (RO). |
| 2 | `next_page_able` | established |  | ICS1890 revision G datasheet, PDF p. 28 (printed p. 28) | Next page able (RO): permanently 0, the part cannot use next pages. |
| 1 | `page_received` | established |  | ICS1890 revision G datasheet, PDF p. 28 (printed p. 28) | Page received (RO, latch-high): three identical consecutive link code words arrived from the partner. |
| 0 | `link_partner_autoneg_able` | established |  | ICS1890 revision G datasheet, PDF p. 28 (printed p. 28) | Link partner auto-negotiation able (RO). |

### Register `reserved_ieee`

Registers 7 to 15, listed 'Reserved by IEEE' in the datasheet's register set. The datasheet defines no bits and does not say how a read or a write to them behaves beyond 'if a non-existent register is specified, the ICS1890 ignores the command'. Whether they count as existing is unknown; the QEMU model reads them as 0xffff.

Array of 9 registers, stride 1.

### Register `extended_control`

Extended control, register 16. Pre-programs the part; at power-up and reset the register loads the table's defaults, but the reserved bits have none and the PHY address bits follow the LED pins, so the register's reset is left unknown. Bit 15 (command override) is RW/SC: the next write to any register consumes it. Bits 14:11, 4 and 1 are RW/0 reserved bits: write zero, read unspecified. NetBSD's ICS PHY register header names the register MII_ICSPHY_ECR; its ECR_OVR 0x8000 is labelled 'disable command reg overwrites', the opposite of the datasheet's meaning for bit 15.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `command_override` | established |  | ICS1890 revision G datasheet, PDF p. 29 (printed p. 29) | Command override, RW/SC. Set to one, it lets the next write to any command-writeable bit in any register take effect. Any later write to any register clears it, so each command-writeable write needs the bit set again. Default 0. |
| 14:11 | `reserved_for_ics_14_11` | established |  | ICS1890 revision G datasheet, PDF p. 29 (printed p. 29) | Reserved for ICS use, RW/0: write zero; writing one may stop the part operating correctly. Read value unspecified, no default. |
| 10:6 | `phy_address` | established |  | ICS1890 revision G datasheet, PDF p. 29 (printed p. 29) | Read only: the five-bit MII address of the part (0 to 31). The LED pin connections set it. A write is ignored. The pin names P4RD, P3TD, P2LI, P1CL and P0AC are the default column for bits 10 to 6. |
| 5 | `scrambler_test_mode` | established |  | ICS1890 revision G datasheet, PDF p. 29 (printed p. 29) | Stream cipher scrambler test mode (RW): 1 makes the scrambler resynchronize after 252 bits of non-idle data instead of its normal time. Default 0. |
| 4 | `reserved_for_ics_4` | established |  | ICS1890 revision G datasheet, PDF p. 29 (printed p. 29) | Reserved for ICS use, RW/0. Read value unspecified: the datasheet says it may be zero or one. Write zero; writing one may stop the part operating correctly. |
| 3 | `nrz1_encoding` | established |  | ICS1890 revision G datasheet, PDF p. 29 (printed p. 29) | NRZ/NRZ1 encoding (RW): 1 selects normal NRZ1 encoding for 100Base-TX; 0 selects NRZ, useful for system debug. Default 1. |
| 2 | `invalid_error_code_test` | established |  | ICS1890 revision G datasheet, PDF p. 29 (printed p. 29) | Invalid error code test (RW): 1 lets the 4B5B encoder send non-data symbols when TXER is asserted. Default 0. |
| 1 | `reserved_for_ics_1` | established |  | ICS1890 revision G datasheet, PDF p. 29 (printed p. 29) | Reserved for ICS use, RW/0: write zero. Read value unspecified, no default. |
| 0 | `stream_cipher_disable` | established |  | ICS1890 revision G datasheet, PDF p. 29 (printed p. 29) | Stream cipher disable (RW): 1 disables the stream cipher encoder and decoder, so idle and data go out unscrambled, for debug. Default 0. |

### Register `quickpoll`

QuickPoll detailed status, register 17: a read-only register that copies several status bits from elsewhere so a poller needs only this one. Bits 15 and 14 default from the pins and bit 3 has no default, so the reset is left unknown. Latching: bits 10:5, 2 and 1 are latch-high and a read clears them; bit 0 is latch-low; bits 13:11 are both and track the highest progress reached until read. The cor mask covers the latch-high bits, which page 18 says show the current state only on a second read; the text says outright that a read clears bits 10:6. The progress monitor returns to the state machine's current value instead of zero, so it is not in the mask. NetBSD's ICS PHY register header names it MII_ICSPHY_QPR and the bits QPR_*.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `data_rate` | established |  | ICS1890 revision G datasheet, PDF p. 30 (printed p. 30) | Data rate (RO): 1 means 100 Mb/s was negotiated, 0 means 10 Mb/s. Depends on HW/SW, 10/100SEL, ANSEL and register 0 bits 13 and 12, and Status bit 5. Shows the setting of an active link. |
| 14 | `duplex` | established |  | ICS1890 revision G datasheet, PDF p. 30 (printed p. 30) | Duplex (RO): 1 full duplex negotiated, 0 half. Depends on HW/SW, DPXSEL, ANSEL and register 0 bits 12 and 8, and Status bit 5. |
| 13:11 | `an_progress` | established | an_progress (idle=0, parallel_detected=1, parallel_detection_failure=2, ability_matched=3, acknowledge_match_failure=4, acknowledge_matched=5, consistency_match_failure=6, consistency_matched_or_complete=7) | ICS1890 revision G datasheet, PDF p. 30 (printed p. 30) | Auto-negotiation progress monitor (RO, latch-low and latch-high): see the encoding on datasheet p. 9. Default 0. |
| 10 | `receive_signal_error` | established |  | ICS1890 revision G datasheet, PDF p. 30 (printed p. 30) | Receive signal error (RO, latch-high): the receive channel was at some point unable to detect its signal; stays set until register 17 is read. |
| 9 | `pll_lock_error` | established |  | ICS1890 revision G datasheet, PDF p. 30 (printed p. 30) | PLL lock error (RO, latch-high): the read channel PLL failed to lock; cleared by reading. |
| 8 | `false_carrier_detect` | established |  | ICS1890 revision G datasheet, PDF p. 30 (printed p. 30) | False carrier detect (RO, latch-high): a false carrier was seen since the bit was last reset; cleared by reading. |
| 7 | `invalid_symbol` | established |  | ICS1890 revision G datasheet, PDF p. 30 (printed p. 30) | Invalid symbol (RO, latch-high): an invalid symbol was seen in a received frame; cleared by reading. |
| 6 | `halt_symbol` | established |  | ICS1890 revision G datasheet, PDF p. 30 (printed p. 30) | Halt symbol (RO, latch-high): a halt symbol was seen in a frame; cleared by reading. |
| 5 | `premature_end` | established |  | ICS1890 revision G datasheet, PDF p. 30 (printed p. 30) | Premature end (RO, latch-high): two idle symbols arrived during a receive stream and the part returned to idle; cleared by reading. |
| 4 | `autoneg_complete` | established |  | ICS1890 revision G datasheet, PDF p. 30 (printed p. 30) | Auto-negotiation complete (RO): copy of Status bit 5; 0 also when negotiation is disabled in register 0 bit 12. |
| 3 | `signal_detect` | established |  | ICS1890 revision G datasheet, PDF p. 30 (printed p. 30) | 100Base-TX signal detect (RO): 0 means signal detect active, 1 means inactive (no 100Base-TX signalling on the receive pins). No default. |
| 2 | `jabber_detect` | established |  | ICS1890 revision G datasheet, PDF p. 30 (printed p. 30) | Jabber detect (RO, latch-high): a 10Base-T jabber condition occurred and the transmit pair was isolated. |
| 1 | `remote_fault` | established |  | ICS1890 revision G datasheet, PDF p. 30 (printed p. 30) | Remote fault (RO, latch-high): copy of Status bit 4. |
| 0 | `link_status` | established |  | ICS1890 revision G datasheet, PDF p. 30 (printed p. 30) | Link status (RO, latch-low): copy of Status bit 2. |

### Register `tenbaset_operations`

10Base-T operations, register 18: the extra status and control bits for 10Base-T. Reserved bits 15, 13:6 are RW/0 (write zero, read unspecified) and bit 4 is RW/1: it must be written as one and its read value is undefined. Bits 13:6 and 4 have no default, so the reset is left unknown. NetBSD's ICS PHY register header names it MII_ICSPHY_TTR; its TTR_RJABBER (bit 15) and TTR_LOOP (bit 4) names disagree with the datasheet's reserved bits.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `reserved_for_ics_15` | established |  | ICS1890 revision G datasheet, PDF p. 32 (printed p. 32) | Reserved for ICS use, RW/0: must be written as 0. Default 0. |
| 14 | `polarity_reversed` | established |  | ICS1890 revision G datasheet, PDF p. 32 (printed p. 32) | Polarity reversed (RO, latch-high): 1 when the receive data pair polarity is reversed, 0 when correct. Default 0. |
| 13:6 | `reserved_for_ics_13_6` | established |  | ICS1890 revision G datasheet, PDF p. 32 (printed p. 32) | Reserved for ICS use, RW/0: write zero. Read value unspecified, no default. |
| 5 | `jabber_inhibit` | established |  | ICS1890 revision G datasheet, PDF p. 32 (printed p. 32) | Jabber inhibit (RW): 1 turns off the transmit jabber check. Default 0. |
| 4 | `reserved_for_ics_4` | established |  | ICS1890 revision G datasheet, PDF p. 32 (printed p. 32) | Reserved for ICS use, RW/1: must be written as 1. Read value undefined; default 1. |
| 3 | `auto_polarity_inhibit` | established |  | ICS1890 revision G datasheet, PDF p. 32 (printed p. 32) | Auto polarity inhibit (RW): 1 disables correction of reversed receive wires. Default 0. |
| 2 | `sqe_test_inhibit` | established |  | ICS1890 revision G datasheet, PDF p. 32 (printed p. 32) | SQE test inhibit (RW): 1 disables the 10Base-T SQE test. Automatically inhibited in full duplex and repeater modes. Default 0. |
| 1 | `link_loss_inhibit` | established |  | ICS1890 revision G datasheet, PDF p. 32 (printed p. 32) | Link loss inhibit (RW): 1 forces the 10Base-T link integrity state machine into link pass whatever the line. Default 0. |
| 0 | `squelch_inhibit` | established |  | ICS1890 revision G datasheet, PDF p. 32 (printed p. 32) | Squelch inhibit (RW): 1 disables the receive squelch. Default 0. |

### Register `extended_control2`

Extended control 2, register 19. Bits 15 and 14 mirror pins (NOD/REP and HW/SW) and bits 12:11, 9:5, 3:1 are RW/0 reserved bits, so the reset is left unknown. The datasheet's table calls bit 10 RW/0 though its text describes it as a status bit reflecting the transmitted remote fault bit; the text makes it a status bit, so the ro mask carries it (inferred from the text on printed p. 35; the table's RW/0 class on p. 34 would have left it writable with zero). NetBSD's ICS PHY register header names the register MII_ICSPHY_ECR2; its ECR2_10AUTOPWRDN (bit 1) and ECR2_FORCERF (bit 10) disagree with the datasheet, but the header's own chip matrix marks bit 1 for the ICS1892 only and labels the 0x0400 row, for the ICS1890, 'Xmitted Remote Fault status'.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `node_repeater_mode` | established |  | ICS1890 revision G datasheet, PDF p. 34 (printed p. 34) | Node/repeater mode (RO): mirrors the NOD/REP pin. 0 node mode: SQE test on, carrier sense on transmit or receive. 1 repeater: SQE test off, carrier sense on receive only. |
| 14 | `hw_sw_priority` | established |  | ICS1890 revision G datasheet, PDF p. 34 (printed p. 34) | Hardware/software priority (RO): mirrors the HW/SW pin. 0 hardware pins take priority; 1 software bits do, and the 10/100SEL, DPXSEL and ANSEL pins become outputs reporting the link. |
| 13 | `link_partner_remote_fault_capable` | established |  | ICS1890 revision G datasheet, PDF p. 34 (printed p. 34) | Link partner supports remote fault (RO): 1 when the part saw the partner send a base page with the remote fault bit set; 0 does not prove the partner lacks it. Default 0. |
| 12:11 | `reserved_for_ics_12_11` | established |  | ICS1890 revision G datasheet, PDF p. 35 (printed p. 35) | Reserved for ICS use, RW/0: write zero. Read value unspecified, no default. |
| 10 | `transmitted_remote_fault` | established |  | ICS1890 revision G datasheet, PDF p. 35 (printed p. 35) | Transmitted remote fault status: reflects the remote fault bit of the transmitted link code word; set when register 4 bit 13 is set, or when bit 4 of this register is set and the partner is not transmitting. Table access RW/0, no default. |
| 9:5 | `reserved_for_ics_9_5` | established |  | ICS1890 revision G datasheet, PDF p. 35 (printed p. 35) | Reserved for ICS use, RW/0: write zero. Read value unspecified, no default. |
| 4 | `autoneg_powerup_remote_fault` | established |  | ICS1890 revision G datasheet, PDF p. 35 (printed p. 35) | Power-up remote fault (RW): 1 sets the RF bit in the outgoing link code word until receive activity is detected. Default 0. |
| 3:1 | `reserved_for_ics_3_1` | established |  | ICS1890 revision G datasheet, PDF p. 35 (printed p. 35) | Reserved for ICS use, RW/0: write zero. Read value unspecified; defaults 0 for bits 3 and 1, none for bit 2. |
| 0 | `auto_100base_tx_powerdown` | established |  | ICS1890 revision G datasheet, PDF p. 35 (printed p. 35) | Automatic 100Base-TX power-down (RW): 1 powers the 100Base-TX transceiver down automatically when 10Base-T is selected; 0 never does so by itself (it still powers down when the whole device is isolated). Default 1. |

### Register `reserved_ics`

Registers 20 to 31, listed 'Reserved by ICS' in the datasheet's register set. No bits are defined and the datasheet does not say how a read or a write behaves. Whether they count as existing is unknown; the QEMU model reads them as 0xffff.

Array of 12 registers, stride 1.

## Enums

### Enum `an_progress`

Auto-negotiation progress monitor, register 17 bits 13:11 combined with the complete bit 4 (datasheet p. 9). The status value only rises until negotiation completes or management reads the register, then returns to the arbitration state machine's current state.

| Label | Value | Grade | Source |
|---|---|---|---|
| `idle` | 0 | established | ICS1890 revision G datasheet |
| `parallel_detected` | 1 | established | ICS1890 revision G datasheet |
| `parallel_detection_failure` | 2 | established | ICS1890 revision G datasheet |
| `ability_matched` | 3 | established | ICS1890 revision G datasheet |
| `acknowledge_match_failure` | 4 | established | ICS1890 revision G datasheet |
| `acknowledge_matched` | 5 | established | ICS1890 revision G datasheet |
| `consistency_match_failure` | 6 | established | ICS1890 revision G datasheet |
| `consistency_matched_or_complete` | 7 | established | ICS1890 revision G datasheet |

### Enum `model_number`

Manufacturer model number, register 3 bits 9:4 (datasheet p. 24).

| Label | Value | Grade | Source |
|---|---|---|---|
| `ics1889` | 1 | established | ICS1890 revision G datasheet |
| `ics1890` | 2 | established | ICS1890 revision G datasheet |

### Enum `revision_number`

Revision number, register 3 bits 3:0 (datasheet p. 24).

| Label | Value | Grade | Source |
|---|---|---|---|
| `ics_internal_release` | 0 | established | ICS1890 revision G datasheet |
| `first_alpha_customer_samples` | 1 | established | ICS1890 revision G datasheet |
| `first_general_release` | 2 | established | ICS1890 revision G datasheet |
| `ics1890_j_release_and_above` | 3 | established | ICS1890 revision G datasheet |

### Enum `selector`

Selector field, registers 4 and 5 bits 4:0 (datasheet pp. 25, 27). The advertisement default is IEEE 802.3; the link partner decode lists 802.3 and 802.9 and calls every other code undefined.

| Label | Value | Grade | Source |
|---|---|---|---|
| `ieee_802_3` | 1 | established | ICS1890 revision G datasheet |
| `ieee_802_9` | 2 | established | ICS1890 revision G datasheet |
