# TIOCE

Also known as / searched as: TIOCE, TIO CE, TIO PCI Express bridge, CE bridge, `tioce.h`, `tioce_provider.c`, part 0xce00, "CE Host Bridge" 0x10a9:0x4001, "CE Virtual PPB" 0x10a9:0x4002, Altix PCIe.

Mode: **no-spec**. The TIOCE is a dual-port **PCI Express bridge** of the TIO generation: widget part number `0xce00`, source id 1, revision A = 1.
No specification is held. What the register header calls the CE ("CE Programmer's Reference Overview" is its source document) and the provider code
show the following. All facts are SGI's Linux Altix platform code (linux-5.3 pin 4d856f72c10e), so they are **established** as software definitions, never as
measurements. Registers: [registers.md](registers.md) (324 register entries, 314 of them with field layouts, and 32 named constants).

## What the code says it is

- **A PCIe root: two ports, each with a virtual PCI-to-PCI bridge (established).** The header defines a "CE Host Bridge" (vendor `0x10a9`, device `0x4001`) and a "CE Virtual
  PPB" (`0x10a9`, `0x4002`) and an array of two for every per-port resource (`TIOCE_NUM_PORTS`). The provider finds which port a device is on by reading
  the secondary bus number of the port-2 logical bridge at device 2 and comparing bus numbers. Each port has its own "LSI" link block (link
  layer, PHY receive and transmit, LTSSM, gearbox), its own downstream and upstream credit logic ("DTL" and "UTL"), and four INTx pins (A to D).
- **Blocks (established, register names).** `adm` administration (credits, interrupt status, mask, destination and force, error summary, timeouts, debug
  select), `lsi` link blocks at two bases, `crm` and `cxm` coretalk request and transmit modules, `dtl` and `utl`, `ure` the upstream request engine (credit,
  page map, direct maps, address translation entries, response and buffer flush registers), `dre` the downstream request engine, and several large
  diagnostic buffer windows (maintenance views of the upstream and downstream data and header buffers, 0x24000 and up).
- **It sits on a TIO widget (established).** The FPGA-port driver reads widget 3's identification word and treats part `0xce00` as a TIOCE to be left alone
  ([TIOCX](../tiocx/README.md)). The provider shares the PCI bridge error interrupt, vector `0x33`, with the PIC and TIOCP.

## DMA modes (established, provider)

Five flavours; the first two need no translation entry. Bus addresses are PCI Express addresses.

| mode | bus address window | mechanism |
|---|---|---|
| D64 | bit 63 set | bits 53:0 the coretalk address, bit 62 barrier, bit 61 message-signalled interrupt |
| D32 | `0x80000000` to `0xffffffff` | per-port direct map register holds the upper bits of the coretalk address with the low 30 bits cleared; low 30 bits from the bus address; bus bit 30 is the barrier bit, so the 2 GiB window shows one 1 GiB coretalk range per port twice, without and with barrier (established, provider `tioce_dma_d32` and `tioce_dma_barrier`; Library copy, linux-mips c9bace5); a second user needs the same upper part |
| M32 | `0x0` to `0x7fffffff` | 32/40-bit translation entries 64 up (the first 64 are reserved for super pages), 256 KiB pages; interrupt-capable |
| M40 | `0x4000000000` to `0x7fffffffff` | 4096 entries of 64 MiB; not interrupt-capable |
| M40S | `0x8000000000` to `0xffffffffff` | 32 entries per port of 16 GiB (super pages); not interrupt-capable |

The M32 pool is smaller than its window by the register layout, not by a provider choice: the header declares the shared 32/40-bit translation table (`ure_ate3240`) as 2048 entries, the provider reserves the first 64 for super pages, and 256 KiB is the largest page size the page-map field offers, so the entries translate at most 1984 pages (entries 64 to 2047), bus addresses `0x1000000` to `0x1fffffff`. The rest of the 2 GiB M32 window (8192 pages of 256 KiB would cover it) has no entry; apart from the barrier form of an entry's address (bit 30 set, used for consistent mappings) the provider never hands out those addresses, and what the bridge does with a DMA to any other of them is **unknown** (a CE specification or a DMA to such an address on a real TIOCE would settle it). Established from the provider's shared allocator (Library copy of `tioce_provider.c`, linux-mips c9bace5, not the pinned 4d856f72c10e): M32 starts at entry 64, and an entry maps `TIOCE_M32_MIN` plus its index times the 256 KiB page size.

Entry format (both entry tables): bit 63 valid, bit 62 message-signalled interrupt, address in the high bits, page-aligned. The page size of the 32/40-bit pool is a field of the
upstream page map register; the provider sets 256 KiB, the largest it uses. The provider gives M40S bus address `0x8000000000` plus the global entry number times 16 GiB, and port 2 owns entries 32 to 63. Entry 32 therefore maps to `0x100_0000_0000`, past the window's top (`0xff_ffff_ffff`) (established, arithmetic over the provider's constants). For maps without the barrier attribute, the provider tries the M40 and M40S modes for a device whose DMA mask is at least 40 bits (a full 64-bit mask takes D64 first) and does not compare a newly allocated address with the mask (`tioce_do_dma_map`), so for a device with exactly 40 bits a port-2 super page needs a 41st bit that the device cannot drive (inferred: it would emit a low address instead). The SHub 2 PROM offers no second reading: its TIOCE attach writes zeroes to both entry tables (`shub2snprom.bin` 10.54, around `0xff5896e0` and `0xff589750`), and no super-page mapping by the PROM was found. Either the hardware accepts bus addresses above the window, or port 2's entries map differently, or the allocation is wrong for port 2. Unknown: which of these holds; a CE register specification, or a PCIe device with a DMA mask over 40 bits behind port 2 doing a super-page DMA, would settle it ([question](../../questions/altix-io-sn2-cross-check.md#tioce-m40s-window)).

## Register access workaround (established, provider; revision A only)

Erratum PV944642: on revision A, the kernel brackets every access to a register below `0x45000` with dummy reads. Before the access it reads one register chosen by the offset
(offset `0x0` or `0x80`: register `0xc0`; `0x148` or `0x200`: `0x28`; anything else: `0x158`). After it, when the offset is `0x100` it reads `0x38`, and for every offset
below the limit it reads `0xb050`. The header says "reads instead of writes" is acceptable per the hardware group. Software that follows the workaround must find those registers readable.

## Interrupts (established)

Fifteen destination registers `adm_int_dest` indexed by source bit. Sources: bit 0 CE error, 1 and 2 link IP errors, 3 PCIe error, 4 and 5 hot-plug per port, 6 to 9 port 1
INTA to INTD, 10 to 13 port 2 INTA to INTD, 14 to 17 message slots, 22 and 23 power-management events. To retarget a line interrupt the provider sets the mask bit, writes
the destination (vector in bits 63:56, destination coretalk address below), clears the mask bit, then forces the interrupt through `adm_force_int` (bits 0 to 7 are INTA to INTD of each port, 8 forces
always). Revision A hardware cannot do that (erratum PV945826): the provider reads the interrupt status and, if the source is set, writes the interrupt data (`1 << 8` plus the kernel vector)
straight to the destination address with an ordinary store.

## Field layouts (established unless noted)

Bit layouts the header defines are fields of their registers, each graded. Registers with fields: interrupt status and mask (one bit per source, listed above), error summary and mask (62 sources, bits 0 to 61), force interrupt, upstream engine control (write-merge enables and timer, parity and malform disables), page map (enables and a 3-bit page-size code, 0 = 4 KiB through 4 = 256 KiB), the two pipe select and mask registers (three 19-bit selectors at bits 0, 20 and 40, each a traffic class, bus, device and function match; the bit ranges are the header's, only the field roles are inferred), the two PCIe control registers (names follow the slot-capability abbreviations of the public PCIe specification, **inferred**), downstream engine configuration and request status, and the first gearbox configuration register. The status alias, error alias, second pipe registers' sub-selectors and the barrier-flush selectors (4-bit spacing only) are **inferred**. Interrupt destination: the vector at bit 56 and up is inferred. The address part is at most bits 55:0, and in every word the provider builds it holds a coretalk address of at most 54 bits (the NASID field ends at bit 53), so bits 55:54 are zero there (inferred; the hardware's width is unknown). A set error-mask bit most likely **masks** its source (inferred; `registers.md` grades the polarity unknown, so this is a reading only): the SHub 2 firmware's guarded configuration access sets bit 14 (`pcie_compl_timeout`) of the error mask (`0x110`) before a probing access and clears it afterwards unless it was already set, which only makes sense if a set bit suppresses the report (decompiler reading of `tioce_pio_safe` in snprom 10.54, function `0xff5b0420`; the interrupt mask uses the same set-to-block convention). The header gives bit layouts for no other register. The expansion of the `elal` and `elal1` names of the PCIe control registers (probably link exit latencies) is a guess from the names, and the unit of the 11-bit timer in `ure_control` bits 22:12 is unknown.

The remaining header defines are constants: identifiers, the address windows and the enhanced-configuration bus, device and function masks (bits 27:20, 19:15 and 14:12). The header gives the PIO memory window length (`CE_PIO_MEM_SPACE_LEN`) only as the symbol `TIO_HWIN_SIZE`, which the Linux pin does not define. The SHub 2 PROM's own bound is below. The length concerns processor accesses to the bridge, not DMA. The pin defines one revision value, `TIOCE_REV_A` = 1, the only one the provider tests; whether any other revision exists is unknown, and the PROM's revision reads or a CE specification would show it. Header helper macros (the `_SET(n)` and `PIPE_BUS` style selectors and page-size values written in terms of other macros) are not carried as constants.

## PIO windows as the SHub 2 PROM translates them (established as firmware arithmetic)

The PROM's TIOCE address translation (`tioce_space_to_xtalk` in its own log strings, `0xff5af950`, `shub2snprom.bin` 10.54; reached from `tioce_piotrans_addr`, `0xff5b0290`) turns a PCI address into a crosstalk address on the bridge's widget, then hands it to the hub's translation:

| space | crosstalk address | bound the PROM enforces |
|---|---|---|
| memory, including memory BARs | `0x2_0000_0000` + PCI address | PCI address plus length below `2^(38-V) - 0x2_0000_0000` |
| I/O, including I/O BARs | `0x800_0000` + PCI address (the header's I/O alias) | PCI address plus length below 128 MiB |

`V` is the SHub 2 address-mode value read from `0x2_2011_0000` ([SHub 2 address map](../shub/shub2.md#1-address-map)), so the memory window is 248 GiB at `V` = 0 and 8 GiB at `V` = 4. The PROM does not use the header's 4 GiB I/O window at `0x1_0000_0000` here. That the bridge decodes the whole range the PROM allows is inferred; the `V` of a real system is unknown (a boot log with its node numbering, or a read of that register, would settle it).

## Attach order and error interrupt (established, provider)

What the Linux provider (linux-5.3 `tioce_provider.c`) does when it takes over a bus the firmware has already described: it copies the firmware's bus record and maps the register block; reads the secondary bus number of the port-2 virtual bridge (device 2) to tell the ports apart; sets the upstream page-map page size to 256 KiB; zeroes all 4096 M40 and 2048 M32/M40 translation entries; reads each virtual bridge's memory and prefetchable base and limit registers and reserves the M32 entries those ranges cover (they are PIO space, not DMA); then sets all ones in the interrupt-status and error-summary alias registers, ORs zero into the downstream completion error address register (a read and write back) and requests the shared bridge-error vector `0x33` as a level interrupt. The handler makes one firmware call with the persistent segment and bus number and panics on a nonzero result, so which error registers the firmware decodes is not shown by the kernel; for a TIO node it is the SHub 2 firmware's ICE and XN decode on the [TIO page](../tio/README.md#what-the-shub-2-firmware-decodes-for-sn_sal_hub_error_interrupt-established), and what the firmware does for a bridge error (vector `0x33`) on a TIOCE is not read. This is what the kernel expects of the chip, not a measured reset sequence.

## Not covered

The header lists a PCI compatible configuration window from `0x04000000` and an enhanced window from `0x10000000` (constants `PIO_*`), the link-training states and many debug registers; it names them and states nothing about their behaviour. What Linux does: the provider reads the port-2 bridge's secondary bus number with the firmware's configuration call, not through these windows, and the rest of the configuration traffic also goes through that call. What the SHub 2 firmware does: its guarded access for a TIOCE (`tioce_pio_safe`, `0xff5b0420`) takes sizes 1, 2 and 4 only (anything else prints "Invalid size or alignment" and fails), masks `pcie_compl_timeout` (bit 14 of `0x110`) around the access, restoring it only if it was clear before. A read goes through a probe routine (`0xff544cd0`); a zero probe result fills the caller's value with all ones and returns 1, a nonzero one returns 0. A write is a plain store and returns 0 (established; listing of `tioce_pio_safe` in `shub2snprom.bin` 10.54, SAL 1.54; the probe routine itself is not read). A read of an empty device or a port whose link is down is therefore expected to return all ones, either from the bridge or from the firmware's fault handling (inferred). Unknown: what the hardware returns for an empty device, in each link-training state, and whether a completion timeout needs the mask; a PCIe device or an empty slot on a real TIOCE, or the CE Programmer's Reference, would settle it. Reset values are **unknown**, and so are access directions except for `adm_int_status` (read), `adm_int_mask`, `ure_dir_map` and `dre_comp_err_addr` (read and written), which the provider's own reads and writes show. Which Altix model carries a TIOCE: [question](../../questions/altix-io-sn2-cross-check.md#pic-versus-tio-by-product).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) and [field layouts](#field-layouts-established-unless-noted) |
| reset values | Unknown: the header and provider state none; would be settled by the vendor's CE Programmer's Reference Overview named in the header (not held, Library search 2026-12-13) or a read of an unwritten register on real hardware (needs the owner's approval) |
| bring-up sequence | [Attach order and error interrupt](#attach-order-and-error-interrupt-established-provider) |
| interrupts | [Interrupts](#interrupts-established) and the forced-interrupt workaround in the same section |
| DMA and descriptor formats | [DMA modes](#dma-modes-established-provider) (D64, D32, M32, M40, M40S and the entry format) |
| byte order | Unknown: neither the register header nor the provider names a byte-swap control for this bridge (grep of tioce.h and tioce_provider.c, linux-5.3); would be settled by the CE Programmer's Reference (not held) or a PCIe device driver run on a real TIOCE |
| error behaviour | [Attach order and error interrupt](#attach-order-and-error-interrupt-established-provider) and the 62 error-summary bits in [field layouts](#field-layouts-established-unless-noted) |
| timing and ordering | [Register access workaround](#register-access-workaround-established-provider-revision-a-only) and [posted writes and DMA completion](../shub/README.md#posted-writes-dma-completion-error-reporting-and-byte-order-published-driver-guides) |
| revision differences | [Register access workaround, revision A only](#register-access-workaround-established-provider-revision-a-only) and the revision A interrupt force in [interrupts](#interrupts-established) |
| software expectations | [Attach order and error interrupt](#attach-order-and-error-interrupt-established-provider) and [DMA modes](#dma-modes-established-provider) |
| pixel formats and arithmetic | Not applicable: a PCI Express bridge moves bytes and has no pixel interpretation |
| algorithms | [DMA mode selection and entry pools](#dma-modes-established-provider) |
| errata and driver workarounds | [Register access workaround PV944642](#register-access-workaround-established-provider-revision-a-only) and [forced interrupt PV945826](#interrupts-established) |
| board wiring | [Interrupts](#interrupts-established) (INTA to INTD per port) and [which Altix carries a TIOCE](../../questions/altix-io-sn2-cross-check.md#pic-versus-tio-by-product); slot wiring is Unknown: no held source maps slots to ports; would be settled by a board schematic or a PCIe-bearing Altix klconfig capture |

Checklist: complete

## Cold read

Last read at 2968f71f4f19 on 2026-12-24: 2 gaps fixed, 5 hardware-only, 0 model approximations listed below.

No QEMU model of the TIOCE exists at sgi-origami d21ddde88792, so no model approximations are listed.

## SGI's IST register table

SGI's IST 3.24 disc carries a register table for the TIO, design revision 01, pinned by path in the root as
`ist-3.24/sscope-1.62.0-1/stand/sysco/lib/sscope/tio_01_mmrs.pm`. It gives names, addresses, fields and a reset column, but no
access direction and no width (widths are the widest aligned access that holds the fields). It is SGI's own design data, so what it
adds is rated established; where the shipped part's Linux header differs, the header is kept and the register's notes say so.
Its reset column is zero in all 13087 fields, including the part numbers of the identification registers that are
hard-wired to a nonzero value, so no reset value was taken from it.

All 434 TIOCE registers of the table are here (offsets are the node offset less `0x3000_0000`), including the configuration
headers of the host bridge and the two virtual PCI-to-PCI bridges at `0x400_0000`. The table gives no widths: those of the
configuration registers follow the PCI header layout (inferred). One address differs by name (`adm_pcie_debug_sel`), and two
diagnostic buffer ports start 16 and 32 bytes lower in the table. The compare's remaining field rows are bits the header defines
and the table lacks, most on the alias registers, and the finer split of the two pipe selectors.
