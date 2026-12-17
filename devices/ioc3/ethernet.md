# IOC3 Ethernet: DMA formats, MAC fields, hash filter and bring-up

What software writes to and reads from the IOC3's Ethernet MAC, in the order a driver meets it. The register offsets and
the routines that touch them are on [the chip page](README.md#ethernet-established-ef_ioc3init-ef_ioc3reset-ef_phyget-ef_phyput-ssram_discovery);
this page adds the bit fields, the two memory formats and the sequence. Bit tables are in
[registers-extra.md](registers-extra.md) as words (`EMCR_FORMAT`, `EISR_FORMAT`, `ERCSR_FORMAT`, `ERPIR_FORMAT`, `ETCSR_FORMAT`,
`ETBR_L_FORMAT`, `ETCIR_FORMAT`, `ETCDC_FORMAT`, `EBIR_FORMAT`, `MICR_FORMAT`, `ETX_CMD_FORMAT`, `ETX_BUFCNT_FORMAT`,
`ERX_W0_FORMAT`, `ERX_ERR_FORMAT`). The census table in [registers.md](registers.md) lists the same registers without
fields, because that file is generated from the binaries alone.

Labels follow [AGENTS.md](../../AGENTS.md). **Established** here means read in the public IRIX 6.5.7 source (the installed
IOC3 header and the Ethernet driver), which names the IOC3 specification revision 4.4 as its basis; where the shipped 6.5.30
object was also read it is said. That specification is not held, so a hardware condition the driver only names stays
**inferred** or **unknown**. A driver is a software expectation, not a measurement of the chip.

## Transmit descriptor (established)

The transmit ring holds 128-byte descriptors, 512 of them for the IRIX driver (`ETBR_L_FORMAT` bit 0 set; 128 descriptors
when clear). Memory words are big-endian. Layout, offsets in bytes:

| offset | size | field |
|---|---|---|
| 0 | 4 | command word, `ETX_CMD_FORMAT` |
| 4 | 4 | buffer counts, `ETX_BUFCNT_FORMAT` |
| 8 | 8 | buffer 1 bus address |
| 16 | 8 | buffer 2 bus address |
| 24 | 104 | inline data area |

A frame is the concatenation, in this order, of `d0cnt` bytes from the inline area, `b1cnt` bytes from buffer 1 and `b2cnt`
bytes from buffer 2; each source is used only when its valid bit (`d0v`, `b1v`, `b2v`) is set. The command word's `bytecnt`
is the whole length. The IRIX driver always builds the 14-byte Ethernet header in the first bytes of the inline area, so
`d0cnt` is at least 14 and `bytecnt` is the payload length plus 14; with a payload of up to 88 bytes it copies the payload
inline as well and sets only `d0v`. The bus addresses are 64-bit direct addresses with the Hub target and attribute bits
the driver's DMA mapping returns, the same form as the receive ring entries on the chip page.

Constraints the driver observes, from its own rules for building descriptors (**established** as driver expectations;
whether the chip enforces them is **unknown**, settled by the IOC3 specification or a deliberate violation on hardware):
inline bytes must be an even count when buffer 1 is also used; buffer 1 starts on an even address; buffer 2 starts on a
128-byte boundary and buffer 1 then has an even length; neither buffer crosses a page.

Checksum offload: with `dochecksum` set the chip inserts a TCP or UDP checksum at byte offset `chkoff` of the frame (counted
from the destination address); the driver pre-loads the field with the pseudo-header sum adjusted for the Ethernet header.
IRIX turns the offload off when the PCI revision byte is 0, because that revision omits the final complement
(**established**, source; see [boards](boards.md#pci-revision-and-the-phy)). `intwhendone` makes the chip raise
`EISR` `tx_explicit` when it finishes that descriptor; IRIX sets it on a subset of descriptors only when its packet
scheduler is enabled.

Kick: software writes the new produce index (`ETPIR`, descriptor number times 128) after filling the descriptor; the
consume index (`ETCIR`) comes back in the same units. **Established.** `ETCIR` bit 31 reading idle is **inferred** from its name.

## Receive ring and receive buffer (established)

The receive ring is 512 entries of 8 bytes, each a 64-bit bus address of a 2048-byte buffer (ring layout and barrier on the
chip page). The produce and consume indexes are byte offsets in steps of 8 (`ERPIR_FORMAT`). The driver also adds 15
buffers to what it needs, because the chip compares the two indexes modulo 16 (**established**, driver source).

A posted buffer starts with two hardware-written words, then padding, then the frame. Software zeroes both words when it
posts the buffer and later tests `valid` in the first word.

- Word 0, `ERX_W0_FORMAT`: partial IP checksum (15:0), frame length including the CRC (26:16), valid (31).
- Word 1, `ERX_ERR_FORMAT`: the MAC's receive status vector. Good-packet is bit 30 and the driver drops any frame that lacks it.
  Within the vector the driver tests the CRC-error and coding-error bits for its error counters and skips the framing-error
  and invalid-preamble bits. Length is also spread over `lolen` and `hilen`; the driver uses the word 0 count.
- The frame starts `rxoff` halfwords from the start of the buffer (`EMCR_FORMAT`). The driver chooses the value from its own
  buffer-header size: **established** that the 6.5.30 object stores a field of 21 (`0xac` in `EMCR`, 42 bytes) and that the
  public Linux driver uses 5 (the 8-byte header plus its alignment pad, 10 bytes); the offset is software's choice, not a chip
  constant.

The partial checksum in word 0 is the sixteen-bit one's-complement sum of the whole received frame, MAC header through the trailing FCS; a driver offloading the receive checksum finishes the transport
checksum from it and marks the frame verified only when its reconstruction folds to all ones (inferred from the Linux and OpenBSD drivers). Receive status vector bits (SGI's `ioc3_erxbuf` and Linux agree): CRC
error 0, framing 1, code 2, invalid preamble 3, length low three bits 14:12 and high ten bits 25:16 (length is the high field shifted left three, ORed with the low), multicast 26, broadcast 27, long event 28, bad packet
29, good packet 30, carrier 31. On the transmit side the consume index carries an engine-idle bit in bit 31 that OpenBSD masks off before dividing the byte offset by the descriptor size. With MAC control bit 2 (pad
enable) set the engine extends any frame it assembles shorter than 60 bytes to 60 with zeros and reports the padded length; two of the three drivers pad in software and leave the bit inert, while the third sets it
and never pads in software (software expectation).

Overflow of the receive ring or buffer RAM raises `rx_oflo` or `rx_buf_oflo`; the exact condition is **inferred** from the names.

## MAC control and interrupt bits

Field tables: `EMCR_FORMAT`, `EISR_FORMAT`. Notes the tables cannot carry:

- **Interrupt status is write-one-to-clear.** The handler reads `EISR` and writes the value straight back, then re-arms the
  receive timer (below) before it looks at the ring. **Established.**
- **Sources enabled by IRIX:** every named bit except `tx_empty`, written as `0x7fe003f` to `EIER` after the MAC control
  register is set (**established**, also read in the 6.5.30 object).
- **Receive timer and threshold.** The receive-timer source fires only after software arms the timer with bit 31 of the
  produce-index write. The IRIX driver writes `ERTR` 0 at init ("interrupt at once") and later an adaptive value capped at
  100; the public Linux driver writes 0; OpenBSD says in a comment that it wants an interrupt immediately on reception.
  **Established** that all three program 0 initially. **Unknown:** the unit of `ERTR` (an 11-bit count) and what the chip does
  while it counts; settled by the IOC3 specification, or by timing receive interrupts on hardware with `ERTR` non-zero. The
  serial receive timer is different and is known: see "Serial receive timer" on the [peripherals page](ports.md).
- **Receive threshold.** `ERCSR` bits 8:0 hold a buffer count. IRIX writes its buffer count divided by a tunable. Driver evidence favours the first reading (**inferred**): Linux sets 15 of 64 buffers and OpenBSD sets one below the number of buffers it supplies, commenting that it fires when the available descriptors reach the limit; the exact at-or-below comparison is **unknown**. Whether `rx_thresh` means "free buffers fell to the count" or "frames
  delivered reached the count" is **unknown** from IRIX alone (the driver only treats the source as "go and drain the ring");
  a reading of the IOC3 specification or a controlled test on hardware settles it.
- **Fatal sources.** IRIX reinitialises the interface on `rx_oflo`, `rx_buf_oflo`, `rx_mem_err`, `rx_par_err`,
  `tx_buf_uflo`, `tx_mem_err` and `tx_par_err`. It only counts `tx_rtry`, `tx_ex_def`, `tx_lcol` and `tx_giant`, and reads the
  counter register on `tx_coll_wrap` and `tx_defer_wrap`. **Established.**
- **`tx_empty`** is never enabled by IRIX, and no shipped software reads it. **Unknown** when it fires beyond its name (ring
  consume index reaches produce index is the obvious reading, **inferred**).
- **`ETCDC`** is read by IRIX at reset and on the two wrap interrupts, and the counts are added to running totals, which
  only works if a read clears it (**inferred** from that use; the Linux driver reads it with the comment "clear on read" at reset and adds its collision field into its statistics on the wrap interrupt, `ioc3-eth.c` lines 293 and 731). The write response is **unknown**.
- **`ETCDC` and `EBIR` while the MAC is stopped.** IRIX 6.5.30's register diagnostic resets MAC control, polls for arbiter idle,
  writes control zero and only then tests these two offsets, with aligned 32-bit writes, one comparison read and a restore
  of the saved value on both return paths. No read between the write and the comparison consumes the counter, and the
  instruction windows read show no separate MAC test-enable step (software expectation). The Linux header (`db2ddb871435`,
  `arch/mips/include/asm/sn/ioc3.h`) puts the four MAC enables at MAC control bits 13 to 16 (transmit DMA, transmit, receive
  DMA, receive) and reset at bit 31; its `ETCDC` fields cover all 32 bits and its four `EBIR` fields cover bits 4:0, 12:8,
  22:14 and 31:23, a union of `0xffffdf1f`. Neither that mask nor the diagnostic's readback shows that silicon stores a write.
  **Unknown:** whether either register is writable with the MAC stopped, whether a write to `ETCDC` loads the counter or
  clears it, the reset values, how the counters increment, and how the `EBIR` positions move during active DMA. A matching
  IOC3 specification, or a write and readback on a quiescent chip, would settle them.

## Multicast hash filter (established)

`EHAR_H:EHAR_L` is a 64-bit filter, one bit per hash index 0 to 63; index n is bit n of the 64-bit value (`EHAR_L` bits 31:0
are indexes 0 to 31, `EHAR_H` the rest). Software hashes each multicast destination address and sets that bit; writing all
ones accepts every multicast. The hash, as IRIX and the public Linux driver both compute it:

1. Run the standard Ethernet CRC-32 (reflected, polynomial `0xEDB88320`, register initialised to all ones, bytes in wire
   order, bits of each byte least significant first) over the six address bytes, with no final inversion.
2. Take the low six bits of the register and reverse their order. The result is the index.

Test vectors (computed from the IRIX routine and checked against `~crc32()` of a second implementation):
`ff:ff:ff:ff:ff:ff` gives 63 (`EHAR_H` bit 31), `01:00:5e:00:00:01` gives 31 (`EHAR_L` bit 31), `33:33:00:00:00:01` gives 62
(`EHAR_H` bit 30). That the chip's receive side uses the same function is **inferred** from both drivers relying on it; the
two byte-order arrangements of the filter registers are the drivers' (IRIX builds `EHAR_L` from the first four bytes of its
little-endian vector). Individual-address filtering uses `EMAR_L` (address bytes 0 to 3, first byte in the least significant
position) and `EMAR_H` (bytes 4 and 5). **Established**, driver source.

## Bring-up order (established, IRIX 6.5.7 source; the 6.5.30 object's stores agree wherever the chip page lists them)

1. Reset: write `rst` alone to `EMCR`, read it back, poll `arb_diag_idle` (bit 21) with a one-microsecond delay per try, bounded by a wall-clock limit of about two seconds in the 6.5.7 source and by 1,000,000 tries (about one second) in the shipped 6.5.30 object, then write 0 to
   `EMCR`, then write 0 to `ETCIR`, `ERCIR`, `ETPIR`, `ERPIR`. The driver says the last four stores follow an erratum in the
   4.4 specification.
2. Program `ETCSR` (inter-frame gaps for the duplex in use), `ERSR` (random seed), `ERBAR`, `ERCSR`, `ERTR`, `EMAR_L` then
   `EMAR_H`, `EHAR_L` then `EHAR_H`, the receive ring base low then high, the transmit ring base low then high, then OR the
   ring-size bit into `ETBR_L`.
3. Write `EMCR` with duplex, promiscuous, pad enable, the receive offset and the buffer-RAM bits, and **neither DMA nor MAC
   enable**. Write `EIER`.
4. Post receive buffers, write `ERPIR` with the arm bit and the new produce index, then OR `txen`, `txdmaen`, `rxen` and
   `rxdmaen` into `EMCR` in one store. The MAC is live from that store.

Buffer RAM size is probed once at attach, before step 1: the driver sets `rampar` and `bufsiz`, writes a pattern at the start
of the buffer RAM window and its complement 128 KB in, and drops `bufsiz` (64 KB part) if either word fails to read back in its
low 16 bits. The result is kept and ORed into every later `EMCR` write in step 3.

The PHY is reset with GPIO pin 5 before the first MII access (chip page). **Unknown:** whether the chip requires
`ETCSR` or the ring bases to be written in this order; no source says it does.

## Sources

IRIX 6.5.7 public source: the installed IOC3 header (register layouts, bit names, descriptor and buffer structures) and the
Ethernet driver (`ef_ioc3init`, `ef_ioc3reset`, `ef_transmit`, `ef_recv`, `ef_intr`, `ef_lafhash`, `ef_fill`); IRIX 6.5.30
`if_ef.o` for the constants named above; Linux `drivers/net/ethernet/sgi/ioc3-eth.c` at `db2ddb871435` for the hash, receive
offset and `ERTR` value; OpenBSD `sys/arch/sgi/dev/if_iec.c` at `2df91d80c10` for the receive-timer intent.
