# HEART level-4 vector 57: BASEIO or XWID_ERR_F

The monitor's vector table (devices/heart/README.md, interrupt vectors) names vector 57 BASEIO. Linux's public
header at db2ddb87143519e20a95aa36c60b36107b736a58 names it `HEART_L4_INT_XWID_ERR_F`, the error vector for widget
15 by the allocation formula `51 + ((widget + 7) & 7)` (the IRIX allocation routine, `do_heart_intr_alloc`).

- Reading A: vector 57 is the base I/O widget's interrupt, as the monitor names it.
- Reading B: vector 57 is the error vector for widget 15, as Linux names it. Both readings agree on the position.

Routes tried: the monitor table, the IRIX 6.5.7 `heart.h` macros read for the cause-to-vector mapping, the Linux
header. Next: the IRIX `heart.h` definition of the base I/O vector, if it has one, or the IP30 widget map showing which
widget is the base I/O on an Octane. Until one settles it, the vector keeps both names.
