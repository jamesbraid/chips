# IP20 audio: the ring protocol between the IRIX driver and the DSP microcode

The IRIX audio driver and `hdsp.lod`, the microcode it loads into the DSP, talk through two small ring buffers in host memory and
a handshake register. This page records the word layouts, who updates which index, and when the DSP interrupts the host. The
register-level view of the same traffic (DMA, interrupt block, HAL1) is on [the microcode page](audio-microcode.md); the host side of
boot and the PROM are on [the audio platform page](audio.md). Labels as in [AGENTS.md](../../AGENTS.md).

**Basis.** Everything here is a **software expectation**: what two shipped programs do to each other. It says nothing about what the
HPC1 does beyond what those programs rely on. Tags: **[6.5 indigo_dd]** the IRIX 6.5 `indigo_dd.o` (an ELF object with its symbol table;
disassembled with a MIPS decoder and its relocations applied, not Ghidra); **[5.3 hdsp]** the IRIX 5.3 `hdsp.o` (ECOFF, same method);
**[lod]** the microcode `hdsp.lod`, decoded with the DSP56300-family disassembler in the shared tooling and read against the DSP56001
manual. Every reading is one reader with one toolchain. *Established* below means "read in the whole function and checked against a second
use in the same program", not that the HPC1 was observed. A caution for anyone re-reading the microcode with that decoder: it prints
`move #$08,x1`, but on the DSP56001 an 8-bit immediate moved into X0, X1, Y0, Y1, A or B is a signed fraction, so X1 receives `$080000`
(DSP56001 manual, section 7.2.5.3.3); the microcode's address arithmetic depends on it.

## Rings and their ids

| DSP ring id | Direction | Host size | Role |
|---|---|---|---|
| 0 | host to DSP (`HRB_FROMMIPS`) | 301 words | commands |
| 1 | DSP to host (`HRB_TOMIPS`) | 21 words | replies |
| 2 to 5 | either | per ring, set by the client | sample rings, at most four |

The ids are the microcode's. The host driver's own ring number (`rbnum`, its slot in `hrbtab`) is a different thing; the microcode only echoes
it. The host learns a sample ring's DSP id from the reply to the command that creates it. The two control rings are created by the driver
at activation (`dsp_activate` in `indigo_dd`, ioctl 1 in `hdsp.o`) with the sizes in the header `hdsp_kern.h` (`CMDBUFSIZE` 300 and
`REPLYBUFSIZE` 20, each plus one location). **Established [6.5 indigo_dd] [5.3 hdsp]**; **[lod]** for the ids (the descriptors at `y:$c400`,
`y:$c514`, `y:$c628`, `y:$c73f`, `y:$c856`, `y:$c96d` hold ids 0 to 5).

## Layout in host memory

Each ring has a four-word header: head, tail, interrupt request, fill point (`rbheader_t` in the shipped header `hdsp.h`). Every
word is a 32-bit host word; the DSP reads and writes only its low 24 bits and writes zero above them. Indices count ring locations,
zero to size minus one, and one location is never filled: the ring is empty when head equals tail and full when tail plus one wraps to head.
**Established [6.5 indigo_dd]** (`hrb_write_unfolded` and `hrb_read_unfolded` compute free space as head minus tail minus one, modulo the size).

- A location carries one DSP word in its low 24 bits ("unfolded"). The folded format (two DSP words per host word, `HRB_FOLDED` in `hdsp.h`)
  is never selected by either control ring or by any command the shipped drivers send; the microcode copies the format flag word of the
  acquire command into the ring descriptor and never tests it (the descriptor's shift of 2 is fixed in all six initial descriptors). Packing
  of a folded word is therefore **unknown**.
- For the two control rings the data follows the header directly: the DSP forms the data address as the header address plus 16. For a
  sample ring the header and the data are separate and the acquire command gives both addresses.
- The driver fills in `head = tail = 0`, `intreq = 0` and `fillpt = 200` (decimal) on both control rings at activation. **Established [6.5 indigo_dd]**
  (`dsp_activate`, stores of 0 and `0xc8`).

### Who moves which index

- **Producer** writes the data, then stores the new tail. **Consumer** reads data, then stores the new head. For the command ring the host
  is producer; for the reply ring the DSP is. **Established [6.5 indigo_dd]** for the host and **[lod]** for the DSP.
- The DSP never touches host memory directly. It fetches the four header words by a DMA into SRAM (`y:$c151` to `$c154`), computes the
  words available, and moves data by DMA between host memory and a private circular buffer in SRAM (for ring 0, `y:$cc00` to `$cd2b`, 300 words;
  for ring 1, `y:$cd40` to `$cd57`; for a sample ring 512 words at `y:$ce00`, `$d000`, `$d200`, `$d400`). It updates the host's copy of
  its own index with a one-word DMA from the descriptor field that holds it: **head** (header word 0) for a ring the host fills, **tail**
  (header word 1) for a ring the DSP fills. The tail update uses the header's low 16 address bits plus 4 with no carry into the upper half.
  A single transfer never crosses the end of the host ring, the end of the private buffer, or a 4096-byte page of host memory.
  **Inferred [lod]** (decoded `p:$e1c9` to `$e53d`; not run).
- **Interrupt request** (`intreq`, header word 2): the host stores 1 when it is about to sleep waiting for space (writer) or data (reader),
  and the host interrupt routine stores 0 when it wakes the sleeper. **Established [6.5 indigo_dd]** (`hrb_write_unfolded`, `hrb_read_unfolded`,
  `hdspintr`).
- **Fill point** (`fillpt`, header word 3) and the interrupt rule. Re-checked on 2026-11-26 against the microcode, the 6.5 drivers and the 5.3 driver, one reader per source, not against the guest run.
  The rule, in both directions: define the **measure** as the part of the ring the DSP still has to work through, that is the words the host has queued and the DSP has not yet fetched for a ring
  the host fills, and the free space in the host ring (head minus tail minus one, modulo the ring size, counting the DSP's own producer index) for a ring the DSP fills. The DSP raises the interrupt
  (queues the ring id for the handshake register, below) when `intreq` is not zero and the measure is below `fillpt`. It never writes `intreq`; the host clears it.
  - **DSP side [lod], established.** Four places do the test, each reading `intreq` (y:$c153) then `fillpt` (y:$c154) from the fetched header and comparing with the measure: after a header fetch of a ring the host
    fills when nothing is queued (p:$e24a to $e259, measure in y:$c142) and when the fetched amount is used up at the end of a data transfer (p:$e4d9 to $e4e5); the same two for a ring the DSP fills (p:$e30f to $e31b and
    p:$e514 to $e520, measure in y:$c141). Each is `cmp b,a` then `jge` past the interrupt, so the interrupt is taken only when the measure is below `fillpt`, and each loads the ring id from descriptor word 6 into the
    queueing routine at p:$e56e. The end-of-transfer sites subtract the words just moved (y:$c147) first. A zero `intreq` skips the test.
  - **Host side [6.5 indigo_dd] [6.5 kdsp_di] [5.3 hdsp], established.** The writer (`hrb_write_unfolded`) and reader (`hrb_read_unfolded`) compute their free or available count from head and tail, and when it
    is too small they set the sleep flag and store 1 to `intreq` (header word 2) and sleep. The control-ring interrupt routine (`hdspintr` in both drivers; `hrb_kernel_isr` and `hrb_user_isr` in 5.3) clears the sleep flag,
    stores 0 to `intreq` and wakes the sleeper when the handshake value equals the ring's DSP id; any other value below 30 is ignored (the 6.5 routine compares only the two control rings; sample rings are not woken by
    the interrupt but by the kdsp timer callback, which for every ring with `intreq` set applies the same comparison against `fillpt`, clears `intreq` and flags the ring for wakeup: `kdsp_timercallback`). The poll entry
    points (`kdsppoll`, `hdsppoll`) call a ring ready when the same measure is below `fillpt`, and otherwise store 1 to `intreq` so the next DSP interrupt wakes the poller: queued words for a ring the host
    fills (a writer wants room), free space for a ring the DSP fills.
  - So both ends use one predicate and `fillpt` is a threshold on the same measure; the host sets `intreq` and `fillpt`, the DSP reads them, the host clears `intreq`. With `fillpt` 200 the reply ring
    (21 locations, so at most 20 free) interrupts whenever `intreq` is set; the command ring interrupts once fewer than 200 of its words are queued, so a host sleeping on a full command ring is woken after the DSP has
    drained it below that.
  - Not checked: that the DSP's measure counts the same locations as the host's (the host subtracts a per-port slack, `+0x160` in the port record, whose value was not extracted); a test with an unusually small `fillpt`
    on a sample ring would settle an off-by-one. Grade **established** for the rule and the direction of each comparison; the one-location slack is **inferred**.
- The interrupt is a store of the DSP ring id into the handshake transmit register (`y:$ffe6`, host `+0x198`). The microcode keeps a 100-entry
  queue of pending ids (read and write pointers `y:$c181` and `$c182`, entries from `y:$c200`) because the register holds one id until the host reads it; the read raises DSP interrupt bit 5, which
  sends the next queued id (`p:$e5b1`, `$e56e`). The host routine (`hdspintr`) treats a value below 30 as a ring id and walks its rings for
  the one whose stored DSP id matches; a value of 30 or more is the microcode's "alive" word. **Established [6.5 indigo_dd]** for the host,
  **[lod]** for the queue.

## Words in the control rings

Every command starts with its total length in words, counting the length word, then the command number. Every reply starts the same way.
The microcode reads a command into `y:$c008` onward and dispatches through a table at `y:$d62e` indexed by the command number.

| Cmd | Sent by | Command words | Reply words | Notes |
|---|---|---|---|---|
| 0 | nobody | 0, 0 | none | no operation |
| 1 | nobody | length, 1, ... | the whole command echoed | |
| 2 | nobody | 2, 2 | the command's own length word, 2, then a 48-bit count as two words | four words under a length word that does not count them; the count is the pair at `l:$b02a`, kept by the timer interrupt (inferred) |
| 3 | nobody | 2, 3 | the command's own length word, 3, `y:$c000` | the HPC1 counter increments per 10,000 DSP instruction cycles, measured at start-up |
| 4 acquire sample ring | driver | see below | 5, 4, rbnum, status, DSP ring id | status 0 ok, 1 command shorter than 10 words, 2 all four rings busy |
| 5 free sample ring | driver | 4, 5, rbnum, DSP ring id | 4, 5, rbnum, status | status 0 ok, 1 length not 4, 2 no ring with that id |
| 6 change sample ring | nobody | even length of at least 4, 6, rbnum, DSP ring id, then pairs | declares length 4 but carries five words: 4, 6, rbnum, DSP ring id, status | every selector is ignored |
| 7 change parameters | driver | 3 plus 2n, 7, 0, then n pairs of selector and value | 4, 7, rbnum, status | status 1 if the length is even or under 3, else 0 |

**Established [lod]** for the handlers; **[6.5 indigo_dd] [5.3 hdsp]** for the senders (only commands 4, 5 and 7 are ever built by the shipped
drivers; the 5.3 object builds the same three). Replies to commands 2, 3 and 6 declare a length that does not match the words written; nothing shipped sends those commands, so it is
unobserved.

**Command 4, as the 6.5 driver builds it** (`dsp_start_dma`, ten words): length 10, command 4, `rbnum`, the ring's size in locations, a
direction word (1 if the host fills the ring), the high then low 16 bits of the physical address of the ring header, the low 12 bits of
the physical address of the data, the data's physical page number (address shifted right 12), and a zero. The 5.3 driver builds the same words
but sends one page number for every 4 KB page the data covers, so its length is 8 plus the page count (a ring that fits one page would send 9 words, which the microcode's
minimum of 10 refuses with status 1; whether such rings occur is **unknown**). The microcode copies the words from
index 8 on into the descriptor as a page list and moves to the next list entry whenever the in-page offset reaches 4096. A 6.5 ring that
crossed a page would therefore continue at page 0 (the trailing zero): either such rings do not occur or the case is never reached.
**Established** for the word layout, **inferred** for the page-list reading.

**Command 7 selectors** (`y:$d650` table). These are the old-style parameter numbers of `hdsp.h`, with the effect the handler has.

| Selector | `hdsp.h` name | Effect in the microcode | HAL1 register written |
|---|---|---|---|
| 0 | `HDSP_INPUT_SOURCE` (0 line, 1 mic, 2 digital) | analogue sources set the input-select bits of register 0; digital sets the receiver go bit of register 2, disables the ADC (register 9) and may set register 10 | 0, 1, 2, 9, 10 |
| 1 | left input attenuation | `(value & 0xfc) \| (stored select bits)` | 0 |
| 2 | right input attenuation | `value & 0xfc` | 1 |
| 3 | input rate | register 9 gets `(value & 0x7e) \| 1` unless the value is 1 or the digital input is active; the channel-status sample-rate code is refreshed | 9, 10 now; 11 and 12 later |
| 4 | output rate | register 10 gets `(value & 0x7e) \| 1`; the value 1 (follow the input rate) uses the input rate, or `0x0c` (so `0x0d` is written) when the digital input is active | 10; 11 and 12 later |
| 5 and 6 | left and right speaker gain | the value is the target of a stepped ramp (a table at `y:$d662`) written to the converter at `y:$fffc` or `$fffd` | none |
| 7 to 11 | counts, unused | ignored | none |
| 12 | monitor control | stored at `x:$c018`, sets a flag | none |
| 13 and 14 | monitor attenuation | stored at `x:$c030` and `$c031` | none |

**Established [lod]**; the register numbers are those of [HAL1](../../devices/hal1/README.md). The rate value passed in selectors 3 and 4 is
the `HDSP_RATE_*` value of `hdsp.h`, whose bit fields are exactly the rate fields of HAL1 registers 9 and 10, so the register layouts in
the HAL1 page are cross-confirmed by the header.

## SRAM words the driver writes before running the DSP

`dsp_activate` and `hdspioctl` store these in the SRAM window before the run store (host word, DSP address `y:$8000` plus the word number):
word 0 and 1 the low and high 16 bits of the command ring header's physical address, word 2 its size, words 3 to 5 the same triple for the reply
ring, word `0x18` zero, words `0x30` and `0x31` the value `0x7fffff`. **Established [6.5 indigo_dd] [5.3 hdsp]**. The microcode copies the six
words into its ring descriptors at start-up and forms, from each address, a page number (address shifted right 12) and an in-page offset
for the data (low 12 bits plus 16). Words `0x30` and `0x31` are the monitor attenuation words named in `hdsp_kern.h`; the microcode's
monitor attenuation variables are `x:$c030` and `$c031`. The address mapping of the window is in [the audio platform page](audio.md#sram-layout-established-points-inferred-rule).

## What a model must do

- To run the real microcode, only the DMA, handshake and interrupt behaviour on [the microcode page](audio-microcode.md) is needed; this
  protocol then follows from the program.
- To stand in for the microcode, answer commands 4, 5 and 7 as above, honour head, tail, `intreq` and `fillpt` on both control rings, and
  interrupt with the ring id; a command with no reply leaves the sender asleep with no timeout.
- Discriminating checks: a command 7 with an even length gets status 1; the reply to command 4 carries a ring id from 2 to 5 and a fifth
  command while four rings are busy gets status 2; with `intreq` clear no interrupt is raised however low the fill is.
