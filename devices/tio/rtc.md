# TIO free-running counter at `0x901c_0000`: rate, enable, and what reads it

Question. What is the counter at `0x901c_0000 | NASID << 38` (the Prism TIO's clock register), how fast does it count, what turns it on, and what reads it, in the SHub 1 and SHub 2 PROMs and in Linux?

**Image and method.** `shub1snprom.bin` of snprom 10.54 (SAL 5.04, sha256 `51ccf9ad...34617`, flat at `0xffa00000`), read in an `ia64-linux-gnu-objdump` listing of the same bytes. TIO class tables: `0xffbd8698` (TIO, accept part `0x4422`); the slot-to-function map was read from the table (descriptor to entry): slot `0x120` `0xffa98170`, `0x140` `0xffa98b60`, `0x150` `0xffa98de0`, `0x158` `0xffa98e60`, `0x160` `0xffa98f30`. Linux: linux-sn2 tag `v7.3-rc3-epic1-sn2-gpu` (`69571599c577`), and the history tree at `v2.6.5` and `v2.6.27`. Nothing was run and no hardware was read. The register row is [registers.md](registers.md#register-rtc); the PROM's wider TIO traffic is [the SHub 1 firmware page](prom-access-shub1.md), whose section 15.1 describes the `clock is bad` check this page extends.

**Not re-derived in this repository.** The SHub 1 PROM image named above is held in the reference root as `sn2/snprom-10.54-70399/boot/efi/efi/sgi/snprom/shub1snprom.bin` (sha256 above), but no address, offset or immediate taken from it on this page has been re-derived here yet; each is carried over from the original reading. Route: disassemble it flat at `0xffa00000` and compare the cited addresses.

**Grades.** *established*: read in the listing or the source, or what the PROM or Linux needs, never a silicon fact. *inferred*: reasoned, reason given. *unknown*: not settled, with the route.

## Answer in short

- **The register** (established): one 64-bit register, written with `st8` by `0xffa98de0` (slot `0x150`) and read with `ld8` by `0xffa98f30` (slot `0x160`), both at `0x8000_0008_901c_0000 | NASID << 38` (`movl` at `0xffa98e16` and `0xffa98f56`). It is the same offset (`0x1c_0000` of the local block) as the SHub's `SH_RTC` (`0x1_101c_0000` on SHub 1, `0x2_101c_0000` on SHub 2), whose width is 55 bits (Linux `SH_RTC_MASK`, `0x007fffffffffffff`). That the TIO's counter is 55 bits wide is inferred from the shared offset, not read.
- **Rate** (inferred): 20 MHz, 50 ns a tick, the same as a SHub that the PROM has started. The PROM writes period 50 into the TIO's clock-control register (below) and nothing in the image gives the TIO another unit. The PROM never converts a TIO count to time: its delays use the local SHub's counter (`0x81_101c_0000`, [OS hand-off page](../../software/firmware/snprom/os-handoff-tables.md)) and its period field. The only requirement the code places on the rate is that the counter moves forward at least once in 5 microseconds (section 3).
- **Enable** (established as the writes, inferred as the roles): the TIO's own clock-control register is `0x9006_0700` (the offset of SHub 2's `SH2_GC_SRC_CTRL`; SHub 1's is `0x1006_0280`). Early init (slot `0x120`, `0xffa98170`), once its allocation call at `0xffa9830c` (`0xffac30c0`) succeeds (a zero result skips to `0xffa98a90`), calls slot `0x140` (`0xffa98b60`, call at `0xffa9833c`) with mode 2 and period 50 (`mov r72=2`, `mov r73=50` at `0xffa98330` and `0xffa98326`), which stores `0x1_0000_0041` (`SOURCE_SEL` bits 33:32 = 1, period field bits 13:4 = 4, bit 0 = 1), then stores 0 to `0x901c_0000` (`movl` at `0xffa98346`, `mov r72=r0` at `0xffa98350`, call `0xffa9836c`). That is the order the SHub 1 page documents for the SHub: control, then counter.
- **Readers** (established): in the PROM only the `clock is bad` check (section 3) reads it at known sites; Linux never reads a TIO counter (section 4).

A real Prism's two TIOs do count in this register ([readings](README.md#read-on-a-real-prism)): a few seconds past the
SHub counter in each register dump, and the count survives a warm restart (inferred; the contributor's unpublished reads, reported by the QEMU
`sgi-origami` commit b736e89afef8).

## 1. The control register and its three writers

Slot `0x140` (`0xffa98b60`, arguments: node record, mode, period in ns) builds the value from the mode:

- **Mode 2 or more** (`cmp4.ltu 1,mode` at `0xffa98b76`; branch not taken): value = `0x1_0000_0000 | ((period/10 - 1) << 4) | 1`, so `0x1_0000_0041` for 50 ns (`or` of `0x100000000` at `0xffa98bf0`, `or` of 1 at `0xffa98bfc`; the divide by 10 is a multiply-shift, `0xffa98b80` to `0xffa98bbc`). Stored with `st8` through `0xffa0e640` to `0x8000_0008_9006_0700 | NASID << 38` (`movl` at `0xffa98c06`).
- **Mode 0 or 1** (branch to `0xffa98c60`): the period field is the same, bit 0 is clear, and bit 33 is `x ^ mode` where `x` comes from `0xffa7fcb0` and `0xffa7f8c0` (not read). So `SOURCE_SEL` is 0 or 2 and the counter is not self-enabled. This is the slave form the SHub page describes.
- Slot `0x158` (`0xffa98e60`) reads the register, clears bit 0 and bits 33:32 (AND `0xfffffffcfffffffe`), sets bit 32 (OR `0x1_0000_0000`) and writes it back: own clock source, bit 0 clear.

Who calls them (established, `0xffaf1910`, the routine the clock check's caller `0xffaf0f10` runs first, call at `0xffaf0fcc`): for every node entry slot `0x140` with mode = the entry's connection byte (`+124`) minus 1 and the master's period (from `0xffa0da00`); then, for the master's own object, slot `0x158` and slot `0x160` (the read returns `T`); then for every node entry slot `0x150` with `T`; last, slot `0x140` on the master with mode 2 and the master's period. In order: slaves are put in network-clock mode, the master's counter is read with bit 0 clear, `T` is written everywhere, the master is restarted. The reading of bit 0 as "count enable" and the source bits as clock select is from the SHub header text and is inferred; the call order and arguments are established.

## 2. What the TIO needs of the counter

The PROM needs (established as the accesses, established as the needs):

1. `0x9006_0700`: accept 8-byte stores and return what was stored (slots `0x140` and `0x158` do not read it back before slot `0x158`, which reads it once).
2. `0x901c_0000`: accept an 8-byte store of any value (0 at early init, `T` at distribution) and, after the store, return a strictly increasing sequence of values.

A model must not stall the counter when bit 0 of the control register is clear. Slaves are written with bit 0 clear (mode 0 or 1), and the check then expects them to have moved; what a real slave counts from in that mode (the network clock or its own oscillator) is unknown, so the safe model is a counter that always advances at 20 ticks a microsecond after its first store and is not gated by `0x9006_0700`.

## 3. The PROM's reader: the clock check

`0xffaf0f10` (the clock check; its odd-NASID print is `%I: clock is bad`, `ERROR: RTC is not advancing on %I` is the even-NASID form) first runs `0xffaf1910`, which returns `T`, waits 5 microseconds on the master's clock (`0xffa0db90(5)`, call `0xffaf0fec`), then reads every node's counter through slot `0x160` and compares `T < value` unsigned (`0xffaf1150`). The TIO's slot `0x160` is `0xffa98f30`, one `ld8` at `0x8000_0008_901c_0000 | NASID << 38`. A value at or below `T` prints for an odd NASID (the TIO's) and sets status 211 on an even one; the print is harmless to the boot ([TIO page 15.1](prom-access-shub1.md#151-the-clock-check-and-clock-is-bad-established-harmless)).

Other readers of slot `0x160` exist but were not traced: `0xffaaa9e6` and `0xffaaadf6` call it through a node object's class table inside polling loops that read `0x40_0000_4f00` and `0x40_0100_1900` with a timeout. Whether a TIO object reaches them is unknown, so a counter that stops or runs backwards on a TIO could make a timeout fire; a monotonic counter cannot.

### The same check on the SHub 2 PROM

Read in `shub2snprom.bin` of snprom 10.54 (sha256 `3ea83318...e2c793`, flat at `0xff400000`). It asks for the same thing as the SHub 1 PROM: a value above the one just stored. No frequency is measured or compared.

- **The check** (established) is `0xff506560`, called at `0xff4c2edc`. It runs the distribution `0xff506f60` (call at `0xff50661c`), which returns the stored value, T, waits `0xff420130(5)` (call at `0xff50663c`), then reads each node's counter through method slot `0x160` (call at `0xff50679c`). A node passes only if T < value, a 64-bit unsigned compare (`cmp.ltu` at `0xff5067a0`). An odd node number (a TIO) that fails prints `%I: clock is bad` (string `0xff5dca80`) and boot goes on; an even one also has its processors marked disabled.
- **The stored value** (established as the accesses; that the object is the master node's is inferred) is read through slots `0x158` and `0x160` of the object at state `+56`, then stored in every present node's counter through slot `0x150` (the loop at `0xff507400`; it is returned at `0xff507630`).
- **The wait** (established) is 5 microseconds counted on the local SHub's counter `0x8000_0002_101c_0000`: `0xff420130` divides 5000 by the tick period that `0xff41ffa0` computes from the SHub register `0x2_1006_0700` (bits 13:4, times 10, plus 10 ns). At 50 ns that is 100 ticks.
- **The TIO's methods** (established) come from the TIO table `0xff5fd508`: slot `0x140` `0xff4b06c0` (control `0x9006_0700`), slot `0x150` `0xff4b0a40` (store the counter), slot `0x158` `0xff4b0bb0`, slot `0x160` `0xff4b0e60` (one 8-byte load of `0x901c_0000`).
- **Address** (established): for an odd node number `N`, `0x8000_0000_0000_0000 | N << (40 - V) | 1 << (38 - V) | 0x901c_0000`, with `V` read from `0x8000_0002_2011_0000` before each access (`0xff4b0e60` to `0xff4b0f9c`; the control register is formed the same way).

A model therefore passes if the TIO counter takes the 8-byte store, reads back a value strictly above it within 5 microseconds of the master's clock, and keeps advancing. A counter that ignores the store and counts from its own start fails whenever it is behind T; one that returns the stored value unchanged fails too. The compare sets no rate beyond one tick in the wait and no width beyond holding T, a SHub counter value (55 bits).

## 4. Linux

Established, from the source only. Linux reads one counter, the local SHub's: `RTC_COUNTER_ADDR` is `LOCAL_MMR_ADDR(SH_RTC)` (`arch/ia64/include/asm/sn/clksupport.h:24`), read by `sn2_timer.c`'s clock source (`arch/ia64/sn/kernel/sn2/timer.c:29`, registered at `:60` with `sn_rtc_cycles_per_second`), `sn_udelay` (`:49` to `:53`), `sn_setup` (`arch/ia64/sn/kernel/setup.c:375`) and, in 2.6.27, `drivers/char/mmtimer.c` (the same local-node address). The rate is not a register: `sn_setup` asks SAL `SAL_FREQ_BASE` with clock type 2 (`setup.c:489`) and uses the answer, with a 33.3 MHz (`1,000,000,000,000 / 30,000`) fallback when the call fails (`:495`). The SHub 1 PROM answers `1,000,000,000 / period` ([SHub reset page](../shub/prom-reset.md)), 20,000,000 for its own 50 ns write. No code in the tree names a TIO RTC: no TIO header, `tiocx.c`, or TIO error code reads `0x1c_0000`. The 2.6.5 tree reads the same local counter (`include/asm-ia64/sn/clksupport.h:38`, `arch/ia64/sn/kernel/sn2/timer.c`), and 2.6.27's users of `rtc_time` are the same four files (`clksupport.h`, `setup.c`, `timer.c`, `mmtimer.c`). Not searched: SGI's 2.6.5-7.244 to 7.308 and 2.6.16 trees beyond the mainline files. (The Linux file and line citations here were not re-checked by the independent reader against a pinned tag.)

## Still unknown, and what would settle it

- **The counter's real tick rate and width.** Route: a TIO register specification, the system-controller firmware tables (sysco holds readings of the L1's JTAG register names), or a hardware read (needs the owner's approval).
- **Whether the counter needs bit 0 or the source bits of `0x9006_0700` to count, and whether a slave counts without the network clock.** Route: the same specification; or decode `0xffa7fcb0` and `0xffa7f8c0` (the mode 0 and 1 source selection) to see which clock sources the PROM believes exist.
- **Whether a TIO object reaches the timeout loops at `0xffaaa9e6` and `0xffaaadf6`.** Route: trace the callers of those two routines and their object argument.
- **Reset value.** No source states it; the PROM stores a value before any read (inferred). Route: as the first item.
