# Origin 300 option slots on XBridge head E: which interrupt input each INTx reaches

Question. A base Origin 300 (one IP45 compute module, no PCI expansion module): does it carry option cards behind the
XBridge's second PCI head, widget 14 ("head E"), and which of the XBridge's eight interrupt inputs do the INTA to INTD
pins of those option slots drive? What do the IRIX PCI setup and the IP35 PROM expect, and does the PROM look at those
slots at all?

Method. The public IRIX 6.5.7 source tree (`irix-657m-src`, the kernel PCI Bridge driver, the kernel Crosstalk VME driver); the
shipped IRIX 6.5.30 IP35 objects `pcibr.o` and `xbridge.o` (`usr/cpu/sysgen/IP35boot/`), read with the repository's
host-side routine reader and a plain Capstone listing; the shipped IP35 PROM 6.210 (outer segment, addresses are
`0x1fc00000` plus the offset, payload SHA-256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`); the
*SGI Origin 300 User's Guide* 007-4365-002; published captures. Nothing was run. A reading of shipped code is established of the hardware, not a measurement of it.

## Answer

| # | Statement | Grade |
|---|---|---|
| 1 | A base Origin 300 has two option slots, on one PCI bus, on a riser card that joins the IP45 board to the I/O-8 board. The guide says so and never ties the bus to a head number. | established (007-4365-002 pp. 1, 9, 10, 12, 14, 45) |
| 2 | That bus is the XBridge's widget 14 (head E). The onboard I/O-8 devices (QLogic ISP12160 at device 1, IOC3 at 4, Lucent OHCI at 5) are on widget 15 (head F), and head E carries nothing else. | established (captures below) |
| 3 | The option slots answer as PCI devices 1 and 2 of head E. Which of the guide's labels, "PCI slot 1" or "PCI slot 2", is device 1 is not stated anywhere read here. | devices 1 and 2: established (capture); label to device: unknown |
| 4 | IRIX gives INTA and INTC of device `d` to XBridge interrupt input `d`, and INTB and INTD to input `d` xor 4. For the option slots: device 1 INTA/INTC to input 1, INTB/INTD to input 5; device 2 INTA/INTC to input 2, INTB/INTD to input 6. | established as software behaviour (IRIX 6.5.30 object code and 6.5.7 source) |
| 5 | The wire from each option connector's INTA to input 1 or 2 is what the software expects. No capture shows an interrupt delivered from an Origin 300 option card. | inferred |
| 6 | How the riser wires INTB, INTC and INTD from each connector to the XBridge inputs. | unknown |
| 7 | The PROM scans every PCI window of every XBridge head it finds, including head E, and the stock IRIX inventory lists an I/O-8 board record at both widget 14 and widget 15 of a base module. The PROM assigns no interrupt input: no store whose base is a bridge writes the bridge's INT_MODE, INT_DEVICE or INT_ADDR registers or PCI configuration offset `0x3c` or `0x3d` anywhere in the CPU PROM image. Stores at those displacements exist; each is a Bedrock, crossbar, RAM or device-window access ([the store survey](../../software/firmware/ip35/prom-bridge-interrupt-stores.md)). What it does write on an XBridge head: at head reset INT_ENABLE low word 0, INT_RST_STAT low word `0xffff` and INT_HOST_ERR low word 0; and INT_RST_STAT low word `0x41` around each guarded configuration read | scan: established (code); runs for head E on this product: inferred; no interrupt routing in the CPU PROM: established ([the store survey](../../software/firmware/ip35/prom-bridge-interrupt-stores.md)); BaseIO monitor: a PIC-only diagnostic enable and nothing that assigns inputs (same page; not re-traced base by base) |
| 7a | Fuel (Origin 300 sibling on the same XBridge): INTA of head E device 2 reaches input 2, from one OpenBSD boot with an Intel 82550 there. INTB to INTD and the slot labels of the Fuel: no source, no third published source beyond IRIX, OpenBSD and Linux (which agree on the rule). | INTA device 2: established; rest: unknown |

## 1. Option cards on head E

- The guide's overview (p. 1) and its PCI card chapter (p. 45) give two universal PCI 2.2 slots "configured on one bus",
  32 or 64 bit, 33 or 66 MHz. The I/O-8 assembly description (p. 12) says the PCI riser card carries them, with
  a connector to the IP45 board and a second nonstandard connector to the I/O-8 board. The IP45 description (p. 10)
  names the XBridge as the interface between the Bedrock and the PCI slots. The feature table (p. 14) lists two
  PCI slots for one chassis and four for two chassis.
- An owner's boot log of a single Origin 300 under OpenBSD 4.6 (OpenBSD sgi list, "Origin 300 Installation Issues",
  2009-11-23, MARC thread 125897882029839) shows two XBridges on the one crossbar of node 0: widget 15 with the ISP12160
  at device 1, the IOC3 at 4 and the OHCI at 5, and widget 14 with two Broadcom BCM5701 gigabit adapters at devices 1
  and 2. The log lists node 0's crossbar only, so widget 14 is the compute module's own head, not a
  PCI expansion module's. The two BCM5701 are therefore option cards in head E's two slots (established, with the guide's slot count).
- A 2014 OpenBSD boot of a two-module Origin 300 ("Origin 300 with NUMA link", OpenBSD sgi list, 2014-02-12, MARC thread
  139223952727384) attaches no device to `pci1`, widget 14, so no card in its option slots attached. No capture read here shows an
  IOC3 card in head E. That boot has two compute modules, so it says nothing more about a single base module.
- IRIX inventories of base modules (two published `hinv -vm` listings, a 2-processor and a 4-processor IP45) list an
  "IO8 Board" at `/hw/module/.../Ibrick/xtalk/14` and at `xtalk/15`. The 2-processor listing also shows two QLogic 12160
  adapters both labelled "PCI slot 1" and an extra pair of SCSI controllers beside the onboard pair. Head F's
  device 1 is the onboard ISP12160, so the second one is a card at device 1 of the other head (inferred).
- IRIX numbers these slots by device: the onboard IOC3 prints as "pci 4" and the OHCI as "PCI slot 5", the same device
  numbers OpenBSD prints. XBridge devices count from 0; the extra offset by one seen on a PIC is PIC-only
  ([ip35-io9-pci-wiring.md](../../questions/ip35-io9-pci-wiring.md)).

## 2. The interrupt-input rule

- **IRIX 6.5.7 source** (established for that release). The Bridge driver's default mapping from a device number and
  an INTx letter to an interrupt input is in `pcibr_intr_bits` (the kernel PCI Bridge driver, about lines 5218 to 5247). A and
  C give the input with the device's own number; B and D give the input with bit 2 of the number flipped, which is
  the other half of the eight. Devices 8 and up get no input. The only caller that replaces this rule is the VME-over-XIO
  driver, which registers its own through `pcibr_hints_intr_bits` (the kernel Crosstalk VME driver, line 81).
- **IRIX 6.5.30, IP35 objects** (established). `pcibr_intr_bits` in `pcibr.o` (`0x7534` to `0x7580`, 19 instructions,
  read whole) computes the same two cases (masks `0x5` for A and C, `0xa` for B and D, `xori 4`) and returns 0 for a
  device number at or above a count its caller passes in. `pcibr_intr_alloc` (`0x78cc`) passes the bridge's last
  device number plus one, read from byte `0x39` of the bridge record (`0x7a28`). `xbridge_attach` in `xbridge.o`
  (`0x54` to `0xdf0`) stores 7 there and 0 in byte `0x38` (`0x27c` to `0x284`): eight devices. It installs
  `pcibr_intr_bits` at record offset `0x508` from its own small-data table (`0x290` to `0x294`; relocation names
  `pcibr_intr_bits`), and replaces it only when the hints record has a non-null routine (`0xacc` to `0xae0`). The only
  IP35 object that names `pcibr_hints_intr_bits` besides `pcibr.o` is `xiovme.o`, so no Origin 300 driver changes the
  rule. The two option slots, devices 1 and 2, are well inside the count.
- **OpenBSD** (`sys/arch/sgi/xbow/xbridge.c`, `xbridge_intr_map`, and the interrupt section of its header comment) uses
  the same rule: odd letters to the device number, even letters to the number xor 4. It has one special case, for
  an onboard IOC3's SuperIO interrupt, which it sends to the INTA input of the first empty slot.
- **Linux** (`arch/mips/pci/pci-xtalk-bridge.c` at the pin `db2ddb871435`, `bridge_map_irq` and the per-slot default in the bridge
  set-up) gives the same rule for the Bridge and XBridge host: INTA and INTC use input `slot`, INTB and INTD input `slot ^ 4`
  (established as public driver behaviour). The `d - 1` rule seen in Linux's IA-64 SN2 code is the PIC's pin rule ([PIC page](../../devices/pic/README.md#which-pic-pin-an-inta-to-intd-lands-on-and-what-sal-call-0x02000057-returns-snprom-1054-and-443-shub-1)), so
  there is no IRIX against Linux disagreement for an XBridge machine such as the Fuel: all three sources agree. Which physical
  slot sits at which device number on a Fuel, and which input each slot's INTA to INTD pin reaches on the board, is
  **unknown**: no published source holds the Fuel wiring, and this is settled by a Fuel schematic or an IRIX `hinv -v` that names each slot's device and pin.
- **What the captures add.** The Origin 300 log prints interrupt 1 for the BCM5701 at device 1 and 2 for the one at
  device 2, and 1, 4 and 5 for the head F ISP12160, IOC3 Ethernet and OHCI. The IOC3 SuperIO prints 0, which is
  device 4 xor 4 as well as OpenBSD's first-empty-slot choice. The numbers are the XBridge input, not the device number
  (inferred: a device number would print 4 for the SuperIO), so they are what the driver assigned by the rule above.
  That log ends in a root-mount panic and the BCM5701 attach is polled, so it does not show an interrupt arriving.
  A different board with the same XBridge head does: on a Fuel, an Intel 82550 card at head E device 2 (widget 14) is
  assigned input 2 ("irq 2") and carries an NFS mount and interactive use in the published OpenBSD story (message
  dated 2009-05-03). That supports the device 2 INTA wire on that board's riser. It does not transfer to the
  Origin 300 riser: topology does not carry between boards.
  So on a Fuel the first free add-in position is head E (widget 14) device 2, where that observed card sat; head E device 1 is the
  second position (inferred by elimination: widget 15 already holds the onboard ISP12160 at device 1, IOC3 at device 4 and USB at device
  5). Head F devices 2 and 3 are free but which slot label each is stays **unknown**.
- **What is not covered.** INTB to INTD of an option connector. The cards in the Origin 300 log are single-function and
  use INTA. The IRIX Broadcom driver takes INTB only for a second function
  ([ip35-io9-pci-wiring.md](../../questions/ip35-io9-pci-wiring.md)), and the one published inventory with dual-port
  Broadcom cards has them on an expansion module, not in a base module's slots. The B/D half of the rule is therefore
  established for head E.

## 3. What the PROM does with these slots

- The routine at `0x1fc4247c` takes the widget's base address and a mode word, and walks the eight configuration
  windows at base plus `0x20000` in steps of `0x1000` (loop at `0x1fc426d8` to `0x1fc426d4`, per-window probe
  `0x1fc47d44`). It matches the identification dword against a table of known devices (SGI IOC3, the two OHCI parts
  `0x5802` and `0xc861`, QLogic and Broadcom parts, among others). No compare against widget number 13, 14 or 15
  appears in the routine, so head E is treated like head F (established for the code; that the scan is called for
  widget 14 on a base module is inferred, since its callers were not traced).
- Corroboration for the call: the configuration table OpenBSD prints from the PROM on a Fuel has a board record in slot
  `e` for widget 14 (two components) as well as one for widget 15 (four). The IRIX inventories above list an I/O-8
  board at both heads of a base module.
- The scan routine's range holds no store to the bridge's interrupt registers (`0x108`, `0x118`, `0x120`, `0x130`) and none to
  configuration offsets `0x3c` or `0x3d`. The whole CPU PROM image was then searched ([the store survey](../../software/firmware/ip35/prom-bridge-interrupt-stores.md)):
  the only stores whose base is a bridge are the head reset (INT_ENABLE and INT_RST_STAT, and INT_HOST_ERR on a non-PIC part, which includes an XBridge head), a
  bridge diagnostic that exercises INT_ENABLE, INT_HOST_ERR and INT_RST_STAT for the head's own error interrupt, and a helper that stores `0x41` to INT_RST_STAT around each guarded
  configuration read. Nothing writes INT_MODE, INT_DEVICE, any INT_ADDR or configuration `0x3c`/`0x3d`, so "the PROM never assigns interrupt inputs" is established for the CPU PROM image;
  a store at one of those displacements in the PROM is never a bridge store (it is the kernel directory in node memory, saved CP0 state, PROM records, Bedrock or crossbar registers or a card's window). Routing
  on head E is therefore whatever the booted kernel programs. Once the head reset has run (inferred for head E) every interrupt is masked and the pending bits are cleared, and INT_MODE, INT_DEVICE and INT_ADDR
  stay as they were at power-on until the kernel writes them. The PROM's
  console path polls, which is consistent.

## Does this contradict the PCI expansion module's slot map?

The slot map in question gives each of devices 1 and 2 behind an XBridge the inputs d and d xor 4 (INTA to INTD:
1, 5, 1, 5 for device 1 and 2, 6, 2, 6 for device 2), as the PCI expansion module's slots use. Nothing read here
contradicts INTA to inputs 1 and 2 for devices 1 and 2. Three points to keep straight when that map is rated:

1. "Observed" for INTA rests on a driver's assignment in a boot log plus delivery on a Fuel; for an Origin 300 option
   card it is the software rule agreeing with the devices seen, so inferred in this repository's terms.
2. INTB to INTD of an option slot follow the B/D half of the same rule (inputs 5 and 6 for devices 1 and 2) in
   both IRIX and OpenBSD. That is established; the wiring is unknown.
3. The rule differs between bridge types only in the device count: eight on an XBridge, four on a PIC. The
   expansion module's XBridges and the compute module's share the rule. The PIC-based IO9 of an Origin 350 is a
   different topology and must not borrow head E's device numbers.

## What a SCSI driver needs from INTA on this head

The IRIX `ql` driver connects the ISP1040's interrupt on PCI interrupt line A only, so the head E input
it depends on is the one the software rule gives INTA for the device number: input 1 for device 1.
Its firmware-load and register-test mailbox commands wait on a semaphore that only an interrupt wakes, so
without delivery the first such command after the driver enables interrupts, the mailbox register test,
ends in a "Mailbox timeout" message after at least 10 seconds. The commands before it (reset, firmware
parity step) are polled. The full sequence and how to read the timeout line are in
[the ISP1040 completions page](../../devices/isp1040/completions.md). A driver that completes the
mailbox test and then never sees a response is not a wiring fault of this kind, because mailbox
completion and response-queue notification use the same interrupt line.

## Unknown, and what would settle it

| Item | What would settle it |
|---|---|
| Whether INTB, INTC and INTD of head E's option connectors reach inputs 5 and 6 (INTB, INTD) and 1 and 2 (INTC) for devices 1 and 2, as the software rule says | the riser board's published schematic or net list, or an owner's boot log or IRIX interrupt listing from an Origin 300 with a dual-function or dual-port adapter in an option slot, showing which input its second function uses and that it fires |
| Which guide label ("PCI slot 1", "PCI slot 2") is device 1 | a published riser drawing with the IDSEL wiring, or an owner log naming the slot label beside the device number |
| Whether an interrupt is delivered from an Origin 300 option card on INTA | an owner log of a single module with an interrupt-driven option card in use (disk or network traffic) and its interrupt count or a loaded NFS session |
| Why an emulated ISP1040 on a Fuel head E completes no command (four failing runs reported) | Unknown. The wiring does not explain it: the ISP1040 is single-function INTA, the shipped IRIX driver connects only line A (input 1 for device 1 by the software rule above), and that rule gives the 82550 on device 2 the input that is already seen to deliver. The shipped binaries do not say what a non-IRIX driver does on this head. A byte search of the PROM 6.210 CPU image missed the ids at first: `0x10201077` (ISP1020 and ISP1040) and `0x12161077` are compared in the base-address programmer `0x1fc4662c`, which gives such a device memory and bus-master enable, writes BAR 0 and BAR 1 and sets the head's Device(n) window offset, and writes no interrupt line ([the store survey](../../software/firmware/ip35/prom-bridge-interrupt-stores.md)). What the driver needs from the interrupt is in the next section. Would be settled by the trace of the first mailbox command (command word written, interrupt line state, interface-status, semaphore and mailbox 0 reads) set against the Linux qla1280 or OpenBSD qlw sequence, or by an owner's log of the same adapter on a head E option slot. A model run shows the model's behaviour, not the hardware's |
| Whether the PROM writes interrupt registers or the PCI interrupt line anywhere | Answered for the CPU PROM image ([the store survey](../../software/firmware/ip35/prom-bridge-interrupt-stores.md)): it resets INT_ENABLE and INT_RST_STAT (and INT_HOST_ERR on an XBridge) at head reset, writes INT_RST_STAT `0x41` around guarded configuration reads and exercises INT_ENABLE, INT_HOST_ERR and INT_RST_STAT in a diagnostic; it never writes INT_MODE, INT_DEVICE, INT_ADDR or configuration `0x3c`/`0x3d`. The BaseIO monitor writes INT_ENABLE and INT_RST_STAT only inside an IOC3 loopback diagnostic and never INT_MODE, INT_DEVICE or INT_ADDR (same page) |
