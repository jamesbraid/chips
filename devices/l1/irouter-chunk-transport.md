# L1 IRouter chunk transport: the 0x3001, 0x3002 and 0x3003 wrapper

How IP35-family L1 firmware carries a long IRouter message over the node link as three chunk commands, how it routes the reply back, and how the message inside is laid out. This is the transport under the text commands in [text-commands.md](text-commands.md); the framing and the plain request body are in [host-link.md](host-link.md).

Evidence. The L1 side is a re-read of the first ("Base 1MB") image in patch SG0007149 `l1.bin` (version 1.48.1, sha256 prefix `536bfa4c6d02`, 16,027,376 bytes; image list in [../../software/firmware/l1-sysco/firmware-images.md](../../software/firmware/l1-sysco/firmware-images.md)). Addresses are image addresses; file offset = address - `0xffdfff98` for that image. The code is 68k/ColdFire, decoded with Capstone's M68K 040 mode; the divide forms were checked by hand. The host side is `IP35boot/irouter.o` from IRIX 6.5.30 (`IRouterWritePacket`, `IRouterReadPacket`, `IRouterMakePacket`, `IRouterExtract`), read with the MIPS objdump. No device was run. Grades follow [AGENTS.md](../../AGENTS.md).

## Where the chunks sit (software expectation)

The packet below is what the framing layer delivers after the channel byte. All multi-byte fields are big-endian. Offsets exclude the channel byte; the firmware's own buffer includes it, so its offsets are one higher.

| Offset | Size | Field |
|---|---|---|
| 0 | 4 | zero |
| 4 | 2 | chunk command: `0x3001` start, `0x3002` next inner fragment, `0x3003` continuation of the current fragment |
| 6 | 1 | inner fragment count (`0x3001` only; zero in the other two) |
| 7 | 2 | length of the current inner fragment (`0x3001` and `0x3002`; zero in `0x3003`) |
| 9 | n | bytes of the inner fragment |

- The L1 compares the command word at `0xffe356a4` to `0xffe356c2` (add `-0x3001`, then three zero tests) before its ordinary dispatch and calls the chunk routine at `0xffe3519c` for those three values only.
- The sender in the IRIX kernel builds the same layout: `IRouterWritePacket` (`irouter.o` `0x14`, 0x17c bytes) clears a 128-byte buffer and hands `sc_send` the address one byte into it, so the command word `0x30` then 1, 2 or 3 lands at offsets 4 and 5 of the data, the count at 6, the length at 7 and 8, and the copied bytes from 9. It sends at most 118 bytes of data per chunk (`slti 119` at `0xbc`). The first chunk of the first fragment is `0x3001` with the fragment count; every later fragment starts with `0x3002` and count 0; a fragment longer than 118 bytes continues in `0x3003` chunks. `IRouterReadPacket` (`irouter.o` `0x190`) reads the same layout: command at buffer bytes 4 and 5, count at 6, length at 7 and 8, data from 9.

## Reassembly state and errors (software expectation)

- State is kept per transport and per channel. The record for transport `t` is `0x584` bytes at `[0x30004f5c] + t * 0x584` (`0xffe351b0` to `0xffe351c2`); the per-channel entries start at +`0x2f8` and are 20 bytes each, indexed by the low five bits of the channel byte (`0xffe351c4` to `0xffe351ca`). Two transports can therefore carry the same channel byte without interfering.
- `0x3001` allocates a chain of fragment buffers (`0x410` bytes each, `0xffe352f4`) and records the fragment count. `0x3002` takes the next buffer once the current fragment is full. `0x3003` appends. The message is complete when the current fragment has no bytes left and no fragments remain; it then goes to the ordinary IRouter dispatcher (`0xffe35606` onward).
- Error cases, each answered with an IRouter response. The transport status in the table is **inferred**: the code at `0xffe78fae` to `0xffe78fba` negates the error and divides by 100 with the opcode `4c41 0801` (quotient in d0, remainder in d1; Capstone prints it as a plain divide), then passes d1 as the transport status byte. That d1 is the remainder is the 68020 reading; the ColdFire form of this opcode was not checked against the manual.

| Condition | Where | Internal error | Transport status in the reply | Pending state afterwards |
|---|---|---|---|---|
| `0x3001` while a message is pending | `0xffe35288` to `0xffe352b6` | -1623 | 23 | old message freed, new message started |
| `0x3002` before the current fragment is full | `0xffe353b8` to `0xffe353cc` | -1625 | 25 | discarded |
| fragment count exhausted, or more data than the fragment length remains | `0xffe3546e` to `0xffe354aa` | -1624 | 24 | discarded |
| any other command with a message pending | `0xffe354fc` to `0xffe3554e` | -1626 | 26 | discarded |
| `0x3002` or `0x3003` with nothing pending | `0xffe3544e` | none; logs "bad chunk" (string at `0xffe366da`) | no reply | none |

- Not read: zero fragment counts, a fragment length of zero, short headers, timeouts. The firmware's builder limits (below) are not receive-path checks.
- A completed message with more than one inner fragment is not dispatched as a command by the text-command service (see [text-commands.md](text-commands.md)); how descriptors map across fragment records is **unknown**.

## Return routing (established)

Before dispatch the firmware rewrites the message's source address so that the reply finds its way back through the right transport and channel (`0xffe351fe` to `0xffe3523c`, `0xffe355ae` to `0xffe355fa`).

```text
ctx        = word at 0x30004f48   (the local IRouter address of this transport context)
packed     = pack(board_type, transport, channel)  & 0x7f
src'       = (ctx & ~0x1f) | 0x15        when ctx bit 31 is clear
           = (ctx & 0xc0ffffff) | 0x15000000  when ctx bit 31 is set
src'       = (src' & 0xfffff01f) | (packed << 5)
```

The service number 0x15 in the low five bits marks "reply through the serial transport". The reply path (`0xffe35c08`, `0xffe35a18`) inverts it: it takes bits 11:5 of the destination (the constant `0xff` when bit 31 is set), unpacks transport and channel, and sends the chunks on that transport with channel byte `channel | 0x20` (`0xffe35a42` to `0xffe35a54`). The service test is the low five bits, or bits 29:24 when bit 31 is set, equal to `0x15` (`0xffe35c4a` to `0xffe35c66`); other services go to other handlers.

`pack` and its inverse depend on the board type word at `0x30004f50` (`0xffe34378`, `0xffe343c0`, `0xffe34414`): type `0x36` uses radix 24, type `0x40` radix 20, every other type radix 32 (`transport << 5 | (channel & 0x1f)`). The radix-32 case covers the types `0x37`, `0x39` and `0x51` of [brick-type-reply.md](brick-type-reply.md). The seven-bit field holds a packed value up to 127, so a transport or channel outside that range is truncated; how many transports a given product has is **unknown**.

Worked arithmetic with the radix-32 formulas (the node value `0x44`, transport 0 and channel `0x10` are example inputs, not defaults):

| Field | Request | Reply |
|---|---|---|
| Context address | `0x00044005` (node `0x44` in bits 31:12, service 5) | |
| Return address after rewrite | `0x00044215` | |
| Channel byte | `0x10` | `0x30` |
| Destination | text-command service `0x0ffff003` (see [text-commands.md](text-commands.md)) | `0x00044215` |
| Source | `0x2ffff000` (client's own, replaced by the rewrite) | `0x00044003` |

With transport 1 and the same channel the packed value is `0x30` and the return address `0x00044615`; the reply leaves on transport 1 with channel byte `0x30`. That the context word at `0x30004f48` holds `0x00044005` for node `0x44` is inferred from the reply source in the example; its initialisation (`0xffe783f4`, `0xffe347aa`) was not read.

## Reply chunks (established)

The reply is a serialized message (next section) cut into chunks by `0xffe35a18`:

| Chunk | Packet |
|---|---|
| first | `00000000 3001 NN LLLL data` |
| next inner fragment | `00000000 3002 00 LLLL data` |
| continuation of the same fragment | `00000000 3003 00 0000 data` |

`NN` is the low seven bits of header byte 5 of the fragment (the count of fragments still to come, set by the builder), `LLLL` the serialized length in header bytes 0 and 1. Each chunk carries at most 113 data bytes (`moveq #0x71` at `0xffe35af0`, compare at `0xffe35af6`), where the IRIX sender uses 118. The 0x3003 and 0x3002 headers are written at `0xffe35ba4` to `0xffe35bb8` and `0xffe35bc4` to `0xffe35bd0`.

## Serialized message (established)

The inner fragment is a 20-byte header, then 8-byte descriptors, then the data they point at. The firmware builder is `0xffe78004` (allocator `0xffe77f60`); the IRIX builder is `IRouterMakePacket` (`irouter.o` `0x40c`). Their field offsets agree.

| Offset | Size | Field |
|---|---|---|
| 0 | 2 | length of this serialized fragment |
| 2 | 1 | version, 2 (`0xffe77fd4`) |
| 3 | 1 | transport status |
| 4 | 1 | low byte of the sequence number |
| 5 | 1 | bit 7 set on the first fragment; low bits the number of fragments that follow, counting down (`0xffe7833a` to `0xffe78394`) |
| 6 | 1 | message type, 0 request, 1 response |
| 7 | 1 | source service metadata |
| 8 | 4 | destination address |
| 12 | 4 | source address |
| 16 | 1 | descriptor count |
| 17 | 1 | high byte of the sequence number |
| 18 | 2 | command field, copied from the request into the response |

Descriptor, 8 bytes at offset 20 onward:

| Byte | Field |
|---|---|
| 0 | type: 0 scalar; 1, 2, 9 and `0x0a` carry data. `IRouterMakePacket` rejects any other non-zero type (`0x4c8` to `0x4fc`) |
| 1 | index of the fragment holding the data |
| 2 to 3 | data length, including a string's terminating NUL |
| 4 to 7 | scalar value, or for typed data the offset of the data |

The data offset is the wire offset plus 16, so the first byte after two descriptors (wire offset `0x24`) is offset `0x34` (`irouter.o` `0x5f8`, `0x608`: the builder stores the position in its record minus the record base minus 16, and the transmitted header starts 32 bytes into the record).

Builder limits: at most 64 descriptors (`0xffe78040`), a fragment of at most `0x400` bytes (`0xffe7809a`), and a fragment count below 128 (`0xffe78356`, error -1626). The IRIX side allocates `0x420`-byte records (32 bytes of bookkeeping plus 0x400); the constant 1000 at `irouter.o` `0x4b8` and `0x690` looks like the per-fragment data budget (inferred). These are sender limits; no matching receive-side bound was read.

## A request as the client sends it (inferred)

A client request for the text command `brick` is 52 bytes: `00000000 3001 01 002b`, then the 43-byte inner fragment (header, a scalar descriptor `00 00 0000 00000000`, a string descriptor `0a 01 0007 00000034` (type, fragment index 1, length, offset), and the seven bytes `brick` space NUL), destination `0x0ffff003`, source `0x2ffff000`, command field 0, message type 0. The byte values are carried from a prior note that captured an IRIX `l1cmd` write; they were not regenerated here, but every field falls where `IRouterMakePacket` puts it, and the length arithmetic closes (20 + 16 + 7 = 43; 9 + 43 = 52).

## Which releases carry it (established for the pattern, not read in full)

The three-way compare of the command word (`add.l #-0x3001`, three zero tests) and the "bad chunk" string are present in every held L1 image from IRIX 6.5.12 (version 1.4.1) to 6.5.30 (1.44.0) and in patches SG0005762 (1.32.15) and SG0007149 (1.48.1), once per EST image copy. The chunk routine itself was read only in the 1.48.1 first image; that the other images behave the same is **inferred**.

## Open

[../../questions/l1-irouter-and-brick-type.md](../../questions/l1-irouter-and-brick-type.md): multi-fragment messages, receive-side limits, the context word's initialisation.

## Sources

- IRIX patch SG0007149, `l1.bin`, 1.48.1, sha256 prefix `536bfa4c6d02`: first EST image, functions at `0xffe3519c`, `0xffe35a18`, `0xffe35c08`, `0xffe34378` to `0xffe34414`, `0xffe78004`, `0xffe78f5c`.
- IRIX 6.5.30 `IP35/usr/cpu/sysgen/IP35boot/irouter.o`: `IRouterWritePacket`, `IRouterReadPacket`, `IRouterMakePacket`, `IRouterExtract`.
- IRIX releases 6.5.12 to 6.5.30 and patch SG0005762 `l1.bin`: byte-pattern search only.
- SGI L1 and L2 Controller Software User's Guide, 007-3938-006, for the context of the `brick` and `version` commands (no wire detail).
