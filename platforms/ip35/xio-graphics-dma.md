# IP35: the address a graphics widget presents for host memory, and how it differs from the Bridge's mapped DMA

Question. On an IP35 machine (Origin 300/350, Onyx 350, Origin 3000 and the Fuel and Tezro boards that share the Bedrock), a graphics widget (InfiniteReality pipe, MGRAS/IMPACT, Odyssey/VPro) reaches host memory over Crosstalk without a PCI bridge. Which address does it put in its request to the Xbridge's crossbar section and the Bedrock, and what does the Bridge family do differently when it serves a PCI device?

Method. objdump of the IRIX 6.5.30 IP35 kernel objects (`usr/cpu/sysgen/IP35boot/kernel.o`, `pcibr.o`), compared with the IP27 objects already read in [the Bridge page](../../devices/bridge/README.md#how-irix-6523-picks-a-dma-translation); the public Linux SN1 headers for the node-number position; the KONA driver in the kona workspace for what a graphics widget does with the address. Nothing was run. Grades: **established** (routine read in full), **inferred**, **unknown**.

## Answer

**A graphics widget presents the host's physical address, unchanged. The Crosstalk request carries a 48-bit address with bit 47 clear and the CPU physical address of the page in the low bits; the Bedrock and the crossbar do no translation of it.** The destination widget is not part of the address: the widget's own control register names it (for the KONA pipe, `XG_XT_CTRL.DMA_DEST_ID`, the Bedrock's widget number). On IP35 the physical address has the Bedrock's node number (NASID) in bits 39:33 when the machine runs in M mode, so a page on node *n* is `(n << 33) + offset`.

The Bridge family differs in who builds that address. A PCI device presents a 32-bit PCI address in one of three views, and the Bridge (Xbridge, PIC) turns it into the Crosstalk request: a window of 16 KB pages through its own translation entries, a 2 GB direct window whose base node and widget sit in a register, or the 64-bit form that carries the target widget in bits 63:60. A graphics widget has none of these steps in the path; the equivalent of the translation entries is a table inside the widget (the KONA pipe's map RAM), which the driver fills with host physical page numbers.

## 1. Facts

| Fact | Grade | Where |
|---|---|---|
| `hub_dmatrans_addr` returns its third argument, the physical address, unchanged; `hub_dmatrans_list` is the same two instructions, and the `hub_dmamap_*` routines only track a use flag | established | IP35 `kernel.o`: `hub_dmatrans_addr` at 0x2277c, `hub_dmatrans_list` at 0x22784, `hub_dmamap_alloc` 0x225cc to `hub_dmalist_drain` 0x2279c. Same shape as the IP27 routines ([Hub page](../../devices/hub/README.md)). |
| `xtalk_dmatrans_addr` calls `hub_dmatrans_addr`; the Bridge code's "Crosstalk address" is therefore the physical address | established | [IP35 `xtalk.o` reading](../../devices/crosstalk/readings/IP35-xtalk.o.md) at 0x240; the Bridge page for the IP27 object |
| The Bridge's direct-map set-up asks the Crosstalk layer for the node's memory address as `nasid << 33` (a `dsll32` by 1 on the compact-node table's halfword), where the IP27 object uses `nasid << 32`. The window offset it programs is that address shifted right by 31 and the base is the address with bits 30:0 cleared | established | IP35 `pcibr.o`, `pcibr_directmap_init` at 0x1080 (0x10d4 `dsll32 a2,a2,0x1`, 0x10e4 `dsrl a1,v0,0x1f`); the IP27 form in the Bridge page |
| The node number position in a physical address is bits 39:33 in M mode (7 bits) and 39:32 in N mode (8 bits) | established (public header) | Linux `arch/mips/include/asm/sn/sn1/addrs.h` (`NASID_SHFT` 33 and 32); consistent with the 0x10d4 shift. Which mode an Origin 3000 runs in is not read here: the one shipped kernel path uses the 33 shift |
| `hub_dma_enabled` refuses DMA for a widget whose bit is clear in a per-node 64-bit word at offset 0x118 of the node's I/O register block, and prints a diagnostic; the bit is the widget number | established (the routine), inferred (the word is the inbound widget access mask, `II_IIWA` in the Hub page) | IP35 `kernel.o` 0x38f3c to 0x38ffc: the load at 0x38fac and the bit test at 0x38fb8 to 0x38fc0 |
| The KONA pipe's map RAM is the translation step: for each 16 KB piece of the host buffer the driver writes `0x20000000 | ((physical >> 14) << 2)` (32-bit arithmetic) into the entry; the frame field is 28 bits of 4 KB units, 40 bits of physical address. The IP35 `kona.a` object is the same code | established (the code), inferred (that the node bits ride inside the frame number and reach the wire) | kona workspace, `kona_mapram_map`; IP35 `kona_mapram_hip2.o` matches the IP27 one instruction for instruction |
| The pipe names the Bedrock as the request's target by a field in its own widget control register, filled from the interrupt target the driver obtained for the pipe; the driver sets nothing in the address | established (the write), inferred (the field's meaning) | kona workspace, `kona_reset_adaptor`; the IP35 build matches it except that the node id is shifted by 33 bits, not 32, in every node-block address it forms |
| A graphics widget sets its own byte-order control (`SYS_END` in `XG_XT_CTRL`, set by the driver), where the Bridge family selects swapping per device or per PCI address bit | established (the write), unknown (what the bit does) | kona workspace |

## 2. What differs from the Bridge's mapped DMA, step by step

| Step | Bridge, Xbridge, PIC (PCI device) | Graphics widget |
|---|---|---|
| What the device emits | a PCI address: 0x40000000 + (entry index << 14) for a mapped page, 0x80000000 + offset for the direct window, or the 64-bit form with the widget in bits 63:60 | an address chosen by the widget from its own table; the KONA pipe's driver gives it an I/O address `(page index << 14) + offset` and a map RAM entry per page |
| Where translation lives | the chip's translation entries (mapped), the direct-map register (window), none (64-bit) | the widget's table (KONA map RAM); nothing in the Bridge family is involved |
| How the target widget is chosen | direct-map register's widget field, or bits 63:60 of the address, or the entry | a control register in the widget |
| What reaches the Bedrock | a write or read request with a physical address | the same, with the physical address from the table |
| Byte order | per-device bit, or PCI address bit 29 (mapped) or 55 (64-bit) | the widget's own control bit |
| Who sets cache coherence | attribute bits in the address (prefetch, precise, barrier) or the device register | the widget: the KONA driver sends a "coherent" attribute with every DMA command; the Crosstalk request attributes the widget puts on the wire were not read |

So the xbridge or crossbow in front of the widget is a router by destination widget number, not a translator (inferred; the Bridge page records the same statement as inferred from the crossbow datasheet). Nothing a graphics widget does depends on the Bridge's translation entries, direct-map register or swap bits, and nothing in the Bridge's DMA code is reachable from a graphics widget's driver.

## 3. Scope and what stays unknown

- This answers the host-side contract for all three graphics families because the Crosstalk request is family-independent, and gives the widget-side address generation only for the KONA pipe (the kona workspace). The IMPACT (HQ4) and Odyssey (VPro) widget-side address forms were not read; they belong to those workspaces' own DMA questions.
- Which bits of a physical address the Bedrock's I/O interface decodes as the node for an inbound request with bit 47 clear is **unknown**: the public Linux header gives the physical-address layout, and the [Bedrock I/O page](../../devices/bedrock_ii/README.md#dma-routing) records the request decode as unverified until a second node can be tested. What would settle it: a published I/O interface specification, or a PROM that programs a widget's DMA to a remote node.
- Whether the Bedrock needs the widget enabled in its inbound widget access word before the first DMA, and whether the PROM or IRIX sets it, is **unknown** beyond the kernel's own check above; the PROM's writes to that register were not traced.
- The 40-bit limit of the KONA frame field is below the Bedrock's 48-bit request address. A page whose physical address is at or above 2^40 cannot be mapped by that driver; IP35 memory below that limit is all that the shipped driver can reach.
- Whether the crossbow section of the Xbridge ever translates or only forwards is inferred from the datasheet statement in the Bridge family page, not from a register.
