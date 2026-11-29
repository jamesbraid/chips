# Hub PI: write error type 2 and the error stack record's type width

Three public and shipped sources describe the Hub processor interface's write-buffer error type (status 0 bits 2:0 when
status 1 bit 42 is 1) and the error stack record's type field, and they do not fully agree (devices/hub/README.md,
"Against the public headers").

- Linux `hubpi.h` (db2ddb87143519e20a95aa36c60b36107b736a58) defines write types 0 `WERR`, 1 `PWERR` and 3 `TERR`. The
  shipped kernel's text names 0 write access error, 1 uncached partial write error, 3 timeout and prints 2 as undefined.
  Linux's bus-error handler table in `ip27-berr.c` labels index 2 "PWERR" as well, where the read table has `DERR`.
- Linux's stack record type field is 2 bits (`PI_ERR_STK_TYPE_MASK` `0x3`). The shipped printer reads 3 bits. The Bedrock
  header (Linux v2.5.40 `hubpi_next.h`) has a 3-bit type in both places and defines codes up to 7.

- Reading A: the Hub never produces a write type 2 and the stack type is two bits wide, as Linux's header says. The
  table label and the printer's third bit are then harmless.
- Reading B: type 2 on a write is a real code the sources do not describe, or the stack type is three bits as on Bedrock.
  Unknown which.

Routes tried: the Linux Hub header, the handler table, the shipped text and printer. Next: a Hub specification page for
the write-buffer error conditions, or the callers of `huberror_process_wrb_error` showing whether type 2 reaches a handler.
