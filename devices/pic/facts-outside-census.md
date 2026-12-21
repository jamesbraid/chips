# PIC: facts outside the register census

The PIC is the PCI-X bridge of the IP53 family (Origin 350, Tezro, Onyx 350) and of the SN2 family (Altix, Prism): one chip with two PCI-X heads, each with its own register block and bus. Register offsets, widths and access come from the generated contract in [devices/pic/registers.toml](registers.toml) and the bit constants in [devices/pic/registers-extra.toml](registers-extra.toml). The family and widget identity are in [bridge-family.md](../bridge/family.md). The Tezro widget map is in [platforms/ip35/tezro-widget-11.md](../../platforms/ip35/tezro-widget-11.md), and the IO9 interrupt pins are in [questions/ip35-io9-pci-wiring.md](../../questions/ip35-io9-pci-wiring.md). This page holds the rest.

Grades: **established** (an instruction or code path read in full, a published register header, a cited manual page or a captured value, for what it literally shows), **software expectation** (what a driver or firmware needs; never a chip fact), **observed** (a printed capture or model-run result, for that machine or model only), **inferred** (a reasoned reading, including anything taken from a sibling chip), **unknown** (with the test that would settle it). **Approximation** is as in [AGENTS.md](../../AGENTS.md). Firmware reads are static readings of shipped images. Driver code shows what software expects, not what the chip does. A statement with no grade is unknown.

## Error bits and clears

| Bit or item | Meaning | Grade |
| --- | --- | --- |
| Status `0x100` bit 11 | PCI master timeout, recorded only when enable bit 11 is also set | inferred: the public IA64 header says the error view shows its errors "even if they are not currently enabled", which implies status does not; no source states the status rule for this bit |
| Error view `0x170` bit 11 | The same timeout, recorded whether or not it is enabled | established (public IA64 PIC header, error-interrupt-view comment) |
| Status `0x100` bit 34 | PCI-X master timeout | established |
| Reset `0x110` bit 6 | Clears the multiple-error indication | established |
| Reset `0x110`, other bits | A one written at an error bit's own position clears that bit and rearms the error registers. Any write to `0x110` also clears the error view. | established |
| Status `0x100` bits 7:0 | Current level of the eight input pins, read-only | established |

The PIC clears one error bit per position. Bridge and Xbridge clear whole groups with a single strobe, so software written for those chips does not port directly. [bridge-family.md](../bridge/family.md) has the same finding for the wider register layout.

Unknown: which bit a head in PCI-X mode sets for an unclaimed configuration cycle, bit 11 or bit 34. Test: a configuration read of an empty device on a PCI-X-mode head, then reads of `0x100` and `0x170`.

The IA64 PIC probe writes bit 0 of `0x110`, the Bridge group strobe, together with the PCI-X bits. Whether a PIC honours that bit is unknown. Test: latch a status bit, write only bit 0 of `0x110`, and read `0x100` and `0x170`; the bit stays set if bit 0 is not a group clear.

## Empty-slot configuration reads

Inferred: a configuration cycle that no device claims ends in a PCI master timeout, and the processor sees a bus error. Nothing public states this for the PIC, and no capture of an empty slot exists.

Unknown: what the PIC returns to a configuration read that does not fault. All ones is the PCI convention for a master abort, but no PIC source states it; the all-ones the IRIX Tezro-class drivers see comes from a guarded read that substitutes `0xffffffff` on a fault ([what OpenBSD does with a PIC](#what-openbsd-does-with-a-pic-software-expectation)), so it does not show what the chip returns. A model that returns all ones is making a selection, not following a fact. Test: a configuration read of an empty device with the processor-side fault guard disabled, on an Origin 350 or Tezro, under a physical-test proposal. The Tezro's observed failing reads are in [software/firmware/ip35/ip35-boot-probe-registers.md](../../software/firmware/ip35/ip35-boot-probe-registers.md).

How the stock IP35 PROM 6.210 probes one 32-bit configuration read (inferred, from the shipped image):

1. It writes `0x41` to the head's reset-interrupt low word (`+0x114`) before the read. That write is inside its own fault guard.
2. It reads the device's configuration word inside a fault-recovery context.
3. If the read faults, it clears the Bedrock processor-interface error records, writes `0x41` again and reports the slot absent.
4. If the read completes, it reads the identity word at `+0x04`. For a PIC part (`0xd102` or `0xd112`), it tests bit 11 of the status low word (`+0x104`). For an Xbridge part (`0xd002`), it tests bit 11 of the error view low word (`+0x174`). Bit 11 set means absent.

The PROM probes function 1 only when function 0 is present and the header's multifunction bit is set. It never probes functions 2 to 7. Device 0 is the PIC's own configuration device. The PROM probes it, and what the PIC returns there is unknown. Test: a configuration read of device 0 on a head, with no writes, under a physical-test proposal.

The PROM clears the enable register before the probes. With every enable bit clear, the bit 11 status test cannot fire, so the PROM's "absent" answer must come from the fault path. The same reading also means a status latch that ignores the enable would make later devices on that head look absent.

Test that settles the inference: one configuration read of an empty device at the PROM prompt on an Origin 350 or Tezro, with no writes, followed by reads of the same head's `+0x104` and `+0x174`. That needs a physical-test proposal first.


**`0x41` and `0x8` written to the reset register (PROM 6.210).** `0x41` sets bit 6 (the PIC's multiple-error clear) and bit 0 (the Bridge and XBridge PCI error-group clear); the PIC field layout gives bit 0 no meaning, though the IA64 PIC probe writes it too. To clear a latched status bit 11 under the per-bit rule, write `0x800`. If a model latched status bit 11 whatever the enable, the PROM's `0x41` would leave it set and every later device on that head would read absent, yet a real Tezro head with device 2 empty still lists device 3: that fits only if the PIC also honours bit 0 as a group clear (so that reading is not excluded; inferred). The bridge sanity diagnostic writes `0x8` (`0x1fc4ce68`) after provoking the invalid-address error; on Bridge and XBridge that is the request-dispatch group clear, the PIC has no bit-3 field, and its effect on a PIC is unknown. The same rule makes any unclaimed function a master timeout (inferred; no public source states it for unclaimed functions). Device 0 is the PIC's own configuration device: the PROM probes it, the real inventory lists no device 0 on any head, and what the PIC returns there is unknown.

**Configuration-record budget (established from PROM 6.210, one run on a model).** The PROM writes the node's configuration-area directory entry from the constants `0x30000` and `0x10000` (`0x1fc60710` to `0x1fc60718`; reading them as offset and size is inferred). It splits that area into three heaps of `0x2100`, `0x6c00` and `0x5fa0` bytes (`0x1fc54b54`), halves the second and keeps the first `0x3600` bytes for components (`0x1fc54d80` to `0x1fc54dd8`). Each component costs `0xc0` bytes plus a `0x10`-byte header (`0x1fc54494` calling `0x1fc53fb0`), and an allocation succeeds only while the new end stays below the heap limit, so a node holds at most 66 components (an upper bound; whether anything else draws on the heap was not determined). A model run with phantom components on four heads ran out, which fits.


## The 0x7c write in the PROM bridge diagnostic

Read from the shipped PROM image (the stores and their order are established; what the write is for is inferred), for the XBridge and both PIC heads:

1. Enable bit 24 of the enable register (`+0x108`).
2. Write a host-error number to `+0x12c`.
3. Write `0xdeadbeef` to `+0x7c`, the low word of slot `0x78`.
4. Poll the status low word for bit 24.
5. Check that Bedrock processor-interface pending register 0 has bit *n* set, where *n* is the host-error number.

The PROM repeats this for number 0 and for numbers 7 to 19. Between levels it writes only bit 3 to the clear register's low word, and it never writes bit 24 to that register.

The public IA64 PIC header marks slot `0x78` read-only. The OpenBSD driver names bit 24 as the invalid-address interrupt, recorded for the Bridge family as `INT_STATUS_INVALID_ADDRESS` in [devices/bridge/registers-extra.toml](../bridge/registers-extra.toml).

Established, as printed output: the verbose heavy-diagnostic capture of a real four-processor Tezro, PROM 6.210, shows no status-bit failure message and no interrupt-delivery failure message for either PIC. The capture shows the checks passed. It does not show register values.

Unknown: whether a write to bit 3 of the clear register clears status bit 24, or whether each invalid write sends a new interrupt while bit 24 stays set. Whether a write to any other read-only or undefined register also sets bit 24 is unknown. Test: write bit 3 to `0x110` after a provoked bit 24 and read `0x100`. Test: an aligned 64-bit write to `0x78` and a 32-bit write to `0x0c`, each followed by a status read.

## Eight-byte processor stores to a 32-bit device

Question: an aligned eight-byte store through a PIC window to a function with 32-bit registers. Which half lands at the lower PCI address?

- Candidate (a): two 32-bit data phases, the more significant half first, so it lands at the lower address. Each phase follows the narrow-width byte rule, a CPU byte `a` to PCI byte `a XOR 3`.
- Candidate (b): one 64-bit data phase, reversed as a whole doubleword, so the less significant half lands at the lower address.

Inferred: candidate (a). No PIC specification is held, so the chip itself is not established. Evidence:

1. SGI's *IRIX Device Driver Programmer's Guide*, 007-0911-210, (November 2003), printed page 719, says 64-bit PIO is handled as two 32-bit units, with the more significant half first, and tells drivers to swap or store the halves separately before writing a 64-bit PCI register. The guide describes SGI's PCI adapters in general and does not name the PIC. It is a software expectation.
2. Broadcom's *BCM57XX Programmer's Guide*, 57XX-PG105-R, printed pages 232 to 234, says the Ethernet chip is internally 64-bit big-endian. With endian word swap set, a 32-bit access at offset 0 of an eight-byte field reaches the more significant word. The guide draws no figure for word swap on a 64-bit phase. Established for 32-bit phases. Unknown for 64-bit phases.
3. The public Linux network driver writes the high half at `+0` and the low half at `+4` as two 32-bit stores. That agrees with candidate (a).
4. The factory gigabit port on an Origin 350's IO9 sits behind PIC head 0. Under candidate (a) its drivers work. Under candidate (b) split into two 32-bit phases, the halves would swap. That the port works is inferred from SGI shipping it; no traffic capture is cited.

Unknown: the same question for 64-bit phases, and whether the Ethernet chip's word swap acts on them. What would settle it: a PIC specification section on data-phase width and Device bit 22, a published Broadcom statement on 64-bit phases, or a measurement on a PIC revision 3. The measurement stores an asymmetric doubleword to a read-write 32-bit register pair on a function with no swap of its own and reads the pair back as two 32-bit loads. That needs a physical-test proposal first.

The Bridge version of this question is open in [bridge-family.md](../bridge/family.md).

**Evidence that decides nothing (software expectation).** Linux IA64 SN2 drives the same PIC from a little-endian host whose PIO path keeps byte addresses, so any doubleword store there puts the low half at the lower address whatever the data-phase width; Altix code cannot tell (a) from (b). The SN2 provider sets Device bit 22 (`dev_size`, `pic.h` lines 1630 to 1655) only when a driver asks for a 64-bit device (`pcibr_dvr.c` lines 403 to 406 and 3790 to 3793; line numbers checked in the pinned `linux-2.4.37` tree). The IRIX IP35 provider behaves the same way: the only routines found that OR bit 22 into a Device value act on an explicit caller flag (in the kernel's PCI bridge object at `0x1f4` to `0x238`, and the per-device attribute interface at `0x40b8` and `0x41ec`), and neither network driver passes one. A model run that traced these stores showed IRIX leaving bits 13 and 22 clear on the Tigon and BCM570x windows; that is guest programming observed on the model, not hardware. OpenBSD's `xbridge_write_raw_8` stores `htole64` doublewords, which preserves a byte stream only under (b); every OpenBSD sgi bus tag defines that helper (`xbridge.c` at the pinned `openbsd` tree, `7011342f6a72`, lines 802, 821, 1711 to 1717) and no caller on a Bridge-family device was found, so it is weak evidence against (a). Linux IP27, IP30 and IP35 `writeq` has no identified caller on a 32-bit device either.

Two further sources for the eight-byte store question. The IRIX 6.5 guide to PCI device drivers (printed p. 718, Table 20-1) gives the 32-bit rule that system byte 0 goes to PCI byte 3; its text on 64-bit registers says the more significant half goes first and lands at the lower PCI address, and tells drivers to swap the halves or store them separately before writing a 64-bit PCI register. The paragraph is unchanged in substance from revision 070 (1996) and names only the O2 adapter and the Origin 2000, Onyx2, Origin 200 and Octane adapters, so it is SGI's statement for its PCI adapters and does not name the PIC. Software expectation. The BCM570x programmer's guide (PG105) shows the word swap reaching the internal more significant word at offset 0 in its ring-control-block example (Figure 93, Table 100: host ring address MSB at `+0x0`), the unswapped case reaching the less significant word at offset 0 (Figure 92), and a 64-bit phase with no swap mapping most significant byte to most significant byte (Figure 91); it draws no figure for the word swap on a 64-bit target phase, and its text describes the bit with no width limit. Established for 32-bit phases, unknown for 64-bit phases.

## Device bit 19 (swap_direct)

Set in the Device register (`0x200` plus 8n), bit 19 is named `swap_direct` in the public PIC header. It is set for byte-stream requests and cleared for word-value requests. The mapping from the public byte-stream and word-value flags to this bit is in the SN2 driver. The IRIX 6.5.30 IP35 flag routine does the same for chip type 2, which is PIC (inferred from the numbering in the public SN2 headers).

The lane sense is inferred, not measured. Set selects the address-preserving byte map. Clear selects the lane-preserving map, so a card's byte at address `a` of an aligned word lands at `a XOR 3`.

The IOC4 numbers its DMA bytes big-endian across the PCI lanes, as the IOC3 does. IRIX leaves the IOC4's own bit 19 clear. Changing the PIC's bit 19 sense therefore changes IOC4 serial output unless the IOC4's byte order changes with it. That interaction is inferred from driver code and not tested on hardware.

The open test for the sense is in [open-questions.md](../../questions/README.md) under the PIC direct-window lane sense.

## Processor PIO byte lanes: what the IRIX 6.5.30 IP35 kernel does

Question: how does software on a big-endian processor place byte, halfword and word accesses to a device behind a PIC, and does
anything differ for an enclosure ("outer") PIC of an IX-brick compared with the PIC of an Origin 350 or Tezro? Readings are of
`IP35/usr/cpu/sysgen/IP35boot` objects (sha256 in the Sources list); offsets are object offsets. Static readings, nothing run.

**One kernel, no host switch (established).** The object set carries one PIC attach (`pic_attach`, `pic_attach2` in `pic.o`) and one
Bridge-family driver (`pcibr.o`). Its branches test the chip type (`lh` at record +114, 2 is PIC), the chip revision (`lw` at +120,
low nibble 1), the bus index (record +72, 0 or 1) and the L1 brick-type code (record +138). None tests the compute brick or
the enclosure's position. So the swap and lane setup below is the same code for every PIC the kernel meets (established as
code). That the hardware behaves the same behind an outer PIC is **unknown**.

**What the kernel programs (established).**
- `pcibr_slot_device_init` (`pcibr.o` `0xdc18`, read in full): per slot, Device(n) loses bit 27, gains bit 16, and gains bit 25
  unless the chip is a PIC at revision 1. It does not touch bit 13 (`dev_swap`) or bit 19 (`swap_direct`): whatever the
  firmware left there stays until a PIO mapping rewrites bit 13.
- The address-translation routine behind `pcibr_piomap_alloc` (`0x1b24`, calls it at `0x1bac`) and `pcibr_piotrans_addr` (`0x1e38`, at
  `0x1e98`) is a static routine at `0x1250`. A request carrying flag `0x1000` (byte stream) wants the window's Device bit 13 set;
  any other request wants it clear. It reuses an existing window only when bit 13 agrees (`0x14b0` to `0x14d4`, `0x17d0`), and
  when it allocates a window it writes Device(n) with bit 13 set or cleared accordingly, bit 12 set for memory, the window offset in
  bits 11:0, and the other upper bits kept (`0x1864` to `0x1890`, store at `0x1aa8`). So bit 19 is never changed by a PIO mapping.
- The same routine, for the memory alias (space codes 4 and 5; bus index 0 at `0x4000_0000`, index 1 at `0xc000_0000`), sets Control bit 22
  (`mem_swap`) through `pcireg_control_bit_set` (`0x19c4`) for a byte-stream request and clears it (`0x1ae4`) otherwise. It keeps the
  chosen mode in the bus record (`+2724`) and refuses a later request for the other mode. Configuration space (space code 7 in this routine) is
  refused for flag `0x1000` (`0x157c`). Space code 2 returns the unmappable value when the chip is a PIC (`0x1788` to `0x1a68`), which agrees with a PIC having no I/O alias.
- `pic_attach2` (`pic.o` `0x64c`) writes Control as: clear bits 55:48 and set the bus index there, clear 62:61 and 47:40, set 31:30,
  set 29 unless revision 1, set 21 (`0xb70` to `0xbc0`, literal masks from `.lit8`). It sets neither bit 22 nor bit 9 (`sys_end`). The SHub 1 PROM's attach is a different program: it clears bits 21 and (revisions 1 to 3) 30, and clears only 42:40 of the 47:40 range ([PIC rows](prism-pic-rows.md#1-the-0x20-sequence)).
- Drivers that ask for byte stream or word values: `ioc4.o` and `sio_ioc4.o` pass flags 0 to `pciio_pio_addr` / `pciio_piotrans_addr` for
  BAR0 (space 8, 928 bytes; `ioc4_attach` `0x25c`, `ioc4_serial_attach` `0xcd8`), as does `ql.o` for the SCSI adapter (space 9, 256 bytes, `0x4664`). So their windows have Device bit 13 clear.

**Where software compensates for lanes (established as code).** In every IOC4 path the code reads and writes by the width it means and at the
plain offset: 32-bit `lw`/`sw` for registers, `lbu`/`sb` at `UART + n` for the 16550 registers (`hardware_init`, `sio_ioc4.o` `0x8f8`;
`ioc4_attach`, `ioc4.o` `0x204`), and for the ATA block a 32-bit access at `base + 4 * index`, with the byte and halfword forms
masking the loaded word and storing a whole word (`xide_putb` `0x905c`, `xide_getb` `0x9154`, vendor halfword `0x10a9` branch, `ide.o`). No
byte reversal instruction and no address `XOR` is on the IOC4 path. For other devices the kernel does the opposite:
- PCI config space: `do_pcibr_config_get` (`pcibr.o` `0xbadc`) reads one aligned word and shifts and masks in software, so a sub-word read is
  a word read. `do_pcibr_config_set` (`0xbb68`) stores a byte at offset `XOR 3` and a halfword at offset `XOR 2` (`xori` at `0xbba4`, `0xbbdc`,
  `0xbc2c`, `0xbc48`), a word at the aligned offset. The Tigon driver wraps both with the same XORs before calling the generic
  routines (`tg_pci_cfg_rd` `0x8c88`, `tg_pci_cfg_wr` `0x8cc8`, `if_tg.o`).
- The ATA driver for a non-IOC4 vendor halfword uses `index XOR 3` (byte) and `XOR 2` (halfword) (`ide.o` `0x9074`, `0x90c8`, `0x916c`, `0x91cc`).
- The SCSI adapter driver (`ql.o`) does 16-bit accesses at literal offsets that are the public SCSI-adapter register offsets with bit 1 flipped: `0xc2` (45
  sites) for the host command and control register that the public header puts at `0xc0`, `0x0a` (37) for the interface control register at `0x08`, and
  a mailbox command written to `0x72` with its status (`0x4000`) polled at `0x72` while an argument goes to `0x70` (`ql_enable_sram_parity`, `ql.o` `0xe94`, stores at `0xf94`, `0xfa0`, `0xfac`, poll at `0xfb0`). The access width is established; that these are the `XOR 2` images of those register offsets is **inferred** (register offsets from
  the public Linux driver for the part, not re-fetched here).
- The Tigon (Broadcom) and SCSI (QLogic) parts are the ordinary devices on an IO9 behind an outer PIC (see [IX-brick](../../platforms/bricks/ixbrick.md)); the audio
  drivers (`mad_dd.o`, `emu_dd.o`) carry the same XORs on their byte and halfword accesses and are not tied to a PIC.

Reading: the kernel treats a PIC window as a map in which a CPU byte at address `a` reaches PCI byte lane `a XOR 3` and a halfword reaches
`a XOR 2`, with 32-bit values kept numerically. The IOC4 is the exception because it numbers its bytes big-endian across the lanes (see
[devices/ioc4](../ioc4/README.md#ioc4-behind-a-pic-how-its-dma-bytes-are-numbered-public-linux)). That is a **software expectation** and an inference about the hardware (the XOR could equally be
done by Bedrock, the crossbar or the PIC); the kernel code cannot say which part reverses lanes.

**SHub-profile PIC (Altix, enclosure) on a little-endian Itanium host** (PSR.be clear means little-endian data references and PSR.be set big-endian: Intel *Itanium Architecture Software Developer's Manual* rev 2.3, volume 2 (245318), PSR field table, printed p. 2:24, and volume 1 (245317) section 3.2.3; established for the architecture. That the running Linux kernel clears PSR.be is a software expectation, not an SDM statement). Names this answers to: SHub-host enclosure PIC, IX-brick or IO9/IO10 PIC behind a SHub, ia64 host, processor-PIO byte lanes.
- *Does it need a processor-PIO lane rule? Yes, for byte-wide device registers, and shipped Linux supplies it in its register layouts, not in an access helper.* SGI's ia64 Linux accessors (`readb`, `readw`, `readl`, `readq` through `___sn_read*_relaxed`) are plain volatile loads with no byte swap and no address change, and no PIC code in the tree (`pcibr_provider.c`, `pcibr_dma.c`, `pcibr_reg.c`) swizzles a PIO access. The IOC4 UART driver reaches the 16550 registers by structure field; that structure is the IRIX register order with each group of four bytes reversed (register `r` at `r XOR 3`; [IOC4 byte lanes](../ioc4/byte-lanes.md)). Established as what Linux does on the SHub host. That the SHub-to-PIC path presents the lane a big-endian host reaches with `a XOR 3` is **inferred** from those two facts; no source measures it.
- *Does Linux set a PIC swap bit for PIO?* No: the only swap bit Linux names is the Device direct-DMA swap (`PCIBR_DEV_SWAP_DIR`, bit 19), read when it builds a DMA address (`pcibr_dma.c` line 120, checked in the linux-5.3 pin); it never writes Device bit 13 or Control bit 22 for PIO. The PROM sets bit 19 once for the IOC4 ([PIC rows](prism-pic-rows.md)). Established.
- *How does the code tell the host kind?* It does not. Linux has one PIC provider for every PIC; IRIX's one kernel has no host switch (paragraph above). The host byte order is fixed at build time. Whether an enclosure PIC behaves differently from a base-card PIC on a SHub host is **unknown**; it would be settled by a byte-access capture on an IX-brick.

**IX-brick and brick type (established as code; meaning inferred).** `pic_attach` (`0x42c`) asks the L1 for the brick type. For codes `0x30` and `0x56`
it names the buses `agp/0` and `agp/1`, for every other code `pci-x/0` and `pci-x/1`. `pic_attach2` then picks slot limits and read-response-buffer
splits from a table indexed by the code minus `0x23` (`pic_attach2` `0x9d8` to `0x9fc` and `0xef4` to `0xf10`; the tables are at `.rodata +0x448` and `+0x5e8`, targets `0xa20`, `0xa58`, `0x12d8`): codes `0x23`, `0x37`, `0x38`,
`0x39`, `0x3d`, `0x45`, `0x51` get slots 0 to 1 (the bytes the "slots %d-%d" message prints, record +49 and +50), code `0x39` slots 0 to 2 when `pcibr_widget_to_bus` returns 2
(`0x12c0`), code `0x3d` slots 0 to 3 when it returns 1 (`0x12cc`), codes `0x30` and `0x56` slot 0 only. The public Altix header calls `0x3d` the IX-brick and its bus 1 holds the IO9 at config devices 1 to 4; reading code `0x3d` that way is inferred.
None of these branches touches a swap bit.

**IP35 PROM (6.210).** The CPU PROM reaches the IOC4 with 32-bit stores and loads at `+0x20`, `+0x28`, `+0x30`, `+0x38` and a byte load of the UART line status at `+5`
(`0x1fc2af84`, `0x1fc2af18`); its PIC accesses are the interrupt-clear and probe sites in the census (`0xc00000001fc41f38`). It programs no Device or Control swap bit.
The BaseIO monitor inside the same image (gzip ELF at image offset `0x8cbb0`, sha256 of the decompressed ELF `f903b3ce33b86c286f168ba43395f36a0073c24b1d4e703adce240f683b8c2d7`)
carries its own Bridge-family driver; where it sets Device bit 13 or Control bit 22 is **unknown** (not read). Route: disassemble the monitor from its two direct-map attach routines (below) and list the stores to `+0x20`/`+0x24` and `+0x204 + 8n` and their flag arguments.


**Short device-I/O windows: what public software shows (software expectation; no PIC specification).** OpenBSD's IP35 register header and Linux's SN2 PIC resource mapper describe four independently programmed short windows per head. The Linux mapper aligns each PCI base to the window's size and masks memory addresses to bits 29:0; the headers name a per-window base, a memory or I/O select, a programmed-I/O swap and a target-size field. These establish the address mapping those consumers expect. They do not establish PIC revision 3 reset values, error handling or a full transaction table, and the Bridge and XBridge byte-lane and cycle-splitting rules transfer to the PIC only as an approximation.

**Offset and lane placement seen by public software (software expectation).** The OpenBSD PIC attach (`xbridge.c`, pinned `openbsd` tree `7011342f6a72`, lines 1627 to 1666) gives ordinary adapters byte accessors that use address XOR 3 and halfword accessors that use address XOR 2, without an explicit byte swap of the value, while IOC3, IOC4 and RAD1 use the native XBow accessors that use the address as given. Its mapping functions keep the offset inside both short device-I/O and large PCI memory windows. A PROM 6.210 run on a model logged the SCSI adapter's 16-bit host-command write at offset `0xc2` and interface-control write at `0x0a`, which are the public register offsets `0xc0` and `0x08` with bit 1 flipped, matching the caller-side convention above. A short-window decoder that keeps the offset therefore reaches different registers. Together these support an inferred inverse placement at the processor interface; which component performs it, and its behavior for every mode, revision, width and alignment, is unknown.


## Direct64 DMA: what the IRIX 6.5.30 IP35 kernel builds, and what it programs for DMA

Question: an emulated IX-brick run showed the ISP12160 reading from PCI addresses such as `0xa380_0002_0077_0xxx` while the
driver's own value for the firmware buffer was `0xaa80_0000_00bf_0000`, and the model's outer PIC has no direct64 decode. What does the
shipped kernel put in those 64 bits, and what does it set up in the PIC for them? Static readings of the `IP35boot` objects
(sha256 in the Sources list); function addresses are object offsets. `pcibr_dmatrans_addr` and `pcibr_directmap_init` were also decompiled in
Ghidra and checked against the listing; the rest was read from the disassembly only (decompiler output is navigation, not evidence).

**The address is built, not translated (established).** `ql.o` takes the buffer's physical address (`kvtophys`), calls `pciio_dmatrans_addr`, and puts
the returned 64-bit value into four 16-bit mailbox words (bits 15:0, 31:16, 47:32, 63:48, in that order of derivation, `ql_download_fw` `0x6494` to `0x64c8`).
The value reaches the card unchanged: `pcibr_dmatrans_addr` (`pcibr.o` `0x32a0`, read in full) asks the node layer for a Crosstalk address, and the node layer
(`hub_dmatrans_addr`, `kernel.o` `0x277c`, 8 bytes) returns its third argument, the physical address, as it came. So a host kernel virtual address and a PCI
address are never related by anything but `kvtophys` plus the OR below.

| PCI address bits | Content in the shipped kernel | Source |
| --- | --- | --- |
| 63:60 | Target widget. The master widget number the attach stored (`pic_attach2` `0x8e4`, from the widget layer's master id; record +48), unless the node layer's address already has bits 63:60 set, in which case those bits and the low 48 bits are used (`0x3330` to `0x3340`). A target equal to the PIC's own widget number (record +40) is a peer-to-peer request answered with a PCI memory address instead (`0x34a0`, helper `0x29c8`). | established (code) |
| 59 | Prefetch | established |
| 58 | Precise | established |
| 57 | Virtual channel 1 (the "virtual request" bit) | established |
| 56 | Barrier | established |
| 55 | Swap | established |
| 54:48 | Zero. The attribute routine never produces them. | established |
| 47:0 | The physical address from `kvtophys`, masked to 48 bits | established |

Bit layout and meanings match the public SN2 header (`bridge.h` `PCI64_ATTR_*`, pinned `linux-2.4.37`) and XBridge 0.5 Tables 87 and 90 (64-bit direct: prefetch, swap and virtual request come from the address,
coherent and GBR from the Device register, target from bits 63:60, 54:48 unused). The XBridge page is a sibling part: for the PIC it is **inferred**, but the shipped kernel builds exactly this value for a PIC, which is **established as the software expectation**.

**How the attribute bits come from the request flags (established, `pcibr.o` `0x2228` read in full, plus the `0x3494` and `0x3330` steps of `pcibr_dmatrans_addr`).** Flag values from the
public `pciio.h` and `pcibr.h`; the binary tests the same bit positions.
- Data class (`0x20`) sets prefetch. Command class (`0x10`) sets barrier and clears prefetch. Prefetch (`0x400`) and no-prefetch (`0x800`) set and clear bit 59.
- Byte stream (`0x1000`) sets bit 55 and word values (`0x2000`) clears it, for chip types 1 and 2 only (type 2 is the PIC at record +114).
- Provider flags: barrier `0x400000` and no-barrier `0x800000` (bit 56), prefetch `0x40000` and no-prefetch `0x80000` (bit 59), precise `0x100000` and no-precise `0x200000` (bit 58), virtual channel 1 `0x2000000` and channel 0 `0x1000000` (bit 57).
- A request without channel 1 gets channel 0 added (`0x3494`).
- Record +124 (the per-bus forced flags, OR-ed in first, `0x32e4`) is zero for a PIC in PCI mode and `0x40` (64-bit addresses) in PCI-X mode (`pic_attach2` `0xcf4` to `0xcfc`; PCI-X is bit 0 of the halfword at record +116).
- In PCI-X mode the result is ANDed with bits 56 and 55, so prefetch, precise and the virtual channel vanish (`0x2360` to `0x236c`).
- The base is cached per slot (record +344, flags +352, "unset" is all ones); a request with different flags recomputes it after a Device update (below).

**The ISP12160 driver uses three flag words (established; `ql.o`).** The firmware download takes the DMA path only when the PCI device id is not `0x1020` (the older part loads word by word, `0x6360` to `0x6368`).

| Use | Flags | Where | Attribute bits | Value for physical `0xbf0000`, target `0xa` |
| --- | --- | --- | --- | --- |
| Firmware image (Load RAM, 64-bit) | `0x2001060` = data, 64-bit, byte stream, channel 1 | `ql_download_fw` `0x6488` | prefetch, virtual, swap | `0xaa80_0000_00bf_0000` |
| Request and response queues, 16 KiB | `0x2001050` = command, 64-bit, byte stream, channel 1 | `ql_reset_interface` `0x6ad0` and `0x6b7c` | barrier, virtual, swap | `0xa380_0000_00bf_0000`; the observed `0xa380_0002_0077_0xxx` is this class at another buffer |
| Scatter and gather entries | `0x2001460` or `0x1001460` = data, prefetch, 64-bit, byte stream, channel 1 or 0 | `fill_sg_elem` `0x5648` | prefetch, swap, virtual (channel 1 only) | `0xaa80...` or `0xa880...` |

So the brief's pair is two different mappings, not one transformed into the other. `0xaa80_0000_00bf_0000` is the firmware image and is what the card must be given for Load RAM; `0xa380_...` is the queue
area, whose address is passed by the queue-initialise mailbox commands (which command carries it is **inferred** from the call sites; the opcodes were not decoded). Both decode correctly under the table above with target `0xa`, so the run's
PIC was in conventional PCI mode (a PCI-X mode PIC would have cleared bits 59 and 57 and produced `0xa080...` for the firmware image and `0xa180...` for the queues) and the master widget number was `0xa` (established for the arithmetic; inferred for what the run's attach stored).
Both scatter words (`0x2001460` and `0x1001460`) carry the 64-bit flag (`0x40` is in `0x1460`); they differ only in channel 1 against channel 0 (`ori` at `0x5638`, selected by a byte at `+417` of the caller's record, `0x5624` to `0x564c`), as [the README entry](README.md#device-register-bit-19-swap_direct-which-level-swaps) says.

**Node number (established for the shift; inferred for the meaning).** `pcibr_directmap_init` (`pcibr.o` `0x1080`) builds its own probe address as `nasid << 33` (`dsll32 .., 1` at `0x10d4`), and one path of `kvtophys` keeps only the low 40 bits of its argument (`ddmap.o` `0x2408` to `0x2414`; which path a kernel buffer takes was not traced). The observed offset
`0x2_0077_0xxx` has bit 33 set, which would be a node number of 1 and a node-local offset `0x77_0xxx` under that shift (inferred: that every physical address uses the same shift is not shown). Nothing else in the 64-bit address names the node: the PIC and the crossbar pass bits 47:0 on.

**No brick, bus or board branch in the DMA address path (established as code for this object set).**
- Inputs of `pcibr_dmatrans_addr`, the attribute routine and the device-bit routine (`pcibr.o` `0x0`): chip type (record +114: 0 Bridge, 1 and 2 share the same behaviour), PCI-X mode (+116 bit 0), chip revision (+120, `(1 << rev) & 2` selects revision 1), the slot, the flags. None reads the L1 brick-type byte at +138; that is read only by `pic_attach` / `pic_attach2` for bus naming and slot limits (see the byte-lane section above). The bus index (+72) matters only to read-response-buffer allocation.
- Revision 1 parts: a direct64 channel-1 request also sets Device bit 25 (`pcibr.o` `0x428` to `0x464`). Bit 25 is set for every other revision at slot init already (see the byte-lane section).
- Direct64 against translation: `pciio_dmatrans_addr` never uses the translation entries. With the 64-bit flag it tries direct64 first (`pcibr_dmatrans_addr` `0x3358`); if the Device update fails it returns 0 in PCI-X mode and otherwise drops the flag and tries the 32-bit direct window (addresses below 2 GiB, `0x80000000 | (address - window base)`), which needs the same device-bit routine with mask `0x8f8000`. `pcibr_dmamap_alloc` (`0x23d4`) uses translation entries (`pcibr_ate_alloc`) for mappings that need them. `ql.o` uses only `pciio_dmatrans_addr` (four call sites).
- Whether the Origin 350 and Tezro runtime uses these same objects, and whether anything differs on an outer PIC in hardware, is **unknown**: no IP53 kernel object set is held, and the code above cannot tell the PIC what kind of brick it sits in. The only per-brick data the kernel feeds into DMA is the master widget number in bits 63:60 and the node number in the physical address.

**What the kernel programs in the PIC for DMA (established as code unless marked).**
- Device(n) (`+0x200 + 8n`): per slot, bit 27 cleared, bit 16 (coherent) set, bit 25 set except on revision 1 (`pcibr_slot_device_init` `0xdc18`, byte-lane section). A direct64 request can change only bits 23, 16 and 15 (mask `0x818000`, the XBridge/PIC value; bit 19 is excluded by the normalisation at `pcibr.o` `0x34` to `0x6c` and the AND at `0x244`). In practice that is bit 15, barrier (command class and the barrier flag set it, data class and the no-barrier flag clear it, `0x8c` to `0xc4`), and bit 23, write-gather (set only by the write-gather flags, otherwise cleared); bit 16 is carried over unchanged. Byte stream and word values change bit 19 only in a 32-bit direct request (mask `0x8f8000`), and prefetch bit 18 is edited in the desired value but is outside the direct64 mask. The ISP12160 asks for no write-gather, so on its slot the only live change is bit 15 flipping between the queue (command) and firmware or data (data) requests.
- Control (`+0x20`): `pic_attach2` clears bits 62:61 (no-snoop, relaxed ordering), so both are off for DMA, and sets 31:30 and 21 and, unless revision 1, 29 (the three parity enables and the page size); it does not touch bit 22 (the memory-window swap) or bit 9 (`pic.o` `0xb70` to `0xbc0`, page above). Bit 22 follows PIO mappings only.
- Direct map (`+0x80`, used only by the 32-bit direct window): `pcibr_directmap_init` writes widget bits 23:20 = the master widget number, offset bits 16:0 = `(nasid << 33) >> 31 = nasid << 2` and bit 17 clear, with the node taken from the device-administration string `PCIBUS_DMATRANS_NODE` or compact node 0 (the existing entry in this README lists the fields). 64-bit requests take the target from the address and never read this register.
- Read response buffers (`+0x280`, `+0x288`): in PCI mode `pcibr_dmatrans_addr` makes sure the slot has at least one buffer on the request's virtual channel, and two when prefetch is set (`pcibr_rrb_alloc_more`, `0x3584` to `0x35c4`, `0x3604` to `0x3630`); in PCI-X mode, or for a slot whose buffers the kernel marked fixed (record +1316), it does not (established as code; the field layout is in the page above). A PIC without buffers on channel 1 cannot complete a direct64 read that sets bit 57: **inferred** from the allocation, not shown by any capture.

**What the PROM does (established for the census sites, inferred for the rest).**
- CPU PROM 6.210 (`ip35prom.img`, segment at image offset `0x1000`, load address `0xc00000001fc00000`): the census sites for the seeded probe and diagnostic routines (the 35 `ip35-prom` rows of `devices/pic/census/census-sites.tsv`) contain no store to Control, Device, the direct map or the response-buffer registers; the diagnostic only reads Control's low word (`+0x24`) and the Device low words. Caveat: only the seeded routines are covered.
- The same diagnostic (`0x1fc4ca98`) compares the widget part number it reads (the value `0x1fc42184` returns, not an argument) with `0xd002`, `0xd102` and `0xd112` (`0x1fc4d04c` to `0x1fc4d064`; the first argument is the diagnostic mode word, see the `sys_end` section below) and for those values compares Control's low word with its top 24 bits equal to `0x0f0032` or `0x0f0042` (`0x1fc4d198` to `0x1fc4d1b8`, message "Bridge control reg exp %8x or %8x" at `0x1fc88a58`). Read as a reset-value expectation (**inferred**; the routine writes nothing before the read): reset pin bits 27:24 all set, bits 31:28 and 22, 21, 16 clear, bit 9 (`sys_end`) set, credit field 15:12 equal to 3 or 4. Together with the Device words already listed in this README it gives the model a fixed starting state: Device(0) to Device(3) low words `0x18001000`, `0x18001002`, `0x18001004`, `0x18001005`, that is bits 28, 27 and 12 set and the 12-bit offset field 0, 2, 4, 5.
- BaseIO monitor (gzip ELF at image offset `0x8cbb0`, sha256 of the ELF `f903b3ce33b86c286f168ba43395f36a0073c24b1d4e703adce240f683b8c2d7`, loaded at `0xc000000013000000`, no symbols): two of its attach routines print " Direct Map Register set to 0x%x" and write the direct map's low word (`+0x84`) as `(nasid << 2) | (old & 0xf00000)` at `0xc000000013097a04` and `0xc000000013097ddc` (the node number is bits 23:8 of the widget record's word at +16, sign-extended). So the monitor leaves the widget field alone and clears bit 17. Its Control and Device writes were **not read**; the same routine also stores `0x03aa03f3` as a 32-bit word to widget offset `+0x88` (`0xc0000000130980a8`), a word the public header lists as padding next to the direct map (if the base in that routine is the widget base, which was not traced): **unknown**.

**What a PIC model needs for these addresses (inferred from the above; not a measurement).** A memory request that arrives as a 64-bit addressed cycle with bits 63:60 nonzero must be forwarded to widget `bits 63:60` with address `bits 47:0`, taking prefetch, virtual channel, barrier and swap from bits 59, 57, 56, 55 and coherent and GBR from Device(n) bits 16 and 14; bits 58 and 54:48 are not used by this kernel. In PCI mode it needs read-response buffers on channel 1 for the slot. The Device and Control state above (bit 16 set after attach, bits 62:61 clear, bit 9 set at reset) is what the kernel assumes before any DMA.
Unknown, no route short of a PIC specification or a capture: what the PIC does with bit 58, bits 54:48 and prefetch plus precise together; which byte positions swap does inside a data phase (see the swap entries above).


**An address with target zero from the IRIX Tigon driver (observed on a model, explained by static reading; the hardware answer is unknown).**
On a Tezro model with a Tigon on head 1 under IRIX 6.5.30, the card's first read of its general information block carried target nibble 0 (`0x01800000_a1000400`), and the model refused it, so the card firmware never reported ready. The same driver behind an Origin 300 XBridge produced `0xa1000000_00c00400`. Exchanging the two 32-bit halves of the Tezro block address gives `0xa1000000_01800000`: target `0xa`, barrier set, physical `0x01800000`, the same form. A BCM5701 showed the mirror case, passing behind the PIC model and failing behind the XBridge model with its halves exchanged. These are model observations, not hardware measurements.
- The shipped IP35 bridge provider forms every direct64 address as attribute bits ORed with the 48-bit address and the destination widget in bits 63:60. Driver flags change only the attribute bits; the Tigon driver asks for a 64-bit command-channel translation, which yields barrier. The widget is the head's master widget, the same value written to the head's direct map target, and the node layer returns the physical address unchanged, so the kernel has no other source of a target (established, static reading). In the Tigon run IRIX wrote direct map `0x00a00000`, target `0xa`.
- No path produces target 0. When a direct64 request is refused on a conventional-PCI head the provider falls back to the 32-bit direct window (addresses from `0x80000000`); on a PCI-X head the translation fails (established, static reading).
- Most likely explanation (inferred): the two 32-bit halves of the address are exchanged on the way into the card. IRIX hands the card the block address with one doubleword store to the Tigon register pair at `0x608` and `0x60c`, and the Tigon takes `0x608` as bits 63:32. So the PIC and XBridge models deliver a doubleword processor store to a device register pair in opposite half orders; a traced run showed the PIC model delivering the low half at `0x608`. The reading in "Eight-byte processor stores to a 32-bit device" above (inferred: more significant half at the lower address) makes the PIC model of that run the likely wrong side. The QEMU manual page for the PIC now specifies candidate (a) for the runtime profiles (two 32-bit cycles, more significant half at the lower address), so the traced run described here has not been repeated against it. Which order hardware gives is not established.
- Whether a real PIC refuses a direct64 address with target 0: **unknown**. Public Linux composes PIC direct64 addresses from the master widget (MIPS port) or the translated crosstalk port (IA64 SN2) and never emits target 0; widget 0 on an IP35 node is the crossbar itself, not memory. Would be settled by a PIC specification or a capture of a deliberately target-zero request.

**BCM5701 behind a PIC with swap clear (inferred composition).** The 64-bit-direct address with bit 55 clear is the word-value form, which this page reads as reversing each 32-bit word (candidate a above). A BCM5701 whose swap bits are clear places a big-endian doubleword unchanged on a 64-bit data phase, so on a 64-bit phase the two reversals would exchange the high and low halves of a big-endian descriptor. The shipped IRIX `tg` driver writes natural big-endian descriptors and clears the chip's swap bits (software expectation, `if_tg.o`). A model that applies word reversal and then the card's documented placement fails to transmit; setting only the card's word-swap bits makes the frame go out. This is a guest expectation, not the PIC revision 3 lane mapping. Whether the IO9 drives `REQ64#` to the BCM5701, whether the PIC head runs it at 64 bits, and the PIC's physical lane mapping for direct64: **unknown**; would be settled by a source-identified IO9 schematic or a bus capture on a PIC and BCM5701. The BCM5701 status block (80 bytes, or a partial block, in 32-bit words that each hold two 16-bit indices, written to host memory before the interrupt) is established from PG105 pp. 103 to 105; whether the chip emits it as 32-bit or 64-bit data phases is not stated there.

**Ragged ends and write granularity (unknown for the PIC).** Which bytes a PCI burst reaches memory in, whether one data phase is more than one crosstalk write (so a processor could see a half-written aligned halfword or word), and how partial ends are written have no public source; a model that moves DMA bytes one at a time has seen a torn 16-bit status index. Would be settled by a PIC specification or a capture of one status-block burst with the byte enables and packet sizes the PIC emitted. A claim that the unit is the data phase (4 bytes on a 32-bit phase, 8 on a 64-bit phase) had no usable basis and is not recorded as a reading.


## Identity word packing and the PROM's revision reading

The common widget identity word holds the revision in bits 31:28, the part in bits 27:12 and the manufacturer in bits 11:1 (mask `0x00000ffe`, shift 1). Public definitions give manufacturer code `0x24` with parts `0xd102` and `0xd112`, so the field holds `0x48`; putting `0x24` in the low bits would decode as manufacturer `0x12` (software expectation). A model word of `0x3d102048` (revision 3, part `0xd102`, manufacturer field `0x48`, bit 0 clear) made the shipped PROM 6.210 identity helper return -1, because the helper requires bit 0 set. Real IP35 machines pass that check on both heads, so bit 0 is set on a real PIC: inferred, one real Tezro. Whether revision 3 PIC reports bit 0 at reset, and the full reset word, are unknown; a raw identity read at power-on or the PIC programmer's reference would settle them. The crossbar face at widget 0 is a separate word: the PROM routine at `0x1fc49f70` (called once from the brick-record builder at `0x1fc4aa2c`) reads the word at `+4` of widget 0 and stores bits 31:28 as the crossbar component's revision (established, read in full); the inventory text "ASIC XBOW Rev n" prints that byte (inferred; the monitor that prints it was not read). Three public `hinv -v` captures of four-processor Tezros print revision 3 (established); the crossbar identity word for such a machine is therefore `0x3d100001` (revision 3, part `0xd100`, manufacturer 0, bit 0 set; part inferred, see the crossbar page).

**Interrupt pin letters in public Linux (software expectation).** The out-of-tree MIPS Origin 350 port ignores the pin letter and routes every pin of root device `d` to input `d - 1`; that agrees with the IRIX, OpenBSD and SN2 rule for INTA and INTC and disagrees for INTB and INTD (which those three send to `(d - 1) XOR 4`). The same port writes an interrupt destination address whose bit 48 region carries the target Hub level, maps internal slot `n` to root configuration device `n + 1`, and reads the widget flush register at `0x50` after setting an interrupt up, as OpenBSD also does after writes.

**Link-error status and host-error number (software expectation plus inference).** The PROM writes a host-error number to `+0x12c` (low word of the `+0x128` slot) and the bit-24 interrupt's set packet is expected to carry it (inferred). Bedrock's pending-modify register takes a value with bit 8 for set and the level in the low bits; its bit 6 selects the pending bank and bit 7 is reserved, so a level above 127 would alias another level if truncated to a byte. What a PIC does with a host-error number above 127 is unknown.

## Four-byte accesses to the PIC window: the IP35 PROM 6.210 and the IRIX 6.5.30 kernel

Question: the PROM reaches PIC registers with 32-bit loads and stores. Which accesses, at which offsets, for what, which
half of a 64-bit register does it mean at `+0` and `+4`, does the 6.5.30 kernel do the same, and what sets the Device base
fields? Static readings of the shipped images, nothing run on hardware. Addresses are image addresses; the CPU PROM is the
`ip35prom.img` segment at image offset `0x1000` (sha256 of the unpacked segment `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`,
load address `0xc00000001fc00000`), the BaseIO monitor is the gzip ELF at image offset `0x8cbb0` (ELF sha256
`f903b3ce33b86c286f168ba43395f36a0073c24b1d4e703adce240f683b8c2d7`, load address `0xc000000013000000`). Neither image has symbols, so
routines are named by address and by the message strings they print. Register names are the public SGI names in the table in
[README.md](README.md#register-inventory); "+n" means the byte offset from the head's window base. Disassembly is objdump's (Ghidra loaded the images but exported no functions, so there is no second tool); the control flow of the routines listed in the table was read in full unless
marked "scanned".

Ratings follow [AGENTS.md](../../AGENTS.md): established, observed, software expectation, inferred, approximation, unknown.

**The convention: `+0` holds bits 63:32, `+4` holds bits 31:0 (inferred).** Every four-byte access to the PIC register file in
the routines below sits at an offset of the form 8n + 4. The four-byte accesses at 8n that appear are to PCI configuration
windows (`+0x20000` and up) and to other widgets, not to the head's register file. No routine writes the upper word of a PIC register
with a four-byte store. Four independent places agree on the lower word being at `+4`:

1. The identification word. The PROM reads `lw +4` and decodes part number (bits 27:12), manufacturer (11:1) and a required
   bit 0 (`0x1fc42184`). The kernel's PIC branch of its identification reader loads the 64-bit register at `+0` and uses the same decode
   (`pcibr.o` `0xf050`; the four-byte read at `0xefb0` is the dispatch step that precedes it). So the ID is in bits 31:0 of
   the register at `+0`.
2. One routine reads the same register both ways. The register snapshot at `0x1fc17d1c` reads `lw +0x104`, zero-extends it into a
   64-bit slot, and on the PIC branch overwrites that slot with `ld +0x100` (`0x1fc17e30`, `0x1fc17e3c`, `0x1fc17f38`). The slot is
   what the other chips' path would have filled, so the two reads are meant to carry the same quantity (inferred: the code does not compare them).
3. One routine does the same job in both widths. The head reset at `0x1fc41f38` clears the interrupt enable and sets the reset
   register with `sd 0` to `+0x108` and `sd -1` to `+0x110` when the part is a PIC, and with `sw 0` to `+0x10c` and `sw 0xffff` to `+0x114` for the other
   Bridge-family parts (`0x1fc41f7c` to `0x1fc41fb4`).
4. Field positions. The Device offset field the PROM writes with `sw` to `+0x204 + 8n` is bits 11:0, the position the kernel's
   64-bit view uses; the reset words the PROM checks (`0x18001000`, `0x18001002`, `0x18001004`, `0x18001005`) carry bits 28, 27 and 12, again in the positions the kernel uses for the
   64-bit Device register.

What is not known: whether the hardware accepts a four-byte access at `+0` of a register (the PROM never makes one), and what it does with the upper word of a four-byte store at `+4`
(it presumably leaves it alone; nothing here shows it). The PIC has no published specification in this repository for access width.

**Helpers.** The CPU PROM has no helper that takes a window base and a register offset. Every register access is an inline `lw` or `sw`
with a literal offset (established for the routines in the table). Generic pointer helpers exist (`0x1fc18c84` read32, a store-by-width switch at `0x1fc3a25c`
to `0x1fc3a2a8`), and callers pass whole addresses; their callers were not enumerated. The BaseIO monitor has the same inline style plus handle-based
device-window accessors (`0x13020e68` write32, `0x13020e98` read32, base at handle `+40`) used for PCI function windows, and a set of Device-register
helpers listed below. No PIC accessor of the kernel's `pcireg_*` kind exists in either image.

### What the CPU PROM does, routine by routine

| Routine (image address) | Accesses | What it does | Grade |
| --- | --- | --- | --- |
| ID helper `0x1fc42184` (message "Bad bridge id register value (LSB != 1)") | `lw +4` | Requires bit 0 set, returns bits 27:12 (part). Returns -1 for any part other than `0xc002`, `0xd002`, `0xd102`, `0xd112`. | established |
| Head reset `0x1fc41f38` | `lw +4`; PIC: `sd 0 -> +0x108`, `sd -1 -> +0x110`; always `sw 0 -> +0x12c` (also in the delay slot of the PIC branch) | Clears interrupt enable, resets all interrupt status, clears the host-error number. Non-PIC parts: `sw 0 -> +0x10c`, `sw 0xffff -> +0x114`. | established |
| Head init `0x1fc4c830` (window base in `a0`) | `lw +0x24`, `sw +0x24`, `lw +0xc`, `sw +0x44 = 0`, `sw +0x84`, `sw +0x284`, `sw +0x28c`, `lw/sw +0xc4`, `lw/sw +0x4c` | Control: replaces bits 3:0 with the window's widget number (base bits 27:24), clears bits 27:24, waits 2000 units, sets them again (a reset pulse; skipped for two parts the routine at `0x1fc4ecf8` returns, 35 and 61). Then calls the head reset. Direct map `+0x84` = (master widget number from the Bedrock register read by `0x1fc53208`) << 20. Response buffer maps `+0x284`, `+0x28c` = `0x88889999` for a PIC (`0xba98` for other parts). Bus timeout `+0xc4` \|= `0x3ff`. Link `+0x4c` = (old & ~`0x3ff`) \| `0x3e0`. Status `+0xc` is read into a local and not used. | established; purpose inferred |
| Control set `0x1fc4d20c` (called with `0x0f003200` from `0x1fc4bdb4`, `0x04003200` from `0x1fc4dc18`, `0x7f0033ff` from `0x1fc4c80c`) | `lw +4`, `sw +0x24`, `lw +0x24` | Writes Control = (argument & ~0xf) \| widget number. For part `0xd100` it also writes the control word at base + `0x800000` + `0x24`. | established |
| Control-bit set `0x1fc4bb40` | `lw +4`, `lw +0x24`, `sw +0x24`; head-1 alias at base + `0x800000` for part `0xd102` | Read-modify-write of Control fields chosen by a table (`0x1fc4ba5c`), then a delay of 1000 units. | established; purpose inferred |
| Attach `0x1fc4c5e4` | `lw +0x54`, `sw +0x3c = 0`, `sw +0x34`, `sw +0x2c = 0x4000`, `sw +0x44 = 0`, `sw +0x24 = 0xbc`, `sw +0x4c = 0x03ff0fe0` | Per crossbar port that has a Bridge-class widget; calls the sanity checks, writes the values listed, then enumerates PCI devices. | established; purpose inferred |
| Bridge diagnostic `0x1fc4ca98` (prints "Running %s diag", `bridge_sanity`; `a1` = window base, `a0` = mode word) | see below | Register self-test. | established |
| Config-space slot probe `0x1fc47d44` | `lw +0x104`, `lw +0x174` (XBridge), `lw/sw +0` and `+4` of the slot's configuration window; calls `0x1fc2c340` | Tests status bit 11 (PIC) or error-view bit 11 (XBridge) after a configuration read. | established (the empty-slot reading is above) |
| Fault-guarded reset write `0x1fc2c340` | `sw 0x41 -> +0x114` | Writes `0x41` to the reset register low word before and after the probe. Bit 6 clears the multiple-error indication, bit 0 is the Bridge group strobe. | established; effect of bit 0 on a PIC unknown |
| Register snapshot `0x1fc17d1c` | `lw +4,+0x14,+0x1c,+0x44,+0x5c,+0x64,+0x6c,+0x94,+0xa4,+0xd4,+0xdc,+0x104`; PIC only: `ld +0x78,+0xb0,+0x100,+0x600` to `+0x630` | Error dump into a record: widget error address halves, command word error, aux error, response error halves, map fault, arbitration, PCI error address halves, status. | established |
| Device-window allocators `0x1fc45f7c`, `0x1fc45d10`, `0x1fc4662c` | `lw/sw +0x204 + 8n`, config-window `lw/sw` | Set a function's Device offset and BAR; see the Device section. | established |

The bridge diagnostic `0x1fc4ca98`, in order (all four-byte, all established as instructions; the values to compare against are what the PROM expects, not measurements):

1. Identification through `0x1fc42184`. For a good PIC id the diagnostic takes its PIC branch; a bad id (bit 0 clear) makes the helper return -1, and the diagnostic then runs its Bridge-family branch. Hence the eight-device Device loop and the Control comparison `0x7f0033fc` or `0x7f0043fc` that the emulated IX-brick console printed.
2. Only when mode bit `0x40` is clear (the branch at `0x1fc4cbe0` to `0x1fc4d010` takes this block, which then returns to step 3 at `0x1fc4cbe8`): read `+0x2c` and require `(value & 0xfffff) == 0xfffff` ("Timeout val reg exp:fffff", `0x1fc4d010`); read `+0x24` and require, for parts `0xd002`, `0xd102` and `0xd112`, `(value & 0xffffff00)` = `0x0f003200` or `0x0f004200` (`0x1fc4d198`), for the other parts exactly `0x7f0033f0` or `0x7f0043f0` plus the widget number; read Device low words `+0x204`, `+0x20c`, `+0x214`, `+0x21c`, and for non-PIC parts `+0x224` to `+0x23c`, and compare with `0x18001000`, `0x18001002`, `0x18001004`, `0x18001005` (then `0x18001006` to `0x18001009`; `0x1fc4d0e4` to `0x1fc4d190`).
3. Always: read `+0x104` (warn if nonzero), write `0xa5a5a5a5` to `+0x3c` and `0x5a5a5a5a` to `+0x34`, read each back (`+0x3c` whole, `+0x34 & 0xfffff` = `0xa5a5a`, `0x1fc4cc2c` to `0x1fc4cc70`); write `+0x34` = (node-derived 16-bit value) \| (Bedrock widget id read by the routine << 16) and `+0x3c` = the Bedrock interrupt-pending address (the stores at `0x1fc4cd4c` and `0x1fc4cd58`; the emulated run wrote `0xa8000` and `0x01800090`); write `+0x10c` = `0x01000000`.
4. Test numbers n = 0 and 7 to 19: write n to `+0x12c` and read it back; if equal write `0xdeadbeef` to `+0x7c`; poll `+0x104` up to 1000 times, 100 units apart, until it equals `0x01000000`; poll the Bedrock pending register for bit n; write `8` to `+0x114`; write n to the Bedrock clear register. The loop stops after the first test number that leaves the error count nonzero (`0x1fc4cee4` to `0x1fc4ceec`, established). The count includes the register-block mismatches and starts at 1 when the identification helper returned -1 (`0x1fc4cbc8`), so in those cases only test 0 runs. It keeps going despite errors when bit `0x20` of the mode word is set (`0x1fc4cd00`, `0x1fc4cecc`) or the mode word's low nibble is 3 (`0x1fc4cedc`). That fits the emulated run's single burst of about 1000 polls per widget.
5. Exit: write 0 to `+0x10c`, `+0x34`, `+0x3c`.

Messages map to checks one to one: "Interrupt status reg bit not set: exp 0x01000000" is step 4's poll; "Interrupt 0 did not reach PI_INT_PEND0" is the Bedrock poll; "Bridge(wr): Exp: ffffffffa5a5a5a5" and "Exp: a5a5a" are step 3's two read-backs.

Emulator run, a lead and not evidence of hardware: every refused four-byte access in the IX-brick PROM phase is one of the sites above. The mapping of the counts: the reads of `+0x104` are the diagnostic's polls (about 1000 per widget) plus the probe; the `0x114` writes of `0x41` are `0x1fc2c340` from the slot probe; `+0x24`, `+0x44`, `+0x4c`, `+0x84`, `+0xc4`, `+0x284`, `+0x28c` writes and `+0xc` reads are head init; `+0x34`, `+0x3c`, `+0x10c`, `+0x12c`, `+0x7c` and the reads of `+0x2c`, `+0x204` to `+0x23c` are the diagnostic; `+0x204`, `+0x214`, `+0x21c` writes are the Device allocators. Values the run records after a refused read are artefacts (the model returns zero, so a read-modify-write stores only the new bits).

**The emulated head's identification word lacks bit 0.** The PROM's identification helper requires bit 0 of the `+4` word to be 1. The one model trace that records the value (widget 12, head 0) returns `0x3d102048`, and every emulated IX-brick and PX-brick console prints "Bad bridge id register value (LSB != 1)" for widgets 12, 13 and 15, after which the diagnostic runs its Bridge-family branch (eight Devices, Control `0x7f0033fc`). A real PIC must return bit 0 set: the verbose heavy-diagnostic Tezro capture shows no such message (inferred, the bit itself was not read). `0x3d102049` is the lead.

### BaseIO monitor (image `0x8cbb0`)

- It has no register self-test: no `0xa5a5a5a5` and `0xdeadbeef` sequence against a window, and the Bridge diagnostic strings are not in it ("sanity" appears only for the Odyssey tests). Its PIC accesses come from copies of the CPU PROM's routines and its own attach code.
- Identical copies (instructions equal apart from string addresses): the register snapshot at `0xc0000000130b82e4` (= `0x1fc17d1c`) and the Device-window allocator at `0xc0000000130bb204` (= `0x1fc45f7c`); identification helper at `0xc00000001306b930`.
- Direct map: the two attach routines that print " Direct Map Register set to 0x%x" write the low word `+0x84` with a read-modify-write (`lw`/`sw` at `0xc000000013097a04` and `0xc000000013097ddc`), selecting the head's window by a conditional move; no branch on the chip type was found, so a PIC head gets a four-byte `+0x84` write (inferred; the chip type test could sit before the routine).
- Device helpers, all four-byte read-modify-write of `+0x204 + 8n` with the slot at handle `+0x22` and the window base at handle `+8`: `0xc0000000130237a4` sets bit 13 and clears bit 12, then clears the offset field; `0xc000000013023814` sets bits 13 and 12, then clears the offset field; `0xc0000000130238b0`, `0xc0000000130231f4` do the same for other flag combinations; `0xc000000013024028`, `0xc000000013024158`, `0xc000000013027478` restore a saved word. Each records the old word and builds the window address as base + `0x200000` + (2n for n < 2, n + 2 otherwise) << 20. So the monitor leaves the offset field at zero and addresses the function through the short window (inferred).
- Not read: the widths of the other roughly seventy functions with offsets in the range `0x100` to `0x2ff` (many are Crosstalk link registers at the same offsets); the table above lists only the PIC-specific sites.

### What sets the Device base, and why it reads as 0 after the refusals

The CPU PROM sets a function's Device offset in the allocator `0x1fc45f7c` (and its two siblings) as follows, all established as instructions:

1. Read the function's BAR0 through the head's configuration window (base + `0x20000` + slot << 12) and compare it with the current Device offset << 20 (`0x1fc46090` to `0x1fc460a0`). If equal and the command word has memory and bus-master enabled, nothing is written.
2. Otherwise `sw` the Device low word with the offset field cleared (`0x1fc460d8`, `sw +0x204 + 8n`), then compute the new field and `sw` again (`0x1fc46144`). For a PIC: field = window index \| (widget number << 4), where widget number is window-base bits 31:24 and window index is `2n` for head 0 and `2n + 8` for head 1 with n < 3, `6` and `0xe` for n = 3 (`0x1fc4621c` to `0x1fc46260`; the head is bit 23 of the base).
3. Write the configuration command (`0xffff0006`), latency (`0xff00`) and BAR0 = the Device low word << 20 (`0x1fc4614c` to `0x1fc46160`).

So the Device base is written only by four-byte `sw` to `+0x204 + 8n`, twice per function, and the BAR comes from reading it back. The emulated run refused those writes (`+0x204` x6, `+0x214` x1, `+0x21c` x1, the reads return 0), so the read-back is 0, BAR0 = 0 and the short-window accesses that follow use a Device base of 0: this is a consequence of the refusals, not a separate defect (inferred from the code and the counts; the run was not stepped). The kernel writes Device(n) with `sd` at `+0x200 + 8n` and only bits 27, 25, 16, 13 and 12 (see above), never the offset field.

### The IRIX 6.5.30 kernel: four-byte accesses (established as code)

Scope: the census (`pcibr.o`, `pic.o`) plus a symbol scan of all 273 files (179 objects, 94 archives) of the held `IP35boot` directory for references to `pcireg_*`, `pcibr_bridge_ptr` and `pic_attach` (rerun and confirmed; an earlier count of 522 files could not be reproduced): only `pcibr.o`, `pic.o`, `xbridge.o` (sha256 `c782e88889d3306a9e874ecdc25f688b9ad9528a67350374e4ddb6ca048f38c9`; it calls the accessors and itself reads `lw +4` at `0xa4`, `0xc8` and `0x2a0`) and `kernel.o` (one call, `pcireg_mode_get`) reference them. Other drivers reach the PIC only through those accessors or through their own PCI function windows.

- Yes, one four-byte PIC access: the identification word at `+4`. It is the first instruction of every `pcireg_*` accessor and of `pcibr_bridge_ptr_get` (108 sites in `pcibr.o` that the census cannot attribute to a variant, plus two on the PIC branch, `0x4628` and `0x4658`), used to choose the chip branch before any other access. `pic.o` has no four-byte window access of its own; the four-byte accesses it makes are to its soft-state record.
- Everything else four-byte in `pcibr.o` is on the Bridge or XBridge branch. For 80 of the 83 accessors that have a four-byte site at 8n + 4 beyond the ID word the same accessor has a PIC branch with an eight-byte access at 8n (listed by the census; the 80 and 83 were not recounted here). The remaining three: `pcireg_stat_get` loads `ld +8` on the PIC branch (`0xf194`, `0xf1b0`; the census missed the offset), and `pcireg_ssram_size_set` (`lw/sw +0x24` at `0xfabc` to `0xfae0`) and `pcireg_ssram_parity_get` (`lw +0x94` at `0x12308`) reach their four-byte code only for part `0xc002` with manufacturer 54; a PIC takes the branch that calls `panic` (`0xfb58`).
- So the kernel treats `+4` of a PIC window as the identification word and nothing else, and uses `ld`/`sd` at 8n for every register: the PROM's low-word convention is the PROM's own (the Bridge-family code path), not the kernel's.

### Unknown

- Whether a real PIC accepts four-byte accesses at `+4` of every register the PROM uses, ignores the upper word on a store, and returns a zero-extended or sign-extended value to a `lw` (the PROM zero-extends explicitly at `0x1fc17e34` and `0x1fc4cdb0`, which suggests it does not rely on either). Test: a four-byte store of an asymmetric word to `+0x34` followed by four-byte and eight-byte reads of `+0x30` and `+0x38`, on a spare head, after approval.
- The values the PROM's own diagnostics expect of Control (`0x0f003200` or `0x0f004200` in the top 24 bits) and Device low words are PROM expectations. Whether they are reset values is worked through in [Reset values bridge_sanity expects](#reset-values-bridge_sanity-expects): Control is also what the PROM stores before the check, the others match the XBridge reset words (inferred); the page's rule that a read after initialisation is not a reset value applies to any comparison of them with a capture.
- Whether the BaseIO monitor ever runs against a PIC at this stage: the emulated PROM-phase accesses are all explained by the CPU PROM routines, so the monitor's sites above are unconfirmed. A PROM console capture from a Tezro or Origin 350 that shows the monitor's " Direct Map Register set to 0x%x" message would settle it.




## Reset values bridge_sanity expects

Question: the IP35 PROM 6.210 register self-test `bridge_sanity` (`0x1fc4ca98`, described above) compares the timeout register,
Control and Device 0 to 3 of a PIC against fixed values. Are those the chip's power-on values? Static readings of the PROM image
(same sha256 as above) and the 6.5.30 IP35 objects (`pic.o`, `pcibr.o`, `xbridge.o`, sha256 in Sources), plus the published
Bridge and XBridge specifications. Nothing was run. "+n" is the offset from the head's window base; the PROM reads the low word of
each 64-bit register at `+8k+4`.

### What `bridge_sanity` compares (established, instructions read in full)

The register block runs only when bit `0x40` of the mode word in `a0` is clear (`0x1fc4cbd4` to `0x1fc4cbe0` branch to
`0x1fc4d010` when it is clear). A mode word whose low nibble is 2 returns before any register access (`0x1fc4cb6c`, `0x1fc4cb70`).
The two paths rejoin at `0x1fc4cbe8` (`0x1fc4d168`), so the later sequence runs either way. Of the callers, the boot-time widget walk
(`0x1fc69ff8`, mode built from 0x10 and two single-bit inputs), the call at `0x1fc4f2f0` (mode 0) and the call at `0x1fc6832c`
(mode 2, returns at once) never set 0x40; the diagnostic-command path's mode is Unknown (README, "What the PROM expects in the Device registers").
The ID helper's result `s0` selects the branches: part `0xd002` (XBridge), `0xd102` (PIC) and `0xd112` (the second PIC head) share the masked
Control compare and the short PIC-style Device list is taken only for `0xd102` and `0xd112`; `0xc002` (Bridge) and the helper's -1
take the exact compare and the long list. A mismatch never aborts the register block: each one adds 1 to the error count in
`s7` and prints; at the end a nonzero count prints "%d errors occured" and the routine returns 51 (`0x1fc4cf18` to `0x1fc4cf78`).

| Register | Load | Compare | Pass branch | Mismatch |
| --- | --- | --- | --- | --- |
| Request timeout, `+0x2c` (low word of `+0x28`) | `lw` `0x1fc4d010` | `(v & 0xfffff) == 0xfffff` (`and` `0x1fc4d014`, `beq` `0x1fc4d018` to `0x1fc4d050`); applies to every part | `0x1fc4d050` | count, print "Timeout val reg exp:fffff recv: %x" (string `0x1fc889f8`; `recv` is the whole word) |
| Control, `+0x24`, parts `0xd002`, `0xd102`, `0xd112` | `lw` `0x1fc4d058` (branch delay slot) | `v & 0xffffff00` equals `0x0f003200` (`beq` `0x1fc4d1a8` to `0x1fc4d0d8`) or `0x0f004200` (`bne` `0x1fc4d1b0` falls to `0x1fc4d1b8`, then `0x1fc4d0dc`) | `0x1fc4d0d8` or `0x1fc4d0dc` | `0x1fc4d090` onward: count, print "Bridge control reg exp:%6xxx or %6xxx recv: %x" with both expected values shifted right 8 |
| Control, `+0x24`, parts `0xc002` and -1 | same load | the whole word equals `0x7f0033f0` or `0x7f0043f0` plus the window base's bits 31:24 (`0x1fc4d074` to `0x1fc4d088`) | `0x1fc4d0d8` | count, print the 8-digit message |
| Device 0, `+0x204` | `lw` `0x1fc4d0e4` | whole word equals `0x18001000` (`beq` `0x1fc4d0fc`) | `0x1fc4d114` | count, print "Bad reset val in dev reg exp: %x recv: %x" |
| Device 1, `+0x20c` | `lw` `0x1fc4d118` | equals `0x18001002` (`beq` `0x1fc4d120`) | `0x1fc4d138` | same |
| Device 2, 3, `+0x214`, `+0x21c`, parts `0xd102`, `0xd112` | `lw` `0x1fc4d170` | equals `0x18001004`, then `0x18001005`; the loop count comes from `li v0,4` at `0x1fc4d1c4` and stops at base + `0x10` | `0x1fc4d164` loop | same |
| Devices 2 to 7 for the other parts | same loop, `li v0,8` at `0x1fc4d144` | `0x18001004` to `0x18001009` at `+0x214` to `+0x23c` | | same |

The Device constants set bits 28, 27 and 12 plus a 12-bit field of 0, 2, 4 and 5; no mask is applied. Bit 19 is clear in all four.
The two Control constants differ in bits 15:12 (3 against 4).

### What the PROM writes before `bridge_sanity` (established for the code order; inferred for the Xbow ports)

Call chain on the main widget walk (all established, `jal` sites): the walk at `0x1fc69ff8` calls the per-widget routine `0x1fc66b08`;
for an Xbow (part 0, `0xd000`, `0xd100`) that routine calls the Xbow attach `0x1fc4c5e4` (`0x1fc66c4c`). Afterwards `0x1fc6a02c`
calls the discovery routine `0x1fc66978`, which reaches `0x1fc43598` (`0x1fc66a10`), the port walker `0x1fc43044` (`0x1fc436e4`),
the per-port routine `0x1fc43194` (`0x1fc43168`) and `bridge_sanity` (`0x1fc431f8`). The same per-port routine runs the head init
`0x1fc4c830` afterwards (`0x1fc434d4`, and `0x1fc43514` for head 1). The per-port call is skipped when bit 17 of a global flag word
is set (`0x1fc431d0` to `0x1fc431ec`; the word was not identified; stores to its address would name the setter). A Bridge or XBridge that sits directly on a hub widget
goes through `0x1fc66c9c` instead, which also calls `bridge_sanity` before the head init.

- **Control: written first (established that the store is issued before; inferred that it reaches the IX-brick PICs).**
  Inside the Xbow attach, every port whose link test `0x1fc4bdd4` returns 0 (`beqz` `0x1fc4c6f4`) gets `0x1fc4bdb4` at `0x1fc4c774`,
  which stores `(0x0f003200 & ~0xf) | port` into the port widget's `+0x24` (`0x1fc4d20c`, store `0x1fc4d270`; the port window is the Xbow base with
  bits 27:24 replaced by the port). For a Bridge the attach then stores `0x7f0033f0 | port` (`0x1fc4c80c`). Both are exactly the
  values `bridge_sanity` compares against, so for a part behind an Xbow the Control compare checks the PROM's own earlier store, not a
  power-on state. What the link test bit means was not read, so which ports it selects is open. The source of the `0x0f004200` variant was
  not found: no store of it exists in the routines read (**unknown**). A lead, not a reading: the table-driven credit setter `0x1fc4bb40` writes the low Control word of a port widget, and its one caller (`0x1fc4c704`, on the ports whose link test returns nonzero) passes table row `0xc110`; what that writes to a PIC port was not worked out, and settles it.
- **Timeout `+0x2c`: no earlier write to a PIC (established for the routines read, inferred overall).** The attach's `sw 0x4000 -> +0x2c` (`0x1fc4c6b0`)
  addresses the Xbow's own window (`s1` is the attach argument), not a port. The head init after the diagnostic writes `+0xc4`, not `+0x28`. Of the other
  four-byte stores to `+0x2c` with a non-stack base in the image, `0x1fc2b0b4` (with writes to `+0x20`/`+0x28`/`+0x34`/`+0x3c`) sits in code for a PCI
  function behind the head (it maps its base with `0x1fc45c2c`), and the rest are record fields; none was shown to reach a PIC window.
- **Device `+0x204` to `+0x23c`: no earlier write (established for the stores, inferred for their order).** The image's only stores to these low words are the
  allocator sites `0x1fc45e4c`, `0x1fc45ee4`, `0x1fc460d8`, `0x1fc46144`, `0x1fc46724` (all in PCI-function setup) and record fields
  (`0x1fc2729c`, `0x1fc2ea54`, `0x1fc4f2d8`). The per-port routine reaches PCI-function setup only after `bridge_sanity` returns.
  The allocator would have written `2n | widget << 4`-style offsets (head 0, n < 3: 0, 2, 4, then 6 for n = 3), which is not the
  `0, 2, 4, 5` the check expects, so the constants are not copies of an allocator result.

### Public sources for the hardware reset values

| Source | What it says | Grade for PIC |
| --- | --- | --- |
| XBridge ASIC Specification rev 0.5 (10/1/98), printed pages 134 to 135, Table 42 | Control reset: RST_PIN_N 27:24 = `0xF`; IO_SWAP, MEM_SWAP, PAGE_SIZE, F_BAD_PKT, CLR_RLLP_CNT, CLR_TLLP_CNT = 0; LLP_XBAR_CRD 15:12 = 3; SYS_END 9 = 1; PCI_SPEED 5:4 an input; WIDGET_ID 3:0 = `0xF`. Together `0x0f00320f` with 5:4 read as 0 | established for XBridge, inferred for PIC |
| same, page 135, Table 43 | Request time-out, TIME_OUT 19:0 reset `0xFFFFF` | established for XBridge, inferred for PIC |
| same, pages 161 to 163, Table 68 | Device(x) reset: EN_ERROR_LOCK 28 = 1, EN_PAGE_CHK 27 = 1, DEV_IO_MEM 12 = 1; every other defined bit 0 (including SWAP_DIRECT 19, COHERENT 16, DEV_SWAP 13, REAL_TIME 21); DEV_OFF 11:0 "See Chapter 3". Together `0x18001000` plus the offset | bits 28, 27, 12 established for XBridge; offsets unknown |
| Bridge ASIC Specification rev 4.0 (3/27/97), Control (Table 11) and Request time-out (Table 12) | Same reset words for TIME_OUT (`0xFFFFF`), SYS_END 1, WIDGET_ID `0xF`, LLP_XBAR_CRD 3; adds MAX_TRANS 8:4 `0x1F` and SSRAM_SIZE 18:17 = 0 (XBridge drops both). Device(x) Table 36 has the same reset values for bits 27 and 12 (bit 28 is not in that table) | established for Bridge |
| Linux `include/asm-ia64/sn/pci/pic.h` (pinned `linux-2.4.37`, lines checked), comment above the interrupt-enable register (line 1353) | "All bits are zero after reset" for the interrupt enable only | established for that register; nothing on Control, timeout or Device |
| same file, header comment (lines 11 to 17, 22 to 36) | PIC "shares many of the same registers" as Bridge and XBridge and has four devices, not eight. It quotes the PIC manual for the device count; it quotes no reset values | not a source for these fields |
| Linux `arch/ia64/sn/io/sn2/pcibr/pcibr_dvr.c` lines 1312 to 1333, 1617 | Control is read, bits changed, written back; the request timeout is only written (`0x750`, behind a PIC bring-up workaround) | software expectation |
| OpenBSD `sys/arch/sgi/xbow/xbridge.c` (pinned `openbsd`, `7011342f6a72`; lines checked) lines 2008, 2080 to 2095, 2445 to 2467 | Control and Device(n) are read, adjusted and written; a comment says the swap bits "should not have been enabled by ARCS", i.e. it expects firmware state, not a reset state | software expectation |
| IRIX 6.5.7 the kernel PCI Bridge driver (Bridge and XBridge era) | never writes the request timeout; Control and Device are read-modify-write | software expectation (no PIC in that release) |

No PIC specification, and no PIC reset-value column, is held (see [README.md](README.md#reset-expectations)), and no public PIC source states a reset value
for Control, the timeout register or Device(n). Linux and OpenBSD hold only read-modify-write on the PIC. The hardware reset values of the sibling chips
are the one source, and by the repository rule a sibling is a hypothesis: it stays **inferred** for PIC and no field in `registers.toml` is filled.
How strong the inference is: all three PROM constants match the XBridge reset words bit for bit where the specification gives a value (timeout
`0xFFFFF`; Control `0x0f003200` in bits 31:8; Device bits 28, 27, 12), the check was written for a Bridge family that shares these registers, and the
Device offsets 0, 2, 4, 5 are not the allocator's values. Against it: for Control the PROM's own earlier store produces the same word, so the compare cannot
tell a reset state from the PROM's write (the point of the first bullet above); the PIC is a later chip with fewer devices; Device offsets and
the `0x4200` variant have no source.

### What the 6.5.30 kernel does with these registers before writing them (established as code)

- Control: `pic_attach2` (`pic.o` `0xb70`, `pcireg_control_get`) reads the doubleword and keeps every bit except 55:48, 62:61 and 47:40, which it clears, then
  ORs bits 31:30, 21 and, unless revision 1, 29 and writes it back (`pcireg_control_set`, `pic.o` `0xbbc`). It does not write a fresh value, so bits 39:0 other than those
  (widget number 3:0, bits 27:24, 15:12, 9) reach the kernel as the firmware left them. `pcibr.o` also reads Control in the mapping routines (`0x6c4`) and sets or clears single bits (`0x668`, `0x6e0`, `0x19c4`, `0x1ae4`).
- Device(n): `pcibr_slot_info_init` reads it (`0xc8f0`, `pcireg_device_get`) and tests bit 21 (REAL_TIME) in a decision on the slot's configuration data (`0xcd74`);
  this is before any kernel write to Device. `pcibr_slot_device_init` (`0xdc18`) then reads it (`0xdc70`), clears bit 27, sets bits 25 and 16 and writes it back
  (`0xdcb0`). So bit 19, bit 13 and the offset field survive from the firmware. Other `pcireg_device_set` sites (`0x37c`, `0x1aa8`, `0x3e38`, `0x3f44`, `0x41a4`) do
  not call `pcireg_device_get`; they write a value built from the kernel's per-slot copy (inferred from the absence of a read).
- Request timeout: written once, `0x750` on revision 1 (`pic.o` `0x10f0`, `pcireg_req_timeout_set`). `pcireg_req_timeout_get` and `pcireg_timeout_get` have no
  caller in `pcibr.o`, `pic.o` or `xbridge.o` (searched by relocation). The kernel never uses a value it has not written.

### Consequence for a model

- Established: the PROM expects the three constants at `bridge_sanity`; mismatches are counted and make the routine return 51.
- Not established for a PIC: that these are power-on values. For Control the evidence is neutral between reset and the PROM's own store. For the timeout and Device
  words no PROM write was found before the check, and the XBridge reset words equal the compared values, which supports (inferred, by sibling) reset values of timeout
  `0xFFFFF`, Control `0x0f00320f` and Device 0 to 3 bits 28, 27 and 12 set with offsets 0, 2, 4, 5.
- A model that returns zero for these registers fails `bridge_sanity` on every head; one that returns the sibling reset words passes it. A model that loads the values is
  an approximation of the hardware for those registers, not an established contract, and should say so.
- Open: the Device offset reset values (the XBridge table defers to Chapter 3, whose address map was not searched for defaults; that chapter's Device(x) offset entries would settle the sibling's values), the `0x0f004200` origin, whether the
  hub-flag word at `0x1fc431d0` ever suppresses the check on an IX brick, and whether the diagnostic-command path (`0x1fc578ec`, mode from `0x1fc60760`'s caller; that address occurs only as a data pointer at `0x1fc6efa0`, in the table ahead of the CPU-configuration strings, so the caller walks that table and was not traced) sets the mode word's 0x40 bit. A read of the registers on a real PIC
  before any firmware write is not possible; an Origin 350 or Octane2 PIC would need the owner's approval and a plan that avoids the registers with side effects.

## System endianness (`sys_end`) and the swap controls on a little-endian host

Question: Control bit 9 is named `sys_end` and has no stated sense in the PIC header. What does each firmware and kernel do with it, and what does software on a little-endian host ask of the other swap controls (Device bits 13 and 19, Control bit 22, address bit 55)? Static readings of the shipped IRIX 6.5.30 IP35 objects, the IP35 PROM 6.210, the SN2 PROMs 4.20, 4.43, 10.11, 10.40 and 10.54 (SAL_B and the other FIT components), SGI's Linux 2.4 (`8ef7d46c94d5`) and 5.3 (`4d856f72c10e`) and the IRIX 6.5.7 source. Nothing was run.

**The name and the sense (`sys_end`, Control bit 9).**
- The name and position are established for the PIC: SGI's 2.4 headers carry the Bridge control masks for it, and the IRIX 6.5.7 `bridge.h` defines the same bit 9 for the Bridge.
- The sense is stated only by the sibling chips' published specifications. Bridge ASIC Specification rev 4.0 (Control, Table 11) and XBridge ASIC Specification rev 0.5 (Control, Table 42) both list `SYS_END`, bit 9, reset 1, "1 = Big, 0 = Little". Established for those two chips. The public IRIX 6.5.7 tree agrees for the Bridge: the PROM's standalone library source (Bridge code) prints the bit as `ENDIAN` with 0 = LITTLE and 1 = BIG, and the PROM's configuration-library source (Bridge diagnostic) expects a Bridge Control reset word of `0x7f0033ff`, bit 9 set. That is a third source for the Bridge, not for the PIC, which has no 6.5.7 code. For the PIC it is **inferred**: no PIC document is held, and a sibling is a hypothesis here, not a source.
- The XBridge specification also tabulates a little-endian system (Tables 117 to 132: byte, half-word, word and double-word data, 32- and 64-bit PCI, with and without byte swap). Its "little-endian, no swap" tables put a byte at system address *a* on PCI lane *a* mod 4 and keep half-words and words intact. That is the lane rule a little-endian host expects from a PIC with `sys_end` clear and every swapper off; for the PIC it is **inferred** by the same sibling argument.

**Who writes it.**

| Software | What it does to bit 9 | Where | Grade |
| --- | --- | --- | --- |
| SN2 PROMs (little-endian Itanium host) | Clears it with a read-modify-write of the whole 64-bit Control register, mask `0x200`, once per head. Never sets it. In every image with PIC code there is at least one such clear: 10.54 SHub 1 has two, at `0xffab0d2c` (node I/O set-up) and, with no static caller found, at `0xffaae25c` (a second routine that also zeroes the direct map and loads both response-buffer maps); 10.40 and 4.43 have the same two; 4.20, 10.54 SHub 2 and 10.11 have one. 3.32 has no PIC accessor strings and was not read | `pcireg_control_bit_clr(window, 0x200)` | established |
| IP35 PROM 6.210 (big-endian MIPS host) | Sets it. The crossbar-port attach (`0x1fc4c5e4`) calls `0x1fc4bdb4`, which calls `0x1fc4d20c` with `0x0f003200`: a four-byte store of `(0x0f003200 & ~0xf) \| widget` to `+0x24`, the low word of Control, for every port widget whatever its part number, so for a PIC (`0xd102`); a part of `0xd100`, and widget 0xa or 0xb when it reads `0xd000` and probes as `0xd102`, also get the same word at `+0x800024`. `0x3200` has bit 9 set. The head init (`0x1fc4c830`) later rewrites only bits 3:0 and 27:24 of the same word, so bit 9 stays. The self-test `bridge_sanity` then expects the top 24 bits of that word to be `0x0f003200` or `0x0f004200`, both with bit 9 set | `0x1fc4bdb4`, `0x1fc4d20c`, `0x1fc4c830`, `0x1fc4d198` | established for the code in 6.210; PROM 6.211 (patch 7208) has the same store and compare at shifted addresses (the `ori` that loads `0x3200` at `0x1fc4bdc8`, a call to the store routine at `0x1fc4d204`, and the compare constants at `0x1fc4d198`; 6.210 has them at `0x1fc4bdc4`, `0x1fc4d20c` and `0x1fc4d1a0`; read at those sites, not in full); that a Tezro or Origin 350 PIC takes this path is inferred (the verbose Tezro capture prints "Check_master: link 10 is master" and then "Found PIC" for widgets 0xb and 0xf, the crossbar scan) |
| IRIX 6.5.30 IP35 | Never writes it. Only `pcibr.o`, `pic.o` and `xbridge.o` reference the Control accessors. Their writers set `0x80000000` (flash write enable), `0x400000` or `0x800000` (the PIO swap bits, below) and the attach constants of the Control section above; none is `0x200`. The 6.5.7 source writes it nowhere either | all callers of `pcireg_control_set`, `_bit_set` and `_bit_clr` | established |

So the two platform firmwares do the opposite thing to the same bit: the big-endian machine's PROM leaves or sets it (reset value 1 in the siblings), the little-endian machine's PROM clears it. With the siblings' "1 = Big", clear selects little-endian. **Inferred**; the evidence is two independent firmwares and two sibling specifications, none a PIC measurement. The check in `bridge_sanity` is therefore not a statement about the chip's reset state: the PROM stores the value it later compares, immediately before. The compare does run for a PIC. It sits in the block that checks reset values (`0x1fc4d010` to `0x1fc4d198`, reached for part `0xd002`, `0xd102` and `0xd112`), which `bridge_sanity` skips only when bit `0x40` of its first argument is set. That bit is `DIAG_FLAG_NORESET` in the SN diagnostic header of the IRIX 6.5.7 tree: a caller sets it to tell the bus self-test to leave the registers' power-on contents unchecked, and the IP27 PROM's diagnostic commands in that tree set it (the IP27 PROM source (flash and execute commands), lines 4377 and 4417; the IP35 binary's commands were not read). The widget-initialisation path calls the widget initialiser (`0x1fc66b08`, from `0x1fc4f2f0`) with diagnostic mode 0 and no flags, so on that path the compare runs; the other callers of the initialiser pass a two-bit value (`0x1fc69ff8`) or a stack value that was not traced (`0x1fc580f0`). Established for the flag and the block; the path is read from its caller only, and whether it runs on a Tezro or Origin 350 boot is not shown by a capture.

**What the other controls are set to on a little-endian host.**

| Control | SN2 PROM (all images with PIC code) | SGI Linux 2.4 sn2 | SGI Linux 5.3 sn2 |
| --- | --- | --- | --- |
| Device bit 19 (`swap_direct`) | Set only by the PROM's own `pcibr_endian_set` (differs from the Linux and IRIX bodies: it changes bit 19 alone): set when the caller's device and desired endianness differ, cleared when equal. Its one caller is the PCI device set-up (`pciio_device_setup`, 10.54 `0xffb3ef90`), which compares the function's vendor and device word with IOC3 (`0x10a9`, `0x0003`) or IOC4 (`0x10a9`, `0x100a`) and calls it with device little-endian (1) and desired big-endian (0); failure prints "Unable to set IOC4/IOC3 endianess". Nothing else in the image sets it. The string is present in 4.20, 4.43, 10.11, 10.40 and 10.54 (both chips) and absent from 3.32 | `pcibr_endian_set` sets the bit pair `0x180000` (bits 20 and 19) when the two endianness arguments differ and clears it otherwise. Callers: the IOC4 base driver (`ioc4.c`, after enabling the device) and the IDE driver (`sgiioc4.c`), both with device little and desired big. No other driver calls it | no call; the kernel never writes Device bit 19. It reads the copy firmware left (`pbi_devreg`) to set ATE bit 29 for the same device |
| Device bit 13 (`dev_swap`) | Cleared for every slot at device init (10.54 `0xffb3807c`). A set exists only in the PIO window mapper of 4.20, 4.43 and 10.11 (set for a byte-stream request); 10.40 and 10.54 have no store that sets it. Whether any caller passes a byte-stream PIO flag was not traced | set only for a byte-stream PIO request; no driver in the tree passes one | never written |
| Control bit 22 (`mem_swap`) | The PIO window mapper (10.54 `0xffb31010`) sets it for a byte-stream request and clears it otherwise; a caller passing byte stream was not traced | the same logic; the provider's default state is "word values" (clear) and no driver asks for byte stream | never written |
| Address bit 55 and the ATE swap bit | not built by the PROM's own paths read | The IOC4 serial driver's ring mapping asks for byte stream (`sio_ioc4.c` lines 467 and 471, checked in the pinned `linux-2.4.37` tree), which sets bit 19 for a 32-bit mapping and bit 55 for a 64-bit one. A wrapper (`snia_if.c`) strips the byte-stream flag from every other driver's DMA map and translate calls | never built by the kernel |

**What each driver class asked of `endian_set` on the little-endian systems.**
- IOC3 and IOC4 (SN2 PROM for both; Linux 2.4 for the IOC4 base and IDE drivers): device little, desired big, which turns the Device bit 19 swapper on. The IOC4 serial rings ask for the equivalent through the byte-stream flag. In 5.3 the Linux drivers dropped the call and the PROM's setting stands; the IDE descriptor table is still written big-endian by the driver.
- Every other device (SCSI, Ethernet, Fibre Channel, USB, option cards): nothing, in both kernels and in the PROM. Device bit 19 stays clear, bit 13 stays clear, Control bit 22 stays clear.
- IRIX: no IP35 kernel object imports `pciio_endian_set` (only `pciio.o`, which defines it, the provider tables in `pcibr.o`, `pic.o` and `xbridge.o`, which carry `pcibr_endian_set`, and the export table in `space.o` mention it), and the 6.5.7 source's own message calls it obsolete in favour of the byte-stream and word-value flags. Its drivers use the flags (`ql.o`, `if_tg.o`, `ide.o` and the IOC4 objects, as read above).

This is the rule the little-endian machines' software follows and nothing in it contradicts: `sys_end` clear, every swapper clear for an ordinary card, Device bit 19 set for the IOC3 and IOC4 only. The grade stays **inferred** because every row is a driver or firmware doing something, none shows what the chip does to a byte. The test that would settle the byte positions is the one already listed under Device bit 19 above.

**Host side.** SHub 1 (the Itanium side) has its own DMA byte-swap control, wrapper control bit 0 (`dma_byte_swap`), which the SN2 PROM clears ([SHub interface page](../shub_ii/README.md)). The IP35 PROM's register-name table for the Bedrock I/O interface (`II_WID`, `II_WSTAT`, `II_WCR` and the rest) has no wrapper-control name, and the Bedrock I/O interface page lists no such register. That is a negative result for the Bedrock's own host byte-order control, limited to names; it does not settle the question.

## PCI or PCI-X mode of a head, and where software reads it

Question: which mode does each PIC head run in on the IO9, the Tezro and the Onyx 350, and which register reports it?

**The registers (established).**
- Mode: widget status (`+0x08`) bit 33, 1 = PCI-X. IRIX's `pcireg_mode_get` (`pcibr.o` `0xfd1c`) loads the 64-bit register at `+0x08` and returns bit 33 for chip types 2 (PIC) and 3; the Bridge family returns 0. The SN2 SAL runtime reads the same bit (`+0x08` bit 33, `0xffb6dd1c`). SGI's header names bits 35:34 `pci_x_speed` and 33 `pci_x_active`; no software read here uses 35:34.
- Speed: Control (`+0x20`) bits 5:4 (`pcireg_speed_get`, `0xfba4`, loads the 64-bit register, `& 0x30`, `>> 4`). Both modes use this field.
- IRIX stores `mode | speed << 1` in the halfword at record `+116` (`pic_attach2` `0x8a8`), and `pcibr_businfo_get` (`0x44ec`) builds from it a record at `+2728`: ASIC type 4, a multiple-masters flag, bus type (2 for PCI-X, 1 for PCI) and a speed code. PCI speed field 0 gives code 1 and field 1 code 2; PCI-X speed fields 1, 2 and 3 give codes 2, 3 and 4 (field 0 stores nothing for PCI-X). The codes line up with 33, 66, 100 and 133 MHz (inferred, as in the IOC4 page). The IOC4 driver reads the speed code (`pciio_businfo_bus_speed_get`).
- What the mode changes in IRIX: in PCI-X mode every DMA request carries the 64-bit-address flag, the prefetch, precise and virtual-channel address bits are masked off, no read-response buffers are assigned on a channel, and a request that cannot use a 64-bit direct address returns 0 rather than falling back to the 32-bit direct window (`pcibr_dmatrans_addr` and its neighbours, read above). SGI's Linux 5.3 provider agrees: `pcibr_dmatrans_direct32` returns 0 and `pcibr_dmamap_ate32` fails for a PIC in PCI-X mode, and it takes the mode from the PROM's bus description (`pbi_bridge_mode`) rather than a register read (`pcibr_dma.c`, `pcibr_provider.h`).

**What each head runs.** The mode is not a board constant. It follows what is on the bus: the guides say a PCI card and a PCI-X card on one bus run both in PCI mode, and a bus with only PCI-X cards runs PCI-X at 66, 100 or 133 MHz by population. The one capture that reports the mode per bus is an Origin 350 pair on PROM 6.211: the L2 `pci` command prints, per module, bus, slot, status, power, mode and speed.

| System | Bus (PIC head + 1) | Population | Mode and speed | Grade |
| --- | --- | --- | --- | --- |
| Origin 350, module with IO9 | 1 (head 0) | IO9 (IOC4, ISP12160, BCM5701), slot 2 empty | PCI, 66 MHz | observed, one capture; also the Origin 350 guide (007-4566-001 p.110: bus 1 slot 2 shares the IO9's bus and runs PCI at 66 MHz or slower) |
| same module | 2 (head 1) | a dual-U320 SCSI card and a Gigabit Ethernet card, both PCI-X | PCI-X, 100 MHz | observed, one capture |
| Origin 350, expansion module with no IO9 | 1 and 2 | one PCI-X card per bus (SAS controller; dual Fibre Channel QL2342) | PCI-X, 100 MHz on both | observed, one capture; the QL2342 ports also print "100 MHz PCI-X" in `hinv` |
| Tezro, Onyx 350 | head 0 (IO9) | IO9 plus a TI bridge on the Tezro | PCI, by the IO9's PCI-only parts | inferred (same IO9 parts as the Origin 350); no Tezro or Onyx 350 capture reports a mode |
| Tezro, Onyx 350 | other head | whatever is fitted | PCI or PCI-X by population | unknown; no capture |

An IO9 bus therefore runs conventional PCI, so the 32-bit direct window exists there; an option bus fitted only with PCI-X cards runs PCI-X and has no 32-bit direct window. Software reads the mode from `+0x08` bit 33 at attach (IRIX, SN2 PROM) or from the firmware's description (SN2 Linux). Where the L2 `pci` command gets its mode column from (the PIC or the system controller's own sensing) is not known here; the sysco repository holds the controller side. The text "100 MHz PCI-X" in `hinv` comes from a driver or the inventory tool; the kernel objects searched (`pcibr.o`, `qlfc.o`, `if_tg.o`, `ioc4.o`) do not contain it, and `qlfc.o` prints its own "CTLRMODE" line from the card's mode bits, so the source of that text is unread.

**Not settled.** The chip's strap or sensing logic for the mode, and whether bits 35:34 duplicate Control 5:4: a PIC specification or a read of both registers on a bus of each mode. The mode of a Tezro or Onyx 350 head: a `pci` capture from those machines.

## Direct map and 64-bit direct attributes for node 0

**Direct-map register (`+0x80`): fields.** Widget bits 23:20, add-512-MiB bit 17, offset bits 16:0, as above. Software expectation for the PIC: the IP35 kernel's accessors edit exactly these three fields, and its `pcibr_directmap_init` sets or clears bit 17 by the translated address. The Bridge and XBridge specifications define bit 17 as add-512-MiB with reset 1, but mark that reset value unverified (see [the Bridge routing page](../bridge/routing-and-diagnostics.md)). So bit 17 is a defined PIC field in practice, not a reserved one. Unknown: what the PIC does with a write to the bits outside the three fields (bits 63:24 and 19:18). A PIC specification or a write-then-read of the register on a real head would settle it. The PROM and IRIX write it differently:

| Writer | Value for node 0 | How | Grade |
| --- | --- | --- | --- |
| IP35 PROM 6.210, head init `0x1fc4c830` (`sw` at `0x1fc4c920`, in the delay slot of the branch at `0x1fc4c91c`, so always executed) | `hub_widget_id << 20`: offset 0, bit 17 clear. The id is `II_WCR` bits 3:0 read through `0x1fc53208`; the PROM writes the low word (`+0x84`) with a four-byte store, and writes no offset, so a remote node's offset is also 0 here | `sw a1, 0x84(s0)`; 6.211 has the same store at `0x1fc4c924` (instruction match) | established |
| BaseIO monitor (image `0x8cbb0`) | `(nasid << 2) \| (old & 0xf00000)`, so widget field kept, bit 17 cleared; 0 for node 0 | two attach routines | inferred (the chip-type test was not traced) |
| IRIX 6.5.30 `pcibr_directmap_init` (`pcibr.o` `0x1080`) | widget = the master widget id the attach stored, offset = `(nasid << 33) >> 31` = `nasid << 2`, bit 17 clear: `hub_widget_id << 20` for node 0. The bit-17 branch needs the node layer to return exactly `0x20000000`; `hub_dmatrans_addr` (`kernel.o` `0x277c`) returns its third argument unchanged, which is `nasid << 33`, so bit 17 is never set (inferred from the call, since a different caller is not excluded). Written with a 64-bit read-modify-write through the field setters | established for the code |
| SN2 PROM (reference) | writes 0, then bits 23:20 = the hub's `II_WCR` widget id | `0xffab0d6c`, `0xffab0d9c` | established |

The hub widget id that fills bits 23:20 is a property of the node, not of the PIC: observed 0xa on a Tezro and 0xb on an Onyx 350 graphics blade (see [prom-host-xio-port.md](../../software/firmware/ip35/prom-host-xio-port.md)); a plain Origin 350's is unread (inferred 0xb). So node 0's direct-map word is `0x00a00000` on a Tezro and `0x00b00000` on an Onyx 350. The window it serves is PCI `0x8000_0000` to `0xffff_ffff` mapped to the first 2 GiB of that node's memory: crosstalk address `(offset << 31) + (PCI address - 0x8000_0000)`, target the widget field. The two firmware paths and IRIX agree for node 0, so a model needs the widget field and nothing more.

**64-bit direct address attributes, as IRIX builds them (`pcibr.o` `0x2228`, plus the `0x3330` and `0x3494` steps of `pcibr_dmatrans_addr`; read in full).** Same bits as the table at the start of the Direct64 section; the new content is the whole set that the three IO9 drivers produce for target widget `W`, and the meaning of each bit.

| Bit | Name | What IRIX sets it for | What it means | Grade |
| --- | --- | --- | --- | --- |
| 63:60 | target widget | the master widget id (`W`); a request whose node-layer address already has these bits uses them | the crosstalk widget that receives the request (the hub) | established (code); meaning from the XBridge table sibling |
| 59 | prefetch | data-class and prefetch flags | the bridge may prefetch and keeps the read buffer valid across cycles | established as set by software; meaning inferred (XBridge Table 88) |
| 58 | precise | the provider's precise flag only; none of the three drivers asks | forces a read to fetch exactly the bytes asked for rather than a whole cache line (XBridge Table 88, `PRECISE`) | established as set by software; meaning inferred (XBridge Table 88) |
| 57 | virtual request (virtual channel 1) | the channel-1 flag, which the ISP12160 and BCM5701 drivers pass (a request without a channel flag gets channel 0) | splits the read prefetch buffers into two groups (XBridge Table 88, `Virtual Request`); IRIX calls it the second virtual channel and, in PCI mode, makes sure the slot has a read-response buffer on that channel | established as set by software; meaning inferred (XBridge Table 88) |
| 56 | barrier | command-class and barrier flags | the barrier-transaction bit in the crosstalk packet (XBridge Table 88: passed to the crosstalk interface) | established as set by software; meaning inferred |
| 55 | swap | byte-stream flag (set), word-values flag (clear) | per-request swapper, the 64-bit counterpart of Device bit 19; byte positions unknown for the PIC | established as set by software; effect inferred |
| 54:48 | unused | never set | | established |
| 47:0 | address | physical address of the buffer (`kvtophys`), masked to 48 bits | | established |

Per driver, with target `W = 0xa` (the top two bytes; the low 48 bits are the physical address): ISP12160 firmware image `0xaa80` (prefetch, virtual, swap); its request and response queues `0xa380` (barrier, virtual, swap); scatter-gather entries `0xaa80` on channel 1 or `0xa880` on channel 0. BCM5701 (`if_tg.o`): the descriptor and status rings use the command-class flags `0x2000050` and give `0xa300` (barrier, virtual, no swap); the buffers use the data-class flags `0x2000061` and give `0xaa00` (prefetch, virtual, no swap). The IOC4 IDE driver uses the 32-bit direct window, not these addresses. In PCI-X mode only barrier and swap survive: the ISP12160 firmware image becomes `0xa080`, its queues `0xa180`, the BCM5701 rings `0xa100` and buffers `0xa000`.

**Not settled.** Whether an IP53 kernel differs from the held IP35 objects (no IP53 kernel object set is held; the 6.5.30 IP35 objects are the ones the Origin 350 and Tezro boot, which is inferred); what bit 58 and the unused bits do on a PIC (the XBridge specification describes bit 58 only); and which byte positions the swap bits produce.

## Interrupt destination words for a Bedrock target

Two registers carry an interrupt's destination, and the target widget is in only one of them.

**Per-pin destination (`+0x130 + 8n`, pin `n` 0 to 7), as IRIX writes it (`pcibr_setpciint`, `pcibr.o` `0x8118`; established).** Two read-modify-writes of the 64-bit register, vector first: `pcireg_intr_addr_vect_set` clears bits 55:48 and ORs in `vector & 0xff` at bit 48; `pcireg_intr_addr_addr_set` clears bits 47:0 and ORs in the address. Bits 63:56 are never written by IRIX.
- Bits 55:48, vector: the Bedrock interrupt level, `xtalk_intr_vector_get`, the "bit" the node's interrupt allocator (`intr_heuristic`) reserved for the pin on the target processor. Levels are 0 to 127 (the node's pending registers cover 128), so bit 7 of the eight-bit field is unused.
- Bits 47:0, address: `xtalk_intr_addr_get`, built by the Bedrock interrupt allocator (`hub_intr_alloc`, `kernel.o` `0x22800`, the body behind `hub_intr_alloc` at `0x22a08`): `(nasid << 39) + 0x0000_8000_0180_0000 + 0x90` for a processor on the first interrupt-pending interface of the node, or `+ 0x20_0090` for the second (chosen by bit 1 of a byte in the processor record at `+1320`, read as the slice number: inferred). That is bit 47 set, the target node's NASID at bit 39, and register offset `0x1800090` or `0x1a00090`, the node's interrupt-pending modify register (`PI_INT_PEND_MOD`, see [hub page](../hub/README.md)). Established for the arithmetic; the readings of the NASID and interface-select fields are inferred.
- The PIC sends a set packet to that address when a pin goes active; the data is inferred to be `0x100 | vector` (the shape the type-0 software path stores and the forced-interrupt wait uses; see the interrupt-packet section of the page above).
- The model's reading of the pin word as the level in bits 63:48 is wrong for these writers. IRIX (two read-modify-writes) and SGI's Linux 2.4 (`pcibr_setpciint`, one store of the vector shifted to bit 48 combined with the address) put an 8-bit vector in 55:48 and the address in 47:0; IRIX leaves 63:56 alone and 2.4 writes it as zero. SGI's Linux 5.3 never writes the vector: `pcibr_target_interrupt` (`pcibr_provider.c`) retargets only 47:0, through `pcireg_intr_addr_addr_set` (`pcibr_reg.c`), so whatever sets 55:48 there is not the kernel (not traced).

**Widget destination (`+0x38`) and error vector (`+0x128`) (`pcibr_setwidint`, `0x85b8`).** `pcireg_intr_dst_target_id_set` replaces bits 51:48 with the target widget, the master id the interrupt record carries, which is the node's own widget id (`II_WCR` bits 3:0: 0xa on a Tezro, 0xb on an Onyx 350). `pcireg_intr_dst_addr_set` replaces bits 47:0 with the same kind of address as above, for the bridge error interrupt, and the error vector goes to `+0x128`. So the widget field is shared by every pin of a PIC; a pin has no widget field of its own. The IP35 PROM's self-test (`0x1fc4ca98`) and SGI's Linux 2.4 (`pcibr_setwidint`, two 32-bit stores) split the destination differently: an upper register at `+0x30` (the PROM's four-byte store goes to `+0x34`) holding the hub widget id in bits 19:16 and address bits 47:32 in 15:0 (`(nasid << 7) \| 0x8000`), and a lower register at `+0x38` (store to `+0x3c`) holding address bits 31:0, always `0x0180_0090` in the PROM; the `0x01a0_0090` form of the address is the node interrupt-pending register the test writes and polls, not what it stores to the PIC. IRIX keeps the whole destination in the one 64-bit register at `+0x38` (target in 51:48), so its upper half is bits 63:32 of that register, which neither the PROM nor Linux 2.4 writes. Which of the two the PIC implements is **unknown**: the PROM and Linux 2.4 share the Bridge layout, IRIX 6.5.30 keeps a combined register, and no PIC specification decides between them (established for the stores and the register accessors; the register split is a conflict, not a reading). Two public drivers lean to the combined 64-bit lower register: OpenBSD says the PIC lower register is 64 bits wide and the upper one is hardwired to zero and ignores writes (`xbridge.c` lines 2150 to 2157, pinned `openbsd`, checked), and the out-of-tree Linux IP35 port writes one 64-bit value ([the bridge diagnostic section](#bridge-diagnostic-the-bedrock-addresses-it-builds-its-interrupt-destination-and-the-credit-table)). Software expectations only. A write-then-read of `+0x30` and `+0x38` on a spare head, after approval, would settle the split. The address format itself, bits 47:0, is the same in the PROM test, SGI's Linux 2.4 and IRIX's allocator.

**Pin to Bedrock level.** There is no arithmetic rule. Established in the IRIX 6.5.7 source (the kernel PCI Bridge driver, `pcibr_intr_alloc`) and inferred to carry to 6.5.30 (the shipped `pcibr_intr_alloc` at `0x78cc` has the same shape and calls the interrupt allocator): a device's pin letters first become PIC pins (`pcibr_intr_bits`: INTA and INTC give pin `slot`, INTB and INTD pin `slot ^ 4`, where `slot` is the configuration device number minus one; read in full, see the IO9 wiring question). For each pin the driver allocates one interrupt resource, the first time any device connects to it, and every later device on the pin shares it. So a pin has exactly one Bedrock level, picked by `intr_heuristic` together with the target processor from the free levels on that processor; the hardwired levels 0 to 9, 103 to 106 and 121 to 127 are reserved ([hub page](../hub/README.md)). The call passes a wanted-level argument from a global (`allocate_my_bit`) whose value was not read, so the range IRIX picks PCI levels from is **unknown**; the hardware accepts any level the Bedrock does. Different pins of one PIC get different levels, and a second PIC's pins get their own.

**Not settled.** Bits 63:56 of the pin word (no writer, no reader); the data word the PIC sends (inferred); the level range IRIX draws on; the interrupt behaviour on an IP53 node specifically (no IP53 kernel is held).

**Smallest read-only test for the bit-47 address and the second processor interface.** The hardware decode of a store to
`0x0000800001800090 + (nasid << 39)` and of its `+0x200000` form, and whether the second form lands in the second interface's own pending
bank, are unknown: no shipped software states them and no Bedrock specification is held. The register file is replicated 0x200000 higher
(`PI1_BASE`), so the pending banks of the second interface are at `0x200098` and `0x2000a0` from the first interface's base. A test that
writes nothing: on a running IRIX with a processor on the second slice, take one PIC pin whose allocated level targets that processor,
read both interfaces' pending banks (`+0x98`, `+0xa0`, and the same plus `0x200000`) while the pin's device is quiet and again
while it is asserted and masked, and see which bank gains the level's bit. A pending-register read is not documented to clear
anything; that, too, is unknown, so the first read should be of the interface that is not the one IRIX services.

## Source widget id of a PIC DMA request

Question: for a DMA request from a PIC, which source widget id does the node controller see: the widget number in the head's Control register, or the PIC's port number on the crossbar?

**Answer (inferred): the Control register's widget-number field (bits 3:0), which the firmware sets to the port number, so on a booted machine the two are the same value.** They differ only before Control is written.

- **A widget fills the source field of the packet from its own widget number.** The command word has a four-bit source id (bits 27:24) next to the destination id (Crossbow ASIC specification rev 12.0, Table 1; Bridge specification rev 4.0, error command word). The widget's own number is the Control field at bits 3:0 (reset `0xF`, "Widget ID number", Bridge specification Table 11; same reset in the XBridge specification Table 42). The Crossbow specification describes no source-id substitution and its error register logs the command word as it arrived, so the crossbar is not expected to rewrite it; that is silence in the text, so **inferred**, like the PIC's own use of the field for the source id (no PIC specification is held, and the Bridge and XBridge texts do not say in one sentence that the field is the packet's source id). Established for those texts: the command word has a source id at bits 27:24 and the Control field has the reset value above.
- **The firmware writes the port number there.** The IP35 PROM 6.210 attach for each crossbar port stores `(0x0f003200 & ~0xf) | port` into the PIC's Control (low word, `0x1fc4d20c`, store at `0x1fc4d270`; see "What the PROM writes before `bridge_sanity`" above, established for the store). So after the crossbar-port attach the field equals the port number, and a DMA request carries it as the source.
- **The kernel keeps it.** `pic_attach2` clears and sets other Control bits and leaves bits 3:0 as the firmware wrote them (see above), so IRIX sees the same value.
- **Hardware and software rely on the two agreeing (inferred).** A response goes back with the request's source id as its destination (inferred in the crosstalk packet page) and the crossbar routes by destination, so a PIC whose Control field differed from its port would lose its responses. IRIX's crossbar error handler (6.5.30 `xbow.o`, `xbow_errintr_handler`) likewise hands a packet error to the DMA error path only when the packet's source id equals the port it is examining ([crosstalk packets](../crosstalk/packets.md), "Widget numbers are assigned by software"). Both are software expectations, not measurements.
- **Before Control is written** the source id would be the reset value, `0xF` for Bridge and XBridge and unknown for the PIC. No shipped software starts a DMA before the PROM's store, so nothing observable depends on it. A model that sends DMA from a head whose Control it has not seen written should use the field, not the port, and treat a mismatch as unexpected.

**Unknown: no shipped software or published source depends on it.** The PIC's reset value for the field, and whether a node controller or crossbar ever substitutes the port number for the source id. Routes tried: the Crossbow, Bridge and XBridge specifications, the IP35 PROM and 6.5.30 kernel readings above, the crosstalk packet page.

## Force registers

Established, from the public PIC header:

- Force-always at `0x180` plus 8n sends a set packet for the input, as if it had transitioned, even when the input is already active.
- Force-with-pin at `0x1c0` plus 8n sends a set packet only while the input is active, and is ignored otherwise.

The public SN2 driver writes force-with-pin at the end of an interrupt dispatch, and only when the input has no handler. The shipped IRIX 6.5.30 IP35 dispatch routine also writes force-with-pin for PIC at its tail. The flush use is in [bridge-family.md](../bridge/family.md).

The chip does not re-send a packet on its own while an input stays active. A second interrupt that arrives before the first is cleared can leave the status bit set with no packet. The SN2 driver's comment calls that a deadlock. Software recovers with a force write.

Unknown: whether a refused or NACKed packet returns a response, and whether any chip timer re-sends a packet. Test: force-always with the input low and then high, force-with-pin with the input high and then low, each read against the packet count.

## Origin 350 chassis slots

Established, from the Origin 350 user's guide and the Onyx 350 guide. The Origin 350 guide is *Origin 350 Server System User's Guide*, 007-4566-001, printed pages 70, 87 to 89, 110, 119, 125 and 141. The Onyx 350 guide is *Onyx 350 Visualization System User's Guide*, 007-4632-001, pages 53 and 57.

Each compute module has four 64-bit 3.3 V PCI or PCI-X slots, on two buses, labelled PCI 1 to PCI 4 from the bottom. The IO9 card sits in bus 1 slot 1, the lowest slot of the base module. Bus 1 slot 2 shares the IO9's bus, so it runs PCI mode at 66 MHz or slower (page 110). An MPX module has four slots with the same labels and no IO9. It has its own IP53 node board, interface board and a PCI riser card that carries the PIC (printed pages 135 and 138); the same pages and 141 show the PCI 1 to PCI 4 labels, and the guide does not say whether an IO9 is fitted, so the absence of an IO9 is inferred. A PCI expansion module has six buses of two slots each, which the [Origin 300 expansion module sheet](../../platforms/bricks/origin300-pci-expansion-module.md) owns.

| Chassis label | IRIX label | PIC head | Device | INTA and INTC input | INTB and INTD input |
| --- | --- | --- | --- | --- | --- |
| PCI 1 | bus 1 slot 1 | 0 | 1 (the IO9 also answers at 3 and 4) | 0 | 4 |
| PCI 2 | bus 1 slot 2 | 0 | 2 | 1 | 5 |
| PCI 3 | bus 2 slot 1 | 1 | 1 | 0 | 4 |
| PCI 4 | bus 2 slot 2 | 1 | 2 | 1 | 5 |

The input columns use the pin rule in [questions/ip35-io9-pci-wiring.md](../../questions/ip35-io9-pci-wiring.md). IRIX's `bus` is the PIC head plus one, and its `slot` is the configuration device. Both are inferred from the IO9's printed device list and from one Tezro capture. Board wiring for INTA and INTC is inferred. Board wiring for INTB and INTD is unknown, because the pin rule is a software convention. No capture shows an interrupt on one of these inputs.

Unknown: whether head 1 is bus 2 on every module. The captures that print a bus all come from compute modules. Also unknown: whether device 2 of head 0 is bus 1 slot 2 or sits behind a bridge. No Origin 350 `hinv` inventory lists a function at device 2 of the IO9's head, though two public Origin 350 PROM captures list an option card there ([option connector map](../../platforms/ip35/pic-option-connector-map.md)) without saying which physical slot held it, and a Tezro's inventory lists a TI bridge (`104c:ac28`) at that device, so the slot reading is plausible but not shown. Test: a card in PCI 2 should appear in `hinv` as bus 1 slot 2 with an adapter at `pci-x/0/2`, and a card in PCI 4 as bus 2 slot 2 at `pci-x/1/2`.

## What OpenBSD does with a PIC (software expectation)

Read in `sys/arch/sgi/xbow/xbridge.c` (refs `openbsd-sgi`). These show what a guest expects, not what the PIC does.

- **Configuration misses.** Every configuration read goes through a guarded read; if the guard reports a fault the driver substitutes `0xffffffff`. The all-ones comes from the driver, so it does not settle whether the PIC returns all ones or only faults (see the empty-slot question above).
- **64-bit register access.** The driver's comment says that "due to hardware bugs" PIC registers can only be accessed with 64-bit operations, although the PIC was meant to be compatible with XBridge on this point, and it keeps separate 64-bit accessors for PIC. Whether a given register is affected is unknown.
- **Interrupt destination.** For a PIC pin it writes the interrupt-source number in bits 63:48 and the widget interrupt address in bits 47:0 as one 64-bit store. The comment contrasts Bridge, which stores only the source and the high address bits and reuses the widget's destination for the low 38 bits.
- **Interrupt mode.** It sets the pin's bit in the interrupt-mode register (`+0x118`) so that a high-to-low transition on the pin sends a clear packet, to avoid clearing the interrupt itself.
- **DMA.** Its header comment describes three paths (direct 64-bit, a programmable 31-bit direct window, and a 2 GB window translated through address translation entries with a 4 KiB or 16 KiB page size, all entries sharing one size), but the file programs no translation entries and uses direct paths only.
- **Origin 350 add-in interrupts.** A 2009 OpenBSD dmesg from a real Origin 350 (Miod Vallat, *OpenBSD on SGI 5/6: Hardware galore*, Library `boot-logs/miod-openbsd-sgi-story-part5.html`) shows dual-port BCM5704 cards on the second PCI bus at OpenBSD logical devices 0 and 1 (configuration devices 1 and 2), attached at inputs 0 and 4, and 1 and 5, for functions 0 and 1. The IO9 functions on bus 1 attach at inputs 0, 2 and 3. This is a software assignment, not wiring: the dmesg gives no slot label or pin letter. Observed as printed; the pin rule is graded above.

## Sources

- Public SGI PIC register header, `include/asm-ia64/sn/pci/pic.h` and `bridge.h` in the pinned `linux-2.4.37` submodule (GPL): register bit names and force-register layout.
- Public SN2 PIC driver (`pcibr_intr.c`, `pcibr_dvr.c`): force-write timing, byte-stream flags and the Device bit mapping.
- Shipped IP35 PROM 6.210 and IRIX 6.5.30 IP35 kernel objects, static readings only. No symbol names or source text are carried here.
- Objects read for the lane section (sha256, `IP35boot`): `pcibr.o` `5a79bfd6f2bf07f4c614b5794a9a3e6f5f973f8e60110e0ac2f6b293eb252a29`, `pic.o` `4ccc69e42c0fde78fe7d49e2c67a1095131022d33d24fa48caf131238ca9f188`, `ioc4.o` `e15e32c04c3260244fb2995f636128dadc4145d4d98aded4e2bbc2caa6c941f8`, `sduart.a` member `sio_ioc4.o` (archive `e68b526b8f3aafded170871f43f180706f1f6ce5d039fb9dc2fab68ef1c9bb2f`, member `eaf1d7d5d4e6f7db2c1594bcc2d0581fb51c30730143290b17c999c04c288733`), `ide.o` `1e61f46697355749673539c0b4a90a3112f7f87d95c5b47d99e45e0ab74baa8c`, `ql.o` `6d95ec4c32d288ce31a4ab38142db0154c22189736df282ae2ae393e7e22e23a`, `if_tg.o` `0dec82e929558ac27fa2a9fdc826db90f6dabd4142fa07dd8a7bc95233d92bce`; PROM `ip35prom.img` `d74b4b7ef9c11c66692019db9af698104595be7a0573a86feae8a83441921318`. All match `tools/config/inventory-root.sha256`.
- Objects read for the direct64 section (sha256, `IP35boot`): `kernel.o` `2e847fdcadfdb958f84acf54ac91325980a0bfcce282f89b6df70da1043b47c4` (`hub_dmatrans_addr`); `os.a` `d6ad87d7d844455cde58e43cfbafe4b6415e6e27ac141e70727800090a9e3cf0`, member `ddmap.o` `95fc13c101b14501ed21615547ba8a08083756fc594bb1504d03dc1d7e23cc95` (`kvtophys`); `pcibr.o`, `pic.o` and `ql.o` as above. The BaseIO monitor is the gzip ELF named in the byte-lane section; the CPU PROM was unpacked with the repository tool. XBridge 0.5 Tables 87 and 90 are read from the held specification text.
- Spot checks of the PROM readings against the 6.210 image (`ip35prom.img`): a store of `0x41` to offset `0x114` of a head at image offset `0x2d388`, and the `0xdeadbeef` store to offset `0x7c` at image offset `0x4dd9c`. The rest of the PROM sequences were not re-derived and stay inferred.
- Captures: the verbose heavy-diagnostic Tezro PROM output with no failure messages, and the Tezro `hinv` captures named in [platforms/ip35/tezro-widget-11.md](../../platforms/ip35/tezro-widget-11.md).
- *IRIX Device Driver Programmer's Guide*, 007-0911-210 (2003), printed pages 718 to 719.
- Broadcom, *BCM57XX Programmer's Guide*, 57XX-PG105-R (2008), printed pages 232 to 234.
- Origin 350 and Onyx 350 user's guides, as listed in the slot section.

## Bridge diagnostic: the Bedrock addresses it builds, its interrupt destination, and the credit table

Readings of `bridge_sanity` (`0x1fc4ca98`, PROM 6.210, unpacked segment sha256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`)
from `0x1fc4ccb4` to `0x1fc4cd64` and `0x1fc4ce1c` to `0x1fc4cf0c`. Global pointer `0x1fd6f740`. Grades as above.

**Addresses (established).** With `W` the head's window base (`s5`):
- node `N = (W >> 33) & 0x7f` (`0x1fc4cccc`, `0x1fc4ccd4`).
- Hub block `H = 0x9200000001800000 + (N << 33)`; pending-modify register `H + 0x90`, pending register 0 `H + 0x98`.
  When bit 1 of the doubleword at `0x9200000001000020` (`PI_CPU_NUM`, read by `0x1fc6b530`) is set, the store goes to
  `H + 0x200090` instead of `H + 0x90`, the second processor interface (movn at `0x1fc4ce90`; the offsets are `lui 0x20`
  plus `0x90`). The single post-store read at `0x1fc4cec0` reads `H + 0x200098` instead of `H + 0x98` (movn at
  `0x1fc4cebc`), and its value is unused on the path read. The poll loop at `0x1fc4ce1c` always reads `H + 0x98`.
- The hub's widget number `w = *(0x9200000001c00020 + (N << 33)) & 0xf` (`0x1fc4cd1c`, `0x1fc4cd34`), the same local
  widget-control register as in [prom-host-xio-port.md](../../software/firmware/ip35/prom-host-xio-port.md).

**Interrupt destination it programs (established as stores, inferred as a Bridge-format destination).** Before enabling
anything the routine stores `+0x34` = `(w << 16) | (N << 7) | 0x8000` and `+0x3c` = `0x01800090` (both 32-bit, `0x1fc4cd4c`,
`0x1fc4cd58`). Read as the Bridge-family widget interrupt destination (upper register at `+0x30`, lower at `+0x38`; names from OpenBSD
`sys/arch/sgi/xbow/widget.h` lines 49 and 50, pinned `openbsd` tree `7011342f6a72`, checked), that is
target widget `w` in bits 51:48, address bit 47, node `N` in bits 46:39 and low address `0x01800090`. The public Linux
IP35 driver programs the same form in the PIC's widget destination: `p_wid_int_lower = 0x800001800090 | masterwid << 48`
(`arch/mips/pci/pci-sgipic.c` line 252, `linux-ip35` `9f613a321ea03fb91bd9947cca7dda2888ccb447`; the per-pin registers
at line 73 instead carry a software level in bits 63:48; that tree's server is gone, so the line numbers cannot be rechecked), written as one 64-bit store with no node term. OpenBSD's PIC path agrees on the 64-bit write: its comment (`xbridge.c` lines 2150 to
2157, pinned `openbsd`, checked) says the PIC lower register is 64 bits wide and needs the whole address, and that the upper register is hardwired
to zero and ignores writes. The PROM instead writes only the low 32-bit word of each register. How a PIC turns those two
32-bit stores into a destination that reaches the Hub is **unknown**; the published Tezro verbose capture runs this
diagnostic on both PICs with no failure printed (see the section on the `0x7c` write above), so a real PIC does deliver
it. Route: a bus capture of the XIO write the PIC emits.

**Order of the Hub check (established).** The store to `H + 0x90` (`H + 0x200090`
when bit 1 is set) at `0x1fc4cea4` comes after the poll of `H + 0x98` (`0x1fc4ce1c` to `0x1fc4ce44`) and after the `+0x114` = 8 store
(`0x1fc4ce68`), on both the pass path and the timeout path. It writes the test number `n` (bit 8 clear). That this store
clears pending bit `n` is register semantics, not shown by the binary (**inferred**). The wait is for the
Hub to receive an interrupt packet whose level is `n`, the host-error number written to `+0x12c` at `0x1fc4cd90`.

**Part table the PROM keeps for link credits (established as data).** Fourteen 16-byte entries at image `0x163ad8`,
each (part number, default value, field mask, field shift), looked up by `0x1fc4ba5c`:
`0xc110` 4 `0xe000` 13; `0xc002`, `0xd102`, `0xd112`, `0xd002` 3 `0xf000` 12; part 0, `0xd100`, `0xd000` 4
`0x7c0000` 18; `0xc102`, `0xc003`, `0xc013` 4 `0xf000` 12; `0xc104`, `0xc105` 4 `0xff000000` 24; `0xc202` 2
`0xff000000` 24. For a PIC part the field is Control bits 15:12 (the crossbar credit) and the default is 3. The same
credit nibble is the difference between the two Control words `bridge_sanity` accepts (`0x0f003200`, `0x0f004200`).
The routine `0x1fc4dc44` sets bits 15:13 of the hub's own widget-control register to 3 or 4 by crossbar revision
(`0x1fc4bd08` to `0x1fc4bd24`: 4 when the revision, plus 5 for parts `0xd000` and `0xd100`, is at least 3). That the
second Control value comes from this credit choice is **inferred**: no store of a PIC Control word with credit 4 was
found, so the origin of `0x0f004200` stays **unknown** as recorded above.

Sources for this section: PROM 6.210 as above; OpenBSD SGI (pin `7011342f6a72`)
`sys/arch/sgi/xbow/widget.h`, `xbridge.c`; Linux `linux-ip35` `9f613a321ea03fb91bd9947cca7dda2888ccb447`
`arch/mips/pci/pci-sgipic.c` lines 73 and 252.
