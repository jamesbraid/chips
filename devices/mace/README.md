# MACE

Mode: **spec-backed** (see [references/documents/specs.md](../../references/documents/specs.md): MACE I/O ASIC Specification, chip revision 2.0,
cover dated 31 May 1996, page footers 16 July 1996; its register tables are transcribed in
`references/documents/specs/mace-specification.registers.md`). Every fact below was first read from the IRIX 6.5.30 IP32
objects `kernel.o`, `mace.o`, `pcimh.o`, `ecplp.o`, `a3_dd.o`, `mvp.o`, `rad_dd.o`, `mhpckm.o`, `if_me.o`,
`if_ecf.o`, `if_rns.o` and the member `sio_ti16550.o`, and from the monitors `symmon.IP32`, `ide.IP32` and
`sash.ARCS`. The specification, the public Linux header `arch/mips/include/asm/ip32/mace.h` and the NetBSD
`sgimips` MACE driver are compared afterwards (sections "Against the published specification" and "Against the
public drivers") and never supply a fact.
Census: [census/](census/census.md) (`census.tsv`, `fields.tsv`, `context.tsv`, `census-sites.tsv`),
config [`tools/configs/mace.json`](../../tools/configs/mace.json). The register maps are the per-block units listed in
"Register units" below; there is no flat `mace` unit.

MACE is the O2 I/O ASIC. It sits behind CRIME and holds a 4 MB register window at physical `0x1f000000`, split in
eight 512 KB blocks (specification table 91): a reserved block, the PCI host bridge (`0x80000`), three video
channels (`0x100000`, `0x180000`, `0x200000`), Ethernet (`0x280000`), the peripheral controller (`0x300000`: audio,
ISA DMA and control, PS/2, I2C, timers) and the external ISA space (`0x380000`: parallel, two serial ports, the
calendar clock). **Offsets on this page are from `0x1f000000`.** IRIX reaches the window through the uncached 32-bit
segment (`lui 0xbf08` is the PCI block, `0xbf31` the ISA control page, `0xbf3a` the calendar clock).

## Register units

Each MACE block has its own unit, hand-maintained from the specification (field layouts, resets, access) and the
census (which offsets the shipped code reaches, in each register's `from`). Offsets in a unit are from its block;
the constant `BASE` is the block's physical base, and `generated/c-regfields/<unit>.h` and `generated/rust-regs/<unit>.rs`
are the QEMU and Rust forms. `tools/configs/mace.json` still drives the census, but no unit is written from it. The shared
tool `retools/tools/chips/gen_headers.py` has no `mace` entry. All 70
census rows land in a unit; row `0x304018` is an alias of the audio codec status input, recorded on that register.
Where the specification and the code or a public driver disagree, the units follow the specification and
[questions/mace-register-conflicts.md](../../questions/mace-register-conflicts.md) lists both readings.

| Unit | Block | Registers (array elements) | Notes |
|---|---|---:|---|
| [mace_pci](../mace_pci/README.md) | PCI host bridge, `0x80000` | 6 | |
| [mace_video_in](../mace_video_in/README.md) | video input 1 and 2, `0x100000` and `0x180000` | 13 (20) | one layout, two bases |
| [mace_video_out](../mace_video_out/README.md) | video output, `0x200000` | 13 (20) | [video notes](../mace_video_out/mace-video.md) |
| [mace_ethernet](../mace_ethernet/README.md) | Ethernet, `0x280000` | 18 (52) | [Ethernet notes](../mace_ethernet/mace-ethernet.md) |
| [mace_audio](../mace_audio/README.md) | audio, `0x300000` | 8 (16) | [audio notes](../mace_audio/mace-audio.md); the codec is [ad1843](../ad1843/README.md) |
| [mace_isa](../mace_isa/README.md) | ISA control, DP-RAM and parallel DMA, `0x310000` | 9 (1032) | |
| [mace_serial_dma](../mace_serial_dma/README.md) | serial DMA pages, `0x318000` and `0x31c000` | 4 (8) | [serial DMA notes](../mace_serial_dma/mace-serial-dma.md) |
| [mace_ps2](../mace_ps2/README.md) | keyboard and mouse, `0x320000` | 4 | [PS/2 notes](../mace_ps2/mace-ps2.md) |
| [mace_i2c](../mace_i2c/README.md) | two-wire bus, `0x330000` | 4 | |
| [mace_timer](../mace_timer/README.md) | timers, `0x340000` | 10 | |
| [mace_uart](../mace_uart/README.md) | the two 16550-compatible serial ports, `0x390000` and `0x398000` | 2 | inferred from the part's data sheet |
| [mace_isa_ext](../mace_isa_ext/README.md) | external ISA: parallel port, ECP, calendar clock, `0x380000` | 24 | census rows only; no per-register table in the specification |

The board-level description (PCI device placement, interrupt routing, serial and calendar clock front ends) is
[platforms/ip32/mace-base.md](../../platforms/ip32/mace-base.md).

## Where the register names come from

A register carries `name_source = "public"` only when its own name is printed as spelled by the NetBSD sgimips MACE
headers, the Linux `ip32/mace.h` or `rtc/ds1685.h`, or a specification register title, apart from case, punctuation and the
channel number of an array element (`channel_control` for `MAVB_CHANNEL1_CONTROL` to `MAVB_CHANNEL3_CONTROL`).
A specification title abbreviated or prefixed by us is `ours`, with the title in its `name_cite`. Field, enum and
constant names are always our descriptive spellings. Every `public` register was checked against those headers on
2026-11-27, and `defs-names unchecked` lists none of these units.

Names that came from the specification and public drivers replaced these earlier spellings: the PS/2 clock bits
`clock_permit` and `clock_permitted` became `clock_enable` and `clock_enabled` (the specification says Clock Inhibit with
the bit set meaning the clock runs, and Linux calls the same bit an enable); the audio `codec_addr` and `codec_data`
became `codec_address` and `codec_word`; `dac1_digital_att` and `dac2_digital_att` of the AD1843 became
`dac1_digital_attenuation` and `dac2_digital_attenuation`, its six pin-enable bits became six fields, and its 145 field
names are the data sheet's bit mnemonics in lower case; the timer compare registers and their aliases are numbered 1 to
3 and the three snapshot offsets carry the NetBSD `MSC_UST` names.

A whole-word, case-insensitive search of the public IRIX source tree for the names this merge added or respelled
(everything not already in an earlier audited unit) found none that only that tree spells. The names it did match
(`codec_read`, `led_red`, `led_green`, `nic_data`, `mcast_filter`, `rx_fifo`, `interrupt_test`, `devsel_timing` and the
`rtc_*` calendar-clock registers) are also printed by Linux, NetBSD or the PCI specification, which is why they stay.

## What this census covers, and what it does not

The scan resolves a register when the code builds the address as a constant, either in a load or store or as the
address argument of the kernel's `pciio_pio_read8/16/32/64` and `pciio_pio_write8/16/32/64` accessors. Most kernel
and driver traffic goes through those accessors; some routines (the LED, timer and bus-probe code) use plain loads
and stores. `ecplp.o` calls the accessors through a function pointer it loads with an address relocation, which the
scan follows. It does **not** reach:

- registers a driver addresses through a pointer or table it fills in at run time: the Ethernet driver `if_me.o`
  (only the three Ethernet rows the `ide` diagnostic touches are in the census), the 16550 serial driver
  `sio_ti16550.o` and the video code in `mvp.o` (one probe read). The PS/2 registers are read by hand below,
  because their base addresses sit in a constant table;
- the IP32 PROM: the `firmware` segment is plain code (see "IP32 PROM image layout" below), the CRIME census reads it
  (`ip32-prom-segment`), but no MACE config does yet, so no PROM access is in the MACE census (open question);
- video channel registers, the DP-RAM, the parallel DMA context registers and the serial ring pointers: no routine
  read reaches them by constant address.

Window addresses that the code passes to a helper instead of using are listed in the census as unresolved (170
rows, 166 distinct calls, in `work/mace/unresolved.tsv`, regenerated by the run). The informative ones: `ide`'s serial-port
tests (`ide` routines at `0xa00b7cbc` and `0xa00bba98`) pass the bases `0x390000` and `0x398000` (the two 16550 ports) to helper
routines through indirect calls, and `mvpinit` (`0x9adc`) passes the video input 1 base `0x100000` to `mvpdriverinit`; the `ide` helper
callees are not read (unknown which registers they reach; settled by following the indirect call targets in `ide`). `mvpreg_init`
(`0xbdec`) stores the other bases (input 2 `0x180000`, output `0x200000`, the I2C block `0x330000`) in the controller structure.

## What identifies the chip and its revision

- **PCI host bridge revision (established).** The `ide` diagnostic reads `0x8000c` (census site in `sub_a00bc360`)
  and passes the value to the string "Initializing MACE PCI rev. info 0x%x". The specification defines a read of
  that register as the host bridge revision (0 for MACE 1.0, 1 for MACE 2.0, page 165). The kernel never reads it.
- **A `mace_rev` flag (established arithmetic, unexplained).** `pckm_attach` (`mhpckm.o`, read to its first branch)
  reads the 64-bit register at `0x310000` and tests bit 4: set gives `mace_rev` 1, clear gives 0. The PS/2 code then
  branches on `mace_rev` in `_pckm_pollcmd` only (the two relocations to the variable outside `pckm_attach`; see "Other sequences"). The specification calls bits 14:1 of that register
  reserved and read as zero. The driver's source calls this register the MACE ID register, so IRIX treats bit 4 as an identifying bit (established). Whether it is a revision strap the specification omits is **unknown**. What differs between the two values is the parity-flag handling in `_pckm_pollcmd` ("Other sequences"). Settling test: compare bit 4 of `0x310000` with the host bridge revision at `0x8000c` on a first-revision and a 2.0 part (the `ide` diagnostic prints the latter).

## Register inventory

The census reaches **70 register rows** (one per 8-byte slot, except the PCI block, folded to 4-byte slots, and the
calendar-clock and parallel-port blocks, folded to 256-byte slots, the spacing the chip gives its 8-bit registers),
755 access sites, every one a direct constant. Of the 70, **69 are in the specification's register map** and one
(`0x304018`) is not. Grade is of the role and fields: **E** established (the routine that uses it read in full, or
an arithmetic the code performs), **I** inferred, **U** unknown. **Established** are as in [AGENTS.md](../../AGENTS.md), and so is **inferred**. Names are the specification's, except where the
audio driver's own strings are quoted. The identifiers in the units are a separate matter: a register carries a
name source (a public NetBSD, Linux or specification spelling), and the rest, with every constant, are ours. Access and
width in the census are what the instructions do (established wherever a site exists); the units give the
specification's access and width where it prints them and keep the census direction in each register's `from`.

Totals over the 70 rows: **28 established, 42 inferred, 0 unknown.** Two of the 28 (the Ethernet FIFO rows) carry an inferred note on what the code uses them for, and the register itself is the established part.

The grade letters here are this repository's labels. An established row says what a shipped binary was read to do; in the QEMU manual-page scheme that is a *software expectation* about the chip, and only a row resting on a specification table or a capture is *established* there.

### PCI host bridge (6 rows; word accesses only in every routine)

| offset | register | width | access seen | who touches it | what the code does | grade |
|---|---|---:|---|---|---|---|
| `0x80000` | PCI error address | 4 | rw | `mace_pci_error` (`pcimh.o`), `pci_error_intr` (`kernel.o`), `ide` | read second, after the flags, and used as the failing address ("PCI error path"); the kernel never writes it, `ide` stores to it at two sites | established |
| `0x80004` | PCI error flags | 4 | rw | `mace_pci_error`, `pci_error_intr`, `badaddr`, `badaddr_val`, `wbadaddr`, `baerror`, `VEC_dbe`, `VEC_ibe`, `mlreset`, `init_pci` (`symmon`), `ide` | read and tested against `0x80180000`, `0xf0000`, bit 20, bit 21 and `0x3d000000`; **every writer stores 0** | established |
| `0x80008` | PCI control | 4 | rw | `mlreset`, `rad_attach`, `init_pci` (`symmon`), `ide` | written whole: `0xfe008dff` or `0xfe0085ff` (kernel), `0xff000500` (`symmon`), `0xff000503` (`ide`, read back and compared); bit 11 tested and cleared by `rad_attach` | established |
| `0x8000c` | read-buffer flush / revision | 4 | rw | `pcimh_flush_buffers`, `ide`, `if_ecf.o` | the kernel writes 1 only when one of its two prefetch tunables is non-zero (the flush one defaults to 1; from the public source, not re-read in the shipped object); `ide` reads and prints it | established |
| `0x80cf8` | CONFIG_ADDRESS | 4 | w | `pcimh_config_ptr_get/set`, `if_ecfattach`, `ide` | written with a per-slot word plus `register & 0xfc`; always a 32-bit store | established |
| `0x80cfc` | CONFIG_DATA | 4 | rw | same | always a 32-bit load or store; narrower accesses are merged in software | established |

### Other rows

| offset | register | width | access seen | who touches it | what the code does | grade |
|---|---|---:|---|---|---|---|
| `0x200058` | video output hardware configuration | 8 | r | `mvpprobe` (`mvp.o`) | returns bits 35:32 of the 64-bit read (twelve instructions, read in full). The specification's video hardware configuration table (rev 2.0 page 53, table 23) names bits 35:32 "Revision Code for MACE"; its register map prints only bits 18:0 | established |
| `0x280000` | Ethernet MAC control | 4 (+4) | rw | `ide` only | the low word (`+4`) is read and shifted right by 29 (the revision field, bits 31:29, per the Ethernet unit), and the Ethernet test (read in full) writes the low word 0, runs its sub-tests (the FIFO self-test below and a helper that takes the Ethernet base address, not read) and ends by writing 1; bit 0 is the core reset per the specification (table 38), so this releases and then re-asserts it. The driver `if_me.o` is not reached | inferred |
| `0x280040` | Ethernet receive message-cluster FIFO information (offset `0x40` of the Ethernet block) | 1 | r | `ide` only | bytes 5 and 6 read in a wait loop. The specification gives the register as read-only: bits 20:16 the FIFO write side (bit 20 a generation bit, 19:16 the pointer), bits 12:8 the read side (bit 12 generation, 11:8 pointer), bits 4:0 the count of queued entries, the rest zero, with the same value aliased at `0x48` and `0x50` (MACE specification rev 2.0, table 37 p. 70 and table 45 p. 75). On the big-endian bus byte 5 holds bits 23:16 and byte 6 bits 15:8, so the diagnostic reads the write-side and read-side byte. The routine (`ide`, read in full) is a push and pop self-test: after the n-th push it requires byte 5 to equal n (1 to 16, so 16 is generation bit 20 set with pointer 0), then after each of 16 pops it requires byte 6 to equal the number of pops done and finally to read `0x10` (generation bit 12 set, pointer 0), which fits the specification's layout (established for the layout and for what the routine checks) | established (register), inferred (wait loop's purpose) |
| `0x280100` to `0x2801f8` | Ethernet receive message-cluster FIFO data port (table 37 names it "MCL Receive FIFO", 32 aliases of one port; it is not an internal RAM) | 4 | rw | `ide` only | one word written at `+4`. The specification defines this 256-byte range as 32 aliases of one FIFO data port: bits 31:12 the 4 KB-aligned cluster base address, bits 11:0 read as zero, and the same location repeated, so the offset is not an index (MACE specification rev 2.0, table 37 p. 70, section 4.2.8 and table 46 p. 75). The word at `+4` is the low half of the doubleword on the big-endian bus, which is the data port's 32-bit field (established for the register). The self-test above pushes `((n * 23) xor 0x55555) << 12` for n = 0 to 15 and later requires the pops to return `((n * 47) xor 0x55555) << 12`; the two step sizes differ, so a plain first-in first-out replay matches only entry 0. Whether a PIO read of the data port pops, and what it returns, is therefore unknown from this routine (settled by an Ethernet block capture of 16 pushes then reads, or by reading the specification's description of PIO reads, which says only that software may read the FIFO, section 4.2.8) | established (register), inferred (the diagnostic's purpose) |
| `0x300000` | audio control and status (`AUD_CNTRL_STAT`) | 8 | rw | `a3_probe` (read in full), `a3_start_dma`, `a3_update_subsys`, `a3_start_subsys`, `a3_init_codec`, `a3_do_volume` | bit 1 is "codec present" (the probe gives up when it is clear); write 1, delay 1 us, write 0 | established |
| `0x300008` | codec status control (`AUD_CODEC_REG`) | 8 | rw | `a3_probe`, `do_write_codec_reg` (read in full) | the probe writes `0x10000`; a codec register write stores `(reg << 17) \| (value & 0xffff)` | established |
| `0x300010` | codec status input mask (`AUD_CODEC_INTR_MASK`) | 8 | rw | `write_codec_reg`, dump | the driver zeroes it around each codec register write and restores a saved halfword (template 0), so the codec-response interrupt stays masked; the mask role is the specification's (table 26, p. 62: value to mask the read value with for interrupts) | established |
| `0x300018` | codec status input (`AUD_CODEC_READ`) | 8 | r | `a3_probe` (read in full), `do_read_codec_reg` | the probe keeps bits 3:0 for a hardware-inventory entry; a read returns bits 15:0 | established |
| `0x300020`-`0x300078` | audio channel 1 to 3 control, read, write and depth (12 rows) | 8 | r | `a3_idbg_dump_hw` (read in full) | printed under the driver's names `AUD_CH1_CNTRL` to `AUD_CH3_DEPTH`; nothing writes them by constant, but the driver stores the channel register addresses in its device records and writes the control, read-pointer and write-pointer registers through them | inferred (12) |
| `0x304018` | none: 16 KB above the audio block start | 4 | rw | `pioflush` (`if_me.o`, read in full) | after a write-buffer flush: write 0, write 0, read; a dummy access that pushes earlier writes out | established; not in the specification |
| `0x310000` | ISA ring base and reset | 8 (`ide` uses 4) | rw | `isa_dma_buf_init` (read in full), `plp_reset` (`ecplp.o`, read in full), `pckm_attach`, `ide`, `symmon` | stores the 32 KB-aligned buffer address as one 64-bit write; `plp_reset` reads it and writes it back with bit 0 cleared; `ide` writes 0 ("ISA Bus and Parallel Port reset negated") | established |
| `0x310008` | miscellaneous control | 8 | rw | `set_leds`, `reset_leds`, `bump_leds` (read in full), two unnamed `kernel.o` helpers beside `flash_write_sector`, `symmon` and `ide` LED routines | the LED routines read-modify-write bits 5:4 (bit 4 read back to toggle; `symmon` and `ide` also xor both); the two flash helpers set and clear bit 0 and keep only the low byte (below) | established |
| `0x310010` | ISA interrupt status | 8 | rw | `mace_intr` (read in full), `powerintr`, `cpu_waitforreset`, `a3_err_intr`, `plpintr` (`ecplp.o`, read in full) | read and tested at bits 8 and 1; the only write is in `plpintr`, which rewrites the word with bit 16 cleared (bit 16, the parallel device request, is one of the three read/write status bits in the specification) | established |
| `0x310018` | ISA interrupt mask | 8 | rw | `mace_mask_enable/disable/update/read/write` (read in full), `pckm_enable_interrupt`, `a3_err_intr`, `sub_121f4`, `a3_start_subsys`, `a3_do_volume`, `a3_shutdown` | read-modify-write at interrupt level 7 (`pckm_enable_interrupt` raises no level): or `0xa00`, or `0x100`, and-not `0x2`; the audio driver also ORs its own mask word (value 2) in from `a3_start_subsys` and `a3_do_volume` and clears it in `a3_shutdown` | established |
| `0x314010` | parallel DMA control and status | 8 | rw | `plp_io`, `plp_reset_dmacntxts`, `plpclose` | read-modify-write: sets and clears bits 0, 1 and 2 ([values by path](../ecplp/README.md#control-register-writes)); bit 0 tested | inferred |
| `0x314018` | parallel DMA diagnostic | 8 | r | `plp_tmout`, `plp_rbflush` | bits 13:2 isolated (a byte count); bits 1:0 tested | inferred |
| `0x318000`, `0x318020`, `0x31c000`, `0x31c020` | serial port 1 and 2 transmit and receive DMA control (4 rows) | 8 | rw | `_ip32_disable_serial_dma`, `_ip32_restore_serial_dma` (read in full) | each read, saved, `& ~0x200` written back; the saved word is restored later | established (4) |
| `0x330010` | I2C control and status | 8 | rw | `_mvpi2c_force_bus_idle`, `_mvpi2c_wait_for_ack` (read in full), `_mvpi2c_wait_for_xfer_done` | bit 0 (set means the bus is not idle, per the [I2C page](../mace_i2c/registers.md)), 4 (busy), 5 (no acknowledge) and 7 (bus error) tested; bit 0 written 0 to request the bus | established |
| `0x330018` | I2C data | 8 | rw | `mvpi2c_read_reg` | chip address, register number and write data written; the read byte comes back after control 3 (read in full, see the `mvpi2c_read_reg` entry in the mvp.o readings) | inferred |
| `0x340000` | universal system time | 8 | r | `update_ust` (read in full) | 64-bit read, low 32 bits kept, extended in software | established |
| `0x340008`, `0x340010`, `0x340018` | compare timers 1 to 3 | 8 | r | `ide` timer test | read only by the diagnostic; role from the specification's name | inferred (3) |
| `0x340020`, `0x340028`, `0x340030` | audio input, output 1, output 2 MSC and UST | 8 | r | `a3_idbg_dump_hw` | printed as `AIN_MSC_UST`, `AOUT1_MSC_UST`, `AOUT2_MSC_UST` | inferred (3) |
| `0x380000` to `0x380400`, `0x388200` | ISA parallel-port and ECP registers (6 rows, byte lane 0) | 1 | rw | `ecplp.o` (many routines) | byte registers 256 bytes apart, always addressed at lane 0 (see "Byte order"); the role of each not read | inferred (6) |
| `0x3a0a00`, `0x3a0c00`, `0x3a4a00`, `0x3a4b00` | calendar clock registers A, C, 4A and 4B (byte lane 7) | 1 | rw | `cpu_rtcinit`, `cpu_waitforreset`, `powerintr` (read in full) | see "Calendar clock" | established (4) |
| the other 14 calendar-clock rows (`0x3a0000` to `0x3a0900`, `0x3a0b00`, `0x3a0e00`, `0x3a4800`, `0x3a4900`) | time, alarm, B, user RAM, century | 1 | rw | `sub_129e8`, `set_autopoweron`, `read/write_dallas_nvram`, `ide`, `symmon` | roles from register position and routine names | inferred (14) |

PS/2 (read by hand; **4 register kinds, not in the census**): the keyboard base `0xbf320000` and mouse base
`0xbf320020` are two entries of an initialised table in `mhpckm.o`. Every PS/2 routine reaches them through
`pciio_pio_read64` and `pciio_pio_write64` with `base + 0x8` (receive data, read), `base + 0x10` (control, written
`(old & 0xff) | 8` by `pckm_enable_interrupt`) and `base + 0x18` (status: bit 4 tested to see data waiting, bit 6
tested too); transmit goes through the helper `outb` (read in full; [PS/2 notes](../mace_ps2/mace-ps2.md)), which writes
the byte at `base + 0x0` between two control writes. Established for the four offsets and the bit tests.

## PCI error path (established: `mace_pci_error`, `pci_error_intr`, `badaddr`, `VEC_dbe`, `mlreset`)

- **Hook-up.** `pcimh_attach` calls `setcrimevector(7, 1, mace_pci_error, 0, 0)`: the PCI error handler is the
  handler of CRIME vector 7. The specification (table 90, page 179) puts "PCI Error Conditions" in CRIME interrupt
  slot 7.
- **Enable.** `mlreset` first writes 0 to the error flags, then writes the control register `0xfe008dff`, or
  `0xfe0085ff` when `ip32_pci_enable_prefetch` is zero: bit 11 differs and nothing else. Bits 31:25 are set and bit
  24 is not. `rad_attach` reads the control register, and if bit 11 is set prints "rad_dd: Disabling PCI prefetch.",
  writes the value back with bit 11 cleared and reads it again, printing "PCI prefetch still enabled" if it stuck.
  `symmon`'s `init_pci` writes flags 0 and control `0xff000500` (bits 31:24, 10 and 8); `ide` writes `0xff000503`
  and checks that the read-back equals what it wrote.
- **Handler (`mace_pci_error`).** It reads the flags (`0x80004`), then the address (`0x80000`), then writes 0 to the
  flags, clearing every bit the chip lets software clear, before it looks at either value. If the flags hold master
  abort, "address is a configuration address" and "master abort address valid" together (mask `0x80180000`: bits
  31, 20, 19) it returns without a message unless the variable `pcimh_verbose` is set: an absent device on a
  configuration cycle is the normal outcome of a bus scan. With none of the four address-valid bits (`0xf0000`) set it
  prints "PCI %r Error (no PCI address logged)" only when `pcimh_verbose` is set, and otherwise returns. Otherwise
  flag bit 20 selects configuration decode: the slot is the lowest set bit among address bits 12 to 16 (device `n`
  at bit `11 + n`, n = 1 to 5), the function is bits 10:8 and the register bits 7:0; it finds the device record with
  that slot and function and prints "PCI %r Error accessing ... Config reg 0x%x for ..." (a "no device present" form
  when none is found). With bit 20 clear it takes a type of 4 when flag bit 21 is set and 2 when it is clear, looks
  for one of the six device windows of that type that contains the address, and calls the generic PCI error handler
  of the I/O layer for that device; when the handler returns 9 it prints "Address owned by %v ...", and any other
  result ends the routine silently. With no matching window it prints "(no associated PCI device)". Read in full as
  branches; the meaning of the types 2 and 4 and of the handler's results is **inferred**.
- **A handler no one installs.** `pci_error_intr` (`kernel.o`) reads flags then address, prints "catastrophic error
  on PCI bus. flags = 0x%x addr 0x%x" when `flags & 0x3d000000` is non-zero (bits 29, 28, 27, 26 and 24), and then
  writes 0 to the flags. No call or address reference to it exists in any IP32 kernel object, driver or archive
  member held, so the shipped kernel never installs it (established, by absence over those files; the PROM, which is
  not read, could still use it).
- **Probing.** `badaddr`, `badaddr_val`, `wbadaddr` and `wbadaddr_val` (the kernel's "is there hardware here" probes)
  store 0 to CRIME offsets `0x48` and `0x250` (read back) and to the MACE error flags (read back), mark the thread
  "no fault expected", perform the access, read CRIME offset `0x8`, then read CRIME offset `0x28` and test it against
  `0x300080` (bits 21, 20 and 7). A non-zero result takes `baerror`, which clears the same registers again and
  reports failure. The probes therefore see a refused access (read or write) through CRIME's interrupt status, not
  through an exception, and bit 7 of that register is the MACE PCI error line (vector 7 above).
- **Bus-error exceptions.** `VEC_dbe` and `VEC_ibe` copy CRIME's CPU error status, CPU error address, memory error
  status, memory error address and the VICE error address (offsets `0x48`, `0x40`, `0x250`, `0x258`, `0x58`) into
  variables the kernel names `crm_cpu_error_stat`, `crm_cpu_error_addr`, `crm_mem_error_stat`, `crm_mem_error_addr`
  and `crm_vice_error_addr`, clear the status registers at `0x48` and `0x250` and the MACE flags (store 0), and go to
  the trap code. They never read the MACE flags: the MACE side of a bus error is only cleared.

## Configuration cycles (established: `pcimh_config_ptr_get`, `pcimh_config_ptr_set`)

The kernel never uses byte or halfword accesses to `0x80cfc`. A read writes the address word (the per-slot word plus
`register & 0xfc`), reads the 32-bit data and shifts and masks it in software; a write of fewer than 4 bytes reads
the word first, merges the new bytes and writes 32 bits back (both at interrupt level 7). For register offset 4
(command and status) the old word that is merged keeps only its low 16 bits, so a write never stores ones into the
status half (established, arithmetic: `and 0xffff` on that path). The base-address sizing code writes all ones and reads
back, and skips a register that reads all ones; `ide`'s PCI test treats an all-ones read of the first word as "no
device".

## Interrupts (established: `mace_intr`, `setmaceisavector`, `mace_mask_*`)

`setmaceisavector(vector, mask, handler)` accepts vector 4 or 5 only (anything else panics) and installs the handler
in a table of ten 56-byte entries; the first use of each vector calls `setcrimevector` with `mace_intr` as the
handler. It scans the entries in order and panics when the new mask overlaps one in use or when none is free; otherwise it
fills the first free entry (an entry whose mask is zero). A thread mask (`mace_is_thd`, below) gets `0x300` ORed into
the entry's flags and, when interrupt threads are enabled, a call to `xthread_setup` (`os.a`, member `xthread.o`, read in
full). That routine skips an entry whose flags already have bit 12, otherwise creates the thread, runs
`macevec_intrd_setup` in it and ORs `0x1800` into the flags: bit 12 is what `mace_intr` tests for "thread". With
interrupt threads disabled the entry stays a plain handler call. Byte offsets in this page's `mace_tbl_init` and
`mace_intr` entries count from the table start plus 56 per entry; `setmaceisavector`, `macevec_intrd` and
`macevec_intrd_setup` address the same entry 8 bytes lower, because the table begins with an 8-byte header whose first
word counts installed handlers (read in full). `mace_intr` reads the 64-bit ISA interrupt status (`0x310010`) and for each entry whose mask intersects the
status (the raw value, not ANDed with the mask register; [parallel port](../ecplp/README.md#register-accesses-at-an-interrupt)) calls the handler or, for an entry marked as a thread, disables that mask in `0x310018` and wakes the thread
(which re-enables it). `mace_intr` never writes the status register: acknowledgement happens in the device, as the
specification says (page 62). The one status write in the IP32 objects is the parallel-port handler `plpintr`
(`ecplp.o`), which clears bit 16, a read/write bit in the specification (page 125). `powerintr` is installed on vector 5 with mask `0x100` (bit 8, the calendar-clock
interrupt): the power button is wired through the clock chip.

### Serial port interrupts and clock (IP32 `sio_ti16550.o`, MACE specification, public Linux)

Each external 16550 raises one level interrupt, ISA status bit 20 (port 1, `0x1f390000`) or bit 26 (port 2, `0x1f398000`), read-only in
`0x1f310010`; the same bit in the mask `0x1f310018` lets it through. Bits 16 to 31 are ORed into CRIME interrupt bit 4 (CRIME status
`0x14000010`, mask `0x14000018`), which CRIME maps to R10000 IP2. A PIO-only driver therefore enables, in order: the UART's interrupt
enable register, the ISA mask bit, CRIME mask bit 4. The other bits of a port (21 to 25, 27 to 31) belong to its DMA channel and stay quiet
with serial DMA off.

| Fact | Grade (QEMU rating) | Source |
|---|---|---|
| Bit 20 is "the primary 16550 core ... requesting an interrupt", bit 26 "the secondary"; both read-only | established (*established*) | MACE specification printed page 125 |
| ISA bits 16 to 31 feed CRIME bit 4 ("MACE Peripheral Controller, Serial/Parallel"), which maps to IP2 | established (*established*) | MACE page 179; CRIME 1.5 specification Table 5-5, pages 5-19 and 5-20 |
| IRIX attaches with `setmaceisavector(4, sio_drivermask, mh16550_isr)`; vector 4 is CRIME bit 4 (`setcrimevector` stores `1 << vector` in its table entry, `sllv` at `kernel.o` `0xacc0` and `sd` at `0xacc8`; `setmaceisavector` passes its own vector on, `mace.o` `0x22c`) | software expectation (*software expectation*) | `sio_ti16550.o` `mh16550_attach` `0xe1c`..`0xe68` |
| `sio_drivermask` is `0x7df00000`: bits 20 to 24 and 26 to 30. Per port the driver holds three masks: receive threshold (bit 24 / 30), transmit threshold (21 / 27), UART device (20 / 26) | software expectation (*software expectation*) | `sio_ti16550.o` `.sdata+0x10` and `.data+0x58..0x87`, used by `mh16550_handle_intr` `0x1158` (it reads the first two; the third is not read there) |
| Linux binds port 1 and 2 to ISA bits 20 and 26, level triggered, one 8250 each in PIO mode, and unmasks by setting the ISA mask bit and CRIME mask bit 4 | software expectation (*software expectation*) | `arch/mips/sgi-ip32/ip32-platform.c`, `ip32-irq.c` (`enable_maceisa_irq`), `asm/ip32/mace.h` |
| The per-UART pending and mask registers are the 16550's own, IIR (register 2) and IER (register 1); with DMA off the part behaves as a National 16550 | established (*established*) | MACE specification 5.2.1 |
| In DMA mode IRIX enables only the modem-status interrupt: `mh16550_notification` (`0xba4`) sets and clears IER bit 3 (`0x08`) and writes nothing else to IER (the one other store to register 1, `mh16550_config` `0x6b8`, is the divisor-high latch, between LCR `0x80` at `0x694` and its restore at `0x6dc`); `mh16550_handle_intr` reads MSR (register 6) and never IIR. The specification asks for exactly that | software expectation (*software expectation*) | `sio_ti16550.o` `0xc40`, `0xc8c`, `0x1158`..`0x12b8`; MACE specification 5.2.1 |
| The PROM console is polled: initialisation writes IER 0, MCR 3, FCR 7 | software expectation (*software expectation*) | PROM 4.18 `0x81009cb4`, [console page](../../software/firmware/ip32/prom-firmware-console.md) |
| Whether MCR bit 3 (OUT2) gates the UART's line into ISA bit 20 or 26 | unknown (*unknown*); settled by a serial interrupt test on hardware with MCR bit 3 clear and then set, or an O2 schematic showing which output pin of the part feeds the MACE input. The data sheet of the TI TL16PIR552 (inferred to be the part; see [mace_uart](../mace_uart/README.md)) makes MCR bit 3 enable the part's interrupt output. IRIX never sets it (the only MCR writes are `set_DTR_RTS` `0xcc8`, bits 0 and 1, and `mh16550_enable_hfc` `0x4e0`, bit 5); Linux's 8250 core raises it before enabling interrupts (`serial8250_do_startup` in `8250_port.c`, v5.3 line 2294, "Most PC uarts need OUT2 raised to enable interrupts"). A driver should set it. | `sio_ti16550.o`; public Linux |
| The bit follows the UART's request and drops when the UART's cause is cleared; no software writes the status bit for it | inferred (*inferred*): Linux treats bits 20 and 26 as level interrupts and acks nothing in MACE; IRIX writes only status bit 16 (`plpintr`), never bits 20 or 26 | `ip32-irq.c`; `mace_intr` `0x40c` |

Baud clock. The data sheet block diagram feeds both UARTs from a 22 MHz input through a per-port prescaler: the 6-bit value at the scratch
position with DLAB set, dividing by `value / 2` (specification table 55, page 126; reset value printed as X). Both shipped programs appear to use it.
The PROM stores `0x18` (divide by 12, about 1.833 MHz) right after setting LCR `0x80`: the value is loaded at `0x81009d20` and stored at `0x81009d34`
(image file offsets `0x13020` and `0x13034`). That the store goes to register 7 is **inferred** from the port record's offset `+0x1c`, the eighth
register slot; the record's address words are filled in at run time and are not in the image. The divisor routine at `0x81009f18` divides `0x1c2000`
(1,843,200) by sixteen times its argument. The argument is the port's baud word, one word per unit from `0x81060a20`. The speed-selection routine at `0x81009ae0`
writes it: it parses the text of the `dbaud` (unit 0) or `rbaud` (unit 1) environment variable into the word, and otherwise stores 9600 (unit 0) or 1200
(unit 1) (established, read through the stores; details on the [console page](../../software/firmware/ip32/prom-firmware-console.md)). So a 9600 baud port gets divisor
12 (established arithmetic); that the stock boot uses 9600 rests on the default environment text `dbaud` = `9600` in the image (inferred). That the divisor
latch and the prescaler store reach the UART registers they are named for stays inferred; a bus capture of the first writes would settle it.
IRIX `mh16550_config` (`0x534`) tries prescaler values 6 to 29 (divide by 3 to 14.5) of the constant 22,000,000 (`lui 0x14f; ori 0xb180` at `0x540` and
`0x5b4`) for the smallest baud error, then writes LCR `0x80`, the prescaler (register 7), divisor high (register 1), divisor low (register 0) and the line
format (`0x690`..`0x6e0`; *established*). Linux declares a 1,843,200 Hz clock and never writes the prescaler, so it is right only if
the PROM leaves `0x18` there (inferred; the 0.5 per cent shortfall of 22 MHz / 12 is within UART tolerance). A driver that sets the prescaler itself needs
the 22 MHz figure, which comes from the specification diagram (established), not from software.

## Calendar clock (established sequences, inferred chip)

Registers are single bytes, one per 256 bytes, in byte lane 7 (`0x3a0000 + 0x100 * n + 7`), the spacing the
specification states for the external ISA space. The routines call the chip a "dallas" device
(`read_dallas_nvram`); the register numbering below is the standard numbering of that part and is **inferred**.

- `cpu_rtcinit` (`symmon`, read in full): register A (`0xa`) `&= ~0x40`, `|= 0x30`; register `0x4b` `&= ~2`, then
  `|= 0x81`; register `0x4a` `&= ~3`; register A `&= ~0x10`. Bit 4 of A selects the register bank, so the routine
  selects bank 1, changes bits in two extended control registers and returns to bank 0.
- `powerintr`: tests ISA status bit 8, then bit 7 of the byte at `0xc07` (register 12, byte lane 7); sets bit 4 of A,
  reads the byte at `0x4a07` (register 74), clears bits 2:0 of it, clears bit 4 of A. `cpu_waitforreset` loops on
  ISA status bit 8 and bit 7 of the byte at `0xc07`, sets bit 4 of A, and calls `cpu_powerdown` when bit 0 of the byte
  at `0x4a07` is set.
- `set_autopoweron` writes registers 1, 3, 5 (alarm seconds, minutes, hours by position) and `0x49`.
- `read_dallas_nvram` accepts offset plus length below 114 and an offset above 0 (it returns 1 for anything else and
  0 after a read) and reads bytes at `0xbf3a0e08 + offset + index`, **one byte apart**. Every other register of this block is 256 bytes apart. The two spacings cannot both describe one
  chip; **unknown** which the hardware decodes; settled by the read-back test in [the coverage page](coverage.md).
  No held IRIX object calls either routine (inferred, coverage page), and the PROM's `sloader` segment stores to user RAM
  registers `0x37` to `0x3e` one per 256 bytes in lane 7, so the one-byte loop is probably dead code in the shipped
  software (inferred).

## Other sequences (established)

- **ISA reset and ring base.** `isa_dma_buf_init` allocates an 8-page contiguous buffer, takes its address `&
  0xffff8000` and writes it zero-extended as one 64-bit store to `0x310000`, then flushes the bus. Bit 0 of the
  stored value is 0. The specification gives bit 0 as the reset of the external controller with reset value 1; `ide`
  also writes 0 and prints "ISA Bus and Parallel Port reset negated", so a write of 0 releases the Super I/O reset
  (inferred from the specification's bit).
- **LEDs.** `set_leds(0)` stores `(misc & ~0x30) | 0x10` and `set_leds(n)` for nonzero `n` stores `misc & ~0x30`;
  `reset_leds` ORs in `0x30` and calls `set_leds(0)`. The specification gives bits 4 and 5 as the red and green LED
  enables, active low, so zero means lit (the polarity is the specification's; the bit positions are read).
- **Flash write enable.** `flash_write_sector` (`kernel.o`) calls a small local helper that sets bit 0 of the
  miscellaneous control (specification table 54: flash-ROM write enable), writes 256 bytes through
  `pciio_pio_write8`, and calls a second helper that clears bit 0. Both helpers read the register, keep only its low
  byte and write it back, so a write drops bit 8 (the SA20 enable); no census site sets bit 8, so the loss is
  not visible to the code that was read (established for the helpers, read in full).
- **Serial DMA stop.** `_ip32_disable_serial_dma` reads the four channel controls (`0x318000`, `0x318020`,
  `0x31c000`, `0x31c020`), saves them in a table, clears bit 9 (`0x200`) of each and writes them back;
  `_ip32_restore_serial_dma` writes the saved words back. Bit 9 is the channel's DMA enable in the specification.
- **Timer.** `update_ust` reads the 64-bit `0x340000`, keeps the low 32 bits and adds the difference from the last
  value into a 64-bit software counter. The specification gives it as a 32-bit counter with a 960 ns period.
- **Audio probe.** `a3_probe` (read in full): read `0x300000` and give up when bit 1 is clear; write 1, delay 1 us,
  write 0; write `0x10000` to `0x300008`, flush the write buffer, delay 168 us; read `0x300018` and keep bits 3:0 as
  the codec's hardware-inventory value. `a3_err_intr` reads ISA status bit 1 and, when set, clears bit 1 in the mask
  and schedules the volume handler: the status is level, so masking it is how the driver silences it.
- **I2C.** `_mvpi2c_force_bus_idle` reads control bit 0, writes it 0 to request the bus and polls up to 200 times
  for bit 0 to read idle, then checks bit 7; `_mvpi2c_wait_for_ack` polls bit 5 (up to 200 reads) and calls
  `_mvpi2c_wait_for_xfer_done` for bit 4. `_mvpi2c_wait_for_ack` returns 0 when bit 5 clears (or at once when the driver's
  ack-check word is zero), the transfer wait's own code when that fails (0, 5, 0xb or 0x13), and after 200 polls 0x13
  with no chip object, else 0xb or 5 depending on `mvpi2c_check`. It never returns -1; `mvpi2c_read_reg` returns -1 for
  a failed read and keeps the code in a driver word.
- **PS/2 command polling.** `_pckm_pollcmd` (read in full) sends a command byte through `outb`, then polls status
  (`+0x18`) up to 400 times at 250 us for bit 4 (receive buffer full), allowing two resends before it returns -1.
  With `mace_rev` 1 a set status bit 6 makes it read and discard the data word and resend, which matches the
  specification's "parity error". With `mace_rev` 0 it ignores that meaning: it always shifts the received byte right
  by one and, when bit 6 is set, ORs in `0x80`. On either revision a reply of `0xfe` (resend request) triggers a resend
  while resends remain, and `0xff` is skipped and polling continues. The driver's own comment (public IRIX source;
  established) gives the reason: a first-revision MACE takes the line-control bit as the start bit of the next
  character, so the real start bit is read as data bit 0 and the top data bit is dropped, and a dropped 1 shows up as the
  parity flag; the driver shifts the byte right by one and restores bit 7 from the parity flag. The public Linux
  `maceps2.c` and NetBSD `macekbc.c` drivers ignore status bits 6 and 7 and branch on no revision, so they never exercise this
  path. Whether the part behaves so is **unknown**; a hardware read of the status register after a byte with a parity error
  from a first-revision part would settle it. The specification's PS/2 chapter (pp. 139 to 142) does not discuss a revision difference.

## Against the published specification

The comparison covers every register the census reached: 69 of 70 rows are in the transcribed map (`census.tsv`
column `spec` is `present`); `0x304018` is the one that is not. Page numbers are the printed pages of the
specification.

**Agreements (read in the code first):**

- PCI error flags (pp. 162 to 163): bits 31 master abort and 19 and 20 error-address-valid and type, as used by the
  handler's `0x80180000` test; software clears flag bits by writing 0 (the kernel writes 0 everywhere; NetBSD writes
  `flags & ~0xffc00000`).
- PCI control (pp. 164 to 165): bit 11 is read-ahead for Memory Read Multiple (the specification also calls it
  prefetch, page 158); `rad_attach` expects writing 0 to clear it. Bits 31:24 are the error interrupt enables (the
  kernel writes bits 31:25); bit 10 parity response and bit 8 SERR enable are set by `symmon` and `ide`.
- Read-buffer flush (p. 165): a write flushes whatever value is written; the kernel writes 1.
- CONFIG_ADDRESS and CONFIG_DATA (p. 161): word registers at `0x1f080cf8` and `0x1f080cfc`. The kernel's use is
  always 32-bit, a subset of what the specification allows.
- Interrupt map (table 90, p. 179): PCI error is slot 7; the peripheral controller groups at 4, 5 and 6 match
  `setmaceisavector`'s vectors 4 and 5 and the audio driver's use.
- ISA interrupt bits (p. 125): bit 8 calendar clock (`powerintr` mask `0x100`), bits 9 and 11 keyboard and mouse
  (`0xa00`), bit 1 audio volume change (`a3_err_intr`).
- ISA control (pp. 122 to 124): ring base and reset at 0x00 with bits 31:15 the base, miscellaneous control at 0x08
  with bits 4 and 5 the LED enables and bits 2 and 3 the NIC interface drive and sample bits (table 54, p. 124; see
  [devices/ds2502/README.md](../ds2502/README.md) for the part on that line), interrupt status at 0x10, mask at 0x18; serial channel controls at `0x318000`,
  `0x318020`, `0x31c000`, `0x31c020` with bit 9 DMA enable.
- PS/2 (pp. 140 to 142): receive data at +8, control at +0x10 with bit 3 receive interrupt enable, status at +0x18
  with bit 4 receive buffer full and bit 6 parity error; keyboard at `0x320000`, mouse at `0x320020`.
- I2C (p. 150): control and status at +0x10 (bit 0 force idle, 4 transfer busy, 5 acknowledge not received, 7 bus
  error), data at +0x18.
- Audio (p. 62): control and status with bit 1 codec present, codec control at +8, codec status input at +0x18.
- Timers (p. 148): universal system time at 0, compare timers at +8, +0x10 and +0x18, the audio MSC and UST pairs at
  +0x20, +0x28 and +0x30, each read as one 64-bit value.
- External ISA map (p. 133): one 8-bit register per 256 bytes, the calendar clock at `0x3a0000`, the parallel port at
  `0x380000` and the ECP registers at `0x388000`.
- Video output (p. 33): `VHW_CFG` at `0x58` of the output channel.

**Differences that are not contradictions:**

- **PCI control bit 24** (read-buffer overrun interrupt enable) is left clear by the kernel (`0xfe...`) and set by
  `symmon` and `ide`; with it clear an overrun (flags bit 23) raises no interrupt. Why the kernel leaves it off is
  not in the binaries.
- **Narrow configuration accesses.** The specification says byte, halfword and three-byte accesses to `0x80cfc` work;
  the kernel never uses them. Whether the bug list's note that byte and halfword accesses to PCI I/O space "may not
  work" (p. 167) is related is unknown; settled by a byte access to the configuration data port on hardware, or a MACE description of narrow cycles.
- **`0x80000` writes.** NetBSD writes 0 to the error address register at attach; the specification says it is
  read-only. The IRIX kernel never writes it; the `ide` diagnostic stores to it at two sites (see
  [questions/mace-register-conflicts.md](../../questions/mace-register-conflicts.md)).

**Disagreements and gaps (all in questions/README.md):**

- **`0x310000` bit 4** is used as a revision flag (above); the specification says reserved, read as zero.
- **`0x304018`** is an address inside the peripheral controller's audio block that the specification's register list
  does not have. The specification says the registers that exist are repeated to fill each block (pp. 122 and 181), so it
  aliases `0x300018` (codec status input, read-only) and the writes are discarded: settled in
  [devices/mace/coverage.md](coverage.md).
- **Calendar-clock user RAM** spacing (above).
- **PS/2 rev 0 treatment** of status bit 6 (above).

## Against the public drivers

- Linux `arch/mips/include/asm/ip32/mace.h` (master, retrieved 2026-10-31): the PCI flag and control bit names and
  positions, the ISA interrupt bit positions, the LED bits 4 and 5 (`MACEISA_LED_RED`, `MACEISA_LED_GREEN`), the
  timer and audio layouts, the PS/2 port layout (`tx`, `rx`, `control`, `status`) and the calendar clock at
  `isa + 0x20000` agree with the code. **One disagreement:** the header's `struct mace_i2c` puts `config`, `control`
  and `data` at 0, 8 and 0x10 (8-byte members); IRIX and the specification put control and status at `0x10` and data
  at `0x18` (the specification has a fourth word, an alias of the configuration word, at 8; no Linux driver uses the structure, see [devices/mace/coverage.md](coverage.md)). Linux's `ip32-irq.c` comment lists CRIME slot 7 as "PCI bridge errors", as the specification and IRIX do.
  Linux `ip32-berr.c` prints and stops on a bus error without reading any MACE register.
- NetBSD `sys/arch/sgimips/mace/pci_mace.c` and `macereg.h` (trunk, retrieved 2026-10-31): the same names. Its PCI
  error handler reads flags then address, ignores master abort without a message (its comment: "more-or-less normal
  ... a _lot_ of these errors") and writes back `flags & ~0xffc00000`. IRIX's handler agrees on the order and on
  dropping master abort on a configuration cycle silently, and differs in clearing every bit before decoding.

## Error reporting for a refused or timed-out CPU access

What the chip sets, latches and signals when an uncached access of the CPU, to MACE or through it to PCI or ISA, is
refused or times out. Each item carries its grade; items 1 and 2 are answered from the published specification (the
binaries show only which bits are read and cleared), the rest are open or partial.

1. **What sets each error bit? (established by the specification for the PCI bits; the code only reads them.)** The
   specification lists the flags (page 163): 31 received master abort, 30 received target abort, 29 data parity
   error detected, 28 retry error, 27 illegal host transaction, 26 detected system error, 25 interrupt test, 24
   detected parity error, 23 read buffer overrun, and the read-only 22 signaled system error; bit 4 is signaled
   target abort. Its text names two triggers: a master abort during a configuration cycle sets 31, 19 and 20 (page
   162), and an illegal transaction size to any of the six PCI registers sets 27 (page 161). Bit 25 is a test bit
   the host sets to send one interrupt packet (it clears itself in host bridge revision 0, not in revision 1). The
   binaries confirm only the master-abort-on-configuration case: IRIX treats it as the normal result of scanning an
   empty slot and drops it silently. The specification's table has an address-type bit for configuration space (20) and one for memory space (21) and none for I/O space, so
   a refused I/O window access can only set a master abort flag with neither 20 nor 21 (inferred from the table). The public Linux handler
   reports the same three cases: bit 21 as a memory access, bit 20 as a configuration access, neither as unknown (established).
   What sets 26, 24 and 23 (detected system error, detected parity error, read buffer overrun) is **unknown**: the specification gives only the
   names, and neither public handler (Linux `pci-ip32.c`, NetBSD `pci_mace.c`) says more than to print them. Settled by: a read of the flags after a
   deliberate access to an unclaimed PCI memory window and to an unclaimed I/O window on a real O2. The held MACE specification (table 84, printed page 163) gives the names only, and has no host bridge logic description to settle them.
   The kernel's `0x3d000000` mask and NetBSD's per-bit messages show the bits software expects, not their causes.
2. **What is latched on a failed or timed-out access? (established by the specification for PCI.)** The PCI error
   address register holds the PCI address of the failing PIO and is valid only while one of flags 16 to 19 is set;
   clearing flag 28 to 31 clears the matching address-valid bit (page 162). IRIX reads the address once, after the
   flags, and decodes it as a configuration address (slot from address bits 12 to 16, function bits 10:8, register
   bits 7:0) when flag 20 is set, and as a PCI memory or I/O address compared with the device windows when it is
   not. That decode is consistent with the captured value being the configuration address word for a configuration
   cycle. The specification does not separate a refused **read** from a refused **write**: both are PIO transactions
   to the host bridge. Whether a posted write's failure differs from a read's is **unknown** (settled by: a store followed by a flag read, against a load followed by a flag read, to the same unclaimed address on a real O2). The ISA side has no
   error register: the specification gives the peripheral controller no timeout or error flag for a PIO to an ISA
   device that never answers (it lists `IOCHRDY` as an input), so what happens then is **unknown** (settled by: a PIO to an ISA address with no device behind it on a real O2, watching for a hang or a bus error; no held code does this).
3. **Which interrupt fires? (established.)** The PCI error group is CRIME interrupt slot 7 (specification table
   90); IRIX installs `mace_pci_error` on CRIME vector 7. Whether an error raises that line is controlled by control
   register bits 31:24, one enable per flag (page 164; the kernel writes `0xfe...`). The probe routines read CRIME's
   status bit 7 (mask `0x300080`) after an access to learn whether it failed, so that line is the report of a
   refused PCI access the kernel relies on. Which processor interrupt pin slot 7 reaches belongs to CRIME's page.
4. **What the CPU sees from MACE when a read is refused. (partly established.)** The specification's read data
   response packet carries an error bit set when the read request is invalid, "because of a reference to an invalid
   address" (page 178), and says a read of an unlisted address in the PCI block returns `0xff` in every byte lane
   (page 161). No rule says when MACE sets that bit for other blocks. IRIX's probes do not use an exception: they
   check CRIME's interrupt status after the access. **Unknown:** whether any MACE address produces an error
   response; settled by a PIO to an unclaimed offset of a MACE block on a real O2 while reading CRIME's CPU error status.
5. **What a second error does. (unknown.)** The specification does not say whether a second master abort overwrites
   the address or is lost; the flags table has no multiple-error bit. The handler clears all flags at once, so no
   code shows it. Settling test: a deliberate double master abort with the address register read between, on hardware this repository does not assume; no software depends on it, so unknown is a valid end state.

## Reset expectations

The specification gives reset values bit by bit (compared only). No binary reads a register to check a reset value:
`pckm_attach`'s read of `0x310000` and `a3_probe`'s read of `0x300000` read live state. The binaries give no reset value (unknown from software; settled by the specification values below, which are not observed ones). The specification does give them for the two registers read live: audio reset control and status (`0x300000`) resets with bit 0 (codec reset) set to 1 and bits 24:1 clear, bit 1 being a read-only line that reports whether a codec clock is present (table 27 p. 62; the shipped drivers read it set before they write the register, which is at odds with a reset of 0 and is discussed on [the audio page](../mace_audio/mace-audio.md#bring-up-sequence)); the peripheral ring base and reset register (`0x310000`) resets with bit 0 (reset of the external serial and parallel controller) set to 1, bits 14:1 reading zero and the base address field zero (table 53 p. 123). Those are specification values, not observed ones; bit 4 of `0x310000`, which `pckm_attach` tests, is reserved in that table. The miscellaneous control (`0x310008`) resets to `0x20`: bit 5 (green LED disabled) set, bits 0 to 8 otherwise clear (table 54, p. 124). The interrupt status table (`0x310010`, p. 125) has no reset column, and the specification gives no reset for the timer compare registers (p. 147). **Unknown:** the power-on values of both, settled by a read taken before firmware writes them, which only hardware gives. The kernel writes the PCI error flags to 0 and the control register as a full word at start-up and
reads the control register again only for bit 11.

## Routines in the IP32 build

One entry per routine of `mace.o`, read from its disassembly with the relocations (the calls are the relocated
targets). Each mask routine reads or writes the 64-bit ISA interrupt mask at physical `0x1f310018` through the
`pciio_pio_*64` accessors, at interrupt level 7.

- `mace_mask_disable` (`mace.o`, address `0x0`, 80 bytes): clears the bits of `a0` in the ISA interrupt mask at
  `0xbf310018`. It raises the level with `spl7`, reads the mask with `pciio_pio_read64`, ANDs the old value with the
  complement of `a0`, writes the result with `pciio_pio_write64` (value first, address second), and restores the
  level with `splx`. Established.
- `mace_mask_enable` (`mace.o`, address `0x50`, 76 bytes): the same sequence as `mace_mask_disable`, with `a0` ORed
  into the mask. It keeps `a0` in a saved register across the calls and sets no return value, so v0 leaves `splx`
  with whatever that call returned. Established.
- `mace_mask_update` (`mace.o`, address `0x9c`, 92 bytes): one read-modify-write of the mask. It calls `spl7`, reads
  the mask, and stores the old value with the first argument's bits cleared and the second argument's bits set. It
  ends with `splx`. Established.
- `mace_mask_read` (`mace.o`, address `0xf8`, 64 bytes): reads the mask under `spl7`, keeps the value in its frame
  across `splx`, and returns it in v0. Established.
- `mace_mask_write` (`mace.o`, address `0x138`, 64 bytes): stores `a0` as the whole 64-bit mask, under `spl7` and
  `splx`. It writes no return value of its own. Established.
- `mace_stray` (`mace.o`, address `0x178`, 44 bytes): calls `cmn_err` with level 4, a format string from `.rodata` and
  the address of `intr` as the third argument. Established for the call. Inferred: it is the handler
  `mace_tbl_init` installs in every unused table entry, so a stray MACE interrupt is reported through `cmn_err`.
- `mace_tbl_init` (`mace.o`, address `0x1a4`, 72 bytes): fills the ten 56-byte entries of `mace_tbl`. Each entry gets
  `mace_stray` at byte 8, the word 4 at byte 12, and zeros at bytes 16 (word), 24 and 32 (doublewords). Entry 0 also
  gets a zero word at byte 0. Established.
- `mace_is_thd` (`mace.o`, address `0x1ec`, 64 bytes): takes a 64-bit mask in `a1` and returns 1 if it has any of bits
  19 to 16, bits 31 to 20, or either of bits 11 and 9 set; otherwise 0. Established from the three mask tests.
- `macevec_intrd` (`mace.o`, address `0x560`, 56 bytes): the body of an interrupt thread. It calls the function pointer
  stored at byte 0 of its argument with `a0` 0 and the word at byte 20 as `a1`, then calls `ipsema` on the argument
  plus 36. Established.
- `macevec_intrd_setup` (`mace.o`, address `0x4e8`, 120 bytes): starts the thread for one block. It hands
  `macevec_intrd` and the block to `xthread_set_func`, passes the word at byte 0 of the block to `fetch_kname`, and
  copies up to 16 bytes of the result with `strncpy` to offset 532 of the record the global at `-24552(zero)` points
  to. It ORs `0x400` into the word at byte 32 with `ll` and `sc`, then calls `ipsema` on the block plus 36.
  Established.
- `mace_intr` (`mace.o`, address `0x40c`, 220 bytes): the MACE interrupt dispatcher. It reads the 64-bit ISA interrupt
  status at `0xbf310010` with `pciio_pio_read64` and walks the ten `mace_tbl` entries. An entry takes the pending bits
  its mask at byte 32 covers. If the flags word at byte 40 has bit 12 (`0x1000`), the entry is a thread: the dispatcher
  clears the mask in the enable register with `mace_mask_disable`, stores the status at byte 24, and calls `vsema` on
  the entry plus 44. Otherwise it calls the handler at byte 8 with `a0` 0 and the argument at byte 16. Either way the
  entry's mask bits leave the pending set, and the walk stops when none are left or after ten entries. Established.

### PCI host layer (`pcimh.o`)

The IP32 PCI host provider runs over MACE. Most of its entries are stubs: an empty body, or a single return with a
fixed value. Each entry below states the value and what the routine touches, which is nothing unless it says otherwise.

- `pcimh_device_unregister` (`pcimh.o`, address `0x2654`, 8 bytes): an empty body. The return at `+0x0` and the nop in its
  delay slot are the whole routine. Established.
- `pcimh_driver_reg_callback` (`pcimh.o`, address `0x2664`, 8 bytes): a bare return, with the `jr` at `+0x0` and a nop at `+0x4`. Established.
- `pcimh_driver_unreg_callback` (`pcimh.o`, address `0x266c`, 8 bytes): a bare return, with the `jr` at `+0x0` and a nop
  at `+0x4`; the callback argument is never stored or called. Established.
- `pcimh_dma_enabled` (`pcimh.o`, address `0x265c`, 8 bytes): puts 1 in v0 in the delay slot at `+0x4`. Its arguments
  are not read. Established.
- `pcimh_error_devenable` (`pcimh.o`, address `0x2070`, 8 bytes): sets v0 to 0 in the delay slot at `+0x4`. Established.
- `pcimh_error_extract` (`pcimh.o`, address `0x2078`, 8 bytes): puts 255 in v0 in the delay slot at `+0x4`, whatever
  its arguments. Established.
- `pcimh_intr_cpu_get` (`pcimh.o`, address `0x1bd0`, 8 bytes): puts -1 in v0 in the delay slot at `+0x4`. Established.
- `pcimh_reset` (`pcimh.o`, address `0x1d9c`, 8 bytes): puts -1 in v0 in the delay slot at `+0x4` and does not touch the
  bus. Established.
- `pcimh_priority_set` (`pcimh.o`, address `0x1dd0`, 8 bytes): copies its second argument into v0 in the delay slot at
  `+0x4`. The first argument is not read. Established.
- `pcimh_write_gather_flush` (`pcimh.o`, address `0x1d94`, 8 bytes): sets v0 to 0 in the delay slot at `+0x4` and stores
  nothing. Established.
- `pcimh_pio_flush_init` (`pcimh.o`, address `0x14b8`, 8 bytes): sets v0 to 0 in the `jr` delay slot at `+0x4`, then returns. Established.
- `pcimh_pio_flush_del` (`pcimh.o`, address `0x14b0`, 8 bytes): a bare return, with the `jr` at `+0x0` and a nop at `+0x4`. Established.
- `pcimh_intr_setmustrun` (`pcimh.o`, address `0x14c0`, 8 bytes): a bare return, with the `jr` at `+0x0` and a nop at `+0x4`. Established.
- `pcimh_piomap_done` (`pcimh.o`, address `0xe04`, 8 bytes): a bare return, with the `jr` at `+0x0` and a nop at `+0x4`. Established.
- `pcimh_dmamap_done` (`pcimh.o`, address `0x16e4`, 8 bytes): a bare return, with the `jr` at `+0x0` and a nop at `+0x4`. Established.
- `pcimh_dmamap_drain` (`pcimh.o`, address `0x1874`, 8 bytes): a bare return, with the `jr` at `+0x0` and a nop at `+0x4`. Established.
- `pcimh_dmaaddr_drain` (`pcimh.o`, address `0x187c`, 8 bytes): a bare return, with the `jr` at `+0x0` and a nop at `+0x4`. Established.
- `pcimh_dmalist_drain` (`pcimh.o`, address `0x1884`, 8 bytes): a bare return, with the `jr` at `+0x0` and a nop at `+0x4`. Established.
- `pcimh_provider_shutdown` (`pcimh.o`, address `0x1d8c`, 8 bytes): a bare return, with the `jr` at `+0x0` and a nop at `+0x4`. Established.
- `pcimh_dmamap_free` (`pcimh.o`, address `0x1538`, 28 bytes): calls `kmem_free` with the first argument unchanged and
  a size of 12 bytes, then returns. Established.
- `pcimh_intr_free` (`pcimh.o`, address `0x19f0`, 28 bytes): calls `kmem_free` with the first argument unchanged and a
  size of 56 bytes. Established.
- `pcimh_piomap_free` (`pcimh.o`, address `0xdac`, 28 bytes): calls `kmem_free` with the first argument unchanged and a
  size of 28 bytes. Established.
- `pcimh_provider_startup` (`pcimh.o`, address `0x1d70`, 28 bytes): calls `pciio_init` with its own arguments and returns
  the value `pciio_init` leaves in v0. Established.
- `pcimh_config_get_safe` (`pcimh.o`, address `0x1e10`, 28 bytes): calls `pcimh_config_get` with its own arguments and
  returns that result unchanged. It adds no range or error check of its own. Established.
- `pcimh_businfo_get` (`pcimh.o`, address `0x2674`, 32 bytes): writes 1 to the words at `+0x0`, `+0x4`, `+0x8` and `+0xc`
  of a static record in `.bss`, and returns the record's address in v0. Established.
- `pcimh_pio_flush_read` (`pcimh.o`, address `0x1438`, 120 bytes): copies one value from the buffer at `a1` to the
  buffer at `a2`, when `a0` is nonzero and `a3` is 1, 2, 4 or 8. The copy is a byte, halfword, word or doubleword for
  those widths. It returns 1 after a copy and 0 otherwise, including for any other width. Established for the copy and
  the return. Inferred: the copy reads back the device after a programmed-I/O write, as the name suggests.

## IP32 PROM image layout (established, `usr/cpu/firmware/ip32prom.image` of IRIX 6.5.30, 431872 bytes)

The `firmware` segment is not compressed. It is the segment that carries almost all the code. The
file starts with an eight-byte `PROM` header and holds five `SHDR` records at `0x108` (`sloader`), `0x4108` (`env`), `0x4508`
(`post1`), `0x9308` (`firmware`) and `0x69308` (`version`); the file is `0x69700` bytes long. Every record has the same layout: the
word `SHDR`, a length word at +4 (`0x4000`, `0x400`, `0x4d44`, `0x5fffc`, `0x388`), three type bytes at +8, the segment name at +0xc,
a version string at +0x2c ("1.0" for the first three, "4.18" for `firmware` and `version`) and a per-segment check word at +0x34
(`0x8cb4693c`, `0x131811ae`, `0xc516c9e5`, `0x82b4a297`, `0x012d56b7`; the public decompiler calls these checksums, not verified here). Only the
`firmware` record carries two more words, the load address `0x81000000` at +0x38 and the code length `0x48e70` (298608 bytes) at
+0x3c. The segment begins eight bytes before the record, at file offset `0x9300`, with a branch over the header, and `0x9300` loads at
`0x81000000`; the code starts at file offset `0x9348`, address `0x81000048`. This first subsection is plain code: the 74,634 words from
`0x9348` to `0x52170` (`0x9300` plus the length) decode as instructions and all 4,989 `jal` and `j` targets lie inside `0x81000000` to
`0x81048e70`. The rest of the segment (file offset `0x52170` on, up to the next record) holds the strings and tables, as further subsections with their own headers that
were not decoded here (the public decompiler documents three subsections with separate load addresses); the message text
("checksum", "date", "boot [-f FILE] [-n] [ARGS]") is readable there. The first instructions copy
the arguments, build a stack at `0xa13fc000` and call `0x81040d28`. Loading the body at `0x81000000` (a KSEG0 address) is what makes
absolute branches resolve; read at any other base the code looks like data. No decompression is involved; the scan only needs a PROM
image entry with this base. The `sloader` and `post1` segments (which start with code in place of the extra two words) were not decoded here, except the `sloader` stores to calendar-clock user RAM read for [the coverage page](coverage.md); a decode of both for MACE and CRIME accesses is not done. Counted over the words from `0x9348` to `0x52170`
(established): 20 `lui` loads of the CRIME window base (`0xb400....`) and 74 of the MACE bases `0xbf08` (13), `0xbf28` (8), `0xbf30` (10), `0xbf31`
(16) and `0xbf32` (27). Also in the segment and not counted in the 74: 24 `lui 0xbf33`, 13 `lui 0xbf3a`, and one each of `0xbf10`, `0xbf18`
and `0xbf20`; which routines reach them is under "Bring-up sequence"; their roles are not read. The layout agrees with the independent public decompiler of this image (its notes give the same load address,
length and "branch over SHDR" structure).

## Bring-up sequence

The specification (printed pages 121 to 125, 161 to 165 and 181) gives no start-up procedure: every block's reset state is in its own unit, and the reset lines that start asserted include the external ISA controller (ring base bit 0, table 53, p. 123) and the audio codec (control bit 0, table 27, p. 62).

Established, IRIX 6.5.30 kernel and standalone code (read in full):

1. Clear the PCI error flags and write the PCI control register as one word (`mlreset`); the standalone library's PCI set-up does the same with a different value (see [mace_pci](../mace_pci/README.md#pci-control-0x1f080008-reset-value-and-what-firmware-leaves-in-it)).
2. Allocate the 32 KiB ISA ring buffer area and write its base to `0x1f310000` with bit 0 clear, which releases the external controller reset (`isa_dma_buf_init`).
3. Install handlers: `setcrimevector(7, ...)` for PCI errors and `setmaceisavector` (vectors 4 and 5) for the peripheral groups, then unmask the wanted bits in `0x1f310018`.
4. Each block's driver probes and attaches on its own (audio `a3_probe`, the video port's I2C reset, PS/2, the 16550 serial driver, the PCI device scan). No order across blocks was read.

The order inside a block, and what the PROM leaves, are on the unit pages and in [the platform page](../../platforms/ip32/mace-base.md#what-the-prom-leaves-in-the-onboard-scsi-functions-configuration-space). Which PROM routines reach which MACE block (a per-routine count of `lui` loads of each base in the 6.5.30 firmware segment; the counts are established, the roles are not read): the peripheral blocks `0xbf30` and `0xbf31` from `0x81000910` to `0x81001878`, `0x81003368`, `0x81004d48` to `0x81004edc`, `0x810232c4` and `0x81023c4c`; PS/2 `0xbf32` from `0x8101f250` to `0x8101fd44`; I2C `0xbf33` from `0x81001b5c` to `0x810021c8`; Ethernet `0xbf28` from `0x81008fb4` to `0x810094d0`; PCI `0xbf08` in five routines from `0x81011c74`; the three video blocks (`0xbf10`, `0xbf18`, `0xbf20`) in the single routine `0x81002708`; the calendar clock `0xbf3a` in nine routines from `0x81002e84`. Two `lui 0xbf31` sites fall outside the ranges above, `0x81009cf0` (in the serial port record set-up just before the console routines) and `0x8101ec14`; what they address is not read. The order start-up reaches them in comes from the main sequence at `0x81000370`, which the entry stub at `0x81000048` calls: the LEDs in the MACE miscellaneous control, CPU and cache set-up, the ISA chips (`0x81002e84`), the environment, then display, services and video timing ([entry and main sequence](../../software/firmware/ip32/prom-firmware-start.md#main-sequence-established-0x81000370)). That page reads the order within the services as inferred, and which MACE block each of those steps reaches has not been matched routine by routine.

## DMA and descriptor formats

MACE's bus-master engines each have their own page: the PCI bridge ([bus-master windows](../mace_pci/README.md#dma-and-bus-master-windows)), Ethernet ([transmit ring](../mace_ethernet/mace-ethernet.md#transmit-ring) and receive clusters), audio ([DMA rings](../mace_audio/mace-audio.md#dma-rings)), the two serial ports ([packet formats](../mace_serial_dma/mace-serial-dma.md#packet-formats)), the parallel port ([mace_isa](../mace_isa/README.md)) and the video channels ([video notes](../mace_video_out/mace-video.md)). The peripheral controller's ring buffers sit in one 32 KiB aligned area whose base is the ring base register (established, printed page 123); each of the eight rings is 4 KiB.

## Byte order

Established: the CRIME to MACE link is big-endian and carries 64-bit doublewords as two 32-bit words (printed page 170). Peripheral and timer registers are on 64-bit boundaries and accessed with 64-bit programmed I/O (printed pages 122 and 148); the PCI host registers are 32-bit words; the external ISA registers are single bytes, one per 256 bytes, in byte lane 7 for the calendar clock in the IRIX kernel, monitor and PROM code and for Linux and OpenBSD, but `ecplp.o` addresses the parallel-port and ECP registers at lane 0 of their slices (no constant it builds ends in 7; read from the census context). The specification gives the spacing and calls each register 256 bytes wide, so a whole slice may decode to one register, which would reconcile the two; no source tests it (unknown; settled by reading lanes 0 to 7 of one slice on hardware, as [the platform page](../../platforms/ip32/mace-base.md) also lists). PCI byte placement is on [the PCI page](../mace_pci/README.md#byte-order). The Ethernet, audio and video blocks give their own formats on their pages.

## Timing and ordering

Established (printed pages 171 and 172): transactions CRIME sends to one MACE block complete in order and two PIO writes to different blocks may not; CRIME has at most two PIO writes or one PIO read outstanding; the PCI clock is 33.33 MHz and unsynchronised to the 66 MHz system clock; one interrupt packet is outstanding at a time. The specification disagrees with itself about interrupt versus DMA write ordering (page 172 says interrupts bypass pending memory writes and software should flush with a PIO read; page 179 says they are strongly ordered); see [the PCI page](../mace_pci/README.md#timing-and-ordering).

## Revision differences

The chip specification is revision 2.0. The one published revision difference list is for host bridge revision 0 (MACE 1.0): see [the PCI page](../mace_pci/README.md#revision-differences). Beyond it, the IRIX PS/2 code branches on a flag read from `0x1f310000` bit 4, and whether it is a revision strap is unknown ([MACE coverage](coverage.md#0x310000-bit-4-and-mace_rev-tried-still-unknown)). Per block differences are not published.

## Errata and driver workarounds

The published errata are the host bridge revision 0 list ([PCI page](../mace_pci/README.md#revision-differences)) and the note that the earliest CRIME does not alias the upper 16 MB of PCI I/O and low memory. Driver workarounds (established, IRIX): the `rad_dd` attach routine turns PCI read-ahead (control bit 11) off; PCI configuration is always accessed as 32-bit words with narrow fields merged in software; `pioflush` in the Ethernet driver reads through an alias of the audio status register to flush write buffering; the PS/2 code treats status bit 6 differently when the `0x310000` bit 4 flag is clear.

## Board wiring

The O2 board's PCI device numbering, interrupt routing to CRIME, serial and calendar clock connections and the stock PROM's PCI assignments are in [the platform page](../../platforms/ip32/mace-base.md). The I2C bus devices are on [mace_i2c](../mace_i2c/README.md#board-wiring).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register units](#register-units) |
| reset values | [Reset expectations](#reset-expectations) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts-established-mace_intr-setmaceisavector-mace_mask_) |
| DMA and descriptor formats | [DMA and descriptor formats](#dma-and-descriptor-formats) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error reporting](#error-reporting-for-a-refused-or-timed-out-cpu-access) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Against the public drivers](#against-the-public-drivers) |
| pixel formats and arithmetic | [Video pixel and buffer formats](../mace_video_out/mace-video.md#pixel-and-buffer-formats) |
| algorithms | [Ethernet address filter](../mace_ethernet/mace-ethernet.md#address-filter) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Open

See questions/README.md and [devices/mace/coverage.md](coverage.md): the IP32 PROM census entry, the Ethernet,
serial and video blocks reached by pointer, the failure behaviour above, `0x310000` bit 4 and the PS/2 revision 0 handling,
and the calendar-clock RAM stride (base register `0x0e` and size 114 established, stride conflicts with the specification).

## Cold read

Last read at 5fc579d8fb4f on 2026-12-25: 3 gaps fixed, 5 hardware-only, 9 model approximations listed below.

- `0x310000` bit 4 (`mace_rev`): the PS/2 model has no revision input, and the model drops writes to bit 4 (writable bits `0xffff8001`), so it always reads 0. Partial: whether bit 4 is a revision strap.
- `0x310010` power-on: the model reads `0x1400` (PS/2 poll flags, bits 10 and 12), where the QEMU manual's register table gives 0. Partial: the real power-on value, since page 125 prints no reset.
- PCI error flags: the model sets bits 31 and 19 on a master abort (plus 20 for a configuration cycle) and 27 on a bad-size access, and a zero write clears only 31 (with 19) and 27. Page 162 makes bits 23 to 31 and 4 clearable by a zero write; of those the model never sets 4, 23 to 26 or 28 to 30.
- Calendar user RAM: the model steps 256 bytes per register (DS1685 model), while this page leaves the step of `read_dallas_nvram` unknown. Partial: whether the hardware decodes the one-byte step.
- Serial MCR bit 3: the model's UART interrupt output ignores MCR bit 3, and this page leaves whether bit 3 gates ISA bit 20 or 26 unknown. Partial: that gating.
- Timer compare registers (`0x340008` to `0x340018`): the model resets them to 0, and the page gives no reset. Partial: their power-on values.
- Parallel port and ECP (`0x380000`, `0x388000`): absent in the model, so reads return 0 and log `LOG_UNIMP`, and the `ecplp.o` paths do not run.
- Video blocks (`0x100000` to `0x200000`): absent in the model, so `0x200058`, which `mvpprobe` reads, returns 0.
- I2C (`0x330000`): absent from every machine (test-only model), so the `_mvpi2c_*` paths do not run.
