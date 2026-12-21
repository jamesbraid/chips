# Everest MC3 memory boards: registers, bank encoding and how RAM is placed at 0

The MC3 board's configuration registers, the bank size, base and interleave encoding, and the way the CPU PROM places RAM from
physical 0. Sources: the shipped `sys/EVEREST/mc3.h` and `evconfig.h` (identical to the 6.5.7 source copies), the CPU PROM source
(the IP19 PROM source (MC3 configuration and the board designers' memory notes) and the IP25 copy), the kernel's MC3 code and the IO4 monitor
([../../software/firmware/io4/prom-software.md](../../software/firmware/io4/prom-software.md)). The register reference `docs/memory.txt` is the board designers' own table. Labels follow
[AGENTS.md](../../AGENTS.md); **established** means the source or shipped header states it. No MC3 data sheet or board manual is held.

## Answers first

1. **The CPU PROM programs MC3, not the IO4 monitor.** It finds every MC3, reads each bank's size code, builds the interleaves, writes
   each bank's size, base, interleave factor and position, then tests them. The monitor only reads the result from the configuration
   block ([address-map.md](address-map.md#low-memory)). Established (source); this settles the monitor page's "does not program MC3".
2. **RAM is placed from physical 0, largest banks first, contiguous.** The PROM sets a running base to 0 and adds each interleave's size,
   so every interleave's base is a multiple of its size. Established (the PROM's MC3 configuration code).
3. **A bank's base register holds the address in 256-byte blocs** (the low 8 bits are dropped so the 40-bit Ebus address fits in 32 bits),
   and the monitor's "Bloc" column is that value. Established.
4. **Bank size codes** are in the table below; the size word in the configuration block (`0x26d0`) is the total in blocs.
5. **Interleave factor and position** are the codes `0`-`3` for 1-, 2-, 4- and 8-way (the header's formula allows `0`-`4`), position `0` up
   to ways minus 1. The monitor's "IP, IF" labels are position and factor. Established.

## Board layout

Two leaves per board, four banks per leaf (eight banks), 32 SIMM slots; bank numbers in the monitor are `A` to `H`. A leaf's registers can
be read only while at least one of its banks is enabled. Board registers (config register number, width, access, reset value):

| Reg | Width | Access | Reset | Role |
|---|---|---|---|---|
| `0x00` | 8 | rw | 0 | bank enable, one bit per bank: bit 0 L0B0, 1 L0B1, 2 L1B0, 3 L1B1, 4 L0B2, 5 L0B3, 6 L1B2, 7 L1B3 |
| `0x01` | 32 | r | 2 | board type (`0x02`, MC3) |
| `0x02` | 32 | r | 0 | revision level; bits 3:0 are the MA chip revision's high nibble, the low nibble is BIST result bits 19:16 |
| `0x03` | 3 | rw | 2 | access control: bit 0 endian mode (big-endian systems write 1; reset is little-endian), bit 1 sub-block order, bit 2 64-bit Ebus. Reset default is a 256-bit data bus, sub-block order, little-endian addressing; the CPU PROM writes `2 | big` |
| `0x04` | 17 | rw | `0x13322` | memory-error interrupt: bit 16 enable, bits 15:8 priority (level), bits 6:0 destination |
| `0x05` | 17 | rw | `0x13422` | Ebus-error interrupt, same format |
| `0x06` | 20 | rw | 0 | BIST result and progress: bits 1:0 leaf in progress, 11:8 and 7:4 leaf signatures, 19:16 MA revision. Write 0 to start; the source says it was not decided whether a 1 in the signature means pass or fail |
| `0x07` | 20 | rw | `0xfffff` | data-resource timeout |
| `0x08` | 4 | r clear | 0 | Ebus error: 3 sender address error, 2 sender data error, 1 Ebus address error, 0 Ebus data error |
| `0x09` | 0 | w | | initialise the refresh counter |
| `0x0a` | 4 | rw | `0xf` | leaf control enable (refresh continues regardless) |
| `0x0f` | 0 | w | | board reset (as a system reset, for this board only) |

Per-leaf registers (leaf 1 adds `0x40`):

| Reg | Role |
|---|---|
| `0x10 + 4*b` | bank *b* size code (3 bits, reset from the SIMM presence) |
| `0x11 + 4*b` | bank base, 32 bits, in 256-byte blocs; all banks of an interleave share one base |
| `0x12 + 4*b` | interleave factor code (3 bits) |
| `0x13 + 4*b` | interleave position (4 bits) |
| `0x20`, `0x21` | error status (4 bits: 3 multiple, 2 single-bit read, 1 uncorrectable read, 0 uncorrectable partial write); `0x21` clears on read |
| `0x22`, `0x23` | error address, bits 39:32 and 31:0 |
| `0x24` | BIST status (24 bits, six stages) |
| `0x30`-`0x33` | ECC syndrome slices 0 to 3 (16 bits) |

**Size codes**: `0` 16 MiB (256K-deep SIMMs), `1` 64 MiB, `2` 128 MiB, `3` 256 MiB, `4` 256 MiB (asymmetric), `5` 1 GiB, `6` 1 GiB
(asymmetric), `7` bank not installed. Writing 7 disables a bank's BIST. The PROM's size table in blocs is
`0x10000`, `0x40000`, `0x80000`, `0x100000`, `0x100000`, `0x400000`, `0x400000`, `0`. A board holds at most 2 GiB; eight boards give 16 GiB
(`EV_MAX_MC3S`). Established (source tables; the kernel's the Everest error code carries the same table). What "asymmetric"
changes in the hardware is unknown.

## Placement algorithm

For each MC3 in slot order the PROM reads sizes, drops banks marked disabled in the NVRAM inventory, and builds interleaves greedily: it
groups banks of equal size across boards into the largest power-of-two interleave it can (up to 8-way), unless the `balance_memory`
variable asks for one interleave factor everywhere; failing a build it halves the cap. It then programs banks starting from base 0 with
the **largest bank sizes first** (a base must be a multiple of the size), each interleave consuming `size * banks` blocs, and records the
base in the bank's record so the monitor prints "Bloc". The memory test then writes a counter into each interleave's first and last
lines through the uncached physical alias ([address-map.md](address-map.md#answers-first)) and reads them back, to detect overlapping
interleaves, and disables a failing bank. Established (source).

Within an interleave, consecutive 128-byte lines rotate across the banks by position (the test addresses `i << 7` for position `i`), so
interleaving is at cache-line granularity on the 256-bit bus (inferred from the test addressing).

## Kernel use

`mc3_init` in the kernel reads the bank records the PROM left, connects the two error interrupts at levels `0x7c` and `0x7d`, sets the
enable bit of each, and fixes up the bank counts of interleave members that the PROM only recorded on the first bank. The kernel takes the
memory size from the configuration block in blocs and burns the last page, because some devices (HIPPI, A64 VME) cannot DMA from it
(the kernel's Everest memory-support code). On an IP19 or IP25 kernel nothing reconfigures banks. Established.

## What is not known

- What the asymmetric size codes (`4`, `6`) mean for the address decode, and the MA chip revision behaviours the kernel's
  `MC3_CFG_READ_WAR` guards (it serialises configuration reads; the cause is not stated).
- The IP21 and IP25 PROM copies of the MC3 configuration code were not compared line by line with the IP19 one.
- Electrical facts (SIMM type, timing): no board manual is held.
