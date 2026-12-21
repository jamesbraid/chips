# O2 R10000 module: product evidence, reset inputs and the cache-block question

The O2's R10000SC processor module, assembly `030-1247-001`: what the public catalogues say about it, which reset inputs the R10000 manual defines and which this module's straps are not known, and why the secondary-cache block size matters to the stock PROM. Related: [CPU modules](cpu-modules.md), [R5000 module](r5000-module.md), [cache](cpu-cache.md), [PROM memory sizing](../../software/firmware/ip32/prom-memory.md).

## Sources

| Source | Relevant evidence |
| --- | --- |
| A private collector's [SGI O2 hardware collection](https://bukosek.si/hardware/collection/sgi-o2.html#cpu-options) | The processor table associates the `030-1247-00x` O2 R10000 module family with 195 MHz, separate 32 KiB instruction and data caches, and 1024 KiB secondary cache. An owner-maintained catalogue, not a measurement of the assembly. |
| [Community-compiled list of SGI PCA numbers](https://happy-yapph.github.io/sgi-pca-numbers/) (not an SGI publication) | Lists the exact `030-1247-001` O2 variant as a 195 MHz R10000 SC with `1 Mb`. That cache unit is ambiguous as written. The list gives no PCB revision letter or fitted CPU marking. |
| 4Dwm public part catalogue | Describes `030-1247-001` as an O2 195 MHz R10000SC processor module with 1 MB secondary cache. Corroborating catalogue metadata. |
| SGI, *Remanufactured O2 Visual Workstation Product Guide*, `1065` (1/99), PDF pp. 4 and 12 | Lists one R10000 with 1 MB L2 and a 64 MB to 1 GB product memory range. Gives no R10000 clock or module number. |
| SGI, *O2 Workstation Hardware Reference Guide*, `007-3275-003`, printed pp. 28-31 | Uses the same DIMM installation rules for R10000 and R5000 O2 workstations: slots 1 and 2 are mandatory, each populated pair has equal-capacity DIMMs, and pairs go in the lowest free sockets. |
| MIPS, *R10000 Microprocessor User's Manual*, version 2.0, 10 October 1996, printed pp. 46, 48, 51, 156-157, 164-165, 256 and 336 (PDF page is printed page + 30) | Defines primary cache geometry, external secondary cache options, the clock relation, reset mode inputs and CP0 Config fields. It describes the CPU, not the straps fitted to this O2 module. |

## The module

`030-1247-001` is catalogued as an O2 R10000SC module at 195 MHz with 1 MiB of external secondary cache (catalogue claims, not
observations of a fitted module). The R10000 has separate 32 KiB, two-way primary instruction and data caches. The `-001`
suffix identifies the listed assembly variant; it does not establish a PCB revision letter or a CPU silicon revision. The
195 MHz clock appears in both the PCA list and the 4Dwm catalogue. The 1 MiB capacity comes from 4Dwm and is consistent with the
owner's `030-1247-00x` family row. No photograph or inventory examined establishes that a particular O2 contains this module.

CRIME 1.5 specifies 32-word secondary blocks (128 bytes), while the R10000 manual permits either 64-byte or 128-byte secondary
blocks (printed p. 51). A 1 MiB secondary cache needs the reset `SCSize` field to be 1, and a 128-byte block needs `SCBlkSize`
to be 1 (printed pp. 164-165). That the module uses 128-byte blocks is inferred from CRIME's interface, not a measured strap.

Both guides permit two equal 32 MB DIMMs in slots 1 and 2 (64 MB), and the product guide lists 64 MB within the R10000 range;
neither records a workstation with this CPU assembly and that DIMM pair.

## Reset inputs

On a cold reset the R10000 loads mode bits from `SysAD[63:0]` while `SysGnt*` is asserted and copies bits 24:0 into CP0 Config.
The manual defines `SysClkDiv` at bits 12:9, `SCBlkSize` at bit 13, memory endianness at bit 15, `SCSize` at bits 18:16 and
`SCClkDiv` at bits 21:19, with `PClk = SysClk x (SysClkDiv + 1) / 2`. An O2 needs big-endian memory and a 1 MiB secondary
cache. The 195 MHz clock does not determine the external `SysClk` or its divisor. The module's `SysClkDiv`, `SCClkDiv`, clock
phase, remaining mode bits and fitted board reset wiring are unknown; no reset value is an observed `030-1247-001` value.
Cold reset uses the uncached vector `0xffffffffbfc00000` in 64-bit mode, Status `SR` and `TS` clear and `ERL` and `BEV` set;
other Status bits are undefined (printed pp. 156-157, 336).

What would settle the module's straps: a public photograph showing the `030-1247-001` label and revision letter with legible
CPU, secondary SRAM and clock-source markings, tied to an inventory or CP0 Config capture of the same specimen, or an SGI
service part sheet with its reset strap table.

## The SB bit and the stock PROM

Bit 13 (`SCBlkSize`, also called SB) selects 16 words (64 bytes) when clear and 32 words (128 bytes) when set; bits 18:16 value
1 mean a 1 MiB secondary cache (printed pp. 164-165). The reset Config0 words for the two block sizes at 1 MiB, with the
reset-mode bits below `0x01ffffff` otherwise equal, are:

| Block size | Reset Config0 | Low 25-bit mode word | SCSize | SB |
| --- | --- | --- | --- | --- |
| 128 bytes | `0x6c19a603` | `0x0019a603` | 1 (1 MiB) | 1 |
| 64 bytes | `0x6c198603` | `0x00198603` | 1 (1 MiB) | 0 |

The two words differ only at bit 13. Running a stock PROM on the model with the SB=0 word exercised one PROM control-flow
branch that the SB=1 word does not (observed on the model; which PROM routine tests the bit is not recorded here, and the
board's real reset word is unknown). Neither word is a measured O2 strap value, and an SB=0 configuration does not make the
secondary cache a functional 64-byte cache model.
