# Xbow (Crossbow)

Mode: **spec-backed** (see [references/documents/specs.md](../../references/documents/specs.md): Crossbow ASIC Specification, revision 12.0; its
register map is transcribed in `references/documents/specs/crossbow-asic-specification-rev12.0.registers.md`). Every fact
below was first read from the IRIX 6.5.30 objects `xbow.o` (IP27, IP30 and IP35 boot directories), the error-save
routines of the IP27 and IP35 `kernel.o`, and the IP27, IP30, IP35 and I/O-board PROM images. The specification is
compared afterwards (section "Against the published specification") and never supplies a fact.
Census: [census/](census/census.md) (`census.tsv`, `fields.tsv`, `context.tsv`, `census-sites.tsv`,
`census-windows.tsv`), config [`tools/configs/xbow.json`](../../tools/configs/xbow.json), header
[`generated/c/xbow.h`](../../generated/c/xbow.h).

The crossbar is widget 0 of the XIO fabric. Its ports are numbered 8 to 15 ("links"; widgets 1 to 7 are not ports).
**Every register access in every scanned routine is a 32-bit `lw` or `sw` at the slot offset plus 4**: the registers
are 8-byte slots with the data in the low (big-endian second) word, so the identification word is read at `+0x4`
(established: census widths are 4 and halves 4 on every row; no routine uses `ld`, `sd` or a partial-word
instruction on an Xbow register). This page names a register by its 8-byte slot; add 4 for the address the code uses.
The link registers are a family: link 8 + n is at slot + 0x40 * n, n = 0 to 7 (established: every accessor builds
`(port & 7) << 6` and adds it). The scan does not follow that index, so the census lists link 8 and link 9 and
marks the rest as indexed.

## What identifies the chip (established, `xbow_attach` in `xbow.o`, read in full)

- `xbow_attach` maps 768 (0x300) bytes at widget offset 0 through `xtalk_piotrans_addr`; the slot map ends at 0x2ff.
  It reads the identification word and forms `revision | (part << 4)` from bits 31:28 and 27:12. For a value below 2
  it prints a down-revision message (the `DOWNREV` string and "Crossbow ASIC: rev ... (code=...)"). The code
  compares with 1, 3, 4, 5, 0xd0001 and 0xd0002 and labels the last two "Xbridge 1.0" and "Xbridge 2.0", but those
  arms sit behind the below-2 test, and 0xd0001 and 0xd0002 are not below 2, so no value reaches them: they are
  dead code (established arithmetic; why the table is there is unknown). Nothing rejects a value: attach continues for every part and revision.
- `is_xbox_config` (IP27 `kernel.o`) reads the identification word of widget 0 at a node's window and returns 1 when
  the part field (bits 27:12) is 0, behind a global flag (established).
- Part 0xd100 is the only other part the crossbar helpers read from the chip (see "PXBOW"). `xbow_get_bridge_pointers`
  compares 0xd000, 0xd100, 0xc002 and 0xd002, but with the part number held in a widget's info record, not read from
  a register; it touches no Xbow register.
- Revision code 1 (name 1.0) is shipped silicon that IRIX regards as down-revision. The attach routine warns for any value below code 2, and the 6.5.7 source comment beside that warning says such parts are not good. Established (IRIX 6.5.7 source; the 6.5.30 object carries the matching DOWNREV string).
- Lineage of the code-5 additions. The XBridge ASIC Specification rev 0.5 says the reset fences, the resource lock register and the widget 0 watchdog timers "were made to Crossbow 2.0" for dual-host support and carried into the XBridge (printed p. 57), and that the XBridge's internal crossbar has no changes from the revision 2.0 Crossbow source tree (printed p. 43; the OCR page header for it is missing). Linux and IRIX map revision code 5 to 2.0. Rated inferred for a Crossbow of code 5: it links the code to the XBridge text by the version name only; the Octane2 reading in [family.md section 4](family.md#4-register-map) is the measurement.

### Measured on an Octane2

One 32-bit read at the Crossbow widget-0 identification address (physical `0x10000004`, uncached, PROM monitor, 2026-09-28) on the owner's Octane2 returned `0x50000001`: revision code 5 in bits 31:28, with the Crossbow reported by `hinv` as revision 1.4. **established** for that board at PROM time; it does not define every Crossbow revision label. Another published Octane (250 MHz, board `030-0887-005`) reports Crossbow 1.2, and the OpenBSD Octane capture reports numeric revisions 4 (Crossbow), 4 (HEART) and 3 (Bridge). The mapping from the numeric revision to the dotted label is therefore taken only where a read and a label pair on one machine.

The same board and session read the rest of widget 0 and all eight link sets. Each value is one 32-bit read at slot + 4 from the PROM
monitor after the firmware had initialised the machine (physical `0x10000000` plus the slot), so none is a power-on value.
The values are copied from the measurement tables of the QEMU manual page for this chip; the raw console dumps are not held in this
repository (rating: established for that board after firmware, second-hand).

| Slot | Value | Reading |
|---|---|---|
| `0x08` status | `0x200` | bits 9:6 hold 8, the port the read came from (HEART's); no error bit. Bits 9:6 are reserved in the Crossbow specification, so this is the XBridge field of [family.md](family.md#4-register-map) on a code-5 chip, inferred: one read cannot tell a constant 8 from the requester's port |
| `0x10`, `0x18`, `0x40` | 0, 0, 0 | nothing logged |
| `0x20` control | `0x24` | bits 5 and 2 enabled, as `xbow_attach` writes it |
| `0x28` packet time-out | `0xfffff` | the specification default |
| `0x30`, `0x38` interrupt destination | `0x3a080000`, `0x80` | vector 58, target widget 8, address `0x80`: HEART's interrupt packet register and the vector HEART gives widget 0's errors ([HEART page](../heart/README.md#interrupt-vectors-established-names-from-the-monitor-table-at-0x48858)) |
| `0x48` LLP control | `0x03ff1810` | the specification default |
| `0x58` arbitration reload | 2 | the specification default |
| `0x60`, `0x68` performance counters | `0x800000`, `0x800000` | bit 23 set, select and count zero. Bit 23 is reserved in the specification; whether it is set at reset or by the PROM is unknown |
| `0x70` NIC | 2 | the specification default (data-valid set), so the register is present on this chip |
| `0x78` fence | `0xf7` | see [family.md](family.md#4-register-map) |

Link sets (link status `+0x10`, auxiliary status `+0x38`, link control `+0x08`), and what the board holds at each port from its IRIX hardware
graph and the identification reads:

| Link | Fitted | Status | Auxiliary | Control |
|---|---|---|---|---|
| 8 | HEART | `0x80000000` | `0x20` | `0x001301e2` |
| 9 | none | `0x20` | `0x50` | `0x80080000` |
| 10 | none | `0xb0` | `0xd9000050` | `0x80080000` |
| 11 | graphics (V12) | `0x80000000` | `0x20` | `0x001301e2` |
| 12 | none | `0xb0` | `0x22000050` | `0x80080000` |
| 13 | none | `0xb0` | `0x31000050` | `0x80080000` |
| 14 | none | `0xb0` | `0x6c000050` | `0x80080000` |
| 15 | Bridge | `0x80000000` | `0x30` | `0x000f01e2` |

Decoded with the field tables below: fitted links are alive with no error, widget present (auxiliary bit 5) and a 16-bit link (bit 4 clear)
except the Bridge's, which is 8-bit (bit 4 set) though no control word forces it. Empty ports show failure mode (bit 6), maximum
transmitter retry (status bit 5) and width bit 4 set; ports 10 and 12 to 14 also show receiver errors (status bit 4), receive counter
overflow (bit 7) and nonzero receive counts in auxiliary 31:24, and port 9 shows none. The fitted links read widget credit 4, 4 and 3
and the empty ones the default 2. The fitted links' control words have interrupt enables 17, 16, 8, 7, 6, 5 and 1 set, which is not what
the IRIX kernel's attach routine writes (it sets 17, 16, 5, 3, 1 and 0 and clears 8, 7, 6 and 4). Whether the PROM set these words and no kernel had
attached yet, or the chip ignores the kernel's write, is unknown; a read of link control before and after a kernel attach would settle it. Empty-port receiver errors on four of five ports are unexplained.

## Register inventory

The census reaches 33 register rows (one per slot and per whether the access is indexed: offsets 0x0 to 0x58, and
link 8 and link 9 for the link family) plus two rows read only on the PXBOW path. The generated register table
[registers.md](registers.md) also lists the slots `0x80` to `0xb8` (reset fences, shown as reserved), link 9 rows `0x148`, `0x150`,
`0x168` and `0x178`, and the link 10 and link 11 arbitration-upper rows `0x198` and `0x1d8` (the IP35 PROM reads those
last two); the census above does not. The generated tables carry accessor routine names that are driver routines for this
chip, not register-accessor names, so the graded table below is written by hand from the census rows and the routines
read. It does not reach: the performance counters (reached through stored pointers, read by hand below), the
input-buffer flush registers and the NIC register.

The input buffer flush register (`0x100 + 0x40 * n`) is still not reached. In `census/fields.tsv` the `0x0` rows "mask 2:0" and "shift 6" from `0xc00000001fc44dfc` (IP27 PROM) follow a load in a call's delay slot into the value in `$2` after the call, which the callee at `0xc00000001fc44c94` (not read) may overwrite; whether they isolate fields of the identification word is unknown. The rows at `0x80` to
`0xb8` are one PROM routine writing `0xff` to each reserved word in turn and reading it back (IP35 PROM, `0xc00000001fc01b44`
to `0xc00000001fc01b80`, read in full), inside the branch that follows a part-number test of `0xd000`, `0xd100` or 0.

### Graded register table

Access and width are what the instructions do (established wherever a site exists). The grade is of the role and
fields: **E** established (the routine that uses it read in full, or an arithmetic the code performs), **I** inferred,
**U** unknown. **Established** are as in [AGENTS.md](../../AGENTS.md), and so is **inferred**. Link registers repeat at + 0x40 per link. Names are the specification's, applied after the reading.

| slot | register | width | access seen | who touches it (`xbow.o` routine unless stated) | what the code does | grade |
|---|---|---:|---|---|---|---|
| `0x0` | identification | 4 | r | `xbow_attach`, `xbow_widget_present`, `xbow_error_handler`, `is_xbox_config` (`kernel.o`), PROM present tests | bits 31:28 revision, 27:12 part, 11:1 manufacturer (the PXBOW test requires 0) | established |
| `0x8` | widget 0 status | 4 | r | `xbow_error_handler`, `idbg_xbowregs`, `save_xbow_err` (`kernel.o` and PROMs) | printed and saved raw; the IP30 PROM interrupt routine tests `& 0xff800000` and bits 5 and 2 | established |
| `0x10` | error upper address | 4 | r | `xbow_errintr_handler`, `xbow_error_handler`, `save_xbow_err` | low 16 bits are address bits 47:32 of a 48-bit address | established |
| `0x18` | error lower address | 4 | r | same | address bits 31:0 | established |
| `0x20` | widget 0 control | 4 | rw | `xbow_attach` writes 0x24; `xbow_errintr_handler` ANDs it with status; `idbg_xbowregs` | 0x24 sets bits 5 and 2 | established |
| `0x28` | packet time-out | 4 | r | `idbg_xbowregs` only | printed; the kernel never writes it | inferred |
| `0x30` | interrupt destination upper | 4 | rw | `xbow_intr_preset` writes; `idbg_xbowregs` reads | `(vector << 24) \| (target << 16 & 0xf0000) \| (address >> 32 & 0xffff)` | established |
| `0x38` | interrupt destination lower | 4 | rw | `xbow_intr_preset` writes; `idbg_xbowregs` reads | address bits 31:0 | established |
| `0x40` | error command word | 4 | rw | `xbow_errintr_handler` reads then writes 0; `xbow_error_handler`; `save_xbow_err`; IP30 PROM interrupt routine | bits 27:24 (source) compared with the port number; bits 31:28 hold the destination widget the packet named, the illegal one for an illegal-destination error (specification pp. 85 to 86; the kernel never reads them); the write of 0 re-arms the capture | established |
| `0x48` | LLP control | 4 | r | `idbg_xbowregs` only | printed | inferred |
| `0x50` | widget 0 status, read-and-clear alias | 4 | r | `xbow_errintr_handler` | read once per interrupt; bits 0, 2, 5 and 31:24 tested | established |
| `0x58` | arbitration reload | 4 | r | `idbg_xbowregs` only | printed | inferred |
| `0x60` | performance counter A | 4 | rw | `xbow_update_perf_counters`, `xbow_enable_perf_counter`, through a pointer to slot + 4 that `xbow_attach` stores | bits 19:0 count (mask 0xfffff), bits 22:20 link select | established |
| `0x68` | performance counter B | 4 | rw | same, second pointer | same | established |
| `0x70` | NIC | - | none | no scanned routine | none; see the reset section | established for the register's presence and value 2 after firmware on one Octane2 ([measured](#measured-on-an-octane2)); role unknown, and the specification says its controller does not work |
| `0x100` + `0x40` per link (`0x100` link 8 up to `0x2c0` link 15) | link input buffer flush | - | r | no held routine reaches it | a read marks every entry in that link's input buffer and its response is held until those packets have been delivered to their targets; the value read is 0 when the flush finished, 1 when another link's flush is already in progress and this one was refused (retry later); only one flush runs at a time | established (Crossbow ASIC specification rev 12.0, sections 3.1.2 and 3.3.1, printed pp. 70, 71 and 77, and the register map, p. 74); no shipped software is seen using it; how long the read is held is not stated (unknown, settled by timing a flush read on a loaded crossbar) |
| `0x108` | link control | 4 | rw | `xbow_attach`, `xbow_errintr_handler`, `xbow_enable_perf_counter`, `xbow_reset_link`; PROM link reset | see the entry below | established |
| `0x110` | link status | 4 | r | `xbow_link_alive`, `xbow_reset_link`, `xbow_error_handler`, PROM tests | bit 31 is "alive" | established |
| `0x118` | link arbitration upper | 4 | rw | `xbow_prio_bw_alloc`; PROM link reset writes 0 | four 8-bit lanes with a 5-bit count at the bottom of each, sources 8 to 11 | established |
| `0x120` | link arbitration lower | 4 | rw | same | same lanes, sources 12 to 15 | established |
| `0x128` | link status, read-and-clear alias | 4 | r | `xbow_errintr_handler`, `xbow_update_llp_status`, PROM link reset | read to consume errors; bit 31 and the error bits tested | established |
| `0x130` | link reset | 4 | w | `xbow_reset_link`; IP27, IP30 and I/O-board PROM routines (the IP35 PROM does not write it); the IMPACT driver's direct fallback | the kernel and PROMs write 0, the IMPACT fallback writes 1, so the value is not decoded (inferred); what the widget sees is unknown, see `devices/xbow/family.md` "Link reset: who issues it" | established (register and issuers) |
| `0x138` | link auxiliary status | 4 | r | `xbow_widget_present`, `xbow_update_llp_status`, `xbow_error_handler`, PROM tests | bit 5 "widget present"; bits 31:24 and 23:16 summed as two byte counters | established |

Totals: 23 register kinds (15 common, 8 per link; 79 slots with the link family at eight links), graded **17
established, 3 inferred, 2 established (error command word, input buffer flush), 1 unknown (NIC)**. The code-5
reset fences and resource lock are not in the 23: they sit in slots the census counts as reserved, and the next table
holds them.

### Code-5 reset fences and resource lock (slots `0x78` to `0xc8`)

The Crossbow ASIC Specification rev 12.0 reserves `0x78` to `0xf8`. The XBridge ASIC Specification rev 0.5 (printed pp. 27, 28,
57, 81 and 82) gives the block and says it was added to Crossbow 2.0, which Linux and IRIX name revision code 5. The graded
table above is for the common map and leaves these slots out. Software reaches each as a 32-bit access at slot + 4, as for every
other register.

| slot | register | width | access seen | who touches it | what it does | grade |
|---|---|---:|---|---|---|---|
| `0x78` | widget 0 reset fence | 4 | r, w | IP30 PROM graphics-board reset routine (`0xbfc48dec`): read, clear one bit, write back | bit n set means widget 0 accepts a warm reset from port 8 + n; the routine clears the graphics port's bit | established for the access; the bit meaning is the XBridge specification's text (established there), inferred for a Crossbow |
| `0x80` to `0xb8` (stride 8) | link 8 to F reset fence | 4 | r, w | same IP30 routine (read, clear one bit, write back, for each live link other than the graphics port); IP35 PROM `0xc00000001fc01b38` to `0xc00000001fc01b80` writes `0xff` to each of the eight and reads each back with the value dropped | the same mask, per destination link | established for the access (both routines read in full); inferred meaning for a Crossbow |
| `0xc0` | resource lock | 4 | r, w | SN2 PROM `io_llp_setup` (writes status bits 9:6, reads back until equal) | 8-bit value (bits 31:8 reserved), written only while it reads 0; any other write is ignored | established for the access; behaviour established as the XBridge specification's text (p. 82), inferred for a Crossbow |
| `0xc8` | resource lock clear | 4 | r, w | SN2 PROM (write 1, read back, value dropped) | any write sets the lock to 0; a read returns the lock value, as at `0xc0` | same as `0xc0` |

Fence bits 31:8 are reserved. The reset value is `0xff` in each fence and 0 in the lock (XBridge specification pp. 27, 28 and 82; see
[Reset expectations](#reset-expectations)). A fence is not read back as anything but its own bits: the IP35 PROM's read-back is
discarded, so only the IP30 PROM's read-modify-write depends on what a fence returns. Before revision code 5 the block is
reserved in the Crossbow specification, so an access is a register access error (inferred for those chips: the XBridge text
says earlier Crossbows propagated every warm reset, not that the registers were absent).

### Registers whose use is established by reading the code

- `0x20` control (`xbow_attach`, `xbow.o`, offset 0x220): the constant 36 (0x24) is stored to the low word after the
  interrupt is connected and before the port loop. It sets bits 5 and 2 and nothing else (established). Reset value:
  0, every enable clear (established, specification p. 90: "all defaults 0", the same default the reset table gives for
  every field not named). No routine reads the register before writing it (only `xbow_errintr_handler` and
  `idbg_xbowregs` read it afterwards), so no binary confirms it.
- `0x30` and `0x38` (`xbow_intr_preset`, `xbow.o`, offset 0x9b0, read in full): `xbow_setwidint` takes a target, a
  vector and a 64-bit address from the interrupt object (`xtalk_intr_target_get`, `xtalk_intr_vector_get`,
  `xtalk_intr_addr_get`) and calls `xbow_intr_preset`.
  `xbow_intr_preset` writes `(vector << 24) & 0xff000000 | (target << 16) & 0xf0000 | (address >> 32) & 0xffff` to `+0x34` and the low 32 bits of the address to `+0x3c` (established). The values come
  from the interrupt layer at run time, so none is in `xbow.o` (see the vector question below). The handler it is
  connected to is `xbow_errintr_handler`.
- `0x50` status, read-and-clear (`xbow_errintr_handler`, `xbow.o`, offset 0xd1c, register traffic read in full): on
  entry it reads control (`+0x24`), the clear alias (`+0x54`), error command (`+0x44`), error upper (`+0x14`) and
  error lower (`+0x1c`), then writes 0 to `+0x44` at once (established). It forms the 48-bit address
  `(upper & 0xffff) << 32 | lower` and the source number `(command >> 24) & 0xf`, and compares that number with the
  port it is examining. In the clear-alias value it tests bits 0, 2 and 5 (the strings the object carries are
  "Multiple Error", "XIO Error" and "Register Access Error"), bit `24 + (port & 7)` for each link's request, and
  `(control & status) & 0x800000` for widget 0 (established). For a widget 0 error (bits 0, 2, 5) the routine prints
  raw register values (status, control, command, upper, lower) and counts; it does not pass the captured command or
  address to the error layer (established: no call follows on that path). For a link error with the illegal
  destination bit, when the command's source number equals the port, it calls `xbow_error_handler` with the address
  (established).
- `0x108` link control (`xbow_attach`, `xbow.o`, loop at offset 0x1ec to 0x27c, read in full): for each port 8 to 15
  whose link is alive (`xbow_link_alive`) and whose widget is present (`xbow_widget_present`) it replaces the control
  word by `(old & 0xfffffe2f) | 0x3002b`: it clears bits 8, 7, 6 and 4 and sets bits 17, 16, 5, 3, 1 and 0
  (established arithmetic). `xbow_enable_perf_counter` replaces bits 29:28 with the mode (0, 1 or 2; the range test
  rejects 3 and negative values). `xbow_enable_perf_counter` returns -1 when a1 is outside 8 to 15, a2 is outside
  0 to 2 or a3 is outside 0 and 1 (checked before the lock). Under the lock it also returns -1 when the counter's
  byte at +37 is nonzero and a2 is nonzero, or when the other counter has the same port (byte +36) and a nonzero
  byte at +37; it releases the lock first. It returns 0 otherwise.
  `xbow_errintr_handler` writes the port's control back with bit 3 clear when the call to `xbow_xmit_retry_error`
  returns 0 (that routine returns 1 after counting and writing back a bridge register for the two bridge parts it
  recognises, and also when it cannot look the port up); it also clears bit 17 in its local copy of the masked status
  after an illegal destination is handled, with no hardware write.
  `xbow_reset_link` reads it first and writes the same value back only on success: it returns 0 once bit 31 of the
  word at +276 of the port's block is set, and -1 when its timed wait expires first, which skips the write-back.
- `0x118` and `0x120` (`xbow_prio_bw_alloc`, `xbow.o`, offset 0x2458, read in full): the register is `0x11c + 0x40 *
  (port & 7)` for sources 8 to 11 and `0x124 + ...` for sources 12 to 15; the field is 5 bits at `8 * (source & 3)`;
  the routine adds or subtracts a count converted from a byte rate by `xbow_bytes_to_gbr` (a division by 0x3d0900 =
  4000000, rounded up) and refuses a result of 32 or more (established). `xbow_attach` fills an array of eight 64-bit
  values in its record with 0x2faf0800 (800000000) and another with 0; `xbow_prio_bw_alloc` compares sums with them.
  It returns 1 when it refuses the request and 0 when it stores it.
  It refuses when the new count (the request in register units plus the field's current value) is 32 or more, or
  when the request (a3) in bytes, rounded up to whole register units and converted back to bytes (negated when the
  request releases bandwidth), plus the 64-bit word at +528 of the element is above the word at +464 (unsigned
  compare). The element is 8 bytes at the record base plus 8 times the element index (a2).
  Their role as a bandwidth budget is inferred from the names.
- `0x130` link reset (`xbow_reset_link`, IP27 `xbow.o` offset 0x21f4, IP30 0x1e3c, IP35 0x1dfc): save control, write 0
  to `+0x134`, delay `xbow_reset_delay` microseconds, poll status bit 31 with `us_delay` until set or a limit, restore
  control (established). It returns 0 on success and -1 on timeout. The IP30 build takes the window from a constant
  (0x9000000010000000) where the others use the record pointer.
- `0x138` auxiliary status (`xbow_update_llp_status`, offset 0x1cd4, read in full): for each link it reads the
  auxiliary word (`+0x13c`) and then the clear alias (`+0x12c`); if the alias value has bit 31 set it adds bits 31:24
  to one 64-bit total and bits 23:16 to another, and it warns about any bit in `0x7fffffe7` (all but bits 4 and 3 and
  bit 31). The order, auxiliary before clear, is established; that the clear alias also clears the counters is the
  specification's statement (compared below) and is not observable here. It reschedules itself every 100 ticks while a
  flag at record offset 452 is set.
- `0x60` and `0x68` performance counters (`xbow_update_perf_counters` offset 0x19c0, `xbow_enable_perf_counter` offset
  0x1ae8, read in full): `xbow_attach` stores `xbow + 0x64` and `xbow + 0x6c` (the low words) in the two counter slots
  of its record (established). Enable: write the mode into the link control, then clear 0x700000 in the counter word and
  write `(port - 8) << 20` there to select the link. Update: read the word, take `(word - last) & 0xfffff`, add it
  to a 64-bit total indexed by `(word >> 20) & 7`, store the new low 20 bits as `last`; it runs every 4 ticks
  (established). The census shows the control write as a negative-displacement row (`0x40 * port - 0xf4`, which is
  link control `0x10c + 0x40 * (port - 8)`) in `census-windows.tsv`.
- Error save (`save_xbow_err` in the IP27 and IP35 `kernel.o`; the PROM routines at IP27 PROM `0x1fc08ff0`, I/O-board
  PROM `0x11c39e00` and IP35 PROM `0x1fc0aeec`): read status (`+0xc`), error upper (`+0x14`), error lower (`+0x1c`),
  error command (`+0x44`), and for each of the eight links the status (`+0x114 + 0x40 * n`) and auxiliary status
  (`+0x13c + 0x40 * n`); none writes (established). The window is a constant plus the node number in bits 63:32; the
  kernel object uses 0x92000000e0000000 and the PROMs 0x9200000000000000 for the same widget, so the constant is the
  processor's view and not a property of the chip.
- The "link usable" test: `xbow_widget_present` (offset 0x864 in IP27 `xbow.o`) returns link auxiliary bit 5, except
  that for part 0xd100 with manufacturer 0 on port 15 it returns 1 without reading it; `xbow_link_alive` returns link
  status bit 31. The IP27 PROM (`0x1fc44bbc`) and IP35 PROM (`0x1fc4f3ec`) routines return 1 when both are set; for part 0xd100
  they return 1 for port 15 with neither bit read and without testing the manufacturer; otherwise present with alive
  clear prints "Widget present, but link not alive" and returns 0. The IP30 PROM routine (`0xbfc094f4`) is only
  "present and alive" (established, all read in full).
- **Does the test depend on the crossbar revision (a revision 3 part against a revision 5 part)? No.** The IP35 PROM routine
  reads the identification word at `+4` and extracts the part (bits 27:12) and the revision (bits 31:28), but the
  revision's only use is a shift count: it forms `1 << revision` and tests it for zero, which a 4-bit revision never is. So
  link 15 on a 0xd100 part is accepted at any revision, and every other link needs status bit 31 (`+0x114 + 0x40 x (n & 7)`)
  and auxiliary bit 5 (`+0x13c + 0x40 x (n & 7)`) at any revision (established, PROM 6.210 at `0x1fc4f3ec`, read to the
  return). Public captures show "ASIC XBOW Rev 3" on Origin 350, Onyx 350 and Tezro and "Rev 2" on Origin 300 and Fuel, so no
  revision-specific selection (public Origin 2000 captures show "Rev 4" and "Rev 5" midplane crossbars) is a rule the IP35 PROM tests. Whether
  silicon revisions differ in these two bits is unknown; no manual for the 0xd100 part is held. Also searched as: widget 0 discovery, link
  alive, widget present, Tezro widget 0xb discovery ([platforms/ip35/tezro-widget-11.md](../../platforms/ip35/tezro-widget-11.md)).

### Per-link register fields (Crossbow ASIC Specification rev 12.0, pp. 77 to 81; established as the specification's text)

Bit positions were checked against the public Linux crossbar header's masks; a page-image transcription of the specification also corrected three places where the OCR lost digits (link status flags 7 to 3, link control bits 1 to 0 and the auxiliary reserved range 15:7). The set for link *n* starts at `0x100 + 0x40 * (n - 8)`.

Link control (`+0x08`):

| Bits | Meaning |
|---|---|
| 31 | interrupt when the link comes alive (a widget appearing after start-up). Not the status register's alive bit, whatever OpenBSD's constant calls it. |
| 29:28 | performance monitor mode: 00 none; 01 each micropacket the source link receives increments the widget 0 counter; 10 each micropacket the destination link sends, administrative packets excluded; 11 each core clock cycle on which the input packet buffer occupancy equals the level in bits 27:25 |
| 27:25 | input packet buffer level the monitor compares against: 000 empty, 001 to 100 one to four entries. There are four buffer entries, so larger values do nothing. |
| 24 | come up in 8-bit mode only. Not cleared by a link reset, so software can change it and then reset the link into the chosen mode. |
| 23 | force a bad LLP micropacket on first transmission (the retry is good). A one-shot: it holds for one cycle and clears itself, so it always reads back 0. |
| 22:18 | widget credit: maximum outstanding request packets to the widget (five bits, reset 2) |
| 17, 16, 8 | interrupt enables: illegal destination; overallocated input buffer; bandwidth allocation error |
| 7, 6 | interrupt enables: LLP receiver error counter overflow (more than 255 bad micropackets); LLP transmit retry counter overflow (more than 255 retries) |
| 5, 4, 3 | interrupt enables: LLP maximum transmitter retry reached for one micropacket; LLP receiver error; LLP transmitter retry |
| 2 | unused: reads and writes with no effect (the specification says so outright) |
| 1, 0 | interrupt enables: maximum request time-out; source time-out |

Link status (`+0x10`; the clearing alias `+0x28` returns the value and negates every error bit):

| Bits | Meaning |
|---|---|
| 31 | link alive: the port came out of reset properly and is working |
| 18 | multiple error: another error of the same kind arrived while the first flag was set (applies to illegal destination, input overallocation, source time-out, connection time-out and destination time-out) |
| 17 | illegal destination: a packet arrived naming an illegal destination |
| 16 | input overallocation: a widget sent a packet with no room in the input buffer |
| 15:8 | bandwidth allocation error source, one sticky bit per link (bit 8 link 8 to bit 15 link F): which source was starved |
| 7, 6 | LLP receive error counter overflow; LLP transmit retry counter overflow |
| 5, 4, 3 | LLP maximum transmitter retry; LLP receiver error; LLP transmitter retry. All three count micropackets, not Crosstalk packets. |
| 2 | reserved |
| 1 | maximum request time-out: because of a Crosstalk protocol error or a widget that stopped returning request credits, the port allowed no new request for more than one time-out interval; afterwards requests to it are allowed through and the sources of the packets sent are logged in auxiliary status |
| 0 | packet time-out, source: a packet being streamed from a source stopped part-way and timed out |

Link auxiliary status (`+0x38`; cleared whenever link status is cleared, except the two live fields below, whose clearing behaviour the specification does not give):

| Bits | Meaning |
|---|---|
| 31:24 | LLP receive error counter (the specification's table labels it a retry counter, but its bit 7 overflow flag and the kernel's use name it the receive error counter) |
| 23:16 | LLP transmit retry counter |
| 15:8 | timed-out source, one sticky bit per link: which sources lost packets so that a maximum request time-out or maximum retry could drain the destination |
| 7 | reserved (the printed table gives the reserved row as 15:7, which overlaps 15:8; bit 7 alone is reserved, as the header confirms) |
| 6 | link failure mode: meaningful only when the link is not alive and a widget is present; 1 the port never came out of reset, 0 it came up and then failed |
| 5 | widget present: a widget is physically attached |
| 4 | width: 0 sixteen-bit, 1 eight-bit |
| 3:0 | reserved |

**Unknown.** The revision 12.0 prose describes a packet-destination time-out on the source controller, but its register table declares status bit 2 reserved, as do the public headers, and the IRIX 6.5.30 crossbar interrupt handler tests no bit 2. The IRIX 6.5.7 field-replaceable-unit analysis for the Origin 2000 family defines a mask for bit 2 under the name "packet time-out, destination" next to the masks for bits 1 and 0, but no analysis rule or test uses it (established for that source; the rules it applies to link status are bits 17, 16, 5, 1 and 0, plus 4 on down-revision parts). The 6.5.30 object's rule tables were not decoded, so that none uses it there is inferred from the source's lineage. So no shipped consumer is known to assign bit 2 to the time-out; its enable bit and clearing rule are still open. A provoked destination time-out on a real crossbar, read through link status, would settle what the hardware does.

Port states (spec pp. 79 to 81): coming out of reset has alive, maximum retry and failure mode all clear. A port with no widget present moves from there to initialisation failure and stays: alive clear, maximum retry set, failure mode set. A successfully initialised link sets alive. A link that fails after initialising sets maximum retry and leaves alive clear. Attachment sets auxiliary bit 5 independently of training. Failure mode distinguishes failed initialisation from later failure only while a widget is present and alive is clear; it is not a general disable flag. No software link-disable field exists in the register tables: interrupt enables mask notification, not attachment or routing. Established for the present-and-alive test is in [family.md](family.md#6-link-up-reset-and-port-mapping). The training duration and the handshake predicate that sets alive are unknown (see [family.md](family.md#training-and-timing)).

## PXBOW (part 0xd100)

- **Established.** `xbow_widget_present` and `xbow_error_handler` (`xbow.o`, all three builds) read the
  identification word and, when the part (bits 27:12) is 0xd100 and the manufacturer (bits 11:1) is 0, treat port 15
  as present without reading its auxiliary status. The test is in the IP27 and IP30 objects too, so it is carried by
  every build, not only IP35. The kernel still reads link status bit 31 separately; the IP27 and IP35 PROM routines
  waive both bits for port 15 and do not test the manufacturer (platforms/ip35/tezro-widget-11.md records the IP35
  routine).
- **Inferred.** The part that answers 0xd100 is the integrated crossbar the IP35 PROM and kernel expect on the IP53
  node board. The binaries carry no such name for it beyond the string `pxbow_port_io_enabled` in the IP35 kernel
  object; the link to the part number is reasoned from the use of 0xd100 in the PIC-class code, not read.
- **Established, small.** No register offset is specific to part 0xd100: the census has two `pxbow` rows (slots 0x0
  and 0x138 only).
- **Established.** The IP35 PROM treats parts 0, 0xd000 and 0xd100 as one class: several of its routines
  test the three part numbers together (for example at `0xc00000001fc01b10` to `0xc00000001fc01b28`, `0xc00000001fc49be0` to
  `0xc00000001fc49bfc` and `0xc00000001fc5b364` to `0xc00000001fc5b36c`), and the fence initialisation at `0xc00000001fc01b44`
  runs for all three. So the PROM expects a 0xd100 widget 0 to accept the same slot map, the eight link fences included (the
  PROM discards the read-back, so nothing shows what a PXBOW returns). Only the routines' tests were read, not every routine
  behind them.
- **Unknown.** Whether a PXBOW has registers beyond the Crossbow map: no routine read reaches past `0x2ff` of widget 0
  (the map ends at `0x2ff`, see the top of this page), and the specification held here predates the part (revision 12.0
  gives part 0). The same applies to part 0xd000, which the PROM routes down the crossbar path
  (platforms/ip35/tezro-widget-11.md). A PROM-monitor dump of widget 0 on an Origin 350 over `0x00` to `0x2ff`, noting which
  slots raise a register access error, would settle it.

## Access sequences

**Attach and initialisation (established: `xbow_attach`, `xbow.o`).** In order: map the registers (768 bytes at
offset 0), read the identification word, build the record (the two counter pointers, the two arrays), allocate and
connect the interrupt (`xtalk_intr_alloc`, `xtalk_intr_connect` with `xbow_errintr_handler`, which reaches
`xbow_intr_preset`), register `xbow_error_handler` with `xwidget_error_register`, write widget 0 control 0x24, then
for each port 8 to 15 test alive and present and set link control as above; last, `xswitch_provider_register` with
`xbow_provider`. Nothing in `xbow.o` writes the packet time-out, the LLP control or the arbitration reload, so those
keep whatever the PROM or reset left (the specification's power-on values are in the reset table; none was read from silicon).

**PROM link bring-up (established, three small routines read in full).** IP27 PROM `0x1fc43758` and IP35 PROM
`0x1fc4bd30` take the port in the second argument: read the link's clear alias (`+0x2c` of the link block), write link
control `0x00080000` (bit 19: the LLP widget credit field 22:18 set to 2, every other bit clear), write both
arbitration registers 0, [IP27 PROM only] write link reset 0, then poll link status bit 31 up to 100 times with a call
that takes 10. The IP30 PROM routine at `0xbfc6b198` reads link status once, writes control 0 (not 0x80000), both
arbitration registers 0 and reset 0, and does not poll. The IP35 PROM routine does not write the reset register.
platforms/ip35/tezro-widget-11.md reads the same IP35 routine and the credit table that follows it.

**SN2 PROM widget-0 lock (established for the accesses).** The SHub 1 PROM (snprom 10.54, `io_llp_setup`) reads status, writes status bits 9:6 to the lock slot (`+0xc0`) until it reads back the same 32-bit value (1 ms apart, no bound), updates three link words at `+0x118 + 0x40 * (link & 7)` and ends by writing 1 to the lock-clear slot (`+0xc8`). Detail: [the SHub II page](../shub_ii/README.md#the-widget-0-handshake-io_llp_setup-0xffab34b0-and-what-follows-it). The XBridge ASIC Specification rev 0.5 (printed pp. 28 and 82, "Crossbow Lock Register") describes exactly this pair: an 8-bit register that a write changes only while it holds zero, read back by the writer to see whether it won, and cleared by any write to the clear address; both addresses read the one value. It expects a host to write the source id it reads from widget 0 status bits 9:6, which is what this routine writes, and its read-back loop only makes sense for a register that can refuse a write. So `+0xc0` as acquire and `+0xc8` as release is established as the XBridge text, established for the routine's use, and inferred for a code-5 Crossbow (see the [fence and lock table](#code-5-reset-fences-and-resource-lock-slots-0x78-to-0xc8)). The PROM runs the handshake for parts `0xd000` and `0xd100` alike, so it expects a PXBOW to have the lock; no read shows what that part does.

**Error interrupt (established for the register traffic: `xbow_errintr_handler`).** See `0x50` above. After the reads
it re-arms by writing 0 to the error command word, handles each link whose request bit is set, and reports through the
kernel error layer (`cmn_err`, `xbow_error_handler`, `xem_add_ioe`; the layer is not read).

**IP30 PROM interrupt service (established: `0xbfc6ac2c`, read in full).** Reads status (`+0xc`); if `status &
0xff800000` is zero it returns the status. Otherwise, for each port 8 to 15 whose request bit `24 + (port & 7)` is
set, it reads the link status (`+0x114`) and auxiliary status (`+0x13c`) and prints them. A flag starts as `status &
0x24` and becomes 1 if any such link status has bit 17 or bit 1 set; when the flag is set it prints the error command,
upper and lower words and, when its second argument is nonzero, writes 0 to the error command word. It never reads a
clear alias (established); where those errors are cleared is not in this routine.

## Against the published specification

The comparison covers every register the census reached: all 33 slot rows are in the specification's map
(`census.tsv` column `spec` is `present`; the two `pxbow` rows are outside the scope of revision 12.0). Page numbers
are the printed pages of the Crossbow ASIC Specification, revision 12.0.

**Agreements (read in the code first):**

- Identification (p. 85): revision 31:28, part 27:12, manufacturer 11:1. The code's `rev | part << 4` uses the same
  split; the specification's part value for the Crossbow is 0 and `is_xbox_config` tests 0.
- Widget 0 status (pp. 88 to 89): bit 5 register access error, bit 2 crosstalk error, bit 0 multiple error, bit 23
  widget 0 interrupt request, bits 31:24 link F to link 8 interrupt requests. The kernel's strings and tests use bits
  5, 2, 0, 23 and `24 + n` the same way.
- Widget 0 control (p. 90): bit 5 interrupt on access error, bit 2 interrupt on crosstalk error. The kernel writes
  0x24, which is those two bits.
- Interrupt destination (p. 87): upper 31:24 vector, 19:16 target, 15:0 address bits 47:32; lower is address 31:0.
  The kernel's packing matches.
- Error command word, upper, lower (pp. 85 to 86): command 27:24 is the source number (the kernel compares it with
  the port), upper 15:0 is address 47:32; a write to the command word re-arms the capture (the kernel writes 0 after
  reading).
- Link control (pp. 77 to 79): the kernel sets 0 and 1 (source time-out, max request time-out interrupt enables), 3
  (LLP transmit retry), 5 (LLP max retry), 16 (overallocation) and 17 (illegal destination), and clears 4, 6, 7 and
  8 (receiver error, the two counter overflows, bandwidth allocation error); 29:28 are the performance monitor mode;
  22:18 the LLP widget credit, default 2 (the PROM writes 0x80000, field value 2).
- Link status (pp. 79 to 81): bit 31 alive; bits 0, 1, 3, 4, 5, 6, 7, 16, 17 and 18 are the error flags the kernel
  prints, in the specification's meanings (its strings: "Source Timeout Error", "Maximum Request Timeout", "LLP
  Transmitter Retry", "LLP Receiver error", "LLP Max Transmitter Retry", the two counter overflows, "Input
  Overallocation Error", "Invalid Packet Destination", "Multiple Errors").
- Link auxiliary status (p. 81): bit 5 widget present; bits 31:24 and 23:16 byte counters. The kernel sums both and
  does not name which is receive and which transmit; the specification names 31:24 receive.
- Link arbitration upper and lower (pp. 82 to 84): four 8-bit lanes, a 5-bit count in 4:0 and a 3-bit weight above;
  upper is sources 8 to B, lower C to F. The kernel's lane arithmetic matches.
- Performance counters (p. 91): bits 19:0 value, 22:20 link select; the kernel reaches them at slot + 4.
- Link reset (p. 84): write-only; the kernel writes 0.

**Conflicts: none found** among the registers touched. Differences that are not conflicts:

- **Part numbers.** The specification gives the Crossbow part as 0 and no other. The code also reads 0xd100 from the
  chip (PXBOW above). A revision gap: revision 12.0 is dated 18 November 1996.
- **Access width.** The specification says the registers are reached "by Crosstalk double-word packet type only" with
  the data in 31:0 (byte enables 0x0f) and that any other size is a register access error. IRIX issues only 32-bit
  loads and stores at slot + 4. They agree only if the processor-side node controller turns a 32-bit uncached access
  into a double-word packet with enables 0x0f, which is that chip's contract and is **inferred** here, not read.
- **Bits reused by the PROM.** The I/O-board PROM treats bit 0 of link arbitration upper as an "already claimed"
  marker (platforms/ip35/tezro-widget-11.md, established there), and the PROM crossbar lock is bit 1 of link F's
  arbitration-upper word (`0x2d8`, [family.md](family.md)). In the specification both bits are the two least
  significant bits of source 8's guaranteed-bandwidth count. A use the specification does not describe, not a
  contradiction of the layout.
- **Not confirmed by the code.** NIC (specification: "not functional", p. 93), input-buffer flush, and the writes of
  packet time-out, LLP control and arbitration reload are not reached by any scanned routine, so their specification
  fields are unconfirmed.

## Error reporting for a refused or timed-out register write

What the chip sets, latches and signals when an uncached store to it is refused or times out. Each item carries its
grade; the first three are answered from the published specification (the binaries only read the bits), the rest are
open.

1. **What sets each error bit? (established by the specification; the code only reads the bits.)** Widget 0 status bit
   5, register access error: a request to a reserved widget 0 address, a write to a read-only or read-and-clear
   register, a read of a write-only register, or a request that is not a double-word packet (specification p. 89, and
   the widget 0 error table on pp. 69 to 70, which also lists "Request Packet Invalid Address" and any size
   mismatch). Bit 2, crosstalk error: a request packet with the command-word error bit or the sideband-invalid bit.
   The connection time-out bit: widget 0 cannot deliver a response or an interrupt packet within the packet time-out.
   The link status bits are listed in the link controller error table (pp. 67 to 69). The binaries confirm the
   bit-to-message mapping (strings and tests above) and never cause one of these errors.
2. **What is latched on a failed or timed-out register write? (established by the specification for widget 0
   errors.)** For a register access error, and for the other widget 0 errors in that table, the 48-bit Crosstalk
   address goes to the error address registers (upper 15:0 = bits 47:32, lower = bits 31:0) and the command word to
   the error command word register; the registers accept only the first erring packet until a write to the command
   word clears them (pp. 65, 69 to 70, 85 to 86). The published page therefore states the capture content for an
   access error, not only for the illegal-destination case. The IRIX code does not use the captured values for a
   widget 0 error (it prints them raw), so no binary shows what the registers hold after a refused write: **unknown
   by observation**. For a link-level time-out (source
   time-out, max request time-out) the specification sets the link status bits and, for max request and max retry,
   marks the affected sources in auxiliary status bits 15:8; it does not say the packet's command or address is
   captured: **unknown**, and the kernel never reads bits 15:8.
3. **Which interrupt vectors fire? (mechanism established; the number is software-chosen.)** The Crossbow sends an
   interrupt as two double-word write packets to the address in the interrupt destination registers: the first, when
   the condition occurs, with the vector in data bits 7:0 and bit 8 set; the second, when every condition is cleared,
   with bit 8 clear; only one interrupt is outstanding however many errors occur (specification pp. 64 to 65). There
   is one vector field (bits 31:24 of interrupt destination upper) for widget 0 and every link. IRIX writes it in
   `xbow_intr_preset` from `xtalk_intr_vector_get`; the interrupt layer allocates the number at run time, so which
   number a product uses is not in `xbow.o`. The attach routine does fix the request: `xbow_attach` (`xbow.o` of the IP27, IP30
   and IP35 boot sets: duplicate the device descriptor, `ori` 1 into its flags, name it "Crossbow error", call `xtalk_intr_alloc`,
   then `xtalk_intr_connect` with `xbow_errintr_handler`; read in full, established) asks for a widget-error interrupt, descriptor
   flag bit 0. What each processor chip does with that bit is in its own allocator:
   - IP30 (HEART): `do_heart_intr_alloc` maps flag bit 0 to the vector `51 + ((widget + 7) & 7)`, which for the Crossbow's widget 0 is **58**
     (established from the two routines; the allocation is for widget 0 because the Crossbow is the widget the call is made for, inferred
     from the argument being the Crossbow's own vertex). See devices/heart/README.md.
   - IP27 (Hub): the shared allocator `do_hub_intr_alloc` (`kernel.o` 0x22b8c, 688 bytes, read in full) turns descriptor flag bit 0
     into the flag word 4 for the level search; with a null descriptor it uses 8 (thread) or 0. Flag word 4 is the one `hubii_eint_init` uses for
     the II error interrupt, so the request is "first free level of the second block, 64 to 127, on the target processor". The result depends on what
     took levels first (the hardwired ones in devices/hub/README.md are all above 100 or below 10, and the II error interrupt takes 64): so the
     Crossbow's number is a run-time level in that block, **inferred** to be 65 on a processor where only the II error took one first,
     and the vector field carries that level (inferred: the Hub's interrupt level is the packet's data byte). The IRIX 6.5.7 per-node start-up
     code connects the II error interrupt before the device tree, and so the Crossbow attach, exists (established), so the II error
     level is taken first; which processor each request lands on depends on connect counts that only a boot trace shows.
   - IP35 (Bedrock): `xbow_attach` makes the same request. The IP35 allocator (`kernel.o` 0x22800; its flag handling at 0x22874 to 0x22888
     and 0x229ac to 0x229cc read) maps descriptor flag bit 0 to the same flag word 4 and otherwise 8 or 0 (established). It calls
     `intr_heuristic` (`kernel.o` 0x1fc84, 980 bytes against 572 on IP27) with the request level -1 (any) and that flag word. The extra
     length is processor choice, not the level search: it takes the target from the descriptor (`intr_target_from_desc`, call at 0x1fd00) or the
     master node (`master_node_get`, 0x1fd9c) or neighbouring nodes (`physmem_select_neighbor_node`, 0x1fed4), and `intr_bit_reserve_test`
     (0x1fbdc) chooses a processor of the node when none is given (`intr_cpu_choose_from_node`) before the reservation. The level itself comes from
     `do_intr_reserve_level` (0x1eea8, 564 bytes, read in full; **established**): with flag value 4 set, or a requested level of 64 or more,
     it works in the second block of 64 levels (a level below 64 with the flag clear uses the first block). A request of -1 takes the first slot
     of that block, counting up from 0, whose in-use bit (bit 0 of the word at +0x122c in the 48-byte slot record) is clear, sets the bit and
     returns the slot index plus 64; it returns -1 when all 64 are in use. That is the same rule as on IP27, so the Crossbow's level is the
     first free level of 64 to 127 on the target processor. `hubii_eint_init` (call at 0x17f9c) makes the identical request (no descriptor,
     level -1, flag word 4) for the II error interrupt. **Inferred**: the Crossbow gets 65 when the II error interrupt took 64 on the same
     processor and nothing else holds a level in 65 to 124 there. **Processor choice (established for IP27, IRIX 6.5.7m source
     the SN kernel interrupt code; inferred for the 6.5.30 IP35 kernel):** with no descriptor target, `intr_heuristic` takes the master node of
     the device and `intr_cpu_choose` picks a processor of it: the only enabled one that accepts interrupts, else the one of the two with
     the smaller count of connected interrupts, with a tie going to the second processor (slice B). The count is incremented by
     `intr_connect_level`, not by a reservation. So the II error request and the Crossbow request take the same processor only when
     the counts at the time of the second request still favour it; the "65" above holds only for that case, and on the other processor the
     Crossbow would take 64. The hardwired reservation loop (`intr_reserve_hardwired`) reserves its levels (the table above, none of them 64
     or 65) on the node's first processor only. Which count each request sees (the order of the other connects in `per_hub_init`) was not worked out; the number the hardware receives is a software choice, so the settling evidence is a trace of the level reservation during an IP27 or IP35 boot (a breakpoint on the reservation routine, or the interrupt table of a running kernel), not a hardware read. Levels 125 and 126
     are connected by constant (`install_eccintr` call at 0x2c544, `hubni_eint_init` call at 0x18108).
   Which processor interrupt level the vector reaches belongs to those chips' pages.
4. **How a processor's 4-byte access reaches a double-word-only register file. (inferred.)** See the width note above.
   Route: the processor-interface censuses of the node controller and HEART.
5. **What a second error does to the capture and the flags. (established as the specification's text for the capture;
   unknown by observation.)** The specification says later errors are not logged until the command word is written
   (pp. 65, 85 and 86), and a repeat of the same kind sets the multiple-error flag (link status bit 18, widget 0 status bit 0).
   No shipped code reads a second-error case, so no binary shows it. Route: a measurement.
6. **PXBOW registers. (unknown.)** Whether the part has the Crossbow's map beyond the identification and link
   registers the code reaches. Route: the IP35 PROM's large crossbar routines (listed in [the open questions](../../questions/README.md)).
   Refinement of item 2, from the specification's widget 0 error table (Table 5, printed pp. 69 and 70): the table lists four conditions and, for each, says the error bit is set and the 48-bit address and the command word are stored in the error registers, with an interrupt if the matching enable is set. They are an invalid packet type (fetch-and-op, store-and-op, special, response, reserved), a packet size other than a doubleword, an address the Crossbow does not support (a reserved part of widget 0, offset or beyond), and the Crosstalk error bits in the command word (which set status bit 2 instead of bit 5). A write to a read-only or read-and-clear register, or a read of a write-only one, is named only in the status bit's own description (printed p. 89) and has no row in Table 5. So the specification states the capture for an invalid packet type, size or address, and is silent on whether a write to a read-only register is captured. Rated established as the specification's text for the listed conditions; unknown for the read-only-write case; would be settled by a deliberate write to a read-only Crossbow register followed by reads of `0x10`, `0x18` and `0x40` on a real code-5 Octane2 (a physical test; needs a proposal first). The first erring packet fills the registers and no later one is recorded until the command word is written (p. 65, p. 129).

## Routines of the IP27 kernel that keep the widget and switch records (`IP27/unix`)

The linked IP27 kernel keeps one record per widget vertex and one per crossbar vertex. A crossbar record is reached with
`hwgraph_fastinfo_get` on its vertex and carries a fingerprint doubleword at +0. A widget record has a 64-byte layout
that `xwidget_register` writes (device vertex word +8, widget id byte +12, part and manufacturer words +16 and +24,
master vertex word +28, master widget id byte +32, error handler and its argument +40 and +48, name pointer +56).
None of these routines reads or writes a register: they hold the lookup, registration and reset bookkeeping around
the records. Each entry below was read in full from `IP27/unix`.

- `xswitch_info_get` (`IP27/unix` `0xc00000000006ca78`, 84 bytes) returns the crossbar record of a vertex. It calls
  `hwgraph_fastinfo_get` on its argument; when the result is nonzero it compares the doubleword at +0 of the record
  with 0xc000000001437908 (held in the literal-pool slot at 0xc0000000014cdb28) and on a mismatch prints
  "%v xswitch_info_get bad fingerprint" with `cmn_err(0, ...)`, passing the vertex. It returns the record pointer on
  every path, mismatch and null included. Established.
- `xswitch_info_vhdl_set` (`IP27/unix` `0xc00000000006cacc`, 28 bytes) stores its third argument as the word at
  +0xc plus 4 times the index (second argument) of the record in its first argument. The guard is a signed
  `slti` against 16, so a negative index also stores; an index of 16 or more stores nothing. It returns no value.
  Established.
- `xswitch_info_vhdl_get` (`IP27/unix` `0xc00000000006cae8`, 96 bytes) is the reader for the table that
  `xswitch_info_vhdl_set` fills. A zero record pointer is tested first and prints
  "xswitch_info_vhdl_get: null xswitch_info" with `cmn_err(0, ...)`, after which the routine carries on with the
  zero pointer. For a signed index below 16 it returns the word at +0xc plus 4 times the index; for any other
  index it returns -1. Established.
- `xswitch_info_master_assignment_set` (`IP27/unix` `0xc00000000006cb48`, 28 bytes) is the same shape as
  `xswitch_info_vhdl_set` over a second table of sixteen words: it stores the third argument at +0x4c plus 4 times
  the index when the signed index is below 16 and does nothing otherwise. Established.
- `xswitch_info_master_assignment_get` (`IP27/unix` `0xc00000000006cb64`, 32 bytes) returns the word at +0x4c plus
  4 times the index when the signed index is below 16, else -1. It has no null test of the record pointer, unlike
  `xswitch_info_vhdl_get`. Established.
- `xswitch_info_set` (`IP27/unix` `0xc00000000006cb84`, 32 bytes) takes a vertex and a crossbar record. It stores the
  fingerprint 0xc000000001437908 as a doubleword at +0 of the record (the store sits in the delay slot of the call,
  so it runs first) and calls `hwgraph_fastinfo_set` with the vertex and the record. It returns that call's
  result and does not test for a null record. Established.
- `xswitch_info_new` (`IP27/unix` `0xc00000000006cba4`, 152 bytes) returns the crossbar record of a vertex,
  creating it when absent. It first calls `xswitch_info_get` and returns a nonzero result at once. Otherwise it calls
  `kmem_alloc` for 152 (0x98) bytes with flags 0 and stores 0 at +8, then loops sixteen times (counter masked to a
  byte) calling `xswitch_info_vhdl_set` and `xswitch_info_master_assignment_set` with -1 for each index, and ends with
  `xswitch_info_set` on the vertex and the new record. It does not test the allocation and never stores the word
  at +0x8c or the doubleword at +0x90. Established.
- `xswitch_provider_register` (`IP27/unix` `0xc00000000006cc3c`, 40 bytes) calls `xswitch_info_get` on its first
  argument and stores its second argument, kept in a callee-saved register across the call, as the doubleword at
  +0x90 of the record. It returns the record pointer and does not test it for null. Established.
- `xswitch_info_link_is_ok` (`IP27/unix` `0xc00000000006cc64`, 24 bytes)
  marks one port usable: it ORs the bit `1 << port`
  (`sllv`, so the shift count is the low five bits of the second argument and no bound is checked) into the word at
  +0x8 of the record and stores it back in the delay slot of the return. It sets no return value; `v0` still holds the
  mask. Established.
- `xswitch_info_link_ok` (`IP27/unix` `0xc00000000006cc7c`, 36 bytes) is the test for the bit that
  `xswitch_info_link_is_ok` sets. For a signed port number below 16 it returns the word at +0x8 of the record ANDed
  with `1 << port`; for any other port it returns 0. Established.
- `xswitch_reset_link` (`IP27/unix` `0xc00000000006cca0`, 28 bytes) is a forwarding stub: it calls `xbow_reset_link`
  with the arguments it received, the delay slot being a no-op, and returns that call's result. Established.
- `xswitch_id_get` (`IP27/unix` `0xc00000000006ccbc`, 40 bytes) reads the crossbar's id label. It calls
  `hwgraph_info_get_LBL` with the vertex, the label "_xswitch_id" (0xc0000000003c5638) and the stack slot at sp+0,
  then returns the word at sp+4, the low half of the doubleword the call leaves there. It does not clear the slot
  and does not look at the call's own result. Established.
- `xswitch_id_set` (`IP27/unix` `0xc00000000006cce4`, 36 bytes) attaches the id to a vertex: it moves its second
  argument into the third and calls `hwgraph_info_add_LBL` with the vertex and the label "_xswitch_id"
  (0xc0000000003c5638), returning that result. Established.
- `xswitch_vertex_init` (`IP27/unix` `0xc0000000000240c4`, 88 bytes) calls `kmem_zalloc` for 32 bytes with flags 0,
  runs `init_mutex` on the block with the name "xswvol" (0xc000000001405798) and a last argument of -1, and attaches
  the block to its vertex argument with `hwgraph_info_add_LBL` under the label "_xswitch_volunteer"
  (0xc000000001405780). It returns no value and does not test the allocation. Established.
- `xwidget_info_chk` (`IP27/unix` `0xc00000000006c33c`, 44 bytes) zeroes the doubleword at sp+0, calls
  `hwgraph_info_get_LBL` with the vertex, the label "_xwidget" (0xc0000000003c5430) and that slot, and returns the
  doubleword left in the slot: the widget record pointer, or 0 when the label is absent. The call's own result is
  ignored. Established.
- `xwidget_info_get` (`IP27/unix` `0xc00000000006c368`, 88 bytes) returns the widget record of a vertex. It calls
  `hwgraph_fastinfo_get`; a nonzero result has its doubleword at +0 compared with 0xc0000000014378f8 (the address of
  `widget_info_fingerprint`, from the slot at 0xc0000000014cdb20), and on a mismatch the routine prints
  "%v bad xwidget_info" (0xc0000000003c5440) with `cmn_err(0, ...)` and still returns the record. A null result
  returns 0 with no message. Established.
- `xwidget_info_set` (`IP27/unix` `0xc00000000006c3c0`, 88 bytes) attaches a widget record to a vertex. A nonzero
  record gets the fingerprint 0xc0000000014378f8 stored at +0x0, then the routine calls `hwgraph_fastinfo_set` with
  vertex and record and `hwgraph_info_add_LBL` with the label "_xwidget" (string at 0xc0000000003c5430) and the record
  as value. A null
  record skips the fingerprint store only; both calls still run. It returns the second call's result. Established.
- `xwidget_info_dev_get` (`IP27/unix` `0xc00000000006c418`, 52 bytes) returns the word at +8 of a widget record, the
  device vertex that `xwidget_register` stored there. A zero argument calls `panic` with
  "xwidget_info_dev_get: null xwidget_info" (0xc0000000003c5458) and the load then follows. Established.
- `xwidget_info_id_get` (`IP27/unix` `0xc00000000006c44c`, 52 bytes)
  returns the unsigned byte (`lbu`) at +0xc, the
  widget number the record was registered under. For a zero argument it first calls `panic` with a message that names
  this routine (0xc0000000003c5480). Established.
- `xwidget_info_master_get` (`IP27/unix` `0xc00000000006c480`, 52 bytes) returns the word at +0x1c, the vertex of
  the master the widget reports to. The message for a zero argument, passed to `panic`, is at 0xc0000000003c54a8.
  Established.
- `xwidget_info_masterid_get` (`IP27/unix` `0xc00000000006c4b4`, 52 bytes) loads the unsigned byte at +0x20 of the
  record: the master's widget number, stored by `xwidget_register` from its fifth argument. A zero argument goes to
  `panic` with the message at 0xc0000000003c54d8 before the load. Established.
- `xwidget_info_part_num_get` (`IP27/unix` `0xc00000000006c4e8`, 52 bytes) loads the word at +0x10, the part number
  copied from the identification record that `xwidget_register` was given. The `panic` message for a zero argument
  sits at 0xc0000000003c5508. Established.
- `xwidget_info_mfg_num_get` (`IP27/unix` `0xc00000000006c51c`, 52 bytes) loads the word at +0x18, the manufacturer
  number copied in by `xwidget_register` from word 8 of its identification record. A zero argument is reported
  through `panic` with the message at 0xc0000000003c5538 first. Established.
- `xwidget_info_name_get` (`IP27/unix` `0xc00000000006c550`, 52 bytes) returns the doubleword at +0x38, the pointer
  to the device name string `xwidget_register` allocated. As in its siblings a zero argument calls `panic`
  (message at 0xc0000000003c5568) and the load follows. Established.
- `xwidget_driver_register` (`IP27/unix` `0xc00000000006c630`, 116 bytes) takes a part number, a manufacturer number, a
  name and a flags word. When the doubleword at 0xc0000000014cb098 (the widget connection table) is still zero it calls
  `xtalk_init` first, restoring the four arguments from the stack afterwards. It then calls `cdl_add_driver` with
  the table, the four arguments in order and a final 0, and returns that result. Established.
- `xwidget_driver_unregister` (`IP27/unix` `0xc00000000006c6a4`, 36 bytes) removes a driver: it calls
  `cdl_del_driver` with the table pointer read from 0xc0000000014cb098, its one argument and 0, and returns the
  result. Unlike the register routine it never calls `xtalk_init`. Established.
- `xwidget_register` (`IP27/unix` `0xc00000000006c6f0`, 292 bytes) builds the widget record. Its arguments are an
  identification record (three words), the device vertex, the widget number, the master vertex, the master's widget
  number and an optional attach-info value. It calls `kmem_alloc` for 64 bytes and stores in this order: byte +0x20,
  word +0x1c, byte +0xc, word +8, words +0x10 and +0x14 from words 0 and 4 of the identification record,
  doublewords +0x28 and +0x30 as 0, and word +0x18 from word 8 of it (the last in the delay slot of the call to
  `dev_to_name`). It then calls `dev_to_name` with a 256-byte stack buffer, `strlen`, `kmem_alloc` for length plus 1,
  `strcpy`, and stores the copy's address at +0x38. It calls `xwidget_info_set`, then `device_master_set` with the
  master vertex, then, only for a nonzero attach-info value, `async_attach_add_info`, and last `cdl_add_connpt` with the
  table, words 0 and 8 of the identification record, the device vertex and 0, whose result it returns. Established.
- `xwidget_unregister` (`IP27/unix` `0xc00000000006c814`, 164 bytes)
  undoes `xwidget_register`. A null result from
  `xwidget_info_get` returns 1. Otherwise it calls `hwgraph_inventory_remove` with five -1 arguments, `cdl_del_connpt`
  with the table, the words at +0x10 and +0x18 of the record, the vertex and 0, `strlen` and `kmem_free` of the name
  with the `strlen` result as its size (one byte less than `xwidget_register` allocated), `blkclr` of the first 8 bytes of the
  record, and `kmem_free` of the record at 64 bytes. It returns 0 on that path and leaves the label and the
  fast-info pointer in place. Established.
- `xwidget_error_register` (`IP27/unix` `0xc00000000006c8b8`, 52 bytes) calls `xwidget_info_get` and stores its
  second argument at +0x28 and its third at +0x30 of the record as doublewords, the handler and its argument that the
  error path reads. It returns the record pointer and does no null test. Established.
- `xwidget_reset` (`IP27/unix` `0xc00000000006c8ec`, 28 bytes)
  is a forwarding stub like `xswitch_reset_link`: it
  calls `xswitch_reset_link` with the arguments it received and returns its result. Established.
- `xwidget_gfx_reset` (`IP27/unix` `0xc00000000006c908`, 120 bytes) resets a graphics widget. It calls
  `xswitch_reset_link` with its argument, then `xwidget_info_get` on the vertex. A null record calls `assfail` with
  "info != NULL" and line 1089 (0x441) and carries on. It then calls
  `xwidget_info_master_get`, `xwidget_info_id_get` and `hub_widget_reset` with the master vertex and the widget number,
  returning the last result. Established.
- `xwidget_name_get` (`IP27/unix` `0xc00000000006c980`, 60 bytes) returns a printable name for a vertex. An argument of
  -1 returns the string "No Name" (at 0xc0000000003c55d0). Any other argument is passed to `xwidget_info_get` and the
  record to `xwidget_info_name_get`, whose result is returned. Established.
- `xbow_mlreset` (`IP27/unix` `0xc00000000006cd08`, 8 bytes)
  is a bare return: it executes `jr ra` with a no-op in the
  delay slot at 0xc00000000006cd0c, touches no register and sets no return value. It is 8 bytes of code. Established.
- `xbow_init` (`IP27/unix` `0xc00000000006cd10`, 80 bytes) calls `xwidget_driver_register` three times, in this order, with
  part 0xd100, then 0xd000, then 0, each with manufacturer 0, the name "xbow_" (0xc0000000003c5648) and flags 1. The
  second part number is set in the delay slot of its call. It returns no value. Established.
- `xbow_open` (`IP27/unix` `0xc00000000006d07c`, 52 bytes) is a privilege check: it calls `cap_able_cred` with the credential
  in its fourth argument and the capability mask 0x2000000000 (1 shifted left by 37, formed with `dsll32`). It returns 0
  when the call returns nonzero and 1 when it returns zero. Established.
- `xbow_close` (`IP27/unix` `0xc00000000006d0b0`, 8 bytes)
  only returns 0: `jr ra` is followed by `move v0,zero` in the delay slot at 0xc00000000006d0b4, and
  no call or memory access is made. Established.
- `xbow_map` (`IP27/unix` `0xc00000000006d0b8`, 68 bytes) maps the crossbar for a user process. It calls
  `hwgraph_fastinfo_get` on its first argument, then `v_mapphys` with its second argument, the doubleword at +0x10 of
  that record, its fourth argument rounded up to a multiple of 16384 (`+ 16383`, ANDed with -16384), and -16384 as the
  last argument. It returns the result of `v_mapphys`. Its third argument is not read. Established.
- `xbow_unmap` (`IP27/unix` `0xc00000000006d0fc`, 8 bytes)
  returns 0 and does nothing else: `jr ra` is followed by `move v0,zero` in the delay slot at
  0xc00000000006d100, with no call or memory access. Established.
- `xbow_get_perf_counters` (`IP27/unix` `0xc00000000006e7d0`, 32 bytes) calls `hwgraph_fastinfo_get` on its argument and
  returns that record pointer plus 64 (an address 0x40 into the record, not a loaded value). Established.
- `xbow_get_llp_status` (`IP27/unix` `0xc00000000006e9bc`, 32 bytes) calls `hwgraph_fastinfo_get` on its argument and
  returns the record pointer plus 320 (0x140), an address and not a loaded word. Established.

## Reset expectations

No shipped binary or public header reads a Crossbow register back after reset: software writes the registers and the drivers name bit positions. Every default below except the fences and the lock rests on the Crossbow ASIC Specification rev 12.0 (printed pages as given), which states a power-on default for each; none is confirmed by a binary except the one named under "consistent". Those rows are rated established as the specification's own text; no value is a measurement. The fence and lock rows are inferred from the XBridge specification, and the lock row's zero read was taken after firmware ran, so it is not a reset value. No power-on value was read from silicon.

| Register | Power-on value | Rating | Evidence |
|---|---|---|---|
| any field not named below | 0 | established (spec) | p. 77: "all register fields unless otherwise noted default to zeros". Fields marked reserved ignore writes and read zero (same page). The IP35 PROM expects widget 0 status to read 0 after a clearing read on part 0 below revision 5; that read follows PROM writes, so it is not a power-on value. |
| identification | part 0, manufacturer 0, bit 0 set; revision comes from the silicon | established (spec p. 85; OpenBSD lists the Crossbow under vendor 0, product 0) | see [What identifies the chip](#what-identifies-the-chip-established-xbow_attach-in-xbowo-read-in-full) |
| packet time-out `0x28` | `0x0f_ffff` (bits 19:0, 1.28 us per tick; value must be above zero) | established (spec p. 88) | the prose above the table says `0xffffff`, six digits, which cannot fit a 20-bit field; the table governs. Nothing in a shipped binary reads it back. |
| arbitration reload `0x58` | 2 (bits 5:0; 1.28 us per tick; range 0 to 80 us; value must be above zero; a new value takes effect after the current interval ends; bits 31:6 reserved) | established (spec p. 88) | no shipped routine writes it |
| interrupt destination upper `0x30` | target 8 in bits 19:16, vector 0, address 47:32 0, so the whole register is `0x0008_0000` | established (spec p. 87) | bit 19 always reads 1, because targets 0 to 7 are not valid interrupt targets; the variable fields are bits 31:24, 18:16 and 15:0 (mask `0xff07_ffff`). Bits 23:20 reserved. |
| interrupt destination lower `0x38` | 0 | established (spec p. 87) | address bits 31:0 |
| LLP control `0x48` | maximum retry `0x3ff` in bits 25:16; null time-out `0x06` in bits 15:10 (minimum 3, idle clocks before a null micropacket); maximum burst `0x010` in bits 9:0 (micropackets sent before a null is inserted); bits 31:26 reserved | established (spec pp. 90 and 91; the table splits across the two pages) | the kernel only prints this register |
| link control, widget credit (bits 22:18) | 2 | established (spec p. 78) | the IP27 PROM's link reset writes `0x0008_0000`; that is a deliberate write, not the default |
| performance counters A and B `0x60`, `0x68` | link select (bits 22:20) 000, which is link 8; count (bits 19:0) 0; bits 31:23 reserved; so `0x0000_0000` | established (spec pp. 91 and 92), consistent with the kernel | a write changes only bits 22:20 (spec p. 91); the count is read-only. The IRIX 6.5.30 IP27 and IP35 kernels clear exactly bits 22:20 and store port minus 8 there. |
| NIC `0x70` | `0x0000_0002`: data-valid (bit 1) 1; sample data (bit 0) 0; sampling offset (bits 9:2) 0; bus-master pulse duration in microseconds (bits 19:10) 0; bits 31:20 reserved | established (spec p. 92) | the specification's function errata (p. 93) says the register reads and writes but the one-wire controller behind it does not work; no crossbar object read touches it |
| reset fences `0x78`, `0x80` to `0xb8` (code 5) | `0x0000_00ff` | inferred | the XBridge specification gives reset 1 in every fence bit and says the fences are cleared only by power-on reset (printed pp. 27 and 28); it describes the XBridge's crossbar, which it says is the Crossbow 2.0 source, so the value is carried to a code-5 Crossbow by lineage. The Octane2 read of `0xf7` in both fences followed PROM writes, so it rules nothing in or out except that bit 3 had been cleared. [family.md](family.md#4-register-map) lists the early-boot read that would settle it |
| lock `0xc0` (code 5) | 0 | inferred | the XBridge specification says the lock register is cleared at power-on reset (printed pp. 28 and 82). One Octane2 PROM Command Monitor read (identification `0x5000_0001`, 2026-10-02) returned 0, but it came after firmware initialisation, so it is an observation of that machine and not a reset value. Acquire and release behaviour: see the fence and lock table above |

## Routines in the IP27 `xswitch.o` build

Read in full from the IRIX 6.5.30 IP27 `xswitch.o` (`IP27/usr/cpu/sysgen/IP27boot/xswitch.o`, relocatable; addresses are offsets
in `.text`). The object keeps a 152-byte record on a Crosstalk switch vertex, found with `hwgraph_fastinfo_get`. Record layout as
the routines use it: +0 a doubleword fingerprint that holds the address of the object's `.data` string `xswitch_info`, +8 a word
with one bit per port that is marked ok, +12 to +75 sixteen words of vertex handles by port number, +76 to +139 sixteen words
of master assignments by port number, and +144 a doubleword that holds the provider pointer. A port number is valid below 16.
The object touches no register. The `.rodata` strings are "%v xswitch_info_get bad fingerprint" (+0), "xswitch_info_vhdl_get: null
xswitch_info" (+40) and "_xswitch_id" (+88).

- `xswitch_info_get` (`IP27/usr/cpu/sysgen/IP27boot/xswitch.o` at 0x0, 84 bytes)
  takes a switch vertex in `a0`, calls `hwgraph_fastinfo_get` and returns 0 when that is 0. Otherwise it compares the
  doubleword at +0 of the record with the fingerprint address; on a mismatch it calls `cmn_err` (level 0, the bad-fingerprint
  string, the vertex) and still returns the record. Established.
- `xswitch_info_vhdl_set` (`IP27/usr/cpu/sysgen/IP27boot/xswitch.o` at 0x54, 28 bytes)
  takes a record in `a0`, a port in `a1` and a handle in `a2`. When the port is below 16 (a signed compare) it stores `a2` as a word
  at +12 + 4 x port, and otherwise stores nothing. It does not test the record for 0. Established.
- `xswitch_info_vhdl_get` (`IP27/usr/cpu/sysgen/IP27boot/xswitch.o` at 0x70, 96 bytes)
  takes a record in `a0` and a port in `a1`. A zero record calls `cmn_err` (level 0, the null-record string) and the routine goes on
  with the zero record. A port of 16 or more returns -1; otherwise it returns the word at +12 + 4 x port. So a zero record with a
  small port is read from address 12 + 4 x port. Established.
- `xswitch_info_master_assignment_set` (`IP27/usr/cpu/sysgen/IP27boot/xswitch.o` at 0xd0, 28 bytes)
  takes a record, a port and a value in `a0` to `a2` and, when the port is below 16, stores the value as a word at +76 + 4 x port.
  Established.
- `xswitch_info_master_assignment_get` (`IP27/usr/cpu/sysgen/IP27boot/xswitch.o` at 0xec, 32 bytes)
  takes a record and a port and returns the word at +76 + 4 x port, or -1 when the port is 16 or more. Established.
- `xswitch_info_set` (`IP27/usr/cpu/sysgen/IP27boot/xswitch.o` at 0x10c, 32 bytes)
  takes a vertex in `a0` and a record in `a1`. It stores the fingerprint address as the doubleword at +0 of the record (the store
  is in the delay slot of the call) and returns what `hwgraph_fastinfo_set` returns for the vertex and record. Established.
- `xswitch_info_new` (`IP27/usr/cpu/sysgen/IP27boot/xswitch.o` at 0x12c, 152 bytes)
  takes a vertex in `a0` and returns the record `xswitch_info_get` already finds for it. When there is none it allocates 152
  bytes with `kmem_alloc` (flags 0), stores 0 at +8, sets all 16 vertex-handle words and all 16 master-assignment words to -1
  with `xswitch_info_vhdl_set` and `xswitch_info_master_assignment_set`, port by port, calls `xswitch_info_set` and returns the
  new record. The provider doubleword at +144 is not written. Established.
- `xswitch_provider_register` (`IP27/usr/cpu/sysgen/IP27boot/xswitch.o` at 0x1c4, 40 bytes)
  takes a vertex in `a0` and a provider pointer in `a1`. It calls `xswitch_info_get` on the vertex and stores `a1` as the
  doubleword at +144 of the result, without testing the result for 0. Established.
- `xswitch_info_link_is_ok` (`IP27/usr/cpu/sysgen/IP27boot/xswitch.o` at 0x1ec, 24 bytes)
  takes a record in `a0` and a port in `a1` and ORs `1 << port` into the word at +8. It does not check the port against 16 and
  returns nothing. Despite the question in its name it sets the bit. Established.
- `xswitch_info_link_ok` (`IP27/usr/cpu/sysgen/IP27boot/xswitch.o` at 0x204, 36 bytes)
  takes a record and a port and returns 0 for a port of 16 or more; otherwise it returns the word at +8 ANDed with `1 << port`, so
  the result is that bit's value, not 1. Established.
- `xswitch_reset_link` (`IP27/usr/cpu/sysgen/IP27boot/xswitch.o` at 0x228, 28 bytes)
  calls `xbow_reset_link` with its own arguments unchanged and returns that result. Established.
- `xswitch_id_get` (`IP27/usr/cpu/sysgen/IP27boot/xswitch.o` at 0x244, 40 bytes)
  takes a vertex in `a0`, calls `hwgraph_info_get_LBL` with the label `_xswitch_id` and the address of a stack doubleword, and
  returns the low word of that doubleword. It does not test the status, so a vertex with no such label returns whatever the stack
  slot held. Established.
- `xswitch_id_set` (`IP27/usr/cpu/sysgen/IP27boot/xswitch.o` at 0x26c, 36 bytes)
  takes a vertex in `a0` and an identifier in `a1`, passes the identifier as the information word of `hwgraph_info_add_LBL` under the
  label `_xswitch_id` and returns its result. Established.

## Where common bring-up questions are answered

Names: Crossbow, XBOW (part 0), XXBOW (part `0xd000`, the crossbar inside the XBridge) and PXBOW (part `0xd100`, the PIC's
crossbar).

- **A store to an empty or dead XIO port.** The Crossbow redirects a packet it cannot deliver to widget 0 with the
  packet's error bit set; widget 0 latches the command word and 48-bit address (first error only) and sets the receiving
  link's illegal-destination bit or the source link's destination-timeout bit. The packet is lost and no response comes
  back. Established for a destination that is not a legal port and for a port whose link was alive; for a port whose link
  never came up the sources disagree on whether anything is recorded. Unknown: that case, would be settled by sending one
  request to an unpopulated port and reading widget 0 status and the source link's status afterwards. The details are in
  "Error reporting for a refused or timed-out register write" above and in
  [packets and timeouts](../crosstalk/packets.md#7-routing-by-widget-number). What the host chip then shows the processor
  (a write completing silently, a read returning an error) belongs on the host chip's page.
- **How an illegal or undeliverable destination becomes an interrupt (spec pp. 64 to 66 and 129; established for the IRIX handler).** Legal destinations are widget 0 and widgets 8 to F. Any other number (1 to 7 are not ports) is an illegal-destination error on the physical input port that received the packet: that port's status bit 17 latches, a repeat while it stands latches bit 18, and the first such packet's command and address fill the global error registers. The input port, not the source ID in the retained command word, picks which per-link status register records it; IRIX's handler cross-checks by comparing command bits 27:24 with the port's widget number before it calls the widget's error handler, and otherwise falls through to a generic report that prints the decoded bits. If link control bit 17 enables it, the matching widget 0 status request bit also latches (bit 24 for link 8 up to bit 31 for link F) and the shared Crossbow error interrupt is sent. The packet comes from widget 0 with the configured vector and data bit 8 set; it is not a response to the Bridge that sent the bad request. Reading that source link's status clearing alias acknowledges the link error and its request; the deassertion packet goes out only after every enabled request is acknowledged. A legal destination 8 to F does not become illegal because nothing is attached or training failed: such a port has its own attachment and alive state. A transmit retry that reaches the programmed limit sets status bit 5 on the destination link; the auxiliary timed-out-source bits record which input ports had packets discarded while the Crossbow drained traffic backed up behind that link, and link control bit 5 enables the request bit for the failed destination link on the same route. The specification's architectural prose also describes a packet-destination time-out on the source controller; its register table reserves bit 2, as do the public headers, and the one shipped consumer that names it, the IRIX 6.5.7 fault analysis, defines a mask for bit 2 and never applies it (see the link status paragraph): unknown for the hardware, would be settled by provoking a destination time-out and reading link status.
- **From the Bridge's side (a reading of the Bridge ASIC Specification rev 4.0 that was not re-read against the page; rated established; the bit 9 read-timeout part is on [the Bridge routing page](../bridge/routing-and-diagnostics.md)).** For a 32-bit direct-mapped or translated DMA request the destination widget comes from the programmed map, and widget 0 is a legal destination on that path: the request is either a valid register transaction or a widget 0 register access error, never an illegal-destination error. The 64-bit address form carries the destination in bits 63:60 and cannot reach widget 0; which Bridge or Crossbow error, if any, a zero there produces is unstated (unknown). A Bridge never asks for a response to a DMA write it sends, so a dropped write leaves no write-completion error. A DMA read reserves a response buffer; with no response the Bridge's own request timer sets interrupt status bit 9, captures the PCI address, response buffer number and requesting device in response-buffer reset group 4, and sends its separate error interrupt through its own destination. The Crossbow link interrupt and this later Bridge interrupt are different reports with different destinations and acknowledgements.
- **Which register a guest touches to see a port.** Link status `0x110` bit 31 (alive) and link auxiliary status `0x138` bit 5
  (widget present), per port at a stride of `0x40` from `0x100`; the table above grades each. Which widget sits behind which
  port is in [the family page](family.md#which-widget-sits-behind-which-port).
- **Link reset byte order and offset.** The write is a 32-bit store to slot `+0x30` plus 4, absolute `0x134 + 0x40 * (port - 8)`
  from widget 0's base. Shipped code writes 0 or 1 and never reads the value back as meaningful, so byte order does not
  matter to what the chip does (inferred). See [link reset](family.md#link-reset-who-issues-it-what-the-widget-sees-what-software-expects).

## Behaviour notes

Source for items marked "spec": the Crossbow ASIC Specification, revision 12.0, November 1996 (pages 19, 64 to 66, 79 to 81,
84, 87 to 90, 93, 99), established as the specification's text; "established" items are from IRIX and OpenBSD.

- **Clearing idiom (spec).** The crossbar-wide status and each port's status have a second address, the read-and-clear alias:
  a read returns the value and negates the error bits; clearing a port's status also acknowledges its auxiliary error
  information. There is no write-one-to-clear anywhere in the chip, and writing to a read-and-clear register is an error.
  The Hub clears by modify register and by writing ones, the Bridge by a group-clear register, the Crossbow by reading an
  alias; a model copied from one will get the others wrong.
- **The error command word gates further logging (spec).** Once it holds a command word no later error is recorded until
  software writes to it; that write also clears both error address registers and the data is discarded.
- **Offset `0x50`** is the target flush register in the common widget layout, and on the Crossbow the read-and-clear alias
  of the widget 0 status register (spec). OpenBSD's header names it for the generic purpose.
- **Widget 0 status and control (spec).** Status holds the eight per-link interrupt request bits at 31:24, the widget 0
  interrupt request at 23, a register access error at 5, a crosstalk error at 2 and a multiple error at 0; control carries
  the matching enables at 5 and 2. The specification gives control bit 1 a connection-timeout interrupt enable while its
  own status register calls bit 1 reserved; where a Crossbow would report that condition is settled by neither the
  specification nor the headers. One shipped consumer does read status bit 1: the IRIX 6.5.7 fault analysis for Origin 2000 class
  systems tests mask `0x2` of the saved widget 0 status, calls it a Crosstalk error, and then takes the source widget from
  command word bits 27:24 to blame that port's board (established, IRIX source). It is the XBridge's connection
  time-out bit; it says nothing about whether a Crossbow ever sets it.
- **Widget 0 status and control: exact masks and clearing scope (spec pp. 88 to 90, established as the specification's text).** Status (`0x08`) has the defined bits 31:24 (link F down to link 8 interrupt request), 23 (widget 0 interrupt request), 5, 2 and 0; the combined mask is `0xff80_0025`; bits 22:6, 4:3 and 1 are reserved and every bit resets clear. An interrupt-request bit means only that the link or widget 0 attempted to send an interrupt, not that the host received a new packet: the attempt can fail while another interrupt is outstanding. Control (`0x20`) has interrupt enables at bits 5, 2 and 1 (mask `0x0000_0026`, all reset clear): 5 for a register access error, 2 for a Crosstalk error, 1 for a connection time-out error whose status bit the same specification does not give a place (status bit 1 is reserved). A read at the clearing alias `0x50` negates the register-access, Crosstalk and connection time-out error bits and, as a side effect, the widget 0 interrupt request; it does not clear the eight link requests, which clear only when each link's own status clearing alias is read. The specification's clearing prose also names the connection time-out without resolving its missing status bit: unknown; would be settled by a Crossbow that reports a destination time-out of widget 0's own response or interrupt packet, read through status.
- **Interrupt sequencing (spec pp. 64, 65, 129, established as the specification's text).** Each enabled condition sets an interrupt-request line that stays active until its status bit is cleared. The first condition makes widget 0 form a doubleword write to the target and address in the interrupt destination registers, data bits 7:0 the vector and bit 8 set. Only one assertion is outstanding at a time however many conditions arrive; later conditions accumulate without another packet. When every link's and widget 0's request has been cleared, a second doubleword write carries the same vector with bit 8 clear. Clearing the host's own interrupt does not acknowledge the Crossbow's status flags. Error-command logging is a separate first-error latch, re-armed only by writing the error command word. The specification advises acknowledging through status rather than disabling an interrupt bit during normal service (p. 64). Disabling a link's enable suppresses that link's request without clearing the sticky error; if that was the last active request, the deassertion packet follows (p. 129). Not stated, so unknown: whether enabling notification after an error has already latched replays the interrupt, whether the same rule applies to widget 0's own control bits (p. 129 names link status and control), and which destination or vector the deassertion uses if software changes the destination while an interrupt is outstanding. Would be settled by the full Crosstalk interface specification, or a Crossbow with an outstanding interrupt whose destination is rewritten and whose host interrupt register is read.
- **Link control bit 31** is the interrupt enable for the link-alive event (spec); OpenBSD's constant names the same position
  "alive", which is the status register's meaning. The link status register's five link-level error flags are at bits 7
  down to 3 and bit 2 is reserved.
- **Arbitration registers (spec).** Each holds a guaranteed-bandwidth count and a remainder weight for four source links,
  the upper register covering links 8 to B and the lower C to F. A link cannot send to itself, so the self-referring field
  is reused for widget 0 and should be programmed to `0x1f`.
- **Packet timeout.** The specification's prose gives `0xffffff` while its table declares a 20-bit field defaulting to
  `0x0fffff`; the table value is used (the prose cannot fit the field).
- **Routing and DMA (spec).** The crossbar switches packets between widgets and has no descriptors or DMA engine. A device
  issuing a 64-bit address cannot reach widget 0; that restriction is specific to the 64-bit form and does not make widget 0
  illegal for a 32-bit mapped request.
- **Base Origin 200 (established, OpenBSD).** There is no Crossbow on the Origin 200 base module; widget 0
  presents the Bridge's identity (vendor `0x36`, part `0xc002`), and OpenBSD, which reads widget 0's identification on
  every boot, then takes its single-bridge path and probes widget 8 alone. When the configuration graph reports the node's
  crossbar widget as 0 it substitutes `0xa` as the interrupt-carrying widget, a number that lands in the target-widget field
  of the Bridge's interrupt packets.
- **Why a base Origin 200 shows widget 0 at all (established, IRIX 6.5.7 firmware source; the Origin 200 Owner's Guide 007-3708-002 figures).** The Hub has one Crosstalk link and the Bridge is on its other end, with no switch between. Nothing routes by widget number, so every widget address the Hub emits reaches the same Bridge, widget 0 included; widget 8 is a number the firmware chooses, not a position. The vendor firmware's two link-end probes both read widget 0's identification, branch on the part number, and when they find a Bridge note in a comment that a directly connected bridge may be given any widget number the firmware wants, and both then pick 8, avoiding 0 for a stated problem with error handling there. The firmware reads the identification at widget 0 and does not return to it. The Owner's Guide figures show no Crossbow in the base machine (a passive jumper sits where the GIGAchannel adapter board goes), and a real Origin 200's IRIX inventory lists an ASIC HUB, an ASIC BRIDGE at widget 8 and no crossbar. This release-6.5.7 comment is the only source for the widget-number freedom; the shipped 6.5-base firmware was not read.
- **How OpenBSD uses it (established; not re-read against the source).** OpenBSD panics outright if widget 0's identification does not read. A Crossbow identity (part 0, manufacturer 0) sends it down the full-crossbar path: probe order from the configuration graph when present, otherwise a base-I/O order that tries widget 15 before widget 8. The Bridge identity (vendor `0x36`, part `0xc002`) makes it conclude there is one directly attached bridge, say so in a comment naming the Origin 200, and probe widget 8 alone. Both paths reach the Bridge on this machine; they print different things and consult the configuration graph differently.
- **Where the revision changes behaviour.** Revision codes and the IP53 integrated crossbar are in
  [family.md](family.md#2-revision-codes).

## Errata and driver workarounds

The specification (revision 12.0, section 3.4 "Function Errata", printed pages 93 and 94, read from the Library's text of the
document) lists four known defects of the chip. Spec statements, rated established as the specification's own text:

- **Read-and-clear is not atomic.** An error can arise and be cleared inside a two-cycle window between the read and the
  clear without being seen, so the read-and-clear alias should be kept for clearing errors in normal operation.
- **Link reset with a response.** A link-reset register written with a Crosstalk write-with-response packet returns no
  response; the workaround is to write it with an ordinary write request only.
- **Double overflow.** If every input packet buffer is full and another packet arrives, the source and destination ports can
  hang. This can happen only when a widget is programmed to believe the Crossbow has more than four input packet buffers.
- **Microlan.** The NIC register can be read and written but the one-wire controller behind it does not work.

Also in the same section, as a note for designers: the Crossbow routes a fixed number of micropackets chosen by packet type and
data size and ignores the tail bit. Printed-page defects of the specification and the OpenBSD naming differences are in
[Behaviour notes](#behaviour-notes).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register inventory](#register-inventory), [per-link register fields](#per-link-register-fields-crossbow-asic-specification-rev-120-pp-77-to-81-established-as-the-specifications-text) and [family.md](family.md#4-register-map) |
| reset values | [family.md reset values](family.md#5-reset-values) and [Reset expectations](#reset-expectations) |
| bring-up sequence | [family.md link-up, reset and port mapping](family.md#6-link-up-reset-and-port-mapping) and [Access sequences](#access-sequences) |
| interrupts | [family.md error path](family.md#the-error-path) and [Behaviour notes](#behaviour-notes) |
| DMA and descriptor formats | Not applicable: the crossbar switches packets between widgets and holds no descriptors or DMA engine; its routing rule for 64-bit addresses is in [Behaviour notes](#behaviour-notes) |
| byte order | [Xbow overview](#xbow-crossbow): registers are 8-byte slots accessed as 32-bit words at slot offset plus 4, and link reset byte order does not matter ([Where common bring-up questions are answered](#where-common-bring-up-questions-are-answered)) |
| error behaviour | [Error reporting for a refused or timed-out register write](#error-reporting-for-a-refused-or-timed-out-register-write) |
| timing and ordering | [family.md training and timing](family.md#training-and-timing) and [warm reset](family.md#warm-reset-on-a-crossbow-and-what-the-code-5-fences-change) |
| revision differences | [family.md revision codes](family.md#2-revision-codes), [what identifies the chip](#what-identifies-the-chip-established-xbow_attach-in-xbowo-read-in-full) and [the warm-reset fences of code 5](family.md#warm-reset-on-a-crossbow-and-what-the-code-5-fences-change) |
| software expectations | [Routines of the IP27 kernel that keep the widget and switch records](#routines-of-the-ip27-kernel-that-keep-the-widget-and-switch-records-ip27unix) |
| pixel formats and arithmetic | Not applicable: the crossbar carries packets, never pixel data |
| algorithms | [Behaviour notes](#behaviour-notes) (arbitration bandwidth and remainder weights) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [family.md: which widget sits behind which port](family.md#which-widget-sits-behind-which-port) |

Checklist: complete

## Open

See [the open questions](../../questions/README.md): the PROMs' large crossbar routines (initialisation, credits, arbitration, diagnostics) that
take their window pointer from a record field, the input-buffer flush use, the packet time-out, LLP control and
arbitration reload values. The interrupt vector assignment the three kernels program into `0x30` and `0x38` is answered in "Which interrupt vectors fire?" above (58 on IP30, a run-time level in 64 to 127 on IP27 and IP35); what the PROM images program there was not searched (one Octane2 read after PROM start-up shows `0x3a080000` and `0x80`, vector 58 to HEART's interrupt register, see [Measured on an Octane2](#measured-on-an-octane2)), and the PROM routines reach the crossbar through a window pointer held in a record field that the census does not follow (the route is to resolve that field from each PROM's initialisation routine to its allocation).

## Used by

- [Xbow routines of the IP30 kernel](../../software/kernel/ip30/xbow-routines.md)

## Cold read

Last read at 404c3c8e34b6 on 2026-12-21: 4 gaps fixed, 10 hardware-only, 8 model approximations listed below.

- The model's illegal-destination attribution (to the receiving port) and its choice to drop, without logging, a request to a legal port whose link is down are not in the page; the specification names the flag only.
- An empty port on the Octane crossbar reads the 8-bit width bit beside failure mode, and no empty port records receiver errors or retry counts; four of the five measured empty ports do show them.
- Performance counters reset to zero and drop bit 23; the measured board reads bit 23 set after the PROM.
- The resource lock's acquire and release rule is copied from the XBridge model; the page rates it inferred for a code-5 Crossbow.
- The reset fences reset to `0xff` and keep a programmed value across a warm reset; the page rates both inferred.
- A store to the read-only error address registers fails and logs a register access error on the Crossbow but completes on the integrated crossbars; the page has only the specification's text.
- The Origin 2000 model reports revision code 2 and the Octane machines code 5; which revision each module shipped with is unknown.
- The GIGAchannel link-to-widget mapping is a model choice.
