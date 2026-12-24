# MBCS (RASC Core Services)

Also known as / searched as: MBCS, MOATB Core Services, RASC Core Services, SGI FPGA Core Services, RASC FPGA registers, `mbcs.c`, `mbcs.h`, `mbcs.ko`, RC100 blade core services, CM_CONTROL, CM_STATUS.

Mode: **no-spec**. **Not a chip**: MBCS is the register block of the "Core Services" part of an SGI RASC FPGA bitstream. It exists only
when such a bitstream is loaded behind the TIO's FPGA port ([TIOCX](../tiocx/README.md)). SGI's Linux driver `drivers/char/mbcs.c` and its header
`mbcs.h` (linux-5.3 pin 4d856f72c10e; copyright 2005) define it. For this generation that code is the vendor's software
source, so what it defines is **established** as a software definition, never as a measurement. Registers: [registers.md](registers.md) (27 registers).

## Identification (established, driver; inferred, the link to RASC)

- The driver's own description is "MOATB Core Services" and its Kconfig text is "SGI FPGA Core Services driver support", for "an SGI Altix with an attached SABrick".
  The expansion of MOATB is not given. The RASC user's guide (007-4718-007, printed pages 22 to 25) describes "Core Services" as the pre-synthesised block of the
  algorithm FPGA bitstream: SSP receive and transmit modules, a programmed-I/O request engine, a transaction-number tracker, a request gate, memory-mapped
  registers, an interrupt generator, input and output DMA engines, a memory controller and the user's algorithm block. The driver's block has the same parts (PIO registers, two DMA engines with
  completion AMO or interrupt, an algorithm run with step control, debug registers, three RAMs, a transaction number in the error detail). That the driver and the guide
  describe the same block is **inferred** from this match; neither names the other.
- The driver binds to part numbers `0xfff0` and `0xf001`, both with manufacturer 1, read from the widget identification word at offset 0 of the port's window.
  Register `id` is that word: bit 0 is one, manufacturer 11:1, part 27:12 (established, header). The Core Services driver never reads it; the TIO bus code reads the same word. Bits 35:28 are an
  8-bit bitstream revision (header); the TIO bus code's revision field is bits 31:28 of the same word, so the two readings overlap (established, both macros).
- The driver ships: the SLES 9 SP3 ia64 kernel package carries `mbcs.ko` (sha256 `8b63a28a1e61654ac5acf7bd807a06a455814b16af6c0f17a11cdf7f9376cd18`) and the held SN2 kernel configuration sets `CONFIG_SGI_MBCS=m`. Its id table is `0xfff0` and `0xf001`, both manufacturer 1, as in the source. A Ghidra listing of the module's probe and interrupt routines (flat IA-64 image, no decompiler) matches the attach sequence, the `err_int_en` immediate and the completion handler below, including the driver bug in the quirks paragraph. Whether any system ran it is unknown.
- The guide's 2.20 release adds streaming DMA, five independent RAM ports, completion signalling and local-memory error checking. The driver and header do not mention
  them. Which part numbers or register additions those bitstreams use is **unknown**.

## Address layout (established, header and driver)

The registers sit at the base of the port's 256 MiB window (offsets 0 to 0x318, with gaps). Further regions follow: a start page the driver maps to user space uncached,
the debug registers at 0x100000, and three local RAMs at 0x200000, 0x400000 and 0x600000. The driver reads the first debug register as "algorithm number and revision" (high and low 32 bits)
by its own convention. The guide says an algorithm can have one to 64 debug registers (64 by default) and one to 64 algorithm-defined registers (8 by default), and that host and algorithm
can both write an algorithm-defined register, whose write capability "overlaps the debug registers up to RASC 2.20" (printed pages 27 and 35). So the algorithm-defined registers are
probably in or beside the debug region, but their offset is **unknown**; the driver never touches them.

Local RAM: the guide gives five physical SRAMs (8 MiB each on the blade) behind three logical or five physical ports and says the offset field of an algorithm's RAM address moved to bits 23:14
in release 2.1 (pages 37 and 38). The driver's DMA local address has a 21-bit offset and a 2-bit RAM select, and the driver chooses the select from the byte offset (below 2 MiB, 4 MiB, 6 MiB, else 3). The character device's 1 MiB size is only its end of file for seeking (`SEEK_END` counts from it, and `SEEK_DATA` and `SEEK_HOLE` stop at it): `mbcs_sram_llseek` allows seeks up to the
largest file offset and read and write check no bound (`mbcs.c`, read in the `linux-mips` tree at c9bace5bce3e; `generic_file_llseek_size` in `fs/read_write.c`), so user space reaches all four selects (established). The guide's sample bench uses select 0, 1 and 2 for SRAM 0, 1 and 2 (see its section below); whether that mapping is fixed for every bitstream, and what select 3 is, is **unknown**.

## How software drives it (established, driver)

The driver's register-write macro stores, then loads the same address into an unused variable through a non-volatile pointer. The intent is a flush of a posted write, but a compiler may drop the load, so whether the shipped module reads back is **unknown**.

1. **Attach.** Read `req_timeout`, set its 24-bit field to all ones, write it back. Read `err_status` and write that value to `clr_err_stat`. Write zero to `err_detail1`. Write `0x3ffffff7e00ff` to `err_int_en`
   (bits 0 to 7, 17 to 22 and 24 to 49: every defined condition except bit 16 and bit 23; the driver's comment mentions only bit 23). Read `control`, set `rearm_stat_regs`, `alg_clr`, `wr_dma_clr` and `rd_dma_clr`, write it back.
   Then allocate three interrupts (below).
2. **Host to local RAM ("read" DMA, called a get in the code, started by the character device's write call).** Program `rd_dma_sys_addr` (host address converted to the TIO DMA view,
   `PHYS_TO_TIODMA`, the same view used by the PCI-X, AGP and PCIe bridges on the same TIO; see [TIO](../tio/README.md)), `rd_dma_loc_addr`, `rd_dma_ctrl` (length = bytes rounded up to 128-byte units,
   16 bits so up to 65535 units; `done_int_en` set, `done_amo_en` and `pio_mem_n` zero), `rd_dma_amo_dest` and `rd_dma_int_dest`. Then read `control`, set `rd_dma_go`, write it back.
3. **Local RAM to host ("write" DMA, the character device's read call).** The same with the `wr_dma_*` registers and `wr_dma_go`.
4. **Algorithm run (sysfs file written with 1).** Write `alg_amo_dest`, `alg_int_dest` and `alg_step` (the step count, zero unless set), then read `control`, set `alg_done_int_en` and `alg_go`, write it back, and wait.
5. **Completion.** Each of the three engines has its own interrupt destination, programmed with the address and vector the firmware call returned (bits 55:0 address, 63:56 vector). All three share one
   handler, which reads `status` and tests `rd_dma_done` (bit 42), `wr_dma_done` (45) and `alg_done` (48). For each it reads `control`, sets the matching clear bit (`rd_dma_clr` 39, `wr_dma_clr` 40, `alg_done_clr` 51) and writes it back.
   The driver's attach clears with `alg_clr` (41), the handler with `alg_done_clr` (51): both are bits of `control`. The guide's sample test bench sets bits 39, 40 and 41 together in a step it calls the DMA clear, and never sets 51. So the bench uses `alg_clr` (41) as an end-of-run clear beside the two DMA clears, and the driver uses it at attach. What either bit does beyond that is **unknown** (no held text describes bit 41 or bit 51).

Driver quirks an emulator will meet (established, `mbcs.c`, `linux-mips` tree at c9bace5bce3e): the host-to-RAM path (`do_mbcs_sram_dmaread`) zeroes the write-DMA completion flag but waits on the read flag, which only the interrupt handler ever sets, so after the first read-DMA completion the wait returns at once, while a slower DMA is still running;
`mbcs_probe` ignores the result of the interrupt allocation; the user mapping is one page of the start region, so `status` and `control` are reachable from user space.

## Resets, run control, clocks and completion ordering (published design guide)

Source: SGI, *RASC Algorithm FPGA hardware design guide* in 007-4718-007 (RASC 2.20 release), printed pp. 22 to 26, 32, 42, 58 to 60 and 213. It describes the Core Services block as a bitstream design input, so it is the hardware-facing statement of the block's behaviour; it contains no register table (the register names occur only in prose and the sample test bench).

- **Resets.** The primary reset is the `CM_RESET` signal on the SSP port; it is both a clock reset and the basis of a full-chip logic reset, which is also asserted when a clock manager loses lock. A synchronous `core_rst` derives from it and is used throughout Core Services; the guide says it is controlled by programmed I/O to the TIO (pp. 42 and 60). The algorithm block gets a separate reset from the algorithm controller: after a full-chip reset it stays asserted until software starts the algorithm the first time, and each later start (`alg_go` in `control`) holds it for four algorithm clock cycles before release (pp. 42 and 60).
- **Run modes and clock.** Normal mode runs the algorithm to completion; debug mode runs it in steps of one or more cycles so the debug registers can be read between steps (p. 25). The algorithm clock is 50, 66, 100 or 200 MHz, gated, fixed when the bitstream is synthesised (p. 26).
- **Completion ordering.** The interrupt generator sends the host an interrupt packet for DMA done and `alg_done` (p. 24). With streaming output an `alg_done` interrupt can arrive before all streamed data is in host memory unless the algorithm waits for the stream's flushed signal (p. 32); with SRAM buffering the data is in SRAM when `alg_done` is raised.
- **Error record.** When a process access to SRAM hits a parity error the kernel driver logs `cm_status`, `cm_error_status`, `cm_error_detail` and `cm_error_detail1` and kills the process unless the caller asked to ignore parity (library manual page in the guide, Appendix A). The driver's interrupts are for DMA and algorithm completion only; AMO completion was future work in that revision (p. 213).

## The design guide's sample test bench (published; second source for the register block)

*RASC Algorithm FPGA hardware design guide*, 007-4718-007, "Writing a Diagnostic", printed pages 71 to 76 (stub commands, Appendix B, printed pages 229 to 232). The diagnostic drives a Core Services block through SSP packet commands. It is a published example, not a capture. Every offset it uses agrees with the driver's header, which makes the register block a two-source fact for these registers:

- Offsets written or read: `control` 0x20, `err_detail1` 0x10, `err_int_dest` 0x38, `err_status` 0x60, `err_int_en` 0x70, `status` 0x8 (polled), read DMA 0x100 to 0x120, read-DMA auxiliary status 0x130, write DMA 0x200 to 0x220, algorithm destinations 0x300 and 0x308. All are 8-byte PIO writes or reads, so the registers are 64-bit.
- Arming: `control` = `0x0000000600f00003`, that is `rearm_stat_regs` (33), `prescalar_byp` (34), `credit_limit` 15 (bits 27:20) and `cm_id` 3. `err_status` is cleared by writing zero (the driver instead writes the value it read to `clr_err_stat`), `err_detail1` is written zero, and `err_int_en` is written all ones.
- Start: each engine is started by writing the whole `control` value with `rearm_stat_regs` clear, `prescalar_byp` and the 0x00f00003 part kept, and one go bit added: `0x1400f00003` (read DMA, bit 36), `0x2400f00003` (write DMA, bit 37), `0x4400f00003` (algorithm, bit 38). Finish: `0x38400f00003`, bits 39, 40 and 41. The writes are whole-register stores, not read-modify-write as in the driver.
- Done is polled in `status`: bit 42 (read DMA), 45 (write DMA), 48 (`alg_done`), as in the driver. The read-DMA auxiliary status reads `0x400000` after the run, the header's `lrsp_buff_empty` (bit 22). `err_status` reads zero at the end.
- Calibration: before any DMA the diagnostic polls `status` for "bits 51, 57, 58, 59 and 63" to mean SRAM bank calibration complete (the poll call names bit 63). The header calls 59:52 `pending_int_reqs` and 63 `alg_half_speed_sel`. Five bits matches the five SRAM DIMMs per FPGA, so one done bit per DIMM is **inferred**; the two namings are not reconciled, and which bitstream revision follows which is **unknown**.
- DMA control: `rd_dma_ctrl` and `wr_dma_ctrl` are written `0x100020`: length 32 units (32 cache lines of 128 bytes, 4 KiB), bit 37 clear, and bit 20 set. Bit 20 is reserved in the header; its meaning is **unknown**. With `pio_mem_n` clear the engine's host requests are memory (full-cache-line) packets, and the stub's own `pio_mem_n` field is the PIO versus memory packet class, so `pio_mem_n` in `rd_dma_ctrl` is **inferred** to select PIO (1, the header's "peerIO") or memory (0) requests.
- Local RAM select: the three read DMAs use local addresses 0, 0x200000 and 0x400000 for SRAM 0, 1 and 2, the same 2 MiB steps the driver's select uses.
- Data order: a full cache line is 16 64-bit segments, written least significant first in the stub's text. That is a property of the stub's text format, not a byte order of the registers or the DMA data.

### SSP packets

Appendix B (printed pages 229 to 232) is the packet vocabulary RASC uses: PIO 8-byte read (host to FPGA only), PIO partial 128-byte read, memory full 128-byte read (FPGA to host only), PIO 8-byte write (both directions), PIO partial 128-byte write, memory full 128-byte write (FPGA to host), and cache flush invalidate. Fields: PIO or memory class, size (8-byte or full 128-byte line), 8-bit tnum, a 56-bit address, 64-bit data segments (16 per line) and an error bit that every response carries. FPGA-originated PIO writes (interrupts) always use tnums 0xf0 to 0xff. The bit-level packet layout is in the *Scalable System Port Specification*, which no Library search found; it would settle the packet format. The guide's chapters 4 to 8 (abstraction library, direct I/O, scaling, implementation flow, configuration tool) are software and tool chapters by their contents list; only the abstraction library's closing overview (printed pages 125 to 127) was read, and it describes queued commands and no register.

## Not known

Reset values of every register; the access type of each bit (write-one-to-clear, self-clearing go bits); the meaning of `max_trans`, `address_mode`, `force_gap_war` and the SRAM lock bits, which no code sets, and the effect of `cm_id` (the sample bench writes 3, the driver leaves it as read); `alg_clr` and `alg_done_clr` beyond the cleanup role above; the layout of `targ_flush`; the effect of `rd_dma_ctrl` bit 20; the header-versus-guide meaning of `status` bits 51 to 63; the error-detail fields; the algorithm-defined register offsets; the bit-level SSP packet layout; whether any bitstream other than SGI's RASC Core Services uses this register layout; the blade's loader FPGA and the driver that downloads bitstreams, which this page does not cover. What would settle them: a Core Services register reference (none is held; the design guide has no register table, and the contents list of revision 007-4718-006, RASC 2.1, shows the same chapter 3 with no register chapter, checked 2026-12-17; revisions -004 and -005 are unread), the Scalable System Port Specification, or a hardware read plan (last resort). See [the open questions](../../questions/tiocx-rasc-open.md).

A figure in the guide (Figure 1-5, printed page 12) labels the blade's NUMAlink links 3.2 GB/s each direction and a third link beside the algorithm FPGA 1.6 GB/s each direction; that is a platform fact, not a register fact. See [RASC packaging](../../platforms/sn2/rasc.md).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) (27 registers) and [address layout](#address-layout-established-header-and-driver) |
| reset values | Unknown: reset value of every register; the RASC design guide 007-4718-007 has no register table, so would be settled by a Core Services register reference (not held) or a read of an unwritten register on a RASC blade (hardware read, last resort); reset behaviour of the block as a whole is in [resets, run control and clocks](#resets-run-control-clocks-and-completion-ordering-published-design-guide) |
| bring-up sequence | [How software drives it](#how-software-drives-it-established-driver) (attach sequence) and [identification](#identification-established-driver-inferred-the-link-to-rasc) |
| interrupts | [Completion step of the driver sequence](#how-software-drives-it-established-driver) (three engines, one handler) and [interrupt generator](#resets-run-control-clocks-and-completion-ordering-published-design-guide) |
| DMA and descriptor formats | [Host to local RAM and local RAM to host sequences](#how-software-drives-it-established-driver) and the [DMA control registers](registers.md#register-rd_dma_ctrl) |
| byte order | Unknown: no statement of byte order for the registers or the DMA data in the driver, header or 007-4718-007 (text search for endian found none); would be settled by a bitstream test bench on hardware or the Core Services register reference (not held); the sample test bench's data segments are least significant first in its text format only |
| error behaviour | [Error record and parity handling](#resets-run-control-clocks-and-completion-ordering-published-design-guide) and [attach sequence error setup](#how-software-drives-it-established-driver); error detail fields are listed as unknown in [not known](#not-known) |
| timing and ordering | [Completion ordering and clock](#resets-run-control-clocks-and-completion-ordering-published-design-guide) and [the driver's write-then-read macro](#how-software-drives-it-established-driver); Altix-wide posting rules in [the SHub page](../shub/README.md#posted-writes-dma-completion-error-reporting-and-byte-order-published-driver-guides) |
| revision differences | [Identification](#identification-established-driver-inferred-the-link-to-rasc) (RASC 2.20 additions and the part numbers 0xfff0 and 0xf001) |
| software expectations | [How software drives it](#how-software-drives-it-established-driver) including the driver quirks an emulator will meet |
| pixel formats and arithmetic | Not applicable: Core Services moves 64-bit values and 128-byte lines and interprets no pixel data; the algorithm block is bitstream-defined |
| algorithms | Not applicable: Core Services has no hash, filter or checksum function; the algorithm block that runs is the user's bitstream, not part of this device |
| errata and driver workarounds | [Driver quirks an emulator will meet](#how-software-drives-it-established-driver) (wrong completion flag cleared, ignored interrupt allocation result) |
| board wiring | [RASC packaging](../../platforms/sn2/rasc.md#packaging-established-guide) and [TIOCX port](../tiocx/README.md#what-the-driver-establishes) |

Checklist: complete

## Cold read

Last read at d24b4d56c5cb on 2026-12-24: 3 gaps fixed, 2 hardware-only, 0 model approximations listed below.
