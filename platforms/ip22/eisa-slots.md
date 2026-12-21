# Indigo2 (IP22) EISA slots: what software reads from a slot, and how it finds them

What an operating system can read from an EISA slot on the Indigo2 (Full House), and how the shipped firmware and kernel enumerate the slots.
The short answer: **only the four-byte product ID at `0xzC80` is read, by the kernel, and it is printed only when the kernel's `showconfig` flag is set; nothing else per slot is read by anything held.**
Read from the IRIX 6.5.22 IP22 object `eisa.o` (a member of `io.a` in the `IP22boot` set, `io.a` sha256
`022f8bdbc0627cf7c2896969dbbaa8bc42d9b5ec5bcc145995a8e2a02ca8effc`) and `kernel.o` (sha256 `f41fddca9da2e0888aeef95383ec785fd7c4b4feb63df00a684b2f9ce61e7c80`), the three PROM images in
[prom-images.md](../../software/firmware/prom-images.md) (IP22 5.3 Rev E, IP24 5.3 Rev B10, IP28 6.2 Rev A), the public Linux `arch/mips/sgi-ip22/ip22-eisa.c` and the
OpenBSD `sys/arch/sgi/sgi/eisa_machdep.c`, and the published MC specification (revision 1.15). Labels as in [AGENTS.md](../../AGENTS.md). Nothing here was measured on hardware.

## Where the slots are

- **EISA I/O ports are physical `0x00080000 + port`** (ports `0x0000` to `0xffff`), reached uncached as `0xa0080000 + port`. The MC lists "EISA I/O Space" at `0x00080000`, 64 KB,
  and a second 64 KB "EISA I/O Space Alias" at `0x00090000` (MC specification section 4, printed p. 22). **Established.**
  The kernel's slot-ID reads and every PC-style port it touches are in the first window; its two EISA interface registers (below) are in the second (`0xa0090004`, `0xa009ffc0`, `0xa009ffc8` and `0xa009ffcc`).
  Whether the second window repeats the first's ports is **unknown**.
- **Slot z's I/O space starts at `0xz000`**, so its product ID is at port `0xzC80` to `0xzC83`, physical `0x00080000 + 0xz000 + 0xc80`. **Established** (`eisaprobe`, below; the same
  addresses in Linux `decode_eisa_sig`).
- **Which slots exist: `eisa.o` probes slots 1 to 4** (`eisaprobe` loops four times from slot 1; Linux defines four, `IP22_EISA_MAX_SLOTS`). **Established** for the loop bound. How many connectors a given chassis
  has is **unknown**: the published Indigo2 notes name two logical GIO slots that share their connectors with EISA ([gio-graphics-slots.md](gio-graphics-slots.md)) and the kernel does not say.

## Is EISA there at all

- **The kernel tries EISA only on a Full House board.** `mlreset` in `kernel.o` calls `eisa_init` after the Full House test (`is_fullhouse_flag`, set from IOC2 system-ID bit 0; `kernel.o` `0x4238` to `0x4244`). **Established.**
- **`eisa_init` then probes the interface unit with a no-fault word read of `0xa009ffc0`** (`earlybadaddr`, `eisa.o` `0x0` to `0x18`). If it faults the kernel prints "EIU missing -- disabling EISA." and returns,
  leaving EISA off. **Established.** The MC `SYSID` bit 4 ("EISA bus present") is not what gates it: `mlreset` calls `eisa_init` on the Full House test alone. Linux tests that bit instead
  (`SGIMC_SYSID_EPRESENT`), and the [MC page](../../devices/mc/README.md) records that no PROM code tests it. So a model must make the read of `0xa009ffc0` answer on an Indigo2 that has EISA.
- **No PROM image reads a slot or sets EISA up.** In the three images no `lui` loads `0xa009` (the uncached alias window), and every `lui` of `0xa008` (the uncached EISA I/O window) sits in the bell
  code: IP22 `0xbfc0b3e4` to `0xbfc0b4f8` and `0xbfc0ca74`, IP24 `0xbfc0ad64` to `0xbfc0adf0` and `0xbfc0c44c`, IP28 `0xbfc0e498` to `0xbfc0e5ec` and `0xbfc0f538`. Their only EISA I/O accesses are timer and
  speaker ports: `0x42`, `0x43` and `0x61` in the bell code ([beeper.md](beeper.md)), and in the IP28 image a routine at `0xbfc0e5bc` (called from `0xbfc0e418`) that probes port `0x43`, then writes `0x76` to port `0x43` and 0 to port `0x41` twice, setting up timer counter 1 as the kernel's refresh code does. The strings "EISA" and "eisa" in the PROM are ARCS component type names, not probes. **Established** for the constants searched; **inferred** that nothing builds those
  addresses another way.

## The EISA interface unit and bus set-up (`eisa_init`, `eisa.o` `0x0`; established, register names from Linux and OpenBSD)

| Step | Address (physical) | Value | Name |
|---|---|---|---|
| 1 | `0x0009ffc8` word | `0x0000ffff` | EIU pre-empt |
| 2 | `0x0009ffcc` word | `1` | EIU quiet |
| 3 | `0x0009ffc0` word | `0x40f3c07f` | EIU mode |
| 4 | port `0x461` byte | `1`, a 10000-count spin loop, then `0` | extended NMI and reset control |
| 5 | ports `0x20` and `0xa0` (byte) | `0x11` | PC 8259 pair, first control word |
| 5 | ports `0x21` then `0xa1` | `0` and `8` (vector bases), `4` and `2` (cascade), `1` and `1`, then masks `0xfb` and `0xff` | the same pair, remaining words |
| 6 | port `0xd4` | `0` | DMA controller 2 single-channel mask |
| 7 | | | `setlclvector(19, eisa_intr, 0)`, the per-channel semaphores, then `eisaprobe` |

- The interface unit's status register (`0x0009ffc4`) and interrupt acknowledge (`0x00090004`, byte) are named by Linux and OpenBSD; the kernel's interrupt handler reads the acknowledge byte as the 8259
  vector (0 to 15), then the two DMA controllers' status ports `0x08` and `0xd0`, dispatches up to four handlers per level, and sends EOI (`0x20`) to port `0xa0` for levels 8 and up, then to `0x20`. After three
  unclaimed interrupts within 100 clock ticks, the next one prints "eisa_intr: too many stray interrupts--disabling EISA interrupts" and clears vector 19 (`eisa.o` `0x20c` to `0x428`). **Established.**
- Level versus edge is set in the PC edge/level registers at ports `0x4d0` and `0x4d1` (`eisa_ivec_set`, `eisa.o` `0x574` to `0x6ec`). **Established** for the ports; their PC-AT meaning is **inferred** (no document names the part).
- Whether the EIU's mode, pre-empt and quiet words have fields a model must honour is **unknown**: no held document describes them. Linux and the kernel agree on the three values above.

## `eisaprobe` (`eisa.o` `0x6f0` to `0x890`): the only per-slot read

For slot 1 to 4, `eisaprobe` does the following (all established from the disassembly):

1. Read byte `0xa0080000 + slot*0x1000 + 0xc80`. While the high nibble of that byte reads `0x7`, read it again; there is no time-out. The meaning of a `0x7x` first byte (a board that
   is not ready) is the usual EISA convention and is **inferred**; no held document states it.
2. Read the three bytes at `+0xc81`, `+0xc82`, `+0xc83`. All four reads are single bytes.
3. If the four bytes, taken as one big-endian word, are `0xffffffff`, the slot is empty; the kernel prints "no EISA board found at slot %d" and goes on.
4. Otherwise it builds a seven-character name and prints "EISA board %s at slot %d". The first three characters are the compressed vendor code, five bits each, `'@'` plus the value
   (`byte0 >> 2`, then `((byte0 & 3) << 3) | (byte1 >> 5)`, then `byte1 & 0x1f`). The last four are the product and revision bytes (`byte2`, `byte3`) shown as one hex digit per nibble, formed as
   `'0' | nibble`, so a nibble from `0xa` to `0xf` prints as `:` to `?` rather than `A` to `F` (a kernel quirk). Linux prints the same layout correctly (`%04X`) and treats byte 0 with bit 7 set as no board.
5. **Both prints are conditional on the kernel's `showconfig` flag.** With it clear, the probe reads the four bytes and discards them: nothing is stored and no driver is told. `eisaprobe`'s result is
   in local variables only. **Established.**

- **Add-on drivers reach a slot through `pio_mapalloc`** (`kernel.o` `0x9774`). For the EISA types it returns a KSEG1 address built as `0xa0080000 | port` for one type (`0x988c` to `0x9898`) and
  `0xa0000000 | address` for the other, and the second case calls `eisa_refresh_on` (`0x9878`). Which of the two is I/O and which is memory is **inferred** from those bases; `prom_reinit` calls
  `eisa_refresh_off` (`0x34c`). No held driver uses these.

So the vendor/product ID is **read, decoded and printed**; it is not used to bind a driver in anything held. The `IP22boot` set has no EISA card driver (no object other than `kernel.o` imports `eisa_init`, `eisa_ivec_*`
or `eisa_dma_*`); the DMA, interrupt-vector and refresh helpers in `eisa.o` exist for add-on drivers. **Established** (symbol search of every `IP22boot` object).

## What is not read

- **Nothing beyond the four ID bytes is read from a slot.** The kernel never touches `0xzC84` (the per-slot enable and control byte on a PC-style EISA bus) or any other port of the slot, never reads function records,
  and never reads configuration RAM or NVRAM for EISA: `eisa.o` has no reference to any non-volatile register, and its only slot addresses are the four `+0xc80` to `+0xc83` bytes above. No PROM image reads a slot at all
  (above). **Established** for the objects held (`eisa.o`, `kernel.o`, the three PROMs); the ECU-style configuration programs that some EISA systems ship are not in the held binaries (no such program
  was found; **unknown** whether the Indigo2 ever had one).
- A model that wants to boot IRIX or any NT HAL that follows the same plan needs, per slot: a byte read at `0xzC80` to `0xzC83` that returns `0xff` four times when the slot is empty, a stable ID otherwise, and a
  first byte whose high nibble is not `0x7`. Reading `0xzC84` and above is not exercised by anything held, so it is a model choice.

## Byte lanes from the CPU

What the held sources fix about which bytes of a CPU access reach an EISA device (the big-endian CPU of the shipped IRIX and PROM; no little-endian IP22 software is held):

- **Single-byte accesses use the natural address, with no lane swap (established).** Every EISA I/O access in `eisa.o` is a byte at `0xa0080000 + port` taken as written:
  the four slot-ID bytes at `+0xc80` to `+0xc83` read in order and joined big-endian (`eisaprobe`), the 8259 and counter ports, and the DMA set-up in `eisa_dmachan_alloc` and
  `eisa_dma_prog` (`sb` at `0xa0080000 | port`, address low byte then high byte through `sra 8`, `eisa.o` `0xd1c` to `0xda4`). Linux `decode_eisa_sig` reads `inb(addr + i)` for `i` 0 to 3 the same way.
  No access in any held PROM or kernel object applies an address XOR to a port.
- **The MC specification does not state an EISA lane rule (established as absence).** Section 4 and section 3.1.5 and 3.1.6 give the CPU map and say EISA reads and writes
  "look like normal GIO64" ones with an extra address strobe; section 1.3 and the GIO64 specification (section 4, byte-count cycle) give byte order only as a per-transfer endian bit and the alignment
  "so that the data is properly aligned for main memory". Nothing there says how the EISA chip set steers lanes. The MC register `EISA_SIZE` (GIO64ARB bit 4) is the width of EISA transfers
  on the GIO side, to be 0 (32-bit) for Indigo2, which is not a lane rule.
- **Half-word and word accesses (software expectation, from one public driver).** No held IRIX path issues a 16- or 32-bit EISA access except the interface unit's own words at `0xa009ffc0` to `0xa009ffcc` and
  the lane-agnostic read-modify-write helpers in `eisa.o` (`andh_rmw`, `orw_rmw` and the like) and `pio_testseth`/`pio_testsetw`, which no held object calls. OpenBSD `sys/arch/sgi/localbus/imc.c`
  does plain 16- and 32-bit loads and stores for EISA `bus_space_read_2`, `read_4` and their writes, and byte-swaps only its stream (`read_raw`, `write_raw`) copies for EISA I/O. That is
  consistent with the interface presenting a little-endian device's multi-byte register value to a big-endian CPU unswapped, so a half-word at port `P` sees the byte at `P` as the low byte. It is the OpenBSD
  author's expectation, not a measurement or a vendor statement: **software expectation**.
- **EISA memory** is the CPU window `0x000a0000` to `0x07ffffff` and `0x80000000` and up (MC specification section 4); `pio_mapalloc` hands out `0xa0000000 | address` for it. No held code reads or writes it. Lane behaviour: **unknown**.
- **The interface unit's swap or lane controls** (mode word `0x40f3c07f`, pre-empt and quiet words): **unknown**; no held document describes the fields. An NT HAL following the shipped IRIX plan needs only byte accesses.

## Open

- The EIU's register fields and what its status word `0x0009ffc4` returns: **unknown** (no specification held).
- Whether the second 64 KB window repeats ports `0x0000` to `0xffff` or is only the EIU's own space.
- How many EISA connectors each Indigo2 chassis has, and which share a connector with GIO slots.

These are listed in [questions/ip22-eisa-slots.md](../../questions/ip22-eisa-slots.md).
