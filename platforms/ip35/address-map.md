# IP35 physical address map: spaces, Hub register and special windows, reset window and low memory

The physical address space of the Origin 300 (board IP45) and, where the sources agree, the other Bedrock machines: the node number in the address, the processor-side spaces, the Bedrock register space and Hub special space, what the stock PROM requires of the reset window, the fixed low-memory map, the crosstalk windows and what OpenBSD does with all of it at start-up. Each statement carries its rating and source. Register contracts of the individual units are on the [Bedrock](../../devices/bedrock/README.md) pages; how a slice sees low memory is on [slice-low-memory.md](slice-low-memory.md).

### Processor-side address spaces

| Space | Attribute | Unmapped base an R10000-family guest uses | Confidence |
|---|---|---|---|
| cached memory | none (cached algorithm) | `0xa800_0000_0000_0000` | established: OpenBSD `mnode.h` line 40 with `cpu.h` line 87, which lies under the coherent-target option `GENERIC-IP27` line 28 sets, and `GENERIC-IP27` line 20 states the base outright; linux-ip35 `spaces.h` line 17; the same value as the Origin 200 |
| Hub special | 0 | `0x9000_0000_0000_0000` | established: OpenBSD `cpu.h` line 98, `mnode.h` line 46; linux-ip35 `spaces.h` line 19 |
| I/O | 1 | `0x9200_0000_0000_0000` | established: `cpu.h` line 99, `mnode.h` line 47, `ip27_machdep.c` line 161; `spaces.h` line 20 |
| memory special | 2 | `0x9400_0000_0000_0000` | established: `cpu.h` line 100, `mnode.h` line 48; `spaces.h` line 21 |
| uncached memory | 3 | `0x9600_0000_0000_0000` | established: `cpu.h` line 101, `mnode.h` line 49; `spaces.h` line 22 |

### Hub register space

The unit bases inside the 8 MB window. Every generated Linux SN1 header
gives hub-relative offsets, so a register's hub offset is unit base plus
unit-relative offset; OpenBSD keeps the bases as separate constants and
adds them at the call site.

| Unit | Base | Source | Origin 200 |
|---|---|---|---|
| processor interface 0 | `0x000000` | established: `hub.h` line 85; `sn1/hubpi.h` first register at 0 in both Linux trees | `0x000000` |
| processor interface 1 | `0x200000` | established: `hub.h` lines 110 to 114; `sn1/hubpi_next.h` line 18 in Linux SN1, line 17 in linux-ip35 | memory/directory |
| I/O interface | `0x400000` | established: `hub.h` line 189; `sn1/hubio.h` line 26 | `0x400000` |
| local block | `0x600000` | established: `hub.h` line 208; `sn1/hublb.h` line 26 | network interface |
| network interface | `0x680000` | established: `hub.h` line 215; `sn1/hubni.h` line 24 | |
| crossbar | `0x700000` | established: `hub.h` line 233; `sn1/hubxb.h` line 24 | none |
| memory/directory | `0x780000` | established: `hub.h` line 180; `sn1/hubmd.h` line 25 | `0x200000` |

No public source conflicts with this layout. A comment in the Linux SN1
XIO header describing register bits 22:21 as selecting PI, MD, IO and
NI in that order is Origin 200 text left in the SN1 tree; the same tree's
register definitions govern.

The register offsets within the processor interface are unchanged from the
Origin 200 for everything a boot touches (region present `0x18`, CPU number
`0x20`, cached-alias size `0x28`, CPU present and enable `0x40` to `0x58`,
interrupt-pending modify `0x90`, pending banks `0x98` and `0xa0`, the four
mask registers `0xa8` to `0xc0`, the real-time counter at `0x30100`). The
The [Bedrock unit pages](../../devices/bedrock/README.md) own the register contracts.

### Hub special space

| Region | Offset from the node's Hub special base | Size | Source |
|---|---|---|---|
| uncached alias of the reader's own node memory | `0x0000_0000` | 256 MB | observed: linux-ip35 `sn/addrs.h` lines 119 to 133, text inherited from the Origin 200 headers; no IP35 consumer uses it |
| local register window | `0x1000_0000` | 128 MB | established: OpenBSD `hub.h` lines 63 to 64; Linux SN1 `sn/addrs.h` lines 123 to 125 |
| boot window | `0x1800_0000` | 128 MB | observed: Linux SN1 `sn/addrs.h` lines 126 to 128; OpenBSD defines the constants (`hub.h` lines 65 to 66) and never uses them; the PROM copies itself from `0x9000000018000000` into node memory at offset `0x1a00000`, length `0x1686a8` (the Tezro verbose trace, with the same line truncated by the posters on the Origin 300 and Origin 350 traces) |
| primary software PROM read address | boot-window offset `0x0000_0000` | observed: Linux SN1 defines the LBOOT base and a two-PROM stride |
| second PROM selection | boot-window offset `0x0200_0000` | established: Linux SN1 `sn/addrs.h` defines a 32 MiB stride as two PROMs on 32 MiB boundaries |
| remote register window of node `n` | `0x3000_0000` | 128 MB | established: OpenBSD `hub.h` lines 48 to 49 with callers passing register-window offsets; Linux SN1 `sn/addrs.h` line 148; linux-ip35 `sn/addrs.h` lines 170 to 172 |
| remote boot window of node `n` | `0x3800_0000` | 128 MB | observed plus derived: Linux SN1 `sn/addrs.h` line 153; linux-ip35 `sn/addrs.h` lines 174 to 176; OpenBSD never forms this address |
| directory backdoor | `0x1c000_0000` | 1 GB aperture, one 16-byte slot per 128-byte memory line | observed: Linux `v2.5.0` `sn/addrs.h` maps one Bedrock directory word at `+0` and names `+8` as the page-counter address |

Inside the remote register window:

| Block | Offset from the register window | Source |
|---|---|---|
| unidentified 16-doubleword device | `0x0000_0000` to `0x0000_0078` | observed: the stock PROM 6.210 stores `0x2000`, then `0x100`, then (after enabling memory refresh) `0x2b` at `0x00` to `0x38` and `0x29` at `0x40` to `0x78`, through the remote form of the node it is initializing (listing `0x1fc66164` to `0x1fc66228`); no public source names anything here. Inferred, not established: DIMM mode-register commands, from the order and values. Unknown: what a load returns |
| L1 system controller UART, register `r` at `+ 8r` | `0x0000_0080` | established: OpenBSD `hub.h` lines 68 to 73 and `l1.c` lines 97 to 142 (64-bit accesses, low byte significant, through the remote form); linux-ip35 `sgi-ip35/ip35-l1.c` lines 28 to 39. None of these three sources reaches the UART through the local window; the sMDK diagnostic monitor does, at the same relative offset, when booted headless under the stock PROM (observed on the model, 2026-10; an inferred consumer requirement, not a measured decoder fact). Unknown whether real silicon answers there; a read of local offset `0x80` on a physical Origin 300 would settle it |
| per-processor LED, slice `s` (0 to 3) | `0x0000_00c0 + 8s` | established: Linux `v2.5.40` `asm-ia64/sn/leds.h` lines 17 to 19 (`LED0` is the Hub-special base plus `0x1000_00c0`, `LED_CPU_SHIFT` 3) and `arch/ia64/sn/kernel/setup.c` line 371 (one LED per slice); the stock PROM 6.210 stores progress codes at `0x9000_0000_1000_00c0 + 8s`, `s` read from the PI CPU-number register (listing `0x1fc6b54c`), and at the remote-form equivalent (`0x1fc6b594`); IRIX 6.5.30 stores heartbeat values through the remote form (observed). Inferred: the register is 8 bits wide, from the four 8-bit LED banks the memory/directory unit reads back (`sn1/hubmd.h` lines 139 to 151 and 1106 to 1132) and SN2's "junk bus LED" data field at bits 7:0. Unknown: what a load through the window returns; the only public statement is the successor's, that its LED addresses are write-only and the LEDs are read through separate registers (`sn2/shub.h` lines 26 to 28) |
| board-identification register | `0x0400_0000` | established consumer requirement: OpenBSD reads the remote form and the stock IRIX 6.5.30 IP35 PROM reads the local form; see below |

Inside the local register window, the same offsets hold the same blocks: sMDK
reaches the UART, and the stock PROM the LEDs and the board-identification
register, through the local form, and the public Itanium header defines the LED
through the local form
([L1 registers](../../devices/l1/registers.md) own the UART
evidence). The Itanium tree also places the Synergy registers at `0x0400_0000` and
`0x0500_0000` of this window (`sn1/synergy.h` lines 60 to 66); the Origin 300 has
no Synergy.

**Neither window is a view of the processor-interface registers (inferred).** No
consumer reaches a PI register through either Hub-special window form; every PI
access every cited source makes goes through the I/O-space form
(`0x9200_0000_0100_00xx`, node-named `0x9200_0000_0180_0000 + (n << 33)`, see
"Hub register space" above). The public header routes PI, MD, NI and II registers
through the I/O-space alias and the UART, LEDs and Synergy through this window
(`sn/addrs.h` lines 159 to 166 describe the I/O-space alias as the path for PI,
MD, NI and II registers; the UART and Synergy macros and the literal LED address
use this window instead), and OpenBSD's list of what the window holds names only
the UART and the Synergy registers, in a list its own comment calls very incomplete (`hub.h` lines 56 to 75). Were the window a PI
view, the LED offsets would be PI interrupt mask 1 B and the cross-call-pending
set A, set B and clear A registers, and every LED update by the PROM and by the
SGI kernels would rewrite an interrupt mask or raise and clear a cross-call; and
the PROM's first two stores at offset `0x50` of its own node's remote window
would clear the boot processor's own CPU enable (the boot processor being slice A
of interface 0). No
public source states the window's decode outright, so this is inferred, not
established. A hardware store to local offset `0xc0` followed by a crosstalk-form
read of PI interrupt mask 1 B would settle it.

For node zero, ordinary memory line address `pa` maps to MIPS uncached
directory address `0x9000_0001_c000_0000 | ((pa >> 3) & 0x3fff_fff0)`.
The low four zero bits place one 64-bit directory word on a 16-byte address
stride for each 128-byte memory line. The inverse shifts the masked
directory-word offset left by three.
The same public header says Bedrock has one directory word rather than the
low/high pair used by IP27, and names the canonical `+8` address as a page
counter. It leaves the counter fields and raw alias behaviour undefined.
Observed on the stock PROM 6.210 (run on the model, 2026-09): after memory
initialisation it writes 11,648 doublewords at `+8` modulo 16 from directory
offset `0x340008` through `0x36d7f8`, then reads the doubleword at
`0x9000_0001_c034_0008`. Whether real hardware returns the stored value, a
counter or something else is unknown; a read of that address on a physical
Origin 300 after the PROM's writes would settle it. The directory entry formats
are on the [memory/directory unit page](../../devices/bedrock_md/README.md).

**Board identification register at `0x0400_0000` (software expectation).**
OpenBSD reads this offset through the remote form and takes bits 15:12 as the
product code. The stock IRIX 6.5.30 IP35 PROM reads the same offset through the
local form, masks those bits and recognises product codes 8 and 4. The low byte
is read by the PROM as a configuration selector: selector 0 selects the table
entry for a 400 MHz processor, selector 1 the entry for a 500 MHz processor and
200 MHz Hub; both the CPU PROM and the base I/O image it embeds carry that
mapping. The value an Origin 300 returns is not measured: a read of `0x8001` (code
8, selector 1) is what a 500 MHz R14000 machine needs, and that is an
approximation of the strap value, not an observed one. Which ASIC decodes the
register on the IP45 board is unknown (public Itanium headers place a Synergy
register block at this offset and at `0x0500_0000`; the Origin 300 has no
Synergy).

C-brick (software expectation, from disassembly): OpenBSD names product code 0
as the IP35 C-brick, so a C-brick node reads 0 in bits 15:12. The stock PROM
6.210 tests the code against 8, 4 and 12 before taking its external-I/O path
(listing `0x1fc68bb8` to `0x1fc68c00`), and its configuration-table lookup at
`0x1fc1f3a0` uses the low nibble directly for code 0, where codes 2, 4 and 8 add
an offset. The C-brick's low bits are unknown; the table decode is on the
[C-brick page](../bricks/cbrick.md).

The Origin 200 differs in kind: it has a single 256 MB boot window at
`0x1000_0000`, no register window, its firmware configuration block at boot
window `+0x60`, and its bring-up UART inside the memory/directory unit.
OpenBSD reads the configuration block only on the IP27 branch and identifies an
IP35 machine from the board-identification read instead. The Itanium port does
read an IP35 configuration block at boot window `+0x60` for the PROM version
(`sn1/ip27config.h` lines 23 to 28; `io/hubspc.c` lines 149 to 150), so the
block exists on IP35; whether a MIPS guest depends on it is open and nothing
public says it does.

The processor reset vector is `0x1fc0_0000` through the uncached compatibility
segment (OpenBSD `mips_cpu.h` line 202). No public IP35 source explains how that
request reaches physical flash (unknown; a Bedrock processor-interface or
memory-directory specification would settle it). The stock PROM's copy source,
local boot window offset 0, covers the same flash bytes (see the reset window
below).


### The reset window

What the stock PROM 6.210 requires of physical address `0x1fc0_0000`, and what
stays unknown. The facts come from a static read of `ip35prom.img` (payload
SHA-256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`);
nothing was run for this section. Instruction addresses are image addresses. The processor
manual is the NEC VR10000/VR12000 User's Manual `U10278EJ4V0UM` revision 4;
the boot order comes from the Origin 200/2000 PROM Technical Reference
`108-0170-001`, which describes the earlier IP27 build of the same lineage.
The cache-staging result below also uses the MIPS R10000 User's Manual v2.0
(October 10, 1996), which the cited research page reads; this section's own
processor citations are NEC-only.

| Statement | Mark | Basis |
|---|---|---|
| Main routine order: memory initialisation (call at `0x1fc6a8a0`), the console line "Copying PROM code to memory", the copy of `0x1686a8` bytes from `0x9000000018000000` to `0x9600000001a00000` (call at `0x1fc6a990`), then the jump into RAM (call at `0x1fc6a9e4`, progress code `0x3c`) | established | listing; the destination is `0x96…`, attribute 3 |
| Before memory is enabled the PROM fetches from KSEG1, from a mapped attribute-0 window (virtual `0xc00000001fc00000`, TLB entry 62, physical `0x1fc00000`) and from cached `0x98…` aliases of lines it staged with CACHE index operations. Its main text leaves the window only at the jump into RAM, after the copy | established | listing; entry 62 is EntryLo `0x7f0012` and `0x7f4012` |
| Every TLB-writing helper builds the KSEG1 alias of its own body (`0xc00000001fc0xxxx` OR `0xffffffffa0000000`), jumps there, then runs `tlbwi`. The post-enable fetch sites are `0x1fc05b58`, `0x1fc05d0c`, `0x1fc05d88` and `0x1fc05e04`; `0x5d0c`, `0x5d88` and `0x5e04` run after the copy | established | listing; callers of the entry 61 helper `0x1fc05ce0`: `0x1fc05190`, `0x1fc611a4`, `0x1fc6a9e4`; entry 60 (`0x1fc05d5c`): `0x1fc607f4`; entry 59 (`0x1fc05dd8`): `0x1fc052b4`, `0x1fc613ec`. That `0x5d88` and `0x5e04` run after the copy rests on the progress-code order, not on a traced call graph |
| The bank holding `0x01a00000` is at least 512 MB, so it also covers `0x1fc05xxx` | inferred | the only support is the PROM's refusal of 256 MB banks (string at `0x1fc86aa8`, reached through a data pointer plus `0x7b00`; the global-pointer slot of the checking routine was not resolved). That says nothing about banks of 128 MB or smaller. Hinv archives are not cited |
| KSEG1 fetches of `0x1fc05xxx` reach flash with RAM enabled over `0x1fc0_0000` | established in effect, conditional on the bank row above | the PROM runs on real boards and these fetches are in its path; if the bank were smaller than `0x1fc05xxx` the fetches would reach flash with no overlap at all |
| The route keys on the uncached attribute 3 the processor drives, not on the KSEG1 address range | inferred, the likelier rule | unmapped accesses take the attribute from VA[58:57] (NEC manual section 6.23, PDF p.169); compatibility segments need VA[63:62]=3 and VA[61:31] all ones (p.296), so KSEG1 carries attribute 3; the cold-reset vector is unmapped and uncached (p.306). The manual never prints the attribute of a reset fetch; this is derived. No read of `0x1fc0xxxx` through an explicit `0x96…` address was found once RAM is on, so the PROM cannot tell the two rules apart. Method: 15 `lui` sites with immediate `0x9600` by byte match; an independent count agrees once its one `0x9800` site (`0x1fc04d78`) is excluded. A reviewer spot-checked nine, all RAM-range addresses; not every site was traced |
| A cached block read carries no attribute | established | the processor block read request drives command, cause, former state, way, target indication and a 40-bit physical address (NEC manual PDF p.129); the attribute accompanies only single, double and partial-word uncached requests and gathered block writes (p.169) |
| Nothing ends the routing | established that the PROM contains no end condition; the hardware rule is unknown | no write in the reset path or the memory transition looks like a window disable, and the TLB helpers stay callable for the whole run. Several registers it writes have unknown meaning (`0x1608008`, `0x1608010`, `0x1000420`, `0x1790000` and nearby words of the local block); one could hold such a control |
| The cached `0x98…` fetches, for example the trampoline at `0x98000000_1fc04f10`, hit lines the PROM staged, and every word returned equals the flash word at the same offset, at all eight call sites of the staging routine | inferred (simulation) | flash holds the same `jr $10` word the staging routine at `0x1fc04980` stores into the secondary cache (`0x1fc04af4`), so a flash-served and a cache-served fetch return identical instructions. The simulation below confirms it |

Hub-special views of the PROM, all attribute 0 (established): the copy source at
local boot-window offset 0 (`0x9000000018000000`; a node that is not the boot
node reads `0x9000000038000000` plus the node number shifted left 33), and the
firmware's mapped window at physical `0x1fc00000`, attribute 0, through which it
returns. Hub special and memory space are different spaces, so RAM never meets
these reads.

Open question: why Hub-special `+0x1fc00000` and local boot `+0` both read flash
offset 0. The PROM compares the RAM copy with its source and checksums it, so
both must show the same bytes. No retained source states the decode that makes
them agree.

Cache-staging simulation ([the question page](../../questions/ip35-prom-cache-staging.md)): an interpreter of the PROM's own instructions and the
[R10000 cache index operations](../../devices/r10000_cache/README.md) shows that at the six
sites that stage a range every cached fetch is a primary-cache hit on a staged
line, except `0x98000000_1fc04f10`, which misses the primary cache, hits the
staged secondary line and is refilled from it; at the other two sites the
routine refuses to stage a range. No fetch reaches the system interface, and
every word equals flash. Conditions, all inferred: the PROM's word order for
secondary-cache doublewords (the manual-literal order fails) and the primary
refill victim. Not simulated: predecode bits, parity and ECC, and branches that
leave a staged range.
| Unknown | Settling evidence | Discriminating test |
|---|---|---|
| Attribute 3 or address range | a Bedrock decode specification, or a measurement | with bank 0 enabled, write a marker through `0x96000000_1fc00040`, then read it through `0x96…` (attribute 3), `0xbfc00040` (KSEG1, attribute 3), `0x94000000_1fc00040` (attribute 2) and a cached `0xa8…` address. Flash from the first two and the marker from the others means attribute routing. Flash from all means address-range routing. Physical test: needs the usual proposal first |
| Whether the simulation's inferred word order and refill victim are right, and whether predecode, ECC and out-of-range branches change the result | the word-order test on the R10000 cache page, or a measurement | extend the simulation to those behaviours; a fetch that misses retires the byte-equivalence argument |
| What ends the routing | a Bedrock programming reference, or a measurement | run the marker test before and after the jump into RAM and compare |
| The decode behind Hub-special `+0x1fc00000` and local boot `+0` agreeing | a Bedrock processor-interface or memory-directory specification | no software test distinguishes them; a measurement would compare reads of both |

### The node number in the physical address

The OpenBSD header's comment that a node owns 4 GB in M mode (`mnode.h` line
53) is the Origin 200 value; its code uses the IP35 shift.

One first-party observation sits beside the consumers: the vendor's Origin 300
field-diagnostics manual prints a sample configuration record for an Origin 3000
pair in which node 1's cached memory base is `0xa800000200000000`, 2^33 bytes above
node 0's (108-0264-004 printed page A-2). That is the vendor's own tool running on
IP35 hardware, independent of every header and kernel cited above, and it agrees
with the seven-bit field at bit 33. A real two-chassis Origin 300 shows the
layout in use: OpenBSD's trap on the second node reads its KLCONFIG at
`0x9600000200032728`, node 1 at bit 33 (an openbsd-sgi list capture).

**How a guest learns the mode, and the conflict.** OpenBSD reads the network
port status register at hub offset `0x680000` and takes bit 18 as "more
nodes than fit in M mode" (`sginode.c` lines 100 to 103, `hub.h` lines 217 to
218), the Origin 200 rule carried over. The Bedrock register file defines
only bits 2:0 of that register (Linux SN1 `sn1/hubni.h` lines 1015 to 1033),
and the Itanium port reads the system-size field of the local block's
revision register instead, bits 47:46, where 2 means N mode
(`sn1/hublb_next.h` lines 19 to 32; `io/sn1/ip37.c` lines 34 to 38). **Observed:** bit 18 reads clear on real Origin 300s, one chassis and two cabled
together, since OpenBSD prints "Machine is in M mode." on both (an openbsd-sgi list capture of 2014), so zero there
is the hardware's answer for every Origin 300 configuration seen. What an N-mode
Bedrock returns in that bit, and which register the PROM itself consults for the
system size, stay unobserved; OpenBSD's IOC3 driver notes that IP35 systems
always run in M mode (`ioc.c` lines 114 to 118). The revision register's region-
size field the Itanium port reads is unobserved on a MIPS board (unknown; a
read of that register on a physical Origin 300 would settle it).

### Node memory

The firmware's low-memory map for IP35, as the Linux SN1 tree draws it
(`sn/kldir.h` lines 164 to 283 for the diagram, 310 to 361 for the constants),
differs from the Origin 200's and is what
a synthesized firmware would have to reproduce. Offsets are within node
memory. Only the entries a guest reads by fixed offset matter;
the rest are reached through the low-memory directory.

| Offset | Contents | Fixed-offset readers |
|---|---|---|
| `0x0000` | processor 0 exception handlers; cache-error frame at `+0x400`; early cache-exception stack at `+0x800` | firmware |
| `0x1000` | ARCS system parameter block, 1 KB | every ARCS guest |
| `0x2000` | low-memory directory (kldir), 1 KB, 16 entries of 64 bytes | OpenBSD `mnode.h` line 90; both Linux trees |
| `0x2400` | launch area, one entry per processor, four entries of `0x100` | firmware; OpenBSD launches through the PROM entry instead |
| `0x2800` and `0x2c00` | ARCS transfer and private vectors, master node only | ARCS guests |
| `0x3000` | NMI handler page, four entries of `0x40` | firmware |
| `0x8000`, `0x10000`, `0x18000` | processors 1, 2 and 3: handlers, cache-error frame, early stack, same layout as processor 0 | firmware |
| `0x9000` | NMI register save area, `0x400` per processor | OpenBSD `ip27.h` lines 29 to 31 hard-codes it |
| `0xa000` | NMI exception-frame area, `0x400` per processor | OpenBSD `ip27.h` line 31 |
| `0xb000` | global data area, 1 KB | via kldir slot 3 |
| `0x11c00` | per-partition data area, 8 KB | firmware |
| `0x20000` | processor-interface error spools, 64 KB | via kldir slot 6 |
| `0x30000` | configuration graph (KLCONFIG), 64 KB | via kldir slot 1; the PROM itself prints `init_klcfg: nasid 0 start 9600000000030000 size 10000` on real Origin 300, Origin 350 and Tezro machines |
| `0x40000` | first free memory; non-debug kernel load address | the map's constant (`sn/kldir.h` line 336); linux-ip35 loads at `0xa800_0000_0004_0000` (`Platform` line 11). OpenBSD links at the same address (`GENERIC-IP27` line 19), but that is one kernel for both boards and shows only that it sits above both maps |
| `0x4c000` | symmon stacks, four of `0x8000` | debug only |
| `0x310000` | debug kernel | debug only |

The Origin 200's corresponding fixed offsets (NMI save area `0x11400` with
`0x200` per processor, GDA `0x11000`, KLCONFIG `0x4000`, free memory and
non-debug kernel `0x19000` in the out-of-tree port's own Origin 200 diagram,
`kldir.h` lines 64 to 65 and 175) do not apply; `0x1c000` is where mainline
Linux loads its IP27 kernel (`arch/mips/sgi-ip27/Platform` line 14), not the
map's value. The out-of-tree MIPS port still carries those Origin 200
constants in its kldir header; its IP35 code never uses them.

The kldir slot numbers are unchanged from the Origin 200: 0 launch,
1 KLCONFIG, 2 NMI, 3 GDA, 4 free memory, 5 symmon stack, 6 PI error,
7 kernel variables, 8 kernel cross-partition, 9 partition id (OpenBSD
`mnode.h` lines 91 to 100; both Linux trees). The kldir entry layout and
magic are also unchanged. OpenBSD reads the directory uncached; the Itanium
port reads it through the cached alias.
### I/O space windows

OpenBSD's window allocator (`ip27_machdep.c` lines 500 to 585) scans entries
0 to 5 through the remote register form, treats a zero widget field as free,
reuses an entry whose widget and offset cover the request, otherwise writes
the first free entry and reads it back, and never releases an entry.

### Composing an XBridge device address

**The widget numbers are observed on real Origin 300s.** The XBridge
specification (rev 0.5, printed pages 17 and 44 to 46) gives the chip two modes
chosen by a mode pin: in XBridge mode it is a Crossbow whose two PCI bridges sit
on internal ports `0xe` and `0xf` behind six external XIO ports 8 to
`0xd`; in Super Bridge mode the crossbar is disabled and each bridge is an
external widget. Three owners' inventories of real Origin 300s report widget 0
as `ASIC XBOW Rev 2` with `ASIC BRIDGE Rev 2` at widgets 14 and 15, the IO-8's
SCSI, IOC3 and USB at PCI 1, 4 and 5 behind widget 15 and the option slots
behind 14, and a verbose PROM trace from one prints `HUB at 0x0 attached as
widget 0xa`, `xbow_base= 0x9200000000000000` and `Check_master: link 10 is
master` (Origin 300 captures posted to public lists). So the
crossbar is at widget 0, the bridges at `0xe` and `0xf`, and the Bedrock enters
at port `0xa`; all three are observed. What the PROM
prints as the crossbar's base is this map's I/O space base for node 0.

The Origin 200 rule that a Bridge identity at widget 0 means a restricted
topology probed at widget 8 alone is a rule OpenBSD applies from the
identity it reads, not from the board type (`xbow.c` lines 290 to 320); on
a crossbar identity it walks the configuration graph for a crossbar record
and a brick or base-I/O board to choose a probe order.

### Behavioral contract

What OpenBSD does with this map at setup, in order (`ip27_machdep.c` lines
148 to 360 and `sginode.c` lines 83 to 136):

1. reads its slice from processor interface register `0x20` through the
   local form;
2. reads the board-identification field of node 0, not of the master node, through the
   remote Hub special form and takes bits 15:12 as the product code;
3. reads the network port status through the local form and takes bit 18
   as the mode; sets the node shift to 33 (M) or 32 (N); then reads
   region-present and cached-alias size through the local form
   (`sginode.c` lines 105 and 107), values it only prints;
4. reads the configuration graph header through the kldir at `0x2000`,
   the GDA through kldir slot 3 (magic `0x58464552`, version at least 2,
   master node number, node table), and walks every node's board list for
   processors and memory banks;
5. pre-launches every other processor of its own node through the PROM
   entry;
6. takes the console UART address from the configuration graph header and
   uses its low twelve bits to tell an IOC3 (below `0x380`) from an IOC4;
7. writes zero to all four interrupt masks of both processor interfaces
   and reads both pending banks;
8. installs its NMI callback through kldir slot 2;
9. writes all-ones to region-present and zero to cached-alias size on both
   processor interfaces;
10. computes the interrupt-send address;
11. attaches the crossbar at widget 0 and probes widgets in the order the
    configuration graph implies.

Every one of those reads and writes must land on a register that answers,
or the boot stops before the first console line.

### DMA

OpenBSD constrains DMA-reachable memory to the low 31 bits of a node
(`ip27_machdep.c` lines 216 to 222), that is the bridge's direct-mapped
window, and never uses the XBridge's translation table. The out-of-tree
MIPS port's 64-bit direct-mapped attribute bits belong to the XBridge
([bridge](../../devices/bridge/README.md)) pages. How the XIO address a bridge emits carries the node number
on IP35 (bit 39 by the interrupt-address rule) is stated only for
interrupts; for DMA it is open and out of scope on one node.

### Behavioral notes

**Node and space field positions in the Itanium tree (software expectation).**
Its space nibble is at bits 43:40 with a seven-bit node at bit 33 (`sn1/addrs.h`
lines 44 to 50 and 85 to 90), and its only eleven-bit node field sits at bit 38
in its SN2 branch (`sn/sn_cpuid.h` line 120). The public MIPS consumers contradict a four-bit space field at bits 47:44 with
an eleven-bit node at 43:33 on all four points: they select the space by the
XKPHYS base in the processor-side table above and use a node shift of 33 in M
mode, 32 in N mode (OpenBSD `ip27_machdep.c`).

**Two Linux trees carry undefined symbols for this map.** The out-of-tree
MIPS port references a local register base and size it never defines and
names the Origin 200's launch entry in a header it never compiles for
IP35; both Linux trees name a Hub-special UART base that is defined
nowhere. Those paths were never built for IP35, and the constants are
absent rather than evidence.

**The Itanium port's interrupt-address macro mislabels one term** (it calls
a `1 << 23` term the small-window field while the same file puts the small
window at bits 27:24), but the terms sum to the widget-1 remote address, so
there is no behavioral conflict.

