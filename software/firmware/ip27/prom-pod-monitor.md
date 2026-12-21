# IP27 CPU PROM: the POD monitor prompt, its commands and how to switch its console

Also searched as: POD, POD mode, `pod_loop`, power-on diagnostics monitor, POD prompt, "Press ENTER to continue.", `jein`, `jien`, console switch commands
`ioc3`, `junk`, `elsc`, `talk`, `go dex`, `go unc`, `go cac`, `version`, `initlog`, `setenv`, `printenv`, `dgconf`, `hubsde`. Applies to the Origin 200, Origin 2000
and Onyx2 node board CPU PROM (6.5-base build 6.11 and the 6.5.30 build 6.156).

Questions answered: which commands the POD monitor offers at its prompt; whether a console-switching command exists and what state each needs; how the prompt
is built; and how the monitor picks the console it first talks on.

Ratings follow [AGENTS.md](../../../AGENTS.md). **established** means read in the public IRIX 6.5.7 PROM source (own words) and the command list and help
strings re-read in both shipped images (6.11 and 6.156, loaded at `0xc00000001fc00000`). Nothing was run on hardware. The console choice and the LED values
while it waits are in [prom-console-selection.md](prom-console-selection.md); the I/O board's own console open is in [prom-console-input.md](prom-console-input.md).

## The prompt

`<slot><node letter> <nasid>: POD <device> <state>[ MDerr][ AltRegs 0x...]> `. The three-digit NASID is zero padded. Fields:

| Field | Meaning | Rating |
|---|---|---|
| leading text | the module slot number and a node code, then the NASID; omitted entirely when the console in use is the system controller | established |
| `<device>` | the name of the terminal in use: `Null`, `Talk` (network console, 6.11 only), `Junk`, `IOC3` or `MSC` | established |
| `<state>` | `Dex` (the PROM is running on cache used as memory, no main memory yet; this is the state POD is entered in), `Unc` (main memory, uncached) or `Cac` (main memory, cached); a value of `Bad` exists in the string table | established |
| ` MDerr` | a memory-and-directory error was recorded | established |
| ` AltRegs 0x...` | alternate register save area in use (after `altregs`) | established |

When POD is entered because a component's diagnostic value was bad, the monitor first prints "Press ENTER to continue." and waits for a key; the console
is therefore chosen before any prompt.

## How POD picks its console

The entry code calls `pod_console` with the letters `jien` (`jein` when the entry is the failure path). The letters are tried in order: `j` junk-bus UART
(local master only), `e` system-controller UART (probe), `i` IOC3 serial of the base I/O board (local master only, base I/O not disabled), `n` network
console "Talk" (6.11 only; 6.156 has no `n` arm). If nothing matches, the null device stays selected and the monitor prints nowhere. Detail and the two
images' device tables: [prom-console-selection.md](prom-console-selection.md).

## Commands

143 commands are in the command table of both images; the help text groups them as below. Argument forms are the PROM's own help lines. Established.

| Group | Commands |
|---|---|
| Calculator and symbols | `px`, `pd`, `po`, `pb` (print a value in hex, decimal, octal, binary); `nm ADDR` (look up a PROM address) |
| Registers | `pr [GPRNAME [VAL]]`, `pf [REGNO]`, `sr REG VAL`, `sf REGNO VAL` |
| Memory access | `pa ADDR [BITNO]` (print address); loads `lb lh lw ld la ADDR [COUNT]`; stores `sb sh sw sd ADDR [VAL [COUNT]]`; `sdv ADDR VAL` (store and verify) |
| Memory operations | `memset DST BYTE LEN`, `memcpy DST SRC LEN`, `memcmp DST SRC LEN`, `memsum SRC LEN` |
| Memory and directory tests | `santest ADDR`, `dirinit`, `meminit`, `dirtest`, `memtest` (each `START LEN`), `clear` and `error` (clear and show errors), `qual [1\|0]`, `ecc [1\|0]`, `im [BYTE]` (R10000 interrupt mask), `maxerr COUNT`, `scandir ADDR [LEN]`, `dirstate [BASE [LEN [STATE]]]` |
| Network and vectors | `vr VEC VADDR`, `vw VEC VADDR VAL`, `vx VEC VADDR VAL` (vector read, write, exchange), `disc` (discover the network), `pcfg [n:NODE] [v]` (dump the configuration structure), `node [[VEC] ID]` (get or set a node ID), `route [VEC NODE]`, `rnic [VEC]` (read a router's NIC), `cfg [n:NODE]`, `rtab [VEC]` (dump a routing table), `rstat VEC` (dump and clear router status) |
| Reset and control | `reset` (reset the system), `softreset n:NODE`, `call ADDR [A0 ...]`, `jump ADDR [A0 [A1]]` (invalidate the cache and jump), `resume`, `slave` (go to slave mode), `repeat COUNT CMD`, `loop CMD`, `while`, `for`, `if`, `delay MICROSEC`, `sleep SEC`, `time CMD`, `echo`, `go dex\|unc\|cac` |
| Information | `version`, `help [CMDNAME]`, `nic` (read the node's NIC), `flash`, `fflash` |
| Caches | `tlbc`, `tlbr`, `inval`, `flush`, `dtag`, `itag`, `stag`, `dline`, `iline`, `sline`, `adtag`, `aitag`, `astag`, `adline`, `ailine`, `asline`, `sscache`, `sstag` |
| Hardware self-test and links | `hubsde`, `rtrsde` (Hub and router self-diagnostics), `chklink`, `bist`, `rbist`, `disable`, `enable`, `tdisable`, `segs`, `exec`, `reconf` |
| Console selection | `ioc3`, `junk`, `elsc`, and in both 6.11 and 6.156 `talk [n:NODE a\|b]` ("Use Net UART") |
| Error registers | `crb`, `crbx`, `dumpspool`, `error_dump`, `reset_dump`, `edump_bri` |
| System controller | `sc`, `scw`, `scr`, `dips`, `dbg`, `pas`, `module`, `partition`, `modnic` |
| Miscellaneous | `verbose`, `altregs`, `kdebug`, `kern_sym`, `nmi`, `why`, `btrace`, `cpu`, `dis`, `dmc`, `fru`, `zap` (reinitialise the inventory), `powerflash NODE ...` (6.156 only, "engineering only") |
| Log and environment | `initlog`, `clearlog`, `initalllogs`, `clearalllogs`, `setenv [n:NASID] KEY ["STRING"]`, `unsetenv`, `printenv`, `log`, `setpart` |
| I/O diagnostics | `dgxbow`, `dgbrdg`, `dgconf`, `dgpci`, `dgspio`, `dgsdma` |

Not every name above has a help line in both images (6.11 prints no help for `itag`, `sscache`, `sstag` and `crbx`; the 6.156 listing has no help for `credits`,
`itag`, `sscache` and `sstag`); whether the commands still run without one was not checked.

## Console-switching commands and what each requires

| Command | Requirement | Failure text | Success text | Rating |
|---|---|---|---|---|
| `ioc3` | an IOC3 base address is found (`get_ioc3_base` nonzero) and the base I/O console search yields a UART base | "No IOC3 found." or "IOC3 found, but its not console." | "Switching to IOC3 UART" | established |
| `junk` | the junk-bus UART probe answers | "Junk UART not responding." | switches to the junk UART | established |
| `elsc` | the system-controller UART probe answers | "ELSC not responding." | switches to the controller UART | established |
| `talk [n:NODE a\|b]` | a node and CPU slice whose network UART is listening | not read | not a local switch: the monitor here becomes the client, exchanging characters with the target by vector accesses to the target's `NI_SCRATCH_REG1`, so the target needs no console of its own | established (command present in both images, help line "Use Net UART"); the exchange rule is inferred from the network-UART source header; the 6.156 device table has no Talk entry, so the target side there is **unknown** |
| `go dex\|unc\|cac` | for `unc` or `cac` the monitor must currently be in Dex mode (`go dex` itself is always accepted) | "Must be in Dex mode before switching to Cac or Unc." | for `unc` and `cac`: prints "Testing/Initializing memory", copies the PROM into memory and clears memory, then re-enters POD in the new mode; the prompt state changes | established |

So yes: three commands switch the local console (`ioc3`, `junk`, `elsc`), each probes its device first and keeps the current console on failure; `talk` instead reaches another node's console.

## Unknown

- What `talk` does in 6.156, whose console device table has no network entry. Settled by tracing the command's handler in the 6.156 image.
