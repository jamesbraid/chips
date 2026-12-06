# Which timekeeper is on the IO9, and how much of the IOC4's 32 KiB byte-bus span is backed by SRAM?

Question. The IP35 PROM keeps its environment in a 32 KiB span at IOC4 byte-bus select 0 (offset `0x80000`), with the clock in the top eight bytes. Which package is fitted on an Origin 350, Onyx 350 or Tezro IO9, what is its native capacity, and do the span's other addresses reach independent SRAM or alias a smaller part?

Short answer. Unknown. The software aperture matches a 32 KiB part (DS1744, M48T35) exactly; a 2 KiB DS1742 would fit only if the board aliases address lines; a 512 KiB DS1747 does not fit. OpenBSD prints `DS1742W` without probing. An owner report mentions a replacement "Dallas" part and a SNAPHAT in the IO9, which suits the M48T35 family but names no marking. A public photograph shows an IO9 `030-1771-005 Rev A` (labelled -006 in another caption) with no legible timekeeper marking.

Detail and sources: [origin350-io9-nvram-clock.md](../platforms/ip53/origin350-io9-nvram-clock.md), [prom-environment.md](../platforms/ip35/prom-environment.md).

What would settle it: a legible close photograph of the package on a labelled IO9, a revision-matched schematic or parts list, or continuity evidence for the address lines from select 0.
Routes tried: SGI Origin 350 guide pp. 113, 119-120; OpenBSD and Linux drivers; DS1742, DS1744, DS1747 and M48T35 datasheets; public photographs and owner posts. A physical measurement needs the owner's agreement and a proposal.
