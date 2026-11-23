# Indigo audio: what the DSP block pages leave open

Question. What does the Indigo's audio block (DSP56001, its SRAM, the HPC1 DSP interface and the HAL1 gate array) do where the held
sources stop? The settled parts are on [the audio platform page](../platforms/ip20/audio.md) and [the HAL1 page](../devices/hal1/README.md).

Status: **unknown** for everything below.

- **The IRIX driver's own register sequence.** `hdsp.o`, the object that attaches the DSP, is not held for IP20 in any release; the held `kdsp.a` is
  the device-independent framework with no register access. Unknown: the probe, the reset and release order, how microcode reaches the DSP, which
  interrupt bits it enables and how it clears them, what makes attach fail. Route: an IP20 or IP12 kernel directory of IRIX 5.3, 6.2 or an
  IP20-capable 6.5 release; or a model run of the 6.5 miniroot once the PROM-level model exists.
- **The microcode IRIX loads.** Named `hdsp.lod` in 1990s posts and loaded by a userland tool; not held. Unknown: the 6.5 file name, the command
  protocol, the register writes it makes to HAL1 beyond the three programs read. Route: the dmedia audio packages of an IRIX 5.x or 6.x install
  (search them by file name), then a DSP56001 disassembler (none held).
- **HAL1's identity and register meanings.** No data sheet or schematic is held; the part is called Actel by the diagnostics. Unknown: the bit fields
  of the AES control, the receive and transmit rate selectors, the interrupt enable polarity, which registers are readable besides three, what the
  register the PROM clears first is for. Route: the Indigo hardware guide or schematic; the 6.5.7 DSP diagnostic's remaining tests, which were not
  all read (`audiotst.asm` after the analogue tests, `dsp_diag.asm` after the real-time clock test).
- **Which register index is the revision key.** The instruction the DSP executes reads register field 5; the PROM's host loader describes it as
  register 7 of the part. Route: the remaining diagnostic source or a hardware read (a hardware read needs agreement first).
- **The revision value of any shipped board.** No `hinv` capture of an Indigo was found for "Iris Audio Processor: revision N". Route: an owner's capture;
  a Usenet or archive search by the exact phrase (one search done, no Indigo hit).
- **How the DSP's address spaces fold onto the host SRAM window, and the peripheral-bus address meaning in a DMA.** The points the code uses are
  established; the general rule is inferred; the diagnostic's SRAM-map test was not read. Route: read that test in `dsp_diag.asm`.
- **Folded DMA mode, the burst register fields, the counter register, the interrupt configuration and polarity registers.** No held code
  exercises folded mode; the DSP programs store fixed values to the others. Route: the HPC1 specification, not held.
- **Whether the PROM plays the chime and when.** The probe form is established; the form with sound is read in the source only. Route: trace the
  PROM's second audio call in the 4.0.5D listing.
- **Whether every IP20 board carries the DSP.** A third-party note says boards with the VME option have none; the diagnostics skip the DSP tests
  when the VME-option test passes. Route: that test in the source (`is_v50`).
