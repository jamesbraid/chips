# Census tools

Static register-access census from MIPS binaries. One config per chip in `configs/`, marked `mode`
spec-backed or no-spec.

The tools below are in the retools submodule, under `retools/tools/chips/`; run them from the repository
root (`retools/tools/chips/scan.py tools/configs/bridge.json ...`). The configs stay here in `configs/`.

| Stage | Tool | Output (work/) |
|---|---|---|
| 1 disassemble (container) | `disasm.sh CONFIG` | `dis/*.s`, `.nm`, literal pools; PROM containers unpacked by `retools/tools/prom/promkit unpack` |
| 2 scan | `scan.py CONFIG --base . --out work/CHIP` | `sites.tsv`, `unresolved.tsv`, `suspects.tsv`, `scope.tsv`, `accessor-calls.tsv`, `scan-stats.json` |
| 3 reference | `ref.py` | `ref.json` (datasheet, specification, model entries), spec-backed only |
| 4 join | `join.py` | `CHIP-census.tsv`, `-census-sites.tsv`, `-census-windows.tsv` |
| 4b fields | `fields.py` | `CHIP-fields.tsv`, `CHIP-context.tsv` |
| 5 report | `report.py` | `devices/*/census/CHIP/census.md` |
| 6 definitions | `retools/tools/chips/gen_headers.py`, then `retools/tools/defs/defs-gen` | `devices/CHIP/registers.toml`, then `generated/` |

`run.sh CONFIG DATASHEET_REPO MODEL_CHECKOUT [REF]` runs all of it (the comparison needs the datasheets
and model source it compares against; without them run stages 1, 2 and 4b by hand). `setup-clone.sh` prepares a clone and `re-run` runs a command in the toolchain container
(see the README).

How the scan works: a forward data-flow over each function's basic blocks, keeping the distinct states that
reach a block (path-sensitive, capped), tracking constants, window pointers (plus an index flag), the chip-type
discriminator and the identification-word part number. A compare of either against a constant names the chip
for the path. A load or store through a window pointer is one site. Window pointers handed to a callee that is
not seeded, loads and stores through an unresolved base with a register-like displacement, and basic blocks
the flow never reached are all reported, never guessed.

Known limits: index registers are not followed (families are recorded at their base); jump tables are not
followed; PROM images have no symbols and are split into pseudo-functions after each `jr $31`; a PROM's window base
built at run time is found only through an identification-register probe.
Seeds, field-rule and variant syntax: see `configs/bridge.json` (worked example) and `configs/bedrock.json`
(literal-pool windows).
A register the census sees in one direction only (a read-back through a run-time index) takes its access from `register_access`,
keyed by census offset: `{"0x10000": {"access": "rw", "from": "source note"}}` (`configs/heart.json`).
Drivers that keep the window pointer in a per-device record (`configs/ioc3.json`, `configs/ioc4.json`): seed the record
as a base at an offset above every register, add a `field_rules` entry for each pointer field the attach routine stores,
and set `record_skip_above` to that offset so the record's own fields are not reported as registers. A `seeds.returns`
entry may carry `arg` (a register number) and `equals`, so a mapping call returns a window pointer only for one space
selector (configuration space and a base-address window share one callee).

A chip with no memory window (the network router, reached by vector packets) has no sites for the scan to follow.
`callargs.py CONFIG --base . --out DIR` reads the constants a driver passes to the chip's accessor routines instead (the
config's `call_census` section: callee, argument register, direction, optional names and hand-read rows) and writes the
same `census.tsv` and `census-sites.tsv` shape as the scan, plus `call-sites.tsv`, `values.tsv`, `census-symbolic.tsv` and
`unresolved.tsv`. `configs/router.json`, `configs/l1-commands.json` and `configs/l1-tasks.json` use it. A config key
`or_is_add` (scan.py) makes an `ori` on a window pointer add the constant; it is for a register block reached as a window
constant plus an or-ed offset (`configs/l1.json`) and is off by default.

`retools/tools/mips_shim.py` is a unicorn harness for running a shipped routine over chosen inputs (see
`retools/tools/test_mips_shim.py` for the pattern).

## Scanner status

The scan reads the global pointer of each object from its options record (the lowest-literal-displacement rule is a
flagged fallback; no object checked needed it). Alternatives chosen by a conditional move stay separate conditional
sites. Loop counters are widened to one indexed site rather than one site per pass. Routines are cut by control flow:
after a return that nothing branches to, and at call targets, not by symbol and not at every return. A PROM's non-PIC
32-bit stores are no longer labelled `pic`, and a routine that follows an unconditional branch, or is reached only as a
duplicated delay-slot target, is cut or merged by control flow. Checked against `retools/tools/chips/scan.py`
(`gp_from_options`, the `movz`/`movn` handling and the branch-target cut). Remaining limit: a large code span with no
return (PROM data disassembled as code) stays one routine.

## HAL builds (Visual Workstation)

`visws-hal/` rebuilds the Ghidra exports and the scan results behind
[software/visws/hal-builds.md](../software/visws/hal-builds.md) from the holdings, by SHA-256, with
`retools/tools/re-run --ghidra-export`. See [visws-hal/README.md](visws-hal/README.md) for the commands.
