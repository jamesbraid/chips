<!-- generated from devices/mace_isa/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 f30d66dae8a24b355f58fa47e236e9f91b493a2b5fdf408fe57986d546718727 -->

# O2 MACE ISA control block: ring base, miscellaneous control, interrupt status and mask, DP-RAM and parallel DMA

MACE ISA control block (peripheral controller sub-block 001): the ring base with the external reset, the miscellaneous control, the interrupt status and mask, the DP-RAM and the parallel port DMA channel. Offsets are from the block base (constant BASE). The serial port DMA pages of the same block are in mace_serial_dma.

Unit `mace_isa`, macro prefix `MACE_ISA`.
Default source: published MACE 2.0 I/O ASIC specification (printed pages 121 to 135, 147, 167, 170, 179 and 181), public Linux O2 interrupt code, and OpenBSD and NetBSD O2 MACE drivers.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `ringbase` | 0x0 | rw | 64 |  |  | 0x1 (MACE 2.0 I/O ASIC specification, Table 53) | established | census: 9 sites, 6 routines |
| `misc` | 0x8 | rw | 64 |  |  | 0x20 (MACE 2.0 I/O ASIC specification, Table 54 (flash-ROM and NIC control register, green LED disable reset to 1)) | established | census: 30 sites, 14 routines |
| `int_status` | 0x10 | rw | 64 |  |  | unknown | established | census: 9 sites, 7 routines |
| `int_mask` | 0x18 | rw | 64 |  |  | unknown | established | census: 24 sites, 12 routines |
| `dp_ram` | 0x2000 | rw | 64 | 1024 |  | unknown | established | published MACE 2.0 I/O ASIC specification (printed pages 121 to 135, 147, 167, 170, 179 and 181), public Linux O2 interrupt code, and OpenBSD and NetBSD O2 MACE drivers |
| `par_context_a` | 0x4000 | rw | 64 |  |  | unknown | established | published MACE 2.0 I/O ASIC specification (printed pages 121 to 135, 147, 167, 170, 179 and 181), public Linux O2 interrupt code, and OpenBSD and NetBSD O2 MACE drivers |
| `par_context_b` | 0x4008 | rw | 64 |  |  | unknown | established | published MACE 2.0 I/O ASIC specification (printed pages 121 to 135, 147, 167, 170, 179 and 181), public Linux O2 interrupt code, and OpenBSD and NetBSD O2 MACE drivers |
| `par_cntl_stat` | 0x4010 | rw | 64 |  |  | 0x4 (MACE 2.0 I/O ASIC specification, Table 66) | established | census: 23 sites, 6 routines |
| `par_diagnostic` | 0x4018 | r | 64 |  |  | 0x0 (MACE 2.0 I/O ASIC specification, Table 67) | established | census: 5 sites, 2 routines |

### Register `ringbase`

Bit 0 asserts the external serial and parallel controller reset; it resets to one and writing zero releases it (established, printed page 123). That reset drives the RstISA pin in the ISA pin group, not a PCI pin (established, printed page 185). Bits 31:15 hold the 32 KiB-aligned base of the peripheral DMA rings (established, printed page 123). Bits 14:1 are reserved, read-only and read as zeros, and the base field resets to zero (established, printed page 123, table 53). The shipped IRIX PS/2 attach routine nonetheless tests bit 4 as a revision flag: questions/mace-register-conflicts.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:15 | `dma_ring_base` | established |  | census: 9 sites, 6 routines |  |
| 0 | `ext_reset` | established |  | census: 9 sites, 6 routines |  |

### Register `misc`

Flash-ROM, Number-In-a-Can line, LED, DP-RAM and test control. Bits 8:0 are defined and the rest read zero (established, printed page 122). Reset is 0x20: only the green LED disable bit is set (established, printed page 124). Like the other registers in the block it is 64-bit aligned and read or written by 64-bit programmed I/O. The specification does not say what a narrower access does (unknown, printed page 122).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8 | `sa20_enable` | established |  | census: 30 sites, 14 routines | 0 leaves SA20 as an address bit. 1 makes it the game port chip select. Resets to 0 (printed page 124). |
| 7 | `test_ust_timer` | established |  | census: 30 sites, 14 routines | 1 selects the timer test mode. Resets to 0 (printed page 124). |
| 6 | `dp_ram_enable` | established |  | census: 30 sites, 14 routines | 1 enables PIO writes to the DP-RAM. Resets to 0 (printed page 124). |
| 5 | `led_green` | established |  | census: 30 sites, 14 routines | Active low: 0 lights the green LED colour, 1 turns it off. Resets to 1 (printed page 124). The NetBSD header comment says 1 lights it: questions/mace-register-conflicts.md. |
| 4 | `led_red` | established |  | census: 30 sites, 14 routines | Active low: 0 lights the red LED colour, 1 turns it off. Resets to 0 (printed page 124). The NetBSD header comment says 1 lights it: questions/mace-register-conflicts.md. |
| 3 | `nic_data` | established |  | census: 30 sites, 14 routines | Read-only. The current level of the Number-In-a-Can line: 0 is low, 1 is high. The reset column prints 0 (printed page 124). |
| 2 | `nic_deassert` | established |  | census: 30 sites, 14 routines | Drives the Number-In-a-Can line. 0 holds the bidirectional line low. 1 is no operation, so this bit does not hold the line. Resets to 0 (printed page 124). |
| 1 | `pwd_clear` | established |  | census: 30 sites, 14 routines | Read-only. 1 means the external password clear is enabled (printed page 124). |
| 0 | `flash_we` | established |  | census: 30 sites, 14 routines | 1 enables writes to the external Flash-ROM. 0 sends writes into a bit bucket (printed page 124). |

### Register `int_status`

Level sources summed into CRIME interrupt groups. Bits 16, 22 and 28 are read/write for external parallel and serial-DMA edge requests; the other listed sources are read-only (established, printed page 125). Timer compares 0, 1 and 2 are bits 13, 14 and 15, the RTC is bit 8, serial device A is bit 20 and serial device B is bit 26 (established, printed page 125). Status bits 0 to 7 OR into CRIME bit 6, bits 8 to 15 into CRIME bit 5 and bits 16 to 31 into CRIME bit 4. A group signals CRIME whenever its level changes (established, printed page 179).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `serial_b_rx_overrun` | established |  | census: 9 sites, 7 routines | Read-only. A UART overrun was indicated during receive DMA; the channel has stopped (printed page 125). |
| 30 | `serial_b_rx_threshold` | established |  | census: 9 sites, 7 routines | Read-only. The port 2 receive ring meets its interrupt threshold (printed page 125). |
| 29 | `serial_b_tx_error` | established |  | census: 9 sites, 7 routines | Read-only. A memory error stopped the port 2 transmit DMA; the channel is fatally stopped (printed page 125). |
| 28 | `serial_b_tx_pair` | established |  | census: 9 sites, 7 routines | Read/write. A port 2 transmit pair with its interrupt bit set has been processed (printed page 125). The write behaviour is not given; see devices/mace_serial_dma/mace-serial-dma.md. |
| 27 | `serial_b_tx_threshold` | established |  | census: 9 sites, 7 routines | Read-only. The port 2 transmit ring meets its interrupt threshold (printed page 125). |
| 26 | `serial_b` | established |  | census: 9 sites, 7 routines | Read-only. The port 2 16550 core is requesting an interrupt (printed page 125). Follows the UART, so it clears when the UART cause is cleared (inferred). Part of the group that reaches CRIME bit 4; see devices/mace/README.md. |
| 25 | `serial_a_rx_overrun` | established |  | census: 9 sites, 7 routines | Read-only. A UART overrun was indicated during receive DMA; the channel has stopped (printed page 125). |
| 24 | `serial_a_rx_threshold` | established |  | census: 9 sites, 7 routines | Read-only. The port 1 receive ring meets its interrupt threshold (printed page 125). |
| 23 | `serial_a_tx_error` | established |  | census: 9 sites, 7 routines | Read-only. A memory error stopped the port 1 transmit DMA; the channel is fatally stopped (printed page 125). |
| 22 | `serial_a_tx_pair` | established |  | census: 9 sites, 7 routines | Read/write. A transmit pair with its interrupt bit set has been processed (printed page 125). The write behaviour is not given; see devices/mace_serial_dma/mace-serial-dma.md. |
| 21 | `serial_a_tx_threshold` | established |  | census: 9 sites, 7 routines | Read-only. The port 1 transmit ring meets its interrupt threshold (printed page 125). |
| 20 | `serial_a` | established |  | census: 9 sites, 7 routines | Read-only. The port 1 16550 core is requesting an interrupt (printed page 125). Follows the UART, so it clears when the UART cause is cleared (inferred). Part of the group that reaches CRIME bit 4; see devices/mace/README.md. |
| 19 | `parallel_dma_error` | established |  | census: 9 sites, 7 routines | Read-only. A memory error occurred during a parallel DMA transaction; DMA has stopped, fatal error (printed page 125). |
| 18 | `parallel_dma_b_done` | established |  | census: 9 sites, 7 routines; IRIX 6.5.30 IP32 ecplp.o sha256 10704560: plpintr 0xf80, plp_dmaxfr 0x1f24 to 0x1f4c, plp_reset_dmacntxts 0x2300; mace.o sha256 5c8a35ee: mace_intr 0x40c | Read-only. Parallel DMA context B has been completely processed and is requesting service (printed page 125). A write of context B or a channel reset takes it down; a status load or DMA disable probably does not (inferred, devices/ecplp/README.md). The IRIX driver never writes a one to it on purpose. |
| 17 | `parallel_dma_a_done` | established |  | census: 9 sites, 7 routines; IRIX 6.5.30 IP32 ecplp.o sha256 10704560: plpintr 0xf80, plp_dmaxfr 0x1f24 to 0x1f4c, plp_reset_dmacntxts 0x2300; mace.o sha256 5c8a35ee: mace_intr 0x40c | Read-only. Parallel DMA context A has been completely processed and is requesting service (printed page 125). A write of context A or a channel reset takes it down; a status load or DMA disable probably does not (inferred, devices/ecplp/README.md). The IRIX driver never writes a one to it on purpose. |
| 16 | `parallel_irq` | established |  | census: 9 sites, 7 routines | Read/write. The ECP1284 core in the external Super I/O chip has requested an interrupt, an edge-triggered pulse (printed page 125). |
| 15 | `timer_compare2` | established |  | census: 9 sites, 7 routines |  |
| 14 | `timer_compare1` | established |  | census: 9 sites, 7 routines |  |
| 13 | `timer_compare0` | established |  | census: 9 sites, 7 routines |  |
| 12 | `ps2_mouse_poll` | established |  | census: 9 sites, 7 routines | Read-only. Unmasked mouse poll flag, the non-interrupt version of the mouse request (established, printed page 125, slot 5). |
| 11 | `ps2_mouse_irq` | established |  | census: 9 sites, 7 routines | Read-only. Mouse port interrupt request (established, printed page 125, slot 5). |
| 10 | `ps2_kbd_poll` | established |  | census: 9 sites, 7 routines | Read-only. Unmasked keyboard poll flag, the non-interrupt version of the keyboard request (established, printed page 125, slot 5). |
| 9 | `ps2_kbd_irq` | established |  | census: 9 sites, 7 routines | Read-only. Keyboard port interrupt request (established, printed page 125, slot 5). See the PS/2 unit. |
| 8 | `rtc` | established |  | census: 9 sites, 7 routines |  |
| 7 | `audio_playback2_error` | established |  | census: 9 sites, 7 routines | Read-only. A memory error on the playback 2 DMA; the channel has stopped (printed page 125, slot 6). |
| 6 | `audio_playback2_threshold` | established |  | census: 9 sites, 7 routines | Read-only. The playback 2 ring meets its interrupt threshold (printed page 125, slot 6). |
| 5 | `audio_playback1_error` | established |  | census: 9 sites, 7 routines | Read-only. A memory error on the playback 1 DMA; the channel has stopped (printed page 125, slot 6). |
| 4 | `audio_playback1_threshold` | established |  | census: 9 sites, 7 routines | Read-only. The playback 1 ring meets its interrupt threshold (printed page 125, slot 6). |
| 3 | `audio_capture_overflow` | established |  | census: 9 sites, 7 routines | Read-only. Capture DMA FIFO overflow error (printed page 125, slot 6). |
| 2 | `audio_capture_threshold` | established |  | census: 9 sites, 7 routines | Read-only. The capture ring meets its interrupt threshold (printed page 125, slot 6). |
| 1 | `audio_volume` | established |  | census: 9 sites, 7 routines | Read-only. A volume push button edge is latched (printed page 125, slot 6). |
| 0 | `audio_codec_mask` | established |  | census: 9 sites, 7 routines | Read-only. The last codec response ANDed with the codec response mask is nonzero (printed page 125, slot 6). |

### Register `int_mask`

Gates delivery of the status bits. Page 147 has the timer condition cleared by writing its compare register and the mask handled separately, so a mask bit is read as not clearing the condition behind a status bit (inferred; the specification does not state it). Reset value not stated.

### Register `dp_ram`

DP-RAM, programmed I/O access. The specification's register map gives the range 0x312000 to 0x313ff8 (printed page 122, table 52), 1024 doublewords. Writes need the DP-RAM enable bit of misc (established for the range and the enable, printed page 124). What the memory holds after reset is not stated (unknown). No PROM or IRIX code that reads or writes it was found (inferred).

Array of 1024 registers, stride 8.

### Register `par_context_a`

Parallel DMA buffer context A. The hardware consumes it and sets the matching valid bit in par_cntl_stat (established, printed page 132, table 65). The reset value is printed as unknown (X). The length field holds the byte count minus one and a buffer must not cross a 4 KiB page boundary. Output buffers may start on any byte, input buffers must be 64-byte aligned (printed page 132). The standalone diagnostic walks single bits through bit 63, bits 43 to 32 and bits 31 to 0 of both context registers and expects each to read back (established, diagnostic binary).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `last` | established |  | published MACE 2.0 I/O ASIC specification (printed pages 121 to 135, 147, 167, 170, 179 and 181), public Linux O2 interrupt code, and OpenBSD and NetBSD O2 MACE drivers | 1 pulses terminal count to the parallel device after the buffer is filled or drained (printed page 132, table 65). |
| 43:32 | `length` | established |  | published MACE 2.0 I/O ASIC specification (printed pages 121 to 135, 147, 167, 170, 179 and 181), public Linux O2 interrupt code, and OpenBSD and NetBSD O2 MACE drivers | Byte length of the data minus one (printed page 132, table 65). |
| 31:0 | `base_address` | established |  | published MACE 2.0 I/O ASIC specification (printed pages 121 to 135, 147, 167, 170, 179 and 181), public Linux O2 interrupt code, and OpenBSD and NetBSD O2 MACE drivers | Base address of the buffer (printed page 132, table 65). |

### Register `par_context_b`

Parallel DMA buffer context B, same layout as context A (established, printed page 132, table 65). The reset value is printed as unknown (X).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `last` | established |  | published MACE 2.0 I/O ASIC specification (printed pages 121 to 135, 147, 167, 170, 179 and 181), public Linux O2 interrupt code, and OpenBSD and NetBSD O2 MACE drivers | 1 pulses terminal count to the parallel device after the buffer is filled or drained (printed page 132, table 65). |
| 43:32 | `length` | established |  | published MACE 2.0 I/O ASIC specification (printed pages 121 to 135, 147, 167, 170, 179 and 181), public Linux O2 interrupt code, and OpenBSD and NetBSD O2 MACE drivers | Byte length of the data minus one (printed page 132, table 65). |
| 31:0 | `base_address` | established |  | published MACE 2.0 I/O ASIC specification (printed pages 121 to 135, 147, 167, 170, 179 and 181), public Linux O2 interrupt code, and OpenBSD and NetBSD O2 MACE drivers | Base address of the buffer (printed page 132, table 65). |

### Register `par_cntl_stat`

Parallel DMA control and status, bits 4:0. Only the reset bit is set after reset, so the channel starts held in reset (established, printed page 132, table 66). Bits 4 and 3 are read-only.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `context_a_valid` | established |  | census: 23 sites, 6 routines | Read-only. Context A is written by software and not yet consumed by the hardware (printed page 132, table 66). |
| 3 | `context_b_valid` | established |  | census: 23 sites, 6 routines | Read-only. Context B is written by software and not yet consumed by the hardware (printed page 132, table 66). |
| 2 | `reset` | established |  | census: 23 sites, 6 routines | 1 resets the channel: inactive, all registers reset, interrupt output inactive, FIFOs flushed. Resets to 1 (printed page 132, table 66). |
| 1 | `dma_enable` | established |  | census: 23 sites, 6 routines | 0 freezes the channel without changing its state. 1 enables it (printed page 132, table 66). |
| 0 | `direction` | established |  | census: 23 sites, 6 routines | 0 is parallel output, memory to the external device. 1 is parallel input (printed page 132, table 66). |

### Register `par_diagnostic`

Parallel DMA diagnostic, bits 13:0, read-only (established, printed page 132, table 67).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13:2 | `counter` | established |  | census: 5 sites, 2 routines | Bytes left in the context being processed (printed page 132, table 67). |
| 1 | `context_active` | established |  | census: 5 sites, 2 routines | 1 when the DMA engine is processing a context, 0 when it is idle (printed page 132, table 67). |
| 0 | `context_in_use` | established |  | census: 5 sites, 2 routines | 0 means context A is being processed, 1 means context B (printed page 132, table 67). |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `BASE` | 0x1f310000 | established | published MACE 2.0 I/O ASIC specification (printed pages 121 to 135, 147, 167, 170, 179 and 181), public Linux O2 interrupt code, and OpenBSD and NetBSD O2 MACE drivers | physical base of the peripheral ring and status block (printed page 181, tables 91 and 92: peripheral controller sub-block 001) |
