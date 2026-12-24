# DS2502 one-wire identity part

Also called: DS2502, DS2502-class, "number in a can" (NIC), the 1-Wire or MicroLAN ID chip, "the O2 identity part", "the Origin NIC" on IP35 boards that report family `0x09`.

The Maxim DS2502 is a 1-Wire add-only memory: a factory-lasered 64-bit ROM (family code, unique serial number and CRC),
1024 bits of EPROM in four 32-byte pages, and 64 bits of status memory. Public O2 software reads the O2's Ethernet
address from a firmware variable, and two sources tie a one-wire identity part to the O2's I/O ASIC. Which part a
physical O2 carries, and what it holds, is not settled. The part's full memory map, command opcodes, CRC rules and timing are in `devices/ds2502/registers.toml`, and the
generated reference is `devices/ds2502/registers.md` and `generated/qemu/ds2502.h`. The MACE register bits that drive and sample
its line (`nic_deassert` and `nic_data` in the miscellaneous control register at `0x310008`) are in [the MACE ISA register reference](../mace_isa/registers.md) and on [the MACE chip page](../mace/README.md). The firmware's use of the part is
in [the PROM environment page](../../software/firmware/ip32/prom-firmware-env.md#ds2502-id-chip-and-the-ethernet-address-established). This
page holds what those units do not.

Each fact carries one label. **Established** means the manufacturer datasheet or the MACE specification states it, as
the source records it; what a driver or the IRIX source does is **established**. **Inferred** means arithmetic on an established fact, or a public driver's reading of how
software uses the part. **Unknown** means the sources do not settle it.

## Sources

- **Maxim DS2502 1Kb Add-Only Memory datasheet**, document 19-5075, revision 12/11. The timing table and the ROM,
  memory and status sections are the basis of the constants. The 64-bit ROM
  and its CRC are on pages 3 and 4, the status bytes on page 5, Read Memory on page 10, Write Status on page 12, the ROM
  commands on pages 14 to 17, the timing figures on pages 18 to 20 and the timing table on page 21.
- **SGI MACE I/O ASIC Specification**, chip revision 2.0, July 16, 1996
  ([references/documents/specs](../../references/documents/specs/mace-specification.pdf)). Table 54 (Flash-ROM/NIC control register, printed
  page 124) gives the NIC bits at `0x310008`. The chip feature summary names a "Number-In-a-Can serial PROM" interface
  and a calendar clock module with a serial number and Ethernet address.
- **Public NetBSD** at the `references/code/netbsd` pin (`0747dc050541`): `sys/arch/sgimips/mace/mace.c` (line 126, the
  MACE match function, which accepts only the O2 machine type) and `sys/arch/sgimips/mace/if_mec.c` (lines 512 to 516, the
  comment about the DS2502 on the PCI riser). The cited lines were read at Library commit `07004b2a9dac`; the pin itself was not held.
- **Public Linux** at the `references/code/linux` pin (`c339f4010dea`): `arch/mips/sgi-ip32/ip32-setup.c` (lines 82 to 83),
  which takes the Ethernet address from the firmware `eaddr` variable. The lines were read at Library commit `db2ddb871435`.
- **Public OpenBSD** SGI port, at the `references/code/openbsd` pin (`7011342f6a72`), reads the same firmware variable:
  `sys/arch/sgi/sgi/machdep.c` line 223.
- **IRIX one-wire code**: IRIX 6.5.7 source, and the `nic.o` objects of the IP27, IP30 and IP35 builds that the files under
  [`readings/`](readings/) index.

## The part (established)

- **ROM.** Family code `0x09`, a 48-bit serial number and a CRC-8 of the first 56 bits. Bits go out least significant
  first. The CRC uses x^8 + x^5 + x^4 + 1 with a zero start. The constants are `DS2502_FAMILY_CODE`,
  `DS2502_ROM_BITS` and `DS2502_CRC_POLY`.
- **EPROM.** 128 bytes in four 32-byte pages. Programming can only change a bit from 1 to 0. A virgin part reads all
  ones in data memory, which says nothing about a fitted part's contents.
- **Status memory.** Eight bytes. Byte 0 is a write-protect bit per page: once a bit is programmed, its page cannot be
  altered but can still be read. Bytes 1 to 4 hold page-redirection values, which the chip does not act on. The first
  seven bytes program from 1 to 0. Byte 7 is factory-programmed to `0x00`. Figure 5 (page 6) marks bytes 5 and 6 reserved
  for future expansion.

## Memory map (established)

The registers file models the part as four byte spaces, addressed the way the memory commands address them: the ROM (family
code, six serial bytes, CRC-8), the 128-byte data field (four 32-byte pages at `0x00`, `0x20`, `0x40` and `0x60`), the
eight-byte status field and the one-byte scratchpad. The three-byte command frame carries a 16-bit address, low byte first. For
Write Memory the part keeps only the low seven bits and forces the upper nine to zero before it computes the echoed CRC-8 (datasheet
page 11), so an address above `0x007f` folds into the memory and the master's CRC no longer matches. The datasheet says this under
Write Memory only; it does not say the read commands or the status field fold the same way.

- **Status byte 0.** Bits 3:0 are the write-protect bits of pages 3:0. Bits 7:4 are a bitmap of used pages, reserved for Dallas's TMEX
  file software (Figure 5); the DS2502 datasheet gives them no encoding or behaviour. **Inferred** from the DS2505 and DS2506
  datasheets (page 5 of each), which define their TMEX bitmaps: bit 4+n stands for page n, stays 1 until TMEX first writes that page
  and is then programmed to 0, and has no effect on the part's own logic.
- **Status bytes 1 to 4.** The page address redirection bytes of pages 0 to 3. `0xff` means valid; any other value points to the
  page whose number is its ones' complement. The hardware makes no decision from them.
- **Status bytes 5 and 6.** Reserved for future expansion (Figure 5): the manufacturer assigns them no meaning. The O2 PROM, IRIX's
  family `0x09` board reader and the Linux DS2502 path send no Read Status, so none of them reads these bytes.
  Their blank value is inferred from the datasheet's statement that the first seven status bytes read as ones before programming.
  **Inferred:** Write Status programs them like bytes 0 to 4,
  because the command's flow chart makes no address exception below byte 7 (pages 9 and 12).
- **Status byte 7.** Factory-programmed to `0x00`; Write Status cannot change it.
- **Blank values.** An unprogrammed data byte reads `0xff`. Write Memory leaves the AND of the old byte and the new one, and the
  part returns that byte in the verify read.

## CRC rules

- **CRC-8.** Polynomial x^8 + x^5 + x^4 + 1, accumulator zero at start, bits fed least significant first (datasheet pages 3 and 18).
  It covers ROM bytes 0 to 6 (the result is the ROM's eighth byte), the three header bytes of a read command, the data of each 32-byte page in
  Read Data/Generate 8-bit CRC, the whole read span of a Read Memory that runs to the end of memory, and the status
  bytes of a Read Status from its starting byte through the factory byte 7 (all eight when it starts at address 0). After a successful Write Memory or Write Status byte the part preloads the CRC
  generator with the low byte of the incremented address rather than clearing it, and the next echoed CRC covers that byte and the
  new data byte (datasheet pages 11 to 13). The shift-right form `0x8c` is not printed in the datasheet: it is arithmetic on the polynomial
  (**inferred**), and the O2 PROM's CRC routine uses it (`0x8100354c`; the IP32 PROM page linked at the top).
- **CRC-16.** The datasheet says only that a 16-bit CRC is typically stored with each page and points to Application Note 114 (page
  10). What IRIX expects of a family `0x09` board record (**established**, `nic_read_one_page`, IP30 `nic.o` `0x6b4`): each
  32-byte page ends with the ones' complement, low byte first, of the CRC-16 (x^16 + x^15 + x^2 + 1, shift-right form `0xa001`,
  initial value zero) of its first 30 bytes, so the CRC over all 32 bytes leaves `0xb001`. The part neither computes nor checks
  it. The public Linux `w1_ds250x` driver uses the same polynomial and residue only in its DS2505 read path (`0xa5`); its DS2502
  path uses the CRC-8 alone.
- The part never stops a sequence on a CRC mismatch; every comparison is the master's decision.

## Public Linux driver (established)

The public Linux driver `drivers/w1/slaves/w1_ds250x.c` (Library checkout `db2ddb87143519e20a95aa36c60b36107b736a58`, a different commit from the pin under Sources) agrees with
the datasheet on family code `0x09`, 128 bytes, 32-byte pages, the Read Data/Generate 8-bit CRC opcode `0xc3`, the CRC-8 over the
three-byte header and the CRC-8 after each page. It adds a second DS2502 family code `0x89` that the datasheet does not mention
(**inferred**, driver only) and a DS2505 and DS2501 that this page does not cover. The driver never programs; Write Memory and
Write Status are datasheet-only.

## Protocol (established)

- **Reset.** The master holds the line low for 480 to 960 us, then releases it. The part answers after 15 to 60 us
  with a presence pulse held low for 60 to 240 us. A reset ends any command in progress.
- **Slots.** Each slot lasts 60 to 120 us, with at least 1 us of recovery between slots. A write-one holds the line low
  for 1 to 15 us. A write-zero holds it low for at least 60 us, to the end of the slot. For a read, the part holds the
  line low to send a zero. The bit is valid within 1 us of the master's falling edge and stays valid for at least 14 us, to 15 us
  into the slot (Figure 11 and note 5, pages 19 and 22); the part then releases a zero 0 to 45 us later, 15 us typical (table,
  page 21). The reset high interval must be at least 480 us. These are DS2502 limits, not measured O2 timing.
- **ROM commands.** Read ROM (`0x33`) is valid only with one slave on the bus. Match ROM (`0x55`) followed by 64 bits
  selects one part, and a mismatch stays silent until the next reset. Skip ROM (`0xcc`) selects every slave. Search
  ROM (`0xf0`) enumerates the bus: for each ROM bit the master reads the bit, reads its complement and writes the
  chosen value. A part that completes a search stays selected for a memory command (Figure 9, page 16). Before selection,
  `0xf0` and `0x55` mean Search ROM and Match ROM. After selection they mean Read Memory and Write Status.
- **Memory commands** (after a ROM selection).
  - Read Memory (`0xf0`): two address bytes, low byte first. The part returns a CRC-8 over the command and address,
    then data up to address `0x007f`. A data CRC follows only when the master reads through the last byte. After that
    the part sends ones until a reset (datasheet page 10).
  - Read Data with CRC (`0xc3`): a CRC after each 32-byte page, computed over the bytes read from that page (from the requested offset for the first page), then the next page. After the last page's CRC the part
    sends ones until a reset (datasheet page 11).
  - Read Status (`0xaa`): a CRC over the command and address, then the status bytes through byte 7 and a CRC over
    those bytes. Ones follow until a reset.
  - Write Memory (`0x0f`) and Write Status (`0x55`) program the part. Programming takes a 12 V pulse of at least 10 mA
    for 480 us on the bus, and it is outside the read-only contract here. The QEMU model also refuses both: it logs an
    unimplemented-operation message and does not emulate programming, so a model part is read-only.
- **CRC checks are the master's job.** The part does not stop a sequence when the master's CRC disagrees. A master
  that ignores a bad CRC carries on with bad data.

## Open items

- Unknown: address folding outside Write Memory. The datasheet says an address above `0x7f` loses its nine top bits and the echoed CRC then disagrees, under Write Memory only (page 11); it
  does not say the read commands fold the same way or what an out-of-range Read Status or Write Status address does; would be settled by a part measurement (hardware residue, needs agreement first).
- Unknown: what a Read Memory, Read Data with CRC or Read Status command returns when its starting address lies outside data `0x0000` to
  `0x007f` or status `0x0000` to `0x0007`. The datasheet locates the data and status bytes there but its read prose does not say; would be
  settled by a part measurement (hardware residue, needs agreement first).

## O2 fit and Ethernet address (open)

- **What the stock O2 PROM expects (established, PROM disassembly).** It reads a family `0x09` part on the MACE NIC line (Read
  ROM, then Read Memory from address 0), takes the six memory bytes in reverse order as the Ethernet address and sets `eaddr`
  from them (`0x81005674`; [PROM environment page](../../software/firmware/ip32/prom-firmware-env.md#ds2502-id-chip-and-the-ethernet-address-established)).
  A failed read gives six `0xff` bytes. **Inferred:** a working O2 running this PROM carries such a part on that line.
- **The specification differs.** Table 54 gives the Number-In-a-Can line its drive and sample bits, but the feature summary
  puts the system serial number and Ethernet address in a 56-bit silicon serial number inside the calendar clock module (printed
  page 121). The stock PROM takes the Ethernet address from the one-wire part, not the clock. Whether the design changed after
  the specification is **unknown**.
- **Where the part sits.** A photograph of one O2's PCI tray shows a chip marked `DALLAS DS2502` through a cut-out (Bukošek,
  *SGI O2 - Hardware Collection*, Library `photos/bukosek-o2/o2_ds2502_on_pci_tray.jpg`; **established** for that machine).
  NetBSD's comment says that on some machines the DS2502 that holds the serial and MAC is on the PCI riser board, and that
  without that board the firmware has no good address. That every O2 puts it there is **inferred**.
- **What a fitted part holds: unknown.** Would be settled by a published dump of a real O2's part read with its board
  revision.
- **Operating systems read the firmware variable (established).** The Linux IP32 setup, OpenBSD and NetBSD's MACE driver take
  the address from `eaddr`; none of them reads the part.
- **Family code and serial.** The family code identifies a DS2502, not a board. No serial number or MAC address can be derived
  from it.
- **MACE NIC line reset state.** Table 54 gives bit 2 a reset value of 0, which holds the line low after reset
  (**established**). **Inferred:** the PROM's address read does not depend on it, since each slot sets the bit explicitly and
  the read begins with its own 500 us reset pulse (`0x81004fe0`, `0x81005028`; PROM environment page).

## Reset values

**Established** (datasheet pages 3, 5 and 12): the ROM (family `0x09`, serial, CRC) is factory-lasered and cannot change; a virgin part reads all ones in data memory; the first seven status
bytes read as ones until programmed and the eighth is factory `0x00`. The part takes its power from the line (page 2) and a reset pulse ends any command in progress (pages 14 to 17). EPROM operation is valid at 2.5 V and data reads only at 2.8 V or higher, and a reset low pulse must follow a recovery time above the minimum pull-up voltage
(electrical characteristics notes 13 and 14, page 22). The MACE NIC drive bit resets to 0, holding the line low ("O2 fit and Ethernet address (open)"). The contents of a part fitted to a
physical O2 are unknown (same section).

## Bit and byte order

**Established** (pages 3, 10 and 18): every field goes out least significant bit first; addresses are two bytes, low byte first; the ROM is family code, then the six serial bytes least significant
byte first, then the CRC; the CRC-8 is sent least significant bit first. There is no multi-byte data value in the memory. **Inferred:** the O2 PROM's CRC routine uses the shift-right
form `0x8c` of the same polynomial ("CRC rules").

## Error behaviour

**Established** (pages 10 to 13): the part does not act on a CRC mismatch ("CRC rules"); Write Memory and Write Status return the written byte for the master's verify, and a program pulse changes
bits only from one to zero, so a failed or repeated program leaves the AND of old and new; after the last address or CRC the part sends ones until a reset; a mismatched Match ROM, or a ROM or memory command the part does not
have, leaves it silent until the next reset (Figures 6 and 9, pages 9 and 16); an address above `0x7f` folds in Write Memory (open item above).

## Revision differences

The family: DS2502 (1 Kb, family `0x09`), DS2505 (16 Kb, family `0x0B`, 704 status bits; Linux reads it with an extended opcode `0xa5`) and DS2506 (64 Kb, family `0x0F`), the last two from their held
datasheets (first page of each); the Linux driver also names a DS2501, not covered here. Within the DS2502 datasheet the revision history (page 24) records: 12/09 changed the reset low-time
maximum tRSTL to 960 microseconds, added VEPR and notes 13 and 14 (the 071107 revision had added a matching note to figure 10); 12/11 moved VPUP into the table. Family `0x89` is a second code that the Linux driver reads as a
128-byte DS2502 and IRIX accepts, as the DS1982U, for an Ethernet address (**established**, software; the datasheet does not name it). The
Linux driver reads `0x91` as the 64-byte DS2501 of the same kind, and IRIX accepts it too. IP35 IRIX reads family `0x09` board records, where the Octane reads only `0x0B` ([board NIC note](../../questions/v12-nic.md)).

## Errata and driver workarounds

The datasheet lists no errata. Driver behaviour, as **established**: of the DS2505 status memory the IRIX reader reads only `0x100` to `0x13f`; Linux never programs and checks a CRC-16 only for the DS2505.
The O2 PROM's programmed delays are inside the datasheet limits: a 500 us reset low; a one is an 8 us low then 60 us; a zero is a
90 us low; a read is an 8 us low, a sample 1 us after release, then 100 us (`0x81005028`, `0x810050b8`, `0x81005170`). On the emulator model (virtual time, not hardware) the stock PROM's write-one low intervals were 15.6 to 21.9 microseconds and later
read-slot lows 14.8 to 16.1 microseconds (datasheet: under 15 for both), against write-zero lows of 97 to 98 microseconds; a run with different instruction timing showed an 8.1 microsecond
read low, so the widths follow emulated CPU speed. A responder driven by that PROM on an emulator must tolerate wider lows than the datasheet allows. Unknown: the pulse widths a real O2 puts on the wire, with loop overhead; would be
settled by a logic-analyser capture of an O2 NIC line, which no held source provides.

## Board wiring

O2: one drive bit and one sample bit at `0x1f310008` (the MACE NIC control register, table 54, printed page 124), which also carries the other Flash-ROM control bits. Bit 2 holds the wire low when clear and releases it when set; bit 3 is read-only and samples the resolved line level; both bits reset to 0 (MACE specification, printed pages 122 and 124, established); where the part sits (a photograph shows
one on a PCI tray) and what it holds are covered in "O2 fit and Ethernet address (open)". Octane and Origin: the host reads it through a 32-bit control register on the Bridge NIC pin at offset `0xb0`
([Bridge page](../bridge/routing-and-diagnostics.md#one-wire-nic-pin-offset-0xb0)); the IRIX readers of the one-wire code per platform are under [`readings/`](readings/).
The part has two pins (data and ground, page 1) and no interrupt or DMA line.

## What the IRIX one-wire reader reads

**DS2505 board record (family `0x0b`).** The IRIX manufacturing-page reader (6.5.7, `nic_read_mfg`) sends Read Status (`0xaa`) with address bytes `0x00`,
`0x01` (address `0x0100`) and reads 64 status bytes as eight groups of eight bytes and two CRC bytes. It never reads status
above `0x13f`; the DS2505's status memory runs from `0x000` to `0x13f`, with the redirection bytes at `0x100` to `0x13f` (DS2505
datasheet). Established (IRIX source). The Bridge NIC pin
that carries it is in [the Bridge page](../bridge/routing-and-diagnostics.md#one-wire-nic-pin-offset-0xb0).

**DS2502 board record (family `0x09`).** The same routine sends no Read Status and applies no page redirection. For page 0, then
page 1, it selects the part with Match ROM, sends Read Memory (`0xf0`) with the page's address, discards the command CRC-8 byte,
reads 32 bytes and checks the page CRC-16 ("CRC rules"). Established (IRIX 6.5.7; `nic_read_mfg`, IP30 `nic.o` `0x844`). Its
caller, the text reader below, also requires page 0 byte 0 to be `0x01` (`nic_mfg_next`, IP35 `nic.o` `0x1158`).

**Ethernet address on IOC3 buses.** `nic_eaddr` (IP30 `nic.o` `0xd70`) is a different record from the O2 PROM's. It takes a part
of family `0x09`, `0x89` or `0x91` (also some programmable Dallas parts), reads from address 0 and requires the command CRC-8 to
be `0x8d`, data byte 0 to be `0x0a` (length) and the CRC-16 over data bytes 0 to 12 to leave `0xb001`. The address is data bytes
10 down to 5, data byte 10 first. A part that fails is skipped and the search goes on. Established (IRIX 6.5.7).

**Slot timing IRIX programs** (established, IRIX 6.5.7; microseconds): reset low 520, presence sampled 65 later, then 500; write
one low 6, then 110; write zero low 80, then 30; read low 6, sample 13 later, then 100.

**Model observation, not hardware.** On the project's emulator, the stock IRIX 6.5.30 O2 PROM and kernel took the Ethernet address, interface address and host identifier from data bytes 0 to 5
of the responder, reversed, in nine boots; the adapter's own address differed from the chip's in six of them, and the MACE station register always held the chip's address. This is what the software expects of a fitted
part; it does not identify the part on a physical O2 or its contents. In the model's run of IRIX 6.5.30 to a shell the kernel made no
slot on the line (QEMU `docs/system/mips/sgi/hardware/mace.rst` at `d21ddde88792`).
The IRIX one-wire text reader walks every part on the bus. It builds a board record only from family `0x0b` parts, and also from family `0x09` parts everywhere except on the IP30 build, which skips them. It reads the first two pages of each as above for its family, and appends one text record per part. Established (IRIX 6.5.7); the Octane's three-part IOC3 bus is on [the IP30 PROM environment page](../../software/firmware/ip30/prom-environment.md#one-wire-board-records-the-power-on-test-expects).

## What the stock O2 PROM does to the NIC line

The stock PROM 4.18 drives the NIC drive bit (Misc Control `0x1f310008`, bit 2) low once at start-up for a very long interval: the first explicit low is an
eight-byte write of 2 (bit 2 clear), repeated low writes follow and release is an eight-byte write of 6; first low to release is about 72.7 to 76.1 ms of
instruction-count virtual time, and the last low write to release about 0.495 ms (timed by the CRIME 66.67 MHz counter at `0x14000038`: zeroed, then 10,313 reads
ending at `0x80e8`, 33,000 ticks). A later normal low lasts about 495 us after a 121 ms high. These are timings in an emulator run (clock calibration
not stated), so they are established by emulator observation and not hardware durations. Unknown: how a physical DS2502 responds when the line is held low
far beyond the 960 us reset maximum; would be settled by a logic-analyser capture of the NIC line at
power-on. **Inferred:** the PROM does not rely on a presence pulse from that low, because its address read issues its own reset
pulse and waits for the answer (`0x81005028`).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Memory map](#memory-map-established) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Protocol](#protocol-established) |
| interrupts | Not applicable: the part has only a data pin and a ground pin (datasheet page 1); presence and read data are line levels, not an interrupt |
| DMA and descriptor formats | Not applicable: a two-pin serial memory with no bus master or request pin (datasheet page 1) |
| byte order | [Bit and byte order](#bit-and-byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Protocol](#protocol-established) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [What the IRIX one-wire reader reads](#what-the-irix-one-wire-reader-reads) |
| pixel formats and arithmetic | Not applicable: the part stores identity and calibration bytes, not pixels |
| algorithms | [CRC rules](#crc-rules) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at d24b4d56c5cb on 2026-12-24: 2 gaps fixed, 6 hardware-only, 7 model approximations listed below.

- Read addresses: the model masks the start address of Read Memory and Read Data with CRC to seven bits, where the page leaves read folding unknown.
- Status reads: the model keeps the Read Status address as sent and returns ones past `0x0007`.
- Status bytes 5 and 6: the model reads them as ones, the blank value the page infers.
- Programming: the model refuses Write Memory and Write Status, so the part is read-only.
- Family code: the O2 model reports `0x09` only, with no `0x89` variant.
- Slot widths: the model accepts a one or read low under 24 us (60 us on the CPU-time clock, with other windows widened), where the datasheet limit is 15 us.
- Reset: the model wants 480 us of high before a reset pulse and gives no presence after a later low of 960 us or more.
