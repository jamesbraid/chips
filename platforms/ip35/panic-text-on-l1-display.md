# Where IRIX and the IP35 PROM put fatal-error text: the console and the L1 front-panel display

Question. On an IP35 machine with a PIC (Origin 350, Onyx 350, Tezro), where does a stop (panic or NMI) message go besides the console, and what does the stock PROM
send to the controller's display on an error? The answer is for a host that wants to show a stop message the way IRIX does.

Method: `objdump -dr` of the IRIX 6.5.30 IP35 `kernel.o` (sha256 `2e847fdcadfdb958f84acf54ac91325980a0bfcce282f89b6df70da1043b47c4`; offsets are into `.text`) and of the IP35 PROM 6.210 outer segment (unpacked
sha256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`, address = `0x1fc00000` plus the offset); the L1 request table in the sysco repository.
Nothing was run. The text of the console output itself is an ordinary kernel print and was not traced.

## What the kernel sends (established for the code, inferred for the strings' decode)

- `set_leds` (`kernel.o` `0x24748`, the body of the `setled` system call at `0x248a8`) stores its argument, then branches on the board class (bits 15:12 of the word at
  `0x9000000014000000`, `0x2478c` to `0x24794`).
  - Class `0x4000` (Fuel): LED requests only (`elsc_led_set` with `0x201`, `0x102` or `0x101`, `0x24818` to `0x24868`). No display text.
  - Any other class: it calls `get_chimera_type`. For a return value of **3** (`0x247ac` to `0x247b0`; **inferred** to be the tower workstation: `get_chimera_type` is an unresolved relocation in this relocatable object and no linked IP35 kernel is held, so what it returns for which product is not read here) and a nonzero argument it sets LED code `0x102` (`0x247cc`) and then calls
    `elsc_display_mesg` (`0x247ec` or `0x2484c`) with one of two strings that sit 16 bytes apart in `.rodata`: `System NMI'd` when the kernel's `nmied` flag is set,
    `System Panic` when it is clear. With a zero argument it sets LED code `0x200` and displays nothing (`0x2488c`). **For every other chimera type (the Origin 350 reports L1 letter `7`, the Onyx 350 graphics blade `8`; the PROM maps them to chimera types 1 and 2, the Tezro's `9` to 3) the function returns after reading the type: no LED and no display text.**
  - The two strings were found by decoding the global-pointer-relative load at `0x247f0` against `.srdata` (offset `0x3b0`, a pointer into `.rodata`). **Inferred**
    decode (the `.srdata` layout was assumed, not linked).
- `elsc_display_mesg` and `elsc_display_line` (`l1_command.o` `0x11c8`) send the text as L1 requests `0x1004` and `0x1005` (display line 1 and 2, text argument). The
  controller side is `general_req_display_line_1` and `_2` (`0xffe12ec2` in the Fuel/Origin 300 package; the sysco request table lists the same entry in every package).

## What the PROM sends (established for the code)

- The routine `0x1fc68ad8(node, text)` splits a string into pieces of 12 characters and sends each as a display-line request through `0x1fc44a10` (request code 4100 plus a line
  argument, `0x1fc44a90`; the caller counts pieces from 1 at `0x1fc68b3c`), at most `ceil(length / 12)` pieces and at least one.
- Its six callers (`0x1fc59070`, `0x1fc64990`, `0x1fc6961c`, `0x1fc6af40`, `0x1fc6b4e0`, `0x1fc6b510`) each first call `0x1fc68d20(node, code)` with `258`, `514` or
  `1058` (the LED request, `0x102`, `0x202` and `0x422`) and then pass a string from the PROM's error and status messages. The strings and the conditions that select each
  caller were not traced; whether a given PIC board reaches them is **unknown**.
- The word "STOP" in the PROM image (`0x1fc85e90`) is a name in the Crossbow and Bedrock request-command table used by the error dump, not a message.

## What this settles

| Question | Answer | Rating |
|---|---|---|
| Does IRIX put its stop text on the L1 display of an Origin 350 or Onyx 350? | No. `set_leds` does nothing when `get_chimera_type` returns anything but 3 | established (code, for the compare); that the Origin 350 and Onyx 350 return other values rests on the PROM's type mapping, inferred |
| Does it on a Tezro workstation? | Yes: `System Panic` or `System NMI'd`, 12 characters per line, with LED code `0x102` | established (call), inferred (strings' decode) |
| Does it on a Fuel? | LED only, no text | established |
| Does the PROM put error text on the display? | Yes, through `0x1fc68ad8`, 12 characters per request; which messages on which boards is unknown | established (mechanism), unknown (messages) |
| Where else does the stop text go? | The console, by the ordinary kernel print path | inferred (not traced) |

Which chimera type a given product reports is on the [brick class page](../../software/firmware/ip35/ip35-prom-l1-brick-class.md) and the controller side of the type letter in the sysco repository.
