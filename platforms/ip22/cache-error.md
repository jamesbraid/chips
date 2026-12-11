# IP22 and IP24 cache errors: CacheErr by processor, and what the stock PROM does with it

The Indigo2 (IP22) and Indy (IP24) take an R4000 or R4400, an R4600 or R4700, or an R5000. Each processor reports a primary or secondary
cache error through CP0 register 27, CacheErr, and the layouts differ. Labels as in [AGENTS.md](../../AGENTS.md); the second rating is the
manual-page one. The stock PROM's own handling is in [the PROM page](prom-software.md#cache-error-vector-exception-report-and-prom-writes-ip22-53-rev-e).

## Where the exception goes

With Status.BEV set the cache-error exception vector of the R4000 and R4400 is `0xbfc00200 + 0x100 = 0xbfc00300`; with BEV clear it is
`0xa0000000 + 0x100` (MIPS R4000/R4400 User's Manual, doc. 007-2489-001, printed p. 120, Figure 5-15; the Library PDF page is 150). The IP22 PROM's
slot at `0xbfc00300` is a jump into its exception report; nothing in the image jumps to the slot, so only the processor reaches it. The slots at
`0xbfc00100` and `0xbfc00180` go to the PROM's catch-all handler and are not that vector. The R4000 manual's register is read-only and "loaded when a Cache Error
exception is asserted" (printed p. 116). *Established* for the R4000 family.

## R4000 and R4400 (established, MIPS R4000/R4400 User's Manual, printed pp. 116 and 117, Figure 5-12 and Table 5-10)

| Bits | Field | Meaning |
|---|---|---|
| 31 | ER | type of reference: 0 instruction, 1 data |
| 30 | EC | cache level: 0 primary, 1 secondary |
| 29 | ED | data field error (1 = error) |
| 28 | ET | tag field error (1 = error) |
| 27 | ES | 0 internal reference, 1 external (the error occurred while the cache served an external request) |
| 26 | EE | the error occurred on the SysAD bus |
| 25 | EB | a data error occurred in addition to the instruction error; the data cache must be flushed after fixing the instruction error |
| 24 | EI | secondary data ECC error while refilling the primary cache on a store miss |
| 23 | EW | **R4400 only**: set when a multiprocessor cache error arrives while CacheErr still holds an earlier one; from the load of the register until an `ERET`; once set only a reset clears it |
| 22 | 0 | reserved |
| 21:3 | SIdx | physical address bits 21:3 of the reference that hit the error (locates the doubleword in the secondary cache) |
| 2:0 | PIdx | virtual address bits 14:12 of the doubleword in error (with SIdx, a virtual index for the primary caches) |

The ECC register (CP0 register 26) is 8 bits wide on the R4000 family. Rating: software expectation for a driver that decodes these fields.

## R5000 family (established for the NEC VR5000; inferred for an SGI R5000)

NEC VR5000/VR5000A User's Manual U11761EJ6V0UM, printed pp. 152 and 153, section 7.2.10, Figure 7-11 and Table 7-9: bits 31 ER, 30 EC (1 is
reserved: the part has no secondary-cache error), 29 ED, 28 ET, 27 zero, 26 EE, 25 EB, 24 EI, 23:22 zero, 21:3 SIDX (physical address
21:3), bit 2 zero, 1:0 PIDX (virtual address 13:12). So the VR5000 drops ES and EW and narrows PIdx. That an SGI-branded R5000 or an IP22 R5000
module follows the NEC part is **inferred** from the shared lineage; no SGI document says so. The VR5000 page [devices/r5000](../../devices/r5000/README.md)
holds the part's other CP0 registers.

## R4600 and R4700 (unknown)

No R4600 or R4700 manual is held. See [questions/ip22-r4600-cacheerr.md](../../questions/ip22-r4600-cacheerr.md). Linux's `cache_parity_error`
(`arch/mips/kernel/traps.c`, `db2ddb871435`) prints bits 31 and 30 as the reference type and cache level, then, for every processor that is not a
MIPS Technologies release-2 or later core (an R4600 falls here), bits 29, 28, 26, 25, 24, 23 and 22 by position and the low 22 bits as one
index. It does not decode ES (bit 27) for those processors and names bits 23 and 22 "E1" and "E0", so it is a position cross-check on the R4000
layout, not evidence of the R4600's own fields.
