# The SHub 1 PROM's VGA path: what a graphics card must give the SAL 5.04 EFI

Question. What does the EFI in the SHub 1 PROM (`shub1snprom.bin`, snprom 10.54, SAL 5.04, sha256 `51ccf9ad830b85ee6c88d6d73d2512322a86454e63db51c57454679283a34617`) need from a graphics card to put its text console on a screen and reach `Shell>`? Is there a GOP or UGA framebuffer path? Must the card's option ROM run? This page reads the VGA selector, the VGA text drivers, the PCDP builder, the root-bridge accesses and the x86 BIOS-emulator component. The EFI start-up as a whole is on [efi.md](efi.md); the Prism graphics scoping note is [prism-graphics.md](../../../platforms/sn2/prism-graphics.md).

**Grades.** *established*: the routine or table was read in the image listing and the constants decoded. *established*: what the code needs, never a silicon fact. *inferred*: reasoned, reason given. *unknown*: not settled, with the route. *established* is not used: no real-hardware capture of this path is held. Nothing was run and no hardware was read.

**Method.** The FIT of the image was parsed (16-byte entries, type in the low 7 bits) and the gzip components expanded in the toolchain container; none is committed. Components, with the sha256 of each expanded file:

| FIT entry | Type | Expanded size | sha256 |
|---|---|---|---|
| 9 SAL runtime | `0x12` | 918,824 | `b511c487d88757f47a5fa1a969853c01c91d353475fe05f28c7991c3af1c4a9d` |
| 10 BIOS emulator | `0x13` | 619,440 | `885ca03aae475502fb051435344e98307d6ba62a0e7639a24c4dfce1ef57d737` |
| 11 EFI | `0x1f` | 2,495,544 | `801b45c8d2a688dc235d20247a934924a354adba5a0cfc1e5e4d13084dcd9e7e` |
| 12 driver archive | `0x22` | 860,160 (tar) | `1c04b330f86095a087bb95abc25007c746d93e4f0b6374e49bbe28c479cda384` |

The EFI and the BIOS emulator are IA-64 ELF shared objects with a dynamic symbol table (2,701 and 534 entries), so most routine names below are the image's own. Addresses are ELF virtual addresses of the expanded file unless written `0xffNNNNNN`, which are machine addresses in SAL_B (the flat image at `0xffa00000`, gp `0xffd98000`). A decompiler's output (which adds `0x100000` to ELF addresses) was used for structure; every constant, width and branch quoted was re-read in the `ia64-linux-gnu-objdump` listing. A gp-relative `addl` was resolved by hand against the `.rela` table and the string pool.

## Short answers

| Question | Answer | Rating |
|---|---|---|
| Is a GOP framebuffer present? | No. The GOP GUID `9042a9de-23dc-4a38-96fb-7aded080516a` occurs nowhere in the 6 MiB flash image, nor in any expanded component; the strings "GraphicsOutput", "Graphics Output" and "BitsPerPixel" are absent too. The same search finds the GUIDs of Simple Text Output, PCI I/O, PCDP and UGA Draw, which proves it can hit | established |
| Is UGA present? | The protocol GUIDs are (UGA Draw at ELF `0x205848` and `0x204738`, UGA I/O at `0x20db68`, `0x204760` and `0x1fe360`, UGA Splash at `0x205858`), and the `GraphicsConsole` driver is a UGA Draw consumer. Nothing in the image that sits on a PCI device installs UGA Draw, so `GraphicsConsole` has nothing to bind to. | established for the GUIDs and the consumer; inferred for "no producer" |
| What draws the text on a VGA card? | `PciVgaMiniPort` and `VgaClass`: an 80x25 colour text console written straight into legacy VGA memory `0xb8000` and the CRTC at ports `0x3d4`/`0x3d5`. No mode is ever programmed by the EFI | established |
| Does the shell need the card's option ROM executed? | Not the EFI. It never calls the BIOS emulator, never programs a mode, and only copies the ROM image into memory. But it assumes the card is already in colour text mode 3. The PROM (SAL_B), not the EFI, runs a VGA card's ROM through the emulator during I/O set-up unless the POD variable `NoBiosEmu` is set. A device that powers up in standard text mode needs no ROM | established for the EFI and the PROM code; inferred that a real FireGL board cannot reach text mode without its ROM |
| Is a standard-VGA text console enough to reach `Shell>`? | Yes for the EFI's own needs, listed under [the contract](#the-contract-for-a-card-or-a-model). The shell is also reachable with no VGA device at all: the serial console is always present ([efi.md](efi.md#4-the-console)) | established |

## 1. Choosing the VGA device: `NoVGA`, `VGACons` and SAL `0x0200005d`

`MainEntry` (`0x5000`) reads the EFI variable `NoVGA` (UCS-2 string at `0x1abaf8`) once, early. If it exists, VGA is skipped: the notice "VGA drivers disabled due to NoVGA EFI Shell variable set." is printed after the banner and neither `SnSelectVGAConsole` nor `PcdpSetup` runs. Otherwise `MainEntry` calls `SnSelectVGAConsole` (`0x7db0`, call at `0x651c`), registers the drivers `PciVgaMiniPort` (string `0x1ac140`), `VgaClass` (`0x1ac160`) and `GraphicsConsole` (`0x1ac0b8`) as part of the bit-10-clear driver set (order: [efi.md](efi.md#4-the-console)), and calls `PcdpSetup(selection)` (`0x20e60`, call at `0x607c`).

`SnSelectVGAConsole(out)` writes 0 to the out word first. It reads the EFI Shell variable `VGACons` (`0x1ac3a8`, global variable GUID at `0x203bc8`) with a probing `GetVariable`; only a `BUFFER_TOO_SMALL` answer goes on. The value is a UCS-2 string `ssss:bb:dd.f` or `ssss:bb:dd:f`: segment (up to 4 hex characters), bus (2), device (2), function (2), parsed with `xtoi`. A bad format prints "ERROR: Invalid format for EFI VGACons variable specified." (the print path reads r38 = 1) and a failed SAL call "ERROR: Device specified by EFI VGACons variable is not valid." (r38 = 2, with the hints "Device specified must be a VGA display device." and "Use the 'pci' command to see available VGA devices."). With a good string it calls SAL `0x0200005d(segment, bus, device, function)` and, when the status and `v0` are both 0, stores the selection as `segment << 28 | bus << 20 | device << 15 | function << 12` in the out word. With no `VGACons` variable nothing is selected. All established.

**SAL `0x0200005d` in SAL_B** (dispatcher `0xffb1e660`, jump-table entry `0xffb1f5f0`; the table is `gp - 2043232` and each 8-byte entry is relative to its own address). The case builds a devfn from its third and fourth arguments (`device << 3 | function & 7`), looks the device up on that segment and bus with `0xffb2aeb0` (the lookup SAL `0x57` uses), calls `0xffb3e7b0`, stores its result in `v0` and returns status 0. `0xffb3e7b0` returns 1 (failure) for a null record or when the class test `0xffb3e6a0` fails. That test reads the class bytes at config offsets `0x0b`, `0x0a`, `0x09` (through `0xffb3c0c0`, a config read of a device record) and passes only for **base class 3, subclass 0, programming interface 0**: a VGA-compatible controller, class code `0x030000`. On success it sets bits 1:0 of the command register (`or 3`, config write helper `0xffb3c330`), clears bits 1:0 of the command register on other VGA-class devices of the same bus, clears VGA-enable (bit 3, `and 0xfff7`) in the bridge control register (offset `0x3e`) of sibling bridges, and walks the parent chain setting VGA-enable (`or 8`) in each bridge's bridge control. Constants and branches read; which devices each clear reaches is read from the loop structure, not from a run (inferred). A TIOCA is a host bridge, not a PCI-to-PCI bridge, so on a Prism pipe the bridge steps have nothing to act on (inferred).

## 2. `PciVgaMiniPort` and `VgaClass`: the text console

**What a handle must look like (`PciVgaMiniPortDriverBindingSupported`, `0x626f0`, established).** Open `EFI_PCI_IO` (`0x1fe8e8`) by driver, read the first 16 dwords of config space (`Pci.Read`, width 2, count 16), and require all of: command register (offset 4) bits 0 and 1 both set (I/O and memory decode enabled), programming interface 0, subclass 0, base class 3. Anything else returns `EFI_UNSUPPORTED` (`0x8000000000000003`). Vendor and device IDs are never tested, nor is any BAR. The PROM sets command `7` on every function whose BARs it could place ([TIOCA set-up](../../../devices/tio/prom-access-shub1.md#4-tioca-set-up-by-the-prom-register-by-register-established-roles-from-the-kernel-header)), and SAL `0x5d` sets bits 1:0 again for the chosen device.

**What it installs (`...DriverBindingStart`, `0x62920`, established).** An `EFI_VGA_MINI_PORT_PROTOCOL` (GUID `0x1fe8f8`) instance with signature `PVMP`, `SetMode` = `PciVgaMiniPortSetMode` (`0x62f10`, which returns at once: it does nothing), `VgaMemoryOffset` = `0xb8000`, `CrtcAddressRegisterOffset` = `0x3d4`, `CrtcDataRegisterOffset` = `0x3d5`, the three BAR indexes all `0xff` (the PCI I/O "pass-through" index, so the offsets are absolute legacy addresses on the root bridge, not BAR-relative) and `MaxMode` = 1.

**What `VgaClass` does with it (`0xba200` Supported, `0xba3e0` Start, established).** It builds `EFI_SIMPLE_TEXT_OUTPUT` on the handle (signature `VGAC`) with `MaxMode` from the mini port, so one mode: 80 columns by 25 rows (`VgaClassQueryMode`, `0xbb990`, would also answer 80x50 for mode 1, but the mode count is 1 and mode 1 is unreachable). Output writes a 16-bit cell (`attribute << 8 | character`, default attribute from `SetAttribute`, values below `0x80`) at `0xb8000 + 2 * (row * 80 + column)` through `PciIo.Mem.Write` with BAR `0xff`; `ClearScreen` fills the page with `0x0720` cells. The cursor is moved by writing the CRTC index `0x0e` then the high byte of the cell number and index `0x0f` then the low byte, as two index/data writes at `0x3d4`/`0x3d5` (`0xbbc30`; the immediates 14 and 15 read at `0xbbc4c` and `0xbbc60`). The cursor-shape helper (`0xbbce0`) was not decoded. `SetMode` calls the mini port's `SetMode`, which does nothing.

So the EFI never writes the miscellaneous-output register, the sequencer, the graphics controller, the attribute controller or the DAC. It relies on the card already being in colour text mode with CRTC at `0x3d4`, the text window at `0xb8000` and the I/O address select bit set: **established**. Whether a given card gets there on its own is the option-ROM question (section 5).

## 3. How the accesses reach the card

The PCI root bridge object the EFI builds per segment and bus ([efi-shub2.md](efi-shub2.md#3-what-the-efi-and-the-sal-runtime-touch-before-the-first-prompt) has the SHub 2 loop; the SHub 1 `InitializeAltixPciRootBridge` is `0x35df0`) forwards, all established:

- **I/O ports** (`AltixRootBridgeIoRead` `0x3a270`, `...IoWrite` `0x3a830`, both through `AltixRootBridgeIoStore`/`...Load` `0x3a0f0`/`0x39f70`) by SAL `0x02000052` (`IOIF_PCI_SAFE`): segment and bus from the record at `+0xb0` and `+0xb8`, space 0, a write flag, the port, the width, a data pointer ([SAL page](sal/README.md)). The record's I/O range check is `[0, 2^64-1]` (stores at `+0xd0` and `+0xd8`, value `-1` at `0x35fcc`), so every legacy port, `0x3b0` to `0x3df` included, passes. SAL_B hands the call to the bus object's I/O method.
- **Memory** (`AltixRootBridgeIoMemWrite` `0x390b0`): the address is range-checked against the record's memory window and then added to the bus object's **legacy memory base** (`+0x18`); the access is a plain uncached store (`mf.a` around it). `0xb8000` therefore lands in the TIOCA's 1 MiB legacy memory window ([TIO PROM access](../../../devices/tio/prom-access-shub1.md#4-tioca-set-up-by-the-prom-register-by-register-established-roles-from-the-kernel-header), `tioca_bus_fixup`).
- **Config space** (`Ia64PCIRead` `0x1f420` and the root-bridge `PciRW` `0x3adf0`): SAL `0x01000010` read or `0x01000011` write. `Ia64PCIRead` forms the first argument as `bus << 16 | device << 11 | function << 8 | register`, the second as the width in bytes (1, 2 or 4) and the third as 0; the data comes back in `v0`. A status other than 0 leaves the destination unwritten.

## 4. The PCDP entry that tells Linux about the VGA console

`PcdpSetup` (`0x20e60`) runs only when `NoVGA` is unset. It reads `ConOutDev` (`0x1ac3e8`), lists every handle that carries the VGA mini-port protocol (`LocateHandleBuffer`, error text "LocateHandleBuffer returned error %r"), keeps those whose device path matches a `ConOutDev` instance, and for each calls `PcdpAddPciDevice` (`0x207c0`) with the handle's PCI location (`PciIo.GetLocation`) and a primary argument. That argument is 1 only when a `VGACons` selection is non-zero and its segment, bus, device and function all equal the handle's (compares at `0x211d0` to `0x212bc`); otherwise it is 0 (`0x211f0` to `0x2121c`). The table is the HCDP/PCDP configuration table of [efi.md](efi.md#3-configuration-tables-and-where-sn2-data-lives) (signature `HCDP`, revision 3, 2 KiB).

### The primary flag without `VGACons`

**A record is marked primary with or without `VGACons`** (established). When the selection is zero, or matches no handle, `PcdpSetup` (`0x21410` to `0x2142c`) calls the routine at `0x1feb0` with index 0 (call at `0x2151c`). That routine walks the device records, clears bit 0 of every record's flags and writes the header back (`0x200fc` to `0x2012c`), picks the record with the lowest segment, bus, device and function, and sets bit 0 on it (`0x202a0` to `0x202dc`). A selection that matched no handle first prints "INTERNAL ERROR: Could not find specified VGA console in the EFI Console list!". On success `PcdpSetup` prints "Default " (`0x214c0`) and then "Kernel VGA console device selected: [%04x:%02x:%02d.%02d]"; with no record it prints "...: NONE". So `VGACons` only chooses which card is primary. With one VGA card the table is the same either way.

The routine does not call the table checksum routine (`0x1f910`), so on the default path the flag is set after the checksum was computed (established from the calls). **Inferred:** the table then sums to 1, not 0. That matches two runs of a model, whose checksum bytes differ by one and whose records are otherwise equal. An all-zero location (0000:00:00.0) is never picked, because the walk starts above it (inferred from the compares).

Each device record is 41 bytes; the field layout is the DIG64 PCDP one that Linux's `sn_scan_pcdp` and `drivers/firmware/pcdp.h` define, matched here against the stores in `PcdpAddPciDevice` (`0x20b10` to `0x20de6`):

| Offset | Field | Value written |
|---|---|---|
| 0 | type | `0x0a` (console output, VGA) |
| 1 | flags | bit 0 primary: set for the `VGACons` device, or else by the default routine above |
| 2 | length | 41 (stored at the end) |
| 4 | efi_index | the device's index in `ConOutDev`, shifted left 3 and OR 2 (`0x20b4c`, `0x20b5c`); what the 2 means is unknown |
| 6 | interconnect | 1 (PCI) |
| 8 | PCI interface length | 34 |
| 10..13 | segment, bus, device, function | from `PciIo.GetLocation` |
| 14, 16 | device ID, vendor ID | `Pci.Read` of config offsets 2 and 0 (so these are the card's own IDs) |
| 18 | ACPI interrupt | 0 |
| 22 | `mmio_tra` | the bus object's word at `+0x18`, the **legacy memory base** |
| 30 | `ioport_tra` | the bus object's word at `+0x10`, the **legacy I/O base** |
| 38 | flags, translation | 2 and 3 (memory and I/O translation both valid) |
| 40 | VGA address-space descriptor count | one byte copied from the builder's frame; value not decoded |

Linux copies `mmio_tra` (uncached) and `ioport_tra` into its VGA console base addresses (`arch/ia64/sn/kernel/setup.c`, `sn_scan_pcdp`, linux-sn2 `master-epic-sn2` `641358e48ce9`), and only for a record whose primary flag is set and whose type is console-VGA. So Linux gets a VGA console without `VGACons`, on the lowest-addressed card, and prints "Disabling VGA console" only when the table has no VGA record: established from the two pieces of code, not run. Field offsets are inferred from Linux's structures; the type, length, interconnect and translation constants are established.

## 5. Option ROM and the x86 BIOS emulator

**Who runs the ROM: SAL_B, not the EFI (established).** The FIT component "Bios Emulator" (type `0x13`) is an X.Org-style `int10` environment around an x86 interpreter: exports `biosemu_post_vbios` (the entry, `0x33e0`), `xf86InitInt10` (`0x4c90`), `xf86ExecX86int10`, `setup_system_bios` (`0x6600`), `run_bios_int`, `PciConfigSpaceRW`, `PciIoSpaceRead`/`Write`, `PciMemSpaceRead`/`Write` and `biosemu_salcall`. Its message "Bios Emulator: posting bios for device [%04x:%02x:%02d.%02d] ..." is followed by "DONE" or "FAILED". Its environment copies the first 64 KiB of the ROM to `0xc0000` of a 1 MiB emulated memory, builds a stub system BIOS at `0xf0000` (date string "06/11/99", "PCI_ISA") and runs the ROM's init. Its only SAL calls are `0x01000010` and `0x01000011` (config), `0x02000052` (ports) and `0x02000021` (console character). It also reads the six BAR registers of the device and may rewrite them (`pcfg_read_long`/`pcfg_write_long` loop over offsets `0x10` to `0x24`); what it rewrites was not decoded.

SAL_B calls it from `0xffb3eb50` (the routine whose own message is "pciio_exec_rom: execing ROM"), which is itself called from the PROM's per-device set-up routine `0xffb3ef90` (the one that prints "pciio_device_setup: win %d is in space ..." and "pciio_pio_addr: ROM [...]", called from `0xffb2bf0c`, `0xffb3514c` and `0xffb439ac`). The conditions, from that routine's listing:

1. the device record's word at `+0x200` is nonzero (presumably the ROM size that `tioca_pci_init` stores when the expansion ROM BAR, config `0x30`, sized and was placed: "tioca_pci_init: Expansion ROM size %#x pci addr range %#08x-%#08x", or "No PCI space available for ROM BAR."; the store to `+0x200` was not traced);
2. the class test `0xffb3e6a0` passes (class code `0x030000`); the device is then made the legacy VGA device with `0xffb3e7b0`, the same routine SAL `0x5d` uses;
3. the ROM is mapped ("pciio_pio_addr: ROM [0x%lx..0x%lx]") and shadowed ("pciio_pio_addr: ROM shadow failed" otherwise);
4. the POD environment variable `NoBiosEmu` is not set. When it is, the PROM prints "NOTICE: PCI Rom Bios Emulation disabled via %s POD env variable" and skips the execution;
5. the machine is not the simulator (`cpuid[2]` is not `0xaeeeeeee8badbeef`, `0xffb3f266`).

All five were read in the listing. Which stage reaches the routine for a TIOCA bus, and when (at PROM start-up, or lazily on the first SAL `0x55` or `0x5f` I/O call), was not traced: unknown.

**What the EFI does with the ROM (established).** `AltixPciDeviceInit` (`0x185f40`) runs for each PCI function: SAL `0x57` for the PROM's device record, whose seven address slots (six BARs and the ROM) it copies into the `EFI_PCI_IO` BAR table; then `GetOpRomInfo` (`0x187740`) writes `0xfffffffe` to the expansion ROM BAR (config `0x30`, or `0x38` for a header-type-1 device) and reads it back to get the size (a read of 0 or `0xffffffff` means no ROM); and, when a size came back, `LoadOpRomImage` (`0x1879b0`) copies the ROM into pool memory image by image (a `0xaa55` signature at each 512-byte step, the PCI data structure's length at `+0x10` in 512-byte units, last-image bit `0x80` at `+0x15`) and publishes it as the PCI I/O `RomImage` and `RomSize`. `PciRomGetRomResourceFromPciOptionRomTable` (`0x186870`) can override that from the PCI option ROM table (GUID `7462660f-...`, only when the hand-off record's count word is non-zero; it is 0 in the SHub images read). Nothing in the EFI executes x86 code or EFI drivers from the image on this path; the only EFI loader of driver images is the type `0x22` archive ([efi.md](efi.md#1-the-container)). A model must tolerate the `0xfffffffe` write to the ROM BAR on every function, whether or not a ROM exists.

**Display start-up registers.** The EFI writes no ATI register (established for its text path). The card's ROM does, run by SAL_B as above; whether SAL_B writes any display register itself was not searched. The held ATI ROMs are the Onyx4 FireGL ones, not Prism ones. Their text mode 3 set turns on `CRTC_GEN_CNTL` bit 25 and ends by writing 0x20 to port 0x3c0; the sequence is in voyager `software/ucode/option-roms.md`, section "Text mode 3" (commit `2c6e2008f01d`). A function with no ROM BAR gets none of these writes, so a model without a ROM must itself present the reset state the EFI assumes: colour text mode, screen unblanked (inferred).

## The contract for a card or a model

What the 5.04 EFI needs to show its text console, one line per requirement (established unless marked):

1. A PCI function at `segment:bus:00.0` whose config space reads class code `0x030000` (base 3, subclass 0, programming interface 0). The EFI tests no vendor, device, header-type or BAR; a model that wants an AGP path adds the capability ([enumeration page](../../../platforms/sn2/prism-pipe-enumeration.md)).
2. Command register bits 0 and 1 writable and set (the PROM writes 7).
3. Config writes of `0xfffffffe` to offset `0x30` accepted; a ROM BAR that reads 0 means "no ROM".
4. The card in colour text mode at power-up or after the ROM: 80x25, text memory at legacy `0xb8000` (2 bytes per cell, so at least 4,000 bytes), CRTC index/data at ports `0x3d4`/`0x3d5` (miscellaneous output with the I/O address select bit set), cursor-location registers `0x0e` and `0x0f`. Legacy access must be routed to the card through the TIOCA's legacy I/O and memory windows (SAL `0x52` and the legacy memory base).
5. Nothing else: no EDID, no mode set, no video BIOS call, no framebuffer protocol. If the card has a ROM, SAL_B posts it first (unless `NoBiosEmu`), so a model that provides a ROM must provide one the x86 interpreter can run.
6. For Linux: nothing more. `VGACons` is needed only to choose a card other than the lowest-addressed one ([the default](#the-primary-flag-without-vgacons)).

**Reset state of an emulated standard VGA core: unknown.** A core that resets with the miscellaneous-output I/O select bit clear answers the CRTC at `0x3b4`/`0x3b5`, not `0x3d4`/`0x3d5`, and one that resets in a different memory map does not decode `0xb8000`. Whether a particular core comes up in the state item 4 asks for is a property of that core, not of the PROM; the PROM provides no step that would set it other than the ROM.

## Settled points for other pages

- For [prism-graphics.md](../../../platforms/sn2/prism-graphics.md): GOP is established absent, UGA protocol GUIDs exist but have no producer, and the text path is established. The shell does not need the ROM executed.
- `GraphicsConsole` binds only a handle with UGA Draw, which nothing produces; it does not complete `ConOut` when a VGA device is picked. The VGA text output is `VgaClass` (see [the console section](efi.md#4-the-console)).
- The BIOS emulator is called from SAL_B. Neither the `PciVgaMiniPort` nor the `VgaClass` driver calls it (see [the container section](efi.md#1-the-container)).

## Still unknown, and what would settle it

| Unknown | Route |
|---|---|
| Whether the PROM's per-device routine (`0xffb3ef90`) runs for a TIOCA bus, and when | trace the callers `0xffb2bf0c`, `0xffb3514c`, `0xffb439ac` back to the bus object's method table |
| What the emulator rewrites in the BARs while posting, and the ROM size and shadow limits it accepts | read `biosemu_post_vbios` (`0x33e0`) from `0x3540` and `xf86InitInt10`'s ROM copy (`0x5150`) |
| What a Prism graphics card's own ROM contains | a ROM image from a Prism card or a ProPack flash package. None was found in the chips or voyager image trees, the PROM flash image (no ATI PCI data structure) or one Library search |
| Whether `ConPlatform` adds the `VgaClass` device to `ConOut` so the shell's output is mirrored on the screen (expected from the sample implementation, not read) | read `ConPlatformTextOutDriverBindingStart` in the EFI |
| Cursor-shape registers (`VgaClass` enable-cursor helper `0xbbce0`) and the exact attribute handling | decode `0xbbce0` and `0xbbe10` |
| Whether the EFI ever produces UGA Draw through a path not found by GUID reference (a driver in a card's option ROM would) | a ROM image, or a search of the sample implementation's driver list against this image |
