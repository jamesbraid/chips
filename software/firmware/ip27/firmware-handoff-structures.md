# IP27 firmware hand-off structures: low-memory map, parameter block, call vectors, hardware directory, global data area, launch blocks and memory descriptors

What the Origin 200 (IP27 software platform) firmware leaves in each node's memory for the operating system, and the routines the operating system calls afterwards: where each structure sits, its field layout, who writes it and who reads it. Related: [PROM environment](prom-environment.md), [boot flash](boot-flash.md), [node configuration](../../../platforms/ip27/node-configuration.md), [KLCONFIG memory banks](../../../platforms/ip27/klconfig-memory-banks.md), [boot-status word and cache as RAM](prom-boot-status-and-cache-as-ram.md).

## Role

On a real Origin 200 the firmware runs in two stages: a processor-board flash that sizes memory and lays down the machine description, then an I/O-board flash that installs the callable firmware interface. Only two things it does cross the boundary into the operating system: **the bytes it leaves at fixed addresses in the node's memory**, and **the routines the operating system calls afterwards**. Everything else the real firmware does is internal to itself.

This page covers the low-memory structures, the two call vectors, the small readable region at the boot-flash address that the machine-identification path needs, and the traps that make a guest fail silently rather than loudly. Ratings: layouts and values read from shipped firmware images and from the IRIX 6.5.7 headers are established for those sources. What a guest dereferences is a software expectation, from the OpenBSD sgi branch (commit `2df91d80c1`, the head matching the 7.9 `GENERIC-IP27` kernel) and mainline Linux. Where this page says a guest "reads" or "checks" a field it means that source. The configuration graph has its own page.

Everything is per node and every offset is measured from the start of that node's memory. A single-node Origin 200 has one node, node identifier 0, whose memory starts at physical address 0. Guests reach the same bytes by two paths: the compatibility-space window (the guest reads the firmware parameter block that way, because the flat 64-bit physical window is carved into sub-spaces on this machine and the compatibility window is not), and the per-node uncached window (the guest reads the hardware directory, the configuration graph and the global data area that way).

## Low-memory map

Offsets from the start of the node's memory. "Processor-board firmware" and
"I/O-board firmware" name the two real firmware stages; the split
explains why the global data area is the only structure that exists once per machine
rather than once per node.

| Offset | Size | Contents | Written by | Read by |
|---|---|---|---|---|
| `0x0000` | `0x400` | exception handlers | processor-board firmware | the guest, until it installs its own |
| `0x0400` | `0x400` | cache-error exception frame | processor-board firmware | cache-error path only |
| `0x0800` | `0x800` | early cache-error stack, also the firmware's own register save area | processor-board firmware | cache-error and non-maskable-interrupt paths |
| `0x1000` | `0x400` | **firmware parameter block** | I/O-board firmware | every guest that uses the firmware call interface; this is where it starts |
| `0x2000` | `0x400` | **hardware-directory block** (sixteen 64-byte entries) | processor-board firmware, except the global-data-area entry | every guest; also the machine-identification fallback |
| `0x2400` | `0x400` | **launch blocks**, two of them at a `0x200` stride | processor-board firmware | the guest's second-processor startup path |
| `0x2800` | `0x400` | **firmware call vector** (master node only) | I/O-board firmware | every guest that calls firmware routines |
| `0x2c00` | `0x400` | **SGI-private call vector** (master node only) | I/O-board firmware | IRIX and the SGI standalone shell; not the open-source guests |
| `0x3000` | `0x1000` | non-maskable-interrupt handler and its two per-processor blocks (`0x40` each at a `0x40` stride) | processor-board firmware | the non-maskable-interrupt path |
| `0x4000` | `0xc000` | **configuration graph** (48 KB) | processor-board firmware | every guest, for processors, memory and the console |
| `0x10000` | `0x400` | exception handlers, uncached-alias copy | processor-board firmware | the guest |
| `0x10400` | `0xc00` | cache-error frame and early stack, uncached-alias copies | processor-board firmware | cache-error path |
| `0x11000` | `0x400` | **global data area** | I/O-board firmware | every guest, for the master node and the node table |
| `0x11400` | `0x400` | kernel non-maskable-interrupt register save area, `0x200` per processor | the guest | the firmware, on a non-maskable interrupt |
| `0x11800` | `0x400` | kernel non-maskable-interrupt exception-frame save area, `0x200` per processor | the guest | the firmware |
| `0x12000` | `0x4000` | processor-interface error spools | processor-board firmware | the guest's error handling |
| `0x16000` | `0x2000` | per-node global data page | the guest | the guest |
| `0x19000` | — | **first free memory** | — | the guest allocates from here up |
| `0x25000` | `0xe000` | debugger stacks, two at a `0x7000` stride | processor-board firmware | the kernel debugger only |

A guest reads the parameter block, the directory, the launch blocks, both call
vectors, the configuration graph and the global data area. The exception-handler,
cache-error and non-maskable-interrupt areas are not read before the guest installs its
own handlers. The guest installs its own non-maskable-interrupt handler into that block
during setup, so it must be ordinary writable memory. The error-spool and debugger-stack
areas hold no content the guest needs; the directory points at them and the memory
descriptors declare them reserved.

## The boot-flash region and its reset-vector entries

The guest reaches into the boot flash directly in two ways. **The flash appears in two
windows**, and guests use one each: compatibility space at `0x1fc00000`, which is how
the entry stubs are called, and the hub's special-address space at node-local
`0x10000000`, which is how the configuration block is read. Same bytes, two addresses.

**Callable entry stubs.** The guest calls fixed addresses in that region as function
pointers. **Real firmware has twelve**, spaced eight bytes apart, which is exactly one
jump-and-delay-slot pair each — counted in both shipped revisions of the real image. Ten
of the twelve are named by the IRIX headers. **This list is single-sourced from IRIX, not
dual-sourced**: none of the public Linux headers cited here carries all ten
names, so what corroborates the count of twelve is the independent measurement just
stated — both shipped firmware images decoding to the same twelve slots — rather than a
second header agreeing on the names.

| Address | Entry |
|---|---|
| `0x1fc00000` | firmware entry (the reset vector proper) |
| `0x1fc00008` | restart |
| `0x1fc00010` | slave-processor idle loop |
| `0x1fc00018` | enter the diagnostic monitor |
| `0x1fc00020` | enter the diagnostic monitor over the I/O-board serial port |
| `0x1fc00028` | flash the front-panel indicators |
| `0x1fc00030` | re-enter the diagnostic monitor |
| `0x1fc00038` | **launch a slave processor** |
| `0x1fc00040` | wait for a slave processor |
| `0x1fc00048` | poll a slave processor |
| `0x1fc00050` | unnamed in any header, present in both real revisions |
| `0x1fc00058` | unnamed, and **a call rather than a jump** — it returns to its caller |

The table cannot be longer than twelve: the configuration block starts at `0x60`, and in
the real image the word after the last slot is that block's first field, with nothing
between them. The last one is different in kind from the rest: the other
eleven are jumps that never come back, and this one is a subroutine call that returns. What it does is not known; that it returns is.

The launch entry at `0x1fc00038` is the one that matters. OpenBSD calls it through the
uncached compatibility window, with six arguments — node, processor, function, parameter,
stack pointer, global pointer — to start a secondary processor, and does so before it
tears down the firmware's page mappings. It is the *only* fixed address OpenBSD calls,
and only in its multiprocessor kernel: the uniprocessor kernel never touches any of them. Linux calls five — launch, wait, poll, the idle loop and
the indicator flash.

**The configuration block at offset `0x60` in the flash region.** This is the mechanism by
which the firmware tells the guest which machine it is on, and it is read out of the flash
region, not out of memory — and read through the *hub special-address* view of it, not the
compatibility view, so the block sits at node-local `0x10000060` for the reader even
though the same bytes are at `0x1fc00060` in compatibility space. **Eighty bytes on flash —
seventy-six bytes of declared fields, padded to an eight-byte boundary** — big-endian, with
a signature eight bytes in. The last declared field is four bytes wide at offset `0x48`, so
the four bytes past `0x4c` hold nothing a guest reads; the structure declaring these fields
has 64-bit members and is therefore eight-byte aligned. **The block is eighty bytes and a guest reads
seventy-six.**

| Offset from the block | Width | Field | Value on the Origin 200 |
|---|---|---|---|
| `0x00` | 4 | processor timing constant | `0xb` |
| `0x04` | 4 | processor reset mode word | `0x1211a785` (a 180 MHz processor with a 1 MB secondary cache) |
| `0x08` | 8 | **signature** | `0x69703237636f6e66`, the eight characters `ip27conf` |
| `0x10` | 8 | processor clock, in hertz | `180000000` |
| `0x18` | 8 | hub clock, in hertz | `90000000` |
| `0x20` | 8 | real-time counter clock, in hertz | `1250000` (an 800 ns tick) |
| `0x28` | 4 | error-correction enable | `1` |
| `0x2c` | 4 | flash read timing — the cycle-speed control for the memory unit's flash field | `15` for Origin 200, `8` for Origin 2000 and Onyx2 |
| `0x30` | 4 | **machine type** | `1` = Origin 200. `0` = Origin 2000 and Onyx2 |
| `0x34` | 4 | checksum adjustment | `0` |
| `0x38` | 4 | flash-programming count | `0` |
| `0x3c` | 4 | flash write timing — the write-speed control for the memory unit's flash field | `4` for Origin 200, `1` for Origin 2000 and Onyx2 |
| `0x40` | 4 | firmware version | the shipped Origin firmware says `6` |
| `0x44` | 4 | firmware revision | the shipped Origin firmware says `11` |
| `0x48` | 4 | configuration-specific flags | `0` |

**Where the three product values come from.** Origin 200 uses machine type 1 and flash timings 15 and 4. Origin 2000 and Onyx2 use 0, 8 and 1, the values measured in both stock PROM releases. Established for those two stock images, and inferred as the product values for every Origin 2000 and Onyx2 population, because no flash block of another population was measured.

**The two flash timing entries are not free-standing numbers: they are the values for two
named fields of the memory unit's configuration register, and SGI's own structure names them
after those fields.** So this block is where firmware learns what to program, and the
register is where it programs it — which makes the pair checkable against each other rather
than two unrelated constants.

**Checked against that register, they show what firmware actually changes.** That register's
hardware defaults are **15** for the cycle field and **7** for the write field. This block's
values for the Origin 200 are **15** and **4**. So the cycle setting a real firmware writes is
**already the power-on default and its write changes nothing**, while the write-timing setting
is a genuine reprogramming from 7 down to 4.

**So the register's pre-firmware state is not zero**: a read before firmware runs returns the hardware defaults, not a cleared register. These two numbers have a destination, and one of them is a no-op on this machine, the kind of coincidence that makes a missing write invisible, like the widget-zero redirect below.

| Offset from the block | Width | Field | Value on the Origin 200 |
|---|---|---|---|
| `0x4c` | 4 | tail padding to the eight-byte boundary | `0` |

The machine-type field is the whole point. OpenBSD checks the signature and prints
"Origin 200" for `1`, "Origin 2000" for `0`, and "Unknown IP27 type" with the raw value
for anything else — including when the signature does not match, in which case it
substitutes the value `2`. The signature and the machine type are the only two fields it
reads; the rest are declared and unused. Linux reads none of the block and does not even define its address.
The clock values are measured from a shipped Origin firmware image and the real-time
counter rate is confirmed independently by OpenBSD's own timer code declaring 1,250,000
hertz, so they are not guesses.

The machine type has consequences well past the banner line. It is one of the three
conditions — with the I/O bridge being at widget 8 and the I/O controller being the third
device on that bus — that decide which functions of the on-board I/O controller OpenBSD
claims. Get it wrong and the machine prints a plausible banner and then comes up with no
serial port, no clock and no ethernet.

It also decides how the IP27 PROM loads the base-I/O (IO6) PROM. On machine type `0`
(Origin 2000) the PROM reads the IO6 image from the base-I/O board's external flash
(the console record's widget plus `0xc00000`) and falls back to a copy embedded in the
IP27 image only on a bus error; on machine type `1` (Origin 200) it loads the embedded
copy directly and never touches that flash, unless the `XboxNasid` environment variable
selects a GIGAchannel XBOX (external) or DIP switch 15 forces the embedded copy. The
embedded copy is a reduced build with no graphics-console installer, so a plain Origin
200 has no PROM-time graphics console; that is correct hardware behavior.

## The firmware parameter block

**The block at offset `0x1000` advertises ninety-six bytes (`0x60`), not the size of IRIX's own structure.** The structure IRIX declares continues past the adapter count with adapter-vector fields this page does not cover. No guest booted reads past `0x60`. The guest finds everything else it needs from here.

| Offset | Width | Field | Value |
|---|---|---|---|
| `0x00` | 8 | **signature** | `0x53435241` |
| `0x08` | 8 | length of this block | `0x60` |
| `0x10` | 2 | version | `64` |
| `0x12` | 2 | revision | `0` |
| `0x14` | 4 | padding | `0` |
| `0x18` | 8 | restart block | `0` |
| `0x20` | 8 | debug block | `0` |
| `0x28` | 8 | general exception vector | address of the firmware's handler, or `0` |
| `0x30` | 8 | user-address-translation-miss vector | address of the firmware's handler, or `0` |
| `0x38` | 8 | length of the firmware call vector | `0x118` |
| `0x40` | 8 | **address of the firmware call vector** | node-local `0x2800`, as an address the guest can dereference |
| `0x48` | 8 | length of the private call vector | `0x88` |
| `0x50` | 8 | **address of the private call vector** | node-local `0x2c00`, as a dereferenceable address |
| `0x58` | 8 | adapter count | `0` |

Two things about the signature are easy to get wrong and both are fatal.

First, the value is the numeric constant `0x53435241`, not the four characters `ARCS`
laid out in memory order. Read as big-endian text those bytes spell `SCRA`. OpenBSD
accepts either that constant or its byte-reversed twin, and calls the reversed one
"wrong, but required", so writing the constant is what matches real SGI firmware.

Second, it must be written as a full 64-bit field, so the first four bytes of the block
are zero and the constant sits in the second four. A guest checks the 32-bit form of the
block *first* — it reads the first four bytes and compares them against the same
constant — and only if that fails does it try the 64-bit form. A constant in
the first four bytes makes OpenBSD conclude the firmware is 32-bit, then read every
pointer at half its real offset and take garbage for the call vector.

Of everything in this block, only the signature and the call-vector address are actually needed by OpenBSD on the 64-bit path: it reads no other field, not the length, the version or revision, the vector lengths or the adapter count. The SGI standalone shell and IRIX are a different matter.

## The firmware call vector

Thirty-five entries of eight bytes each at offset `0x2800`, so entry *n* counting from
zero sits at byte offset `8n`. Every entry is a pointer into the trap page whose accesses
land in the firmware's dispatch code. The full list, in order, with its offset:

| Offset | Entry | Offset | Entry |
|---|---|---|---|
| `0x00` | load an image | `0x98` | reserved |
| `0x08` | invoke a loaded image | `0xa0` | get the time of day |
| `0x10` | load and invoke an image | `0xa8` | get the relative time |
| `0x18` | **halt** | `0xb0` | read a directory entry |
| `0x20` | **power down** | `0xb8` | open |
| `0x28` | **restart** | `0xc0` | close |
| `0x30` | **reboot** | `0xc8` | read |
| `0x38` | enter interactive mode | `0xd0` | get read status |
| `0x40` | reserved | `0xd8` | **write** |
| `0x48` | get the peer component | `0xe0` | seek |
| `0x50` | **get the child component** | `0xe8` | mount |
| `0x58` | get the parent component | `0xf0` | **get an environment variable** |
| `0x60` | get configuration data | `0xf8` | set an environment variable |
| `0x68` | add a component | `0x100` | get file information |
| `0x70` | delete a component | `0x108` | set file information |
| `0x78` | get a component by path | `0x110` | flush all caches |
| `0x80` | save the configuration | | |
| `0x88` | **get the system identifier** | | |
| `0x90` | **get a memory descriptor** | | |

The subset a boot to the console banner uses is in bold. Counted exactly it is **five routines the guest genuinely calls and five pointers it merely reads out and keeps**. The five that are read rather than called still have to be real addresses, because the guest will jump to one of them the moment anything goes wrong.

- **Write**, on handle 1, to the console. This carries *all*
  early output: the firmware-identification line, the machine-identification line, the
  "Machine is in M mode" line and the memory summary all go through it before the guest
  looks at a serial port.
- **Get an environment variable**, for the console-output, graphics, keyboard,
  ethernet-address, console-baud-rate, load-options and load-partition variables.
- **Get a memory descriptor**, walking a list; the ordering rules are below.
- **Get the child component**, which must return null. See the note on machine
  identification.
- **Get the system identifier**, which must return a pointer to sixteen bytes: eight
  characters of vendor followed by eight of product. It is called unconditionally and
  dereferenced on the failure path, so it may not return null even though nothing on the
  success path reads it.
- **Halt**, **power down**, **restart** and **reboot**, which the guest does not call
  through the vector — it reads them out as raw pointers from offsets `0x18`, `0x20`,
  `0x28` and `0x30` and keeps them for later. They must be real, callable addresses. The
  entry at `0x38` is read the same way, so make it callable too.

One mechanical detail of the call interface: the guest enters a firmware routine
with a **jump, not a call**. Its trampoline loads the entry out of the table and jumps to
it, so the routine runs on the guest's own stack, with the guest's own return address
still in place, and returns by jumping to that register. Arguments arrive in the usual
argument registers under the 64-bit calling convention. A routine that assumes it owns
the return address, or that it can use a stack of its own, corrupts the caller.

## The SGI-private call vector

Seventeen entries of eight bytes each at offset `0x2c00`, total length `0x88`. IRIX and
the SGI standalone shell need it; the open-source guests never look at it. The parameter block points at it, and one entry is a
trap that fails invisibly.

| Offset | Entry |
|---|---|
| `0x00` | device control |
| `0x08` | read the non-volatile-memory variable table |
| `0x10` | load at an absolute address |
| `0x18` | invoke at an absolute address |
| `0x20` | load and invoke at an absolute address |
| `0x28` | register a filesystem driver |
| `0x30` | unregister a filesystem driver |
| `0x38` | install a signal handler |
| `0x40` | get the hardware-test state |
| `0x48` | **firmware capability level** |
| `0x50` | processor identifier |
| `0x58` | bus information |
| `0x60` | processor frequency |
| `0x68` | find the inventory |
| `0x70` | produce the hardware inventory listing |
| `0x78` | number of processors |
| `0x80` | node processor identifier |

The last four exist only on this machine family; the first thirteen are common to all
SGI ARC-style firmware. The hardware-inventory entry is how the standalone shell's
inventory command works — it reads the configuration graph and prints it.

The capability entry is a version ladder, not a decoration: level 1 means the firmware
can run graphical standalone programs, level 2 means it can load a plain executable, and
level 3 means it can load a **relocatable** object. Standalone programs linked against
SGI's loader library only hand loading to the firmware when this query returns 3 or more,
and otherwise silently take their own, different path. The SGI standalone shell shipped
on the install media is a relocatable object with no program headers and no entry point,
so a firmware that answers less than 3, or that answers 3 without implementing a
relocating loader, cannot load it — and the failure looks like a loader wandering off,
not like a missing call. The firmware has to answer 3 and implement a relocating loader for that shell to load.

## The hardware-directory block

Sixteen entries of 64 bytes each at offset `0x2000`. It exists so that the other
structures can move without breaking firmware and kernels that predate the move, and its
index assignments are permanent.

Each entry:

| Offset | Width | Field |
|---|---|---|
| `0x00` | 8 | signature |
| `0x08` | 8 | offset from the start of node memory |
| `0x10` | 8 | absolute pointer, used instead of the offset by some entries |
| `0x18` | 8 | size in bytes |
| `0x20` | 8 | repeat count, 1 if not an array |
| `0x28` | 8 | stride, 0 if not an array |
| `0x30` | 16 | reserved; the partition entry stores partition data here |

The signature is `0x434d5f53505f5357` in every valid entry.

| Index | Entry | Offset | Size | Count | Stride |
|---|---|---|---|---|---|
| 0 | launch blocks | `0x2400` | `0x400` | 2 | `0x200` |
| 1 | **configuration graph** | `0x4000` | `0xc000` | 1 | 0 |
| 2 | non-maskable-interrupt blocks | `0x3000` | `0x40` | 2 | `0x40` |
| 3 | **global data area** | uses the pointer field, not the offset | `0x400` | 1 | 0 |
| 4 | first free memory | `0x19000` | `-1` | 1 | 0 |
| 5 | debugger stacks | `0x25000` | `0xe000` | 2 | `0x7000` |
| 6 | processor-interface error spools | `0x12000` | `0x4000` | 1 | 0 |
| 7 | kernel variables | written by the guest | | | |
| 8 | kernel cross-partition area | written by the guest | | | |
| 9 | partition identifier | written by the guest | | | |

The global-data-area entry is the odd one: because there is only one such area per
machine, its directory entry carries an **absolute address the guest can dereference**
in the pointer field rather than a node offset. Every other entry the firmware fills uses
the offset field and leaves the pointer at zero. Getting that asymmetry backwards is a
silent fault. Entries seven through nine belong to the guest; the firmware leaves them zeroed, signature
included, so nothing mistakes them for valid.

Only three of these entries are read at all by OpenBSD and Linux, and only one is
checked. OpenBSD reads the signature and offset of the configuration-graph entry, the
offset of the non-maskable-interrupt entry, and the pointer and size of the
global-data-area entry — nothing else, and it verifies only the configuration-graph
entry's signature. Linux reads the configuration-graph offset and the global-data-area
pointer and checks nothing. The non-maskable-interrupt entry deserves particular care:
OpenBSD **writes** through it early in setup, installing its own handler address and a
complement, so a wrong offset there is a four-word store to an arbitrary address before
the console exists.

**Why the signature matters.** It is the machine-identification fallback. OpenBSD's
machine-identification routine asks the firmware for the root component's child; if that
returns null it checks the signature of the *configuration-graph entry* — index one, on
node zero, through the node's uncached window — and if it finds the signature it declares
the machine to be this family and carries on. That is the only path by which OpenBSD ever
identifies an Origin, so the directory's configuration-graph entry has to be right even
though a guest that never falls back would not have read it yet.

## The global data area

One kilobyte at offset `0x11000`, one per machine rather than one per node, reached
through the absolute pointer in the hardware directory's global-data-area entry.

| Offset | Width | Field | Value |
|---|---|---|---|
| `0x00` | 4 | signature | `0x58464552`, the four characters `XFER` |
| `0x04` | 2 | **version** | `2` or higher |
| `0x06` | 2 | master node and processor number | `0` |
| `0x08` | 4 | firmware-operation request | invalid-request marker |
| `0x0c` | 4 | virtual dip switches | `0` |
| `0x10` | 24 | three exception-handler hook pointers | `0` |
| `0x28` | 4 | partition identifier | `0` |
| `0x2c` | 4 | debugger symbol count | `0` |
| `0x30` | 24 | debugger symbol and name table pointers, kernel replication mask | `0` |
| `0x80` | 128 | **node table**: 64 entries of **2 bytes each**, a signed node identifier per node indexed by compact node number, negative for absent | entry 0 = `0x0000`, the other 63 entries = `0xffff` |

**The firmware-operation request field is not the channel a request actually reaches
firmware through.** OpenBSD's
reboot and shutdown requests write a word to a Hub processor-interface register instead
— a register belonging to the Hub, not this structure — with a comment
in the guest's own source stating plainly that the structure field is not where firmware
looks. Nothing reads the field, so a firmware that watched only it would ignore every
request that arrives.

**The debugger pointers take twenty-four bytes.** Three 64-bit pointers run from `0x30`
to `0x47`, not sixteen bytes. Linux's global-data-area header lays the same three fields
out at byte offsets 48, 56 and 64. The node table's offset is fixed at `0x80` regardless.

**Each entry is a signed sixteen-bit identifier, and the width matters as much as the
sentinel.** A byte table also reads as a zero followed by all ones, so "256 bytes, entry
zero is zero, the rest are minus one" is satisfied by one byte per entry. That is wrong and
it looks right. The guest scales the index by two and loads a signed halfword, so against
byte-wide entries its first load pairs node zero's identifier with the absent marker beside
it, reads `0x00ff`, and tests that as **positive**: nothing is skipped, it goes scanning a
node numbered 255, faults on the first address it forms there, and hangs three lines into
the boot with no diagnostic. Absent is all ones across **both** bytes.

**The count is 64, not 128.** Real
firmware's table-building routine writes exactly the maximum-compact-nodes constant.

**Cite the conditional, not the value, because the header defines that constant three
times.** IRIX 6.5.5f's SN0 architecture header selects between them with build switches:
**64** on the default branch, **128** for the top-of-line 128-processor Origin 2000 — a
larger machine that ships its own firmware image and carries a metarouter, which a
64-processor configuration has no need of — and **4** for the software simulator. A flat citation
saying "the header says 64" would be as wrong as one saying 128; what makes 64 right is
that this platform takes the default branch.

Mainline Linux agrees independently and unconditionally: its node-count shift defaults to
six, giving 64, with no override for this platform.

**A guest's reader may declare more than firmware writes, and one does.** OpenBSD's
structure declares 128 entries and clamps its walk first to that capacity and then to 64
in M mode; the second clamp is what binds, so it reads exactly the 64 entries firmware
wrote and stops. That is a coincidence of two numbers agreeing, not a guarantee — **if the
Hub ever reported N mode, only the reader's own 128-entry clamp would apply and it would
read 64 entries past the end of the table.**

**And that over-read fails quietly rather than loudly, which is worse.** The space past
the table is inside the same one-kilobyte region and is zeroed, so the extra entries read
as **node zero** — not as the negative marker that ends a walk. The guest does not fault
and does not leave the buffer; it silently scans node zero another sixty-four times. The
damage is bounded, and nothing reports it.

The 128 bytes is therefore 64 entries. Anything that walks the table needs the count
and not the byte size, and the two numbers are different.

The node table is the only enumeration of nodes either guest has. Linux walks it from
entry zero and stops at the first negative entry, with no fallback whatever; OpenBSD
skips negative entries and computes how many to consider from the directory entry's size.
Entry zero must therefore be the master node's identifier and entry one must already be
negative on a single-node machine.

**Version two or higher is a requirement.** A guest that finds the wrong signature or a
version below two abandons the structure entirely, sets the master node to zero and the
node count to zero. For a single-node machine that degradation happens to land on the
right answer, which is precisely what makes it dangerous: the machine boots, nobody
notices, and the first second node exposes it. 

The guest computes how many nodes to scan from the *size* field of the directory's
global-data-area entry: it subtracts the node table's offset of `0x80` in unsigned
arithmetic and then **divides by the two-byte element width**, so the count is
`(size - 0x80) / 2`. Two clamps follow, in order — first to the **reader's own** declared
capacity, which is 128 entries in OpenBSD and is larger than anything firmware writes,
then to **64 when the machine is in M mode**, which a single-node Origin 200 is. Only the second binds.

**The size field is `0x400`, the full size of the region the directory entry describes.** That
yields 448 before clamping and 64 after, so the guest considers 64 entries — exactly the
number firmware writes — finds entry zero equal to the master it has already scanned and
the other 63 negative, and stops. Any size from `0x82` upward is safe, because the M-mode
clamp bounds the count to the entries that exist whatever the size field says.

**The one value that is not safe is a size below `0x80`**, which underflows to an
enormous number, survives both clamps as 64, and sends the guest walking board lists
at 64 bogus node addresses. So the failure mode is specifically an undersized or
zeroed size field, not a merely inexact one.

The master field is worth a second look. The firmware packs a node identifier and a
processor number into those sixteen bits; OpenBSD reads the whole field as a node
identifier and stores it in a signed variable, so a value with the top bit set would come
out negative and poison every node address it computes. On a single-node machine the master is node zero,
processor zero, so the packed value is zero and the ambiguity never bites.

The field order above is the structure's. The same headers that declare the
structure also carry a set of symbolic byte offsets for assembly-language use in which
the master-node and firmware-operation fields are swapped relative to the structure; the
structure is what every C consumer compiles against, so the structure wins.

## The launch blocks

Two blocks at offset `0x2400`, `0x200` apart, one per processor on the node. They matter when a
second processor starts, and the directory advertises them.

| Offset | Width | Field |
|---|---|---|
| `0x00` | 8 | signature, `0xaddbead2addbead3` |
| `0x08` | 8 | busy flag |
| `0x10` | 8 | address of the function for the slave to call |
| `0x18` | 8 | one's complement of that address, as a validity check |
| `0x20` | 8 | the single parameter passed to it |
| `0x28` | 8 | stack pointer for the slave |
| `0x30` | 8 | global pointer for the slave |
| `0x38` | 24 | three exception-handler addresses for the slave |

The protocol is that the master fills a block and interrupts the target processor; the
target only calls the address if the complement matches, and clears the complement before
transferring control so that a spurious interrupt cannot re-enter it. The slave sets the
busy flag and the idle loop clears it on return.

**The measured mechanism, from the 6.5.30 PROM.** The layout above is what the block holds;
this is how the two ends drive it, from disassembly plus live measurement of the 6.5.30 PROM.

- **The slave's wait proceeds two ways.** A parked slave runs a launch loop (entry `0xbfc04884`
  in the running image) that watches its own processor-interrupt pending register `PI_INT_PEND0`,
  bit `10 + cpu`, for the master's poke — and **also proceeds when the block's busy word (at
  block `+8`) is set**, which would cover an interrupt that was missed or coalesced, though that
  purpose is a reading rather than a measured fact. On either it re-reads the block and validates
  before calling: signature `0xaddbead2addbead3`, the busy flag set, and the call address
  matching its stored one's-complement (their XOR all-ones). Only then does it transfer control,
  taking the stack and global pointers from the block.
- **The master's poke is a pending-bit set.** The poster (at `0xbfc04bd0`) fills the target's
  block in that node's memory, then writes `(10 + cpu) | 0x100` to the target Hub's
  processor-interrupt pending-modify register at `0x90` — the set-a-pending-bit form — raising
  the `PI_INT_PEND0` bit the slave watches.
- **The block is located through a node-relative pointer.** The slave reads its block pointer
  from `0x9600000000002000 + (nasid << 32) + 8` — processor B's from a further `0x28` on — a
  node-relative cached location that folds the node number into its high half. This is the
  pointer's location, not the block's own address; the block itself is the static-layout entry
  above.
- **The ordering around the poke is graded separately.** The poster's field order,
  the slave's clear-then-zero step, the poll budget and the other hold points the
  PROM uses are in the IP27 PROM rendezvous section.
- **Per-CPU progress is on the panel.** Each processor writes its boot-status display codes — the
  values `0x45` through `0x48` observed through the launch — to its own per-processor junk-bus
  display register (Hub-local `0x220080 + cpu*0x20` on this machine class), so the front panel
  shows each processor's progress independently.

## Memory descriptors

The guest asks for descriptors one at a time, passing back the pointer it was last given
and getting the next, until the routine returns null. Each descriptor is 24 bytes: a
32-bit type at offset zero, four bytes of padding, a 64-bit base page at offset 8, and a
64-bit page count at offset `0x10`. The page size is 4096 bytes regardless of what the
guest's own page size is.

The guest hands back the address it was last given, so the descriptors are a real array at
a fixed stride in guest-readable memory. On real hardware the firmware's own data is only
reachable while the firmware's page mappings are still installed, which is why a guest that
wants to remember something from them copies it out early.

**The type enumeration is SGI's, not the ARC specification's, and they differ.** SGI's:

| Value | Type |
|---|---|
| 0 | exception block |
| 1 | firmware parameter block page |
| 2 | free contiguous |
| 3 | free |
| 4 | bad |
| 5 | loaded program |
| 6 | firmware temporary |
| 7 | firmware permanent |

The ARC specification puts free-contiguous last and shifts everything between up by one.
Guests carry both orderings and select by platform, so a guest using the wrong one reads
free memory as bad memory and vice versa.

**The ordering rules that decide which machine the guest thinks it is on.** OpenBSD
distinguishes this machine from its successor by the base page of the **first
free-memory descriptor**: below page `0x20` means this machine, at or above means the
successor, and it will then confidently describe itself as an Origin 300 and configure
memory wrongly. First free memory on this machine is at offset `0x19000`, which is page
`0x19` — comfortably below the threshold, but only if the descriptor list reports it, and first among free entries.

Second, the guest **stops walking at the first firmware-permanent descriptor**, and
before stopping rewrites that descriptor's page count so the entry spans to the 32 MB
mark. It ignores everything after it. It also does not manage the first 32 MB at all
beyond what these descriptors say; all memory above 32 MB comes from the memory-bank
components in the configuration graph. So the descriptor list is a description of the
first 32 MB and nothing else.

**What real firmware actually emits**, captured from an Origin 200 by a kernel
instrumented to print each descriptor as it read it (a public posting):

**Check the machine before comparing this table against the source page, because that page
carries two descriptor lists and the other one is a different machine.** The same author
posted an Octane dump a week earlier, in the same format, with the same field names — and
it appears **first**, so anyone arriving to verify this table meets the wrong list before
the right one. The two are told apart by the kernel the capture booted and by its entry
address: this table is the Origin 200 list, from the later post, booting the IP27 kernel with an
entry address whose page bits are low. The Octane's entry address sets a bit high in the
same field, and it boots an Octane kernel.

**The mis-comparison has a specific and misleading outcome, which is why this warning is
here rather than in a footnote.** The Octane list has a descriptor covering page `0x2`.
Reconciled against this table, that makes the undescribed range below look like an omission in
the table or in the capture — and it is neither. **The gap is a real property of the
Origin 200 list**, and someone "fixing" it would be correcting a correct table to match a
different machine.

| Type | Base page | Page count |
|---|---|---|
| exception block | `0x0` | `0x1` |
| parameter block page | `0x1` | `0x1` |
| free | `0x19` | `0x7` |
| loaded program | `0x20` | `0x328` |
| free | `0x348` | `0xfb8` |
| firmware temporary | `0x1300` | `0x100` |
| free | `0x1400` | `0x100` |
| firmware temporary | `0x1500` | `0x300` |
| firmware temporary | `0x1800` | `0x200` |
| **firmware permanent** | `0x1a00` | `0x600` |

Two things about that list stand out. **Pages `0x2`
through `0x18` are described by nothing at all** — the real list jumps from the
parameter-block page straight to first free memory, leaving the range holding the
directory, the vectors and the configuration graph undescribed. And the
**firmware-permanent entry starts at page `0x1a00` and runs `0x600` pages**, ending exactly
at page `0x2000`, the 32 MB mark, so the guest's rewrite of that count changes nothing.

**What the guest needs from any list.** The free range has to contain the physical address
the kernel is loaded at; the OpenBSD kernel links at physical `0x40000`, comfortably inside
the first free range, and the guest carves its own image out of the free list afterwards.
The firmware-permanent entry's count is rewritten by the guest to reach 32 MB whatever the
list says, but its base page must not be above the 32 MB mark, or the rewrite computes a
negative count in unsigned arithmetic and the reserved-memory figure in the banner becomes
nonsense. With no firmware-permanent entry the guest walks the whole list and claims
everything in it, including the regions the firmware owns.

## Environment variables

The routine takes a name and returns a pointer to a null-terminated value, or null if
there is no such variable. 

The standard set is the console input and output devices, the loader, the load partition,
the load filename, the load options and the system partition. The additions this machine
family uses are the console baud rate, a graphics-present flag, a keyboard-present flag,
the built-in ethernet address, a diskless flag and a verbosity flag. For the banner, the
console output device, the graphics and keyboard flags, the ethernet address, the baud
rate, the load options and the load partition are the ones read; every one of them
tolerates a null answer, so an incomplete environment degrades gracefully rather than
failing.

## Hardware the firmware must leave programmed

The structures above are what the firmware *writes into memory*. It also has to leave
some hardware in a state the guest expects, and a guest finding that undone fails in a
way that looks nothing like a firmware-structure problem.

**Firmware programs big-window translation entry six to name widget zero before the guest runs, and on this machine the write changes nothing.** The Hub's small window zero is
unreliable through a defect on the processor-interface side, so real firmware redirects
widget zero onto the last big window and points software at that instead. Neither OpenBSD nor Linux
programs the entry: OpenBSD skips it by index in the routine that hands out the other
big windows, and reads through it as though it were small window zero; Linux's copy of the
write sits behind a conditional that is never defined. IRIX does program it, in live code
for this machine family, which is where the value this section specifies comes from. The
entry is at Hub offset `0x40_0160` plus eight times six; its layout is that of the Hub big-window registers.

**Skipping the write causes no failure.** The entry resets to zero, and zero decodes to
widget zero, slice zero, memory space, which is field for field what the redirection writes.
The write puts back what is already there. That follows from the register's reset value and
the field layout (inferred, not observed), so it holds on the real machine too. A machine
whose firmware never performed this write is indistinguishable, in this register and in what
a guest reads through the window, from one that did.

Real firmware performs the write anyway, and the coincidence belongs to this machine's reset
values rather than to the mechanism: a machine whose I/O bridge sat behind a different
widget would need the write for real. A successful boot is no evidence that it happened.

## The handoff to the kernel

The register state at the kernel's first instruction when it is loaded straight from an
executable file: the first two argument registers carry an argument count and an argument
vector; the third carries the end of the symbol table if there is one.

The two guests want opposite things here. Linux's Origin port takes its **entire** command
line from that vector: the load-partition string becomes its root-device argument and the
load-options string is appended verbatim, both moved to the front, while the five other
standard variables are recognised and dropped. So a Linux boot needs a real vector.
OpenBSD walks the same vector for boot flags but decides how to read it from whether the
firmware advertised itself as 32-bit — which, for a 64-bit parameter block, means it reads
the entries as pointers. Passing a non-zero count with anything that is not a real pointer
array dereferences garbage. **A count of zero is safe when OpenBSD is loaded
directly**, and Linux needs a real vector.

## The unhandled-exception path: a deferred flag, not a live trap

**When the firmware takes an exception it has no handler for, it does not stop. It records the
event in a flag and returns, and the console message that follows is a later report, not the
trap.** This matters for debugging: the familiar console line reporting that the machine has
taken an exception and is continuing is emitted by a reporting loop that reads the flag
*afterwards*, so by the time it appears the faulting context is already gone. It is not a
breakpoint on the fault, and it does not mark where the fault happened.

**The flag.** The general exception handler's no-registered-handler path sets a single bit —
bit 53 — in the processor's local Hub network-interface scratch register, and returns to the
interrupted flow. There are seven identical store sites, one per exception class, all writing
the same bit (store site at `0xbfc02a30` in the running image). A separate loop later reads the
bit and prints the continuing-after-an-exception line. So that line is a summary that an
exception happened at some earlier point, decoupled from the trap by however long it took the
report loop to run.

**The save area is one doubleword slot, and it does not even hold a coherent triple.** The
handler stores Cause, EPC, and BadVAddr all to the *same* hub-local address (`0x1000020`), with
no increment between the three stores — three stores, one slot — so within a single exception
each store overwrites the previous and only the last survives. That last store is **BadVAddr**;
Cause and EPC are clobbered by their own exception's later stores before any second exception
exists. So the slot never usefully holds Cause or EPC at all — at most the BadVAddr of the most
recent unhandled exception. For a debugger it is not a record of what faulted, only one fragment
at one address.

**The live record is a processor's coprocessor-0 state — but read it with its condition.** cp0
is authoritative only while that processor has taken **no subsequent exception**, because cp0 is
itself a single-slot store. An idle processor with interrupts masked has taken none, which is
exactly why cp0 read from such a processor still holds the faulting Cause, EPC, and BadVAddr; a
processor still running may have trapped again and overwritten them. Read cp0 from a quiesced
processor, not a live one.

**Provenance (observed on the 6.5.30 PROM).** From disassembly plus live measurement on the
6.5.30 PROM (the store site at `0xbfc02a30`, the save area at `0x1000020`, in the running image);
the scratch-register and coprocessor-0 names are the public ones. Stated behaviourally; the
6.5.7 source carries the same structure as the cross-check.

## Interrupts

None. Nothing described here asserts or acknowledges an interrupt. The launch-block
protocol is driven by an inter-processor interrupt the hub delivers, but the blocks
themselves are plain memory; that interrupt belongs to the hub.

## DMA

None. The structures here are plain memory that the guest reads with ordinary loads. Nothing here is behind the I/O bridge, so nothing uses address translation or byte swapping.

## Notes from the sources

- **The child-getter returns null on a real Origin 200.** OpenBSD's machine-identification routine only reaches the directory-signature fallback when the root component has no child. If a child is returned the guest matches its identifier string against a table of machine names, which contains every SGI machine of the previous generation and not this one, and lands in an "unrecognized system" path that prints a complaint and halts (software expectation, from OpenBSD).
- **Windows.** The parameter block is read through compatibility space because the flat 64-bit window is sub-spaced on this machine. The directory, the configuration graph and the global data area are read through the node's uncached window. The global-data-area directory entry holds an absolute address the guest dereferences as-is. All of them reach the same bytes.
- **Two consumers, one layout.** Every structure here is declared independently by IRIX and by at least one of Linux and OpenBSD, and the declarations agree field for field, including the boot-flash configuration block, which OpenBSD declares with the same fields at the same offsets under different names. Only IRIX declares the private call vector's entry order, the capability ladder and the parameter block's version and revision values.
- **Conflicts among the public headers, settled.** The memory-map comment block in the Linux directory header describes the error spools as 32 KB running to the first free page, while the directory constant in the same file says 16 KB. The constant is what the directory advertises and the IRIX original's comment agrees with it, so 16 KB is right and the Linux comment is stale (established for the headers). The launch block is declared with fields and padding summing to 240 bytes while a constant in the same header calls it 256; the stride is `0x200` either way, so nothing observable depends on which is meant. The global data area's symbolic assembly offsets disagree with its own structure about the order of the master-node and firmware-operation fields; the structure is what C consumers compile against.
- **The reset-vector entry count is twelve.** The firmware headers name ten entry points. An early reading of a shipped image reported eight, having decoded only the first 64 bytes. Decoding the whole table in both shipped revisions gives twelve, bounded by the configuration block that begins immediately after. The two unnamed slots appear in no header read.
- **The Origin 200 has no crossbar.** The Hub's crosstalk link goes straight to the Bridge, so nothing routes by widget number and every widget address reaches the one chip. Widget 0 reporting itself as an I/O bridge is that, not a reduced crossbar answering on a bridge's behalf (inferred). A guest's default assumption when it has seen no crossbar component, that the hub is at widget `0xa`, the hardwired interrupt widget, is the ordinary path. The base-I/O Bridge's widget 8 identity is a firmware convention on this direct link, not a switched location. The Origin 2000's separate BaseIO card reaches a module Crossbow. The published topology figures establish that switched path but not one numeric Crossbow widget identity for BaseIO across enclosure and board revisions. Unknown: that widget number; a configuration-graph dump or KLCONFIG capture from an Origin 2000 would settle it. A component contract may transfer between these machines; a widget number observed in one Origin 2000 configuration does not.
- **Where the parameter block and vectors live is machine-family-specific.** On this family they sit at `0x1000`, `0x2800` and `0x2c00` in node memory. On SGI's other ARC-style machines the two vectors sit inside the parameter block's own page: the parameter block at `0x1000`, the call vector at `0x1800`, the private vector at `0x1c00`.
- **The call vector has thirty-five entries on SGI machines and thirty-seven on the generic ARC machines it descends from**, which append a Unicode-character test and a display status call. Linux declares all thirty-seven unconditionally and never calls the last two on SGI hardware. SGI firmware advertises thirty-five in the parameter block's length field.
- **What the real firmware does that no guest observes.** Built-in self test, processor arbitration, memory sizing and directory initialisation, error-correction setup, flash timing, the one-wire board-identity reads, the non-volatile log, and the network discovery that finds routers and assigns node identifiers produce nothing a guest observes except their output in the structures above. On the Origin 200 the real firmware skips the system controller: module number, partition and debug switches come from a log in non-volatile memory rather than from controller traffic, and the front-panel display calls are skipped.
