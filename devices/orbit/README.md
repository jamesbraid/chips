# Orbit (SN2 node controller for MIPS processors)

Also searched as: Orbit, SN2-MIPS, `OC_` registers.

Orbit is SGI's node controller for MIPS processors in the SN2 family, the sibling of the [SHub](../shub/README.md)
that joins Itanium 2 processors. SGI's register tables for SHub 2 and TIO describe a system-type bit as 0 for SHub
(SN2-IA) and 1 for Orbit (SN2-MIPS), and Orbit's own identification register carries the same bit (established). No
shipped machine that holds an Orbit is known.

**Mode: no-spec.** The sources are files of the `sscope` support tool on SGI's IST 3.24 disc: its generated register
table `orbit_01_mmrs.pm` (design revision 01, April 2003), its Orbit helper routines `orbit_subs.pm` and its JTAG
register list `orbit_01_jtdrs.pm`. The public Linux trees and a text search of the held documents name no Orbit.

## Register map

The 1014 registers are in [registers.toml](registers.toml) and the generated [registers.md](registers.md) (established).
Their offsets count from node register offset `0x8000_0000` (`NODE_BASE`); the offsets below do too. Widths are taken as
64 bits and access directions are unknown: the table states neither.

| Offsets | Registers | Block | Label |
|---|---|---|---|
| `0x0` up | 210 | memory and directory (MD) | established (the tool names an MD chiplet; the range holds the DIMM set-up and directory registers) |
| `0x1000_0000` up | 301 | local block (LB): identity, interrupts, vector requests, scratch, triggers | inferred from the names |
| `0x2000_0000` up | 175 | processor interface (PI) | inferred from the names |
| `0x5000_0000` up | 328 | crossbar and the two network interfaces (`XN`, `NI0`, `NI1`) | inferred from the names |

The tool also names an I/O interface (II) chiplet; the table lists none of its registers (established).

Against the other SN2 tables, matching registers by name without the chip prefix: 734 names are shared with SHub 2,
642 of them with the same field layout, all at different offsets; 333 are shared with [TIO](../tio/README.md), 319 at
the same offset and 276 with the same layout (established). A shared layout is not evidence of shared behaviour.

## Identity

`ORBIT_ID` (offset `0x1006_0e80`) holds the part number (bits 27:12), revision (31:28), manufacturer (11:1), a bit that reads
1 (bit 0), the node number (bits 45:32), the sharing mode, the nodes-per-bit count, the network port a vector
reference came in on (bit 56) and the system type (bit 58). Established as layout. The part number's value is unknown.

## Reaching it

`sscope` reads and writes these registers as memory-mapped registers, builds test packets with the diagnostic-message
registers at offsets `0x1006_3000` to `0x1006_3900`, and has a JTAG register list for the chip (established). The `VEC_`
registers start vector requests to other chips on the fabric, as on SHub (inferred from the table's account of
`VEC_PARMS`).

## Interrupts

Established as register names and layouts: the local block keeps pending, mask and status registers for interrupt
levels 2 to 6 of four processors (`P0` to `P3`), with sources from the chip's own blocks, two graphics pipes and the L1
controller. It can also send an interrupt in the form an Itanium processor accepts (`SHUB_INTERRUPT_CONFIG`). That
levels 2 to 6 are the MIPS processor's interrupt lines is inferred.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | Unknown: every reset value in the IST table is zero, as in the other five tables beside it, so the column is not read as data; would be settled by Orbit firmware, none of which is held |
| bring-up sequence | Unknown: no firmware for an Orbit machine is held; would be settled by such a PROM |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | Unknown: the block transfer engines would be in the II, whose registers the table lacks; would be settled by an II register table or an Orbit kernel |
| byte order | Unknown: nothing read states it; would be settled by an Orbit PROM or kernel |
| error behaviour | Unknown: the error registers are listed by name and field only; would be settled by Orbit error-handling code |
| timing and ordering | Unknown: nothing read states it; would be settled by an Orbit specification |
| revision differences | Unknown: only the revision 01 table is held; would be settled by a later table |
| software expectations | [Reaching it](#reaching-it) |
| pixel formats and arithmetic | Not applicable: a node controller handles no pixels |
| algorithms | Unknown: the directory format and error-correction codes are not stated by the table; would be settled by an Orbit specification |
| errata and driver workarounds | Unknown: none is published in what was read; would be settled by an SGI revision note |
| board wiring | Unknown: no Orbit board is known; would be settled by a board document |
