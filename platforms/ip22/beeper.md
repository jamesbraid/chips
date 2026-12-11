# IP22 beeper: a PC-style speaker on the Indigo2's EISA I/O space

What rings the keyboard bell on the Indigo2 (Full House) and why the Indy has no equivalent register. Read from the IRIX 6.5.22 IP22 kernel
object `kernel.o` (the `IP22boot` set; sha256 `f41fddca9da2e0888aeef95383ec785fd7c4b4feb63df00a684b2f9ce61e7c80`), the keyboard objects `pckbd.o` (member of `keyboard.a`, sha256 `cac7dc3ad691b6c754139671dd5ef093b295fb914ee14a7d7ed677ecb5f34cc7`) and `pckeyboard.o` (member of `tportpckbd.a`, `237c3bf4c5191201da16791d372a7a91d3536a2f3024c41c27d0acc0db4f6d8c`) as disassembly, and from the published MC and IOC2 specifications. Labels as in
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

## The Indy has no such register in its documents

- **Indy (Guinness) has no EISA.** The IOC2 specification says "Guinness has no EISA capability" (printed page 22) and lists its
  miscellaneous registers: general control and select, front panel, system ID, read, DMA select, reset and write. None is a speaker or bell
  register, and the words "speaker", "beep", "bell" and "tone" do not occur in the held text. *Established* for the document.
- The IRIX kernel does not ring a keyboard bell on an Indy by this path (`kbdbell_init` returns on the Full House test). What an Indy does for
  its bell is **unknown**: no register read so far produces a tone, and the PROM's console bell on an Indy was not traced (see
  [prom-console-input.md](prom-console-input.md)). Routes tried: the IOC2 specification, the kernel object above, Linux, NetBSD and OpenBSD
  searches for an IP22 beeper (no driver rings one).

## Open

- Whether the Indigo2's EISA controller really implements an 8254 counter 2 and a port `0x61` speaker gate as the PC-AT does, or something
  that only matches these numbers. Routes tried: the MC specification (no EISA system registers), Linux `ip22-eisa.c` (only the interrupt unit
  and slot probes), the kernel object above. **Unknown** beyond the inference.
