# PIC rows the SHub 1 PROM touches at the end of attach: what each needs, which machines serve it, and what a shared PIC model must keep

Question. A model run of the Prism boot logged 43 accesses to the PIC window as unsupported: `+0x08`, `+0x20`, `+0x120`, `+0x200` to `+0x218` and `+0x290`. What does the PROM do with each row, which of the Altix 330, Altix 350 and Prism serve that row, and what does it mean for a PIC model that other machines share?

**Image and method.** `shub1snprom.bin` of snprom 10.54 (SAL 5.04, sha256 `51ccf9ad...34617`, flat at `0xffa00000`). Every address below was read in an `ia64-linux-gnu-objdump` listing of the same bytes (`-D -b binary -m ia64 --adjust-vma=0xffa00000`); nothing was run and no hardware was read. The row table, the `+0x290` chain and the Device-register bit operations are on [the PIC page](README.md#what-an-opbrick-pic-must-answer-at-the-end-of-the-attach-read-2026-11-27-the-accesses-a-prism-model-run-could-not-answer); this page gives the exact `+0x20` bit operations and the machine split. Linux half: linux-sn2 tag `v7.3-rc3-epic1-sn2-gpu` (`69571599c577`).

**Grades.** *established*: read in the listing. *software expectation*: what the PROM or Linux needs, never a silicon fact. *inferred*: reasoned, reason given. *unknown*: not settled, with the route. The per-head counts come from one model run and are model behaviour, not hardware.

## Answer in short

Only `+0x290` (`rrb_status`) must read 0 for a freed read-response buffer, or the PROM waits for ever (established). `+0x08` (`wid_stat`) may be any value; bit 33 clear means conventional PCI. `+0x20` (`control`), `+0x120` (`intr_device`) and `+0x200` to `+0x218` (`device[0..3]`) are plain 64-bit storage that returns what was written. Details, the exact bit operations and which machines serve each row follow.

## 1. The `+0x20` sequence

The model run's write to `+0x20` was `0xaf00400f`. That is what the model's register held after the PROM's read-modify-write, not a constant the PROM stores. The accessor chain in `pic_attach2` (`0xffb6d9c0`) is a read, a series of mask operations on the value read, and a write (established):

| Step | Address | Operation on the 64-bit value read |
|---|---|---|
| read | `0xffb6e3bc` (call `0xffab3f40`) | `pcireg_control_get` |
| bits 55:48 | `0xffb6e3c6`, `0xffb6e3dc`, `0xffb6e3f6`, `0xffb6e406` | AND `0xff00ffffffffffff`, OR in `bus << 48`, AND the same mask again: net zero (the one-bit-per-head index never survives; see [the bits 55:48 write](README.md#the-bits-5548-write-in-pic_attach2)) |
| bits 42:40 | `0xffb6e416` | AND `0xfffff8ffffffffff`: cleared |
| bit 62 | `0xffb6e426` | AND `0xbfffffffffffffff`: cleared |
| bit 61 | `0xffb6e446` | AND `0xdfffffffffffffff`: cleared |
| bit 31 | `0xffb6e466` | OR `0x80000000`: set, unconditionally |
| bit 29 | `0xffb6e4b6` | OR `0x20000000` when `(2 >> revision) & 1` is 0, so for every revision except 1 |
| bit 30 | `0xffb6e526` | AND `0xffffffffbfffffff` when `(14 >> revision) & 1` is 1, so for revisions 1, 2 and 3; never set on this path |
| bit 21 | `0xffb6e536` | AND `0xffffffffffdfffff`: cleared |
| write | `0xffb6e55c` (call `0xffab41f0`) | `pcireg_control_set` |

The revision tested is the low nibble of a word in the bus record: the one at `+0xc0` when the record's chip-type halfword (`+0x34`) is 2 (a PIC), at `+0xc4` otherwise (`0xffb6e476`, `0xffb6e4e6`). That it is the PIC's own identification revision is inferred from the packing in the TIOCP path, not read for the PIC. Every other bit is whatever the register held: the `0x0f00400f` part of the run's value (bits 27:24, 15:12 = 4, bits 3:0) was the model's.

What the PROM therefore needs of `+0x20` is a 64-bit register that returns what was written. It does not read it back after the write (the next accesses are the interrupt and Device set-up). Bit 31 (`par_en_ate`) and bit 29 (`par_en_req`) are PIC-header names; a mask that drops them loses nothing the PROM tests, but loses the value a later read-modify-write by the PROM, Linux or the EFI would see (Linux touches only bit 21, `PCIBR_CTRL_PAGE_SIZE`, in `pcibr_bus_fixup`).

The accessor family is shared with the TIOCP: `pcireg_control_set` (`0xffab41f0`) dispatches on the identification word (part `0xd102` or `0xd112` with manufacturer `0x24` is type 2, a PIC; `0xe000` or `0xe010` is type 3, a TIOCP: listing `0xffab4260` to `0xffab432c`). The SHub 1 TIOCP attach `tiocp_attach` (`0xffb47420`) has its own copy of the control sequence with the same masks plus a set of bit 30 (`movl 0x40000000` at `0xffb47f86`), so a TIOCP row differs from a PIC row only in that bit.

## 2. Row by row

All accesses are 8 bytes at `W + offset`, `W` the PIC's widget window. "Heads" are the PIC's two buses; each is attached once by `pic_attach2`.

| Row | What the PROM does with it | Needs back | Grade |
|---|---|---|---|
| `+0x08` `wid_stat` (R, 1 per head) | `pcireg_mode_get` (`0xffab4cd0`): `ld8.acq` at `0xffab4ef6`, bit 33 extracted at `0xffab4f06`, called from `0xffb6dd1c`. Bit 33 becomes bit 0 of the bus record's speed-and-mode halfword | Any value. 0 (conventional PCI) takes the short path; bit 33 set adds a per-slot step (`0xffb37010`, called at `0xffb34fbc`, `0xffb3500c`, `0xffb3592c`, `0xffb48d8c`, `0xffb6f13c`) made of PCI configuration accesses through `0xffb38c60`, `0xffb3c0c0`, `0xffb3c330`. That step's configuration traffic is not decoded | established (access); unknown (what the PCI-X step reads and writes) |
| `+0x20` `control` (R then W, 1 per head) | the sequence in section 1 | plain 64-bit storage | established |
| `+0x120` `intr_device` (W, 1 per head, plus the DMA-flush set-up's per-slot field edits on head 0) | `movl 0x6db6db` at `0xffb6e376`, call `0xffaba9c0` at `0xffb6e38c`: 24 bits, eight 3-bit fields, each 3 (all eight lines to device 3) | plain storage; later edits are read-modify-write of one field (`7 << 3n` cleared, `slot << 3n` ORed) | established (the first store); the DMA-flush edits are inferred, as on the PIC page |
| `+0x200` to `+0x218` `device[0..3]` (R then W, per slot) | `pcibr_slot_device_init`-equivalent at `0xffb37e70`: read, clear bit 27, set bit 25, set bit 18, clear bit 13, bits 11:0 := `(window >> 20) & 0xfff`, bit 12 set for slots 0 to 2 and cleared for slot 3 (PIC revision 1: bits 27 and 25 both cleared). Head 0's `+0x200` is written a second time with bit 19 (`swap_direct`) from the PROM's IOC4 endianness call (`pcibr_endian_set`, device little, wanted big) | plain storage. The written word depends on the window the PROM allocated, so a model must not hard-code `0x12041002`..: those were the model's read values plus these bit edits | established (bit operations); inferred (window field) |
| `+0x290` `rrb_status` (R, 26 per run: 10 and 16 by head) | `pcireg_rrb_status_get` (`0xffabd4e0`, `ld8.acq` of `+656` at `0xffabd710`) from `do_pcibr_rrb_clear` (`0xffb32c00`), once per read-response buffer freed: tests in-use bit `rrb` (15:0) and valid bit `16 + rrb`; loops while in-use is set; writes `1 << rrb` to `+0x298` only if valid is set | **0 when no read is outstanding.** A set in-use bit that never clears hangs the PROM (no timeout). A model that returns the last value written to the register instead of 0 is safe only if nothing wrote it | established (chain); the per-head counts 10 and 16 are not derived |

The five rows sum to 2 + 2 + 4 + 9 + 26 = 43 (head 0 20, head 1 23), so the run logged no other PIC register. The attach also calls the interrupt-destination and flush-read accessors later (`+0x38`, `+0x108`, `+0x130 + 8n`, `+0x50`: [PIC page, interrupt allocation](README.md#interrupt-allocation-and-the-pic-registers-it-writes)); those came after the 43 in the run and are outside this question.

## 3. Which machines serve each row

The PROM image is the same for all three machines: SGI's `README.snprom` for snprom 10.54 lists the Altix 330, 350, 3300, 3700, 3700 Bx2 and both Prisms for `shub1snprom.bin` (established as the vendor's statement; [images page](../../software/firmware/snprom/images.md)), and the code branches on neither product nor compute-board name (established, same page). So a row is served by a machine exactly when `pic_attach2` runs for one of its PICs, which needs the L1's I/O-board type letter (request `0x0013` with `0x0003`) to lower-case to `#`, `=`, `m`, `o` or `v` (established, [PIC page](README.md)). The row set does not otherwise depend on the machine; the values do.

| Machine | A PIC for these rows | Heads | Row effects that differ | Grade |
|---|---|---|---|---|
| Altix 350 | One PIC on the riser, two buses of two slots, base I/O card (IO9 or IO10) in bus 1 slot 1 | 2 | `+0x08`: real hardware may report PCI-X (bit 33) on either bus; every other row as section 2. Type letter: `o` is the only accepted letter that names a product that could be a 350 | PIC present: established (007-4660-001 p.105). Letter `o`: inferred; the ARM L1 would send `F` for an F brick, which the PROM rejects, so settle it with a captured `0x0013` reply |
| Altix 330 | One PIC on the node board: B0 133 MHz PCI-X, B1 66 MHz conventional PCI, plus bridges | 2 | `+0x08`: B0 plausibly 1, B1 0 (inferred from the bus modes). Whether the 330's L1 reports an accepted letter, and whether its PIC revision equals the 350's, is unknown | PIC present and bus modes: established (007-4790-001, Figure 3-4, [330 onboard devices](../../platforms/sn2/altix-330-onboard-devices.md)); everything else unknown |
| Prism (rackmount base compute module) | Inferred the same as the 350: it shares the IP57 node board and a PCI riser with a base I/O board | 2 | as the 350 | inferred ([Prism overview](../../platforms/sn2/prism.md)) |
| Prism (deskside) | Not established. The guide names eight PCI-X slots on four buses and never a PIC or TIOCP | unknown | If those buses are TIOCP rather than PIC, the rows are the TIOCP's (same accessors, `tiocp_attach`, control bit 30 set) and the PIC rows do not occur | unknown |
| XG2N module (TIO and TIOCA) | No PIC. Its L1 letters `l`, `^`, `b` select the TIOCA path, not these rows | 0 | none | established for the TIOCA letter gating ([TIO page](../tio/prom-access-shub1.md)) |

So the 43 accesses of the Prism model run are served by whichever Prism node carries a PIC; the model's choice of an OPbrick PIC on widget 15 (type `o`) is a topology choice, not something the image names.

## 4. Impact on a PIC model shared with other machines

What each row asks of a model, and what a change could break on the other users of the same register block (the Origin 350 and Tezro IP35 machines run the IRIX PIC code through the same accessors):

1. **`+0x20`.** Keep all 64 bits as plain storage, or at least bits 31, 29, 21 and 55:48 that the SHub 1 PROM and Linux touch. A model that masks the register to the bits it knows changes only read-back, so it cannot break a guest that never reads the dropped bits, but it hides the PROM's own read-modify-write. IRIX's PIC attach sets and clears bits in the same register, so keeping them is not new behaviour for those machines. Pin it with a qtest that writes the PROM's masked value and reads it back.
2. **`+0x08`.** Reads must return a value with bit 33 equal to the bus mode being modelled. Returning 0 is the conventional-PCI answer. If a machine's real PIC reports PCI-X, the model must also provide what the extra per-slot step reads (unknown).
3. **`+0x120`, `+0x200` to `+0x218`.** Plain storage; do not mask bits 25 and 18 of the Device registers (the PROM sets them) or bit 19 (it sets it for the IOC4 on head 0). Device-register contents depend on the PROM's window allocation, so a test that expects fixed words is a test of the allocator, not of the register.
4. **`+0x290`.** The wait loop in `do_pcibr_rrb_clear` (`0xffb32c70` to `0xffb32c9c`, no timeout) exits when the freed buffer's in-use bit (`1 << rrb`) reads 0, so reading the whole register as 0 is sufficient. A model that implements read-response buffer accounting must report no in-use or valid bit for a buffer the PROM frees, or the PROM hangs; `+0x298` accepts the clear write.
5. **Both heads.** Each head issues its own sequence; head 1's `+0x290` loop is longer (16 reads against 10) for a reason not derived, so a model must not assume the count.

## Still unknown, and what would settle it

- **What the per-slot PCI-X step (`0xffb37010`) reads and writes.** Route: decode `0xffb38c60`, `0xffb3c0c0`, `0xffb3c330` and their register arguments; needed only for a PCI-X-reporting head.
- **Which letter the Altix 330's and the Prism's L1 sends for the PIC's board.** Route: a captured `0x0013` reply (needs a real machine), or the ARM L1 1.62.1 handler for each brick family in the sysco repository.
- **Whether the Prism deskside has a PIC at all.** Route: a boot log of a deskside (the 2019 public logs do not say which shape), or the deskside's board photograph or parts list.
- **Why head 1 reads `+0x290` 16 times and head 0 10 times.** Route: count `do_pcibr_rrb_free` iterations for the slot ranges `pic_attach2` passes each head.
- **Reset values of every row.** No source states them. The one reset-relevant dependency is `+0x290` reading 0 when no read is outstanding (established above); `+0x08` bit 33 reports the bus mode, and how the chip senses it is unknown ([facts page](facts-outside-census.md#pci-or-pci-x-mode-of-a-head-and-where-software-reads-it)). Route: a PIC specification or a hardware read, which needs the owner's approval.
