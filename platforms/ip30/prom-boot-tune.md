# IP30 PROM 6.5 Rev 4.17: the boot tune and the one read that checks it

What the Octane PROM does to the RAD audio chip at power-on, in what order, and why a single read of one register ends the
story. Labels as in [AGENTS.md](../../AGENTS.md). Image: `SGI Version 6.5 Rev 4.17 IP30 Jan 20, 2004` (sha256 `ee4722ca...a49972`,
the Rev 4.17 image in `root/firmware/IP30prom.bin`, which also holds a Rev 4.9 banner at `0x190f8`; the page does not show why 4.17 is the image read, and the 4.9 image was not read here); addresses are physical, file offset plus `0x1fc00000`. Nothing was run and no real
Octane was read. Register meanings are on the [RAD1 page](../../devices/rad1/README.md).

## Order of work (established, read in full)

Boot path `0x1fc32d20` to `0x1fc32da4`:

1. **Play tune 0** (the argument is set in the delay slot of the call). The routine reads the PCI identity of the RAD once and
   caches it, reads the `volume` and `boottune` settings, programs the chip (table below), decodes a 4-bit stored tune into a RAM
   buffer, writes the buffer back from the cache and sets `0x58` bit 0. It returns at once; its only waits are the 1 ms and 10 ms
   delays in the table.
2. **Run the power-on diagnostics** (`0x1fc37364` to `0x1fc378e0`), in this order: graphics; the console banner and output set-up
   (before graphics when `console` starts with `d`); the memory-bank check; the identity chips (skipped when `nicok` exists);
   SCSI controller 0; SCSI controller 1; the Ethernet test; keyboard and mouse; a pass over crossbar ports 15 down to 8 (15 and 8
   configured only, the other six probed when their link is up, `0x1fc37538` to `0x1fc375b4`). The failure lines follow.
3. **Read the `fastfan` setting** and write the fan control byte. That store sits in the delay slot of the call in step 4
   (`sb` at `0x1fc32d90`, call at `0x1fc32d8c`).
4. **Check the tune once** (`0x1fc34dac`): read register `0x58` (`lw` at `0x1fc35494`), treat bit 0 set as failure (return -1,
   `0x1fc354b4`), write `0x88 = 2` whatever it read. On failure print "Boottune on RAD Audio Processor *FAILED*" and "Check or replace:
   System board (IP30)" (strings `0x1fc93078`, `0x1fc930b0`) and set a failure bit in the diagnostic result (`0x1fc32d9c`).

There is no loop and no delay before that read; the argument 6000 the caller passes (`0x1fc34dd4`) is never read by the routine.
So the time from the start to the check is the sum of the diagnostics' durations. That the PROM's authors relied on the diagnostics
outlasting the tune, and that SCSI dominates (the SCSI diagnostic, not the tune routine, waits 500,000 units of 0.96 microseconds, about 0.48 s, up to ten
times, about 4.8 s in all, with no disk on controller 0: `0x7a120` passed at `0x1fc38814`, the loop bound 10 at `0x1fc38804`; the unit is 12 HEART ticks, `0x1fc392ec`), are **inferred**. The real elapsed time is **unknown**.

## Register sequence of the play routine (established; the step 1 stores `0x7c`, `0x70`, `0x80`, `0x78` and `0x74` are at `0x1fc35338` to `0x1fc35360`, the rest at `0x1fc3536c` to `0x1fc35474`; all aligned 32-bit stores to BAR0)

| Step | Store | Note |
|---|---|---|
| 1 | PCI command `0x6`, `0x7c` (four gain bytes; `0xc0` at volume 80), `0x70 = 0x480`, `0x80 = 0xfffffffe`, `0x78 = 0x00fac688`, `0x74 = 0x08000010` | setup |
| 2 | `0x80 = 0xffffcbfc` (`0x1fc353a0`), `0xa4 = 0xffff` (`0x1fc353a8`) | releases reset bits |
| 3 | `0x58 = 0x40000000` (`0x1fc353b4`) | idle, bit 30 set |
| 4 | `0xa0 = 0x40000405` (`0x1fc353c0`) | generator load (divisor 6) |
| 5 | `0xac = 1` (delay slot of the next call, `0x1fc353cc`) | master select, straight after the load |
| 6 | delay 1000 (1 ms) | |
| 7 | `0x80 = 0xffff8bfc` (`0x1fc353dc`) | clears reset bit 14 |
| 8 | helper `0x1fc35218` (writes `0x8c = 2` and `0x4c = 0x00300000`), then delay 10000 (10 ms) | effect unknown |
| 9 | `0x524 = 0`, `0x4f8` = buffer PCI address, `0x4fc` = control word | the ring |
| 10 | `0x88 = 3` (helper `0x1fc351c8`, which writes only this) | effect unknown |
| 11 | `0x58 = 0x40000001` (`0x1fc35474`) | start |

The control word is `(-(count >> 5) << 7) & ~0x78 | 4`; tune 0 gives `0xfff73404`. Bits 31:7 as a negated length in 128-byte
units and bits 6:3 as a descriptor index follow the IRIX 6.5.30 driver's and the public Linux driver's words (**inferred**; bit 2
is set by neither driver and its meaning is not stated by any held source). The PROM never writes `0x5c`, never reads a position
register and never writes the descriptor RAM.

## What the model-facing readings rest on

- **`0x58` bit 0 is what the PROM tests, and set means failure** (established). That hardware clears bit 0 at the end of a pass whose
  control word has bit 2 set is **inferred**: the failure text makes sense only if the bit stays set while a transfer runs or
  hangs. The alternative, that bit 0 is a start strobe that reads back clear at once while the ring keeps running, fits the same code
  and is **unknown** until `0x58` is read on real hardware during the tune.
- **Descriptor links.** IRIX 6.5.30 names descriptor entry 1 and the public Linux driver entry 7, each filling the entry it names
  with its own working descriptor, which is a self-linked ring under the link reading (**inferred**; both drivers depend on it).
  The PROM sets bit 2 with index 0 and programs no entry. A link to an entry nobody programmed is **unknown**; no shipped software
  does it.
- **Generator and rate.** The PROM loads generator 2 only and writes `0x58` with bit 30; generator 2 for bit 30 is **inferred**
  from the Linux driver's pairing of its output controls with generators. With divisor 6 on the 192 kHz master the rate is 32000 Hz
  (**inferred** from the Linux register layout). A model that applies `0xa0` before `0xac` computes a different rate until the
  select is written.
- **`0x88`, `0x8c` and `0x4c`.** The values and their order are established (`0x8c` is 2 and `0x4c` is `0x00300000`, both written by helper `0x1fc35218` before the 10 ms delay; `0x88` is 3 before the start and 2 after the check);
  Linux's header names `0x88` general-purpose I/O 1. What they do to the audio path is **unknown**. The IRIX board-12 start writes
  the same values ([RAD1 facts](../../devices/rad1/facts-outside-registers.md)).
- **When the tune is skipped.** The PROM reads the PCI identity of device 3 function 0 and plays only on vendor `0x10a9`, device
  `0x0005`; it also skips it when `volume` or `boottune` is zero. No failure message appears in those cases.

Open: whether the tune is audible on a real Octane and its real duration (the pass is 72,064 frames, 2.252 s at 32 kHz if the rate
is right); a timed console capture from start of tune to the end of diagnostics would settle the check's timing.
