# Everest CPU boards (IP19, IP21, IP25): the reset PROM, byte order and starting the other processors

What runs on an Everest CPU board before the IO4 monitor, where each board keeps its byte order, and how the other processors are
started. The CPU board's own reset PROM is not among the PROM images we hold, so this page reads the CPU PROM source in the 6.5.7 tree
(the IP19, IP21 and IP25 PROM source), the shipped `sys/EVEREST` headers on the 6.5 media, the shipped IO4 monitor payloads
(see [../../software/firmware/io4/prom-software.md](../../software/firmware/io4/prom-software.md)) and the shipped IP19 and IP25 kernel objects. Labels follow [AGENTS.md](../../AGENTS.md).
**Established** from the source tree is the source's statement, not a reading of the CPU PROM in a board: the shipped CPU PROM binaries
are not held, so a build difference between the 6.5.7 source and the PROMs on real boards is not excluded. Where a shipped binary
confirms a point, the line says so.

## Answers first

1. **IP19 byte order is a bit in each processor slice's own EAROM.** Bit 2 of byte 0 (set means big-endian) is one bit of the
   R4000 boot-time mode stream, a serial EEPROM holding 32 bytes of mode stream plus board constants, one part per CPU slice, clocked
   into the processor by the board's reset logic. Established (source, and the published diagnostic manual: one EAROM per CPU, a
   mode clock of about 200 kHz). That the bit is the CPU's byte-order strap rather than a separate mode store follows from the file
   that names the stream's bits: inferred for the hardware path, since neither the NEC VR4000 manual the source cites nor the board's
   reset PAL is held.
2. **The CPU PROM can write that bit, and does so itself at every start.** A power-on-diagnostic command `big 0` or `big 1` rewrites
   the boot master's EAROM byte; at start-up the master announces the stored preference, each slave that disagrees rewrites its own
   EAROM and asks the master for a whole-system reset. Established (source). There is a second preference store, an NVRAM
   variable `endianess`, whose reader is compiled out; the EAROM bit alone decides.
3. **IP25 has no EAROM.** Its R10000 mode word (memory-endian bit 15) is a constant linked into the CPU PROM at physical `0x1fc00400`,
   so the byte order is changed by burning a different PROM. Established (source and the built PROM images in the source tree: the bit
   is set in every one of them; no variant clears it). Who reads the word at reset (the board's CC variant) is inferred.
4. **The reset PROMs are socketed EPROMs** (IP19: a 27C010-class part, 128 KiB window; IP25: an AMD 27C2048-class part, 256 KiB
   window), so a replacement reset PROM is a socket swap, not a flash write. Established (the programming scripts and the PROM window
   sizes in the shipped `IP19addrs.h` and `IP25addrs.h`).
5. **The three reset-PROM entries the IO4 monitor calls are the re-enter-slave-loop, POD-over-the-EPC-UART and flash-the-LEDs
   entries.** Established (source jump table; the monitor side is in [../../software/firmware/io4/prom-software.md](../../software/firmware/io4/prom-software.md)).
6. **Other processors are started by data, not by a PROM call:** the monitor fills the target's 64-byte MPCONF entry (launch address,
   parameter, stack) and sends it interrupt level 8. Established (source of both ends).

What stays unknown: the reset logic that clocks the EAROM and the R10000 mode word into the CPU (no schematic or PAL listing), whether the
EPC presents the flash to a little-endian CPU the same way, and whether the IP19, IP21 and IP25 PROMs on real boards match this source.

## The reset PROM

Physical `0x1fc00000` (reset vector `0xbfc00000`). Board constants: IP19 PROM window `0x20000` bytes, IP25 `0x40000` (shipped headers).

| Offset | Entry | What it does (source: the IP19 PROM source's reset entry; the IP25 PROM source's vector code has the same first six) |
|---|---|---|
| `0x000` | reset | the bring-up sequence below |
| `0x008` | restart | run bring-up again |
| `0x010` | reslave | send this processor back to the slave polling loop |
| `0x018` | POD mode | enter the power-on-diagnostic command interpreter |
| `0x020` | POD over the EPC UART | the same interpreter on the IO4's serial port |
| `0x028` | flash LEDs | flash the board LEDs with a failure code in `a0`; the slave path jumps here when its EAROM cannot be repaired |
| `0x030`, `0x038` | IP25 only | re-enter POD and exit from the IP25 debug monitor |
| further slots | boot-time exception stubs | jump stubs for the TLB refill, extended refill and cache-error vectors (IP25: cache error at `0x100`); every other slot is a not-implemented stub |

The offsets match what the monitor jumps to (`0xbfc00010`, `0xbfc00020`, `0xbfc00028`), so the monitor's "reset-PROM routines" are
re-slave, POD-over-EPC and flash-LEDs. Established (both sides read).

**Bring-up order** (source: the IP19 PROM's notes and its master start-up and main code): LEDs and R4000 set-up; CC local registers and CC configuration
registers written and read back; CC UART configured (the talk to the system controller: the master waits for an `O` and answers `K`
once it is boot master, and sends a rearbitration request character after a kamikaze reset); local A-chip timeouts; first Ebus tests;
**boot-master arbitration**: each CPU derives a temporary id from its slot and slice, waits 10 ms per id for a level-1 interrupt, and the
first to time out becomes master and sends the others that interrupt; the master checks its EAROM byte against its running byte order,
builds a stack in the primary data cache, runs `main`: system inventory, the master IO4 set up in window 1, the NVRAM and the EPC
UART as console, CPU disable decisions, raw memory BIST, MC3 configuration ([memory.md](memory.md)), memory test, then the IO4 PROM is
copied out of the flash and executed. Established (source). Slices that lose arbitration run the slave loop described below.

**Loading the IO4 PROM.** The PROM's transfer code reads the 24-byte header through the IO4's EPC large window (halfword reads, low flash half
below `0x80000`, high half above), checks the magic, requires the start address to be a K0 or K1 address and the length to be at most
1 MiB, copies `length` bytes from flash offset `0x1000` to the start address uncached while summing 16-bit halves, compares the sum with
the header, checks the entry point lies inside the image and jumps. It prints "Downloading PROM header information..." and "Jumping into IO4 PROM."
(all three sources) and, in the IP21 and IP25 sources, "Downloading PROM code..." Established (source).
The strings absent from every IO4 image are therefore the CPU PROM's, as [everest-prom-payloads.md](../../software/firmware/io4/cpu-prom-payloads.md)
guessed. Only the first segment is loaded this way (the segment loader at `0x81b00000`); choosing the CPU-specific payload is the
loader's job ([io4.md](io4.md#the-io4-flash)).

## Byte order on IP19

**Where the bit is.** Each slice reads its own EAROM through its own CC chip, at CC-local physical `0x19000000` with an 8-byte stride per
byte: the 32 bytes of R4000 mode stream first (`0x19000000 + 8n`), then the board constants from `0x19000100`. The source's example file
annotates byte 0 as `0x0c`:

| Bit | Mode field (source `earom/r4000-earom.dat` comments) | Value in the stock file |
|---|---|---|
| 0 | block read response ordering | 0, sequential |
| 1 | system interface check bus | 0, SECDED |
| 2 | **byte order** | 1, big-endian |
| 3 | dirty shared mode | 1, disabled |
| 4 | secondary cache present | 0, present |
| 5-6 | system interface port width | 00, 64 bits |
| 7 | secondary cache port width | 0, 128 bits |

The board constants (CC-local addresses, one byte per 8-byte slot, multi-byte values low byte first; the PROM reads them to set the CC up): `+0x100`
Ebus frequency in Hz (4 bytes; 50 MHz in the stock file), `+0x120` piggyback-read enable, `+0x128` secondary cache size in MiB, `+0x130` and
`+0x138` the CC's IW and RR trigger values, `+0x140` CPU clock in Hz, `+0x160` real-time-clock frequency in Hz, `+0x180` and `+0x188` the 16-bit
write count, `+0x190` the ECC enable, `+0x200` the checksum (sum of 48 bytes) and `+0x210` its complement. The description file numbers the same
bytes with an 8-byte reserved gap at 32 to 39 (so its Ebus frequency is "byte 40"); the CC window omits the gap. Established (source). The stock files differ
per CPU speed and cache size (100, 150 and 200 MHz R4400 parts, 1 MiB and 4 MiB secondary cache).

The published diagnostic manual confirms the part's role: "There is an EAROM for each CPU on an IP19 board", and boards earlier than
dash-008 could corrupt it at power-on; the IO4 PROM from 1.09 repairs it and prints "EAROM checksums" (108-7045-030, section 2.7.7, page
2-38; checksum values by CPU speed and cache size are in the same section). Troubleshooting there also names the "R4k reset PAL" and the
mode clock at about 200 kHz (section 2.5.1.6, page 2-28). Established (manual). Matching strings are in the shipped IO4 payloads for IP19 and
IP25 ("CPU's EAROM can't be corrected", "...checksum is bad", "...has been repaired - power-cycle the system", "Comparing EAROM
checksums...", "Disabling CPU %d due to bad EAROM checksum"; checked in the 4.21 builds). The 6.5 IP19 and IP25 kernel objects carry no
EAROM or byte-order string (`strings -a` on `kernel.o`; the same search finds the EAROM text in the IO4 payloads), so nothing in the stock kernel names the bit.

**How it is written.** A write stores the doubleword, then rereads it until it matches (the source cites a data sheet figure of up to
10 ms), then increments the 16-bit write count the same way. The checksum command recomputes the two checksum words.

**What the PROM does with it** (source: the PROM's configuration, master and slave start-up, POD and POD-parser code):

1. On the boot master, before anything else, byte 0 is compared with `0x0c` (big) or `0x08` (little) chosen from the running Config
   BE bit; a mismatch is rewritten, and if the rewrite does not take the master abdicates. So the stored value is repaired to match the mode
   the CPU actually came up in.
2. `main` calls the endianness check: the **preferred order is bit 2 of the master's EAROM**. It prints "Big endian" or "little endian" on
   the console and the system-controller display and sends the slaves interrupt level 4 (big) or 5 (little). The NVRAM read of
   `endianess` is inside `#if 0`.
3. A slave on level 4 or 5 compares its Config BE bit with the broadcast. If it differs it writes its **own** EAROM byte 0 with the
   other value, checks it took (else flashes LEDs: bad EAROM), and sends the master a reset-request interrupt (level 7).
4. The master waits half a second, and on a reset request (or a level 4 request to repair the EAROM) writes 1 to the CC-local kamikaze
   reset register (`0x18000010`) and spins. After the reset each slice's reset logic loads the new byte 0 and the CPUs come up in the new order.
5. The POD command `big N` (help text blank in the table) writes N into bit 2 of the master's EAROM and prints the write count; a
   following `reset` makes step 3 convert the slaves. There is no `big` command in the IP25 PROM source.

All five are **established from the source**. Two consequences: a little-endian IP19 needs only the EAROM bit, not new hardware; and a
stock one-slice or four-slice board converts the whole machine from the master's preference with one reset.

**Is the PROM itself usable little-endian?** The source is written for both orders and prints `LE` or `BE` in its banner: string reads
flip the low address bits when the CPU is little-endian (`biendian.h`), the EPC UART register is addressed on lane 0 or 7 by order,
the CC UART path and NVRAM reads switch likewise, and the MC3 access-control write sets its endian bit from the CPU order (the PROM's MC3 configuration code).
**Established** (source) that the code paths exist; **unknown** that a PROM image built that way runs: no little-endian CPU PROM image is
held and the 6.5.7 tree builds the big-endian one (the make fragment `ENDIANDEFS` selects the order at build time).

## Byte order on IP25

The IP25 PROM source says in its make file that the board has no EAROM and instead links a **configuration block at
`0x400`** (right after the exception vector, physical `0x1fc00400`): a doubleword holding the R10000 mode bits (the 32-bit word sits in the
high half of the dword in the source), a doubleword of the byte `0x0a` repeated (an SCC configuration constant, present in the built images at `0x408`) and, in some
variants, test patterns. The mode word's fields are the R10000 mode bits of table 8-1 of the R10000 user manual v2.0
(PDF page 195): bit 15 is `MemEnd` (0 little-endian, 1 big-endian), bits 16-18 secondary cache size, 19-21 secondary clock divisor and so
on; the same fields are copied into Config bits 24:0 (table 14-15, PDF page 286). All nine `ip25config` variants in the tree set bit 15.

The three built images `V6/ip25prom-1MB-4-2-1_9.hex`, `V6/ip25prom-2MB-4-2-2_8.hex` and `V6/ip25prom-4MB-4-2-2_9.hex` in the same
tree were decoded for that word (bytes `05 a8 11 12`, `85 a8 12 10`, `85 a8 14 12` at offset `0x400`): read with the bytes reversed
they are `0x1211a805`, `0x1012a885` and `0x1214a885`, each with bit 15 set. The byte reversal in the
image relative to the source constant is as found; why (PROM wiring, the programming flow or a swap in the source) is **unknown**.

**Established:** the word is data in the PROM image and no code writes it; the IP25 PROM source has no byte-order switch, no EAROM
access and no `big` command, and it only reads Config to print `LE` or `BE`. **Inferred:** the board's CC variant (the "SCC" in the PROM banner
and the PROM's second constant) reads the block at reset and drives the CPU's mode inputs. So changing IP25 order means burning a PROM
with bit 15 cleared (and every later bit untouched); whether each of up to four slices reads the same block or has its own PROM is unknown.

IP21 (R8000) boards had an EAROM on early revisions; later revisions have none and software ignores the part (shipped `IP21.h`). The R8000 is big-endian only in
the sources read and was not otherwise studied.

## The IO4 side of the order

The IO4 holds a one-bit endian register in its configuration block, register `0x0e`, at slot-block offset `0x70` (the register the monitor's
IA test writes). The shipped header gives the reset value as 0, meaning little-endian (`io4.h`). Uses in the source: the CPU PROM and the IO4 monitor's IA bring-up code write
it with the opposite of a helper's result; the CPU PROM's helper returns 1 for little-endian, so it stores **1 for a big-endian CPU**, and the
POD register dump prints "Big" for 1. The IO4 monitor's own helper returns the Config BE bit directly (1 big), so the shipped monitor
(`if the CPU is little-endian store 1`) stores the **opposite** value, consistent with its listing in [../../software/firmware/io4/prom-software.md](../../software/firmware/io4/prom-software.md).
Both cannot match the hardware. The three self-consistent uses (CPU PROM write, POD dump text, the MC3 register that documents "big-endian
systems write a one" with a reset default of little-endian) point to **1 means big-endian**: inferred. The monitor's opposite value reaches
only IO4s other than the master (window 1 is skipped) and the IA test, so a single-IO4 machine never meets it. Which polarity the hardware
wants is **unknown**; the IA documentation or one trace of the register on a real board would settle it.

**What the memory board and IO4 do about order.** The MC3 access-control register (config register 3) bit 0 is the memory board's
endian mode: big-endian systems write 1; it resets to little-endian addressing with a 256-bit data bus and sub-block ordering
(source: the IP19 PROM source's memory notes, written by the board's designers). Established (source). The CPU PROM writes `0x2 | big`.

## Starting the other processors

**Slave loop.** A slice that loses arbitration (or is sent to the reslave entry) polls the CC-local pending-interrupt register at
`+0x800` (and the CC UART for a ^P to enter POD) and acts on these request levels (source `prom_intr.h`, `slave.s`):

| Level | Action |
|---|---|
| 1 | rearbitrate for boot master |
| 2 | fill the processor's status fields in the configuration block |
| 3 | old launch (jump through the launch vector) |
| 4, 5 | check or switch byte order (above) |
| 6 | enter POD mode |
| 7 | fill this processor's MPCONF entry |
| 8 | launch from MPCONF |

Destination 65 addresses the slave group, 64 the boot-master group and 127 everyone (the header comment calls the slave group #2, destination 65). The shipped monitor's start
loop (the IO4 PROM source (system initialisation)) skips every entry whose tag is not `0xbaddeed2` or whose virtual id is not the loop index (the
test the monitor page records at `0x81800860`), writes the launch fields, then sends vector `(8 << 8) | physical id`.

**The MPCONF entry** (64 bytes at `0x3000`, indexed by physical id = `(slot << 2) | slice`, up to 64 entries; the monitor walks 52; shipped `evmp.h`):

| Offset | Field |
|---|---|
| `+0x00` | tag `0xbaddeed2` |
| `+0x04`, `+0x06` | sum of the 48 EAROM bytes, stored EAROM checksum (IP19) |
| `+0x08`, `+0x09` | physical id, virtual id |
| `+0x0a`, `+0x0b` | boot error code, processor type |
| `+0x0c` | launch address |
| `+0x10` | rendezvous address (called when launching is done) |
| `+0x14` | R4000 UTLB-miss handler address (IP21: page size; IP25: the CC error-and-timeout value at reset) |
| `+0x18`, `+0x1c` | normal and cache-error handler addresses |
| `+0x20` | secondary cache size |
| `+0x24` | purpose not recorded (the header's own comment gives none) |
| `+0x28` | stack pointer |
| `+0x2c`, `+0x30` | launch parameter, rendezvous parameter |
| `+0x34` | PRId |
| `+0x38` | real stack pointer (64-bit builds) |

The launch path therefore needs no CPU PROM service: a HAL's multiprocessor start fills these fields and sends level 8. Established
(both source ends; the monitor's own read of tag and `+9` is in the monitor page).

The MPCONF header comment names levels 3 and 4 for init and launch; the PROM and the monitor use 7 and 8 (the comment is stale). The purpose of `+0x24` is the only field left open.

## Unknowns and what would settle them

- The reset logic that turns EAROM byte 0 (IP19) or the PROM block (IP25) into the CPU's byte order: board schematics or PAL listing, or a
  console log of a machine run both ways. No hardware test is proposed.
- Whether the real boards' PROMs match the 6.5.7 source: a dump of a board's PROM (a 27C010 for IP19, 27C2048 for IP25) compared with a
  build.
- A little-endian build of the CPU PROM and of the IO4 flash first stage: not held; [io4.md](io4.md#the-io4-flash) lists the open points on
  the flash side.
- The R4000 mode-stream bit meanings are the source's comment text. The NEC VR4000 manual it cites is not in the library; the R4400
  manual would confirm bit 2.
