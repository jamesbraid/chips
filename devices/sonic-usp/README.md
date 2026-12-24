# Sonic USP: DSP program memory

Also known as: Sonic Solutions USP (Ultra Sonic Processor), the Discreet Stream audio board on Octane and Onyx2, `sonic_USP_`, PCI `1263:00c9`. It carries four
DSP56001-family DSPs. This page covers their program memory; the rest of the board is in the stonewire repository (`devices/sonic-usp`).
Labels as in [AGENTS.md](../../AGENTS.md). "Established" here means the shipped software requires or does it; no board was read.

Binaries are the Smoke 4.0.3 IP30 libraries: the board library `libsonic_ssp_IRIX_6.5_ip30.so` (sha256
`ac1c571692b38b62a21883da25e4a3e402e3190426d778fea21e3d58183ce3ef`) and the DSP images in the Macintosh resource fork at file offset `0x45f60` of
`libsonic_libresource_IRIX_6.5_ip30.so` (sha256 `02e817a49af4c0c2344596ef589c7348446e3532d6dadb45b5d8bdd762a1993c`). Image addresses are DSP addresses.

## Which program addresses must be RAM

| Addresses | Fact | Label | Source |
|---|---|---|---|
| `P:0x3040` to `P:0x3371` | External RAM in each DSP. The second-stage monitor `lmonLSP` (818 words, plus a reset vector at `P:0x0000`) is loaded and run here. | established | `lmonLSP.lnk` segments; `buildDSP` `0x5ffc1d88` |
| `P:0x4000` to `P:0xbfbe` | The diagnostic and final programs' segments reach this far. | established | the images' segment lists (highest: `mon_3_p0.lnk`, `P:0xbf7f` to `P:0xbfbe`) |
| `P:0x0200` to `P:0x303f`, `P:0x3372` to `P:0x3fff`, `P:0xc000` up | No shipped image loads code here. Whether RAM answers is not known. A schematic or the SRAM chip markings would settle it. | unknown | all 24 images |
| `P:0x4000` to `P:0xbfff` | The same cells as `Y:` (and so `X:`) at these addresses: in three final programs the initialised `Y:` segment starts at the word after the last `P:` segment (`0xbe73`, `0xbe88`, `0xbecc`). The diagnostic below requires `X:` and `Y:` to be one memory here. | inferred | `mon_4_p0.lnk`, `mon_4_8ch_p0.lnk`, `mon_4_8ch_ip_p0.lnk` |
| `P:` below `0x4000` | Which `X:` or `Y:` cells it shares, if any. No shipped program reads it as data. | unknown | schematic |

The data side, from the first diagnostic program `diag.lnk` (all established as requirements): a 32768-word random pattern written to `X:0x4000` to
`X:0xbfff` must read back from both `X:` and `Y:` (`P:0x0140` to `P:0x0183`); `X:` and `Y:` hold different words at `0x3000` to `0x3fff`; and at
`a` = `0x0800`, `0x1800`, `0x2800`, `0x3800`, `X:a` reads what is at `X:a+0x8000` and `Y:a` what is at `a+0x4000` (`P:0x00ab` to `P:0x00e0`).

## The load at `P:0x3040`

It is not a memory test: nothing compares or checksums these words. **Established.**

1. Diagnostic phase 5 loads `minimon.lnk`, a monitor in on-chip `P:0x0000` to `P:0x01d1`, through the host bootstrap (`0x5ffc186c`).
2. `buildDSP` calls `rezLoadDspProgAll` (`0x5ffc6ed0`) with the third name in the library's image directory, `lmonLSP.lnk`. It writes every word of every
   segment with the monitor's memory-move command (`0x5ffc71ec`), then soft-resets the DSPs (`0x5ffc73b8`).
3. The reset vector now at `P:0x0000` jumps to `P:0x32db`. The start-up code copies 64 words from `P:0x3332` to `P:0x3371` onto the vector table at
   `P:0x0000` (`P:0x331b` to `P:0x3326`), sets the host control register to 5 (`P:0x3327`) and waits in a loop at `P:0x3040`.

A DSP without RAM there executes whatever the empty addresses read and never answers.

## What `getBBLinkage` needs

`setUpBBLinkage` (`0x5ffbdfc0`) runs next, and its USP routine is at `0x5ffbd980`. It uses no request word and no host flag, only the monitor's memory
moves, so `lmonLSP` must be running and take host command `0x13`. Its data at `X:` and `Y:0x3000` to `0x3030` must be RAM. **Established.**

It writes port C and the serial port registers, then writes a value to `X:0xffef` on some DSPs and reads `X:0xffef` on all four to work out which DSP is
wired to which. A value that matches nothing is not an error; only a failed host command or a failed read is (`0x5ffbdcf8`, `0x5ffbdde8`, success at
`0x5ffbddc4`). **Established.**

The first write is to `X:0xffe4`; if it fails the library prints `Processor %d dead entering getBBLinkage` (`0x5ffbda80`). Error -550 is the wait to send
the data word, the third of the command (`IwriteDspMem`, `0x5ff90cc0`). That fits a DSP that has stopped reading its host port, which still has room for
the first two words (**inferred**).
