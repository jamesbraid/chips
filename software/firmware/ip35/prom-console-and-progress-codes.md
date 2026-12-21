# IP35 PROM 6.210: progress codes, the console selection routine and the node-to-node console words

Question. What do the values the IP35 boot PROM (Origin 3000, Origin 350, Tezro, Fuel, Onyx 350; Bedrock node controller)
stores in its per-processor progress doubleword mean (0x23, 0x45, 0x53, 0x54, 0x5a, 0x5b, 0x71, 0x74, 0x80, 0xbc and the
rest), which step stores each, which console does the PROM bring up and when does its first output leave, and what are the
pending bits 12 to 17 and the words at node alias +0x20df210? Answers the open asks about checkpoints 0x53, 0x54, 0x5a and 0x5b,
about 0x71, 0x74, 0x80, 0xbc, 0x23 and 0x45, about the delay routines called with 1,000,000 units, and about printing before any console exists.

Method. Disassembly of the unpacked IP35 PROM segment (SGI Version 6.210, load 0xc00000001fc00000, length 0x1686a8, sha256
`554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`; addresses below are image addresses), compared with the
progress-code names and values that the IRIX 6.5 source for the Origin 2000 PROM (the ancestor of this PROM) uses; read from IRIX
source, the progress-code list, the network-UART routines and the pod console selection routine, and written here in our own words.
Every code below was found by reading the store, not by assuming the ancestor's value. Ratings follow [AGENTS.md](../../../AGENTS.md): established, observed, software expectation, inferred, approximation, unknown. Companion pages:
[the delay loop and the L1 link](prom-l1-link-and-delay-loop.md), [boot waits and the reply parser](prom-boot-waits-and-reply-parser.md),
[reset barrier](ip35-prom-reset-barrier.md), [multiprocessor start](prom-multiprocessor-start.md).

## 1. Where the progress value lives

Each processor has one doubleword for its progress value at uncached address `0x9000000010000000 + 0xc0 + 8 x slice` (slice from
the processor-interface number register, `PI+0x20`: [Bedrock PI](../../../devices/bedrock_pi/README.md)). One helper, `0x1fc6b54c(code)`, stores
to its own slot; a second, `0x1fc6b594(nasid, slice, value)`, stores to another node's slot (the remote store path of the
console-redirect code, section 4). Many codes are also copied to the real-time compare register. Established.

The Origin 2000 PROM's source calls these LED codes. The numeric values below match that list at every site read; the IP35 PROM
keeps them in this doubleword, and whether the L1 mirrors them is not shown by anything read here.

## 2. The codes, with the store that makes each one

| Code | Name in the ancestor's list | Where stored (image address) | Step | Grade |
|---|---|---|---|---|
| 0x03 | run from TLB | early reset path | the PROM has switched to the mapped window | established (store); name from ancestor |
| 0x0a, 0x0b, 0x0c | invalidate caches | early reset path | cache invalidate steps, in order | established (store) |
| 0x0d | enter main | 0x1fc69914 | the main routine starts | established |
| 0x0e, 0x0f | speed-up | early reset path | the processor speed-up steps | established (store) |
| 0x1d, 0x1e | UART init, UART init done | 0x1fc68224, 0x1fc6824c | bracket the serial library initialisation in the console selection routine (section 3); `0x1e` then `0x5b` is the sequence of a processor that is not the node's lead | established |
| 0x21, 0x22 | POD loop, POD prompt | 0x1fc43d94, 0x1fc44064 | the POD (diagnostic prompt) loop is running, then waiting for a line | established |
| 0x23 | POD mode | 0x1fc05678, just before the call to 0x1fc6b600 | a processor enters POD mode; the store is made in the same path that restarts the real-time timer routine | established (store, one site); that the name is "POD mode" follows the ancestor's list |
| 0x28, 0x38 | barrier, barrier ok | 0x1fc69a38, 0x1fc69a48 | entry and exit of the post-publication barrier in the main routine (the 2.0 ms wait of [the presence poll](ip35-prom-mp-presence-poll.md)) | established |
| 0x2a, 0x2b | make stack, main | 0x1fc01114, 0x1fc011d0 | the stack is built in a 32 KiB window held only in the primary data cache (see the section below); control passes to the main routine | established |
| 0x35, 0x36 | RTC init, RTC init done | 0x1fc00a24, 0x1fc00aa8 | bracket the real-time clock and timer start-up | established |
| 0x45 | launch loop | 0x1fc044f8 and 0x1fc04538 | the slave launch loop at 0x1fc04474: it clears the processor's own launch-pending bit (pending bank 1, bits 10 + slot, through `PI+0x90`), rewrites the launch block's signature `0xaddbead2addbead3`, reads the pending bit 20,000 times per round and checks the go flag between rounds, alternating 0x45 and 0 in the progress doubleword; `0x46`, `0x47` and `0x48` are the interrupt, call and done steps of the same loop | established |
| 0x4a, 0x4b | memory directory init, config | 0x1fc660ec, 0x1fc66234 | memory directory initialisation and the memory configuration word ([memory configuration](prom-md-config.md)) | established |
| 0x4f | I/O discover | 0x1fc609b4 | lead only, before the per-node I/O discovery call 0x1fc6017c | established |
| 0x53, 0x54 | console get, console get ok | 0x1fc68314, 0x1fc68338 | bracket the lead processor's discovery of an IOC3 or IOC4 serial console, the call 0x1fc66978, which also does the first bridge and crossbar initialisation of the base I/O brick | established |
| 0x5a | I/O discover done | 0x1fc609dc | lead only, after the discovery call | established |
| 0x5b | NMI init | 0x1fc6092c | every processor, in the per-processor start routine 0x1fc60760 | established |
| 0x5d | I/O reset | 0x1fc008dc | the node's I/O reset step in the reset path | established |
| 0x5e, 0x5f, 0x60 | reset ok, before and after the I2C reset | reset path | | established (store) |
| 0x70 to 0x77 | DIMM read | 0x1fc30a14 inside the DIMM read routine 0x1fc309cc | `0x70 | ((lane & 3) << 1) | (position & 1)`; 0x71 is lane 0 position 1, 0x74 is lane 2 position 0 | established (store), see [boot waits](prom-boot-waits-and-reply-parser.md) |
| 0x80 | (not a step) | wait routine 0x1fc144b8 | the start value of the heartbeat of the generic wait, see below | established |
| 0x81 to 0x97, 0xb4 | failure codes (blink forever) | the failure sites; 0xb4 is the mode-bits error | the code and 0 are stored alternately every 500,000 microseconds | established (stores) |
| 0xc0, 0xff | network UART heartbeat | 0x1fc3d1e4 | the receive routine alternates 0xc0 and 0xff while it waits for a character | established |

0x45 is therefore the value of a processor sitting in the slave launch loop, waiting to be launched (inferred: that the processors other than the
lead rest there until IRIX starts them; the launch handshake is in [the restart blocks page](prom-restart-blocks.md)). 0x23 is stored on the way into POD mode
(the diagnostic prompt, [POD mode](ip35-prom-pod-mode-and-live-config.md)).

### The cache-only window behind progress 0x2a (established)

Also searched as: cache-as-RAM, 32 KiB window, physical 0x100000, `0xa800000000100000`, early stack, no memory yet.

Before it writes progress `0x2a`, the PROM calls its tag builder at `0x1fc030e8` with the virtual address `0xa800000000100000` (xkphys, cache algorithm 5), the physical address `0x100000` and a length of `0x8000` (call at `0x1fc01134`, arguments built at `0x1fc0111c` to `0x1fc01130`). The builder writes a primary-data-cache tag for every 32-byte line of those 32 KiB, once for each of the two ways, with Index Store Tag (data) at `0x1fc03170` and `0x1fc031e0`, and clears each line's data with Index Store Data (data) loops at `0x1fc03180` and `0x1fc031f0`. Each tag word carries the physical line address, a parity bit the routine computes per line with the parity helper at `0x1fc038a0` (`0x1fc03150`), and the constant `0xc0` plus a parity bit for the state value 3 that it builds once (`0x1fc030f4` to `0x1fc03110`). Nothing reads or writes main memory. After the call the PROM sets `sp` to `0xa800000000104000`, the window base plus `0x4000` (`0x1fc01148` to `0x1fc01158`), writes progress `0x2b` and calls the main routine.

So the per-processor 32 KiB window at physical `0x100000` is a real part of the early PROM phase on the IP35 PROM 6.210, as it is on the IP27 PROM ([the IP27 page](../ip27/prom-boot-status-and-cache-as-ram.md)). That the tag's state bits mean valid, dirty and exclusive is **inferred** from the IP27 PROM's description of the same step; the hardware definition of the tag state field is in the R10000 manual. What would settle the state-bit meaning: the TagLo layout for the primary data cache in the R10000 manual (section 14.23) against the value `0xc0`.

### The heartbeat of the generic wait (0x80 and 0xbc)

The wait routine at `0x1fc144b8` takes a timeout in timer units (zero means no limit), a wait object whose function at +8 says whether
the wait is over and whose function at +16 runs when it is. It stores its own heartbeat to the progress doubleword: it starts at 0x80,
and every 1,000,000 timer units (0.8 s at the 1.25 MHz tick) it exclusive-ORs the value with a word at +56 of the wait object and stores
the result again. When the wait ends it stores 0xff. The routine's loop count `s4 = 0xf4240` is that 1,000,000-unit step, not a timeout:
the timeout is the argument. Established.

0x80 is thus "waiting in the generic wait, first interval". 0xbc is **inferred** to be the second value of the same heartbeat when the object's
word at +56 holds 0x3c (0x80 xor 0x3c = 0xbc); no code stores 0xbc to the progress doubleword directly (the only 0xbc constant found near the
console code is a field of a request object at +36 near 0x1fc4c6c0, which is not a checkpoint). **Unknown:** which wait object holds 0x3c. A
run that reads the progress doubleword and the return address of the stalled processor would settle it.

The return addresses 0x1fc0da20, 0x1fc0d820, 0x1fc0d76c, 0x1fc0e95c, 0x1fc3364c and 0x1fc1451c that stalled processors showed are wait sites
in the ELSC console device, the request primitive and this routine: see [the boot waits page](prom-boot-waits-and-reply-parser.md) for each, and
[the L1 link page](prom-l1-link-and-delay-loop.md) for the global barrier, whose stalled value is local-block scratch 1 (`0x608008`) bit 13.

## 3. The console selection routine (0x1fc6813c)

Before this routine runs, the console is the null device (installed through 0x1fc697bc from the table at 0x1fc8a958 + 136): **any text the PROM
prints before console selection goes nowhere.** The routine takes a string of device letters and tries them in order; the first that
succeeds becomes the console. Established.

| Letter | Device | Condition | What it does |
|---|---|---|---|
| `e` | ELSC, text sent as L1 frames (address byte 0x40 + N) | none: no lead test, no L1 reply is needed | selected at once; stores 0x0300fafa at console +28; device table at +496 (functions 0x1fc0daa8, 0x1fc0da34) |
| `j` | the junk UART (the on-board serial port) | the lead processor only (0x1fc68f64), and the probe 0x1fc437c4 returns above 0 | stores 0x0300fafb; table at +280 |
| `i` | IOC3 or IOC4 serial | lead only; brackets the call 0x1fc66978 with 0x53 and 0x54 | PCI identification word 0x000310a9 gives IOC3 (0x1fc03a80, table +352), 0x100a10a9 gives IOC4 (0x1fc03aa4, table +424) |
| `n` | the network UART (section 4) | | table at +208 |

The default list is `ejn` (main routine, call at 0x1fc69c10; string at 0x6fd4c in the image); the POD loop and two later steps (0x1fc6a0e4, 0x1fc6addc, 0x1fc43ef0) use
`eijn`, so `e` always comes first. A third argument, bit 58 of a CP0 scratch value, picks between two behaviours of the caller and is not
a console choice.

Consequences, all established unless marked:

- With the default list, the first console output is the ELSC device: text leaves as L1 frames, and the L1 does not have to answer or
  select anything first. The IOC3 or IOC4 serial port sees no text from this PROM until a later `eijn` step and only if `e` is no longer chosen.
  This matches [the L1 link page](prom-l1-link-and-delay-loop.md): a node whose L1 never answers shows nothing on any serial port and the
  frames the L1 receives are the console text (inferred for the content of the frames).
- The PROM prints before the 0x53 and 0x54 pair: the unconditional prints of the main routine go to the null device or to the ELSC, depending
  on whether `pod_console` has run. It prints to the null device until the selection call returns.
- If the L1 never answers, the stall the PROM shows is not a wait for the L1 to pick the console: the selection of `e` involves no wait. The
  node can still stall later at the barrier ([L1 link page](prom-l1-link-and-delay-loop.md), follow-up), which has no timeout and prints
  through whichever console is then selected.

## 4. Pending bank 0 bits 12 to 17 and the words at +0x20df200

The helpers at 0x1fc3d254, 0x1fc3d140, 0x1fc3d0e4 and 0x1fc3d1e4 (device table at 0x1fc8aa28) are the PROM's network UART: initialise, poll,
read a character, get a character. It lets one processor's console be taken over by another through remote stores, which is how the
"Slave entering POD mode due to Control-C" message path works. Established (code), with the shape matching the IRIX 6.5 source for the Origin 2000
PROM's network UART (transmit, receive and enable interrupts, one word per processor):

| Item | Value |
|---|---|
| Pending bank 0 bits | 12 + slot transmit interrupt, 14 + slot receive interrupt, 16 + slot enable interrupt (slot 0 to 1 on each interface: bits 12 to 17) |
| Transmit word | node alias +0x20df200 + 4 x slot |
| Receive word | node alias +0x20df210 + 4 x slot |
| Who sets the bits | another processor's POD talk or console redirect, through remote writes to `PI_INT_PEND_MOD` (`PI+0x90`) of the target |
| Heartbeat | the receive routine flips the progress value between 0xc0 and 0xff (xor 0x3f) every 2000 polls |

The 0x100000c0 doublewords of [the question list](../../../questions/README.md) are the progress doublewords of section 1. The bits 12 to 17 are
software-raised and are not hardware events; whether the Bedrock gives them any other meaning is **unknown** (no Bedrock reference is held).

## 5. Not settled

| Item | Route |
|---|---|
| Which wait object holds 0x3c, which wait writes 0xbc | read the progress doubleword and the return address of the processor that shows 0xbc |
| Which boot step prints the first line after console selection on a real Origin 350 | a console capture with the L1 attached |

## 6. Lines the PROM prints between the banner and memory configuration

Established for the strings and their order in IP35 PROM 6.210 on an Origin 300 (IP45) verbose run; none of these prints is an L1
message, they are PROM output.

1. Banner `IP35 PROM SGI Version 6.210  built 02:33:51 PM Aug 26, 2004`, then `  built for bedrock rev. 1.1 or greater`, then
   `running in IP45 mode`.
2. `Local master CPU A revision: f24`, `PROM length: ...`, `Configured bedrock clock: 200.0 MHz`, `Status of local IO: ...`.
3. `Bedrock Rev: 2, Module: 1 (001c01) from Sys Ctlr` (the last words read `from PROM backup` when the module-number read from the L1
   failed).
4. **`On PROM entry: ERR_EPC=...`**: the string and its place after the module-number line are established; that the value is the
   CP0 ErrorEPC the PROM was entered with is inferred from the name, and no value was recorded. The L1 plays no part in this line.
5. `Configuring memory`.
