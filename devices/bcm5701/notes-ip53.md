# BCM5701 on the IO9: buffer-manager start, narrow accesses, revision byte and EEPROM image, from public documents and the PROM

The BCM5701 is a Tigon3 (BCM570x) part that IRIX drives with `tg`, Linux with `tg3` and OpenBSD with `bge`. Public documents and the shipped IP35 PROM add four things to [the BCM5701 page](README.md): what the buffer manager's mode and status registers are documented to do, which firmware waits for which polarity, what no public source says about access widths, and what is known about an IO9 EEPROM image.

Grades follow [AGENTS.md](../../AGENTS.md). Broadcom document `57XX-PG105-R` (2008-01-29, "PG105"); page numbers are its printed numbers. Table 383 and Table 384 (p. 467) and initialisation steps 38 and 39 (p. 152) were read for this page; the other PG105 and driver line citations are carried from a prior note and not re-read.

## Buffer manager registers (established, PG105 p. 467)

| Register | Documented behaviour |
|---|---|
| Mode, `0x4400` | Bit 0 Reset: resets the buffer manager state machine, self-clearing. Bit 1 Enable: "controls whether the Buffer Manager is active"; written to 0 it completes the current operation and cleanly halts, and "until it is completely halted, it remains one when read". Bit 2 Attn_Enable: generates an internal attention when an error occurs. Bit 3 BM Test Mode: must be 0 for normal operation. Bit 4 MBUF Low Attn Enable. Bit 5 Reset RXMBUF Ptr exists on BCM5705, 5788, 5721, 5751, 5752, 5714 and 5715 only, and is reserved on other devices (so not on the 5701). Bits 31:6 read-only zero. |
| Status, `0x4404` | Read-only. Bit 2 Error, bit 4 MBUF-low attention; bits 31:5 other than bit 4 are listed as BM test mode or reserved; bits 1:0 and bit 3 reserved. The guide does not say how an error or low-watermark condition arises. |

PG105 does not state that either register is limited to a newer part, and lists the BCM5701 in the request-size table on p. 470 (Table 389). Applying the common fields to the 5701 is therefore consistent with the guide and with Linux and OpenBSD taking the older-part path.

## Start-up: three consumers wait for set, IRIX waits for clear

- **PG105 (established).** Initialisation steps 38 and 39 (p. 152): set Enable and Attn_Enable; then "poll the Enable bit ... for 10 ms ... The Enable bit will remain de-asserted until the buffer manager starts, at which point it will reflect an asserted state." The 10 ms is a polling budget, not a stated start-up latency.
- **Linux `tg3` and OpenBSD `bge` (software expectations).** Program the mbuf and descriptor pools and watermarks, write `ENABLE | ATTN_ENABLE` (bits 1 and 2, or bit 4 in OpenBSD), then poll bit 1 until it reads set and fail otherwise (`tg3.h` `BUFMGR_MODE` `0x4400`, `ENABLE` `0x2`, `ATTN_ENABLE` `0x4`, `STATUS` `0x4404`, `ERROR` `0x4`, `MBLOW` `0x10`; `tg3.c` lines 10177 to 10240 at `db2ddb87143`; OpenBSD `if_bgereg.h` lines 1548 to 1555, `if_bge.c` lines 1895 to 1949 at `50f3b2c16c5b`).
- **The IP35 PROM's BaseIO monitor (established, 6.210).** It writes `old | 6` to `0x4400`, then calls `0x13080e6c`, which returns success the first time bit 1 reads **set** and, after 51 tries separated by `0x130d5fb8(1000)`, prints `tg_PollBmEnableBit: bm_mode = ...` and `bm_status = ...` and fails; details on [prom-baseio-io9-init.md](../../software/firmware/ip35/prom-baseio-io9-init.md).
- **IRIX 6.5.30 `if_tg.o` (established, re-read in the IP35 object's init routine).** The IP27, IP30 and IP35 objects have the same predicate: write `old | 6` (the store sits in the delay slot of the branch into the loop), then reload and loop while bit 1 is **set**, ten times with a 1000-microsecond delay, then warn that the enable bit did not clear and fail the init. The object checksums are sha256 `d1da340986ed...` (IP27, 199,984 bytes), `0dec82e929558a...` (IP35) and `edd163f3e38a...` (IP30). The other bring-up polls are tabulated on [the BCM5701 page](README.md#bring-up-polls-and-timeouts).
- **Inferred reconciliation.** PG105 describes a start-up interval in which Enable reads de-asserted. A loop that exits on the first read of "clear" would pass on a part that has not yet started, and would time out on a part whose Enable already reads set at once. That reading explains why a driver written to wait for clear works on the real chip, but it is a reading of two documents, not a measurement of a 5701. The latency of the real start-up is **unknown**.

## Access widths (unknown)

No public source says whether a BCM5701 BAR accepts byte or halfword transactions, whether narrow reads have side effects, or whether revisions differ. PG105 lays registers out as 32-bit values and states no rule for narrower cycles; the PCI Local Bus Specification 2.1 (June 1995, printed pp. 9, 27, 29) lets a target limit the widths and byte-enable patterns it accepts and terminate others, which is a bus-level option and not a statement about this chip. Linux uses `readl`/`writel` and OpenBSD `CSR_READ_4`/`CSR_WRITE_4` on the paths inspected, so the public drivers exercise only dword accesses. A PIC forwarding error for a one-byte cycle names the forwarding layer, not the function that owned the address. Dword is the only width any held software shows; the rest is **unknown**.

## The revision byte printed by firmware

The PROM's configuration diagnostic prints `dword at window +8 & 0xffffff` in hexadecimal (see [the IO9 PROM page](../../software/firmware/ip35/prom-baseio-io9-init.md)), so a printed `15` for the BCM5701 is revision byte `0x15`. A published Tezro PROM listing prints `15` for the BCM5701 beside a separate ASIC banner `5701|B5`; the OpenBSD capture of an Origin 350 reads revision `0x15` and chip id `0x105` (B5). PG105 Table 2 (p. 5) lists B5 as revision `0x25`, with `0x15` for A3 (chip id `0x0003`). The OpenBSD capture and, unverified, the Tezro listing give `0x15` with a B5 chip id, so PG105's pairing of `0x25` with B5 does not describe the IO9 part; whether the PG105 table is wrong or the IO9 carries a different stepping label is **unknown**. Linux names B5 as chip revision `0x0105` in the miscellaneous host control register (`tg3.h` lines 118 to 142): that is a different register from the PCI revision byte. The Tezro listing itself was not re-read for this note (unverified; the listing would need citing by title and page before it counts as a second observation), and the PROM's format is read here.

## EEPROM image (unknown)

- PG105 (p. 88, carried) says external NVRAM holds bootcode and configuration, that Broadcom's release images carry default settings, and points to application notes AN500-R (NVRAM map, bootcode, PXE/MBA) and AN200-R (CRC32 details); neither is held.
- Public driver conventions: Linux `tg3.h` lines 2095 to 2164 separate "Hardware Legacy NVRAM" and "Hardware Selfboot NVRAM" layouts (selfboot configuration word at `0x04`, a directory from `0x18` to `0x78` in 12-byte entries); `tg3.c` lines 13090 to 13148 checks the legacy bootstrap and manufacturing CRC regions and then VPD; OpenBSD names the MAC offset `0x7c` and hardware configuration offset `0xc8` (`if_bgereg.h` lines 2470 to 2490) and reads the MAC at `0x7e` (`if_bge.c` lines 2968 to 3010). None says which layout, capacity or contents the IO9 part uses.
- No complete IO9 EEPROM dump, Broadcom release image or board-labelled capture was found in the held library or in bounded public searches of an archive index, a code host and the IRIX forums; that is a bounded search result, not a proof that none exists. A foreign card's image cannot be treated as an IO9 default by changing its MAC and manufacturing fields.
- What IRIX does about the station address (read at BAR `+0x410` after the boot code's handshake, never the EEPROM) and how Linux and OpenBSD read it (the `0x7e` offset is a serial-EEPROM byte offset reached through `0x6838`/`0x683c`) are on [the BCM5701 page](README.md#station-address-and-eeprom).
- Software expectation (binary-only inspection of SGI's OLNET 2.5 `olenet` diagnostic, 286,464 bytes, SHA-256 `b247134e2acf3bbd95a4d1480c9a7601be3890af080cf811c467edfcefb3f23d`): it has PROM dump and program operations that take an external `PROM_NAME` file and a conversion operation with an IO9 selection. The conversion reads 71 words from EEPROM offset `0x74`, edits them and writes the same range through `0x18f`, and computes a checksum over the first `0x88` bytes of that buffer, the checksum word sitting at EEPROM `0xfc`. It does not write below `0x74`, so it edits an existing image and cannot create one. The IRIX 6.5.30 IP35 and IP30 `tg` driver objects contain neither `66 99 55 aa` nor `aa 55 99 66`, which rules out an obvious literal embedded signature, not an encoded image. The `0x669955aa` signature value is Linux `tg3`'s (header line unverified here). The Ortega BCM5719 public specification (a later chip in the BCM5717 family) describes an NVM header, boot stages, checksums and a typical 512 KiB flash; do not transfer those fields or that capacity to the BCM5701. Broadcom AN500 and AN200 were not retrieved. Unknown: the fitted IO9 EEPROM part, capacity and contents; would be settled by an attributable IO9 dump or a matching image-building specification.

## Unknown

| What | Route |
|---|---|
| Real start-up latency of the buffer manager and the value Enable reads meanwhile | an observation of `0x4400` after the write on a real 5701, or Broadcom's errata |
| Narrow-cycle response of the BAR | a controlled access on a real part |
| Why PG105 pairs B5 with `0x25` | a third capture, or a configuration dump of an IO9 controller |
| IO9 EEPROM contents | an attributable dump with the board identity |

## Sources

- Broadcom, *BCM57XX Host Programmer's Interface Specification*, 57XX-PG105-R, 2008-01-29, printed pp. 152, 467 (read); pp. 5, 88, 470 (carried).
- PCI Special Interest Group, *PCI Local Bus Specification* revision 2.1, 1995.
- Linux `db2ddb87143` `drivers/net/ethernet/broadcom/tg3.c`, `tg3.h`; OpenBSD `50f3b2c16c5b` `sys/dev/pci/if_bge.c`, `if_bgereg.h`; OpenBSD SGI `2df91d80c104`.
- IP35 PROM 6.210 BaseIO monitor (sha256 `f903b3ce33b86c286f168ba43395f36a0073c24b1d4e703adce240f683b8c2d7`); IRIX 6.5.30 `if_tg.o` objects as listed.
