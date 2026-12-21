# SGI Visual Workstation 320 and 540: open points from the HAL requirements page

From [software/visws/hal-requirements.md](../software/visws/hal-requirements.md). Each entry: question, routes tried, what would settle it.

## What loads XP and what it hands the HAL

[route: missing source] The firmware starts an ARC loader. Shipped XP's loader is BIOS-based and no public Microsoft source shows an ARC x86 path in it. The pre-release build 2223 disc is different: it still carries SGI's `ARCLDR.EXE` and
`ARCSETUP.EXE`, and its `TXTSETUP.SIF` names `ARCldr.exe` for the SGI computer type ([build page](../software/visws/hal-builds/xp-2223.md)). That HAL's reads of the loader block, the memory descriptors and the processor table are recorded
(HR-XP-22). Still open: what `ARCLDR.EXE` writes into the block (it is not a PE image and was not read), whether shipped XP kept any of this, and the setup block layout build 2223's setup driver expects. Settles it: reading the two
loaders, or our own loader that supplies the fields listed in HR-XP-22 and the table at physical `0x1e00`.

## XP HAL contract items not established from public Microsoft material

[route: missing source] For the build 2223 pre-release HAL the `HalInitSystem` phases, the dispatch-table slots it fills and the loader block fields it reads are read (HR-XP-21, HR-XP-22), and its interrupt-translator query is the Windows 2000 routine. Still open: whether
shipped XP's kernel wants other slots (its `HalDispatchTable` version is 3 in build 2223; later builds were not read) and how the shipped PCI bus driver asks for pin routing. Settles it: the same read of a shipped XP kernel and its non-ACPI HALs, or a run.

## XP x64 on a board whose processors cannot run x64

[route: design decision] The 320 and 540 take Pentium II and III processors. XP x64 needs long mode, so only an emulated board with the
Cobalt and Lithium chipset and a long-mode processor can run it. Whether a non-ACPI HAL boots on x64 is not established by Microsoft material:
Chappell's study says x64 has one HAL, and the Wikipedia article on Windows Server 2003 says x64 builds "strictly require ACPI" without naming a Microsoft source (that article is about Server 2003, not XP x64; the Ntdetect.com article says only that Vista and later HALs are ACPI-only; a vendor advisory link returned an error and is not cited). The build 2223 disc adds nothing for x64: it is the 32-bit retail
disc, `halborg.dll` is a 32-bit image (machine `0x14c`) and the disc offers no ACPI computer type for the SGI firmware ids. Settles it: a statement from Microsoft on x64
hardware requirements, or a run.

## Non-ACPI HAL on x64

[route: missing source] See the previous entry. The firmware's fixed ACPI table has no DSDT, FACS or MADT, so an ACPI HAL cannot enumerate devices
([boot-path.md](../software/firmware/visws/boot-path.md#legacy-bios-and-the-acpi-tables)). The build 2223 HAL needs no ACPI table (it touches none), which says nothing about an x64 HAL. Settles it: the same sources.

## Time-stamp counter agreement across processors

[route: missing source] Microsoft requires one performance counter frequency across processors. The SGI HAL measures each processor's frequency itself (PCR `+0xa4`) and `KeQueryPerformanceCounter` returns the calling processor's; it writes each processor's
time-stamp counter to zero in the calibration routine (NT 4.0 write at `0x8002c8ab`; two laps, so the last zeroing follows the third
RTC edge and the last read the fourth, leaving about one second of ticks) and in the exported `HalCalibratePerformanceCounter`
(NT 4.0 `0x8002d210`; XP build 2223 `0x800272f0`), which first makes all processors rendezvous on a counter. The build 2223 kernel does call it: one site, in an inter-processor call target
(`ntkrnlmp.exe@0x5ff8f6`), reached from an initialisation routine and from the system-time setter ([xp-2223](../software/visws/hal-builds/xp-2223.md#interrupt-clock-and-counter-v-147)). Whether the counters then agree to within a tick, and
whether the kernel's initialisation call runs on this platform in a uniprocessor or multiprocessor boot, is not shown. Settles it: a model run, or the processors' documentation.

## HAL routines not yet read

[route: software now] Read in the follow-up pass and re-read from the disassembly for the clock questions: the stall loop (`0x800114e0`: `cpuid`, `rdtsc`, target
= microseconds times the per-processor scale at PCR `+0x4c`, spin on `rdtsc`; no port access), the real-time clock write (`0x800194f0`: set bit 7 of register `0x0b`, write registers 0, 2, 4, 7, 8, 6, 9 in BCD,
clear the bit; no century, no alarm, no register A write), the broadcast-call
handshake (`0x800129d4`), the IPI wait loops, `HalReturnToFirmware`, `HalAllProcessorsStarted`, `HalInitializeProcessor`, `HalpInitMP`. Still
unread: the end of `HalEndSystemInterrupt`'s argument decoding, the two I2C layers, `HalReportResourceUsage`'s port list, the common-buffer
and crash-dump DMA routines, the ISA and internal bus handlers behind `HalGetBusData` and `HalTranslateBusAddress`, `HalpGetCmosData`'s use of
the PIIX4 extended-CMOS bit, the environment rewrite, and the display drawing routines. Settles it: read each in full in `halborg.dll` 1.3.

## Cache-operation interrupt and the flush routines

[route: missing source] What raises Cobalt CPU status bit 0 and how `HalxFlush*` reach the Cobalt invalidate is not shown. Tried: the clock
handler and the callers of the flush routines as recorded. Settles it: the Cobalt specification, or reading the cache-operation routines
(`CacheopInitialize`, `CacheopInterrupt`) in full.

## Host bridge ranges as the PnP manager needs them

[route: missing source] The memory and I/O ranges per bridge are inferred from the HAL's static records. Whether the bridges decode more,
and whether the system-side I/O offset exists, is unknown ([Lithium page](../devices/lithium/README.md)). Settles it: the Lithium specification
or the firmware's programming of the bridge windows.

## Power button and soft off without ACPI

[route: design decision] The SGI HAL arms the PIIX4 power button on ISA IRQ 9 and suspends. The build 2223 HAL does the same and powers off inside the interrupt; it also registers a power-state handler with the kernel whose body is the same suspend routine
(HR-PWR-02, [xp-2223](../software/visws/hal-builds/xp-2223.md#power-button-and-soft-off-v-151)). Not established: how a shipped XP HAL would turn the press into a shutdown request, and which kernel state slot the registered record (type 6) selects. Settles it: the
kernel's handler table in a shipped XP build, or a run.

## Boot video for XP on the Cobalt display back end

[route: software now] XP draws boot text through a boot video driver that the kernel loads. SGI's Windows 2000 CD has one (`sgibvid.dll`), and so does the build 2223 disc (9,888 bytes). Both HAL builds that follow Windows 2000 read no flat-panel identity: the build 2223 HAL has
no `0xd0000000` mapping and no I2C layer, and its `sgibvid.dll` maps the block, checks the chip id, reads the timing registers and uses no I2C ([xp-2223](../software/visws/hal-builds/xp-2223.md#not-found-v-152-v-60)). Only the NT 4.0 HAL reads the panel. Still open: the XP display
driver's own use of the panel (the Cobalt pack's side, not the HAL's) and the remaining `sgibvid.dll` register use, which is recorded in the Cobalt repository.
