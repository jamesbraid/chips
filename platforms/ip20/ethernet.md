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
- After taking the count the driver clears control bit 0, writes the byte, then writes the saved byte back (`if_ec2.o+0xc7c`, `+0xc88`),
  which restarts the counter. **Inferred** (the data sheet for the 80C03 is not held).
- `+0x118` and `+0x11c` only in the register dump (`idbg_ec2_dump`) and the probe above.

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
| IRIX `ec_reset` (`+0x574`) | `+0x38 = 0`, `+0x34 = 0`, `+0x3c = 7`, delay 10 us, `+0x3c = 4` | 7 is reset, clear-interrupt and bit 2; the IRIX driver's own names make bit 2 normal mode as opposed to loopback, so 7 and 4 leave the channel in normal mode ([Seeq 8003 page](../../devices/seeq_8003/README.md)). |
| PROM 4.0.5D reset (`0xbfc10800`) and 4.0.5G (`0xbfc136e4`) | `+0x38 = 0`, `+0x34 = 0`, `+0x3c = 5`, delay (argument 15), `+0x3c = 4` | 5 is reset and bit 2, no clear-interrupt bit. |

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

**4.0.5G may not run with `0x37`.** Its reset routine (`0xbfc136e4`) does not rewrite the control byte, and it runs again after the attach
write: in the receive-start routine (`0xbfc13b60`, from the open at `0xbfc13ad4`), in the set-address ioctl (`0xbfc13770`) and after a
transmit stall (`0xbfc14ccc`). Whether a chip reset clears bank-2 register 3 is the Seeq page's unknown reset value, so the byte 4.0.5G
actually runs with is **unknown**. 4.0.5D avoids the question by rewriting `0x10` inside every reset (`0xbfc10870` to `0xbfc108a0`), and
IRIX rewrites its byte on every `seeq_init`.

**Inter-packet gap.** `if_ec2.o+0x424` to `+0x474`. When the 80C03 flag is set and the tunable `ec_ipg_delay` is positive, `n = (10 *
ec_ipg_delay + 8) / 16` (signed, rounded toward zero), limited to 15, and the byte written to chip register 2 is `(-n << 4) & 0xff`. When
the tunable is not positive, 0 is written. The clamped `n` is also stored back into `ec_ipg_delay` (`if_ec2.o+0x460`), so a second
`seeq_init` recomputes from the clamped value. The tunable's default is a kernel variable not read here. The HPC1 does not rewrite it per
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
handler. The common handler (`if_ecintr`) reads `+0x3c` bit 1 and, if set, writes 6 (`clear interrupt` plus bit 2, normal mode as opposed to loopback in the driver's names) to `+0x3c`
(`if_ec2.o+0xaa8` to `+0xabc`), then reads `+0x34`, `+0x38` and `+0x3c` bit 3 for the work; when bit 3 is set it writes `0xc` to `+0x3c` (`if_ec2.o+0x11e8` to `+0x11f8`), which the
HPC1 page does not yet decode. The PROM's interrupt routing for this unit was not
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
HPC1 page's open point (which flag the hardware clears) gains a third reader that polls bit 31; bit 30, the NetBSD flag, is not used by
either shipped stack's receive path. **Established** that both shipped stacks poll bit 31 as a software expectation; which bits the HPC clears
stays **inferred** (HPC1 page). A model that clears both bit 31 and bit 30 on a completed receive satisfies IRIX, the PROM and NetBSD.

## Transmit status bits (established)

The HPC1 copy of the chip's transmit status is read from `+0x34 >> 16`. IRIX tests, in the error path: bit 16 (chip bit 0) "transmit
underflow", bit 18 (chip bit 2) "16 xmit collisions", bit 19 (chip bit 3) success, and the DMA-active bit `0x400000`. The PROM tests bit
16 ("ec0: transmit underflow"), bit 18 ("ec0: xmit collision") and `+0x34` bit 22 (active). These match the data sheet's transmit status
(underflow, collision, 16 collisions, success from bit 0). The PROM pads every transmitted frame to 60 bytes
(a call with arguments 60 and the length at `0xbfc11140`, read as a maximum, inferred), the minimum without FCS.

## Transmit descriptor lifecycle and ring wrap

Read in the shipped drivers, for a model that has to run an IRIX guest past the first lap of the transmit ring. Offsets are from the start
of the object's text. **Objects read** (all IP20 kernel driver objects, `if_ec2.o`):

| Build | Where from | sha256 | Read |
|---|---|---|---|
| IRIX 5.3 | the 5.3 network-install tree, subsystem `eoe1.sw.unix`, path `usr/cpu/sysgen/IP20boot/` | `e16fe770...eaa63`, 26304 bytes | whole functions `ec_reset` (`+0x4e4`), `ec_transmit` (`+0x17e8`), the transmit half of `if_ecintr` (`+0xa30`), `ec_watchdog` (`+0x870`), `ec_hang_recovery`, `ec_recover` |
| IRIX 6.2 | the 6.2 install CD set for the Indigo2 (same IP20 objects), subsystem `eoe.sw.unix` | `36f6a0f4...9199a`, 31140 bytes | the transmit-completion function (local symbols are stripped, so offsets only) |
| IRIX 6.5 | the object already cited above | `b2da4407...6dc9f` | the same completion code |
| PROM 4.0.5D | as above | as above | transmit `0xbfc11044` and reclaim `0xbfc112e8` |

The three IRIX builds differ in layout, locking and structure offsets, but make the same decisions on the same registers and the same
descriptor bits. PROM 4.0.5G's transmit path was not compared (**unknown**; its restart is at `0xbfc14c7c` onward).

### What the driver builds (established, 5.3 `ec_reset`)

- 256 transmit descriptors in one 16-byte-stride ring (`+0x750` to `+0x84c`). Every one gets: w0 bit 30 clear, w1 bit 31
  (end of chain) **set**, software word at `+12` zero, and w2 holding the physical address of the next descriptor; the last one points
  back at the first. The ring is a closed circle from the moment of reset and is never relinked. Software state: head (oldest
  unreclaimed) is the first descriptor, tail (last posted) is the last descriptor, free count is 255.
- `ec_init` then writes the HPC (`+0x278` to `+0x2a0`): `+0x20` <- tail (the *last* descriptor), `+0x10` <- head, and the receive pair
  `+0x54` and `+0x50`. It writes neither `+0x24` nor `+0x28`; both keep whatever they held before the reset.
- Descriptors that are not part of a posted frame therefore look exactly like the "gap" at the end of a partly used ring: bit 30
  clear, end-of-chain set, valid next pointer. Nothing in the driver requires the HPC to read them.

### Posting a frame (established, 5.3 `ec_transmit`)

1. **Reclaim first** (free-count test `+0x1824` to `+0x1830`, loop `+0x1844` to `+0x198c`, only when the free count is not 255), the same walk as completion below.
2. **Room check** (`+0x1a94` to `+0x1ad8`): fragments are counted, a fragment that crosses a 4 KiB page needs two descriptors, and the
   frame is accepted only if twice the fragment count is strictly less than the free count. Otherwise the frame is dropped, nothing is
   written to the HPC, and the call returns 132. With one descriptor per frame the free count falls by one per frame from 255, so
   frames 1 to 253 (indices 0 to 252) are accepted and the 254th is the first refused, and every later frame is dropped silently until
   a reclaim frees descriptors. The reclaim frees only descriptors whose w0 bit 30 is still **set** (see below), so a model that
   clears bit 30 on completion makes the driver write `+0x34` <- 0 and `+0x10` <- head and free nothing, and transmit stalls at that
   frame. Derived from the room check above (established as arithmetic; the stall itself is a model observation, not run here).
3. **Fill one descriptor per piece**: w0 count in bits 12:0 (the `0x1fff` mask), w1 buffer address in bits 27:0, and **w0 bit 30 set**
   on every descriptor of the frame (`ori 0x40`, `+0x1ea8`, `+0x1f7c`); the first descriptor of the frame also holds the mbuf chain
   pointer at `+12`, the others hold zero. A frame under 60 bytes is padded by raising the last count (a 60-byte frame is count `0x3c`).
4. **Close the frame** (`+0x2124` to `+0x2144`): the last descriptor of the frame gets w0 bit 31 (end of packet), w0 bit 15
   (interrupt when finished) and w1 bit 31 (end of chain). Every earlier descriptor of the frame has those three bits cleared
   (`+0x1f20` to `+0x1f40`). So a single-descriptor 60-byte frame reads `w0 = 0xc000803c`.
5. **Chain onto what is already queued** (`+0x2148` to `+0x2164`): the *previous* tail's w1 bit 31 and w0 bit 15 are cleared, then
   the software tail moves to the new last descriptor (`+0x2310`).
6. **Start decision** (`+0x216c`): the driver reads `+0x34` once. If bit 22 (active) is **set** it does nothing more: the running
   channel is expected to pass the cleared end-of-chain bit of the old tail and carry on into the new frame. If bit 22 is **clear** it
   finds the first posted descriptor after the frame that finished, writes that physical address (bits 31:29 clear) to `+0x10`, `+0x20`
   and `+0x24`, then `0x400000` to `+0x34` (`+0x22f8` to `+0x2304`). It looks at no descriptor bit to decide this; the descriptor
   walk (`+0x220c` to `+0x2280`) starts from `+0x20`, skips to the end-of-packet descriptor if that one is posted, steps to the next
   descriptor, and then steps on until it finds one with bit 30 set.
7. It arms a 5-second hang timer if none is armed (`+0x2314` to `+0x2328`; 500 ticks).

### Completion and reclaim (established; same in 5.3, 6.2 and 6.5)

Run from the Ethernet interrupt and from the 2-second watchdog tick (`ec_watchdog` calls it, `+0x958`). It returns at once when the free
count is 255 (`+0x134c`). Then it reads `+0x34` (`+0x1418`):

- **Channel idle (bit 22 clear)**: reads `+0x20`, applies the same walk as above (a descriptor with bit 30 clear sends it to the software
  tail's next pointer; a posted one is walked to its end-of-packet descriptor and stepped past), writes the result back to `+0x20` and
  `+0x10` (`+0x14f8`, `+0x14fc`) and, if that descriptor is posted, also `+0x24` and `0x400000` to `+0x34` (`+0x1514`, `+0x151c`). That
  descriptor is the reclaim bound. 6.2 has the same code at `+0x1514` to `+0x15ac`, 6.5 at `+0x1464` to `+0x1510`.
- **Channel active (bit 22 set)**: the reclaim bounds are `+0x24` and `+0x28` (`+0x1520`, `+0x1524`; 6.2 `+0x15b0`, `+0x15b4`; 6.5
  `+0xc9c`, `+0xca8`).
- **Reclaim loop** (`+0x153c` to `+0x1710`) walks from the software head until it reaches either bound. For each descriptor it
  tests w0 bit 30:
  - **clear**: the driver treats the ring as inconsistent, writes **`+0x34` <- 0 then `+0x10` <- that descriptor** (`+0x157c`, `+0x1584`)
    and stops without freeing anything. 6.2 does this at `+0x1608` to `+0x1618`, 6.5 at `+0x15d8` and `+0x15e0`.
  - **set**: for a frame's first descriptor, `+12` must equal the software mbuf list head or the driver does a full re-initialisation
    (`+0x1598`, same test in `ec_transmit` at `+0x18b8`); it frees the chain, then walks the frame's descriptors up to the one with w0 bit 31
    set, and for each clears w0 bit 30, sets w1 bit 31, zeroes `+12` and adds one to the free count (`+0x1694` to `+0x16bc`).
- Status copy in `+0x34` is only counted (bits 16, 18, 19) and the 80C03 carrier flag handled; it does not drive reclaim.

**What the driver reads back from descriptors on completion: only w0 bit 30 and bit 31 (and `+12`), both as it left them. It never reads
the count, and tests no done flag.** So the interrupt-on-completion bit (w0 bit 15, set on the last descriptor of a frame, `0xc000803c` for a 60-byte frame) is an input to the chip only: nothing in the completion path reads it back, and the model need leave nothing in the descriptors or in `+0x34` beyond clearing bit 22 when the chain stops for the driver to treat the ring as drained (the free count, not a descriptor flag, decides that). The driver owns bit 30: it sets it when posting and clears it itself at reclaim.

### Consequence for the model (inferred from the software expectation, discriminating)

- **The HPC1 must not write transmit descriptor memory at all.** If a model clears bit 30 (or bit 31) of a descriptor it has sent, the
  driver's head descriptor reads as "not posted" and every reclaim ends in the `+0x34` <- 0, `+0x10` <- head pair above; nothing is ever
  freed. The free count then falls by one per posted descriptor, the room check fails when it reaches 2 (after 253 single-descriptor
  frames: 0 to 252 used, 253 to 255 never used), and the guest keeps receiving but never transmits again. A re-initialisation
  (`+0x3c` 7 then 4) rebuilds the ring and the count and the same wall arrives 253 descriptors later. The public NetBSD driver agrees that
  the hardware does not tag sent descriptors (`sq_txring_hpc1`: when idle it reclaims up to `+0x10` and restarts at `+0x10`).
  The earlier suggestion on the HPC1 page to clear bit 30 on a completed transmit was wrong for IRIX and is withdrawn there.
- **Register contract the three software stacks rely on** (software expectation; hardware rules are **inferred**):
  - `+0x10` (next descriptor): on fetching a descriptor the HPC loads that descriptor's w2 here. After the chain stops at an end-of-chain
    descriptor X, `+0x10` is X's w2 (the descriptor *after* X, even though it was never posted). NetBSD and PROM 4.0.5D reclaim and restart
    from this value (`0xbfc1156c` to `0xbfc11590`).
  - `+0x20` (current descriptor): the last descriptor being or having been processed. Anywhere inside the frame, or at its end, is accepted
    by IRIX; a descriptor with bit 30 clear sends IRIX to its software tail, which is also correct after a clean stop.
  - `+0x24` (first descriptor of the frame in progress): advanced as each frame starts. IRIX uses it as a reclaim bound only while the
    channel is active; PROM 4.0.5D frees every descriptor before it and, when idle, the one at it as well (`0xbfc113ec` to
    `0xbfc11444`), so a model that never advances it leaves the PROM with unreclaimed descriptors. `+0x28` (previous such descriptor) is used by IRIX
    as a second bound and never by the PROM.
  - `+0x34`: bit 22 clears when the chain stops; the Seeq status byte lands in bits 23:16. The driver reads it after clearing the old
    tail's end-of-chain bit, so a model that runs the whole chain inside the start write and reports idle is correct.
- **End of chain is sampled when a descriptor finishes**, not when it is fetched: a driver that finds the channel active relies on the
  cleared bit being seen.
- **No read-ahead is needed.** The three unposted descriptors at the end of a partly used ring are not a hardware requirement and the
  driver does not post them as a terminator. The HPC may stop at the end-of-chain descriptor and read nothing past it (only its w2).
- A model must not stop the channel for any reason the driver did not ask for: IRIX restarts only through the `+0x34` write, never
  waits for a self-restart, and re-initialises if the channel is inactive when its timer ticks.

### What triggers a full re-initialisation (`ec_init`, which calls `ec_reset`: `+0x34` and `+0x38` to 0, `+0x3c` 7, 10 us, 4)

Each is an explicit test in the driver. None reads a Seeq register; the receive status byte lives in `+0x38` bits 15:8.

1. **Watchdog tick** (`ec_watchdog`, every 2 s, `+0x8b0` to `+0x950`): receive DMA inactive (`+0x38` bit 14 clear) at the tick, with the
   receive pointer `+0x54` equal to the software receive tail (`+0x8c0` to `+0x8dc`) and buffers allocated; or receive DMA inactive again
   on the second test (`+0x91c`). Either one re-initialises.
2. **Transmit hang timer** (`ec_hang_recovery`, 5 s after the last post): re-initialises. It is cancelled when any frame is received
   (`+0xea8` to `+0xec4`) and by every re-initialisation. A transmit-only stall on a network that keeps delivering frames never fires it.
3. **Reclaim mismatch**: the mbuf pointer in the head descriptor differs from the software list (`+0x1598`, `ec_transmit+0x18b8`).
4. **Receive stop rate limiter** (`+0xfe8` to `+0x10b8`): more than `ec_oflow_limit` receive-stop events inside
   `ec_oflow_period` seconds (tunables, per unit) re-initialises into the larger-ring mode and schedules `ec_recover` after the period.
5. **Interface changes** from the ioctl handler (`seeq_ioctl` `+0x2404`, `+0x24cc`, `+0x2548`).
6. Not a trigger: receive overflow (`+0x3c` bit 3) alone only gets `0xc` written to `+0x3c` and the overflow-enable timer (`ec_oflow`).

Both rings are rebuilt together with every software index (above), so a re-initialisation that leaves HPC pointer registers behind still
works for IRIX provided `+0x10` and `+0x20` are loaded from the writes it makes immediately after.

## Receive descriptor lifecycle

Short answers to the four questions raised against the receive ring (5.3 `if_ecintr` and `ec_init`; 6.2 and 6.5 make the same
tests). **Established** as software expectation; the hardware side is **inferred**.

1. **What the HPC writes back.** IRIX reads only w0 bit 31 ("still armed" while set, `+0xb50` to `+0xb5c`) and the low 13 bits as the
   count remaining (`+0xb88`). Nothing else in w0 or w1 is read after a receive. The driver never writes the receive count
   registers `+0x44` and `+0x48`, so the HPC must load its count from the descriptor it fetches (w0 bits 12:0) and write the
   remaining count back to the same bits when it finishes, clearing bit 31 then.
2. **How IRIX derives and checks a frame.** Length is `0x62f` minus the remaining count (`+0xb68`, `+0xb8c`); a length of zero is
   dropped as a zero-length frame (`+0xb94`). The status byte is at buffer offset `26 + length` (`+0xcf0`), the frame at offset `26`;
   good means bit `0x20` set, with the extra checks for the multicast and station filters when the interface is not promiscuous
   (`+0xc04` to `+0xcdc`). Consumed descriptors are re-marked with **one byte store that ORs `0x80` into w0's top byte** (`+0xe58` to
   `+0xe64`); the count in w0 is left stale, which is harmless because the descriptor is not exposed again until the replenish step
   stores a fresh count: a halfword store at `w0+2` of `(old & 0xe000) | 0x632` together with a new buffer address in w1 and a fresh
   mbuf in `+12` (`+0x1150` to `+0x115c`; `ec_init` `+0x160` to `+0x16c`). Bits 15:13 of that halfword are preserved.
3. **What `0x5ed` and `0x632` count.** Each is the number of bytes the receive DMA may write into one armed buffer: lead bytes plus frame plus
   status byte. The PROM's `0x5ed` (1517) is `2 + 1514 + 1`, exactly the largest frame without CRC. IRIX's `0x632` (1586) is the
   rest of a 1612-byte buffer after its 24-byte header and 2 lead bytes (`m_vget` size `+0xf4`, cache flush of 1586 bytes at buffer + 24
   `+0x200`), so there are 69 spare bytes; frame length is `armed - remaining - 3`.
4. **Ring shape.** The receive ring is also a 256-descriptor circle (`ec_reset` `+0x684` to `+0x74c`), but only a window of
   buffers is armed: 10 by default, `ec_rbuf_num` for promiscuous or after the rate limiter trips (`ec_init` `+0x84` to `+0xac`; the 6.5
   default was not read). The window's last descriptor carries w1 bit 31 and the driver clears that bit on the old tail when it arms a new
   one (`+0x1220`), so the channel stops after filling the tail if the driver has not kept up. When the channel is found stopped the
   driver steps past its current descriptor (marks it consumed with count `0x62f` and bit 31 clear, so it reads as a zero-length frame),
   points `+0x50` at the next descriptor and starts again with `0x4000` to `+0x38` (`+0x12b8` to `+0x1348`). A model needs no read-ahead
   past an end-of-chain descriptor here either.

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

- Chip control byte: `0x10` (4.0.5D, in `ec_reset`) versus `0x37` (4.0.5G, once at attach, and possibly lost to a later reset, above). Transmit command `0x40` and `0` around it in both.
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
- Post a two-frame transmit chain (last descriptor of each frame `w0 = 0xc000xxxx`, `w1` bit 31 on the second only), start with `+0x34 = 0x400000`:
  both frames leave, `+0x34` bit 22 reads 0, descriptor words read back **unchanged**, `+0x10` equals the second descriptor's w2.
- Repeat 300 frames around a 256-descriptor ring with a driver-style reclaim (clear bit 30 and set w1 bit 31 only in software): all 300 leave.

## Unknowns

Also in [questions/ip20-ethernet.md](../../questions/ip20-ethernet.md).

- Whether the Indigo carries an 8003 or an 80C03 (route: a board photograph).
- The two leading bytes the receive DMA writes ahead of each frame.
- What the PROM does with INT2 local bit 3, and which Z85C30 channel's input carries the carrier or fault signal that 4.0.5G samples.
- The default value of the IRIX tunable `ec_ipg_delay`.
- Where the IRIX kernel's `eaddr` variable is set.
- Whether the HPC1 loads `+0x24` and `+0x28` as described under the transmit lifecycle, and what `+0x20` holds after a clean stop; only the
  software expectation is read. Route: a read of those registers after a short transmit burst on a real board, planned per the repository rules.
- PROM 4.0.5G's transmit reclaim (not compared with 4.0.5D).

## Review (2026-11-23)

Examined revision `1b211b59` of this page against the same objects it cites: `if_ec2.o` (sha256 `b2da4407...6dc9f`) and both PROM images
(4.0.5D `e6e1f1ed...f97f82f`, 4.0.5G `ae35c097...939bd`), disassembled whole with the retools toolchain's MIPS objdump (the Ghidra scripts
were not run), plus the NetBSD `if_sq.c` and `hpcreg.h` copies and the Seeq data book pages 4-5 and 4-6. Scope: register window and byte
lane, reset and presence probe, control byte and gap, station address, receive layout and completion bit, and the register accesses of
each stack. Not re-checked: the Z85C30 carrier test, transmit padding and the interrupt routing of the PROM.

Confirmed from the code: the window at `+0x100 + 4n` with word accesses and the byte in bits 7:0; registers 0, 1 and 5 as the only
host reads besides the probe; the `+0x3c` sequences (IRIX 7 then 4, PROM 5 then 4, probe 1 then 0) and the `0x80` transmit status read;
`0x37` for IRIX and 4.0.5G against `0x10` for 4.0.5D; the gap arithmetic; NVRAM bytes 250 to 255 with the `0x08` first-byte test and the
`eaddr_ok` prefixes; the two-lead-byte, no-FCS, one-status-byte layout with counts `0x632` and `0x5ed`; bit 31 as the polled flag.

Corrected in the follow-up commit: the completion-bit statement now says software expectation and keeps the hardware rule inferred; a
second reset after 4.0.5G's attach-time `0x37` write makes its effective control byte unknown (new open question); the gap tunable is
stored back clamped; the `+0x3c = 0xc` write and the counter-restart toggle were missing from the interrupt and register-read lists.
