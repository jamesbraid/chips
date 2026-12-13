# What IRIX expects from the Hub error and I/O registers

Also searched as: PI_ERR_STATUS0, PI error status workaround, failsoftd poll, IIO_IFDR, IFDR workaround, II
deallocation registers, IPDR, ICDR, ICCR, ICMR, IIAP, IIBUSERR, ILLR, link-level error counters, "downrev prom",
PIO conveyor belt, fire-and-forget. These are the Hub registers (SN0, IP27 and the Origin 200) where a model that
returns zero is right and the few where it is not. Basis: the public IRIX 6.5.7 source (established); the register
layouts are in [devices/hub](../../../devices/hub/README.md), [hub_pi](../../../devices/hub_pi/README.md) and
[bedrock_ii](../../../devices/bedrock_ii/registers.md).

## Which Hub revision needs which workaround

IRIX reads the Hub revision from `NI_STATUS_REV_ID` (`0x600000`, field bits 7:4) and keeps a per-CPU set of
workaround bits (established):

| Revision field | Hub | Workarounds switched on |
|---|---|---|
| 1 | 1.0 | none (the kernel warns on an unknown revision and then runs with none) |
| 2 | 2.0 | I/O FIFO depth (`IFDR`), forced error status, migration, extreme error status |
| 3, 4 | 2.1, 2.2 | none |
| 5, 6 | 2.3, 2.4 | the "hub POQ" bit, which disables a workaround rather than enabling one |

A model that presents revision 2 therefore gets the first row's behaviour below. A model that presents revision 3 or
later gets none of it and every register in this page can read zero.

## The one PI error register that must not read zero on a revision 2.0 Hub

On a 2.0 Hub, a write error that arrives while `PI_ERR_STATUS0_A` or `_B` (`0x430`, `0x450`; read-and-clear aliases
at `0x438`, `0x458`) is clear is dropped, and dropping it breaks the PIO write conveyor belt. The PROM therefore
**forces one read error into each CPU's status register at boot**: it reads the deliberately failing register
`IIBUSERR` (offset `0x400208` in the I/O block, reached through the local Hub alias) with a fault handler
installed, so the Hub records a read error whose address field equals that register's physical address and whose
valid bit (63) is set. The IRIX kernel then checks (established):

- `is_prom_downrev`, once per enabled CPU, before any PIO write: it reads the CPU's `PI_ERR_STATUS0` and treats the
  PROM as too old unless the **valid bit is set and the address field (bits 61:25, a doubleword address) equals the
  `IIBUSERR` address shifted right by 3**. A PROM that forced the error at the older address (below) does not match. Any CPU failing the check sets
  `force_fire_and_forget`, which turns every conveyor-belt PIO request buffer into fire-and-forget (see the request
  buffer bullet in the [Hub page](../../../devices/hub/README.md)) and logs "Some CPUs have old firmware".
- the error dump and the error handlers **ignore** a status register whose address is that forced address (or the
  address of an older forcing scheme at 4 GB minus 256 bytes of node memory), so the forced error is not reported.
- from the clock tick on a CPU with the extreme-status workaround, `hub_error_status_war` reads `PI_ERR_STATUS0` and, if
  the valid bit is clear, repeats the forcing read of `IIBUSERR` itself.

So for a model of a **revision 2.0** Hub, power-on state with `PI_ERR_STATUS0_A`/`_B` zero is the "old PROM" state:
the kernel runs, but with the PIO conveyor belt off. With status0 holding valid and the `IIBUSERR` address it runs with
the belt on. On revision 2.1 or later the status registers are only error records and zero (no error) is right.
Every other register in the PI error block (`0x400` to `0x4b8`) is error recording only: IRIX never needs it nonzero
(established by the readers listed above; the block's other readers test the valid bit and take a zero as "no error").

## The failsoftd poll: `PI_ERR_STATUS0` and `IFDR`

The two registers a guest reads repeatedly after "Starting failsoftd" are these (established for the registers and
the bits tested; that failsoftd is the process active at that time is an observation, not source):

- `0x430` (`PI_ERR_STATUS0_A`): the error code paths test only **bit 63, valid**, and on a 2.0 Hub the address field
  above. Zero is "no error recorded".
- `0x400398` (`IIO_IFDR`, I/O FIFO depth): read by the clock-tick kick routine of the node's first CPU on a 2.0 Hub (the source's own comment says once a second).
  The 64-bit word is: bits 14:8 `maxrp` (maximum reply entries), bit 7 reserved, bits 6:0 `maxrq` (maximum request
  entries). The kernel compares **`maxrp` with `0x28`**: above 0x28 it writes `0x28` back, with a note "HUB IFDR value
  not correctly set. Please upgrade your prom" at boot; above `0x40` the fix routine returns "overflowed" and the
  kernel panics ("HUB II_IFDR overflowed. Fatal"). Before rewriting it, the fix waits (up to 100 reads) for the core
  queue-depth registers `CORE_REQQ_DEPTH` and `CORE_REPQ_DEPTH` to show the I/O request and reply queue empty, then
  rewrites `maxrp`. Reading zero for the whole word means `maxrp` 0, which passes; the poll is then a no-op.

## The I/O interface registers 0x388 to 0x3b0

| Register | Does IRIX read it | What it expects |
|---|---|---|
| `IPDR` `0x400388` (PIO table entry deallocation) | yes | Writes the widget number with bit 4 (pending) set to free a PIO read table entry, then reads and expects bit 4 **clear** |
| `ICDR` `0x400390` (CRB deallocation) | yes | Writes the CRB number with bit 4 set and **spins until bit 4 reads clear**; a register that echoes bit 4 hangs the error path |
| `IFDR` `0x400398` | yes | see above |
| `IIAP` `0x4003a0` | **no** | no IRIX path reads or writes it |
| `ICMR` `0x4003a8` (CRB management) | yes | read-modify-written once per node at boot to set the CRB credit counts (bits 7:4 and 3:0) and the precise-error bit (52); the merge-clean routine reads the 15-bit **active CRB mask at bits 50:36**, and a zero mask means nothing to clean |
| `ICCR` `0x4003b0` (CRB control) | yes (block transfer error path) | Writes pending (bit 16) plus a command (flush 0x800, others 0x400, 0x200, 0x100) and the CRB number and **spins until bit 16 clears** |

The contract common to `IPDR`, `ICDR` and `ICCR`: a read returns the pending bit **clear**, never the value written.
All reads are doublewords.

## The link error counter `IIO_ILLR`

`ILLR` (`0x400130`) holds two saturating 16-bit counters: bits 31:16 count check-bit errors and bits 15:0 count
sequence-number errors on the I/O link (established). The kernel's link monitor reads it and writes zero (read and
reset); a field at `0xffff` is counted as "pegged" instead of being added to the total. A register that stays zero
reads as a clean link.

## Left open

- Whether a real revision 2.0 Hub with a PROM that does not force the error runs correctly (the dropped-write
  scenario is the source's own description of the fault; no hardware measurement is held).
- What the other revisions' IFDR reset value is. Unknown; the kernel only requires `maxrp` at most `0x28`.
