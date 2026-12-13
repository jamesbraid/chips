# IP35 PROM: the I/O link rate check ("Found link to I/O module ... set to 400Mhz. Expected 600Mhz")

During hub I/O initialisation the CPU PROM asks the system controller (L1) for the link speed to the node's I/O module, compares it with a rate it expects for that module type, and prints a warning when they differ; this page records the request, the 400-or-600 decision, the expected-rate table and what is not known.

Also searched as: request `0x000a`, L1 link-speed request, IP59, Cx-brick, "set to 400Mhz", the firmware source of `0x000a`.

Grades follow [AGENTS.md](../../AGENTS.md). Method: IP35 CPU PROM 6.210, sha256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b` (load `0xc00000001fc00000`), disassembled with objdump; the routines named were read in full. Only 6.210 was read. No hardware was read and no real L1 reply was seen.

## What the code does (established)

- The routine containing `0x1fc67258` to `0x1fc67478` is the hub I/O initialisation (its warning string begins `hubii_init:`). It gets the module's type character, the observed rate and an expected rate, and prints at `0x1fc67420` the string at image offset `0x85468`: `hubii_init: WARNING. Found link to I/O module %M set to %dMhz.  Expected %dMhz`.
- **Observed rate.** `0x1fc4eba4(node)` reads the board ID word at `0x9000000034000000 + (node << 33)` and, unless its bits 15:12 are `0xc000`, fetches a record and calls `0x1fc4e0ac`. That routine sends one L1 request through the PROM's request writer `0x1fc63e78`: task 6, request code `0x000a` (the immediate `10` is stored at frame bytes 4 and 5, the request-code position of [the L1 host link](../../devices/l1/host-link.md)). The reply is parsed by `0x1fc63b24` into two integer slots at stack `+0x84` and `+0x88`. The routine returns **400** when the first integer is zero and **600** when it is nonzero (`0x1fc4e158` to `0x1fc4e160`: `movz`); a negative status returns an error code. The second integer is not used. The request code `0xa` is `L1_REQ_PORTSPEED` in the IRIX request table on [the L1 page](../../devices/l1/README.md); here is the PROM's own use of it.
- **Expected rate.** The module type character is normalised by `0x1fc4ec80`, which maps the characters `&` to `N`, `0` to `V`, `4` and `A` to `I`, `7`, `8`, `9` and `Q` to `=`, `E` to `#`, `Y` to `X`, and returns every other value unchanged (jump table at `0x1fc6e868`, index = character minus 38, 52 entries). The check at `0x1fc6731c` to `0x1fc67340` then uses a 54-entry jump table at `0x1fc6edd0` indexed by the character minus 35 (range 35 to 88):

| Type characters | Expected rate |
|---|---|
| `#` (35), `%` (37), `=` (61), `P` (80), `V` (86) | 600 |
| `I` (73), `N` (78), `X` (88) | 400 |
| every other character in range, and any out-of-range value | none: no warning |

- The warning is printed only when an expected rate exists and differs from the observed one (`0x1fc67360`). It is skipped when the node's board ID class (bits 15:12 of the word at `0x9000000014000000`) is `0x8000` (`0x1fc67248` to `0x1fc67254`, `0x1fc67348` to `0x1fc67350`).
- When the observed rate equals 400 the routine first calls `0x1fc4eb50(node, 3)` (`0x1fc67464`) before comparing; what that call does was not read.
- After the check the routine stores `0x00000000ffffffff` as a 64-bit word to `0x9200000001c001f8 + (node << 33)` (`0x1fc67370` to `0x1fc67394`; the register is not identified here) and then calls the link bring-up helpers `0x1fc4eafc`, `0x1fc4eabc` and `0x1fc4eaa0`; the last one's result (a four-bit field of a word at offset `+0x0c`, shifted right by 6) decides whether it continues. This tail was read in outline only.

## What is not known

| What | Route |
|---|---|
| What the real L1 returns for request `0xa` on an Origin 350, and the rate the link runs at | a raw frame capture on a real system, or a published L1 request table naming the two integers |
| Meaning of the letters (`#`, `%`, `=`, `P`, `V`, `I`, `N`, `X`) as brick types, and which an Origin 350's I/O module reports | the L1 side (the controller decides the character from its board names; see [platforms/ip35/ip35-prom-l1-brick-class.md](ip35-prom-l1-brick-class.md)) |
| Where in the L1 firmware the first integer of the `0xa` reply is computed (the value `0x000a` itself is established: it is the immediate the PROM stores as the request code, `0x1fc4e0ac`; the PROM treats only zero versus non-zero as meaningful) | the L1 side's request handler for code `0xa`, read in the controller firmware pages kept with the L1 work; unknown here |
| Whether 6.211 differs | reading it |
| What `0x1fc4eb50` does | reading it |

## Sources

- IP35 PROM 6.210 as above.
