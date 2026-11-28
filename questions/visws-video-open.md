# SGI Visual Workstation 320 and 540: video input and output open questions

Open points from [software/visws/video-io.md](../software/visws/video-io.md). No Lithium specification is held; the evidence is
`sgilivid.sys`, `sgijack.sys` and `sgival.dll` 5.2.2 with their symbol files.

## 1. Which chip decodes the video windows

[missing source] The four windows, the sync word and the control pairs are Lithium's by name and shared counters only (inferred).
Next: the Lithium specification, or a PROM or Linux access trace that shows the windows decoded on a real machine.

## 2. Pixel format numbers, scaling and the pixel clock

[software now] Formats 0 to 10 and their byte sizes are known (`GetPixelSize`); which is RGB, which 4:2:2, and the ten-bit packing
are held in `sgival.dll` (`TranslateOutControlToLi`, `0x60069700` region) and `sgilivfw.dll`. The channel's pixel clock (13.5 MHz
assumed from the 858-clock line) is named nowhere. Next: read the translate routines and the Video for Windows format table.

## 3. Status bit meanings and when the interrupt line drops

[missing source] The driver numbers each error bit (messages 4 to 19) without naming the condition; whether reading the status
register clears it is inferred from the absence of a write. Next: the specification, or a driver build with message strings.

## 4. Source numbering of the sync word

[software now, partly answered] The per-jack source tables `sgival.dll` feeds `ChangeSyncSource` and `SetConfigGenlock` are tabulated in
[option-cards.md](../software/visws/option-cards.md#what-the-shipped-software-does-digital-media-software-522-nt-40): 1 and 2 are the SDI inputs, 3 the analogue decoder, 4 the
reference input, 5 and 6 the two output channels (inferred from use). Open: what the hardware does with source 7 and with the port E and F codes 4 to 7, and whether
the sync word's group fields line up with those names. Next: a model run that counts which sync source each group follows, or the Lithium specification.

## 5. Which channel carries which jack, and the board-presence rule

[partly answered] The jack-to-channel binding is the `_jnJackToChannel` table in `sgival.dll`, tabulated in
[option-cards.md](../software/visws/option-cards.md): every input jack feeds the first input channel and the outputs split over the two output channels. The
option board's presence rule is a successful read of the I2C expander byte (`ProbeForDigitalOptionBoard`). Open: which firmware bit `sgijack.sys` tests (adapter 3 of the ARC
"SGI REV INFO" entry) and whether the analogue decoder and encoder are fitted to every machine or only some.

## 6. I2C master behaviour

[missing source] The bit meanings of the command and status word at `+0x10`, from the polling code only; timeouts and the clock
rate. Next: the specification, or a firmware that uses the master.
