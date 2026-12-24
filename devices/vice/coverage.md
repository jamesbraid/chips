# VICE coverage

The VICE is the O2's video imaging and compression engine, a processor-and-DMA part on the CPU's system bus, beside CRIME. The chip
page held no entries ("presence only"). This page records what the shipped software and the published design specification
settle. Labels follow [AGENTS.md](../../AGENTS.md): **established**, **inferred**, **unknown**.

Sources: IRIX 6.5.30 IP32 `kernel.o` (`add_ioboard` body at `0x8168`, `vice_err`, the error decode strings; all read in
full where cited), `usr/lib32/internal/libvice.so` (the user library, not stripped, `.text` of `0x20b0` bytes, read in
full for the routines cited), the kernel VICE driver `usr/cpu/sysgen/IP32boot/vice.o` from the IRIX 6.5 base CD
(Foundation 1, `dmedia_eoe.sw.base`, 64584 bytes, `sum` 63226; only the routines cited are read), the VICE Design Specification 099-0123-003 (17 April 1997, [references/documents/specs.md](../../references/documents/specs.md)) and the CRIME 1.5
specification ([references/documents/specs.md](../../references/documents/specs.md)) for the CRIME interrupt status bit. Spec page numbers are the printed ones.

## Where it sits (the specification, agreeing with the kernel)

The window is physical `0x17000000` to `0x1700ffff` (VICE specification Table 2, p. 24). The kernel reaches it through the
uncached segment at `0xb7000000`, which agrees. Registers are 64-bit slots; the IRIX code
accesses them as 32-bit words at slot +4 (the low word of a big-endian doubleword), the same convention as CRIME's own
registers.

## The kernel's presence probe (established)

The body that follows the 8-byte `add_ioboard` symbol in IP32 `kernel.o` (`0x8168` to `0x81dc`, read in full; the
symbol's own body is a bare return) performs, in order:

1. Store 4 to `0x1700e014` (slot `0xe010`, the interrupt enable register, low word): enable bit 2, "MSP software interrupt
   to the Unix processor" (spec Table 12, p. 47). Wait 10 microseconds.
2. Store 0 to `0x170001bc` (slot `0x1b8`, the MSP software interrupt register, low word). The register is write-only; any
   write sets bit 2 of the interrupt status register (spec section 2.9.7). Wait 10 microseconds.
3. Read CRIME's interrupt status (`0xb4000010`) and test bit 31, the VICE interrupt (CRIME 1.5 specification Table 5-10).
   If clear, stop: no VICE.
4. If set: read the VICE interrupt status low word (`0x17000164`, slot `0x160`) and store it to the interrupt reset
   register (`0x1700e00c`, slot `0xe008`): write-one-to-clear (spec Table 10), so this acknowledges whatever is pending.
   Then register the part in the hardware inventory with class 15 (compression), type 3 (VICE), controller 0, unit 0, and
   the low word of slot `0x008` (the chip ID register, `0x1700000c`) as the state value.

So the probe is a loopback: arm an interrupt the part can raise by software, raise it, check that CRIME saw it. Every
register offset and bit agrees with the published specification (a match between a driver reading and a published page:
established as register facts by the specification pages; the probe sequence itself is established). That the interrupt enable stays at 4 afterwards is the code's behaviour: the routine does not clear it and no other routine read in this 6.5.30 kernel object touches the VICE window. The 6.5.7 source's copy-offload path and its probe variant change it (see the [README's interrupts entry](README.md#behaviour-summary)); whether 6.5.30 keeps them is not read. The loadable [VICE driver](#the-kernel-drivers-mapping-job-start-and-stop-established-irix-65-base) writes it too.
The interrupt is routed to bit 31 of CRIME's interrupt status (step 3, CRIME specification table), so the routing at the CRIME input is established;
which processor line that CRIME bit reaches is CRIME's question, not this page's. **Unknown:** whether the 6.5.30 build of the driver writes the same values; settled by reading its `vice.o`, which is not
among the held 6.5.30 objects.

## Identification (specification, with software expectation for the library)

- The ID register at slot `0x008` is read-only and its reset value is `0xE1` (spec Table 6, p. 40). Bits 3:0 are the
  revision (1 = Vice-A, 2 = Vice-B "DX", 3 = Vice-C "TRE"), bits 7:4 are the ID value. Table 8 names it only against Vice-A (`-001 vy6167`) and prints no number; Table 6's `0xE1` puts `0xE` there, and the specification gives no value for B or C (spec Table 8, p. 44). Table 6's reset value `0xE1` is revision A while the document describes revision C (3, `0xE3` if bits 7:4 stay `0xE`); the specification does not say which a revision C part resets to (unknown).
- `vice_file` (`libvice.so` `0xd002404`, read in full) chooses the directory the microcode is read from by the chip ID the
  driver returns: `0xe1` selects the first directory, `0xe2` a second whose name ends in "dx", anything else a third whose
  name ends in "tre". The three names line up with the specification's three revision names. That the driver's chip ID is
  the register value is **inferred**: the library's request for it is a driver ioctl (`0x76782000`), and the kernel's
  inventory state is that same register.
- The library refuses to run when the upper half of the driver's version (ioctl `0x7678001f`) is not `0x6b7a`.

## Error reporting (established)

CRIME's CPU error status (`0x48`) carries a VICE group. In the three-bit layout bit 1 is "Write parity error"; in the
ten-bit layout (CRIME revision 0 only) bits 8:5 are illegal instruction, SysAD parity error, SysCMD parity error and
invalid address ([CRIME page](../crime/README.md#error-registers)). The VICE error address
register at CRIME `0x58` is saved by the bus-error path and passed to `vice_err`. In this build `vice_err`
(`kernel.o` `0x1d554`, two instructions) is a return of 0: **the 6.5.30 IP32 kernel does nothing with a VICE error beyond
printing it.** Established (the whole routine is read from the disassembly).

## What the user library tells us (established unless marked)

`libvice.so` is generic: it holds no VICE register offsets. Its register access (`vice_pior`, `vice_piow`, `0xd001f18` and
`0xd001e54`) is a byte, halfword, word or doubleword load or store at a caller-supplied offset from a per-unit base, so the
chip is driven by code in the image-converter plugins, not by this library. The library:

- opens a per-unit device, queries the driver version and the chip ID, then maps **`0x14000` bytes** of the unit
  (`mmap` length `0x14000`, read-write, shared). The specification's chip window is `0x10000` bytes; the extra `0x4000`
  is the driver's choice, not a second register or memory range ([the mapping](#the-kernel-drivers-mapping-job-start-and-stop-established-irix-65-base)).
- sets the chip's translation table through the driver (ioctl `0x76780004`, `vice_settlb`; the table is at
  slot `0xf000`, spec Table 2) and updates it through a further ioctl; locks the unit through `0x76780006`.
- prepares microcode in host memory and never writes the chip to do it. `vice_load_msp_code` (`0xd002c18`) copies MSP
  code into a staging buffer and writes a 16-byte record per overlay into the buffer's data-RAM image, from `0xb040`;
  `vice_load_bsp_code` (`0xd002d40`) and `vice_load_bsp_table` (`0xd002da4`) read their files into the buffer at
  `0xd000` and `0xe000`. MSP code starts at `0`, the data-RAM image at `0xb000`. The kernel driver does the chip load.
- builds DMA buffers and an event path (`vice_dmbuf_*`, `vice_event_*`) over the system's media buffer library; not read.

## The kernel driver's mapping, job start and stop (established, IRIX 6.5 base)

Read from the disassembly of `vice.o`; addresses are `.text` offsets, and the job routines have no symbols.

**Mapping.** `vicemmap` (`0x868`) passes register offsets to `vice_regs_mmap` (`0x1d58`), which maps any offset up to
`0x14000` to physical `0x17000000` plus that offset. The top `0x4000` therefore reaches `0x17010000` to `0x17013fff`,
which the specification marks unused and says reads as zero from the host (PDF pp. 22, 24). No second range is mapped.

**Job start** (`0x228c`, with the copies and helpers it calls). The user's request says whether it uses the MSP, the
BSP and BSP tables, and whether an already loaded program may be kept. In order:

1. Copy the data RAM contents into the chip, from the request's arguments or from the staging buffer at `0xb000`.
2. MSP: write `0` to `MSP_CTL_STAT` (`+0x40`) and copy the code as 32-bit words to the instruction RAM (both skipped on
   a reused load); write `2` to `+0x40`, read the ID once, write `7` to `+0x100`, write the start address to `MSP_PC`
   (`+0x50`).
3. BSP: write `3`, then `2`, to `BSP_HALT_RESET` (`+0x150`); copy the code as halfwords to `+0x4000` (skipped on a
   reused load); write `0xf4` then `0xc0` to `+0x110`, `0` to `+0x158`, and the start address to `BSP_PC` (`+0x140`).
4. Copy the BSP tables as words to `+0x5000` (skipped on a reused load), then rewrite the translation slots.
5. Write `0` to `+0x160` (read-only in the specification), `0x7c` to the interrupt enable (`+0xe010`), and read the
   mailboxes at `+0x1f8` and `+0x1f0`.
6. Go (`0x21d0`): write `3` to `MSP_CTL_STAT`, then `0` to `BSP_HALT_RESET`, each only if that processor is used.

The `3`, `2`, `0` sequence on `BSP_HALT_RESET` matches the specification's restart sequence in section 2.6.1 (bit 0 is an
active-high reset), not the polarity its Table 32 gives.

**Stop** (`0x1f70`, `0x1fec`). Write `0` to the interrupt enable, `0` to the translation slots, `2` to `MSP_CTL_STAT` and
`2` to `BSP_HALT_RESET`. Unless the request suppresses it, then reset both DMA channels: for a channel whose status bit
0 is clear, write `4` to its control register and poll the status state field (bits 11:8) for `1`; then write `8` and
`0` to each control register.

**Translation slots.** The driver treats the buffer as **128** slots: the update routine (`vice_updatetlb`, `0x2660`)
writes `+0xf000` to `+0xf3f8` on every job, and stop zeroes the same range. The specification describes 64 entries.
**Unknown:** whether slots 64 to 127 store anything or are dropped; settled by writing and reading them on an O2.

**Interrupt acknowledge.** The handler (`viceintr`, `0x2754`) reads `+0x160` and writes that value to `+0xe008`.

## Still open

| item | route | discriminating test |
|---|---|---|
| The driver's other ioctls, its interrupt handler beyond the acknowledge, and any silicon-bug work-around | read the rest of the 6.5 base `vice.o` | compare against the specification's bug list |
| Whether the 6.5.30 driver behaves as the 6.5 base one | read a 6.5.30 `vice.o` | compare the job start and stop writes |
| Whether translation slots 64 to 127 exist | none held | write and read them on an O2 |
| Register fields beyond those in the specification | none; the specification is the only source | none needed until a supported guest uses them |
