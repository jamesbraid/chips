# IP27 boot flash: how the Hub presents the flash, command addresses, and whether anyone runs from the remote window

Origin 200, Origin 2000, Onyx2 node board (IP27, Hub). Names: boot flash, FPROM, Am29F080, LBOOT and RBOOT windows, remote flash
window, flash command write, unlock address `0x5555` and `0x2aaa`, 8x address stride, `MD_MEMORY_CONFIG` flash timing, Origin 200
(SN00) swizzle. The IP35 (Bedrock) equivalent is [IP35 boot flash](../ip35/boot-flash.md); the Hub register side is on the [Hub MD page](../../devices/hub_md/README.md#boot-flash-access).

Questions answered: how are the flash's command addresses formed through the Hub; does any public Linux or OpenBSD driver show it;
does any processor execute code through the remote-flash window during multi-node bring-up, and at what offset.

Sources: the IRIX 6.5.7 flash support module (the `fprom` routines in the PROM library and the kernel copy), the node-flash
update tool and the PROM's flash, memory-copy and promlog code; public Linux `arch/mips/include/asm/sn/addrs.h` and OpenBSD
`sys/arch/sgi/sgi/ip27.h` and `ip27_machdep.c` (commit `2df91d80c104`). No hardware was read.

## Command addresses (established)

The module's own description and code agree:

- The flash is an 8-bit AMD-style part (the library names the Am29F080 and compatibles, 1 MB). Reads may be word or doubleword
  loads and come back packed one to one: a read at window offset `n` returns flash byte `n`.
- A command or program write is a **doubleword store** into the window whose address is the base plus **8 times the flash byte
  address**; only the low byte of the doubleword is used. The write-mapping is therefore a stride of 8 in the window, on writes only.
- The unlock addresses are the ordinary 8-bit AMD pair, flash byte addresses `0x5555` and `0x2aaa`, so on the bus they are window
  offsets `0x2aaa8` and `0x15550`. Sequences the library issues: reset `0xf0` to address 0; autoselect `0xaa` to `0x5555`, `0x55`
  to `0x2aaa`, `0x90` to `0x5555`, then read flash bytes 0 and 1 for the manufacturer and device codes; program `0xaa`, `0x55`,
  `0xa0` then the data byte at its own address; erase `0xaa`, `0x55`, `0x80`, `0xaa`, `0x55` then `0x10` (chip, address `0x5555`)
  or `0x30` (sector, the sector's address). Completion is polled by reading the programmed byte back until it matches, with bit 5
  of the read as the timeout flag.
- No separate Hub flash command register exists in this path: the flash is reached only through strided chip cycles. The Hub's
  `MD_MEMORY_CONFIG` has a five-bit cycle time (bits 53:49, reset 0xf) and a five-bit write time (bits 48:44, reset 7); the flash
  tools change them before writing (the IO6 PROM's node-flash command sets cycle 8 and write 1; the remote flasher takes them from the PROM's configuration block). See [Hub MD registers](../../devices/hub_md/registers-extra.md).
- Origin 200 (SN00) boards sometimes need the address and data lines swapped: if the first probe finds no known part on an SN0
  board, the library retries with the flash address bits 4 to 15 (bit 4 swaps with bit 15, and so on) and the data byte bit-reversed, and keeps that mode if the
  codes then match. Which Origin 200 boards need it is not stated (**unknown**).

All of this is **established** from IRIX source. The shipped 6.156 PROM's own copy was not traced for this page; the IP35 PROM's
flasher shows the same 8x store ([IP35 boot flash](../ip35/boot-flash.md#what-the-proms-flasher-says-about-the-fitted-part)).

## Entry points at the start of the flash

Twelve branch stubs, eight bytes apart (a jump and its delay slot each), start the flash, counted in both shipped IP27 PROM
images (an earlier count of eight came from decoding only the first sixty-four bytes). The IRIX 6.5.7 SN0 address header names
the first ten as compatibility KSEG1 addresses (**established** for the names; **observed** for the count of twelve):

| Address | Role |
|---|---|
| `0x1fc0_0000` | reset entry |
| `0x1fc0_0008` | restart |
| `0x1fc0_0010` | slave-processor idle loop |
| `0x1fc0_0018` | enter the power-on diagnostic monitor |
| `0x1fc0_0020` | enter the monitor on the IOC3 serial port |
| `0x1fc0_0028` | flash the front-panel lights |
| `0x1fc0_0030` | re-enter the monitor |
| `0x1fc0_0038` | launch a secondary processor (OpenBSD calls it by address to start its second processor) |
| `0x1fc0_0040` | wait for a secondary processor |
| `0x1fc0_0048` | poll a secondary processor |
| `0x1fc0_0050` | no header names it; present in both shipped images; the PROM printf per [PROM node numbering](prom-node-numbering.md) |
| `0x1fc0_0058` | no header names it; a subroutine call that returns to its caller, not a jump (what it does is unknown) |

The slot table cannot be longer than twelve: the configuration block starts at `0x60` and, in the real image, the word after the last slot is that block's first field ([handoff structures](firmware-handoff-structures.md)). The flash timing is carried by
the Hub's memory and directory unit (five-bit cycle timing at bit 49 and five-bit write timing at bit 44 of
`MD_MEMORY_CONFIG`, each with a programmed reset default, and the flash-ready bit in the slot-status register), which
is why the flash is a memory-and-directory device; no register among the thirty-nine of that unit in the IRIX
register table (protection, memory configuration, refresh, fetch-and-op status, page-migration group, four error
registers with clear aliases, two initialisation registers, queue size, serial-bus control, six performance counters,
general-purpose registers, slot identity and status, two indicator registers) holds a flash base, limit or enable
(**established** as an absence in the IRIX headers and in the machine-readable register table; the table is what SGI's
own diagnostics enumerate from, so the two instruments fail differently). How an access at node offset `0x1fc0_0000`
selects flash rather than a memory bank is therefore a fixed hardware decode or an interaction with bank sizing
(**unknown**; would be settled by a Hub specification or a capture). SGI's own address header defines the mapped boot
PROM as the uncached-memory base combined with node offset `0x1fc0_0000` (`IP27PROM_BASE_MAPPED`) (**established**). Linux
carries only the ready bit, none of the timing fields, so use the IRIX register definitions.

## Public drivers

None shows a command path. Linux's IP27 port defines the window macros and no flash driver. OpenBSD defines the Hub's flash timing
fields in a structure and reads only the 80-byte configuration block at LBOOT + `0x60`, as plain reads. Neither forms an unlock
address. Established as an absence for those two trees.

## Does anything execute through the remote window?

No. Established from IRIX source:

- Each node's local master copies its **own** PROM from its **own** local boot window into its own memory at the PROM base
  (`0x1a00000`), jumps to the uncached copy, then to the cached one once the node number is known. Both processors of the node use
  the same RAM copy. The copy routine picks the window from the local node's own number, so it always reads LBOOT.
- The remote window (a node's HSpec base plus `0x30000000`, so a node's own alias of its flash for other nodes) is used for
  **data**: reading another node's configuration block at `+0x60` (`IP27CONFIG_ADDR_NODE`), reading and writing another node's
  promlog area, and the remote flasher, which probes, erases and programs a node's flash through it. The flasher writes with the
  strided command stores above; none of these is an instruction fetch.
- So during multi-node bring-up no processor fetches from the remote window, at any offset; each node runs from its own flash and
  then from its own RAM. A model may leave the remote window as an I/O-only (read and strided write) path.
