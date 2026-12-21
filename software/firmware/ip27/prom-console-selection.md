# IP27 CPU PROM: which serial console it picks, and what the node LEDs show while it waits for a key

Also searched as: console selection, `pod_console`, device list "jien", junk UART, ELSC (MSC) UART, IOC3 UART, network console, bring-up port,
blink pattern `0xff`, `0xbf`, `0xb3`, `getc_timeout`, LED flash value, PROM 6.5-base (6.11) against 6.5.30 (6.156).

Ratings follow [AGENTS.md](../../../AGENTS.md). The source is the public IRIX 6.5.7m PROM source; the images are PROM 6.156 (`0x1fc00000`, IRIX 6.5.30
media) and PROM 6.11 (IRIX 6.5 base media, build of 29 April 1998), both unpacked as one segment loaded at `0xc00000001fc00000`. The I/O-board PROM's
console open is in [prom-console-input.md](prom-console-input.md). The monitor's commands are in [prom-pod-monitor.md](prom-pod-monitor.md).

## Choosing the console (`pod_console`, 6.156 `0x1fc57894`, 6.11 `0x1fc0e868`)

The CPU PROM takes a device list of letters and tries them in order until one answers. The first match becomes the PROM's terminal device and the
next steps (`libc_init`, the UART set-up) run on it. Before the loop the terminal is the null device, which accepts and discards everything; if no letter
matches it stays the null device.

| Letter | Device (its name in the PROM's device table) | Probe | 6.5-base (6.11) | 6.5.30 (6.156) |
|---|---|---|---|---|
| `j` | junk-bus UART, "Junk" (the bring-up and manufacturing port) | local master only, and `junkuart_probe` positive | yes | yes |
| `e` | system-controller UART, "MSC" | the controller probe (`elscuart_probe`) positive | yes | yes |
| `i` | IOC3 serial port of the base I/O board, "IOC3" | local master only, base I/O not disabled, and the console search (`get_local_console`) succeeds | yes | yes |
| `n` | network console over the Hub, "Talk" | none: taken when reached | yes (fallback, last in the list) | **no such arm: the letter is skipped** |

The main start-up path passes `jien` (6.156 string at `0x1fc5eec0`, 6.11 at `0x1fcd7220` and `0x1fcd7580`), the early path before a console is known `jen`, and
a failure path `jein`. A node that is not the local master skips `j` and `i`. The device tables are at `0x1fc5d240` (Talk, flash value `0x3f`), `0x1fc5d288`
(Junk, `0x33`), `0x1fc5d2d0` (IOC3) and `0x1fc5d318` (MSC) in 6.11, and Junk, IOC3 and MSC only in 6.156 (`0x1fc74d28`, `0x1fc74d70`, `0x1fc74db8`): the
network-console device is absent from 6.156. The public 6.5.7m source also has no `n` arm.

**Does the 6.11 binary's own console device table have a `0x3f` entry? Yes.** The four device records sit back to back in the 6.11 image (the Talk record at
image offset `0x5d240`); the Talk record carries flash value `0x3f` and a name pointer to the string "Talk" (`0x1fcd7110`). This was read by dumping the table from
the binary, not from the 6.5.7 source. The LEDs therefore alternate `0x80` and `0xbf` while 6.11 listens on the network console. The 6.156 binary has no such record.
Established.

**Does 6.5.30 produce output on any console?** Only if `j`, `e` or `i` answers. If all three probes fail it prints nothing anywhere, because the terminal stays the
null device and there is no `n` arm. A model run that showed no bytes on any of three serial ports for 6.156, against 1,290 bytes on the bring-up (junk) port for
6.11, fits that reading, but it is behaviour of a model, not a hardware observation. The POD monitor that follows uses the same selection
([prom-pod-monitor.md](prom-pod-monitor.md)).

**Answer to "different console, or the same console that is not driven?"** Different, on a machine where `j`, `e` and `i` all fail: 6.5-base falls through to
the network console and prints there; 6.5.30 finds no device, keeps the null device and prints nothing, although it still runs the UART set-up on it. Where
one of `j`, `e` or `i` answers, both versions pick the same device (same probes, same order). Established for the loops and tables (both read in full); that
a particular machine's three probes all fail is not shown by the code.

## What the node LEDs show while the PROM waits for a character (`getc_timeout`, 6.156 `0x1fc1349c`)

The PROM alternates two LED values once a second (blink period 1,000,000 microseconds): the first is `0x80`; the second is
`0x80` exclusive-ored with a per-device flash value, so the device being listened to can be told from the LEDs.

| Console device | Flash value | Second LED value | Rating |
|---|---|---|---|
| Hub UART (simulator build only) | `0x03` | `0x83` | established (source) |
| IOC3 serial | `0x0c` | `0x8c` | established (source) |
| Junk UART | `0x33` | `0xb3` | established (source) |
| System controller (MSC) | `0x3c` | `0xbc` | established (source) |
| Network console (6.5-base only) | `0x3f` | `0xbf` | established (source and 6.11 device table) |

**`0xff` is not any device's pattern.** When a character arrives (the poll returns true) the loop writes `0xff` to the LEDs and then reads the character
(6.156 at `0x1fc13564`; `addiu $4,$0,255` before the LED-set call). So a node showing `0xff` is a node that has just received console input, or the
hold-over from it, whichever device supplied it. It also equals `0x80` against `0x7f`, but `0x7f` is not a flash value of any device. Established for the PROM;
that a model's `0xff` comes from this write is inferred.

The device files also hold their own blocking read loops (`ioc3uart_getc`, `netuart_getc`) that start from `0xc0` instead of `0x80`; the network one alternates
`0xc0` and `0xc0 ^ 0x3f = 0xff`. Nothing in the PROM source calls a device's own blocking read (the terminal code always goes through `getc_timeout`), so that `0xff`
is not reached; if a model's LEDs alternate between `0xc0` and `0xff`, that is where the values would come from (inferred).
