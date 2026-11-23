# Indigo R4000 (IP20): the Ethernet path, Seeq 8003 behind HPC1

How the Seeq EDLC appears on the Indigo and how IRIX and the PROM drive it. The chip's own registers, bit meanings and the 80C03
additions are on [the Seeq page](../../devices/seeq_8003/README.md), which was written from the Indy side (HPC3). The HPC1 channel
registers and the descriptor format are on [the HPC1 page](../../devices/hpc1/README.md#ethernet-dma); this page does not repeat
them. The INT2 bit is on [the interrupt page](interrupts.md). What the PROM does with the link at boot is on [the netboot page](netboot.md).

Labels as in [AGENTS.md](../../AGENTS.md). **Established** here means read as whole functions in a shipped object or PROM image.
**Inferred** is a reasoned reading. **Unknown** is unsettled. Nothing was measured on a board.

## Sources

| Source | What it is |
|---|---|
| `if_ec2.o` from the IRIX 6.5 `IP20boot` directory, sha256 `b2da4407...6dc9f` | The Indigo Ethernet driver. Read: `ec_init` (`+0x0`), `seeq_init` (`+0x35c`), `ec_reset` (`+0x574`), `integral_ecintr` (`+0x950`), `gio_ecintr` (`+0x990`), the receive and status part of `if_ecintr` (`+0xa30`), `eaddr_ok` (`+0x2c30`) and `if_ecedtinit` (`+0x2c8c`, the attach and probe routine). |
| PROM 4.0.5D, part 070-8116-004, sha256 `e6e1f1ed...f97f82f` | The Ethernet driver at `0xbfc10520` to `0xbfc12100`: attach `0xbfc10584`, station address and receive command `0xbfc10da0`, reset `0xbfc10800`, init `0xbfc10928`, transmit `0xbfc10e2c` and `0xbfc11044`, transmit reclaim `0xbfc112e8`, receive poll `0xbfc11608`, ether input `0xbfc11c38`. |
| PROM 4.0.5G, part 070-8116-005, sha256 `ae35c097...939bd` | Same driver, reset `0xbfc136e4`, probe and chip setup `0xbfc133d0`, station address and receive command `0xbfc13b58`, transmit pre-check `0xbfc13ff4`. Diffed against 4.0.5D below. |
| Seeq 8003 EDLC data sheet MD400024/B and the Seeq data book ordering page (p. 4-11) | Chip behaviour and the part-number code. |
| NetBSD `sys/arch/sgimips/hpc/if_sq.c` (library copy, v1.61) and `hpcreg.h` | A public driver with HPC1 support. Used to cross-check the byte lane and the receive frame layout. |

Disassembly is MIPS objdump over the whole object or image, read by hand. The decompiler was not used.

## Where the chip sits (established)

Eight registers at `+0x100` to `+0x11c` of an HPC1 window, one per 32-bit slot at stride 4: chip register *n* is at `+0x100 + 4n`. Every
IRIX and PROM access is a word load or store with the chip byte in bits 7:0 (`seeq_init` stores words, the interrupt path loads words and
masks `0xff`); NetBSD reaches the same byte as a byte access at `(n << 2) + 3`, the low byte of the big-endian word. The primary HPC1 is at
physical `0x1fb80000`, so the chip registers are at `0x1fb80100` to `0x1fb8011c` (KSEG1 `0xbfb80100`).

| HPC1 offset | Chip register | Read | Write |
|---|---|---|---|
| `+0x100` to `+0x114` (6 slots) | 0 to 5 | 80C03 counters and flags (see the Seeq page) | station address bytes 0 to 5 with bank 0 selected, hash bytes with bank 1, the 80C03 registers with bank 2 |
| `+0x118` | 6 | receive status | receive command |
| `+0x11c` | 7 | transmit status | transmit command |

The status the host normally uses does not come from these reads. The HPC1 copies the chip's receive and transmit status into its own
channel registers (`+0x38` and `+0x34`, shifted up) and the IRIX interrupt path decodes those copies (HPC1 page, Ethernet DMA). The only
host reads of `+0x100`, `+0x104`, `+0x114` and the status slots are listed below. QEMU qtest: eight word stores to `+0x100` to `+0x11c`
land in the right chip register and a word read returns the byte zero-extended.

Reads of chip registers by IRIX:

- `+0x100` low byte after reset, to detect the 80C03 (`if_ec2.o+0x32cc`): zero means 80C03. **Established** (code); the
  meaning is the Seeq page's identification note.
- `+0x100` and `+0x104` after a transmit, to take the collision count: `count = (reg0 & 0xff) + ((reg1 & 7) << 8)`, only when the 80C03
  flag is set (`if_ec2.o+0xc54`, `+0xc58`). **Established.** This confirms the 11-bit counter in registers 0 and 1.
- `+0x114` bit 1 in the transmit completion path (`if_ec2.o+0x1408`): the no-carrier flag, after which the driver clears it by writing
  control register bit 5 low and high again (`if_ec2.o+0xf80` to `+0xf94`). **Established** for the sequence; the flag meaning is the
  Seeq page's (inferred there, now corroborated by a second driver).
- `+0x118` and `+0x11c` only in the register dump (`idbg_ec2_dump`).

## Which part (unknown)

The question the brief asks: an 8003 or an 80C03 (the EDLC the Indy uses)? Settled so far:

1. **The firmware's ARC identifier does not discriminate.** Both PROM images name the Ethernet component `SEEQ` with the identifier
   `NQ8003` (4.0.5D `0xbfc4d2b4`, `0xbfc4d2bc`; 4.0.5G string at image offset `0x50d3c`). The Seeq data book's ordering page
   (p. 4-11) decodes the prefix: `N` is a PLCC package and `Q` the commercial temperature range, so `NQ8003` is an 8003-family EDLC in a
   PLCC. But an ARC component listing of an R4400 Indy, pasted in a Usenet sale post (message-id `3E9E305F.CA79B1A3@mrnutty.com`), prints the same
   `SEEQ NQ8003` for an IP22 whose public NetBSD driver probes for an 80C03. It is a fixed string in the firmware, not a reading of
   the board. **Established** that the string is generic.
2. **Both software stacks support both parts.** IRIX (`ec_init`) and PROM 4.0.5D and 4.0.5G each read register 0 after reset and branch on
   zero. The 80C03-only writes (bank 2 control, gap) are skipped for an 8003. So no shipped Indigo software is written for one part only.
3. **No photograph or part marking of an Indigo board is held.** Unknown. A model that implements the 80C03 additions behaves correctly
   for software of either kind provided register 0 reads zero after reset; an 8003 model must return a non-zero byte for a read of register 0
   (undefined on the real part), or the IRIX and PROM probes, which read it straight after reset without writing first, will classify it
   as an 80C03. NetBSD's probe writes `0xa5` and reads it back instead.
   Route: a board photograph, or a hinv-style dump of an Indigo that prints the driver's part name.

## Reset and presence probe (established unless marked)

HPC1 `+0x3c` (Ethernet control, HPC1 page) resets the chip and the channel. The sequences, with the chip-visible effect:

| Who | Sequence | Notes |
|---|---|---|
| IRIX presence probe (`if_ec2.o+0x2cdc` to `+0x2e84`) | guarded word write `0xaaaa` to `+0x10`; guarded write `0x5555` to `+0x50`; guarded read of `+0x10` must return `0xaaaa`; guarded read of `+0x00`; write 1 to `+0x3c`; delay 10 us; write 0 to `+0x3c`; guarded read of `+0x11c` must have low byte `0x80` | Done once per HPC slot (on-board unit and two possible GIO-slot units, base addresses `0x1fb80000`, `0x1fb00000`, `0x1f980000`). A bus error on any guarded access means no unit. The probe writes the two channel pointer registers as scratch cells, which fixes `+0x10` and `+0x50` as full 32-bit read-write registers that do not alias. After a unit passes, writes zero to its `+0xc0` (the endian register, HPC1 page; `if_ec2.o+0x2eac`). |
| IRIX `ec_reset` (`+0x574`) | `+0x38 = 0`, `+0x34 = 0`, `+0x3c = 7`, delay 10 us, `+0x3c = 4` | 7 is reset, clear-interrupt, normal mode. |
| PROM 4.0.5D reset (`0xbfc10800`) and 4.0.5G (`0xbfc136e4`) | `+0x38 = 0`, `+0x34 = 0`, `+0x3c = 5`, delay (argument 15), `+0x3c = 4` | 5 is reset and normal mode, no clear-interrupt bit. |

**The chip's transmit status reads `0x80` after the reset release**: the probe depends on it, and NetBSD's `sq_match` compares the same
word (low byte) with `0x80` after a `1`, 20 us, `0` pulse. So on both stacks the transmit status register's old/new bit is set at reset and
the other three bits are clear. This matches the data sheet (p. 4-8). **Established** (IRIX code and NetBSD, plus the data sheet). A qtest
can pulse `+0x3c` and read `+0x11c`.

**80C03 detection reads register 0 after the reset.** All three of IRIX, PROM 4.0.5D and PROM 4.0.5G do this immediately after the
`+0x3c = 4` write; the low byte is zero on an 80C03 (counter reset). The reset value of the plain 8003's write-only register 0 as read is
undefined and a model should return a non-zero value there if it models the 8003. Established for the code, inferred for the meaning.

## Chip setup the drivers perform

| Step | IRIX (`seeq_init` `+0x35c`, `ec_init`) | PROM 4.0.5D (`0xbfc10da0`, `0xbfc10800`) | PROM 4.0.5G |
|---|---|---|---|
| Station address | transmit command `0` (bank 0, 80C03), then six word stores of `eaddr[0..5]` to `+0x100` to `+0x114` | reset, then the same six stores; no transmit-command write first (bank 0 after reset) | same as 4.0.5D |
| Control register (bank 2 register 3, `+0x10c`) | `0x37`, bit 3 forced set when the multicast hash filter is in use, clear when all-multicast (`if_ec2.o+0x339c`, `+0x4d0` to `+0x4dc`) | `0x10` only: short-frame receive | `0x37` once at attach (`0xbfc133d0`): transmit command `0x40`, control `0x37`, transmit command `0` |
| Inter-packet gap (bank 2 register 2, `+0x108`) | computed once, see below | not written | not written |
| Transmit command | `0x4f` on an 80C03 (bank 2, all four transmit interrupts), `0x0f` otherwise | `0x0f` | `0x0f` (and the dead pre-transmit path below, `0x4f` then `0x0f`) |
| Receive command | `mode | 0x3e`, then start the DMA (`+0x38 = 0x4000`), then `mode | 0x3f` | `0x80 | 0x3e` (`0xbe`), then start the DMA at the end of init (4.0.5D: read-modify-write of `+0x38` with `0x4000`, `0xbfc10d5c`; 4.0.5G: plain store of `0x4000`, `0xbfc13b24`) | same |
| Receive interrupt delay (HPC1 `+0x2c`) | `0x01000000` | `0` | `0` |
| Multicast | bank 1 registers 0 to 5 get the 6 hash bytes (transmit command `0x20`), then bank 2 registers 0 and 1 get the two high hash bytes (`0x40`) | not used | not used |

Mode is `0x80` (station and broadcast), `0xc0` when all-multicast or filtered multicast is on, `0x40` for promiscuous or when the receive
promiscuous tunable is non-zero; the flag tests are the BSD interface flags `IFF_PROMISC` (`0x100`), `IFF_ALLMULTI` (`0x200`) and
`IFF_FILTMULTI` (`0x400`). **Established** (`if_ec2.o+0x484` to `+0x570`). The PROM never leaves `0x80`.

**The control byte `0x37` is bits 0, 1, 2, 4 and 5:** the collision-counter, total-counter and SQE-flag enables, short-frame
receive and the no-carrier-flag enable, with the hash filter (bit 3) clear. That is the meaning of each bit from the Seeq page (80C03
additions, inferred there); IRIX and 4.0.5G write the identical value. 4.0.5D differs and writes only bit 4. A model should accept the
write in bank 2 and keep the byte; short frames are received only when bit 4 is set.

**Inter-packet gap.** `if_ec2.o+0x424` to `+0x474`. When the 80C03 flag is set and the tunable `ec_ipg_delay` is positive, `n = (10 *
ec_ipg_delay + 8) / 16` (signed, rounded toward zero), limited to 15, and the byte written to chip register 2 is `(-n << 4) & 0xff`. When
the tunable is not positive, 0 is written. The tunable's default is a kernel variable not read here. The HPC1 does not rewrite it per
frame as the HPC3 does (HPC3 spec, Seeq page). **Established** for the arithmetic; what the byte means on the wire is the Seeq page's
unknown.

**Ordering of the receive start.** IRIX and PROM both write the receive command with the interrupt enables, write the channel start,
then (IRIX only) write the command again with bit 0 (overflow interrupt) set. The channel is started after the chip is configured; the
chip begins receiving when the receive command's mode bits become non-zero. QEMU qtest: a receive command of `0x80 | 0x3e` followed by
`+0x38 = 0x4000` must start delivery; a mode of zero must not receive.

## Station address and where it comes from

- **PROM** (both versions): every attach reads six bytes of the serial EEPROM image starting at byte 250 (`0xbfc2b3c8` calls the
  EEPROM-image reader `0xbfc2acac` with offset 250, length 6), stores them in its interface block and refuses to attach (`ec0: bad ethernet
  address %s`, error 7) unless the first byte is `0x08`. The byte order in the six-byte value is the EEPROM byte order (byte 250 is the high
  byte of word 125). The PROM's environment record `eaddr` (key 250) names the same six bytes, write-protected (HPC1 page layout). The
  environment string is not what the driver uses. **Established.**
- **IRIX on-board unit**: copies the kernel variable `eaddr` (`if_ec2.o+0x3454`), then checks it (`eaddr_ok`, below). Where
  the kernel sets that variable is not read here (inferred: from the PROM's `eaddr` environment variable, the same way NetBSD does through
  ARC).
- **IRIX unit on a second or third HPC (a GIO Ethernet board)**: reads words 125 to 127 of that board's own serial EEPROM, by pointing the
  kernel's serial-EEPROM accessor at that HPC's `+0x1bf` byte for the duration (`if_ec2.o+0x2eb8` to `+0x2efc`; byte 0 is the high
  byte of word 125). **Established.**
- **`eaddr_ok`** (`+0x2c30`): accepts `08:00:69` and `00:00:1d` (first three bytes) and rejects anything else; a rejected unit is skipped
  with a message. **Established.** The PROM checks only the first byte.
- **NetBSD** reads byte 122 first and falls back to byte 250 if the three bytes are not `08:00:69`. 122 is the old address kept for
  old PROMs (HPC1 page layout table).

The six bytes are written to chip registers 0 to 5 in order; byte 0 bit 0 goes on the wire first (data sheet).

## Interrupt (established)

The chip's INT is not wired to the host. The on-board unit reaches the CPU through INT2 local 0 bit 3 (`LIO_ENET`, mask `0x08`): IRIX
registers `integral_ecintr` with `setlclvector(3, ...)` (`if_ec2.o+0x34c`); a unit on a second or third HPC is registered with
`setgiovector(1, slot-1, gio_ecintr)` (`if_ec2.o+0x324`) and `gio_ecintr` reads the HPC's `+0x3c` and tests bit 1 before it calls the common
handler. The common handler (`if_ecintr`) reads `+0x3c` bit 1 and, if set, writes 6 (`clear interrupt` plus `normal mode`) to `+0x3c`
(`if_ec2.o+0xaa8` to `+0xabc`), then reads `+0x34`, `+0x38` and `+0x3c` bit 3 for the work. The PROM's interrupt routing for this unit was not
traced; its receive and transmit paths poll the descriptors and `+0x34` and `+0x38` directly. **Established** for IRIX; **unknown**
for what the PROM does with INT2 bit 3.

## Receive frame layout and status (established)

Three independent readings agree on how a received frame sits in a descriptor's buffer:

1. NetBSD (`sq_rxintr`): `framelen = buffer_size - 3 - remaining_count`; the status byte is at buffer offset `framelen + 2`; the stack
   sees the frame at buffer offset 2 (`m_data += 2`).
2. IRIX `if_ecintr`: `framelen = 0x62f - remaining`, where the descriptor count was set to `0x632`; the status byte is read at buffer
   offset `0x632 - remaining - 1`, which equals `framelen + 2`.
3. PROM `0xbfc11608`: descriptor count `0x5ed` (1517); `framelen = 0x5ed - remaining - 3`; the status byte is read at `frame_base +
   framelen` where the frame base is the buffer start plus 2 (its mbuf offset field is set to 2, `0xbfc11980`).

So the HPC1 receive DMA writes **two leading bytes, then the frame, then one status byte**. The PROM's count `0x5ed` is
`2 + 1514 + 1`: a maximum 1500-byte-payload frame with its 14-byte header and no FCS. Hence the chip's receive FIFO does not deliver the
FCS (the data sheet's default). The two leading bytes' value is not read by any software (unknown; a model can write zero). The `remaining`
count is the low 13 bits of descriptor word 0 as the HPC1 leaves it.

Receive status byte bits (data sheet p. 4-6 order, all three software readings use the same positions): `0x01` overflow, `0x02` CRC
error, `0x04` dribble error, `0x08` short frame, `0x10` end of frame, `0x20` good frame. IRIX and the PROM accept a frame only if `0x20` is
set; the PROM names the others when it drops one: `0x08` as "packet too small", `0x04` as "packet framing error" and `0x02` as "CRC error".
**Established.**

Descriptor completion. The PROM's receive poll treats **bit 31 of descriptor word 0 clear** as "the HPC has finished this descriptor"
(`0xbfc1163c` to `0xbfc11648`: `srl 31`, branch if zero) and re-arms a descriptor by setting that bit again, exactly as IRIX does. The
HPC1 page's open point (which flag the hardware clears) is therefore established for bit 31 by a third reader; bit 30, the NetBSD flag,
is not used by either shipped stack. **Established** for the PROM and IRIX use. A model clearing bit 31 on completion satisfies both.

## Transmit status bits (established)

The HPC1 copy of the chip's transmit status is read from `+0x34 >> 16`. IRIX tests, in the error path: bit 16 (chip bit 0) "transmit
underflow", bit 18 (chip bit 2) "16 xmit collisions", bit 19 (chip bit 3) success, and the DMA-active bit `0x400000`. The PROM tests bit
16 ("ec0: transmit underflow"), bit 18 ("ec0: xmit collision") and `+0x34` bit 22 (active). These match the data sheet's transmit status
(underflow, collision, 16 collisions, success from bit 0). The PROM pads every transmitted frame to 60 bytes
(a call with arguments 60 and the length at `0xbfc11140`, read as a maximum, inferred), the minimum without FCS.

## Pre-transmit carrier test (4.0.5G only)

Before each frame 4.0.5G (`0xbfc13ff4` to `0xbfc14064`) branches on a state word set to 1 at attach (`0xa8741b78`, store at `0xbfc13460`):
state 1 calls `0xbfc1b4fc`, which writes `0x10` to a byte-wide serial-controller command port and reads read-register bit 3 (inverted into a flag; a Z85C30 reading
of the port is inferred from its address);
state 2 is never set anywhere in the image (dead code) and would clear the 80C03 no-carrier flag with the sequence `0x4f`, control
`0x17`, control `0x37`, `0x0f`. The "ec0: ethernet cable problem" message follows this test. 4.0.5D has the same Z85C30 test
(`0xbfc18768`, `0xbfc187e0`) but guards it with a flag (`0xa8741a38`) that is stored zero at init and never otherwise written, so the test is
never reached there. Which serial channel's modem input carries the Ethernet carrier or fault signal (the pointer is `0xbfb80d03` in 4.0.5D,
the Z85C30 blocks being at HPC1 `+0xd00` to `+0xd3f`) is **unknown**; the code is established, the board wiring is not.

## What differs between 4.0.5D and 4.0.5G in this driver

Compared by normalised instruction sequence over the netboot code and register by register over the driver. The BOOTP and TFTP code is
98 percent identical (netboot page); the Ethernet driver is recompiled with different ring and mbuf handling (similarity about 0.4), so
only its register accesses were compared:

- Chip control byte: `0x10` (4.0.5D, in `ec_reset`) versus `0x37` (4.0.5G, once at attach). Transmit command `0x40` and `0` around it in both.
- Reset sequence: identical (`0`, `0`, `5`, delay, `4`).
- Station address, transmit command `0x0f`, receive command `0xbe`, `+0x2c = 0` and the start write `+0x38 = 0x4000`: identical.
- The Z85C30 carrier test is live in 4.0.5G and dead in 4.0.5D, above.
- No other chip-register access differs. The ring and descriptor code was not compared instruction by instruction.

## QEMU qtest hooks, one line each

- Word store then word load of each of `+0x100` to `+0x11c`: byte in bits 7:0, upper bits read zero.
- `+0x3c` pulse (`1`, wait, `0`, or `7`, wait, `4`): `+0x11c` reads `0x80`, `+0x118` has bits 5:0 zero afterwards.
- Station address written to bank 0 and read back by a frame filter: byte 0 compared first, bit 0 first on the wire.
- Transmit command `0x40` then `+0x10c = 0x37` then transmit command `0`: no effect on the receive path; with bit 4 clear a short frame is
  not delivered.
- After a read of register 0 following reset the value is 0 (80C03) and registers 0 and 1 count collisions.
- Receive command `0xbe` and `+0x38 = 0x4000` start the DMA; mode bits 7:6 zero stop reception.

## Unknowns

Also in [questions/ip20-ethernet.md](../../questions/ip20-ethernet.md).

- Whether the Indigo carries an 8003 or an 80C03 (route: a board photograph).
- The two leading bytes the receive DMA writes ahead of each frame.
- What the PROM does with INT2 local bit 3, and which Z85C30 channel's input carries the carrier or fault signal that 4.0.5G samples.
- The default value of the IRIX tunable `ec_ipg_delay`.
- Where the IRIX kernel's `eaddr` variable is set.
