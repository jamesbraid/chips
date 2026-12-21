# Indigo2 (IP22) PROM 5.3 Rev E: what its own software does

This page records what the shipped IP22 PROM image `SGI Version 5.3 Rev E IP22 Jan 29, 1996 (BE)` does: part 070-1367-012, 524288 bytes,
sha256 `7b3eb33889bcc40c3dadc7093c06d3e221b6e2a5073acc556f62932b08b6cd8a`. The image is listed in
[prom-images.md](../prom-images.md). It is read from the image alone, as MIPS code loaded at virtual `0xbfc00000`
(image offset = address minus `0xbfc00000`). Addresses below are image addresses in that window. The `0x9fc` and `0xbfc` windows are the
same bytes.

Labels follow [AGENTS.md](../../../AGENTS.md): established, inferred, unknown. Disassembly is from the MIPS objdump in the toolchain container; the decompiler was used for navigation only. Register
names for the memory controller (MC) come from the public Linux `arch/mips/include/asm/sgi/mc.h`. The component class and type numbers
come from the public NetBSD `arcbios.h`, whose SGI branch carries SGI's own numbering.

The environment store layout, checksum and write order are on [prom-environment.md](prom-environment.md) for the 5.1 Rev B image. The
5.3 Rev E table below has the same offsets and lengths, so that page's layout applies. The checks made here are in the first section.

## Images and differences from 5.1 Rev B

Held IP22 and IP24 images (sha256 prefix, part, version):

| Image | Part | Version | Note |
|---|---|---|---|
| `be6b22c3…` | 070-8127-002 | IP22 5.1 Rev B, Sep 16 1993 | one public ROM-set archive holds the same bytes under the file name 070-1367-002 (part number not verified) |
| `7b3eb338…` | 070-1367-012 | IP22 5.3 Rev E, Jan 29 1996 | this page |
| `ea680082…` | 070-9101-007 | IP24 5.0 Rev B6, Sep 28 1994 | |
| `333a0b2e…` | 070-9101-011 | IP24 5.3 Rev B10, Feb 12 1996 | |
| `d7ffc8e1…` | not recorded | IP24 5.3 Rev B10 | the previous row with each 16-bit pair swapped; swapping back gives `333a0b2e…` exactly |

Strings that Rev E has and Rev B does not (established, string set difference): the Impact (MGRAS) board names ("Solid Impact",
"High Impact", "High-AA Impact", "Maximum Impact"), a startup tune stage, `NVRam=Locked`, `PASSWD JUMPER MISSING--forced to g.`,
`ConsoleWarning`, `R4600_PARITY`, an `ide` boot path `bootp()mgras.ide.IP22`, an ELF loader with
diagnostics, an I2C driver for the Impact board, and a memory test that requires a bank of at most 128 MB. Rev B's NVRAM debug
strings (`get_nvreg`, `nvchecksum`) are gone. The environment record table, command table and ARCS vector layout are the same shape.

## Reset path and the Config.BE test (established)

The first word at `0xbfc00000` is `j 0xbfc003c0`, and the slots that follow (`0xbfc00008`, `0xbfc00010`, and so on) jump to `0xbfc007d8`; a few later slots (for example offset `0x200`) jump elsewhere. The reset routine at `0xbfc003c0`:

Reset sequence (all established): `0xbfc003c0` loads Status `0x30410000` (`lui`/`mtc0` at `0xbfc003c0`..`c4`), clears Cause, PageMask, WatchLo and WatchHi, and
writes the whole Config register with `2` (`0xbfc003d8`..`dc`). It then reads Config back (`mfc0` at `0xbfc003e0`), masks bit 15 (`andi v0,v0,0x8000` at `0xbfc003e8`)
and branches over the flip when it is set (`bnez` at `0xbfc003ec` to `0xbfc003fc`). When clear it does `jal 0xbfc01f00` (`0xbfc003f4`).


The routine at `0xbfc01f00` saves `ra` in `k1`, calls `0xbfc01ff4` with `a0 = 0` to read word 0 of the serial EEPROM, does `xori a1,v0,0x8400`
(`0xbfc01f0c`), calls `0xbfc02070` with `a0 = 0` to write `a1` to word 0, then stores `0x00010000` at `0xbfa00000` (`lui v0,0xbfa0; lui v1,1; sw v1,0(v0)`,
`0xbfc01f18`..`20`) and returns through `k1`.


So a little-endian result is repaired by reading the 16-bit word 0 of the CPU-mode serial EEPROM, XORing `0x8400` into it, writing it
back, and storing `0x10000` to the MC base. The serial EEPROM is the MC register at `0xbfa00034` (public header: "EEPROM byte reg for
r4k"; bits PRE `1`, CS `2`, SK `4`, data written to the chip `8`, data read back `0x10`). Established: the code path, the exact words, the bit protocol. The mapping of Config bit 15 to BE is established for the test and inferred for the EEPROM bit.

- The read at `0xbfc01ff4` sends the 11 bits `110` plus an 8-bit word address (`a0 = 0xc000`, word number shifted left 5), then clocks
  in 16 bits. The write at `0xbfc02070` sends EWEN (`0x9800`), then WRITE (`0xa000` plus the word number), 16 data bits, waits for
  ready with `0xbfc0212c` (it polls bit `0x10` and, every 100000 polls, toggles a front-panel register at `0xbfbd9870` between `7` and `0x27`; there is no timeout),
  then EWDS (`0x8000`). This is the standard 93C56-family microwire sequence. Established (sequence); the part number is inferred.
- Established ([../../../platforms/ip22/reset-byte-order.md](../../../platforms/ip22/reset-byte-order.md)): the MC's endian bit is word-0 bit 15 and the R4000's own endian mode bit is word-0 bit 10, so the `0x8400` mask toggles both. The store of `0x10000` is the MC's `WR_ST` restart (an R4000 reset sequence); the offset-`0` address is the little-endian view of CPUCTRL0, because every MC register has one address per CPU byte order, four bytes apart (MC specification, note under the section 5 register list). That the restart re-reads the EEPROM is the PROM source's stated purpose for the store; the specification does not say it in words (see the page).
- Other callers (checked by a scan of every `jal`): `0xbfc01f00` is called only from the reset routine. `0xbfc02070` is called only from
  `0xbfc01f00`. `0xbfc01ff4` is also called from `0xbfc0ea14`, which reads word `0x11` of the same EEPROM when the CPU is an R4600
  (PRId implementation `0x20`, that part alone) and uses it as a secondary-cache size, see below. No other writer of the MC EEPROM register
  exists: the only six references to `0xbfa00034` are inside `0xbfc01f2c` to `0xbfc0213c`.
- The write of `2` rewrites all of Config, then the test reads it back. Inferred: that works only because the CPU ignores writes to BE (a processor property; see the MIPS R4000 manual's Config register description, not re-read here).

After that the reset path (established as call order, roles inferred):

1. `0xbfc00404` to `0xbfc00528`: clear MC registers `+0xec` and `+0xfc`; write `CPUCTRL0` (`0xbfa00004`) as
   `0x3c002014 | (((n >> 3) + 4) << 20)`, where `n` is the secondary-cache line size `1 << (Config[23:22] + 4)` when `Config.SC` (bit 17) is clear and
   `32` or `16` (from `Config[5:4]`) when it is set; write `CPUCTRL1` (`0xbfa0000c`) as `0x16`; write memory-timing words at `+0x84`, `+0xd4`, `+0xdc`
   and `0x104` at `+0x2c`.
2. A short busy-wait on the MC refresh counter at `0xbfa01004` (625 ticks).
3. `jal` to `0xbfc00964`, `0xbfc00b2c`, `0xbfc00d4c`, `0xbfc00cb4`: set up peripheral-bus and interrupt-controller registers
   (accesses in `0xbfb9xxxx`, `0xbfbbxxxx`, `0xbfbdxxxx`).
4. `0xbfc03e00`, `0xbfc04200`, then `0xbfc042d0` (it prints the bus path test failures "WD SCSI0 path test", "RTC path test", "INT path test", "Data
   path test"), then `0xbfc00f50` (memory configuration, below).
5. Test of the MC bank words at `0xbfa000c4` and `0xbfa000cc`: if none of the four half-words has bits `0x2200` equal to `0x2000`,
   the low nibble of `CPUCTRL0` is set to `2`.
6. `0xbfc008fc` stores `0xfeeddead` at `0xa87c7d40` (an "initialised" marker, tested later by `0xbfc00638`), puts the stack at `0x087ffff0 - 4096 - 24` in the segment
   the return address came from, calls `0xbfc0195c`, then `j 0xbfc021a0` (the main routine).

## The IP24 5.3 Rev B10 reset path, and what a restart after the flip runs

Covers the pre-flip path in both images, the same path for the Indy image, and what the PROM does on the far side of
a flip-induced restart. Both images are the flat 524288-byte files listed in [prom-images.md](../prom-images.md), loaded at
`0xbfc00000` with no container to unpack. The IP24 image is `SGI Version 5.3 Rev B10 R4X00/R5000 IP24 Feb 12, 1996` (sha256 `333a0b2e39bb828a28a758b6f633ae7290030129dc747297a1be68dc317b86ae`).
Both were disassembled again for this page with a second disassembler; nothing differs from the reading above. Labels follow [AGENTS.md](../../../AGENTS.md): established, inferred, unknown. Nothing was run.

**The pre-flip path agrees in both images.** `0xbfc00000` is `j 0xbfc003c0`. From there: Status is written with `0x30410000` (`SR`, bit 20, clear), Cause, PageMask, WatchLo and WatchHi are
cleared, Config is written with `2`, read back, bit 15 is masked, and a clear bit calls the flip: `jal` at `0xbfc003f4` to `0xbfc01f00` in
IP22 5.3 Rev E and to `0xbfc0a810` in IP24 5.3 Rev B10. The instructions from `0xbfc003c0` to `0xbfc003f4` are identical in the two images.

**The restart is not told from a power-on.** The reset routine itself, from `0xbfc003c0` to its jump to the main routine, tests no Status or Cause bit, RAM
flag or MC error or reset-cause register, before or after the flip: the first Status access is the write above, which overwrites `SR`. The
only Status read in the path is a read-modify-write that sets CU1 at the start of the memory-configuration routine (IP22 `0xbfc00f54`,
IP24 `0xbfc01074`), and the MC error-status registers are written (cleared) at `0xbfc003fc` to `0xbfc00408` and not read by the routine. The
`0xfeeddead` marker it stores is rewritten unconditionally and is tested only by the interactive-mode entry, for PROM-RAM validity. So a
restart that `WR_ST` causes takes the same straight-line start-up as a power-on. Established for the reset routine in both images. The
routines it calls and the main routine (`0xbfc021a0`, IP24 `0xbfc02000`) were not read line by line for such a test; the source's versions have none, so
that part is inferred for the images.

**What the restart redoes** (call order read in both images; roles are as inferred above and from the source's order):

| Step | IP22 5.3 Rev E | IP24 5.3 Rev B10 | What it touches |
|---|---|---|---|
| MC clear, `CPUCTRL0`, `CPUCTRL1`, memory timing, refresh wait | `0xbfc00404` to `0xbfc00550` | `0xbfc00404` to `0xbfc00520` | every MC control word is written in full, so the restart leaves nothing of the previous value; the 625-tick wait on the refresh counter is repeated |
| HPC3 / peripheral bus set-up | `0xbfc00964` | `0xbfc00a3c` | PBUS and HPC3 registers |
| Audio transmit start | `0xbfc00b2c` | `0xbfc00bd0` | |
| On-board SCSI controller | `0xbfc00d4c` | `0xbfc00dcc` | |
| Interrupt controller | `0xbfc00cb4` | `0xbfc00d58` | INT2/INT3 |
| Serial console set-up | `0xbfc03e00` (with the BEV handler `0xbfc03a80`) | `0xbfc039e0` | the console UART |
| MC and HPC3 path tests | `0xbfc04200`, `0xbfc042d0` | `0xbfc03de0`, `0xbfc03eb0` | print only on failure |
| Memory configuration | `0xbfc00f50` | `0xbfc01070` | `MEMCFG0` and `MEMCFG1` zeroed, then every bank probed, programmed and tested; the sub-bank refresh nibble adjusted |
| PROM RAM and stack | `0xbfc008fc` | `0xbfc009d4` | marker word and stack rewritten |
| Main routine | `0xbfc021a0` | `0xbfc02000` | |

So after a flip the machine re-sizes and re-tests memory and rewrites `MEMCFG`: whatever the restart left in the MC's bank registers is
irrelevant to the stock PROM. DRAM contents are kept alive by refresh through the restart but the PROM's memory diagnostic and clear then
overwrite them (the clear is a decompiler reading above, inferred). No restart marker, no handed-over entry and no stored byte-order intent is
carried across: a program that wants to run after the flip has to be reloaded from media by the restarted PROM. Established for the call order;
inferred for the clear.

**Where the first console line comes from** was not mapped: the serial set-up is the sixth step above, and the first normal line is printed from
the main routine (the path tests print only on failure). Unknown for the images. The functions inside the main routine, the test order and the console-selection logic are described in the later sections of this page
for IP22 5.3 Rev E; IP24 5.3 Rev B10 has not been mapped past the table above.

## Memory and cache initialisation

Memory (established as flow, inferred as roles). `0xbfc00f50` zeroes the two MC bank configuration registers (`+0xc4`, `+0xcc`), then
for each of four banks probes it (`0xbfc01540`), programs the bank word (`0xbfc01884`) and checks size and data
(`0xbfc04840`, `0xbfc013d0`). It stops with "No usable memory found. Make sure you have a full bank (4 SIMMs)." when no bank is usable,
with "Need at least one bank of memory that is less than or equal to 128M" when none is that small, and with "Memory diagnostic
(address test) *FAILED*" when `0xbfc04be0` fails at `0xa8000000`. Memory therefore starts at physical `0x08000000`. After the test
it programs the MC DMA registers (`0xbfa02004` to `0xbfa0204c`) to clear memory with the virtual DMA engine, printing the error dump on failure (decompiler
reading, inferred), and on success zeroes cache tags at `0x88020000` and each doubled address up to `0x88400000` (cache ops `9`, `8`, `0xb`).

Primary caches (established, `0xbfc0e8e4`): primary I size = `1 << (((Config >> 9) & 7) + 12)`, primary D size =
`1 << (((Config >> 6) & 7) + 12)`; both lines 16 bytes (`0x10`, mask `0xf`), and the values are saved in a table at `0xa87c7d48`.

Secondary cache (established, `0xbfc0eadc`): if Config bit 17 (SC) is set the function returns 0, meaning none. Otherwise it stores
zero tags with cache ops `8`, `9`, `0xb` at `0x88000000`, after a fill loop (`0xbfc0eb1c`) that loads a word from `0x88000000 + size` for `size` = `0x20000` doubling to `0x400000`, loops over the same sizes issuing cache op `7` at
`0x88000000 + size` and stopping at the first `size` where `TagLo` reads back zero. That size is the secondary cache size, 128 KB to
4 MB. The table at `0xa87c7d5c`/`0xa87c7d6c` gets line size `0x80` and mask `0x7f` when a secondary cache is found and `0x10`/`0xf` when not (plain stores at `0xbfc0e97c`..`0xbfc0e9e0`, established). For an R4600-family CPU with no secondary cache the code also reads EEPROM word `0x11`, shifts it left 12 to a size, and raises the
line sizes to `0x20` (mask `0x1f`).

Cache mode switching: `0xbfc04c88` sets `Config.K0` to `3` (cached), `0xbfc04cc8` sets it to `2` (uncached). `0xbfc0083c` runs a
write-back-invalidate sweep (`cache 0x3`, 64-byte steps) over `0x88000000..0x88400000`, zeroes the cached alias `0x88740000..0x887ffffc`, then sweeps again. The cache op
numbers are the `rt` field of the `cache` instruction; their names come from the public MIPS R4000 manual (inferred).

The order of every MC write on the way to usable RAM, the bank probe and placement, the DMA clear and the differences between the IP22 and IP24 images are read from the listing, instruction by instruction, on [prom-memory-bringup.md](prom-memory-bringup.md); the DMA clear above is established there.

## Memory descriptors (established)

Nodes are 20 bytes: `type`, `base page`, `page count`, magic `0x4b45565e` at `+0xc`, `next` at `+0x10`, kept in order of base page, head
pointer at `0xa87416e0`. They are created by `0xbfc1145c`; `0xbfc111e4` splits a node to retype a page range; `GetMemoryDescriptor` is
`0xbfc11160` (null returns the head; any other pointer returns its `next` if the magic matches). Initial list, from `0xbfc111a0`:

1. FreeMemory from physical `0x08002000`, length `min(total bank size below 0x20000000, 0x10000000)` in pages minus 2 (`0xbfc0c4ac`).
2. FreeMemory pages 0 and 1.
3. Page 1 (`0x1000`) retyped to type 1 (system parameter block); page 0 retyped to type 0 (exception block).

Type numbers are the SGI numbering of the public NetBSD header: 0 exception block, 1 SPB, 2 free contiguous, 3 free memory, 4 bad,
5 loaded program, 6 firmware temporary, 7 firmware permanent. Established: the values used; inferred: that these match the shipped IRIX use.
Unknown: how banks above `0x20000000` (the second window) become descriptors; no code that adds them was found.

## ARCS system parameter block and call table (established)

The block is built at `0xa0001000` by `0xbfc37668`, called from `0xbfc0cc84` and skipped when the ROM word at `0x9fc5d970` is 0 (it holds 1 here). `0xbfc37660` is a separate stub that returns 1; it is private-vector slot 9 and is called from `0xbfc46fb4`. Fields written (offset: value):
`+0` signature `0x53435241`; `+4` length `0x48`; `+8` version `1`; `+10` revision `10`; `+0xc` restart block `0`; `+0x10` debug block `0`;
`+0x14` general-exception vector `0x9fc36350`; `+0x18` UTLB-miss vector `0x9fc364a4`; `+0x1c` firmware vector length `0x8c`;
`+0x20` firmware vector `0xa0001800`; `+0x24` private vector length `0x34`; `+0x28` private vector `0xa0001c00`; `+0x2c` adapter count `0`.
The 35 firmware entries are copied from ROM `0x9fc77770` to `0xa0001800`, the 13 private entries from `0x9fc777fc` to `0xa0001c00`.
Slot numbering and names follow the public ARC layout (NetBSD `struct arcbios_fv`); each name below is checked against the routine's behaviour:

| Offset | Slot | Routine | Name | Grade |
|---|---|---|---|---|
| `0x00` | 0 | `0xbfc377cc` | Load (path, top, &entry, &low) | established |
| `0x04` | 1 | `0xbfc37918` | Invoke | established |
| `0x08` | 2 | `0xbfc37c24` | Execute (Load then Invoke) | established |
| `0x0c` to `0x18` | 3-6 | `0xbfc00618`, `0xbfc00620`, `0xbfc00628`, `0xbfc00630` | Halt, PowerDown, Restart, Reboot: Halt, Restart and Reboot load `s0` = 1, 3, 4 and jump to `0xbfc006cc`; PowerDown jumps to `0xbfc00e40` (routines under [Halt, power-down, restart and reboot entries](#halt-power-down-restart-and-reboot-entries-ip22-53-rev-e)) | inferred names, established routines |
| `0x1c` | 7 | `0xbfc00638` | EnterInteractiveMode: if the caller is inside the PROM and the `0xfeeddead` marker is set, it re-enters the monitor (`0xbfc43e9c`, or `0xbfc02cf0` with a fresh stack); otherwise it restarts with `s0` = 5 | inferred |
| `0x20` | 8 | null | ReturnFromMain (NetBSD name; null here) | established |
| `0x24` to `0x3c` | 9-15 | `0xbfc31fa8`, `31fb4`, `31fd8`, `31fe4`, `32034`, `322f8`, `3a3c0` | GetPeer, GetChild, GetParent, GetConfigurationData, AddChild, DeleteComponent, GetComponent | inferred (AddChild verified by its callers) |
| `0x40` | 16 | `0xbfc32424` | SaveConfiguration | inferred |
| `0x44` | 17 | `0xbfc10ed4` | GetSystemId | inferred |
| `0x48` | 18 | `0xbfc11160` | GetMemoryDescriptor | established |
| `0x4c` | 19 | null | Signal (NetBSD name; null here) | established |
| `0x50`, `0x54` | 20, 21 | `0xbfc10dfc`, `0xbfc42230` | GetTime, GetRelativeTime | inferred |
| `0x58` | 22 | `0xbfc10d34` | GetDirectoryEntry | inferred |
| `0x5c`, `0x60` | 23, 24 | `0xbfc10360`, `0xbfc10b98` | Open, Close | established (Open used by console setup) |
| `0x64`, `0x68`, `0x6c`, `0x70` | 25-28 | `0xbfc10778`, `0xbfc10ee0`, `0xbfc10a38`, `0xbfc10c68` | Read, GetReadStatus, Write, Seek | inferred (packet opcodes and mode checks read; names from slot order) |
| `0x74` | 29 | `0xbfc10fa4` | Mount | inferred |
| `0x78`, `0x7c` | 30, 31 | `0xbfc11070`, `0xbfc11050` | GetEnvironmentVariable, SetEnvironmentVariable | established |
| `0x80`, `0x84` | 32, 33 | `0xbfc11090`, `0xbfc11130` | GetFileInformation, SetFileInformation (returns 7) | established |
| `0x88` | 34 | `0xbfc0e898` | FlushAllCaches | inferred |

There is no TestUnicodeCharacter or GetDisplayStatus slot: the vector is 140 bytes. The I/O calls fill a request packet (opcode at `+0`:
`4` write, `6` get-read-status, `10` mount, `0x11` get-file-information), then call the driver through a function pointer in the packet.
Private vector, 13 entries (names unknown): `0x9fc0d1e8`, `0x9fc101f4`, `0x9fc378a4`, `0x9fc37c00` (calls Invoke), `0x9fc37d48`
(sets a flag at `0xa8746004` and calls Execute), `0x9fc39510`, `0x9fc395b0`, `0x9fc16100`, `0x9fc35990`, `0x9fc37660` (stub returning 1),
`0x9fc0c320` (returns 0), `0x9fc42390`, `0x9fc36edc`.

## Halt, power-down, restart and reboot entries (IP22 5.3 Rev E)

Read by listing; what IRIX calls and when is on [how IRIX restarts, halts and powers off](../../../platforms/ip22/restart-halt-and-power-off.md). All routines below are in the 5.3 Rev E image.

**Stubs (established).** Halt (`0xbfc00618`), Restart (`0xbfc00628`) and Reboot (`0xbfc00630`) load `s0` = 1, 3 and 4 and fall into the common entry at `0xbfc006cc`. EnterInteractiveMode (`0xbfc00638`) checks the `0xfeeddead` marker at `0xa87c7d40` and a flag in PROM memory (`0xa8740dc8`); if the PROM was running it re-enters the monitor, else it loads `s0` = 5 and enters the common entry. PowerDown (`0xbfc00620`) jumps straight to the power-down routine at `0xbfc00e40`.

**Common entry `0xbfc006cc` (established; subroutine names inferred).** It sets the status register to `0x30400000` (kernel mode, bootstrap vectors, both coprocessor bits), then calls in order:

1. `0xbfc00ab4`, which stops the HPC3 DMA channels (inferred from the registers it touches);
2. `0xbfc00b2c`, which starts the AES transmit side (inferred);
3. `0xbfc0083c`, which clears PROM memory and sweeps the caches;
4. `0xbfc04634`, which resets the graphics board;
5. `0xbfc02714` with argument 0, which sets up the PROM's own software state.

It then dispatches on `s0`. Restart (3) runs the restart routine `0xbfc028c8`: it shows "Okay to power off the system now. Press any key to restart." (string at file offset `0x52f32`) through the dialog routine `0xbfc47408`, plays a short tone (`0xbfc03570`), calls `0xbfc0e1b8` (reads the clock command register and a one-character setting compared against `y` and `Y`; purpose not traced), then calls the start-up routine `0xbfc10240`. The wait for a key is inferred to be inside the dialog routine; the listing of the restart routine has no other wait. For the other values the entry calls `0xbfc0e1b8` first. Halt (1) runs `0xbfc02878`, which shows a similar message ending "Press RESET button to restart." and spins. Reboot (4) runs `0xbfc0294c`, which tries an autoboot (`0xbfc47fb0` with three zero arguments) and, if it fails, prints "Unable to boot; press any key to continue" and enters the monitor. EnterInteractive (5) enters the monitor at `0xbfc02cf0`. No store to the memory controller reset window was found in the top level of the entry or of its five callees; their own callees were not read, so a reset deeper down is not excluded (**unknown**). Would settle it: a listing of the callees' callees.

**Power-down `0xbfc00e40` (established).** Also the fall-through of the power-switch exception handler (`0xbfc00e30`). It sets bit 3 of the DS1286 command register and zeroes the watchdog alarm registers (`0x30`, `0x34`); stores `0xf3` to the front-panel word (`0xbfbd9850`) and waits about a million loop counts, repeating while local-1 status (`0xbfbd900b`) bit 1 (power switch held) is set; then loops storing `0xfffffffe` to the panel word, waiting, reading the clock command register, and if the alarm flag is clear retrying, else setting bit 2 and reading the hour-alarm register. It never returns. The last loop matches the kernel's `cpu_powerdown`, so a PROM power-down and a kernel power-down end in the same panel write. The IP24 image (`333a0b2e…`) was not read for these entries.

## Environment and NVRAM (established)

`GetEnvironmentVariable` searches a list of arrays whose head is at `0xa8746f90`. `SetEnvironmentVariable` is `0xbfc39cb0(name, value, flag)`.
It first walks a 7-entry table at `0x9fc77880` (count at `0x9fc778d4`; entries are name, RAM cell, flags):

| Name | Flags | Behaviour |
|---|---|---|
| `DEBUG`, `VERBOSE`, `_udpcksum` | 2 | value parsed to an integer by `0xbfc4a9a0` into a RAM cell at `0xa8746f30` and following, or the cell is cleared when the value is empty |
| `gfx`, `cpufreq`, `eaddr` | 1 | read-only unless the caller passes flag 1; otherwise returns 2 |
| `NVRam=Locked` | 4 | only when the caller flag is 1 (`0xbfc39d38`) and the value starts with `*`: calls `0xbfc02c28(1)` (see below) |

For every name it then calls `0xbfc02bc8`, which calls `0xbfc11eb0`; that returns 0 without writing when the ROM word at `0x9fc5d970` is 0 (it holds 1) and otherwise calls `0xbfc0fc98`, the per-record NVRAM writer. For a name with no record, `0xbfc0fc98` calls `0xbfc02ca8` when the caller flag is 2 (`0xbfc0fea4`..`ec4`). After that, unless that returned 2, stores the string in the RAM environment with `0xbfc4b694`.
The record table is at `0x69f60..0x6a42c`: 28 records of 44 bytes (the 5.1 Rev B page counts 27; see [the open question](../../../questions/ip22-prom-env-record-count.md)), each: name (28 bytes), default-value pointer at `+0x20`, NVRAM byte offset at `+0x24`, length at
`+0x28`. The same offsets and lengths as [prom-environment.md](prom-environment.md):

`console`@2/2 (default `g`), `SystemPartition`@4/48, `OSLoader`@0x34/18, `OSLoadFilename`@0x46/28, `OSLoadOptions`@0x62/12,
`pagecolor`@0x6e/6, `dbaud`@0x74/5 (`9600`), `diskless`@0x79/1 (`0`), `TimeZone`@0x7a/8 (`PST8PDT`), `OSLoadPartition`@0x82/48,
`AutoLoad`@0xb2/1 (`Yes`), `diagmode`@0xb3/2, `netaddr`@0xb5/4 (default string `192.0.2.1`, stored as 4 bytes), `nogfxkbd`@0xb9/1,
`keybd`@0xba/5, `lang`@0xbf/6, `passwd_key`@0xc5/17, `netpasswd_key`@0xd6/17, `scsiretries`@0xe7/1, `volume`@0xe8/3 (`80`),
`scsihostid`@0xeb/1, `sgilogo`@0xec/1 (`y`), `nogui`@0xed/1, `rbaud`@0xee/1, `autopower`@0xef/1 (`y`), `monitor`@0xf0/1,
`rebound`@0xf1/1, `eaddr`@0xfa/6 (`ff:ff:ff:ff:ff:ff`). Offsets 0 (checksum) and 1 (revision `8`) have no record; `0xf2` to `0xf9` are unused.
Record special cases in `0xbfc0fc98`: `netpasswd_key` and `passwd_key` cannot be set with `setenv`; `AutoLoad` stores a mapped single
byte; `netaddr` is parsed to 4 bytes; `rbaud` stores `baud / 1200` in one byte (divisor `0x4b0`); `autopower` triggers `0xbfc0e1b8` after the write;
`eaddr` is parsed to 6 bytes and refused (return 2) when the lock check `0xbfc02c68` says the store is locked.

NVRAM access (established): the interface is one byte at `0xbfbb000b`, pointer constant at `0x9fc6a460` (SK `4`, CS `2`, data written to the chip `8`, data read back `0x10`,
bit 0 around the protect-register sequence). The 128 words are read at `0xbfc11710` with the command `0xc000 | word` and cached in RAM at `0xa87416f0`
(valid flag `0xa87417f0`). `0xbfc11ccc` writes byte ranges: partial words are read-modify-written, and unless the offset is 0 it then rewrites
byte 0 with the checksum from `0xbfc11620`: start `0xa5`; word 0 contributes only its low byte; every other word contributes `high ^ low`;
after each word the accumulator is rotated left one bit. `0xbfc11ee8` checks byte 0 against that and byte 1 against `8`. The sequence at `0xbfc11fd8` is the 93CS56 protect-register sequence, not an erase or write-all: EWEN, set PRE, EWEN, PRCLEAR (`0xffff`, address `0xff`);
then, when the argument is non-zero, EWEN and PRWRITE at word `0x7d` (byte 250, the start of `eaddr`); then EWDS. Its failure messages are at `0x55478` and
`0x554a8`. `0xbfc02c28` wraps it (call at `0xbfc02c30`). Inferred: `0xbfc02c28(1)` is the NVRAM lock; its exact purpose is not read.
The machine test used to pick between the two peripheral controller bases (`0x1fbd9000` or `0x1fbd9880`) is `0xbfc0b738`. Whether this
image also has the DS1386 path was not checked.

## Console paths (established)

`0xbfc0ce94` opens the console: `GetEnvironmentVariable("ConsoleIn")` and `("ConsoleOut")` must both exist; ConsoleIn is opened mode 0 and
must return handle 0, ConsoleOut mode 1 and must return handle 1. On failure it calls `0xbfc0d048(0)` to rebuild both variables and tries
again; failing that, with `console` not `d` it uses `d` ("CONSOLE OPEN FAILED."), and finally prints "Cannot open any console!". `0xbfc0d048`
sets `ConsoleIn` and `ConsoleOut` from the `console` variable: when it starts with `d`, or no entry of the component
builder table (below) has a non-zero probe pointer at `+8` (tested at `0xbfc0d0b4`..`d4`; no probe is called), both are `serial(0)`; otherwise `ConsoleIn=keyboard()` and `ConsoleOut=video()`. A missing keyboard
prints "Cannot connect to keyboard -- check the cable." The strings are at `0x54c9c` (`video()`), `0x54ca4` (`keyboard()`), `0x54cb0` (`serial(0)`).
The strings come from `0xbfc0c414`, `0xbfc0c420` and `0xbfc0c42c`. The serial baud code is `0xbfc23c3c`: it loads `dbaud` and `rbaud` at `0xbfc23c6c` and `0xbfc23c80`, with failure defaults 9600 and 1200 (`0xbfc23d20`, `0xbfc23d2c`); which name serves which port was not traced. `0xbfc499f0` is the `ls` handler. `gfx` is read-only. A form `g<digit>` of `console` selects the
n-th graphics board (`0xbfc32520`). Unknown: whether the path `serial(1)` is ever a console (no code found that sets it).

## Configuration tree (established)

Component record: class, type, flags, version (`1`), revision (`10`), key, affinity, configuration data size, identifier length, identifier
pointer. The image uses SGI's class numbering: 0 system, 1 processor, 2 cache, 3 memory, 4 adapter, 5 controller, 6 peripheral. Root:
`SGI-IP22` (class 0 type 0, builder `0xbfc0b7b4`, template `0x69d68`). Types observed: processor `1` (`MIPS-R4000`, template `0x69d8c`, with an
`MIPS-R4000FPC` floating-point child), caches (primary I `3`, primary D `4`, secondary `7`, template `0x69dd4`), memory unit `8`
(`main memory`, template `0x69df8`, size set to the page count from `0xbfc0c328`), SCSI adapter `11` (`WD33C93`, `0xbfc1fb00`), network
controller `19` (`ec0`, with a network peripheral type `36` child, `0xbfc1e0ac`), keyboard controller `23` (`pckbd`), pointer controller `22` (`pcms`),
audio controller `24` (`HAL2`, `0xbfc02f90`), monitor peripheral `30` and display controllers. An R4600 (PRId implementation `0x20`) patches the processor
identifier's digit to `6`; another CPU whose PRId revision high nibble exceeds 3 patches it to `4` (inferred as R4400-class).

Build order is a table of 12-byte entries (builder, parent key, probe) at `0x5daa0`, walked recursively by `0xbfc32444`; top-level
entries (key `1`) in order: `0xbfc0b800` (cpu, fpu, caches, memory), `0xbfc16588` (Impact/MGRAS graphics), `0xbfc1b554` (GR2/GR3/GR5/GU1 Express
graphics, including "-Extreme", "-Elan", "-XSM", "-XS24"), `0xbfc1dd90` ("Indy 24-bit", "Indy 8-bit" graphics), `0xbfc1e0ac` (ethernet, SEEQ), `0xbfc20158`
(SCSI controller probe), `0xbfc24b38` (serial lines), `0xbfc02f90` (HAL2 audio), `0xbfc25ddc` (PC keyboard and mouse). Entries with key `0`
(`0xbfc26030`, `0xbfc26210`, `0xbfc28e50`) are probed under a parent. The graphics probe at `+8` of an entry is called repeatedly to enumerate boards.
Inferred: the entry order is the order the nodes appear as siblings under the root. Unknown: the exact sibling order of SCSI children, which come from
live bus probing.

## Boot flow, menu and commands

Main flow after reset (`0xbfc021a0`; call order established, roles inferred): wait for the power-switch state, set up the controller,
set Status `0x30410801` then `0x30004801`, cache and memory work (`0xbfc04c88`, `0xbfc0e8e4`, `0xbfc04d9c`, the secondary/primary address and data test),
diagnostics (`0xbfc05900`, which prints the `*FAILED*` lines and "Check or replace" hints), then a test of the low nibble of the MC system ID
(`0xbfa0001c`): when it is 0 the routine calls the print routine and loops forever, and the only matching text is the fatal message that a revision A memory controller was found and
revision B or later is needed (inferred link). If diagnostics failed and `diagmode` starts `dc` it prints a message that it continues in that mode; otherwise it stores `ponfailed` and
waits for a key. If diagnostics passed and `diagmode` starts with `M`, `0xbfc024a8` runs a manufacturing autoboot that tries, in order, `boot`,
`ide.IP22`, `bootp()ide.IP22`, `sashIP22`, `bootp()sashIP22`, `unix.IP22`, `bootp()unix.IP22`, `bootp()mgras.ide.IP22`, then prints "Mfg auto boot failed."
Both paths end in `0xbfc10240`.

`0xbfc10240`: if `AutoLoad` is `y` or `Y` and `NoAutoLoad` is unset, it prints "To perform system maintenance instead, press <Esc>" and
calls the loader `0xbfc47fb0(5, 0, ...)`; on failure it prints "Unable to boot; press any key to continue:". In every case it falls into
`0xbfc00638` (enter interactive mode), which reaches the monitor loop below. The loader reads `SystemPartition`, `OSLoadPartition`, `OSLoader` (default `sash`) and `OSLoadFilename`, formatting
`%spartition(%d)` paths.

Monitor loop (`0xbfc02cf0`, established): it builds the menu with `0xbfc13c30`, then repeats: show the menu (`0xbfc43e9c`), then run the command interpreter
`0xbfc48630(commandTable, ">> ", 1, 0)` (prompt string at `0x5332c`). The menu table at `0xa87418b0` (filled by `0xbfc13c30`) pairs each label with a handler:
Start System `0xbfc13d84`, Install System Software `0xbfc13dfc`, Run Diagnostics `0xbfc13ecc`, Recover System `0xbfc14208`, Enter Command Monitor `0xbfc141a0`,
Select Keyboard Layout `0xbfc142d8`.

System Maintenance Menu (`0xbfc13c30`, strings `0x558d0..0x55954`): "Start System", "Install System Software", "Run Diagnostics", "Recover System",
"Enter Command Monitor", and "Select Keyboard Layout" (variable `keybd`). Install and Recover set `OSLoadOptions=mini` (Recover also `initstate=3`)
and load tools from CD-ROM, network (`netinsthost`, `netinstfile`) or tape (`tapedevice`). Diagnostics boots `part(8)sashARCS` or `part(7)/stand/ide.` from the
distribution CD-ROM and falls back to `SystemPartition` `stand/ide` ("Booting installed IDE").

Command table at `0x5d974` (name, handler, help string), 24 entries: `auto` `0xbfc48320`, `boot` `0xbfc46c00`, `.checksum` `0xbfc483e0`, `date` `0xbfc125f8`,
`.dump` `0xbfc12798`, `exit` `0xbfc484b0`, `.fill` `0xbfc13114`, `.g` `0xbfc13310`, `.go` `0xbfc484e0`, `help` and `.?` `0xbfc48b0c`, `init` `0xbfc00800`, `hinv`
`0xbfc48d40`, `ls` `0xbfc499f0`, `.gio` `0xbfc02b28`, `passwd` `0xbfc13540`, `printenv` `0xbfc49f74`, `.p` `0xbfc13434`, `resetenv` `0xbfc10110`,
`resetpw` `0xbfc13674`, `setenv` `0xbfc49d04`, `single` `0xbfc4a040`, `unsetenv` `0xbfc49eac`, `version` `0xbfc02f4c`. The `help` handler
lists only names that do not start with `.` (established), so those are hidden commands. An unknown word is tried as a program to execute via
`0xbfc37c24`, giving "Command not found". `resetenv` (`0xbfc10110`) rewrites every record except `passwd_key`, `netpasswd_key` and `eaddr` with its default
(`Could not reset NVRAM variable %s.` on failure).

## hinv (established)

`0xbfc48d40` takes options `-v`, `-t`, `-p`, `-b` (strings at `0x5c840..0x5c84c`) and walks the configuration tree with `0xbfc49960`. Lines it
can print (strings `0x5c9b4..0x5ce10`): Processor (MHz, with FPU, secondary cache), "Secondary cache size", primary and secondary I/D cache sizes,
"Memory size", "Graphics", "Audio" (HAL2 version and revision), SCSI disk, CD-ROM and tape with controller and ID, and for `-t` the component tree with class,
type, unit, key and flags (Failed, ReadOnly, Removable, ConsoleIn, ConsoleOut, Input, Output). With `-t` a Configuration data dump is
added for `-p`. Unknown: the meaning of `-b` beyond that it selects a different printing path (`0xbfc42390`).

## Unknowns and routes that would settle them

- What bit 10 of the `0x8400` EEPROM mask does, (and, inferred above, why the reset store goes to MC offset 0 rather than `+4`): a published mode-stream description of
  the R4000 or the MC reset register map, or the same code in the IP24 image (`333a0b2e…`), which was not compared here.
- Descriptors for memory above `0x20000000`: a trace of `0xbfc1145c` callers on a machine with a second window, or the bank-size routine `0xbfc0b5b4`.
- Private-vector slot names and the other six Halt/Restart variants: read their callers in the PROM's later stages.
- Whether `0xbfc0b738` distinguishes IP22 from IP24 board types and whether a DS1386 path is present: read `0xbfc0b738`.

## Cache-error vector, exception report and PROM writes (IP22 5.3 Rev E)

Read in the IP22 5.3 Rev E image from the disassembly. Labels as above; the second rating is the manual-page one.

- **The PROM's slot at `0xbfc00300` reports and stops; it decodes nothing (established for the code).** The image has a table of
  8-byte jump slots from `0xbfc00000`. The slot at `0xbfc00300` is `j 0xbfc00f1c`, which is `b 0xbfc00f34` with `li a0,2` in its delay
  slot. At `0xbfc00f34`, if `s8` is non-zero the PROM clears it and jumps to the address it held (probably a recovery hook that the
  memory and bus probes set; inferred); otherwise it spins in a one-instruction loop (`0xbfc00f48`). How the slot is reached: the R4000/R4400
  manual's cache-error exception process (printed p. 120, Figure 5-15, PDF page 150) sets PC to `0xBFC00200 + 0x100` when Status.BEV (SR bit 22) is 1,
  which is `0xbfc00300`, so the slot is the processor's own BEV cache-error vector for those parts (established for the R4000 family; R4600 and
  R5000 not checked). Nothing in the image reaches the slot by software: a search of both PROM images for a `j` to `0xbfc00300` and for the word
  `0x9fc00300`, `0xbfc00300` or `0x1fc00300` found none. The slots at `0xbfc00100` and `0xbfc00180` are not that vector; both go to the catch-all at
  `0xbfc007d8` (IP24 image: `0xbfc007c4`). (An independent check proposed `0xbfc00100` as the BEV cache-error
  vector; the manual page above says otherwise for the R4000 family, so this page keeps `0xbfc00300`.) The TLB-refill slot
  `0xbfc00200` enters the same code with `a0` = 3 and the XTLB-refill slot `0xbfc00280` with 4; the general slot `0xbfc00380` goes to a
  longer handler at `0xbfc00e0c` (not read), and a stub at `0xbfc00f14` loads 1. The report routine at
  `0xbfc03a80` prints "Exception: <vector=Normal>", "<vector=ECC>" (a0 = 2, the cache-error vector), "<vector=UTLB Miss>" (3) or "<vector=XUT>" (4)
  (the strings at `0xbfc03d70`), then EPC, ErrEPC, BadVaddr, RA, Cause, Status, and CacheErr, CpuParityErr (MC register at `0xbfa000ec`) and
  GioParityErr (MC `0xbfa000fc`), each as a plain hex number through the routine at `0xbfc03ff0`. CacheErr is read with a single
  `mfc0` (`0xbfc03b90`) and printed whole: no field of it is tested. So the stock IP22 PROM has no CacheErr decode to learn from, for any
  processor. Rating: established.
- **`R4600_PARITY` is a name, not a decode (established).** The string at image offset `0x548ec` sits in a table of short names beside
  `PWR_INT` and `PWR_INHIBIT` (the interrupt-source name table the PROM keeps for the console), and the three messages "CPU Bus Error
  Interrupt", "CPU Parity Error Interrupt" and "GIO Parity Error Interrupt" follow at `0x549d0` to `0x54a10`. The one code reference is at
  `0xbfc0b368`; it was not read further. Nothing in the image splits CacheErr into fields.
- **No flash programming code (established for what was searched, inferred as a conclusion).** The only PROM-write text in either the IP22
  Rev E or the IP24 Rev B10 image is the message "PROM Write Interrupt" (`0x54a3c`, `0x4c818`), the report for a store to the PROM window
  (MC `CPUCTRL0` bit 15, `PROM_WR_EN`: 0 raises a bus-error interrupt on a PROM write, 1 does not, and neither stops the write; MC specification section 5.1, printed page 26; HPC3 has the true write enable). Neither image contains a
  flash command sequence (a pair of stores of `0xaa` and `0x55` to the part's key addresses followed by an identify command). So the
  PROM's own part type cannot be read from the stock code. The IOC2 specification says only that "Guinness has Flash located at
  `0x1FE00000` through `0x1FFFFFFF`" (printed page 22), without a part number. Part type: **unknown** for both boards.
- **No 25-word patch (unknown).** A search of the Rev E image for a copy or patch loop of 25 words (or 100 bytes) found nothing of that shape:
  the 25 and 100 immediates in the image are message lengths and delays (for example `li a1,25` at `0xbfc02b4c` selects a print length). The
  processor-id patch (R4600 and "revision above 3" digits) found earlier is the only patch-like code. Routes tried: the immediates, the copy
  routines near the exception-vector installation, the strings. **Unknown**; the claim of a 25-word patch for an unidentified chip has no
  source in this repository to search for.

