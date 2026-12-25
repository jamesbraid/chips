# The SHub 2 PROM's EFI: what the hand-off and the start-up need to reach `Shell>` (Altix 4700)

Question. What must exist for the SHub 2 PROM (`shub2snprom.bin`, snprom 10.54 build 70399, SAL 1.54, sha256 `3ea833181fda8968a5297043f2260d2fc255983ecca1d418292ee008b5e2c793`, base `0xff400000`) to hand off to its EFI and for that EFI to reach the `Shell>` prompt on an Altix 4700, with or without the base I/O blade? The PROM stages up to the jump are on [the SHub 2 to-shell page](../../../devices/shub/shub2-to-shell.md); the EFI account in [efi.md](efi.md) and [efi-boot.md](efi-boot.md) is the SHub 1 image's (SAL 5.04). This page reads the SHub 2 image's own hand-off builder and EFI component and compares them with it. The disk chain behind the EFI is [the 4700 I/O chain page](../../../platforms/sn2/altix-4700-io-chain.md) and [the TIOCP storage contract](../../../devices/tiocp/storage-contract.md).

**Grades.** *established*: read in the listing of the image or of the expanded component. *established*: what the code needs or tolerates, never a hardware fact. *inferred*: reasoned, reason given. *unknown*: not settled, with the route. Nothing was run and no hardware was read.

**Method.** The FIT components were cut out of the image by their FIT entries and gunzipped (zlib, window 31) in the toolchain container; they are not committed. `ia64-linux-gnu-objdump -d` of each expanded ELF and of the flat PROM image was read for every constant, width and branch below. Ghidra's decompiler was used for structure (callers, argument order). Addresses of the EFI component and of the SAL runtime are ELF addresses of the expanded file (the Ghidra export adds `0x100000`, and no Ghidra address is used here); `0xff......` addresses are PROM machine addresses.

| FIT entry | Type | Address in the image | Expanded size | sha256 of the expanded file |
|---|---|---|---|---|
| 11 SAL runtime | `0x12` | `0xff677000` | 996,184 | `09a4c6b8160238071daeb93b7771b806f5f80d04e32f5aa470b6386738190b72` |
| 12 BIOS emulator | `0x13` | `0xff6b6c00` | 619,440 | `4f2c42619ab132bc598091143b8f510a5a3849f0c2ace2115ff4689925e6c4b1` |
| 13 EFI | `0x1f` | `0xff6cd6c0` | 2,454,584 | `d93276b087c8b6821e95f85dd2eaffb7ddcda858ce254dbd8c312a3a5ea6c4b8` |
| 14 driver archive | `0x22` | `0xff78cc80` | 860,160 (tar) | `bb432c82a85680995de521bd0e0d415d77714605992bc46d40f00c76c309cb9c` |

The EFI is an IA-64 ELF shared object (entry `0x5000`, one RWE load segment, 15 sections). It is a different build from the SHub 1 one (2,495,544 bytes there): it reads the SHub 2 chip registers, listed below.

## Short answers

| Question | Answer | Rating |
|---|---|---|
| Does `Shell>` need the base I/O blade, a disk, a TIO or a router? | No. The EFI's PCI root bridge asks SAL `0x02000056` for each segment and bus and builds a root bridge only for a non-null answer; with none it returns and start-up goes on. Console, memory map, SAL system table and the variable store are what it needs. | established for the root-bridge loop; inferred for the whole path (not run) |
| How does it reach `Shell>`? | Debug word bit 10 (`0x400`, "plain console") set: straight to the shell. Clear: the boot manager loop, whose default options end with the built-in shell. | established for the two branches in `MainEntry`; inferred for the fall-through to the shell (as on SHub 1) |
| What does the PROM hand over? | A `0x58`-byte record and the call `MainEntry(1, record)`; the layout differs from SHub 1 in the variable-store words. | established |
| What must the chip and the SAL runtime answer before the first prompt? | Section 3 and the checklist in section 4. | established (accesses); established (values) |

## 1. The hand-off record (SHub 2, `0xff51db70`, established)

`0xff519770` loads "SAL runtime", "Bios Emulator" and "EFI" ([to-shell page section 7](../../../devices/shub/shub2-to-shell.md#7-the-last-stage-and-the-console); its only chip access is the memory-present read `0x1_0010`), then `0xff51db70` allocates `0x58` bytes, zeroes them, fills the record, prints `SAL->EFI handoff at 0x%llx`, stores the record address and the value 1 as the two arguments, and the caller calls the EFI entry. The record, with the SHub 1 values from [efi.md](efi.md#2-the-hand-off-from-sal_b) beside it:

| Offset | SHub 2 value | Builder | SHub 1 |
|---|---|---|---|
| `0x00` | count of memory descriptors | `0xff4d5da0` (prints `%d memory descriptors at 0x%llx`) | same |
| `0x08` | pointer to the descriptor array | same | same |
| `0x10` | `0x1fffc00` | | same |
| `0x18` | pointer to the SAL system table (`0xe0` bytes, five entries, `SAL system table at 0x%llx`) | `0xff51e4c0` | same |
| `0x20` | 0 (no MPS table) | listing `0xff51dc60` | same |
| `0x28` | 0: the ACPI 1.0 RSDP builder only stores 0 | `0xff580060` | same |
| `0x30` | pointer to a `0x24`-byte ACPI 2.0 RSDP (`RSD PTR `, revision 2; `ACPI 2.0 rsdp at 0x%llx`) | `0xff57d9a0` | same |
| `0x38`, `0x40` | `0x1fffc00`, `0x1fffc00` (the SAL callback entry pair) | listing `0xff51dc26`, `0xff51dc56` | same |
| `0x48` | **6** (variable-store bank count) | listing `0xff51dc2c`, `0xff51dc36` | `0x10` |
| `0x50` | **`0x20000`** (variable-store bank size) | listing `0xff51dc3c`, `0xff51dc50` | `0x10000` |
| `0x58` to `0x70` | beyond the allocation (the record is `0x00..0x50`, `0x58` bytes); EFI reads these four words past its end | | same |

Descriptor array (`0xff4d5da0`; structure from the decompiler, the types and constants re-read): per populated node and bank an entry of type 7 (conventional) when the memory record's bit 0 is set, type 8 (unusable) when clear, with a length of the bank size less one thirty-second; with attribute 9; then one type `0xb` (memory-mapped I/O) entry of attribute `0x8000000000000001` for the 16 MiB at `0xff000000`. EFI asserts if no conventional entry exists, so one populated bank is the minimum ([efi.md](efi.md#2-the-hand-off-from-sal_b)). The arithmetic of the base and length was not checked in the listing.

**The four words past the record.** As on SHub 1: the record is `0x00..0x50` and the allocation is exactly `0x58` bytes, yet EFI reads `+0x58`, `+0x60`, `+0x68` and `+0x70`, past the end of it, so it reads whatever the arena holds there. A model that builds its own record should write zeros there (no option ROM table, a null core-image record). Established for the sizes; the arena contents unknown, as on SHub 1.

## 2. The EFI start-up on SHub 2 (`MainEntry`, established)

`MainEntry(1, record)` returns at once when the first argument is 0 (`0x5016`). In order (listing addresses in the EFI component): `PlInitializeTables` (called at `0x510c`), `PlInstallMemoryMap` (`0x513c`), the record's pointers installed as configuration tables (`+0x18` SAL system table, `+0x20`, `+0x28` and `+0x30` as written in section 1; the call is made for each, and what the installer does with a zero pointer was not read here; the option ROM table only when record `+0x58` is non-zero), `PlInitSalPalProc(record +0x38, +0x40)` (`0x54cc`), `PlTimer(1, 10, handler)` (`0x54fc`), `InitializeLib`, `BuildEfiCoreImageHandle` (record `+0x68`, `+0x70`), `PlInitWatchdogTimer`, `SnStartIo` (`0x558c`: SAL `0x02000045` with a 16 MiB pool buffer), `PlInstallBaseDevices(1, record +0x48, +0x50)` (`0x55bc`), the language variables, then the driver registrations. The registration list is the SHub 1 one name for name: `AltixPciRootBridge`, `PciBus`; with debug word bit 10 clear `USBOhciHC`, `UsbBusDriver`, `UsbKeyboardDriver`, `UsbMouseDriver`, `USBMassStorageDriver`, `PciVgaMiniPort` and `VgaClass` (only if a VGA device was chosen), `GraphicsConsole`, `SNSerialConsole`, `Terminal`, `ConPlatform`, `ConSplitter`, then connect and set the console variables; with it set only `SNPlainConsole` and `ConnectAllDriversToAllControllers`. Then `SNConsoleCallbackRegister(1)` (SAL `0x0200002d`), the banners, `SataBus`, `ScsiBus`, `ScsiDisk`, `Ioc4AtapiScsiPassThru`, `QlogicScsiPassThru`, `Sil0680ScsiPassThru`, `DiskIo`, `Partition`, `Fat`, `Snp3264`, `PxeBc`, `PxeDhcp4`, `PlLoadDrivers` (the type `0x22` archive: `drv_fpswa.efi`, `drv_lsisas.efi`, `drv_b57undi64.efi`), and `PlInitializeInternalLoad`, which installs the protocol the built-in shell option is made from (GUID `d65a6b8c-71e5-4df0-a909-f0d2992b5aa9`).

The last step (`chipset_dipsw_get(10)` at the end of `MainEntry`):

- **bit 10 clear:** an endless loop that runs the internal commands `bootmgr` and `bmaint` (`InitializeBootManager`, `0x9760`: read variables, load drivers, `BmBootNextOption`, then `BmBootMenu` forever). With no `Boot####` variable `BmSetDefaultBootOptions` makes one option per removable block handle, then per file system, per simple network and per internal-shell handle, writes `BootOrder` as 0, 1, 2, ... and `Timeout` as 7 (`0x141a20`, read here). `BmBootMenu` runs `BmLoad` on the first option after the timeout and moves to the next on failure (`0x143960`). **Established** for those routines; **inferred** that an empty machine ends at the shell option (the loop was read, the end state not run), as on SHub 1.
- **bit 10 set:** prints, `BmPlatBanner` (`HinvReport`), `ConnectAll`, `PlStartShell` (`0x6600`): it registers the shell's built-in commands and then runs the internal command `nshell` (UCS-2 string at `0x1a7f08`). The prompt string `%EShell> ` is printed by `NShellPrompt` (`0x105f90`); that `nshell` leads to `NShellPrompt` is inferred (the call chain was not followed). Established for `PlStartShell`.

Both branches test the same register, so the L1's answer to the debug-switch request (`0x0001`, [to-shell page](../../../devices/shub/shub2-to-shell.md#7-the-last-stage-and-the-console)) decides. The PROM asks on the console when the L1 does not answer; which word a 4700 gets is unknown.

## 3. What the EFI and the SAL runtime touch before the first prompt

**Chip registers read by the EFI itself on the paths read (listing). The list covers those paths, not every path of the component.**

| Register | By | Use |
|---|---|---|
| R `0x2_101d_0380` (8 bytes, `chipset_dipsw_get`, `0x1349a0`) | `MainEntry` | the debug word; bit 10 chooses the console and the shell route. The same word the PROM stages write ([to-shell page](../../../devices/shub/shub2-to-shell.md)). SHub 1's EFI read `0x81_5003_1560` instead |
| R `0x2_101c_0000` (`chipset_rtc_time`, `0x134010`) and `0x2_1006_0700` (`chipset_rtc_period`, `0x133fa0`) | `Stall`, timers, time | the real-time counter and its period: period = ((register >> 4) & `0x3ff`) x 10 + 10. `chipset_rtc_sleep` (`0x134130`) busy-waits on the counter and loops forever if it does not advance. With `cpuid[2]` = `0xaeeeeeee8badbeef` the wait is shifted right by 7 and the spin delay skipped |
| R `0x2_2011_0000` (the V node-address register, through `chipset_load_mmr` `0x1347b0`) | the `hwcfg_*`, `kl_config_*` and `pcibr_*` routines (411 immediates of the address in the component; 201 in `hwcfg_*`, 35 in `pcibr_*`). On the bit-10 path `HinvReport` reaches it through `hwcfg_summary` and `hwcfg_traverse_same_nasid` (`0x178110`; reads at `0x1781b6`, `0x178216`, `0x178256`) | the node-address split the PROM stages also read ([to-shell page](../../../devices/shub/shub2-to-shell.md)); a model needs the V value the PROM stages already use |
| R `0x2_1006_0f00` (node id, bits 63:32) and R `0x2_101d_0c00` (read in the listing; the decompiler shows the word at `+0x38` of what it holds being used as a mask) | `chipset_get_nasid` (`0x134340`) | the local NASID, masked; the second register must read back what the PROM stored there |

**SAL calls EFI makes (ids found as `movl` immediates in the EFI component; arguments from the call sites; the SAL runtime table is `0xb4590` in the expanded runtime).** Only those on the path to `Shell>` are listed.

| Id | EFI caller | What the SHub 2 runtime does |
|---|---|---|
| `0x02000045` | `SnStartIo` | forwarded to the PROM (`0xff544b10`) with the buffer, its size `0x1000000`, 0 and 1: `0xff551a80` calls a set-up of the 16 MiB pool (`0xff551220`, only when the third argument is 0) and rebuilds the I/O objects (`0xff54d6e0`, `0xff569520`, `0xff58e350`, `0xff54f8e0`, `0xff550430`, `0xff54d9b0`, `0xff568b60`, two calls on the object at offset `0xc0` of the structure the word at `0x1000040` points to); status 0 on success, -3 otherwise. `SnStartIo` ignores the result. The bus part is read in [the PCI buses](#the-pci-buses-who-builds-them-how-segments-are-numbered-what-0x02000056-needs); the other bodies were not |
| `0x02000021`, `22`, `23`, `26`, `28`, `29`, `2b`, `2c` | the consoles | runtime handlers (`salruntime_console_*`): each calls the console device of the CPU (`get_rt_console_device`: a per-CPU table indexed by the word at offset `0x88` of the structure the word at `0x1000040` points to) through its method table (puts at `+0x30`, poll `+0x10`, read-char `+0x18`, flush `+0x38`). Status -3 on a failed put or read. Where the device's characters go (the L1 over the UART, [shub2.md](../../../devices/shub/shub2.md)) was not traced for the runtime: unknown |
| `0x0200002d` | `SNConsoleCallbackRegister(1)` | `0xff4f4d50`: for each node in the node list at `0x1000038 + 0x18` it builds a console object (`0xff4cf140(0x8c, ...)`) and stores it at node record `+0xe8`; -1 when one cannot be built or the call is repeated. EFI's use of the status was not read |
| `0x02000008` | `PlInitNvVarStoreFlash`, the variable engine | forwarded to `0xff53bb60`. **New on SHub 2:** op 4 accepts a bank count below 7 and a bank size up to `0x20000` (else it zeroes the count and returns -2); ops 2 and 3 address flash byte `0x140000 + bank * 0x20000 + offset`; op 1 takes block `bank + 10` (decimal) and is read as an erase of the bank's 128 KiB, inferred from SHub 1 parity (SHub 1 uses `0x10 + bank`). So the store is 6 banks of 128 KiB at flash `0x140000..0x1fffff`, not SHub 1's 16 x 64 KiB at `0x100000`. Per-node flash methods (`+0x40` map, `+0x48` reset, `+0x50` probe) and the "Flash PROM on node %d not writable" message are as on SHub 1. A failed probe is not an error ([efi-boot.md](efi-boot.md#1-boot-options-and-the-variables), SHub 1) |
| `0x0200000a`, `0x0200000b` | set and get time | `0xff42f290`, `0xff42efa0`: time from the PROM's clock object (reached through the word at `0x1000038`, offset `0x48`); -3 when it fails. Where the clock object's value comes from was not read |
| `0x02000056`, `0x02000057`, `0x02000052`, `0x01000010`, `0x01000011` | the PCI root bridge | one handler `0xff542e20`; for no I/O the answer to `0x56` is a null bus ([TIOCP storage contract](../../../devices/tiocp/storage-contract.md)) |
| callback `0x6000` (the timer) | `PlTimer(1, 10, ...)` | `salruntime_timer` (`0x4f50`): op 1 `cpu_timer_start` stores the RTC time and the two handler words in the CPU's record, takes the ITC frequency from PAL's frequency ratios or, when that is -1, twice the chipset's front-side-bus frequency, and sets the interval timer: `ar.itc` := 0, then `cr.itm` and `cr.itv` (listing `0xff4b4090..0xff4b40cc`); op 3 cancels; any other op returns -2 |

**The PCI root bridge loop** (`InitializeAltixPciRootBridge`, `0x34810`, structure from the decompiler). It calls SAL `0x56` for segment s, bus b. With the PROM's PCI-domain state off it walks segment 0 and buses 0 to `0x20`; with it on, segments 0 up to the PROM's maximum and bus 0 each. A non-null bus pointer gets a `0x180`-byte root bridge record (signature `0x66696f69`, the bytes `ioif`), a device path and a scan of devices 0 to 31, functions 0 to 7 by config reads through SAL `0x01000010` (register 0 as 2 bytes, then `0x10` bytes of header); a vendor of `-1` ends the device. A null answer builds nothing. A failure to allocate returns 0 from the driver, which EFI ignores.

### The first SHub 2 accesses after the hand-off

The PROM's own last access before the jump is the memory-present read `0x1_0010`. After it, addresses below are link addresses in the expanded ELF files; a run sees them moved by each component's load address. Local-window offsets are added to `0x8000_0002_0000_0000`.

**From EFI's own code.** Following the direct calls of `MainEntry` in order, the first one that reaches a SHub 2 register is `PlEFIDebugVariable` (called at `0x5750`), and the access is the debug word:

| Step | EFI address |
|---|---|
| `MainEntry` calls `PlEFIDebugVariable` | `0x5750` |
| it calls `chipset_dipsw_get` | `0x915c` |
| `chipset_dipsw_get` (`0x1349a0`) calls `chipset_load_mmr` with `0x101d_0380` | `0x1349dc` |
| the 8-byte load, in `chipset_load_mmr` (`0x1347b0`) | `0x1347c0` (bundle) |

The same word is read again from `MainEntry` (`0x58e0`) and `SetConsoleVariables` (`0x9060`). The access and its path are **established**; that nothing earlier in EFI's code touches the chip is **inferred**, since indirect calls (boot services, protocol methods) were not followed. `chipset_rtc_time` (`0x2_101c_0000`, period from `0x2_1006_0700`), `chipset_get_nasid` (`0x2_1006_0f00`, `0x2_101d_0c00`) and the hardware-inventory reads come through such calls or later.

**From the SAL runtime, on EFI's behalf.** EFI's SAL calls run first. `PlTimer` (called at `0x54fc`) arms the timer: the runtime's `salruntime_timer` (`0x4f50`) calls `cpu_timer_start` (`0x16a90`), which at `0x16b50` calls `chipset_rtc_time` (`0x6d0d0`): an 8-byte load of `0x2_101c_0000` (in `chipset_load_mmr`, `0x120f0`, bundle `0x12100`), then `0x2_1006_0700`. **Established** for the runtime's call chain; **inferred** that `PlTimer`'s call reaches it (the dispatch of the callback was not re-read). `SnStartIo` (`0x558c`) then enters the PROM through SAL `0x02000045`, and `PlInstallBaseDevices` opens the variable store; what the PROM code behind `0x02000045` touches is **unknown**.

**Console and UART.** The runtime's SHub 2 console driver (`sc_shub2_init` `0x6ad20`) uses the node's own window, in the node-addressed form the PROM uses:

| Offset | Access by the runtime | Where |
|---|---|---|
| `0x1003_8180` | read bit 0: set means input waiting | status routine `0x6a4c0` |
| `0x1003_8080` | read bit 0: clear means it can send | `0x6a4c0` |
| `0x1001_0000`, `0x1001_0080` | read bits 31 and 32 (event words) | `0x6a4c0` |
| `0x1001_0008`, `0x1001_0088` | write `0x1_8000_0000` (clears those bits) | `sc_shub2_init` |
| `0x1000_0d80`, `0x1000_0e00` | write (UART interrupt pair) | `sc_shub2_init` |
| `0x1003_8000 + 0x80 n` | the queue words (`sc_shub2_dev_reg_offset` `0x6c120`) | driver methods |
| `0x101d_0100`, `0x1003_8200` | the addresses the driver's state and pushed-data accessors return | `0x6c160`, `0x6c180` |

**Established** for the offsets and the status tests; which of these the runtime issues before the first prompt was not traced.

## The PCI buses: who builds them, how segments are numbered, what `0x02000056` needs

Addresses `0xff......` are in the 10.54 image. "State" is the PROM's I/O state block, the word at `[[0x1000040] + 0x40]`.

**The buses are built inside the EFI's `SnStartIo` call, not before the hand-off.** The only store that installs the state block is at `0xff551306` in `0xff551220` (established: a register-tracking scan of the PROM's stores to that slot found no other). `0xff551220` runs from `0xff551a80` when its third argument is 0, and from the domain-mode routine `0xff551740`, which needs an existing state. `SnStartIo` passes `0x02000045` the arguments `(buffer, 0x1000000, 0, 1)`; the handler `0xff544b10` calls `0xff551a80` at `0xff544bac`. So a TIOCP's attach, BAR placement and the `PCI SEGMENT PCIBUS BRICK` topology table all happen in that call (inferred: attach appends to a list in the state block, and no earlier creator was found).

The path to the attach, from `0xff551a80`:

| Step | Address | What has to hold | Rating |
|---|---|---|---|
| Node records and hub operations | `0xff551abc`, `0xff551acc` | nothing read | established |
| Walk the TIOs | `0xff56973c` calls `0xff56d2b0` | the configuration object's byte `+5` equals the local one (`0xff56d440`; a partition number, inferred) | established (compare), inferred (meaning) |
| TIO flag 2 | `0xff56d45c` | the TIO's flag 2, bit 34 of its `0x901d_0000`, reads 0; else the TIO is skipped with no corelet access. The accessor is the object's `+0x100` method; its match to `0xff4b1580` is by the table layout (inferred). An early step (`0xff4ca610`) sets the flag when its method returns 0 or less, and the TIO bring-up step `0xff4ca6f0` also requires it clear | established (test), inferred (register) |
| Widget scan | `0xff56d48c` calls `0xff56cc50` | corelet identity words ([readers](../../../devices/tio/prom-access-shub1.md#3-corelet-probing-and-the-0xe020-test-established)) | established |
| Driver match | `0xff56cb90`, `0xff58e240`, table `0xff650b98` | part `0xe000` or `0xe010`, manufacturer `0x24`: enters `0xff569f40` ([attach](../../../devices/tiocp/prom-attach.md)), which also needs a slot-type word it accepts | established |
| Bus map and numbers | `0xff551b3c` calls `0xff54f8e0`, then `0xff54e770` at `0xff54faec` | | established |

**The segment number is a count of I/O modules plus a board table, not the NASID.** `0xff54e770` gives each new `module.slab` string the next index k (`0xff58ecc0`, table at state `+0x50`, count `+0x58`) and adds `16 * k` to the bus base of the slot-type word and corelet ([table](../../../devices/tiocp/prom-attach.md#the-bus-base-per-board-type-and-corelet-established), slab already included). The first TIOCP of a `0x300` IA blade on corelet 0 is 0 + 1 = 1. With domains on, that number is the segment (soft `+0xc`), the bus (`+8`) is 0, and state `+0x28` keeps the highest segment (`0xff54e946`).

**The domain state is state `+0x10`, a PROM memory word, not NVRAM, an L1 variable or a chip register.** `0xff551220` sets it to 1 (`0xff551640`), so it is on when the EFI runs, on a model as on a 4700 (established). Only OS calls change it later: `0x02000055` with `max_segment_number` prefilled 0 turns it off, and prefilled non-zero turns it on (`0xff543770` to `0xff543abc`).

**The lookup.** `0x02000056` (case `0xff543ac0`, lookup `0xff54ea30`) walks the bus list at state `+0x80`, then the list at `+0xa0`, for a bridge record with segment `+0xc` and bus `+8` equal to the arguments. The EFI reads the same `+0x10` and `+0x28` (EFI `0x348c6`, `0x34a20`) and, with domains on, asks bus 0 of segments 0 to the maximum. So segment 1 bus 0 is asked and found once the attach has run; with domains off it would ask segment 0 buses 0 to `0x20` and find bus 1. A null answer means the attach did not run or did not build a bus, not that the EFI asked the wrong segment (inferred).

A model therefore supplies no domain setting. It needs the TIO walked (partition byte, flag 2 clear), the corelet words and slot-type word, and the registers of the attach. The EFI's configuration reads then go through `0x01000010` with `segment << 24 | bus << 16 | device << 11 | function << 8 | register` (EFI `0x39a06` to `0x39ab0`), device 1 for the controller.

## 4. Ordered checklist for a model that must reach `Shell>`

1. **The PROM stages to the jump** as in the to-shell page, with the L1 answering debug-word request `0x0001` (bit 10 set to go straight to the shell; clear to see the boot manager). *(established; the code was read)*
2. **Memory.** At least one populated bank with the memory-present read `0x1_0010` non-zero, so the descriptor builder emits a type 7 entry. *(established; the code was read)*
3. **FIT components** present: "SAL runtime" (`0x12`), "Bios Emulator" (`0x13`), "EFI" (`0x1f`), and the type `0x22` archive if the drivers are wanted. *(established; the code was read)*
4. **At the jump:** `MainEntry(1, record)` with the record of section 1; zeros for the words read past the record (`+0x58`, `+0x60`, `+0x68`, `+0x70`); `+0x48` = 6 and `+0x50` = `0x20000` for the store geometry. *(established; the code was read)*
5. **Chip words the EFI reads:** `0x2_101d_0380` (debug word), `0x2_101c_0000` advancing with `0x2_1006_0700` giving a plausible period, `0x2_1006_0f00`, the pointer at `0x2_101d_0c00` the PROM wrote, and `0x2_2011_0000` (read by the hardware-inventory routines on the bit-10 path). The list covers the paths read. A frozen RTC hangs `Stall`. *(established; the accesses are established)*
6. **SAL runtime** answering the console ids with status 0 and the character or ready flag, `0x02000045` with status 0, `0x02000008` ops 4, 2, 3 and 1 with the geometry above (a flash that does not probe still works for the current boot), `0x0a`, `0x0b`, `0x0200002d`, and the physical-mode forwarding of the ids that use it. *(established; the calls were read; the console's data path is unknown)*
7. **Timer.** The CPU's interval timer (`ar.itc`, `cr.itm`, `cr.itv`) must run and interrupt: `PlTimer` arms it at start-up and the boot manager's 7 second countdown and every EFI event timeout depend on it. Stall does not (RTC busy-wait). *(established; the arming was read; the dependence is inferred)*
8. **No PCI bus** needs to exist: a null bus from SAL `0x56` is accepted. To get a disk, see [the PCI buses](#the-pci-buses-who-builds-them-how-segments-are-numbered-what-0x02000056-needs). *(established; the loop was read)*
9. **PAL.** EFI calls PAL for the ratios and for cache flushes; exact calls and their tolerance were not read. *(unknown)*

## 5. Still unknown, and what would settle it

| Unknown | Route |
|---|---|
| Where the runtime's console characters go on SHub 2 and what the console device's method table does (per-CPU table indexed from the structure at `0x1000040`, offset `0x88`) | read `console_probe` and the `e` object's put and poll methods in the SAL runtime (`salruntime_console_*`, `console_shared_*`); the SHub 1 equivalent is [boot-sequence.md](boot-sequence.md#console-path) |
| What `0x02000045` does in full and whether EFI tolerates its failure | read `0xff551a80` and the objects it rebuilds; `SnStartIo` ignores the result |
| Where `0x0a`/`0x0b` get the time (`0xff42f290`, `0xff42efa0`, the clock object at offset `0x48` of the structure the word at `0x1000038` points to) | read the object's writer and `0xff42e870` |
| The values of the five SAL system table entries after the entry-point descriptor (`0xff51e030`, `0xff51e080`, `0xff51e0b0`, `0xff51e3e0`, `0xff51e440`) and the table's checksum rule | read the five writers; EFI uses only entry 0 ([efi.md](efi.md#3-configuration-tables-and-where-sn2-data-lives)) |
| The descriptor arithmetic (`0xff4d5da0`) and the `0xff4def70` range split | read the routines in the listing; the memory-map page for a lone node ([efi-boot.md](efi-boot.md#efi-memory-map-on-a-lone-node)) is the SHub 1 account |
| Whether the 4700 IA blade changes the EFI's start-up: a TIO and TIOCP only add root bridges and devices (section 3), but the node list at `0x1000038 + 0x18` also feeds the callback registration | read `0xff4f4d50` and `0xff4cf140` with a TIO node in the list |
| The debug word a real 4700 reports and so whether it boots to the menu or the shell | the L1 reply to request `0x0001`, or a console capture |
| PAL calls EFI makes (frequency ratios, cache flush, cache preload) | read `RtPlCacheFlush` and `PlTimer`'s callers in the EFI component |
