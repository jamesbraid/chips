# Broadcom BCM5701 gigabit Ethernet controller on the IO9

The BCM5701 is the single-port 10/100/1000 Ethernet MAC with an integrated PHY that sits on the Origin 350, Onyx 350 and Tezro IO9 board (PCI `14e4:1645`) and as option cards in the Origin 300's head E. This page records what a driver for it needs: identity, the station-address route, the PHY, what IRIX's driver programs, and the quirks of the B5 revision in PCI-X. The register map itself is Broadcom's programmer's guide; this page does not repeat it. Its constants are in [devices/bcm5701/registers.md](registers.md), generated from [devices/bcm5701/registers.toml](registers.toml). The dual-MAC sibling is on [the BCM5704 page](../bcm5704/README.md).

Sources, each cited where used:

- `57XX-PG105-R`, Broadcom BCM57XX Host Programmer Interface Specification, 2008-01-29 ("PG105"). Cited by section and table; its Tables 2, 61, 175 to 177, 372 and 383, the "Byte Swapping" chapter and the initialisation list are the ones read.
- The shipped IRIX 6.5.30 IP35 boot object `if_tg.o` (sha256 `0dec82e929558ac27fa2a9fdc826db90f6dabd4142fa07dd8a7bc95233d92bce`), read routine by routine with a MIPS decoder: the attach, reset, init and coalescing routines, `tg_get_macaddr`, `tg_setmacaddr`, `tg_phy_reg_rd` and the device-id table. No IRIX source for this driver is held (the 6.5.7 tree has the Alteon Tigon driver only).
- Linux `drivers/net/ethernet/broadcom/tg3.c` and `tg3.h` (mainline `db2ddb87143`) and OpenBSD `sys/dev/pci/if_bge.c`, `if_bgereg.h` (`50f3b2c16c5b`).
- The captured boot listings of an Origin 350 and the existing [IO9 wiring question](../../questions/ip35-io9-pci-wiring.md).

## Short answer

| Question | Answer | Grade |
|---|---|---|
| PCI ids | vendor `0x14e4`, device `0x1645`; IRIX also requires an SGI subsystem id (vendor `0x10a9`, device `0x8010`, `0x8011` or `0x8012` for this device) | established (id table in the shipped object); which of the three the IO9 carries unknown |
| Chip revision on the IO9 | chip id `0x0105` ("B5", from bits 31:16 of the config dword at `0x68`); PCI revision byte `0x15` in the OpenBSD capture | observed (capture); conflicts with PG105, see below |
| Station address route | the chip's boot code fills the first MAC address registers at BAR `+0x410` from the board's serial EEPROM after reset; IRIX reads them back and never reads the EEPROM for it | established (code, PG105 Initialization step 52 and the MAC address chapter); EEPROM contents on the IO9 unknown |
| NVRAM interface | none: PG105 marks the whole NVRAM register block "not applicable to BCM5700 or BCM5701"; IRIX skips its NVRAM strap register for device `0x1645` | established |
| PHY | integrated, at MII address 1; IRIX hard-codes address 1 in its MII command, PG105 gives every PHY register as `PHY_Addr = 0x1`, the OpenBSD capture shows the PHY at address 1 | established |
| Swap configuration IRIX uses | misc host control word swap on (`0xba`), no DMA byte or word swaps in the mode word (cleared with mask `0x36`); the PIC DMA flags carry the byte order | established for the writes; why that works is inferred |
| What does the DMA read/write control word (config `0x6c`) decode to as byte and word swaps? | It holds none: config `0x6c` carries the PCI read and write command codes, the read boundary and the watermarks, and the memory-read-multiple bit. IRIX writes `0x765b0480` (conventional PCI) or `0x764b0080` (PCI-X): write command 7 in bits 31:28, read command 6 in bits 27:24, memory-read-multiple `0x400000`. The data swaps are in misc host control (config `0x68`: `0xba`, word swap on, byte swap off) and the mode control word (`0x6800`, swap bits `0x36` cleared). A value near `0x76ffffff` is not what the driver writes: the low 24 bits come from a per-board record word at run time, so an all-ones decode of them as swap bits is wrong | established (the two constants and the clears); the record word's value per board unknown |
| Coalescing IRIX programs | host coalescing mode `0x502`; receive 900 us and 130 frames, send 4500 us and 64 frames at the standard MTU. The adaptive 28 us path read earlier is dead code in this object (see below) | established (code); the settable overrides are unknown |
| Rings | standard receive ring, jumbo ring enabled only above a 1500-byte MTU, mini ring disabled, one send ring of 512 entries and one receive return ring of 2048 entries, send BDs in host memory | established |
| B5 quirks | forced 32-bit DMA reads (GRC mode bit 15) in OpenBSD, and receive-buffer alignment in PCI-X; IRIX applies neither | established that the public drivers apply them; whether the IO9 needs them unknown |

## Identity

PG105 Table 2 lists the BCM5701 as device `0x1645` with these revisions (PCI revision byte, chip id in config `0x68` bits 31:16, PHY core): A0 `0x08`, `0x0000`, BCM5402 C0; A2 `0x12`, `0x0002`; A3 `0x15`, `0x0003`; B5 `0x25`, `0x0105`, BCM5402 C2. Linux `tg3.h` names the same chip ids (A0 `0x0000`, B0 `0x0100`, B2 `0x0102`, B5 `0x0105`) and OpenBSD `if_bgereg.h` has them identically.

The OpenBSD boot capture of an Origin 350 prints the IO9's controller as revision `0x15` with chip id `0x105` ("BCM5701 B5"). PG105 would pair `0x15` with the A3 chip id `0x0003` and B5 with `0x25`. The two sources disagree on the PCI revision byte of a B5. Which is right is unknown. A driver should key quirks on the chip id read from config `0x68`, as IRIX does (it keeps the high half as the chip revision), and never on the PCI revision byte.

The IRIX id table (five rows in the object's data) accepts only these four-tuples of vendor, device, subsystem vendor and subsystem device: `14e4:1645` with `10a9:8010`, `10a9:8011` and `10a9:8012`; `14e4:1648` with `10a9:8013` (BCM5704C); `14e4:16a8` with `10a9:8014` (BCM5704S). A controller without an SGI subsystem pair is refused. The subsystem pair on the IO9 is not recorded in any capture held. The model reports revision `0x00`, which no driver here rejects.

## PCI-X and the bus

The part has PCI 2.2 and PCI-X 1.0 interfaces and a 64-bit data path. PCI state (config `0x70`) bit 2 clear means PCI-X (PG105 Table 177, `tg3` and IRIX agree; PG105's Table 61 states the opposite condition for its two DMA control values, so its labels there are suspect). `tg3` refuses a 5700-to-5704 part with no PCI-X capability even on a conventional bus, so a model must present one. IRIX reads the state dword and branches on bit 2 to choose the DMA control word (below). Which mode each IO9 head runs is open (RE-5 on the design's list; not settled here).

## Station address and EEPROM

The board has a serial EEPROM that holds the firmware boot code, MAC address, VPD and PXE code; the chip reads it after reset (PG105, device overview). PG105 says the MAC address registers at `0x410` onward "are usually initialized with a default MAC address extracted from the NIC's NVRAM when it is first powered up", and that software may overwrite them.

IRIX does exactly that read. After reset it writes `0x4b657654` to the NIC SRAM firmware mailbox at `0xb50` and waits up to 750 ms for the boot code to leave its complement, `0xb49a89ab`, there. It then reads the eight bytes at BAR `+0x410` and `+0x414`, optionally masks them against two override words in its record, and uses the last six bytes. It writes the address into all four slots (`0x410` to `0x42c`) and seeds the transmit backoff register `0x438` with the sum of the six bytes. The serial EEPROM registers (`0x6838` address, `0x683c` data) are used only by an ioctl. The OpenBSD capture shows the address in SGI's `08:00:69` block. `tg3` reads the address from NIC SRAM `0x0c14` (high half `0x484b`), then EEPROM offset `0x7c`, then the registers; for the 5701 the EEPROM path is the serial EEPROM state machine, not the NVRAM block.

For a driver: wait for the boot-code handshake, read `0x410`/`0x414`, and fall back to a registry value if the EEPROM is blank. Whether an EEPROM is fitted on every IO9 is unknown ([IO9 page](../../platforms/sn2/io9-board.md) lists it as open); the capture and IRIX's behaviour show the Origin 350's has a valid address.

## PHY

The integrated PHY (BCM5402 core: C0 on A-steppings, C2 on B5, per PG105 Table 2) answers at MII address 1 through the MI communication register at `0x44c`. IRIX's read command word is `0x28200000` or'd with the register number in bits 20:16 (start, read, PHY address 1). PG105's PHY chapters give every register as `PHY_Addr = 0x1`. The PHY identifier registers 2 and 3 read `0x0020` for the high half; PG105 lists no 5701 value for register 3 and `tg3.h` names `0x60008110`, so the low half is a software expectation. IRIX never reads registers 2 and 3 in any of its PHY routines (checked over the copper bring-up, negotiation and link-state routines). It uses the standard registers 0, 1, 4, 5 and 9 and the vendor registers `0x10`, `0x18`, `0x19`, `0x1a` and `0x1b`, so a driver need not read the identifier. IRIX turns MAC auto-polling of the PHY off (bit 4 of the MI mode register `0x454`) around each MII access and restores it, and writes `0xc0000` to the MI mode register at init.

## What IRIX's driver programs

All offsets are BAR offsets (the driver maps the 64 KiB standard window, PCI state bit 8 clear). Values are what the object writes; names are PG105's (tg3's where PG105 gives no name).

**Reset.** Config `0x68` is written `0xbb`, the reset is a read-modify-write setting bit 0 of the misc configuration register `0x6804` (core clock reset), then 100 us later config `0x68` is written `0xba | 2`, the command register is read and memory space and bus master are set if missing, and after 400 us bit 0 of `0x6804` must read clear. Then the config halfword at `0x40` (the PCI-X command register) is written back with bit 1 cleared (relaxed ordering off, PG105 step 11), the memory arbiter (`0x4000`) gets bit 1, and for every part but the 5704 the mode register `0x6800` has bits `0x36` cleared (the four DMA swap bits). The boot-code handshake above follows.

**Mode and swap words.**

| Register | IRIX | Notes |
|---|---|---|
| config `0x68` misc host control | `0xba`: indirect access (bit 7), clock control read-write (5), PCI state read-write (4), endian word swap (3), mask interrupt (1; cleared to enable interrupts) | endian byte swap (bit 2) and register word swap (bit 6) never set |
| `0x6800` mode control | bits `0x36` cleared at reset; later `|= 0x10030000`: host stack-up (bit 16), host send BDs (bit 17), flow-control attention interrupt (bit 28) | no byte or word swap of data or non-frame data; bit 15 (force 32-bit PCI) not set |
| `0x6804` misc configuration | bits 7:1 set to `0x42` (a prescaler of 66, so the `0x680c` timer ticks per microsecond at 66 MHz) | PG105 step 32 says write 65 |
| config `0x6c` DMA read/write control | conventional PCI `0x765b0480`, PCI-X `0x764b0080` (read command 6, write command 7, memory-read-multiple bit `0x400000` set for device `0x1645`; read boundary 128 only in conventional mode; watermark fields as encoded, their byte meanings not checked against PG105) | PG105 Table 61: `0x763f000f` and `0x761b000f` (see the note below on which is which). IRIX sets memory-read-multiple, as `tg3` does on the 5700 and 5701, but not assert-all-byte-enables (`0x800000`), which it sets only for the 5704 and 5800 parts; the low byte is `0x80` in both values where PG105 has `0x0f`. A record word can replace the low 24 bits |
| `0x6808` local control | `|= 0x9008`: attention interrupts (bit 3), GPIO 1 output enable and output high | no other GPIO |
| `0x4000` memory arbiter | `|= 2` | |

PG105's initialisation steps 15 and 16 and `tg3`/OpenBSD (all hosts: word swap for data and non-frame data, byte swap for data; big-endian hosts add non-frame byte swap) set the DMA swap bits for every host. IRIX sets none on a big-endian host and relies on the PIC's DMA flags: per [the PIC page](../pic/README.md) the driver requests 64-bit and command flags only, with neither the byte-stream nor the word-values flag, so the PIC presents the chip a value-preserving 64-bit path, which PG105's "Byte Swapping" chapter says is the chip's default view (internally big-endian, 64-bit; a default no-swap mapping on a 64-bit bus reverses byte lanes within the doubleword). That reading is inferred. For a little-endian host behind an address-preserving PIC window the `tg3`/OpenBSD little-endian set (mode word `0x34`, misc host control `0x08` word swap) is the expectation, and it is unverified on this board (rule R in the PIC discussion).

**Buffer manager and pools.** Mbuf pool base `0x4408 = 0x8000`, length `0x440c = 0x18000` (5704 parts `0x10000`), DMA descriptor pool base and length `0x442c`, `0x4430` both `0x2000`. Watermarks come from record defaults: `0x4410 = 0x80`, `0x4414 = 0x20`, `0x4418 = 0xa0`, `0x504 = 4`, `0x4434 = 5`, `0x4438 = 10`, receive BD thresholds `0x2c18 = 0x2c1c = 4`. Then `0x4400 |= 6` (enable and attention enable) with a poll of the register's bit 1 that exits when it reads 0, retrying 1 ms up to ten times. PG105 and `tg3` poll for the enable bit to read 1; the two polarities disagree and the reason is unknown. A driver should follow PG105. The FTQs are reset (`0x5c00` written all ones, then zero).

**Rings and status.** Receive standard RCB at `0x2450`: 64-bit host address, then `0x05ee0000` (maximum frame 1518, flags 0), NIC address `0x6000`. Jumbo RCB at `0x2440`: host address, maximum length 0 and flags 0 when the MTU exceeds 1500 or 2 (disabled) otherwise, NIC address `0x7000`. Mini RCB `0x2460`: flags 2 (disabled). Send RCBs live in NIC memory from `0x100` (sixteen of 16 bytes; all disabled with flags 2, ring 0 enabled with the host ring address, `0x02000000` meaning 512 entries, NIC address `0x4000`); receive return RCBs from `0x200` (ring 0: host address, `0x08000000` meaning 2048 entries; the others disabled). The send, send-NIC and receive producer mailboxes (`0x26c`, `0x274`, `0x27c`, `0x304`, `0x384`) are cleared. Statistics and status block host addresses go to `0x3c30` and `0x3c38`, their NIC addresses to `0x3c40 = 0x300` and `0x3c44 = 0xb00`, and the statistics tick to `0x3c28 = 1000000`.

**Coalescing.** `0x3c00` is cleared and polled to zero (20 ms), the during-interrupt registers `0x3c18` to `0x3c24` are zeroed, and `0x3c00` is written `0x402` (enable plus clear-ticks-on-send-BD) then, because the chip id is not in the `0x70xx`/`0x71xx` families, `|= 0x100` (status block size field 10b, 32 bytes): final `0x502`. The four tick and frame registers are set by `tg_set_coal` from record words; those words are never stored by this object, so the defaults apply: at a standard MTU, receive ticks `0x3c08 = 900`, receive max frames `0x3c10 = 130`, send ticks `0x3c0c = 4500`, send max frames `0x3c14 = 64`; with an MTU above 1500, 336, 32, 256 and 32. Units are microseconds and frames. Earlier notes quote an adaptive scheme starting at a receive tick of 28 with two frames. That scheme sits behind a byte of the driver record that this object stores only once, as zero, at the start of the init routine, so the branch never runs here (established for this object; that no other object sets the byte is inferred, since the record is private).

**Block enables, in IRIX's order.** Receive list placement `0x2010 = 0x109`, statistics control `0x2014 = 1`, statistics enable `0x2018 = 0x3fffff`; send data initiator statistics `0xc08 = 3`, `0xc0c = 0xffffff`; the host coalescing enable above; then receive data completion `0x3000 = 6`, receive list placement mode `0x2000 = 2`, receive list selector `0x3400 = 2`, MAC mode `0x400 = 0xe00000` then `|= 0xd800` (transmit, receive and frame-header engines, statistics enable and clear), mailbox DMA `0x6400 = 2`, write DMA `0x4c00` and read DMA `0x4800` both `0x3fe`, receive data and BD completion `0x2800 = 6`, `0x2c00 = 6`, `0x2400 = 0x12`, send `0x1000 = 2`, `0x1400`, `0x1800`, `0x1c00` all 6, send data initiator `0xc00 = 2`, free-buffer `0x3800 = 2`, MAC transmit mode `0x45c = 2`, receive mode `0x468` written 2, 1 (reset), then 2, MI mode `0x454 = 0xc0000`, LED control `0x40c = 0`, MI status `0x450 = 1`. MAC receive MTU `0x43c` is 1518 (`0x5ee`) or 9018 (`0x233a`) with jumbo, transmit lengths `0x464 = 0x2620`, receive rule config `0x500 = 8` and sixteen receive rules zeroed. The read and write DMA values equal what `tg3` writes (all error attentions enabled).

**Interrupts.** Enable: config `0x68` unmasks (bit 1 clear), the interrupt mailbox low word `0x204` is written 0, and if the status block's updated flag is set `0x6808 |= 4` forces an interrupt. Disable: mask, `0x204 = 1`, same check.

## Quirks of the B5 in PCI-X

Public drivers carry these for the 5701; the first two name the B5 or PCI-X explicitly. None of them is in the IRIX object read, and none is evidence about the IO9's own bridge.

- OpenBSD sets the mode word's force-PCI-32 bit (bit 15) on a B5 (chip id `0x0105`): "BCM5701 B5 have a bug causing data corruption when using 64-bit DMA reads, which can be terminated early and then completed later as 32-bit accesses, in combination with certain bridges." Software expectation.
- OpenBSD, for any 5701 in PCI-X, marks receive buffers as needing alignment because "data corruption has been observed in the first few bytes of some received packets"; `tg3` likewise drops the two-byte IP alignment pad on receive for a 5701 in PCI-X. Software expectation.
- `tg3` follows every register write of a 5701 with a read-back ("back to back register writes can cause problems on these chips"), and for a 5701 in PCI-X probes by writing dummy words to SRAM; if the read-back is wrong (tested for A0, B0, B2 and B5) it switches to indirect register writes through the config-space window and forces the PCI-X target workaround. The probe checks the chip, not the IO9 board. Software expectation.
- `tg3` and PG105 clear PCI-X relaxed ordering after every reset; IRIX does too. Established for IRIX and PG105.

IRIX applies none of the first three on this part (the force-PCI-32 bit is clear in its mode word, buffers are as the PIC flags dictate, writes are not flushed in the init routine). Either the IO9's PIC path does not trigger the errata or the IRIX driver has the bug; no source settles it. The NT design's first-pass rule (conventional PCI only, refuse DMA a head cannot place) avoids the PCI-X cases.

## Transmit doorbell to receive completion: how long it takes

Also searched as: loopback or NAT reply latency, BCM5701 completion time, status block update delay.

- **Unknown: the chip's own DMA latency.** Neither the Programmer's Guide nor any Bedrock, PIC or PCI-X figure gives a number for the
  send-descriptor and frame read, the receive write or the status write on the IO9 path. A timestamp of the transmit mailbox write
  against the status-block index change on a real IO9 board, from the processor's real-time counter on both sides of a MAC-loopback
  frame, would settle it.
- **Established: the other terms.** Wire time for a frame is 8 x (frame bytes + 20) / rate (0.67 microseconds for 64 bytes at 1 Gb/s,
  6.72 at 100 Mb/s, 12.3 for 1518 bytes at 1 Gb/s). A frame is reported when the receive max-coalesced count is reached or the receive tick
  timer has expired and a frame has been written since the last update, and the timer reloads after every status update. On an idle
  ring a lone frame is reported as soon as its DMA completes; within one tick period of the last update it waits out the remainder.
  The IRIX driver programs 900 microseconds and 130 frames at a 1500-byte MTU; Linux's loopback test allows 10 microseconds plus up to 35
  passes of 10 microseconds (PG105 pp. 62, 63, 296, 453, 454; Linux `tg3.c`). The full derivation is in
  [the completion-latency note](../../questions/ip35-bcm5701-completion-latency.md).
- A model may therefore complete a frame after wire time plus any coalescing wait, with the DMA terms at whatever the host path costs; no
  measurement fixes them (inferred shape).

## What a Windows NT driver should do

- Match `14e4:1645` and do not require the SGI subsystem pair; key quirks on the chip id.
- Wait for the firmware mailbox handshake before touching rings; read the address from `0x410`.
- Use the little-endian swap set only if the PIC window is address-preserving; otherwise reproduce IRIX's (misc host control `0xba`, mode word swaps clear). Decide once the PIC lane rule is settled, and test with a loopback frame.
- Poll `0x4400` for the enable bit to read 1 (PG105), not 0 (IRIX's loop).
- Start with 900 us / 130 frames receive and 4500 us / 64 frames send only if matching IRIX matters; PG105's own recommendation is far lower latency and any value works.

## Not known

| What | What would settle it |
|---|---|
| The PCI revision byte of a B5 (`0x15` in the capture, `0x25` in PG105) | another capture, or a configuration read of an IO9 controller |
| Which SGI subsystem id the IO9 controller carries | a configuration dump of offsets `0x2c` to `0x2f` |
| Whether an EEPROM is fitted on every IO9 and what the address block holds | the boot-code handshake and `0x410` read on a physical IO9, or a board parts list |
| Why IRIX's buffer-manager poll waits for bit 1 to clear | PG105 errata, or a trace of the register on a model of the chip |
| Whether the B5 data-corruption errata affect the IO9's bridge | a DMA stress test through the model of that bridge, or SGI's field notes |
| The 64-bit data-phase and lane behaviour of this chip behind the PIC on a little-endian CPU | the PIC lane question (rule R) |
| Whether IRIX's coalescing record words are ever set outside this object | a runtime check of `ifconfig` or configuration options; not read |
