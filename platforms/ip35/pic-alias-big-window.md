# IP35 kernel: how a Bedrock processor reaches a PIC's memory aliases at 0x4000_0000 and 0xc000_0000

Question. A PIC's memory aliases sit at widget offsets of 1 GiB and more (`0x4000_0000` and `0x8000_0000` on head 0,
`0xc000_0000` and `0x1_0000_0000` on head 1; see [the PIC page](../../devices/pic/README.md#pic-widget-space-and-pio-windows)).
A Bedrock's small window per widget is only 16 MiB. How does the shipped IP35 kernel reach an alias, which Bedrock
registers does it write, and what processor address results?

Method: two linked IRIX 6.5.30 IP35 kernels with symbols, both read with a MIPS disassembler. Image A is 13,104,040 bytes (sha256
`412a1aae553a348376bc30cacbaf65044de1745d30222f02ec5f88297dcb1dfa`), image B is 14,238,624 bytes (sha256
`8404e226a649c622ebefe452a234566d74cbb81e802d793f22acdcbab518b9a8`). The three routines are instruction-for-instruction the same in
both; only call targets, small-data offsets and the link address of the second and third routine differ. Addresses below are
image A's, with image B's where they differ. `hub_piomap_alloc` (`0xc000000000062214` in both, 792 bytes, read in full),
`pcibr_piomap_alloc` (A `0xc00000000009f1e4`, B `0xc0000000000976b4`, 636 bytes, read in full) and the PCI-address-to-crosstalk-address
routine it calls (A `0xc00000000009e910`, B `0xc000000000096de0`, 2260 bytes, no symbol in either; the PIC branches read in full, the
rest skimmed). Compared against the public
IRIX 6.5.7 source's Origin 2000 version of the same algorithm (`irix/kern/ml/SN/io.c`, `hub_piomap_alloc`;
`irix/kern/sys/SN/SN0/addrs.h` and `hubio.h` for the window arithmetic). Nothing was run. The register facts are in
[devices/hub/io-interface.md](../../devices/hub/io-interface.md) and
[devices/crosstalk/host-ends.md](../../devices/crosstalk/host-ends.md); this page adds the sequence.

## Answer

1. **The small window cannot reach an alias. Established.** `hub_piomap_alloc` returns the widget's permanent small-window
   mapping only when the request ends at or below `0x100_0000` (16 MiB: the test is a compare against `lui 0x100` at `0x622b0`);
   anything larger takes the big-window path. The source has the same split.
2. **The big-window path. Established (kernel binary and public source agree).**
   - A request may not cross a 512 MiB boundary, and the crosstalk address is rounded down to 512 MiB.
   - There are six allocatable big windows, numbered 0 to 5 (the allocation loop at `0x6235c` stops below 6); the seventh
     translation entry, number 6, stands in for widget 0's small window (public source: `SWIN0_BIGWIN`, `irix/kern/sys/SN/SN0/hubio.h`;
     not traced in the IP35 kernel or PROM here).
   - To establish a window the kernel writes translation entry *n* of the I/O interface block: node-addressed at
     `0x9200_0000_01c0_0000 + (nasid << 33) + 0x160 + 8 * n` (the table word at global-pointer offset `0x8b0` in A, `0x418` in B, is
     `0x9200000001c00000`; the shift is 33 on Bedrock, 32 on the Hub), with the value `(widget & 0xf) << 8 | ((xtalk address >> 29) & 0x1f)`
     (instructions `0x62440` to `0x62464`). Bit 12, the memory-or-I/O space select, is left clear, so the window reaches
     the widget's memory space. The value is read back at once (`0x6246c`); the Hub source says the read-back is how software knows
     the entry has landed.
   - The processor address of window *n* is `0x9200_0000_2000_0000 + (nasid << 33) + (n << 29)`, plus the low 29 bits of the
     crosstalk address (the word at global-pointer offset `0xb00` in A, `0x668` in B, is `0x9200000020000000`). That is 512 MiB windows from node
     offset `0x2000_0000` upward in the I/O space: in the `0x92` prefix, bits 58:57 pick the I/O space and bits 61:59 hold the
     uncached cache attribute, 2 (public source: `IO_BASE` in `irix/kern/sys/SN/SN0/addrs.h`). The public source's
     `NODE_BWIN_BASE` is the same expression with a 32-bit node shift.
   - A request flag (bit 3 of the flags argument) ORs `7 << 59` into the stored address, replacing the cache attribute
     with 7, the processor's "uncached accelerated" algorithm; the small-window path applies the same OR. What the flag means to the PCI layer was not traced.
3. **The PIC alias arithmetic. Established (kernel binary).** For a PIC the PCI-address routine takes a different branch from
   the Bridge and XBridge (the bridge type field at `+0x72` of the soft state equals 2; that 2 means PIC is **inferred**, since
   the branch is the only one that knows head 1 and the `0x82_0000` configuration base). With *a* the PCI memory
   address and the head read from `+0x48`:

   | Request | Head 0 | Head 1 | Limit |
   |---|---|---|---|
   | 32-bit PCI memory space | crosstalk `0x4000_0000 + a` (A `0x9f158`, B `0x97628`) | `0xc000_0000 + a` (A `0x9ef10`, B `0x973e0`) | *a* plus length at most `0x4000_0000` (1 GiB) |
   | 64-bit PCI memory space | `0x8000_0000 + a` (A `0x9f1d8`, B `0x976a8`) | `0x1_0000_0000 + a` (A `0x9f114`, B `0x975e4`) | same |

   These are the four aliases of the PIC page; the I/O space has no alias, and IRIX reaches I/O only through the device windows
   (the same routine computes those too, at `+0x20_0000` and up). The order in which it prefers a device window to an alias
   for memory was not traced.
4. **So a PIC memory BAR is reached like this. Established as the kernel's procedure.** With *x* = alias base + PCI address:
   pick a free big window *n* (0 to 5); write `(widget << 8) | (x >> 29)` to entry *n*; read it back; then access
   `0x9200_0000_2000_0000 + (nasid << 33) + (n << 29) + (x & 0x1fff_ffff)`.
   Worked values for widget 15: head 0 memory at PCI `0x0010_0000` is *x* = `0x4010_0000`, entry value `0xf02`, window offset
   `0x10_0000`. Head 1 memory at PCI `0x20_0000` is *x* = `0xc020_0000`, entry value `0xf06`. Head 0's 64-bit alias gives entries
   `0xf04` and `0xf05`, head 1's gives `0xf08` and `0xf09`, within the 5-bit slice field (it reaches 16 GiB of crosstalk address).
5. **Locking and sharing. Established for the kernel, not required of other software.** The kernel keeps a per-node table of the six
   windows with hold counts under a lock. Any request may share a window that was set up as fixed (flag bit 0) for the same widget
   and 512 MiB slice; windows set up without that flag are never shared. At most five windows can be fixed, so one stays free. A
   request that is neither fixed nor no-sleep (flag bit 1) and finds no free window sleeps; the others fail. No `sync` is issued
   between the entry store and the read-back; the read-back is the only ordering.

## Not settled

| Item | Grade | What would settle it |
|---|---|---|
| Whether the Bedrock honours a different window size in an "N mode" (256 MiB) configuration | unknown for IP35; the kernel read here uses a fixed 29-bit shift | the Bedrock I/O block specification, or a kernel branch on a mode bit (none seen in these routines) |
| Bridge type value 2 meaning PIC | inferred | the type enumeration in a Bedrock-era IRIX header (the 6.5.7 source predates the PIC) |
| What the flag-8 "accelerated" attribute does on the Bedrock I/O path | unknown | trace its callers |
| The PROM's own mapper for the aliases | not read here | the IP35 PROM maps option-card BARs through device windows (see the PIC page); no alias use was found |

For a loader without the PROM: a PIC option card whose BARs fit a device window (2 MiB or smaller on the first two, 1 MiB on
the others) needs only the widget's small window. Anything else needs the sequence in item 4; the Bedrock I/O interface offers no
other route.
