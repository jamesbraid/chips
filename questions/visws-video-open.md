# SGI Visual Workstation 320 and 540: video input and output open questions

Open points from [software/visws/video-io.md](../software/visws/video-io.md) and [option-cards.md](../software/visws/option-cards.md). No Lithium specification is held; the evidence is
`sgilivid.sys`, `sgijack.sys`, `sgival.dll`, `sgicolor.dll` and `viddiag.exe` of the Digital Media 5.2.2 packs with their symbol files, the Audio/Video User's Guide and the SD1100 and DA1100 guides.
Items 2, 4 and 5 were reworked on 2026-11-29; what they still lack names the document or binary that would settle it.

## 1. Which chip decodes the video windows

[missing source] The four windows, the sync word and the control pairs are Lithium's by name and shared counters only (inferred): the driver is built from an object named `lithium`, and the channels
share the audio engine's counter array. The Linux 2.4 tree's own overview gives the frame-buffer-to-video-connector DMA to Arsenic, so Arsenic and Cobalt are not excluded as the decoder. A raw byte search of the 1.1005 flash image finds no operand for the window addresses, but the main module is stored packed (even its identifier strings are absent from the raw file), so that search proves nothing; the extracted module has not been searched for them.
Next: the Lithium or Arsenic specification, or a Cobalt decode-register read on a real machine.

## 2. Pixel format numbers, scaling and the pixel clock

[partly answered 2026-11-29] The format table is in [video-io.md](../software/visws/video-io.md#pixel-formats): sizes for all eleven; 0 (8-bit RGBA), 2 (BGRA), 4 (8-bit 4:2:2) and 7 (10-bit 4:2:2) identified; 3, 5, 6, 9 and 10 given a family; 1 and 8 unknown.
The ten-bit packing, the YCbCr matrices, the blank black and the box-filter scaling the diagnostic demands are recorded as software expectations. The pixel rate of 13.5 MHz is inferred: the guide says 27 MHz sampling with 720 luma of 1440 samples per line (p. 64), and the driver's 858 x 525 and 864 x 625 defaults give the standard frame rates at that rate.
Open: the library's enumerator names for the packing codes `0x28`, `0x50`, `0x1b`, `0x8c`, `0xb4`, `0xa0` and `0xd2`; what the ten-bit byte-order bit swaps; the hardware's own matrices and filter kernels; the clock source inside the ASIC.
Next: the Digital Media SDK for Windows headers or documentation (the enumerator list), or `sgicolor.dll` conversion routines matched code by code.

## 3. Status bit meanings and when the interrupt line drops

[missing source] The driver numbers each error bit (messages 4 to 19) without naming the condition; whether reading the status register clears it is inferred from the absence of a write. `sgival.dll` hands the driver's message numbers to applications unchanged
(`valReceiveMessage` `0x6006aa28`), and no shipped text names a message above 3 (1 transfer complete, 2 aborted). Next: the specification, a driver build with message strings, or the SDK header that names the messages.

## 4. Source numbering of the sync word

[partly answered 2026-11-29] The jack tables are decoded in [video-io.md](../software/visws/video-io.md#sync-sources-and-genlock-from-the-library): port codes 4 and 5 are output channel 1 (program, alpha) and 6 and 7 output channel 2; port E carries composite, S-video and SDI 1 out, port F SDI 2 out;
genlock source numbers 0 to 5; the genlock delay is the panel value minus 10 (reference lock) or 15; the input source field is 2 analogue, 0 SDI 1, 1 SDI 2, with 3 inferred as an output loopback. Open: what the hardware does with source 7 and the
codes 4 to 7, the lock behaviour itself, the meaning of the loopback-source bits, and the PAL half-line behaviour. Next: the Lithium specification, or a model run that counts which source each group follows.

## 5. Which channel carries which jack, and the board-presence rule

[answered for the software 2026-11-29] The jack-to-channel binding is the `_jnJackToChannel` table in `sgival.dll`, tabulated in [option-cards.md](../software/visws/option-cards.md). The option board's presence rule is a successful read of the I2C expander byte, or the cached byte `0x02` when the driver has no analogue
hardware or `ForceOptionBoard` is set. The analogue chips' presence is a non-zero dword in the fourth child of the firmware's `SGI REV INFO` node (not a bit, and not top-level adapter 3; the path is inferred for the NT 4.0 build), a zero local flag in that build, plus a BIOS date later than 16 September 1998
([analog-video-option.md](../software/visws/analog-video-option.md#presence-and-load)). Open: that the fourth child is `COBALT I/O` (child creation order untraced), and whether any machine lacks the analogue chips.
Next: the `Configuration Data` of `...\SGI REV INFO\MultifunctionAdapter\3` from a 320 and a 540.

## 6. I2C master behaviour

[missing source] The bit meanings of the command and status word at `+0x10`, from the polling code only; timeouts and the clock rate. Whether the firmware uses the master is untested (the extracted PROM module has not been searched for `0xff005000`; a raw search of the packed flash image is not a valid negative).
Next: the specification, or a search of the extracted firmware module.

## 7. SD1100 hardware

[missing source] The SDI receiver, serialiser and genlock parts; the connector's signals; what a fitted card's expander byte is; whether the expander sits on the card. A 1080-pixel third-party photograph of board 030-1337 shows four square ICs whose markings cannot be read.
Next: a sharper photograph or the board, the SD1100 service guide or schematic, or the `SD1100\Version` registry value and an expander read from a 540 with the card.

## 8. DA1100 Windows identity and signals

[missing source] The DA1100 is SGI's PCI Digital Audio Board (assembly 030-1441-001, board guide 007-3502-003 Table 1-2) with a RAD1 (photograph and the "RADICAL" silkscreen; [option-cards.md](../software/visws/option-cards.md#da1100-identity)), so the register file is [devices/rad1](../devices/rad1/README.md); [what carries to the Visual Workstation's PCI host](../devices/rad1/facts-outside-registers.md#the-da1100-as-a-pci-card-on-the-visual-workstations-host) is recorded there. Open: the PCI revision, subsystem ids, class code, BAR size and interrupt pin as the Windows driver sees them,
whether the six-pin header is the board guide's feature connector, how the CS8412 and the optical-jack choice reach RAD1, what `sgirad.sys` writes that IRIX does not, and the sync header and K-Sync signals. Next: `oemsetup.inf` and `sgirad.sys` from the Digital Audio Installation CD, a PCI configuration dump of a card, or the board schematic.
