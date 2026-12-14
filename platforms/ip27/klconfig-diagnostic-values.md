# KLCONFIG diagnostic values (`diagval`) on a Hub component

Also searched as: diagval, `brd_diagval`, `klinfo` diagnostic value, KLDIAG codes, "ALL DIAGS PASSED", `0x9b`, 155,
Hub LLP down, headless node (a node with a Hub, memory and no processor), diagnostic summary. Applies to the IP27
PROM and to the later PROMs that fill the same KLCONFIG record (the record layout is in
[node-configuration.md](node-configuration.md) and, for the later machines, in
[the SN2 KLCONFIG page](../sn2/klconfig.md)). Basis: the public IRIX 6.5.7 diagnostic-code header and the IP27 PROM
source (established for those); how the Origin 300 and 3000 PROMs fill it is inferred, because their source is not
public.

## The convention

Every board and component record in KLCONFIG has a two-byte `diagval`. The values mean
(established):

| Value | Meaning |
|---|---|
| `0x00` | the component passed its diagnostics |
| `0xfd` | not yet tested ("to be determined") |
| `0xfe` | not set |
| `0xff` | not present |
| other | the component was found and failed the test the code names |

A non-zero value does not by itself disable the component; a part of it may have failed while the rest still runs.

## Hub codes (established, IRIX diagnostic header)

| Decimal | Hex | Meaning |
|---|---|---|
| 150 | `0x96` | Hub network interface saw too many link errors |
| 151 | `0x97` | network interface saw a miscellaneous error from the router |
| 152 | `0x98` | network interface did not detect the forced errors |
| 153 | `0x99` | Hub failed logic BIST |
| 154 | `0x9a` | Hub failed array BIST |
| **155** | **`0x9b`** | **Hub's link-level protocol (LLP) interface is down** |
| 156 | `0x9c` | Hub could not launch discovery |
| 157 | `0x9d` | Hub interrupt test failed |
| 158 | `0x9e` | an NI error was detected in the kernel |
| 159, 160 | `0x9f`, `0xa0` | Hub block-transfer-engine test failed, or hung |
| 161 | `0xa1` | Hub real-time clock error |
| 162 | `0xa2` | reset propagation error |
| 240 | `0xf0` | no CPU |

## Where the Hub's `0x9b` comes from

**In the IP27 PROM it is derived from a register, not a constant.** After the local link test, the PROM reads the
I/O interface's link control and status register (`IIO_ILCSR`, `0x400128`, bits 13:12 "link status"). If that
two-bit field is 0 or 1 it stores 155 (`0x9b`) in the Hub component's `diagval`; any other value stores 0.
(Bit 13 alone is "link up".) The Hub's network-interface link test (`NI_STATUS_REV_ID` bit 29 link-up, bit 28 down reason) is a
separate check that stores its own result in the same field earlier in boot. So on a machine that follows this
code a Hub component with `0x9b` and no other fault has found its **I/O link down** at the time of that read.

For the Origin 3000's headless-node initializer (PROM 6.210) no source is public. The code is shared with the IRIX
header, so `0x9b` there is the same "LLP down" code. Whether it is a constant for a node that never ran the link test,
or comes from the same register read, is **unknown**; a trace of the register reads in that initializer, or the same
read on a real Origin 3900 with a memory-only C-brick, would settle it. The summary rule itself is now read (next section).

## The boot-time "DIAG RESULTS" summary: when it prints a line and when it prints "ALL DIAGS PASSED."

**Established** (the shared summary routine of the 6.5.7 standalone library, used by the CPU PROM and the base I/O PROM; own words). After a header, the routine
counts nodes, CPUs, memory and routers (enabled and disabled), then prints "DIAG RESULTS:". Then:

1. If the diagnostic level in force is "none", it prints "NO DIAGS WERE RUN!" and skips the per-component lines.
2. Otherwise each node that collected any fault gets a line per fault. For the Hub the rule is: **the Hub component's diagnostic value is anything other than
   passed (0)**, whatever the board's enabled and failed flags say. It then prints "/hw/module/M/slot/nS: HUB IO down" and a "Reason:" line with the text for
   that value. So an enabled, not-failed Hub carrying `0x9b` (155, the LLP-down text) prints the line, because the test is the value, not the flags.
3. The same pass reports a disabled node board, a disabled CPU A or B, a disabled router, a disabled base I/O board (and its IOC3, Ethernet, SCSI parts).
4. "ALL DIAGS PASSED." is printed only if none of those set the "bad" flag.

**Zero-CPU (headless) node.** The Hub test runs before the code that looks for a CPU, so a headless Hub with a non-zero diagnostic value still gets its "HUB IO
down" line; the missing CPU then only adds "WARNING: Could not find a single CPU on nasid = N" and the node is skipped for the CPU counts. A headless Hub with value 0
adds nothing, so the summary can say "ALL DIAGS PASSED." with no mention of it. A summary with a header and nothing after it is not a path of this source.
**Inferred** for the Origin 3000 base I/O PROM (6.210), which carries the same strings in the same order (nested offsets `0xf2591` "DIAG RESULTS:", `0xf25a0`
"NO DIAGS WERE RUN!", `0xf27c8` "ALL DIAGS PASSED.") but whose routine was not located in the image; the source above is for the earlier machines.
**Correction for 6.210 (software expectation, disassembly).** The routine was located later: see [the Cx-brick page](../bricks/cxbrick.md#what-the-prom-prints-for-a-node-with-no-processors). The 6.210 monitor has no "HUB IO" or "IO down" text, and a hub result that is not zero only sets a flag that prints nothing, so on that PROM a memory-only node's summary can end after `DIAG RESULTS:` with nothing following. The 6.5.7 source rule above does not carry over to 6.210.
