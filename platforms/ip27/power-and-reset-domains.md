# SN0 power domains and reset reach

**Status:** draft. The power-domain facts below come from the published owner's and diagnostic guides listed under Sources. The reset-entry facts for the R10000 are taken from the processor manual's exception chapter, printed pages 336 to 339. The register facts for the Hub are on their own pages and are only linked here.

This page covers which parts of an Origin 200 or Origin 2000 sit in which power domain, what each reset reaches, and what the processor sees afterwards. It is the cross-device view. Each register and command has its own page: the Hub pages, the [Router](../../devices/router_origin2000/README.md), the [Crossbow](../../devices/xbow/family.md), the [timekeeper](../../devices/ds1744/README.md) and the [L1 and ELSC census](../../devices/l1/README.md).

Terms: a *module* is one Origin 200 tower or one Origin 2000 midplane chassis. The *controller* is the module system controller (ELSC). A *node* is one Hub with its processors and memory.

Ratings follow [AGENTS.md](../../AGENTS.md): established, observed, software expectation, inferred, approximation, unknown.

## Sources

- Origin200 and Origin200 GIGAchannel Owner's Guide, 007-3708-002, printed pages 56, 96 to 98 and 104 to 107 (cited below as O200 guide).
- Origin2000 Rackmount Owner's Guide, 007-3456-003, printed pages 82, 83 and 112 to 116 (cited as rack guide).
- Origin2000 Deskside Owner's Guide, 007-3453-002, printed pages 64 to 68 (cited as deskside guide).
- Origin2000 and Onyx2 Diagnostic Roadmap, 108-0164-002, Appendix A, PDF pages 45 and 46, and Appendix F.1.3, printed page F-5 (cited as Roadmap).
- MIPS R10000 Microprocessor User's Manual, version 2.0, 007-2490-001, printed pages 336 to 339 and 163 to 164 (cited as R10000 manual).

## Power domains

| Domain | Fed by | Contains |
|---|---|---|
| Standby | The module supply's 5 V auxiliary output. It is present whenever the Origin 200 master switch or the Origin 2000 breaker is on. | The controller and its serial operator port. |
| Module | The supply's main outputs, switched by the controller. | Everything else in the module. |
| Battery | A battery inside the part. | The base I/O timekeeper's clock and its SRAM (see [ds1744](../../devices/ds1744/README.md)). |

- The O200 guide says that with the master switch on, the supply sends 5 VDC to the controller at all times, and the controller stays active until the master switch is turned off. **established** (O200 guide, pages 97 and 98).
- The front switch makes the controller turn on power to the drive bays, the PCI backplane, the main board and the CPU daughter card. **established** (O200 guide, pages 97 and 98).
- On the Origin 2000 the supply starts 5V_Aux to the midplane, the controller initialises and shows its version, and only then does the keyswitch or the rack controller turn the module on. **established** (Roadmap, PDF page 45).
- The rack guide warns that the keyswitch's Standby position does not turn power completely off to the module. **established** (rack guide, page 83).

### Parts in the module domain

| Part | Origin 200 | Origin 2000 | Grade |
|---|---|---|---|
| Processors, Hub and memory | Yes | Yes, on each node board | Established for the Origin 200 (O200 guide, page 97). The deskside guide lists a per-node power-OK message (page 68). For rack modules the per-node messages are not documented. |
| Router boards | Not fitted | Yes | Inferred. The deskside guide reports a power-OK failure per Router board (page 68). |
| Crossbow, XIO boards and base I/O | Bridge, IOC3, SCSI and PCI on the main board | Yes, on the midplane and in XIO slots | Established for the Origin 200 (O200 guide, page 97). Inferred for the Origin 2000 from the single switched supply. |
| Disk bays | Yes | Yes | Established for the Origin 200. Inferred for the Origin 2000. |

- The Origin 2000 power-OK monitors are per board: `POK N 0` to `POK N 3` for the processors and `POK RT 0` and `POK RT 1` for Routers. They are documented in the deskside guide (page 68). The rack guide's table has only `POK FAIL` (page 116). **established** for the deskside messages. They are monitors, not separately switched domains: no power command switches one board alone. **inferred**.
- Rack modules: the rack guide says that if you power off one module, the other modules in the configuration can still operate fully (page 82). **established** for power. The same procedure first shuts the operating system down with `shutdown -y g0`, so the guide describes a module that is its own system, not one module of a running single-system image. **inferred**.

### GIGAchannel expansion cabinet

- The cabinet has its own master power switch and front power switch (O200 guide, page 98). The guide turns the master switches on in the order GIGAchannel chassis, slave module, master module (page 101). A blower failure shuts down the whole server, the chassis and the CPU modules (page 32). **established**.
- The cabinet's switched domain (Crossbow, Bridge, XIO and PCI slots, blower) turns on only when the attached module turns on, and the module's front power switch also turns it off. **established**: *Origin200 GIGAchannel Upgrade Installation Instructions*, 108-0187-001, printed p. 3-7 ("The GIGAchannel expansion unit does not turn on until you turn on the Origin200 Giga server ... Turning on the Origin200 Giga server also powers on the GIGAchannel expansion unit"); *Origin200 and Origin200 GIGAchannel Maintenance Guide*, 007-3709-002, printed p. 3 ("In an Origin200 GIGAchannel server, the front power switch also turns off the GIGAchannel expansion cabinet"). The earlier "no page says so" verdict looked only at the Owner's Guide, which does not state it.
- The cabinet has its own controller. Like a CPU module's, its status LED flashes all three colours in sequence when the cabinet's master switch goes on (O200 guide, printed p. 96). **established**.
- For power sequencing the cabinet's switched domain is therefore part of the attached module's domain. That the module tells the cabinet through the XIO cables is **inferred**: no page names the signal path, and the guide warns that switching on with the XIO cables disconnected can damage the hardware.

### Standby and Hub warnings

- The Origin 2000 controller sends an early warning to all node boards for AC failure, over-temperature, or the keyswitch moving to Standby. **established** that the manual describes it (rack guide, page 114). Whether a separate hardware interrupt wire exists is **unknown**. A node board schematic or the Hub specification would settle it.
- The controller keeps running with the module off. It keeps answering on its I2C slave interface and serial port, keeps its timers, countdowns and flags, and keeps the power-on latch that `pwr q` reports. The Origin 2000 build stops publishing bus grants while the module is off; the Origin 200 build keeps publishing. **software expectation** (controller firmware source; see "Controller timing" below).
- Everything in the module domain loses its state at power-off: processor, Hub, Router, Crossbow, Bridge and IOC3 registers, memory contents and traffic in flight. **inferred**: a switched supply removes the parts' power, and the power-on path initialises and tests memory from scratch (Roadmap, PDF pages 45 and 46).
- The controller delivers its power-down events to a Hub as queued messages behind the message-waiting indication: `pd off`, `pd remote`, `pd cycle`, `pd temp`, `pd fan`, `pd psot`, `pd psfl`, plus `ac`, `fan out`, `rst` and `pok` followed by a digit. **software expectation** (controller firmware source, 6.5.30 PROM and kernel command-use disassembly). IRIX 6.5.30 starts an orderly shutdown on them and switches the module-external links to eight-bit mode as a power-fail precaution. **software expectation**. Whether a separate hardware interrupt wire exists besides these messages stays unknown (see the table at the end).

## What the rest of the machine sees when one module loses power

**Origin 200, two modules.** The two Hubs are joined by one CrayLink cable. When one module loses power the surviving Hub's link goes down. **inferred**. What its network-interface status reports is set by the Hub's down-reason rule: link-up zero with reason zero means the link came up and then failed. **inferred** from that rule; no capture of a peer powering off is held. IRIX counts a CrayLink fault as fatal in its bus-error and processor-interface error paths (Hub network interface page, port-error bit 37), so a running IRIX on the survivor is not expected to continue. **inferred**.

The two controllers decide whether one module can go off alone (controller firmware source, **software expectation** unless stated):

- The master controller sends the slave `pwr d 0` whenever it removes its own module's power and `pwr u` whenever it powers up. Only one forward can be pending: a later one replaces an earlier one not yet sent. Each is tried when the master holds the bus grant, at most five times, then dropped.
- A slave's own `pwr d` countdown, or a `pwr c` addressed to the slave, affects the slave only. `rst` is never forwarded.
- A slave reports faults to the master with `sla`. One failed fan makes the master send only `fan out`; over-temperature, several failed fans or a supply failure make it start a shutdown. (Datasheet reading of the same source; not re-derived here.)
- The Owner's Guide says the master module controls the power-on and power-off sequence and that the operator reaches only the master's controller through the AUX port (O200 guide, printed p. 56). **established**.

So on a two-module Origin 200 the normal outcomes are both modules off, or only the slave off after a slave-addressed command or a dropped forward. The master off with the slave still on happens only when the forward is dropped five times. **inferred** from the forwarding rule.

**Origin 2000 rack.** "If you power off an individual module, the other module(s) in the configuration can still operate fully" (rack guide, printed p. 82). Modules are independent power domains: no module controller forwards power, reset or NMI to another (see the Origin 2000 module-management page). **established** for power. A single-system image that loses a module loses its memory and every route through its Routers. The other modules' Routers see their ports toward it stop working (link-working clear), and IRIX polls every Router every 2 seconds. **inferred**. Whether the down port reads reset-failed or came-up-then-failed is **unknown** (Router page). What the rack controller (MMSC) does on its Power Up, Power Down and Power Cycle actions beyond sending module commands is **unknown**: its firmware is not read.

**GIGAchannel.** Turning off the attached module turns off the cabinet's switched domain (above). **established**.

## Reset kinds and their reach

The table puts together facts from the Hub and CPU pages in chips. Read the linked pages for the registers.

| Kind | Initiator | Reaches | Processor entry | Preserved | Grade |
|---|---|---|---|---|---|
| AC cycle | Master switch or breaker | The whole module, controller included | Cold | Management NVRAM and timekeeper | Established (O200 guide, pages 98, 106, 107) |
| Module reset | Controller `rst` command, or the front reset button | Every node board in the module | Unknown: cold or soft | Controller state; memory inferred | The rack guide says the reset button "initiates a system-wide reset" (page 112; the text is shared with the deskside guide, page 64). The processor entry is unknown. |
| Module NMI | Controller `nmi` command, the front NMI button, or the watchdog's second stage | Every processor in the module | NMI | Memory, Hub state and controller state, except the processor registers listed below | Established that the button reaches all Node boards in the system (rack guide, page 112); that the reach stops at the module is inferred |
| Hub port reset, bit 0 | A write to the Hub's port reset register | This Hub's node | Cold (inferred) | The restart marker and the two error-spool addresses (software expectation, see [reset kinds per source](#reset-kinds-per-source-and-whether-the-mode-word-reloads)); memory contents unknown | See [hub-network-interface](../../devices/hub_ni/README.md) for the register |
| Hub port reset, bit 7 with bit 0 | The same write, as the IRIX and Linux reboot paths make it | Every node reachable without crossing a fence | Cold (inferred) | As bit 0 on each node (restart marker and error-spool addresses; memory contents unknown) | Inferred |
| Hub port reset, bit 1 | The same register | One CrayLink between this Hub and its peer | None | Everything programmed | Inferred |
| Hub I/O warm reset | Bit 8 of the Hub I/O link control register | The far end of the XIO link: a Crossbow's core or a Bridge | None | The Hub itself | Established for the Crossbow's response; inferred for the bit (see [hub-io-interface](../../devices/hub/io-interface.md)) |
| Hub soft reset | The Hub's soft reset register | Both processors on the node | Soft (inferred from the register name) | Unknown | Established that it resets both processors (see [hub-processor-interface](../../devices/hub_pi/README.md)) |
| Hub per-processor NMI | The Hub's processor NMI registers | One processor | NMI | All | Established for the trigger (see [hub-processor-interface](../../devices/hub_pi/README.md)) |
| Module power cycle | `pwr c`, the watchdog's cycle stage, an operator off then on | The module domain | Cold | Controller state with the exceptions below, management NVRAM, timekeeper | Module-domain state and memory. In the controller: the fan-failure record, queued serial input, the `tas` lock and any power-down countdown | Software expectation (controller firmware source) |
| Router port reset | `RR_PORT_RESET` bits 7, 6:1 and 0 | Whole Router, one link, administration block | None | Per bit, on the [Router page](../../devices/router_origin2000/README.md) | Per bit | See that page |

### Processor entry kinds (R10000 manual, printed pp. 336 to 339)

The R10000 has three entries, selected by the Status register:

- **Cold reset.** The reset input is asserted with the system grant. Status `SR` reads 0. Mode bits reload from the system interface. The PROM takes its cold-start path.
- **Soft reset.** The reset input is asserted without the grant. `SR` is 1 and `NMI` is 0. Registers and caches survive, except the listed Status fields, `ErrorEPC` and the program counter.
- **NMI.** The NMI input is asserted. `SR` and `NMI` are both 1. The processor takes it at an instruction boundary and keeps its state for diagnosis. It uses the same vector as the other entries.

The R5000 family has the same three entries and the same vector. Its details are on [r5000](../../devices/r5000/README.md).

**What PROM 6.156 does with them** (software expectation, disassembly of `ip27prom.img`, 6.5.30, image sha256 `0dbd5d5f...eba0e`, payload sha256 `c2c69bf3...437fdd`, base `0x1fc00000`): the reset entry reads Status at `0x1fc00808` and saves it in CP0 register 17 at `0x1fc00818`. At `0x1fc00854` it masks that value with `0x180000` (the `SR` and `NMI` bits); when both are set it falls into the NMI path at `0x1fc00868`, otherwise it branches to `0x1fc00c20`. There it tests `SR` alone (`0x100000`); set takes the soft-reset path at `0x1fc02334`, clear runs the cold-start path. The only reset-marker read found is on the cold-start path (see "What survives it" above); the soft-reset path is traced only to its first routine, so whether it also reads the marker is **unknown**.

### Module reset

- **Timing and controller side.** **software expectation** (controller firmware source in the IRIX 6.5.7 tree: the `rst` command case, `issueReset` and `executeReset`, and the countdown timer). `rst` answers `err cmd` when the module is off. Over the serial operator line it needs supervisor mode; over I2C it does not. The controller shows a front-panel message, queues the `rst` Hub message at once, waits 1 s, then asserts reset for 100 ms. A second `rst` inside the wait reloads the wait. During the pulse it drives both module reset outputs low and, in the Origin 2000 build (not the Origin 200 one), also drops DC OK for the pulse; the source comment says this releases a processor that never restarts when reset arrives during its bus arbitration with the Hub. At release it frees the `tas` lock and reinitialises its I2C interface, queues and grant position. Power, countdowns, console selection and the power-on latch are untouched, and the latch is not re-armed.
- **Who may press the button.** The front reset button resets only when the key is in the Diagnostic position on the Origin 2000 (rack guide, printed p. 112), and only on the master controller on the Origin 200. **software expectation** for the master-only rule; **established** for the key position.
- **Reach.** Every node in the module. *Origin2000 and Onyx2 Diagnostic Roadmap*, 108-0164-002, Appendix B, printed p. B-3: "MSC> rst sends a hardware reset to all node cards in the MSC's module. On multi-module systems, a system reset is best performed from the MMSC." The same wording is in the IP27 PROM technical document (command table and its "Debugging with the IP27prom" chapter), which adds that the reset signal propagates by hardware over the CrayLinks to other modules in the same partition, and that on power-up, with no partitions yet, it propagates through the whole CrayLink network until reset barriers are set. **established** for the module; **software expectation** for the propagation (the manual 108-0170-001 p. 4-12 and p. 4-27 statements already cited above say the same). No command selects one node. **inferred** from the Roadmap command table. On a two-module Origin 200 the controller forwards nothing for `rst`, so one controller's `rst` resets one module.
- **Routers, Crossbows, Bridges and IOC3.** Whether the module reset line reaches them is **unknown**: the controller drives two reset outputs (see Timing) and nothing held shows which slots they reach. Software does not depend on it: the PROM's reset-vector code sends its own warm reset down the XIO link on every cold entry (see [hub-io-interface](../../devices/hub/io-interface.md)), which resets a Crossbow or a direct Bridge whatever the reset line did. A Router schematic or a reset capture would settle it.
- **Processor entry.** Whether the reset line gives a cold or a soft entry is **unknown** from the manuals. The O200 guide says the reset button reboots and skips the automatic power-on diagnostic tests (page 97). That fits either entry. The PROM's own two-pass reset logic treats a controller reset as one that reaches its cold path (a *software expectation*, see [above](#reset-kinds-per-source-and-whether-the-mode-word-reloads)). A trace of processor Status at the reset vector after a module reset would settle it.
- **Memory.** Inferred preserved, because no power is removed. Whether the reset line interrupts refresh is **unknown**.
- **What software sees.** `pwr q` answers 0. The Hub message `rst` is queued before the 1 s wait, so a kernel that fetches it inside the wait learns of the reset before the pulse. **inferred** from the timing. At the next start the PROM decodes the Hub error registers saved from before the reset and prints "Hardware Error State at System Reset"; a graceful shutdown can leave a status bit that suppresses it (Roadmap, Appendix F.1.3, printed p. F-5). **established** for the message. Which Hub error registers survive the reset is **unknown** beyond the spool addresses under "What survives it".

### NMI

- **Sources.** **software expectation** (controller firmware source, as for `rst`). The controller's `nmi` command (`err cmd` with the module off; I2C, or serial in supervisor mode), the front NMI button, and the heartbeat watchdog's second stage. The button works with the key in Diagnostic on the Origin 2000 (a midplane-type condition in the source is not decoded here) and only on the master controller on the Origin 200, which has no keyswitch. The command and the button wait 1 s, then drive the module NMI output for 100 ms; a second `nmi` inside the wait restarts it; the watchdog's stage pulses at once. After the pulse the controller frees the `tas` lock and reinitialises its I2C interface. It sends no Hub message and changes no power, countdown or console selection. The Origin 2000 build shows an NMI message on its display; the Origin 200 build lights its status LED red. An Origin 200 master forwards `nmi` to its slave for the button and the command unconditionally, and for the watchdog's NMI only once the master-slave link is enabled. Per-processor NMI through the Hub is separate (`0x00_0070`, `0x00_0078`, see the Hub processor-interface page).
- **Reach.** All node boards in the system per the rack guide (printed p. 112, already cited), and "MSC> nmi sends a hardware NMI to all node boards in the MSC's module" (Roadmap B-3). **established** that the hardware NMI reaches the module. The IP27 PROM technical document in the IRIX 6.5.7 tree says the CPUs that take the hardware NMI then try to propagate it to other modules in the same partition by software NMI over the CrayLink. **software expectation**: the hardware reach stops at the module and the rest is software.
- **Processor entry.** NMI: `SR` and `NMI` set, state preserved (R10000 manual). That the module NMI line drives each processor directly, not through a Hub register, is **inferred**.
- **What follows.** The PROM's NMI path begins at `0x1fc00868` (see the entry paragraph above). The operating system side is documented: Linux's IP27 code registers a per-processor NMI handler in a record in node memory holding a magic word and a handler address with a complemented copy (`arch/mips/sgi-ip27/ip27-nmi.c`), reads the registers the PROM saved in that area, dumps them, and then resets with port-reset bits 7 and 0. **software expectation**. That the PROM saves each processor's registers into a per-node area and calls the registered handler is **inferred** from that OS side. With no handler registered, a machine in the PROM enters POD; a running kernel may enter its debugger, and a second NMI forces POD (the IP27 PROM technical document; O200 guide, printed pp. 97 and 98).
- **Preserved.** Memory, Hub state and controller state. Power, countdowns and console selection are untouched; the `tas` lock is freed. **software expectation** (controller source; Linux's handler reads the saved registers from memory).

### Hub network-interface port reset

Register layout and bit meanings are on [hub-network-interface](../../devices/hub_ni/README.md). The domain view:

- Bit 0 resets this Hub's node. The register table says it resets the entire Hub. **established** for the Hub; the processors' entry is **inferred**.
- Bit 7 carries the reset over the link. A Hub that receives it resets its node unless its protection bit 0 is clear. A Router forwards it according to its permits and port reset masks. Bits 7 and 0 together reach every node the fences admit. **inferred**. Bit 7 alone is **unknown**.
- Bit 1 resets one link and nothing else. **inferred**.
- **Which bits the reboot paths write.** IRIX's reboot, the PROM's own reset, the kernel's fallback when the controller's `rst` fails, and Linux's reboot, halt and NMI-handler paths write bits 7 and 0 (`NPR_PORTRESET | NPR_LOCALRESET` in Linux's `hubni.h`). OpenBSD writes bits 1 and 0 (its `NI_RESET_ACTION_IP27` and `NI_RESET_LOCAL_IP27`, `0x02` and `0x01`) to every other node and then to its own, after first setting the reset-enable protection bit (`0x60_0010` bit 0, `NI_RESET_ENABLE`) on each node (`sys/arch/sgi/sgi/ip27_machdep.c`, `ip27_halt`). **software expectation** for each guest.
- **The controller is not reached.** Port reset bits act on Hubs and Routers. Nothing in the controller changes and `pwr q` is not re-armed. **inferred**: the controller is on standby power and no Hub register drives it except through its I2C commands.

### Register addresses, PROM sites and signal names

Hub offsets are within the local block, written as `block_offset` as the Hub pages write them; the register meanings are on the [Hub register pages](../../devices/hub/registers.md).

| Item | Value | Grade |
|---|---|---|
| Hub soft reset register | `0x00_0080`: resets both processors on the node | established that it resets both processors; whether the entry is soft is inferred from the register name; what else it clears is unknown |
| Hub per-processor NMI registers | `0x00_0070` and `0x00_0078` | established for the trigger |
| Processor-A and processor-B error-spool addresses | `0x00_0418` and `0x00_0420`; the second holds the PROM's two-pass marker `0x52737430`, the first the PROM-operation word | software expectation (PROM 6.156 and the OpenBSD stores) |
| Hub I/O warm reset | bit 8 of `0x40_0128`, the link control register (bit 13 of the same register is link-up) | established for the Crossbow's response; inferred for the bit |
| Hub network-interface port reset register | `0x60_0008` (a processor writes bit 0, bits 7 and 0, or bit 1) | established for the register and its bit names (shipped Hub header); the entry kinds are inferred above |
| Hub network-interface status | `0x60_0000`; with the Router's `RR_STATUS_REV_ID` it is the register named for the peer-power-off capture (see the unknowns below) | unknown what it reads for a peer that lost power |
| PROM 6.156 cold-path reset | the sequence from the `0x81` store (`0x1fc00ee0`) to `0x1fc00f98` reports progress code `0xa6`, "waiting for a reset", and the PROM withdraws itself; the restarted PROM finds the marker and branches to `0x1fc00fa0` | software expectation |
| Kernel restart value | `0x0ead0030`: the same form as the PROM-operation word, with bits 27:16 `0x0ead` (the PROM tests them against `0xead`) | software expectation (the IRIX 6.5.30 kernel's restart request, from the controller command-use reading) |
| Processor signals | cold reset is `SysReset*` with `SysGnt*` asserted (`SR` 0); soft reset is `SysReset*` with `SysGnt*` negated (`SR` 1, `NMI` 0); NMI is `SysNMI*` (`SR` 1, `NMI` 1) | established (R10000 manual, printed pp. 106 and 337 to 339) |
| Management NVRAM | I2C address `0x57` and its neighbours on the module's I2C bus; it hangs off the bus, not the controller, and the controller reads its own page at its own start to decide whether to power the module on | established for the bus position (Diagnostic Roadmap `108-0164-002`, Figure B-1); software expectation for the controller's read (controller state table and `aut`) |

## Reset kinds per source, and whether the mode word reloads

Added to answer what the whole-Hub reset (the value `0x81` stored to the network interface's port reset register) resets, the
processors included, and which reset sources reload the R10000's mode word. Ratings: the grades above, and in the table the rating the
QEMU manual pages use (*established* for a published manual, *software expectation* for what the stock PROM or IRIX relies on,
*inferred*, *unknown*). Nothing was run and no hardware was read.

**What `0x81` is.** The shipped Hub header names the register's bit 0 "reset entire hub" and bit 7 "send warm reset" (`hubni.h`
from the IRIX 6.5 media). The IP27 manual's vector-write example uses `0x80` as the "warm reset code" written to a remote Hub's port reset
register (Origin200/2000 IP27 PROM Technical Reference Manual, 108-0170-001, chapter 6, printed p. 6-2). So `0x81` is a whole-Hub
reset plus a warm reset sent out the network port. Established for the names and the example, *established*.

**Who writes it.** The PROM's POD `reset` command is this store (the command prints "Resetting the system" and calls the routine that
stores `0x81` after a delay; the IP27 PROM source (flash and execute commands, POD monitor)). IRIX's restart path stores it, as does its fallback when the
controller's reset command fails (the SN kernel ARCS code, the system-controller code, the IP27 board code), and so do the PROM's partition code and its
main routine, through the same routine. Established (read), *software expectation*. The manual says the POD `reset` command "causes the local node to reset"
and that the signal propagates over the CrayLinks to the other nodes of the partition, stopping at barriers the operating system has
set in the routers (section 4.3.6, printed p. 4-12; section 4.4.1, printed p. 4-27, says the same for the controller's reset). *Established*.

**It resets the processors.** The cold path of the PROM's reset entry (the IP27 PROM source (reset entry)) does the following on its first
pass: it stores a marker word (`0x52737430`) to a processor-interface register, stores `0x81` to the port reset register, sets
the progress code "waiting for reset to go" and spins forever. The spin has no exit. The same code runs again after the reset, finds the
marker, and carries on with normal start-up. So the PROM relies on the Hub reset restarting the very processor that wrote it. That the other processor restarts too is **inferred**: the source says either processor may do the store. That
processor then reaches the cold path again, not the soft-reset path, because the soft-reset test (Status `SR` set) comes first in the same
entry code and sends such a restart to its soft-reset handler. Established for the code, which PROM 6.156 carries at `0x1fc00e98` to `0x1fc00f18`
(marker store `0x1fc00ec0`, `0x81` store `0x1fc00ee0`, progress code `0xa6` at `0x1fc00f18`, all ahead of the memory bring-up); *software expectation* for the hardware behaviour: a Hub reset gives both processors a **cold** entry with `SR` clear.
The source comment says why there are two passes: a reset that comes from the system controller does not propagate cleanly outside
its module, and the PROM cannot tell controller resets from network resets, so it always repeats the Hub reset once.

**What survives it.** The marker register is read on the second pass, so it survives a Hub reset. The kernel's restart marker, which
IRIX stores to another processor-interface register before storing `0x81` and the PROM reads on the next start to skip diagnostics, relies on the
same thing (see [../../software/firmware/ip27/prom-node-numbering.md](../../software/firmware/ip27/prom-node-numbering.md#reboot-reset-type-ip27-kernel-restart-path-and-what-prom-6156-reads-to-tell-a-restart-from-a-power-on)).
Both are *software expectations*. What else the Hub keeps (memory contents, the other processor-interface registers, node
numbering) is **unknown**: the PROM redoes memory configuration, directory initialisation and node numbering on each pass.

**The mode word.** The stock PROM compares Config with the flash word on every cold pass, before the Hub reset
([reset-mode-bits.md](../ip35/reset-mode-bits.md)). The second pass repeats that check, so a processor that reloaded the flash word passes it again. With replay from flash (see that page)
the Hub reset reloads the word. *Inferred*.

### Reset kinds per source, and whether the mode word reloads

| Source | Reaches | Processor entry | Mode word reloaded | Grade | QEMU rating |
|---|---|---|---|---|---|
| Power-on, AC cycle | the module | cold, `SR` clear | yes | established ([above](#power-on)) | *established* |
| Controller `rst`, front reset button | every node in the module, propagating over the links to the partition | cold, from the PROM's two-pass logic | yes, by replay | cold: software expectation; reload: inferred | *software expectation*, *inferred* |
| POD `reset`, IRIX restart, `0x81` to the port reset register | this Hub and the processor that wrote it (the other one: inferred), plus a warm reset out the port to the partition | cold | yes, by replay | cold: software expectation (the PROM spins until reset and expects the cold path); reload: inferred | *software expectation*, *inferred* |
| Port reset register, bit 0 alone | this Hub | not stated; cold if it is the same reset as `0x81` | not stated | unknown | *unknown* |
| Port reset register, bit 7 alone | a warm reset on the link; the local effect is not stated | not stated | not stated | unknown | *unknown* |
| Hub built-in self test (`bist le`, `bist ae`) | this Hub, then the node resets itself because the Hub state is randomised | not stated | not stated | the manual says the node is reset automatically (section 4.3, printed p. 4-15) | *established* for the reset, *unknown* for the entry |
| Hub soft reset register (`PI_SOFTRESET`), after the hard-reset flag is cleared | both processors on the node only | soft, `SR` set: the PROM prints that it is taking over POD mode | no | software expectation (the POD and monitor `softreset` commands clear the flag first, then store 1; the processor reset is soft because the PROM routes `SR` set to its soft-reset path) | *software expectation* |
| Hub NMI registers, controller `nmi` | one processor, or all in the module | NMI, `SR` and `NMI` set | no | established (R10000 manual; controller `nmi`) | *established* |
| The flash tools' "restart CPUs" step (CPU enable then NMI per node) | the flashed node's processors | NMI, not a reset | no | software expectation: the tool prints "reset required", and its soft-reset store is compiled out because a soft reset made memory unreliable | *software expectation* |

The hard-reset flag (`PI_HARDRESET_BIT`) is a bit that software clears before a soft reset; its set state is the power-on state.
That the Hub uses it to choose which reset line the processor gets is **inferred** from the clear-then-store order in both soft-reset
commands; no source says so.

### Which firmware reads tell one entry from another

| Question | What answers it | Grade |
|---|---|---|
| NMI, soft reset or cold reset? | Processor Status `SR` and `NMI` | established (R10000 manual); PROM addresses above |
| Is this the second pass of the PROM's own reset? | Marker `0x52737430` in the processor-B error-spool address | software expectation (PROM 6.156 `0x1fc00eac` to `0x1fc00ec0`) |
| Was this module just powered on? | `pwr q`, once per power-up, per module controller | software expectation (controller source; 6.5.30 PROM) |
| What did the operating system ask for? | PROM-operation word in the processor-A error-spool address (`0x00_0418`), accepted when bits 27:16 hold `0x0ead`, bit 8 tested (PROM `0x1fc012c8` to `0x1fc012e8`) | software expectation |
| Why did the last run end? | Hub error registers held across a reset, reported as "Hardware Error State at System Reset" | established that they are reported (Roadmap F.1.3); which registers: unknown |

OpenBSD's halt and reboot paths store the PROM-operation word (with skip-diagnostics and skip-memory-initialisation bits) into the processor-A error-spool address immediately before the port reset (`PI+0x418` on IP27). **software expectation**. Linux's halt path writes its `PROMOP_RESTART` value to the same register; its restart path has that write compiled out. The request to skip memory initialisation implies memory survives the node reset. **inferred**.

Whether the PROM clears the `0x52737430` marker again later in a boot, so that a later `rst` repeats the two-pass reset, is **unknown** for 6.5.30: a pattern search of the image found no other access to the register by a constructed address. Further disassembly of the PROM's start-up would settle it. Either way the hardware requirement is the same: the register keeps what was last written across a node reset. The power-on clears it, because the Hub loses power. **inferred**.

**Processor-enable registers** (`0x00_0050`, `0x00_0058`) reset to zero (hwreg table; see `devices/hub/registers.toml`), and both processors execute the PROM after a reset before any enable is written, so the reset value does not hold a processor in reset. **inferred**. Whether any reset restores a processor whose enable was cleared is **unknown**. The PROM's two-pass reset needs the node reset to restart a processor that withdrew itself, so a bit-0 reset at least does. **inferred**. Where the PROM withdraws a processor is on [prom-multiprocessor-start](../../software/firmware/ip27/prom-multiprocessor-start.md) and [prom-node-numbering](../../software/firmware/ip27/prom-node-numbering.md).

**`0x02_0068`.** IRIX's register table calls it a reset-survivor flag, Linux calls it the hard-reset bit, and later Hubs use it for a credit mode. Its reset behaviour is **unknown**; no supported guest reads it to tell cold from warm.

## Power-on

**software expectation** unless stated (controller firmware source in the IRIX 6.5.7 tree; the Origin 2000 total of about 6 s is a reading of the controller firmware by another researcher and was not re-derived here beyond the Origin 200's 3 s step).

| Trigger | What starts |
|---|---|
| AC applied (master switch or breaker on) | The controller starts. It initialises its NVRAM page if blank. An Origin 200 master powers the module up if the NVRAM automatic power-on bit is set (default set on a blank page; O200 guide, printed p. 97 states the default). An Origin 2000 controller powers the module up about 6 s after its start (a 3 s display test, a 2 s wait for a multimodule controller to announce itself, then a 1 s key debounce) unless the key is off, a supply is over-temperature or a rack controller has declared itself. A slave Origin 200 controller does neither and waits for the master's forwarded `pwr u`. |
| `pwr u` over I2C or serial, the front power switch, the keyswitch to On, a rack controller's power-up | The power-up sequence: reset held, supplies enabled, a wait (3 s in the Origin 200 build), a supply check (power off again on failure), a further 1 s, the power-on latch set, reset released, publication started. An Origin 200 master also forwards `pwr u` to its slave. |
| End of a `pwr c` interval, or of the watchdog's cycle | The same sequence. |

- The controller issues the reset at power-on (rack guide, printed p. 113). Every processor then starts at the reset vector with `SR` clear, the cold entry (R10000 manual p. 337; PROM `0x1fc00c20`). **established**.
- The DC OK rails cover the node rails (rack guide, printed p. 113). **established**.
- The power-on latch is set by every power-up and cleared by `pwr q`, so `pwr q` answers `1` once per power-up and then `0`. On a four-node Origin 2000 module the one controller is shared by every node; whether each reader sees its own `1` is **unknown**. The 6.5.30 PROM's lead processor on each node asks `pwr q` on every boot and records a positive answer as a cold power-on. **software expectation**.

## Shutdown and the end state

- With the module off, the standby domain stays up. An operator can power the module on again with the front switch, the keyswitch or the rack controller. **established** (O200 guide, page 98; Roadmap PDF page 45).
- **IRIX 6.5.30, operator power-off** (`shutdown -p` and the like). Every processor reaches the kernel's restart path and switches the module-external links to eight-bit mode. The master processor sends `dsp PowerOff` and then `pwr d 1` to each module's controller, then spins until power goes. On an Origin 2000 every module gets the command, each through the first node seen in it. On a two-module Origin 200 only the lowest-numbered module's controller gets it. **software expectation** (6.5.30 PROM and kernel command-use disassembly; the 6.5.7 kernel's system-controller code shows the same message and per-module power-down calls).
- **IRIX 6.5.30, controller-initiated.** On a power-down event message the kernel starts an orderly shutdown, resends `pwr d 8` about once a second to hold power while init runs, and calls the same power-off after 120 s. **software expectation**.
- **IRIX 6.5.30, GIGAchannel cabinet shutdown request** (Origin 200 only). The kernel prints "Powering off the system." but sends `rst` to the cabinet's controller, falling back to a port reset. Despite the message, that path resets rather than powers off. **software expectation**.
- **Linux.** Its IP27 power-off routine is empty (`ip27-reset.c`); nothing powers off. **software expectation**.
- **OpenBSD.** On IP27 it prints that software power-down is not supported and loops; halt and reboot reset through the Hub. **software expectation**.
- **End state after `pwr d 1`.** The controller removes module power after the one-second countdown; an Origin 200 master also forwards `pwr d 0` to its slave. Nothing arms a power-up. Origin 2000: every module's domain is off and every controller runs on standby. Origin 200, one module: the module is off. Origin 200, two modules: both off if the lowest-numbered module is the master, through the forward. **inferred**: the link between module number and master role is not established. If the lowest-numbered module were the slave, only it would go off and the master's processors would spin in the kernel's power-off loop. A hardware capture or the PROM's module-numbering rule for the pair would settle which. In every case the standby domain stays up; an operator can wake it with `pwr u` on the master's serial port, the front switch, the keyswitch or the rack controller.

## Battery domain

The base I/O timekeeper's clock and its SRAM are on a battery and keep running with the module off. The reset values of the clock and SRAM are unknown. See [ds1744](../../devices/ds1744/README.md) and [ds1742](../../devices/ds1742/README.md).

## One-wire identity parts and the power domain

- Midplane and board one-wire identity parts (Dallas parts, such as the DS2502 on [the one-wire part page](../../devices/ds2502/README.md))
  draw their power from the data line itself, so they have no power domain of their own and answer whoever drives the line
  (established, Maxim datasheet; document 19-5075 for the DS2502). Which rail feeds the line's pull-up is unknown.
- The module controller's `nic` command is not among the commands it refuses while the module is off (controller firmware
  source in the IRIX 6.5.7 tree; software expectation; the page's controller section lists `nmi` as the refused example), so the controller
  may still read the midplane part with the module off. Unknown; a controller `nic` exchange with the module off would settle both
  this and the pull-up rail.
- No software in IRIX 6.5.30 sends `nic`: scanned for in the 6.5.30 IP27 PROM (6.156, payload SHA-256
  `c2c69bf33c375b43ec7ac511fab41ddf595be1b6838ae717e58a9a1273437fdd`), the IO6 PROM and `unix.IP27` (software expectation:
  absence from the routines read by disassembly). The 6.5.7 PROM does send it in one case: when the module's `n1` slot holds no
  node or a node without memory, the lowest-NASID node reads the module's manufacturing records through the controller's `nic`
  passthrough; whether the 6.156 payload keeps that fallback is not stated here (unknown; the 6.156 image would settle it).
  The two statements concern different builds; how the 6.5.30 scan treated that fallback is not recorded.

## Unknowns and what would settle them

| Unknown | What would settle it |
|---|---|
| Whether `rst` and the reset button give the processors a cold or a soft entry (the PROM expects cold) | A trace of processor Status at the reset vector after a module reset, on hardware |
| Whether the whole-Hub reset also resets memory contents, and which processor-interface registers it leaves alone | The Hub specification (not held), or register reads before and after one reset |
| Whether the module reset line reaches Routers, Crossbows and XIO boards | Midplane schematics, or register reads before and after a module reset |
| Whether a separate power-fail interrupt wire reaches the Hubs, besides the controller's message | Node board schematics or the Hub specification |
| What the 5 V auxiliary rail feeds on the Origin 2000 midplane besides the controller | Midplane documentation |
| Whether the controller answers the one-wire identity command with the module off, and which rail pulls the one-wire line up | A controller exchange with the module off |
| Whether a peer Hub or Router port reads reset-failed or came-up-then-failed when the other end loses power | A two-module capture across a module power-off |
| How module numbers relate to master and slave on a two-module Origin 200 | A two-tower power-off on hardware |
| Hardware timing of the module reset pulse (the controller firmware gives a 1 s wait and a 100 ms pulse; software expectation) and what the controller does while it waits | A capture of the controller's serial output around a reset, on hardware |
| Whether a bit-0 port reset or a Hub soft reset leaves memory and the Hub registers other than the two error-spool addresses intact | The Hub specification, or register reads before and after one reset |
| Whether the PROM clears the reset marker `0x52737430` later in a boot (so that a later `rst` repeats the two-pass reset) | Further disassembly of PROM start-up |
| Which Hub error registers survive a reset for the "Hardware Error State at System Reset" report | The Hub specification, or disassembly of the PROM's report routine |
| What the PROM's soft-reset entry (`0x1fc02334`) does | Further disassembly from that address |
| What the rack controller does on its Power Up, Power Down and Power Cycle actions | Reading its firmware image |
| Whether a node reset restores a processor whose enable register was cleared | A register read after such a reset |

The project's own SGI systems, an Origin 350 and an Octane2, have no Hub, Router or Origin 200 or Origin 2000 controller, so none of these can be settled on them.
