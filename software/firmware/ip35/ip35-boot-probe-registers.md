# IP35 boot: four register accesses that read like noise

Question. During a Tezro or Fuel boot the PROM and the IRIX kernel make a handful of accesses to Bedrock and PIC
registers that no public header explains. What is each register, what does the code writing it need back, and
what does a failed configuration read at the PIC look like to the processor? Observed in boot traces of a
four-processor Tezro (PROM 6.210, IRIX 6.5.30) and a one-processor Fuel; the traces show addresses and counts only. The memory-directory request-queue-size write is now on
[the Bedrock memory and directory page](../../../devices/bedrock_md/README.md).

Ratings follow [AGENTS.md](../../../AGENTS.md): established, observed, software expectation, inferred, approximation, unknown.
(settling read named). PROM addresses are payload offset plus `0x1fc00000`.

## 1. Processor-interface offset `0x20` is written three times per exception

- Established: the register at hub-local `0x9200000001000020` is the processor-interface CPU-number register (bit 0
  slot A or B, bit 1 which interface). The routine at `0x1fc6b530` returns it unchanged and the exception stubs read it
  first to index per-slice slots.
- Established: each of seven exception stubs (stores at `0x1fc020fc`, `0x1fc021f0`, `0x1fc022e4`, `0x1fc023d8`,
  `0x1fc024cc`, `0x1fc025c0`, `0x1fc026c0`) stores Cause, EPC and BadVAddr, in that order, to that same address
  with no increment. Three stores per exception. One separate store of `0xdeadbeefcafecafe` to it is at `0x1fc02a90`
  in early reset code.
- Inferred: a write has no effect and the register keeps returning the slice number. The public SN1 header lists it
  read-only, and the PROM keeps indexing per-slice state by it after every such triple.
- Unknown: whether silicon flags the write. Settled by a read-back after a write, or the Bedrock processor-interface
  specification.

## 2. PIC head registers touched at start-up

Bridge-family names are from the public OpenBSD xbridge header and are hints for the PIC, not established for it.

- Inferred: `0x08` widget status (8 bytes) read by the kernel at attach; `0x0c` its low word, read by the PROM.
- Inferred: `0x20` widget control; the kernel writes `0xef20420b`. Unknown: the meaning of the bits beyond the
  public masks.
- Inferred: `0x44` and `0x4c` are low words of the 8-byte registers at `0x40` (Bridge family: error command word) and
  `0x48` (link-layer control and status); the PROM writes `0` and `0x3e0` (after a read of each). Unknown: the PIC
  meaning of `0x48`.
- Inferred: `0xc4` is the low word of bus timeout at `0xc0`; `0x3ff` is the retry-count mask in the OpenBSD header.
- Inferred: `0x120` device-to-pin map; the kernel writes `0x6db6db`, three bits per device.
- Inferred: `0x284` and `0x28c` are low words of the even and odd response-buffer registers (`0x280`, `0x288`); the
  PROM writes `0x88889999` to each (nibble: valid 8, virtual channel 4, device number 0 to 3).
- Inferred: `0x10000` upward is the internal address-translation RAM; the kernel writes zero to every entry.
- Established: the instructions read do not test the result of any of these writes.

## 3. Node memory initialisation through the remote register window

- Established: the routine at `0x1fc66164` to `0x1fc66228` forms `0x9000000030000000 + (node << 33)` and, for
  i = 0 to 7, writes `0x2000` then `0x100` to `+8i` and `+0x40+8i`; it then enables refresh at hub offset `0x7a0000`
  (bit 63 and a threshold computed from the memory clock), waits, and writes `0x2b` to `+0x00..+0x38` and `0x29` to
  `+0x40..+0x78`. Forty-eight writes per node; the same on Fuel. The routine reads nothing from the window.
- Inferred: DDR SDRAM initialisation commands to DIMM positions. The order and values match the JEDEC sequence:
  extended mode register, mode register with DLL reset (bit 8, `0x100`), refresh on, operating mode register with CAS
  latency 2 (bits 6:4) and interleaved burst (bit 3), burst length field 3 for `0x2b` and 1 for `0x29`. The public SN1
  memory-directory header says refresh is off after reset and the first DIMM operation is a mode-register write.
- Unknown: the Bedrock meaning of each bit (the extended-mode select would sit in address bit 13) and why the two
  halves differ in burst length.

## 5. Failed configuration reads at a PIC

- Established: widgets `0xb` and `0xf` of a four-processor Tezro are the two PICs (see
  [../../../platforms/ip35/tezro-io-topology.md](../../../platforms/ip35/tezro-io-topology.md)). The failing reads are PCI configuration windows inside them: head 0
  at `0x20000 + (device + 1) * 0x1000` (`0x20000` is the reserved device 0), head 1 at `+0x800000`. They are
  empty-slot probes, not probes of empty widgets.
- Established: the PROM probe routine is at `0x1fc47d44` and the read is the load at `0x1fc47e58`. It writes `0x41` to
  the head's reset-interrupt-status low word, saves a fault-recovery context, reads, and on a fault clears the
  Bedrock processor-interface error records and reports the slot absent; if the read returns it tests status bit 11.
- Software expectation (PROM 6.210 disassembly): the `0x41` write sits inside its own fault guard (`0x1fc2c384` to `0x1fc2c388`); if that write faults the routine reports the head and gives up. The PROM probes function 1 of a device only when function 0 is present and bit 7 of its header-type byte is set (the read of configuration word `0x0c` at `0x1fc47c80`); the discovery loop then sets its function count to two (`0x1fc48188` to `0x1fc48198`), so functions 2 to 7 are never probed. An all-ones read has that bit set.
- Established: the kernel's guarded read `_badaddr_val` (IRIX 6.5.30 IP35 `0xc000000000077680`; its 4-byte load is at
  `0xc0000000000776fc`) sets a per-CPU no-fault marker, loads, stores the result and clears the marker; a fault
  leaves through the trap path. `pcibr_piomap_probe` (`0xc0000000000ac0a4`) disables the master-timeout enable,
  calls it, writes 64 to the interrupt-reset register and returns 1 when the probe failed.
- Inferred (no capture exists): an unclaimed
  configuration cycle ends in a PCI master timeout and the processor sees a bus error. The PROM probes with every
  error enable clear, so its "absent" answer comes from the fault. Both firmware paths accept a bus error; the PROM
  also accepts returned data with status bit 11 set.
- Unknown: the processor-side error record for a read to a widget that does not exist at all, and whether a
  read of an empty slot returns all ones instead of faulting. A configuration read of an empty slot followed by
  reads of the same head's `+0x104` and `+0x174` settles both.

### The PROM's configuration-record budget (read from PROM 6.210; nothing was run)

A model cannot enlarge the space the PROM has for component records. Its only lever is how many components the PROM is asked to
record, which is why an empty-slot read that returns data instead of faulting is costly (each empty device would be recorded).

- Established: the PROM stores the node's configuration-area directory entry from two constants, `0x30000` and `0x10000`
  (`0x1fc60710` to `0x1fc60718`, `lui 3`). That they are an offset and a size is inferred; the limit test uses only their sum.
- Established: the area is split into three heaps of fixed sizes `0x2100`, `0x6c00` and `0x5fa0` bytes (size table at
  `0x1fc54b54` to `0x1fc54ba4`). The second heap is halved (`0x1fc54d80` to `0x1fc54dd8`), leaving `0x3600` bytes for components.
- Established: a component costs `0xc0` bytes (`li 192` at `0x1fc5449c`) plus a 16-byte header. Inferred, by arithmetic only:
  `0x3600 / 0xd0` is 66.5, so a node holds at most 66 components. The allocator's exact bound test and any other draw on the same heap
  were not traced, so 66 is an upper bound.
- Consequence for a model (inferred): a configuration read of an empty slot that returns all ones, with status bit 11 clear, makes the
  PROM record two phantom components per empty device on every head, which can exhaust the budget on a four-processor Tezro with a
  second PIC. A fault on the read, which the PROM's guard takes as "absent", records none.
- Unknown: which status or error-view bit hardware sets for such a read. A model that sets error-view bit 11 always and status bit 11 only
  when its enable is set is an approximation taken from the register names, not evidence (see the paragraphs above).
