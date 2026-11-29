# Hub PI: write error type 2 and the error stack record's type width

Three public and shipped sources describe the Hub processor interface's write-buffer error type (status 0 bits 2:0 when
status 1 bit 42 is 1) and the error stack record's type field, and they do not fully agree (devices/hub/README.md,
"Against the public headers").

- Linux `arch/mips/include/asm/sn/sn0/hubpi.h` (db2ddb87143519e20a95aa36c60b36107b736a58) defines write types 0 `WERR`, 1
  `PWERR` and 3 `TERR`. The shipped kernel's text names 0 write access error, 1 uncached partial write error, 3 timeout and
  prints 2 as UNKNOWN. Linux's bus-error handler table in `ip27-berr.c` labels index 2 "PWERR" as well, where the read table
  has `DERR`.
- Linux's stack record type field is 2 bits (`PI_ERR_STK_TYPE_MASK` `0x3`, line 267 of the same file). The shipped printer
  reads 3 bits. The Bedrock header (`hubpi_next.h`, Linux v2.5.40, read in full) has a 3-bit type and defines read codes 0
  to 7 and write codes 0, 1, 3, 6 and 7. Type 4 to 7 on the IP27 Hub printer is inferred to be an overrun of a 4-entry table
  (see the binary check), not a conflict with the Bedrock codes, whose labels come from the SN1 header.

## Binary check (IP27 kernel)

Binary: `root/IP27/unix` in the re-roots chips tree (MANIFEST-SOURCE commit c5fbdff7). Addresses are virtual, from
`objdump -h` and `_gp` = `0xc0000000014d2170`.

- The type printer is `decode_xrb_err` at `0xc000000000035390`. `dsll32 a4,a0,0x13` and `bltz` (`0xc000000000035390` to
  `0xc000000000035398`) test bit 12, which selects the write table (gp-20128) or the read table (gp-20120). `andi a3,a0,0x7`
  at `0xc000000000035394` masks three bits as the index. `print_spool_entry` (`0xc000000000035428`) calls it at
  `0xc0000000000354a4`. So the shipped printer reads three type bits.
- Write table: the pointer array is at `0xc000000001415f90`. Entry 2 (`0xc000000001415fa0`) points to the string `2 UNKNOWN` at
  `0xc000000001409998` (file offset `0x3f0998`). Entries 0, 1 and 3 point to `0 Write Access Error`, `1 Uncached Partial
  Write Error` and `3 Timeout Error`. Entries 4 to 7 point to `Directory shared`, `Directory poisoned`, `Directory
  exclusive` and `Directory busy shared`, which are not error names.
- Read table: the pointer array is at `0xc000000001415f70`, with `0 Read Access Error`, `1 Uncached Partial Read Error`,
  `2 Directory Error` and `3 Timeout Error`. Its entries 4 to 7 are the write table's entries 0 to 3, so a read with type 4
  to 7 prints a write-table string.
- The format string `02<->00: wrb error type %s` is at file offset `0x3eedb8`. The table strings carry their own numbers,
  so type 2 on a write prints `2 UNKNOWN`. I did not trace the call site of that format string.
- Bounds: nothing in the printer checks the index. `decode_xrb_err` has only the bit 12 branch before its load, and
  `print_spool_entry` passes the whole entry without a compare. The read pointer array ends where the write array begins
  (`0xc000000001415f90`), so read types 4 to 7 load write entries 0 to 3. Write types 4 to 7 load the directory-state
  pointers after them. So a 3-bit index above 3 reads past a 4-entry table into the next array. This is inferred as an
  overrun in the shipped SN0 Hub printer. It says nothing about the Bedrock codes 4 to 7.

What this settles: type 2 prints as UNKNOWN, and the stack type is read as three bits. What it does not settle: whether
type 2 reaches the handler on a real write, and what the read entries 4 to 7 mean on hardware.

- Reading A: the Hub never produces a write type 2 and the stack type is two bits wide, as Linux's header says. The
  table label and the printer's third bit are then harmless.
- Reading B: type 2 on a write is a real code the sources do not describe, or the stack type is three bits as on Bedrock.
  Unknown which.

Routes tried: the Linux Hub header, the handler table, the shipped text and printer. Next: a Hub specification page for
the write-buffer error conditions, or the callers of `huberror_process_wrb_error` showing whether type 2 reaches a handler.
