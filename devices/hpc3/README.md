# HPC3: the Indy and Indigo2 peripheral controller

Also searched as: HPC3, HPC 3, High performance Peripheral Controller, the third-generation HPC, I/O controller of IP22 and IP24, GIO64 peripheral
controller, PBUS controller, `hpc3.h`.

The HPC3 sits on the GIO64 bus of the Indy (IP24) and Indigo2 (IP22, IP26, IP28) and moves data between memory and the machine's
peripherals. It has six blocks: the GIO64 interface, two SCSI ports, an Ethernet port, the PBUS controller (a general 8 or 16 bit bus with
eight DMA channels and ten PIO windows, which carries the boot PROM, audio, the interrupt controller, serial ports and the clock), and a
serial-EEPROM interface. This page holds what the chip does as a whole. The Ethernet channels are on [hpc3_enet](../hpc3_enet/README.md),
the audio use of the PBUS channels is on [hal2](../hal2/README.md) and [its HPC3 registers](../hal2/registers-extra.md), byte order is in
[byte-order.md](byte-order.md). The register inventory is split between those pages and the tables below; there is no machine-made unit for the
SCSI, GIO64 and EEPROM registers yet. Labels as in [AGENTS.md](../../AGENTS.md): **established**, **inferred**, **unknown**, plus **established** for what IRIX, the PROM or a public driver does.

## Sources

- *HPC3 Chip Specification*, revision 1.4, 22 January 1993, 65 pages (printed page numbers equal PDF page numbers). Cited "HPC3 spec p. N".
  A published specification: facts it states are **established** for what it says; it is not a measurement of silicon.
- The public IRIX 6.5.7 source: the HPC3 header, the IP22 kernel board code (`set_endianness`, `hpcdma_intr`, the bus-error save routine and
  the second-HPC3 set-up). What IRIX does is **established**, not a hardware contract.
- Linux `arch/mips/include/asm/sgi/hpc3.h` and NetBSD `hpcreg.h` (commits in [hpc3_enet](../hpc3_enet/README.md)).
- Nothing was run and no hardware was read.

## Register map

All registers are 32 bits wide at word-aligned addresses; the two low address bits are ignored. Unused bits read 0, except PBUS external
registers, which repeat the device's byte or halfword across the word (HPC3 spec p. 5). Addresses are for the first HPC3 (HPC3 spec pp. 33-36;
**established**).

| Window | Contents |
|---|---|
| `0x1fb80000`-`0x1fb8ffff` | PBUS DMA channels 0 to 7: buffer pointer at `+0` and descriptor pointer at `+4` of each `0x2000` block, control at `+0x1000` |
| `0x1fb90000`-`0x1fb9ffff` | SCSI channels 0 and 1 and the Ethernet channels, `0x2000` apart: current buffer pointer `+0`, next descriptor pointer `+4`, byte count `+0x1000`, control `+0x1004`, GIO and device FIFO pointers `+0x1008` and `+0x100c`, SCSI DMA and PIO configuration `+0x1010` and `+0x1014`. The Ethernet layout is in [hpc3_enet](../hpc3_enet/registers.md) |
| `0x1fba0000`-`0x1fbaffff` | FIFO RAM ports: PBUS `0x1fba0000`, SCSI 0 `0x1fba8000`, SCSI 1 `0x1fbaa000`, Ethernet receive `0x1fbac000` (read), Ethernet transmit `0x1fbae000` (write) |
| `0x1fbb0000` | general registers: DMA interrupt status, GIO64 misc (`0x1fbb0004`), EEPROM data (`0x1fbb0008`), bus error status (`0x1fbb0010`) |
| `0x1fbc0000`, `0x1fbc8000`, `0x1fbd0000` | SCSI 0, SCSI 1 and Ethernet device registers (SCSI window `0x400` words, Ethernet `0x500`) |
| `0x1fbd8000`-`0x1fbdffff` | PBUS device registers: ten PIO windows (`0x400` apart; the spec's map repeats windows 8 and 9 (spec p. 35), but its text says channels 2 to 7 are repeated (spec p. 52), so the repeated set is **unknown** until a hardware access through the repeated range), DMA timing words `cfgdma` (`0x1fbdc000` + `0x200` n), PIO timing words `cfgpio` (`0x1fbdd000` + `0x100` n), PROM write enable (`0x1fbde000`), PROM chip-select swap (`0x1fbde800`), one general output bit (`0x1fbdf000`; the spec's range is `0x1fbdf000` to `0x1fbdffff` (spec p. 36), and the IRIX header's `0x1fbdf800` is inside it) |
| `0x1fbe0000`-`0x1fbfffff` | battery-backed RAM window (32K words) |
| `0x1fc00000`-`0x1fffffff` | boot PROM: PROM 0 `0x1fc00000`, PROM 1 `0x1fe00000` (2 MiB each) |
| `0x1fb00000`-`0x1fb7ffff` | a second HPC3's I/O space, with the same layout and no PROM |

A register that spans an address range (`cfgdma`, `cfgpio`, `prom_we`, `prom_swap`, `gen_out`) is one register: every word in the range
reaches it (HPC3 spec p. 52).

**General registers** (HPC3 spec pp. 37-38, **established**):

| Register | Fields |
|---|---|
| DMA interrupt status (`0x1fbb0000`, read only) | bits 7:0 PBUS channels 0 to 7, bit 8 SCSI 0, bit 9 SCSI 1; reading has no effect. The register cannot be read whole: bits 4:0 read correctly at `0x1fbb0000` and bits 9:5 at `0x1fbb000c`; all other bits of both reads are indeterminate. The Ethernet interrupt is not in it |
| GIO64 misc (`0x1fbb0004`) | bit 0 `en_real_time`: real-time channels stay on the bus while the external timeout asks them off; bit 1 `des_endian`: descriptors are little-endian when 1. Reset values are not stated |
| bus error (`0x1fbb0010`, cleared by a read) | bits 7:0 byte-lane parity result (0 is good); bit 8 PIO or DMA (0 is a PIO cycle); bits 18:9 for a DMA error carry the channel that was transferring (one bit set), for a PIO error they are address bits 22:11. The text says the ten bits "represent channels 11:0 respectively", which does not fit ten bits to twelve channels, so which bit is which channel is **unknown**; IRIX names the field `parity_id` and prints it undecoded, and Linux and NetBSD do not read it. A later specification revision, or a deliberately induced DMA parity error per channel on a board, would settle it |
| EEPROM data (`0x1fbb0008`) | five bits: `pre` 0, `cs` 1, `clk` 2, `dato` 3, `dati` 4 (read only); software generates the 93CS56 waveforms bit by bit (spec p. 55, section 2.7 p. 32) |

**SCSI channel registers** (HPC3 spec pp. 46-51, **established**; one block per channel):

| Register | Fields |
|---|---|
| `cbp`, `nbdp` | current buffer and next descriptor pointers. `nbdp` is written with the first descriptor before the channel starts; to extend a chain that is running, update `nbdp` before clearing `eox` |
| `bc` | bits 13:0 byte count (read only to software), 29 `xie`, 31 `eox` (read and write) |
| control | 0 `interrupt` (read only, cleared by reading), 1 `endian` (1 little), 2 `dir` (1 memory to device), 3 `flush` (receive only), 4 `ch_active`, 5 `ch_active_mask` (write only; 1 keeps `ch_active`), 6 `ch_reset`, 7 `parity_error` (cleared by reading). `ch_reset` is 1 at power-on and must be 0 before `ch_active` is set. `ch_active` is 0 after power-on reset |
| `gio`, `dev` | GIO-side and device-side FIFO pointers; software should not write them |
| PIO configuration | 1:0 `pio_p3` (1 to 4 clocks), 4:2 `pio_p2_wr`, 8:5 `pio_p2_rd`, 11:9 `pio_p1`, 12 `pio_16`, 13 `pio_swap`, 14 `pio_parity_en`, 15 `fuji_mode`; each timing field is 1 clock at reset, and `pio_swap` is 0 |
| DMA configuration | 0 `half_clock`, 2:1 `dma_d1` (not implemented, always 1), 5:3 `dma_d2`, 8:6 `dma_d3`, 11:9 `hwm` (high-water mark; never 7), 12 `dma_16`, 13 `dma_swap`, 14 `dma_parity_en`, 15 `dreq_pol`, 17:16 `dreq_early`. Timing fields are 1 clock and `hwm` is 4 at reset |

**PBUS registers** (HPC3 spec pp. 52-54, **established**; per channel *i*):

| Register | Fields |
|---|---|
| `cfgdma(i)` | 0 `rd_d3`, 4:1 `rd_d4`, 8:5 `rd_d5`, 9 `wr_d3`, 13:10 `wr_d4`, 17:14 `wr_d5`, 18 `ds_16`, 19 `even_high`, 21 `real_time`, 26:22 `burst_count`, 27 `drq_live`. Full decode and the word audio uses: [hal2 HPC3 registers](../hal2/registers-extra.md) |
| `cfgpio(i)` | 0 `rd_p2`, 4:1 `rd_p3`, 8:5 `rd_p4`, 9 `wr_p2`, 13:10 `wr_p3`, 17:14 `wr_p4`, 18 `ds_16`, 19 `even_high`. A count field of 0 means 16 cycles for P3 and P4 (spec p. 53), and for D4 and D5 in `cfgdma` (spec p. 52) |
| `ctrl(i)` write | 1 `little`, 2 `receive`, 3 `flush`, 4 `ch_act`, 5 `ch_act_ld` (1 lets the write change `ch_act`), 6 `real_time`, 15:8 `highwater` (in halfwords), 21:16 `fifo_beg`, 29:24 `fifo_end` (FIFO rows 0 to 47) |
| `ctrl(i)` read | 0 `interrupt` (cleared by reading), 1 `ch_act`; the read and write meanings are unrelated |
| `prom_we` | bit 0 enables writes to both PROMs; resets to 0 |
| `prom_swap` | bit 0 inverts GIO64 address bit 21, which swaps PROM 0 and PROM 1; its reset value is the level of the `pbus_dma_tc` pin sampled during reset, and the specification says the board should pull that pin low |
| `gen_out` | one output bit for status or for resetting attached devices; resets to 0 |

The Ethernet-only registers at `0x1fb98000`, `0x1fb9a000` and `0x1fb9a004` that IRIX uses are not in the specification
([hpc3_enet](../hpc3_enet/README.md#the-receive-current-descriptor-pointer-not-in-the-specification)).

## Reset values

- **Established** (HPC3 spec pp. 46-54): each SCSI channel's `ch_active` is 0 and `ch_reset` is 1 after power-on reset; the SCSI PIO and DMA
  timing fields are 1 clock and `pio_swap` is 0; `hwm` is 4; `prom_we` and `gen_out` are 0; `prom_swap` takes the `pbus_dma_tc` pin level.
  The Ethernet reset facts are in [hpc3_enet](../hpc3_enet/README.md#reset-established).
- **Unknown**: the reset value of `en_real_time`, `des_endian`, every `cfgdma`, `cfgpio` and PBUS `ctrl` register, the DMA pointers and the
  EEPROM bits; the specification gives access types but no reset for them. The IP22 PROM clears `des_endian` before it relies on it
  ([byte-order.md](byte-order.md), row 9), which only rules out relying on a reset value. A hardware read before any write would settle it; it
  needs the owner's approval (no Indy or Indigo2 is owned).

## Bring-up sequence

- **Established** by the specification (pp. 6-8, 13, 47): program the device and the channel's configuration (`cfgdma` or the SCSI DMA
  configuration, endian, direction), write the first descriptor's physical address to the next-descriptor pointer, make sure `ch_reset` is 0,
  then write `ch_active` with `ch_active_mask` 0. HPC3 fetches the first descriptor and starts. Do not write a channel's registers while it is
  active. A receive channel stops at an `eox` descriptor or after `flush` and clears `ch_active` itself.
- **Established** (IRIX): the IP22 kernel sets `des_endian` from a run-time byte-order test at start-up,
  sets the data-size bit of PBUS PIO window 6's configuration (the 16-bit register window that holds the system ID and board status words),
  and reads both halves of the DMA interrupt status in its DMA interrupt handler. On a board with a second HPC3 it writes that chip's PBUS
  window 0 configuration, its interrupt configuration and the Ethernet misc register (value 1 resets that Ethernet).
- **Established** (IP22 5.3 Rev E PROM, `0xbfc00964` to `0xbfc00e08`, all four routines read in full; they run once, after the RPSS wait and before memory sizing; word stores unless stated):
  - `0xbfc00964`: GIO64 misc (`0x1fbb0004`) read, `des_endian` cleared, `en_real_time` set. Then it tests bit 7 of the word at `0x1fbd9900` (the IRIX header names it the 33 MHz GIO flag) and picks the timing words by it. Both SCSI PIO configurations (`0x1fb91014`, `0x1fb93014`) get `0x42cd` (flag set) or `0x4288`. `cfgpio` 4, 5, 0, 1, 2, 3 get `0x4e27`, `0x44e27`, `0x48a45`, `0x88e47`, `0x11289`, `0xc4a25`, and `cfgpio` 6 gets `0x988d` (flag set) or `0x946d`. `cfgdma` 1 to 4 (`0x1fbdc200`, `0x1fbdc400`, `0x1fbdc600`, `0x1fbdc800`) all get `0x08248844`. It also stores `0x17` to `0x1fbd9870`, which the IRIX header names `HPC3_WRITE1`, a reset word; the front panel is `0x1fbd9850`.
  - `0xbfc00b2c`: skipped when bit 15 of the word at `0x1fbd8020` is set. Otherwise stores to PIO window 0 (`0x1fbd8010` `0x18`; `0x1fbd8040` `0x10a`, `0x1fbd8030` `0x1304`, poll `0x1fbd8010` bit 0 clear; `0x1fbd8040` 1, `0x1fbd8030` `0x2104`, poll; `0x1fbd8040` 1, `0x1fbd8050` `0xffff`, `0x1fbd8030` `0x2108`, poll), then to window 1 (`0x1fbd84a0` 4, `0x1fbd84a8` to `0x1fbd8500` zero, `0x1fbd848c` 9, `0x1fbd8484` 0, `0x1fbd8488` `0x83`). Windows 0 and 1 are the audio chip's control and AES receiver blocks ([hal2](../hal2/README.md)), so these are not HPC3 registers.
  - `0xbfc00d4c`: zero to both SCSI channel controls (`0x1fb91004`, `0x1fb93004`), which clears `ch_reset`; then on each WD33C93 (`0x1fbc0003`/`0x1fbc0007`, `0x1fbc8003`/`0x1fbc8007`) a byte store of `0x17` to the address port, a read and a zero store at the data port.
  - `0xbfc00cb4`: on the interrupt controller block (`0x1fbd9880` when bit 5 of the system ID word at `0x1fbd9858` is set, else `0x1fbd9000`): byte `0x1e` to `+0x1f`, zero to `+7`, `+0xf`, `+0x17`, `+0x1b`; when bit 5 is clear also `0x02`, `0x42`, `0x82` to `+0x3f` and `3` to `+0x23`. Then `0x30` to `0x1fbd9878` and `3` to `0x1fbd9850`.
  - A later routine (`0xbfc00ab4`, called from the start-up path at `0xbfc006dc`) writes 1 to the Ethernet reset word `0x1fb95014` and `0x20` to each PBUS channel's control register (`0x1fb81000` to `0x1fb8f000`, stride `0x2000`; a write with `ch_act_ld` set and `ch_act` clear stops every channel).
  What each value does to the chip is the register description above; why the PROM picks these values is not in any held source (**unknown**; the HPC3 specification does not recommend timing values).

## Interrupts

- **Established** (HPC3 spec pp. 8, 12, 15-16): a channel raises its interrupt when it finishes a descriptor with `xie` set. The Ethernet channels
  have their own output; every other DMA channel shares one pin. The specification says the INT2 interrupt controller collects the machine's
  interrupts (p. 26). A SCSI PIO parity error also interrupts. A channel's interrupt flag is cleared by reading its control register
  (the SCSI `interrupt` bit, the PBUS `ctrl` read bit 0). The status register above shows all non-Ethernet flags without clearing them.
  The WD33C93 SCSI controllers raise their own interrupts as well, so `xie` is often unused for SCSI.
- **Established** (HPC3 spec p. 12): a GIO64 parity error raises `bus_error_intr`. The status is in the bus error register, which clears on
  read, and there is no bit saying HPC3 caused the interrupt (spec p. 59), so software must service HPC3 last when the pin is shared.
- **Where it goes on an Indy or Indigo2**: the shared DMA interrupt is local 1 bit 4, the Ethernet interrupt local 0 bit 3, and the two SCSI
  controllers local 0 bits 1 and 2 ([int2](../int2/README.md#int2-and-int3)). IP22 board code reports an HPC3 bus error in bit `0x10` of the
  register at `0x1fbd9900` ([gio-graphics-slots](../../platforms/ip22/gio-graphics-slots.md)). **Established** for all of these routes: the IRIX
  board header names local 0 bit 1 and bit 2 the two SCSI controllers' interrupts, bit 3 Ethernet, and local 1 bit 4 the HPC3 DMA interrupt, and Linux and NetBSD
  agree. No held interrupt-controller specification states the wiring.
- **Established**: IRIX's DMA interrupt handler reads `0x1fbb0000` and `0x1fbb000c`, takes bits 4:0 of the first and bits
  9:5 of the second, and calls the handler of each set bit in order.

## DMA and descriptors

- **Established** (HPC3 spec pp. 6-8): a descriptor is three consecutive 32-bit words, quadword-aligned and not crossing a page: buffer physical
  address, byte count and flags, next descriptor physical address. Flags: `eox` 31, `eoxp` 30 (Ethernet only), `xie` 29, bits 28:24 and 14
  reserved, IPG 23:16 and `txd` 15 (Ethernet transmit only), count 13:0. A buffer is at most one page and may not cross one. Receive buffers
  must follow one another contiguously in alignment, because HPC3 packs bytes from the device into its FIFO without knowing where one buffer
  ends. Transmit buffers have no alignment rules. HPC3 never sets the GIO64 "count direction down" or "subblock ordering" bits.
- **Established** (spec p. 8): a transmit-type descriptor with `xie` interrupts when its last byte is in the FIFO, or at the last byte to the
  device if `eox` is also set; a receive descriptor interrupts when its last byte is in memory. A receive channel flushed with `flush` writes
  out the FIFO and follows further descriptors until the chain or the data runs out.
- **Established** (spec pp. 2, 25): the FIFOs are 384 bytes for each SCSI channel and for the PBUS, 160 bytes for Ethernet transmit and 128 for receive (the
  last two split in halves) (spec p. 2). The PBUS FIFO is shared out in 8-byte rows: each channel has `fifo_beg` and `fifo_end` (rows 0 to 47)
  and a high-water mark (spec p. 25). GIO64 service order is Ethernet, then PBUS, then SCSI (spec p. 2); HPC3 identifies its DMA channel in the
  GIO64 byte-count cycle (ID `0x0f` down to `0x08` PBUS channels 0 to 7, `0x07` and `0x06` SCSI 0 and 1, `0x05` Ethernet receive, `0x04`
  Ethernet transmit; spec p. 11).
- **Established** (spec pp. 19-21): SCSI DMA is 8 or 16 bits (`dma_16`); with 16 bits the byte count must be even, and for a receive the first buffer starts on
  an even address. The bus to the Fujitsu 86603 is little-endian; `dma_swap` swaps the two bytes of each halfword (spec p. 21).
- **Established** (spec p. 25): after a stray-byte condition on a PBUS receive the FIFO pointers `gio` and `gen` differ, and software can read the bytes
  through the FIFO RAM port (spec p. 25).
- **Unknown**: when a PBUS or SCSI channel's current buffer pointer advances relative to the data stores ([hal2](../hal2/README.md#not-settled)
  lists the same gap); it would be settled by a hardware read of the pointer during a transfer.

## Byte order

The contract is in [byte-order.md](byte-order.md): HPC3 runs either order, chosen per DMA channel by its control bit, per descriptor fetch by
`des_endian`, and per processor access by the GIO64 endian bit. Word accesses are order-insensitive; byte and halfword accesses are not.
Boot-PROM reads return bits, not bytes, so one image runs under either order.

## Error behaviour

- **Established** (HPC3 spec pp. 12, 20-21, 37-38): HPC3 generates and checks odd parity on GIO64 data. A bus error sets the bus-error register
  and the `bus_error_intr` pin (above). A SCSI channel's `parity_error` bit covers PIO and DMA parity errors on the SCSI interface when
  enabled; only a PIO parity error interrupts.
- **Established** (spec p. 5): a GIO64 transfer with a byte count above 4 to a register makes HPC3 return one word, assert `gio_slvdly` and then release it,
  so the bus master times out; a block transfer to a register address is not supported (spec p. 5).
- **Established**: writing a register of an active DMA channel gives no guarantee of behaviour (spec p. 10).
- **Established**: the IP22 kernel's bus-error handler saves the bus-error register and the `0x1fbd9900` status and
  treats an HPC3 or EISA bus error as fatal.
- **Unknown**: what HPC3 returns for a read of an unmapped offset inside its I/O space, and whether it raises a GIO64 timeout; it would be
  settled by a hardware read, which is not planned.

## Timing and ordering

- **Established** (HPC3 spec p. 10): HPC3 has a one-entry PIO write queue. For on-chip ports, writes and reads complete in arrival order. For
  an external device, a read waits for earlier writes to the same device only; order across different external devices, or between an
  external device and an on-chip port, is not kept.
- **Established** (spec pp. 2, 11): HPC3 is serviced on the GIO64 bus about every 30 microseconds (spec p. 2), runs the bus at up to 33 MHz (spec p. 10); the Ethernet and SCSI rate examples (pp. 13 and 19) quote both 25 MHz and 33 MHz `gio_clk`, so the part is meant to run at either and 33 MHz is the maximum, not a second authority. It cannot be
  preempted through the GIO64 protocol; the external `gio_timeout_n` input makes it release the bus after the current transfer unless a
  real-time channel is waiting and `en_real_time` is set (spec p. 11).
- **Established** (spec p. 24): PBUS PIO and DMA alternate for the bus; real-time DMA channels are not preempted, general channels are preempted at any
  time and after `burst_count` transfers; on a tie the lower channel number wins (spec p. 24). The timing words set the state lengths P1 to
  P4 and D1 to D5 in `gio_clk` cycles.
- **Established** (spec pp. 10, 59): a read of any DMA descriptor register must be preceded back to back by a read of another HPC3 register to flush the write
  queue (spec pp. 10 and 59); the Ethernet page records the IRIX dummy read.

## Revision differences

- **Established** (MC spec, in [mc](../mc/README.md)): the MC treats HPC1.5 and HPC3 as different I/O controllers (`hpc_fx` clear for HPC3, 64-bit
  HPC bit on); HPC1.5 has a fixed-endian DMA order set to the CPU's.
- **Established** (IRIX board header): the register at `0x1fbd9858` that IRIX calls the system ID carries a chip revision in bits 7:5 (mask `0xe0`;
  the value `0x20` is named IOC1, the combined interrupt, serial and keyboard part that carries INT3 in place of INT2), a board revision in bits 4:1, and bit 0 which tells the Indigo2 (1) from the
  Indy (0). The IP22 kernel and the PROM test the chip field to pick the interrupt controller base. It is a register of that part on the PBUS, not of HPC3 itself; **inferred** that no register reports the HPC3 silicon revision.
- **Unknown**: whether silicon revisions of HPC3 differ in behaviour, and which of the spec's misfeatures a later part fixed; the held
  specification is one revision and lists none as fixed. It would be settled by a later specification revision or an errata notice (none is
  held; the Library has no other HPC3 document).

## Software expectations

- **IRIX** (established): sets `des_endian` itself from a byte-order test, always clears it in the PROM; configures PBUS window 6 as
  16 bits wide; combines the two halves of the DMA interrupt status; its audio driver writes the PBUS DMA word `0x08248844` ([hal2](../hal2/README.md#hpc3-pbus-configuration)).
- **Linux, NetBSD, OpenBSD**: the Ethernet and audio use are on [hpc3_enet](../hpc3_enet/README.md) and [hal2](../hal2/README.md).
- **PROM**: the HPC3 and PBUS set-up and the self-tests are in [prom-software](../../software/firmware/ip22/prom-software.md) (routine addresses only).

## Pixel formats and arithmetic, and algorithms

Not applicable (pixel formats and arithmetic, algorithms): HPC3 moves bytes and halfwords unchanged. It carries no pixel or texel data and
computes nothing beyond odd parity; the Ethernet CRC and address filter are in the SEEQ ([seeq_8003](../seeq_8003/README.md)).

## Errata and driver workarounds

All **established** from the specification's own list (HPC3 spec pp. 10, 37, 59) except where noted:

1. **SCSI receive loses the last byte of a chain.** HPC3 refuses the final byte (or bytes in 16-bit mode) of a received chain. Add one extra
   descriptor with a byte count of 0 at the end of every receive chain.
2. **The DMA interrupt status reads in two pieces.** Read bits 4:0 at `0x1fbb0000` and bits 9:5 at `0x1fbb000c` (above). The misfeature list
   gives one address, `0x1fb80000`, for both pieces and a 5:0 and 9:6 split (spec p. 59), which contradicts the register description (spec p. 37) and what IRIX does; the register description
   and IRIX agree and are used here. That the misfeature list is a typo is **inferred**: `0x1fb80000` is PBUS channel 0's buffer pointer, so it cannot be a usable description. A hardware read of `0x1fbb0000` and `0x1fbb000c` with known channels pending would settle it.
3. **Descriptor pointers read wrong after a PIO write.** A read of `cbp` or `nbdp` of any channel must follow a read of another HPC3 register,
   back to back with no interrupt between.
4. **No bit tells whether HPC3 raised the bus-error interrupt.** Service HPC3 last on a shared line.
5. **PBUS FIFO RAM PIO write address is misaligned**: reads use GIO address bits 8:3 and writes bits 9:4.
6. **The PROM chip selects can toggle near the end of a read.** Qualify the PROM with both chip select and read strobe.
7. **SCSI `dma_d1` is not implemented** and always behaves as 1 (spec p. 49).
8. **Ethernet** workarounds (the SEEQ fixes, the descriptor-pointer dummy read) are on [hpc3_enet](../hpc3_enet/README.md).

## Board wiring

- **Established** (spec p. 33): the first HPC3 is at `0x1fb80000` (I/O) with PROM 0 at `0x1fc00000` and PROM 1 at `0x1fe00000`;
  a second HPC3 at `0x1fb00000` has no PROM; IRIX initialises one on the Challenge S SCSI and Ethernet board
  (established), and a probe for one in a GIO slot is **inferred** ([gio-option-cards](../../platforms/ip22/gio-option-cards.md)).
- **Established** (spec pp. 24-26) that the interrupt controller, the real-time clock, the boot PROM, audio and the serial ports sit on the
  PBUS. **Established** (IRIX header) for where: PBUS PIO window 6 starts at `0x1fbd9800` and holds the serial, keyboard and mouse
  registers (`0x1fbd9830` to `0x1fbd9844`), the front panel (`0x1fbd9850`), the system ID (`0x1fbd9858`), board status and reset words
  (`0x1fbd9860` to `0x1fbd9878`), the bus-error status word (`0x1fbd9900`) and, on the Indy, the interrupt controller (`0x1fbd9880`); NetBSD puts
  the Indigo2's interrupt controller at `0x1fbd9000` (window 4). Audio uses PIO windows 0 to 3 and DMA channels 0 to 3
  ([hal2](../hal2/README.md#where-it-sits)).
- **Established** (spec p. 54): `prom_swap` is read from the `pbus_dma_tc` pin at reset, and the board should pull that pin low. Whether
  Indy and Indigo2 boards do is **unknown**; a schematic would settle it.
- **Unknown**: which board circuit `gen_out` drives on an Indy or Indigo2, and which PBUS DMA channels besides 0 to 3 are wired. None of the PROM routines above
  stores to `gen_out`, and their `cfgdma` writes to channels 1 to 4 reuse the audio value, so they say nothing about wiring. A board schematic (not held) would settle both.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | Unknown: the specification (pp. 37-54) gives no reset value for `en_real_time`, `des_endian`, the PBUS timing and control registers, the DMA pointers or the EEPROM bits; would be settled by a hardware read before any write, which needs the owner's approval ([stated values and details](#reset-values)) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA and descriptors](#dma-and-descriptors) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations (IRIX, PROM, Linux) | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: HPC3 moves data unchanged and carries no pixel or texel data |
| algorithms | Not applicable: HPC3 computes nothing beyond odd parity; the Ethernet CRC and filter are in the SEEQ |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at c00fd4a6e64b on 2026-12-24: 5 gaps fixed, 4 hardware-only, 0 model approximations listed below.
