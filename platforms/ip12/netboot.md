# R3000 Indigo (IP12): releases, boot and network install

Which IRIX release carries a kernel for this board, what the 4.0.1 PROM does to boot or install over Ethernet, and the file names involved. The R4000 board's
[network boot page](../ip20/netboot.md) is the model; the two PROM generations share no code that matters here (a mnemonic-level comparison of the R3000 PROM's
network code against the 4.0.5D image found about 40 per cent of instructions in common and no run longer than 41 matching instructions), so nothing there carries over without being re-read.

Labels are **established**, **observed**, **software expectation**, **inferred**, **approximation** and **unknown** per [AGENTS.md](../../AGENTS.md). Source: PROM 4.0.1 Rev C (070-8088-xxx, sha256 `00b95651...54c01`; addresses are its own)
read from its disassembly, and the IRIX 5.3 network-install tree and `eoe1` subsystem described in [ip12-binaries.md](../../references/ip12-binaries.md). Nothing was run.

## Which release has an IP12 kernel

- **IRIX 5.3 is the newest release held that carries one, and the only one held.** Its `eoe1` subsystem has 139 files tagged for the R3000 Indigo board (`CPUBOARD=IP12` or an `IP12` path): the linkable kernel set under
  `usr/cpu/sysgen/IP12boot/` (the objects and archives `lboot` links into `/unix` at install time; there is no prebuilt IP12 `unix` in the held tree), the standalone programs `stand/sash`, `stand/fx` and the two
  `stand/ide` diagnostics, the graphics libraries for the LG1 and GR2 boards, and the `IP12.h`, `IP12addrs.h` and `IP12nvram.h` headers. [binary, established]
- The 5.3 release notes in that tree list the Indigo and the 4D/30 and 4D/35 among the supported systems for several subsystems (for example the digital-media and Explorer notes). The held IRIX 6.5.30 media has no IP12 directory. No 5.2, 6.0, 6.2, 6.3 or 6.4 media is held, so the end of support is **unknown** here; IRIX 4.0.x is where the board started (inferred from the PROM
  version string `4.0.1`), and no 4.0.x or 5.0 to 5.2 kernel is held. A release that would carry one: IRIX 5.2 or earlier on R3000 media, or IRIX 4.0.5, none held.
- **Not held: the installer's miniroot.** The network-install tree's `dist/mr` is a zero-length file, so the 5.3 installation miniroot cannot be run from what is held; `dist/sa` (28.9 MB) holds the standalone programs by name
  (`sashARCS`, `sash.IP12`, `sash.IP17`, `sash.IP4`, ..., `fx.IP12`, ...; its internal format was not read). The tree's top-level `stand/` directory has `sash.IP12` (249280 bytes) and `fx.IP12`, identical by sha256 to the `eoe1` copies (`ee6ded09...`, `f9967ae3...`), and no `ide.IP12` (the R3000 diagnostics are in
  the volume header, `stand/ide` with the field diagnostic's two variants). [binary, established]

## How the PROM boots and installs

[binary, established for the strings and routines named; the concatenations are read, not run]

- **Device names.** The PROM's device table has `bootp` ("Ethernet with BOOTP/TFTP protocols", `0xbfc339f8`), `dksc` (SCSI disk), `tpsc` and `tpqic` (tape), `cdsio`, `gfx`, `tty` and a pseudo console. The
  PROM carries the string `dksc(0,1,8)sash` (`0xbfc309b0`); the boot file comes from the environment variable `bootfile`, with `$bootfile not set` as the failure. The diagnostics load from the volume header's
  `stand/ide` through `dbootfile`.
- **Install menu (`0xbfc13030` to `0xbfc131f8`).** "Select device for installation" lists disk, CD-ROM and tape devices found; a network install prompts `Enter the hostname of the server that has the installation
  software (e.g. hostname:directory):`, a tape install `Enter the hostname of the server with the tape drive`. For the network case the routine prepends `bootp()` to what the user typed unless it already has a `(`, and appends
  `/sa(sash.` plus the board's name from a table (selected by inventory code 7, `0xbfc11e00`) and `) --m`. There is no literal `sash.IP12` string: the PROM builds it from the fragments `sash.`, `(sash.` and `--m` plus a board-name table that holds `IP12` at offset 212204. Composed, the string handed to the boot command is **`bootp()<host>:<dir>/sa(sash.IP12) --m`**:
  the file `sa` is the standalone archive in the install directory, `(sash.IP12)` selects its member, and `--m` asks sash for the miniroot. The exact order of the fragments was not run (**inferred**); `bad sash filename
  format, can't load ide` is the error for a malformed member name.
- **Variables.** `netaddr` (an address of the form the PROM validates, with warnings `'netaddr' is set to the default address` and `$netaddr is not a valid Internet address`), `srvaddr`, `gateaddr`, `hostname` and `eaddr`.

## What it sends and expects

[binary, graded per item; Rev C `0xbfc2b9f8` request, `0xbfc2bb04` send and retry, `0xbfc2bc94` reply check]

- **BOOTP request.** A UDP datagram to port 67 from port 68 (constants at `0xbfc2b2b0` and `0xbfc2b2e4`, **established**), 300 bytes long (`li a1,300` at `0xbfc2ba1c`; **inferred**: the length was not traced to the packet): op 1, hardware type 1, address length 6, transaction id from a generator at `0xbfc2c444`, client address
  `$netaddr`, hardware address the board's Ethernet address, the boot string's host name in the server-name field and its file name in the boot-file field when the string has them. When the interface's flag `0x20` is set and
  `hostname` is non-empty it also writes the word `0xc01a330a` at offset 236 of the packet and the host name from offset 244; what the flag means was not traced (**unknown**), and the R4000 PROMs send no such field.
- **Retries.** The guard is `slti 5` at `0xbfc2bb70`, read as at most five sends (**inferred**: the exact send count was not traced). The wait before each retry is 5, 10, 15 and 30 (the unit was not read; seconds is **inferred**) when the flag is set and 5 otherwise.
- **Reply check.** At least 300 bytes, op 2, the same transaction id and the board's own hardware address in the reply.
- **After the reply.** A non-zero assigned address is applied and stored back in `netaddr`: `Setting $netaddr to %s (from server %s)`. A failure to bind prints `bootp bind failed`.
- **TFTP.** A read request in `octet` mode (**established**) with 512-byte blocks (**inferred**: the block-size constant was not traced) and lock-step acknowledgements; the PROM refuses a backward seek (`Backward seek on bootp device (not supported)`), reports `TFTP error: %s (code %d)`,
  `tftp bind failed`, `tftp receive too large (protocol error)` and `tftpread: internal error, no connection`. That the file requested is the reply's boot-file field, as on the R4000 PROMs, was not re-read here (**inferred**).
- **File names.** The R3000-specific names are `sash.IP12` (inside `sa`), `fx.IP12` and `stand/ide`; no `unix.IP12` name appears in the PROM.

## What stays unknown

- How the miniroot is fetched after `sash --m` (the miniroot is not held); what `sash.IP12` asks the server for.
- The flag `0x20` and the vendor words in the BOOTP request; the retry unit. Route: one real capture of the request on the wire from an R3000 Indigo with a bootp server (needs an Indigo; none is owned), or a run of the PROM image
  under an emulator that models the Ethernet, compared with the code.
- Whether autoboot with a network `bootfile` uses the same routines as the install menu.
