# Scoping datasheet: DIVO and DIVO-DVC digital video options (Onyx2 and Origin XIO boards; IRIX driver `divo`, VL module `DIVO.so`)

Status: **scoping draft, not independently reviewed.** It records what the shipped IRIX 6.5 software for the DIVO and
DIVO-DVC XIO boards reveals, and what a "board present, enumerates, opens, passes product start-up" model must supply so
that unmodified guest software accepts it. It is not a register manual. No published specification of the board's ASICs
is held, and nothing here depends on a physical board. Companion pages:
[linc-register-map.md](linc-register-map.md) (the per-LINC window, mailbox, packet and ioctl tables), [video-in.md](video-in.md) (the capture path: pipe and direction, descriptor, completion packet, input events; read from the board firmware as well) and [capture-data.md](capture-data.md) (the captured data: packings, byte tables, packer files, fields and rows). Modelled on
[devices/octane-digital-video](../octane-digital-video/README.md), the sibling Octane board.

Also known as: DIVO (Digital Video I/O option), DIVO-DVC (the DV/DVCPRO variant) the board's controller is the LINC ASIC. "XTHD" is the media library's prefix for the separate XT-DIGVID (DM2/DM3) HD board, covered in [DM2](../dm2/README.md).

Labels: **established** (a published document states it), **inferred** (a stand-in an implementer must
choose; not a hardware fact) and **unknown**. **SE** established from a shipped binary: it is never promoted to a published-document reading; it is
limited here by one caveat: the decompiler output was the working view of the object code and the
immediates quoted were spot-checked against the disassembly (the PCI ids and their call, the flash identifier, the LINC
and flash window constants, the mailbox window, the ioctl base), not every instruction by hand. Decompiler output is
navigation, not evidence; a reviewer should recheck an access before building on it. Where [video-in.md](video-in.md) or the [register map](linc-register-map.md) writes **established** for a reading of the firmware image or driver object, read that as SE here.

The answer in one paragraph: the guest-side chain is short and fully visible. A Bridge-family XIO card with an ID PROM
whose text names a `030-1046`, `030-1305` or `030-1387` part, carrying two PCI functions `10a9:0002` (the "LINCs"), makes
the unmodified kernel driver attach, create `/hw/.../divo`, add the `INV_VIDEO_DIVO` inventory entry and, after the
`ioconfig` step, `/hw/video/divo/<n>`. That makes `videod` list `DIVO_<n>` and Inferno find it. What stops a bare PCI model
is the **board's own MIPS firmware**: `videod` talks to it through a mailbox on the first thing it does, so a model needs a
firmware stand-in (inferred), a flash that survives the library's checksum scan, the packet ring and two
interrupts. The sections give the smallest such set. The guests today have none of this software installed (section 2).

## Coverage and common questions

Where each part of the DIVO, DIVO-DVC and XTHD boards is covered:

| Part | State | Page |
|---|---|---|
| Identity: PCI ids, part numbers, ID PROM text, XIO widget pairing | read from the driver, established | section 1 and section 5 rows 1 to 3 |
| Registers: LINC window, mailbox, packet ring, flash, ioctls | mapped from driver and firmware, many bits unnamed | [linc-register-map.md](linc-register-map.md) |
| DMA and capture or playout path, completion packets, field count | read from firmware and plug-in | [video-in.md](video-in.md), [capture-data.md](capture-data.md) |
| Interrupts | one INTA per pipe, status bit 20 write-1-to-clear, bit 21 firmware crash | [linc-register-map.md](linc-register-map.md) section 2 and section 5a below |
| DIVO-DVC differences | section 8 | this page |
| XTHD (HD board) | the XT-DIGVID board of the DM2/DM3 line (library prefix `xthd`); a Crosstalk video design with the XG and GIF chips, not a LINC board | [DM2](../dm2/README.md), [DM3](../dm3/README.md) |
| Not covered | the ASICs' internal behaviour; no register capture exists | section 9 |

Short answers:

- **Read opcodes.** Mailbox read opcodes: `0x10` reads a byte, `0x11` a halfword (even address, else reply code 14) and `0x12` a word; the reply type is `0x04000000`. This is read from the firmware's handler (established) and [linc-register-map.md](linc-register-map.md) is the authority; any older text that pairs `0x12` with a halfword is wrong.
- **Plug-in addresses.** The `0x7d14c0`-style addresses in the QEMU manual page and the `0x5ffe...` addresses (library linked at `0x5ffc0000`) are the same functions in the same build, offset by `0x5f810000` ([video-in.md](video-in.md) sources, row V).
- **Field count on output.** The firmware advances the media stream count by 2 per frame and 1 per field on playout, with the same code as capture; the parity fix-up that forces the count's low bit to follow the firmware's field-bit word applies on input when they differ and on output when they are equal ([video-in.md](video-in.md) section 4, *Playout*). A model that advances one per frame on output differs from the firmware (established for the code; the driver's use of the output count was not traced).

## Sources

| Tag | Source | Used for |
|---|---|---|
| B1 | SGI DIVO software 1.2 for IRIX 6.5, from the community driver archive (`divo_1.2.tar.bz2`, sha256 `30b5c98c…`): tardist `divo` product with `usr/cpu/sysgen/IP{27,30}boot/divo.a`, `var/sysgen/{master.d,ioconfig,system}`, `usr/lib32/dmedia/video/DIVO.so`, `etc/init.d/initdivo` (only the 2.4 `DIVO.so` is analysed below) | the base product the 2.4 overlay needs; `master.d`, `ioconfig` and `system` files, which the overlay does not carry |
| B2 | SGI "DIVO Option and DIVO-DVC Option" software 2.4 for IRIX 6.5.11, `divo_6511m` (tardist sha256 `9f2b273a…643f`; the `.sw` image sha256 `e5d80bc4…` and `.idb` `4f84c248…`): `usr/cpu/sysgen/IP{27,30,35}boot/{divo.a,divo_al.o,mdivo.o}` (the IP27 `divo.a` sha256 `48c7a193…3af3`, members `divo.o divo_init.o divo_ioctl.o divo_intr.o divo_dma.o divo_flash.o divo_idbg.o`), `usr/lib32/dmedia/video/DIVO.so` (sha256 `0d506518…eb02`, n32, not stripped), `usr/dmedia/ucode/DIVO/{divofw,divofw.dvc,lincprom}` and the packer/FPGA files, `usr/dmedia/bin/DIVO/{divo_cmd,divohinv,flashdivo}`, `usr/diags/DIVO/bin/*`, the release notes (`divo.man.relnotes`) | kernel driver, VL module, firmware image headers, user-visible behaviour |
| B3 | Discreet Inferno 4.6 IR2 beta 1 (`inferno_IRIX_6.5_ip27`, sha256 `540ca892…bee3`, n32, dynamic symbols present) and its shipped `cfg/sample/init_*.cfg`; Inferno 6.2.5 media: `DLviodso19` libraries `libDlVideo.so`, `libDlVideoVl.so`, `libDlVideoDeviceDivo.so`, `libDlVideoDeviceVl.so` and `cfg/onyx2/sample/init_*.cfg`. Licence and key material was not read | device selection, the "No video list" trigger, the start-up call chain |
| B4 | Installed guest disks, opened read-only through qcow2 overlays: the Onyx2 6.5.21f base of the Discreet ladder and the working Inferno 4.6/4.7.2 disk (`/usr/discreet/...cfg/init.cfg`, kernel object set, `/usr/lib32`, `/etc/config`). No file under any private directory and no licence file was opened | what the guests have today |
| M1 | SGI *DIVO (Digital Video Option) XIO Board Installation Instructions*, 108-0173-001 (held copy; contents, figures 2-12 and 2-13 read) | which XIO slots take the board |
| M2 | SGI *DIVO Option and DIVO-DVC Option Release Notes* (the `divo.man.relnotes` subsystem of B2, chapters 1 to 6, read in full) | numbering, `hinv` lines, supported releases, known problems |
| M3 | SGI *DIVO XIO Board Owner's Guide*, 007-3524-001 (142 pages, 1997; held in the Library as `sgi-tech/007-3524-001-divo-digital-video-option-xio-board-owner-s-guide.pdf`, and -002 to -004 are held beside it; [video-in.md](video-in.md) and [capture-data.md](capture-data.md) cite printed pages of 007-3524-004, "DIVO Option and DIVO-DVC Option Owner's Guide", as read; the -001 text has not been compared with those citations) | user-visible behaviour only (no registers) |
| C1 | This repository: [dm2](../dm2/README.md) section 11 (the earlier lower-depth DIVO entry), [bridge](../bridge/README.md), [at29c040a](../at29c040a/README.md) | Bridge register meaning, flash part |

Tools: Ghidra export (decompile navigation) over `divo_*.o` and `DIVO.so`, `objdump` spot checks as described above,
`nm`/`readelf` for sizes. No firmware bytes, listings or vendor identifiers are reproduced here.

## 1. Identity

| Fact | Value | Rating |
|---|---|---|
| Marketing names | "DIVO" and "DIVO-DVC" (DVC: DIVO plus two DVCPRO codec daughter cards); the XIO brick list gives `XT-DIVO` and `XT-DIVO-DVC` ([xbrick](../../platforms/bricks/xbrick.md)) | established (M2, brick list) |
| Systems | Onyx2, Onyx3000, Origin200, Origin2000 and Origin3000 ("plugs in directly to an XIO slot"); release 2.4 adds SN1 (Onyx3000/Origin3000) | established (M2) |
| Slots | not XIO slot 1 in an Origin2000 deskside or rackmount or an Onyx2 rackmount; not XIO slot 4 in an Onyx2 deskside | established (M1, figures 2-12, 2-13) |
| Kernel driver | sysgen module `divo` (flags `ocsn`, prefix `divo_`), and `divo_al` (flags `cso`, prefix `divo_al_`, depends on `kdsp` and `divo`) for embedded audio. Objects: `usr/cpu/sysgen/IP27boot/divo.a`, `IP30boot`, `IP35boot`; shipped by the `divo.sw.eoe` subsystem of the DIVO products, **not** by the IRIX base | SE (B1, B2) |
| Kernel releases | base 1.2 (IRIX 6.5) plus the 2.4 overlay for 6.5.11 ("not complete images, but rather an overlay"); 2.4 needs 1.2 installed first. A 2.4 `divo.a` is 148,324 bytes for IP27 against 119,908 in 1.2. Whether 2.4 loads on a 6.5.21f kernel is unknown (its kernel imports all resolve in the 6.5.21 and 6.5.22 IP27 kernels; section 9); the guest kernel does carry `dms.a` and `kdsp.a` | established (M2: prerequisites); U (6.5.21f) |
| Bus identity | the driver registers for **PCI vendor `0x10a9` device `0x0002`** (`pciio_driver_register(0x10a9, 2, "divo_", 0)`). One board is **two** such functions (two LINC ASICs, "pipes" 0 and 1) | SE |
| Widget | the card is Bridge-based: the driver uses `pcibr_hints_dualslot`, `pcibr_hints_fix_rrbs`, `pcibr_alloc_all_rrbs` and `xtalk_piotrans_addr`. The Crosstalk part number of that Bridge is **not read by the driver**; the standard Bridge identification ([bridge](../bridge/README.md)) is what the pcibr layer expects | SE (calls), I (that it is a plain Bridge) |
| ID PROM text | the driver reads it from the hwgraph label `_nic` on the Bridge vertex (written by the pcibr layer from the board's ID PROM). It looks for `Part:030-1046-`, `Part:030-1305-`, `Part:030-1387-` (and, for the DVC test, `Part:030-1388-`). With `030-1046-`: the digits after the prefix must be 3 or more, or exactly 2 with revision letter `C` to `Z` after `Revision:`; otherwise "board is down rev; not supported". The registered NIC callbacks are `divo_vmc` for the first three prefixes | SE |
| Parts seen in public `hinv -mv` | DIVO `030-1046-002` (rev F, G, H), `030-1305-001` (rev E), `030-1305-003` (rev A); DIVO-DVC `030-1387-001` (rev A, E) with two `DVCPRO_CODEC` `030-1388-001` (rev A) | established (M2 example, [dm2](../dm2/README.md) captures) |
| Which part is which family | `030-1046` boards have their second LINC in PCI slot 1; `030-1305` and `030-1387` boards have it in PCI slot 2. The attach routine accepts only that combination; anything else is "NIC inconsistent with board config" | SE |
| hwgraph | board vertex `/hw/module/<m>/slot/io<k>/divo` (the `hinv -mv` "Location" lines), with sibling vertices `pipe0` and `pipe1`; `divo` is the character device the VL module opens (one opener at a time: a second open gets `EBUSY`); `pipeN` nodes are poll-only | SE; established (M2 `hinv -mv` lines) |
| `ioconfig` | shipped line `12 10 -1 -1 divo 0 0x6d687767` (class `INV_VIDEO`, type `INV_VIDEO_DIVO`); the `ioconfig` utility sends command `0x6d687767`; the driver then assigns the controller number, adds `/hw/video/divo/<n>` (link to the board), `/hw/video/divo/.<n>debug` and `/hw/video/divo/<n>p0`, `<n>p1` | SE |
| `hinv` | `DIVO Video: controller <n> unit <n> state 0`, one line per board with no DIVO/DIVO-DVC distinction; unit is 0 until `videod` has run once. `hinv -mv` adds `DIVO Board: barcode ... part 030-... rev ...` and, for DVC, the daughter cards. `divohinv` prints the VL device name | established (M2), SE (inventory call: class 12, type 10, controller -1, unit 0, state 0) |
| `/dev` name | none under `/dev` is created by the driver; user space opens `/hw/video/divo/<n>` | SE (`DIVO.so` strings) |
| VL name | `DIVO_<n>` or, when the NIC text carries a `030-1388-` or `030-1225-` token, `DIVO_DVC_<n>`; the VL unit is set through the ioctl `0x64767306` and cross-checked with `0x64767307` | SE |
| Interrupts | two (one per LINC), INTA of each PCI function: `divo_0 a`, `divo_1 a` | SE |
| Error handling | `pciio_error_register` for both functions (PIO and DMA write/read errors are logged, not fatal) | SE |

## 2. What the guests have today

The Discreet ladder's Onyx2 base disk (IRIX 6.5.21f, system disk of the Inferno 4.6 and 4.7.2 runs) and its working
copy carry `videod` (`/usr/etc/videod`, `chkconfig videod` on), `libvl`, `dms.a`, `kdsp.a` and `mgvstubs.a`. They have
**no** `divo.a`, `divo_al.o`, `mdivo.o`, `DIVO.so`, `/usr/lib32/dmedia/video` directory, `/usr/dmedia`,
`/var/sysgen/master.d/divo` or `/var/sysgen/ioconfig/divo`. So there is no `divo` driver, no `/hw/video/divo`, and `videod`
has nothing to load. Established (B4). The DIVO base 1.2 and the 2.4 overlay (B1, B2) must be installed with `inst` and the
kernel autoconfigured before a model can matter. The sample `init.cfg` of Inferno 4.6 on the working disk carries the
line `Video DIVO, Serial` (active; the Discreet notes' own test runs commented it out).

## 3. Where Inferno chooses the device and where it complains

**Inferno 4.6 IR2 beta 1.** The configuration line is `Video <device>, <input>[, <board>]`; the shipped samples use
`Video DIVO, Serial` (NTSC/PAL) and `Video XTHD, Serial` (HDTV). The word table in the binary holds `SIRIUS`, `DIVO` and
`XTHD` among the video words; the start-up code switches on a numeric device type (3 selects `InitVideoDivo`, 4
`InitVideoXTHD`; 0 to 2 other paths). SE.

* `InitVideoDivo` sets the device type, then `VideoDivoSetInput(1)`: it builds a `DivoVideo` (the same `libimpact` `Video`
  base class the Octane products use), whose constructor calls `vlOpenVideo(NULL)` and `vlGetNode`. A failure logs
  `vlOpenVideo failed` or `vlGetNode failed` through the `VIDEO :` message line and the constructor still returns.
* `DivoVideo` wants the device named **`DIVO_<board>`** when a board number is given and **`DIVO_1`** when it is not.
  `SetupPath` gets the device list (`vlGetDeviceList`, 48-byte records), compares names exactly, then compares after
  cutting the wanted name at its last underscore (so `DIVO_DVC_0` is satisfied by a `DIVO...` prefix), and if nothing
  matches logs `Found no video device named "%s". Using device named "%s"` and takes the **first** device. So any
  non-empty list works; an empty list does not. SE.
* The string **"No video list" is not in the 4.6 binary** (nor in its message catalogues). The DIVO message on 4.6 with no
  board is the `vlOpenVideo failed` / node-setup failure family, which the product survives. The reported "No video list"
  therefore belongs to Inferno 5.5 and later (and Flame/Flint 9.x), not to 4.6; the notes record it for 5.5, 6.2.5 and
  Flame 9.0. Established (the Discreet notes), SE (absence by string search of the 4.6 ELF).

**Inferno 5.5, 6.2.5 (and later `DlVIO` releases).** The video layer is a set of shared libraries
(`libDlVideo.so`, `libDlVideoVl.so`, `libDlVideoDevice*.so`). Read for 6.2.5 (`DLviodso19`); the 5.5 media was not
unpacked, so identical behaviour in 5.5 is inferred from the same class names in its executable. SE (6.2.5), I (5.5).

1. `DlVideoGetListMgr` calls `getInstance(false)`. The first call builds the list: `_detectDevice` runs
   `_detectMlDevices` (media-library devices, the DM2/XT-DIGVID path, `libDlVideoMl.so`), then, only if that found none,
   `_detectVlDevices` (`libDlVideoVl.so`: `vlOpenVideo("")`, `vlGetDeviceList`, one record per entry, closing the server)
   and `_detectDvsDevices`. It logs `DlVideo: system has %d ml devices`, `... vl devices`, `... dvs devices`.
2. **If the three counts sum to 0 it throws "No video device detected"**. The instance is not stored but a "detection done"
   flag is set, so **every later `DlVideoGetListMgr` call throws "No video list detected"**. That second message is the
   one the product prints (`VIDEO : DlVideo Error: No video list` in the Discreet console captures).
3. When the list is not empty, `getDeviceByName` upper-cases the configured name and the device names and accepts the
   first VL device whose name **contains** the configured word (`DIVO`, `XTHD`, `IMPACT`, `MVP`, `DVS` are the words in
   the table); none found throws "Desired device is not supported". The sample `init_sdtv.cfg` for Onyx2 reads
   `Video DIVO, Default, Serial1`; HDTV reads `Video XTHD, Default, Serial1`. The environment switch
   `DLVIDEO_DISABLE_DETECTION` exists in the library.
4. A vl count of 0 happens when `vlOpenVideo` fails (no `videod`, or `videod` exited because it loaded no device) or when
   `vlGetDeviceList` is empty. For DIVO that means `DIVO.so` registered no board: section 4.

## 4. The VL module: enumerate and open

`videod` loads `/usr/lib32/dmedia/video/DIVO.so` (it exports `DIVODeviceInfo` and `DIVOBind`; the name matches the
`DIVO` prefix of the VL device names). SE.

| Step | What `DIVO.so` does | If it fails |
|---|---|---|
| 1 | `DIVOBind` reads the directory `/hw/video/divo/`, keeps entries whose names are numbers (skips names starting with `.` or containing `p`), sorts them | no entry: logs **"No DIVO boards on the system!"** and returns, so `videod` has no DIVO device |
| 2 | optional avoid list: environment `_DIVO_AVOIDS` or the file `/usr/diags/DIVO/bin/DIVO_AVOIDS` | skips those boards |
| 3 | for each number `n`: opens `/hw/video/divo/<n>` read-write, calls `AddDevice` (which calls `divoInit`) | on failure logs "Unable to add device" and the hint "setenv _DIVO_AVOIDS" and stops |
| 4 | `divoInit`: `divo_dvc_get_nic` (ioctl `0x64767305`, NIC text split on whitespace; tokens cut after the last dash and compared with `030-1225-` and `030-1388-`) decides the name `DIVO_DVC_<n>` or `DIVO_<n>`; ioctl `0x64767300` must return **1**; ioctl `0x64767306` sets the unit; ioctl `0x64767307` must echo the same unit | "driver and videod version mis-match", "DIVO_IOCTL_SET_VL_UNIT failed" or "GET_UNITS disagrees" |
| 5 | per-board start routine (below), then event thread (flush events ioctl `0x64767324`, set mask `0x64767323`, a `pipe` and an `sproc` thread that `select`s the two pipe poll nodes `/hw/video/divo/<n>p0` and `p1`) | "can init divo device" / "can init divo videod nodes" |

The per-board start routine, in order, SE:

1. read the NIC again; allocate state; for each pipe open `/hw/video/divo/<n>p<pipe>` (the poll nodes);
2. **flash check** (`divoCheckFlash`) unless the environment variable `_DIVO_NOFLASH_FIRMWARE` is set: for each pipe set mode
   3 (boot mode), compare the flash against the files under `/usr/dmedia/ucode/DIVO/` and burn what differs (section 7),
   then reset each pipe to run the firmware (`0x6476730c` mode 0; `EBUSY` is retried up to 200 times at 100 ms; a
   failure prints "Cannot bring pipe %d out of reset"), then set mode 1;
3. **three firmware reads per pipe** (section 5 of the register map), a write to `0x05000004`, a flush;
4. build the node tables, then start the event thread.

Nothing in these steps reads a hardware ID register of the LINC; the only hardware-ID check is the VIP word inside the
boot-mode sequence ([register map](linc-register-map.md) section 1).

## 5. The minimal model contract

Written so that each row can be tested against an unmodified guest with section 2's software installed.

| # | The model provides | Why (what breaks without it) | Rating |
|---|---|---|---|
| 1 | an XIO Bridge-class widget holding two PCI functions `10a9:0002`, in PCI slots 0 and 1 (`030-1046` flavour) or 0 and 2 (`030-1305`/`030-1387` flavour); each function in memory space, bus-master enabled by the driver | the driver registers only for these ids and checks the slot pairing | SE |
| 2 | an ID PROM readable through the Bridge's NIC path whose text contains `Part:030-1305-001`, then `Revision:` plus a letter (and for DVC the extra `Part:030-1388-` token twice) | attach refuses a down-rev or unknown part and the `_nic` label is what the driver searches | SE |
| 3 | per function: config dword `0x10` = a 128 MiB-aligned window base, pipe 1's base exactly pipe 0's plus `0x8000000`; the driver maps one 256 MiB window from pipe 0's base | "LINC 1 BAR invalid" fails the attach | SE |
| 4 | config dword `0x14` reading the mailbox consumer index (register map section 3) | the first 32 mailbox writes would otherwise fill the ring | SE (use), I (meaning) |
| 5 | the window of the register map, section 1: plain read/write storage for the LINC control block and the unlisted offsets, with these active rules: VIP word reads `0x000810a9`; `[0x07800000]` bit 6 reads 0; `[0x07800018]` bit 20 write-1-to-clear and the interrupt line; the mailbox ring; the flash | the boot-mode sequence refuses a missing VIP and the reset ioctl retries on bit 6 (a board-side flag, [register map](linc-register-map.md#2-linc-control-status-and-the-interrupt-line)) | SE |
| 6 | the **flash** (512 KiB, id `0x1fa4`, sector write and erase, register map section 4) | the library reads the flash headers on every start | SE |
| 7 | the **firmware stand-in** (inferred): consume mailbox words; for opcodes `0x10`, `0x11` and `0x12` return a reply packet with the value (code 14 for an odd or unaligned address on `0x11`/`0x12`, register map section 3); for `0x20`/`0x23` to `0x28` read the block and send the completion packet; keep the consumer index current; for everything else accept and drop | `videod` blocks in the synchronous read (ioctl `0x6476731f`) at its first register read | SE (the host side), inferred (the stand-in) |
| 8 | the **packet ring** in host memory (64 entries of 128 bytes, entry valid when its dword at `0x7c` is non-zero) and the INTA line | replies and completions travel as packets | SE |
| 9 | writes the firmware stand-in must perform on release from reset: none that the host sees; the board needs only to start accepting mailbox words once the reset ioctl has returned | the host's reset path writes nothing it waits on, except bit 6 | I |
| 10 | LINC status `0x07800018` bit 21 never set | it would take the "firmware crash" path | SE |

### 5a. Firmware-crash code 0x35 and the start-up stalls

- **Established (IP27 `divo` kernel object of the 6.5.11 package, read in disassembly).** The interrupt routine reads LINC status `0x07800018`, acknowledges bit 20 as in the table above, and if bit 21 (`0x200000`) is set takes the firmware-crash handler. The handler logs "firmware crash", sets bits 21:20 in the mask word at `0x07800020`, marks the pipe's state word 4, clears the firmware-running flag, wakes every waiter, restores each of the four block-slot semaphores to at least 1, and posts one event of size 0x80 whose code is **0x35** (53). So the driver posts code 0x35 itself when bit 21 is set. The firmware's debug table also names 53 as its panic code ([video-in.md](video-in.md) section 5), so whether the firmware sends 53 in a packet is unknown.
- **Inferred (from one reading of the 6.5.23 `DIVO.so`, build `divo_6523m`, not re-read here; that build is no longer in the reverse-engineering roots, so the route is to re-extract it from its package, or to read the same recovery loop in the 2.4 library).** The library treats 0x35 as the crash notice and tries to recover by repeating the reset ioctl until it succeeds, unless the environment variable that disables firmware recovery is set. The code 0x36 is the bad-block-slot-index code. The "ready word" does not wait on anything the model has to supply once the reset ioctl returns success.
- **Wait channel at the stall: unknown.** The numeric channel is a kernel address that only a stalled run shows. The driver's possible sleeps, read in the 6.5.11 IP27 `divo` object, are: the per-board DMA semaphore at board offset `0x1d0` taken by `divo_dma` at `0x98` (priority 286); the per-slot block semaphores taken at `0x504` and `0x58c` in the same routine; and, for the inline-control wait, the sync variable at board offset `0x318` in `wait_for_inline_control` (`sv_wait_sig`, `0x1068`). Which one `videod` is stopped on is settled by reading its wait channel on a stalled guest and matching it to those offsets.
- **Why a start-up can still stall (inferred).** The reset ioctl returns `EBUSY` while LINC register `0x07800000` bit 6 is set (so a model must read it as 0); a failed begin-transfer path that returns an error without giving back the transfer gate leaves later callers waiting; the path-destroy call takes the gate with no timeout. A model that never sets bit 21 never reaches the 0x35 path.

Items 1 to 6 make the card **present, enumerate and open**: with them the driver attaches, `hinv` shows the line,
`/hw/video/divo` appears, but `videod`'s first start would still block on item 7. Items 7 and 8 let it **pass
`videod` start-up** and list `DIVO_<n>`. Whether that is enough for **Inferno's first screen** is the next section.

## 6. Product start-up beyond the list (Inferno 4.6)

`VideoDivoSetInput(1)` goes on from the device lookup as follows (SE for the call order, I for each call's effect on the
driver): `SetupPath` with timing, sync and sync source converted from the configuration; `vlGetControl` on the source
node for the raster size; the video-node controls (format, dominance, precision); the memory-node controls (packing,
dominance, colour space); the transfer size; a vendor control (`0x44495651`, "DIVQ") read and, if not 1, set to 1; then a
call through the object's vtable at slot `0x104` that I take to be the begin-transfer call (unconfirmed: the vtable belongs to the Inferno class that owns the video device, and settling it means finding that class's constructor in the Inferno 4.6 binary, which was not done; the Inferno binaries are in the stonewire root and the constructor is the route). Along the way
the library creates a digital-media pool and registers it. Through `videod` and `DIVO.so` these become
mailbox words (opcodes `0x00`, `0x02`, `0x03`), event mask changes, the pool attach and transfer management ioctls
(`0x64767325`, `0x64767326`) and, if a transfer begins, the frame-time packets. The packet types a stand-in would send
for frames are in the register map section 6. The capture descriptor, the completion packet's words and the transfer
sequence are decoded on [the video-in page](video-in.md) (sections 3 and 4); the output side's descriptor is not.
The two ioctls, read in `divo_ioctl`, `divo_dma` and the `DIVO.so` call sites (6.5.11 IP27 object, 2.4 library): `0x64767325` copies in 144 bytes whose word at offset 16
is the pipe (0 or 1, else `EINVAL`); its handler `divo_dma` attaches a media-stream FIFO (the 64-bit word at offset 0, zero means tear down), and a pool when the word at offset 12 is non-zero, takes the per-pipe transfer semaphore (priority 286) and, on a failure, posts event `0x200000`; the library's only caller is `divoManageTransfer`. `0x64767326` copies in 32 bytes whose first 64-bit word is the pipe, checks the pipe's block semaphore, takes its block mutex and reads the FIFO's filled-block count (`dms_get_nfilled`); the library's caller is `divoWakeupHandler`. Established for both. The kernel's own reads of the 144-byte structure in `divo_dma` (6.5.11 IP27 object, read in full) are, by byte offset, established: +0 the FIFO handle (zero tears down); +8 a second 64-bit word, nonzero or a board flag (bit 0 of the board word at +84) required to attach, otherwise `EINVAL`; +12 the pool word; +16 the pipe; +20 a 32-bit word passed unchanged as an argument of the firmware mailbox write; +24 a size that must not exceed the pool block size the attach returned, else `ENOMEM`; +28 a size in bytes that must not exceed `0x32a000`, and `(size + 16383) >> 14` is the count of 16 KiB pages it needs; +32 a count whose zero or non-zero state is kept in the transfer record; +40 nonzero sets bit 0 of a board flag word (board offset 608); +48 nonzero sets bit 1 in the mailbox word the call sends to the firmware; +56 to +143 an 88-byte block the kernel copies, for an input pipe ([video-in.md](video-in.md) section 2), into the board record at offset 616 and then posts event `0x80000`, without interpreting it. What `+8`, `+20`, `+32` and the 88-byte block mean to the firmware is **unknown**; the stores that build the structure are in `divoManageTransfer` (library addresses up to `0x5ffeb034`, the ioctl call), not read. **Unknown**: whether
Inferno 4.6 reaches "Startup complete" with a stand-in that sends no frame packets. The route that settles it is a
guest run with the stand-in and `par`/event tracing.

## 7. The flash and the firmware images

The video library keeps ten flash sections in step with files under `/usr/dmedia/ucode/DIVO/`: `lincprom`, `firmware`
(`divofw`), `rpc`, `rpc2`, `vidif`, `vidif28` (FPGA configuration files), two packer sections, an audio packer and
`bootinfo`; the FPGA and packer files come in about 50 pixel-packing variants. Each section has a header (a four-letter
magic such as `FiRm`, a version and a checksum) which `divo_read_fhdr` reads through the flash ioctl; the library compares
the magic, the version and the checksum with its own tables and "reflashes" a section that disagrees ("Invalid flash
magic number ... reflashing"), taking about 45 s (DIVO) to 60 s (DIVO-DVC) per board (M2). SE.

* A model whose flash starts erased makes the library burn every section on first start. That works through the flash
  sequences above and is the faithful behaviour; making the flash persistent across runs avoids the delay later.
* `divofw` and `divofw.dvc` in the 2.4 package are **byte-identical** (619,984 bytes, MIPS-II ELF, entry `0x80022b14`,
  one loadable segment of `0x37240` bytes at `0x80000000` plus a `0x1880`-byte bss at `0x80058000`). `lincprom` is a
  32,744-byte MIPS-II ELF with entry `0xbfc00000`. The library reads `divofw` itself into a 0x4d000-byte image at flash
  offset `0x32f00` (a 32-byte header plus the ELF payload). SE (headers, sizes, the burn layout); U (what the firmware does).
* Everything that runs on the board (LINC PROM, firmware, FPGAs) is inside those images; a model that does not execute
  `divofw` has to answer for it. That is the one approximation in this contract. Executing `divofw` on a modelled MIPS
  core is possible in principle (the image is a plain MIPS-II program) but its board memory map, the LINC internal
  registers it drives and the other ASICs are **unknown**.

### Memory packings the VL module offers (component depth)

**Established** (B2, `usr/lib32/dmedia/video/DIVO.so` 2.4, the 51-record table `divoMemPackingList` at 0x5fff4af8, 36 bytes a record with the name inline, count in `divoNumMemPackings`; names read from the data section). The VL module can select, by name, memory packings of up to 13 bits a component, which is what bounds the component depth the board path can be asked for:

| Bits a component | Names (an `R` prefix is the reversed component order; `L` and `R` suffixes are left or right justified in a 16-bit word) |
|---|---|
| under 8 | `444_332`, `R444_332`, `444_5_6_5`, `X4444_5551`, `4444_6` (`4_4` has no known depth) |
| 8 | `444_8`, `R444_8`, `0444_8`, `R0444_8`, `4444_8`, `R4444_8`, `242_8`, `R242_8`, `2424_8`, `R2424_8`, `4_8` |
| 10 | `4444_10_10_10_2`, `R4444_10_10_10_2`, `2424_10_10_10_2Z`, `R2424_10_10_10_2Z`, `242_10`, `R242_10`, `242_10_in_16_L`/`_R`, `R242_10_in_16_L`/`_R`, `444_10_in_16_L`/`_R` |
| 12 | `4444_12`, `444_12`, `444_12_in_16_L`/`_R`, `242_12_in_16_L`/`_R`, `R242_12_in_16_L`/`_R`, `2424_12_in_16_L`/`_R`, `R2424_12_in_16_L`/`_R` |
| 13 | `444_13_in_16_L`/`_R` |

The list also holds two compressed-video entries, `DV` and `SDTI_DV`, which have no component depth. The sampling digits follow the VL names (`4444` RGBA or YCbCrA, `444` three components, `242` and `2424` 4:2:2 and 4:2:2:4). The same module also has strings "Invalid VL_RICE_COMP_PRECISION value" and "64-bit packings not yet supported". What the board hardware does with a 13-bit packing, and whether any shipped application asks for one, is **unknown**: the table is the library's menu, not a hardware contract. The Inferno libraries (B3) were not searched for the 13-bit packing constants; an application names a packing by a VL constant, so the search is for those values in `libDlVideoVl.so`'s calls. The plug-in itself refuses six names, the `4444_10_in_16`, `4444_12_in_16` and `4444_13_in_16` pairs ("64-bit packings not yet supported") and the 2.4 package holds a packer file for `444_13_in_16_R` ([capture-data.md](capture-data.md#3-packings-the-plug-in-offers-and-the-size-of-a-row)). The DM2's list ([pixel-formats.md](../dm2/pixel-formats.md)) tops out at 12 bits, so the 13-bit forms are a DIVO difference. The ucode file names (`/usr/dmedia/ucode/DIVO/4444_8...`) show each packing is a packer image chosen by name, as on the DM2, so the packing is not a register (**inferred** from the file names).

## 8. DIVO against DIVO-DVC

| Aspect | DIVO | DIVO-DVC | Rating |
|---|---|---|---|
| NIC parts | `030-1046-002` or `030-1305-00x` | `030-1387-001` plus two `030-1388-001` (`DVCPRO_CODEC`) | established (M2) |
| Kernel driver | same `divo`, same PCI ids; the driver only records a DVC flag (`030-1388-` found in the NIC text) in the board record | same | SE |
| PCI slot pairing | `030-1046`: LINC 1 in slot 1; `030-1305`: slot 2 | `030-1387`: slot 2 | SE |
| VL name | `DIVO_<n>` | `DIVO_DVC_<n>` | SE |
| Firmware | `divofw` | `divofw.dvc` is present but identical to `divofw` in 2.4; the flash check names only `divofw` | SE |
| Extra tools | | `dvcpro_init`, SDTI/DV packers (`DV`, `SDTI_DV`) | SE |
| Flash reflash time | about 45 s | about 60 s | established (M2) |
| Features the model does not need for start-up | | DVCPRO/DVCAM compression, SDTI | established (M2) |

## 9. Unknowns, sized, and what settles each

| Unknown | Size | What settles it |
|---|---|---|
| The board firmware's behaviour and the LINC/VIP/FPGA register behaviour behind the mailbox | one 620 KB MIPS program, one 32 KB PROM, two ASICs | read `divofw` and `lincprom` (Ghidra export of the two ELFs; they are not stripped); no physical capture is needed to start |
| The Crosstalk part number of the XIO card's Bridge, revision and widget status | a few words | no shipped software reads them; record as an implementer choice, or one read-only capture under the physical-test procedure |
| The hardware meaning of LINC `0x07800000` bit 6, `0x07800020` bits 21:20 and the `0x05000004` bits. The board-side code is read: `lincprom` sets bit 6 and `divofw` clears it after set-up; neither image accesses `0x07800020`; `divofw` reads bit 0 of `0x05000004` (input pipe) and writes the byte back as 0 or 4 ([register map](linc-register-map.md#2-linc-control-status-and-the-interrupt-line), [video-in.md](video-in.md#8-what-the-shipped-software-leaves-open)) | a handful of bits | a read-only capture of each word on a powered board with and without firmware loaded, under the physical-test procedure; no specification of the LINC is held |
| The output (playout) descriptor and what the firmware does with fields +8, +20, +32 and the 88-byte tail of the 144-byte `0x64767325` structure (the kernel's reads are decoded in section 6). The capture descriptor and completion packet are decoded ([video-in.md](video-in.md#3-what-the-host-sends-for-one-capture)) | one routine | decode the stores in `divoManageTransfer` (2.4 `DIVO.so`, not stripped); no board needed |
| Whether Inferno 4.6 starts with a firmware stand-in that sends no frame packets | an experiment | a guest run |
| Whether the 6.5.11 overlay loads on the 6.5.21f kernel of the guests. Partly answered: recounted on 2026-12-18, the overlay's IP27 `divo.a` members reference 113 undefined names, 15 of them defined by its own members, and the other 98 are all defined in the 6.5.22 linked IP27 kernel and in the 6.5.21 IP27 installation kernel (`6.5.21/miniroot/unix.IP27` in the reference root, a different link of the release the guests carry, not their own linked kernel). Structure layouts and the installer's version check were not compared | an experiment | install it on an overlay copy of the disk |
| The exact flash part (identification `0x1fa4`). The driver's byte-program and sector-erase sequences are read and agree with [the register map](linc-register-map.md#4-the-flash); the AT29C040A datasheet lacks the erase command they use | one part | a part marking from a board photograph, or the implementer's choice |
| Owner's guide 007-3524-001 content (LED meanings, jumpers) | 142 pages | fetch the PDF from the techpubs mirror (the Library cache lacks it) and read it; it holds no registers |

## Not yet done

* `lincprom` was read only for its accesses to the LINC window (reset code, `0xbfc00400`..`0xbfc00500`); the FPGA and packer images, `divo_idbg.o`, `divo_al.o` and the
  `mdivo.o` diagnostic module were not read, and `divofw` and `divo_dma.o` only along the capture path ([video-in.md](video-in.md)); `divotest` and `divo_confidence` were not run.
* Inferno 5.5 and Flame 9.x video libraries were not unpacked; only 6.2.5's `DLviodso19` was read. The route is to unpack those media and read `_detectDevice` as for 6.2.5.
* The IP30 (Octane) and IP35 builds of `divo.a` were not compared with IP27 beyond sizes; the route is the constant-by-constant comparison used for the [DM3](../dm3/README.md#2-how-the-dm3-differs-from-the-dm2-as-the-software-sees-it) driver builds.
* No model was built and no guest was run: everything here is software reading, so the "stand-in is enough" claims in
  sections 5 and 6 are predictions.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [the per-LINC window map](linc-register-map.md#1-window-map) and [LINC control, status and the interrupt line](linc-register-map.md#2-linc-control-status-and-the-interrupt-line) |
| reset values | Unknown: no shipped software reads a register before writing it and no specification is held, see [unknowns](#9-unknowns-sized-and-what-settles-each); would be settled by a read-only capture of the board's LINC status words after power-on. [The model contract](#5-the-minimal-model-contract) and [start-up stalls](#5a-firmware-crash-code-0x35-and-the-start-up-stalls) list what software expects on release from reset |
| bring-up sequence | [the VL module's enumerate and open](#4-the-vl-module-enumerate-and-open), [the flash and the firmware images](#7-the-flash-and-the-firmware-images) and [start-up beyond the list](#6-product-start-up-beyond-the-list-inferno-46) |
| interrupts | [LINC control, status and the interrupt line](linc-register-map.md#2-linc-control-status-and-the-interrupt-line) and [the packet buffer and interrupt packets](linc-register-map.md#6-the-packet-buffer-and-the-interrupt-packets) |
| DMA and descriptor formats | [the input descriptor and completion packet](video-in.md#3-what-the-host-sends-for-one-capture) and [what one completion packet covers](capture-data.md#7-what-one-completion-packet-covers) |
| byte order | [the buffer format and the byte-offset tables](capture-data.md#1-answers); whether the host DMA path swaps bytes is open, see [what the shipped software leaves open](video-in.md#8-what-the-shipped-software-leaves-open) |
| error behaviour | [the firmware crash code and start-up stalls](#5a-firmware-crash-code-0x35-and-the-start-up-stalls) and [input status, timing and drops](video-in.md#5-input-status-timing-and-drops) |
| timing and ordering | [input status, timing and drops](video-in.md#5-input-status-timing-and-drops) and [fields, rows and lines](capture-data.md#6-fields-rows-and-lines) |
| revision differences | [DIVO against DIVO-DVC](#8-divo-against-divo-dvc) and [identity](#1-identity) (base 1.2 and the 2.4 overlay) |
| software expectations | [the mailbox](linc-register-map.md#3-the-mailbox), [reads the video library makes](linc-register-map.md#5-reads-the-video-library-makes-through-the-firmware-at-start) and [where Inferno chooses the device](#3-where-inferno-chooses-the-device-and-where-it-complains) |
| pixel formats and arithmetic | [the packings the plug-in offers](capture-data.md#3-packings-the-plug-in-offers-and-the-size-of-a-row) and [the packer files](capture-data.md#5-the-packer-files) |
| algorithms | [fields, rows and lines](capture-data.md#6-fields-rows-and-lines) and [generating a valid capture buffer](capture-data.md#8-generating-a-valid-capture-buffer) |
| errata and driver workarounds | [the firmware crash code and start-up stalls](#5a-firmware-crash-code-0x35-and-the-start-up-stalls) |
| board wiring | [identity](#1-identity) (slots and systems) and [the flash and firmware images](#7-the-flash-and-the-firmware-images) |

Checklist: complete

## Cold read

Last read at 1831d0057cd3 on 2026-12-24: 6 gaps fixed, 8 hardware-only, 17 model approximations listed below. Partial: whether bit 0 of the board flag word at offset 608, which DMA ioctl `0x64767325` offset 40 sets (section 6 above), is what selects the DMRB metadata form ([video-in.md](video-in.md) section 2).

- Config dword `0x14` reads 0 and the consumer index sits in the status block, while section 1 of the register map says the driver reads it from config. Partial: whether the driver reads PCI config dword `0x14` or host status dword `0x14`.
- Playout: one `0x8000` completion per buffer, which [video-in.md](video-in.md) section 4 says the firmware does not build on output. Partial: whether the driver takes the output clock-and-count block as the playout completion.
- The packet ring is read from entry 0 after the announce. Partial: the host's initial saved index, which the page does not give.
- No sync, timing, dropped-field, field-interrupt or firmware error report packets are ever sent ([video-in.md](video-in.md) sections 5 and 7).
- No input is sensed: the standard is the host's control word 3, and window reads of `0x07e08004` bit 3 and `0x07e08054` bits 6 and 7 are constant.
- The capture packing is chosen from the row length, and a 24-bit row is taken as RGB (`444_8`). The page leaves the meaning of the microcode fields unknown ([capture-data.md](capture-data.md) section 5).
- Colour conversion uses a fixed inverse BT.601 matrix. The page leaves the colour-matrix tables unknown ([video-in.md](video-in.md) section 8).
- Dwords are reversed on the DMA path in both directions. The page leaves the host DMA byte swap unknown.
- The board clock in words 2 and 3 is nanoseconds. The page leaves its unit unknown.
- The firmware's count parity fix-up is left out, though [video-in.md](video-in.md) section 4 says the firmware applies it.
- The VITC block is a made-up time code, not the VITC of the captured field.
- The packer block stand-in reads 128 bytes and discards them, where the page gives a 1280-byte body ([capture-data.md](capture-data.md) section 5).
- Reads are answered with `0x04000000`. Whether the host's read path accepts that type is unknown ([video-in.md](video-in.md) section 8).
- The LINC control and VIP registers reset to zero, and unlisted window offsets are plain storage that starts zeroed. The reset-values row of the checklist is unknown.
- Flash starts erased and completes each program and erase at once, so the erase polls the page describes never wait.
- Field time is 1001/60000 s for 525-line and 1/50 s for 625-line. The page gives the VL rates 60 and 50 ([capture-data.md](capture-data.md) section 2).
- Bits 21:20 of `0x07800020` mask nothing: the word is plain storage. The page leaves what those bits do in hardware unknown (section 9).
