# IP27 PROM: how it sizes memory through the Hub back door (progress code 0x4b)

Also searched as: Hub memory-bank back door, `mdir_config`, bank probe, absent-bank classification, premium or standard directory,
"Bank %d: %s MB (%s)", "Mixed standard and premium memory", `size_back_door`, `bd_type`, `bd_alias`, eight-byte store at bank base plus 0x18.

Question answered: how does the Origin 200 and 2000 CPU PROM decide which of the eight 512 MB bank windows hold memory, how big each is, and whether
the directory is standard or premium, and what does that mean for a model of the Hub's back-door windows. Ratings follow [AGENTS.md](../../../AGENTS.md).
**Established** here means the public IRIX 6.5.7m source (the PROM's memory and directory code) and PROM 6.156 (`ip27prom.img`, load `0xc00000001fc00000`)
agree: the functions below were read in full in both. The Hub register layout is in [devices/hub_md/README.md](../../../devices/hub_md/README.md) and
[decode-mapped-uncached-and-region.md](../../../platforms/decode-mapped-uncached-and-region.md).

## What the PROM does, in order (`mdir_config`, PROM 6.156 `0x1fc566c8`; progress code `0x4b`, "memory directory config")

Called once per node from the node's start-up path (`0x1fc4c1e8`, after the Hub's DIMM mode, refresh and queue-size set-up and before the I2C set-up, codes
`0x4a` and `0x4c`). All reads and writes are 64 bits wide.

1. **Force the probe configuration.** Read `MD_MEMORY_CONFIG` (node offset `0x200018`, through `0x9200000001a00000 + (nasid << 32) + 0x18`) and
   write it back with all eight bank fields set to 7 (512 MB) and the premium directory bit (28) set: the stored value ORs in `0x10ffffff`. The
   comment gives the reason: with every bank window at full size no probe address lands in a hole, and premium format lets the upper 32 bits of a
   back-door entry be tested. So during the probe the node decodes 8 x 512 MB = 4 GiB of window whatever is installed.
2. **For each bank 0 to 7**, base address `0x9600000000000000 + (nasid << 32) + (bank << 29)` (uncached), run `size_back_door(base)`. It returns an
   `MD_SIZE` code and a premium flag; code 0 (empty) skips the bank.
3. **Special case for 64 MB.** A 32 MB bank has the same back-door extent as a 64 MB one. If the probe says 64 MB, `size_check_32mb` (`0x1fc28320`)
   decides by writing real memory: if it fails the size is 32 MB.
4. Print `Bank %d: %s MB (%s)` with "premium" or "standard", record the size code in the new configuration, and collect a premium mask.
5. **Mixed memory.** If any bank was standard, all are treated as standard (the premium bit stays clear), printing "Mixed standard and premium memory" when
   some were premium. If every populated bank was premium the premium bit is set. If nothing was found it prints "No memory found".
6. **Write the result.** The new configuration keeps every other field of the old word and replaces only the eight bank codes and the premium bit; then
   it prints "Local memory configured: N MB (premium|standard)".

## The back door and the probe (`size_back_door`, `0x1fc28460`)

A bank's directory and protection entries are reachable through the back door window at `0x90000000c0000000` (for the 4 GiB node space of M mode).
The entry for a memory address `pa` is `0x90000000c0000000 | (pa & nasid bits) | ((pa >> 2) & 0x3ffffc00)`. The PROM probes this space and not the memory, because a bank's back-door capacity follows its memory size.

| Routine (6.156) | What it does | Rating |
|---|---|---|
| `bd_type` (`0x1fc28290`) | Store `0xd555555555555555` (the test pattern with bit 63, "keep this ECC as written", set) to the entry's first doubleword and `0x8000000000000000` to the second, read the first back. If bits 47:0 equal `0x555555555555` it is **premium** (returns 1). Otherwise if bits 15:0 equal `0x5555` it is **standard** (0). Anything else is **absent** (-1). The source adds a save and restore of both words; the shipped build does not do it | established |
| `bd_alias` (`0x1fc2826c`) | Store `0x8000000000005555` at one entry and `0x800000000000aaaa` at another, read the first, and report an alias if bits 15:0 are no longer `0x5555`. Only 16 bits are compared, so it works the same for standard and premium | established |
| `size_back_door` (`0x1fc28460`) | `bd_type` at the bank's first entry; -1 means empty and nothing else is touched. Otherwise try sizes from 512 MB down to 32 MB: for size S probe the entry for `base + S/2`; the first S where that entry does **not** alias the first entry and has the **same type** is the bank size | established |
| `size_check_256mb` (`0x1fc2812c`) | Only when the loop answered 512 MB: tests for a hole inside a 256 MB bank. Sets the premium bit to the bank's type and the ignore-ECC bit (29), clears the processor's system-address ECC check enables, initialises the back-door entries for the page at `base` and the page at `base + 64 MB`, **zeroes 4096 bytes at each with `memset`**, stores `0x55` at `base` and `0xaa` at `base + 64 MB`, and reads `base`. A read that is not `0x55` means the second address aliased the first, so the bank is 256 MB, not 512. It then clears the resulting error latches and restores both registers | established |
| `size_check_32mb` (`0x1fc28320`) | The same routine with `base + 32 MB`; run only when the loop answered 64 MB, to tell a 32 MB bank | established |

The standard back door holds 16 bits per entry, in the memory DIMMs themselves; premium adds a directory DIMM that carries the other 32 bits. So
the premium or standard answer is the width of the back-door entry the hardware keeps.

## Answers to the questions asked of this page

- **The eight-byte store at bank 1 base + 0x18.** `memset` (`0x1fc47364`) on an aligned block stores 32 bytes per pass in the order `+0x18`, `+0x10`,
  `+0x08`, `+0x00`. So the first eight-byte store of the zero fill at a bank's base lands at `base + 0x18`, in **both** twins (`size_check_256mb` and
  `size_check_32mb`; the address in `$ra` after the call, `0x1fc281e8` or `0x1fc283dc`, tells which). Which twin ran for bank 1 depends on the size the loop
  returned (512 MB: the 256 MB check; 64 MB: the 32 MB check). Established. The classify-as-empty requirement is unaffected: the empty answer comes from `bd_type`
  returning -1, before either twin runs, and a bank classified empty never reaches the twins. So the requirement that the low 16 bits of an absent bank's
  back-door entry never read back as `0x5555` (the pattern the probe just wrote) stands: that is exactly `bd_type`'s standard test and `bd_alias`'s alias test.
- **"Bank 0: 512 MB (premium)" on a 256 MB machine.** The size printed is the loop's answer, not the populated amount, and "premium" is `bd_type` returning
  1. 512 MB comes out when the entry at `base + 256 MB` does not alias the entry at `base`, which the PROM expects hardware to do when a 256 MB bank's
  address bits wrap (inferred from the probe's design); a model with a flat back-door window of the full size does not wrap. "Premium" comes out when bits 47:0 of the entry keep the full
  pattern; a standard-directory model must keep only bits 15:0 so the second test in `bd_type` matches instead. So the line **does contradict the
  standard classification**: it shows the model's back-door entries are wider than 16 bits and do not alias at the bank size. It is not a declared
  size. Inferred for the model (the PROM side is established).
- **Does the walk loop or stall at this step?** `mdir_config` is bounded: 8 banks, at most 6 size trials plus two checks per bank, each trial a handful of
  accesses, and two 4 KiB `memset` calls for a 512 MB or 64 MB bank. No loop depends on the amount of memory. The source gives no loop at this step that
  could run for minutes; a stall seen after code `0x4b` is cost per access in the model (every probe at an absent bank takes a bus error) or something
  after the routine returns. Established for the PROM; the stall's actual cause is **unknown**: would be settled by sampling the guest program counter while
  it stalls and matching it to the addresses above.
- **The read at physical `0xffffff00`.** None of the routines above forms that address: the probe's own accesses are the bank bases (`0x9600000000000000`
  plus `bank << 29`), `base + 32 MB` or `base + 64 MB`, and back-door entries at `0x90000000c0000000 | ...`. The probe does force the node to eight
  512 MB banks (4 GiB), so a read in the top 256 bytes of bank 7 (`0x96000000ffffff00`) would decode regardless of installed memory; whether the
  PROM reads there, and whether the address moves with the installed size, is **unknown**: would be settled by the program counter of the faulting load.
