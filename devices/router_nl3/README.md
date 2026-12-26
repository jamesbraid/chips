# NUMAlink 3 router (part 0x3017): registers from the SHub 1 PROM's table

Also called: NL3 router, `NL3router` (the SHub 1 PROM's name), MetaRouter, the Origin 3000 R-brick router chip,
`RR_` registers.

The NUMAlink 3 router is the eight-port crossbar with part number `0x3017` in bits 27:12 of register 0. It has no memory
window: software reaches its registers with vector requests through a node chip. This page records the register table
the SHub 1 PROM carries for it: every register's number, name and field positions, in
[registers.toml](registers.toml) and the generated [registers.md](registers.md). Behaviour is on
[the Router behaviour page](../router/behaviour.md), what the IP35 kernel reaches on
[router_origin3000](../router_origin3000/README.md), and what the SHub 1 PROM does to one in
[the NL3 section](../../software/firmware/snprom/numalink-neighbours.md#numalink-3-router-part-0x3017-what-the-prom-accepts-and-does-to-one).
The NUMAlink 4 router is a different chip: [router_nl4](../router_nl4/README.md).

Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown.

## The table and how to read it again

The image is `shub1snprom.bin` of SNPROM 10.54 build 70399 (SAL 5.04), 6 MiB loaded at `0xffa00000`, sha256
`51ccf9ad830b85ee6c88d6d73d2512322a86454e63db51c57454679283a34617` ([SN2 PROM images](../../software/firmware/snprom/images.md)).

| Part | Image address | File offset |
|---|---|---|
| descriptor (record, field and string addresses, then the count, 126) | `0xffbeabe8` | `0x1eabe8` |
| field records, 162 of 8 bytes (name offset, high bit, low bit, flags) | `0xffbe8f80` | `0x1e8f80` |
| register records, 126 of 16 bytes (name offset, first field, field count, register number) | `0xffbe9490` | `0x1e9490` |
| name strings | `0xffbe9c90` | `0x1e9c90` |

`retools/tools/sn2/regtable.py IMAGE 0x1eabe8` prints it (sgi-retools 68cda85). The 126 records are 38 chip-wide
registers and 11 per-port registers for each of eight links; the eight copies have identical field lists. That the
table describes part `0x3017` is inferred from its `RR_` names and from register 0's chip-id field: the PROM names
part `0x3017` `NL3router` and its numbers match the public Origin 3000 router header.

## What the table gives and what it does not

It gives names, register numbers, field positions and a flags value per field (established). It gives no reset value,
no field encoding, no table length and no statement of what a read or write does. The flags legend is not held. The
values seen are 0 (status and identification bits), `0x2`, `0x6`, `0xb`, `0xc`, `0xe` and `0x11` (`FORCE1` only), so
the access column is inferred. Two uses in the PROM bear on `0xc`: it writes bit 38 to a port's `+0x8` and reads it
back, and an operator command writes zero to `+0x20` and `+0x28`. All three carry only `0xc` fields, so software
writes them; whether a write clears, sets or stores is unknown.

## Status, port errors and routing tables

- **Register 0** (`status_rev_id`): input port 55:52; for link `L` a working bit at `35 + 2L` and a reset-failed bit at
  `34 + 2L`; local sideband, stuck, bad-direction and tail errors at 35 to 32; chip revision 31:28; chip id 27:12;
  manufacturer id 11:1; bit 0 `FORCE1`. There is no position field. The router position bits are `JBUS_CONTROL` (`0x50`)
  bits 23:20.
- **Port status** (`+0x8`): `POWER_NOT_OK` 38, deadlock 37, warm reset 36, link reset 35, retry timeout 34, FIFO
  overflow 33, illegal port 32, then counts: deadlock timeout 31:28, receiver tail timeout 27:24, retry 23:16, CB error
  15:8, SN error 7:0. All flags `0xc`.
- **Error clear** (`+0x88`): the same positions. Bit 38 is named `POWER_OK` here and has flags `0xc`; the others have
  flags `0x2`. The public header calls it "read/clear errors"; the table does not say what a read clears.
- **Local routing table** (`+0x200`): an entry holds three 4-bit slots, each a 3-bit port select with a virtual-channel
  low bit above it: local port 2:0 and 3, plus-global port 6:4 and 7, minus-global port 10:8 and 11. No field is named
  above bit 11, and SGI's router diagnostic requires the higher bits to read zero
  ([entry width](../router_sn1/README.md#table-entry-width-and-the-chip-id)).
- **Global routing table** (`+0x100`): one slot, port select 2:0 and virtual-channel low bit 3.

The table lists entry 0 of each routing table. The lengths, 128 local and 16 global entries 8 bytes apart, come from
the public header and the PROM's table writer.

## A real router's identification code

A JTAG scan of the four R-bricks of a real Altix 3000 rack read the identification code `0x1301_7049` from each: part
`0x3017`, revision 1, manufacturer `0x24` (inferred for that rack; the contributor's unpublished reads, reported by the QEMU `sgi-origami` commit
47f99c982aab, the scan output is not held here). So an Altix 3000 R-brick probably carries this router (inferred). No register of one has
been read.

## Registers the PROM uses for something else

The table names these by their hardware role. The SHub 1 PROM's uses, from
[the NL3 section](../../software/firmware/snprom/numalink-neighbours.md#numalink-3-router-part-0x3017-what-the-prom-accepts-and-does-to-one):

- `0x100` (`SCRATCH_REG0`) is the advertisement word a node reads to learn whether the router is already claimed.
- `0x518` and `0x118` (`SCRATCH_REG3_SZ`, `SCRATCH_REG3`) are a lock: poll `0x518` until bit 0 reads 0, release by
  writing 0 to `0x118`. That the read of `0x518` sets the bit is inferred.
- `0x240` to `0x278` (`JBUS1_0` to `JBUS1_7`) are the controller UART. The PROM moves 8-byte words through `0x240` and
  `0x250`, while the table gives each register an 8-bit data field; which the silicon stores is unknown, and a vector
  read of a waiting receive word on a part would settle it.
- `0x50000` is read once by the UART set-up and is not in the table. What it holds is unknown; a read on a part would
  settle it.
- Register 0 is read through the request address `0x1_0000_0000`.

## Differences from the public SN1 header

The header is Linux v2.4's `include/asm-ia64/sn/router.h`, which [router_sn1](../router_sn1/README.md) records from a
later tree. Every chip-wide offset and the port block offsets agree, as do the fields of register 0, port reset,
protection configuration, global port definition, global parameters, debug address, the two L2 registers, JBUS control,
the barrier register, port parameters, port status, error clear and reset mask. The differences:

| Where | Header | Table |
|---|---|---|
| `0x10` name | `RR_PROT_CONF` | `RR_PROTECTION_CONFIG` |
| `0x0` bit 0 | not named | `FORCE1` |
| `0x20` bit 39 | not named | `RESERVED` |
| `0x30` bits 21:18 | not named | priority counter data 21:19 and force 18 |
| `0x8000` | one register per context, 8 bytes apart | one register, `0x8000` |
| `+0x30`, `+0x38` names | `RR_HISTOGRAM0_WC`, `_1_WC` | `RR_HISTOGRAM0_RC`, `_1_RC` |
| histogram bucket order | bucket 0 is the low half of the first register | `+0x20` holds buckets 3 and 2, `+0x28` buckets 1 and 0; `+0x38` also names 3 and 2 |
| `+0x10` channel test | no field macros | eight fields |
| local table | a 3-bit field macro with a 4-bit stride | three named slots of 3 bits plus a virtual-channel bit |
| global table | no field macros | port select and virtual-channel bit |

The header's `RTABLE_SHFT(_L)` does not say what `_L` counts. [router_sn1](../router_sn1/registers.md) takes it as
eight links; the table names three slots, so that reading does not hold for this part (inferred for the Origin 3000
router, which reports the same part number; revisions may differ).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md#registers) |
| reset values | Unknown: the table carries none; would be settled by a router register document or a read of an unconfigured router with the owner's approval |
| bring-up sequence | [the SHub 1 PROM's first contact and table writer](../../software/firmware/snprom/numalink-neighbours.md#numalink-3-router-part-0x3017-what-the-prom-accepts-and-does-to-one) |
| interrupts | Unknown: no held software reads a router interrupt; would be settled by an SGI router specification or a capture of a port error with no poll in flight |
| DMA and descriptor formats | Not applicable: the router forwards packets and holds no descriptors or DMA engine |
| byte order | [Revision, byte order and wiring](../router/behaviour.md#revision-byte-order-and-wiring) |
| error behaviour | [Status, port errors and routing tables](#status-port-errors-and-routing-tables) for the bit positions; [Errors and counters](../router/behaviour.md#errors-and-counters), read on the Origin 2000 router and inferred here |
| timing and ordering | [Reset fences](../router/behaviour.md#reset-fences), read on the Origin 2000 router and inferred here |
| revision differences | Unknown: one table is held and it names no revision; would be settled by a router revision guide |
| software expectations | [the NL3 section](../../software/firmware/snprom/numalink-neighbours.md#numalink-3-router-part-0x3017-what-the-prom-accepts-and-does-to-one) |
| pixel formats and arithmetic | Not applicable: the router carries packets, never pixel data |
| algorithms | [Routing-table entries and lookup](../router/behaviour.md#routing-table-entries-and-lookup), read on the Origin 2000 router and inferred here |
| errata and driver workarounds | Unknown: no workaround for this chip is identified in the PROM routines read; would be settled by a router revision guide |
| board wiring | [R-brick NUMAlink 3 ports](../../platforms/bricks/rbrick.md#numalink-3-ports) |

Checklist: complete

## Cold read

Last read at 5fc579d8fb4f on 2026-12-25: 1 gaps fixed, 8 hardware-only, 12 model approximations listed below.

- One device models this part for both the Origin 3000 and SN2 uses. A cold reset or a power cycle zeroes every modelled register; the page leaves every reset unknown.
- Register 0 is read-only and reports revision 1. The four local error bits are never set, and reset-failed bits are set only with the synthetic diagnostics on.
- Port reset (`0x8`) reads 0 and refuses writes, apart from a local reset in the diagnostic mode; diagnostic parameters (`0x30`) read 0 and refuse writes.
- Protection configuration (`0x10`), the global parameters (`0x20`, `0x28`), `0x50` and the scratch registers are plain storage with no field effects, except that `0x50` bits 21:20 return the role pins and reading `0x518` sets `0x118`.
- Global port definition (`0x18`) reads 0 and refuses writes on an Origin 3000 router, keeps 16 bits with the diagnostics and 64 in SN2 mode.
- Debug and L2 registers (`0x38` to `0x48`) exist only with the diagnostics, the JBus data registers `0x200` to `0x238` not at all, and `0x8000` is 32 words of inactive-barrier storage, not the one vector-BAR register the table names.
- `0x240` to `0x278` are a byte-wide 16550, against the 8-byte words the PROM moves; the SN2 mode also answers `0x50000` with 0.
- Channel test (`+0x10`) exists only with the diagnostics and the histogram read-clear aliases (`+0x30`, `+0x38`) not at all.
- Port status (`+0x8`) never sets an error bit: it reads 0 and drops a zero write (Origin 3000) or is 64-bit storage (SN2). Error clear (`+0x88`) reads 0 and refuses writes.
- The histograms (`+0x20`, `+0x28`) read 0 and accept only zero writes on an Origin 3000 router, and are refused in SN2 mode.
- The reset mask keeps 8 bits and port parameters 30; the other bits read 0.
- Route table entries keep 4 bits on a plain `-device` router, dropping the plus-global and minus-global slots the table names, and 64 bits in the diagnostic and SN2 modes. Routing uses only the local table's low 3 bits, and the global table is never consulted.
