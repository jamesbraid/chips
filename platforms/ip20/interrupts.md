# Indigo R4000 (IP20): interrupt routing

Which device drives which INT2 bit, and what clears it. Register detail is in [devices/int2](../../devices/int2/README.md). Labels:
**established** means read in a shipped object or stated by the shipped header (`usr/include/sys/IP20.h`); **inferred** is a reasoned reading;
**unknown** is unsettled. **Observed** and **software expectation** are as in [AGENTS.md](../../AGENTS.md), and so is **approximation**. IP12 (R3000) differences, where a source states them, are noted at the end. Nothing was measured on a board. This page is the R4000 board only. The Indigo2 R10000 (IP28) takes the same INT2 assignment in the IRIX 6.5.7 table (software expectation), and its CPU-pin row is in [devices/r10000_cp0](../../devices/r10000_cp0/README.md#interrupt-pins-by-board).

## CPU interrupt levels (established)

From the IRIX `kernel.o` dispatch table (see the INT2 page). Cause bits are numbered 8 to 15; the R4000 manual calls bit 10 IP2.

| Cause bit | R4000 | Source |
|---|---|---|
| 8, 9 | SW0, SW1 | software interrupts |
| 10 | IP2 | INT2 local 0 |
| 11 | IP3 | INT2 local 1 |
| 12 | IP4 | 8254 counter 0 (scheduler clock) |
| 13 | IP5 | 8254 counter 1 (fast clock; the dispatch record's handler is `ackkgclock`, which only acknowledges) |
| 14 | IP6 | bus error |
| 15 | IP7 | CP0 count/compare (wrapper at `0x2d30`, calls `clr_r4kcount_intr`) |

## Local 0 (status `0x1fb801c3`, mask `0x1fb801c7`)

| Bit | Mask | Header name | Source | Cleared by | Grade |
|---|---|---|---|---|---|
| 0 | `0x01` | LIO_FIFO / LIO_GIO_0 | GIO bus interrupt line 0, shared by all slots (the graphics board's FIFO handler registers here) | the GIO device | established; IRIX registers it through `setgiovector` line 0, shared handler at `kernel.o 0x2b3c` |
| 1 | `0x02` | LIO_CENTR | HPC1 parallel port channel | the parallel control register bit `PAR_CTRL_CLRINT` (HPC1 `+0xb4`, bit 1) | inferred: `hpcplp.o plpinit` registers a handler; the vector number was not read; the clearing register is from the header |
| 2 | `0x04` | LIO_SCSI | HPC1 SCSI channel / WD33C93 | the WD33C93 and HPC1 channel | established (`wd93_init`, vector 2) |
| 3 | `0x08` | LIO_ENET | Seeq 8003 through HPC1 (the integral Ethernet) | HPC1 | established (`if_ec2.o ec_init`, vector 3) |
| 4 | `0x10` | LIO_GDMA | graphics DMA done (MC virtual DMA; the memory controller's DMA-complete source, see [devices/mc](../../devices/mc/README.md)) | MC register `+0x164` | established: `vdma.o MCIntClr` clears the source with a null vector and an MC `+0x164` write |
| 5 | `0x20` | LIO_DUART | serial controllers, ORed (three controller pairs on HPC1 `+0xd00`) | the serial controller | established (`zduart.o du_init`, vector 5; PROM polls this bit for console input) |
| 6 | `0x40` | LIO_GIO_1 | GIO bus interrupt line 1, shared by all slots (the GIO Ethernet driver uses it); the header also says geometry engine or second HPC1 | the GIO device | established; `setgiovector` line 1, shared handler at `0x2bd8` |
| 7 | `0x80` | LIO_VME0 | VME interrupt group 0, gated by the VME 0 mask at `0x1fb801d7` | the VME device | established for the name and mask; no VME driver in the IP20 objects |

## Local 1 (status `0x1fb801cb`, mask `0x1fb801cf`)

| Bit | Mask | Header name | Source | Cleared by | Grade |
|---|---|---|---|---|---|
| 0 | `0x01` | unused | none | | established (header); the PROM expects it to read zero |
| 1 | `0x02` | LIO_GR1MODE | GR1 mode input (IP20) / case interlock (HP1) | n/a, a level | established name; no handler in the IP20 kernel; vector 9 `VECTOR_ILOCK` exists in the header |
| 2 | `0x04` | unused | none | | established; PROM expects zero |
| 3 | `0x08` | LIO_VME1 | VME interrupt group 1, gated by `0x1fb801db` | the VME device | established for the name and mask; no VME driver |
| 4 | `0x10` | LIO_DSP | DSP interrupt, from the HPC1 DSP interrupt block (`0x1fb801a0` and `0x1fb801a4`) | the HPC1 DSP status register | established name (header vector 12, DSP driver `kdsp.a`); the clearing path is on the HPC1 page |
| 5 | `0x20` | LIO_AC | AC failure | n/a | established: `mlreset` registers vector 13 with the handler at `0x2dc0`, which resets every SCSI bus and logs "Power failure detected" |
| 6 | `0x40` | LIO_VIDEO | video option board | the video option | established name (vector 14); no handler found in the IP20 objects |
| 7 | `0x80` | LIO_GIO_2 | GIO bus interrupt line 2, shared by all slots; the graphics board's retrace handler registers here | port register `0x1fb801df` bit 3 pulse (clear then set) | established for the retrace use (`gr2_retr_intr`, `light.o`); handler at `0x2c84` |

The live vertical status is VME status bit 0 (`0x1fb801d3`), which reads 1 during vertical blanking and 0 while lines are scanned out; the GR2 retrace
handler polls it for a 1 (at most ten times, one microsecond apart) and the PROM diagnostics wait for 0 then 1 (see
[INT2](../../devices/int2/README.md#vertical-blanking-status-in-vme-status-bit-0-software-expectation)). `LIO1` bit 7 is the latched
interrupt, VME status bit 0 the live level; the latch sets with the bit's 0-to-1 edge (inferred).

## Other INT2 signals

- **8254 counter 0** drives the CPU line for Cause bit 12, acknowledged by writing `1` to `0x1fb801e3`; **counter 1** drives Cause bit 13, acknowledged by writing `2`. The dispatch records bind `clock` to bit 12 and `ackkgclock` to bit 13 (established); that the 8254 counter outputs are what raise those bits rests on NetBSD (`int.c`) and the kernel's use of the acknowledge strobes, so the wiring is inferred.
- **Bus error** drives Cause bit 14. Established as the dispatch binding; the source is the MC (inferred).
- **FPU** exceptions are internal to the R4000 and use no INT2 line.
- **Front panel and power**: INT2 has no power-button input on the Indigo (the Indy's INT3 has a power interrupt on local 1 bit 1). The R4000 board's
  power control is bit 4 of the port register at `0x1fb801df` (unknown polarity); the console LED is bit 0 of the HPC1 aux register at `0x1fb801bf`. How the IP22 power switch is wired is not compared on this page: unknown.
- **Error status** at `0x1fb801e7`: no shipped software touches it.

## Order of service in IRIX (established)

The dispatcher `intr` (`kernel.o 0x2740`) reads Cause AND Status, picks the highest pending bit with a table lookup, runs that level's handler,
masks the bit and repeats until no unmasked bit is pending. The local dispatchers serve the highest set bit of `status AND mask` first.
Within one register the order is therefore bit 7 down to bit 0 (inferred from the highest-bit lookup tables at `kernel.o .data+0x340`).

## IP12 (R3000) differences

- The case interlock input replaces the GR1 mode input on local 1 bit 1 (shipped header comment). The IP12 PROM sets `cpuctrl` bit 8 only when the bit reads 0, so 0 is the GR2-mode level; the HP-1 schematic shows no case switch on any INT2 input (polarity and evidence on [the IP12 page](../ip12/README.md#interrupts)).
- The CPU lines are numbered one higher than on IP20: local 0 on INT1, local 1 on INT2, timer 0 and 1 on INT3 and INT4, the FPU on INT0 and the PIC1 error line on INT5 (established from the IRIX 5.3 IP12 kernel's dispatch table; NetBSD `int.c` agrees).
  The clock is the 8254 on IP12 (the R3000 has no count and compare). The full IP12 routing, with the other differences, is on [the IP12 platform page](../ip12/README.md#interrupts).
