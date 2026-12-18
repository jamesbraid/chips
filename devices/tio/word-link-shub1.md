# TIO system-controller word link at `0x9003_8000`: what the SHub 1 firmware sends and expects

Question. The Prism's SAL 5.04 PROM writes `0x030006f0ff0f057e` and `0x7e7e7e7e7e7e2769` to `0x9003_8000` of the TIO. What is that block, what do the words encode, which code sends them and chooses
the route, what does the PROM do on a reply and on silence, and what does the PROM-version request `0x100b` over it ask?

**Image and method.** `shub1snprom.bin` of snprom 10.54 (SAL 5.04, sha256 `51ccf9ad...34617`, flat at `0xffa00000`). Ghidra (IA-64 module, `--sn2-prom --sal-runtime`) for the control flow, `ia64-linux-gnu-objdump`
for every address and constant quoted. Nothing was run and no hardware was read. The SHub 2 image's copy of this layout was not re-read. Grades: established is the instruction-level fact; a software expectation
is a value the code needs, never a silicon measurement. Companion pages: [what the PROM does to a TIO](prom-access-shub1.md), [the L1 request list](../../software/firmware/snprom/l1-requests.md).

**Not re-derived in this repository.** The SHub 1 PROM image named above is held in the reference root as `sn2/snprom-10.54-70399/boot/efi/efi/sgi/snprom/shub1snprom.bin` (sha256 above), but no address, offset or immediate taken from it on this page has been re-derived here yet; each is carried over from the original reading. Route: disassemble it flat at `0xffa00000` and compare the cited addresses.

## Answer in brief

- **It is a word link, not a UART (established).** Four 8-byte registers 0x80 apart: transmit word `0x9003_8000`, transmit status `0x9003_8080`, receive word `0x9003_8100`, receive status `0x9003_8180`. Bit 0 of
  each status word is the only bit the PROM tests. The layout is the SHub 2 one the question names. Code: class slot `0x260` (`0xffa90d10`) returns `base + (n << 7)` for n = 0 to 3; the base is stored in the object at
  `+0x60` by slot `0x228` (`0xffa90430`) as `0x8000_0008_9003_8000 | nasid << 38`, the direct global window of the TIO's own NASID (route 0). The PROM reaches the same four registers
  a second way, before the TIO has a node number: by vector, with the TIO's route word and the offsets of class slot `0x268` ([two kinds of object](#how-the-route-is-chosen)).
- **The two words are one framed request (established).** Bytes go out lowest byte first. `0x030006f0ff0f057e` is `7e 05 0f ff f0 06 00 03`: frame flag `7e`, header byte `05` (the open slot, 5 + processor slice),
  destination word `0x0ffff006` (big-endian), request code `0x0003`. `0x7e7e7e7e7e7e2769` is `69 27 7e 7e 7e 7e 7e 7e`: the two CRC bytes (`0x2769`, low byte first), the closing flag and five idle flags to fill the
  word. It is the whole of the argument-less `0x0003` request (rack, bay and board type), the same eleven bytes as the wire example on [the L1 page](../../software/firmware/snprom/l1-requests.md#conventions-used-below).
- **Silence is survivable after numbering, and parks the boot processor before it (established for the code).** A request with no reply frame ends after 3,000,000 ticks with `-24`, and the PROM runs the node-die routine for
  the object's NASID. For a TIO that already has its node number the NASID is the TIO's and the PROM goes on
  ([section 8 of the TIO page](prom-access-shub1.md#8-the-0x1_5003_15xx-block-at-a-tios-nasid-the-node-die-routine-not-a-peer-read-2026-11-25)). The first five requests, sent by vector during discovery,
  carry the placeholder NASID of the local node, so the same silence runs the die routine for the local node and halts the boot processor ([what silence does](#what-silence-does)). A transmitter that never goes idle costs 5 s per word first.
- **The route is the object's chip class (established).** No routine on the path picks a port or a path; see [route](#how-the-route-is-chosen).

## Register contract

| Offset | n | PROM access | What the PROM needs | Grade |
|---|---|---|---|---|
| `0x9003_8000` | 0 | 8-byte store, once per 8 frame bytes (`0xffa8e550`) | accept; the value is the next 8 frame bytes, first byte in bits 7:0 | established |
| `0x9003_8080` | 1 | 8-byte load, polled (`0xffa8e8d0`) before every word | bit 0 clear: the transmitter is idle and the next word may be stored. A set bit is waited out for 5,000,000 us, 10 us steps; then the rest of the frame is dropped (the frame index is set to its length) and the send returns as if it had succeeded | established |
| `0x9003_8100` | 2 | 8-byte load, only after a status read saw bit 0 set (`0xffa8ec60`, `0xffa8f3b0`) | the next 8 reply bytes, first byte in bits 7:0 | established |
| `0x9003_8180` | 3 | 8-byte load, polled by the receiver; store of 0 after the word is taken (`0xffa8f3b0`, `0xffa8ec60` after the eighth byte); store of 0 once in early init (`0xffa90430`, skipped under the simulator signature) | bit 0 set means a word is waiting. It must go back to 0 when the PROM writes 0, or the same word is read again | established (access), inferred (that a write of 0 is what clears it in hardware) |

Related words the same code touches (all 8 bytes):

- `0x9001_0000` and `0x9001_0080` (read), `0x9001_0008` and `0x9001_0088` (write): the status helper (class slot `0x258`, `0xffa90dc0` calling `0xffa90170` and `0xffa90320`) returns a two-bit mask. Bit 0 is
  set when transmit status bit 0 reads clear, or when bit 23 of either status word is set. Bit 1 is set when receive status bit 0 is set, or when bit 20 of either word is set. It then writes `0x10_0000` (bit 20) for
  mask bit 1 and `0x80_0000` (bit 23) for mask bit 0 to both write words, and 0 for a clear bit. Bits 20 and 23 are therefore the receive and transmit events, and the two writes acknowledge them (inferred). The request path never calls
  the helper; callers of slot `0x258` were not traced. The same bits are the ones early init writes `0x90_0000` to (`0x9001_0008`, `0x9001_0088`).
- `0x901d_0100`, the object's state word (address at object `+0x58`, set by slot `0x270` returning `0x40_901d_0100`). Early init sets bits 62:58 to 7 (`and 0x83ffffffffffffff, or 0x1c00000000000000`).
  A direct object keeps its receiver state there (a vector object keeps it in a RAM word instead): the byte counter in bits 62:58, counting down from 7, so the byte read from a word is
  `(word >> ((7 - counter) * 8)) & 0xff` (lowest byte first; at counter -1 the PROM writes 0 to `0x9003_8180` and resets the counter to 7); the parse state in bits 41:39; the header byte it saw in bits 57:50; and a sequence
  count in bits 49:42, bumped at object build `0xffa8b5d0`. A model must keep the whole word as plain 64-bit storage;
  nothing outside the PROM writes it (established for the fields, inferred for their names).
- The interrupt pair `0x9000_0980` (`pid << 4 | 0xe9 << 52`) and `0x9000_0a00` (0) and the status clears `0x9001_0008`, `0x9001_0088` := `0x90_0000`, written by the same early-init step, are in [the TIO page](prom-access-shub1.md#2-route-rows-itte-and-error-interrupt-rows-early-init-stores).

## The send path (established)

`sysctl_cmd_command` (`0xffa82c10`, which is `0xffa82a10` with a 3,000,000-tick wait) calls `0xffa82630`, which calls the sender `0xffa86ed0(object, payload, length, slot)`:

1. `0xffa8ca50` takes the object's software lock (see below); the class lock method `+0x238` (for a TIO `0xffa8f770`; a direct object only, a vector object skips it) claims bit 7 of the TIO word `0x901d_0000` around the transfer: wait for the bit to read
   clear for up to 10 s, take the short spin lock (`0x901d_0188` and `0x901d_0180`), set the bit, release the spin lock; if the 10 s run out, clear the bit by force (class `+0xf0`) and try again. The unlock method `+0x240` clears it.
2. `0xffa86c90` builds the frame in the object at `+0x108`: flag `7e`, the header byte (the slot), the payload with `7e` and `7d` escaped as `7d` plus the byte xor `0x20`, the complemented CRC-16 (table at `0xffbe1190`), low byte
   first, and a closing `7e`; the length is kept at `+0x6c` and the send index at `+0x68`. Payloads over 127 bytes are cut.
3. The class transmit method `+0x208` (TIO: `0xffa8e8d0`) loops while the index is below the length: poll transmit status (`0x9003_8080`) for bit 0 clear, then `0xffa8e550` packs the next eight frame bytes into one word,
   padding with `7e` after the frame's end, and stores it at `0x9003_8000`. Eleven frame bytes therefore take two stores.
4. The sender returns the payload length. The wait loop (`0xffa82730`) then calls the receiver (`0xffa87830`) until the slot's reply-ready byte is set or the deadline passes.

**`0xffa8ca50` is not a route routine.** It is a lock acquire: `lock(flag, object, id)` spins on `0xffa14b40(flag)` until it succeeds; after 15,000,000 ticks it records the event (when the object's trace bit is set) and
force-releases (`0xffa14a90`), then tries again. **`0xffa7d1f0` is not one either.** It is the `0x0003` wrapper: it asks the object's cache (`0xffa81510`), and on a miss sends request `0x0003` through `0xffa7ca10` with the
open target `0x0ffff000`, reads the board type character, for type `o` (`0x6f`) also reads the board EEPROM (up to 10 tries), stores the answer in the cache (`0xffa81630`), and splits the rack and bay words for its caller.
The eight identical stores of each word in the third emulator run are one request, not eight: with nothing answering, the vector write accessor (`0xffa0c560`) tries each word eight times before it returns -7, which the sender ignores.

## How the route is chosen

- The object records its chip class: `0xffa8d630` calls the class selector `0xffa0f7e0` (each class's accept method over the part number) and keeps the class pointer at object `+0x20`. Every transmit, receive and lock call is
  a method of that class. A SHub-class object (part `0x4363`) sends through the junk-bus UART; a TIO-class object (part `0x4422`) sends through the word link above. The class slots, from the table at `0xffbd8698` and
  the methods read, are `0x208` transmit loop, `0x210` store one word, `0x218` receive one byte, `0x220` receive words into the ring, `0x228` state set-up, `0x238` and `0x240` lock and unlock, `0x248` and `0x250`
  interrupt enable and mask (`0xffa90930`, `0xffa90b20`, which set or clear bits 13 and 16 of `0x9000_0a00` and send the `0xe9` message when a source is pending, as [the TIO page](prom-access.md#interrupt-delivery-established-access-inferred-meaning)
  records), `0x258` status, `0x260` word address, `0x268` word address (TIO form) and `0x270` state word address (established).
- The object comes from the request's NASID, not from a port. Until the TIO's own early init has run slot `0x288` (`0xffa94570`), a request for the TIO uses the sending processor's scratch object, re-initialised for the TIO's record
  (`0xffa8f960`, `0xffa8b5d0`), which is how the first `0x100b` reaches the TIO. Afterwards `0xffa7fcb0(nasid)` returns the per-NASID object from `[[0x1000040] + 0x108]`, because a node whose `0x901d_0080` has bit 58 set counts as headless.
- **Two kinds of object use the four registers (established).** The kind is bit 5 of the object's flag word at `+0x50`, set from the last argument of the object builder `0xffa8b5d0`.
  - *Direct object* (bit 5 clear; builder `0xffa8f960`): plain stores and loads at the TIO's global window, `0x8000_0008_9003_8000 | nasid << 38 + n * 0x80` (class slot `0x260`), with the receive state in the word `0x901d_0100`. The
    `0x100b` of slot `0x2f8` and every request after the TIO's numbering use it. It needs the NUMAlink route and the NASID write of [section 7.2](prom-access-shub1.md#72-node-number-where-the-nasid-comes-from-and-the-order-of-the-install-established)
    in place: the route install and node-number write run in the distribution step (progress 29), the TIO's early init in the later walk (progress 35).
  - *Vector object* (bit 5 set; builder `0xffa8f900`): the same four registers reached through the vector accessors `0xffa0bd20` and `0xffa0c560` with the record's route word (object `+0x18`), the NASID at `+0x28`, and
    the offsets of class slot `0x268` (`0x40_9003_8000 + n * 0x80`, the bit-38 form). The transmit loop is `0xffa8d870` (poll `0x9003_8080` bit 0 clear, 5 s) and `0xffa8d720` (pack and store), the receive routines are
    `0xffa8daa0` and `0xffa8dff0`, and the receive state sits in a RAM word of the object (`+0x98`, bits 62:58 set to 7 by `0xffa8e290`) because the object's state-word address is 0. Slot `0x228` for it (`0xffa8e290`)
    writes 0 to the receive status by vector. The identity requests of the TIO's advertisement step (`cache_advert`, `0xffa60a70`, from the TIO class's discovery slot `0x1c0` called by `discover_object` `0xffa45780`) use it:
    `sysctl_vec_moduleid_get`, `_slot_get`, `_slab_get` and `_partition_get` (`0xffa80dd0`, `0xffa80f90`, `0xffa81170`, `0xffa81340`) each rebuild the processor's scratch object as a vector object for the TIO's record and send
    request `0x0003` (then `0x000e` for board types `l`, `b`, `{` and `f`), `0x0013`, `0x000e` and `0x0009`. That is the order an emulator run logged on the TIO's link: `0x0003`, `0x000e`, `0x0013`, `0x000e`, `0x0009`.
    The route word is the discovery path: in that run `0x21`, a one-hop path (low nibble 1 is the hop count, the next nibble 2 the turn; the turn's meaning is inferred).
- Which L1 the TIO's system controller is, and how the word reaches it, is outside the PROM: unknown here.

## The reply the PROM accepts

- The receiver reads bytes through `0xffa8ec60` (one byte, by the counter above) or `0xffa8f3b0` (eight bytes at a time into a 2 KiB ring, while eight bytes of room remain), both gated on receive status bit 0. It sees the
  same frame format as for a UART: flag `7e`, header `0x20 | n` (or `0x40 | n`) with n the request's slot, payload, CRC residue `0xf0b8`, closing `7e`. Idle `7e` bytes between frames are ignored (the parse state returns to
  "waiting for header" on a repeated flag). The payload is the status (4 bytes, big-endian), the argument count and the arguments, as on [the L1 page](../../software/firmware/snprom/l1-requests.md#conventions-used-below).
- A frame split across words is fine: the receiver is byte-driven and the counter carries across words. A shorter last word is padded with anything; padding with `7e` mirrors the transmitter and is the natural choice (inferred).
- A word is taken as soon as receive status bit 0 reads 1; the PROM writes 0 to the status word right after reading the word, so a model must treat that write as "word consumed" and raise bit 0 again only for the next word.

## What silence does

| Silence on | Result | Grade |
|---|---|---|
| receive status never set, direct object (the `0x100b`, after numbering) | the wait of `0xffa82730` ends after 3,000,000 ticks of the sender's RTC with `-24`; `0xffa82a10` calls the die routine `0xffad2cb0(nasid, 0x8d)` for the TIO's NASID; for a non-local node it returns after about 3.3 s and the caller drops the `-24` | established |
| receive status never set, vector object (the identity requests at discovery) | the same `-24`, but the object's NASID is the record's placeholder, which discovery fills with the local node's NASID (`0xffa45780` stores `0xffa0dcf0()` at `local_70[0]`; [section 7.2](prom-access-shub1.md#72-node-number-where-the-nasid-comes-from-and-the-order-of-the-install-established)). The die routine therefore runs for the local node and its own slice: after the progress stores it writes `0x1_0001_0000_0000` to `0x1_2000_0000` of the local SHub and enters the halt loop (`0xffa9fba0`, `0xffaeb7c0`). The boot stops there. In the third emulator run (no controller behind the link; model output) the local L1 display showed `ERR 8d` once and the first unmodelled access was the store to the local SHub's `0x1_2000_0000`, which the model refused, so the run ended before the halt loop | established (code); inferred (that the placeholder is still in place at that point, and that this path is what the run took: the display line and the store fit it, the halt loop was not reached) |
| transmit status stuck at 1 | per word: 5 s, then the rest of the frame is dropped and the send "succeeds"; the reply wait then runs as above | established |

## L1 request `0x100b` over the word link: what it asks, and what the PROM does with silence

- **What it asks (established for the encoding, unknown for the meaning of the first integer).** The PROM-version report: request code `0x100b` with three integers, 1, 5 and 4 (the first is a constant, `mov r45=1`
  at `0xffa90f0c`; the other two are the first two of the bytes `05 04 03 02` at `0xffba20e8`, which the code at `0xffa90ee0` addresses; 5 and 4 match the SAL version 5.04, the name is inferred and the other two bytes are not read). On the wire, with the open target `0x0ffff000` and header byte 5 for the boot processor:
  `7e 05 0f ff f0 06 10 0b 03 00 00 00 00 01 00 00 00 00 05 00 00 00 00 04 <crc> 7e`, count byte 3, each integer a `00` tag plus four bytes big-endian. That is the three-integer, count-3 frame an emulator run logged on the TIO's
  link (arguments `000000000100000000050000000004`). The sysco ColdFire reading logs the first integer as the PR number.
- **Who sends it and when.** TIO class slot `0x2f8` (`0xffa1efd0`) jumps to `sysctl_init` (`0xffa1f430`), whose remote branch re-initialises the sending processor's scratch object for the TIO's record (`0xffa8fb80` sets the state word's
  bits 41:39 to 7, `0xffa8f960` builds the object) and calls `0xffa90e60`. Slot `0x2f8` is the second step of the TIO's early init (slot `0x28`, `0xffad01e0`). In the emulator run it came after the five identity
  requests (`0x0003`, `0x000e`, `0x0013`, `0x000e`, `0x0009`). The same routine sends it once per node object: `main` for the local node, class slot `0x2f8` for every other node.
- **Does the PROM wait for the answer? Yes, and it drops the result (established).** `0xffa90e60` calls `0xffa82c10` (3,000,000 ticks) and then parses the reply with an empty expected list; `sysctl_init` ignores the return value.
  An answer needs header `0x20 | 5` (`0x25`), status 0 and any argument count (a different count only changes a status nobody reads): `25 00 00 00 00 00` is accepted. No answer means the `-24` path above.
  Whether the controller answers depends on its firmware, and which one sits behind a TIO's word link is not established. The sysco repository reads two 1.62.1 controllers. The ARM Linux L1 (handler `0xcb474`, no
  brick-type test; it serves among others `F`, Opus TIO, and `^`, TIO test card) sends no reply (established there, from the program and its 1.44.0 and 1.60.3 twins). The ColdFire `2MB image` (Altix 3000 C-brick `5` and Opus `O`; handler `0xffe41134`) answers with status 0 and no arguments, `20|n 00 00 00 00 00`, which is the frame above (established
  up to the port's write routine; sysco, "The general request set of the ColdFire 2 MB L1"). So a TIO behind an ARM controller leaves the PROM waiting 3 s and running the die routine for the TIO, which it survives; behind a
  ColdFire controller it is answered and no die routine runs (inferred for both: no log names the controller).
- **What a model should do.** Pick the controller it claims. Silence mimics the ARM program and needs the SHub-form offsets of the TIO page's section 8 for the die routine's accesses at the TIO's NASID. Status 0 with no
  arguments is the real reply of the ColdFire image; for an ARM controller it would be an approximation and should say so.

## Unknowns and what would settle each

- **The hardware's answer to a stuck or absent controller.** Nothing held; route: a TIO and controller specification.
- **What the first integer of `0x100b` means (the ColdFire handler logs it as the PR number, after the major and minor; whether the controller does more with it is unread), and which controller family sits behind a TIO's word link** (ARM is silent, ColdFire answers). Route: the controller named in the TIO brick's guide, or a Prism boot log with the controller attached.
- **The callers of class slot `0x258` (the status helper).** Route: finish the call-site census in the listing.
- **The SHub 2 image's copy of this layout.** The same slot numbers exist ([the SHub 2 page](prom-access.md)); the bodies were not re-read here.
