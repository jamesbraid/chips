# Indigo audio: what the DSP block pages leave open

Question. What does the Indigo's audio block (DSP56001, its SRAM, the HPC1 DSP interface and the HAL1 gate array) do where the held
sources stop? The settled parts are on [the audio platform page](../platforms/ip20/audio.md) and [the HAL1 page](../devices/hal1/README.md).

Status: **unknown** for everything below.

- **The IRIX driver's register sequence: answered for boot, open for the command protocol.** The 5.3 `hdsp.o`, the 6.5 `indigo_dd.o` and `dsploader` are held and read
  ([IRIX hdsp driver and dsploader](../platforms/ip20/audio.md#irix-hdsp-driver-and-dsploader)): reset and run through `+0x1b0`, the shared SRAM words, the wait for a handshake word of
  30 or more. Still unknown: the polarity of the CPU interrupt mask (`+0x1a4`, the driver only writes 0), whether the status bits are write-zero-to-clear, the ring-buffer command
  and reply words, and what first calls the 6.5 `dsp_activate`. Route: decode the microcode's command loop, a model run of the 5.3 install with the synthetic "alive" answer.
- **The microcode IRIX loads: held, not decoded.** `hdsp.lod` (identical in 5.3 and 6.5, 6418 words) is read for its first words only. Unknown: the command protocol, its
  register writes to HAL1 beyond the three programs read. Route: a DSP56001 disassembly of the whole file (the 56300 decoder in the shared tooling reads it) cross-checked against the
  public diagnostic's HAL1 comments.
- **HAL1's identity and register meanings.** No data sheet or schematic is held; the part is called Actel by the diagnostics. Unknown: the bit fields
  of the AES control, the receive and transmit rate selectors, the interrupt enable polarity, which registers are readable besides three, what the
  register the PROM clears first is for. Route: the Indigo hardware guide or schematic; the 6.5.7 DSP diagnostic's remaining tests, which were not
  all read (`audiotst.asm` after the analogue tests, `dsp_diag.asm` after the real-time clock test).
- **Which register index is the revision key.** The instruction the DSP executes reads register field 5; the PROM's host loader describes it as
  register 7 of the part. Route: the remaining diagnostic source or a hardware read (a hardware read needs agreement first).
- **The revision value of an IP20 board.** One `hinv` line was found: "Iris Audio Processor: revision 3" on a 4D/35, with the reply that revision 3 is
  fine and revision 2 is not for the digital input (Usenet message-id `310u3v$493@fido.asd.sgi.com`, 1994). That is the same audio family on an R3000
  board, not an IP20 capture. Route: an owner's capture of an R4000 Indigo.
- **How the DSP's address spaces fold onto the host SRAM window, and the peripheral-bus address meaning in a DMA.** The points the code uses are
  established; the P = X and bit-14 swap relation over four 4K ranges is established by the diagnostic's SRAM-map test (read in review); the rule over the
  whole 32K array and the peripheral-bus address meaning stay inferred and unknown. Route: the HPC1 specification.
- **Folded DMA mode, the burst register fields, the counter register, the interrupt configuration and polarity registers.** No held code
  exercises folded mode; the DSP programs store fixed values to the others. Route: the HPC1 specification, not held.
- **What reaches each of the PROM's player calls.** The flag-0 calls (tune 0 at `0xbfc015fc`, tune 1 at three sites, tune 2 at `0xbfc0306c` in 4.0.5D) are
  established; which boot or shutdown path runs each, and under what volume setting, was not traced. Route: trace the callers in the 4.0.5D listing.
- **Interrupt status and enable polarity of HAL1.** Status reads 0 for a pending source and the enable bits are active low, from one public
  diagnostic (inferred). Route: a DSP56001 model running that diagnostic, or the part's documentation.
- **Whether every IP20 board carries the DSP.** A third-party note says boards with the VME option have none; the diagnostics skip the DSP tests
  when the VME-option test passes. Route: that test in the source (`is_v50`).
