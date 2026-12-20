# R3000 Indigo (IP12): where the Ethernet station address comes from

The IRIX 5.3 kernel prints `ec0: machine has bad ethernet address: 00:00:00:00:00:00` when the address it was given is not an SGI one. This page follows the address from the integral Ethernet
driver back to the PROM and the serial EEPROM, and says what it takes for a model to supply one.

Labels are **established**, **observed**, **software expectation**, **inferred**, **approximation** and **unknown** per [AGENTS.md](../../AGENTS.md). Tag **[binary]**: PROM 4.0.1 Rev C (070-8088-003, sha256 `00b95651...54c01`; addresses are its own, Rev D and
070-8086-002 checked for the entry points) and the IRIX 5.3 IP12 objects `kernel.o` (`.text` offsets, identified in [ip12-binaries.md](../../references/ip12-binaries.md)) and `if_ec2.o`. The shipped header
`IP12nvram.h` names the EEPROM layout. Nothing was run or measured on a board. No IRIX source was read.

## Answer

The station address is six bytes of the board's serial EEPROM, at byte offsets 122 to 127, the last six bytes of its 128. The kernel does not read the EEPROM for the first interface: it asks the PROM through a fixed
PROM entry, and the PROM reads those six bytes. The PROM's `setenv eaddr` does not feed it. **Established [binary]** for every step below.

| Step | Where | What it does |
|---|---|---|
| 1 | kernel `mlreset` (`kernel.o 0x2624`) | calls `init_sysid` (`0x2304`) before `load_nvram_tab` |
| 2 | `init_sysid` | calls `prom_eaddr` (`0x1410`) with the address of the kernel variable `eaddr` (6 bytes), then packs bytes 2 to 5 into the 32-bit system id word and formats the six bytes as text into `arg_eaddr` |
| 3 | `prom_eaddr` (`0x1410`) | raises the interrupt level (`spl7`), calls the PROM through the fixed entry `0xbfc001a8`, restores the level |
| 4 | PROM entry `0xbfc001a8` | a `j` to `0xbfc0b838` (Rev D `0xbfc0c0d8`, 070-8086-002 `0xbfc0b948`), which calls the EEPROM reader `0xbfc0c128` with start 122, count 6 and the caller's buffer |
| 5 | `0xbfc0c128` | reads whole 16-bit EEPROM words through `0xbfc0bb14` and splits them into bytes, high byte first (word 61 holds bytes 122 and 123) |
| 6 | `0xbfc0bb14` | bit-bangs one word read of the serial EEPROM through the HPC1 byte at `+0x1bf` (clock bit 2, chip select bit 1, data in bit 4, data out bit 3), the command `0xc000` plus the word index |
| 7 | `if_ec2.o if_ecedtinit` (`0x2540`) | for unit 0 copies `eaddr` into a local buffer (`bcopy`, `0x26bc`); for a later unit reads the option board's own EEPROM words 125, 126 and 127 through `get_nvreg`, after pointing `cpu_auxctl` at that board's HPC1 `+0x1bf` (`0x26e0` to `0x2718`) |
| 8 | `eaddr_ok` (`if_ec2.o 0x24c8`) | accepts the buffer only if its first three bytes are `08:00:69` or `00:00:1d`; otherwise `ec%d: machine has bad ethernet address: %s` (format at `if_ec2.o` `.rdata+0x31c8`) and the interface is skipped |

The EEPROM is an NMC93CS46 class part, 64 words of 16 bits (the header says so), and `NVOFF_ENET` is `NVLEN_MAX - 6` = 122 in the header's region it calls write protected ("everything past this point"). The unit-0 path
therefore never sees a blank or unset address as anything but whatever the PROM returns: the PROM entry applies no default and no validity check, so an unprogrammed part gives the kernel its raw bytes
(all zeros in the model, and all ones in a part left erased, both rejected by step 8). The 5.3 kernel has no other route to the address: its `eaddr`, `arg_eaddr` and `prom_eaddr` are the only address-source symbols;
the other `eaddr` names are the UUID code's.

## What the PROM does with it

- **Reads it.** Step 4 above, and the monitor's own Ethernet driver at `0xbfc2dcb8`, which calls the same reader at `0xbfc2dcf8` and copies the six bytes into its interface structure. It checks **only the first byte**, against 8; any
  other value prints `ec0: bad ethernet address %s` (string at `0xbfc3f42c`) and the network device fails to open. So a network boot with an address starting 08 passes the PROM and may still be refused by the kernel
  (the kernel accepts only the full prefixes `08:00:69` or `00:00:1d`, given above).
- **Initialises it.** Only the monitor command `eaddr`, whose table entry points at `0xbfc14aa0`. With no argument it prints `Ethernet address is xx:xx:xx:xx:xx:xx` from the six EEPROM bytes (`0xbfc14c6c`, reading byte by
  byte through `0xbfc0bfc4`). With one argument it parses six colon-separated hex pairs (`0xbfc14b08`; anything else returns 1) and writes each byte to offset 122 plus its index through `0xbfc0c274`, then prints the result.
  The write routine sends the write-enable command, the word, waits for the part's ready line and disables writing, once per word, and on success rewrites the checksum byte (below). A write the part refuses returns nonzero and the
  command fails. No other PROM path stores to offsets 122 to 127: the other callers of the write routine take their offsets from the 15-entry variable table, which ends at `cmd` at offset 122 with length 0 (table at `0xbfc307e0`, 28-byte
  entries of name, default string, offset and length).
- **Does not use `setenv eaddr`.** The variable table has no `eaddr` entry. `printenv eaddr` after `setenv eaddr 08:00:69:...` shows the string (a run of this PROM in the emulator did exactly that on 2026-11-30 and the kernel
  still printed an all-zero address) because an unknown name is just a stored string; the kernel's route above never reads it. The command to use is `eaddr 08:00:69:xx:xx:xx` at the `>>` prompt. **Inferred** for "an unknown
  name is a stored string" (the emulator run, not the setenv code); **established** that no table entry and no reader exists.

## The checksum around it

The write routine ends by recomputing a one-byte checksum over the whole 128 bytes and storing it at offset 49, unless the write was to offset 49 itself (`0xbfc0c474` to `0xbfc0c498`). The routine is `0xbfc0b860`: start at `0xa5`; for each of the 64
words, XOR in the word's high byte XOR its low byte (for word 24, the one holding bytes 48 and 49, only the high byte), then rotate the running byte left by one; the result is the checksum. So the six address bytes are inside
the checked range: programming them changes the checksum, and an image built by hand needs the byte at 49 recomputed. The start-up check (`0xbfc01238`) recomputes it and compares it with byte 49 (twice, the second time after a retry
call), then returns byte 1 masked with `0x56`; byte 1 holds the state value `0x56` that `0xbfc012c8` writes. A mismatch prints `NVRAM checksum is incorrect:` and `reinitializing the NVRAM.` (strings at `0xbfc309ed` and
`0xbfc30a0c`). What the reinitialisation writes was not traced past the variable table, so whether it rewrites 122 to 127 is **unknown**; the table gives it no entry there. **Established** for the algorithm and where it is called.

## What a model needs

- A 128-byte serial EEPROM behind the HPC1 byte at `+0x1bf`, with the six bytes at offsets 122 to 127 readable through the NMC93CS46 command sequence the PROM uses (the model that already boots the PROM's variable table has most of this).
- To make `ec0` come up: either preload bytes 122 to 127 with an address starting `08:00:69` (or `00:00:1d`), byte 1 with `0x56` and byte 49 with the checksum above, or start the PROM monitor and give `eaddr 08:00:69:xx:xx:xx`, which needs
  the part to accept word writes (a write-protected or read-only model makes the command fail with a nonzero return). qtest: write the six bytes by command, read them back by word, and check the PROM's `eaddr` output.
- Option boards on later units read EEPROM words 125 to 127 of their own HPC1; a model with no option board has none.

## Still unknown, and what would settle it

- What a physical part returns when blank, and whether a shipped board's six bytes were programmed once or locked with the part's protect register. The header names the protect-register commands (`SER_PREN`, `SER_PRWRITE`, `SER_PRDS`) and says the
  region is write protected, but no PROM path was found that issues them. Route: a read-only dump of an Indigo's EEPROM (needs an approved plan) or a PROM image with a manufacturing tool.
- Whether the reinitialisation path touches 122 to 127. Route: read `0xbfc012c8` onward and the routine the checksum-failure message leads to.
- The R4000 board's equivalent: its kernel has `prom_eaddr` and `arcs_eaddr` symbols and the same `if_ec2` structure, but the path there was not traced for this page. Route: [IP20 Ethernet](../ip20/ethernet.md) already covers its firmware side.
- Why the kernel accepts `00:00:1d` beside `08:00:69`; no shipped string or header names its owner. Route: none in held software.
