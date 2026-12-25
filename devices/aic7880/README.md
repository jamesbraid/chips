# Adaptec AIC-7880 on the O2: host DMA, COMMAND-phase transfer and SCB storage

The O2's onboard SCSI controller is an Adaptec AIC-7880, a member of the AIC-7xxx and AIC-78xx family (the IRIX driver for it is called adp78, and the Windows NT driver is `aic78xx.sys`). No AIC-7880 book is held here. This page collects what the published Adaptec AIC-7870 Data Book says about the host-DMA path, DMA for the SCSI COMMAND phase and the SCB pages, and says how far each fact carries to the AIC-7880. The register offsets and fields are in [devices/aic7880/registers.md](registers.md), generated from `devices/aic7880/registers.toml`. What the O2's sequencer programs and drivers touch is on [register-use.md](register-use.md).

## Sources and grades

- **The source book:** Adaptec, *AIC-7870 Data Book*, SHA-256 `7f7d155bd5f6290766a4c27bbb18082e879288a01005c349128ede091e1218a5`. No printed revision is established. Page numbers below are PDF pages, with the printed page in parentheses where the source gave it.
- **Page references were rechecked against the book in part.** The register offsets, widths and block map (PDF 57, 60, 61, 63, 64), the LHADDR, HCNT, DFCNTRL and DFSTATUS definitions with their bit positions (PDF 139-140, 145-148), the SCBPTR and SCBCNT definitions (PDF 153), FUNCTION1 (PDF 104), the SDONE, DMADONE and SIMODE0 bits (PDF 84, 91), the BRKADRINT and ERROR text (PDF 141-144) and the PDF 130 unassigned-address text matched the cited pages. The remaining page numbers below were not individually checked.
- **Grade.** Every fact from the AIC-7870 book is graded inferred for the AIC-7880. The AIC-7880 is a sibling chip, and a sibling is not evidence for this chip's registers. A fact moves to established only when an AIC-7880 book or a measurement of this chip settles it. A pair such as "established, inferred" on a driver fact means the driver's behaviour is established and what it says about the AIC-7880 is inferred.
- **Exposure.** The register facts above come only from the published book. The section [What the shipped drivers do](#what-the-shipped-drivers-do) comes from reading the IRIX source of Adaptec's hardware interface module and from disassembling the shipped Windows NT driver, in the author's own words. The statements marked IRIX source in the identity basis, selection timeout and errata sections come from the same reading. Anyone who writes a clean implementation or review of the register map from the book alone should not rely on that section's source.
- **Second held book.** Adaptec, *AIC-7890A/7891 PCI Bus Master Ultra2 SCSI Host Adapter Chip*, stock 511683-00 Rev. B, August 1998. It describes a later family member and is used only to bound features of later parts; it is not an AIC-7880 specification.
- **Driver pins.** Line numbers cite the pinned tree named beside them. The Linux mainline at commit `db2ddb87143519e20a95aa36c60b36107b736a58` and OpenBSD `sgi-is-alive-at-7.9` at `2df91d80c104` number lines differently from the `linux-5.3` and OpenBSD `7011342f6a72` pins above, so the same driver fact can carry different line numbers on this page; always read the revision beside a number.

## Complete register map

The defs unit ([registers.md](registers.md), from `registers.toml`) maps every register the book defines for the AIC-7870, with offset, width, access, reset value and every field with its bit positions and values. It has 96 register entries (203 byte, halfword and word registers once the arrays are counted) and 249 fields: the PCI configuration header and device-specific bytes (PDF 62, 67, 106 to 129), the SCSI registers 0x00 to 0x1f, the scratch RAM at 0x20 to 0x5f, the sequencer registers 0x60 to 0x6f, the host registers 0x80 to 0x9f, and the SCB window at 0xa0 to 0xbf. [registers-extra.md](registers-extra.md) holds the identity and the sizes (SCB pages, queue depth, sequencer words, FIFOs), and the main unit holds the layout of the sequencer instruction word. Offsets 0x70 to 0x7f and 0xc0 to 0xff are unassigned or reserved, and what they read is unknown ([Register block map](#register-block-map-and-reserved-bytes)). The PCI configuration bytes the book does not list read zero (PDF 62).

- **Spaces.** A read register and a write register that share an offset are two entries: the write side (`SCSISIGO`, `CLRSINT0`, `CLRSINT1`, `NONE`, `DINDIR`, `CLRINT`) sits in the `aic7880_wr` space. The four high host address bytes sit in `aic7880_haddr_high`, selected by `DSLATTIME` `HADDLDSEL`. The configuration registers sit in `aic7880_pci_config`. Registers with the sequencer's alias `DS-` are the same registers, entered once.
- **Masks.** `ro`, `w1c` and `rsvd` are written where the book states them: bits it says always read zero or are read only, the PCI `STATUS` write-one-to-clear bits, and bits it calls not used or reserved. The book states no clear-on-read bit, so no `cor` mask is set. Self-clearing write bits (`CLRSTCNT`, `CLRCHN`, `SEQRESET`, `FIFORESET`, `FIFOFLUSH` and the clear-interrupt bits) are described in each field and are not `w1c`.
- **Reset values** are the book's init column and its bit-level `(0)` and `(1)` marks. A register whose value depends on a pin, the board or a conflict inside the book (`SBLKCTL`, `SEECTL`, `DEVSTATUS`, `STATUS`, `DEVREVID`, `QINFIFO` and the `xx` registers) has none.
- **Not chip registers.** The contents of the scratch RAM and the SCB pages, the `INTCODE` values and the sequencer program are firmware and driver convention. The book says the SCB contents are application specific (PDF 186) and its SCB definition page is not in the held copy, so the SCB window is one byte array.
- **Sequencer instruction layout.** The two instruction words in the defs unit follow the public driver's download code for parts before Ultra2: opcode in bits 28:25, return bit 24, source bits 15:8, destination bits 23:16 (branch address bits 24:16) and an immediate in bits 7:0 (inferred; the book gives only 512 words of 29 bits, PDF 4).
- **Book conflicts** the map resolves or leaves open are in [questions/aic7880-register-map.md](../../questions/aic7880-register-map.md).

### AIC-7880 against AIC-7870: identity basis

No AIC-7880 book is held, so the map is the AIC-7870 map applied to the AIC-7880 and every register fact is inferred. The two parts are related by the following, in order of strength.

- **The ID (established).** The book gives device ID 0x7078 and says the high byte may change by a metal change or by a value loaded after reset (PDF 108, 132). The public Linux driver's PCI ID table names 0x9004:0x7078 the AIC7870 and 0x9004:0x8078 the AIC7880, and gives the AIC-7880 the AIC-7870 feature set plus Ultra transfers. The shipped IRIX kernel module for the O2 registers vendor 0x9004 with devices 0x8078 and 0x8178 in its initialisation routine (the whole routine read in the IP32 `adp78.o` object, `adp78init`, a table of two PCI registrations). 0x8178 is the ID the Linux table gives an add-in board with the same chip family. A published IRIX `hinv` of an O2 (the owner collection page held in the Library as `sgi-hw/bukosek-sgi-o2-collection.html`) lists "PCI Adapter ID (vendor 0x9004, device 0x8078)" for PCI slots 1 and 2 and two "Integral SCSI controller ... Version ADAPTEC 7880" entries, so the O2's two onboard chips report device `0x8078` (established, one machine; its slots 1 and 2 are the PCI device numbers of the two controllers, as in the OpenBSD and NetBSD captures below). IRIX's driver treats `0x8178` as an optional add-in card: the high-byte termination set-up runs only for that ID (IRIX 6.5.7 source), which the onboard chips never match. The `DEVICEID` value read on an O2 is therefore `0x8078` (established); that it is the chip's value before firmware touches it is inferred.
- **What differs (inferred).** The device ID's high byte, the revision (the book gives 0x01; an OpenBSD report from one O2 prints 0x00 for both controllers, see [Observed on O2 controllers](#observed-on-o2-controllers)), and Ultra SCSI: `SXFRCTL0` bit 5 `FAST20`, which the AIC-7870 book calls not used, is established for this chip, from the Linux register file (the AIC-7880 feature set adds Ultra) and by the shipped IRIX driver, whose `Ph_ClearFast20Reg` in the IP32 `adphim.a` clears it together with the per-target Ultra enable byte in scratch RAM. The Linux rate table pairs `SCSIRATE` `SXFR` values 0, 1 and 2 with `FAST20` (established, inferred); whether the AIC-7880's input clock differs from the sibling's is unknown. The Linux file also names registers at 0x1a and 0x1b for other chips that the book calls spare.
- **IRIX.** The driver reaches the chip through Adaptec's hardware interface module in the IP32 `adphim.a` (`Ph_LoadSequencer`, `Ph_EnableNextScbArray`, `PH_ScbSend`, `PH_ScbCompleted`). `Ph_ClearFast20Reg` (the `SXFRCTL0` bit 5 clear above) was read in the shipped object. The initialisation and reset path of the same module was read in the IRIX source and is written up in [What the shipped drivers do](#what-the-shipped-drivers-do). The shipped IP30, IP27 and IP35 kernel object lists hold no `adp78` or `adphim` object (the Octane's SCSI object is `ql.o`), so the Octane does not use this driver (inferred).

## Register window

- The host-DMA registers are selected by `HADDLDSEL` bits 1:0 = 0 (inferred; PDF 135). `HADDLDSEL` is bits 1:0 of `DSCOMMAND1` (the book's `DSLATTIME`), at offset `0x85`, in the public OpenBSD `aic7xxx.reg` (a sibling-chip driver for the whole family: **inferred** for this chip, not read from an AIC-7880 document).
- Byte registers 0x88 to 0x8b hold the 32-bit host PCI address. Writing it also loads `SHADDR`, the SCSI-side address, which sits at 0x14 to 0x17 with the least significant byte first (inferred; PDF 58–59, 93).
- Bytes 0x8c to 0x8e hold the 24-bit host count (inferred; PDF 139–140). Byte 0x8f is reserved; see the block map below.
- `DFCNTRL` (0x93) and `DFSTATUS` (0x94) are in the defs unit with every bit position (inferred; PDF 145 to 148).
- The 64-bit (DAC) address modes and the SFUNCT test modes are outside this page.
- The sequencer and the host share most device registers. A host access to one of them while the sequencer runs causes an Automatic Access Pause: an unlatched pause that delays the access and ends when it completes. A latched `PAUSE` avoids the delay (inferred; PDF 130, 138). The registers the host reaches without any pause are `HCNTRL`, `INTSTAT`, `CLRINT`, `ERROR`, the device-space ID bytes (`DSVENDID`, `DSDEVID`) and the host completion queue (`QOUTFIFO`, `QOUTCNT`). Only the host reads `QOUTFIFO` and writes `CLRINT`; the sequencer writes `QOUTFIFO` and `INTSTAT` and cannot read `QOUTFIFO` or write `CLRINT` (inferred; PDF 58-63, 143, 149, 198).
- PCI `COMMAND` (config `0x04`): the book makes bits 0, 1, 2, 4, 6 and 8 writable (I/O space, memory space, bus master, memory write and invalidate, parity error response, SERR# enable) and bits 9, 7, 5 and 3 read zero; bits 15:10 are not listed (inferred; PDF 109-110). `BASEADR0` (config `0x10`) is a 256-byte I/O window: bits 31:8 are writable, bits 7:2 read zero, bit 0 reads one and the register resets to 1 (inferred; PDF 119). On the O2 the PROM writes `COMMAND` = `0x0046` (memory space, master, parity response; no I/O space, no memory write and invalidate), cache line size `0x20` and latency timer `0x10` ([MACE base page](../../platforms/ip32/mace-base.md#what-the-prom-leaves-in-the-onboard-scsi-functions-configuration-space)).
- The book tells software to keep PCI `COMMAND` zero until the base registers are programmed (inferred; PDF 109-110). `BASEADR1` is a 4 KiB allocation, and the 256-byte register file repeats in every 256-byte slice of it (inferred; PDF 119-120).
- Established (drivers): the register file is reached at BAR0 (config `0x10`, I/O) and BAR1 (config `0x14`, memory). Linux reserves 4 KiB of BAR1 but maps the first 256 bytes (Linux mainline `db2ddb87143519e20a95aa36c60b36107b736a58`, `aic7xxx_osm_pci.c` lines 335-358) and enables bus mastering and memory or I/O decode separately (`aic7xxx_pci.c` lines 758-762, `aic7xxx_osm_pci.c` lines 369-430). OpenBSD enables memory access outside i386, SGI included, and tries the memory window first. The IRIX 6.5.30 IP32 setup maps 1,024 bytes of BAR1, which is a software length and not a BAR size. OpenBSD's O2 bridge code clears I/O BARs while it configures these devices and lets the driver assign resources (`sys/arch/sgi/pci/macepcibridge.c` lines 783-839, OpenBSD `sgi-is-alive-at-7.9` `2df91d80c104`).
- Established (O2 Ultra visibility): OpenBSD's O2 PCI configuration read ORs `REXTVALID` (`0x1000`, doubleword bit 12, which is `DEVSTATUS` bit 4) into reads of config offset `0x40` for devices 1 and 2; without it the `ahc` driver disables Ultra (`macepcibridge.c` lines 380-401, `sys/dev/pci/ahc_pci.c` lines 603-606 and 950-960). That is a driver workaround, not a value the chip or the MACE bridge returns. Linux's O2 PCI quirk (`arch/mips/pci/ops-mace.c` lines 19-28 and 63-68) also makes Ultra visible to `ahc`, and its comment says the board lacks the external parts the driver usually checks.
- Unknown: the value the O2 chip returns at config `0x40` bit 12; would be settled by a read-only configuration read of an O2 controller.

## Register block map and reserved bytes

The device register block runs from 0x00 to 0xff. The sequencer reads and writes the same addresses through its own `DS-` alias (inferred; PDF 57).

- SCSI registers: 0x00 to 0x1f.
- Scratch RAM: 0x20 to 0x5f.
- Sequencer registers: 0x60 to 0x6f.
- 0x70 to 0x7f: unassigned (inferred; PDF 57, 64, 130).
- Host, SCB and data FIFO registers: 0x80 to 0x9f.
- SCB array: 0xa0 to 0xbf.
- 0xc0 to 0xff: reserved (inferred; PDF 57).

Byte 0x8f is reserved. The book says reads return zero and writes are ignored, and that a read of an unassigned device address returns the last value driven on the bus, except at 0x8f, which always returns zero (inferred; PDF 130, 140). The register summary on PDF 64 says instead that all unassigned register locations return zero. The book does not reconcile the two, so the read value of an unassigned address is unknown; a read of an unassigned offset on an O2 controller, or an AIC-7880 book, would settle it. The defs unit has an entry for `0x8f` (`rsvd_8f`) and none for the unassigned addresses.

- **Where the 7890A differs from the 7870 layout used here (established by sibling; inferred for the AIC-7880).** In the AIC-7890A/7891 book (stock 511683-00 Rev. B, register summary printed p. 4-10 and DSCOMMAND0 description printed pp. 4-110 to 4-111) DSCOMMAND0 bit 2 is the read-only `RAMPSM` status bit, where the AIC-7870 book has the read-only copy of the PCI PERRESPEN bit there (this page's `dsperrespen`). The same book puts `TARGIDH` (target ID high, with `TARGIDL` at `0x1b`; summary printed p. 4-8, description printed p. 4-89) at offset `0x1c`, where the AIC-7870 book has `SLEEPCTL`. `TARGIDH` belongs to target mode, which the O2 does not use. The public drivers read RAMPSM from the DEVCONFIG word at PCI configuration offset `0x40` on the AIC-7880 (the byte this page calls `DEVSTATUS`), which matches the 7870 layout rather than the 7890A's, so the 7870 layout is the reading used here. Whether the AIC-7880 follows the 7870 at `0x1c` and DSCOMMAND0 bit 2 is inferred, not read from an AIC-7880 book. No O2 driver accesses chip offset `0x1c`: the NT miniport has no access at it (its `SBLKCTL` accesses are at `0x1f`; positive control for the search), and the IRIX interface module's `0x1c` is `SBLKCTL` as seen from the big-endian CPU (chip `0x1f` at CPU `0x1c` under the address XOR rule in [Byte order](#byte-order)), read and written with bits 7:6 cleared in the shipped object. IRIX defines no `SLEEPCTL`, and the public Linux register file has none. So the model's handling of chip `0x1c` (read zero, writes ignored and logged) is not exercised by IRIX, the PROM or NT.
- **SEECTL footnotes (inferred for the AIC-7880; AIC-7870 book PDF 162, printed p. 4-93, footnotes 1 and 2).** `EXTARBACK` (bit 7) and `EXTARBREQ` (bit 6) read the levels of the pins `EXTARBACK#` and `EXTARBREQ#`, sampled at reset. The book expects `EXTARBACK#` to be high in a multi-user configuration and low in a single-user one, and it has a weak internal pull-up that may need an external one. `EXTARBREQ#` needs an external pull-up for multi-user use. `SEEDI` (bit 0) is expected to read high after reset when the board provides an external pull-up, and is otherwise unknown. `SEERDY` (bit 4) goes inactive on every write to SEECTL and returns after 800 ns; after SEEMS is first set it stays inactive until `EXTARBACK#` is sampled asserted in response to `EXTARBREQ#`, so it is also the grant indication. The book gives no figure for the O2 board's pin levels. Unknown: what an O2 reads from SEECTL bits 7, 6 and 0 at reset. Would be settled by an O2 register read after reset or the board schematic.

## Error and interrupt registers at 0x91 and 0x92

- `INTSTAT` (0x91) and the write side of `CLRINT` (0x92) are in the defs unit, with their bit positions. `CLRINT` bit 4 clears the parity error causes, bit 3 clears `BRKADRINT`, and bits 2 to 0 clear `SCSIINT`, `CMDCMPLT` and `SEQINT` (inferred; PDF 141–144).
- The read side of 0x92 is `ERROR`: bit 6 `PCIERRSTAT`, bit 5 `MPARERR`, bit 4 `DPARERR`, bit 3 `SQPARERR` and bit 2 `ILLOPCODE`. Bits 1 and 0 read zero. Writing `CHIPRST` clears `ILLOPCODE`, and RST# clears every latched bit. `PCIERRSTAT` clears only when the PCI status causes clear (inferred; PDF 144).
- `DSPCISTATUS` (0x86) selects the FIFO threshold in bits 7:6. Its bits 5:0 mirror six PCI status bits and writes do not change them (inferred; PDF 136).
- The queue-in FIFO is at 0x9b and the queue-in count at 0x9c. The book's register table (PDF 63), its description (PDF 155) and its bit summary (PDF 69) all put the queue-in FIFO at 0x9b (inferred). The PDF text layer of the table reads `M98`, but the page image prints `M9B`: the text layer is wrong here. The book describes 0x98 as a reserved address (PDF 160).
- The queue-out count is at 0x9e, read by the host only (inferred; PDF 61). The queue-out FIFO read by the host is at 0x9d in the book's description (PDF 149), SCB table (PDF 63) and bit summary (PDF 68), and in the public Linux register file (inferred). The host register table on PDF 61 prints 0x9c, which is the queue-in count's address: a printing conflict in the book, listed in the questions.

## Host DMA

- Host DMA needs `HDMAEN`, a nonzero host count, the FIFO start condition, PCI command master enable, and I/O or memory decode (inferred; PDF 135–136, 139–140, 145–148, 184–185).
- A zero host count inhibits host PCI requests. Writing zero to the count, or toggling `HDMAEN` alone, makes no `HDONE` transition (inferred; PDF 139–140).
- Loading a nonzero host count clears `HDONE` (inferred; PDF 139–140).
- `HDONE` means the host count is zero and the last host-block transfer has finished, including any temporary host-block bytes. It does not wait for a full FIFO word (inferred; PDF 139–140, 145–148).
- Load the address, count and direction while host DMA is stopped, then write `FIFORESET` before setting `HDMAEN` (inferred; PDF 139–140, 145–148). `FIFORESET` empties valid FIFO state, resets the word pointers and takes the byte offset from `LHADDR` bits 2:0.
- `FIFOFLUSH` has no effect on an empty FIFO, and the book says several DFCNTRL functions may be combined into one write (inferred; PDF 145), but it does not name the `FIFORESET` plus `FIFOFLUSH` pair.
- A full FIFO stops PCI reads. An empty FIFO stops PCI writes (inferred; PDF 145–148).
- Clearing `HDMAEN` stops further host requests without losing accepted bytes, count or status. Poll for the acknowledgment before reloading registers (inferred; PDF 139, 145–146, 184–185).
- To resume the same transfer, reuse its saved address, count and FIFO. The book does not allow a different `LHADDR` for the same transfer without reinitialising the FIFO. A new segment can take a new address only after the earlier host transfer has finished and its FIFO bytes are consumed or flushed (inferred; PDF 139, 145–146, 184–185).
- Changing `DIRECTION` needs every transfer enable clear, with each acknowledgment seen (inferred; PDF 145–146).
- For PCI-to-FIFO with no SCSI transfer, clear `HDMAEN`, poll for the zero acknowledgment, then drain the FIFO through `DFDAT` at 0x99 (inferred; PDF 139, 145–146, 184–185; register table PDF 63).
- For FIFO-to-PCI, do not enable another FIFO writer while `DFDAT` supplies bytes (inferred; PDF 145–146).
- Unknown: whether the chip fetches bytes outside the requested interval to fill a partial FIFO word. The book extract does not say.
- The book says a partially stored quad word of one to seven bytes does not clear `FIFOQWDEMP` (inferred; PDF 147). Still unknown: whether `FIFOQWDEMP` stays set while valid bytes fewer than a full word are being moved, and whether a six-byte command can run from a partial word. The extract gives the status bit but no timing example.
- `DFDAT` (`0x99`) is an 8-bit host and sequencer port: a read takes one valid FIFO byte and a write stores one. `LHADDR[2:0]`, loaded before `FIFORESET`, sets the first byte position of each data path (inferred; PDF 145-148, 184-185). The book's Table 5-11 gives different start offsets per port: for an address with low bits 4 the host port starts at offset 0 and the sequencer and SCSI ports start at offset 4, and bytes cross FIFO word boundaries in address order, including an incomplete first or last word (inferred; PDF 184-185).
- `FIFOEMP` means no valid byte. `FIFOQWDEMP` means no complete 64-bit word exists, not fewer than eight valid bytes: offset 4 with count 8 gives two partial words and `FIFOQWDEMP` stays set, and offset 4 with count 28 gives a partial head plus three complete words (inferred; PDF 147 and Table 5-11). This answers part of the partial-word question above.
- `DIRECTION` is 1 for memory to FIFO to the SCSI side and 0 for SCSI to FIFO to memory. The register definition and the request-condition table say so, and the public Linux register file and sequencer agree (`aic7xxx.reg` lines 969-1011, `aic7xxx.seq` lines 2073-2104 and 2239-2251). The prose of the standalone recipe on PDF 185 states the directions the other way round; its table agrees with the register definition, so the prose is a book conflict (inferred; PDF 146, 184-185).
- Disable `SDMAEN` and `SCSIEN` and wait for their zero acknowledgments before loading or reading `SHADDR` or `STCNT`. The SCSI FIFO resets when `SDMAEN` is cleared with `DIRECTION` = 1, `STCNT` = 0 and initiator DATA OUT (inferred; PDF 145-146, 171-172).
- With `HDMAEN` and `SDMAEN` both inactive the sequencer may read or write `DFDAT` whatever `DIRECTION` says. With `DIRECTION` set, a sequencer `DFDAT` write goes to the data FIFO and on to the SCSI block, and `FIFOFLUSH` makes a partial quadword the sequencer loaded visible (inferred; PDF 145-146).
- Established (embedded-CDB path of the stock Linux microcode, `p_command_embedded` in `aic7xxx.seq`): load `STCNT` with the CDB length, write `DFCNTRL` = `SCSIEN|SDMAEN|DIRECTION|FIFORESET`, write up to 12 CDB bytes to `DFDAT`, then set `FIFOFLUSH`. Unknown: the book does not describe `DFDAT` writes with `SCSIEN` and `SDMAEN` set in COMMAND phase; an AIC-7880 book or a measurement would settle it.
- Established (NT sequencer): each scatter/gather element is fetched through the FIFO with a host-only transfer, 7 of its 8 bytes are read, and the next element starts with `FIFORESET` while one byte is still valid.
- Established: public drivers cap one segment at `0x00ffffff` (Linux mainline `db2ddb87143519e20a95aa36c60b36107b736a58` `aic7xxx.h` lines 125-128; OpenBSD `sgi-is-alive-at-7.9` `2df91d80c104` `aic7xxxvar.h` lines 139-142, `aic7xxx.c` lines 4408-4412), consistent with the 24-bit count; that is not proof of a hardware limit.
- Unknown: whether a phase change without a `PHASEMIS` mismatch also triggers the autoflush (the `SBLKCTL` text names `PHASEMIS` and `SDONE` as the triggers; PDF 87, 96).

## SCSI-side DMA

- `SCSIEN` moves data between the SCSI bus and the SCSI FIFO. `SDMAEN` moves data between the SCSI block and the data FIFO (inferred; PDF 74, 145–146, 168).
- `SCSIEN` or `SDMAEN` overrides automatic PIO, which may stay enabled (inferred; PDF 74).
- `WIDEODD` is `DFCNTRL` bit 6. It has no effect except in a wide transfer with an odd byte count. The book warns against a manual `FIFOFLUSH` while `WIDEODD` is active (inferred; PDF 145–146). The public Linux driver's register file labels bit 6 `WIDEODD` as well, which agrees with the book (established, graded inferred; `drivers/scsi/aic7xxx/aic7xxx.reg` lines 969–981 in the pinned `linux-5.3` submodule).
- Unknown: whether the AIC-7880 follows the book for a manual `FIFOFLUSH` with `WIDEODD` active. No measurement of the chip settles it.
- Unknown: the AIC-7880 meaning of `DFCNTRL` bit 7. The AIC-7870 book leaves it undefined. The AIC-7890A/7891 book (stock 511683-00 Rev. B, printed p. 4-126) defines it as `PRELOADEN`, a self-clearing write that validates a preloaded `HADDR`/`HCNT` pair, usable only while the chip signals that a preload slot is free; the public Linux driver labels it `PRELOADEN` for the AIC-7890 family only. That belongs to the later 3-element scatter/gather store, which the AIC-7870 book does not describe, so treat it as reserved on the AIC-7880 (inferred by sibling). A write of bit 7 on an O2 controller, observing the next transfer, would settle it.
- `DIRECTION=1` moves data from memory or the FIFO toward the SCSI block (inferred; PDF 145–146).
- The SCSI count and address are separate from the host count and address. Each accepted SCSI byte advances the SCSI address and decrements the SCSI count once (inferred; PDF 82, 171–172).
- Loading a nonzero SCSI count, or clearing `SDMAEN`, clears `SDONE` (inferred; PDF 84).
- `SDONE` means the SCSI block count reached zero with wrapping disabled, and the final transfer finished (inferred; PDF 82, 84, 148).
- `DMADONE` is `HDONE` AND `SDONE` (inferred; PDF 82, 84, 148).
- These status bits complete transfer blocks. They do not, by themselves, complete a command or a CDB (inferred; PDF 82, 84, 148).
- Unknown: whether `SDONE` asserts for a zero SCSI count. The cited pages do not settle it.
- The interrupt enables for `SDONE` and `DMADONE` are the `ENSDONE` and `ENDMADONE` bits of `SIMODE0` (inferred; PDF 91). The book's bit summary puts `ENDMADONE` at `SIMODE0` bit 0 and `ENSDONE` at bit 2 (inferred; PDF 65); both bits are in the defs unit.

## COMMAND-phase DMA

- Normal DMA supports asynchronous COMMAND and DATA phases (inferred; PDF 168).
- `SCSIRATE` has no effect on the COMMAND phase (inferred; PDF 168).
- With `DIRECTION=1`, `SCSIEN` and `SDMAEN` set, host-supplied bytes can feed the COMMAND phase (inferred; PDF 74, 145–146, 168).
- The COMMAND byte must match the phase expected by `SCSISIGO`. A mismatch stops the handshake and follows the book's existing phase and status rules (inferred; PDF 86–87, 91–92).
- Unknown: whether `DFDAT` writes with `SCSIEN` and `SDMAEN` set in COMMAND phase feed the target, and what a `DFDAT` write does with `DIRECTION` clear or with no target selected. The book describes only the `DIRECTION=1` COMMAND path above; Linux and OpenBSD embed the CDB through the sequencer (`p_command_embedded`) and are software expectations only. A COMMAND-phase test on an O2 controller, or an AIC-7880 book, would settle it.
- Unknown: whether the chip keeps a partial command across a host-count or SCSI-count reload.
- Unknown: whether a bus-free or SCSI bus reset drops a partial command or the FIFO. The extract says the bus reset is a bus operation, and it does not say what it does to the host-side FIFO or counts.
- The book's page numbers for the PIO and normal DMA transfer modes are PDF 167-168 (printed 5-5 and 5-6); the independent SCSI counters and the SCSI bus reset text are PDF 171-172 (printed 5-9 and 5-10).
- The COMMAND transfer is bounded by the programmed SCSI count (`STCNT`). The book describes no CDB-length decode, and neither `HCNT` nor the CDB length rewrites the other counter (inferred; PDF 82, 168). The chip therefore has no list of accepted CDB lengths. The stock Linux microcode treats a length of 12 or less as embedded, written through `DFDAT`, and a longer one as fetched from host memory with `HCNT` set to the length (established; `p_command_okay` and `p_command_from_host` in `aic7xxx.seq`).
- Unknown: whether `FIFORESET` clears `HDONE` (the book states only that loading a nonzero `HCNT` clears it), and the lifetime of an already latched `SPIORDY` when `SCSIEN` or `SDMAEN` is set while `SPIOEN` stays set (the book states the override only; PDF 74, 145-146, 168). An AIC-7880 book or a measured test would settle them.

## FIFO start thresholds

These come from the AIC-7870 book's FIFO pages (PDF pp. 136 and 147–148). Every fact is inferred for the AIC-7880.

- `DSPCISTATUS` bits 7:6 select the FIFO start level. It sits at 0x86 (inferred; PDF 61, 136).
- The book's example table, for a 32-quadword FIFO, gives four selectors. Selectors 0 to 3 start FIFO-to-memory transfers at 3, 16, 24 and 32 stored complete quadwords, and memory-to-FIFO transfers at 29, 16, 8 and 0 stored quadwords.
- The same table labels selector 0 as 16 bytes in one column, while its example gives 3 stored quadwords. The conflict is not settled by the extract, so which value the chip uses is unknown.
- `DFTHRSH` (`DFSTATUS` bit 2) reports the threshold status. It is FIFO status only. It does not need PCI decode or mastering, or `HDMAEN`.
- The start counts are complete stored quadwords. A partial word does not count toward a receive threshold.
- A memory-to-FIFO transfer that is newly enabled with an empty FIFO can start at once. The table gives this as an initial-start exception.
- `MREQPEND` is asserted for the conditions the book lists on PDF p. 148, which include `MASTEREN` and `RMA` and `RTA` not being active. The full condition list is not in the extract.
- Unknown: whether `DFTHRSH` stays set while the stored quadword count is above the selected level; registers.md follows the book's "equals" wording. An AIC-7880 book or a measured read would settle it.
- Established: Linux and OpenBSD write `0xc0` (selector 3) to `DSPCISTATUS` on the non-Ultra2 path (Linux `aic7xxx_pci.c` lines 877-881 and `aic7xxx.reg` lines 799-805; OpenBSD `ahc_pci.c` lines 974-978 and `aic7xxx.reg` lines 738-742), and the NT miniport writes `0xc0`. The IRIX 6.5.30 IP32 setup object and the 6.5.7 source write `0x80` (selector 2), which the book's table makes the 75 percent mode: FIFO-to-memory starts at 24 stored quadwords and memory-to-FIFO at 8 (inferred; PDF 136, 148).

## Stops, resets and PCI

- Clearing a transfer enable stops that path after its acknowledgment. Bytes already accepted stay put (inferred; PDF 145–146).
- PCI `RST#` and the `CHIPRST` bit of `HCNTRL` clear `DFCNTRL`, stop transfer work and empty FIFO state (inferred; PDF 145, 147–148).
- Unknown: whether the AIC-7880 keeps the same register interface as the AIC-7870, and its fitted timing, pipeline depth and chip revisions. Only an AIC-7880 book or a measurement of this chip can settle these.

## SCSI signals, transfer control and PIO

The offsets and bit positions are in the defs unit. The pages below were read directly in the AIC-7870 book this time (PDF 74–75, 77–78, 81, 84, 91 and 93, printed 4-5, 4-6, 4-8, 4.9, 4-12, 4-15, 4-22 and 4-24). Every fact is inferred for the AIC-7880, as the rest of this page.

- `SCSISIGI` (read) and `SCSISIGO` (write) share one offset and one bit map: bits 7 to 0 are CD, IO, MSG, ATN, SEL, BSY, REQ and ACK, in that order (inferred; PDF 77–78).
- In initiator mode the top three `SCSISIGO` bits are the phase expected on the next REQ pulse (inferred; PDF 78).
- `REQO` has no effect in initiator mode, and `ACKO` has no effect in target mode (inferred; PDF 78).
- Writing one to `ATNO` asserts ATN#, and writing zero has no effect. Writing one to `CLRATNO`, bit 6 of `CLRSINT1`, clears it (inferred; PDF 78).
- `SELO` and `BSYO` assert or negate SEL# and BSY#. Every `SCSISIGO` bit is cleared by chip reset, by a SCSI bus reset and by Bus Free (inferred; PDF 78).
- `SXFRCTL0` bit 7 (`DFON`) turns on digital filtering of incoming REQ and ACK (inferred; PDF 74).
- `SXFRCTL0` bit 4 (`CLRSTCNT`) is self-clearing and zeroes `STCNT` and `SHADDR` (inferred; PDF 74).
- `SXFRCTL0` bit 3 (`SPIOEN`) enables automatic PIO. Each transfer is triggered by a `SCSIDATL` access, and the bit must stay set for the whole PIO transfer. Clearing it stops further PIO transfers without corrupting valid `SCSIDATL` data (inferred; PDF 74).
- `SXFRCTL0` bit 1 (`CLRCHN`) is self-clearing. It clears the SCSI FIFO and the synchronous REQ/ACK offset counter and resets the transfer control logic. It does not change `STCNT` or `SHADDR`, so it is separate from `CLRSTCNT` (inferred; PDF 75).
- An access to `SCSIDATL` drives ACK (as initiator) or REQ (as target) during automatic or manual PIO (inferred; PDF 81).
- `SCSIBUSL` reads the bus directly, and the data is not latched in the SCSI module (inferred; PDF 93).
- `SSTAT0` bit 1 is SPIORDY. As initiator it is set on the leading edge of REQ. A `SCSIDATL` write (to the bus) or read (from the bus) clears it, as do `CLRSPIORDY` and clearing `SPIOEN`. Setting it also sets `SDONE` (inferred; PDF 84).
- `SIMODE0` bit 1 (`ENSPIORDY`) lets SPIORDY assert the SCSI interrupt (inferred; PDF 91).
- `SSTAT1` bit 3 (`BUSFREE`) is set when BSY and SEL have both been negated on the SCSI bus for 400 ns. It is latched, and writing one to `CLRBUSFREE` in `CLRSINT1` clears it. The book says it starts at zero and then follows the bus once 400 ns have passed (inferred; PDF 87, printed 4-18).
- `CLRSINT1` is at `0x0c` and its `CLRATNO` bit is bit 6 (inferred; PDF 78 and 86). Its other bits are CLRSELTIMO 7, CLRSCSIRSTI 5, CLRBUSFREE 3, CLRSCSIPERR 2, CLRPHASECHG 1 and CLRREQINIT 0 (inferred; PDF 85).
- `SIMODE1` is at 0x11 and is in the defs unit (inferred; PDF 92).
- `SSTAT0` and `CLRSINT0` share offset 0x0b, and `SSTAT1` is at 0x0c with `CLRSINT1` (inferred; the book's SCSI register summary, PDF 64 to 66, printed 3-10 and 3-11). All three are in the defs unit.
- `SCSIDATL` read value after a chip reset is unknown; valid data is loaded after the first REQ or ACK in (the book's own words, PDF 81, printed 4-12; inferred). A model or driver must not rely on `SCSIBUSL` or `SCSIDATL` for outgoing bus data before software has driven it.
- `SPIORDY` needs `SPIOEN` set and a byte ready or needed; an outgoing slot counts as needed. In initiator mode a leading REQ sets it, and setting it also sets `SDONE` (inferred; PDF 84, printed 4-15). The clear list is limited to a direction-matching `SCSIDATL` access, `CLRSPIORDY` and clearing `SPIOEN`. `ACKO` is not on it (inferred; PDF 84).
- `ACKO` is an initiator output with no stated `SPIOEN` or prior-read restriction (PDF 78). A leading outgoing ACK clears asynchronous `REQINIT`, which removes the `PHASEMIS` qualification (PDF 87) (inferred).
- The book's manual-PIO initialisation example runs with the sequencer paused and requires stable data while ACK or REQ is asserted (PDF 167; inferred). `STCNT`, `SHADDR`, `HADDR` and `HCNT` belong to normal DMA and automatic PIO (PDF 82, 171); the book describes no use of them for manual `SCSISIGO`-driven byte transfers (inferred, by absence).
- Established (public drivers): message phases are driven by peeking an incoming Message In byte through `SCSIBUSL` without acknowledging it, consuming it through `SCSIDATL` with `SPIOEN` set (an automatic handshake), setting the expected phase with `SCSISIGO`, and toggling `SPIOEN` around the exchange, with the sequencer paused. Linux `aic7xxx_core.c` lines 3220-3430 and 3218-3490 (mainline pin), `aic7xxx.reg` lines 87-165, 219-224, 318-345 and 389-421, and `aic7xxx.seq` lines 190, 338, 445, 645 and 695 (which write `BSYO` together with phase bits and often write `CLRCHN` and `CLRSTCNT` together); OpenBSD `aic7xxx.reg` lines 77-154 and `aic7xxx.c` lines 2718-2990 agree. After a rejected extended message the Linux handler falls back to asynchronous after an SDTR reject and to 8-bit after a WDTR reject (`aic7xxx_core.c` lines 3981-4056).
- `DFSTATUS` (`0x94`) and `SSTAT0` have no documented read side effect: every `DFSTATUS` bit is live status cleared only by its named events (inferred, by absence of text in the book; PDF 147-148, printed 4-78 and 4-79, and PDF 83-84; Linux `aic7xxx.reg` declares both read-only at lines 984-995 and 300-312).
- Unknown: whether `CLRSCSIINT` with an enabled `SSTAT` source still active re-latches `SCSIINT` (the book orders the clear as cause first, then `CLRSCSIINT`, and gives no result for the wrong order); whether a `SCSIDATL` access and an explicit `ACKO` interact when `SPIOEN` is set or clear (the book's `SCSIDATL` text says an access drives ACK or REQ, PDF 81, while its manual-mode text gives signal processing to `SCSISIGO`, PDF 78, 167-168); and what `CLRCHN` does to an in-flight bus byte. Each would be settled by an AIC-7880 book or a measured read or test.
- Established: the public initiator `SCSISEQ` template is `0x5a` (`ENSELO` `0x40`, `ENRSELI` `0x10`, `ENAUTOATNO` `0x08`, `ENAUTOATNP` `0x02`), written by the sequencer during selection (Linux mainline `db2ddb87143519e20a95aa36c60b36107b736a58` `aic7xxx_core.c` lines 5173-5181, `aic7xxx.reg` lines 68-78, `aic7xxx.seq` lines 70-73 and 433-436; OpenBSD `sgi-is-alive-at-7.9` `2df91d80c104` `aic7xxx.c` lines 4618-4621). With `ENAUTOATNO` selection asserts ATN and the first message is IDENTIFY; with `ENSELO` only, the book's application sequence goes straight to COMMAND with LUN 0 (inferred; PDF 72-73, 191).
- Established: Linux and OpenBSD initialise `SXFRCTL0` to `DFON|SPIOEN` (`0x88`) and then toggle `SPIOEN` by read-modify-write (Linux `aic7xxx_core.c` lines 5051-5083, `aic7xxx.reg` lines 85-95; OpenBSD `aic7xxx.c` lines 2912-2920 and 4488-4520); the NT miniport writes `0x80`.
- `SSTAT1.SCSIPERR` samples the parity of the last byte, so it can read nonzero right after a `CLRSCSIPERR` write unless a clean byte follows. It latches independently of `SIMODE1.ENSCSIPERR`, and chip and PCI reset clear it (inferred; PDF 73, 75-76, 85-87, 92, 137-143). Unknown: whether Bus Free clears it; an AIC-7880 book would settle it.

## Selection timeout and reselection indication

These facts come from the AIC-7870 book's selection pages (PDF pp. 73, 76 and 84–87) and from the public Linux and OpenBSD timeout handlers (Linux `drivers/scsi/aic7xxx/aic7xxx_core.c` lines 1712 to 1770 and OpenBSD `sys/dev/ic/aic7xxx.c` lines 1212 to 1233, at the commits above). Every fact is inferred for the AIC-7880. The line and page numbers come from the reading that supplied this section; they have not been rechecked against the book or the driver files here.

- The chip sets `SSTAT0.SELINGO` while it waits for the selected target's BSY response. A successful selection clears `SELINGO` and sets `SSTAT0.SELDO`. `SELINGO` is `SSTAT0` bit 4 and `SELDO` bit 6 in the book's bit summary (inferred; PDF 65), in the defs unit.
- The book has `ENSELO` cleared by the sequencer or a hard reset (PDF 73, printed 4-4), and has a SCSI bus reset clear every `SCSISEQ` bit except `SCSIRSTO` (PDF 72, printed 4-3). A successful selection does not clear it.
- With the selection timer disabled, a pending selection stays pending until software cancels it.
- With the timer enabled, expiry releases SEL and sets `SSTAT1.SELTO` once. `SELTO` does not complete a command and does not clear `SELINGO`. Software clears `SELINGO` separately through `CLRSINT0`. The Linux and OpenBSD timeout handlers both make that separate clear.
- The timer interval is chosen by the two `STIMESEL` bits of `SXFRCTL1`. `SXFRCTL1` is at 0x02, `STIMESEL` is bits 4:3 and `ENSTIMER` bit 2 (PDF 75-76, printed 4-6 and 4-7; inferred for the AIC-7880). The public Linux driver documents 256, 128, 64 and 32 ms for `STIMESEL` 0 to 3 (established, inferred; `aic7xxx_osm.c` lines 303 to 311 and 352). The book's scan prints `256 s` for the first entry and `ms` for the other three. Adaptec's own IRIX interface header labels the four settings 256, 128, 64 and 32 ms, and the IRIX driver comment says it stays with the 256 ms default (established, IRIX 6.5.7 source), so 256 ms is the reading used and `256 s` is taken as a misprint (inferred). The register map (`stimesel`) and the [register-map questions](../../questions/aic7880-register-map.md) keep the first value unknown, so the 256 ms reading is partial. Whether the AIC-7880 itself times out at 256 ms is unknown; an AIC-7880 book or a measured selection to an absent ID would settle it.
- Unknown: the late-enable behaviour of `ENSTIMER` during a pending selection, and whether changing `STIMESEL` restarts the interval. The book does not settle either.
- `ENRSELI` enables the reselection indication `SELDI`, which the book shows with `TARGET` clear. The reselection timing and the IDENTIFY hand-off are not in the extract (inferred; PDF 73, 80, 84 and 192).
- Selection addresses a target ID only. The LUN travels in the IDENTIFY message the initiator sends in Message Out: `0x80` plus the LUN with disconnect not permitted, `0xc0` plus the LUN with disconnect permitted, LUN in the low three bits. The chip does not build it; the sequencer or driver supplies it (established; Linux `scsi_message.h` lines 18-22 and `aic7xxx_core.c` lines 2850-2878, OpenBSD `aic7xxx.c` lines 2352-2364; book PDF 80 and 191).
- A selection with only `ENSELO` (`SCSISEQ` `0x40`) and no ATN goes straight to the COMMAND phase with no Message Out. With `ENAUTOATNO` also set (`0x48`), ATN is asserted at selection, the target asks for Message Out first, and software clears ATN with `CLRATNO` before COMMAND resumes (inferred; PDF 191).

## Request and phase indications

These come from the AIC-7870 book's SCSI status pages (PDF pp. 84 and 87, printed 4-15 and 4-18). Every fact is inferred for the AIC-7880.

- `SSTAT1` bit 0 (`REQINIT`): in asynchronous initiator mode, a leading REQ sets it. A leading ACK, or `CLRSINT1.CLRREQINIT`, clears it.
- `SSTAT1` bit 4 (`PHASEMIS`): compares the phase sampled with REQ against the phase expected in `SCSISIGO`, and is qualified by `REQINIT`. A matching `SCSISIGO` phase write, or clearing `REQINIT`, clears it.
- `SSTAT1` bit 1 (`PHASECHG`): a separate phase-change indication that REQ does not qualify. `CLRPHASECHG` clears it.
- The `CLRSINT1` bit positions of `CLRREQINIT` (bit 0) and `CLRPHASECHG` (bit 1) are on PDF 85 (inferred).
- Unknown: whether `REQINIT`, `PHASEMIS` and `PHASECHG` are cleared by chip or PCI reset. The extract does not say.

## Target and own ID, connection width and SCSI rate

These facts come from the AIC-7870 book's pages on wide selection, read as a sibling description. The PDF page numbers below were re-read against the book (`SCSIRATE` PDF p. 79, `SCSIID` p. 80, `SBLKCTL` pp. 96 to 97). The software expectations come from the public Linux driver at the `references/code/linux-5.3` pin (`4d856f72c10e`; the newest Linux pin no longer carries the driver) and the OpenBSD tree at the `references/code/openbsd` pin (`7011342f6a72`). The line ranges cited are at these pins. Every fact is inferred for the AIC-7880, as the rest of this page.

- `SCSIID` (`0x05`) holds the target ID in bits 7:4 and the own ID in bits 3:0. Each field is four bits wide, so the sibling addresses IDs 0 to 15 on a wide connection (inferred; PDF 80). Applying the sibling's four-bit IDs to the AIC-7880 is an inference. The public Linux driver is consistent with it: it advertises sixteen IDs on a wide chip (established, inferred; `aic7xxx_osm.c` line 1106, `host->max_id`).
- Chip and PCI reset clear both nibbles (inferred; PDF 80). The own ID is the initiator's address during Selection Out. Public drivers commonly write own ID 7 after reset, and OpenBSD's configuration defaults to ID 7 (established, inferred; `sys/dev/pci/ahc_pci.c` lines 876 and 1000). That is software configuration, not a reset value.
- `SBLKCTL` (`0x1f`) bit 1 (`SELWIDE`) selects the physical connection. One configures the wide connection with the upper data lines in use. Zero leaves those lines unused (inferred; PDF 80, 96–97).
- The reset value of `SELWIDE` follows the wide-select pin `WIDEPS#`, sampled at reset. The O2's strap state is not known, so the register has no reset value here (unknown). The public Linux driver reads `SELWIDE` during probe before it marks a channel wide (established, inferred; `aic7xxx_core.c` lines 4624 to 4640, where `SBLKCTL` masked with `SELBUSB|SELWIDE` selects a narrow, wide or twin channel).
- `SBLKCTL` bits 7:6 (diagnostic LEDs) reset to one, and bit 5 (`AUTOFLUSHDIS`) resets to zero. Bits 4, 2 and 0 read zero, and bit 3 (`SELBUSB`) reads zero with writes ignored. `AUTOFLUSHDIS` set stops the hardware autoflush of the data FIFO on a phase mismatch or `SDONE` (inferred; PDF 96–97).
- `SCSIRATE` (`0x04`) bit 7 (`WIDEXFER`) and `SELWIDE` must both be set for sixteen-bit DATA. Bits 6:4 (`SXFR`) select the synchronous transfer rate and bits 3:0 (`SOFS`) the offset, and every bit resets to zero (inferred; PDF 79, 97).
- Unknown: the O2's `WIDEPS#` strap and so the reset value of `SELWIDE`, the reset value of `SBLKCTL` as a whole, and whether the AIC-7880's `SCSIRATE` rate table and clock match the sibling's. An AIC-7880 book or a measured capture of the O2 controller would settle them.
- `SCSIID` bits 3:0 are also the initiator's address during Reselection In, not only Selection Out (inferred; PDF 80).
- With `SELWIDE` set and `WIDEXFER` and `SOFS` clear, the register interface permits a selection of ID 8 to 15 and asynchronous 8-bit DATA: `SCSIID` is four bits for each ID and `SCSIRATE` is a separate DATA setting (inferred from the separate fields; PDF 79, 80, 96-97; not shown on a chip). The book's `SELWIDE` text says clear means the upper lines `SCD[15:8]#` and `SCDPH#` are not used and are internally terminated (PDF 97, printed 4-28), so "unused" and "terminated internally" describe the same state.
- Established (public drivers): Linux reads `SELWIDE` during probe before it marks a channel wide, advertises sixteen IDs (`aic7xxx_osm.c` lines 1094-1099 at the mainline pin) and starts each target asynchronous and narrow (`aic7xxx.reg` lines 175-228 and 584-602, `aic7xxx_pci.c` lines 2167-2183, `aic7xxx.h` lines 204-239, `aic7xxx_core.c` lines 4549-4615, 5054-5078, 5265-5271 and 5419-5443); OpenBSD `ahc_pci.c` lines 1526-1541 identifies the AIC-7880 and its feature set.
- Unknown: what the chip does when `SCSIID` names its own ID as the target (selecting itself). The book is silent: it describes `TID` and `OID` only as the other and own IDs (PDF 80) and says a selection by a device that did not set its own ID is flagged by `ONEBIT` on the selected side (`SELID`, PDF 95, printed 4-26). Equal IDs would put a single ID bit on the bus, which the SCSI selection rules treat as a one-ID selection no target answers, so a selection timeout is the likely result (inferred, not shown on a chip). No driver read does it: the IRIX inquiry loop and the PROM storage scan skip the adapter's own ID. An AIC-7880 book or a measured selection with equal IDs would settle it.
- Unknown: what a selection of ID 8 to 15, or an own ID of 8 to 15, does with `SELWIDE` clear (the book describes no live reconfiguration of `SELWIDE`); whether a `SCSIID` write during a pending selection changes the selection in progress; and whether a SCSI bus reset or Bus Free changes `SCSIID` or `SBLKCTL` (the book gives only the chip and PCI reset values, both zero for `SCSIID`). A measured test or an AIC-7880 book would settle them.

## SCB storage: the page pointer, the counter and the window

The sequencer and the host reach the chip's command pages (SCBs) through a 32-byte window. This section covers that window and where its pages come from. The register offsets are in [devices/aic7880/registers.toml](registers.toml) and the generated page.

Sources for this section, besides the AIC-7870 book: the public Linux `aic7xxx` driver (`aic7xxx_pci.c`, `aic7xxx_core.c`, `aic7xxx.h`, `aic7xxx.reg`); the public OpenBSD SGI branch `sgi-is-alive-at-7.9` (`sys/dev/pci/ahc_pci.c`, `sys/dev/ic/aic7xxx.c`, `sys/dev/ic/aic7xxxvar.h`); and the public NetBSD `aic7xxx.c`. Driver code shows what software expects. It does not show what the chip does. The page numbers below come from the reading that supplied this section. They have not been rechecked against the book here.

### Where the pages come from

- `RAMPS#` is an active-low pin sampled at PCI `RST#`. It has a pull-up. The read-only status bit `DEVSTATUS.RAMPSM` (PCI configuration offset `0x41`, bit 1; the book numbers it bit 9 of the doubleword at `0x40`) reports the sampled mode: clear for 16 internal SCB pages, set for external SRAM. The chip selects the backing store from this sampled value alone (inferred; PDF 53, 62–64, 129, 180–181).
- External mode needs SRAM fitted. In that mode the chip still keeps its input and output queues in its internal SCB RAM. The internal RAM is not a second bank of command pages (inferred; PDF 63–64, 129).
- `DEVSTATUS.MPORTMODE` (bit 2 of the same byte, the book's bit 10) reads set for stand-alone use and clear for shared use. Shared use needs external `EXTARBREQ#`/`EXTARBACK#` arbitration (inferred; PDF 62–64, 129, 180–181).
- Public drivers write `DEVCONFIG.SCBRAMSEL` (configuration offset `0x40`, bit 7) while setting up non-Ultra2 controllers. In the AIC-7870 book that bit has no SCB selection function. A driver write to it is not a runtime switch between internal and external SRAM. Its meaning on the AIC-7880 is unknown (inferred; PDF 127–129).
- `DEVCONFIG.SCBSIZE32` (configuration bit 16) is labelled for the 789x family only in the public drivers. The book defines only 32-byte pages and no 64-byte SCB mode. Treat 64-byte SCBs as unsupported on the AIC-7880 until an AIC-7880 source shows otherwise (inferred; PDF 63–64, 127–129, 153–154).
- Established (drivers, pin-down of the external-RAM sample): Linux `aic7xxx_pci.c` lines 568-583 and 964-999 sample `RAMPS` and lines 1002-1055 write `DEVCONFIG`; OpenBSD `ahc_pci.c` lines 603-616 and 1097-1187 do the same.
- The public driver feature masks give neither the AIC-7870 nor the AIC-7880 a 64-byte SCB capability (Linux `aic7xxx.h` lines 220 and 235-254, OpenBSD `aic7xxxvar.h` lines 234 and 248-267), which agrees with the book's 32-byte-only pages (established).

### Pages and the pointer

- Each page has 32 byte positions. The window is device offsets `0xa0` to `0xbf`. The page is chosen by `SCBPTR` at `0x90` (inferred; PDF 63–64, 153, 180).
- `SCBPTR` is an eight-bit latch. It reads back all eight bits written, with `RAMPSM` clear or set and whatever SRAM is fitted (inferred; PDF 53, 63–64, 153, 180).
- The book gives 16 internal pages and up to 256 external pages. It names 4 KiB for 128 pages and 8 KiB for 256 pages, and tells the driver to probe the fitted size, including 1 KiB and 2 KiB (inferred; PDF 53, 63–64, 153, 180).
- The external port addresses at most 8 KiB. An eight-bit page number over 32-byte pages covers at most 256 pages. That bounds the addressable pages, not the number of commands that can be in flight (inferred; PDF 63–64, 153, 180).
- Public drivers size the SCB array by a probe: write a page number, read it back, check whether page 0 changed (Linux `aic7xxx_core.c` lines 4651-4669, OpenBSD `aic7xxx.c` lines 4142-4159, NetBSD `aic7xxx.c` lines 4095-4111, 4181-4183 and 4418-4422; established).
- Unknown: the result of an SCB-window access with `SCBPTR` of 16 or more when `RAMPSM` is clear (the book defines only the `SCBPTR` readback), and what a page above the fitted SRAM capacity does (alias, float or fault; the book only tells the driver to probe). A measured probe on an O2 would settle both.

### The memory port and the counter

- The external port has address lines `MA[14:0]`, data lines `MD[7:0]`, an optional parity line, and `RAMCS#` and `MRW` strobes. Host and sequencer accesses move one SCB byte at a time, except the four-byte auto-addressed host write. The register contract does not need pin timing (inferred; PDF 63–64, 141–143, 180–181).
- `SCBCNT` (`0x9a`) holds `SCBAUTO` in bit 7 and a five-bit byte offset in bits 4:0. With `SCBAUTO` clear, the window offset selects the byte and the counter is not used. With it set, the counter replaces the offset, advances once per completed logical byte access, and wraps within the 32-byte page (inferred; PDF 63–64, 153–154, 176–177, 180).
- A sequencer read-modify-write of one SCB byte is one logical access. Separate external read and write strobes do not make it two advances. The next sequencer instruction sees the new counter value. The exact edge at which the counter increments is not specified (inferred; PDF 63–64, 153–154, 180).
- Sequencer accesses are byte wide. Host reads are byte wide. Host writes are byte wide in either mode. A full four-byte host write is accepted only with `SCBAUTO` set. The chip writes the four data bytes to successive positions and advances the counter for each. The PCI contract does not say how those bytes map onto CPU byte order (inferred; PDF 63–64, 153–154, 176–177, 180).
- External arbitration can stretch a sequencer read-modify-write, which delays the acknowledgment of a pending pause (inferred; PDF 63–64, 141–143, 180–181).
- Unknown: whether a parity fault on the source read of a sequencer read-modify-write suppresses the write, advances the counter, or pauses before the write strobe. The book's general parity text does not settle the order of those steps.
- `SCBCNT` bits 6:5 read zero (inferred; PDF 153-154).

### Parity on external SCB reads

- An 8-bit SRAM needs its parity input held high and `DEVCONFIG.EXTSCBPEN` (configuration offset `0x40`, bit 4) clear. A 9-bit SRAM stores odd parity generated by the chip on every write (inferred; PDF 63–64, 127–129, 133–134, 180–181).
- Checking on external SCB reads needs both `EXTSCBPEN` and `DSCOMMAND.MPARCKEN` (device offset `0x84`, bit 5). A mismatch sets `ERROR.MPARERR`. With `SEQCTL.FAILDIS` clear, it also sets `INTSTAT.BRKADRINT` and pauses the sequencer. PCI INTx also needs the host interrupt enables (inferred; PDF 98, 127–130, 141–144, 180–181).
- Clear the error with `CLRINT.CLRPARERR`, after the stored parity has been corrected. `CLRBRKADRINT` alone does not clear an active parity cause (inferred; PDF 98, 141–144).
- PCI `RST#` clears `EXTSCBPEN`. Chip reset leaves `EXTSCBPEN` set and clears the device-side `MPARCKEN`. Whether the stored parity bit survives either reset is unknown (inferred; PDF 127–130, 133–134).
- `DEVCONFIG.EXTSCBTIME` (configuration offset `0x40`, bit 5) doubles the external SRAM access cycle when set (inferred; PDF 127–129, 133–134).
- `DEVCONFIG` `BERREN` forces even parity in the internal data path for test. It is not a way to inject an external-SRAM parity error (inferred; PDF 127-129, 180-181).

### External-mode queues

- With `RAMPSM` set, `QINFIFO` and `QOUTFIFO` keep the full eight-bit SCB ID. Each holds up to 255 entries, and a zero count means empty (inferred; PDF 63–64, 149–150, 155–156).
- The host writes `QINFIFO` and the sequencer removes entries. The sequencer writes `QOUTFIFO` and the host removes entries. A full write and an empty read are ignored. `QOUTCNT` reads without pausing the sequencer (inferred; PDF 63–64, 149–150, 155–156).
- A smaller SRAM does not shorten IDs to four bits. Software has to probe the command-page capacity before it assigns IDs (inferred; PDF 63–64, 149–150, 155–156).

### Reset and retention

- `SCBPTR`, `SCBCNT` and the queue counts start at zero or empty after reset, as the cited book sections describe (inferred; PDF 61–64, 137–138, 149–156).
- The contents of external SRAM after chip reset, PCI reset or power loss are unknown. Do not read zero-filled memory as an AIC-7880 reset value.

### Observed on O2 controllers

These come from public console captures of real O2 machines. They are driver output, so they are graded inferred and do not show register reads.

- NetBSD on an O2 reports `16/253 SCBs` for each of two controllers ([NYCBUG dmesgd 5290](https://dmesgd.nycbug.org/index.cgi?do=view&id=5290)). The driver finds its count by writing a page, reading it back and checking whether page 0 changed. A page-16 alias and a refused access would look the same to that probe. The count therefore does not show internal array wiring or the chip revision.
- OpenBSD on an O2 reports AIC-7880 revision `0x00` for both controllers, `ahc0` at PCI device 1 and `ahc1` at device 2 ([NYCBUG dmesgd 2432](https://dmesgd.nycbug.org/index.cgi?do=view&id=2432), held as `sgi-hw/o2-r10000-195mhz-openbsd-20130108.html`; established, one machine). The NetBSD report prints no revision, so no other O2 is known.

- Public IRIX hinv listings from O2 owners show SCSI units 1, 2 and 4 on controller 0 and units 3 and 15 on controller 1 (established, from owner posts). A NetBSD report shows both controllers with their own SCSI ID 0 (established). The guest can change a controller's own ID, so a free target 0 is not a hardware rule, and no source ties an upper target limit on controller 0 to hardware. The O2+ is taken to carry the same two onboard controllers (inferred from the O2 board family; no O2+ source on the controllers was read).

### Still open for the O2

- The SRAM population, width and capacity fitted to each O2 controller, and the sampled `RAMPSM` value.
- The `MPORTMODE` and arbitration wiring of each controller.
- Whether SRAM contents and the stored parity bit survive reset.
- The AIC-7880 meaning of `SCBRAMSEL` bit 7.
- Whether the AIC-7880 supports 64-byte SCBs.
- External access timing and the parity-fault order of a sequencer read-modify-write.

## Sequencer constant and function ports

The ports at `0x69`, `0x6a` and `0x6e` are helpers for sequencer code. The register contract is in the defs unit. Pages 102 to 104 of the source book were read directly to check these facts. Every fact is inferred for the AIC-7880, as the rest of this page.

- `ALLONES` (`0x69`) reads as `0xff`. `ALLZEROS` (`0x6a`) reads as `0x00`. The book lists both as sources for logical and arithmetic functions, and both are readable by the host and by the sequencer (inferred; PDF 102, printed 4-33).
- The `0x6a` address is also the destination `NONE`. A write there changes no location, so the byte is discarded (inferred; PDF 103, printed 4-34).
- `FUNCTION1` (`0x6e`) takes its write in bits 6:4. A read returns the one-hot decode of that octal value, so the sequencer can test one bit position without a separate instruction (inferred; PDF 104, printed 4-35).
- The book does not give the flag or return-stack effects of instructions that name these ports. Those effects stay unknown. The register contract covers only the values the ports return.
- Unknown: whether a write to `0x69` has any effect, whether `FUNCTION1` keeps bits 7 and 3:0 after a write, and its reset value. A host write then read of both on an O2 controller, or an AIC-7880 book, would settle them.

## Sequencer clock, single step and pause

The sequencer clock, its divider, the single-step and reset bits, the pause sources and the instruction-RAM address come from the AIC-7870 book. Every fact here is inferred for the AIC-7880 unless it is marked as established. The offsets and reset values are in the defs unit.

- The sequencer runs one RISC instruction per clock. Its clock is selectable for 8 or 10 MHz operation. Instruction RAM holds 512 words of 29 bits, with byte parity (inferred; PDF 4, printed 1-5).
- The block diagram shows a 40 MHz input clock to the chip (inferred; PDF 6, printed 1-7). The AIC-7880's own input clock on the O2 is not established.
- `SEQCTL` bit 4 (`FASTMODE`) divides the input clock by four when set and by five when clear (inferred; PDF 98, printed 4-29). The public Linux driver defines `FASTMODE` and selects it for the fastest operation (established, inferred; `drivers/scsi/aic7xxx/aic7xxx.reg` and `aic7xxx_core.c` lines 4408 to 4413 in the pinned `linux-5.3` submodule). The same driver gives the AIC-7880 the AIC-7870 feature set plus Ultra transfers (established, inferred; `aic7xxx.h` lines 237 to 238 at that commit).
- Inferred: with a 40 MHz input and the divider above, one instruction takes 100 ns with `FASTMODE` set and 125 ns with it clear. These are the AIC-7870 divider and input clock applied to a chip whose input clock is not shown. They leave out external SRAM arbitration, PCI stalls and clock phase, so they are not a measured or fitted period. The two resulting rates, 10 and 8 MHz, match the sequencer rates the book lists.
- `SEQCTL` bit 2 (`STEP`) runs one instruction and then pauses again. The bit stays set until software clears it, and each further single step clears `PAUSE` in `HCNTRL` again (inferred; PDF 98).
- `HCNTRL` bit 2 (`PAUSE`) requests a latched pause, and reading it gives the pause acknowledge state. RST# assertion and a write to `CHIPRST` also set it. The driver may change `SEQADDR` while the sequencer is paused. Clearing `PAUSE` resumes at the current program counter (inferred; PDF 138, printed 4-69).
- `SEQCTL` bit 1 (`SEQRESET`) resets the sequencer RAM address pointer to zero. The bit self-clears, and the sequencer must be paused before it is set (inferred; PDF 98).
- `SEQCTL` bit 0 (`LOADRAM`) lets the host read or write sequencer RAM through `SEQRAM`. Clear it for normal operation, and clear it before switching between reads and writes (inferred; PDF 98 and PDF 99, printed 4-29 and 4-30).
- `SEQADDR[1:0]` (`0x62` and `0x63`) hold the sequencer RAM address that executes on the next clock edge. Writing them while paused changes where execution resumes. They also give the start address for loading, and the address steps up after every fourth loaded byte. RST# and CHIPRST clear them (inferred; PDF 99, printed 4-30).
- `INTSTAT` bit 2 (`SCSIINT`) pauses the sequencer at once. A condition in the SCSI section can raise it when its enable in `SIMODE0` or `SIMODE1` is set. The book lists SCSI reset, parity error, selection time-out and unexpected bus free as causes. It stays latched until software clears the cause and writes `CLRSCSIINT` in `CLRINT`. The exception: when the current instruction accesses an SCB address with external SRAM selected, the instruction can stretch while the chip arbitrates for the SRAM, and the pause waits until arbitration finishes (inferred; PDF 142, printed 4-73).
- `INTSTAT` bit 0 (`SEQINT`) pauses the sequencer at once, so no further instruction runs after the write that sets it. `INTSTAT` bit 1 (`CMDCMPLT`) does not pause the sequencer (inferred; PDF 142, printed 4-73).
- Unknown: the input clock the AIC-7880 uses on the O2, and so its real instruction period. An AIC-7880 book or a measured capture would settle it.
- Unknown: whether the AIC-7880 supports the 8 and 10 MHz rates and the divider as the AIC-7870 book describes.
- Unknown: instruction stalls from external SRAM arbitration and PCI bus activity, and the clock phase against SCSI events.
- With the clock at about 100 ns (`FASTMODE` set) or 125 ns (clear; inferred), the book's 400 ns `BUSFREE` qualification spans four fast periods or three complete slow periods.

## Interrupt code and PCI error status

These come from the AIC-7870 book's interrupt and error pages (PDF pp. 136 and 141–144). Every fact is inferred for the AIC-7880.

- `INTSTAT` bits 7:4 hold `INTCODE`. The sequencer supplies the code together with `SEQINT`, and the host reads it without pausing the sequencer. `INTSTAT` is at 0x91 (inferred; PDF 141).
- `INTCODE` is valid only while `SEQINT` is set. Clearing `SEQINT` clears that validity and does not give the code a defined value.
- The book treats writing `INTCODE` in the same write as `SEQINT` as a software convention. It does not specify an upper-nibble write rule. Whether a write without `SEQINT` changes `INTCODE` is unknown.
- Chip and PCI reset clear the register.
- `ERROR.PCIERRSTAT` is the live OR of the device's `PCISTATUS` bits 5:0, which mirror the PCI configuration status causes. `CHIPRST` and `CLRINT` do not clear it while a PCI cause is still active.
- The book names illegal opcode, sequencer RAM parity, data parity and memory parity as separate `ERROR` causes. A SCSI event such as a selection timeout, bus reset or parity error reports through the SCSI status and interrupt path, not through `PCIERRSTAT`.
- Book conflict: the `SEQCTL.FAILDIS` text (PDF 98) says PCI error status raises `BRKADRINT` when `FAILDIS` is clear, while the `ERROR` text (PDF 144) says `PCIERRSTAT` is separate and is the only `ERROR` cause that does not raise `BRKADRINT`. The `seqctl.faildis` field follows PDF 98 and the `error` register entry follows PDF 144. Unknown which is right for the chip; an AIC-7880 book or a measured read would settle it. The book also does not make an address-decode event an interrupt condition for `SCSIINT`, although it does for `SWINT` (PDF 138).

## Sequencer instruction opcodes

The sequencer's instruction word has a 4-bit opcode. The public Linux `aic7xxx` assembler defines the opcode map, and the public driver downloads the compiled program. These facts are software expectations, not chip behaviour, so every item is graded inferred for the AIC-7880. The sources are the public Linux driver in the pinned `linux-5.3` submodule: `drivers/scsi/aic7xxx/aicasm/aicasm_insformat.h` and `aicasm_gram.y` for the opcode map and operand forms, `aic7xxx_core.c` lines 6928 to 7044 for the download encoding, and `aic7xxx.h` lines 235 to 254 for the chip-family features. The opcode map, the download encoding and the feature flags were rechecked against those files in the pinned tree.

- Opcodes `0x0` to `0x4` are OR, AND, XOR, ADD and ADC. ADC adds the incoming carry (inferred; `aicasm_insformat.h`, `aicasm_gram.y`).
- Opcode `0x5` is the shift and rotate form. The assembler accepts shift counts from 1 to 8, with a special eight-bit encoding for the longer forms (inferred; `aicasm_gram.y`, `format_2_instr`).
- Opcode `0x6` is BMOV. The driver rewrites a single-element BMOV as an AND with `0xff` on a part without the command channel (inferred; `aic7xxx_core.c`, `aic7xxx.h` lines 235 to 254). The driver's feature table gives the AIC-7880 no command channel (inferred; the AIC-7895, which builds on the AIC-7880 feature set, adds one), so the driver does not use BMOV on this chip.
- Opcode `0x7` is defined in the public assembler's header as `MVI16`, the prefix of its 16-bit operations. Whether the AIC-7880 executes it is unknown.
- Opcode `0x8` is an unconditional jump. Opcode `0xb` is an unconditional call (inferred; `aicasm_gram.y`).
- Opcode `0x9` is JC, a branch taken when the incoming carry is set. Opcode `0xa` is JNC, taken when the carry is clear (inferred; `aicasm_gram.y`, carry branch forms).
- Opcodes `0xc` and `0xe` are JNE and JE. They compare the source with a comparison operand and branch on not-equal or equal. Opcodes `0xd` and `0xf` are JNZ and JZ. They AND the source with a test mask and branch on nonzero or zero. The tests use the masked value, not the stored zero flag (inferred; `aicasm_gram.y`, comparison and bit-test branch forms).
- Pre-Ultra2 instructions are compressed for download. The opcode occupies bits 28:25, the source is eight bits, the branch address is nine bits and the ALU return bit is bit 24 (inferred; `aic7xxx_core.c` lines 6928 to 7044).
- Unknown: whether the AIC-7880 executes opcode `0x7` and any form the public assembler does not define. The public sources do not settle it, and no AIC-7880 book or measured capture is held.
- The public driver feature table gives the AIC-7880 the AIC-7870 feature set plus Ultra, with no command channel and no Ultra2 instruction format (established; Linux `aic7xxx.h` lines 235-254).
- Established (public assembler, Linux mainline `db2ddb87143519e20a95aa36c60b36107b736a58` `aicasm_gram.y`, OpenBSD `sgi-is-alive-at-7.9` `2df91d80c104` likewise): a zero low-byte operand in the ALU, `TEST` and `CMP` forms selects `ACCUM`, and a literal zero is rejected (Linux lines 939-958; OpenBSD lines 914-934). Plain `JMP`, `CALL` and `JNC` encode `SINDEX` as source and a literal-zero immediate, while the `MOV`, `MVI` and `OR` branch forms select a source and immediate (Linux lines 1370-1416 and 1784-1817; OpenBSD lines 1331-1377). That a branch reads source OR immediate and writes the byte to `SINDEX` before branching is inferred; the book does not say.
- Established: `XOR` is bitwise inversion and `ADD` is increment and decrement; `CLC` and `STC` are `ADD` with an all-zero and an all-one source (Linux lines 1209-1237 and 1646-1675; OpenBSD lines 1184-1212); `AND` with the return bit is `RET` (Linux lines 1168-1179 and 1297-1315); the OR form accepts the return bit (Linux lines 1182-1186; OpenBSD lines 1157-1161). The PROM passes a command ID into its address helper through a branch operand (a `MOV SCBPTR` into a call; PROM disassembly).
- Established (format-2 shift controls; Linux lines 1326-1349 and 1722-1778, OpenBSD lines 1301-1311 and 1683-1738):

  | Op | Control for a one-place shift | Control for eight places | Counts 1-7 |
  |---|---|---|---|
  | `SHL` | `0x11` | `0xf0` | count in both nibbles |
  | `SHR` | `0x1f` | `0xf8` | count upper, 16-count lower |
  | `ROL` | `0x01` | `0x00` | count |
  | `ROR` | `0x0f` | `0x08` | 16-count |

- Unknown: the effect of each opcode on `FLAGS.ZERO` (`0x02`) and `FLAGS.CARRY` (`0x01`) (the book names the bits and defines no per-opcode update; PDF 103); the `SINDEX` or `DINDEX` result of an increment from `0xff`, the pointer after a failed or ignored `DINDIR` write (for example to `0x8f`) and the order of side effects when `SINDEX` equals `DINDEX` (the Linux and OpenBSD sequencers copy through `SINDIR` to `DINDIR` in one instruction, `aic7xxx.seq` lines 866-874 and 2135-2152; PDF 100-104). An AIC-7880 book or a measured run would settle them.

## Return stack

The sequencer keeps return addresses in a read-only port at `0x6f`, `STACK` (register contract in the defs unit). The book gives the port's read sequence. The call and return forms come from the public driver's assembler and its download code. Every fact is inferred for the AIC-7880, as the rest of this page.

- The port holds four return entries, newest first. Each entry reads as a low byte, then a high byte that carries the high address bit. Each high-byte read advances the read pointer to the next entry, so eight byte reads bring the pointer back to its start (inferred; PDF 105, printed 4-36).
- The initialised read value is zero. The book does not give reset values for the individual backing words (inferred; PDF 60, printed 3-6).
- The public Linux driver names `STACK` with four entries and reads them as four low and high byte pairs (established, inferred; `drivers/scsi/aic7xxx/aic7xxx.reg` lines 724 to 731, and `aic7xxx_core.c` lines 7194 to 7196 in the pinned `linux-5.3` submodule).
- CALL (opcode `0xb`) is unconditional. Conditional branches do not push a return address. The assembler also accepts a return embedded in an ALU or shift instruction. The old-format ALU return bit 24 is the same bit described above (established, inferred; `aic7xxx_core.c` lines 6928 to 7044 and the assembler grammar in the same driver tree).
- Unknown: whether CALL and an embedded return move the `STACK` read pointer, and whether the next byte read (low or high) survives them. The book does not say whether `SEQRESET`, a `SEQADDR` write, a pause or a SCSI bus reset changes the stack. Its `SEQRESET` and `SEQADDR` text does not mention it.
- Unknown: what `STACK` returns after more pushes than it has entries, the reset value of each backing word, and whether a popped entry stays readable. The cited pages do not say; a sequencer run that pushes five calls and reads `STACK` back on an O2 controller, or an AIC-7880 book, would settle them.
- Unknown: whether the AIC-7880 uses the same return-stack depth as the AIC-7870. Only an AIC-7880 book or a measured capture can settle it.
- The `SEQRESET` and `SEQADDR` text at PDF 172-173 (printed 5-10 and 5-11) also gives no stack clear, in agreement with PDF 98-99 (inferred).

## What the shipped drivers do

The O2's Windows NT miniport (`aic78xx.sys`, a 49,712-byte MIPS little-endian image, base address `0x10000`) and the IRIX module `adphim` are two builds of Adaptec's same hardware interface module, with the same routine names (`PH_InitHA`, `Ph_ResetSCSI`, `Ph_ResetChannel`, `PH_ScbSend`, `Ph_OptimaEnque`). Addresses below are NT image virtual addresses. Each routine named was read in full from the disassembly, so the sequences are software expectations of the NT driver. Where the IRIX source agrees, it is noted.

### Initialisation after the first reset pass

`PH_InitHA` (0x10b34) runs this sequence (established, NT; the IRIX `PH_InitHA` has the same steps in a slightly different order):

1. Write `HCNTRL` = `0x04` (pause).
2. If the "init needed" flag (flags word at offset `0x0c` in the driver's configuration block, bit 7) is set, download the sequencer program.
3. Read `SXFRCTL1`, set bit 0 (`STPWEN`), write it back.
4. On a wide bus (the block's target count is 16): `SEECTL` = `0x20`, poll `SEECTL` bit 7 (`EXTARBACK`) until clear, `SEECTL` = `0x28`, `BRDCTL` = `0x58` then `0x48` (high-byte termination on) or `0x18` then `0x08` (off), `BRDCTL` = 0, `SEECTL` = 0.
5. `DISCON_OPTION` bytes at scratch `0x30` and `0x31` written 0. With "init needed": `SCSIID` = the adapter's own ID, then `Ph_ResetChannel` (0x12bf4): `SCSISEQ` 0, `CLRSINT0` and `CLRSINT1` `0xff`, `SXFRCTL0` = `0x12` (`CLRSTCNT`, `CLRCHN`), `SXFRCTL1` = the parity and timeout bits from the flags word (bits 5:3) or'd with `0x06` (`0x07` when flags bit 12 is set), `DFCNTRL` = 1, `SIMODE1` = `0xa4` (selection timeout, SCSI reset and SCSI parity error enables), a per-target clear loop, `SCBPTR` = 0. Then, only if the "reset bus" flag (bit 6 of the flags word) is set, `Ph_ResetSCSI` (0x13094, below) followed by `Ph_CheckSyncNego` (0x12d1c), which zeroes the 16 per-target rate bytes at scratch `0x20` to `0x2f` (with the flag clear, the driver clears flags bit 16 instead).
6. With "init needed" only, read `SBLKCTL` and write it back with bits 7:6 cleared (the diagnostic LED bits). Always, then: `SEQCTL` = `0x32` (`FAILDIS`, `FASTMODE`, `SEQRESET`), `SEQADDR0` = 0, `SEQADDR1` = 0, `BRKADDR1` = `0x80` (`BRKDIS`), `DSPCISTATUS` = the FIFO threshold shifted left 6 (`0xc0` for threshold 3), `SXFRCTL0` = `0x80` (`DFON`), scratch `0x32` and `0x33` = the complement of the allowed-disconnect bytes, then `HCNTRL` = `0x02` (unpause with interrupts enabled). The unpause write keeps `PAUSE` set if `INTSTAT` bits 3, 2 or 0 are set when it is made.

After the first reset pass ends (the delay routine's return), the driver's next accesses are `Ph_CheckSyncNego` (scratch `0x20` to `0x2f` zeroed), then the `SBLKCTL` read and write and the writes in step 6, in that order. In that window it does not read `SSTAT0`, `SSTAT1`, `SCSISIGI`, `SCSIBUSL`, `SCSISEQ` or `SXFRCTL0`. The only reads are `SBLKCTL` once (any value; only bits 7:6 are changed), `HCNTRL` while pausing and unpausing, and `INTSTAT` after a pause. The one `SSTAT1` read in the whole reset is inside `Ph_ResetSCSI`, whose result only has bit 4 cleared before it is written back to `CLRSINT1`. A model therefore needs no particular bus-state value here. It must return `PAUSE` set on `HCNTRL` after a pause write and `INTSTAT` bits 3, 2 and 0 clear for the unpause to take effect (established for what the driver reads; the model's values are a model decision).

### The reset-bus flag and the delay after a bus reset

The reset-bus flag is bit 6 of the flags word at offset `0x0c` of the driver's configuration block (the IRIX header names it `ResetBus`: "reset the SCSI bus at first initialisation"). It is not set from `INTSTAT`, from a sequencer interrupt code or from an `SSTAT` bit. It has two setters in the NT driver (established, NT; the IRIX driver sets the same field unconditionally in its attach routine):

- **Find-adapter routine** (0x1a794, 0x1a8a8 to 0x1a8e4). After it fills the configuration (`PH_GetConfig`, 0x10560) and calls `PH_GetBiosInfo` (0x156cc), it sets the flag when that call returned non-zero and clears it otherwise. `PH_GetBiosInfo` returns `0xff` unless `HCNTRL` bit 0 reads clear and the SCB bytes 0 to 3 and `0x10` to `0x13` of the page selected by `SCBPTR` = 2 are both non-zero and not `0xffffffff`, which is how a SCSI BIOS hands over an initialised controller. With no SCSI BIOS (the O2 case) the SCB RAM reads zero, so the flag is set, and the first initialisation resets the bus. This is a first-time-through flag in effect.
- **The reset-bus entry point** (`AIC78XXResetScsiBus`, 0x18db4, called by the port driver). It sets the flag unconditionally and calls `PH_Special` (0x12740) with code 2. That code runs the hard-reset routine `Ph_HaHardReset` (0x168d8): pause, `CLRINT` = `0x0f`, flush the queued SCBs, `Ph_ResetSCSI` and `Ph_CheckSyncNego` (because the flag is set), `Ph_ResetChannel`, then `SEQADDR0` and `SEQADDR1` = 0 and unpause. The entry point then runs its clean-up (0x194dc) and tells the port driver the bus was reset.

`Ph_ResetSCSI` (0x13094) saves SCB bytes `0x10` and `0x11`, writes them `0xff` and `0x00`, writes `SEQADDR0` = 4, clears them, `CLRINT` = `0x0f`, writes `SCSISEQ` = 1 (assert SCSI reset), unpauses, polls `HCNTRL` for `PAUSE`, writes `SCSISEQ` = 0, clears the reset interrupt in `CLRSINT1` (`0x20`), reads `CLRSINT1`, writes `CLRSINT0` = `0xff`, `CLRSINT1` = the value read with bit 4 cleared, `CLRINT` = 5, then calls the delay routine with 4000, restores the saved SCB bytes and sets `SIMODE1` (established, NT).

**The delay routine** `Ph_Delay` (0x14f6c) takes the base address and a round count. It saves SCB bytes `0x10` and `0x11`. Each round it writes SCB byte `0x10` = `0x54`, byte `0x11` = `0x0b`, `SEQADDR0` = 4, `SEQADDR1` = 0, unpauses, polls `HCNTRL` until `PAUSE` reads set (no limit), and writes `CLRINT` = 1. It restores the SCB bytes at the end. Its exit condition is a round counter reaching the argument, 4000. It has no time source, no `INTSTAT` or `SSTAT` test, and no scratch or queue test: the only status it reads is `HCNTRL` (and `INTSTAT` inside the unpause). Its only caller is `Ph_ResetSCSI`. That routine is called from `PH_InitHA` and `Ph_HaHardReset` (both only when the reset-bus flag is set), from the SCSI-reset interrupt handler (`Ph_IntSrst`, 0x12ac8), the bad-sequencer handler (`Ph_BadSeq`, 0x13220) and `PH_Special` code 7 (call at 0x128e4). Code 7 resets only when the byte at offset `0x11f` of the driver's adapter block is not 2 and the block's first word is not `0xffffffff`. Code 5 shares the block and returns without a reset, and no call site in the image passes 7 (the five pass 0, 2, 3, 5 and `0x10`), so that route is unused (established, NT). `Ph_HaHardReset` is reached from `PH_Special` code 2 and from the routine at 0x16b50, on a path that requires the SCB's target ID to equal the byte at offset `0x1e` of the block it is given (call at 0x16be8). A pass is therefore 4001 `SEQADDR0` writes (the one before the reset plus 4000). It is entered from initialisation through `PH_InitHA` (called by the miniport's initialise routine, 0x18688) and from the reset-bus entry above. Each round needs the sequencer at address 4 to pause itself; a model that does not run the sequencer must set `HCNTRL.PAUSE` on every unpause with `SEQADDR` = 4, or the poll never ends. The sequencer treats the `0x54` and `0x0b` bytes as a 16-bit loop count ([Sequencer images](#sequencer-images-established)).

**Why the reset repeats.** The miniport sets up no timer: the only port-driver notification types it uses are request complete, next request, next request for the logical unit and reset detected, never a timer request. The clock is the port driver's request timeout (established, NT 4.0 MIPS `scsiport.sys`, SHA-256 `e60bd1f6804095240dcea2cee495d77a4b8bf574ab66bccc32444dfef7565532`, named from its `scsiport.dbg` symbols). Its bus-scan INQUIRY (`IssueInquiry`, 0x16738) sets the request's `TimeOutValue` to 4. `ScsiPortTickHandler` (0x126e0), run once a second by the I/O manager timer, decrements that count for each logical unit and, on the tick that finds it 0, calls `SpResetBusSynchronized` (0x13abc), which calls the miniport's reset entry and holds the adapter for 4 ticks. An unanswered INQUIRY is therefore reset 4 to 5 s after it starts; a guest run on the model measured 5.00 s from each doorbell to the reset (`evidence/windo2-pciio-20261123/doorbell-to-reset.txt` in the durable store). Each call re-enters `Ph_ResetSCSI` through `Ph_HaHardReset` and runs the 4001-write pass, which took 45 to 50 s of guest time on that model (`long-run-passes.txt`, same directory). Why a command is unanswered in a model is a model question: the driver's request path (below) is the part that must reach the sequencer.

### Queueing an SCB

The routine that starts queued commands (0x1630c) does the following for each SCB (established, NT). It reads `HCNTRL`, writes it back with `PAUSE` set and polls until `PAUSE` reads set, then calls the enqueue routine (`Ph_OptimaEnque`, 0x172f0), then writes `HCNTRL` back to the value it read (the write keeps `PAUSE` set if `INTSTAT` bits 3, 2 or 0 are set). The enqueue routine, in order:

1. Stores the SCB's bus address, as one 32-bit store, into the host SCB array entry for the SCB's index (array base plus four times the index). The address is the one the driver's record holds for the SCB, taken with a fixed 40-byte adjustment to the start of the SCB. The CPU is little-endian, so the entry is in memory least-significant byte first, and the driver does not swap it. The record's address comes from `ScsiPortGetPhysicalAddress` (call at 0x18bac, stored at 0x18bbc), and the 40-byte adjustment is the only change, so the driver adds no `0x40000000` to it.
2. Stores the SCB pointer in the driver's own table.
3. Appends the SCB index as one byte to the host queue-in array and increments the driver's queue-in position.
4. Reads the scratch RAM byte at offset `0x41`, adds one, and writes it back. This is the last store, so the array entry and the queue-in byte are written before the doorbell.

The queue-in array is cleared with `0xff` in all 256 bytes.

### IRIX tagged queueing

IRIX uses tagged queueing (established, IRIX 6.5.7 source). The adapter driver reports it for a LUN whose INQUIRY byte 7 has the command-queue bit (bit 1), with support for queue error mode 0. The disk driver then queues with simple tags (`0x20`) only when the disk's volume header has command queueing enabled and the drive's queue error bit matches. The adapter driver also accepts head-of-queue and ordered tags (`0x21`, `0x22`), and warns when a tagged request goes to a target with disconnect disabled. The tag value on the bus is the command index: after selection the sequencer sends the control byte masked with `0x23` as the queue tag message (words `0x06a` and `0x06b`) and then `ACTIVE_SCB` (`0x06e`, `0x075`). Unknown: whether a given installed O2 disk has queueing enabled in its volume header; reading that header would settle it.

### Reselection in the IRIX sequencer image

Decoded statically from the [1,708-byte image](#sequencer-images-established) with the public assembler's instruction layout (established for what the image reads). Word numbers are sequencer addresses and register numbers are chip offsets; an IRIX byte access on the CPU uses the offset exclusive-or 3. Scratch `0x3a` is the SCB waiting for selection and `0x3b` the SCB on the bus (the IRIX names are `WAITING_SCB` and `ACTIVE_SCB`). Constant sources (`ALLZEROS`) are left out.

| Words | Registers read | Use |
|---|---|---|
| `007` to `00a` | `0x3a`, `SSTAT0` `0x0b`, `SCSISEQ` `0x00` | Idle loop. Copies `0x3a` to `0x3b`, then tests `SELDO`, then `SELDI` (to `020`), then `ENSELO` |
| `020` to `023` | `SIMODE1` `0x11`, `SSTAT0` `0x0b` | Sets `ACTIVE_SCB` to `0xff`, clears and enables bus free; goes to `006` if `SELDI` has gone |
| `024`, `025` with `165` to `168` | `SSTAT1` `0x0c`, `SCSISIG` `0x03` | Clears `SELDI`, waits for `REQINIT`, waits out `SCSIPERR`, copies the phase to the expected phase and returns it |
| `026` to `028` | `ACCUM` `0x64` | Message In goes on; Message Out raises `SEQINT` code 2; any other phase goes to `16f` |
| `02a`, `02b` | `SCSIBUSL` `0x12` | Peeks the byte, unacknowledged: bit 7 must be set (IDENTIFY), bits 2:0 are the LUN |
| `02c` | `SELID` `0x19`, `ACCUM` | Scratch `0x3c` = `SELID` or LUN |
| `02d`, `1a9`, `1aa` | `0x3c`, `SINDEX` `0x65` | `SCBPTR` = target ID (`0x3c` shifted right 4) |
| `02e` to `030` | SCB `0xbf`, `SCBPTR` `0x90`, SCB `0xa1` | The page numbered by the target holds its untagged SCB index, `0xff` for none. Tag enable is bit 5 of SCB byte 1 |
| `031`, `032` | `SCBPTR`, SCB `0xad` | Makes that SCB active; bit 3 of byte `0x0d` asks for an abort, and `033` then raises ATN |
| `034`, `13f` to `146`, `13b` to `13e` | `0x3c`, `SXFRCTL0` `0x01`, `SINDIR` `0x6c` (scratch `0x20` + target, and `0x30` or `0x31`), SCB `0xa0`, `FUNCTION1` `0x6e`, `ACCUM` | Sets `SPIOEN`, `CLRSTCNT` and `CLRCHN`; loads `SCSIRATE` from the target's byte; sets `FAST20` from the target's map bit |
| `035`, `164` | `SCSIDATL` `0x06` | Acknowledges the message byte, then waits at `165` |
| `036` to `03d` | `ACCUM`, `SCSIBUSL`, `0x3b`, SCB `0xad` | A further Message In byte `0x20` is a queue tag (to `042`). With no tag and no untagged SCB, `048` |
| `042` to `044` | `SCSIDATL`, `ACCUM`, `SCSIBUSL` | Acknowledges `0x20`, requires Message In, and loads `SCBPTR` from the tag byte on the bus |
| `045` to `047` | SCB `0xa1`, `0x3c`, SCB `0xa0`, `ACCUM` | The tagged SCB must have tag enable set and byte 0 equal to `SELID` or LUN; then back to `031`, and `035` acknowledges the tag byte |
| `048`, `049` | none | `SEQINT` codes 8 (no matching SCB) and 9 (first message was not IDENTIFY) |
| `03e` to `041` | SCB `0xa1`, `0xa3`, `0xb7` | Picks the information-phase loop (`076`) or the data restore (`0a9`) |

`SELID` bits 3:0 take part in both matches, so they must read 0 for a target that put its own ID on the bus (the book's `ONEBIT` is bit 3; inferred). The path reads `SSTAT0`, never `SSTAT2`, `SSTAT3`, `SCSIID` or `SHADDR` before the dispatch at `076`.

### A pending selection and a reselection

A pending selection is held, not cancelled.

- The book has `ENSELO` cleared by the sequencer or a hard reset (PDF 73, printed 4-4), sets `SELINGO` only after arbitration is won (PDF 84, printed 4-15) and says arbitration retries until it completes (PDF 191, printed 6-3). A SCSI bus reset clears every `SCSISEQ` bit except `SCSIRSTO` (PDF 72, printed 4-3). So a reselection by another target leaves `ENSELO` set and the chip arbitrates again at the next Bus Free (inferred for the AIC-7880; the book does not describe the collision itself).
- The IRIX sequencer depends on that (established): the reselection path from `020` writes `SCSISEQ` nowhere and leaves `0x3a` alone. Back at idle, `007` to `00a` restore `0x3b` from `0x3a` and spin until `SELDO` while `ENSELO` is set. Only a Bus Free that follows its own `SELDO` makes it write `SCSISEQ` = `0x5a` again (`05b` to `005`).
- The public Linux sequencer says the same in its opening comment and in `poll_for_work`, which returns to polling the selection while `ENSELO` is set (established, `aic7xxx.seq` lines 51 to 66 and 75 to 85 at the `linux-5.3` pin). Its `bus_free_sel` path clears and later re-arms the selection, only when `SELDI` or `SELDO` vanished before the bus-free interrupt was enabled.
- Unknown: whether the selection timer restarts, and what `SELINGO` reads while the other device's reselection is in progress. The book's selection and interrupt sections and the two sequencers do not say.

### SCSIRSTI and a reset the chip drives

The chip does not set `SCSIRSTI` for its own `SCSIRSTO`. The book says so directly: "SCSIRSTI will not be set" for a reset that originates from `SCSIRSTO` only (PDF 172, printed 5-10), and `SSTAT1` bit 5 is set when another device asserts RST# (PDF 87, printed 4-18). This is inferred for the AIC-7880. The drivers clear the bit after their own reset anyway, which is defensive and not evidence either way: IRIX writes `CLRSINT1` = `0x20` after it releases `SCSIRSTO`; Linux masks `ENSCSIRST`, asserts `SCSIRSTO` for 25 microseconds, then clears the interrupt causes including `CLRSCSIRSTI` (`aic7xxx_core.c` `ahc_reset_current_bus`, lines 6431 to 6445 at the `linux-5.3` pin). No FreeBSD tree is held; the OpenBSD port of the same driver was the BSD source searched.

### IRIX bus reset

The order below was read in the 6.5.30 IP32 `adp78.o` and in `him.o` and `himdopt.o` of `adphim.a`, and agrees with the IRIX 6.5.7 source except where noted (established). Code addresses are offsets in each object's `.text`. Registers are chip offsets.

A command timeout starts it: the adapter timer runs every 2 s (`adp_timer` `0x4234`), and `adp_timeout_cmds` (`0x2130`) calls `adp_reset` (`0x3ffc`) as a request from the lower layer. On that route nothing pauses the sequencer. Only a request from the upper layer calls `PH_Pause` first, which sets `HCNTRL` `PAUSE` and polls `HCNTRL` `0x87` bit 2.

1. `PH_abort_seq_cmds` (`him.o` `0x6ac`): read `QINCNT` `0x9c`; if non-zero, read `QINFIFO` `0x9b` that many times and read `QINCNT` again.
2. `PH_reset_scsi_bus` assert (`0x718`): save SCB bytes `0xb0`, `0xb1`, `SIMODE0` `0x10` and `SIMODE1` `0x11`; write `SIMODE0` = 0, `SIMODE1` = 0, `CLRINT` `0x92` = `0x0f`, `SCSISEQ` = `0x01`.
3. Wait 7 clock ticks (70 ms at 100 Hz) on a timeout, with no register access from this path.
4. `adp_reset_timer` (`adp78.o` `0x4108`) calls the release half: `SCSISEQ` = 0, `CLRSINT1` `0x0c` = `0x20`, `CLRINT` = `0x0f`, restore `SIMODE0`, `SIMODE1`, `0xb0` and `0xb1`.
5. `PH_reset_him` (`0x65c`) calls `Ph_ResetChannel` (`0x3bc`): `SCSISEQ` = 0, `CLRSINT0` `0x0b` = `0xff`, `CLRSINT1` = `0xff`, `SXFRCTL0` = `0x12`, `SXFRCTL1` `0x02` = `0x06` with `0x20` for parity and `0x01` for termination, `DFCNTRL` `0x93` = `0x01`, `SIMODE1` = `0xa4`; then each target's scratch byte at `0x20` + ID = `0x8f` if it negotiates and 0 if not (the 6.5.7 source writes only the first kind); then `SCB` byte `0xbf` = `0xff` in pages 0 to 15, or 0 to 127; `SCBPTR` = 0.
6. `Ph_set_scratchmem` (`himdopt.o` `0x660`): refill the host completion area with `0xff` and reset its index to 4, clear the target busy pages again, set scratch `0x41` = 0 and `0x3a`, `0x3b` = `0xff`, and rewrite the pointers at `0x3d`, `0x42`, `0x56`, `0x5a` and `0x46` to `0x55`.
7. `SEQADDR0` `0x62` = 0, `SEQADDR1` `0x63` = 0. There is no `SEQRESET`.
8. `PH_UnPause_hard` (`him.o` `0x29dc`): read `HCNTRL`; return if `PAUSE` reads clear. Otherwise write it clear and read back; if still set, read `INTSTAT` `0x91`, write `CLRINT` = `0x1f` if bits 3:0 are non-zero, write `PAUSE` clear again and read back once.
9. Arm a timer for `adp78reset_delay`, 1 s by default, then fail the outstanding commands (`adp_reset_cmds`) and issue queued ones (`adp_issue_cmds`).

Nothing after the release polls `SSTAT0`, `SSTAT1`, `SCSISIG` or an interrupt: the waits are the two timers. Because the timeout route never pauses, step 7 writes `SEQADDR` while the sequencer may be running, for example spinning for `REQ` at `165`. The book gives a host access to a running sequencer an automatic pause (PDF 130 and 138), so the write should move execution to the idle loop (inferred). A model that drops or refuses that write leaves the old loop running and never takes another command. Unknown: whether that explains any particular failed recovery; a trace of `SEQADDR` and `PAUSE` across a reset would settle it.

A reset from another device takes a different entry, `Ph_ext_scsi_bus_reset` (`him.o` `0x2e4`): while `SSTAT1` shows `SCSIRSTI` without `BUSFREE`, it clears `SCSIRSTI` and waits 1 ms, up to 100 times; then it writes `SCSISEQ` = 0 and runs the sequence above. So a model that latched `SCSIRSTI` for the chip's own reset after step 4 cleared it would make IRIX reset again.

### How the IP32 PROM issues a read

Read in the 4.18 PROM code and in its own 1,696-byte [sequencer image](#sequencer-images-established), which is not the IRIX one (established unless graded otherwise). Code addresses are in the loaded firmware segment, function names are analysis labels, and `w` numbers are sequencer words.

**Disconnect and IDENTIFY.** The PROM allows disconnect. An initialised byte at `0x81059678` holds 3; its bit 1 puts every target into the allowed map (`0x8101a5e0` to `0x8101a65c`), the complement of the map is written to scratch `0x32` and `0x33` (`0x8101adc0` to `0x8101adf8`), and the command block built at `0x8101a6d4` sets the disconnect-enable bit `0x40` and clears tagging. The sequencer (`w060` to `w064`, sent at `w075`) sets DiscPriv when that block bit is set and the target's bit in the scratch map is clear, then ORs in `0x80`. A normal PROM command therefore sends `0xC0 | LUN`.

**Reselection.** Enabled. `w005` and `w053` write `SCSISEQ` = `0x5a`, which includes `ENRSELI`, when a selection is armed, and `w059` leaves `0x12` (`ENRSELI`, `ENAUTOATNP`) after the selection succeeds. The idle loop (`w007` to `w00a`) tests `SELDI`, and `w020` to `w04a` handle the reselecting target as [the IRIX image does](#reselection-in-the-irix-sequencer-image).

**Messages in** (handler `w106`, plus the status path):

| Message | What the sequencer does |
|---|---|
| `0x00` COMMAND COMPLETE | Accepted after the status byte (`w0d0`). Status 0 completes the command with `INTSTAT` = `0x02` (`w0e0`); any other status writes `0x51` (`w0e4`) |
| `0x02` SAVE DATA POINTER | Saves the data position, ACKs, returns to the phase loop (`w10d` to `w113`) |
| `0x04` DISCONNECT | If the block and the map allow it: clears `SCSIRATE`, ACKs, waits for `REQINIT` or `BUSFREE`, requires `BUSFREE`, goes idle (`w114` to `w118`, `w16d` to `w173`). Otherwise treated as unknown |
| `0x03` RESTORE POINTERS | ACKs and waits for the next `REQ` (`w135` to `w137`) |
| `0x08` NO OPERATION | ACKs (`w134`) |
| `0x01` extended | Only MODIFY DATA POINTER (length 5, code 0) is handled here, if the block allows it (`w119` to `w131`). Every other extended message, including SDTR and WDTR, writes `0x71` (`w132`) for the driver (`0x8101c378`) |
| `0x07` MESSAGE REJECT and all others | Writes `0x41` (`w10c`) for the driver (`0x8101cc5c`) |

**`intstat 0x50` in the timeout message.** The low nibble is clear, so no interrupt is pending. The high nibble 5 is the sequencer code for a check condition, left from `w0e4` (`0x51`) after the driver cleared `SEQINT`; the book says the code is valid only while `SEQINT` is set, so what the chip reads back afterwards is unknown and the retained value is inferred. It does not describe the command that timed out.

The driver side:

- `adp_poll_status` (`0x81019c44`) loops once per millisecond: pause (`0x8101d1cc`), read `INTSTAT` (`0x8101d370`), call `0x810245d0` if `CMDCMPLT` is set or `0x81024688` if any of bits `0x0d` is set, unpause (`0x8101d270`). The timeout message (`0x81019df0` to `0x81019e28`) prints the last value read.
- For code 5, `0x81024688` writes `CLRINT` = `CLRSEQINT` and calls `0x8101b6e0`. That reads the status byte from scratch `0x3c`, completes the command with it (no automatic request sense; the layer above issues one), sets the target's rate byte back to need-negotiation (`0x8f`) if it negotiates, ACKs the message through `SCSIDATL` and writes `SEQADDR0` = 0 and `SEQADDR1` = 0 to restart the idle loop.

So a timeout that shows `0x50` means the sequencer raised nothing after the last check condition (inferred): it is idle waiting for a reselection it has not seen, or spinning in a wait such as `w162` (`REQINIT`) or `w171` (bus free after DISCONNECT). After DISCONNECT the image needs `SSTAT1` `BUSFREE`, then `SELDI` with `ENRSELI` set, an IDENTIFY in message-in with bit 7 set, and `SELID` bits 3:0 zero. Reading `SEQADDR` and `SCSIBUSL` on the model at the timeout would tell the cases apart.

## Reset

All reset facts are from the AIC-7870 book and so inferred for the AIC-7880 (PDF 61, 98 to 99, 137, 139 to 140).

- `HCNTRL` `0x05` and `SEQCTL` `0x90` match the book's register summary and register text (PDF 60, 98 and 137); the reset text says `HCNTRL` is cleared to `05` by `RST#` or `CHIPRST`. No AIC-7880 book is held (the Library holds the AIC-7870 and AIC-7890A books only).
- `CHIPRST` in `HCNTRL`, like PCI `RST#`, stops the sequencer and any active DMA, clears the interrupt causes and the FIFO control, and leaves the sequencer paused. `HCNTRL` reads `0x05` (`PAUSE` and `CHIPRST`, with `CHIPRSTACK` after the reset completes), `SEQCTL` reads `0x90` and `SEQADDR` and the host address registers read zero. `HCNT0` to `HCNT2` list an init value of `00`.
- Per-register reset values are in the defs unit ([registers.md](registers.md)). The registers whose book entries conflict or depend on a pin are listed under [Complete register map](#complete-register-map).
- Unknown: the reset value of the O2's `HCNT` bytes on the fitted chip, and whether scratch RAM, SCB RAM and sequencer RAM keep their contents through `CHIPRST` or `RST#`. An AIC-7880 book, or a read of scratch RAM after a reset taken before firmware writes it, would settle both. The NT driver does not rely on retention: it writes the scratch bytes it needs at start (see [Host memory structures](#host-memory-structures)).

## Byte order

- The PCI configuration header is little-endian PCI fields. The functional registers are byte addressed: `0x88` to `0x8b` hold host address bits 31:0 least significant byte first, `0x8c` to `0x8e` hold count bits 23:0, and sequencer instruction bytes are uploaded least significant byte first (inferred; AIC-7870 book PDF 99 and 139 to 140; Linux `aic7xxx_core.c` program download).
- On the O2 the chip sits behind the MACE PCI bridge, which presents sub-word accesses with the address XOR rule on the CPU side (byte at `p ^ 3`, halfword at `p ^ 2`, words unchanged) and no value swap. The rule and its grades are on [the MACE base page](../../platforms/ip32/mace-base.md#cpu-programmed-io). A driver or model therefore addresses register `r` at CPU offset `r ^ 3` for byte accesses (inferred; the guide gives the rule, no AIC-7880 read was taken).
- The MACE bridge gives the chip two views of host RAM, byte swapped at PCI `0x00000000` (ordinary DMA) and native at `0x40000000` ([bus-master memory windows](../../platforms/ip32/mace-base.md#bus-master-memory-windows)). The host-memory arrays below are therefore words the little-endian NT driver stores least significant byte first. IRIX uses its own arrays ([IRIX completion area and command layout](#irix-completion-area-and-command-layout-established)). Its queueing routine stores each PCI address in the pointer table as a plain 32-bit word, with no swap, and gives the chip the table's address in the native view (established, IRIX 6.5.7 `adphim` source). RAM therefore holds the word most significant byte first and the chip reads it least significant byte first with its value unchanged (inferred, from the native-view rule).

## Host memory structures

The chip has no descriptor list in the PCI sense; the sequencer program fetches commands. The structures below are the NT miniport's convention (established, from the shipped driver, not a chip property).

- At start the driver writes four 32-bit bus addresses into scratch RAM: the SCB address array at `0x3d`, the queue-in array at `0x42`, the queue-out array at `0x56` and the completion map at `0x5a`. It sets scratch `0x41` to 0, bytes `0x3b` and `0x3c` to `0xff` and bytes `0x46` to `0x55` to `0x7f`.
- To queue a command it stores the SCB's bus address and slot number in host memory, appends the slot to the queue-in array, then increments scratch `0x41`. That write is the doorbell. The driver never writes `QINFIFO` or reads `QOUTFIFO`.
- Completion is read from the queue-out array in host memory, where `0xff` means empty. On an empty slot the driver reads `QOUTCNT`, compares bit 0 with a parity bit it keeps, and writes `CLRINT` bit 1 when they differ. A sequencer image's idle loop takes a non-zero scratch `0x41` into a fetch of one byte from the queue-in address, then the SCB array and the completion map (established; decoded statically with the public assembler layout).
- The SCB itself is firmware convention (the book calls its contents application specific, PDF 186). See [SCB storage](#scb-storage-the-page-pointer-the-counter-and-the-window) for the chip-side page window.
- The driver never adds the `0x40000000` native-view bit: the SCB addresses (0x18bac) and the base of the four arrays (0x1a9f4, stored at 0x1aa24) are `ScsiPortGetPhysicalAddress` results with no view bit added (established, NT). Which MACE view they name is therefore decided by the DMA mapping of the HAL it runs under, not by this driver or the chip.
- The chip defines no host-memory completion ring. On parts without the command channel the public Linux sequencer writes a status byte to host memory by loading the host address and count, resetting the FIFO, writing the byte through `DFDAT`, then setting `HDMAEN` and `FIFOFLUSH`: an ordinary use of the byte path, not a private command format (established; Linux `aic7xxx.seq` lines 2077-2104, OpenBSD `aic7xxx.seq` lines 2140-2152, mainline pins; book PDF 139-150).

### IRIX completion area and command layout (established)

From the IRIX 6.5.7 source of the same hardware interface module, corroborated where stated by the 6.5.30 IP32 objects. The NT miniport above uses a different doorbell.

- The command prefix is 32 bytes. Bytes 0-3 hold the segment count, the CDB length, the control flags and then the target and LUN (target in the high nibble). Four-byte pointers to the segment list and the CDB sit at offsets 4 and 8, four-byte residual and current-address fields at 16 and 24, and the last word holds an 8-bit host status and a 24-bit current length. The 6.5.30 object corroborates the size, the first fields and the pointers; the other bytes belong to the sequencer program.
- The pointer table has one 4-byte PCI address per 8-bit command ID. The host stores the prefix address, then writes the ID to `QINFIFO`. The NT miniport never writes `QINFIFO` and uses the scratch `0x41` doorbell.
- A segment is a 4-byte PCI address plus a 4-byte count whose top bit marks the last element; a command with no data still has one terminal element of zero length. The CDB sits in a separate 12-byte host area pointed to from the prefix.
- The completion area is 256 bytes aligned to 256 and filled with `0xff`; its PCI native-view address is published in controller scratch. Each entry is a 1-byte command ID in a 4-byte logical slot. The consumer starts at logical index 4 and moves down by 4 with 8-bit wrap (4, 0, 252, 248), and on the big-endian CPU the byte read is at offset logical+3 (7, 3, 255).
- Consumer order in the kernel: check the next memory byte before reading `INTSTAT`; on an empty slot read `INTSTAT` once and recheck memory; drain adjacent valid entries; clear `CMDCMPLT`; check once more for an arrival during the clear. Reset reinitialises the area and republishes the pointer. The standalone path allows one outstanding command, scans the area as a consistency check, and on a hard reset resets the index and republishes the pointer but leaves the bytes; the next enqueue clears all 256 bytes.
- The 6.5.30 setup registers vendor `0x9004` device `0x8078`, requests INTA, maps 1,024 bytes of BAR1, writes `DSPCISTATUS` = `0x80` and enables `HCNTRL.INTEN` after the sequencer upload and channel setup. The compiled inquiry loop covers 16 target IDs, skips the adapter's own ID and probes up to 7 more LUNs after LUN 0; a PROM-supplied initiator ID can override the configured one (this does not establish the bus width). The IRIX 6.5 base configuration permits disconnect on ordinary targets and suppresses CD negotiation by default, matching the 6.5.7 source defaults; installed 6.5.30 settings are unknown.
- The sequencer writes one byte per slot, not a 4-byte record: the completion routine at words `0x0dc` to `0x0e3` of the 1,708-byte image makes two 1-byte DMA writes (`HCNT` = 1) through the pointer in scratch `0x56` to `0x59`. It writes `0xff` at the current address, then the command ID at that address plus 4, moves the low address byte down by 4 with no carry, and raises `CMDCMPLT` (established, decoded with the public assembler layout). The other three bytes of a slot keep their `0xff` fill, and the first ID therefore lands in logical slot 4.

### Sequencer images (established)

- The stock IP32 PROM uploads a 1,696-byte image (424 words, SHA-256 `41a35ffa9d41e9651705312d7257816fe872eaa27e81c503f5fdcbc36f2181ac`) using byte register accesses and compares every byte on readback, possibly returning early on a mismatch. The older standalone PROM source's image is byte-identical. The PROM sequencer reads a 4-byte command pointer from an upper PCI address whose low three bits are 4, then a 28-byte prefix from an address with the same low bits (4 + 28 matches the 32-byte prefix, an inference). The same 1,696 bytes (matched by SHA-256) sit in the 4.18 PROM image, the 431,872-byte file read on [the MACE base page](../../platforms/ip32/mace-base.md), at file offset `0x629d0` (established, hash match). Through that page's mapping (firmware segment loaded at `0x81000000`, initialised data 0x10 bytes later in the file than its address, so file offset = `0x9300` + address - `0x81000000` + `0x10`) this is PROM address `0x810596c0` to `0x81059d5f`. The 4.8 image (428,800 bytes) holds the same bytes at file offset `0x61c70`; its load address was not derived. The 6.5.30 payload is the 4.18 file without its first 256 bytes, so the same bytes are at payload offset `0x628d0`.
- The IRIX 6.5.7 source and the 6.5.30 IP32 controller objects carry the same 1,708-byte image (427 words, SHA-256 `b8c18a7a66b0d3d6f0e8fa288ada8c6767a01858bc50d4452c708aa365c9a1b0`).
- The PROM's storage path attaches over PCI, issues INQUIRY at LUN 0 of each target on each adapter (skipping the initiator ID), then does disk or CD operations: it prepares a CDB and a software-owned SCB, maps data into PCI segments, queues a 1-byte index, then polls `INTSTAT` and a host-memory result before calling the saved callback.
- NT sequencer: in the 1,964-byte image the driver loads, address 4 jumps to a routine that counts the 16-bit value in SCB bytes `0x10` and `0x11` down to zero, then writes `INTSTAT` with `SEQINT` and `INTCODE` 0. `0x0b54` is 2900 iterations of a two-instruction loop, so the `SEQINT` is the delay's tick and not a fault. Assuming the AIC-7870 divider this is 2900 x 2 x 100 ns = 580 microseconds with `FASTMODE` or 725 microseconds at 125 ns, and 4000 rounds is about 2.3 s with `FASTMODE` (inferred; the AIC-7880 input clock is unknown). The image also holds `XOR`, `JC` and a read of `SELID`, none of which the driver uses on a normal command (inferred).

## Interrupts

The interrupt registers (`INTSTAT`, `CLRINT`, `SIMODE0`, `SIMODE1`, `ERROR`) are described under [Error and interrupt registers](#error-and-interrupt-registers-at-0x91-and-0x92) and [Interrupt code and PCI error status](#interrupt-code-and-pci-error-status). `SEQINT`, `SCSIINT` and `BRKADRINT` pause the sequencer when raised; `CMDCMPLT` does not. An `INTSTAT` cause drives the pin only with `HCNTRL.INTEN` and PCI `MASTEREN` set. `HCNTRL.SWINT` drives it too, given those two, a memory or I/O decode enable and `POWRDN` clear, and `POWRDN` suppresses the pin altogether (inferred; PDF 138, printed 4-69). The two onboard chips raise PCI INTA, which the O2 routes to CRIME interrupt inputs 0 and 1 ([interrupt routing](../../platforms/ip32/mace-base.md#interrupt-routing)).

## Errata and driver workarounds

Software expectations from the public Linux `aic7xxx` driver at mainline `db2ddb87143519e20a95aa36c60b36107b736a58` (kernel version 7.2-rc7 in its `Makefile`; `aic7xxx.h` bug list and `ahc_aic7880_setup` in `aic7xxx_pci.c`, and the `DSCOMMAND0` and cache line handling in the same file). The vendor's own errata sheet is not held; the list is the driver author's reading of the silicon.

- Every AIC-7880 gets the wide-odd scatter-gather bug flag: the scatter-gather wide-odd-byte feature does not work on SCSI-to-host transfers.
- Revision 0 chips get the cache-line streaming bug flag (the driver clears `CACHETHEN` in `DSCOMMAND0`) and the memory-write-invalidate bug flag (cache-line residuals on scatter-gather segments are wrong if MWI is allowed). The OpenBSD report of one O2 prints revision 0 for both controllers, so both flags apply to a Linux guest there ([Observed on O2 controllers](#observed-on-o2-controllers)).
- Revision 1 and later chips get a PCI 2.1 retry bug flag instead: a retry on a non-empty data FIFO fails, and the driver writes the cache line size register to 0 when it is 4 dwords.
- IRIX does not apply them (established). The 6.5.7 source of `adphim` and its driver never write `DSCOMMAND0` (the `CACHETHEN`, `DPARCKEN`, `MPARCKEN` and `EXTREQLCK` bits are only defined there) and never write PCI configuration space; the driver reads the revision once, for the hardware inventory record. The shipped 6.5.30 IP32 driver object imports only the configuration read call, no write, and the shipped `adphim.a` has no access at the big-endian offset of `DSCOMMAND0` (CPU `0x87`), against seven at the offset of `HCNTRL` (CPU `0x84`) as a control. The NT miniport has no access at chip offset `0x84` either (positive control: its `HCNTRL` accesses at `0x87`). The O2 PROM does set the cache line size to `0x20` and writes `COMMAND` = `0x46`, which leaves memory write and invalidate off, so the revision 0 MWI flaw is not exercised by any of these three. Linux and OpenBSD do write `DSCOMMAND0`: Linux sets `MPARCKEN` and `CACHETHEN`, clears `CACHETHEN` for revision 0 and leaves `DPARCKEN` as it found it on a non-Ultra2 part. The bits are real on this family (Adaptec's own IRIX header and Linux both define them at the same positions as the book), but whether the AIC-7880 honours each one is inferred.

## Board wiring

Devices 1 and 2 on the O2's PCI bus are the two chips, at device numbers 1 and 2 (devfn `0x08` and `0x10`). INTA goes to CRIME input 0 and 1. BAR1 is assigned by the PROM at `0x80001000` and `0x80002000`, reached at CPU `0x1a001000` and `0x1a002000`. The grades and the PROM addresses are on [the MACE base page](../../platforms/ip32/mace-base.md#device-numbers) and [its set-up note](../../platforms/ip32/mace-base.md#what-the-prom-leaves-in-the-onboard-scsi-functions-configuration-space). The SRAM fitting, `MPORTMODE` and the `WIDEPS#` strap are open ([Still open for the O2](#still-open-for-the-o2)).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Complete register map](#complete-register-map) |
| reset values | [Reset](#reset) (inferred from the AIC-7870 book; `HCNTRL` and `SEQCTL` values checked against it) |
| bring-up sequence | [Initialisation after the first reset pass](#initialisation-after-the-first-reset-pass) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [Host DMA](#host-dma) and [Host memory structures](#host-memory-structures) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error and interrupt registers at 0x91 and 0x92](#error-and-interrupt-registers-at-0x91-and-0x92) |
| timing and ordering | [Sequencer clock, single step and pause](#sequencer-clock-single-step-and-pause) |
| revision differences | [AIC-7880 against AIC-7870: identity basis](#aic-7880-against-aic-7870-identity-basis) |
| software expectations | [What the shipped drivers do](#what-the-shipped-drivers-do) |
| pixel formats and arithmetic | Not applicable: a SCSI controller moves bytes and carries no pixel data |
| algorithms | The chip generates and checks byte parity on the SCSI bus, the external SCB RAM ([Parity on external SCB reads](#parity-on-external-scb-reads)) and sequencer RAM. Software computes none of it and sees only the error causes in [Error and interrupt registers](#error-and-interrupt-registers-at-0x91-and-0x92) (inferred; AIC-7870 book) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Open items

The unknowns are stated in the sections above. The register-map ones are collected in [questions/aic7880-register-map.md](../../questions/aic7880-register-map.md) and the chip's entry is in [questions/README.md](../../questions/README.md).

## Cold read

Last read at 3223e009a651 on 2026-12-24: 2 gaps fixed, 37 hardware-only, 25 model approximations listed below. Partial: the page changed after this read and needs a fresh one; whether `STIMESEL` 0 is 256 ms or 256 s.

- `SXFRCTL0` writes with `FAST20`, `DFPEXP` or `SCAMEN` set are refused, though the IRIX and Linux drivers use `FAST20`.
- `SIMODE0` refuses `ENSELINGO`, `ENSWRAP` and `ENDMADONE`; `SIMODE1` refuses `ENATNTARG` and `ENPHASECHG`.
- With internal SCB RAM, `QINFIFO` stops the chip on an ID of 16 or more, a full write or an empty read, where the book ignores the last two; with external RAM a full write is dropped. A sequencer write to `QINFIFO` stops the chip.
- No Automatic Access Pause: an unpaused host access to `SCSIDATL`, `SCSIBUSL` or `SCSISIGO` is an error.
- Unassigned offsets read `0xff` and stop the chip; `0x8f` reads zero.
- A host write to `DSLATTIME` (`0x85`) stops the chip, so `HADDLDSEL` never selects the high host address page.
- A sequencer write to `0x8f` while running stops the chip; host writes are ignored.
- `SLEEPCTL` (`0x1c`) reads zero and drops writes, each logged; the sleep mode is absent.
- Data phases are asynchronous and narrow only, one command at a time, with no tagged queueing.
- `SBLKCTL` resets to `0xc2` (the `WIDEPS#` strap is unknown); revision reads 0 and subsystem IDs zero.
- Config `0x40` reads zero on the O2, so `RAMPSM`, `MPORTMODE` and `REXTVALID` read 0, and no Linux Ultra fix-up is applied.
- `SEECTL` grants at once (`EXTARBACK` reads 0), `SEERDY` is always set (no 800 ns), and `SEEDI` follows `SEEMS`.
- `STIMESEL` is 256/128/64/32 ms, and setting `ENSTIMER` during a selection starts the interval then.
- Selecting its own ID, or an own ID of 8 to 15 while narrow, stops the chip.
- `SCBPTR` above 15 aliases page `SCBPTR & 0x0f`; four-byte window writes are taken least significant byte first.
- `CHIPRST` zeroes scratch RAM and the SCSI status bits; PCI reset also zeroes sequencer and SCB RAM.
- The return stack is a four-entry circle, zeroed at reset, with no overflow or underflow error.
- `FUNCTION1` resets to input 0 (reads `0x01`), and a write to `ALLONES` stops the sequencer.
- Opcodes `0x6` and `0x7` are illegal instructions; the `FLAGS` updates and the `JC`/`JNC` transfer effects are model choices.
- A breakpoint pauses before the instruction runs.
- The sequencer is untimed by default; the clocked option uses 100 or 125 ns per instruction.
- FIFO start thresholds are 3, 16, 24 and 32 quadwords (selector 0 is 3, where the page's table conflicts); `DFTHRSH` stays set above the level.
- `FIFORESET` clears `HDONE` and can cancel the active command; `DFCNTRL` bit 7 is refused and `WIDEODD` does nothing.
- `DFDAT` writes with `SCSIEN` and `SDMAEN` set feed the CDB in COMMAND phase.
- A zero `STCNT` in command DMA sets `SDONE`.
