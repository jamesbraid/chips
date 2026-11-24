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

[software now] What source values 0 to 7 mean for ports E and F, the audio sync pair, the graphics back end and the fifth output,
and how genlock on the reference jack uses them (`ChangeSyncSource`, `SetConfigGenlock` in `sgival.dll`). Next: read those two
functions and the 540 SD1100 path.

## 5. Which channel carries which jack, and the board-presence rule

[software now] The jack-to-channel binding in `sgival.dll` (`JackToOutputPortSource`, `SetOutputPort`, `valOpenPath`) and which
firmware bit `sgijack.sys` tests (adapter 3 of the ARC "SGI REV INFO" entry). Whether the analogue decoder and encoder are
fitted to every machine or only some.

## 6. I2C master behaviour

[missing source] The bit meanings of the command and status word at `+0x10`, from the polling code only; timeouts and the clock
rate. Next: the specification, or a firmware that uses the master.
