# HEART: which cause bit a refused store sets

devices/heart/README.md says a refused store to an unclaimed address shows up as the widget error, CAUSE bit 16, and
that bit 41 (BAD_SYSWR_ERR) is not the answer. The kernel's write probe (`wbadaddr`) expects IP6 pending or bit 16.
Linux's header (db2ddb87143519e20a95aa36c60b36107b736a58) gives bit 41 a name but no trigger.

- Reading A: a refused store sets bit 16. The kernel probe expects it, so this is a software expectation, not a
  measurement.
- Reading B: unknown. No source states whether a processor store to an unclaimed address sets bit 41, sets bit 16,
  or raises an exception.

Routes tried: the kernel probe routines (`badaddr`, `wbadaddr`), the IRIX the HEART error code trigger comment for bit 41
(which covers non-word stores to PIU space, not unclaimed addresses). Next: the PROM error dump at
`0xffffffffbfc16680`, read in full, which the README already lists.
