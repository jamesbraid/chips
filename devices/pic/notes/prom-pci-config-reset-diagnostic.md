# What the IP35 PROM expects of a PCI device's Command/Status word and BAR 0 before software touches it

The IP35 CPU PROM 6.210 runs a configuration-space check, `io_config_space`, that compares the Command/Status dword and
BAR 0 of nine known PCI devices behind a PIC against fixed reset values; for the IOC4 it expects Status `0x0220` and
Command `0`. Ratings follow [AGENTS.md](../../../AGENTS.md): established, observed, software expectation, inferred, approximation, unknown. Nothing was run.

Image: IP35 `ip35prom.img`, unpacked segment (sha256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`,
load address `0xc00000001fc00000`); addresses below are image addresses. Global pointer `0xc00000001fd6f740`, so a table
word at `-N($28)` is read from segment offset `0x16f740 - N`.

## The routine (established)

- Entry `0x1fc4247c`; the name string "io_config_space" is at `0x1fc84a48`. It returns 0 at once when the low nibble of
  its mode word (`a0`) is 2 (`0x1fc424b8`). `a1` is the head's window base.
- Loop over configuration devices 0 to 7 of the head: window `base + 0x20000 + 0x1000 * d` (`0x1fc4264c`,
  `0x1fc426d4`). The identification dword at `+0` is read through the guarded-read helper `0x1fc47d44`
  (`0x1fc426ec`). The dword is device id in bits 31:16, vendor id in 15:0.
- A compare tree on that dword (`0x1fc426f4` to `0x1fc42d70`) selects, per recognised part, a name string, a
  compare flag (`s3`), a mask (`s4`) and the expected Command/Status word (stack slot `+408`, `0x1fc42bac`
  and its siblings) and the expected BAR 0 word (`s6`). Devices with the compare flag clear are named and counted but
  not compared.
- When the compare flag is set and mode bit `0x40` of `a0` is **clear** (`0x1fc426b4` to `0x1fc426bc`): load the
  32-bit word at config `+4` (`lw`, `0x1fc42940`), AND both it and the expected word with the mask, and on a mismatch print
  "Command Status reg reset val Miscompare" with expected, received and mask (`0x1fc42c1c`). Then load config `+0x10`
  and compare with the expected BAR 0 word; a mismatch prints "Base Address reg reset val Miscompare" (`0x1fc4295c`
  to `0x1fc42988`). Whether it matches or not, the routine then stores the expected BAR 0 word back to `+0x10`
  (`0x1fc426c4`, `0x1fc42988`). With mode bit `0x40` set, the compare is skipped and only that store is done.
- The word at `+4` is the PCI dword: Command in bits 15:0, Status in 31:16 (`lw` of a configuration window, no byte
  position correction in the address).

So with mode bit `0x40` clear the PROM depends on each listed device still holding its power-on or reset Command/Status
and BAR 0. Per the repository's reset rule that is **inferred** as a reset value (the PROM relies on it before its own
first write to that device), not established.

## Expected values (established for the first three rows; inferred for the rest)

Expected word is Status (high half) and Command (low half). The mask removes bits the PROM does not require:
`0xfff7ffff` clears dword bit 19 (Status bit 3, interrupt status); `0xff7fffff` clears bit 23 (Status bit 7,
fast back-to-back capable).

| ID dword (device, vendor) | Part (PROM string) | Mask | Expected Command/Status | Expected BAR 0 |
|---|---|---|---|---|
| `0x100a10a9` | IOC4 | `0xfff7ffff` | `0x02200000` (Status `0x0220`, Command 0) | 0 |
| `0x10201077` | QLogic SCSI | none | `0x02000000` | 1 |
| `0x12161077` | QLogic 12160 (the IO9 SCSI part) | none | `0x02b00000` (Status `0x02b0`) | 1 |
| `0x000310a9` | IOC3 | none | `0x02800000` | 0 |
| `0xc8611045` | Opti 82C861 | none | `0x02800000` | 0 |
| `0x8009104c`, `0x8019104c` | TI 1394 | none | `0x02100000` | 0 |
| `0x580111c1` | USS302 | `0xff7fffff` | `0x02000000` | 0 |
| `0x580211c1` | USS312 | none | `0x02000000` | 0 |

The first three rows were followed arm by arm in the listing (IOC4 `0x1fc42a2c` to `0x1fc42a4c`; QLogic 1020
`0x1fc42bbc` to `0x1fc42be8`; QLogic 12160 `0x1fc42b8c` to `0x1fc42bb8`). The other rows come from stepping the compare
tree with a small interpreter over the real instructions, once per identification dword, and have not been read arm by
arm: **inferred**. Parts the tree names but does not compare (SGI link and expansion parts, the Psitech RAD1, the
hub UART parts, the Broadcom 570x, QLogic fibre channel, TI `0xac28104c`) have the compare flag clear.

PCI field meanings of the expected Status values, from the public Linux header `include/uapi/linux/pci_regs.h`
(linux-mips `c9bace5bce3ea330dec7696e4bf54b2f48b5cba8`, lines 52 to 66): bit 4 capability list `0x10`, bit 5 66 MHz
capable `0x20`, bit 7 fast back-to-back `0x80`, DEVSEL timing in bits 10:9 (`0x200` medium). So the PROM expects the
IOC4 to report 66 MHz capable with medium DEVSEL and no Command bits set, the 12160 to add fast back-to-back and a
capability list, and so on (names established as the header's; that the parts implement them is the PROM's
expectation). These Status bits are read-only capability fields in the PCI specification (PCI Local Bus Specification
2.2, section 6.2.3), so a driver cannot have set them: the expectation is about the device, not about software
initialisation.

## What public software and captures say about the IOC4 word

- Linux `drivers/misc/ioc4.c` (linux-mips `c9bace5b`, lines 350 to 355) reads the dword at `PCI_COMMAND` and writes it
  back with parity-check and SERR enable ORed in. That is initialisation after enable, not a reset observation.
- A Linux-kernel mailing-list post of 2005-03-10 ("Re: AGP bogosities") carries an `lspci -v` listing of a host whose
  IOC4 at `0000:01:01.0` is revision `0x4f` with flags "66Mhz, medium devsel", plus the bus-master flag. It does not give
  the raw dword and is after driver initialisation. Carried from a prior note; not re-read here. Grade: observed for
  revision `0x4f` on that host; inferred for the IO9 IOC4.
- The public OpenBSD Origin 350 report (OpenBSD on SGI, part 5, 2009) prints the IOC4 as revision `0x53` and does not
  print its Command/Status dword. Published PROM captures print the IOC4 as `0x53` (an Origin 350, one Tezro) and `0x4f` (another Tezro)
  ([IO9 wiring](../../../questions/ip35-io9-pci-wiring.md), [Tezro topology](../../../platforms/ip35/tezro-io-topology.md)). Carried from a prior note.
- No public source states the IOC4's Command/Status reset value, or whether it differs between revisions `0x4f` and
  `0x53`. The PROM expectation above is the only source for revision `0x53`. Whether anything wrote the device's
  Command before the check (the PROM's own PCI-function setup, `0x1fc45f7c` and `0x1fc45d10`, works on the same bus)
  was not traced, so the expectation is a reset value only if nothing did (**unknown**; route: a PROM trace of the
  configuration accesses before `0x1fc42940`).

## Sources

- IP35 CPU PROM 6.210 (`ip35prom.img` sha256 `d74b4b7ef9c11c66692019db9af698104595be7a0573a86feae8a83441921318`,
  unpacked segment sha256 above): `0x1fc4247c` to `0x1fc42d90`, strings at `0x1fc84a48` and `0x1fc84c28` to `0x1fc84d18`.
- Linux (linux-mips) `c9bace5bce3ea330dec7696e4bf54b2f48b5cba8`: `include/uapi/linux/pci_regs.h`,
  `drivers/misc/ioc4.c`.
- PCI Local Bus Specification, revision 2.2 (1998; Library `io-chip/pci-local-bus-spec-2.2-1998.pdf`), section 6.2.3 (Device Status), the status register bits table on printed pp. 197 and 198: bit 4 (capabilities list), bit 5 (66 MHz capable) and bit 7 (fast back-to-back capable) are optional read-only bits, and bits 10:9 (DEVSEL timing) are read-only. Established. The bit names in the PROM comparison above are the public Linux header's.
- Linux-kernel mailing list, 2005-03-10, "Re: AGP bogosities" (`lspci -v` transcript). Carried from a prior note.
- OpenBSD on SGI, part 5 ("Hardware galore"), 2009, Origin 350 dmesg. Carried from a prior note.
