# L1 request `0x0008`, the system serial number: the reply and what the SHub 1 PROM does with it

Question. What does the SHub 1 PROM ask with L1 request `0x0008`, what reply does it accept (the string is 8 characters), what does it do on failure, what does it do with the text, and what does the L1 and Linux side of the same number look like?

**Image and method.** PROM: `shub1snprom.bin` of snprom 10.54 (SAL 5.04, sha256 `51ccf9ad...34617`, flat at `0xffa00000`), read in an `ia64-linux-gnu-objdump` listing of the same bytes. L1: the sysco repository (read at `600ebde8dad1`): `software/firmware/l1/sn2-prom-link-1.62.1.md` (ARM L1 1.62.1, the SN2 compute-brick L1) and `serial-number-requests.md` (ColdFire L1 1.44.0, the formats). Linux: linux-sn2 tag `v7.3-rc3-epic1-sn2-gpu` (`69571599c577`). Nothing was run. The request path and the failure case were first read in [the TIO page, section 15.2](../../../devices/tio/prom-access-shub1.md#152-the-system-serial-number-request-established); this page re-reads them, corrects the failure default, and adds the handling of the text.

**Grades.** *established*: read in the listing or source. *software expectation*: what the PROM or Linux needs. *inferred*: reasoned, reason given. *unknown*: not settled, with the route.

## 1. The request and the reply it accepts (established)

- **Request.** Code `0x0008`, no arguments, so the frame is 7 bytes with no count byte: class and index byte (class 0, request), the 32-bit big-endian destination word `0x0ffff006` (the open target `0x0ffff000` ORed with task 6, the L1's general-request task), the 16-bit code. The wrapper is `0xffa7dda0` (request built at `0xffa7de3c` through `0xffa81f40`, 3 s timeout wrapper `0xffa82c10`, reply interpreted by `0xffa82270` at `0xffa7decc`). The routine that calls it is `0xffaa9d70`, reached from `main_three`'s group of identity requests (`0xffaa03f0`, call at `0xffaa04cc` through `0xffaa9d60`, then the partition request `0x0009` repeated from cache; [L1 request page, step 16](l1-requests.md)).
- **Reply the PROM accepts.** Status 0 (bytes 1 to 4 of the reply frame), argument count 1, that argument of type tag `1` (a NUL-terminated string): the same shape as a `0x0003` reply with one string in place of the two integers. On the wire: `20 | subchannel`, `00 00 00 00`, `01`, `01`, the string bytes, `00`. For an 8-character serial that is 16 payload bytes. Any other status (`-104` is what the ARM and ColdFire L1s return for an empty serial; `-101` for an unknown request), count or tag counts as failure.
- **How much text.** The wrapper copies the string into a 16-byte buffer on the caller's stack (`adds r36=16,r12` at `0xffaa9e50`, so at most 15 characters and the terminator; inferred from the layout, not from a length test). The next consumer reads exactly 9 bytes from that buffer without testing for a terminator (`cmp4.lt 8` loop, `0xffaa9c40`; the loop runs for index 0 to 8). So the text is expected to be 8 characters plus NUL; a shorter string is accepted and the extra bytes are whatever the buffer held. No character-class or length test is applied to the text (established: no compare against it anywhere in `0xffaa9d70` or `0xffaa9b50`).

## 2. What the PROM does when the request fails (established, corrected)

On a nonzero wrapper result (`cmp4.eq 0` at `0xffaa9e40`, success branches to `0xffaa9f00`):

1. Unless CPU ID register 2 equals the simulator marker `0xaeeeeeee8badbeef` (`movl` at `0xffaa9e86`, `mov r15=cpuid[2]` at `0xffaa9e90`, compare `0xffaa9e9c`), it prints `WARNING: unable to retrieve system serial number` (string `0xffbb60f8`, call `0xffaa9ebc`). The print is not fatal.
2. It copies a default text into the buffer with `0xffa14f90` (a string copy by its use; inferred): `00000000` (`0xffbb6140`) when it printed, and `N0000105` (`0xffbb6130`) when the simulator marker skipped the print. The earlier page gave `00000000` for both; the listing selects the source string by the same compare: the branch at `0xffaa9eac` skips both the print and the reload of the second source (`addl r37=-1973952` at `0xffaa9ed0`), leaving the `N0000105` loaded at `0xffaa9e6c`.

The Altix IO topology table prints the string as `Serial Number:%s` (format at `0xffbd00d9`); a failed request shows `00000000` there. That the printed text is the decoded copy from section 3 is inferred (the print site was not traced).

## 3. What the PROM does with the text (established for the store; inferred for the reason)

`0xffaa9b50(text, record)` stores a salted copy and `0xffaa9c90(copy, out)` recovers it. In the encoder:

- `salt = strtoul(text + 1, 0, 0) * t`, 64-bit, where `strtoul` is `0xffa154a0` (a string-to-integer routine by its digit and letter handling; called with base 0, so `0`-prefixed digits parse as octal and a non-digit stops the parse) and `t` is `0xffa0da70`, the PROM's time in microseconds (the local `0x81_101c_0000` count times the period field).
- The record gets the 8-byte salt at `+0`, then nine bytes at `+8`: `out[i] = (text[i] + salt + k[i mod 8]) mod 256` for i = 0 to 8, with `k` the 8 bytes `17 1d 1f 25 29 2b 2f 35` at `0xffba2060` (`addl -2056096`, `0xffaa9bf6`).
- The decoder reads the salt and subtracts the same per-byte value mod 256 (`0xffaa9cc0` to `0xffaa9d4c`).

The record is the one the PROM keeps at the node-information pointer (`[0x1000040] + 152` through `0xffa1c2e0`, `0xffaa9f40`). The getter `0xffaaa160` decodes it into a caller buffer (tail branch `0xffaaa22c`) and is called from `0xffb1c74c` (a 12-argument handler body in the SAL runtime region) and `0xffb4476c`. That `0xffb1c6c0` is the handler for SAL `SN_SAL_SYS_SERIAL_GET` (`0x02000038`) is inferred from the shape (a text buffer returned to the caller); the dispatch was not traced. Why the PROM salts the copy is unknown (the first 8 bytes are a function of the boot-time clock, so the stored bytes differ every boot).

## 4. The L1 side and Linux

- **ARM L1 1.62.1** (the SN2 compute-brick L1; handler `0xc9ddc`, identical in 1.60.3, established in full in sysco): status 0 and the system serial as a string, taken from a per-brick hook or non-volatile setting 13; status `-104` when the text is empty. The request is not validated on read.
- **Format of the stored value** (ColdFire L1 1.44.0, Origin 300 and 350 family, sysco `serial-number-requests.md`): 8 characters and a NUL; the first a letter fixed per brick family (`M` for the 2U Origin 350 profile), the second `0` to `3`, then six digits; there is no checksum; it is enforced on `serial set` and at power-up, not on request `0x0008`. Which letter an Altix or Prism L1 accepts, and the factory default of setting 13 on those bricks, are not read (the ARM settings-defaults page has no serial entry); a blank L1 returns `-104`.
- **Linux** (software expectation): the serial is reached only through SAL `SN_SAL_SYS_SERIAL_GET` (`0x02000038`, `arch/ia64/include/asm/sn/sn_sal.h:57`, `ia64_sn_sys_serial_get(buf)` at `:549`), called lazily by `sn_system_serial_number()` (`:560`) into a 128-byte `sn_system_serial_number_string` (`arch/ia64/sn/kernel/setup.c:79`), and read only by `/proc/sgi_sn/system_serial_number` (`arch/ia64/sn/kernel/sn2/sn_proc_fs.c:21` to `:62`). Nothing in the boot path depends on its value.

## 5. Implementer checklist

1. Answer `0x0008` (task 6, no arguments) with status 0, count 1, tag 1 and exactly 8 printable characters. For the Altix and Prism families use the family's letter, then `0`..`3`, then six digits (inferred from the ColdFire rule; the ARM rule is unread). `L0000000` style values are accepted by the PROM.
2. Do not answer with an error unless the aim is to see the warning: the PROM then prints `WARNING: unable to retrieve system serial number` and continues with `00000000`.
3. Expect `Serial Number:<text>` in the topology table and, in a guest, the same text from `/proc/sgi_sn/system_serial_number` through SAL `0x02000038` (the PROM's SAL handler for it was not traced).
4. A model that runs the PROM under the simulator CPU marker never sees the warning and gets `N0000105` after a failed request.

## Still unknown, and what would settle it

- **What a real Altix or Prism L1 returns, and its letter and default.** Route: ARM L1 1.62.1 setting 13 defaults (decode the default-record writer in sysco), or a captured `serial` output of an Altix or Prism.
- **Where `Serial Number:%s` takes its text from, and whether the PROM's `0x02000038` handler is `0xffb1c6c0`.** Route: trace the callers of `0xffaaa160` and the SAL dispatch index for `0x38`.
- **Why the stored copy is salted with the boot clock and keyed to the serial's digits.** Route: callers of the getter; a PROM licence or ownership check would show there.
- **Whether `0xffa14f90` is a plain string copy.** Route: read its body (not read).
