# IP35 PROM 6.210: the per-processor launch blocks the PROM leaves for the OS

Question answered: before IRIX starts the other processors of an Origin 300, Tezro or Onyx 350 (IP35 board, Bedrock node), what does the stock
PROM leave for them: where is each processor's launch (restart) block, what does it hold, what does a waiting processor poll, and how
does a starter hand it an entry point?

Image: `SGI Version 6.210` IP35 CPU PROM, unpacked segment `ip35prom` (payload sha256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`,
load address `0xc00000001fc00000`, global pointer `0xc00000001fd6f740`). Addresses are payload addresses, low 32 bits. Kernel: the IRIX
6.5.30 IP35 object `kernel.o` (relocatable, offsets). Grades are the six ratings: established, observed, software expectation, inferred, approximation and unknown. Here **established** means
read in the shipped binary; what the hardware does with a value is at best a **software expectation**. Nothing was run. The IP27 PROM has
the same design and its own page ([prom-node-numbering.md](../ip27/prom-node-numbering.md), "The slave loop and the launch handshake");
every IP35 fact below was re-read in the IP35 image, and the IP27 page is not used as evidence for it.

## Answer

- **There is no ARCS restart block.** The payload holds no ARCS parameter-block signature or text, and no "restart block" string
  (searched for `ARCS`, `SPB`, `RestartBlock` and the signature word). The per-processor object is a 0x100-byte launch block in
  node memory. Established for the search, **inferred** that nothing else plays the restart-block role (the monitor and diagnostic code
  was not read end to end).
- **Where.** Node-local physical `0x2400 + 0x100 * slice`, four slices per node, reached through the uncached window
  `0x9600000000000000 | (nasid << 33) | offset`. The offset and stride are not constants of the waiter: it reads them from entry 0 of the
  node's directory at physical `0x2000` (offset at `+8`, stride at `+40`). Established.
- **What it holds** (offsets in bytes, each a doubleword). Established.

  | Offset | Meaning | Written by |
  |---|---|---|
  | `+0` | magic `0xaddbead2addbead3` | waiter, on every pass of its loop (`0x1fc044d0`); checked after wake-up (`0x1fc0477c`) |
  | `+8` | go flag; the starter stores 1 | starter last (`0x1fc04880`); waiter zeroes it when it re-enters the loop |
  | `+16` | entry address | starter |
  | `+24` | bitwise complement of the entry address | starter; waiter checks `+24 + +16 + 1 == 0` (`0x1fc0479c` to `0x1fc047a4`) and zeroes `+24` before the call (`0x1fc04798`) |
  | `+32` | argument, passed in `a0` | starter |
  | `+40` | stack pointer, loaded into `sp` only if nonzero (`0x1fc047ec` to `0x1fc047f4`) | starter |
  | `+48` | global pointer, loaded into `gp` only if nonzero (`0x1fc047f8` to `0x1fc04800`) | starter |
  | `+56` to `+72` | zeroed by the waiter; no PROM code reads or writes them otherwise | |

  No flags field exists: the go flag, the complement check and the magic are the only validity tests.
- **What a waiting processor polls.** Its own processor-interface (PI) pending bit `10 + (PI_CPU_NUM & 1)`, read from `PI+0x98` or
  `PI+0xa0` through the local window `0x9200000001000000` (20,000 reads per round, `0x1fc04540` to `0x1fc04588`), and after each round
  the go flag at block `+8` (`0x1fc0458c`). Either one ends the wait. Between rounds it writes a progress code, `0x45` then 0
  alternately, to the per-slice checkpoint doubleword `0x9000000010000000 + 0xc0 + 8 * PI_CPU_NUM`; launch progress reads `0x46`
  (wake-up seen, checks begin, `0x1fc04758`), `0x47` (about to call the entry, `0x1fc047e4`) and `0x48` (entry returned,
  `0x1fc04844`) into the same doubleword. Established for the code; that the bit and doubleword are used the same way on hardware is a
  software expectation.
- **How the entry is called.** `jalr` to the `+16` value with `a0` = `+32` (`0x1fc04804`). On return the loop starts again at `0x1fc04474`
  (re-zeroing the block). Established.

## The starter side: PROM jump-table slots

The reset-vector jump table at `0x1fc00000` carries the launch interface. Established.

| Slot (KSEG1 `0xbfc000xx`) | Goes to | What it does |
|---|---|---|
| `0x10` | `0x1fc014b4` | resets the processor state (below) and enters the waiter at `0x1fc04474` |
| `0x38` | `0x1fc04854` | launch: `(nasid, slice, entry, arg, sp, gp)` in `a0`..`a5` (n32 `$4`..`$9`) |
| `0x40` | `0x1fc048d8` | wait: `(nasid, slice, count)`; polls block `+8` up to `count` times with a 10,000-count delay, returns 0 once it is zero, else -1 |
| `0x48` | `0x1fc0491c` | state: returns 1 if `+24` is nonzero (posted, not taken), else 2 if `+8` is nonzero (taken; the entry is running or has not yet returned to the loop), else 0 |
| `0x50` | `0x1fc01538` | the PROM's printf entry |

The launch routine (`0x1fc04854`) forms the block address with the helper `0x1fc043f0` (`0x9600000000002000 | nasid<<33`, then
`ld +8` plus `slice * ld +40`), stores `+16`, `+24` (= not entry), `+32`, `+40`, `+48`, then `+8` = 1, then writes
`(slice & 1) + 10 | 0x100` to `PI_INT_PEND_MOD` (`+0x90`) of the target at `0x9200000001800000 + (nasid << 33)`, plus `0x200000` when
slice bit 1 is set (`0x1fc04884` to `0x1fc048cc`). Bit 8 set sets the pending bit; the waiter clears its own with bit 8 clear
(`0x1fc044b0`). Established for the stores; the Bedrock meaning of bit 8 is a software expectation (Bedrock PI header,
[devices/bedrock_pi](../../../devices/bedrock_pi/README.md)). Slice bit 1 picks the second PI at `+0x200000` (inferred from the alias
pair the kernel's interrupt code also uses, [devices/bedrock/README.md](../../../devices/bedrock/README.md)); slice bit 0 picks processor A or B within it.

No slot check validates `nasid` or `slice`; the starter does not look at the magic and does not wait.

## What a processor looks like when it arrives in the loop

Slot `0x10` runs `0x1fc01580`: writes Status `0x24400080` (BEV, FR, CU1, KX set; IE and all mask bits clear, `0x1fc01584` to
`0x1fc0158c`), sets the per-processor progress word at `PI+0x108` (A) or `+0x110` (B) and the checkpoint doubleword to 1, then clears every
general and floating-point register. `0x1fc05c54` then rewrites TLB entries 62 (flash `0x1fc00000`, entry-lo `0x7f0012`: uncached, valid, not dirty; 1 MB pages, `0x1fc05c90` to
`0x1fc05cb8`) and 61 (physical `0x1a00000`, entry-lo `0x68016`/`0x6c016`: uncached, valid, dirty, `0x1fc05d0c` to `0x1fc05d34`) and
returns into the mapped alias. So the loop runs from the boot flash, uncached, with no stack. Established for the constants and the code
read; I did not read the TLB writer `0x1fc05b30`, so that it stores them as given is inferred.

The node number the waiter uses comes from the helper `0x1fc04438`: local-block register `+0x1600000` bits 38:32 (**7** bits, mask `0x7f`,
`0x1fc04450`). The PROM's other nasid reader `0x1fc6b5d0` and the kernel's `bootstrap` use 8 bits. They agree below nasid 128; above it the
waiter would compute a different block address. Established for the masks; no shipped configuration is known to have a nasid of 128 or more.

## Who fills the directory entry

`0x1fc60694` (called from the "Initializing kldir." step, `0x1fc6083c` and `0x1fc60848`, with the node's own nasid from `0x1fc6b5d0`)
writes the node directory at `0x9600000000002000 | nasid<<33`. Entry 0 (the launch table) is established as:

| Offset | Value | Store |
|---|---|---|
| `+0` | `0x434d5f53505f5357` (the directory magic; a public Linux constant) | `0x1fc6075c` |
| `+8` | `0x2400` (offset of the blocks) | `0x1fc60754` |
| `+24` | `0x400` (size of the table) | `0x1fc6074c` |
| `+32` | 4 (count of blocks) | `0x1fc60744` |
| `+40` | `0x100` (stride) | `0x1fc60740` |

The fields at `+24` and `+32` are named by position only (inferred); the waiter reads only `+8` and `+40`. Entry 1 at `+0x40` carries the
KLCONFIG pointer `0x30000` at `+0x48`, as [prom-baseio-io9-init.md](prom-baseio-io9-init.md) already uses. Entries are 0x40 bytes apart.

## How the PROM reaches the loop

- At the end of the main routine each processor that falls out prints "Local %s entering slave loop" (`0x1fc61af0`, `%s` is `master` or
  `slave`) and does `jalr 0xffffffffbfc00010` (`0x1fc61af4`). Established. The conditions upstream (which processors reach it, whether
  the global master ever does) were not read: **unknown**.
- The PROM's own console command that moves the console to another processor ("Switching to node %d CPU %c", `0x1fc1a9e0` area) calls the
  launch slot with an entry derived from `0x1fc01c0c`, which prints "Taking over pod mode" and enters the monitor, passing its own `gp`
  and a zero stack, and then calls the waiter itself (`0x1fc1a9e8`). Established.
- A second wake-up reason is checked in the waiter: pending bits `16 + (cpu & 1)` and `14 + (cpu & 1)` both set and the word at
  `0x96000000020df210 | nasid<<33 + 4 * PI_CPU_NUM` equal to 3 prints "Slave entering POD mode due to Control-C" and enters the
  monitor (`0x1fc0455c` to `0x1fc04714`). The word is stored by an unnamed routine ending at `0x1fc14f54`, which also writes the
  target's `PI_INT_PEND_MOD`. Established for the waiter side; that the producer is the console abort path is **inferred** from the text.

## What the IRIX kernel does with it

Only `kernel.o` calls the launch slot; no other object in the IP35 boot set loads `0xbfc0....`. Established (scan of the 179 `.o` files and 94 `.a` archives in `IP35boot` for `lui` of `0xbfc0`; only `kernel.o` hits).

- `allowboot` (`0x25ebc`): for each cpu in the boot mask that is not the running one and is enabled, loads `0xffffffffbfc00038`
  (`lui` `0x25f24`, `ori 0x38` `0x25f80`) and calls it with `jalr` at `0x26050`. Arguments: nasid (halfword at per-cpu record `+1068`,
  inferred to be the nasid from its use beside `compact_to_nasid_node`), slice (byte `+1320`), entry, argument 0, stack pointer
  (doubleword `+1096`) and gp 0. The entry is `0xa800000000000000 | <per-node value from the node record at +0x8580> | (bootstrap &
  0xffffff)` (`0x25f7c`, `0x25f84`, `0x26038` to `0x26054`; the `.srdata` pointer at `0x418` relocates to `bootstrap`). What the node record
  field holds (the replicated kernel text base) is inferred.
- The call happens only when the variable `pokeboot` (`.sdata` `0x118`, initial value 1) is nonzero. Zero makes `allowboot` print "NOT
  Starting CPU %d" and drop the cpu from the count (`0x2621c` to `0x26250`). Established.
- It then waits, one microsecond at a time, up to about `min(cpus, 40)` million microseconds (`0x26068` to `0x260c4`) for started
  processors to post `cpu + 1` in a `.sdata` word (written under `bootlck` by `cboot`, `0x26410`), and afterwards checks each enabled
  processor's first word in the per-cpu pointer table against its own number; a mismatch prints "Processor #%d did not start!" and
  un-enables it (`0x26168` to `0x26278`). Inferred for the wait condition (read as flow, not by symbol), established for the stores and message.
- `bootstrap` (`0x252e8`) is the entry. It sets Status `0x400080`, reads its nasid from `+0x1600000` bits 39:32, loads a pointer from node
  physical `0x21d0` (`0xa8000000000021d0 | nasid<<33`; two halfwords at `+4` and `+6` go to `mapped_kernel_setup_tlb`), sets its own `gp`
  and jumps to `cboot` (`0x26318`). The PROM writes nothing at `0x21d0` (its directory stores stop at `+0x1a8`), so the kernel's boot
  processor fills it: established for the read, **unknown** for the writer.
- The kernel never reads or writes the launch block, the directory entry, the checkpoint doubleword or `+0x20df210`; it uses only slot
  `0x38`. Established for `kernel.o`.

## Unknown, and the smallest test

| Open item | Smallest read-only test |
|---|---|
| Whether every non-boot processor is in the loop when the kernel runs, and whether the boot processor ever uses the loop | at the monitor prompt (or a debugger stop) before booting the kernel, read, without writing, `0x9600000000002000` +0, +8, +24, +32, +40 (expect the values above) and the three slave blocks' `+0` (expect `0xaddbead2addbead3`) and `+8` (expect 0) at `0x9600000000002500`, `2600`, `2700`, plus the checkpoint doublewords at `0x90000000100000c0 + 8*n` (expect alternation of `0x45` and 0). On hardware this is a last-resort read and needs the owner's approval; the same read on a model is model behaviour only |
| Race: a launch posted just as the waiter re-enters its loop is wiped (the loop top clears the pending bit and `+8` to `+72`, `0x1fc044b0` to `0x1fc044f4`) | the same read taken twice around a launch; not needed for a starter that waits for the previous launch to be taken |
| Meaning and producer of pending bits 14 and 16 and the `0x20df210` word | read of `PI+0x98` on a waiting processor and of that word |
| Writer of `0x21d0` and the node-record field at `+0x8580` | `kernel.o` disassembly for stores to `0xa8000000000021d0`; not done here |
| TLB entry 61 target and attributes | read `0x1fc05b30` |
| Upstream conditions of slot `0x10` at `0x1fc61af4` | read main from `0x1fc61548` back |

## How to repeat

```
retools/tools/re-run python3 retools/tools/prom/promkit unpack root/firmware/ip35prom.img --out .cache/o --label p35
retools/tools/re-run sh -c 'mips64-linux-gnuabi64-objdump -D -b binary -m mips:isa64 -EB --adjust-vma=0xc00000001fc00000 -w \
    -M no-aliases,gpr-names=numeric --no-show-raw-insn .cache/o/p35.ip35prom.bin'
retools/tools/re-run sh -c 'mips64-linux-gnuabi64-objdump -dr -w -M no-aliases,gpr-names=numeric --no-show-raw-insn \
    --start-address=0x25ebc --stop-address=0x26420 root/IP35/usr/cpu/sysgen/IP35boot/kernel.o'
```

Pool entries are `gp + imm` (`gp` = `0xc00000001fd6f740`); the directory magic is the doubleword at `0x1fd67b60`.
