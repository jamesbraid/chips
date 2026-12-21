# IP35 PROM 6.210: the node identity fallback, the LastModule lookup and the CPU count (read for the Fuel)

Three start-up paths of the shared IP35 PROM that decide what a single-node machine such as the Fuel prints and numbers when its
controller or its flash log gives no answer: the node identity ("Hub NIC") fallback, the stored `LastModule` lookup that
supplies a board record's module number, and the base I/O monitor's CPU count.

Method: Capstone disassembly of the IP35 PROM 6.210 (built Aug 26 2004; unpacked segment sha256
`554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`, address = `0x1fc00000` plus the segment offset) and of the
base I/O ELF it carries (gzip stream at segment offset `0x8bbb0`, inflated sha256
`f903b3ce33b86c286f168ba43395f36a0073c24b1d4e703adce240f683b8c2d7`, address = `0xc000000013000000` plus the file offset; the
file addresses are written `0x130exxxx` below). Each routine was read as far as the range says. Nothing was run. The 6.211
image is not in this checkout's root, so none of this is re-read there. Component and board record offsets agree with the
public Linux header `arch/mips/include/asm/sn/klconfig.h` (mainline `db2ddb871435`): board record module number at `+0x0e`,
board type at `+5`, component type at `+0`, flags at `+2`, physical id at `+0x18`, virtual id at `+0x1c`, component type 1 is
the CPU and 2 the Hub.

## 1. The stored `LastModule` and the module number of a node board

- **Established: two writers fill the module number of a type `0x11` board record from the stored variable.** The record
  builder `0x1fc4f068` (already on [the module id page](prom-module-ids.md)) and a second routine at `0x1fc51ba8` (called
  at `0x1fc5a0d8`) each call the environment lookup `0x1fc697ec` with the key `LastModule` and the fallback text `0`
  (`0x1fc4f114`; `0x1fc51bd8`), convert the text with the decimal reader `0x1fc67518` and store the 16-bit result at record
  offset `+0x0e` (`0x1fc4f128`; `0x1fc51bec`). The second routine takes the NASID from bits 40:33 of the record's address
  (`0x1fc51bbc`, `0x1fc51bc4`). The key text is at `0x1fc6f738` and the fallback `0` at `0x1fc6fd48`.
- **Established: what the lookup does with no log.** `0x1fc697ec` calls the setting reader `0x1fc3336c` with flags 0. With
  flag bit 3 clear the reader chooses the log window by NASID (the local window `0x900000001a000000` or the remote one
  `0x900000003a000000 + (nasid << 33)`; [the reset page](../../../platforms/decode-reset-and-kseg1.md) has that choice) and calls `0x1fc1364c`
  (`0x1fc333bc` to `0x1fc3343c`). That routine reads the two 28-byte log headers with `0x1fc1320c` (`0x1fc13690`,
  `0x1fc136a8`); a negative read status is returned as it is (`0x1fc136d4`). If neither header holds the magic `0x504c4f49`
  at `+0x10` (compares at `0x1fc136c0` to `0x1fc136cc`), it returns -2 (`0x1fc136d0`). The reader returns -2 unchanged
  when the flags request neither a create nor a message (`0x1fc334c0` to `0x1fc33564`), so `LastModule` is not found.
  `0x1fc697ec` takes any negative result as "not set" (`0x1fc69828`), copies the fallback text and returns 0
  (`0x1fc69890` to `0x1fc698b4`). A blank or never-written log therefore gives the module number 0, not an error. The log
  layout and the create path are in [the environment page](prom-environment.md).
- **Established (agrees with the module id page): a module number of 0 stops the boot** in the base I/O monitor's position
  check with the "Some module(s) did not have their rack and bay position information assigned" banner. So a node that
  cannot read the controller and has a blank PROM log ends there. A value written by the controller path, or a nonzero
  `LastModule` in the log, avoids it.
- **Unknown:** the value `LastModule` holds on a shipped Fuel, and whether any shipped software writes it before the first
  boot. No flash log of a Fuel is held. A flash read-back of the Fuel log blocks (offsets `0x9e0000` and `0x9f0000` of the
  16 MiB flash, per the environment page) would settle it.

## 2. The node identity ("Hub NIC") and its fallback

- **Established: where it is read.** `0x1fc6a528` prints "before reading NIC" and calls `0x1fc65f14(local nasid, &value)`.
  That routine first looks up the variable `OverrideNIC` (key text at `0x1fc844b8`) and, if it is set, converts the text with
  `0x1fc683b8` and returns it (`0x1fc65f2c` to `0x1fc65f84`). Otherwise it addresses the local controller (`0x0ffff000`,
  `0x1fc65fc4`), sends function 6 request code 4 (`0x1fc65fe0` to `0x1fc65ff0`), parses a one-argument reply into a buffer
  (`0x1fc66064`), takes its length with `0x1fc675a0` and converts it to a 64-bit number with `0x1fc42e30` (`0x1fc66090`); the
  reply argument is text (**inferred** from the length call and the conversion; the parser call was not traced further). Request code 4 is the controller's
  serial-number request in the public header (see [the host link page](../../../devices/l1/host-link.md)); that the value is the
  node's identity chip number is **inferred** from the PROM's own label "Hub NIC".
- **Established: the fallback.** If the routine fails (a nonzero return), or the value is 0 or all ones (`0x1fc6a544` to
  `0x1fc6a554`), the PROM prints "*** Hub NIC broken; " and then:
  - if bit 1 of a stored word (read at `0x1fc6a564`) is clear and the base I/O's candidate value (stack `+0x48`) is nonzero,
    it uses that value and prints "using BaseIO nic";
  - otherwise it calls `0x1fc6b73c`, stores its result and prints "no BaseIO, using random value". The first twelve
    instructions of that routine read the real-time counter (`0x9200000001030100`) and the divider word
    (`0x9200000001604200`); the rest was not read, so the formula is not known.
  It then prints "Hub NIC: 0x%lx" and looks up `GlobalMaster` (`0x1fc6a5a4` to `0x1fc6a5c4`).
- **Unknown:** the stored word tested at `0x1fc6a564`, where the base I/O candidate at stack `+0x48` comes from, and what the
  value feeds. The text says a node identity is replaced by the base I/O's when the node's own is unusable.

## 3. How the base I/O monitor counts CPUs

The routine at `0x130e07ec` (it contains the node-table build described on [the NASID page](../../../platforms/ip35/nasid-numbering.md)) takes a
pointer to a structure whose 16-bit node list starts at `+0x80` (a `-1` ends it) and a node count. Per node it finds the
node's type `0x11` board record (`0x130e1a20`, type `0x11` set at `0x130e0a24`) and walks its components (count at
`+0x17`, pointers from `+0x24`; `0x130e0abc` to `0x130e0b24`):

| Component | What the routine does | Read at |
|---|---|---|
| type 1 (CPU) with flags bit 0 set | marks its physical-id slot (0 to 3) as enabled | `0x130e0b34`, `0x130e0af0` to `0x130e0b10` |
| type 1 with flags bit 0 clear | marks the slot as disabled | `0x130e0af4` to `0x130e0b08`, `0x130e0b54` |
| type 2 (Hub) | stores the node's loop index at `+0x1c` | `0x130e0b40` to `0x130e0b48` |

The four slots of each node are then taken in order. An enabled slot stores a running count at its component's `+0x1c`
(the CPU's virtual id) and increments the count printed first (`0x130e0b5c` to `0x130e0b74`); a disabled one numbers a
second counter that is not printed (`0x130e0b78` to `0x130e0b8c`). The routine then prints "%d CPUs on %d nodes found."
with the first counter and the node count it was given (`0x130e0bc8` to `0x130e0bec`, text at `0x130eeed0`). So the printed
CPU count is the number of enabled type 1 components found; a count of zero means no board had one. All of this is
**established** for the routine and its counters; the early part that builds and validates the node list
(`0x130e082c` to `0x130e095c`) was read only as far as the nasid page already describes.

Not a CPU enable: the doubleword stores at `0x1fc66164` to `0x1fc66228` to `0x9000000030000000 + (node << 33)` are the DDR
initialisation commands ([memory bring-up](prom-memory-bringup.md), step 6). No CPU grant is written there.

## Sources

- IP35 PROM 6.210 outer segment: `0x1fc3336c`, `0x1fc4f068` to `0x1fc4f13c`, `0x1fc51ba8` to `0x1fc51bf8`, `0x1fc65f14` to
  `0x1fc660a4`, `0x1fc67518`, `0x1fc697ec` to `0x1fc698d8`, `0x1fc6a4e0` to `0x1fc6a5c8`, `0x1fc6b73c`, `0x1fc1364c` to
  `0x1fc13718`. Base I/O ELF `0x130e07ec` to `0x130e0c20`.
- Linux mainline `arch/mips/include/asm/sn/klconfig.h` at `db2ddb871435` (record layout, component type numbers).
