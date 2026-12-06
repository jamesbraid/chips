# BCM5701: what does the Enable bit read between the start write and the buffer manager running, and does the B5 revision byte read 0x15 or 0x25?

Question. After software writes Enable and Attn_Enable (`0x6`) to the BCM5701's buffer manager mode register (`0x4400`), does Enable read clear for a while, as Broadcom's initialisation list implies, and how long? Why do Linux, OpenBSD and the IP35 PROM wait for it to read set while the IRIX driver waits for it to read clear? And which PCI revision byte does a B5 report?

Short answer. Unknown, with the documents agreeing on the shape and disagreeing on the numbers.

- Established (PG105 printed pp. 152 and 467): the initialisation list says Enable "will remain de-asserted until the buffer manager starts, at which point it will reflect an asserted state", polled for up to 10 ms; Enable written to 0 reads one until the manager has halted. No latency is given.
- Established (code): the IP35 PROM's BaseIO monitor waits for bit 1 set (51 tries); the IRIX 6.5.30 IP27, IP30 and IP35 `if_tg.o` objects wait for it clear (ten tries). See [notes-ip53.md](../devices/bcm5701/notes-ip53.md) and [prom-baseio-io9-init.md](../platforms/ip35/prom-baseio-io9-init.md).
- Inferred: a driver that proceeds on the first read of "clear" passes on a part still starting and fails on one whose Enable reads set at once. The IRIX loop would then work on real hardware only because of the start-up interval. No source states this.
- Observed, two captures (a Tezro PROM listing and an Origin 350 OpenBSD boot): the BCM5701 reports revision byte `0x15` with chip id `0x105` (B5). PG105 Table 2 pairs B5 with `0x25` and `0x15` with A3. Which is right for the IO9 part is unknown.

What would settle it: a read of `0x4400` at intervals after the start write on a real part (or Broadcom errata), and a configuration dump of an IO9 controller's revision byte and chip id.
Routes tried: PG105, Linux `tg3`, OpenBSD `bge`, IRIX `if_tg.o`, the PROM monitor, public captures.
