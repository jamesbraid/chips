# IRIX 6.5.30 IP35: when `hinv` groups the processors

Why `hinv` prints one `N 700 MHZ IP35 Processors` line on one boot and one `Processor N: 700 MHZ IP35` line per CPU on
another, although every CPU reports the same speed and revision. The kernel decides, at inventory time, from a clock
speed it measures on each CPU and never prints.

Evidence: the IRIX 6.5.30 IP35 `/unix` (ELF with symbols, addresses below), and the public IRIX 6.5.7 source for the
`hinv` command, `add_cpuboard`, `get_cpu_freq`, `findcpufreq`, `cpu_cycles_adjust` and `klhwg_cpu_invent_info`. The
shipped 6.5.30 `hinv` binary was not read. Labels follow [AGENTS.md](../../../AGENTS.md).

## `hinv` compares nothing

`hinv` prints one line for each processor-board inventory record (class `INV_PROCESSOR`, type `INV_CPUBOARD`). A record
with unit -1 prints as `N <MHz> MHZ IP35 Processors`, with `N` taken from `sysmp(MP_NPROCS)`. Any other unit prints as
`Processor <unit>: <MHz> MHZ IP35`. **established** (source, `display_item`).

## The kernel's condition

`add_cpuboard` (`0xc000000000065a4c`, read in full) takes the master CPU's two private-data words and compares every
booted CPU with them. **established**.

| Compared | Private-data offset | Set from |
|---|---|---|
| `cpufreq`: measured pipeline clock over two, in whole MHz (350 for a 700 MHz part) | 1864 | `findcpufreq`, below |
| `p_cputype_word`: the whole PRId | 1156 | the CPU's PRId register (`coproc_find`) |

- All equal: one record with unit -1. **established**.
- Any difference: one record per enabled CPU with its CPU id as unit, in CPU id order. **established**.
- Nothing else takes part: not cache size, FPU revision, nasid, slice, module, KLCONFIG contents or the order of the
  CPUs. **established**. Cache sizes and FPU revision only decide how many cache and chip records are added.

The MHz in the record is not the compared value. `get_cpu_freq` (`0xc000000000065a08`) returns the speed in the CPU's
detailed inventory label when the CPU has one, and twice `cpufreq` when it has none. `klhwg_cpu_invent_info`
(`0xc0000000000723a8`) fills that label from the CPU's KLCONFIG component, which the PROM writes. So a split listing can
show the same speed on every line, and `hinv -v -c processor`, which prints only the label, can show identical CPUs.
**established**. How the PROM arrives at the KLCONFIG speed is **unknown** here (not traced).

## The measurement

`findcpufreq` (`0xc0000000000699b8`) returns a cached per-CPU cycle count rounded to the nearest MHz. The count is
taken once per CPU by the code at `0xc0000000000698bc` to `0xc0000000000699b4`, read in full. **established**.

1. Raise to `splhi`.
2. Read `PI_RT_COUNTER` of the local Bedrock (`0x9200000001030100`). This is the start of the window.
3. Write 0 to CP0 Count.
4. Read `LB_RT_LOCAL_CTRL` (`0x9200000001604200`). A counter tick is `((value >> 4) & 0x3ff) * 10 + 10` ns, and the
   window is as many ticks as make one second.
5. Poll `PI_RT_COUNTER` until the window ends, then read CP0 Count.
6. Pass the count to `cpu_cycles_adjust` (`0xc000000000045458`).

`cpu_cycles_adjust` finds this CPU's KLCONFIG component by nasid and slice. If twice the count, truncated to whole MHz,
is within 2 MHz of the component's speed `S`, it returns `S * 500000`; otherwise the raw count. **established**.

For `S` = 700 (arithmetic on the code above, **inferred**):

| Raw Count over the window | `cpufreq` |
|---|---|
| 349,000,000 to 351,499,999 | 350 (snapped to KLCONFIG) |
| 348,500,000 to 348,999,999 | 349 |
| 351,500,000 and up | the raw count rounded, 352 or more |
| below 348,500,000 | the raw count rounded, 348 or less |

The master measures during its own private-data setup (call at `0xc0000000002937e4`). Each other CPU measures in
`cboot` (call at `0xc000000000066574`) before it takes the boot lock, so their windows can overlap. **established** for
the call sites, **inferred** for the overlap.

## What an emulator or a faulty machine must hold

Count and the Bedrock counter have to stay in step across steps 2 to 5 on every CPU. A delay of about 2.9 ms or more
between steps 2 and 3 loses that many cycles from the count and gives 349 or less; a delay of about 4.3 ms or more
between the last counter read and the Count read gives 352 or more. One such CPU splits the listing for the whole
system. **inferred**.

To see which CPU differed, read the 32-bit word at `0xffffffffffffc748` (`cpufreq`) on each CPU; the raw, adjusted
cycle count is the word at `0xffffffffffffc74c`. **established** (the addresses the code above uses).
