# R4600 and R4700 CacheErr register layout

The IP22 and IP24 boards take an R4600 or R4700 as well as an R4000, R4400 and R5000, and each family's CacheErr register (CP0 register 27)
has its own layout. The R4000 and R4400 layout (MIPS R4000/R4400 User's Manual, printed pp. 116 to 117) and the NEC VR5000 layout (user's
manual sec. 7.2.10) are recorded in the [cache-error page](../platforms/ip22/cache-error.md) and the
[IP22 PROM page](../software/firmware/ip22/prom-software.md). The R4600 and R4700 layout is not.

Tried (2026-12-10): the Library by processor name and by "CacheErr" (only the VR5000, RM7000 and R4000 manuals answer; the R4600 and R4700
manuals are not held, and the one "R4600 Product Overview" did not open then; it opens now and does not describe the register beyond its Table 8 line "only bits meaningful on R4000PC implemented"); the stock IP22 PROM (it prints CacheErr as one
hex number and decodes no field, so it carries no layout); the IRIX 6.5.22 IP22 kernel objects (not searched for a decode); Linux
`arch/mips/kernel/traps.c` (`cache_parity_error`, one decode for all processors, no R4600-specific text); NetBSD and OpenBSD (no decode).

Routes closed (2026-12-10): the IRIX 6.5.22 IP22 kernel's cache-error stub, `ecc_handler`, `ecc_find_pidx` and the `cache_err_desc` field table were read in full
([platforms/ip22/cache-error.md](../platforms/ip22/cache-error.md#r4600-and-r4700-unknown-irix-applies-the-r4000-layout-to-every-processor)). They use one layout,
the R4000/R4400 one, for every processor, and carry no R4600 or R4700 decode. Unknown: the R4600 and R4700 register itself. Remaining route: a published IDT R4600 or R4700 user's manual.
No hardware read is planned.
