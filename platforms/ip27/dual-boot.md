# Origin 200 and 2000: can one PROM carry a big-endian and a little-endian build, and what remembers the choice

Question answered: on the Origin 200, Origin 2000 and Onyx2 node board (IP27, Hub), can firmware choose the byte order of the next reset, can one PROM
image carry both a big-endian build (for IRIX) and a little-endian build (for Windows NT), and what survives a reset that a boot selector could use.
The IP27 and IP35 boards share the record, the processor and the question, so the evidence is written once, in [IP35 dual boot](../ip35/dual-boot.md)
(the lane reading, the entry template, the flash-rewrite consequences). This page gives the IP27 specifics and links the rest: [reset mode
bits](../ip35/reset-mode-bits.md), [power and reset domains](power-and-reset-domains.md) (the reset-kind table and `0x81`), [PROM environment](prom-environment.md),
[node numbering](prom-node-numbering.md) and [byte order in shipped firmware](../../software/firmware/byte-order.md).

Sources, in addition to those pages: the IP27 PROM 6.156 payload (first doubleword and the record at `0x60`, read for this page), the public IRIX 6.5.7
the IP27 PROM source (flash and execute commands, build rules, reset entry), the flash-update command source for SN0 and the SN NVRAM header, the R10000 manual 2.0 and the
Origin200/2000 IP27 PROM Technical Reference Manual 108-0170-001. Nothing was run and no hardware was read.

Ratings: the six ratings of the emulator manual-page format (*established*, *observed*, *software expectation*, *inferred*, *approximation*, *unknown*). Nothing is
*observed* or an *approximation*. In the labels of [AGENTS.md](../../AGENTS.md), *established* is established, *software expectation* and *inferred* are
inferred, *unknown* is unknown.

## Short answers

| Question | Answer | Rating |
|---|---|---|
| Can firmware set the next reset's byte order? | Only by rewriting the node flash's mode word at `+0x64` (bit 15 clear) and taking a cold reset. In the 6.156 PROM the one writer that accepts a raw word is `powerflash`, an "engineering only" command that the 6.5.7 source lacks; the source's `flash` and `fflash` edit by mask and never touch the endianness field. | write path *established*; apply at the next cold reset *inferred*; a strap *unknown* |
| Which reset loads it? | Power-on and an AC cycle, established as cold. The controller's `rst` and the front reset button, the Hub's whole-node reset (`0x81` to the network-interface port reset register, which the POD `reset` command and IRIX restart store) are cold by the PROM's own expectation and reload by replay, by inference. The Hub soft reset and NMI keep the bits. | power-on, soft, NMI *established*; the rest *software expectation* for the entry, *inferred* for the reload |
| First instruction | `0xbfc00000`, physical `0x1fc00000`, from the node's flash through the Hub. 6.156 begins `j 0x1fc00800` and a `nop`. | *established* |
| Can both builds coexist? | In principle yes, by the same entry template as IP35, if the lane reading in that page holds for the Hub. The Hub's behaviour for a little-endian processor is not described anywhere held. | *inferred*; Hub lanes *unknown* |
| How does the stock PROM find out it is in the wrong order? | It does not; the only early check compares Config with the flash word (`0xb4` on a mismatch). | *established* |
| Per-boot choice | Each change is a flash rewrite plus a cold reset, as on IP35. The node flash is 1 MiB in 16 sectors, and the mode word is in the first. | *established* for the size; erase rule *inferred* |

## 1. Setting the next reset's byte order

1. Make a record with `ME` (bit 15) of the mode word clear. The 6.156 default `0x1211a785` becomes `0x12112785`; every table row and the source's 22
   definitions set the bit, so this word has to be typed (`powerflash`'s "Enter raw MIPS mode bits", stored unmasked at record `+4`, `0x1fc1cc5c` to
   `0x1fc1cc80`).
2. The record's checksum word at `+0x34` (flash `0x94`) absorbs the change, so that the PROM's byte sum stays zero: the change costs `0x80` modulo 256
   (arithmetic on the established rule; the 6.156 record sums to 104 and the whole payload to zero). `powerflash` zeroes the word and the record
   editor's tail recomputes it, and the source's flash command re-adjusts it (reset mode bits).
3. Flash a remote node: the commands refuse the local node, zero the target's CPU enables, erase the code sectors, program the image 256 bytes at a
   time with the record overlaid on `0x60` to `0xaf`, verify, set the CPU enables and send each CPU an NMI. The soft-reset store is compiled out in the
   source because a soft reset made memory unreliable.
4. Cold reset the node (power cycle, `rst`, the front reset button, or the Hub's whole-node reset). An NMI is not a reset and keeps the bits.

IRIX `flash` can flash its own node, forces `ME` to 1 under `-f` and `-F`, and otherwise copies the node's existing record, so an already-clear bit
survives an ordinary IRIX flash. It cannot clear one. *Established* (source). R12000 node boards (IP31) take the word from a table keyed by a 4-bit code in
the Hub's slot register, every row big-endian, so the clear-bit word would also have to come from the flash record. *Established* for the table
and the register; *inferred* that the record wins over the table on that board.

| Fact | Rating | Source |
|---|---|---|
| The record and the word, the `0xb4` check, `powerflash` and its raw prompt. | *established* | reset mode bits |
| No Hub register carries the mode word. | *established* as a name absence; an unnamed register *unknown* | reset mode bits, row 7 |
| The source says the board has no EAROM for the mode bits and keeps them in the flash image. | *established* as a statement; replay *inferred* | the IP27 PROM source (build rules) |
| Whether the controller (ELSC) or a board strap can override the word. | *unknown* | reset mode bits |

## 2. One image, two builds

The reset vector, the first words and the early check are the IP35 ones (`j` and `nop` at the vector; compare at `0x1fc00c80` to `0x1fc00ccc`), so the
[entry template and the two lane readings](../ip35/dual-boot.md#2-one-image-two-builds) apply. The IP27-specific points:

- **Vector table.** The first `0x60` bytes are `j` (or `jal`) and `nop` pairs (6.156 `0x1fc00000` to `0x1fc0005c`), each with a `nop` delay slot. A
  pair swapped in order runs as `nop` and then the jump, taking the first word of the next pair as its delay slot, which is another `nop`; the last pair,
  at `0x58`, takes the image word at `0x64` as its delay slot, which is the mode word: `0x1211a785` decodes as a `beq`, and a branch in a delay slot is
  not allowed. Under the lane-following reading nothing is swapped and none of this applies. *Inferred* from the instructions; the stock table was not built for it.
- **Two more binaries per build.** The CPU PROM is the 6.156 payload (908,752 bytes). The base I/O PROM (the IO6 monitor, loaded at `0x11c00000`) lives
  in the base I/O board's flash, 1 MiB, code only. A little-endian system needs a little-endian build of each, and a little-endian `sash` and kernel. The
  IO6 source already prints `BE` or `LE` from the compiler's byte-order macro (reset mode bits). *Established* for the macro; no little-endian image is
  held.
- **The memory path.** The Hub handles main memory and the processor interface; nothing held says how the Hub arranges a doubleword for a little-endian
  processor (reset mode bits, "Byte lanes into the node controller"). *Unknown*.
- **The system controller.** On the Origin 2000 the ELSC and on the Origin 200 the system controller sit on I2C. They reset and power the module and
  send NMI; no command is known that carries a mode bit. *Established*, bounded to the strings and handlers read.

## 3. What survives a reset

| Store | Holds | Power-off | Cold reset | Soft reset, NMI | Cleared by | Rating |
|---|---|---|---|---|---|---|
| Node boot flash (1 MiB, 16 sectors), record at `0x60` | the mode word, clocks, flash timing, the checksum adjust, a flash counter | kept | kept; word re-applied by replay | kept; word not re-applied | an erase of sector 0; an interrupted flash (the IRIX tool ignores an interrupt for that reason) | layout *established*; replay *inferred* |
| Node flash sectors 14 and 15 (`0xe0000` to `0xfffff`) | the node PROM's own variables and its message log | kept | kept | kept | the PROM's log handling; a code reflash does not reach them: the source's flasher erases sectors 0 to 13 only (mask `0x3fff`) and refuses an image over 14 sectors | contents and the erase range *established* (source) |
| Base I/O Timekeeper NVRAM (ST M48T35, 32 KiB), one per base I/O board | every ARCS variable, `console`, inventory, a restart block (8 bytes, not checksummed) | battery-backed | kept | kept | a bad checksum or revision byte (the IO6 PROM reinitialises to defaults), `resetenv`, battery loss | layout and clearing rule *established* ([PROM environment](prom-environment.md)) |
| Kernel restart marker: Hub processor-interface register at local offset `0x1000418` (the register's name is inferred) | a restart or reboot code (`0x0ead0030` or `0x0ead0040`) the kernel stores before a whole-Hub reset | cleared (reset value not known) | kept across a Hub reset by the PROM's own reliance; the PROM overwrites it later in start-up | kept | the PROM's overwrite; power-on | *software expectation*; reset value *unknown* |
| Module controller NVRAM (2 KiB, `scr` and `scw` commands) | not traced | kept (standby domain) | kept | kept | not known | *unknown* |
| Main memory | whatever a loaded program left | lost | the PROM redoes memory configuration and directory initialisation on each pass; whether contents survive is not stated | not stated | | *unknown* |

Reset kinds and which reload the mode word are in [the reset-kind table](power-and-reset-domains.md#reset-kinds-per-source-and-whether-the-mode-word-reloads);
they are not repeated here.

Consequences for a selector:

- **The flash word is the selector**, exactly as on IP35.
- **Two request channels exist that need no flash write.** Base I/O NVRAM can hold a byte; the header lists one for "whether to run the PROM big
  or little endian" at the offset it also gives to `nogui` (`0x467`, both defined as the byte after `sgilogo`), and nothing held reads it on these
  boards. The kernel-restart marker register survives the whole-node reset the kernel causes and is read by the PROM on its cold path; the low byte
  (`0x30` restart, `0x40` reboot) is not examined by the PROM. Either channel can carry a request to a build that is already running in the right
  order; neither can change the order by itself. *Established* for the layout and the PROM's read; use as a request channel is a design choice.
- **The marker register does not survive a power cycle**, and the PROM replaces its contents after reading it. A request in it has to be consumed in
  the first PROM pass.

## 4. Blockers and unknowns

"HW" marks what only a hardware run settles. No run is proposed here. The IP27 entries repeat or sharpen the ones in
[IP35 dual boot](../ip35/dual-boot.md#4-blockers-and-unknowns).

| Unknown or blocker | What would settle it | HW |
|---|---|---|
| Replay of the flash word at a cold reset against a strap; which chip does it | the Hub specification (not held), a node-board schematic, or a cold start with a changed word | yes |
| How the Hub delivers a flash or memory doubleword to a little-endian processor | the Hub specification, or a fetch by a little-endian processor | yes |
| Cold or soft entry after the controller's `rst`, the reset button and the Hub's whole-node reset | a trace of Status at the reset vector | yes |
| Whether the early `0xb4` arm halts the processor on silicon | a cold start with a wrong word | yes |
| Whether Config bit 15 can be written by software on R10000 and R12000 | the NEC VR10000 and VR12000 manuals (held) for a write mask; otherwise a write test | the manual: no |
| Flash part, command set and the sector holding the record | the part's data sheet from a board; the PROM's flasher routine | no |
| What the 6.156 `powerflash` command does beyond the raw prompt (grammar action not decoded) | read the command grammar tables | no |
| Whether IRIX or the PROM reads the NVRAM endian byte on these boards | the IRIX nvram code (no reader found by name search) | no |
| The R12000 board's source of the mode word (table row or flash record) | read `ip31_get_config` against the flash record path | no |
| Reset value and writability of the kernel-restart marker register | the Hub specification, or the PROM's first read on a cold path | no for the PROM read; yes for the reset value |
| Whether the module controller's NVRAM can hold a request byte | its command handlers (not read) | no |
| Capacity: the code area is 14 sectors of 64 KiB (917,504 bytes) and the stock 6.156 payload is 908,752 | two full builds do not fit; a thin little-endian build, or a way past the 14-sector limit, is needed | no |
