# SGI RAD audio controller, PCI 10a9:0005

Also known as: RAD1, Octane and Octane2 audio (the base board's audio ASIC), PCI Digital Audio Board (revision 0xd0, board 13),
Visual Workstation DA1100, MediaIO, hinv "Iris Audio Processor: version RAD".

Mode: **no-spec**. This page records the probe, window sizes and board dispatch of the driver `rad_dd.o`; the registers and the rest are on the pages named below. The
driver is present in the IP27, IP30, IP32 and IP35 builds. It drives the SGI PCI Digital Audio Board (hinv
`Iris Audio Processor: version RAD revision 13.0, number 1` in published captures of machines that carry the card, **established**; the board
installation guide 007-3502-003, p. 11, prints an example line reading 12.0, which the captures show is the Octane and Octane2 onboard part, not this card). The same part is on the Octane and Octane2 system board (PCI `10a9:0005`, revision `0xc0`, hinv "RAD revision 12.0") and on the MediaIO daughtercard (revision 7.0)
(**established**, from captures; see [placement](facts-outside-registers.md#placement); the Octane's audio ports are shown on the system module in 007-4207-002, p. 3). That the IP30 build's
`rad_dd.o` is the driver that runs it there is **inferred** from the build carrying it; the only other PCI audio driver in that build, `mad_dd.o`, probes the ICE1724 (PCI 1412:1724).

- **Software expectation.** `rad_init` registers PCI vendor `0x10a9` (4265) and device `0x0005` with no flags in the IP27, IP30, IP32
  and IP35 builds (`rad_dd.o`; the offsets here are those of the objects in [readings/](readings/). [facts-outside-registers.md](facts-outside-registers.md) also cites an IP27 6.5.30 object whose offsets differ (`rad_halt` is at `0x7408` there and `0x50a0` in the readings); which release `readings/IP27-rad_dd.o.md` was made from is not recorded in it, and hashing the two objects would settle it. IP35 SHA-256 `e19248075cd2bb245f722f6b10792db5629f199eb71b7276eae87ecaec5438fc`, `rad_init`
  at `0x5110`; IP30 `0x4e9c`..`0x4ea0`; IP27 `0x506c`; IP32 `0x5074`).
- **Software expectation.** `rad_attach` (IP35 `0x4fb4`) maps window space 7 for 32 bytes (config) and space 8 for 8192 bytes (BAR0), reads config
  `0x08` (size 4), and uses bits 7:4 as a board number; board 12 sets PCI priority 2, every other board priority 1
  (`0x5008`..`0x5040`). The PCI revision byte is `board << 4 | chip revision`; the hinv "revision 12.0" is board 12, chip
  revision 0.
- **Board number to placement.** Board 7 is the MediaIO daughtercard of the Origin 2000 and Onyx2 BaseIO-G (PCI slot 7, `hinv` "revision 7.0"); board 12 is the Octane and Octane2 onboard part (Bridge device 3, revision `0xc0`); board 13 is the PCI Digital Audio Board as an option card (Tezro, Origin 350, Onyx 350, O2 and Origin 2000 captures). Established as the pairings seen in published `hinv` lines and captures, [placement](facts-outside-registers.md#placement) and [where the card sits](facts-outside-registers.md#where-the-card-sits); that the driver branches on exactly these three numbers is a software expectation from `rad_attach`. The QEMU manual page `rad1-audio` builds its three variants (MediaIO, Octane, PCI card) on this mapping.
- **Software expectation.** No interrupt call is imported (only PIO windows, DMA address translation and error registration).
- **Software expectation.** Before its first register write the driver sets config `0x04` to `0x0006` and config `0x0c` to `0xffffffff` (all four builds).
- **Also the Visual Workstation DA1100.** The Visual Workstation 320 and 540's digital audio card (assembly 030-1441-001) is the PCI Digital Audio Board
  design with a RAD1 on it (**inferred**; the part number is **established** by the board guide), so this register contract applies to it. What carries to a PC
  PCI host and what does not is in [facts-outside-registers.md](facts-outside-registers.md#the-da1100-as-a-pci-card-on-the-visual-workstations-host).
- **Register contract.** The registers read from the drivers, with grades, are in [registers.md](registers.md) (source [registers.toml](registers.toml)); the facts that
  are not registers (placement, byte order, board 13 differences, the public Linux driver and the answers for a new driver) are in
  [facts-outside-registers.md](facts-outside-registers.md). The driver is 138 KB and carries ADAT, AES, A/D and D/A engines, a Genlock/"ksync" video clock path and a
  status-DMA path (strings such as `RAD UST not incrementing`, `one-shot status dma failed. Try power cycling the machine.`); the per-routine readings are in [readings/](readings/).

## Common questions

- **Are `0xa4` and `0xac` real on the PCI board (board mode 13), and what do they do?** Both exist on the die: the IRIX header names `0xa4` the clock-generator remainder register (the fraction part of a rational divisor) and `0xac` the select for frequency synthesiser 2 (the same header lists synthesisers 3 to 0 at `0xa8`, `0xac`, `0xb0`, `0xb4`). The driver stores `0xa4` on every board mode, from `rad_set_clockgen` and the rate-update routine; `0xffff` there means remainder 0 over denominator 1, a whole-number divisor, so the model should treat it as a normal clock write, not an unimplemented register (**established** for the stores). On board 13 the driver never stores `0xac` or `0xa8`, only `0xb4` and `0xb0`, so a write to `0xac` from a board-13 guest is unexpected (**established** for the code). What the bits do in hardware is **unknown**; a write of a known divisor followed by a frequency-counter measurement of the synthesiser output on a MediaIO or board-13 card, or a register read-back after the driver's rate writes, would settle it. Detail: [facts-outside-registers.md](facts-outside-registers.md#clock-generator-writes-irix-6530-ip30-rad_ddo).
- **Are the Origin 2000 MediaIO audio inputs analog or digital?** Both are wired. The MediaIO daughtercard (RAD1 board mode 7) carries a TLC320AD58 stereo codec for analog in and out, a CS8412 AES3 receiver, a CS3310 volume control, and the optical ADAT and AES3 connectors. Which jack feeds which RAD1 channel is selected by the guest opening the analog (A/D), AES3 or ADAT input engine; the register start value for the analog engine on mode 7 is `0x05000000`. How the AES3 and ADAT paths split between RAD1, the CS8412 and the codec is **unknown** (no schematic or board capture is held). See [baseio](../baseio/README.md). Capture on the modelled board is a statement about our emulator and is not answered here.
- **Is the RAD board 030-0950-001/-002 the same board as 030-1649-001?** Not established. The board guide's Table 1-2 lists both; -0950 is the early board that is barred from the Onyx 3000 and the 320/540 Visual Workstations, which fits 5 V-only signalling (inferred), while -1649 and -1441 are marked "all platforms". They share the RAD1 driver and the hinv text. Whether -1649 is a respin of -0950 is **unknown**; settled by a photograph of both or the board guide's revision notes.
- **What polarity does genlock sync-present have in register `0x34`?** **Unknown.** The IRIX header names the register `RAD_GPIO_STATUS` (the read side of the general-purpose pins); the register file here calls it `sync_status` on the strength of the driver's status-slot copy only (the QEMU model uses the register file's name). No source shows the polarity. Settled by a read of the register on a MediaIO card with and without a genlock reference.
- **What is the subcode record rate on the MediaIO?** **Unknown.** The AES3 and ADAT subcode channels (types 6 and 7) are driven by the engines' own framing; no source gives a record rate. Settled by a capture of the subcode ring with a known AES3 stream.
- **What are the DA1100's registers, BARs, interrupt and subsystem IDs?** The registers are the RAD1 register file ([registers.md](registers.md)). BAR0 is mapped by the driver as `0x2000` bytes (memory space) and the register file ends at `0x121f`. Interrupt pin and line, class code, and subsystem vendor and device IDs are **unknown**: the IRIX driver never reads config `0x2c` or `0x3c`, imports no interrupt call (completion and position are polled), and no Windows capture is held. Settled by the hardware-ID lines (`PCI\VEN_10A9&DEV_0005&SUBSYS_...`) in the `sgirad` driver's install file, by Windows Device Manager's hardware IDs for a DA1100, or by a configuration-space dump (`0x00` to `0x3f`) of the card on a Visual Workstation, published verbatim; none is held. Full table: [facts-outside-registers.md](facts-outside-registers.md#the-da1100-as-a-pci-card-on-the-visual-workstations-host). Whether the register interface is enough to model the card: yes for the register contract, no for config space, interrupt and the receiver and ADAT paths.

## Used by

- [HAL2, the Indy and Indigo2 audio chip](../hal2/README.md)
- [Audio drivers in IRIX 6.5.30 and 6.5.22](../../software/kernel/audio-drivers.md)
- [Visual Workstation option cards: the SD1100 and DA1100](../../software/visws/option-cards.md)

## Behaviour checklist

This page is about the SGI RAD audio ASIC (PCI `10a9:0005`). The PsiTech RAD1 graphics card in the [psitech repository](https://github.com/jamesbraid/psitech/blob/main/devices/rad1/README.md) is a different part that shares the name, so none of its behaviour carries here.

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md#registers) |
| reset values | Unknown: no source records a register value before the driver's first write, and the driver's own block-reset writes are in [the board-13 startup writes](facts-outside-registers.md#startup-writes-that-differ-from-board-12); would be settled by a register dump of a freshly reset card, which is a physical test needing agreement |
| bring-up sequence | [PCI configuration](facts-outside-registers.md#pci-configuration), [startup values by board mode](facts-outside-registers.md#startup-values-by-board-mode), [board-13 startup writes](facts-outside-registers.md#startup-writes-that-differ-from-board-12) and the probe record above |
| interrupts | [Interrupts and DMA](facts-outside-registers.md#interrupts-and-dma): the shipped drivers connect none and poll |
| DMA and descriptor formats | [channel types](facts-outside-registers.md#the-eight-channel-types), [ring header](facts-outside-registers.md#ring-header-and-pointer-handling), [DMA request](facts-outside-registers.md#dma-request), [status DMA and descriptors](facts-outside-registers.md#status-dma-and-descriptors) and the descriptor registers in [registers.md](registers.md#registers) |
| byte order | [Access and byte order](facts-outside-registers.md#access-and-byte-order) |
| error behaviour | [PCI configuration](facts-outside-registers.md#pci-configuration) (the status bits in a captured dump) and [not settled](facts-outside-registers.md#not-settled); the driver registers a PCI error handler only |
| timing and ordering | [UST on board 13](facts-outside-registers.md#ust-on-board-13), [refill tick](facts-outside-registers.md#refill-tick-in-the-irix-kdsp-framework-ip27-kdsp_dio) and [status DMA](facts-outside-registers.md#status-dma-and-descriptors) |
| revision differences | [board 13 against board 12](facts-outside-registers.md#pci-digital-audio-board-revision-0xd0-board-13) |
| software expectations | [public Linux driver](facts-outside-registers.md#public-linux-driver-2008-posting) and [answers for an NT driver design](facts-outside-registers.md#answers-for-an-nt-audio-driver-design) |
| pixel formats and arithmetic | Not applicable: an audio controller moves samples, not pixels; its rate arithmetic is under algorithms |
| algorithms | [clock generator writes](facts-outside-registers.md#clock-generator-writes-irix-6530-ip30-rad_ddo) |
| errata and driver workarounds | [a write to a descriptor entry while its channel runs](facts-outside-registers.md#a-software-write-to-a-descriptor-ram-entry-while-its-channel-runs) and [answers for an NT driver design](facts-outside-registers.md#answers-for-an-nt-audio-driver-design) |
| board wiring | [placement](facts-outside-registers.md#placement) and [where the card sits](facts-outside-registers.md#where-the-card-sits) |

Checklist: complete
