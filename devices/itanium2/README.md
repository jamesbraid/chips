# Itanium 2 (McKinley, Madison): CPUID register 4 and the 16-byte atomic instructions

Also known as / searched as: Itanium 2, McKinley, Madison, Madison 9M, Montecito (not covered), IA-64 CPU of the Altix, SN2 processor, `cpuid[4]`.

This page records what the held Intel manuals say about the optional 16-byte atomic instructions and the CPUID bit that reports them. It was written to answer whether an Itanium 2 reports the capability absent and whether `ld16`, `st16` or `cmp8xchg16` need it. The processor-side register layouts used by SN2 firmware are on [the PAL pages](../../software/firmware/snprom/README.md). Nothing here was read from a processor.

Also searched as: CPUID[4], `ao` bit, `ld16`, `st16`, `cmp8xchg16`, 16-byte atomic operations, AR.CSD, SN2 and Altix processors.

## Sources and grades

- Intel, *Itanium Architecture Software Developer's Manual*, revision 2.3: volume 1 (245317) Figure 3-12 and Table 3-8; volume 2 (245318), Table 4-1; volume 3 (323207), the `ld`, `st`, `cmpxchg` and `tf` pages.
- Intel, *Itanium 2 Processor Reference Manual for Software Development and Optimization*, 251110-003, Table 12-3 (printed page 192).
- Searched for a per-model CPUID register 4 value and found none: the processor specification update 251141-063 (cited below for its erratum count and identification table) and the SDM specification updates 248699-008 and -013.
- Linux 5.3 (`arch/ia64/kernel/setup.c`) reads `cpuid[0]` to `cpuid[4]` into its per-processor record and prints register 4 as the "features" line of `/proc/cpuinfo`, naming bits 0, 1 and 2 `branchlong`, `spontaneous deferral` and `16-byte atomic ops`. Established for that source. Neither it nor 2.4.37 (linux-mips branch `linux-2.4.37-stable`, commit `55678e972acc`) issues `ld16`, `st16` or `cmp8xchg16` in its ia64 code (the only hits are the saved `ar.csd` slot and, in 5.3, a comment in `unaligned.c`), so neither kernel needs the bit set. Established for those two trees.

## CPUID register 4 and the 16-byte atomics

Grading on this page: what a manual prints (a bit layout, a table, a state list) is established as published text. What a processor does with it (fault, or execute) is inferred from the text, because no processor was observed.

- CPUID register 4 is a set of general capability bits: `lb` at bit 0 (`brl` implemented), `sd` at bit 1 (spontaneous deferral), `ao` at bit 2 ("processor implements 16-byte atomic operations"), `ru` at bit 3 (resource utilization counter, AR 45), and in the architectural layout `cz` at bit 32 (the `clz` instruction). Established (SDM volume 1, Figure 3-12, Table 3-8). Bit 33, next to `cz`, reports `mpy4` and `mpyshl4`: the `tf` instruction tests it by number (SDM volume 3, Table 2-57, p. 3:263). Established; the QEMU model gates the two instructions on it.
- The 16-byte forms of `ld` (`ld16`), `st` (`st16`) and `cmpxchg` (`cmp8xchg16`) raise an Illegal Operation fault on a processor model that does not implement them. The instruction pseudocode tests `instruction_implemented(LD16)`, `(ST16)` and `(CMP8XCHG16)`, and the text for each says CPUID register 4 indicates the presence of the feature. So all three are gated by the one `ao` bit: when the bit is clear the instructions fault, and when it is set an aligned access is atomic and an unaligned one raises Unaligned Data Reference. `ld16` and `st16` move 16 bytes; `cmp8xchg16` needs only 8-byte alignment, compares the 8 bytes at the address and, if equal, stores 16 bytes at the address with bit 3 cleared, atomically. Established (SDM volume 3).
- Independently of `ao`, a `ld16` to a page that is neither cacheable write-back nor a NaT page may raise Unsupported Data Reference on models that do not support it. Established.
- The Itanium 2 reference manual's own Table 12-3 lists only `lb`, `sd` and `ao` for the Itanium 2 CPUID register 4 and gives no per-model value: it says what each bit means, not whether a given model sets it. Established for the table; the value is not stated.

## What the Altix firmware reads

Scan of the snprom 10.54 images `shub1snprom.bin` (SAL 5.04, sha256 `51ccf9ad830b...`) and `shub2snprom.bin` (SAL 1.54, `3ea833181fda...`): every FIT component, gzip payloads and EFI drivers unpacked, and the 32 KiB block at `0xffff8000`, disassembled with binutils `ia64-linux-gnu-objdump`.

- In the code, each `mov r=cpuid[r]` uses index 2 or 3, except one SAL loop that reads registers 0 to 3 (SAL_B `0xffa05f70` on SHub 1, `0xff4063b0` on SHub 2, repeated in each SAL runtime). The few other decodes lie in data or compressed bytes that do not disassemble as code. So neither PAL nor SAL, EFI or its drivers reads `cpuid[4]`: inferred, because a static scan cannot see code built or unpacked at run time.
- The PAL_B images for Itanium 2 (7.79, 5.73, 2.25), PAL_A, SAL and EFI contain no `ld16`, `st16` or `cmp8xchg16` in code (the decodes in those regions are ASCII strings, data words, one in each of those PAL_B images, or compressed bytes). Inferred, on the same scan. The family `0x20` PAL_B images 9.68 and 1.14 do use all three (for example `0xff9cf5f0` to `0xff9cf6d0` in 9.68). Established. Those two are selected only for Montecito-class parts ([CPU lookup](../shub/shub2-cpu-lookup.md)).

So the `ao` value a Madison model reports does not change what this firmware executes (inferred).

## Translation register insert and purge (settled from the architecture text)

- Before inserting a TR entry software must ensure no overlapping translation exists in any TR, including the one being written; otherwise a Machine Check abort may be raised or the processor may behave in an undefined way. TR entries may also be removed by hardware or software errors, with notification by Machine Check abort. Established (SDM revision 2.3, volume 2, section 4.1.1.1).
- Table 4-1 of the same chapter (p. 2:52) gives the cases, "same kind" meaning instruction over instruction or data over data (its footnotes a and e). An insert that overlaps a TR of the same kind: the processor may perform the insert and may purge, and must raise a Machine Check, though not necessarily synchronously (footnote h). An instruction insert over a data TR, or the reverse: it must insert, must not purge the TR and must not raise a Machine Check. `ptc.l` and a local `ptc.g` that overlap a TR may purge it and must raise a Machine Check; a remote `ptc.g` and `ptc.e` must not purge a TR. `ptr` must purge an overlapping TR of its own kind and must not purge one of the other kind. Established as printed.
- So a guest that purges a slot with `ptr.d` and then inserts into it is legal. The same sequence faults (Machine Check abort, not a fault interruption) only when an overlapping translation, for example one pinned by firmware, is still present at the time of the insert. Whether a given model's `ptr.d`, `itr.d` or protection-key handling follows the table is a property of the model, not of the architecture.

## Architecture facts for the rest of the checklist

From held Intel documents; all **established** as published architecture or processor-reference statements, except where marked. Intel, *Itanium Architecture Software Developer's Manual* revision 2.3 (245317 volume 1, 245318 volume 2); *Itanium 2 Processor Reference Manual* 251110-003; *Itanium 2 Processor Specification Update* 251141-063.

- **State handed to firmware after reset (SDM volume 2 section 11.2.2, printed pp. 2:289 to 2:291).** General, floating-point, predicate and branch registers are undefined, apart from the SALE_ENTRY hand-off values in bank 1 `GR20` and in `GR32` to `GR38`; `RSC` is zero (enforced lazy mode); `CFM.sof` is 96 with the other fields zero; every `PSR` bit is zero except `bn` (set) and, when the floating-point unit failed self test, `df1` and `dfh`, with `ic` and `i` clear so external interrupts, NMI and PMI are off; `DCR` is zero; `IVA` points at a table PAL set up, and is 0 when the SALE_ENTRY function is RECOVERY CHECK; caches are enabled and invalidated; the translation registers and caches are invalidated and translation is off; the processor interrupt block pointer is `0xFEE0_0000`. Model-specific values (CPUID, PAL feature bits) are not in this list; see the unknown below.
- **Byte order (SDM volume 1 section 3.2.3, p. 1:36; volume 2 `PSR.be`).** Data loads and stores are little-endian when `PSR.be` is 0, which is the state after reset; instruction fetch is always little-endian. Firmware and Linux on SN2 run little-endian ([SHub page](../shub/README.md#posted-writes-dma-completion-error-reporting-and-byte-order-published-driver-guides)).
- **Interrupts (SDM volume 2 section 5.8, pp. 2:114 and 2:127).** The processor queues and masks interrupts and sends and receives inter-processor interrupt messages through an 8-byte store to the 2 MiB processor interrupt block, by default at `0xFEE0_0000`, relocatable by a PAL call and aligned on a 2 MiB boundary (SDM volume 2 section 5.8.4, printed p. 2:127); external interrupt controllers are platform-defined. SN2 sends its interprocessor interrupts through the SHub `ipi_int` register instead ([SHub interrupts](../shub/README.md#interrupts-and-ipis)).
- **Memory ordering.** Loads and stores need not complete in program order; release (`st.rel`) and acquire (`ld.acq`) semantics and memory fences order them (SDM volume 1 section 4.4.7, p. 1:73; SGI's driver guide 007-4763-001, printed pp. 11 to 14, restates the rules for Altix).
- **Model identification (Itanium 2 reference manual Tables 12-1 and 12-2, p. 192).** CPUID register 3 carries family `0x1f` for Itanium 2 with model 0, 1 or 2 for up to 3, 6 or 9 MB of L3; revision is not tabulated there. The specification update 251141-063 tabulates it per part (identification table, PDF p. 38, bits 39:0): B3 `0x001f000704` (up to 3 MB, 900 and 1000 MHz), Madison B1 `0x001f010504`, A1 `0x001f020104`, A2 `0x001f020204`. 1.6 GHz 3 MB parts exist at B1 (SL7FQ), A1 (SL7EC) and A2 (SL8CW). Which one a given Altix carries is not stated.
- **Errata.** Intel's specification update 251141-063 holds processor and PAL errata numbered up to 237 (it gives no CPUID register 4 value; see Sources) with a per-stepping status table (Summary Table of Changes, from p. 9). This repository does not restate them; the SN2 workarounds the kernel and firmware actually apply are on the [SHub](../shub/README.md#what-differs-on-shub-2-from-the-kernels-branches) and [TIOCE](../tioce/README.md#register-access-workaround-established-provider-revision-a-only) pages.

## Unknown, and what would settle it

- **Whether a Madison (or McKinley) reports `ao` set or clear.** The held manuals define the bit (bit 2, 16-byte atomic operations: Itanium 2 Processor Reference Manual 251110-003, Table 12-3, printed p. 192; SDM rev 2.3 vol. 1 Table 3-8, p. 1:35) but give no per-model value, and no published `/proc/cpuinfo` "features" line from a McKinley or Madison was found (one with only `branchlong` would mean `ao` clear). The shipped Altix firmware does not help: the scan found no read of the register (see [what the Altix firmware reads](#what-the-altix-firmware-reads)). Settled by such a `/proc/cpuinfo` capture, by a `mov r, cpuid[4]` on a Madison, or by a processor reference manual that tabulates the register per model.
- **What an emulator should report for `ao` until then.** The QEMU Madison model (family `0x1f`, model 1, revision 5 in CPUID register 3) reports only `lb`, so `ld16`, `st16` and `cmp8xchg16` fault there; its manual page rates that inferred, from a 2006 linux-ia64 mailing-list thread that presents the 16-byte atomics as new with Montecito (not re-read here: the Library mail index was unreachable on 2026-12-17). It is a choice between two unknowns: the hardware value is unknown, and the architecture text above only ties the fault to the bit. The same model sets `ao` on its family `0x20` (Montecito-class) part. Neither value is evidence for the other. A comment in `tests/qtest/ia64-cpu-test.c` (sgi-origami d21ddde88792, line 4151) says Itanium 2 `cpuid[4]` has only `lb`, `sd` and `ao` set, which does not match the Madison model and is no evidence for a per-model value.
- **Whether a model that clears `ao` must therefore fault on `ld16`, `st16` and `cmp8xchg16`.** Yes by the architecture text above; whether the shipped Madison silicon raises the fault or executes the instruction regardless is **unknown** for the same reason.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [CPUID register 4 and the 16-byte atomics](#cpuid-register-4-and-the-16-byte-atomics); the architectural register files are in SDM volume 1 chapter 3 (245317) |
| reset values | [State handed to firmware after reset](#architecture-facts-for-the-rest-of-the-checklist) (architectural); the model-specific CPUID 4 value is Unknown, see [unknown, and what would settle it](#unknown-and-what-would-settle-it) |
| bring-up sequence | [Processor reset and PAL_A](../../platforms/sn2/boot-path.md#1-processor-reset-and-pal_a) and [state handed to firmware after reset](#architecture-facts-for-the-rest-of-the-checklist) |
| interrupts | [Architecture facts: interrupts](#architecture-facts-for-the-rest-of-the-checklist) |
| DMA and descriptor formats | Not applicable: the processor has no DMA engine and defines no descriptor format. The word DMA does not occur in the held Itanium 2 processor reference manual (251110-003) or hardware developer's manual (251109-001), searched 2026-12-13; DMA descriptors belong to the node controller and I/O bridges, see [SHub](../shub/README.md#behaviour-checklist). |
| byte order | [Architecture facts: byte order](#architecture-facts-for-the-rest-of-the-checklist) |
| error behaviour | [Translation register insert and purge](#translation-register-insert-and-purge-settled-from-the-architecture-text) (machine check abort on an overlapping insert) |
| timing and ordering | [Architecture facts: memory ordering](#architecture-facts-for-the-rest-of-the-checklist) |
| revision differences | [Architecture facts: model identification](#architecture-facts-for-the-rest-of-the-checklist) and [unknown, and what would settle it](#unknown-and-what-would-settle-it) |
| software expectations | [CPUID register 4 and the 16-byte atomics](#cpuid-register-4-and-the-16-byte-atomics) (`ao` gates `ld16`, `st16` and `cmp8xchg16`), [what the Altix firmware reads](#what-the-altix-firmware-reads) and [the PAL and SAL pages](../../software/firmware/snprom/README.md) |
| pixel formats and arithmetic | Not applicable: a general-purpose processor; its floating-point and multimedia arithmetic is architecture-defined in SDM volume 3 and not device-specific |
| algorithms | Not applicable: no device-specific hash, filter or checksum; instruction semantics are the architecture's (SDM volume 3) |
| errata and driver workarounds | [Errata](#architecture-facts-for-the-rest-of-the-checklist) (Intel specification update 251141-063) |
| board wiring | [Which chips sit on the node board](../../platforms/sn2/altix-3000.md#chips); the processor has no GPIO assignment of its own |

Checklist: complete

## Cold read

Last read at d24b4d56c5cb on 2026-12-24: 8 gaps fixed, 2 hardware-only, 3 model approximations listed below.

- The Madison model reports `cpuid[4]` as `lb` only, so `ao` is clear and `ld16`, `st16` and `cmp8xchg16` fault. The hardware value is unknown.
- The Madison model leaves `sd` clear. The per-model value is unknown.
- The Madison model reports the B1 value (family 0x1f, model 1, revision 5) on every Altix machine. Which stepping each machine shipped with is unknown.
