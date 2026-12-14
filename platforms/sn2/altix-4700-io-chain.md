# Altix 4700 I/O chain: the IA blade's identity word, the EFI driver archive and TIOCE discovery

Three questions about how the SHub 2 PROM finds and attaches the I/O behind a TIO node, answered from the SHub 2 image of snprom 10.54
(`shub2snprom.bin`, SAL 1.54, sha256 `3ea833181fda8968a5297043f2260d2fc255983ecca1d418292ee008b5e2c793`, flat at `0xff400000`, SAL_B at
`0xff401000`) and compared with snprom 10.40 (SAL 1.40, sha256 `1c8144e3d318f71a7633dddc268c3ebd0f64febb87c2f234a9a917df0673dd77`). The TIO side
of the same PROM is on [the TIO PROM page](../../devices/tio/prom-access.md); the machine is on [altix-4700.md](altix-4700.md),
[the IRU page](altix-4700-iru.md) and [the discovery page](altix-4700-discovery.md).

**Method.** `ia64-linux-gnu-objdump` through `retools/tools/re-run` over the SAL_B component and over the decompressed SAL runtime and EFI
components (the runtime is an ELF with exported names, which names the same routines the flash copy leaves anonymous); a script parsed the
firmware interface table and the tar archive. No decompiler was used; every address, constant and width quoted was read in the listing. SAL_B
addresses are 10.54 unless a build is named. The global pointer of SAL_B in 10.54 is `0xff7b8000` (it makes the `0xff5f1178` strings and the
tables below land on their `addl` offsets). Nothing was run and no hardware was read. Grades as in [AGENTS.md](../../AGENTS.md);
"software expectation" is an established firmware fact about what hardware or a controller must do.

## E1. What the IA blade reports to the PROM

### The routine that produces the slot-type word (established)

The word that gates the TIOCP attach in the TIO bring-up (`0xff4cc2d0`, see [the TIO PROM page](../../devices/tio/prom-access.md#corelet-discovery-and-ice-registers-established))
comes from `0xff4cc5c0`. The compares themselves are in `0xff4cbbc0` (the call is at `0xff4cbc5c`), which `0xff4cc2d0` reaches by a branch at `0xff4cc34c`.
`0xff4cc5c0` is the flash copy of the runtime's exported `ioboard_type_get_nasid` (`rt:0x18290`, same instruction sequence)
and has two paths, chosen by bit 0 of the NASID:

| NASID | Path | Cache fields | Link target |
|---|---|---|---|
| odd (a TIO) | `0xff492540` (`sysctl_slot_get_by_nasid`) to `0xff48f620` (`sysctl_slot_get`) | 3 (slot), 2 (type) | `0x0ffff000` |
| even (a SHub) | `0xff492760` (`sysctl_iobrick_slot_get_by_nasid`) to `0xff490880` (`sysctl_iobrick_slot_get`) | 11, 10 | `0x4ffff000` |

Both end in `0xff48ebb0`, which opens the link to that node's controller and sends one request. The link open (`0xff493dd0`, then `0xff4941a0`) rewrites
a `0x4ffff000` target to `0x0ffff000` when the node's cached type (cache field 1) is `m` or `o`, as the SHub 1 PROM does, so an even-NASID request goes to
`0x4ffff006` or `0x0ffff006` by node type. The slot byte is 255 when the query failed, and then `0xff4cc5c0` returns
`0xffff`; otherwise it returns the 16-bit type. The Linux call `SN_SAL_SYSCTL_OP` op 1 (`ia64_sn_sysctl_ioboard_get`) runs the same routine
(`salruntime_sysctl_op` case 1, call at `rt:0x1106c`), so the word the PROM gates on is the word the kernel's hotplug code sees.

### What the PROM sends and reads (established, `0xff48ebb0`)

- **Request `0x0013`**, no arguments. The frame builder `0xff494350` is passed code 19 and the argument-slot count 0: bytes 0 to 3 are the open
  target ORed with 6 (`0x0ffff006`), bytes 4 and 5 are `00 13`, and no count byte follows (the same frame as the SHub 1 PROM sends, see
  [the L1 request page](../../software/firmware/snprom/l1-requests.md#5-0x0013-slot)). This settles the "inferred" on the
  [Altix 450 page](altix-450.md#the-per-node-board-type-established-unless-marked) that the SHub 2 request is the SHub 1 one.
- **Reply**: status 0 and two integers (tag 0). The interpreter `0xff494680` has the SHub 1 error codes: `-106` selects a second status, `-33` a wrong
  count, `-32` a wrong tag. Integer 1 is the **slot**, kept as a byte (255 is the failure value). Integer 2 is the **type**, a 32-bit value.
- **Type handling**: a value of 255 or less that is `A` to `Z` is lowercased; a larger value is stored unchanged, its low 16 bits are returned,
  and `0xff4c9580` sets a PROM-global flag byte (setter calls at `0xff470fdc`, `0xff48ed9c`, `0xff4a166c`; readers at `0xff4709ec`, `0xff4a122c`,
  `0xff4c8c0c`, `0xff4c900c`, not traced). A controller that answers a 16-bit board code therefore sets the flag; one that answers a letter does not.
- **Fallback**: status `-101` (unknown request) sends `0x0003` instead (`0xff48e9e0`, code 3), returns slot 0 and takes the type from its second
  integer. An L1 that does not know `0x0013` thus gives a brick letter, which is why the accepted list below holds letters.
- The pair is cached in the node object (offset `0xa8`), so one query is made per node.

Not traced: which other identity requests a TIO node sends (`0x0003`, `0x000e`, `0x0009` and the module-id reads exist as exported getters
with a `_by_nasid` form) and in which order. What the controller side answers is in sysco `sn2-prom-link-1.62.1.md`: for a chassis type of
`,`, `}`, `.` or `$`, or a multi-slot brick, the ARM L1 1.62.1 replies to `0x0013` with the requesting blade's slot and a halfword of the blade's
record (logging `L1REQ: s=%d id=0x%04x`), or `-106` when the blade is not in a state to answer; for a single-slot brick it replies 0 and the
brick letter.

### The accepted values decoded (established as constants; the product readings are inferred)

The gate accepts `0x6a 0x5e 0x700 0x800 0x6c 0x2b 0x66 0x6b 0x300 0x7b 0xd00 0x500` and `0x600` (every compare was read in the 10.54 listing;
the 10.40 listing has the same list in the same routine at `0xff4caf06` to `0xff4cb030`). The PROM's own name for each value comes from
`0xff5682f0` (it feeds the "Altix IO Topology Information" print); its pointer arithmetic from `0xff7b8000` lands on the strings at `0xff5f1170` to
`0xff5f1218`, so each pairing below is read, not guessed.

| Value | Linux name (v5.3 `l1.h`) | PROM name | Reading |
|---|---|---|---|
| `0x0300` | `L1_BOARDTYPE_BASEIO`, "IB" | `IBblade` | base I/O blade |
| `0x0500` | `PCIX3SLOT`, "ID" | `P3Xblade` | three-slot PCI-X blade (I3X) |
| `0x0600` | `PCIXPCIE4SLOT`, "IE" | `P4XEblade` | four-slot PCI-X plus PCIe blade (I4E) |
| `0x0d00` | none | `P2Xblade` | a two-slot PCI-X blade: inferred to be the one the Altix 450 guide lists, see [altix-450.md](altix-450.md#io-blade-names-established-as-a-table-meaning-inferred) |
| `0x0700` | `ABACUS`, "AB" | `RAblade` | the FPGA (RASC) blade |
| `0x0800` | `DAYTONA`, "AD" | `ADblade` | Daytona, the FPGA blade the TIOCX driver names |
| `0x6b` `k` | `L1_BRICKTYPE_IA` | `IAbrick` | the earlier-family IA brick |
| `0x6a` `j` | `PA` | `PAbrick` | PA brick |
| `0x5e` `^` | `SA` | `SAbrick` | the controller firmware's "TIO Test Card" |
| `0x2b` `+` | `ATHENA` | `Athena` | Athena brick |
| `0x66` `f` | `OPUS_TIO` | `OpusTiobrick` | Opus TIO |
| `0x6c` `l` | none | `DORADO` | no Linux name |
| `0x7b` `{` | none | `OPbrick` (with `m`, `o`) | the controller firmware's "IP71"; also a compute board type in the DIMM check |

Not accepted, so no TIOCP is attached: `0x0400` (`PCIE2SLOT`, "IC", PROM name `P2Eblade`), `0x0100` and `0x0200` (compute boards), `c` and every
other letter. The PROM's own two-slot PCIe name and the missing gate entry agree with a TIOCE (not a TIOCP) behind that blade; see G1. The
check's correction stands: `0x700` and `0x800` are ABACUS and DAYTONA, and `0x0d00` is the only PROM name for a two-slot PCI-X blade. The PROM accepts
the letters `j ^ + f l k {` as well (TIOCA accepts only `l`, `^` and `b`, [TIO page](../../devices/tio/prom-access.md#corelet-discovery-and-ice-registers-established)).

### Which one an IA blade reports (inferred: `0x0300`)

- The PROM names the blade-generation codes `...blade` (`0x300` to `0x800`, `0xd00`) and the letters `...brick`; `0x0300` is `IBblade` and `k` is
  `IAbrick`, a brick of the earlier family. The base I/O blade of the 4700 is a blade.
- An IRU's controller answers `0x0013` through the blade path (sysco, above) when its chassis letter is one of `,` `}` `.` `$` or it has more than one slot;
  that path returns a 16-bit record halfword, not a letter. Which letter the 4700's IRU controller reports is not shown. The PROM has a dedicated branch for
  replies above 255, which letters can never reach.
- Linux's hotplug driver gives slots only to the IX, PX, IA and PA brick letters and the `0x0500` board; an IA blade reporting `0x0300` has none, which
  agrees with the controller guide, where only the three-slot PCI-X blade is hot-pluggable (007-3938-005 p.51).
- Against: `0x6b` is also accepted, and nothing in the image shows the IRU's controller returning `0x0300` rather than `k`. No controller reply, board
  record or boot log for an IA blade is held, so this stays **inferred**.

**What would settle it.** A `0x0013` reply or the controller's `L1REQ: s=%d id=0x%04x` log line from a real IRU; the "IBblade" or "IAbrick" text of the
PROM's topology print in a 4700 boot log; the value `ia64_sn_sysctl_ioboard_get` returns on a running system; or the board record the ARM L1 reads from
an IA blade's EEPROM (the L1 prints that blade as `BaseIO`, 007-3938-005 p.66). Which slot the IA blade occupies is also unknown ([IRU page](altix-4700-iru.md#names-the-controller-prints-for-the-boards-in-a-blade-listing-established-as-one-example-not-a-catalogue)).

## E2. Build 10.54 carries the same EFI driver archive as 10.40 (established)

The archive is FIT entry 14 (type `0x22`, version 1.01, length `0x58450`, a gzip stream with a few bytes of padding) in both builds. A script
parsed the table and the tar; the hashes are of the extracted members.

| | 10.54 (`3ea83318...`) | 10.40 (`1c8144e3...`) |
|---|---|---|
| Address, file offset | `0xff78cc80`, `0x38cc80` | `0xff794a10`, `0x394a10` |
| Component sha256 | `9c576e528e9fd80a2e2314bde6b868164438cfc5757189ed30365b8e8600abcd` | `c7261747bcedf0642d99fbfeb29cb23845b201e7f3a6da2980ed5f17361dc291` |
| Gzip header time | 2008-11-11 | 2007-12-17 |
| Expanded tar, 860,160 bytes, sha256 | `bb432c82a85680995de521bd0e0d415d77714605992bc46d40f00c76c309cb9c` | `e1f72a63cd8946d18940c12dc6599d41dd3b8209ae6afd82784a6d66be85bcdd` |

| Member | Bytes | Tar data offset | sha256 (identical in both builds) |
|---|---|---|---|
| `drv_fpswa.efi` | 328,192 | `0x200` | `45cce2e131b5155a4134cbff2e1422f09c98ecc7ea12b0e9cac02cc89a57721a` |
| `drv_lsisas.efi` | 367,616 | `0x50600` | `040008abd9dc9a277a4fd1cc24f468a6e492a0747430c034153c2efa7bbac418` |
| `drv_b57undi64.efi` | 161,280 | `0xaa400` | `4f1913a291b48ee041109635f9fca2ee864506e2d425d96c7915ac0ceafda433` |

Identical: the three members byte for byte, their sizes, order and offsets, the tar file modes and the FIT version. Different: the gzip and tar
timestamps (and with them the tar header checksums: 34 bytes differ in three header blocks and nowhere else), the component placement, and so the
component and tar hashes. The type-`0x13` BIOS-emulator component expands identically in both; the SAL runtime and the EFI core differ in size
(EFI core 2,454,584 bytes in 10.54, 2,458,680 in 10.40), as expected between builds. The 10.54 EFI core still has `PlLoadDrivers`: it filters FIT entries
on type 34 (`0x22`, at EFI-ELF `0x141250`), inflates, calls `tar_parse` and loads each member with `PlLoadImage`. So the LSI SAS and Broadcom
NIC drivers are in 10.54 for SHub 2; that the PROM loads them on a 4700 is a software expectation, not a run. The LSI driver is read in [efi-lsisas.md](../../software/firmware/snprom/efi-lsisas.md).

## G1. How a TIOCE is found and attached

### Why no `0xce00` compare exists (established)

The TIO page records no test for part `0xce00` in SAL_B. There is none inline: the PROM has a **match registry** in data at `0xff650b98`, four
16-byte entries and a terminator. Each entry is a match word, `source id << 32 | part`, and a descriptor pointer to the attach routine:

| Match word | Chip | Attach (through its descriptor) |
|---|---|---|
| `0x24_0000_e020` | TIOCA | `0xff585010` |
| `0x01_0000_ce00` | **TIOCE** (part `0xce00`, source id 1) | `0xff588620` |
| `0x24_0000_e000` | TIOCP | `0xff569f40` |
| `0x24_0000_e010` | TIOCP | `0xff569f40` |
| `0xffff_ffff_ffff_ffff` | end | |

The 10.40 image has the same four entries (`0xff659008` to `0xff659038`). The source id 1 and part `0xce00` are the values the [TIOCE page](../../devices/tioce/README.md)
takes from the kernel header; here they are PROM data. (Established; the entry layout is read from the lookup below.)

### The lookup and who runs it (established)

1. `0xff58e240` is the lookup: it walks the entries until the low word is `0xffffffff`, compares the low 32 bits with the part and the high 32 with the
   source id, and on a match calls the attach through the descriptor (entry address and global pointer) with one context argument; with no match it
   returns 0.
2. Its only caller is `0xff56cb90`, which takes one widget's record (48-byte entries from node-object offset 2368: source id at `+2368`, revision at
   `+2372`, part at `+2376`, copied in by `0xff58f350` from the three words the scan below extracts) and passes part and source id to the lookup.
3. `0xff56cb90` has one caller, `0xff56cc50`. For widgets 0, 1 and 2 it reads the 4-byte identification word at `n * 0x1000_0000` of the node (`ld4.acq`,
   address as on the [TIO page](../../devices/tio/prom-access.md#how-the-prom-addresses-a-tio-established)): revision bits 31:28, part 27:12, source id 11:1. For
   widget 3 it tests `0xb000_be18` (must read `0xf`, else the id is taken as zero), runs the CX set-up `0xff492850` and, when that succeeds, reads the id
   with an 8-byte load at `0x3000_0000` of the node. Then it calls `0xff56cb90` for widgets 0 to 3.
4. `0xff56cc50` is called from a loop over nodes (`0xff56d2b0`; iterator `0xff45d860`, ends at 999999; the per-node gate, a byte compare and
   `0xff423610`, was not decoded), reached from `0xff569520` and `0xff551a80`.
5. `0xff551a80` is called from the I/O dispatcher `0xff542e20` (the switch on `id - 0x02000051`): from the case for `0x55`
   (`SN_SAL_IOIF_GET_HUBDEV_INFO`) at `0xff543a7c` and from the case for `0x5b` at `0xff54315c`, and from `0xff544afc` and `0xff544bac` (not traced). The
   `0x55` call is the one [the SAL runtime page](../../software/sal/sn2-runtime.md) describes for the SHub 1 image as the deferred hub and bus initialisation
   that runs before the node record is copied out; that `0xff551a80` is that routine is inferred from the shared caller.

So a TIOCE is found by the generic widget scan that the first I/O information call of the kernel starts (inferred from the callers above), not by the TIO
late-init that attaches TIOCP and TIOCA inline. The TIO late-init also reaches the TIOCP attach through the inline compares; whether a TIOCP is then attached once by
each route, and which object the kernel sees, was not settled (unknown).

### The type-5 provider table and its callers (established)

The three provider tables are at `0xff650910` (type 3, TIOCP), `0xff6509f8` (4, TIOCA) and `0xff650ac8` (5, TIOCE), about 26 slots each, with the type in
slot 0; the TIOCE one holds the PIO address translation function `0xff5b0290` (string `tioce_piotrans_addr`, not interrupt code: [bridge interrupts](../../devices/tio/bridge-interrupts-prom.md)) in slot 5 and the guarded-access function `0xff5b0420` in slot 6.
They are indexed by ASIC type through an array at `0xff650890` (type 3 at `0xff6508a8`, 4 at `0xff6508b0`, 5 at `0xff6508b8`). References:

- The array: 11 `addl` sites, all dispatch by ASIC type: `0xff543250`, `0xff543326`, `0xff5433ec`, `0xff543686` (inside the I/O dispatcher), `0xff550a3c`,
  `0xff550b5c`, `0xff550c5c`, `0xff555370`, `0xff55ab1c`, `0xff563d40`, `0xff564046`.
- The type-5 table itself: two sites, both in the TIOCE attach: `0xff587b20` (inside `0xff587aa0`, called from the attach) and `0xff589b90`.
  Both pass the table and a PCI vendor and device to the record constructor `0xff560ec0`: vendor `0x10a9`, device `0x4002` (`0xff587b20`, repeated per
  port) and `0x4001` (`0xff589b90`). Those are the "CE Virtual PPB" and "CE Host Bridge" ids on the [TIOCE page](../../devices/tioce/README.md#what-the-code-says-it-is),
  so the PROM presents a TIOCE to the kernel as a PCI host bridge with one virtual PCI-to-PCI bridge per port, the two virtual bridges at devices 1
  and 2 that the Linux provider reads (the constants and call sites are established; that reading, and the device numbers, are inferred).
- The TIOCA table: one `addl` site, `0xff59bc60` (in `0xff59bba0`, called from `0xff585d1c`).

### The attach (`0xff588620`) (partly read)

The routine is `0xff588620` to `0xff58d8b0` (21,136 bytes, a 41-register frame); only its structure was read.

- It reads the SHub 2 node-shift register at `0x2_2011_0000` (several times), asks `0xff4cc5c0` for the I/O board type and stores it in the bus
  object at `+88`. Under the simulator CPU-id marker (`cpuid[2]` = `0xaeeeeeee8badbeef`) it stores `0x0600` instead, so the simulator's TIOCE sits on the
  four-slot PCI-X plus PCIe board. This is the only TIOCE-to-board link in the image (established for the store; what it implies for hardware is inferred).
- It fills window sizes in the bus object (stores of `0x1000`, `0xffffff`, `0xc0000`, `0xfffff`, `0x100000` at object offsets 176 to 248: PROM memory, not
  registers), then calls the record constructor for the host bridge and the per-port virtual bridges.
- Register accesses go through accessor sequences that take a spin lock at object `+288` and reproduce the revision A workaround of the
  [TIOCE page](../../devices/tioce/README.md#register-access-workaround-software-expectation-provider-revision-a-only), taken only when the word at object `+48` is 1
  (`TIOCE_REV_A`; for example `0xff585fc6`, `0xff5868a6`). The PROM's cutoff constant is `0x44fff` with an unsigned compare that skips the workaround above it,
  the same set as the kernel's `< 0x45000`: for an offset up to `0x44fff`,
  a dummy read of `0xc0` (offset `0` or `0x80`), `0x28` (offset `0x148` or `0x200`) or `0x158` (any other) before it, and of `0x38` (after offset `0x100`)
  and `0xb050` (after any) following it. The PROM therefore expects the same registers to be readable, and the same erratum, as the kernel (software expectation).
- The register-by-register list (which offsets the attach writes, in which order, with which values) was **not** read; that is the open part of this
  question. Route: follow the ops table slots at `0xff585e50`, `0xff5afdc0` to `0xff5b10f0` and the accessors from `0xff589d50`, and compare each store with
  the kernel's order on the [TIOCE page](../../devices/tioce/README.md#interrupts-software-expectation).

## Summary of grades

| Claim | Grade |
|---|---|
| TIOCP gate word is the reply to controller request `0x0013`, integer 2, falling back to `0x0003` on `-101` | established |
| Linux's `ioboard` sysctl op returns the same word | established |
| Meaning of each accepted value (Linux and PROM names) | established as names; blade readings inferred |
| An IA blade reports `0x0300` | inferred |
| 10.54 and 10.40 carry the same three driver members, differing in timestamps only | established |
| The 10.54 loader loads the archive's members | software expectation |
| TIOCE is matched by data (source id 1, part `0xce00`) in a four-entry registry, looked up by a scan of widgets 0 to 3 whose call chain up to the I/O dispatcher cases `0x55` and `0x5b` was read | established |
| That scan is the deferred hub and bus initialisation the first `0x55` call runs, and so the route by which the kernel sees a TIOCE | inferred (callers read, behaviour not traced) |
| The TIOCE appears as a host bridge plus virtual bridges (`0x10a9:0x4001`, `0x4002`) | constants established; the reading inferred |
| The attach's own register list | unknown |

Independently reviewed against the 10.54 and 10.40 images: the E1 compares, the E2 hashes and the G1 chain were re-derived from the listing and the firmware interface table. The review corrected the record layout in G1, the even-NASID link target, the workaround's revision gate and the grade of the dispatcher route; the hotplug and controller-firmware cross-references were not re-checked.
