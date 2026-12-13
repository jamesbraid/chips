# Itanium 2 (McKinley, Madison): CPUID register 4 and the 16-byte atomic instructions

This page records what the held Intel manuals say about the optional 16-byte atomic instructions and the CPUID bit that reports them. It was written to answer whether an Itanium 2 reports the capability absent and whether `ld16`, `st16` or `cmp8xchg16` need it. The processor-side register layouts used by SN2 firmware are on [the PAL pages](../../software/firmware/snprom/README.md). Nothing here was read from a processor.

Also searched as: Itanium 2, McKinley, Madison, CPUID[4], `ao` bit, `ld16`, `st16`, `cmp8xchg16`, 16-byte atomic operations, AR.CSD, SN2 and Altix processors.

## Sources and grades

- Intel, *Itanium Architecture Software Developer's Manual*, revision 2.3: volume 1 (245317) Figure 3-12 and Table 3-8; volume 3 (323207), the `ld`, `st` and `cmpxchg` pages.
- Intel, *Itanium 2 Processor Reference Manual for Software Development and Optimization*, 251110-003, Table 12-3 (printed page 192).
- Searched without a hit: the processor specification updates 251141-063 and the SDM specification updates 248699-008 and -013.

## What is established

- CPUID register 4 is a set of general capability bits: `lb` at bit 0 (`brl` implemented), `sd` at bit 1 (spontaneous deferral), `ao` at bit 2 ("processor implements 16-byte atomic operations"), `ru` at bit 3 (resource utilization counter, AR 45), and in the architectural layout `cz` at bit 32 (the `clz` instruction). Established (SDM volume 1, Figure 3-12, Table 3-8).
- The 16-byte forms of `ld` (`ld16`), `st` (`st16`) and `cmpxchg` (`cmp8xchg16`) raise an Illegal Operation fault on a processor model that does not implement them. The instruction pseudocode tests `instruction_implemented(LD16)`, `(ST16)` and `(CMP8XCHG16)`, and the text for each says CPUID register 4 indicates the presence of the feature. So all three are gated by the one `ao` bit: when the bit is clear the instructions fault, and when it is set an aligned access is performed as one atomic 16-byte operation and an unaligned one raises Unaligned Data Reference. Established (SDM volume 3).
- Independently of `ao`, a `ld16` to a page that is neither cacheable write-back nor a NaT page may raise Unsupported Data Reference on models that do not support it. Established.
- The Itanium 2 reference manual's own Table 12-3 lists only `lb`, `sd` and `ao` for the Itanium 2 CPUID register 4 and gives no per-model value: it says what each bit means, not whether a given model sets it. Established for the table; the value is not stated.

## Translation register insert and purge (settled from the architecture text)

- Before inserting a TR entry software must ensure no overlapping translation exists in any TR, including the one being written; otherwise a Machine Check abort may be raised or the processor may behave in an undefined way. TR entries may also be removed by hardware or software errors, with notification by Machine Check abort. Established (SDM revision 2.3, volume 2, section 4.1.1.2).
- Table 4-1 of the same chapter gives the cases. Inserting a TR that overlaps an existing TR of the same kind (instruction over instruction, data over data): the insert may purge the old entry and a Machine Check must be raised. Inserting an instruction entry over a data TR (or the reverse): the insert must purge, the old TR is not purged, and no Machine Check is raised. `ptc.l` and `ptc.g` that overlap a TR may purge it and must raise a Machine Check; `ptr` is the instruction that purges TRs. The table is established; that the notation `[ID]` means the same kind and `[DI]` the opposite kind is inferred, and the footnotes that qualify the cells were not all read.
- So a guest that purges a slot with `ptr.d` and then inserts into it is legal. The same sequence faults (Machine Check abort, not a fault interruption) only when an overlapping translation, for example one pinned by firmware, is still present at the time of the insert. Whether a given model's `ptr.d`, `itr.d` or protection-key handling follows the table is a property of the model, not of the architecture.

## Unknown, and what would settle it

- **Whether a Madison (or McKinley) reports `ao` set or clear.** No held manual states the value. Settled by a `mov r, cpuid[4]` on a Madison (the SN2 PAL or an operating system boot log that prints the register would also settle it), or by a processor reference manual that tabulates the register per model.
- **Whether a model that clears `ao` must therefore fault on `ld16`, `st16` and `cmp8xchg16`.** Yes by the architecture text above; whether the shipped Madison silicon raises the fault or executes the instruction regardless is **unknown** for the same reason.
