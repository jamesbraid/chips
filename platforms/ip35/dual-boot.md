# IP35 family: can one PROM carry a big-endian and a little-endian build, and what remembers the choice

Question answered: on the IP35 family node boards (Origin 300 and 350, Fuel, Tezro), can firmware choose the byte order of the next
reset, can one PROM image carry both a big-endian build (for IRIX) and a little-endian build (for Windows NT) and start the one that matches the
processor, and what survives a reset that a boot selector could use. This page adds only what the neighbouring pages do not say, and links them for
the evidence: [reset mode bits](reset-mode-bits.md) (the flash mode word at `+0x64`, `setmodebits`, the raw entry, the `0xb4` check, the byte sum and
the `+0x34` adjust), [IP27 power and reset domains](../ip27/power-and-reset-domains.md) (the reset-kind table and `0x81`), [boot flash](../../software/firmware/ip35/boot-flash.md),
[PROM environment](../../software/firmware/ip35/prom-environment.md) and [byte order in shipped firmware](../../software/firmware/byte-order.md). The Origin 200/2000 node board
(IP27) has its own page, [IP27 dual boot](../ip27/dual-boot.md); the lane analysis in section 2 applies to both and is written once, here.

Sources, in addition to those pages: the IP35 PROM 6.210 and 6.211 payloads (the first doublewords and the record at `0x60`, read for this page),
the IP27 PROM 6.156 payload, the MIPS R10000 Microprocessor User's Manual 2.0 (printed pp. 104, 163 to 166, 256 and 336), the public IRIX 6.5.7 header
the SN NVRAM header and the PROM environment page. Nothing was run and no hardware was read.

Ratings: the six ratings of the emulator manual-page format (*established*, *observed*, *software expectation*, *inferred*, *approximation*, *unknown*). Nothing is
*observed* or an *approximation* here: no capture of a little-endian node and no emulator behaviour is cited. In the labels of
[AGENTS.md](../../AGENTS.md), *established* is established, *software expectation* and *inferred* are inferred, *unknown* is unknown.

## Short answers

| Question | Answer | Rating |
|---|---|---|
| Can firmware set the next reset's byte order? | Only by rewriting the mode word in the node's boot flash (`+0x64`, bit 15 = 0 for little-endian) and then taking a cold reset. No Bedrock register carries the word. The stock PROM writes it only through its raw-entry prompt, from another node, by reflashing the whole code area. | write path *established*; that the next cold reset applies it *inferred* (replay); a strap *unknown* |
| Which reset loads it? | Power-on or an AC cycle; a Bedrock local reset that arrives as a cold entry (the kernel restart) is cold by inference; the L1's system reset is not read. A soft reset and NMI keep the latched bits. | power-on and soft/NMI *established*; the kernel restart *inferred*; the L1 reset *unknown* |
| Where is the first instruction fetched, and in which order? | `0xbfc00000`, physical `0x1fc00000`, served from the node's boot flash through the Bedrock. The first words of 6.210 and 6.211 are `j 0x1fc00400` and a `nop`. A little-endian processor takes the low half of each 64-bit SysAD transfer as the doubleword's first word. | vector *established*; lane placement for a flash doubleword *unknown* (two readings, section 2) |
| Can both builds coexist in one image? | Yes, if the first words are written so they execute correctly in both orders and in both lane readings. Section 2 gives a template. Nothing held shows it running. | *inferred* |
| How does the stock PROM find out it is in the wrong order? | It does not. Neither stock PROM tests `Config.BE`; the only early check compares Config with the flash word, which passes for a little-endian processor holding a little-endian word, and then the big-endian code goes on. | *established* as an absence in 6.210, 6.211 and, for IP27, 6.156 |
| Can the choice be per boot? | Not cheaply. The one flash word is the choice, so each change costs a flash rewrite and a cold reset; the direction big to little can be a program-only change and little to big needs an erase of the sector that holds the reset code. | the single word and the cold reset *established*/*inferred*; erase rule *inferred* from flash physics, part *unknown* |
| What can remember the choice? | The flash mode word is the choice. Base I/O NVRAM and the second flash part's log can hold a request; the L1 is a possible but unread store. | see section 3 |

## 1. Setting the next reset's byte order

The sequence the stock code supports, from [reset mode bits](reset-mode-bits.md#can-firmware-alone-make-the-next-reset-little-endian):

1. Build the 80-byte record for the node with the mode word's bit 15 cleared: the board word's default `0x5219a785` becomes `0x52192785`; the same
   for the node's own flash record or the EEPROM or table row. Board rows differ in other bits, so edit the node's own word, not a default.
2. Keep the byte sum of the image at zero. Toggling bit 15 changes the sum by `0x80` modulo 256 in either direction, so the `+0x34` word must absorb it
   (arithmetic on the established rule; both payloads read here sum to zero, the 6.210 record has `+0x34` zero).
3. Erase, program and verify the node's code area from another node. This is `setmodebits` on IP35 (raw word at the `MAGIC` prompt, stored unmasked at
   record `+4`; refuses the local node, and refuses class `0x4000`, the Fuel, with "Not implemented on IP34 platform"). IRIX `flash` can flash the local node
   but, in the IP27 source and by inference in the IP35 build, forces bit 15 to 1 in its configuration modes and copies the existing word otherwise, so it cannot
   set the bit.
4. Cold reset the node. The stock tool prints "reset required" and itself only restarts the processors by NMI and soft-reset stores, which keep the latched
   bits.

| Fact | Rating | Source |
|---|---|---|
| The record, the word at `+0x64`, the raw prompt and the Fuel refusal. | *established* | reset mode bits; PROM 6.210 handler `0x1fc202a8`, 6.211 `0x1fc202ac` |
| Bit 15 of the mode word is the processor's `MemEnd`, read at power-on and cold reset, kept by a soft reset. | *established* | R10000 manual pp. 160 to 165 |
| The Bedrock replays the flash word at a cold reset. | *inferred*; a strap *unknown* | reset mode bits, "Who loads the mode word at reset" |
| Software can write Config bit 15. | *unknown* (no shipped code tries; R12000, R14000 and R16000 manuals not held) | reset mode bits |
| The mode word is readable as `Config` after the restart and the early check accepts it. | *inferred* (under replay) | reset mode bits |
| Programming a bit from 1 to 0 needs no erase, and the reverse needs an erase of the sector holding `+0x60`. | *inferred* (standard flash behaviour; the part and its command set are *unknown*, [boot flash](../../software/firmware/ip35/boot-flash.md)) | boot flash |
| After the little-endian word is in place the node EEPROM's reference word still says big-endian; the PROM prints "CPU configuration values from board EEPROM/PSC did not match" after diagnostics and asks for a reflash. Whether that is fatal for boot is not read. | notice *established*; effect *unknown* | reset mode bits, [IP35 CPU configuration table](../../software/firmware/ip35/ip35-prom-cpu-config-table.md) |

## 2. One image, two builds

### The lane question

At the reset edge the node controller drives the mode word on the processor interface; then the processor fetches from `0xbfc00000`. A big-endian
R10000 takes the first word of a doubleword from SysAD bits 63:32 and the second from 31:0; a little-endian one the reverse (byte lane rule, R10000 manual
p. 104, which gives a byte example, the general rule being the manual's lane figure and so *inferred* here). What the Bedrock puts on the lanes for a boot-flash
read is not described anywhere held. Two readings:

- **Doubleword-invariant (the node controller returns the flash doubleword unchanged, whatever the processor's order).** A little-endian processor
  reads the image's words in pairs swapped: the word at its address *A* is the image word at *A* exclusive-or 4, bytes within each word reversed from
  its byte numbering. This is the reading consistent with what the registers show: no Bedrock register or name mentions byte order, and the sibling
  SN1 on little-endian Itanium puts its swizzling in a separate part (reset mode bits). *Inferred*.
- **Lane-following.** The controller delivers the word on the lane the processor asks for, and a little-endian processor reads the image word at *A*
  at address *A*. It needs the controller to know the processor's order; no such input was found. *Unknown*, not excluded.

The same ambiguity applies to every later read of flash, including the PROM's own look at the mode word: the stock check loads the word at `+0x64`
from the boot window with `lw`. Under the first reading a little-endian build must load it from `+0x60` (the pair is swapped), and the time constant from
`+0x64`. The hardware replay itself is not affected: it supplies the processor before any code runs, and by the record's layout it uses the low word of the
doubleword at `+0x60` (*inferred*).

### Template for the first words

Idempotent instructions repeated in both halves of a doubleword execute the same in either order; a branch whose delay slot and fall-through are
both harmless works in either. With image words `W0` to `W9` the first three doublewords can be:

| Doubleword | First word | Second word |
|---|---|---|
| D0 | `mfc0 t0,Config` | `mfc0 t0,Config` |
| D1 | `andi t0,t0,0x8000` | `andi t0,t0,0x8000` |
| D2 | `bnez t0,BE_ENTRY` | `nop` |
| D3 | `j LE_ENTRY` | `nop` |
| D4 | `nop` | `nop` |

A big-endian processor executes `W0` to `W5` and takes the branch; the delay slot is `W5`. A little-endian processor under the first reading executes
`W1`, `W0`, `W3`, `W2`, `W5`, then `W4` (not taken, delay slot `W7`), then `W6` (`j LE_ENTRY`, delay slot `W9`). Under the lane-following reading it
runs `W0` to `W7` in order. In both, `LE_ENTRY` is reached; what follows must be laid out for the reading in force. A cheap probe tells them apart
without an assumption: a little-endian load of a known pair in the image returns the word at `A` under one reading and `A` exclusive-or 4 under the
other. Derived by hand against the R10000's branch rules; not assembled, not run. *Inferred*.

Layout consequences, under the first reading:

- A little-endian build's flat image is stored with each 8-byte unit byte-reversed, so that its low word sits in the high half. *Inferred*.
- The 80-byte record at `0x60` to `0xaf` sits in the shared prefix and is read by the hardware, so it is common to both builds. Both builds read it in
  their own view (exclusive-or 4).
- The exception vectors at `0xbfc00200`, `0x280`, `0x300` and `0x380` need the same kind of stub, one per vector, because they are fetched before any
  build has set anything up.
- A node's flash is 2 MiB or less for the code (the flasher refuses larger); two builds of the CPU PROM, each with the nested base I/O monitor (the
  IP35 payload carries a second compressed segment of about 1.4 MB), are larger than one stock payload (1,476,264 bytes). Whether two fit, or whether
  the little-endian build is a thin loader, is a design choice; the capacity of the part is *unknown*. The base I/O monitor and `sash` are separate binaries and
  each needs a little-endian build as well.

### How the stock PROM finds out it is in the wrong order

It does not. The early check reads the flash word, writes it to Config, reads Config back and compares: a mismatch stores `0xb4` and starts to disable the
processor (what the disable does on silicon is *unknown*). It never tests bit 15 on its own. A node that latched a little-endian word would pass the check
and then execute big-endian code in the wrong lane order (first reading) or with every byte access reversed (second). No IP27, IO6 or IP35 image
tests it; the IP27 source has a helper that reads the bit and has no caller. *Established* for the images and the source (reset mode bits, "Evidence that
SGI ran these machines little-endian").

## 3. What survives a reset

| Store | Holds | Power-off | Cold reset | Soft reset, NMI | Cleared by | Rating |
|---|---|---|---|---|---|---|
| Boot flash, first part, record at `0x60` | the mode word, the clocks, the checksum adjust | kept | kept; word re-applied by replay | kept; word not re-applied | an erase of its sector; an interrupted flash leaves the node unable to boot (IRIX `flash` source for IP27; IP35 by inference) | layout *established*; the warning *established* for IP27; replay *inferred* |
| Boot flash, second part, blocks 30 and 31 (offset `0x9e0100` on) | the CPU PROM's own variables: `DisableA` to `DisableD`, `ConsoleDevice`, `LastModule`, and others as 64-byte records | kept | kept | kept | a reflash of those blocks, or the PROM's own clearing; a code-area reflash is not stated to touch it | contents *established*; survival of a code reflash *inferred* |
| Base I/O NVRAM (Fuel: IOC3 at +`0x80000`; Tezro and Origin 350: IOC4 on the IO9; I-brick: IOC3) | every ARCS variable, `console`, inventory | battery-backed, kept while the battery lasts | kept | kept | a bad checksum or revision byte (the monitor reinitialises to defaults); `resetenv`; battery loss | layout *established*; part *inferred* ([PROM environment](../../software/firmware/ip35/prom-environment.md)) |
| L1 controller | enable and disable of processors, the brick's own settings | runs from standby power while the module is switched on at the rear | kept | kept | not read | what the L1 stores for the host *unknown*; standby power *established* for the Origin 300 module (guide) |
| Node EEPROM text record | `HubModeBits`, `CpuCfg0Reg` to `CpuCfg3Reg`, clocks | kept | kept | kept | not written by any software read | contents *established*; whether the host can write it *unknown* |
| Main memory | whatever a loaded program left | lost | the PROM redoes memory configuration on every cold pass; whether contents survive is not stated | not stated | | *unknown* |

Reset kinds, from [IP27 reset kinds](../ip27/power-and-reset-domains.md#reset-kinds-per-source-and-whether-the-mode-word-reloads) and the IP35 PROM:

| Kind | Entry | Mode word re-applied | Rating |
|---|---|---|---|
| Power-on, AC or L1 power cycle | cold | yes | *established* for power-on; replay *inferred* |
| Kernel restart and PROM reboot: stores 1 and then 6 to the network interface's reset-enable and port reset registers (a local Bedrock reset and a warm reset over the link) | the PROM's marker path expects cold | yes by replay | entry *inferred*; replay *inferred* |
| L1 system reset (the request the IRIX kernel sends when its `reboot_on_panic` word is 2; the image value is -1) | not read | not read | *unknown* |
| PROM `softreset` (store 1 to node `+0x1e04018`) and the flash tool's restart (CPU enables, then NMI) | soft or NMI | no | *established* for the store; *software expectation* for the entry |
| NMI | NMI | no | *established* |

Consequences for a selector:

- **The flash word is the selector, and a running build can only read it, not apply it.** The order is latched before any code runs. A boot menu that
  switches OS therefore does: write the word (and `+0x34`), cold reset. It must not use a soft reset or NMI for the last step.
- **A one-shot request can live in base I/O NVRAM, but only a build already running in the right order can read it.** The monitor reaches NVRAM after
  it has found the I/O adapter, well after the order is fixed. NVRAM has one byte named for exactly this: the shipped header lists "whether to run the
  PROM big or little endian". It sits at the offset the header also gives to `nogui`, `0x467`, since both are defined as the byte after `sgilogo`;
  nothing held reads it on these boards (reset mode bits). A selector that borrowed it would also set `nogui`. *Established* for the arithmetic;
  the byte's use is a design choice.
- **The second flash part's log is reachable before the I/O adapter is found**, so an early build could read a request there. The records are 64
  bytes of text with a type byte; whether the PROM keeps or drops a record type it does not know is *unknown*.
- **A reflash of the code area is the dangerous step.** The stock flasher refuses the local node on IP27 and IP35 for that reason; only IRIX can flash
  its own node, and IRIX cannot clear bit 15 (section 1). A dual PROM that wants to switch itself needs its own flash routine, and the part's command set
  is not documented here. *Unknown*.

## 4. Blockers and unknowns

"HW" marks what only a hardware run settles. No run is proposed here.

| Unknown or blocker | What would settle it | HW |
|---|---|---|
| Replay of the flash word at a cold reset, against a strap | the Bedrock specification, a node-board schematic, or a cold start with a changed word | yes |
| Whether the Bedrock delivers a flash doubleword unchanged to a little-endian processor (section 2) | the Bedrock specification, or an instruction fetch by a little-endian processor | yes |
| Whether Config bit 15 is software-writable on R10000, R12000, R14000 and R16000 | the R14000 and R16000 manuals; otherwise a write-and-read test | the manual: no |
| Whether the early `0xb4` arm halts the processor (the global pointer is unset at the call) | a cold start with a wrong word | yes |
| Flash part, command set, sector map, and the erase unit holding `+0x60` | the part's data sheet from a board, or the PROM's own flash routine (6.210 `0x1fc1ef10`, not read in full here) | the routine: no |
| Whether a mismatch with the node EEPROM's `CpuCfg0Reg` is fatal | read the code after the "did not match" notice (the base I/O image nested in the payload) | no |
| What `HubModeBits` configures | the code that parses the EEPROM text record's later keys, or the IRIX `flash` routine that composes it | no |
| Whether the L1's system reset, `reset` and `power up, hold reset` give a cold or soft entry | a trace of Status at the reset vector after each | yes |
| Whether the R10000 requests a doubleword, a word or a block for an uncached instruction fetch, and so which lane rule the Bedrock sees | the R10000 manual's system-interface chapter, not searched in full | no |
| Whether the processor's other bits (clock, cache size, the R12000's bit 24) in a little-endian word are unaffected by the node-board row | the node's own record | no |
| What the L1 keeps for the host and whether it can hold a request byte | read the L1 request handlers (1.44.0 image) | no |
| Capacity of the node flash for two builds and the nested base I/O monitor | the part's size from the board; the stock payload is 1.48 MB | no |
| Fuel: no `setmodebits`; whether the Fuel's PROM has any other way to reach the record | the 6.211 handler path for class `0x4000` | no |
