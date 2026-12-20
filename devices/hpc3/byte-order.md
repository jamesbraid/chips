# HPC3: byte order for a little-endian CPU, and for DMA

How the Indy and Indigo2's HPC3 treats byte order: programmed I/O from a processor running either order, DMA data on the SCSI, Ethernet
and peripheral-bus channels, and the DMA descriptors. This page holds only the byte-order contract; the Ethernet channels' registers are in
[hpc3_enet](../hpc3_enet/README.md). Nothing was run and no hardware was read.

Sources: *HPC3 Chip Specification*, revision 1.4, 22 January 1993 (cited "HPC3 spec p. N", printed page numbers equal PDF pages);
*GIO Bus 64 Specification*, version 1.1 draft (title page 7 April 1992, "GIO64 spec"); *MC Chip Specification* revision 1.15 ("MC spec", see
[reset-byte-order](../../platforms/ip22/reset-byte-order.md)); the IRIX 6.5.7 HPC3 header and the IP22 PROM and kernel
(as read in that page). Grades are this repository's (established, observed, software expectation, inferred, approximation, unknown); the second grade is the QEMU manual-page rating
(*established* for a published specification, *software expectation* for what the stock PROM or IRIX relies on).

| # | Fact | Grade | QEMU rating | Source |
|---|---|---|---|---|
| 1 | HPC3 works in both byte orders, chosen per operation: for DMA by the channel's configuration, for descriptor fetches by one global bit, and for a processor's loads and stores by the endian control bit the GIO64 bus carries in the byte-count cycle. So a processor can run either order with no change to HPC3. | established | *established* | HPC3 spec p. 3 (section 1.4); GIO64 spec 4.2.1 |
| 2 | The GIO64 bus itself does nothing different for the two orders. The devices on it use the endian bit to read the address and byte count. A little-endian 64-bit transfer puts byte 0 on bits 7:0 and byte 7 on bits 63:56, the reverse of big-endian. Transfers that are not word-aligned between devices in different modes write the wrong bytes, because the byte addresses differ. | established | *established* | GIO64 spec 4.2.1 |
| 3 | Register access: an HPC3 register is any addressable word outside the boot PROM and the FIFO RAMs; external devices (SCSI, Ethernet, serial, RTC) are 8 or 16 bits wide and use bits 7:0 or 15:0 of the word. Word-oriented code is **not** endian-sensitive. Byte-oriented and halfword-oriented code is. | established | *established* | HPC3 spec p. 5 |
| 4 | The boot PROM is read as halfwords, words or doublewords chosen by the three low bits of the byte count. Even PROM addresses return bits 31:16 of a word, odd addresses bits 15:0, so the same code image runs under either order: bits, not bytes, come from the same location. | established | *established* | HPC3 spec p. 26 (section 2.6.3.1) |
| 5 | DMA data order is a per-channel bit in each channel's control register: Ethernet receive and transmit control bit 8, SCSI channel control bit 1, peripheral-bus channel control bit 1 (`little`). 1 is little-endian, 0 big-endian. It governs the GIO64 transfer and how bytes are packed between the device and the FIFO. | established | *established* | HPC3 spec pp. 40, 44, 47, 53; `hpc3.h` (`RXENDIAN`, `TXENDIAN`, `SCENDIAN`, `PBUS_CTRL_ENDIAN`) |
| 6 | Descriptor fetches use one global bit, `des_endian`, bit 1 of the `misc` register at `0x1fbb0004`; 1 is little-endian. Its reset value is not stated. | established for the bit; reset value unknown | *established*; reset value *unknown* | HPC3 spec p. 37; `hpc3.h` (`HPC3_DES_ENDIAN`) |
| 7 | A descriptor is three 32-bit words at increasing word addresses: buffer pointer, then byte count and flags (EOX 31, EOXP 30, XIE 29, IPG 23:16, TXD 15, count 13:0), then the next-descriptor pointer. It is quadword-aligned and does not cross a page. **It carries no endian bit**: byte order for the descriptor and its buffer comes from `des_endian` and the channel bit. IRIX lays the same three words out for both builds and changes only the C bit-field order. | established for the format; *software expectation* for IRIX's layout | *established*, *software expectation* | HPC3 spec p. 6; `hpc3.h` (`scdescr_t`) |
| 8 | The MC's CPUCTRL1 has a fixed-endian mode for each DMA master (`HPC_FX`, `HPC_LITTLE` and the two expansion-slot pairs). `HPC_FX` is deasserted for HPC3, which sends the endian bit with each transfer, and asserted for the older HPC1.5, which has a fixed order that software sets to the CPU's. | established | *established* | MC spec 5.2 |
| 9 | The PROM always clears the descriptor endian bit. The IP22 kernel sets it from a run-time byte-order test. | established | *software expectation* | IP22 PROM start-up and the IP22 kernel board code, as read in [reset-byte-order](../../platforms/ip22/reset-byte-order.md) |
| 10 | The MC specification's change log lists "Added Little bit to DMA descriptors" (4 February 1991). That is the MC's own graphics DMA, whose descriptor format is in a programmer's guide this repository does not hold. It is not an HPC3 descriptor field (row 7). | established for the log entry; the format unknown | *established*, *unknown* | MC spec change log |

**What a little-endian CPU needs.** Word accesses to HPC3 and the devices behind it work with the same addresses and values in both
orders (row 3). A byte or halfword access to a device register goes to the byte lane the CPU's order puts at that address, which is the
address exclusive-ored with 3 for a byte or 2 for a halfword, relative to the other order (inferred from rows 2 and 3: bits 7:0 of the word are the device
register in both cases). For DMA the driver sets each channel's bit and the global descriptor bit to the CPU's order, or leaves them
big-endian and byte-swaps data in software: the hardware allows either (rows 5 and 6). *Inferred*.

**Unknown, and what would settle it.**

- Whether the MC or the MUX chips swap lanes for DMA data between GIO64 and main memory for a little-endian CPU. The GIO64 spec says the bus does
  nothing, the MC spec names no swap, so none is the reading (*inferred*). The *MUX Chip Specification* (describing MUX revision 1.2, corrections to 25 June 1992) is held: the only swap it describes is a word swap on the processor's own GIO64 reads and writes (data-select settings that duplicate or move a word for 32-bit devices), and it names no endian input. Its DMA-side data selects only place a word by address for 32-bit devices, with no byte-order swap. That supports "no lane swap for DMA" but covers the MUX of that revision, not the parts shipped in a given Indy or Indigo2 (*inferred*).
- The `des_endian` and per-channel reset values: not in the held pages of the specification (the register text gives access type but no reset).
- Parity checking, interrupt-status and the serial path for a little-endian CPU beyond rows 3 and 5: nothing held says they differ.
