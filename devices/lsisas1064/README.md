# LSI Logic LSISAS1064 PCI-X SAS controller (Altix 330 system disks), under mptbase, mptsas and mptscsih

Also searched as: SAS1064, LSI SAS1064, Fusion-MPT SAS, MPI, `mptbase`, `mptscsih`, `mptsas`.

The LSISAS1064 is LSI Logic's four-phy PCI-X SAS/SATA controller, the Altix 330's disk controller. Mode: **no-spec**. No LSI data sheet or MPI specification is held. Everything below is what Linux's Fusion-MPT drivers
and LSI's own header files (shipped with those drivers) say, plus one boot console captured on a real Altix 330. The
drivers are not a hardware reference: a register is only as good as the driver's use of it.

The part is the controller that Figure 3-4 of the Altix 330 guide calls "LSI SAS/SATA Controller"
(`p.76@007-4790-001`). Where it sits and what the other base I/O parts are is on
[the Altix 330 onboard devices page](../../platforms/sn2/altix-330-onboard-devices.md), which also explains the rating
labels used here: **established**, **inferred**, **unknown**.

Sources, each cited where used:

- Linux `c339f4010dea` (current mainline, 2026-10-28): `drivers/message/fusion/mptbase.c`, `mptsas.c`, `mptscsih.c`,
  `mptbase.h` and the LSI headers under `drivers/message/fusion/lsi/` (`mpi.h`, `mpi_ioc.h`, `mpi_cnfg.h`). Cited as
  `path@c339f4010dea`.
- The debian-ia64 list post "Has anyone ever got Debian to install on an SGI Altix?", message-id
  `64028F45-B91F-4490-A8F2-DB35EC4BF796@chiark.greenend.org.uk` (2005-08-26). It quotes the kernel log of an Altix 330
  running SUSE's 2.6.8 kernel with the Fusion MPT base driver 3.02.18. Cited as "the 330 console". That driver is older
  than the one read here; where a printed line depends on driver version the text says so.
- LSI Logic, *PCI-X to 3.0 Gbits/s Serial Attached SCSI (SAS) Host Adapters User's Guide*, `DB15-000333-02`, version 2.1,
  June 2006 (card-level guide for add-in adapters, not the 330's board). Its preface names the part manuals
  "LSISAS1064 PCI-X to 4-Port Serial Attached SCSI/SATA Controller Technical Manual, `DB14-000274-xx`" and the same for the
  1068 as "8-Port" (`p.vi`). Cited as `p.N@DB15-000333-02`.
- `pci.ids` version 2026.09.23 for the names of ids.

## Short answer

| Question | Answer | Rating |
|---|---|---|
| PCI ids | `1000:0050` (LSI Logic, "SAS1064 PCI-X Fusion-MPT SAS") | established for the name (`pci.ids`); established for the match (`mptsas_pci_table`, `mptsas.c@c339f4010dea`) |
| Present on a real 330 | one IOC, bus `0000:01`, device 1, function 0, INTA, driver line "LSISAS1064" | established (the 330 console) |
| Ports | `NumberOfPorts = 1` in IOCFacts; four phys (SAS IO Unit page 0 `NumPhys`) | established for the port count; established that the part is a four-port controller and the 1068 an eight-port one (`p.vi@DB15-000333-02`); how many phys the 330 board wires out is unknown |
| Firmware | the driver neither uploads nor downloads firmware unless IOCFacts sets the download-boot flag. Where the 330's firmware is held (the chip's own flash, or loaded by the node board) is unknown | established for what the driver does; the console shows no firmware error, which does not rule out a silent host-side step, so the flag being clear is inferred; unknown for where the code lives |
| Firmware version | `FWVersion.Word = 0x00040200` (major 0, minor 4, unit 2, dev 0) | established |
| Request queue depth | `MaxQ=203` | established; `GlobalCredits = 203` inferred |
| Chip revision (PCI revision id) | not known | unknown |
| Class code, subsystem ids, BAR sizes | Linux reads none of them. The PROM's diagnostic expects class `0x010000` and subsystem vendor `0x1000`, which tests a driver's expectation and not a read of the part. Nothing was read from a real 330 | established for the PROM's two values; unknown for what the part reports, and unknown for BAR sizes |
| Doorbell and handshake contract | below | established |
| What differs from a 1068 | four phys instead of eight, device id `0050` instead of `0054`, the product name string; no other driver path differs | established |

## What the real 330 showed

From the 330 console (SUSE kernel 2.6.8, driver 3.02.18, reading the PCI ids from the ACPI interrupt lines and the
driver banner):

- `ACPI: PCI interrupt 0000:01:01.0[A]: no GSI`, then `PCI: Found IRQ 62 for device 0000:01:01.0`: the controller is
  device 1 on bus `01`, one function, interrupt pin INTA. The IRQ number 62 is the kernel's, not a hardware value.
- `mptbase: Initiating ioc0 bringup`, then `ioc0: SAS1064: Capabilities={Initiator}`: IOCFacts and PortFacts 0 were
  read and `PortFacts.ProtocolFlags` has the initiator bit and neither the target nor the LAN bit.
- `scsi0 : ioc0: LSISAS1064, FwRev=00040200h, Ports=1, MaxQ=203, IRQ=62`: firmware version word, `NumberOfPorts` and
  the request depth as printed by the summary routine (`mpt_print_ioc_summary`, `mptbase.c@c339f4010dea`).
- One disk, `ATA HDT722525DLA380 A80A` at channel 0, id 0, 488397168 sectors. It is a SATA disk behind the SAS
  controller (STP), so the model must present a SATA device in the SAS topology, not only SSP targets. This driver
  version predates `mptsas`; the older driver showed the disk through the SCSI host with `ATA` as the vendor string.

Nothing else about the chip was printed: no PCI revision, no firmware date, no phy count.

## PCI identity and resources

- Vendor `0x1000`, device `0x0050`. The device id is `MPI_MANUFACTPAGE_DEVID_SAS1064` (`lsi/mpi_cnfg.h@c339f4010dea`,
  line 580) and the first row of `mptsas_pci_table` (`mptsas.c`, line 5380). The 1068 is `0x0054` and the PCI Express
  parts `0x0056` (1064E) and `0x0058` (1068E); `0x005c` is a 1064A. Established. `0x005a`, `0x005e` and `0x0062` are the 1066E, 1066 and 1078 (`lsi/mpi_cnfg.h`, lines 583, 584 and 588); the PROM's driver binds them too ([binding row](../../software/firmware/snprom/efi-lsisas.md#2-what-stops-the-child-handle)). Established.
- The driver matches on the ids only (subsystem `PCI_ANY_ID`) and never reads the class code. A model should still
  report the SCSI storage class. The PROM's PCI test expects class `0x010000` (SCSI, interface byte 0) and the LSI vendor id `0x1000` as the subsystem vendor (established; see the PROM table below). The class and subsystem the real part reports are unknown; an `lspci -nnvv` of a 330 would settle them.
- Revision: `mpt_get_product_name` names the part by revision, 0x00 to 0x03 as A1 to A4 and any other value plain
  "LSISAS1064" (`mptbase.c`, lines 1518 to 1536). The 330 console printed the plain name from a driver whose table is
  unknown to us, so the revision of the 330's part is **unknown**. Any value is acceptable to the driver.
- Memory BAR: `mpt_mapresources` requests only memory BARs (`pci_select_bars(IORESOURCE_MEM)`), walks the resources in
  index order, and maps the first memory resource it finds with `ioremap(start, len)` (`mpt_mapresources`, `mptbase.c`, line 1636).
  An empty or absent memory BAR fails the probe with `-EINVAL`. On a 1064 the lowest-numbered memory BAR holds the system
  interface register block (inferred: the driver maps that BAR and reads the registers there); the highest register the driver touches is RequestHiPriFifo at `0x48`, so the BAR must cover at least `0x4c` bytes.
  Its real size and the presence of a second memory BAR (diagnostic memory) are **unknown**. The driver uses a second
  one only through the diagnostic read/write registers below.
- I/O BAR: remembered for the download-boot path (`pio_mem_phys`) and otherwise unused. Because the 1064 and 1068 share
  an erratum, `mpt_attach` clears I/O decode in the command register (`errata_flag_1064`, `pci_disable_io_access`;
  `mptbase.c`, lines 1931 to 1934 and 1966). It turns it back on only inside `mpt_downloadboot` (lines 3742 and 3809).
  A model need not decode I/O space for this part. Established.
- DMA mask: 64-bit if the kernel's required mask exceeds 32 bits, else 32-bit (`mpt_mapresources`). With a 64-bit mask
  the driver builds 64-bit simple elements and tells the IOC the upper 32 bits of its request, reply and sense frames
  in IOCInit (`HostMfaHighAddr`, `SenseBufferHighAddr`; `SendIocInit`, `mptbase.c`, line 3327). The IOC must use those
  two values for every frame address it later reads from the FIFOs. Established.
- Interrupts: a shared INTx line (`request_irq(..., IRQF_SHARED, ...)`). MSI is off unless the module parameter
  `mpt_msi_enable_sas` is set. The handler starts by reading the reply FIFO, not the interrupt status register, and
  returns "not mine" when the read gives `0xffffffff` (`mpt_interrupt`, `mptbase.c`). So an empty reply FIFO must read
  all ones. Established.
- PCI-X: Linux does nothing with it for this part (no capability lookup, no PCI-X register access; `mpt_attach` touches config byte
  `0x6a` only for the FC929X, FC919X and 53C1030). The PROM's driver does read a PCI-X status dword, at fixed config offset `0x6c`
  (the status register of a PCI-X capability it assumes at `0x68`; the code reads the constant `0x6c` and follows no capability pointer, so a different capability offset on a real part would not be found, and the `0x68` is inferred, `0x6c` is what the code reads); see
  [the EFI LSI driver page](../../software/firmware/snprom/efi-lsisas.md#1-the-pci-configuration-test). Established.
- Bus-master enable: the driver calls `pci_set_master` only after the IOC reported READY and facts were read.

## System interface registers (memory BAR, little-endian 32-bit)

Offsets and names are from `SYSIF_REGS` (`mptbase.h@c339f4010dea`, lines 344 to 365) and the constants in `lsi/mpi.h`.
All accesses are 32-bit. Established throughout; what a register does beyond the driver's use is unknown.

| Offset | Name | What the driver does with it |
|---|---|---|
| `0x00` | Doorbell | Read: bits 31:28 IOC state (`0x00000000` reset, `0x10000000` ready, `0x20000000` operational, `0x40000000` fault), bit 27 doorbell-in-use, bits 26:24 who-init, bits 15:0 fault code or handshake reply data. Write: a function code in bits 31:24 and a count in bits 23:16 (handshake and resets), or a request word during a handshake. |
| `0x04` | WriteSequence | Writing `0xFF`, `0x04`, `0x0B`, `0x02`, `0x07`, `0x0D` in turn opens diagnostic mode. Only error and reset paths use it. |
| `0x08` | Diagnostic | Bits: `0x01` memory enable, `0x02` disable ARM, `0x04` reset adapter, `0x10` read/write enable, `0x20` reset history, `0x40` flash bad signature, `0x80` DRWE (diagnostic mode on), `0x200` prevent IOC boot, `0x400` clear flash bad signature. Used by `mpt_diag_reset` and `mpt_downloadboot`. |
| `0x0c` | TestBase | not touched |
| `0x10`, `0x14` | DiagRwData, DiagRwAddress | Firmware download only (`mpt_downloadboot`). Not reached when the flag below is clear. |
| `0x30` | IntStatus | Bit 31 IOP doorbell status (set while the IOC has not yet taken the last handshake word), bit 3 reply message interrupt, bit 0 doorbell interrupt. The driver writes 0 to clear. |
| `0x34` | IntMask | `0xffffffff` masks everything; the driver enables replies by writing `0x00000001`, that is, reply interrupt unmasked (bit 3 clear) and doorbell interrupt masked. |
| `0x40` | RequestFifo | Post a request: frame bus address (low 32 bits) with a 2-bit block count in bits 1:0, see below. |
| `0x44` | ReplyFifo | Write: return a free reply frame (address) or an address-reply acknowledgement. Read: next reply, or `0xffffffff` when empty. |
| `0x48` | RequestHiPriFifo | Post a task-management request when `IOCFacts.IOCCapabilities` bit 0 is set and `MsgVersion >= 0x0105` (below); otherwise unused |
| `0x50` | HostIndex | not used |
| `0x90` | Fubar | not used |

`Reset_1078` at `0x10fc` exists only for the 1078 and is not part of a 1064.

## Bring-up the model must survive, in order

Everything here is what `mpt_attach` and `mpt_do_ioc_recovery` do (`mptbase.c@c339f4010dea`, lines 1763 and 2289).
Established.

1. `IntMask = 0xffffffff`, `IntStatus = 0`.
2. `MakeIocReady` (line 2911). The driver reads Doorbell. If bit 27 is set, or the state is fault or operational, it
   resets; if the state is READY (`0x10000000`) it continues at once. A model that comes up READY with the doorbell
   idle never enters the diagnostic reset path. After a power-on or diagnostic reset the model must again present
   READY. `Diagnostic` bit 0x04 (reset adapter) clears itself after the reset, and DRWE drops.
3. `IOCFacts` over the doorbell handshake (below), up to five tries.
4. `PortFacts` for port 0 over the handshake.
5. `request_irq`, `pci_set_master`.
6. Allocation of the reply frames (`reply_depth` of them, `0x50` bytes each) and post each address to `ReplyFifo`.
7. `IOCInit` over the handshake, then `PortEnable` over the handshake. `PortEnable` may take a long time: the driver
   waits up to 300 seconds for a SAS part. Then Doorbell must read `0x20000000` (operational). The driver polls it once per
   `msleep(1)` for `60 * HZ` less one passes, so the bound is about 60 seconds of wall time, not less (each sleep lasts
   at least a jiffy). If the bound runs out, the loop's own timeout message is unreachable and bring-up goes on without an
   error here; the failure shows later, when a config request or `mptsas_probe` sees a state other than operational.
8. `EventNotification` over the handshake (only if `IOCFacts.EventState` is 0).
9. Config pages through the message queue: IOC page 1, IO Unit page 2 and Manufacturing page 0 (all optional, below),
   and IOC pages 2 and 3 only for a firmware that reports integrated RAID.
10. `mptsas_probe`: SAS IO Unit pages 0 and 1, then per phy SAS PHY page 0 and SAS Device page 0.

`mptsas_probe` returns `-ENODEV` unless the last state is operational and the adapter is active, and skips the host if
no port reports initiator protocol (`mptsas.c`, `mptsas_probe`).

### Doorbell handshake (`mpt_handshake_req_reply_wait`, `mptbase.c`, line 4649)

1. Driver writes `IntStatus = 0`, then Doorbell = `0x42000000 | (dwords << 16)` (function handshake).
2. IOC sets `IntStatus` bit 0 and Doorbell bit 27. The driver waits up to 5 seconds for bit 0, reads Doorbell and fails
   if bit 27 is clear, then writes `IntStatus = 0`.
3. IOC clears `IntStatus` bit 31 to acknowledge. The driver waits for that after the first write and after each request
   word it writes to Doorbell. Request words are assembled little-endian from the request bytes.
4. The reply comes back 16 bits at a time: for each half-word the IOC sets `IntStatus` bit 0 and puts the value in
   Doorbell bits 15:0; the driver reads it and writes `IntStatus = 0`. The first half-word pair gives `MsgLength`
   (reply size in 32-bit words, byte 2 of the reply). After the last half-word the driver waits for one more
   `IntStatus` bit 0, and clears it. That final event is the IOC closing the handshake. A write of 0 to `IntStatus` clears bit 0, and the IOC sets it again when the next half-word or the final event is ready (inferred: after each half-word the driver writes 0 and at once waits for bit 0 as the sign of the next one, so a bit that stayed set would let it read ahead of the IOC; NetBSD's driver does the same and comments its write as clearing the interrupt, `mpt_send_handshake_cmd` and `mpt_recv_handshake_reply`, `sys/dev/ic/mpt.c@07004b2a9dac`).

A model that skips the final event hits `Handshake reply failure!`.

### IOCFacts (request `Function = 3`; reply 0x50 bytes; `lsi/mpi_ioc.h`)

The driver's own checks and uses, so a model knows which values matter:

| Field | Driver use | 330 value |
|---|---|---|
| `MsgLength` | must be greater than 6 (the dword offset of `RequestFrameSize`), else `Invalid IOC facts reply` | unknown (the header's reply structure is 0x14 dwords) |
| `MsgVersion` | `>= 0x0105` makes the driver send its own MPI version in IOCInit and handle the host page buffer; `< 0x0102` selects the old 16-bit firmware version | unknown |
| `HeaderVersion` | `mptsas`: unit byte below `0x0e` sets `old_sas_discovery_protocal` | unknown |
| `IOCExceptions` | bit `0x0008` (persistent table full) triggers a persistent-table clear | clear |
| `MaxChainDepth` | scatter-gather table size in `mptsas_probe` | unknown |
| `WhoInit` | saved on first bring-up | unknown |
| `BlockSize` | the driver divides by it to get the 2-bit block count it ORs into the request FIFO value: `((63 / (BlockSize * 4)) + 1) & 3`; zero divides by zero | unknown; must be non-zero |
| `Flags` | `0x01` download-boot (see Firmware), `0x04` host page buffer persistent | `0x01` must be clear; see below |
| `ReplyQueueDepth` | `reply_depth = min(128, this)` | unknown |
| `RequestFrameSize` | in dwords, must be non-zero; `req_sz = min(128, 4 * this)` | unknown |
| `ProductID` | `(ProductID & 0x0f00) > 0x0300` sets `ir_firmware` (integrated RAID) | unknown; the 330 disk was a plain disk, not a volume |
| `GlobalCredits` | `req_depth = min(1023, this)` | `MaxQ=203` observed, so `GlobalCredits >= 203`; equal to 203 inferred |
| `NumberOfPorts` | printed, and the loop bound for the initiator check in `mptsas_probe` | **1** (established) |
| `EventState` | 0 makes the driver send EventNotification | unknown |
| `FWImageSize` | upload size when download-boot is set | unused when the flag is clear |
| `FWVersion` | printed | `0x00040200` (established) |
| `IOCCapabilities` | bit 0 (high-priority queue) with `MsgVersion >= 0x0105` sends task management through `RequestHiPriFifo`, else through the doorbell handshake (see task management below); `mptscsih` is the reader | unknown |
| `HostPageBufferSGE` | read for `MsgVersion >= 0x0105` when the buffer is not persistent: its length says how much host memory the driver must donate | unknown |

### PortFacts (request `Function = 5`, port 0; reply 0x28 bytes)

| Field | Driver use | 330 value |
|---|---|---|
| `PortType` | not read | unknown (`0x30` is SAS) |
| `MaxDevices` | used for SCSI and FC; ignored for SAS | unknown |
| `PortSCSIID` | for SAS the driver uses it as the maximum device count: `devices_per_bus = min(this, 256)`, and sends that in IOCInit as `MaxDevices`. A zero here gives a bus of zero targets. | unknown; must be non-zero |
| `ProtocolFlags` | bit `0x08` initiator must be set; target `0x04` and LAN `0x02` clear | `Initiator` only (established) |
| `MaxPostedCmdBuffers`, `MaxPersistentIDs`, `MaxLanBuckets`, `MaxInitiators` | stored, not used for SAS initiator work | unknown |

The 330 line `Ports=1` is `NumberOfPorts`, a count of IOC "ports", not phys; the phys are listed in SAS IO Unit page 0.
The driver reads no part-specific value from IOCFacts or PortFacts, so a model tells a 1064 from a 1068 by the device
id, the phy count in the config pages, `ProductID` and the firmware version. Inferred, from the driver code. Whether a
real 1068 also reports one port is not known here: a hypervisor's emulated 1068 printed `Ports=1` in a public bug report
(message-id `20160718030456.16639.99474.malone@soybean.canonical.com`), which is not hardware evidence.

### IOCInit (`Function = 2`) and PortEnable (`Function = 6`)

IOCInit carries `WhoInit = host driver (0x04)`, the driver's `MaxDevices` and `MaxBuses`, the reply frame size
(`0x50`), `HostMfaHighAddr`, `SenseBufferHighAddr`, and for MPI 1.5 and later the MPI and header versions and the
host page buffer element. The reply is read with a 10-second limit and its contents are ignored. PortEnable is a
three-dword request; the reply is a plain default reply and the driver ignores its status. Established.

## Firmware

- The driver never loads a firmware file. The only firmware transfers are `mpt_do_upload` (read the IOC's image into
  host memory) and `mpt_downloadboot` (write it back after a diagnostic reset), and both run only when IOCFacts sets
  `MPI_IOCFACTS_FLAGS_FW_DOWNLOAD_BOOT` (`0x01`). That flag marks a chip that has no firmware store of its own and
  boots from host-held code. For a chip that boots from its own flash, the flag is clear, `ioc->upload_fw` is 0,
  `FWImageSize` is never used, and after a diagnostic reset the driver only waits up to 60 seconds for the doorbell to
  read READY (`mpt_diag_reset`, `mptbase.c`, line 3958). Established. The chip is not shown to boot from its own
  flash, only that the driver does not supply code.
- The 330 console shows the capability line and then a working host, with no firmware message. That is weak
  evidence: a successful upload or download is silent at the default log level, and the 3.02.18 driver is not held, so
  inferred only. Whether the chip has a flash part of its own, or the node board loads it, is
  **unknown**. Either way the model should set the flag clear and present READY after reset.
- The firmware version word and ProductID above are the only identity values to reproduce. The 330 value
  (`0x00040200`) is observed and is not the version of any firmware image held here.

## Request and reply queues

All frames are in host memory; the model reads and writes them by DMA. Established
(`mpt_put_msg_frame`, `mpt_interrupt`, `mpt_reply`, `mpt_turbo_reply`; `mptbase.c`).

- Reply frames: the driver writes the bus address of each free frame (`reply_depth` of them, each `0x50` bytes) to
  `ReplyFifo` before IOCInit's operational phase begins.
- Request: write to `RequestFifo` the frame's bus address (low 32 bits; the upper 32 are `HostMfaHighAddr`) ORed with
  a 2-bit block count in bits 1:0. The frame starts with the message header; the `MsgContext` dword holds the callback
  index in bits 23:16 and the request index in bits 15:0 of the frame's context field.
- Completion, two forms. A context reply (bit 31 clear in the value read from `ReplyFifo`) carries the request index
  in bits 15:0, the callback index in bits 23:16 and a type in bits 30:29 (`0` SCSI initiator success reply). An address
  reply (bit 31 set) carries the reply frame address shifted right by one; the driver reads the reply frame, then
  writes the frame's bus address (the value read, shifted left by one, so without the address-reply bit) back to
  `ReplyFifo` to return the frame. Only successful, error-free SCSI I/O may use a context
  reply; everything with status, sense or a config page uses an address reply.
- The reply path interrupts through INTx whenever `ReplyFifo` is non-empty and `IntMask` bit 3 is clear.

## Config pages `mptbase` and `mptsas` read

The driver reads each page with a header request (`Action = 0`, page type, number, version 0) and then a
read-current request with a one-element SGE (`mpt_config`, `mptbase.c`, line 6353; `Action = 1`). For an extended page the header reply gives `ExtPageLength` in dwords and the driver
refuses to continue when it is 0. A model may refuse any page it does not implement with an `IOCStatus` of
`CONFIG_INVALID_PAGE` (`0x0022`) or `CONFIG_INVALID_TYPE` for the pages marked optional.

| Page | Caller | What the driver takes | Optional |
|---|---|---|---|
| IO Unit page 2 (type `0x00`, number 2) | `GetIoUnitPage2` | `BiosVersion` only | yes; failure is ignored |
| Manufacturing page 0 (type `0x09`) | `mpt_get_manufacturing_pg_0` | board name, assembly, tracer number; strings, display only | yes |
| IOC page 1 (type `0x01`, number 1) | `mpt_read_ioc_pg_1` | `Flags` and `CoalescingTimeout`; when coalescing is on and the timeout exceeds the driver's limit it writes the page back and writes NVRAM | yes; writes then not needed |
| IOC pages 2 and 3, RAID physical disk pages | `mpt_findImVolumes` | only when `ir_firmware` is set | not reached when `ProductID & 0x0f00 <= 0x0300` |
| SAS IO Unit page 0 (page type `0x0f` extended, extended type `0x10`, number 0, version 4) | `mptsas_sas_io_unit_pg0` | `NumPhys`, the nvdata versions, and per phy: `Port`, `NegotiatedLinkRate`, `ControllerDevHandle`, `ControllerPhyDeviceInfo`, `AttachedDeviceHandle` | **no**: absent page makes SAS discovery fail |
| SAS IO Unit page 1 | `mptsas_sas_io_unit_pg1` | the device-missing delay and I/O-unit settings, written back | return status; failure is tolerated |
| SAS PHY page 0 (per phy, address form "phy number") | `mptsas_sas_phy_pg0` | `OwnerDevHandle`, `AttachedDevHandle`, `ProgrammedLinkRate`, `HwLinkRate` | no |
| SAS Device page 0 (address form "handle", then "get next handle") | `mptsas_sas_device_pg0`, `mptsas_probe_devices` | `DevHandle`, `ParentDevHandle`, `EnclosureHandle`, `Slot`, `PhyNum`, `TargetID`, `Bus`, `SASAddress`, `DeviceInfo`, `Flags`, `PhysicalPort` | no |
| SAS Enclosure page 0 | `mptsas_sas_enclosure_pg0` | enclosure logical id, slots | only if a device reports an enclosure handle |
| SAS Expander pages 0 and 1 | `mptsas_probe_expanders` | iterate "get next handle" until the IOC says there is none | the first request may fail with invalid page when no expander is attached |
| SAS PHY page 1, SAS Device page 1 and 2 | sysfs readers and error handling | counters | not at probe |

What discovery needs per device, from `mptsas_probe_devices` (`mptsas.c`): in SAS Device page 0, `DeviceInfo`
must have one of SSP target (`0x400`), STP target (`0x200`) or SATA device (`0x80`) set, and `Flags` must have
both `DEVICE_PRESENT` (`0x0001`) and `DEVICE_MAPPED` (`0x0002`); otherwise the device is skipped. `TargetID` and `Bus`
become the SCSI id and channel. A SATA disk behind a 1064 is reported through the SATA device and STP bits of
`DeviceInfo` and the SATA bits of `Flags` (48-bit LBA, NCQ). Which bits the real 330 disk set is unknown.

The numbers of handles, target ids and SAS addresses are the firmware's choice; none is known for the 330.

## SCSI and task management

`mptscsih` posts `SCSI IO` requests (`Function = 0`, a 16-byte CDB, a 32-bit or 64-bit scatter list, a sense buffer
bus address) and sees completions as above. Task management (`Function = 0x01`, abort, target reset, bus reset) is posted one of two ways. With the
high-priority queue capability and `MsgVersion >= 0x0105` the driver writes the frame address (no block count) to
`RequestHiPriFifo` (`mpt_put_msg_frame_hi_pri`). Otherwise it sends the request over the doorbell handshake
(`mpt_send_handshake_request`, `mptbase.c`, line 1180): the same request-word sequence as above, then it waits up to 10
seconds for `IntStatus` bit 0 and clears it, reading no reply words; the reply follows later through `ReplyFifo`. A model
that implements only the reply-reading handshake fails here, and the driver refuses to start task management while
Doorbell bit 27 is set unless the queue is present (`mptscsih_IssueTaskMgmt`, `mptscsih.c`). Task-management and
`EventNotification` replies arrive as address replies to the driver's callbacks. `mptsas` handles SAS discovery and
device-status-change events from the event queue; a model that never raises one never triggers hot plug. The IOC
reply to `EventAck` is needed only if it asks for one. Established.

## What the stock PROM's EFI driver requires

The Altix PROM carries its own Fusion MPT SAS driver (`drv_lsisas.efi`, version `v2.00.09.00`); it is read in
[the EFI LSI driver page](../../software/firmware/snprom/efi-lsisas.md) and differs from Linux's in what it checks. Established throughout (the PROM's code, not the chip).

In short, for the question "what must the PROM see after INQUIRY VPD 0x83 before it creates the child disk handle": the
gate is not the PCI test and not the VPD contents but the two page fields below (*TotalNVStore* non-zero and BIOS Page 1
*NumberOfDevices* at least 1), then a good TEST UNIT READY and a READ CAPACITY(10) with a non-zero last block. The
conditions in order are in [section 2 of the driver page](../../software/firmware/snprom/efi-lsisas.md#2-what-stops-the-child-handle).

| Item | What the PROM needs | Rating |
|---|---|---|
| Binding | vendor `1000`, device `0050` (also `54 56 58 5a 5c 5e 62`), any revision, no class-code test | established |
| PCI configuration test (`drvdiag`, standard type) | diagnostic only, result dropped. Reads fixed offsets: dword `0x6c` bit 17 set (the status dword, at +4 of a PCI-X capability inferred at `0x68`; bit 17 is the 133 MHz capable bit), dword `0x54` zero, subsystem vendor `0x1000`, latency timer at least `0x40`, class `0x010000`, header type 0, interrupt pin 1, min grant `0x40`, max latency `0x0a`. Never walks the capability list | established; offsets `0x68` and `0x50` for the capabilities are inferred |
| IOC Page 0 *TotalNVStore* (offset 4) | non-zero, or the PROM never reads BIOS Page 1 | established |
| BIOS Page 1 *NumberOfDevices* (offset `0x14`, config type 2 number 1) | a total cap: the PROM refuses a child once the count it has published through the controller (raised after each successful publish) reaches this, so it must be at least the number of disks wanted; the default leaves 0, so with 0 it publishes none | established |
| BIOS Page 1 *IOCSettings* (offset 8), and the pages read with it | bit 4 (BIOS support) set, or the PROM enumerates nothing; IO Unit pages 1 and 2 and SAS IO Unit page 2 answered as well, or one failure logs message 9 and restores the defaults, and *NumberOfDevices* goes back to 0. After a good read the PROM also writes IO Unit Page 2 back with Action 4 and ignores the status | established |
| IOC Page 2 (type 1, number 2, `0x44` bytes) | may go unanswered; if answered, a non-zero active-volume count with an entry matching a target id sends that target down the RAID volume path instead of SAS Device page 0 | established |
| IOCFacts and PortFacts | `MsgVersion` high byte 1, `ProductID` `0x2xxx` with bits 11:8 in `{1,2,4,5,7}`, `FWVersion` major at most 2, `PortType` `0x30`, initiator bit, `MaxBuses` non-zero | established |
| After INQUIRY and VPD 0x83 | up to three TEST UNIT READY, then READ CAPACITY(10) with a non-zero last block and block length; VPD 0x83 contents are not checked | established |

What a real SAS1064 reports for the two config-page fields, and where its PCI-X capability sits, is **unknown** (below).

## What differs from a 1068 (the part the Altix 350 side does not have)

| Item | LSISAS1064 | LSISAS1068 | Rating |
|---|---|---|---|
| PCI device id | `0x0050` | `0x0054` | established (`lsi/mpi_cnfg.h`) |
| Phys | 4 | 8 | established (`p.vi@DB15-000333-02`); the 330 wiring unknown |
| Driver path | `errata_flag_1064` set; bus type SAS | the same | established (`mpt_attach`) |
| Product string | `LSISAS1064` plus A1 to A4 by revision | `LSISAS1068` plus A0, B0, B1 | established |
| IOCFacts, PortFacts | nothing Linux reads depends on the part; the PROM's own driver checks `ProductID` (see the PROM table above) | same | inferred |
| Firmware family | `MPI_FW_HEADER_PID_FAMILY_1064_SAS` (`0x0001`) | `..._1068_SAS` (`0x0002`) | established; used for firmware image files, not read at probe |
| SAS IO Unit page 0 | `NumPhys` 4: 16-byte header and counts, then four 16-byte phy records, `0x50` bytes, `ExtPageLength` `0x14` dwords | `NumPhys` 8: `0x90` bytes, `ExtPageLength` `0x24` | inferred from the page layout in `lsi/mpi_cnfg.h@c339f4010dea` (line 2517 on); the driver takes `NumPhys` from the page and reads one PHY page 0 per phy, so it needs no part-specific number. Whether the 330 reports 4 or fewer is unknown |
| PCI Express resume | not applicable (PCI-X part) | not applicable | the only other device-id branch is the resume path for the PCI Express 1064E and 1068E, which forces a diagnostic reset (`mptbase.c`, line 2226); neither PCI-X part takes it |

The Altix 350 does not use a Fusion-MPT part: its IO9 has a QLogic ISP12160 ([isp12160](../isp12160/README.md)) and its
IO10 a Vitesse VSC 7174 ([vsc7174](../vsc7174/README.md)). Nothing in those registers applies here.

## Register map

The memory-BAR system interface registers are in "System interface registers" above (established, from
`SYSIF_REGS` in `mptbase.h`); the PCI configuration and the message and configuration page formats are in the LSI
headers cited under "Config pages `mptbase` and `mptsas` read". No LSI manual is held, so nothing here is an
established register definition.

## Reset values

Unknown: the power-on value of every register except the Doorbell state, which the driver expects to read READY
(`0x10000000`) once the IOC is ready after a reset (see Bring-up, step 2; established). The `Diagnostic`
reset-adapter bit clears itself, and the interrupt mask reset value is not read by the driver, which writes
`0xffffffff` first. Would be settled by the LSISAS1064 technical manual `DB14-000274-xx` (not held) or a read of the
registers on a real part before the driver touches them.

## Interrupts

One PCI INTx line, raised while `ReplyFifo` is non-empty and `IntMask` bit 3 is clear, with the doorbell interrupt
(bit 0) masked by the driver (established; see "System interface registers" and "Request and reply queues").
The Altix 330 console shows no GSI for the controller's pin (established, "What the real 330 showed"). The kernel then took IRQ 62 for it; how that number was derived (the 330's ACPI routing for bus 01, device 1, pin A, or a fallback in the kernel's PCI code) is not stated by the log and no ACPI table dump of the 330 is held (unknown; the PROM's ACPI tables, or a boot log with ACPI debugging, would settle it).

## DMA and descriptor formats

Request frames, reply frames, the 2-bit block count on `RequestFifo` and the context and address reply forms are in
"Request and reply queues" (established). The scatter-gather element formats and the SCSI I/O request layout
are in "SCSI and task management".

## Byte order

Register accesses are little-endian 32-bit words, and the message frames are little-endian dwords in host memory
(established; the Doorbell handshake words are assembled little-endian, as described in the handshake section). The Altix 330 is little-endian IA-64,
so no swap arises there (inferred).

## Error behaviour

The Doorbell IOC state `0x40000000` is the fault state, with a fault code in bits 15:0; the driver resets the adapter
when it reads it (established, Bring-up step 2). No driver path decodes the code: `MakeIocReady`, the fault
poll (`mpt_fault_reset_work`) and `mpt_halt_firmware` only print the low 16 bits as four hex digits, then reset (or, for
`mpt_halt_firmware`, panic). LSI's `mpi.h` defines eight codes in a product-independent range (`0x8000` to `0xffff`):
`0x8111` request-message PCI parity error, `0x8112` request-message PCI bus fault, `0x8113` and `0x8114` the same for the
reply message, `0x8115` and `0x8116` for data send, `0x8117` and `0x8118` for data receive. Established (the
header's names; no manual says when the chip raises them). Codes outside that list are product-specific and unknown (would be settled by the LSISAS1064 technical manual `DB14-000274-xx`). A model
that never faults needs none; one that injects a fault can use these. SCSI and task-management failures are not faults: they
arrive as address replies with an IOC status and sense data (see "SCSI and task management"). With the module parameter `mpt_fwfault_debug` set, a
command timeout or reset makes the driver write `0xc0ffee00` to Doorbell (when the state is not fault) and panic; what the chip
does with that write is unknown (would be settled by the same manual, or a doorbell read after that write on a real part).

## Timing and ordering

The ordering is the bring-up list above: handshake requests only while the doorbell is idle, replies returned to
`ReplyFifo` before the IOC is initialised, `PortEnable` before the operational state. The waits the driver allows (up
to 300 seconds for `PortEnable`, about 60 seconds of `msleep(1)` polls for the operational state, see bring-up step 7) are driver bounds, not hardware
timings (established).

## Revision differences

"What differs from a 1068" above gives the 1064 against the 1068 and the product-string revisions A1 to A4. Which
revision the Altix 330 carries is unknown (see Not known).

## Errata and driver workarounds

Linux sets `errata_flag_1064` for this part, the 1068 and the 939X and 949X Fibre Channel parts. Its source comment says that a PCI-X
read within one or two cycles after the chip receives a split completion for a read can make an internal address
pointer increment by 32 bytes; the driver disables and re-enables I/O-space access around the firmware download
(`mptbase.c` at `c339f4010dea`, lines 1879, 1933, 1966, 3742 and 3809, and `mptbase.h` line 709; established, the
description is Linux's and no LSI document is held). A model that never fires the condition needs no workaround.

## Software expectations

This page is the software expectation record for the part: the register use, the bring-up order, the queues, the
configuration pages and the SCSI path are all read from the Linux Fusion-MPT drivers, and the stock PROM's EFI driver
requirements are in "What the stock PROM's EFI driver requires".

## Board wiring

The part is the "LSI SAS/SATA Controller" of the Altix 330 on a PCI-X segment (`p.76@007-4790-001`); the device and
bus numbers it prints are in "What the real 330 showed" and "PCI identity and resources". Which of the four phys the
board wires out (two internal disk bays and one external connector, `p.70@007-4790-001`) and the interrupt pin routing are
unknown (see Not known).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up the model must survive, in order](#bring-up-the-model-must-survive-in-order) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA and descriptor formats](#dma-and-descriptor-formats) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: a SAS controller carries no pixel data |
| algorithms | Not applicable: the SAS link layer puts a CRC on every frame, which the chip computes and checks on the wire; no driver computes it, and software sees only the result as an IOC status or a SCSI status in a reply ([Error behaviour](#error-behaviour)). Inferred from the driver's interface; the SAS standard is not held |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Not known

| What | What would settle it |
|---|---|
| PCI revision id, class code, subsystem ids | `lspci -nnvv` of a 330, or an Altix 330 board manual; the chips' PCI-X/PCI data sheet from LSI |
| Memory BAR sizes and whether a second memory BAR exists | the same `lspci -vv` |
| Whether the chip holds firmware in its own flash on the 330 | an LSI data sheet or the controller's firmware settings in a 330 PROM log |
| IOCFacts values apart from the three observed ones (`MsgVersion`, `GlobalCredits`, `ReplyQueueDepth`, `RequestFrameSize`, `BlockSize`) | `/proc/mpt/ioc0/info` from a 330 |
| SAS IO Unit page 0 and SAS Device page 0 contents (phy rates, handles, target ids) | `/proc/mpt/ioc0/summary` and `lsscsi -t` from a 330; the driver's debug level `mpt_debug_level` set to dump the pages |
| The PCI-X and power-management capability offsets, IOC Page 0 *TotalNVStore* and BIOS Page 1 *NumberOfDevices* of a real part | a published configuration-space dump or page capture of any SAS1064; the LSI manual `DB14-000274-xx` |
| How many of the four phys the node board wires out (two internal disk bays plus the external SAS connector, `p.70@007-4790-001`) | the node board schematic (not public); `/sys/class/sas_phy` of a 330 |
| Whether the 330 runs IT or IR firmware | `ProductID` in `/proc/mpt/ioc0/info` |

The LSISAS1064 technical manual `DB14-000274-xx` is the document that would settle the PCI configuration, BAR and
register questions above; it is not held and was not found. The one LSI document read, the card guide `DB15-000333-02`,
says nothing about register contents. Not yet independently reviewed.

## Cold read

Last read at 2968f71f4f19 on 2026-12-24: 2 gaps fixed, 8 hardware-only, 14 model approximations listed below.

- NumberOfPorts 8; the page has 1, established by the 330 console.
- SAS IO Unit page 0 NumPhys 8; the page has four phys, established.
- FWVersion 0x01329200; the page has 0x00040200, established.
- GlobalCredits 128; the page has at least 203, established from MaxQ=203.
- The disk is an SSP target; the page has a SATA disk over STP, established.
- ProductID 0x2102; unknown on the page.
- PCI revision 0x04; unknown on the page.
- Subsystem device id 0xffff; unknown on the page.
- BAR sizes: memory BAR 1 0x4000, I/O BAR 0 256 bytes, memory BAR 2 0x10000; unknown on the page.
- MsgVersion 0x0105, MaxChainDepth 0x22, BlockSize 13 dwords, ReplyQueueDepth 128, RequestFrameSize 128, high-priority queue bit clear; unknown on the page.
- PCI-X status dword at 0x6c bit 17 clear, so the PROM diagnostic reports not configured at 133 MHz; the page says the PROM expects the bit set and the real value is unknown.
- Interrupt mask masked after reset; the page says the reset value is unknown.
- IOC Page 0 TotalNVStore 0x1000 and BIOS Page 1 NumberOfDevices 8; unknown on the page. The PROM's code needs only a non-zero TotalNVStore and a NumberOfDevices no smaller than the disk count.
- IntStatus write during a reply clears nothing in the model; the page infers that it clears bit 0.
