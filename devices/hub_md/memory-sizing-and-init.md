# How the IP27 PROM sizes and starts the Hub's memory

Also searched as: memory bank probe, bank size probe, back-door probe, decoder widening, `MD_MEMORY_CONFIG` bank
fields, directory SIMM (premium or standard), DIMM mode initialisation, memory and directory initialisation engine.
This page covers the Hub memory and directory unit (offsets `0x200000` to `0x2000ff`, see
[README](README.md)). The basis is the public IRIX 6.5.7 source of the IP27 PROM's memory code (established for that
source; the shipped 6.156 image was not re-read step by step, so a different PROM release is inferred to match).

## What is and is not hardware-assisted

There is **no hardware engine that fills memory or the directory**. The PROM does three separate things, in this order
(established):

1. **DIMM mode words.** For each of the 16 select values (two per bank, memory and directory) it writes
   `MD_MEM_DIMM_INIT` (`0x200090`) and `MD_DIR_DIMM_INIT` (`0x200098`) with the select in bits 35:32 and the value
   `0x29` in the 12-bit mode field. These two registers only load a per-DIMM mode word. They start no fill.
   That the word is an SDRAM mode-register value is inferred from the name.
2. **Refresh on, then wait.** It stores the refresh enable (bit 63) plus a threshold of 15 620 ns worth of Hub clocks
   into `MD_REFRESH_CONTROL` and sleeps about ten refresh periods, because DRAM must not be touched before two
   refresh cycles have passed. It then writes the outgoing-queue size register `MD_MOQ_SIZE` with `0x3212`.
3. **Contents by software stores.** Directory and protection entries are written by a store loop through the back
   door (below); each pass writes 64 protection doublewords, then 32 two-doubleword directory entries. Each directory entry is written as state "unowned" with the
   AX bit (bit 7) set and a zero high word, and each protection entry as read/write (code 6) for the processors
   and, in the premium format, for I/O as well. Directory writes carry bit 63
   (`MD_DIR_FORCE_ECC`) so the Hub stores the supplied ECC rather than recomputing it. Memory itself is cleared by an
   ordinary store loop with `MD_MEMORY_CONFIG` bit 29 (ignore ECC) set, so the Hub computes fresh ECC on each write;
   the bit is put back afterwards and the error latches are read to clear them. A separate store loop that would
   seed the ECC bytes through the back door exists in the source but is compiled out.

## The back door

The directory, the protection table and the ECC bytes of a node's memory can be read and written through the
Hub-special space at three quarters of the node's address window (directory and protection, high word of each entry
at +8) and one half (ECC). The address of an entry is a fixed bit shuffle of the memory address; the layout is in
[the Bedrock memory page](../bedrock_md/README.md) for the later chip and in the IRIX address header for this one.
The directory entry holds 48 bits in the premium format and 16 bits in the standard format.

## The bank size probe (`mdir_config`)

This is the step that decides which of the eight banks exist and how big they are (established, IRIX source):

1. **Widen the decoder.** The PROM ORs all eight three-bit bank size fields (bits 23:0 of `MD_MEMORY_CONFIG`) to 7
   (512 MB each) and sets the premium-directory bit 28. The purpose, stated in the code, is that an access to a bank
   that is not fitted must not raise an address error, and that the upper half of a premium entry can be read.
   There is **no fault guard** around the probe: it relies on the widening.
2. **Probe each of banks 0 to 7**, always all eight, no early exit. For one bank it reads the back-door directory
   entry at the bank's base, then: saves the entry and the doubleword after it; writes the pattern
   `0x5555555555555555` with bit 63 (`MD_DIR_FORCE_ECC`) also set, to the entry, and zero with bit 63 set to the doubleword at +8 (the zero is there so a
   floating bus cannot hold the pattern by accident); reads the entry back; restores both. If the 48-bit read-back
   equals the pattern, the bank has premium directory memory; else if the low 16 bits equal the pattern's low 16
   bits, standard; else **the bank is absent**. An absent bank gets size code 0 and the loop moves to the next bank.
3. **Size a present bank.** Starting at 512 MB and halving down to 32 MB it picks the first size at which the entry
   half a bank away does not alias the base entry (writes `0x5555` to one and `0xaaaa` to the other and checks the
   first kept its value) and reads back the same directory type. Two special cases then use real memory: a
   512 MB result is checked by writing to the base and 64 MB above it and demoted to 256 MB if the base was
   overwritten; a 64 MB result is checked the same way at 32 MB and becomes 32 MB if it aliases.
4. **Write the answer.** The final value is the original word with the bank fields replaced by the probed sizes and
   the premium bit set only if every fitted bank is premium. Mixed standard and premium banks are all treated as
   standard, and finding no memory prints a message. The widened value is **not** restored: it is overwritten.

Consequence for a model (established from the code): the probe tells an absent bank from a present one **only** by
the read-back. An absent bank's back door must therefore accept the writes without faulting and must not return the
written pattern in its low 16 bits; zero and all ones both qualify. A back door that reads back what was written
makes every bank look present, and the sizing walk then touches real memory in banks that do not exist.

## Open

- Whether the Hub raises any error latch (`MD_MISC_ERROR`, `MD_DIR_ERROR`) for a read of an absent bank's back door
  while the decoder is widened. The PROM clears the latches after the probe by reading their clear aliases and
  discarding the value, so the source does not say. Unknown; a read of those latches on a machine with a missing bank would settle it.
- The meaning of the mode word `0x29` field by field. Unknown; no SDRAM part number is held.
