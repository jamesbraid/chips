# IP27 PROM: soft reset, kernel restart options, port reset scope and node-number survival

Also called: soft reset, warm reset, `SR`, restart vector, `bevSr`, `PROMOP_REG`, `PROMOP_SKIP_DIAGS`, `NI_PORT_RESET`, `NPR_PORTRESET`,
`NPR_LOCALRESET`, `NPR_LINKRESET`, `NI_STATUS_REV_ID`, `NSRI_NODEID`, `NI_PROTECTION`, `NPROT_RESETOK`, "reset entire hub", "send warm reset", `0xa6`, `FLED_RESETWAIT`, "Rst0" marker, `hub_halt`, POD entry through a fault.
Applies to the Origin 200, Origin 2000 and Onyx2 node board (Hub, IP27 PROM).

Questions answered: how the stock PROM takes a soft reset and what it reads to tell a restart from a power-on; what each bit of the port
reset register resets; and whether the node number survives a reset. This extends
[../../../platforms/ip27/power-and-reset-domains.md](../../../platforms/ip27/power-and-reset-domains.md) and [prom-node-numbering.md](prom-node-numbering.md).

Ratings follow [AGENTS.md](../../../AGENTS.md). **established** means read in the public IRIX 6.5.7 tree (PROM and kernel) and written in our
own words; the 6.156 and 6.11 binaries were read for the section on what runs after the `0xa6` store only. Nothing was run on hardware.

## Short answers

| Question | Answer | Rating |
|---|---|---|
| What does the PROM do on a soft reset (`SR` set, not NMI)? | Its soft-reset handler is an unfinished stub: it resets the I2C controller and returns. It does no memory set-up and no node numbering. | established (6.5.7 source) |
| Which paths skip memory set-up and node numbering? | The restart-master vector (`0x1fc00008`): it re-initialises the processor, TLB and cache, rebuilds the cache-only phase and loads the base I/O monitor. NMI paths go to POD. The 6.5.7 kernel does not use the restart vector. | established |
| What does the kernel set before a restart, and what does the PROM read to tell? | The kernel writes a command word to `PROMOP_REG` (the PI error-stack register A, mirrored in `C0_LLADDR`) on every node. The PROM's `main` reads it. | established |
| Does the node number survive a reset? | The PROM does not rely on it. It rewrites the node ID to zero near the start of every pass and reassigns it. Whether the hardware itself keeps the field across a reset is not established. | PROM behaviour established; hardware **unknown** |
| What does each port-reset bit do? | Bit 0 resets the whole Hub, bit 7 sends a warm reset out the port, bit 1 sends a link reset. `0x81` is both bits 7 and 0. | established for names and use; hardware reach inferred |

## Soft reset and restart

### What the PROM reads

- `PROMOP_REG` holds a magic `0x0ead0000` (mask `0x0fff0000`) plus a command in bits 7:4 and options in bits 15:4. Commands: invalid `0x00`,
  halt `0x10`, power down `0x20`, restart `0x30`, reboot `0x40`, interactive mode `0x50`. Options: `SKIP_DIAGS 0x100`, `SKIP_MEMINIT 0x200`,
  `SKIP_DEVINIT 0x400`, `BIST1 0x800` (BIST field mask `0x3 << 11`).
- The kernel's restart routine stores the mode and magic to every node's `PROMOP_REG`, adds `SKIP_DIAGS` when its panic level is 0,
  then waits 1 s. `SKIP_MEMINIT` and `SKIP_DEVINIT` are defined but nothing in the 6.5.7 kernel or PROM reads them.
- The PROM's `main` reads the word. If the magic matches and `SKIP_DIAGS` is set, it sets fast boot, selects no diagnostics and prints
  "Skipping diags as requested by kernel", then clears the option. **A fast boot skips diagnostics only.** Memory set-up, directory
  initialisation and node numbering still run in full.

### Kernel restart paths

The kernel's restart then chooses one of:

1. If its `reboot_on_panic` setting is 2, ask the system controller to reset (`elsc_system_reset`); if that fails, store `0x81` to
   `NI_PORT_RESET`.
2. Otherwise the master processor (or any processor after the first loop) calls the port-reset store directly, or powers down if the
   power-off flag is set, repeating every 3 s.

### PROM handlers

- Entry code tests `SR` first. A set `SR` with `NMI` clear goes to the soft-reset handler, whose body is a "to be fixed" stub that only resets
  the I2C controller. A reset that genuinely enters it never reaches memory set-up.
- NMI handlers (in PROM, in kernel, and the second one) all go to POD mode.
- The restart-master vector skips main's memory initialisation, directory initialisation and node numbering, but it is not used by the
  6.5.7 kernel.

## Port reset register scope

`NI_PORT_RESET` (offset `0x600008` in the Hub):

| Bit | Name | Meaning |
|---|---|---|
| 7 | `NPR_PORTRESET` | send a warm reset out the port |
| 1 | `NPR_LINKRESET` | send a link reset |
| 0 | `NPR_LOCALRESET` | reset the entire Hub |

- `0x81` (bits 7 and 0) is what the PROM's `reset_system` stores after a delay of `0x40000`, with the comment "Reset this hub and the
  network". It is also what the POD `reset` command does ("Resetting the system...") and what the IO6 monitor's hard reset stores before
  spinning forever.
- Bit 1 alone (value `2`) is the PROM's link reset ("Link reset, resets NI") and the value the kernel writes on a NI error.
- Bit 0 of `NI_PROTECTION` (`NPROT_RESETOK`) is the incoming-reset fence. The PROM's network init sets it; `main` clears it around the
  non-volatile-memory set-up and sets it again afterwards.
- Cold entry first stores `0xffff...` to `NI_SCRATCH_REG0`, then stores the marker `0x52737430` ("Rst0") to `PI_ERR_STACK_ADDR_B` if it
  is not already there, stores `0x81`, shows code `0xa6` and halts. After the reset the same code finds the marker and continues, and
  `main` clears the marker. The source comment: reset propagation outside a module is unreliable when the first reset comes from the system
  controller, and the PROM cannot tell controller resets from network resets, so it always does the reset twice.

Bit 0 alone and bit 7 alone are not issued by any PROM or kernel path read. Their local and remote effects remain **unknown**; see
[../../../platforms/ip27/power-and-reset-domains.md](../../../platforms/ip27/power-and-reset-domains.md) for the reach inferred for `0x81`.

## What runs right after the `0xa6` store (6.5-base against 6.5.30)

After the `0x81` store to `NI_PORT_RESET` and the `0xa6` LED write, cold entry calls the PROM's halt routine and then, if it returns, continues the normal
start-up. The two images differ only in that routine. Established from both images (6.11 call at `0x1fc00fbc`, routine `0x1fc37644`; 6.156 call at `0x1fc00f98`,
routine `0x1fc38fe0`); the `0x81` store sits at `0x1fc00ee0` in 6.156 and `0x1fc00f00` in 6.11.

| | 6.5-base (6.11) | 6.5.30 (6.156) |
|---|---|---|
| Halt routine | Uses absolute Hub addresses only: reads the CPU number, clears this CPU's alive bit in the node's scratch word, stores zero to this CPU's enable register, returns. Touches no PROM globals. | Reads two PROM globals through the global pointer first, then does the same job. |
| Global pointer at this point | not used | not yet set (zero, inferred from the load address): the PROM sets it later (6.156 `0x1fc02154`, and again `0x1fc05340`) |
| Outcome if the reset does not take | the routine returns and start-up continues down the normal path | the first load is then from `0xffffffffffff8740` (global pointer 0 minus 30,912), a mapped address with no translation, so it faults; the exception handler enters POD (progress code `0x23`) |

**Which branch is taken after `0xa6`, and why do the images differ** (q0391): 6.11 returns from a self-contained halt routine; 6.156 faults inside a routine that
needs a global pointer that is not yet set, and reaches POD. **Why a model enters POD through the fault path** (q0409): the model did not treat the `0x81` write
as a reset, so execution reached the halt routine instead of restarting; in 6.156 that is the fault. On real hardware the `0x81` write resets the Hub and the node
restarts, so the halt routine is not reached and the fault path is avoided; the cold-entry design (marker written before the reset, found after it) relies on
that. Inferred: both images store the same `0x81` at the same point in the sequence, and the source comment treats the reset as the way out. How long the hardware
takes between the write and the restart is **unknown**; it would be settled by a bus-analyser capture or a free-running counter read across a reset on a physical node.

## Node number across a reset

- The local master's network init (`net_init`) rewrites `NI_STATUS_REV_ID` to more-memory, fine region size, node 0, "all Hub NI registers
  to their reset defaults" except the scratch registers and router tables. The node ID is therefore zeroed on **every** PROM pass, then
  assigned again, so the second pass after the `0x81` reset runs discovery and node assignment in full.
- A source comment in an RTL-only branch says the node ID "may be non-zero on reset" and is zeroed carefully, which suggests the hardware
  may keep it, but the PROM does not rely on that. Whether the hardware preserves `NSRI_NODEID` across a Hub reset is **unknown**. A read
  of the register early in a second pass on a physical node would settle it.
- Changing the ID is done by `net_node_set`: three stores to `NI_STATUS_REV_ID` with `sync` before and after and a delay of 20 between,
  the last carrying the new node field. The source warns this is "very dangerous" because outstanding transactions would lose their
  acknowledgements; only transactions to the NI section, UALIAS, LBOOT and IALIAS are safe, which is why the PROM runs from UALIAS. The
  order in the node-numbering step is in [prom-node-numbering.md](prom-node-numbering.md).

## Unknown

- Hardware effect of bit 0 alone or bit 7 alone in `NI_PORT_RESET`. Settled by the Hub register manual or a write on a test node.
- Whether the Hub keeps `NSRI_NODEID` across a Hub reset (see above).
- Whether PROM 6.156 has the same soft-reset stub. Settled by reading the 6.156 reset entry.
- The hardware delay between the `0x81` write and the restart (see above).
