# Indigo R4000 (IP20) PROM: the network boot path

What the 4.0.5D and 4.0.5G PROMs do to fetch a file over Ethernet: which boot strings reach the network code, the BOOTP request they
send and what they accept back, the TFTP client, ARP, and where `netaddr` and the Ethernet address come from. The chip and HPC1 side is
on [the Ethernet page](ethernet.md); the images and the rest of their software are on [the PROM page](prom-software.md).

Images: 4.0.5D `SGI Version 4.0.5D Rev A IP20, Aug 19, 1992`, part 070-8116-004, sha256 `e6e1f1ed90d5979ef5829f823c2a4ff65ea24c3273a2b065a8b71abeba97f82f`;
4.0.5G `SGI Version 4.0.5G Rev B IP20, Nov 10, 1992`, part 070-8116-005, sha256 `ae35c0971b594c9f028f79e2fd97bf45fbf170697b334d2ca8a4f46349d939bd`.
Addresses are 4.0.5D image addresses (image offset plus `0xbfc00000`). In the BOOTP and TFTP block (`0xbfc21ce0` to `0xbfc23ec4`) the
4.0.5G address is the 4.0.5D one plus `0x2d90` up to the request builder, `0x2d94` for the sender and `0x2da4` from the reply check onward (the `secs` code adds instructions). Disassembly is MIPS objdump over the whole image, read by hand. Labels as in
[AGENTS.md](../../AGENTS.md); nothing was run.

## Answers first

1. **BOOTP only, no RARP.** The request is a 300-byte BOOTP request broadcast to port 67 from port 68. The PROM image contains no
   RARP ether type (`0x8035`) and no RARP string; the only ether types it handles are IP `0x0800`, ARP `0x0806` and the BSD
   trailer-encapsulation range `0x1000` to `0x100f`. Established as a scan result, not a proof against computed values.
2. **No vendor area, no DNS.** The request's vendor field is zero (no magic cookie, no options); the reply's is ignored. A host name in the
   boot string is only copied into the request's server-name field; the PROM has no resolver.
3. **`netaddr` is read from the environment on every open, and a reply overrides and rewrites it.** The request's client-IP field is
   `$netaddr`; a non-zero `yiaddr` in the reply is applied to the interface and stored back into `netaddr` with `setenv`, printing
   "Setting $netaddr to ...". `$srvaddr`, if set and valid, skips BOOTP entirely.
4. **TFTP is the plain 1981 one**: octet mode, no options, fixed 512-byte blocks, lock-step ACKs, server port learned from the first reply.
5. **The file actually fetched is the reply's boot-file field**, not the typed name, whenever BOOTP ran. An empty reply file fails the open.
6. **First and second stage names** are `sashIP20` then `unix.IP20`, plus `ide.IP20` for diagnostics, all from the manufacturing
   auto-boot table. The ARC variable `OSLoader` defaults to `sash` when unset. Both PROM versions carry the same strings.
7. **4.0.5D versus 4.0.5G**: the BOOTP and TFTP client is identical except that 4.0.5G fills the BOOTP `secs` field (5 on the first send,
   plus 5 for each timeout). The Ethernet driver differs in the chip control byte and in a carrier test (Ethernet page).

## How a boot string reaches the network code

### Device aliases (established)

The ARC pathname parser at `0xbfc2bb1c` expands a short device name followed by `(` before the normal ARC parse. The table at `0xbfc53e20` has
three entries, tried in this order, each (alias, format, number of numeric arguments):

| Alias | Expands to | Arguments |
|---|---|---|
| `dksc` | `scsi(%d)disk(%d)part(%d)` | 3 |
| `tpsc` | `scsi(%d)tape(%d)part(%d)` | 3 |
| `bootp` | `network(%d)tftp()` | 1 |

The comparison is on the length the user typed (a bounded string compare, `0xbfc3ce70`, with the typed length), so `b(`, `boot(` and `bootp(`
all select the third entry; this reading of the compare is inferred (the compare routine was not read). The numbers after `(` are separated
by commas and `)` ends them; `bootp()` takes the argument as 0. The rest of the string after `)` is appended unchanged to the expansion. The
resulting `network(0)tftp()` path opens the `tftp` device (`0xbfc51390`), whose open routine is `bootpopen`. The controller number must be
less than 4 (`0xbfc21ef0`; otherwise "controller number too large"); only one Ethernet unit is registered.

### What `bootpopen` accepts after the `)` (established)

`0xbfc21e80`. The remaining text, at most 510 characters, is split like this:

- `host:file` splits at the first `:`; the host part must be under 64 characters and the file part under 128 ("host name too long",
  "file name too long").
- `file(member)` splits at the first `(`; `)` must follow or "Unmatched parenthesis in file name" is printed. The member is used for the
  tape-directory case below.
- `bootp()file`, `bootp()host:file` and `bootp()/path` are all accepted: with no `:` there is no host and the whole text, including a
  leading `/`, is the file. Nothing strips a leading slash or checks the name's shape.
- Open-mode bits `0x2` and `0x400` make the open fail (errors 21 and 7).

The `(member)` form: after the TFTP connect, if a member name was given the PROM reads the first 512-byte block as a tape directory
(`tpd`), looks the member up and seeks to it ("Remote file ... format not valid: first block is not a tape directory", "File %s not found in
%s%s%s, directory contains:" followed by the list). So `bootp()host:file(member)` fetches a member of a tape-format archive over TFTP. A
backward seek on the file fails ("Backward seek to ..."). Established for the messages and the control flow; the directory block layout was
not read.

### Entry points that build such strings

- **Command monitor.** `boot [-f] <string>` with the string above (`boot -f bootp()host:file`). The `boot` command and the
  ARC `Load` and `Execute` paths are on the PROM page.
- **Manufacturing auto-boot** (`diagmode` begins with `M`, `0xbfc01674`; `0xbfc016a4`; jump table `0xbfc42320`). The variable's second
  character `1` to `6` selects (established):

  | `diagmode` | Command run (`0xbfc018b0` through the command dispatcher) |
  |---|---|
  | `M1` | `boot -f ide.IP20` |
  | `M2` | `boot -f bootp()ide.IP20` |
  | `M3` | `boot -f sashIP20` |
  | `M4` | `boot -f bootp()sashIP20` |
  | `M5` | `boot -f sashIP20 unix.IP20` (the second name is an argument for the first program, so it is sash's file to load) |
  | `M6` | `boot -f bootp()unix.IP20` |

  A failure prints "Mfg auto boot failed" and waits for a key. The routine first waits about 0.5 s polling for a key and sets the user
  verbosity word `0xa8747864` to 1 (inferred from the loop shape). Any other `M` digit does nothing. `diagmode` is the NVRAM
  variable at byte 185 (HPC1 page layout).
- **System Maintenance Menu** (Start System, Install System Software, Run Diagnostics, Recover System, Enter Command Monitor). Install and
  Recover print "Obtaining %s from %s:%s" using the variables `netinsthost` and `netinstfile` and "Remote %s%s from server %s%s"; they
  prompt for "Enter the name of the remote host:" and "Enter the remote directory:". How the menu turns those into a `bootp()` string and
  which tools file it asks for was not traced (unknown).
- **Start System (autoboot).** The ARC variables are filled with defaults when empty: `OSLoader` becomes `sash` (`0xbfc06a68`), and
  `SystemPartition` and `OSLoadPartition` get a `<prefix>partition(<n>)` string when empty (`0xbfc069c4`, `0xbfc06a1c`; where the prefix and number come from was not traced). `OSLoadFilename` is left as is. Whether a
  user-set `OSLoadPartition` of the form `bootp()host:` reaches the network path was not traced.

The three file names `ide.IP20`, `sashIP20` and `unix.IP20` are the only IP20-specific names in the image; `sashARCS` also appears but
belongs to the ARC variable defaults and is not an IP20 netboot name.

## BOOTP exchange

### Before the request (established)

1. **`$netaddr` must parse.** `getenv("netaddr")` (`0xbfc2210c`) is converted with the BSD `inet_addr` routine (`0xbfc3c898`). If it
   equals the string `192.0.2.1` (the compiled-in default, `0xbfc53af0`, also the record's default) the PROM prints
   "Warning: 'netaddr' is set to the default address 192.0.2.1. Use 'setenv' to reset it to an Internet address on your network." and
   carries on. If it does not parse ("$netaddr is not a valid Internet address") the open fails with error 31. The address is given to
   the interface with the driver's set-address command (`0xbfc221b4`, command code `28163`).
2. **`$srvaddr` set and valid: skip BOOTP.** The text is parsed (`0xbfc22250`); "$srvaddr not valid" is a debug message and falls through
   to BOOTP. If it parses, "skipping BOOTP ..." (debug) and the TFTP connect goes straight to that address with the file name from the
   boot string; the `srvaddr` text stands in for the server name. If `$srvaddr` is empty or absent, BOOTP runs.
3. **`$gateaddr`**, if set, is parsed ("$gateaddr not valid" on failure) and stored as the gateway of the socket.
4. The interface is bound to local UDP port 68 (command code `28161`, `0xbfc22440`; "bootp bind failed" on failure), and the
   destination is the limited broadcast `255.255.255.255`, port 67.

### The request (established, `0xbfc22f0c`; 4.0.5G `0xbfc25c9c`)

300 bytes, zeroed first.

| Offset | Size | Content |
|---|---|---|
| 0 | 1 | op = 1 (request) |
| 1 | 1 | hardware type = 1 (Ethernet) |
| 2 | 1 | hardware length = 6 |
| 3 | 1 | hops = 0 |
| 4 | 4 | transaction id: a pseudo-random number in `[1024, 65535)` from `0xbfc23d78` (built on the PROM's random routine `0xbfc3616c`, not read), also kept in a global (`0xa8744930`) for matching |
| 8 | 2 | seconds: 0 in 4.0.5D. In 4.0.5G, 5 at build time, and `+5` on each timeout |
| 10 | 2 | flags = 0 |
| 12 | 4 | client IP address = `$netaddr` as parsed |
| 16, 20, 24 | 4 each | your IP, server IP, gateway IP = 0 |
| 28 | 6 (16 reserved) | client hardware address = the interface's Ethernet address (NVRAM bytes 250 to 255, Ethernet page) |
| 44 | 64 | server host name = the `host` part of the boot string, if any |
| 108 | 128 | boot file = the `file` part of the boot string |
| 236 | 64 | vendor area: zero (a zero is stored at offset 244 too) |

### Sending and retrying (established, `0xbfc22ffc`)

A timeout handler (signal 14, `0xbfc22fd4`) long-jumps back to a set-jump point. Each pass: send the 300 bytes (`0xbfc230e4`), arm a
**5-second** alarm (`0xbfc29cdc(5)`), then poll for a reply, calling the idle and abort-check routine (`0xbfc06564`, which also checks
the console for an interrupt key) each time round. A timeout prints "BOOTP timeout" (debug) and, in 4.0.5G, adds 5 to `secs`. The attempt
counter is incremented on every pass, the first included, before the test `counter < 5` (`0xbfc23080` to `0xbfc23094`), so the fifth pass
fails without sending: **four requests are sent, 5 seconds apart, about 20 seconds in all**, and the routine then returns failure, which the
caller reports as "No server for %s" (error 20). 4.0.5G's four requests carry `secs` 5, 10, 15 and 20. The same transaction id is used for
every attempt; there is no back-off.

### The reply check (established, `0xbfc231c4`)

A received datagram is accepted only if all of these hold, otherwise it is dropped silently (debug message only) and the wait continues:

- length at least 300 ("bootp: msg too short");
- op = 2 ("not BOOTP reply");
- xid equals the request's ("wrong TXID");
- client hardware address (offset 28, 6 bytes) equals the interface's ("wrong ether address").

Hops, flags, the vendor area and the source address are not checked, so a broadcast reply or a reply from a relay passes.

### What the PROM takes from the reply (established, `0xbfc22570` to `0xbfc22870`)

| Reply field | Used for |
|---|---|
| your IP (`yiaddr`, offset 16) | if non-zero: set as the interface address (command `28163`), print "Setting $netaddr to %s (from server %s)", and call `setenv("netaddr", text)` (`0xbfc0a86c`, which reaches the NVRAM routines through `0xbfc2b00c`; reading of that store is inferred, not read in full). The interface's accept-all flag, set while `netaddr` was zero, is cleared |
| server IP (`siaddr`, offset 20) | the TFTP server address. If it is zero the address stays zero (inferred; no fallback to the reply's source address). If non-zero and the variable `diskless` exists, `dlserver` is set to its text (the value of `diskless` is not tested) |
| gateway IP (`giaddr`, offset 24) | if non-zero: the socket's gateway address |
| server name (offset 44) | printed in "BOOTP reply from %s(%s)" and "Obtaining %s from server %s"; not resolved |
| boot file (offset 108) | **copied over the file name the user typed** and used as the TFTP file. If it is empty: "File %s not found on server %s" and the open fails with error 14 |

Everything in the reply is trusted; there is no check that `yiaddr` equals the sender's idea of the network.

## TFTP client (established, `0xbfc232fc` open, `0xbfc23598` read, `0xbfc236c8` and `0xbfc2387c` receive, `0xbfc23c1c` ack, `0xbfc23cf0` abort)

- **Request.** Read request (opcode 1), the file name, `octet`, with no options. The packet length is computed as `strlen(file) + 13`;
  a correct request needs `strlen(file) + 9`, so four stack bytes follow the mode string (inferred from the arithmetic; servers
  ignore them). Sent to the server address on UDP port 69 from a local port equal to `(xid + n) & 0x3fff`, `n` increasing on every attempt (the
  global `xid` is incremented and the port bound again each time round, `0xbfc23468` to `0xbfc23498`), bound with command `28161`;
  "tftp bind failed" on failure. A late reply to an earlier attempt therefore arrives at a closed port.
- **Retry on open.** The attempt counter is incremented after the bind and tested (`counter < 5`, `0xbfc234e0`) before the request is
  written (`0xbfc23520` to `0xbfc23550`), so the fifth pass fails without sending: **four read requests, each followed by a wait of up to 30 seconds** for
  the first packet (`0xbfc23788`, `alarm(30)`), about 120 seconds in all, then "TFTP: no response from server" (error 32). 4.0.5G has the
  same structure (`0xbfc26284`). The timeout path in the receive
  routine prints "TFTP timeout" (debug).
- **Receive.** Buffer of 518 bytes. A packet under 4 bytes is dropped ("short packet"). The first reply fixes the server's transfer port
  (its UDP source port) and, if its IP differs from the address used, updates the server address ("TFTP server address changed to").
  Afterwards a packet from another port is dropped ("pkt from server port ... not ...") and one from another IP is dropped ("wrong
  server"); neither sends an error packet.
- **Data blocks.** Opcode 3 (DATA) with block number exactly last + 1 (block 1 first) is accepted: the payload is `length - 4`, a payload of
  fewer than 512 bytes marks end of file, and an ACK (opcode 4, block number; 6 bytes are sent, two more than the 4 needed) is sent for each accepted block. A block with any
  other number is not accepted and the **last** ACK is sent again ("got blk %u, expect %d"). Blocks are always 512 bytes; no
  `blksize` or other option is negotiated; there is no window.
- **Timeouts during the transfer.** Each wait for the next block is up to 30 s; on a timeout the last ACK is sent again; after **five
  consecutive** timeouts: "Server timeout ... Giving up." (error 32).
- **Errors.** Opcode 5 (ERROR) prints "TFTP error: %s (code %d)" and fails the read: with code 5 if the message is exactly the 23-character
  `Device or resource busy`, otherwise 33. Any other opcode is dropped ("invalid TFTP opcode").
- **Close/abort.** The abort routine sends an ERROR packet (opcode 5, code 3, no message text, 6 bytes) to the server.

## ARP and the lower layers (established unless marked)

- **ARP request** (`0xbfc3397c`, `arpwhohas`; its alarm handler is `0xbfc33954`): a 42-byte broadcast frame (destination `ff:ff:ff:ff:ff:ff`, ether type `0x0806`; hardware type
  1, protocol type `0x0800`, lengths 6 and 4, operation 1; sender = our Ethernet address and our IP; target hardware address zero). A
  2-second alarm per attempt, 3 attempts, then "ARP couldn't resolve network address." An ARP input handler exists (ether type `0x0806`
  in the input routine `0xbfc11c38`); that it answers requests for our own address was not read (unknown).
- **Ether input** (`0xbfc11c38`) accepts types `0x0800` (IP) and `0x0806` (ARP), and the trailer-encapsulated range `0x1000` to `0x100f`
  (a BSD feature); anything else is freed.
- **Transmit** pads to 60 bytes (Ethernet page). The MAC for the broadcast destination comes from the ARP layer's table; how the
  IP-broadcast destination maps to `ff:ff:ff:ff:ff:ff` was not read (inferred).
- **Receive** is by polling the descriptor ring from the transfer loops' idle call; there is no interrupt handler traced for the Ethernet
  channel.

## 4.0.5D versus 4.0.5G

Method: both images were disassembled and the BOOTP and TFTP block compared as normalised instruction sequences (branch and jump
targets and large immediates masked), then the Ethernet driver register by register.

- **BOOTP and TFTP block** (`0xbfc21ce0` to `0xbfc23ec4`, 1854 instructions in 4.0.5D, 1857 in 4.0.5G, similarity 0.98): the only
  differences are in the request builder and sender, all about the `secs` field: `secs` is stored as 5 at build time (a halfword
  store at offset 8, `0xbfc25cf8`), and each timeout adds 5 to it (`0xbfc25e0c` to `0xbfc25e18`).
  Everything else (strings, limits, ports, retries, reply checks, TFTP) is identical. The alias table and the manufacturing
  auto-boot table are identical.
- **Ethernet driver**: the chip control byte (`0x10` in 4.0.5D, `0x37` in 4.0.5G) and a carrier test that is live only in
  4.0.5G (Ethernet page). The reset, station-address and receive-command sequences are identical.

A server that needs `secs` to be non-zero (some relay agents and servers only answer after a configured delay) would answer 4.0.5G and
ignore 4.0.5D's first requests; this is a consequence of the field, not something observed.

## QEMU test hooks

- Boot string `bootp()host:file`: the first frame on the wire is a 342-byte Ethernet frame (14 + 20 IP + 8 UDP + 300 BOOTP) broadcast from
  port 68 to port 67, op 1, chaddr = NVRAM bytes 250 to 255, `ciaddr` = the stored `netaddr`.
- Four unanswered BOOTP requests 5 s apart, then "No server for host"; a reply with the wrong xid or a 299-byte reply is ignored.
- A reply with `yiaddr` set changes `netaddr`; a reply with an empty file fails the open.
- TFTP: RRQ to port 69 with `octet`, retried every 30 s from a fresh source port, four times; first DATA from another source port moves the transfer to that port; a 511-byte payload ends the
  transfer; a duplicate block makes the PROM re-send its last ACK.

## Unknown

Also in [questions/ip20-ethernet.md](../../questions/ip20-ethernet.md).

- How the System Maintenance Menu's Install and Recover paths and autoboot with a network `OSLoadPartition` build their file names.
- Whether the PROM's ARP input answers requests, and how the IP-broadcast destination maps to the broadcast MAC.
- Whether the `setenv` of `netaddr` after a BOOTP reply is stored in NVRAM or only in the RAM copy (the call chain reaches the NVRAM
  routines but was not read to the store).
- Whether a reply with `siaddr` zero is handled anywhere (read as left at zero).
- The header and layout of the tape-directory (`tpd`) block.

## Review (2026-11-23)

Examined revision `1b211b59` of this page against both PROM images (4.0.5D `e6e1f1ed...f97f82f`, 4.0.5G `ae35c097...939bd`),
disassembled whole with the retools toolchain's MIPS objdump (the Ghidra scripts were not run). The 4.0.5D and 4.0.5G BOOTP and TFTP
blocks were also aligned instruction by instruction: the only differences are the `secs` stores and the shifted addresses. Scope: the
alias table and parser, `bootpopen` splitting and limits, the manufacturing auto-boot table, the request layout and sender, the reply
check and fields, the TFTP client, ARP. Not re-checked: the menu and autoboot paths, `tpd`, `setenv` storage.

Confirmed from the code: BOOTP only (no aligned `0x8035` in 4.0.5D; the 4.0.5G byte matches are odd-offset coincidences); the 300-byte
request, ports 68 to 67, zero vendor area; the four-field reply acceptance test (length at least 300, op 2, xid, chaddr) and nothing
more; `yiaddr` stored back into `netaddr`; `siaddr` as the TFTP server; the reply's file name replacing the typed one and an empty one
failing; `$srvaddr` skipping BOOTP; octet-mode lock-step 512-byte TFTP, port 69, server port taken from the first reply, ERROR
aborting; ARP three attempts 2 s apart; the alias table and the grammar and length limits; `diagmode` M1 to M6; the 4.0.5G `secs` field.

Corrected in the follow-up commit: BOOTP sends four requests, not five (the counter is incremented before the `< 5` test), about 20 s;
the TFTP open sends four read requests, each with a 30 s wait, and rebinds a fresh source port every attempt; the 4.0.5G address
offset is `0x2d90` only up to the request builder (`0x2d94` for the sender, `0x2da4` from the reply check on).
