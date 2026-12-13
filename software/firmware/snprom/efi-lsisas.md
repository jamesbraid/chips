# The EFI LSI Fusion MPT SAS driver: the PCI test and what publishes a disk

What the SAS driver in the SN2 PROM's EFI reads in PCI configuration space, which conditions stop it from publishing a disk
after it has read the disk's INQUIRY data, and what it must see before it does. Image: `shub1snprom.bin` from snprom 10.54
build 70399 (SAL 5.04; sha256 `51ccf9ad830b85ee6c88d6d73d2512322a86454e63db51c57454679283a34617`). The driver is
`drv_lsisas.efi`, one of the three PE32+ members of the FIT type `0x22` component (FIT entry 12, address `0xffd683d0`;
[efi.md](efi.md#1-the-container)): 367,616 bytes, sha256 `040008abd9dc9a277a4fd1cc24f468a6e492a0747430c034153c2efa7bbac418`, IA-64
PE32+ with image base `0x400000`, banner "LSI Logic Corp. EFI MPT BIOS, Copyright 2001-2006", version `v2.00.09.00`, driver name
"LSI Logic Fusion MPT SAS Driver". Read with the retools Ghidra export (IA-64 PE32+ import, 499 functions, all decompiled) and
cross-checked against `ia64-linux-gnu-objdump -b binary -m ia64 -D` for every constant quoted below. Addresses are virtual
addresses at the image base; Ghidra names none of the driver's functions, so the names here are this page's.

**Ratings** are the six defined on [the Altix 330 onboard devices page](../../../platforms/sn2/altix-330-onboard-devices.md#ratings).
A statement about what the PROM's code does is a *software expectation*: the function was read in full, the behaviour of the real
chip behind it stays inferred. No hardware was read and no emulator was run for this page; the one observation about a controller model in section 2 comes from a run made elsewhere and is marked as such. Unreferenced here means: no direct call
and no function descriptor in the image points at it (searched in `.text`, `.rdata`, `.sdata` and `.data`).

## Answers

| Question | Answer | Rating |
|---|---|---|
| What does the PCI configuration test read? | Fixed offsets, not the capability list: the dword at `0x6c`, bit 17, must be 1 ("not configured at 133 MHz"). Offset `0x6c` is the status dword of a PCI-X capability at `0x68`; capability id `0x07` is never looked up. | software expectation (offsets); inferred (that the real part keeps PCI-X at `0x68`) |
| Does the test stop anything? | No. It runs only from the driver's diagnostics entry, for the standard diagnostic, and its result is dropped, so the driver returns success whatever the test finds; the shell's `drvdiag` prints PASSED or FAILED from the returned status (shell code not traced). | software expectation |
| What stops the child handle? | `0x405fa0`: a child is refused once the count of children already published through the controller object reaches *NumberOfDevices*, a 16-bit field at offset `0x14` of the controller's BIOS Page 1. It is a total cap, not a minimum. The PROM fills that page with a default that leaves the field 0, and reads the real page only if IOC Page 0 reports a non-zero *TotalNVStore*. | software expectation (the PROM's code); that a given model returns zero for both fields is an observation of the model; that setting them cures the symptom is **unknown** until run |
| Are the supported-device check, device class, VPD 0x83 or SAS Device page 0 bits involved? | No for class and VPD. The supported-device check passes for id `1000:0050`. DeviceInfo bit 7 only chooses whether VPD 0x83 is asked for. | software expectation |
| What must it see after VPD 0x83? | The two limits above, an INQUIRY byte 0 of peripheral qualifier 0 and type other than `0x1f`, then up to three TEST UNIT READY (good, or no-media) and one READ CAPACITY(10) that transfers 8 bytes with a non-zero last block and block length. | software expectation |

## 1. The PCI configuration test

**Where it runs.** `RunDiagnostics` is `0x40e100` (slot at `0x446290`; it prints the "Diagnostic Type", "Controller" and "Child
Handle" not-supported messages). Standard diagnostic type 0 calls the test `0x406860` and **does not look at its return value**
(`br.call b0=0x406860` at `0x40e32c`; no later instruction in the function reads `r8`). Extended type 1 runs `0x40e060` instead, two configuration-page
tests (IOC pages, IO Unit pages). The test has one call site and no descriptor, so no other path reaches it. The messages it
emits are logged through `0x417740` into a buffer that `drvdiag` prints; the call itself returns success. Software expectation.

**What it reads.** Every access is `PciIo->Pci.Read` with byte width and a byte count, in this order. A failing check logs its
message, then `Expected Value` (message `0x24`) or `Expected Value is greater than OR equal to` (`0x26`), then `Actual Value`
(`0x25`), and stops. Message ids are the PROM's table at `0x45a3d0` (id, level, string pointer; 62 entries).

| # | Offset, bytes | Passes when | On failure | Rating |
|---|---|---|---|---|
| 1 | `0x54`, 4 | bits 15:0 are 0 | msg `0x23` "Invalid Power Management Status/Control value" | software expectation |
| 1 | same dword | bits 23:16 are 0 | msg `0x27` "Invalid PMCSR BSE" | software expectation |
| 1 | same dword | bits 31:24 are 0 | msg `0x28` "Invalid PM Data" | software expectation |
| 2 | `0x6c`, 4 | **bit 17 is 1** (`extr.u r32=r27,17,1; cmp4.eq 1`, bundle at `0x406a80`) | msg `0x2d` "The device is not configured at 133 MHz", expected `1` | software expectation |
| 3 | `0x2c`, 4 | low 16 bits are `0x1000` (subsystem vendor) | msg `0x32` | software expectation |
| 4 | `0x0c`, 2 | byte `0x0d` (latency timer) is at least `0x40` | msg `0x33`, expected `>= 0x40` | software expectation |
| 5 | `0x08`, 4 | bits 31:8 are `0x010000` (class code) | msg `0x35` | software expectation |
| 6 | `0x0e`, 1 | header type is 0 | msg `0x36` | software expectation |
| 7 | `0x3c`, 4 | interrupt pin 1, min grant `0x40`, max latency `0x0a` | msgs `0x37`, `0x38`, `0x39` | software expectation |
| 8 | `0x00`, 4 | bits 31:16 are `0x50` or `0x54` | msg `0x3a` | software expectation |

It also reads `0x04` twice (command, unused) and `0x08` once more at the end, then returns 1. The message of check 2 is the one the console shows
for a controller that has no PCI-X status at `0x6c`; checks 3 to 8 are **not reached** when check 2 fails, so a model that fixes
`0x6c` will next be told about whichever of checks 3 to 8 it also gets wrong (a latency timer left at 0 fails check 4).

Notes. (a) The test never walks the capability list and never reads PCI status bit 5 (66 MHz); the image holds strings for
"PCI-X 64-Bit", "PCI-X Device Number", "PCI-X Function Number", "Test 66 MHz Capable", "Test Designed Maximum Cumulative Read Size",
"Test Designed Maximum Memory Read Byte Count", "Test PCI Subsystem ID 0", "Test PCI Config Command 0" and "Test PCI Rev ID 0" (messages `0x2a` to `0x2c`, `0x2e` to `0x31`, `0x34` and `0x3b`) that no code in this build
logs. (b) Offsets `0x54` and `0x6c` are fixed. `0x54` fits a power-management capability at `0x50` (PMCSR at +4) and `0x6c` a PCI-X
capability at `0x68` (status at +4); both are inferred from the offsets alone, since the test never reads the capability ids or
pointers. A capability placed anywhere else, at `0x40` for instance, leaves the dword at `0x6c` zero. (c) Linux treats `0x6a` on
the PCI-X parts it fixes up (section 5) as the low byte of the PCI-X command register, which puts that capability at `0x68` on those
siblings: an independent hint for the same offset, not evidence for the SAS1064 (inferred).

## 2. What stops the child handle

**The path.** `Supported` is `0x40c080`, `Start` `0x40c700`, `Stop` `0x40cb80` (behaviour, not names). The controller object is
built by `0x407ce0`; its method table is the descriptors at `0x446100` to `0x446160`: bring-up `0x407740`, protocol install
`0x405de0`, **enumerate children `0x405580`**, **child limit `0x405fa0`**. `Start` runs bring-up, installs the controller's
protocols, then enumerates with the remaining device path (`0x403dc0`). A shell `connect -r` passes a null path and reaches the same
code.

| Condition, in order | Where | Result when it fails | Rating |
|---|---|---|---|
| Vendor `0x1000` and a device id in `{0x50, 0x54, 0x56, 0x58, 0x5a, 0x5c, 0x5e, 0x62}` (SAS1064, 1068, 1064E, 1068E, 1066E, 1064A, 1066, 1078), any revision; no class-code test | `Supported`: `0x402f60`, `0x408200`, table at `0x45a010` | driver does not bind (it does bind in the case at hand) | software expectation |
| Bring-up finished: IOCFacts `MsgVersion` high byte 1, `ProductID & 0xf000 == 0x2000` and `ProductID & 0xf00` in `{0x100, 0x200, 0x400, 0x500, 0x700}`, `FWVersion` major at most 2; PortFacts `PortType == 0x30` and initiator protocol bit; `MaxBuses` non-zero (it divides by it) | `0x407740`, `0x405100`, `0x404ca0` | controller flag 0 set and the binding's skip-install and skip-enumerate flags set; nothing is installed or enumerated | software expectation |
| BIOS Page 1 *IOCSettings* (offset 8) bit 4 (BIOS support) is set; the PROM's default `0x30` has it | `0x4049c0` with bit 2, called by `0x407740` after the page is read or defaulted | controller flag 1 set, so the next row enumerates nothing | software expectation |
| Controller flags `& 3 == 0`; target count (`MaxDevices / MaxBuses`) non-zero | `0x405580` | nothing enumerated | software expectation |
| Per target other than the initiator's own id (PortFacts `PortSCSIID`): `0x4047a0` reads IOC Page 2 (`0x416120` mask bit 37, type 1 number 2, `0x44` bytes) and walks its volume list: the count is the byte at offset 8 and the entries are 8 bytes each from offset 12, the first byte of an entry being compared with the target id. A failed IOC Page 2 read, a zero count or no match returns 0. On a match it reads the per-volume page (bit 54, type 8 number 1, `0x50` bytes, addressed by the volume id), fills the device record from it and returns 1; a failed volume read goes on to the next entry | `0x4047a0` | none: no volume means the next row | software expectation (what the code does); inferred (the page names, from the page types and sizes against Linux's `lsi/mpi_cnfg.h`) |
| Only when `0x4047a0` returned 0: SAS Device page 0 by bus and target (address form 1, bus and target id, `MPI_SAS_DEVICE_PGAD_FORM_BUS_TARGET_ID` in `lsi/mpi_cnfg.h`; `0x416120` bit 42, `0x24` bytes) completes. A target that matched a volume skips this read | `0x405580` (call at `0x40564c`, the read at `0x40566c`) | target skipped | software expectation |
| Two device objects built (a SCSI path and a SAS path node) and each passes `0x410cc0`: INQUIRY (allocation `0x3a`) succeeds, byte 0 bits 6:5 are not both set; the check issues one more INQUIRY, so four in all | `0x410cc0`, `0x410700`, `0x419020` | no child | software expectation |
| If bit 7 of the dword at offset `0x1c` of the device record is clear: INQUIRY VPD 0x83 (allocation `0xff`); the result is **ignored** by this path. That the record is SAS Device page 0, the dword its *DeviceInfo* and the bit the SATA-device flag is read off the offset and Linux's page layout, not from a header the PROM names | `0x410020`, called from `0x405580` (test at `0x40589c`) | none | software expectation (the offset and bit); inferred (the *DeviceInfo* and SATA reading) |
| INQUIRY byte 0: qualifier bits 7:5 are 0 and type is not `0x1f` | `0x4111e0` via `0x405220` | no child | software expectation |
| **Children published so far is below BIOS Page 1 NumberOfDevices.** The count is the byte at offset `0x7a` of the controller object; `0x409120` raises it by one after the publish routine `0x408e20` succeeds. A missing BIOS Page 1 buffer passes the check. I did not trace whether anything lowers the count | **`0x405fa0`**, called by `0x403900` | `EFI_UNSUPPORTED`, no child | software expectation |
| Child initialisation succeeds (section 3) | `0x409120`, `0x408da0` | child dropped | software expectation |

Only LUN 0 is tried when enumerating with a null path (`0x405580` leaves the LUN loop after the first LUN whose objects built).
Per LUN it builds two device objects: one whose path node is a SCSI node (`Scsi(Pun,Lun)`, type 3 subtype 2, `0x40ef20`) and one with
a vendor messaging node that holds the SAS address and LUN (type 3 subtype 10, GUID `d487ddb4-008b-11d9-afdc-001083ffca4d`,
`0x410420`). The second is used for the printed `Sas(Pun,Lun)` line and for VPD 0x83; the handle that is published is made from the
first, with the SAS node as the fallback (`0x405220`). `Pun` is the target number the enumerator loops over, which is also the number it asks the SAS Device page for.

**Where NumberOfDevices comes from.** The controller object keeps a 0x20-byte buffer for BIOS Page 1 (config page type 2, number 1)
at offset `0x890` of its DMA page (set at `0x407ce0`, read by `0x405fa0` at `+0x14`; Linux's `CONFIG_PAGE_BIOS_1` puts
`NumberOfDevices` at `0x14`, `lsi/mpi_cnfg.h`). Three things decide its value:

1. The constructor calls `0x407200` with its defaults bit, which calls `0x415580` to fill five cached pages with defaults (below). For BIOS Page 1 the defaults are IOCSettings
   `0x30`, DeviceSettings `0x0f` and four I/O timeouts of 10; **NumberOfDevices stays 0** (`0x415580`).
2. Bring-up reads the real page only if the controller flag `0x10` is set (`0x407200`: `flags & 0x10` and `param & 2`), and then in one call, `0x416120` with mask `0x31600000000` (bits 33, 34, 36, 40 and 41): IO Unit pages 1 and 2, IOC Page 0, BIOS Page 1 and SAS IO Unit page 2. The flag is
   set by `0x4049c0` when `0x416e40` is true, and `0x416e40` reads IOC Page 0 and returns true only if its dword at offset 4,
   *TotalNVStore*, is non-zero (`ld4 [r30+4]`, `cmp4.ltu 0,r28`, bundles at `0x416e80` and `0x416e90`). With a zero NV store the BIOS page is never requested.
3. If any of those five pages fails (`0x416120` tries them all and reports failure if one did), the PROM logs message `9` "Error reading
   Serial EEPROM" (level 4, printed at the default level 6) and restores the defaults for all five, so NumberOfDevices goes back to 0 even
   if the BIOS page itself was answered. If all succeed (which needs the non-zero *TotalNVStore* above, since the read sits behind it) the PROM also puts its own BIOS version `0x02000900` at offset 8 of its IO Unit Page 2 copy and writes that page (`0x416ae0`, mask bit 34, `0x20` bytes) with config Action 4; the code goes on without testing the status of that write (`0x4072ec`, then the branch to `0x407330`).

So a controller model that returns IOC Page 0 with *TotalNVStore* 0 (the common emulated Fusion-MPT SAS model does, and its page
table has no BIOS page either) leaves NumberOfDevices at 0; `0x405fa0` then returns true for the first child (0 >= 0) and every
child is refused after the INQUIRYs. That matches the symptom "INQUIRY four times, VPD 0x83, then silence" (no TEST UNIT READY). A boot against such a model
prints no "Error reading Serial EEPROM", which fits step 2 (the read was never attempted). The model behaviour is an observation of
an emulator, not a hardware fact; the PROM side is software expectation; no run with the two fields set has been made, so that setting
them cures the symptom was unknown when this page was written. A later run of the stock PROM on an emulated Altix 330 whose controller model answered both pages (a note from another project, model behaviour and not hardware evidence) reported that the disk published after one failed and one good TEST UNIT READY and one READ CAPACITY(10), which agrees with this reading. What a real SAS1064 reports in these two fields is
**unknown**: only that the first is non-zero and the second at least the number of disks published through the controller (inferred).

**Not conditions.** The PCI test (section 1) never feeds these checks. Neither does the VPD 0x83 page: `0x410020` parses designators
only to extract a 16-bit relative target port number (the first designator whose type nibble is 4, default 1), which `0x405580`
compares with a device path's SAS node only when a remote path was given. Designator types and lengths of the other designators do not
matter. SAS Device page 0 `Flags` (present, mapped) and the SSP, STP and SMP target bits are not tested in this path.

## 3. What it must see after VPD 0x83 before it publishes

In order, for the device the enumerator built, in `0x409120`:

1. Class filter and limit (section 2).
2. Child object built (`0x410da0`); initialisation `0x410a80`. For INQUIRY types 0 (direct access), 4, 5, 7 and `0xe`: up to **three TEST UNIT
   READY** (6-byte CDB, no data, `0x410780` via `0x419120`), stopping at the first success or at a no-media result; any other error
   three times ends in "Cannot initialize Device" (message `0xe`) and no child. Other peripheral types below 9 (except 3) get the TEST UNIT READY loop and no capacity read, and carry a flag that keeps their
   device path from being installed, so they are not published.
3. **READ CAPACITY(10)** (opcode `0x25`, 10-byte CDB, 8 bytes in, `0x4107e0` via `0x4191c0`), `0x419b60`. A fixed disk needs it to succeed. The submit
   routine `0x41a2a0` compares two 32-bit fields of its request record (the requested length and a count that the reply fills in;
   the second is inferred to be the transfer count) and reports an error on a mismatch. The big-endian last block must be non-zero and the block length non-zero, else "Cannot determine device
   capacity" (message `7`) and no child. A removable medium (INQUIRY byte 1 bit 7) gets one more TEST UNIT READY first and a fallback
   of 512 (2048 for type 5) bytes when READ CAPACITY fails.
4. Then the PROM installs the device path on a new handle (`0x408e20`) and Block I/O on it (`0x40fa00`), and opens PCI I/O on the
   parent for the child. A file system then needs the PROM's partition and FAT drivers; they are not in this driver.

Nothing else is issued: no MODE SENSE, REPORT LUNS, READ CAPACITY(16), further VPD pages or config page. No IOCFacts or PortFacts
field is read after VPD 0x83. A check condition is retried through `0x41e120`, which handles unit attention (message `8` "Spinning up the device!"); sense-key mapping is not decoded
here. Software expectation.

## The request path: doorbell or request queue, and which MPI functions the driver sends

Read in the same driver image (software expectation: the code of the driver, not the behaviour of a real part). The driver reaches the controller's registers
through the PCI I/O protocol (32-bit memory accesses at the register offsets of an MPI controller).

- **CONFIG requests go through the request queue, not the doorbell.** The single send routine (`0x40b200`) first reads the doorbell register (offset `0x00`).
  If the IOC state in bits 31:28 is operational (`0x2`) and the request's function code (byte 3 of the frame) is neither `0x02` (IOC init) nor `0x03` (IOC facts),
  it writes the frame's address to the request post FIFO (offset `0x40`) and then polls the reply post FIFO (offset `0x44`, waiting for a value other than
  `0xffffffff`; a context reply is acknowledged by writing the value back to `0x44`). A CONFIG request (function `0x04`, built at `0x415880` and its sibling
  at `0x41b9a0`) therefore always travels in the request queue once the IOC is operational.
- **The doorbell handshake carries IOC init and IOC facts**, and anything sent while the IOC is not operational (the routine `0x4097e0` first tries to bring it
  to ready). The handshake (`0x409460`): write 0 to the host interrupt status (offset `0x30`), write the doorbell with the handshake function `0x42` and the
  dword count in bits 23:16, wait for the interrupt bit, check the handshake-in-use bit (bit 27 of the doorbell), then write the request one dword at a time to the
  doorbell, waiting for each acknowledge; the reply is read back dword by dword from the doorbell (`0x409620`). So **both paths are used, split by function**.
- **MPI functions the driver sends**: `0x02` IOC init (`0x40a0e0`), `0x03` IOC facts (`0x40bb20`), `0x05` port facts (`0x40bc20`), `0x06` port enable (`0x40bd20`),
  `0x04` CONFIG, `0x00` SCSI I/O request (`0x40b5c0`, the path for INQUIRY, TEST UNIT READY and READ CAPACITY), `0x16` RAID SCSI I/O pass-through (the same routine,
  when the target is flagged as a physical RAID member, and a protocol call at `0x413420` that forwards a caller's frame of that function), and one request with function
  `0x09` (firmware download, the name inferred from the number; routine `0x40be20`, which maps a caller's buffer for DMA). The TEST UNIT READY and READ CAPACITY
  commands are the SCSI I/O requests, not CONFIG frames.
- **Does a function other than CONFIG fault the IOC?** The driver expects the IOC to accept every function above. It has no handling that expects a fault: when a
  request gets no reply or the IOC leaves operational state, `0x40a840` re-initialises the IOC (reset, IOC init, port facts, port enable) and the send returns
  failure. A model that rejects SCSI I/O requests, port facts or port enable therefore stops the disk from appearing; what a real part does with a malformed
  frame is **unknown**.
- **Three disks.** The driver walks every target other than the initiator's own id and publishes a child for each target that passes the checks above, so three
  attached disks are listed provided each answers its own INQUIRY, TEST UNIT READY and READ CAPACITY and BIOS Page 1's *NumberOfDevices* is at least 3
  (the cap counts all children of the controller). Predicted from the code; not observed in any run (**inferred**).

## 4. For a model of the controller

The smallest change the reading predicts to work (not run): IOC Page 0 *TotalNVStore* non-zero, and BIOS Page 1 (page type 2,
number 1, 0x20 bytes, headers answered for `Action` 0 and 1, `NumberOfDevices` at offset `0x14` at least 1, *IOCSettings* at offset 8 with
bit 4 set). The same read also asks for IO Unit pages 1 and 2 and SAS IO Unit page 2, which must be answered too, and the PROM then
writes IO Unit Page 2 back with `Action` 4 (status ignored). IOC Page 2 (type 1, number 2, `0x44` bytes) may go unanswered: a failed
read counts as no volume. If it is answered, a non-zero active-volume count at offset 8 with an entry whose first byte equals a target
id sends that target down the RAID volume path, which reads a per-volume page and not SAS Device page 0. The pages and the
fields are the PROM's expectation; the values are an approximation until a real part's pages are held. Also needed once the child is
tried: a good TEST UNIT READY, and READ CAPACITY(10) with a non-zero last block. For the PCI test, a PCI-X status dword at `0x6c` with
bit 17 set, plus (to pass the later checks) subsystem vendor `0x1000`, latency timer at least `0x40`, header type 0, class `0x010000`, interrupt
pin 1, min grant `0x40`, max latency `0x0a` and a zero dword at `0x54`. The test is optional: the disk does not depend on it.
What would settle the real values: a published configuration-space dump or MPI page capture of any SAS1064, or the LSI technical manual `DB14-000274-xx` (not held).

## 5. What mainline Linux does with PCI-X

Library copy of Linux `db2ddb87143519e20a95aa36c60b36107b736a58`, `drivers/message/fusion` (a search for `pci_set_mwi`, `PCI_CAP_ID_PCIX`
and `pcix` in that directory finds only `mptbase.c`, plus a comment in `mptbase.h`). `mpt_attach` does a read-modify-write of config byte `0x6a` for three parts
only: the FC929X (clears the maximum-outstanding-splits bits below revision XL_929, else sets `0x08`), the FC919X (clears them) and the
53C1030 below revision C0. For SAS1064 and SAS1068 it sets `errata_flag_1064` and clears I/O decode, which `mpt_downloadboot` reverses
only for a firmware download; SAS1064E, 1068E and 1078 get nothing. `mptsas.c` has no PCI-X code, and no part reads a capability id or
the PCI-X status. So Linux never exercises the 133 MHz bit and a model can leave it clear for Linux. Software expectation.

## Not checked

The sense and unit-attention handling in `0x41a2a0` and `0x41e120`; the mapping `0x40eaa0` from completion codes to EFI status (the
no-media value is `0x800000000000000c`, which codes map to it is not decoded); the driver's configuration protocol and its use of BIOS
Page 1 beyond `0x405fa0` and `0x405340` (which refuses LUNs above 0 by DeviceSettings bits 1 and 2); the RAID and physical-disk page handling in bring-up (`0x4153c0`, `0x411f00`, `0x413380`, `0x4136c0`); the other two PE32+
drivers. Whether the real part's SAS Device page 0 and VPD 0x83 contents match what the driver accepts is not testable without
those pages.

## Sources

The shipped image above (FIT type `0x22`, member `drv_lsisas.efi`); Linux `drivers/message/fusion/lsi/mpi_cnfg.h` (BIOS Page 1, IOC
Page 0 and SAS Device Page 0 layouts), `lsi/mpi_sas.h` (DeviceInfo bit 7, SATA device) and `mptbase.c` (`mpt_attach`), Library copy at
`db2ddb87143519e20a95aa36c60b36107b736a58`; the part page [lsisas1064](../../../devices/lsisas1064/README.md). No external URL was fetched.
