# IP22 beeper: a PC-style speaker on the Indigo2's EISA I/O space

What rings the console bell on the Indigo2 (Full House), and what the Indy does instead. Read from the IRIX 6.5.22 IP22 kernel
object `kernel.o` (the `IP22boot` set; sha256 `f41fddca9da2e0888aeef95383ec785fd7c4b4feb63df00a684b2f9ce61e7c80`), the keyboard objects `pckbd.o` (member of `keyboard.a`, sha256 `cac7dc3ad691b6c754139671dd5ef093b295fb914ee14a7d7ed677ecb5f34cc7`) and `pckeyboard.o` (member of `tportpckbd.a`, `237c3bf4c5191201da16791d372a7a91d3536a2f3024c41c27d0acc0db4f6d8c`) as disassembly, from the IP22 5.3 Rev E, IP24 5.3 Rev B10 and IP28 6.2 Rev A PROM images ([prom-images.md](../../software/firmware/prom-images.md)), and from the published MC and IOC2 specifications. Labels as in
[AGENTS.md](../../AGENTS.md); the second rating is the manual-page one (*software expectation* for what IRIX does, *established* for the
address map).

## Where the bell registers are

- **The EISA I/O space is physical `0x00080000` to `0x0008ffff` (established).** The MC's CPU memory map lists "EISA I/O Space" at
  `0x00080000`, 64 KB, with an alias at `0x00090000` (MC specification, section 3.1, printed page 22). The kernel reaches the bell through
  KSEG1 addresses `0xa0080000 + port`, so port `p` is the byte at physical `0x00080000 + p`. *Established.*
- **The ports are the PC-AT numbers (inferred).** The kernel uses ports `0x42`, `0x43` and `0x61`, the numbers of the PC-AT timer's counter 2 data,
  timer control, and the speaker-control byte. No held document lists the Indigo2's EISA system board registers, so the identification with the
  AT's 8254 and port 0x61 rests on the numbers and on how the code uses them. *Inferred.* On the PC layout port `0x61` bit 0 gates counter 2 and
  bit 1 (`0x02`) is the speaker-enable (data) bit, not the gate. The kernel sets bit 0 once at initialisation and sets and clears bit 1 around each
  tone; reading bit 0 as the counter-2 gate is **inferred** from that layout, and so is bit 1 as speaker enable.

## What the kernel does (established)

`kernel.o`, three routines:

| Routine | Address | What it does |
|---|---|---|
| `kbdbell_init` | `0x9a9c` | Returns at once if `is_fullhouse_flag` is zero (an Indy). Otherwise probes the byte at `0xa0080043` with `badaddr` (size 1); if that faults it returns, leaving `bellok` clear. If it answers: clears three bell-queue words, writes `0xb6` to port `0x43`, sets bit 0 of port `0x61`, and sets `bellok` to 1. |
| `pckbd_bell` | `0x9c9c` | Returns 0 when `bellok` is clear or the pitch or the duration is zero. Limits the pitch to 12500 (Hz, by the divisor below). Under `splhi`, queues the request in a ring of 32 entries (`& 0x1f` on the indexes, at `.bss` `0x580`); a request with the same pitch as the last queued entry can be merged into it (a scaled duration is added to that entry, `0x9d4c` to `0x9d78`). If the ring was empty it starts the tone at once. |
| tone start (called from both of the above, `0x9bc8`) | `0x9bc8` | If the pitch differs from the current one: divisor = `0x123428 / pitch` (that is 1,193,000 divided by the pitch), written low byte then high byte to port `0x42`. Then sets bit 1 of port `0x61` (speaker on) and arms a `timeout` of `duration * 100 / 1024` ticks whose callout (`0x9b1c`) clears bit 1 of port `0x61` and starts the next queued request. |
| `silence_bell` | `0x1938` | If `bellok`, clears bit 1 of port `0x61` (`andi 0xfd`). |

- The control byte `0xb6` selects counter 2, low byte then high byte, mode 3, binary count in an 8254-compatible timer (the AT's meaning of the
  number; *inferred*, see above). The tone is therefore a square wave of about 1,193,000 divided by the divisor, which is the requested pitch.
- The keyboard driver reaches this through `kbd_ring_bell` (`pckbd.o`, `0x80`), which passes three fields of the bell request (a 16-bit
  value at +4, the 16-bit pitch at +6 and the 32-bit duration at +8) to `pckbd_bell`. The other keyboard object's `kb_ringbell`
  (`pckeyboard.o`, `0x30c`) is an empty routine. The first field is not used by the paths read.
- Two flags gate everything: the Full House test and the probe of port `0x43`. An Indigo2 with the EISA I/O decode absent would skip the bell
  silently.

## What the PROM does (established unless marked)

The three PROM images carry the same PC-style tone code as the kernel. IP22 5.3 Rev E is described here; the other two match it
at the addresses in the table.

| Step | IP22 5.3 Rev E | IP24 5.3 Rev B10 | IP28 6.2 Rev A |
|---|---|---|---|
| Set-up (once, at start-up) | `0xbfc0b3e4` | `0xbfc0ad64` | `0xbfc0e4c8` to `0xbfc0e5a4` |
| Tone (called per bell) | `0xbfc0ca74` | `0xbfc0c44c` | `0xbfc0f538` |

- **Set-up runs only on a Full House board.** It calls a test that returns `(word at 0x1fbd9858 & 1) == 1` (`0xbfc0b6f4`; IP24
  `0xbfc0afe4`) and returns at once when it is false. That word is the IOC2 system-ID register; bit 0 is 1 for Full House and 0 for Guinness
  (IOC2 specification, SYSTEM ID REGISTER, printed p. 17). The kernel makes the same test (`getsysid` in `kernel.o`, `0x34f0`). **Established.**
- On a Full House board, IP22 first probes port `0x43` (physical `0x00080043`) with a one-byte no-fault read (`0xbfc36d40`). A ROM constant at image offset `0x5d970`
  (value 1) selects a variant that, around the probe, sets `CPUCTRL0.dog` (watchdog enable), clears `DOGC` and writes `CTRLD` (the refresh preload) as one eighth of its old
  value, then restores both (`0xbfc0b40c` to `0xbfc0b474`; register names from the [MC page](../../devices/mc/README.md)). Why is **unknown**; guarding a probe that can hang is a guess.
  IP24 has no such variant and probes at once. If the probe answers it writes `0xb6` to port `0x43`, clears bit 1 and sets bit 0 of port `0x61`, writes `0x93`
  then `0x02` to port `0x42` (divisor `0x0293` = 659, a tone of about 1810 Hz on the AT's 1.193182 MHz timer clock), and sets a RAM flag at `0xa8740db4`
  (stored at IP22 `0xbfc0b4f0`, IP24 `0xbfc0ade0`). The flag stays 0 on an Indy, so the tone routine does nothing there. The tone divisor is the same constant in IP28
  (`0xbfc0e574` to `0xbfc0e594`).
- **The tone routine** (IP22 `0xbfc0ca74`) returns if the flag is 0. Otherwise it reads port `0x61`, sets bit 1 (speaker on), waits `0xc350` (50000) units with the
  PROM's delay routine (`0xbfc0f118`), and writes the saved byte back (bit 1 clear again). The unit is probably microseconds, which makes the bell about
  50 ms. **Inferred.**
- IP22 calls the tone routine from `0xbfc137f4`, `0xbfc25840`, `0xbfc3544c`, `0xbfc4a894` and `0xbfc4a8bc`. They sit in console and keyboard paths; what
  each one signals was not read. **Unknown.**
- **The kernel also programs this timer for EISA refresh (established).** `eisa_refresh_on` and `eisa_refresh_off` (`eisa.o` `0x1d8` and `0x1f4`) write `0x74` or `0x78` to port `0x43` and `0x12` to port `0x41`:
  counter 1, low and high byte, a count of 18, the AT's DRAM refresh setting. That fits an 8254-compatible timer at ports `0x40` to `0x43`, which supports reading
  ports `0x42` and `0x43` as counter 2 and the control byte (**inferred**; no document names the part).

## The Indy: no speaker, a HAL2 tune in one PROM

- **No bell register (established for the documents).** The IOC2 specification (`Guinness`, printed pp. 3 to 18, 22) lists a serial controller, a
  parallel port, a keyboard and mouse controller, an 8254 timer, the INT3 interrupt controller and miscellaneous registers (general control and select, front panel
  and volume buttons, system ID, read, DMA select, reset, write). Its 8254 timer feeds only the two timer interrupts and counter 2 clocks the others; no
  output drives a speaker. The words "speaker", "beep", "bell" and "tone" do not occur in the held text. The Indy has no EISA ("Guinness has no EISA capability", printed p. 22).
- **IRIX's kernel bell path is off on an Indy (established for these two routines).** `kbdbell_init` returns on the Full House test; `kb_ringbell` in the PS/2 keyboard object is an empty
  routine (`pckeyboard.o` `0x30c`: `jr ra`, `nop`), so it sends the keyboard nothing. `htport.o` and `pckm.o` also import these symbols, and which keyboard object an IP22 kernel links is not established. A symbol search of every `IP22boot` object finds bell
  routines only in the keyboard objects, `kernel.o`, and by name (not read) `sm_ring_bell` and `sb_ring_bell` in the Magellan and Spaceball input drivers and `ppp_beep` and `sl_beep` in the PPP and SLIP line drivers.
  So the kernel's console bell is silent on an Indy. What the X server or the audio library do for an Indy bell is outside the objects held: **unknown**.
- **The PROM's tone code is skipped on an Indy (established, above).** The one sound the Indy PROM makes is the **startup tune**. IP24 5.3 Rev B10
  has a player (`0xbfc030b4`, argument 0, 1 or 2 = tune number) and a hidden monitor command `.play N` (table entry at image offset `0x55794`, handler `0xbfc13320`).
  The player decodes IMA ADPCM (the 16-entry step-index table at image offset `0x55914` and the 89-entry step table `7` to `32767` at `0x55954`, both read),
  builds PBUS DMA descriptors (`0xbfc02ff4`) and starts HAL2 audio output (`0xbfc02d60` writes `0x18` to `isr` at `0x1fbd8010` and loads indirect registers
  through `iar` `0x1fbd8030` and `idr0` `0x1fbd8040`; see [HAL2](../../devices/hal2/README.md)). It is called at start-up with tune 0 (`0xbfc02180`) and with tune 1 or 2 from
  `0xbfc005fc`, `0xbfc025dc`, `0xbfc0262c`, `0xbfc02704` and `0xbfc048fc`. **Established** for the decode and the HAL2 path; which event selects which tune is **unknown**.
  So the only sound path the held Indy software uses is HAL2 audio output with DMA; a speaker-style register write has no Indy counterpart (**inferred** from the absence).
- IP22 5.3 Rev E and IP28 6.2 Rev A have the same HAL2 reset routine (IP22 `0xbfc02ffc`) but neither image holds the ADPCM tables: they do not need them. The Indigo2 and IP28 PROM builds link the synthesised player, a plucked-string model driven by a table of voice rows, not a stored sample, so the absence of the tables only says it is not the Indy's sampled player. The IP22 string "Playing startup tune." (image offset `0x52c28`) is printed just before the player is called, once the early cache diagnostic has passed (IRIX 6.5.7 PROM source; software expectation). The whole player, its conditions and its tables are on [boot-chime.md](boot-chime.md). Whether the Rev E image calls the player is not established: a flat search for the string's reference found none, and that search may have missed it.

## Open

- Whether the Indigo2's EISA controller really implements an 8254 counter 2 and a port `0x61` speaker gate as the PC-AT does, or something
  that only matches these numbers. The refresh code above makes the timer reading likelier, not certain. Routes tried: the MC specification (no EISA system registers), Linux `ip22-eisa.c` (only the interrupt unit
  and slot probes), the kernel object above. **Unknown** beyond the inference.
