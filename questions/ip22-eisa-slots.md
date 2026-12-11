# Indigo2 EISA slots: open questions

Pages: [Indigo2 EISA slots](../platforms/ip22/eisa-slots.md), [bell](../platforms/ip22/beeper.md).

1. **What the EISA interface unit's registers do.** *[route: missing source: an EISA interface chip specification; hardware residue for a read of the status word]* The kernel writes `0xffff`, `1` and `0x40f3c07f` to
   the pre-empt, quiet and mode words at `0x0009ffc8`, `0x0009ffcc` and `0x0009ffc0` and reads the interrupt acknowledge at `0x00090004`; nothing held names the fields or says what `0x0009ffc4` returns. Unknown.
2. **Whether the second 64 KB EISA window repeats the first.** *[route: the MC specification's decode section, or a read-only test]* The MC lists "EISA I/O Space Alias" at `0x00090000`; the kernel uses it only for the interface unit.
3. **How many EISA connectors an Indigo2 has, and which share a connector with GIO slots.** *[route: a backplane drawing]* The kernel probes slots 1 to 4; Linux says four.
4. **What an empty EISA slot returns at `0xzC80`.** *[route: hardware residue, read-only]* The kernel treats `0xffffffff` as empty and spins while the first byte's high nibble is `0x7`; Linux treats a first byte with bit 7 set as empty. Which an Indigo2 shows is not in any held capture.
5. **Which PROM event selects which startup tune on an Indy, and what rings an Indy's bell under IRIX.** *[route: software now for the first: trace the callers of `0xbfc030b4` in the IP24 image; the IRIX X server and audio library for the second]* See [the bell page](../platforms/ip22/beeper.md).
6. **EISA byte lanes for 16- and 32-bit and memory accesses.** *[route: an EISA interface chip specification; hardware residue]* Byte accesses are natural-address in every held program; the MC and GIO64 specifications state no lane rule, and only OpenBSD suggests unswapped multi-byte values ([platforms/ip22/eisa-slots.md](../platforms/ip22/eisa-slots.md#byte-lanes-from-the-cpu)). Unknown beyond that.
