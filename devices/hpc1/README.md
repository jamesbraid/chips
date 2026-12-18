# HPC1: the Indigo's peripheral controller

The first-generation peripheral controller (HPC1, and the HPC1.5 revision) of the SGI Indigo, on both the R3000 board (IP12) and the R4000
board (IP20). It moves data between main memory and the Ethernet, SCSI and parallel-port channels and the DSP audio block, and it
decodes the peripheral windows behind it: the Ethernet chip, the WD33C93 SCSI chip, the Z85C30 serial chips, the real-time clock, the
interrupt controller, the boot PROM and the DSP SRAM. It holds the one-byte register that bit-bangs the serial EEPROM. The register
map is in [registers.md](registers.md) and [registers.toml](registers.toml). Labels as in [AGENTS.md](../../AGENTS.md), with **software expectation** for what a shipped object, PROM, header or driver does or assumes (no HPC1 specification is held, so only the EEPROM data sheet gives **established** facts), then **inferred** and **unknown**.

Also searched as: HPC1, HPC1.5, HPC 1, Hollywood HPC, Indigo HPC, IP20 HPC, IP12 HPC, `hpc1.h`, peripheral controller, Ethernet DMA, `par_ctrl`, endian register `+0xc0`.

Not in this page: the internals of the Ethernet chip ([seeq_8003](../seeq_8003/README.md)), the WD33C93, the Z85C30, the real-time
clock, the interrupt controller and the DSP firmware interface. This page records only what the HPC1 wires to them.

## Short answers

- **Receive descriptor, what the chip writes back.** The IRIX driver expects the HPC, on a completed frame, to clear word 0 bit 31 (the "receive owned" flag the
  driver set when it armed the descriptor) and to replace bits 12:0 with the count of buffer bytes left unused; which bit the HPC itself clears is unknown (descriptor format section); the next frame
  uses the next descriptor, whose count the driver has already re-armed, so the chip never reloads a count itself. The driver's frame
  length is the armed count minus the remaining count minus 3. Bit 31 of word 1 is end of chain (the IRIX header's `r_eor` on receive, `eox` on transmit and SCSI). Detail:
  [receive descriptor lifecycle](../../platforms/ip20/ethernet.md#receive-descriptor-lifecycle). The owner test is on bit 31 for IRIX and on bit 30 for NetBSD (next bullets). **Software expectation**
  (IRIX Ethernet driver's receive loop and re-arm, read in 6.5.7 source and the 5.3 and 6.5 objects); the chip-side write is the
  software expectation, never seen on hardware.
- **Receive count `0x5ed` against the armed `0x632`.** They are two different driver constants, not one number minus another. Each is the
  most bytes the receive DMA may write into one armed buffer. The boot PROM arms 1514 + 3 = 1517 (`0x5ed`) bytes; the IRIX kernel arms 1514 + 8 + 64 = 1586 (`0x632`), with 8 and 64 bytes of
  extra room beyond the 1514-byte frame. Under IRIX a received frame's length is `0x62f` minus the remaining count. **Software expectation.**
- **Transmit descriptors are never written by the chip.** The driver sets word 0 bit 30 (its own "posted" flag) when it queues a
  frame and clears it when it reclaims; word 0 bit 31 is end-of-packet, bit 15 interrupt-when-done, and word 1 bit 31 end-of-chain,
  which the driver leaves set on the last queued descriptor and clears on the old tail when it chains a new frame. After a chain
  ended at an end-of-chain descriptor the channel stops; software restarts it by writing the first new descriptor's physical address to
  `+0x10`, `+0x20` and `+0x24` and then `0x400000` to `+0x34` (only when `+0x34` bit 22 reads clear). The channel does not restart by
  itself. Descriptors after the end of chain are ordinary unposted ring members: the driver never relies on the chip prefetching
  them. Detail: [transmit descriptor lifecycle](../../platforms/ip20/ethernet.md#transmit-descriptor-lifecycle-and-ring-wrap). **Software expectation** for what the driver
  does; that the chip does not prefetch or write them is **inferred** from the driver never depending on either.
- **Which bit completes a descriptor.** The IRIX driver tests receive word 0 bit 31 to see whether the chip has finished with a
  descriptor (the public NetBSD driver tests bit 30; the IRIX header, the 6.5.7 receive loop and the re-arm sequence all use bit 31).
  **Software expectation** for IRIX.
- **Serial controller registers (IP20, IP12).** Z85C30 chips at `+0xd00`, `+0xd10`, `+0xd20`: channel B control at byte `+3`, B data
  `+7`, A control `+0xb`, A data `+0xf` of each block, one byte per 32-bit word in the least significant lane. Interrupts of all
  of them are OR-ed into INT2 local source 5 (bit 5 of the first local status register). The baud-rate generator input is 3.672 MHz (software expectation, from the time-constant formula); which chip pin carries it, and whether PCLK is the same clock, is unknown (see the serial section). See
  [serial windows](#serial-windows-keyboard-and-mouse-clock) and the [Z85C30 page](../z85c30/README.md). **Software expectation.**
- **DSP side of the DMA registers (`+0x180` to `+0x1b4`).** Count in 32-bit DSP words (16 bits wide), memory address 28 bits
  of byte address split over `+0x184` (15:0) and `+0x188` (27:16), start word in the DSP's SRAM view at `+0x18c`, `1` or `3` at
  `+0x190` to start host-to-DSP or DSP-to-host. Folded mode (bit 2) is never used by shipped code: **unknown**. The counter at `+0x194` is a read-only 24-bit
  free-running counter whose rate no source states (**unknown**; the diagnostics' comment calls it the GIO bus clock; the R3000 kernel assumes 33.3, 25 or 30 MHz by graphics board, below, **inferred**).
  `+0x1b4` is written `0x4100` by the DSP programs, fields **unknown**. Detail:
  [the DSP-side register table](../../platforms/ip20/audio-microcode.md#the-hpc1-interface-as-the-dsp-programs-use-it). Grades as there.
- **IP12 (R3000 Indigo) against IP20.** The DSP register block, the handshake pair `+0x198` and `+0x1a0` and the DSP interrupt (INT2 local 1 bit 4) are the
  same in both boards' headers and both `hdsp` driver objects. Differences are the endian byte (`+0xc3`: the R3000 kernel
  probes for it with a bus-error watch and sets only bits 4:1, never bit 0) and the interrupt controller's port register at `+0x1df`.
  The counter `+0x194` is read by the kernel only as a cycle counter; its rate and whether a pre-1.5 part has the handshake pair are
  **unknown**. See [IP12 differences](../../platforms/ip12/README.md#differences-by-device) and
  [IP12 audio](../../platforms/ip12/audio.md#the-hpc1-dsp-block-against-the-r4000-boards).
- **Another reader of the DSP revision word (SRAM word 1)?** None among the held PROMs, kernels and drivers: the PROM's audio probe reads it,
  and so does the kernel's hardware-inventory path from the PROM's saved node, not from the SRAM. **Software expectation** (absence in the objects read).

## Evidence and its limits

- **No HPC1 specification is held.** The HPC3 specification is a different part; the HPC1 differs in descriptor word order,
  flag bits, register map and control bits (table below), so it supplies nothing here except as a hint.
- **Shipped IRIX 6.5 IP20 objects** read in full where cited: the kernel object `kernel.o` (`mlreset`, `get_nvreg`, `set_nvram`, the
  checksum routine, `wd93_go`, `wd93dma_flush`, `board_rev`, `lcl_intrd`), the Ethernet driver `if_ec2.o` (`ec_init`, `ec_reset`,
  `seeq_init`, `ec_transmit`, `if_ecintr`, `ec_watchdog`, `idbg_ec2_dump`), the SCSI driver `wd93.o`, the parallel driver `hpcplp.o` and the
  serial driver archive `sduart.a`. Addresses below are object-relative (for example `if_ec2.o+0x5c8`). Not a single object accesses
  the DSP register block at its own HPC offsets other than by pointer, so those registers stay inferred.
- **The shipped developer headers** (IP20 board header, HPC1 header, NVRAM header). They name the registers and the descriptor
  bitfields; each is read as a software expectation (never hardware-established) and checked against object code where the table says so.
- **Indigo PROMs.** IP20 4.0.5D Rev A (070-8116-004) was disassembled over the whole image; the 4.0.5G Rev B image (070-8116-005, sha256
  `ae35c097...`) was read later, so a PROM address below is a 4.0.5D address unless it is marked 4.0.5G. The 4.0.5D against 4.0.5G comparison is in the
  cross-check section at the end. The
  IP12 images 070-8086-002 and 070-8088-xxx (4.0.1 Rev C) were scanned for the accesses they make to the HPC1 window.
- **Public drivers.** NetBSD sgimips (`hpcreg.h`, `hpc.c`, `if_sq.c`, `sqvar.h`, `haudreg.h`) is level 3 and agrees with the IRIX objects wherever
  both are read. NetBSD's offsets for byte-wide devices are not raw addresses (its `wdsc.c` says so, and it attaches the WD33C93 of the
  IP12 at `0x11f` where the IRIX header and both PROMs use `0x122`): never take a byte-device offset from it.
- An independent emulator model of the HPC1 was read as a cross-check only; nothing below rests on it.
- Nothing was measured on a board.

## Which parts shipped

| Item | Finding | Label |
|---|---|---|
| IP20 on-board HPC | One at physical `0x1fb80000`. Up to two more at `0x1fb00000` and `0x1f980000` in GIO slots; the header says "may not be present". | software expectation (shipped header; `if_ec2.o` probes three slots) |
| IP20 revision | The IP20 PROM reads the endian register at `+0xc0` as its first HPC access and the header names its bits 7:6 the revision, "01 for HPC1.5". The PROM never reads the revision bits. An OpenBSD boot log of an R4000 Indigo (published console capture, OpenBSD 5.1 on a 100 MHz R4000, imc revision 1) prints "SGI HPC1 (onboard)", from a driver that prints ".5" when it reads revision 1 in bits 7:6 of the endian register and "HPC1" when the read fails or reads anything else. So that board's on-board part was not an HPC1.5 by that test; whether it lacks the register or reports another revision is not visible. | the log line: observed; "this IP20 board's part is an HPC1": inferred; whether any shipped IP20 carries an HPC1.5: **unknown** |
| IP12 on-board HPC | At `0x1fb80000` too (Hollywood HPC-1 in the header comments). A NetBSD 2.0 boot log of an R3000 Indigo prints "SGI HPC1" (no ".5"). The 4.0.1 Rev C image 070-8088-xxx stores zero to `+0xc0` once at start-up (`0xbfc0022c`); image 070-8086-002 never touches `+0xc0`. | the log line: observed; PROM accesses: software expectation; reading the PROM difference as a part difference: inferred |
| Second and third HPC | The kernel's Ethernet driver reaches a unit in a GIO slot through `setgiovector` and the on-board one through the local interrupt vector (`if_ec2.o+0x2e0`, `+0x31c`). | software expectation |

The revision values in the IRIX header (bits 7:6 = 1 for the 1.5) and NetBSD's (`HPC1_REV15`) agree. HPC1.5 hardware is documented on GIO option
boards (the public driver comment lists "additional HPC1.5" parts in slots 0 and 1 of the Indigo and Indy). How the revisions differ beyond
the endian register is **unknown**. A model that identifies as an HPC1 (no endian register effect) matches both public boot logs.

**What the IRIX 5.3 R3000-board kernel does with `+0xc3` and `+0x194` (read in full, 2026-11-27; detail on the [IP12 platform page](../../platforms/ip12/README.md#differences-by-device)).** The kernel does not assume the endian register exists: `set_endianness` byte-stores zero to `+0xc3`, then watches Cause bit 15 (the PIC1 bus-error line) for up to 100 polls; a raised line means no register (the first-generation part), and a little-endian kernel then byte-swaps DMA in software (`needs_dma_swap`). Where the register answers, it ORs `0x1e` (little-endian kernel) or clears bits 4 to 1 (big-endian) and leaves bit 0 and the revision bits alone, unlike the R4000 kernel's `0x1f` and `0xe0`. This is the one IP12 difference found in the endian byte; a model of an HPC1 without the register must make the store raise the bus-error interrupt. The counter at `+0x194` is read by the R3000 kernel as its cycle counter (24 bits, counting up; the kernel's period is 30030 ps (33.3 MHz) with no graphics board or one LG1, 40000 ps (25 MHz) with a GR2 or two or more LG1, and 33333 ps (30.0 MHz) with a GR1, taken to be the GIO clock; inferred), which the R4000 kernel does not use. **Software expectation** [binary] for the accesses; the rate and the register's presence on a given HPC1 revision are inferred and unknown.

**What the R3000-board PROMs (4.0.1 Rev C, Rev D and 070-8086-002) do with `+0x194`, `+0x1f0` and `+0xd2b` to `+0xd37` (read 2026-11-27; addresses and the divisor they feed are on the [IP12 platform page](../../platforms/ip12/README.md#prom-delay-calibration-and-the-divisor-at-0x3809d4)).** No image touches `+0x190` to `+0x197`: the PROM's delay calibration uses INT2's 8254 counter 2 (`+0x1fb` data, `+0x1ff` control), not the cycle counter. Three byte stores `0x02`, `0x42`, `0x42` go to `+0x1f0`; that is inside the window but is no HPC1 register, it is byte lane 0 of the first word slot of the 8254 block (counter 0's data port is on lane 3, `+0x1f3`), and what the stores do on the IP12 board is **unknown**. They are the same three bytes the IRIX 6.5.7 Indigo PROM source writes to the 8254 control port in its INT2 initialisation (`init_int2`: counter 0 select with mode 1, counter 1 select with mode 1, then, by a slip in the source that reuses counter 1's byte, `0x42` again for what is meant to be counter 2), which the source comments as disabling the 8254 timer (**software expectation**, source). The read/write field of each byte is 00, which on a standard 8254 is a counter latch command, not a mode set, so the comment's effect is not achieved (**inferred**; see the [INT2 page](../int2/README.md)). In that source the control port is the fourth byte lane (`+0x1ff`), as in the 4.0.5G binary; Rev C stores them at lane 0, where no 8254 line is, so they most likely reach no chip (**inferred**). A model may ignore them. Byte zero stores to `+0xd33` and `+0xd37` clear the two slots of the fourth 16-byte block, the headphone gain converters (**software expectation**: the Indigo R3000 PROM's HPC initialisation names them the left and right headphone converters, "turn off" each by a byte store of zero, left at the block's first word and right at its second; IRIX 6.5.7 source, the IP20 header's headphone-converter definitions and the PROM's `init_hpc`). At run time the kernel never addresses them; the audio DSP sets them from the volume the host leaves in the DSP's communication area (**software expectation**, comment in the PROM's boot-tune code: the DSP "will use it as the setting of the left and right headphone and speaker gain" converters), and the DSP reaches them over the peripheral bus. And `+0xd2b` is channel A's control port of the third Z85C30: pointer 9 with `0xc0` (write register 9, hardware reset) then pointer 5 with `0` (write register 5, transmitter and modem outputs off). **Software expectation** [binary] for the accesses; the effect of the lane-0 stores is unknown.

## Address window

One HPC1 window is 0x80000 bytes. Registers are 32-bit slots; a one-byte or two-byte register uses a lane of its slot. The IRIX header
gives two addresses for the same register, one per CPU byte order, and they name the same lane: for example the auxiliary byte is `+0x1bf`
big-endian and `+0x1bc` little-endian (bits 7:0 of the word at `+0x1bc`), the WD33C93 address port is `+0x122` and `+0x121` (bits 15:8 of
`+0x120`), and the parallel status is `+0x135` and `+0x136` (bits 23:16 of `+0x134`). Hence [registers.md](registers.md) lists words and
names lanes in field bits. **Software expectation** (header, both orders; kernel and PROM use the big-endian addresses).

| Offset | Block | Label |
|---|---|---|
| `+0x00` | window base, probed for presence | software expectation |
| `+0x08` to `+0x5c` | Ethernet transmit and receive DMA | software expectation for the named ones, see below |
| `+0x88` to `+0x9c` | SCSI DMA channel | software expectation |
| `+0xa8` to `+0xbc` | parallel-port DMA channel | software expectation |
| `+0xc0` | endian and revision | software expectation |
| `+0x100` to `+0x11c` | Ethernet chip, eight registers at stride 4 | software expectation |
| `+0x120`, `+0x124` | WD33C93 address and data ports | software expectation |
| `+0x134` | parallel status/remote byte | software expectation |
| `+0x180` to `+0x1b4` | DSP interface | inferred (header only) |
| `+0x1bc` | auxiliary byte: console LED, serial EEPROM | software expectation |
| `+0x1c0` to `+0x1ff` | interrupt controller and 8254 timer window | software expectation; the registers belong to the interrupt controller |
| `+0xd00` to `+0xd2f` | three Z85C30 serial blocks of 16 bytes | software expectation |
| `+0xd30` to `+0xd3f` | fourth 16-byte block: the two headphone gain converters at `+0xd30` and `+0xd34` | software expectation |
| `+0xe00` to `+0xe7f` | real-time clock, one byte register per word | software expectation |
| `+0x50000` | board revision word (physical `0x1fbd0000`) | software expectation that it is read; that the HPC itself decodes it is unknown |
| `+0x60000` to `+0x7ffff` | DSP SRAM, 24-bit words in 32-bit slots, 128 KB | software expectation (header, PROM load routine) |
| PROM at `0x1fc00000` | the boot PROM follows the window | software expectation |

Absent controllers must fail a guarded access: the kernel Ethernet driver does a guarded write of `0xaaaa` to `+0x10` of each slot
before it attaches (`wbadaddr_val`, `if_ec2.o+0x2ec`), and the parallel driver a guarded word read of `+0x00` (`badaddr`, `hpcplp.o+0x1ec0`).
**Software expectation.**

## Endian and revision byte (`+0xc0`)

Bits 0 to 4 give the byte order of the CPU and of each channel's DMA, one bit each: CPU, Ethernet, SCSI, parallel, DSP (bit set means
little-endian). Bits 7:6 are the revision. The kernel sets all five bits for a little-endian kernel (OR `0x1f`) and clears them (AND
`0xe0`) for a big-endian one. The kernel and PROM both do this as a byte access at the big-endian address `+0xc3` inside a guarded store
(`kernel.o` helper at `+0x2338`, called from `mlreset`; PROM `0xbfc08e00`, helper `0xbfc2a5b0`). **Software expectation.** The PROM's guard is itself
a byte store of **zero** to `+0xc3` (`0xbfc2a5b0` with size 1; it returns 0 when no bus error came back), made before the read-modify-write. A
byte store to `+0xc3` must therefore not fault, and a model that keeps bits 7:6 read-only sees them survive that zero store. The PROM never
compares anything read from `+0xc0` to a value, so no particular read value is required, only that the word read at `0xbfc003fc` does not fault. The IP20 PROM's first access
(`0xbfc003fc`, before it touches memory) reads the word and, if bit 0 is set, stores zero, so that every channel is big-endian even when the
CPU came out of reset little-endian. **Software expectation.** Reset value, and whether bit 0 is a read-only strap or a writable bit that the zero
store clears, are **unknown**; the word-wide store implies that bits 7:6 also take the zero, so a model should keep the revision bits
read-only. **Inferred.**

QEMU qtest hooks: a write of `0x1f` to `+0xc0` and a read back; a write of zero followed by a read; that bits 7:6 survive a zero store
(inferred: read-only revision).

## Descriptor format and byte order

The descriptors are chained in main memory, each in a 16-byte slot in the kernel and 4.0.5G (4.0.5D packs SCSI entries 12 bytes apart, below). The HPC reads three words; the fourth word is software storage (the IRIX
Ethernet driver keeps the owning mbuf pointer there, the SCSI driver keeps a physical address for memory above 128 MiB). All words are
32-bit and are in the byte order that the endian register selects for the channel (the header declares the same bitfields twice, once per
byte order, so the field positions below are the positions in the 32-bit value, not in memory bytes). **Software expectation** (header).

The SCSI descriptor stride is a software choice: the 4.0.5D PROM places entry n at 12 times n bytes (`0xbfc27638`), while 4.0.5G (`0xbfc2d1a8`) and the
kernel (`wd93_go`) use 16 times n. Both PROM routines read here; the kernel figure is recorded on the [WD33C93 page](../wd33c93/README.md). The HPC follows each entry's next-pointer word, so a model must not assume a size. **Software expectation** for the two PROMs.

**HPC1 puts the flags and byte count first and the buffer address second.** The HPC3 does the opposite. NetBSD's header says so and the IRIX
Ethernet driver agrees: its ring set-up (`if_ec2.o+0x654`) writes the size and flags into word 0 and the physical buffer address into word 1.
**Software expectation.**

SCSI and parallel descriptor (header bitfields, kernel flush routine `kernel.o+0x4790`, which masks the count with `0x1fff`, the buffer with
`0x0fffffff`):

| Word | Bits | Meaning | Label |
|---|---|---|---|
| 0 | 12:0 | transfer byte count, at most 8191 | software expectation |
| 1 | 31 | end of chain (`HPC1_EOX_VALUE` is `0x80000000`) | software expectation |
| 1 | 30:28 | unused | software expectation (header: fill) |
| 1 | 27:0 | buffer physical address, 256 MiB reach | software expectation |
| 2 | 27:0 | next descriptor physical address | software expectation |
| 3 | all | software only | software expectation |

Ethernet descriptor (`ENET_DESC_W0` to `W2` in the register file): same address fields as the SCSI one. Word 0 flags as NetBSD names them, for both
directions: bit 31 end of packet, bit 30 ownership, bit 15 interrupt when finished, 12:0 count. The IRIX header names the bits per direction. Transmit: bit 31
end of packet (`x_eoxp`), bit 30 in use (`x_inuse`), bit 15 interrupt (`x_xie`). Receive: bit 31 is the receive-owned flag (`r_rown`) and bit 30 is unnamed. So the
receive owner test is on bit 31 for IRIX and on bit 30 for NetBSD. A receive descriptor is posted with end-of-packet, ownership and interrupt all set
and the buffer size in the count (NetBSD `SQ_INIT_RXDESC`; IRIX `ec_reset` sets bit 31 and the size `0x632`). The last descriptor of a
queue has bit 31 set in **word 1** (end of chain). The IRIX receive path treats a clear bit 31 in word 0 as "frame received"; the NetBSD path
treats a clear bit 30 as "frame received"; the IRIX transmit path treats a set bit 30 as "still queued". So the bits are software expectation as
flags and their hardware set and clear rules are **inferred only**: which bit the HPC clears on completion, and whether it writes the
unused count back over the size field, is **unknown**; it is settled by an HPC1 specification, or by dumping a receive descriptor from memory after a frame on a board. For receive, a model should clear
both bit 31 and bit 30 of word 0 and write the remaining count into bits 12:0, which satisfies both public drivers and the PROM; this is an
approximation, not a fact. For transmit the model must **leave the descriptor untouched**: the IRIX driver sets bit 30 itself when posting
and clears it itself when reclaiming, and stops reclaiming (and never frees a slot) if it finds the bit clear on a descriptor it has not
reclaimed; NetBSD states that the HPC1 does not tag sent descriptors. The transmit pointer registers and the whole lifecycle are on
[the Indigo Ethernet page](../../platforms/ip20/ethernet.md#transmit-descriptor-lifecycle-and-ring-wrap).

Both drivers pass physical addresses with bits 31:29 clear (`and 0x1fffffff`, `if_ec2.o+0xf8`) and keep the top nibble of word 1 for the flag
that they set separately (`and 0xf0000000` at `if_ec2.o+0x1ac`). Whether memory above 128 MiB is reachable at all is **unknown**; the SCSI
driver bounces transfers through low memory when more than 128 MiB is installed (header comment on the fourth word) and the IP20 PROM page
lists the same limit.

QEMU qtest hooks: build a two-descriptor chain, write the first descriptor's address to the next-descriptor register, set the channel's start
bit, check both buffers are consumed, the end-of-chain flag stops the channel and the active bit reads back zero.

### How the HPC1 differs from the HPC1.5 and the HPC3

| | HPC1 / HPC1.5 | HPC3 | Label |
|---|---|---|---|
| Descriptor word order | flags and count, then buffer, then next | buffer, then flags and count, then next | software expectation (NetBSD header, IRIX driver) |
| Byte count width | 13 bits (`0x1fff`) | 14 bits (`0x3fff`) | software expectation |
| End-of-chain | bit 31 of the buffer word | bit 31 of the flags word | software expectation |
| Receive/transmit flags | end-of-packet 31, own 30, interrupt 15 | end-of-packet 30, interrupt 29, transmit-done 15, own 14 | software expectation |
| SCSI control | reset 0x01, flush 0x02, direction 0x10, start 0x80 | irq 0x01, endian 0x02, direction 0x04, flush 0x08, active 0x10 | software expectation |
| Ethernet registers | 0x10 to 0x5c, in-window Seeq at 0x100 | separate channel pages, Seeq at 0x54000 | software expectation |
| Endian | one register for all channels (HPC1.5; HPC1 revision 0 unknown) | per-channel bits | inferred for HPC1 |
| Between HPC1 and HPC1.5 | the 1.5 adds the endian register and revision field; nothing else is known | | inferred |

## Ethernet DMA

Registers and bits are in [registers.md](registers.md). The names come from the register dump routine in the IRIX Ethernet driver
(`idbg_ec2_dump`, which prints twenty-two registers in an order that fixes their offsets: the dump reads `+0x08` through `+0x5c` then
`+0x118` and `+0x11c` against the label strings in order). **Software expectation** for every offset; the meaning of `xcount`, `cxbp`, `xpntr`, `xfifo`,
`rcount` and the two FIFO ports is **unknown** (nothing writes them).

Sequence that the IRIX driver issues, which is what the receive and transmit channels must support:

1. `ec_reset` (`if_ec2.o+0x574`): writes zero to `+0x38` and `+0x34` (stop both channels), writes 7 to `+0x3c` (reset the chip and the channel,
   clear any interrupt, and set bit 2), waits 10 microseconds, writes 4 (out of reset, bit 2 still set). Bit 2's meaning and polarity are **unknown** (IRIX leaves it set after reset, NetBSD writes 3 then 0 and leaves it clear; the public header calls it loopback enable); a test frame sent on a board with the bit each way would settle it. See the registers page.
2. `seeq_init` (`+0x35c`): station address bytes one per slot at `+0x100`..`+0x114` (each store a word, byte in bits 7:0), the transmit
   command at `+0x11c`, the inter-packet gap value at `+0x108`, and `0x01000000` to `+0x2c` to disable the receive interrupt delay. The writes
   to the chip window are word stores and each store reaches one chip register.
3. `ec_init` (`+0x0`): stores the physical addresses of the transmit descriptors to `+0x20` and `+0x10` and of the receive ring to `+0x54` and
   `+0x50`, writes the receive command to `+0x118` (a mode byte of `0x40`, `0x80` or `0xc0`, ORed with `0x3e`), starts the receiver with `0x4000`
   to `+0x38`, then writes the receive command again with bit 0 also set (`0x3f`).
4. Transmit (`ec_transmit`): writes the queue head to `+0x10`, `+0x20`, `+0x24` and starts transmit by writing `0x400000` to `+0x34`.
5. Interrupt (`if_ecintr`): reads `+0x3c` bit 1 (pending), reads `+0x38` and `+0x34` for the channel state, acknowledges by writing 6 to
   `+0x3c` (clear interrupt, bit 2 kept set), clears a receive overflow by writing 12 (`0x0c`), and sets `+0x2c` to its delay value.

The kernel and the PROM write the same registers at the same offsets. The PROM's reset writes 5 to `+0x3c` where the kernel writes 7 (the PROM sets
reset and bit 2, without clearing an interrupt). **Software expectation.**

**Unknown:** what `+0x34` and `+0x38` return above the channel bit (public drivers and the dump treat them as the Ethernet chip's status
shifted up; no decision of the IRIX driver depends on it); whether `+0x2c` counts anything the model needs; the effect of reading `+0x3c`. An HPC1 specification, or reads of those registers around a transfer on a board, would settle them.

QEMU qtest hooks: write 7 then 4 to `+0x3c` and read bit 1; start a receive with a descriptor ring and a frame injected on the chip side;
`+0x34` bit 22 reading one while a transmit is queued and zero after.

## SCSI DMA channel and the WD33C93 window

The IRIX driver (`wd93_go`, `kernel.o+0x4550`) loads the physical address of the first descriptor into `+0x90` and then writes `+0x94`: `0x90` for a
transfer to memory, `0x80` for a transfer to the device. The channel then follows the chain by itself. **Software expectation.** To finish or to cut
a transfer short, `wd93dma_flush` (`kernel.o+0x46e4`) sets bit 1 (flush) with a read-modify-write and polls the control register until bit 7 reads
zero, 512 times at most, before it reads how much was moved from the descriptors; the PROM's version prints "SCSI DMA in progress bit never cleared" if
the poll runs out. A bus reset writes 1 to `+0x94`, waits 25 microseconds and writes zero (`kernel.o+0x4500`). The PROM does the same in
its flush routine (`0xbfc27794`) and clears the control register at `0xbfc00974`. **Software expectation.**

A descriptor moves at most 8191 bytes (13-bit count). The flush routine walks the chain in 4096-byte steps when it works out how much was
moved (`kernel.o+0x47b8` to `+0x48b0`), so the driver evidently builds descriptors per page; that is **inferred** from the walk, the builder was not read.

The WD33C93 chip registers are reached through two 32-bit slots: the address port at `+0x120` and the data port at `+0x124`, both on the 15:8 byte lane
(IRIX header addresses `+0x122`, `+0x126`). The PROM power-on test (`0xbfc02960`) writes 0x17 to the address port, then 0x02, then 0xa5 to the data
port and reads it back, expecting the same value. **Software expectation.** The chip's own registers are not covered here.

Interrupt: the SCSI chip's interrupt line goes to the interrupt controller as local source 2; HPC1 itself raises none for SCSI. **Software expectation**
(`wd93_init`, `setlclvector(2, wd93intr)`).

The FIFO pointer and the FIFO port. `wd93dma_flush` reads `+0x98` as a halfword and takes bits 22:16 as the bytes left in the channel FIFO. If
that count is one to three, it reads one word at `+0x9c` and copies the bytes out of it; otherwise it runs the flush above. No store to either
register appears in the kernel's DMA routines. **Software expectation** (IRIX 5.3 IP12 kernel, flush routine at `0x800062e0`, read in full). NetBSD's header
calls `+0x98` the DMA configuration and `+0x9c` the device FIFO pointer; no NetBSD code reads or writes either, and the IRIX reads show a FIFO count
and a FIFO data port.

**Unknown:** the reset value of `+0x94`; whether the channel raises an interrupt of its own at end of chain (the driver takes completion from the
chip). Settled by an HPC1 specification, or by reading INT2 local 0 status after a SCSI transfer on a board with the chip's own interrupt masked.

QEMU qtest hooks: flush bit self-clears and start bit reads back; the address/data ports pass a byte to the chip model; `+0x94` write 1 resets
the chip.

## Parallel-port DMA

Offsets `+0xa8` to `+0xbc`, with the status byte at `+0x134`. The driver (`hpcplp.o`, `plp_dma` at `+0x1be8`) stores a placeholder to the byte
count and to the current pointer, writes the descriptor address to `+0xb0`, stores 1 (read) or 3 (write) into the status byte, and writes the
control register with `0x90` (port to memory) or `0x80` (memory to port). `plp_stop_dma` (`+0x1cd0`) reads bit 4 of the control register (direction); for a port-to-memory transfer it reads bits 22:16 of `+0xb8`
(bytes still in the port FIFO) and, when the count is one to three, reads the word at `+0xbc` and copies those bytes out by hand; otherwise it sets flush (bit 6) and polls bit 7 clear,
100 times at most, then clears bits 7:6. `plp_reset` (`+0x1ef0`) sets reset (bit 0), clears it, waits 400 microseconds,
clears the status byte, stores 3 into it and pulses soft-ack (bit 3). **Software expectation.** The port's interrupt arrives as local source 1.

**Strobe timing (software expectation).** The IRIX driver keeps a default word `0x7f702100` and ORs it into every write of the control register, so the full store is `0x7f702190` (port to memory) or `0x7f702180` (memory to port), the bare `0x90` and `0x80` above being the low byte. The header names the three seven-bit fields of that word: bits 30:24 strobe duty cycle (default `0x7f`), 22:16 leading edge (`0x70`), 14:8 trailing edge (`0x21`). The units are not stated anywhere held. The driver's own register structure comments `+0xb8` and `+0xbc` "unused", but its DMA-stop routine reads both (above): `+0xb8` bits 22:16 are the port FIFO byte count and `+0xbc` is read as a word of FIFO data when that count is one to three, as `+0x98` and `+0x9c` are for SCSI (**software expectation**, IRIX source).

**Unknown:** the strobe field units; the reset values (see [Open](#open)).

## DSP audio interface

The registers at `+0x180` to `+0x1b4` and the SRAM at `+0x60000` are the host side of the DSP56001 block. The register meanings are
**inferred** from the shipped header alone; the audio page [hollywood-dsp](../hollywood-dsp/README.md) lists them. What the IP20 PROM does is
**software expectation** from its code: at start-up it stores 9 (reset and 32K-word SRAM) to `+0x1b0` (`0xbfc0089c`), clears the two headphone gain
converters at `+0xd30` and `+0xd34`, and later (`0xbfc01f5c`) stores 1, writes -1 to SRAM word 0, copies two tables into SRAM (one at
`+0x68000`, one interleaved at `+0x78000`), stores 8 (run), waits 50 microseconds, reads SRAM word 0 under a 24-bit mask expecting 1 or 2 and
bit 7 of word 1 clear, then reports the low byte of word 1 as the audio revision (the `hinv` text "Iris Audio Processor: revision %d" prints the same value). That fixes the reset
and run handshake and nothing more. The first table is 1584 bytes (396 words) copied to `+0x68000` (`0xbfbe8000`); the second is 640 bytes
(80 pairs) whose first words continue at `0xbfbe8630` up to `0xbfbe876c` and whose second words go to the same offsets plus `0x10000` (`0xbfbf8630`
up to `0xbfbf876c`). Both PROMs hold identical table bytes and lengths, 24-bit values (`0x0008f4be` is a DSP56001 `movep` word), so the loops never store above
`0xbfbe876c` in the low bank. The pass criterion is exactly: after the `+0x1b0` store of 8 and a 50 microsecond wait, SRAM word 0 masked with `0xffffff` is 1 or 2 and bit 7 of word 1 is clear;
the audio revision is then word 1 masked with `0xff`, any other result is -1. A model without a DSP core must therefore make word 0 become 1 or 2 after the run store, or the PROM reports no audio.
The PROM also stores two words ahead of the tables: word 2 (from an environment variable, or 0 when the caller's first argument is 1) and word 3 (the caller's second argument). The DSP-to-host interrupt is local interrupt source 12 (`VECTOR_DSP`, header).

**Settled by the DSP programs** (see [the microcode page](../../platforms/ip20/audio-microcode.md#the-hpc1-interface-as-the-dsp-programs-use-it)): the units and widths of the DMA registers, the handshake and status behaviour and the mask polarity. **Still unknown:** folded mode (no program selects it), the burst register's fields, the counter's rate and the polarity of the interrupt configuration bits 7 to 9 (see [Open](#open)). Checked against the microcode, both host drivers and the public sources: miscellaneous bits 1 and 2 are never set by any program; the interrupt configuration register at `+0x1a8` takes `$61` or `$3e1` and, by the slot test's comment, a set bit means edge sensing for its status source; the details and the evidence are in [the microcode page](../../platforms/ip20/audio-microcode.md#folded-dma-mode-and-the-unexplained-hpc1-bits). The host driver objects are held (IRIX 5.3 `IP20boot/hdsp.o`, IRIX 6.5 `indigo_dd.o`): [the audio page](../../platforms/ip20/audio.md#irix-hdsp-driver-and-dsploader) records every register it touches (`+0x198`, `+0x1a0`, `+0x1a4`, `+0x1b0`) and that it never touches the DMA registers. The IP20 `kdsp` archive reaches no register.

## Serial windows, keyboard and mouse, clock

The four 16-byte blocks at `+0xd00`, `+0xd10`, `+0xd20`, `+0xd30` hold one Z85C30 each for the first three (control B at +0, data B at +4,
control A at +8, data A at +0xc, each in its own word with the byte in bits 7:0, so a big-endian access is at offset +3), and the fourth
block's two words are the headphone gain converters (`+0xd30`, `+0xd34`). **Software expectation** (header; serial driver port table in `sduart.a`
lists twelve addresses, `0xbfb80d03` to `0xbfb80d2f` by 4; the IP20 PROM table at `0xbfc44710` lists the same twelve). The interrupts of the
serial blocks are OR-ed into local source 5. The PROM's port table orders the channels block 0 A (`+0xd0b`, data `+0xd0f`), block 0 B (`+0xd03`, `+0xd07`), then B and A of
blocks 1 and 2, so control B is at `+0xd03`, data B `+0xd07`, control A `+0xd0b`, data A `+0xd0f` in each block (**software expectation**, `0xbfc44710` and `0xbfc4473c`). Clock: both the PROM (`0xbfc05b04`) and
`zduart.o mips_du_config` (`+0x42d4`) compute the baud-rate time constant as `(16*baud + 3672000) / (32*baud) - 2`, which assumes a 3.672 MHz input to the baud-rate generator
(**software expectation**; which pin of the chip carries it, and whether the chip's PCLK is the same, is **unknown**).

Which port is the keyboard and the mouse: the serial driver exports `du_keyboard_port` and `du_mouse_port`; the NetBSD driver attaches its
console to the block at `+0xd10` channel 1 and the blocks at `+0xd00` as the other serial ports on an IP20 and IP12 (boot logs for both). The
keyboard is channel A and the mouse channel B of the first block, the console and the serial connectors the second block ([IP20 serial page](../../platforms/ip20/serial.md), **software expectation** from `du_keyboard_port` and `du_mouse_port`). The PROM's early Z85C30 write (`0xbfc008e8`, 5 then `0x6a` to `+0xd0b`) is a chip matter, not an HPC1 one.

The real-time clock window at `+0xe00` is read and written as words (`kernel.o` time-of-day routine, `lw` and `sw` at `+0xe00` to `+0xe6c`). The PROM
tests two bytes at `+0xe57` and `+0xe5b` (it writes 0xa5 then 0x5a and compares) as a "RTC path test" (string in the PROM). **Software expectation.** The
clock chip's registers are not covered here.

## Auxiliary byte and the serial EEPROM

`+0x1bc` (byte at `+0x1bf` big-endian) drives a serial EEPROM, an FM93CS56 or compatible 2 Kbit part wired as 128 words of 16 bits. The part's own
specification is held: the Fairchild FM93CS56 data sheet, Rev. C.1 (July 2000); page numbers below are its own. That the Indigo board carries this part and
not a compatible one is **inferred**: every instruction the PROM issues matches this part's set and nothing else is known of the board (a board photograph or parts list would settle it). The four
wires are bits 1 to 4 and bit 0 is the part's PRE pin, shared with the console LED. IRIX names the bits `CONSOLE_LED`/`NVRAM_PRE` (0x01),
`CONSOLE_CS` (0x02), `SERCLK` (0x04), `CPU_TO_SER` (0x08) and `SER_TO_CPU` (0x10). **Software expectation** (header, kernel `get_nvreg` and `set_nvram`,
PROM routines `0xbfc2a7c8` to `0xbfc2b300`). Bit 4 (the part's DO output) is read-only.

**Cycle** (PROM `0xbfc2aa78`, `0xbfc2aac8`, `0xbfc2ab18`; kernel `+0x5364`, `+0x53e8`, `+0x5450`). All software expectation.

1. Start: keep bit 0, clear the others, set CS, set SK.
2. Instruction: shift a 16-bit word out MSB first for **11 bits**, one bit per cycle: set or clear DI, clear SK, set SK (the part latches DI on the
   rising edge). The word is `opcode | (address << 5)`. After the last bit, clear DI.
3. Read: for 16 bits, clear SK, set SK, then sample bit 4 and shift it in, MSB first. The part's dummy zero bit is skipped by the first
   rising edge. A word read leaves SK high.
4. Write: send write-enable `0x9800`, drop CS (clear SK, clear CS, set SK), start, send `0xa000 | (address << 5)`, shift 16 data bits MSB first,
   clear DI, drop CS, raise CS and poll bit 4 until it reads one (up to 200 reads, 100 microsecond apart, PROM `0xbfc2abcc`), drop CS, send
   write-disable `0x8000`.
5. End: clear SK, clear CS, set SK, with bit 0 restored to the caller's value. Every access saves bit 0 on entry and restores it on exit, and
   clears PRE for the whole cycle except the protect-register operations.

**Opcodes** (the `SER_*` and `SER_PR*` values of the NVRAM header). The data sheet's instruction table (page 5) lists ten instructions, each a start bit 1,
a 2-bit opcode and an 8-bit address field, with PRE low for the five memory instructions and high for the five protect-register ones. As the software
sends them, the instruction is the top 11 bits of the word:

| Instruction | Word | PRE | Data sheet fields |
|---|---|---|---|
| READ | `0xc000` | 0 | opcode 10, address `x` + 7 bits |
| WEN (write-enable) | `0x9800` | 0 | opcode 00, address 11xxxxxx |
| WRITE | `0xa000` | 0 | opcode 01, address `x` + 7 bits, then 16 data bits |
| WRALL (write-all) | `0x8800` | 0 | opcode 00, address 01xxxxxx, then 16 data bits |
| WDS (write-disable) | `0x8000` | 0 | opcode 00, address 00xxxxxx |
| PRREAD | `0xc000` | 1 | opcode 10, address don't care |
| PREN (protect-enable) | `0x9800` | 1 | opcode 00, address 11xxxxxx |
| PRCLEAR | `0xffff` | 1 | opcode 11, address 11111111 |
| PRWRITE | `0xa000` | 1 | opcode 01, address `x` + 7 bits (the first protected word) |
| PRDS (protect-disable) | `0x8000` | 1 | opcode 00, address 00000000 |

**Established** (data sheet page 5 for the encodings; PRCLEAR, PREN and PRWRITE are the cycle PROM `0xbfc2b130` issues, below). Further data sheet facts, all
**established**: the address MSB is don't care for READ, WRITE and PRWRITE and only 7 bits select a word (0 to 127; page 5); opcode 11 appears only as PRCLEAR, so the
part has no erase or erase-all instruction (page 5); WRALL is valid only after a PRCLEAR (page 6); PREN must come immediately before each PRCLEAR, PRWRITE or PRDS,
with write-enable set first (page 7); PRWRITE is valid only after a PRCLEAR (page 7); PRDS is the one-time permanent lock of the protect register and the PROM (whose only 0x8000 sends are write-disables with PRE low) never
issues it. The PROM routine at `0xbfc2b130` follows exactly that order: WEN with PRE low; PREN, PRCLEAR (`0xffff`) and a ready poll with PRE high; and, when its
argument is 1, PREN, PRWRITE at address 125 and a ready poll; then WDS with PRE low. It prints the two "did not complete" strings if a poll fails.
The data sheet also says every write-type instruction needs the PE pin high (page 6); the auxiliary byte has no PE bit and no held source drives it, so PE is
high whenever a write succeeds: a strap or a pull-up is the only reading that fits (**inferred**), and the board's actual wiring is **unknown** (route: a board photograph or the schematic).

**Timing:** software only; the PROM spaces the ready poll at 100 microseconds and nothing else is delayed (a model can take the part as
instant). The write itself completes when DO reads one. **Software expectation** as software behaviour. The data sheet gives the self-timed write (and PRCLEAR and PRWRITE)
a time of at most 10 ms (page 3, tWP), inside the PROM's 20 ms poll budget.

**What the part must do for the PROM and kernel to work** (from the PROM routines above, 4.0.5D and 4.0.5G identical, each point checked against the data sheet
page it cites, which makes the part's side **established**). Store values are the whole aux
byte with bit 0 (PRE) clear, bits 1 CS, 2 SK, 3 DI, 4 DO.

- **Start.** Stores `0x00`, `0x02` (CS rises with SK low), `0x06` (SK rises, DI is 0). That first rising edge carries DI 0 and is **not** the
  start bit: the part must ignore clocks until it sees DI 1 on a rising edge (page 5: any number of leading zeros may precede the start bit). A model that
  takes the first edge as the start bit mis-decodes every instruction. DI is latched on the rising edge of SK and DO changes on the rising edge (page 5).
- **Instruction bits.** Per bit: DI set (`0x0e`) or cleared (`0x06`) while SK is high, then SK low, then SK high. The part latches DI on the rising edge. 11 bits:
  start 1, two opcode bits, eight address bits (`0xc000` read, `0xa000` write, `0x9800` enable, `0x8000` disable with PRE clear).
- **Read.** After the 11th rising edge DO is 0 (the dummy bit, never sampled; data sheet page 6: a logical 0 precedes the 16 data bits). Then per bit the PROM does
  SK low, SK high, **then** samples DO: the first
  sample must be bit 15, so the first rising edge after the instruction moves bit 15 onto DO. 16 samples, MSB first. Off by one here gives
  `word >> 1` and a bad checksum. The PROM ends a read after one word; the part would carry on with the next word and no second dummy bit if clocked further
  (sequential read, page 6; no shipped code relies on it, but a model that wraps from word 127 to word 0 matches the part).
- **Enable.** `0x9800` then CS low sets write-enable, `0x8000` then CS low clears it (page 6 and 7). The part powers up write-disabled and stays enabled until a
  write-disable; reads do not depend on it. The PROM brackets every word write with both.
- **Write.** Instruction `0xa000 | addr << 5`, then 16 data bits the same way, DI cleared, then the end sequence (`0x02`, `0x00`, `0x04`:
  SK low, CS low, SK high). The word is committed by CS falling after the 16th bit. The PROM then starts a new cycle (`0x00`, `0x02`, `0x06`) and
  reads the aux byte at once: **bit 4 must read 1 there** (CS high, SK high, DI 0, no start bit seen yet). If it reads 0 the PROM waits 100
  microseconds and reads again about 200 times (about 20 ms), then gives up. The ready state must survive the SK rising edge of that start step.
  A part that finishes instantly satisfies this; a model that reports busy until a start bit arrives, or clears ready on the first clock, fails every write.
  Data sheet page 8 says a start bit (DI 1 on an SK rising edge) clears ready and that CS can then be brought low to reset the part; it does not say whether CS low alone clears it. With CS high DO shows busy (0) while the internal cycle runs
  and ready (1) after it, and CS may be pulsed any number of times during programming without disturbing the cycle. The PROM's first rising edge carries DI 0, so it does not clear ready.
  A write is valid only if the part is write-enabled, the address is not protected and PE is high and PRE low (page 6). With CS low DO is tri-stated (page 8), so what bit 4 reads then
  is **unknown**; the PROM never samples it that way.
- **What a failed ready costs.** The only failure path of a PROM word write is that poll timing out (`0xbfc2abcc` returns -1, `0xbfc2a8f4` skips
  its RAM cache update and returns -1, every caller up to `0xbfc093e8` returns it and `0xbfc09054` prints "Could not set NVRAM variable"). Nothing
  reads the word back, checks write-enable, or reads the protect register in that path; the kernel's version (`kernel.o+0x54dc`) polls the same way.
  So **write success is decided by DO alone.** A write that the part ignores (not enabled, protected address) cannot be told apart by the PROM; whether the real
  part still shows ready then is unknown.
- **Protect register** (PRE bit set; data sheet page 7: PRREAD returns the 8-bit register after a dummy 0, MSB first, and the register is the address of the first
  protected word; PRCLEAR programs all ones, so it reads `0xff` and nothing is protected). `0xbfc2b2b0` (4.0.5G `0xbfc31060`) saves bit 0, sets it, runs a start, sends `0xc000`, samples **8** bits (not 16) the same way, restores bit 0, and returns nonzero
  unless the value read is `0xff`. A power-on value of `0xff` for the protect register keeps every PROM path working. The data sheet says only the low 7 bits of the register are valid (page 7), so whether bit 7 reads 1 after PRCLEAR, which the PROM's `0xff` test needs, is **unknown** (the data sheet's own PRCLEAR text says the register is programmed with all ones; a read of a cleared part would settle it).
- **When the protect register is read, and what refuses an Ethernet address change** (4.0.5D read in full; 4.0.5G checked at the table row, the read routine and its call site;
  **software expectation**). The read has one caller, the variable-store routine `0xbfc093e8` (4.0.5G `0xbfc0c0b8`), in its branch for NVRAM offset 250, the Ethernet address. That
  branch first parses the address text (a parse failure returns 7), then calls the protect read: a nonzero result returns 2 and nothing is written; zero lets the six
  bytes be written (a failed write returns 8). No other variable reads it, and neither does boot to the menu.
  Two separate gates sit in front of that branch. The first is a table row: the PROM's variable table (`0xbfc53f50`, six rows) lists `eaddr` (row at `0xbfc53f8c`) with
  flag bit 0, "informative only", as it does `gfx` and `cpufreq` (4.0.5G has the same six rows). The set routine `0xbfc2c8e0` finds the row and, for an ordinary
  set, returns 2 at `0xbfc2c974` without calling the store routine. The `setenv` command (`0xbfc3a1f0`) prints "Environment variable "%s" is informative only and cannot be
  changed." for a return of 2 (`0xbfc3a2a0`, string `0xbfc59634`). So plain `setenv eaddr VALUE` ends there: no EEPROM cycle, no PRE cycle. `unsetenv eaddr` (`0xbfc3a38c`) is refused the same way.
  `setenv -f eaddr VALUE` (four arguments, the `-f` compared at `0xbfc3a20c`) passes the force argument, skips the row's flag test and reaches the store routine, which
  then does the protect read. The second gate is the protect register itself: if it is not `0xff` (the PROM leaves it at the address it protects, 125, after the migration
  below) that read returns 2 too, and the same "informative only" message is printed, now after a PRE-high read cycle.
  The initialiser's pass over the variable table (`0xbfc08f44`) treats offset 250 separately: it only reads the stored bytes through the NVRAM cache (PRE low) into the RAM
  environment, so a boot that reaches the menu issues no PRE-high cycle.
- **Where PRCLEAR and PRWRITE run.** `0xbfc2b130` is called only from the old-layout migration `0xbfc2b530` (calls at `0xbfc2b574` and `0xbfc2b5a8`), which the NVRAM initialiser enters
  when the store fails the validity gate below but passes the older layout's checksum probe (`0xbfc2b4b4`: the same seed and rotate over 64 words, compared with byte `0x31`). The routine runs WEN with PRE clear, then PREN, PRCLEAR (`0xffff`) and a
  ready poll with PRE set, and with argument 1 also PREN, PRWRITE at address 125 and a ready poll, then WDS with PRE clear; the two "did not complete" messages come
  from those polls. The migration calls it with 0 first (protect register cleared), then does a forced `eaddr` set with the old address (`0xbfc2b5a0`, which passes the protect read
  because the register is now `0xff`), then calls it with 1 to protect words 125 to 127 again. On 4.0.5G the protect-write at address 125 is at `0xbfc30fd4`.
- **Validity gate.** `0xbfc2b044` accepts the store when byte 0 equals the computed checksum (it recomputes and compares a second time before giving up) **and** byte 1 is 6. Otherwise
  the PROM prints "NVRAM checksum is incorrect: reinitializing the NVRAM.", rewrites every variable, sets byte 1 to 6 (`0xbfc2b0e4`) and writes the
  recomputed checksum to byte 0 (`0xbfc2adf8` with offset 0 skips its own checksum update). Nothing loops: init ends whether or not those writes stuck, and a store that never
  accepts writes is re-initialised on every boot. Test vector: word 0 `0xa306`, words 1 to 127 zero is valid (checksum `0xa3`).

**Words and bytes.** Byte `2n` is the high byte of word `n`, byte `2n+1` the low byte (PROM `0xbfc2acac`, kernel `get_nvreg` byte routines). The
PROM caches the 128 words in RAM after the first read. **Software expectation.**

**Layout** (NVRAM header revision 6, 256 bytes; the PROM's 25-record table at `0xbfc45760` carries the same offsets and lengths):

| Offset | Length | Variable |
|---|---|---|
| 0 | 1 | checksum |
| 1 | 1 | layout revision, 6 |
| 2 | 2 | `console` |
| 4 | 48 | `SystemPartition` |
| 52 | 18 | `OSLoader` |
| 70 | 28 | `OSLoadFilename` |
| 98 | 12 | `OSLoadOptions` |
| 110 | 6 | `pagecolor` |
| 116 | 5 | `dbaud` |
| 121 | 1 | `diskless` |
| 122 | 6 | old Ethernet address, kept for old PROMs |
| 128 | 8 | `TimeZone` |
| 136 | 48 | `OSLoadPartition` |
| 184 | 1 | `AutoLoad` |
| 185 | 2 | `diagmode` |
| 187 | 4 | `netaddr` |
| 191 | 1 | `nogfxkbd` |
| 192 | 5 | `keybd` |
| 197 | 6 | `lang` |
| 203 | 17 | `passwd_key` |
| 220 | 17 | `netpasswd_key` |
| 237 | 1 | `scsiretries` |
| 238 | 3 | `volume` |
| 241 | 1 | `scsihostid` |
| 242 | 1 | `sgilogo` |
| 243 | 1 | `nogui` |
| 244 | 1 | `rbaud` (x 1200) |
| 245 | 5 | free |
| 250 | 6 | Ethernet address, write-protected |

All **software expectation** (header offsets and PROM record table agree). The write-protected tail is words 125 to 127, the protect-register value
written at address 125. **Checksum:** start with `0xa5`; for word 0 take only its low byte (the layout revision), for words 1 to 127 take
the high byte XOR the low byte; XOR it into the accumulator and rotate the 8-bit accumulator left by one bit after each word; the result is
byte 0. **Software expectation** (`kernel.o+0x5788` and PROM `0xbfc2a6d0`, identical). The PROM tests it twice before it declares the store invalid
and re-initialises from the defaults (string "NVRAM checksum is incorrect: reinitializing the NVRAM.").

Open point: the R4000 start-up flip routine (see the [Indigo PROM page](../../platforms/ip20/prom-software.md)) reads word 0, XORs `0x8400` into
it and writes it back through the MC's EEPROM register. Word 0's high byte is this layout's checksum byte, which the checksum itself does not
include, so after a flip the stored byte no longer equals the computed one and the PROM's next check would report the NVRAM invalid. Whether
the PROM or IRIX rewrites it: nothing in the flip path does, and the next boot's validity gate (above, `0xbfc2b044`) finds the byte wrong and runs the reinitialisation, whose variable writes recompute the checksum and store it over the whole high byte of word 0 (**inferred** from the validity gate and the initialiser read above; no boot was traced). So a flipped store always costs one "NVRAM checksum is incorrect" reinitialisation, and afterwards bits 15 and 10 of word 0 hold checksum bits, not mode bits (**inferred**; how the MC still gets a sane mode from them is the open contradiction below, **unknown**). The code
reading holds (byte 0 is the high byte of word 0, the checksum skips it, `0xbfc2b044` would reject the flipped store), and the flip routine is identical in 4.0.5G. The open
contradiction: the [MC page](../mc/README.md) says CPUCTRL0 bit 18 and an HPC width bit are loaded from the EEPROM at reset, yet a rewritten checksum would put arbitrary
values in bits 15 and 10 of word 0. Either the MC loads from elsewhere or the mode bits are not those. The flip runs only when the CPU leaves reset little-endian, so a model that resets
big-endian never reaches it. The MC specification (section 2.9) already says which bits are the MC's (the first three; see [Open](#open)), so the route is a read of word 0 on a board after a flip and after the following boot, which shows whether the mode bits survive the checksum rewrite.

QEMU qtest hooks: write the EEPROM instruction stream bit by bit through `+0x1bf` and read word 0; a write without write-enable must not stick; the
checksum of an image the PROM wrote validates; the protected tail rejects writes once the protect register is set.

## Interrupt status

The HPC1 has no interrupt-status register of its own for the DMA channels. Per-channel flags are bit 1 of `+0x3c` (Ethernet pending),
bit 1 of `+0xb4` (parallel pending) and the three bits of `+0x1a0` (DSP). They are aggregated by the interrupt controller into local sources
(header): 0 FIFO or GIO 0, 1 parallel, 2 SCSI, 3 Ethernet, 4 graphics DMA, 5 serial, 6 GIO 1 and the second HPC, 7 VME 0, and in the second
register 12 DSP and 13 AC-fail. A second or third HPC reaches the CPU through the GIO slot interrupts (`setgiovector`) rather than through the on-board local
vector. **Software expectation** (header, `if_ec2.o+0x31c`, `wd93.o` and `hpcplp.o` vector numbers).

The vector numbers for SCSI, Ethernet and serial are read from the driver objects (see the interrupt page); the parallel one is the header's, because
`hpcplp.o` registers a handler but its vector argument was not read (graded **inferred** on the [interrupt page](../../platforms/ip20/interrupts.md)). Software
clears each flag at its own register: write bit 1 of `+0x3c` for Ethernet, bit 1 of `+0xb4` for parallel, and the `+0x1a0` bits for the DSP (write zero to clear, **inferred**).
Whether the SCSI and Ethernet channels raise a separate interrupt at the end of a chain is **unknown** (see [SCSI DMA channel](#scsi-dma-channel-and-the-wd33c93-window)); an
HPC1 specification, or a read of INT2 local 0 status after a transfer with the peripheral chip's own interrupt masked, would settle it.

## What the IP20 PROM touches in the HPC1 window, and who owns each register

Every constant-address access of the 4.0.5D image (a scan of all `lui`/`ori` address pairs with the access width; indirect accesses through
the SCSI chip table at `0xbfc52f80` and the serial port table at `0xbfc44710` are in the table's last rows). Owner means the page that
holds the register's contents.

| Offset (from `0xbfb80000`) | Access (PROM address) | Owner | Grade |
|---|---|---|---|
| `+0x05b`, `+0x05f` | byte read of `+0x5f`, then store `0x5a` to `+0x5b` (`0xbfc029e4`, `0xbfc029f4`), inside the power-on peripheral check | HPC1 (Ethernet receive FIFO pointer and data slots by the driver's dump labels); the check's purpose is **unknown**. Only the store is ever made; no value is compared. | access: software expectation; role: unknown |
| `+0x094` | one word store of 0 (`0xbfc00974`) | HPC1, SCSI control: clears reset, flush, direction, start | software expectation |
| `+0x0ac` | walking one from bit 27 down to bit 0 written to `+0xac` and read back (`0xbfc02908`..`0xbfc02930`; the same test on MC `+0xd4` at `0xbfc028b0`). A mismatch calls `0xbfc027b0` and then spins at `0xbfc02940`..`0xbfc02958` writing and reading the walking one forever | HPC1, parallel current buffer pointer | software expectation: the register must return what was written for each of the 28 one-hot values. The test cannot show that bits 31:28 are zero |
| `+0x0c0` (`+0xc3`) | word read, bit 0 test, word store 0 (`0xbfc003fc`..); later a guarded byte store and a masked store (`0xbfc08e00`) | HPC1, endian and revision byte | software expectation |
| `+0x122`, `+0x126` | WD33C93 address and data bytes (`0xbfc02960`; 0x17 written to the address port, a read of the data port to clear it, 0x02 to the address port, 0xa5 to data, readback compare) | WD33C93 behind HPC1 | software expectation |
| `+0x1b0` | word stores 9 (`0xbfc0089c`), 1 and 8 (`0xbfc01f78`, `0xbfc02040`) | HPC1, DSP miscellaneous control | values are a software expectation; field meanings inferred |
| `+0x1bf` | byte read-modify-write of bit 0 (LED), and the whole EEPROM cycle | HPC1, auxiliary byte | software expectation |
| `+0x1c3` to `+0x1df`, `+0x1e3`, `+0x1f0` to `+0x1ff` | local interrupt status and mask, VME masks, port config, timer acknowledge, 8254 counters and control | not HPC1: interrupt controller and 8254 timer, see [int2](../int2/README.md) | software expectation there |
| `+0xd03` to `+0xd2b` (every fourth byte), `+0xd33`, `+0xd37` | Z85C30 control and data bytes; the console is the block at `+0xd10` (`+0xd13` control, `+0xd17` data) by the NetBSD log; headphone converters written zero | Z85C30 and headphone converters; the window is HPC1's, the chip registers are on [the Z85C30 page](../z85c30/README.md) | window software expectation |
| `+0xe00` to `+0xe74` | clock block: word read/write at `+0xe00 + 4n`, byte test at `+0xe57`, `+0xe5b` (`0xbfc02a00`) | the real-time clock behind HPC1 (the shipped header's clock structure is `dp8573_clk`, NetBSD's `dp8573areg.h`; the part is driven as a DP8573A, see the [DP8573A page](../dp8573a/README.md) for the part question); the chip's register meanings are on that page | window software expectation |
| `+0x50000` (`0xbfbd0000`) | word read of the board revision | board, see [address map](../../platforms/ip20/address-map.md) | software expectation |
| `+0x60000`.. (`0xbfbe0000`, `0xbfbe8000`..`0xbfbe876c`, `0xbfbf8630`..`0xbfbf876c`) | DSP SRAM: word 0 written -1, tables copied into SRAM at `0xbfbe8000` (a 1584-byte table, then 80 pairs whose first word goes after it and whose second word goes 64 KiB higher), words 0 and 1 read back after the DSP is released | HPC1 window, DSP SRAM: this is the DSP's memory, not Seeq or SCSI buffer RAM and not a second HPC. The 4.0.5D copy loop ends at `0xbfbe876c`, the last word of the second table; an emulator run that stops at `0xbfbe8e2c` is running different table lengths and is a lead to check, not a PROM fact | window software expectation; purpose of the tables: unknown (DSP code or sample data) |
| SCSI chip table at `0xbfc52f80` | one entry: address `+0x122`, data `+0x126`, control `+0x94`, count `+0x88`, current pointer `+0x8c`, next descriptor `+0x90`, pointer `+0x98`, FIFO `+0x9c`, flags `0x60800000` | HPC1 SCSI channel; the PROM has one channel entry, so it never uses a second HPC's SCSI | software expectation |

**SCSI channel reset as the PROM performs it** (the "controller didn't reset correctly" message, `0xbfc14940`). The PROM's chip reset routine
(`0xbfc147e4`) does, through the chip table: poll the address port (`+0x120` lane) until bit 4 (chip busy) reads zero; the first time only, write
address 0x11 and read the data port; write address 0x00 (the chip's own-ID register, bits from the table) with the host ID; if bit 7 of the
address port reads one (an interrupt is pending) write address 0x17 and read the data port to clear it; write address 0x18 (command register)
with 0 (the chip's reset command); wait in `0xbfc168cc` for bit 7 of the address port (interrupt pending), polling every 8 microseconds for at most the given count divided by
eight after first waiting out bit 4, then read the status register through address 0x17; if the wait timed out the routine ORs `0x1000` into
the status and the caller prints "scN controller didn't reset correctly". The chip then answers with status 0 or 1 (reset, with or without the advanced
features bit), which the PROM records. **Software expectation for the order of accesses and the register numbers** (they are the WD33C93's own register
file, which the WD33C93 page covers). The HPC1 contributes only the byte lane, the wait on the address port's status bits and, before this
routine, the control register clear at `+0x94` that happens once at power-on (`0xbfc00974`). The PROM never writes the control register's reset
bit; the kernel's bus reset does (above). **Software expectation.**

**Clock wait:** the PROM's clock start routine (`0xbfc2c878`) writes zero to `+0xe00`, reads the byte at `+0xe14` (register 5, the 1/100 s counter by
the NetBSD register header: `DP8573A_SUBSECOND`), and then polls the same byte until it differs from the first read, at most 999 999 times
(`0xf423f`), returning 0 when the value moved and 1 on a timeout. It is bounded, not infinite; a model that holds the byte constant makes the
PROM report the clock path as failed ("RTC path test *FAILED*") after about a million reads. The clock initialisation routine (`0xbfc2c740`)
zeroes registers 25 to 29 (`+0xe64` to `+0xe74`), writes 0x80 then 0 to register 4 (`+0xe10`) and zero to register 0. **Software expectation** for the
accesses; the register names are NetBSD's for the DP8573A (**inferred** for the part wired here; [DP8573A page](../dp8573a/README.md)).

## Misc, reset and unexplored

- **Reset values:** none known. The PROM clears `+0x94` and writes the Ethernet and DSP controls before it uses them, which rules out
  relying on a power-on state; no PROM or kernel path reads a register before first writing it.
- **PROM power-on probes:** the IP20 PROM walks one bit through the parallel current-buffer pointer (`+0xac`) and the Ethernet receive FIFO pointer
  and port at `+0x5b`/`+0x5f` and through several peripheral registers, to check the HPC's own paths. The bytes it checks establish the
  registers hold written values; nothing more is read from them.
- **Unreached:** `+0x00` content, `+0x04`, `+0x30`, `+0x40`, `+0x60` to `+0x84`, `+0xc4` to `+0xfc` (other than the Seeq window and the
  WD33C93 pair) show no software access.

## Errors

- **Absent controller or window.** An access to a missing HPC or an empty window must fail, not read zeros: the Ethernet driver's guarded write to each slot's `+0x10` and the parallel driver's guarded word read of `+0x00` rely on the bus error ([address window](#address-window)). The R3000 board's missing endian register is detected the same way ([endian byte](#endian-and-revision-byte-0xc0)). **Software expectation** as software behaviour.
- **DMA channel failures.** The HPC1 has no error status register. A SCSI or parallel flush that never clears bit 7 is a driver timeout (512 and 100 polls), the PROM prints "SCSI DMA in progress bit never cleared", and an Ethernet receive overflow is cleared by writing 12 to `+0x3c`. No bus-error or parity report from a DMA is known.
- **EEPROM.** A write that never raises DO is the only failure path, reported by the PROM as "did not complete" after its poll budget.

## Errata and driver workarounds

- Memory above 128 MiB: descriptors carry 28 address bits, so the chip most likely cannot reach it (**inferred**; whether it drops, wraps or extends the top bit is **unknown**, see [Open](#open)); the SCSI driver allocates per-adapter bounce maps only when more than 128 MiB is installed.
- A byte-count residue of one to three bytes stays in the channel FIFO after a SCSI or parallel read; the drivers read the FIFO count (`+0x98`, `+0xb8` bits 22:16) and copy those bytes out by hand instead of relying on the flush bit.
- Endian register: the R3000-board kernel probes with a guarded store and falls back to byte-swapping DMA in software when it faults; both PROMs store zero first so every channel is big-endian.
- SCSI descriptor stride: the 4.0.5D PROM packs entries 12 bytes apart where the kernel and 4.0.5G use 16; the HPC follows each next pointer, so either works.
- EEPROM: the PROM's byte-order flip rewrites word 0, which shares bits with the NVRAM checksum byte (see [Open](#open)).

All are software accounts of the drivers and PROMs; none is a measured hardware erratum.

## Register-contract test hooks, one line per block

| Register or block | A test that tells a right model from a wrong one |
|---|---|
| `+0xc0` endian | write `0x1f`, read it back; write 0, read it back; bits 7:6 unchanged by either |
| `+0x10`..`+0x5c` Ethernet DMA | after a start write (`+0x34` bit 22, `+0x38` bit 14) the bit reads 1 until the chain ends, then 0; a chain ending in a descriptor with word-1 bit 31 stops the channel |
| `+0x3c` | 7 then 4 resets the channel and chip; bit 1 reads 1 only with an interrupt pending and clears on a write of bit 1 |
| `+0x2c` | `0x01000000` and any other value read back unchanged |
| `+0x100`..`+0x11c` | eight words, byte in bits 7:0, reach the Ethernet chip registers n at 4n |
| `+0x88`..`+0x94` | next-descriptor write plus control `0x80`/`0x90` starts a chain; control bit 7 clears at the end of the chain; flush bit 1 forces it clear; control 1 then 0 resets the chip |
| `+0x120`, `+0x124` | a byte written to the data port after 0x02 in the address port reads back; 0x17 then 0xa5 in the same way |
| `+0xa8`..`+0xb8` parallel | the same descriptor chain and start/flush behaviour with control `0x90`/`0x80`; `+0xac` holds 28 bits; control bit 1 reads pending and clears on write |
| `+0x134` | byte in bits 23:16, no side effect |
| `+0x180`..`+0x1b4` | stores and loads of the DSP registers; misc bit 0 holds the DSP in reset; SRAM at `+0x60000` reads back what was written, 24 bits, upper 8 bits zero (inferred) |
| `+0x1bc` | EEPROM: the read cycle returns word 0; a write without enable does not stick; bit 4 reads 1 when the write completes; bit 0 is preserved |
| `+0x1c0`..`+0x1ff`, `+0xd00`.., `+0xe00`.. | window decode only; see the INT2 page and the serial and clock pages |
| `+0xe14` | the clock's 1/100 s counter changes between two reads taken a few thousand instructions apart (the PROM's clock probe) |
| `+0x50000` | reads the board revision word; the PROM treats `~word & 0x7000` as the revision |

## Open

All **unknown** after the held sources unless marked. No HPC1 specification is held (a Library search for it found none), so most routes name one.

- **Which HPC revision each Indigo carries.** Two public boot logs (an R4000 and an R3000 Indigo) print HPC1, not HPC1.5; the header says the endian register's bits 7:6 hold 1 on the 1.5. Both PROMs and the 4.0.5G image make identical `+0xc0` accesses (a bit-0 test with a zero store, and a guarded zero byte store at `+0xc3`), so they add nothing. Settled by a read of `+0xc0` on each board.
- **Reach of the buffer address.** Descriptors carry 28 address bits (header bitfields `cbp:28`, `nbp:28`), and both drivers mask physical addresses to the 29 low bits before use. The Indigo's memory starts at `0x08000000`, so a 28-bit field reaches physical `0x0fffffff` and no further: only the first 128 MiB of memory is addressable, which fits the SCSI driver building its bounce maps when more than 128 MiB is installed. **Inferred** from the field width and that threshold; whether the chip drops, wraps or extends the top bit is unknown. Settled by an HPC1 specification, or a DMA test above 128 MiB.
- **Ethernet registers nothing writes.** `+0x08`, `+0x0c`, `+0x14`, `+0x18`, `+0x1c`, `+0x28`, `+0x44`, `+0x4c`, `+0x58`, `+0x5c`: the driver dump labels fix the names; meanings and side effects are unknown. The PROM stores `0x5a` to the byte at `+0x5b` and reads `+0x5f` during its power-on check. Settled by an HPC1 specification.
- **The units of the strobe timing fields** in the control register (above). Named by the header and the public driver. Settled by an HPC1 specification or a scope measurement. (`+0xbc` is the FIFO data word the stop routine reads; its reset value and whether any other access has an effect are unknown, see the Reset values item below.)
- **DSP interface.** Folded mode (`+0x190` bit 2), the fields of the burst register `+0x1b4` (the DSP programs store `0x4100`), the rate of the counter `+0x194`, the meaning of interrupt-configuration bits 7 to 9 and whether a pre-1.5 part has the handshake pair. The other fields are settled by the DSP programs ([table](../../platforms/ip20/audio-microcode.md#the-hpc1-interface-as-the-dsp-programs-use-it)). Settled by an HPC1 specification, or a hardware read of the counter against a known clock.
- **Reset values.** None of the HPC1 registers has a known reset value: no PROM or kernel path reads one before writing it. Settled by a read of a never-written register on a board.
- **Protect-register details of the EEPROM.** The FM93CS56 data sheet (Rev. C.1) settles the instruction set, the ready rule and the 8-bit read. It does not say what a blank part's protect register holds, whether the register is non-volatile apart from the permanent lock (**inferred** yes, since PRWRITE and PRDS are self-timed programming cycles), or how the board wires the PE pin. `SER_WRALL` is named by the header; no code was seen issuing it. Settled by a board photograph for the part and the PE strap, or a read of an unwritten part's protect register.
- **EEPROM word 0 after the byte-order flip.** The flip XORs `0x8400` into word 0, whose high byte is the NVRAM checksum byte; the checksum algorithm excludes that byte, so the stored checksum would no longer validate. The MC specification says the first three EEROM bits are the MC's (endian mode, HPC interface width, one reserved) and that the endian bit is duplicated later for the processor, so `0x8400` is consistent with flipping the MC's bit 15 and the processor's copy (**inferred**; MC specification 1.15, section 2.9, page 15). The checksum byte is rewritten by the reinitialisation that the next boot's validity gate triggers (see the open point above; 4.0.5G has the same routine). What is still unknown is how the MC takes its mode from bits that the checksum then overwrites. Settled by a read of word 0 on a board after a flip and again after the next boot (the MC specification text is already used above), or a trace of those two boots.

## PROM and driver cross-checks

Claims on this page checked against both IP20 PROMs (4.0.5D `e6e1f1ed...`, 4.0.5G `ae35c097...`, both disassembled in
full), the IP20 `kernel.o`, `if_ec2.o`, `wd93.o`, `hpcplp.o` and `zduart.o`, and NetBSD `hpcreg.h`, `sqvar.h`, `if_sq.c`. The FM93CS56 data sheet is held and the EEPROM section cites it.

| Claim | Result |
|---|---|
| `+0xac` takes a walking one from bit 27 to bit 0 and reads it back | **CONFIRMED** at `0xbfc02908`..`0xbfc02930` (`0xbfc02940`..`0xbfc02958` is the failure spin loop). "Holds 28 bits" is a lower bound: a 32-bit register passes. Width and reset otherwise unknown |
| `+0xc0` first read, bit-0 test, zero store | **CONFIRMED** (`0xbfc003fc`). Nothing compared; no value is required. The `+0xc3` access is a guarded byte store of zero first ([endian byte](#endian-and-revision-byte-0xc0)) |
| `+0xc3` set `0x1f` / mask `0xe0` after the PROM's little-endian test | **CONFIRMED** (`0xbfc08e00`), identical in 4.0.5G (`0xbfc0ba00`) |
| EEPROM bit layout, 11-bit instruction, opcodes, 16-bit read, write, enable, disable | **CONFIRMED**; the start-bit and dummy-bit behaviour is in the EEPROM section |
| EEPROM ready poll "bit 4 reads one, up to 200 reads, 100 us" | **CONFIRMED**; the only write failure path (see above) |
| NVRAM layout, checksum algorithm | **CONFIRMED** (`0xbfc2a6d0` seed `0xa5`, word 0 low byte only, rotate left 1 per word); validity also needs byte 1 = 6 (`0xbfc2b044`) |
| Protect register read | It is an 8-bit read, not 16, and passes on `0xff` |
| Word 0 flip vs checksum | **UNVERIFIED**: contradiction with the MC page's EEPROM-loaded bits, open |
| SCC `+0xd00` block layout | **CONFIRMED** (channel order and clock expectation in the serial section). INT2 line: local source 5 (**software expectation**, see [interrupts](../../platforms/ip20/interrupts.md)) |
| RTC window `+0xe00`, `+0xe57`/`+0xe5b` byte test | **CONFIRMED** (writes `0xa5` and `0x5a`, restores both, flags a failure bit on mismatch) |
| 8254 | Not an HPC1 matter. the same three byte stores (`0x02`, `0x42`, `0x42`) go to `+0x1f0` in 4.0.5D (the lane-0 exception the INT2 page already notes) and to `+0x1ff`, the 8254 control byte, in 4.0.5G (`0xbfc00938`..`0xbfc00954`). Belongs to the INT2 page |
| Board revision word `+0x50000` | **CONFIRMED** read; the HPC decoding it is unknown as stated |
| DSP SRAM, 396-word copy, 80 pairs | **CONFIRMED**; pass criterion written out above. A copy that ends at `0xbfbe8e2c` is **not** what either PROM's loops do (they end at `0xbfbe876c`): it comes from a different image or an emulator fault |
| SCSI/Ethernet descriptors: flags and count in word 0, buffer in word 1, end of chain bit 31 of word 1, 13-bit count | **CONFIRMED** against `kernel.o` (`wd93dma_flush` masks `0x1fff` and `0x0fffffff`), `if_ec2.o` and NetBSD (`SQ_INIT_RXDESC`) |
| SCSI start `0x90`/`0x80`, flush bit 1, poll bit 7 up to 512 | **CONFIRMED** (`wd93_go`, `wd93dma_flush`) |
| `enet_ctl` bit 2 "both drivers keep it set" | **Not kept set by both drivers**: NetBSD writes 3 then 0 (`sq_reset`), leaving it clear, while IRIX writes 7 then 4. The public header names the bit loopback-enable. Polarity is unknown |
| Register offsets in `registers.toml` against NetBSD | **CONFIRMED** for SCSI (`+0x88`..`+0x9c`), parallel (`+0xa8`..`+0xbc`), Ethernet `+0x10`..`+0x5c`. NetBSD calls `+0x54` and `+0x20` the current buffer pointers where the page, following the IRIX dump labels, calls them current descriptor pointers |

**4.0.5D against 4.0.5G.** The whole EEPROM block (`0xbfc2a6d0`..`0xbfc2b3c8` in 4.0.5D, base `0xbfc30490` in 4.0.5G) matches instruction for instruction after masking addresses;
the byte-order flip, the walking-one test, the SCSI and RTC power-on checks, the DSP load and its table bytes match. The `+0xc3` routine matches. Only difference found among HPC1 window
accesses: the 8254 control byte above. Constant-address scan of both images shows no other HPC1 offset added or removed (a heuristic scan; indirect accesses were not enumerated).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Address window](#address-window); full list in [registers.md](registers.md) |
| reset values | Unknown: no register has an established reset value and no code reads one before writing it; would be settled by a read of a never-written register on a board or an HPC1 specification |
| bring-up sequence | [What the IP20 PROM touches in the HPC1 window](#what-the-ip20-prom-touches-in-the-hpc1-window-and-who-owns-each-register) and the per-channel sequences under [Ethernet DMA](#ethernet-dma) |
| interrupts | [Interrupt status](#interrupt-status) |
| DMA and descriptor formats | [Descriptor format and byte order](#descriptor-format-and-byte-order) |
| byte order | [Endian and revision byte](#endian-and-revision-byte-0xc0) |
| error behaviour | [Errors](#errors) |
| timing and ordering | [SCSI DMA channel](#scsi-dma-channel-and-the-wd33c93-window) (start, flush and poll limits), [Ethernet DMA](#ethernet-dma) (reset waits) and [parallel-port DMA](#parallel-port-dma) |
| revision differences | [Which parts shipped](#which-parts-shipped) and [how the HPC1 differs from the HPC1.5 and the HPC3](#how-the-hpc1-differs-from-the-hpc15-and-the-hpc3) |
| software expectations | [What the IP20 PROM touches in the HPC1 window](#what-the-ip20-prom-touches-in-the-hpc1-window-and-who-owns-each-register) and [register-contract test hooks](#register-contract-test-hooks-one-line-per-block) |
| pixel formats and arithmetic | Not applicable: the HPC1 moves bytes between memory and peripherals and never interprets pixels (the DSP block carries 24-bit audio words, covered under [DSP audio interface](#dsp-audio-interface)) |
| algorithms | [Auxiliary byte and the serial EEPROM](#auxiliary-byte-and-the-serial-eeprom) (the NVRAM checksum and the EEPROM bit-bang protocol) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Interrupt status](#interrupt-status) (which INT2 source each channel drives) and [Address window](#address-window) (peripheral decode) |

Checklist: complete
