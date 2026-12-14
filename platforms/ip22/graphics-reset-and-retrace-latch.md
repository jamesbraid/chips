# Indy and Indigo2 graphics: the MC graphics reset and the retrace latch

What a driver has to touch outside the graphics board itself to reset a GIO graphics board and to acknowledge its vertical-retrace interrupt on an IP22 or IP24 machine. The register maps are on the [memory controller](../../devices/mc/README.md#cpuctrl0-byte-order-and-reset-bits), [INT2](../../devices/int2/README.md#the-control-port-at-0x1f-partly-software-expectation) and [Indigo2 graphics slot](gio-graphics-slots.md#port_config-for-the-graphics-slots-established) pages; this page gives the sequences the shipped software issues and what each one is for.

Labels follow [AGENTS.md](../../AGENTS.md). Nothing here was measured on hardware.

## Sources

- IRIX 6.5.22 `IP22boot/gr2.a` (sha256 `6e4dde1c...0aa2`), `gr2.o` functions `Gr2Reset` (`0x0`), `gr2_retr_intr` (`0x130`) and `Gr2RetraceInterrupt` (`0x218`), each read to its return. The 6.5 base-set `gr2.a` (sha256 `19ef07c2...f228`) has the same three stores to `0xbfbd984c` and the same `0xbfbd901f` read-modify-write pairs (found by search, not re-read in full).
- `IP22boot/ng1.a` of the 6.5 base set (sha256 `2cab6999...962b`), `newport.o` functions `ip22_newportRetrace` (`0x15b8`), `ip24_newportRetrace` (`0x165c`), `ip22_newportInterrupt` (`0x1754`), `ip24_newportInterrupt` (`0x1830`), `ng1_init` (`0x1cbc`) and `newportRetraceHandler` in `newport_retrace.o` (`0x40`), read to their returns; also `ng1_dma_intr` (`0x1684`) and `ng1_error` (`0x1eb8`) in `newport.o`, `ng1dmatimeout` in `newport_dma.o` (`0x530`) and the GIO64 arbitration store in `newport_init.o` (`0x188`). The retrace and interrupt-acknowledge paths store nothing to the memory controller; the DMA, error and probe paths do (table below).
- IRIX 6.5.22 `IP22boot/kernel.o` `getsysid` (`0x34f0`) for the flags the drivers branch on.
- IP22 PROM 5.3 Rev E (sha256 `7b3eb338...cd8a`): the reset routine at `0xbfc1b18c`, the memory-controller pulse at `0xbfc04634` and the graphics probe at `0xbfc1a7a0`.
- Published: IOC2 chip specification (Alessi, 28 May 1993), printed pp. 7, 16 to 17 and 22.

## Which machine is which

`kernel.o getsysid` reads the system-ID register at `0x1fbd9858` once. Bit 0 set means a Full House board (Indigo2): the kernel flag `is_fullhouse` is `(sysid & 1) == 1` (`0x3518` to `0x3524`). The IOC2 specification gives the same polarity, "0 is Sapphire, 1 is Full House" (printed p. 17), where Sapphire is the Indy's Guinness. The GR2 driver's `is_indyelan` is `(sysid & 1) == 0` (`gr2.a` `0x40b8`), so on an Indy it is true for any graphics board the Express code serves. **Established.**

## The MC graphics reset (`CPUCTRL0` bit 10)

`CPUCTRL0` is at `0x1fa00004`; bit 10 is the graphics-reset line (`grr` on the memory-controller page: low holds the graphics board in reset; the PROM's first store leaves it low). It is the reset the shipped Indy code uses for the graphics slot. An Indigo2 resets the slot through `PORT_CONFIG` instead (table below) and the memory controller's bit is not touched.

| Who | Sequence | Where |
|---|---|---|
| PROM | clear bit 10, delay 5 (inferred: microseconds), set bit 10, delay 30000 (inferred: microseconds) | `0xbfc04634`, called at `0xbfc006f4` and `0xbfc046a0` |
| PROM, graphics board init | on an Indy (sysid bit 0 clear): clear bit 10, delay 5 (inferred: microseconds), set bit 10, then the board probe | `0xbfc1b20c` to `0xbfc1b254`; the Indigo2 branch before it pulses `PORT_CONFIG` bit 1 or 2 |
| Kernel, `Gr2Reset` | on an Indy Elan: clear bit 10, delay 10 microseconds, set bit 10 | `gr2.o 0x7c` to `0xc4` |
| Kernel, Newport, retrace path | none: the retrace handlers only read REX3 `STATUS` | `ip22_newportRetrace`, `ip24_newportRetrace`, `ip22_newportInterrupt`, `ip24_newportInterrupt`, `newportRetraceHandler` |
| Kernel, Newport, `ng1_error` | on an Indy (not Full House): clear bit 10, `us_delay(10)`, set bit 10, the same pulse as `Gr2Reset`. On either machine, when a driver flag bit 1 is set it then masks the slot out of the GIO64 arbitration word at `0xbfa00084` and writes the saved word back | `newport.o 0x20a8` to `0x20dc`, `0x1fb4` to `0x1ff4` |

Each store is a read-modify-write of the whole word with a bus flush (`flushbus`) after the first store. The Newport kernel's other memory-controller stores are not resets: `ng1_dma_intr` writes 0 to the DMA cause register (`0xbfa00164`, at `0x16ec` and `0x172c`) and 1 to the DMA restart register (`0xbfa02044`, at `0x16f8`), `ng1dmatimeout` writes 0 to both (`newport_dma.o 0x54c`, `0x550`), and the probe stores the GIO64 arbitration word (`newport_init.o 0x194`). **Established** for the sequences, where the delays are in the unit the called routine's name gives (`us_delay`, kernel) and, for the PROM, in the unit its delay routine's arithmetic suggests: the routine at `0xbfc0f118` scales its argument by 1000 and divides by a per-iteration cost taken from a calibration (`0xbfc0f0a0`) whose source was not read, so microseconds for the PROM's 5 and 30000 is inferred; that bit 10 low is the reset state rests on the memory-controller specification, section 5.1, cited on the memory-controller page.

On an Indigo2 the same two drivers pulse `PORT_CONFIG` (byte `0x1fbd901f`, INT2 base `0x1fbd9000`): `Gr2Reset` clears the slot's reset bit (`0x02` for the graphics slot, `0x04` for the second slot), delays 10 microseconds and sets it again (`gr2.o 0x0` to `0x78`); the PROM does the same with a delay argument of 5 (`0xbfc1b1a4` to `0xbfc1b204`; microseconds inferred, as above). **Established** for the sequence.

## The retrace latch

The graphics board raises a retrace pulse on GIO interrupt line 2, which the interrupt controller shows as local 1 bit 7 ([vector registration](../../devices/int2/README.md#vector-registration-in-the-ip20-kernel-software-expectation), [slot interrupts](gio-graphics-slots.md#interrupts-established)). Nothing in the shipped software sets the latch: the board does, once per frame (**inferred**, from the handlers only ever clearing it). What software does to acknowledge it:

| Machine | Latch control | Sequence in the retrace handler | Where |
|---|---|---|---|
| Indigo2 (Full House) | `PORT_CONFIG` byte `0x1fbd901f`, bit 3 for the graphics slot, bit 4 for the second slot | read, clear the slot's bit, flush, read, set it again | `gr2_retr_intr 0x164` to `0x190`, `Gr2RetraceInterrupt 0x258` to `0x28c`, `ip22_newportRetrace 0x15dc` to `0x1658` |
| Indy (Guinness), Express board | IOC2 general-control register, word at `0x1fbd984c`, bit 0 | read, clear bit 0, flush, read, set bit 0 | `gr2_retr_intr 0x1dc` to `0x200`, `Gr2RetraceInterrupt 0x2b4` to `0x2d8` |
| Indy, Newport board | none | the handler only reads the REX3 `STATUS` register | `ip24_newportRetrace 0x165c`, `ip24_newportInterrupt 0x1830` |

The Indigo2 masks come from a per-slot table in the driver's data: `0x08` for the graphics slot (base `0xbf000000` or Newport `0xbf0f0000`) and `0x10` for the second slot, at offset `0x18` of each 28-byte record in `gr2.o` and `0x14` of each 24-byte record in `newport.o`. They match `PCON_CLR_SG_RETRACE_N` and `PCON_CLR_S0_RETRACE_N` already on the [graphics slot page](gio-graphics-slots.md#port_config-for-the-graphics-slots-established). **Established** for the stores and the masks.

The Express handler runs the board work first (`Gr2RetraceHandler`, which polls the vertical status bit as described on the INT2 page) and clears the latch last, so a new retrace can raise the line again as soon as the handler returns. **Established** for the order.

What the IOC2 specification says about `0x1fbd984c`: a read-write byte whose bits "can be configured as either an input or output by setting the respective bit of the GC Select register" at `0x1fbd9848`, both of which "should get initialized to 0xFF" (printed pp. 16 and 22), so every bit is a plain output. It assigns no function to any bit. The retrace-latch function of bit 0 therefore rests on the Express driver alone: **software expectation**. The clear-then-set polarity (low clears, high re-arms) is **inferred** from the Indigo2's active-low `PORT_CONFIG` bits, which carry an `_N` suffix in the interrupt-controller header.

The PROM clears the latch once before it probes a board, with the same pairs (`0xbfc1a7d8` to `0xbfc1a808` for the Indy general-control bit; `0xbfc1a810` to `0xbfc1a83c` for `PORT_CONFIG` bits 3 and 4 together, on a board whose system-ID bits 7:5 are not 001, the discrete interrupt controller). The branch test is `0xbfc0b738`: nonzero when those bits are 001. A Full House board with bits 7:5 equal to 001 takes neither branch. **Established** for the code; which retail boards read 001 is unknown here.

### Newport on an Indy

`ip24_newportInterrupt` reads REX3 `STATUS` (`0x1338`) once and tests bit 5 for retrace and bit 6 for the video-in interrupt; `ip24_newportRetrace` then runs `newportRetraceHandler`, which reads `STATUS` again and spins while bit 4 is set at its entry and exit paths. No other store acknowledges anything. The kernel therefore needs no IOC2 write for Newport; whether reading `STATUS` is what clears the REX3 interrupt flag is not stated by this code (the register's own page in the Newport repository carries it). **Established** for what the kernel does; the reason it can get away with it is **inferred**.

## Not settled

- What drives the Indy's general-control bit 0 on the board (a latch on the Express video board is the only reading the driver fits). No schematic of an Indy graphics slot or Express board shows it.
- Whether a Newport board on an Indy has a latch behind the same bit that the kernel never clears. No shipped software depends on it. Routes tried: `ng1.a` and `kernel.o` for any reference to `0x1fbd984c` or `0xbfbd984c`; the IP22 PROM for graphics-probe callers.
