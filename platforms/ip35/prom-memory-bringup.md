# IP35 PROM 6.210: the order of everything written to the memory controller before bank 0 is used, with the waits

Question. What is the shortest register sequence that makes bank 0 answer on an IP53 node, and which registers does the
boot PROM write around the memory configuration word (`+0x780008`) before it uses RAM, with the waits between the writes?
This page orders and completes what [prom-md-config.md](prom-md-config.md) (every store to the word),
[ip35-prom-memory-bank-config.md](../../questions/ip35-prom-memory-bank-config.md) (decode, probe, sizes),
[ip35-boot-probe-registers.md](../../questions/ip35-boot-probe-registers.md) (the SDRAM command window) and
[hub-bedrock-config-write-timing.md](../../questions/hub-bedrock-config-write-timing.md) (ordering around the word) record
separately. It repeats their facts only to place them in the sequence.

Method: Capstone disassembly of the shipped IP35 CPU PROM, SGI Version 6.210 built Aug 26 2004 (unpacked segment
sha256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`, load address `0xc00000001fc00000`; addresses are image
addresses). The memory configuration routine (`0x1fc660b8`), the refresh adjustment (`0x1fc2d044`), the DIMM scan's
register routine (`0x1fc309cc`), the ECC step in the main routine (`0x1fc69d48` to `0x1fc69e14`), the main routine's call list from its
start to the memory step, the hub initialisation routine (`0x1fc676c8`) and the delay routines were read in full. Every
store whose base is one of the memory controller's table words (`+0x1f80000`, `+0x1f90000`, `+0x1fa0000`, `+0x1fc0000`,
`+0x1fe0000` and the `+0x17c0000` and `+0x17e0000` local forms) was found with a register-tracking scan over the whole image and
each site was classified by hand. 6.211 (built Jan 25 2008, from IRIX 6.5.30 patch 7208; payload sha256 `25f60c7f0bae9cf32611e04205b7d0c8cf08adfddbfc1bfe433facd95b5ce271`)
was compared routine by routine against 6.210 with addresses normalised: the memory configuration routine, the refresh
adjustment, the DIMM scan driver and register routine, the microsecond delay, the hub initialisation routine, the main routine up to
`0x1fc6b4f4`, the quick bank test and the flash-timing block at `0x1fc00b00`. Every instruction is the same in both builds. Only call
targets and string-table offsets differ, because code after the reset vector moved: the memory routine is at `0x1fc660b0`, the refresh
adjustment at `0x1fc2d048`, the DIMM scan driver at `0x1fc2d528`, the register routine at `0x1fc309d0`, the delay at `0x1fc6b78c`, the
hub initialisation at `0x1fc676c0`, the main routine at `0x1fc698ec` and the quick bank test at `0x1fc56e90`. So every constant,
store and wait below holds for both builds. Not read: the body of the memory test, the restore after the quick bank test, and
whether the PROM's first read or write of data RAM comes before or after the quick bank test. Register names are the public
header's, as in [devices/bedrock_md/registers.md](../../devices/bedrock_md/registers.md). Nothing was run.

## Answer

1. **The PROM never brings up bank 0 alone, and no source says which of its steps are required. Established (code) and unknown
   (requirement).** Every boot configures all eight banks the same way: test layout, probes, final layout. The sequence below is
   what the PROM does, in order. A shorter sequence is a hypothesis; nothing in the PROM, the kernel or a held document states
   that any step can be dropped.
2. **What the PROM does, in order. Established.**

| # | Register or window | Value and site | Role | Grade |
|---|---|---|---|---|
| 0 | junk bus timing `+0x7a0008`, flash and UART fields | read, merge two flash-configuration words, write (`0x1fc00b40` to `0x1fc00b98`), before any memory step | flash access time, not RAM | established for the access; the role is inferred from the field names |
| 1 | performance select and counters `+0x790000`, `+0x8`, `+0x10`, `+0x18` | zero (`0x1fc699c4` to `0x1fc699e4`), start of the main routine; `+0x790010` doubles as the PROM's lock word | clears state; not memory | established; role inferred |
| 2 | **delays**: a 500-count spin, then 2000 units of the microsecond delay (`0x1fc69a08`, `0x1fc69a30`) | before the node-number, router and I/O steps | none shown | established |
| 3 | **ECC enable**: data ECC ignore `+0x7e0000` bit 0 and directory ECC ignore `+0x7c0000` bit 1 | both cleared (`0x1fc69e08`, `0x1fc69e14`), by the elected processor only, unless the flash configuration word at boot space `+0x88` is zero; then both are left set and the PROM prints that ECC is disabled as requested in the configuration | ECC on before any DRAM is touched; the two ignore bits' reset values are 1 and 2 | established |
| 4 | boot space `+0x78`: the Bedrock clock in Hz | read in the delay slot of the call (`0x1fc6a3a8`, call at `0x1fc6a3a4`) and passed to the memory routine as its third argument; two other callers exist (`0x1fc2d97c` reads the same word for node 0; `0x1fc57c60` passes a node number and a loaded word, not traced) | refresh arithmetic | established |
| 5 | "Configuring memory": per-socket DIMM records | for each of eight sockets (`0x1fc66128` to `0x1fc66164`) fetch a 256-byte record through the system-controller client (`0x1fc2d8cc`, which calls the L1 client and the board-records reader), skip it if byte `0x40` is `0xff`, accept it if the byte sum of its first 63 bytes, modulo 256, equals byte `0x3f` (`0x1fc2d89c`); builds a mask of usable sockets | which sockets exist, and the width question the register header says only the system controller can answer | established for the code; "L1 carries the SPD" is inferred from the callee names |
| 6 | **DDR initialisation commands**: window at `0x9000000030000000 + (node << 33)` | for i = 0 to 7: `0x2000` then `0x100` to `+8i`, and `0x2000` then `0x100` to `+0x40 + 8i` (thirty-two stores to sixteen distinct offsets, `0x1fc66194` to `0x1fc661a8`) | extended-mode and mode-register-with-DLL-reset commands, by the JEDEC pattern | established for the stores; the meaning is inferred (earlier page) |
| 7 | **refresh control** `+0x7a0000` | `7810 * clock_Hz / 1,000,000,000`, ORed with bit 63 (`0x1fc6620c`, delay slot of the call below): a 7.81 microsecond interval in Bedrock clocks (1562 at 200 MHz) and the enable bit | enables refresh, whose reset state is off | established for the value; "7.81 microsecond" is inferred from the formula |
| 8 | **wait** | the microsecond delay called with 78 (`0x1fc66208`) straight after the refresh store | time for refresh and the DLL before the next commands | established |
| 9 | DDR commands, second batch | `0x2b` to `+0x00` to `+0x38` and `0x29` to `+0x40` to `+0x78` (`0x1fc66214` to `0x1fc66228`) | operating mode register, CAS latency 2 and interleaved burst, burst length 8 then 2 (earlier page) | established; meaning inferred |
| 10 | RAS-to-CAS: promlog variable `MemCfgRCD3` | if present, a warning and bit 60 of the default word | the only variable that changes this word's static fields | established |
| 11 | **DIMM scan**: memory configuration `+0x780008` and the self-test registers `+0x7a0030` to `+0x7a0048` | eight or more stores of a single-bank word (`0x1fc2d668`), each followed by a command at `+0x38`, start at `+0x30`, a poll of `+0x48` bit 1 for done with a deadline of 625,000 units, data at `+0x40` (`0x1fc309cc`); then the original word restored (`0x1fc2d754`), with bits 58:56 set to 7 (`0x1fc2d574`) | probes which banks and DIMM types exist. The PROM treats `+0x7a0030..48` as a command, start, status and data interface; the header names them self-test control, data, error address and status, so the PROM's use is a reading of offsets only (**inferred**) | established for the sequence; inferred for the role |
| 12 | **test layout**: memory configuration, default word D | all eight banks enabled at code 5 (1 GiB), bits 58:56 = 7, bit 61, bit 60 if the variable is set; swap bits kept (`0x1fc6647c`) | gives the size probe addresses to work in | established |
| 13 | directory configuration `+0x7c0000` | value read earlier, ORed with 3 (premium format and ignore directory ECC) (`0x1fc664b8`) | probes run without directory ECC | established |
| 14 | eight size probes | directory-carrier writes and reads at 64 MiB steps, no data-RAM access (the probe page); **no delay and no `sync` between the stores in rows 12 and 13 and the first probe** | sizes each bank | established |
| 15 | **final layout**: memory configuration, word F | per-bank enables and sizes from the probes (`0x1fc666a8`) | the layout everything later sees | established |
| 16 | directory configuration | the value from row 13 with bit 1 cleared, bit 0 set or cleared by the premium or standard outcome (`0x1fc666b0`, earlier page) | directory ECC back on, format chosen | established |
| 17 | **refresh control again**, `+0x7a0000`, by `0x1fc2d044` | unless a populated lane holds a 1 GiB bank, or a 512 MiB bank whose lane flag (bit `8l+3`) is clear, the interval is doubled to 15.62 microseconds (`15620 * clock / 1e9`) | relaxes refresh for smaller DIMMs | established for the code; the reading of the lane flag as DRAM width is the register header's, and the PROM's own text calls it premium or standard, so it is **inferred** |
| 18 | quick bank test: data ECC ignore `+0x7e0000` set to 1 and directory ECC ignore `+0x7c0000` bit 1 set, both saved and restored (`0x1fc56f50`, `0x1fc56f6c`) | around the first test of each bank | writes to RAM with ECC checking off | established for the stores; "first data access" is inferred |
| 19 | bank-swap (bits 33:32), failed-bank disables | see [prom-md-config.md](prom-md-config.md); none on a clean boot with bank 0 good | | established |

   **The "Hub-special write at `0x0` of value `0x2000`" (an emulator log line, reported as 48 per boot on a Tezro or Fuel).** It is not a Hub register. It is a store into the memory-command window: the node window at `0x9000000030000000 + (node << 33)` is the memory-command window, offset `0x0` is the first command slot, and `0x2000` is the extended-mode-register command (the next store to the same offset is `0x100`, the mode-register command with DLL reset). Counts per node, from the row 6 and row 9 loops (established for the stores, `0x1fc66194` to `0x1fc661a8` and `0x1fc66214` to `0x1fc66228`): row 6 runs eight passes of four stores, so thirty-two stores over sixteen distinct offsets (`0x00` to `0x78` in steps of 8), sixteen carrying `0x2000` and sixteen carrying `0x100`; row 9 adds sixteen more (`0x2b` and `0x29`) to the same sixteen offsets. That is 48 stores per node, and exactly one of them is `0x2000` at offset `0x0`. So 48 matches the total window stores of one node, not the count of `0x2000`-at-`0x0` stores, which is one per node; the table's "sixteen doublewords" in row 6 means sixteen distinct offsets, each stored twice. What the emulator's log line counts is not settled here; a per-store log of one boot would settle it. Nothing is read back, so a sink that accepts the stores is enough. The meaning of the commands is inferred. IRIX 6.5.30 was not shown to issue them. The Origin 2000 PROM also stores `0x2000` into the processor interface's CRB scale-factor register (`+0x38`), an unrelated register.

   **Which SPD bytes the PROM reads (established, PROM 6.210; re-read for this page).** A socket's 256-byte record counts as a DIMM
   when its read succeeds, byte `0x40` is not `0xff` and byte `0x3f` equals the sum of bytes 0 to 62 modulo 256 (`0x1fc2d89c` to
   `0x1fc2d8c8`); a reply of 3 from the client call makes the PROM store `0xff` to byte `0x40` (`0x1fc2d90c` to `0x1fc2d91c`). Byte 13
   (`0x1fc66358`) is compared with 4, 8 and 16: 4 marks the pair as four-bit-wide devices and 8 or 16 as not, other values are ignored, and
   the marks are kept per pair in a four-entry array (`0x1fc6635c` to `0x1fc663b8`; the disagreement case, which leaves the pair
   undecided, was followed only in outline). Byte 31 (`0x1fc2d13c` to `0x1fc2d188`) maps `0x10`, `0x20`, `0x40`, `0x80` and `0x01` to size
   codes 1, 2, 3, 4 and 5 and anything else to 0; it is read only when the address-pattern probe of rows 11 to 14 finds nothing for the bank
   (that conditional use is from the caller's shape, **inferred**). No other SPD byte was seen to be tested: not the memory type in byte 2, the
   timing bytes or bytes 65 to 127. A model's SPD image therefore needs bytes 0 to 62 to sum to byte 63, byte `0x40` anything but `0xff`,
   byte 13 equal to 4, 8 or 16, and byte 31 one of the five size values for a bank the probe cannot size.

   Other Bedrock blocks the PROM writes before this step, for completeness (none is the memory controller): the hub
   initialisation routine (`0x1fc676c8`) zeroes the local block's revision and scratch words and the network interface's reset and
   timeout registers and writes the crossbar's and I/O interface's reset-time values; the processor interface's cached-alias
   size is set to 1 at `0x1fc009ac`. See the timing page for these.
3. **Waits and ordering. Established for the code, unknown for what the silicon needs.**
   - The only fixed waits between the DDR commands and the first memory-controller probe are rows 8 (78 units) and the
     status polls of row 11. The microsecond delay converts its argument with a hard-coded 200 (a 200 MHz Bedrock clock) and the
     real-time counter at `+0x1030100`, divided by `((reg & 0x3ff0) >> 3) + 2` where `reg` is the local-block word at `+0x4200`.
     It is therefore 78 microseconds only on a 200 MHz part (**inferred** for the unit; the formula is established).
   - Between the DLL-reset command (row 6) and the first access to a bank there are at least the 78 units, the second command
     batch, and the whole DIMM scan. Whether JEDEC's 200-clock DLL lock time is what this guards is **inferred** by pattern only.
   - Stores to `+0x780008` in rows 11, 12 and 15 are plain uncached doubleword stores with no `sync`, no read-back and no delay
     after them, as the [timing page](../../questions/hub-bedrock-config-write-timing.md) already records; the other node processors
     are parked at a rendezvous while the elected one runs this routine.
4. **The shortest sequence. Unknown for hardware; the PROM's order is the shortest known-good one.** For hardware with a real PROM
   nothing needs doing: the PROM has completed rows 0 to 19 before any loader runs. For a start without the PROM, a
   conservative reduction that keeps every row whose effect is on the *access path* to bank 0 (inferred, not tested) is: rows 6 to 9
   as written (commands, refresh enable, wait, commands), row 3's ignore bits left **set** until RAM and directory have been written
   once, then row 15 reduced to bank 0 only (word `0x51` for one 1 GiB bank, bit 61 and bits 58:56 as the PROM sets them), then the
   ECC bits cleared. Rows 11 to 14 are probing, and row 17 is an optimisation. For the emulated machine the register file model
   needs only the row 15 word. Which of those a real Bedrock requires is **unknown**: no held document states it.

## What would settle the unknowns

| Unknown | Route |
|---|---|
| Whether rows 6 to 9 are needed before the word, or after | a Bedrock memory controller specification, or a trace of a real node's first accesses to the window at `+0x30000000` (neither held) |
| The meaning of each bit of the commands in rows 6 and 9 | the controller specification; the earlier page's JEDEC reading stands as inferred |
| The first data-RAM access and whether the PROM's RAM copy relies on bank 0 being cleared first | read the quick bank test and the copy routine (`0x1fc56e98`, `0x1fc65204`) |
