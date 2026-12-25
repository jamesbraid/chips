# Router (SN0 and SN1 network router)

Also called: the CrayLink router, NUMAlink router, Origin 2000 and Onyx2 router (`ROUTER-IR1`), Star Router, Null Router,
MetaRouter, the Origin 3000 R-brick router chip (part field `0x3017` in its status word; `0x3012` is the node chip), `RR_` registers.

Mode: **no-spec** (see [references/documents/specs.md](../../references/documents/specs.md): no specification is held). The router is the crossbar chip
between node controllers in the Origin 200/2000-class and Origin 3000-class machines. It has no memory window. Software
reaches its registers with a vector packet sent through the node controller's network interface, so the census is a
census of call arguments: the register numbers the kernel passes to its router accessors. Builds are named by board:
IP27 (`IP27/unix`, linked) and IP35 (`IP35/usr/cpu/sysgen/IP35boot/kernel.o`, relocatable object, cited by offset).

The register census below is read from those two kernels; the IP27 reset values, field layouts and routing tables come from the IRIX PROM's register description and are marked where they appear. The public Linux `include/asm-ia64/sn/router.h` (in the pinned `linux-2.4.37`
submodule, see [references/documents/INDEX.md](../../references/documents/INDEX.md); the same register macros are in the
Linux v2.5.0 `sn1/router.h`) was read afterwards, to report agreement and conflict, never to supply a fact; where a name
appears it is that header's name for the same offset.

Census: [census/](census/) (`census.tsv`, `census-sites.tsv`, `call-sites.tsv`, `values.tsv`, `census-symbolic.tsv`,
`unresolved.tsv`), config [`tools/configs/router.json`](../../tools/configs/router.json), scanner
[`retools/tools/chips/callargs.py`](../../retools/tools/chips/callargs.py), headers [`generated/c/router_origin2000.h`](../../generated/c/router_origin2000.h) and
[`generated/c/router_origin3000.h`](../../generated/c/router_origin3000.h). The older `router_ip27.h` in this directory predates the IP27 renaming: it carries the Linux header's names `PORT_COUNTER`, `NIC_ACCESS` and `GLOBAL_PORT_DEF` where the census, `generated/c/router_origin2000.h` and this page use `RR_HISTOGRAM`, `RR_NIC_ULAN` and `RR_GLOBAL_PARMS`; its offsets agree. `router_ip35.h` matches the census.

## What this census covers, and what it does not

- `retools/tools/chips/callargs.py` resolves the register number at each call to `router_reg_read`, `router_reg_write`,
  `hub_vector_read`, `hub_vector_write`, `vector_read_node` and `vector_write_node` by straight-line constant
  propagation. It found **67 call sites** in the two kernels. 47 resolve to a constant or to a constant added to a
  per-port base the code builds from a port number; 20 do not (the accessors themselves, which forward their
  argument, and the callers that spill the number to the stack).
- Per-port registers are recorded at the port-relative offset with the index flag set (a family; its extent is the port
  count, 6 in the IP27 loops, 8 in the IP35 loops).
- Six sites were read by hand where the pass loses its state at a branch target. They are listed in the config's
  `by_hand` entries and flagged in `census.tsv`.
- The census gives no reset value: no kernel code reads a register before writing it. The IP27 (Origin 2000) router's reset
  values rest on the IRIX register description for that chip (established) and are in
  [behaviour.md](behaviour.md#reset-state). The IP35 router has no held source for any reset value: unknown, settled by
  a router register document or a read of an idle router before firmware writes it.
- One IP35 routine reaches router registers by a different route and is not in this census: `router_acquire_port_info`
  calls `read_rr_reg`, which the member `read_reg.o` of the IP35 boot set defines, and which drives a scan-chain (JTAG)
  interface (`simp_jtag_open`, `scancmd_init`, `simp_process_scancmd`). That is a second access path to the same chip, read in
  [../scan/README.md](../scan/README.md).

## How a register is reached (established)

- `router_reg_read` (`IP27/unix` `0xc00000000001b344`, 48 bytes; `kernel.o` `0x266c`, 48 bytes) takes a router record and
  calls `hub_vector_read` with the halfword at +2 of the record (the node number), the doubleword at +24 (the vector
  path), the word at +32 (the vector length), its own second argument (the register number) and its third (a pointer
  for the result). `router_reg_write` (`IP27/unix` `0xc00000000001b374`; `kernel.o` `0x269c`) is the same call to
  `hub_vector_write`. Both builds are read in full and are identical in shape. The register number is therefore the
  second argument of `router_reg_*` and the fourth of the `hub_vector_*` and `vector_*_node` routines (the register a3).
- The Hub side (`NI_VECTOR`, `NI_VECTOR_DATA`, `NI_VECTOR_STATUS`) is described in [../hub/README.md](../hub/README.md).

## Port block addressing (established per build; the two builds differ)

- **IP35.** `router_port_init` (`kernel.o` `0x2d5c`, 180 bytes, read in full) forms the register number of port `p` as
  `((p+1) & 0xe) << 15 | ((p+1) & 1) << 11` and or-s the per-port offset into it (`ori` with 0x20, 0x28 and 0x88).
  `router_port_hist_reselect` (`0x2e10`) and `router_print_state_specific` (`0x3ae4`) and `save_router_err` (`0x1340c`)
  form it the same way. The router has eight ports, numbered 1 to 8 by every loop (`slti` against 9). No loop passes port 0 to the formula (the formula would give it `0x800`). Agreement: the public header's `RR_PORT_PARMS(_L)` macro has the same
  expression.
- **IP27.** `router_port_init` (`IP27/unix` `0xc00000000001ba70`, 196 bytes, read in full) forms the register number as
  `p << 16` (`sll` by 16) and or-s the offset in. The loops run to 6 (`slti` against 7). Conflict with the public header:
  the header describes the IP35-style layout only. The IP27 router is a different chip revision with a different port block
  stride; nothing in the header describes it (inferred: the stride and port count differ, and the global registers
  below differ).

## Global registers (IP35 build; names are the public header's)

| number | name | access | routines | what the code does | grade |
|---|---|---|---|---|---|
| `0x0` | `RR_STATUS_REV_ID` | r | `router_init`, `router_print_state_specific`, `save_router_err`, the routine with no symbol at `0x399c` | `router_init` (`kernel.o` `0x3380`, read in full) reads it into record +16, stores bits 55:52 (shift 52, mask 0xf) in the halfword at +4 of its third argument, compares bits 27:12 with 12311 (0x3017) and, when they differ, prints a level-4 diagnostic, frees the 704-byte record, clears the pointer at +24 of its third argument and carries on; a link-working bit per port is tested at bit 37 + 2(p-1) and sets bit p-1 of the byte at record +8. Header names: input port 55:52, chip id 27:12, link working bit `35 + 2L`. | established |
| `0x10` | `RR_PROT_CONF` | rw | `router_set_fences` | read, then for each port 1 to 8 the bit p-1 is cleared when the port is absent from the usable-port byte at record +8; written back and the value kept at record +536 (0x218). | established |
| `0x20` | `RR_GLOBAL_PARMS0` | rw | `router_init` | read into record +512; bit 0 is cleared when the global `craylnk_bypass_disable` is nonzero; then bits 19:16 are replaced by 0xc and bits 8:5 by 0xa (the constants `0xc0000`, `0x140` and the masks `0xf0000`, `0x1e0`); written back. Header fields at those positions: dead-lock timeout (19:16), tail value (8:5), bypass enable (0). | established for the edits, inferred for the field meaning |
| `0x28` | `RR_GLOBAL_PARMS1` | rw | `router_init` | read into record +520; bits 31:12 are replaced by 0x40000 (mask `0xffffffff00000fff`, constant `0x40000000`); written back. Header field: tail timeout wrap (31:12). | established for the edit, inferred for the meaning |
| `0x200` | `RR_JBUS0(0)` | w | `router_set_leds` | `router_set_leds` (`kernel.o` `0x26cc`, 64 bytes, read in full) writes the byte at record +7 here when it differs from the cached byte at +6, then stores the byte to +6. The role (LED output through the JBUS port) is inferred from the routine name. | established for the access, inferred for the role |
| `0x240` to `0x268` | `RR_JBUS1(0)` to `RR_JBUS1(5)` | rw at `0x240`, w at `0x248` to `0x260`, r at `0x268` | `rtr_uart_*` of `l1.o` | `l1.o` (`rtr_uart_putc` `0x634`, `rtr_uart_getc` `0x784`, `rtr_uart_init` `0x818`) reads and writes `0x240`, `0x248`, `0x250`, `0x258`, `0x260` and `0x268` as a UART register file, data first and line status last. Inferred: the second bank holds the brick controller's console UART. | established for the access, inferred for the role |

## Global registers (IP27 build)

Roles and names here are call-census readings; [the IRIX register description](#ip27-roles-from-the-vector-register-table) names more, and where a row and that section differ, that section governs.

| number | name | access | routines | what the code does | grade |
|---|---|---|---|---|---|
| `0x0` | `RR_STATUS_REV_ID` (LED write path) | rw | `router_init`, `router_print_state_specific`, the routine with no symbol at `0xc00000000001c63c` | read by the three routines. `router_set_leds` (`IP27/unix` `0xc00000000001b454`, 84 bytes, read in full) writes it with bits 21:16 taken from the low six bits of the byte at record +7 and bits 15:12 kept from the doubleword at record +16 (the last status read). | established |
| `0x18` | `RR_GLOBAL_PARMS` (the SN1 header calls the offset `RR_GLOBAL_PORT_DEF`) | rw | `router_init`, `router_acquire_info` | read by `router_init`, which tests bits 35:28 (age wrap) against 32, the age-wrap value the kernel wants (`0x20`), then writes it back with a literal-pool mask applied and the constant `0x57f` shifted left 37 or-ed in. That constant is `0xafe` at bit 36: the tail-timeout wrap in bits 47:36 (the field layout is in [the Origin 2000 router register map](../router_origin2000/register-map.md)). `router_acquire_info` writes it twice. | established for the access and the field decode (IRIX register description and kernel source name the same fields and the `0xafe` wrap); inferred that the literal-pool mask clears exactly bits 47:36 (the mask was not decoded) |
| `0x38` | `RR_NIC_ULAN` (the Linux header's `RR_DEBUG_ADDR` is another name for the offset) | rw | routine at `0xc00000000001b3a4` | writes a value built from two arguments (shifted by 10 and 2) and the result of `nic_get_phase_bits`, then reads it back until bit 1 (done) is set and returns bit 0 (received data): one bit slot on the one-wire bus to the board's identity chip, pulse width at bits 19:10 and sample point at bits 9:2. | established (IRIX register description) |
| `0x10` | `RR_PROT_CONF` | rw | `router_set_fences` | same use as IP35: read and written once. | established |

## Per-port registers (offset from the port base)

The IP27 column's roles are call-census readings; [the IRIX register description](#ip27-roles-from-the-vector-register-table) gives them (`+0x8` write-one-to-clear, `+0x10` a histogram); the rows below show what the census saw.

| offset | name | IP27 | IP35 | what the code does | grade |
|---|---|---|---|---|---|
| `+0x0` | `RR_PORT_PARMS` | rw | rw | `router_port_init` clears bits 19:18 (mask `0xc0000`) and sets bit 18 (IP27, constant `0x40000`) or bits 20 and 18 (IP35, constant `0x140000`). `router_port_hist_reselect` clears the same two bits and ors in its third argument shifted left 18. Header fields: 20 histogram enable, 19:18 histogram select (value 1 is link utilisation). | established for the edits, inferred for the field names |
| `+0x8` | `RR_STATUS_ERROR` | r | r | the census saw reads only; the register is write-one-to-clear (IP27 register description). Read per port by `router_print_state_specific`, the routine with no symbol at `0xc00000000001c63c` (IP27) or `kernel.o` `0x399c` (IP35, also without a symbol) and by `save_router_err` (IP35, through `vector_read_node`); the value is passed to a printing routine. | established for the access, inferred for the role |
| `+0x10` | `RR_HISTOGRAM` (IP27; the IP35 header has no register here) | rw | - | IP27 only: four 16-bit buckets, write-one-to-clear. Written with zero by `router_port_init` and `router_port_hist_reselect` (the histogram reset), read by `router_acquire_port_info` into record +8. | established (IRIX register description and kernel source) |
| `+0x18` | `RR_RESET_MASK` | rw | rw | `router_set_fences` reads each usable port's word, clears the bit of every port that is not usable and writes it back. | established |
| `+0x20`, `+0x28` | `RR_HISTOGRAM0`, `RR_HISTOGRAM1` | - | w | IP35 only: both written with zero by `router_port_init` and `router_port_hist_reselect`. | established |
| `+0x88` | `RR_ERROR_CLEAR` | r | r | read once per port by `router_port_init` (IP27 also by `router_acquire_port_info`), the result kept. | established for the access, inferred for the role |

## IP27 roles from the vector register table

The two IP27 tables above are call-argument censuses with roles inferred from the kernels' routine names. The IRIX register table that the PROM and the crash analyser compile in, read in [the Origin 2000 router register map](../router_origin2000/register-map.md), names more registers and gives some roles differently. Where they differ, use that page (established):

- Chip-wide `0x8` is `RR_PORT_RESET`, a write-side-effect register (bit 7 warm reset, bits 6:1 reset links 6 to 1, bit 0 the chip's administration block), written by the PROM's power-fail path and by link resets; it is not a status read. The per-port `+0x8` is `RR_STATUS_ERROR`, write one clears (the census saw reads only).
- Per-port `+0x10` is `RR_HISTOGRAM`, four 16-bit buckets, write one clears, not a port counter. The zero writes in the census are the histogram resets.
- Chip-wide `0x10` is `RR_PROTECTION_CONFIG` (`RR_PROT_CONF` in the source): partition identifier 20:13, force-local 12, meta identifier valid 11, meta identifier 10:6, reset-permitted bit per port 5:0. Chip-wide `0x18` is `RR_GLOBAL_PARMS` (the Linux SN1 header calls the offset `RR_GLOBAL_PORT_DEF`): timeouts, age wrap 35:28, tail-timeout wrap 47:36, bypass enable bit 0. `router_init` compares the age wrap with `0x20` and sets the tail-timeout wrap to `0xafe`. Chip-wide `0x20` is scratch register 0 (below). The field tables are in [the Origin 2000 router register map](../router_origin2000/register-map.md#chip-wide-registers-block-0). Established: IRIX register description and kernel source.
- Chip-wide `0x20` and `0x28` are two scratch registers: scratch 0 holds the cached one-wire number, the local identifier (bits 59:56) and a booted flag (bit 60); scratch 1 is a 16-bit lock taken by exchanging `0xffff` into it (success when the old low 16 bits read zero) and released by writing zero.
- `0x30` is `RR_DIAG_PARMS`; the PROM read-modify-writes bits 14:12 on the power-fail path and IRIX does so at boot and power-off. The census missed this because it loses state at branch targets.
- `0x38` is `RR_NIC_ULAN`, the one-wire master for the board's identity chip (the Linux header's `RR_DEBUG_ADDR` is a different name for the offset). Its divider fields are bits 33:27 and 26:20 (reset `0x31`), pulse 19:10 and sample 9:2.
- Reset values exist in that table for every register (established, see [Reset state](behaviour.md#reset-state)); the statement here that they are all unknown applies only to the IP35 build.

## Public-header comparison

Agreements: every IP35 offset above equals a header offset; the port block formula is the header's; the `PORT_PARMS`
histogram field positions agree with the edits made.

Conflicts and gaps:
- The header lists registers the kernels never touch by constant: `RR_PORT_RESET` `0x8`, `RR_DIAG_PARMS` `0x30`,
  `RR_LB_TO_L2` `0x40`, `RR_L2_TO_LB` `0x48`, `RR_JBUS_CONTROL` `0x50`, `RR_SCRATCH_REG0` to `4` at `0x100` to `0x120`,
  `RR_VECTOR_HW_BAR` at `0x8000`, `RR_CHANNEL_TEST`, the global and local routing tables. They may be reached through
  computed indexes (the routing tables) or only by the controller firmware; the census cannot tell.
- The header places `RR_DEBUG_ADDR` at `0x38`; the IP27 kernel uses `0x38` for a serial-number sequence (above).
- The IP27 router has six ports and a 16-bit port stride; the header has eight and the 11/15-bit formula.

## Routing tables and remote reset mask (public header only)

The census does not show these tables, and it cannot say whether the kernels reach them through computed indexes. Their positions come from the public header (`include/asm-ia64/sn/router.h` in the
pinned `linux-2.5.40` submodule, pin `7570df5`), graded established as header positions, as for the other SN1 units. The census above names registers from the
`linux-2.4.37` copy of the header, so this page cites two trees. Only the local-table and channel-test macros were compared between a Linux 2.4 copy and
Linux v2.5.0, and they match; the other macros were not compared. The machine-readable form is [`devices/router_sn1/registers.toml`](../router_sn1/registers.toml), generated into
[devices/router_sn1/registers.md](../router_sn1/registers.md).

- **Port block (E).** The header computes the base of link `L` (1 to 8) as `((L+1) & 0xe) << 15 | ((L+1) & 1) << 11`,
  the same expression the IP35 census inferred from the kernel.
- **Local routing table (established for the position, unknown for how the silicon uses a value).** At the port base plus `0x200`, 128 entries of 8 bytes,
  entry `x` at `+8x`. The header gives each entry eight fields in 4-bit slots; field `L` sits at bits `4(L-1)+2` down to `4(L-1)` (the header's 3-bit
  width), so field 1 is bits 2:0 and field 8 is bits 30:28. The header gives no meaning for a field value, and bits 31 to
  63 have no name. The SHub 1 PROM's [NUMAlink 3 register table](../router_nl3/README.md#status-port-errors-and-routing-tables)
  names three slots for part `0x3017` instead: local, plus-global and minus-global port, each 3 bits plus a
  virtual-channel bit, in bits 11:0 (established for that table, inferred for the Origin 3000 router). The IP35 PROM 6.210 does not write eight fields: each entry it writes is one value 0 to 15 in bits 3:0
  (`0xf` marks an unset one; [router table distribution](../../platforms/ip35/metarouter-route-and-roles.md#router-table-distribution-e)),
  which is the 3-bit port and virtual-channel bit of the first slot (inferred). The header's eight fields do not match the
  storage: SGI's router field diagnostic requires a local entry to read back bits 11:0 and a global entry bits 3:0, with zero
  above ([entry width](../router_sn1/README.md#table-entry-width-and-the-chip-id); established for the diagnostic,
  inferred for the silicon).
- **Global routing table (established for the PROM's use, unknown for the header).** At the port base plus `0x100`. The header names
  the base but gives neither an entry count nor an entry layout; the NUMAlink 3 table gives port select in bits 2:0 and
  a virtual-channel bit in bit 3. The IP35 PROM 6.210 writes 16 words at
  `P(L)+0x100+8i`, one per destination meta number (destination node number >> 7), each a single 0 to 15 value in its
  low bits, for each of the eight links ([platforms/ip35/metarouter-route-and-roles.md](../../platforms/ip35/metarouter-route-and-roles.md#router-table-distribution-e)).
  Size 16 and the 8-byte stride are therefore established. The IP35 kernel never reaches it (below).
- **Meta routing table (U).** 16 entries (E), with no offset in the header. It has the global table's entry count;
  inferred to be the same table (both are indexed by the destination's upper bits), not established.
- **Remote reset mask (established for the bit, unknown for the reset).** At the port base plus `0x18`. Bit `L-1` is the reset-allowed bit
  for link `L`. This is the register the IP35 kernel's `router_set_fences` writes, above.
- **Turn arithmetic (E as arithmetic).** `RR_TURN` and `RR_DISTANCE` count clockwise turns over the eight ports. They
  are software helpers. The header does not say that the table fields hold turn counts.

IP27 build, from the PROM: the IP27 router's local table (16 entries) is at register `0x70100` and its meta table (32 entries) at
`0x70000`, 8 bytes apart, written by the PROM's distribution routine with turn counts (field `p - 1` of a word is the clockwise turns
from input port `p`), together with registers `0x10`, `0x18` and `0x20`; see
[software/firmware/ip27/prom-routing-tables.md](../../software/firmware/ip27/prom-routing-tables.md) for addresses, values and grades.

Who reaches the IP35 tables (established by relocation scan). Every call that passes a router register number in the
IP35 boot objects was checked: `kernel.o` (the census), `klidbg.o` (the `rstat` debug command reads register 0 and `P(L)+0x0`, `+0x88`, `+0x20` and `+0x28`, and writes zero to
the last two), `l1.o` (the UART routines, the second JBUS bank at `0x240` to `0x268`) and `partition.o` (one read of the
status alias at `0x600000`). None reaches `P(L)+0x100` or `P(L)+0x200`: the kernel does not program or read
the IP35 routing tables. The PROM's distribution routine is the only held writer; its layout is in the two bullets above.
`read_rr_reg` (scan-chain path) is not a vector access and was not searched for table addresses.

The IP27 registers `0x10`, `0x18` and `0x20` are the protection configuration, the global parameters and scratch register 0
([IP27 roles](#ip27-roles-from-the-vector-register-table)).

Unknown: the router silicon's decode of a table value (a register specification, or a dump of a real router after
firmware has written the tables, would settle it; the header cannot), and the contents of the IP35 tables before firmware
writes them (a read of an idle router).

## Open

The router register map of the IP27 chip, the routing tables and the scan-chain path are listed in
[questions/README.md](../../questions/README.md).

## Behaviour checklist

Behaviour that is not a register is in [behaviour.md](behaviour.md).

| Section | Answer |
|---|---|
| register map | [Global registers (IP35 build)](#global-registers-ip35-build-names-are-the-public-headers) and [Per-port registers](#per-port-registers-offset-from-the-port-base) |
| reset values | [Reset state](behaviour.md#reset-state) |
| bring-up sequence | [Bring-up as the PROM performs it](behaviour.md#bring-up-as-the-prom-performs-it) |
| interrupts | Unknown: whether the router has an interrupt or error pin toward a Hub; no held software reads one and polling is all that is seen ([Link state](behaviour.md#link-state)); would be settled by an SGI router specification or a capture of a router port error with no poll in flight |
| DMA and descriptor formats | Not applicable: the router forwards packets and holds no descriptors or DMA engine |
| byte order | [Revision, byte order and wiring](behaviour.md#revision-byte-order-and-wiring) |
| error behaviour | [Errors and counters](behaviour.md#errors-and-counters) |
| timing and ordering | [Reset fences](behaviour.md#reset-fences) and [Link state](behaviour.md#link-state) |
| revision differences | [Port block addressing](#port-block-addressing-established-per-build-the-two-builds-differ) and [Revision, byte order and wiring](behaviour.md#revision-byte-order-and-wiring) |
| software expectations | [Bring-up as the PROM performs it](behaviour.md#bring-up-as-the-prom-performs-it) and [How a register is reached](#how-a-register-is-reached-established) |
| pixel formats and arithmetic | Not applicable: the router carries packets, never pixel data |
| algorithms | [Routing-table entries and lookup](behaviour.md#routing-table-entries-and-lookup) |
| errata and driver workarounds | [Parameters](behaviour.md#parameters) for the PROM's power-fail link-mode workaround and the kernel's own bypass handling |
| board wiring | [router_origin2000 boards](../router_origin2000/README.md#boards) and [Revision, byte order and wiring](behaviour.md#revision-byte-order-and-wiring) |

Checklist: complete

## Cold read

Last read at 5fc579d8fb4f on 2026-12-25: 2 gaps fixed, 7 hardware-only, 10 model approximations listed below.

- IP35 cold reset clears every register and table to zero; the page calls all IP35 reset values unknown.
- IP35 protection configuration and remote reset mask reset to zero, bits 63:8 of the mask are not stored.
- No interrupt is raised toward a Hub on any port error; the page leaves whether a Router has such a pin unknown.
- IP27 model refuses table directions 6 to 15; the page calls the chip's response unknown.
- IP27 model refuses every lookup when force-local and meta-identifier-valid are both clear; the page calls that case unknown.
- IP27 model holds an unwritten table entry as invalid: a read gives zero and a lookup that selects it is refused; the page calls reset contents undefined.
- IP35 model's ordinary profile keeps only bits 3:0 of each local table entry, where the page gives three 4-bit slots, bits 11:0 (inferred); its global entries keep the page's 3:0. The diagnostic profile keeps all 64 bits.
- IP27 model reports revision 1 in status bits 7:4; production Routers read 2.
- IP35 model clears every register, table and image when it goes offline (unpowered or held in reset); the page states nothing about this, and the QEMU manual page calls what such a chip keeps unknown.
- IP35 model does not route through the meta table ("meta routing is not modelled"), so the 16-entry meta table is stored and never used to route.
