# O2 PROM `firmware` segment: ARCS entry points, path names, device names, the component tree and the restart block

What the 4.18 `firmware` segment does behind the ARCS firmware vector: the I/O entries and the table of open files, the path grammar
and the choice of component and driver, the configuration tree and its node layout, the IP32 board's own tree, the restart block, the
halt-vector stubs and the driver request protocol. The vector table, the system parameter block and the walk order of the tree are on
[prom-software.md](prom-software.md) ("ARCS vectors and the system parameter block", "Configuration tree"); the memory descriptor
calls are on [prom-firmware-memory.md](prom-firmware-memory.md); the serial driver behind `serial(0)` is on
[prom-firmware-console.md](prom-firmware-console.md). This page adds what those leave out.

Sources and grades: as on [prom-firmware-env.md](prom-firmware-env.md). **PROM 4.18** `firmware` segment (sha256 `11230c35...`),
run-time addresses. **Established** means read in the instructions and re-read in review; **inferred** means read but not re-read in
review, or a reading of what a value means; **model behaviour** is what a run on a QEMU model showed. 4.8 was not read for this page.
ARCS entry names, `IP32k.c` and assertion texts are taken from the strings and the vector; other routine names are descriptive.

Module ranges, for orientation: the I/O entries `0x8100e900` to `0x8100f640`, the file table, idle poll and control entry
`0x81016e3c` to `0x81017220` and `0x8103a7f0` to `0x8103a868`; the path resolver `0x8100f640` to `0x810101e0`; the restart block
`0x8103a964` to `0x8103aa38` and `0x81047db0` to `0x81048000`; the halt-vector stubs `0x81000578` to `0x81000654`; the tree core
`0x8100be70` to `0x8100c494` and `0x810469bc` to `0x81046bd8`; the board's tree `0x81002c80` to `0x81002d08` and `0x81003524` to
`0x81003ce4`.

## The tree build (established for the order and the records)

The build (`0x8100be70`) clears the install queue, builds the root, walks the install records with tag 1 and then drains the queue
of late installers. The records are at `0x81054280`, 12 bytes each: `{install routine, tag, a word the walk does not use}`, ended by a
zero routine. Tag 1 means "under the root"; any other tag is the address of the record whose nodes the routine is for. Eight records
carry tag 1 and run in this order: CPU, FPU, caches and memory (`0x81003a54`); the CRM display (`0x8102f8d0`); the MACE Ethernet
(`0x81009248`); the serial controllers (`0x8100a18c`); audio (`0x81000934`); the PS/2 keyboard and mouse (`0x8101fe70`); the SCSI
chip's early set-up (`0x81019170`); and PCI (`0x81011f28`). Three more records (`0x810200c0`, `0x81027280`, `0x81035810`) carry tag
0 and are not run by this walk.

`walk_install_records(tag, parent)` (`0x8100c3c0`; inferred): for each record in order whose tag matches, call its routine with the
parent; the nodes it added are those after the last node already handled (the first child when none was), and for each such node
recurse with the record's address as the tag. The "already handled" cursor persists across records. The drain (inferred): take head and tail,
clear them, record them as current, call each queued node's routine with its component, store the next node before freeing the
node, and repeat while routines queue more. `register_install_node` (`0x8100bf30`) mallocs 12 bytes and appends; on failure it
panics with `cannont malloc space for RegisterInstall node` (sic).

What the walk touches on the model (model behaviour, from a request trace): the CPU installer reads the eight CRIME bank words
only; the display installer reads CRIME `+0x004` and the transfer-engine register at `0x15000400`; the Ethernet installer writes and
reads the MAC (`0x1f28xxxx`), runs the PHY management cycles, spends many CRIME-timer delays and reads the Ethernet address from the
ID chip; the serial installer programs both UARTs; audio and the keyboard use the MACE audio and PS/2 windows; PCI sets the bridge
and probes configuration space (`0x1f080cf8`, `0x1f080cfc`); the SCSI early set-up resets the Adaptec chip.

## Node layout and the vector entries on the tree

**Node** (established), `0x38` bytes of big-endian words from the firmware heap: `+0x00` class, `+0x04` type, `+0x08` flags, `+0x0c`
version (16 bits) and `+0x0e` revision (16 bits), `+0x10` key, `+0x14` affinity mask, `+0x18` size of the configuration data, `+0x1c`
identifier length, `+0x20` identifier address, then the firmware's own words: `+0x24` parent, `+0x28` next sibling, `+0x2c` first
child, `+0x30` driver entry, `+0x34` private copy of the configuration data. The first `0x24` bytes are the ARCS COMPONENT a caller
passes in. A node is named by its address; 0 means none. The root is at `0x81060a70`; the install queue's head, tail, current
node and previous tail sit at `0x81060a60` to `0x81060a6c`.

- **GetPeer, GetParent, GetChild** return `+0x28`, `+0x24`, `+0x2c`; GetChild of 0 returns the root (inferred).
- **GetConfigurationData(buffer, node)** copies `+0x18` bytes from the private data when the size and the pointer are both non-zero
  and returns 0, else 7 (inferred).
- **SetKey** (`0x8100bf24`) stores its second argument in `+0x30`: the word is the **driver entry** (the serial installer passes
  `0x81009a18`), which the open path and the start walk read. The name used elsewhere for this routine is a misnomer.
- **AddChild(parent, component, data)** (`0x8100c030`; established), in order: if the parameter block's version halfword
  (`0xa0001008`) is non-zero, a component version that differs prints `WARNING: AddChild %s(%d) different from system %s(%d).` with
  the strings `version`, the component's value, `version` and the block's value; the same for the revision halfword (`+0x0a`) with
  `revision`. It mallocs `0x38` bytes (none: return 0), copies `0x24` bytes from the component, and, when the identifier length is
  non-zero, mallocs length + 1 and copies length + 1 bytes from the identifier address (failing: free what was made and return 0). Data (inferred: the code past the identifier copy was not re-read):
  when the size and the caller's data pointer are both non-zero it mallocs the size, copies it, and for each of the words at offsets 4, 8,
  12 and 16 that is non-zero makes a private string copy and stores its address in the copy (a failure frees the identifier, the four
  strings, the data and the node; the strings freed include ones that still hold the caller's pointers).
  The sibling, child and driver words are zeroed, the parent word set and the node appended as the last child of the parent (a
  parent of 0 links nowhere: the root is made this way). Returns the node.
- **DeleteComponent**, **SaveConfiguration** (`0x8100c3a0`, prints `CRASH calling cpu_savecfg` and spins) and the searches by type,
  key and class are read but not re-read in review (inferred). The type search is depth first, node then children then peers; a
  routine the earlier notes call a search by key counts nodes of a given type; the class search writes up to 16 results to a table
  at `0x81072f78` with its count at `0x81072fb8` and does not check the end.

## The IP32 board's tree (inferred in detail; the root and fields were re-read)

All templates are 36-byte components with version 1, revision 10; a builder asks AddChild for a copy and patches it. The root
(`0x810039fc`): class 0, type 0, identifier `SGI-IP32` (length 9); a failure asserts `root`, `IP32k.c`, line 1003. The installer
`0x81003a54`, under the parent it is given: the CPU (class 1, type 1, affinity 1, key 0, identifier chosen by PRId family), under it
the FPU (class 1, type 2), the primary instruction cache (class 2, type 3), the primary data cache (type 4), a secondary cache when
there is one (type 7), a third cache when there is a tertiary (type 7 for the tertiary, type 8 for the secondary), and the memory
(class 3, type 9), which is also a child of the CPU, not of the root. A failed AddChild asserts with the node's name, `IP32k.c` and
lines 1026, 1031, 1036, 1040, 1058 or 1071, 1063 and 1078, then carries on with a null node and stores through address 0.

Identifiers by PRId family (the family after the R5000 part-number fold): 4 `MIPS-R4400`, 9 `MIPS-R10000`, `0x0e` `MIPS-R12000`, `0x20`
`MIPS-R4600`, `0x21` `MIPS-R4700`, `0x23` `MIPS-R5000`, `0x27` ` QED-RM7000` (with a leading space), anything else `MIPS-?????`;
the FPU strings append `FPC`. The identifier word points at the constant. The memory key is the byte size shifted right by 12. A
cache key is top byte 1, next byte log2 of the line size, low 16 bits log2 of the size in pages, with log2 rounding up (0 below 2; a value
above `0x40000000` never ends). The line and size come from the CPU set-up's words ([prom-firmware-start.md](prom-firmware-start.md)). The four console
name accessors return `video()`, `serial(0)`, `keyboard()` and `pointer()`; a failed component allocation prints `Cannot malloc %s
component of config tree.` and `Incomplete config tree -- cannot continue.`

## The Ethernet installer's nodes (established, PROM 4.18)

The install routine at `0x81009248` (whole routine and its helpers read) adds the MACE Ethernet under the root. It adds a network node and, when the PHY set-up routine's result
(saved at `24(sp)`) is positive, a PHY node under it.

The PHY set-up routine's register writes are not decoded on this page: its address is not given here, and the walk trace above is model behaviour only. The name table gives ICS1889-0 and ICS1890-0 ([ICS1890 page](../../devices/ics1890/README.md)). Unknown which PHY registers the routine writes; settled by reading that routine from the ARCS image and checking its writes against the ICS1890 register map.

File offsets in the 4.18 image (container header included), per section: code is the address minus `0x81000000` plus `0x9300`; read-only data and strings
are the address minus `0x81000000` plus `0x9308` (the pointer `0x8104a418` reads `SGI-MH` at file offset `0x53720`); initialised data, where the
templates sit, is plus `0x9310` (the template at `0x810551e8` decodes there). The three shifts are the section shifts of [prom-assets.md](prom-assets.md).

- **Network node.** Template at `0x810551e8` (36 bytes): class 5, type `0x14` (20), flags 0, version 1, revision 10, key 0, affinity 1, configuration data size `0x4c`,
  identifier length `0x15` and an identifier at `0x8104a388` which reads `110Base-TX revision 0` as stored (no terminator is counted). The size `0x4c` is the
  template's own seventh word; no routine stores it. The installer calls `0x81009198` at `0x81009280` with `a0` = `sp + 36` to build the data block there and passes
  that address as the third argument of the first AddChild, which copies `0x4c` bytes of it into the node's private data (see "Node layout" above). A failed AddChild asserts with `IP32k.c` line 1079 for this node and 1087 for the PHY node.
- **The configuration data is a six-byte address and four labels, not an empty block.** Layout of the block as `0x81009198` fills it (offsets in bytes):
  `+0x00` halfword 1, `+0x02` halfword 10, `+0x04`, `+0x08` and `+0x0c` pointers to the strings `net`, `SGI-MH` and `MACE-EC`
  (`0x8104a414`, `0x8104a418`, `0x8104a420`), `+0x10` word 0, `+0x14` to `+0x1c` the nine bytes `Ethernet` and its terminator (`0x8104a428`), `+0x24`
  word 1500 (inferred: the Ethernet payload limit), `+0x28` word 6 (inferred: the address length), `+0x2c` to `+0x31` the six address bytes, `+0x3c` and `+0x40` words 0 and
  `+0x44` byte 0. The bytes `+0x32` to `+0x3b` and `+0x45` to `+0x4b` are not written by this routine, so they carry whatever the stack held. The names of the fields
  after the first two halfwords are descriptive (inferred); the offsets, values and the pointed-to strings are what the code stores.
- **Where the address comes from.** `0x81009198` calls the wrapper `0x81002d08` (at `0x81009220`) with `a0` = block `+ 0x2c`; the wrapper calls the DS2502 reader `0x81005674` (see
  [prom-firmware-env.md](prom-firmware-env.md), "DS2502 ID chip and the Ethernet address") with `a0` unchanged. So the six bytes are the part's address bytes in the order that reader
  produces, the same bytes the `eaddr` variable is printed from (`0x81002d68`, which calls the same reader into its own buffer and formats it). The installer reads the part
  once for the node, so a later `eaddr` change does not reach the node (inferred: no code path rewrites the block after AddChild).
- **PHY node.** Template at `0x8105520c`: class 6, type `0x25` (37), flags `0x60`, version 1, revision 10, key 0, no configuration data, identifier length and
  address patched after the add. The routine at `0x810090a4` chooses the name from the PHY identifier value it is given: `0x15f41` `ICS1889-0`, `0x15f42` `ICS1890-0`,
  `0x15f43` `ICS1892-0`, `0x181440` `QS6612X-0`, `0x2005c0` `DP83840-0`, anything else the seven-digit hex of the word at `0x810601f0` followed by `-0` (format `%07x-0`). It sets the identifier length to the
  string length plus one and replaces the character at index 8 with a hex digit indexed by the byte at `0x810601ec` (inferred to be the PHY revision; the code that sets it was not followed). The driver entry of the PHY node
  is set with SetKey to `0x81020c9c`; the network node's own driver entry is not set by this routine (inferred: no call for it appears in the routine).

What a guest sees as an adapter resource list for a bus-scanned NIC is not decided by this tree: the Ethernet node's data above is firmware-provided configuration, not a resource list.

## The restart block (established)

`cpu_key_of_tree` (`0x8103a964`): the key of the first child of the root that is class 1, type 1, found once and remembered (flag
`0x81072118`, key `0x8107211c`); all ones when there is none. **Block** (`0x228` bytes): `+0` signature `0x42545352`, `+4` length,
`+8` version (halfword, 1), `+0x0a` revision (halfword, 10), `+0x0c` next block, `+0x18` processor id (the key), `+0x1c` boot status,
`+0x20` checksum, `+0x24` save-area length `0x200`. **Build** (`0x81047e80`): look the key up in the chain at the parameter block's
`+0x0c` (`0xa000100c`); none: malloc `0x228`, link at the head, return it (0 when out of memory: nothing then happens). Keep the
block's next word, clear `0x228` bytes, store signature, length, version, revision, next, save-area length, processor id and the
checksum, which is the return value of a routine that always returns 0 (`0x81047ff4`). `set_restart_flags(mask)` (`0x81047f74`) ors the
mask into the **first** block's boot status and rewrites the checksum word; the maintenance menu passes `0x40`.

## Halt-vector stubs (established)

`0x810005a4`, `0x810005d0`, `0x810005fc`, `0x81000628` and `0x81000578` are the first values of ARCS vector entries 3 (Halt), 4
(PowerDown), 5 (Restart), 6 (Reboot) and 7 (EnterInteractiveMode). Each reads the parameter block's firmware-vector pointer
(`+0x20`) and calls the routine in that vector at `+0x0c`, `+0x10`, `+0x14`, `+0x18` and `+0x1c`. After the main sequence patches
those slots ([prom-firmware-start.md](prom-firmware-start.md)) the stubs call the first stage's flash routines; before the patch they
would call themselves. Not run on a model.

## Path names

**Grammar** (inferred: read, not re-read in review): `name(n,n,n)name(n)...rest` is a keyword, an open bracket, up to three decimal or
`0x` hex numbers separated by commas (each optional), a close bracket; several such tokens; then anything. `parse_one_component`
(`0x8100f848`) splits `name(n)`: the first `(` and the first `)` after it must bound one number, else it reports no token and
leaves the text as the rest.

**Aliases** (established, strings and table at `0x81055834`): `dksc(a,b,c)` is `scsi(a)disk(b)part(c)`, `tpsc(a,b,c)` is
`scsi(a)tape(b)part(c)`, `bootp(a)` is `network(a)tftp()`; a key list shorter than the alias leaves the rest zero (inferred). The
rewritten text goes in a buffer of the format length plus the remainder plus 10 per key plus 1 byte that the caller frees (inferred).

**Device-name table** (established; 30 rows at `0x8105fb00`, each `{keyword, fewest characters, node type}`), in order:
`scsi` 4 types 12; `disk` 4, 15; `rdisk` 5, 27; `serial` 6, 19; `video` 5, 21; `keyboard` 3, 34; `pointer` 5, 33; `network` 3, 20;
`network` 3, 37; `multi` 4, 14; `tape` 4, 16; `tape` 4, 29; `line` 4, 36; `monitor` 7, 31; `eisa` 4, 10; `cdrom` 2, 17; `disk` 4, 17;
`worm` 4, 18; `par` 3, 22; `pointer` 5, 23; `key` 3, 24; `audio` 5, 25; `fdisk` 2, 28; `modem` 5, 30; `printer` 5, 32; `dti` 3, 13;
`pci` 3, 38; `term` 4, 35; `other` 5, 26; `other` 4, 40. (Each row is `keyword`, the minimum token length, then the node type.)

**Finding the component** (`0x8100f9c0`, recursive over the tree; inferred): with type `0x29` (the whole path) the next token is parsed and each
row whose keyword begins the token and whose minimum length the token meets is tried by searching the node's children for that type and
the token's number as key, with the text after the token. The first hit is returned. When no row matched, the unconsumed text is
saved (`0x81060c00`) and the node itself is the answer; when rows matched but none found its node the search goes on through the children
and the peers.

**`resolve_path_and_driver(path, entry)`** (`0x8100fba8`; inferred). A path starting with the keyword `mem` or `null` (the two keywords
of `0x81055810`) goes to that keyword's routine, which makes its own component; a positive answer is an error. Otherwise the
path goes through the alias rewrite and the component search from the root (none: 13). A node with no driver word: a controller (class
5) is replaced by its first child that has a driver or is not a controller (13 when none). Entry fields: the key is the node's key; when the node's
parent's parent is a SCSI adapter (type 12) the unit is that adapter's key and the key is the parent's, otherwise the unit is the
parent's key; the partition is 0. The text left over is parsed again: a token of at least 4 characters that begins `partition` sets
the partition; `bootp` becomes `tftp`; `console(0)` or `console(1)` sets the console-in or console-out bit of the mode (another number: 7);
any other token naming a registered device name with key 0 sets the filesystem driver (key not 0: 7). Whatever text remains becomes the
file name (a private copy). Finally the component and driver are set. `GetComponent` is the alias rewrite and the search, freeing the
rewritten path.

**Registered device names** (inferred): private vector 5 (`0x8100ff1c`) mallocs a 32-byte node `{routine, mask, 16-byte name, next}` (16 is out of memory, 12 a name over 16
characters), put at the head of the list (`0x81060c10`); vector 6 removes a name (7 if absent). `init_filesystem_drivers` empties the
list and calls each filesystem's registration routine (disk volume header, network file transfer, tape volume). When an open has
a file name but no filesystem, the node's type selects a probe mask (types 15, 17, 18, 27: `0x8b`; 16, 29: `0x24`; 20, 37: `0x50`; 28:
`0x21`; others `7`) and each registered filesystem whose mask shares a bit probes the entry; the first to answer 0 becomes the
filesystem driver (7 when none).

## I/O entries and the file table

**File entry** (inferred): 100 bytes of words, cleared, from the heap: `+0x00` operation, `+0x04` key, `+0x08` partition, `+0x0c` buffer,
`+0x10` count, `+0x14` and `+0x18` position (high and low words), `+0x1c` block number, `+0x20` error, `+0x24` unit, `+0x2c` mode
flags, `+0x30` driver entry, `+0x34` node, `+0x38` the operation word handed to a filesystem driver, `+0x3c` to `+0x48` copies
of node, driver, entry and file name made after a successful open, `+0x58` filesystem driver, `+0x5c` file name, `+0x60` the table slot.
**The table** is 20 words at `0x81061790` (the clear routine `0x81016e3c` clears `0x50` bytes there; established); a
descriptor is the slot number, and a number of 20 or more is invalid. An allocation takes the first empty slot; a full table
returns 0.

**Driver protocol** (established for the operations the serial driver implements): the device's driver is one routine called as
`driver(node, entry)` with the operation at `+0x00`: 0 init, 1 open, 2 close, 3 read, 4 write, 5 directory entry, 6 read status, 7
poll, 10 mount, `0x10` ioctl, `0x11` file information. It returns 0 or non-zero and puts an error code at `+0x20`. A filesystem driver
is `fs(&entry+0x38)` with the operation at that word: 0 probe, 1 open, 2 close, 3 read, 4 write, 5 directory entry, 6 read status, 7
file information (inferred). Mode bits (inferred): 1 read, 2 write, 4 do not wait, 8 the wait loops poll this driver, `0x20` block
device, `0x40` output device, `0x80` terminal, `0x100` create, `0x200` supersede, `0x400` directory, `0x800` and `0x1000` the path
named `console(0)` and `console(1)`. Error codes seen (inferred): 2 access denied, 4 bad descriptor, 7 invalid, 8 I/O error, 9 is a directory,
10 too many files, 12 name too long, 13 no such device, 16 out of memory, 18 not a directory, 20 no such device or address.

**Open(path, mode, &fd)** (`0x8100e900`; the opening checks were re-read, established): `*fd` is set to -1; a null path gives 7; no free
slot or no memory gives 10; the path resolver's errors follow; a path with a console keyword whose node lacks the console flags (`0x18`)
gives 7; a node with no driver word or with the Failed flag gives 13. The mode (0 to 8, else 7) needs the node's input flag (`0x20`)
or output flag (`0x40`) or both, and sets bits `0x001` (0, read, input), `0x002` (1, write, output), `0x003` (2, both), `0x102` (3,
output), `0x103` (4, both), `0x202` (5, output), `0x203` (6, both); modes 7 and 8 add `0x401` and `0x502` (inferred). A refused mode
gives 2. The rest (the node type adding mode bits, the filesystem probe and open, the success path) is inferred.

**Read, Write, Close, Seek, GetReadStatus, GetDirectoryEntry, Mount, GetFileInformation, SetFileInformation** (inferred, not re-read): Read
and Write call the driver once with the whole count for a non-block device and use whole 512-byte blocks (a bounce buffer for an
unaligned read) for a block device; Write on a block device at an unaligned position prints `offset not on block boundry` and
fails with 8. Close closes the filesystem driver and the driver with operation 2. Seek takes mode 0 (set) or 1 (add), else 7.
GetReadStatus asks with operation 6. Mount resolves the path in a temporary entry and calls the driver with operation 10.
GetFileInformation sets the count to `0x44` and asks with operation `0x11`. SetFileInformation only runs the idle poll and returns 7.
`GetEnvironmentVariable` and `SetEnvironmentVariable` call the environment in mode 0 ([prom-firmware-env.md](prom-firmware-env.md)).
GetTime fills the time structure (`0x81060be0`) from the RTC.

**`GetSystemId`** and `init_system_id` (`0x8100f324`; established): store `SGI` and a zero byte at `0x81060bf0` and zero eight bytes from
`0x81060bf8`; when `eaddr` is set, store its characters 6, 7, 9, 10, 12, 13, 15 and 16 **one after the other at the same byte**
(`0x81060bf8`), so that byte ends as the last digit and the other seven stay zero. Eight stores to one address.

**`device_ioctl(fd, request, arg)`** (private vector entry 0, `0x81016ebc`; established): -1 for a descriptor that is not open. `0x6601`
sets (nonzero argument) or clears the no-wait bit (`0x4` of the mode word); `0x7409` stores whether the node's type is `0x15` (display) at
`*arg` (the routine that asks it, used by the console code, therefore answers "is it the display", not "is it a terminal"); `0x740c`
stores whether the node is a terminal (types serial `0x13`, line `0x24`, display `0x15`, keyboard `0x22`, pointer `0x21`; inferred
for the type set); `0x740a` stores `arg` at `0x81061788` and returns the old value; `0x740b` stores whether `arg` is 0 at `0x81061824`
and returns the old value; any other request goes to the driver with operation `0x10`, the request at `+0x0c` and `arg` at `+0x10`.
**`idle_poll`** (`0x81016fe0`, inferred): counts the call (`0x810617fc`), runs the timeout check on every 16th, the RTC power-request poll
every time, gives each open file with the poll bit operation 7, then runs every pending signal handler. Close-stale-descriptors
closes every descriptor that is not a terminal (all 20 slots). `alloc_io_buffers` mallocs 1 KiB for DMA (`out of io buffers`
through the panic routine when none).

## Unknown

- The role of the three tag-0 install records and of the third word of each record.
- What reads the two control-request variables at `0x81061788` and `0x81061824`.
- Whether the second copy of the root and CPU builders (`IP32.c` strings, `0x81023664`) is dead; see [prom-software.md](prom-software.md).

## Review (2026-11-23)

The text came from a differential rebuild study (request traces of a QEMU model run and comparisons of stock routines run under an
instruction-level emulator on generated inputs) and was reviewed independently of its author. The reviewer re-read from the 4.18
instructions: the install-record table (eight tag-1 routines in order, three tag-0 records), the node layout and AddChild (the
parameter-block version and revision halfwords, the `0x38` allocation, the `0x24`-byte copy, the identifier length and address, the
data pointer, the driver word through SetKey), the serial installer's two components, the alias strings and table, the 30-row
device-name table in full, the restart block (signature, size, fields, chain head, the first-block flag routine and its return),
the halt stubs and their vector offsets, Open's argument checks and its mode table (modes 0 to 6), the system-id stores, `device_ioctl`'s
request codes and stores, the file table size and the `0x400` buffer. About twenty claims were checked: none was wrong.

Corrections and regrades: the module map's names are not used where they mislead (`SetKey` stores the driver entry; the
"is it a terminal" query answers whether the node is the display); results shown only in a model trace or an emulator run are now graded
from the code or marked model behaviour. The author's replay-fixture names and counts, the list of what the rebuild does differently
and the request-number first-run log were dropped. Not re-read, so graded inferred: the path grammar and the component search, the
resolver, the registered device names, the file-entry layout, the mode and error code lists, Read, Write, Close, Seek and the other
I/O entries, DeleteComponent and the searches, the board's identifier strings and cache keys, and the idle poll's body. Open items
are in [questions/ip32-prom-firmware.md](../../questions/ip32-prom-firmware.md).
