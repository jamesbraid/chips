# Fuel (IP34) in the IP35 PROM 6.210: which image, the PS/2 diagnostic and the base I/O type letter

The IP35 PROM that ships for the Fuel (board class `0x4000`) takes its own branch in the PS/2 keyboard and mouse
diagnostic and in the base I/O identity request, and converts the controller's type letter before it checks it.

Method: Capstone disassembly of the IP35 CPU PROM, SGI Version 6.210 built Aug 26 2004 (container sha256
`d74b4b7ef9c11c66692019db9af698104595be7a0573a86feae8a83441921318`, unpacked segment sha256
`554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`; address = `0x1fc00000` plus the segment offset). Every
routine below was read in the range given; where a callee was not read the text says so. Nothing was run. The
board-identification word is the one on [the board-word page](../../questions/ip35-board-word-and-config-block.md); the
class values are on [the class page](../../questions/ip35-board-class-and-flash-record.md).

## 1. Which PROM image a Fuel runs

| Fact | Grade | Basis |
|---|---|---|
| The held 6.210 image has class `0x4000` branches and the board name text `IP34` (at `0x1fc780e8`, next to `IP45` and `IP35`). It is a PROM that supports the Fuel. | established | the branches below; strings read |
| A public serial transcript of a Fuel dated 2007-07-18 (Usenet message `<Dkkni.12$r21.11@newsfe6-win.ntli.net>`, `comp.sys.sgi.admin`) prints "SGI Version 6.210" built 2004-08-26, completes local discovery, loads the base I/O monitor, passes diagnostics and reaches the maintenance menu. | observed, on that machine | the posting |
| The held image is byte-identical to the one that Fuel ran. | inferred | the banner and build time match; the posting prints no hash and no flash dump. A flash read-back of a Fuel, or a checksum printed by the PROM update tool, would settle it. |
| A public Fuel update account takes the machine from `ip35prom.img` to 6.211 (build 2008-01-25) and shows the image length `0x169648`. The 6.211 image of IRIX 6.5.30 patch 7208 has a payload of `0x168648` bytes behind a 4096-byte header ([image table](../ip35/prom-md-config.md)), which is also `0x169648`. So the Fuel update is inferred to be that image. | inferred | length, version and build date agree. The 6.211 image is not in this checkout's root; its length is carried from the image table and not re-read here. |
| A public Tezro procedure names a different patch (SGI0007149) as a carrier of 6.211. Whether it carries the same bytes as patch 7208 is not known. | unknown | no copy of that patch is held |

## 2. The PS/2 keyboard and mouse diagnostic is implemented for class `0x4000` only (established)

The diagnostic starts at `0x1fc0c540`. It prints "PS/2 Keyboard & Mouse diagnostics" (the call at `0x1fc0c59c`), then
loads the local board word at `0x9000000014000000` (`0x1fc0c5a4` to `0x1fc0c5b4`), masks bits 15:12 with `0xf000`
(`0x1fc0c5bc`) and compares with `0x4000` (`0x1fc0c5c0`, taken to `0x1fc0c690`). Only that branch goes on to the test body.
Every other class prints "Not implemented on %s plateform" with the name `IP45` for `0x8000` and `IP35` otherwise (names at
`0x1fc780f0` and `0x1fc780f8`; the `IP34` name at `0x1fc780e8` is selected by a second, redundant compare of `0x4000`
at `0x1fc0c5d0`) and returns 253 (`0x1fc0c624`). The test body past `0x1fc0c690` was not read here. The read at
`0x1fc0c5b4` is a diagnostic's own selection, not part of the PROM's start-up identification.

## 3. The base I/O type letter on a Fuel

The Fuel has no separate I/O brick, so the PROM's check of "the I/O brick" runs against the node's own base I/O.

1. **Established: the routine that asks.** `0x1fc4ecf8(nasid, flag)` (the I/O type query) loads the board word of that
   node (`0x9000000034000000` plus `nasid << 33`, `0x1fc4ed1c` to `0x1fc4ed34`) and compares bits 15:12 with `0xc000`
   (`0x1fc4ed38` to `0x1fc4ed40`).
   - Class `0xc000` (the processor-element class): rack and bay come from a stored table through `0x1fc57834`
     (bay = bits 5:0 of a halfword, rack = bits 15:6), and the request goes through `0x1fc4e6cc`, which forms the controller
     address as `rack << 18 | bay << 12` (`0x1fc4e6fc` to `0x1fc4e710`). The field layout agrees with the controller address
     in [the host link page](../../devices/l1/host-link.md).
   - Any other class, including the Fuel's `0x4000`: the local node uses the identity helper `0x1fc4e494` with the context
     from `0x1fc03ad4`; another node first opens its link with `0x1fc68f48` and then calls the same helper.
2. **Established: what the helper does for class `0x4000`.** `0x1fc4e494` loads the same board word (`0x1fc4e49c` to
   `0x1fc4e4bc`) and, for `0x4000`, branches at `0x1fc4e4dc` straight to `0x1fc4e5c4`. That path builds the controller
   address `0x0ffff000` (`lui 0xfff`, `ori 0xf000`: type 0 and rack and bay all ones, the local controller), takes a request
   slot for it with `0x1fc640f4` (the slot routine of [the shared-port page](../ip35/prom-lead-test-and-shared-uart.md)),
   sends function 6 request code 3 and parses the reply with `0x1fc63b24`. The first integer is split into
   bay (bits 5:0) and rack (bits 15:6) and stored through two of the helper's output pointers (`0x1fc4e684` to
   `0x1fc4e6a4`); the third output pointer (the type) is handed to the parser as its last argument (`0x1fc4e674`). Other
   classes reach the same tail through the classifier `0x1fc68ba0`, and the address they use depends on its result and
   on the selector argument (`0x4ffff000`, the attached I/O brick, appears at `0x1fc4e564` and `0x1fc4e57c`); that
   selection was read only as far as those branches. The classifier itself does not ask for class `0x4000` (it returns 0 first,
   per [the brick-class page](../../questions/ip35-prom-l1-brick-class.md)); this helper is a different routine that does. **Inferred:** the type output receives the second integer of the reply,
   the same field [the brick-class page](../../questions/ip35-prom-l1-brick-class.md) reads in the classifier. So on a Fuel
   the PROM's I/O type is the type letter that the Fuel's own controller returns for request 3
   ([what that controller sends](../../devices/l1/fuel-l1-brick-type.md)).
3. **Established: the letter conversion `0x1fc4ec80`** (also tabulated on [the request 3 page](../../devices/l1/brick-type-reply.md)). A letter outside `0x26` to `0x59` is returned unchanged.
   Inside the range the jump table at `0x1fc6e868` gives: `4` and `A` become `I`; `Y` becomes `X`; `E` becomes `#`; `0`
   becomes `V`; `&` becomes `N`; `7`, `8`, `9` and `Q` become `=`; every other letter is unchanged. This is not the mapping
   of the module-id packer in [the module id page](../ip35/prom-module-ids.md), which turns `A` and the others into `C`. The
   two routines are separate and each is correct for its own use.
4. **Established: the check and its message.** The check is in the routine that spans `0x1fc67200` to `0x1fc67480` (its start
   was not located; the converted letter is stored at `0x1fc672e8`). It subtracts `0x23` and indexes the table at `0x1fc6edd0` (up to `0x35`, bound at
   `0x1fc67324`). The letters `I`, `N` and `X` select the code with value `0x190`; `#`, `%`, `=`, `P` and `V` go to
   `0x1fc67430` (not read); every other letter in range, and every letter out of range, yields zero (`0x1fc67344`). With a
   zero result and a local board class other than `0x8000` (the word at `0x9000000014000000`, compared with `0x8000` at
   `0x1fc67350`), the PROM prints "Unexpected I/O brick type: 0x%x. Raw io moduleid= 0x%x" (call at `0x1fc674a4`, text at
   `0x1fc85430`). The first value is the converted letter; the second is the low halfword of the raw identity from
   `0x1fc57554(nasid, 0)` (`0x1fc672c8` to `0x1fc672d4`), a routine that takes the same `0xc000` test as item 1 and
   otherwise sends its own request through `0x1fc5e480` (not read). The diagnostic is printed and the code goes on (`0x1fc674a8`
   continues at `0x1fc6736c`).
5. **Inferred: a Fuel that answers with `A` or `4` passes the check.** Both convert to `I`, which selects `0x190`. This
   depends on the letter the Fuel's controller sends, which no capture shows.

## Not settled

- The letter a real Fuel controller returns for request 3, and the raw identity word. See
  [the Fuel L1 type question](../../questions/fuel-l1-type-reply.md).
- What the codes `0x190` and the target at `0x1fc67430` select in the rest of the routine (`0x1fc67358` to `0x1fc673f8` was
  read only for its branch structure).
- The body of the PS/2 diagnostic, which registers it drives, and whether a Fuel ever runs it outside the PROM's service
  menus.

## Sources

- IP35 PROM 6.210 outer segment, ranges `0x1fc0c540` to `0x1fc0c690`, `0x1fc4e494` to `0x1fc4e6cc`, `0x1fc4ec80` to
  `0x1fc4ed48`, `0x1fc57554` to `0x1fc57620`, `0x1fc57834`, `0x1fc67200` to `0x1fc67480`.
- Usenet message `<Dkkni.12$r21.11@newsfe6-win.ntli.net>` (comp.sys.sgi.admin, 2007-07-18).
- A public Fuel firmware-update account (PROM 6.211, image length `0x169648`); a public Tezro firmware-update procedure
  (patch SGI0007149). Both are web pages described, not copied.
