# SAL `SYSTEM_POWER_DOWN` (`0x0200003b`): what each SN2 PROM does

Linux's `ia64_sn_power_down` makes SAL call `0x0200003b` with no arguments and then loops on `cpu_relax` without looking at the
result (`arch/ia64/include/asm/sn/sn_sal.h`; established). Whether the machine powers off is up to the PROM. PROMs up to SAL 4.20
ask the L1 to power off whatever the brick is. From SAL 4.43 the PROM does it only on a lone node whose L1 reports brick type
`l`, and otherwise returns. The L1's side is in the sysco repository, `software/firmware/l1/sn2-power-down.md`.

Read in Ghidra (`--sn2-prom`), with every compare and branch of each handler checked in `ia64-linux-gnu-objdump`. Nothing was run,
and no capture of an Altix shutting down is held. Grades as in [AGENTS.md](../../../AGENTS.md).

## By PROM version

Addresses are in the SAL_B flash image. "Gate" is the test on node count and brick type described below.

| SAL | Image sha256 | Handler | Gate | `0x100a` sent | Text command routine | Grade |
|---|---|---|---|---|---|---|
| 3.32 | `cce7adf38c0b...` | `0xffa87070` | none | no | `0xffae44b0` | established |
| 4.04 | `fb4ca85f9a76...` (snprom-4.04-35871) | `0xffac67d0` | none | no | `0xffb3b950` | established |
| 4.20 | `0fdd129ecc2e...` | `0xffad3ca0` | none | yes, `0xffa32c30` | `0xffa2fa50` | established |
| 4.43 | `035274812b50...` | `0xffadd150` | yes | yes, `0xffa35cd0` | `0xffa325f0` | established |
| 4.90 | `26170cc83c3d...` | `0xffb1ea70` | yes | yes, `0xffa7ee40` | `0xffa0d610` | established |
| 5.04 | `51ccf9ad830b...` | `0xffb1bf10` | yes | yes, `0xffa7efe0` | `0xffa0d610` | established |
| 1.40 (SHub 2) | `1c8144e3d318...` | `0xff5413d0` | yes | yes, `0xff490440` | `0xff41f920` | established |
| 1.54 (SHub 2) | `3ea833181fda...` | `0xff540190` | yes | yes, `0xff491190` | `0xff41fbb0` | established |

The SHub 1 builds are the ones for the Altix 330, 350, 3300, 3700 and 3700 Bx2; the SHub 2 builds are for the Altix 4700 and 450
([images.md](images.md)). The SAL 1.11 image `ip65prom.bin` was not read (**unknown**). The runtime SAL table forwards `0x3b` to
SAL_B through `salruntime_phys_call` in SAL 3.32, 5.04 and 1.54 (established for those three).

## SAL 4.43 and later: every branch

Addresses are SAL 5.04's. The same tests are in 4.43, 4.90, 1.40 and 1.54.

1. **Node count.** The loop at `0xffb1bfe0` to `0xffb1c0dc` walks the node table (the pointer at block A `+0x10`) in steps of
   two, so it looks only at even slots, and counts entries that are not -1. `cmp4.ltu 1,count` at `0xffb1c0e6`: with two or more,
   the handler returns status 0 (`br.ret` at `0xffb1c16c`). No identity read, no frame, no register write. (established; that
   even slots are the compute nodes, odd NASIDs being TIOs, is **inferred**)
2. **Identity.** `0xffb1c21c` calls `0xffa7d1f0`, which returns rack, bay and the brick-type letter of request `0x0003`, lowercased.
   It uses the cached reply, and asks the L1 only on a miss. A nonzero result returns status -3 (branch at `0xffb1c25c`). (established)
3. **Type.** `cmp4.eq 108` at `0xffb1c276`: any letter but `l` returns status 0 (`br.cond` at `0xffb1c27c`). (established)
4. **Type `l`.** Request `0x100a` (call at `0xffb1c33c`); then bit 59 of `0x1_5003_1550` set for each node (loop `0xffb1c350` to
   `0xffb1c48c`); an INIT IPI to every other processor (loop `0xffb1c4b0` to `0xffb1c60c`); then `0xffa0d610` (call at
   `0xffb1c6ac`). It does not return: the branch back to the status-0 exit at `0xffb1c6bc` is never reached. (established)

The slab fold that turns `l`, `b`, `{` and `f` into `c` is in `0xffa7d510` ([l1-requests.md](l1-requests.md#3-0x0003-rack-bay-type));
this handler does not call it, so it sees the L1's own letter (established).

`0xffa0d610` reads the partition number (request `0x0009`, cached) and sends the text `version` to `0x1ffff003`. Status 0 means an
L2 is there: it sends `p <partition> pwr d` to the L2 and loops at `0xffa0d6d0`. Otherwise partition 0 sends `* pwr d` to
`0x0ffff003` and loops at `0xffa0d720`, and a nonzero partition prints that the L2 is unreachable and loops at `0xffa0d750`.
(established)

## SAL 3.32 to 4.20

There is no node-count test, no identity read and no type test: every machine takes the power-off path (established). The
handler sets bit 59 on every node, sends an INIT IPI to every other processor and calls the text command routine, which never
returns. 4.20 sends `0x100a` first.

- **3.32 and 4.04** send `p <partition> pwr d` to `0x1ffff003` straight away, with no `version` probe. A status of 0 loops;
  anything else sends `* pwr d` to `0x0ffff003`, partitioned or not, and loops. (established)
- **4.20** has the `version` probe and the three cases above. (established)

## The frames

Framing, header byte and reply form are in [l1-requests.md](l1-requests.md#conventions-used-below). All go out on the node's own
L1 link; `*` and `p <partition>` are expanded by the controller that receives them.

| Request | Destination word | Arguments | Payload before CRC | Wait |
|---|---|---|---|---|
| `0x100a`, clear the event subchannel | `0x0ffff006` | none | `0f ff f0 06 10 0a` | 3,000,000 us |
| `0x0000`, `version` | `0x1ffff003` | one string | `1f ff f0 03 00 00 01 01`, `version`, NUL | 20,000,000 us |
| `0x0000`, `* pwr d` | `0x0ffff003` | one string | `0f ff f0 03 00 00 01 01 2a 20 70 77 72 20 64 00` | 20,000,000 us |

The text of the `* pwr d` reply is not used (established: the routine loops after the send). The `p <partition> pwr d` form has
the `version` destination.

## Per machine

| Machine | Brick type the PROM sees | SAL 4.43 and later | SAL 3.32 to 4.20 |
|---|---|---|---|
| Altix 350 or 330, one module | `f` or `o` (**inferred**, [brick identity](../../../platforms/sn2/brick-identity.md)) | returns 0, no frame, machine stays powered | `* pwr d`, the L1 powers the module off |
| Altix 350 or 330, two or more modules | the same | returns 0 at the node count | `* pwr d`, sent to every brick the L1 knows |
| Altix 3300 or 3700 (two nodes per C-brick) | `5` | returns 0 at the node count | `* pwr d` |
| Altix 3700 Bx2 (four nodes per CR-brick) | `@` (**inferred**) | returns 0 at the node count | `* pwr d` |

The code paths in the table are established; which letter each machine reports, and which PROM a given machine runs, are not
(**inferred** and **unknown**). Under SAL 4.43 and later Linux is left in its `cpu_relax` loop after "Power down.", so a soft
lockup report there is what this code leads to (**inferred**; no capture). The machine is then powered off from the L1 (`pwr d`) or the
button. The letter `l` is what the ARM L1 reports for its `Dorado` board, `WSINT2_TIOAGP` (sysco
`software/firmware/l1/arm-brick-identity-1.62.1.md`); that this is the Prism Deskside is **inferred** from the name and the
2019 log's bus number; an XG2N, which reports `b`, would send nothing ([letters](../../../platforms/sn2/prism-pipe-enumeration.md#1-the-bus-number-and-the-device-slot)).

## What a model must do

- With a SAL 4.43 or later image on an Altix 330, 350 or 3000: nothing. No frame arrives and the guest spins.
- With an older image, or a brick reporting `L`: answer `0x100a` with status 0 and clear the event subchannel; give the
  `0x1ffff003` requests an error status (or a routing error) when there is no L2; power off on `* pwr d`.
