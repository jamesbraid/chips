# Everest address map: RAM, I/O windows, the CPU-local block and interrupts

Where RAM ends and I/O begins on IP19 and IP25, what the CPU-local block at `0x18000000` holds, how interrupts reach a processor, and
the structures the CPU PROM leaves in low memory. Sources: the shipped `sys/EVEREST` headers on the 6.5 media (identical to the 6.5.7
source copies for `IP19.h`, `IP19addrs.h`, `IP25.h`, `IP25addrs.h`, `evconfig.h`, `evmp.h`, `gda.h`, `io4.h`, `mc3.h`), the CPU PROM
and kernel source in the 6.5.7 tree (the IP19 and IP25 PROM source, the Everest kernel code), the shipped IO4 monitor payloads and the
IP19 and IP25 kernel objects, and the published diagnostic manual 108-7045-030. Labels follow [AGENTS.md](../../AGENTS.md). Companion pages:
[cpu-board.md](cpu-board.md), [memory.md](memory.md), [io4.md](io4.md), [../../software/firmware/io4/prom-software.md](../../software/firmware/io4/prom-software.md).

## Answers first

1. **The Ebus is a 40-bit physical address bus with a 256-bit data bus** (published manual, figure 1-2, PDF page 17). RAM is
   contiguous from physical 0 up to the installed total (the CPU PROM places banks from base 0, largest first). Established.
2. **RAM does run across the low I/O windows.** A processor's uncached access to physical `0x10000000`-`0x1fffffff` (IP19: the IO4
   small windows from `0x10000000`, the CPU-local block at `0x18000000`, EAROM, LEDs and the PROM up to `0x1fffffff`) goes to the CC chip
   and the I/O, not to RAM. RAM that the installed boards put at those Ebus addresses is **shadowed** for uncached access; the CPU PROM
   tests it through an alias, physical `0x0f_f000_0000` to `0x0f_ffff_ffff` (add `0xff0000000` to an address in `0x1xxxxxxx`). Established
   (CPU PROM source, both IP19 and IP25). The cap of the IO4 monitor's descriptors (`0x1a6a0000`) lies inside that range, so the monitor
   describes shadowed RAM as free memory. Established for the arithmetic.
3. **The kernel reaches that RAM with cached, coherent accesses and never with uncached ones.** The shipped `mips_addrspace.h` says that on
   Everest the only way to memory is a coherent access and that K1 is for programmed I/O only, and the kernel's direct-map limit for K1 is
   256 MiB. So whether the CC separates cached from uncached accesses (and so lets cached KSEG0 reads of `0x10000000`-`0x1fffffff`
   reach RAM) is **inferred**: no document states the decode.
4. **IP21 and IP25 move the small I/O windows to physical `0x4_0000_0000`**, above any RAM (8 memory boards at 2 GiB is 16 GiB, so RAM
   stops below `0x4_0000_0000`). Established for the addresses and the 16 GiB bound; that this is why they moved is inferred (a header
   comment in `IP21.h` and `IP25.h` says the low addresses overlap physical memory at 256 MB to 512 MB).
5. **The CPU-local block stays at `0x18000000` on IP19 and IP25** and at `0x4_1800_0000` on IP21 (the TFP board). Established.
6. **Interrupts are Ebus writes of a 15-bit vector** (level 0-127 in bits 14:8, destination in 6:0); a processor's pending levels are in
   two 64-bit registers and delivered to the CPU as one Cause bit. Established; the Cause-bit mapping of the CC's five pins is inferred.

## Physical map

| Physical | IP19 | IP25 | Notes |
|---|---|---|---|
| `0x0000_0000` upward | RAM | RAM | contiguous; low-memory layout below |
| `0x1000_0000`-`0x17ff_ffff` | IO4 small windows | RAM (uncached access shadowed by the CC; see answer 2) | IP19: `0x10000000 + (window << 19) + (adapter << 16)`, adapters 1-7 of 64 KiB, `window` is the number the PROM gives the IO4 (the master is 1) |
| `0x1800_0000`-`0x1800_7fff` | CPU-local registers | same | table below |
| `0x1800_8000` + `slot*0x800` | configuration registers (2 KiB per slot, 16 slots) | same | register *n* at `+8n`; processor *p* adds `0x40*p` to *n* |
| `0x1802_0000` | real-time clock (64-bit, free running) | same | cycle 21 ns in the kernel header; stored RTC frequency in the EAROM (IP19) |
| `0x181c_0000` | bus-tag RAM | same | tested by the PROM |
| `0x1830_0000` | write-gatherer input | `0xbe00_0000_1830_0000` (graphics write input) | IP19 `WGDST` at `+0x300`; IP25 graphics-write registers `+0x300`/`+0x308` |
| `0x1900_0000` | EAROM | none | [cpu-board.md](cpu-board.md) |
| `0x1900_4000` | LED display | same | |
| `0x1a00_0100` | sync-signal write | same | starts the processors' RTCs together |
| `0x1c00_0000`, `0x1fc0_0000` | boot PROM windows | same | reset vector at `0x1fc00000` |
| `0x4_0000_0000`-`0x4_07ff_ffff` | unused | IO4 small windows | same formula as IP19 with base `0x4_0000_0000`; ceiling `0x4_0800_0000` |
| `0x4_4000_0000` to `0x5_ffff_ffff` | IO4 large windows | same | `0x4_0000_0000 + (window << 30) + (adapter << 27)` for windows 1 to 7: 128 MiB per adapter, 1 GiB per window; adapter 0 holds the IA map RAM ([io4.md](io4.md)) |
| `0xf_f000_0000`-`0xf_ffff_ffff` | alias of the RAM shadowed by `0x1000_0000`-`0x1fff_ffff` | same | PROM tests only; unknown to the kernel |

Address formulas are from the shipped `io4.h` (small and large window macros) and `IP19.h`, `IP25.h`. The monitor's own "large window"
routine at `0x81812dc0` (monitor page) is the same formula with `window` as its second selector: `0x4_0000_0000 + slot*0x4000_0000 +
window*0x800_0000 + offset` is the large-window address with the IO4 window number in the high field and the adapter in the next. In
other words `x` there is the IO4 window number, not a slot, and `window` is the adapter. Established by agreement of two forms of
the same decode.

**The IO4 window number, not the slot, selects the window.** Each IO4 is told its window number through its large-window and small-window
registers (config registers 0 and 1), and the master IO4 is given window 1 whichever slot it sits in; the CPU PROM sets this up
(`io4_initmaster`) and the monitor's console code builds the EPC window from "slot 1" because that means window 1. This resolves the
monitor page's puzzle about the master IO4's slot: the first IO4 in the Guide's slot 15 gets window 1. Established.

### Low memory

| Physical | What (kernel/PROM header comments and structures) |
|---|---|
| `0x0000` | utlb miss, xutlb miss at `0x80`, general exception at `0x180` |
| `0x0400` | the global data area. Word 0 is the magic `0x58464552`, the ASCII bytes `XFER` the monitor tests for; word 1 is a request from the kernel to the PROM (1 halt, 2 power down, 3 restart, 4 reboot, 5 interactive mode); then NMI vector, master processor's SPNUM, hooked exception pointers, the virtual dip switches, the EPC pointer for PROM re-entry. The CPU PROM stores the magic (source: the PROM's configuration code); the kernel stores requests. |
| `0x0a00` | extended error block |
| `0x0e00` | cache-error exception frame |
| `0x1000` | ARCS system parameter block (the monitor's) |
| `0x2000` | the configuration block `evcfginfo`: 16 board entries of 108 bytes, then the fields below |
| `0x2800` | error log block |
| `0x3000` | MPCONF, 64 bytes per processor ([cpu-board.md](cpu-board.md#starting-the-other-processors)) |
| `0x4000` | start of the non-debug kernel; symmon stacks from `0x6000` |
| `0x0158_0000`, `0x0160_0000`, `0x0170_0000`, `0x0180_0000`, `0x01b0_0000`, `0x01c0_0000`, `0x0200_0000` | slave stacks, flash transfer buffer, graphics PROM copy, IO4 monitor, Ethernet buffers, debug monitor, free memory (shipped `IP19addrs.h`) |

**Resolving the monitor page's table.** The 108-byte board entry and the words after the sixteen entries are the shipped `evconfig.h`
layout: after `16 * 108 = 0x6c0` come the magic `0xdeadbabe`, the start time (seconds, nanoseconds), the bus clock in Hz,
**the total memory size in 256-byte blocks** (`0x26d0`), the master EPC's adapter number (`0x26d4`), the **virtual dip-switch word**
(`0x26d8`) and the 11-byte serial number (`0x26dc`). The unit of `0x26d0` is therefore 256 bytes: the kernel's simulator default is `65536`, commented as 16 MiB. The dip-switch bits are: `0x8000` no graphics or autoboot, `0x100` no slave processors, `0x80`
manufacturing mode, `0x40` no boot-master arbitration, `0x20` straight to POD, `0x10` no diagnostics, `0x08` default environment, `0x04`
no memory clear, `0x02` boot from the second IO4, `0x01` print PROM debug messages. So the flag bits the monitor tests at `0x26d8` are
`0x80` (manufacturing mode, which also selects the system-controller console) and `0x01` and `0x8000` (PROM debug, no graphics).
Established (shipped header; the monitor's reads agree in offset and width).

A board entry holds a union (IO4: eight 12-byte adapter records and the window number; MC3: eight 12-byte bank records and the MC3
number; CPU: four 16-byte processor records, the board's CPU count, CC revision and flags) at `+0`, then `+0x64` board type,
`+0x65` revision, `+0x66` enabled, `+0x67` NVRAM inventory byte, `+0x68` diagnostic value, `+0x69` slot. The monitor page's
"slot number at `+0x60`" is the union's last byte (the MC3 virtual number, IO window number or CPU number), not the slot; the slot
is `+0x69`. That reading comes from the header structure and has not been rechecked against the `0x8180bd4c` listing.
Board types are `0x11` IP19, `0x12` IP21, `0x13` IP25, `0x21` IO4, `0x22` IO5, `0x31` MC3.

A processor record is 16 bytes: launch address, launch parameter, status, enable, inventory, diagnostic value, virtual id, speed in MHz,
log2 of the secondary cache size, CPU PROM revision. An IO adapter record is 12 bytes: enable, inventory, diagnostic value, type, virtual
id, subtype (the id read from the F chip's master register). A bank record is 12 bytes: base bloc, slot, enable, inventory, diagnostic
value, interleave position, interleave factor, size code, count of banks in the interleave. Established (shipped header).

## CPU-local block (physical `0x1800_0000`, uncached, 64-bit accesses)

Names are from the shipped headers; "IP25" notes where the IP25 header differs. Everything here is **established** from the headers
and the kernel's use; the listed Cause-bit pairing is inferred.

| Offset | Register | Role |
|---|---|---|
| `+0x008` | SPNUM | read: bits 5:2 slot, 1:0 slice |
| `+0x010` | KZRESET | write 1: reset the whole system (the "kamikaze" reset). The monitor's restart routine at `0x8180b2b0` writes this and spins |
| `+0x100` | SENDINT | write a vector: raise a level at a processor or group ([below](#interrupts)) |
| `+0x200` | SYSCONFIG | read: bit per occupied slot (15:0), per CPU slot (31:16), per memory slot (47:32) |
| `+0x300`, `+0x308`, `+0x340` | write-gatherer destination, control, clear | IP25: graphics-write destination and control (bits 4 ignore command, 2 word swap, 1 enable), no `+0x340` |
| `+0x400`, `+0x408` | UART command, data | the CC's UART to the system controller (monitor page) |
| `+0x500` | scratch | IP25 only |
| `+0x800`, `+0x808` | IP0, IP1 | pending levels 63:0 and 127:64 |
| `+0x820` | HPIL | highest pending interrupt level |
| `+0x828` | CEL | current execution level; the CC interrupts the CPU for pending levels at or above it (inferred from the kernel's own pending test) |
| `+0x830` | CIPL0 | write a level number to clear that pending level (the monitor's loop of 0 to 127 clears all) |
| `+0x838` | IGRMASK | which processor groups this processor belongs to |
| `+0x840` | ILE | enable bits for the five CC interrupt sources: `1` Ebus, `2` compare timer, `4` CC UART, `8` error and timeout, `0x10` write gatherer |
| `+0x850` | CIPL124 | write a source's bit to clear it (the kernel clears the compare timer with `2`) |
| `+0x900`, `+0x908` | ERTOIP, CERTOIP | error and timeout pending, clear; mask `0x3ff` (IP25 `0x1fffff`) |
| `+0x910` | ECCSB_DIS | IP19: disable single-bit ECC correction reporting. IP25: single-bit error register |
| `+0x918`-`+0x948` | IP25 only | error address, error tag, system-bus error (two words), three debug registers |
| `+0xa00` | RO_COMPARE | read-only copy of the RTC compare value |

Per-slot configuration registers sit at `0x18008000 + slot*0x800 + 8*n`. A CPU board's registers: per-board registers 0 board enable (the
processor enable vector), 1 board type, 2 revision, 3 urgent timeout, 4 read-resource timeout, 6 error, 7 error clear; per-processor
registers `0x10`-`0x13` timer compare (one byte per register), `0x14` piggyback read enable, `0x15` ECC check disable, `0x16` clock period,
`0x17` processor data rate, `0x19` CC revision (`0x1f` rev 1, `0x1e` rev 2; rev 1 reuses it as the write-gather retry timeout), `0x20`
IW trigger, `0x21` RR trigger, `0x3e` cache size code, each processor at `+0x40` registers from the previous one. The monitor page's
`slice*0x200 + 0xa8` word is processor register `0x15` (ECC check disable); `+0x00` to `+0x58` of the slot block are per-board
registers (for an IO4 see [io4.md](io4.md)); the monitor's `+0x08` test pattern goes to register 1, which on an IO4 is the small-window register. IP25 shadows many
CPU-local registers into its configuration registers (`0x28`-`0x30` error registers, debug words `0x1a`-`0x1f`, SCC revision `0x19`).

## Interrupts

**Vector format.** `(level << 8) | destination`, level 0 to 127. Destination bits 6:0: for one processor, `(slot << 2) | slice` (IP21:
slice shifted by 1); for a group, bit 6 set and the group id in 5:0; `0x7f` global (any processor). Every interrupt-capable part holds such a
vector in a register: the kernel writes it (`evintr_connect`) into the EPC interrupt-identity registers, the F chip's interrupt-map register,
the S1 chip's, the MC3 error-interrupt registers (bit 16 enable, bits 15:8 level, 6:0 destination) and so on. Writing a vector to
`SENDINT` is the CPU-to-CPU interrupt; the kernel's cross-CPU action uses level `0x73`, TLB shootdown `0x74`, group action `0x72`.

**Delivery.** The CC latches the level; when the highest pending level (HPIL) exceeds the current execution level (CEL) it raises one
CPU interrupt, which the kernel handles as a device interrupt: it reads HPIL to learn the level, runs the registered handler at the
level's priority, and clears the level through CIPL0. Raising CEL masks lower levels without touching the CPU's Status register. The shipped IP19 kernel
uses these Status/Cause bits (`IP19.h`): `0x100`, `0x200` software, `0x400` Ebus device levels, `0x800` the timeout timer, `0x1000` the CC
UART, `0x2000` error and timeout, `0x4000` write-gather timeout, `0x8000` the CPU's count/compare. The five CC sources in ILE pair with
`0x400`, `0x800`, `0x1000`, `0x2000`, `0x4000` in that order (inferred from the names and the kernel's dispatch).

**Level allocation** (shipped `evintr.h`): `0x10`-`0x37` VME (8 per adapter, allocated up from `0x10`), `0x38` downward graphics (FCG) 8 per
adapter, `0x40` VMECC error, `0x41` EPC Ethernet, `0x46` GIO, `0x4b`-`0x4e` HIPPI, `0x4f + n` S1 chip *n*, `0x5f`-`0x62` EPC parallel
port, `0x63` EPC external, `0x64`-`0x6a` GIO devices, `0x6b` the last low-priority device level, `0x6c` EPC DUART 0 (keyboard and mouse
Z85130), `0x6d` DUART 1, `0x6e`-`0x70` DUART 2 and spares, `0x72` group action, `0x73` CPU action, `0x74` TLB, `0x75` debug, `0x76`
profiling clock (DS1397 periodic interrupt, `1024 Hz`), `0x77` high-priority DUART, errors `0x78` EPC, `0x79` DANG, `0x7a` F chip, `0x7b`
IO4, `0x7c` MC3 memory, `0x7d` MC3 Ebus, `0x7e` CC, `0x7f` the maximum. The kernel sends error levels to processor 0, DUART levels to 0,
Ethernet to 1, SCSI and parallel port to any.

## What stays unknown

- The CC's decode rule for cached against uncached accesses to `0x10000000`-`0x1fffffff` (answer 3); a trace of one cached store there
  against a read through the `0xf_f000_0000` alias would settle it, as would the CC data sheet.
- Whether RAM exists at those Ebus addresses on a small machine at all: it only does when the installed total exceeds 256 MiB.
- The IP25 reason for keeping the CPU-local block at `0x18000000` while moving the small windows; the header comment about remapped
  CC registers is carried over from IP21 and the code does not remap on IP25.
- Several slot-block registers beyond the IO4's ([io4.md](io4.md)) and every CC register not named by software.
