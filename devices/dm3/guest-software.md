# DM3 as the guest software sees it: install, attach, enumeration, selection

Status: **first full pass, not independently reviewed.** Grades and tags are defined in the [README](README.md). This page is
the software-side chain around the board: what must be installed, what the kernel does at attach, how the user-space
library finds the board and what Discreet's video layer selects. It is written for the model builder who has to make an
unmodified guest get from power-on to an open path. Sources besides K35 and L: the shipped `ioconfig`, `master.d`, `mtune`
and `system` files of the set, the DM2 and DM3 guides, and two published reading notes of this project's sibling repository
on the Discreet video libraries (Flame 9.0 and 9.5.1), which read the shipped Discreet libraries without any licence data. No
licence or key material is covered.

## 1. The software set

Three inst products carry the stack; all are needed (established, install manifests):

| Product | Carries |
|---|---|
| `ml` | `libML`, `libMLU`, `libMLddk`, `mldaemon`, `mlquery`, `/etc/init.d/mldaemon` and `/etc/config/mldaemon` (shipped `on`), the headers; "ML 1.1 for IRIX 6.5, based on OpenML Media Library 1.0" |
| `ml_xtdigvid` | the kernel objects for the three platform families, `usr/lib32/mlmodule/libdigvid.so`, the `var/sysgen` files below, the FPGA files, the `xtdigvid_hinv` and `xtdigvid_confidence` scripts, the diagnostics; "DMediaPro DM2/DM3 ML Execution Environment, 1.1.3ml" |
| `vbob` | the breakout-box configuration tools and the box's firmware set; "VBOB Execution Environment, 1.3.1" |

The DM3 guide requires IRIX 6.5.21 or later (G3 p. xiii); the set was built as 1.1.3ml for 6.5. The kernel object is not part of
the IRIX base: a guest without the product has no driver and no `/hw/video/xt-digvid`.

Sysgen wiring: `master.d` flags `ocsn`, prefix `xtdigvid_`, no soft dependencies; `system` contains `USE: xtdigvid`; the `ioconfig`
line is `12 14 -1 -1 xtdigvid 0 0x6d687767`: inventory class `INV_VIDEO` (12), type `INV_VIDEO_XTDIGVID` (14), controller -1,
pattern `xtdigvid`, first unit 0, ioctl `'mhwg'`. The `mtune` variables (read at boot, "should not be changed unless directed by
SGI"):

| Variable | Default | Meaning |
|---|---|---|
| `xtdigvid_siglost_timer` | 175 | input-pipe signal-loss watchdog, in host ticks |
| `xtdigvid_enable_event_log` | 1 | per-CPU trace history |
| `xtdigvid_debug_level` | 0 | message level (the "400MB/s XIO slot" warning prints regardless) |
| `xtdigvid_hub_io_crb_enable`, `xtdigvid_hub_io_crb_cnt` | 1, `0xf 0x4 0xf` | the enable is Origin 2000 build only; all three builds range-check the count at registration and only the Origin 2000 build reads it again |
| `xtdigvid_xbow_arb_reg_enable` | 1 | Octane2 build only; **the Tezro, Onyx 350 and Origin 3000 build has no such variable and writes no arbitration register** (found by constant and pattern search, not a full trace) |

## 2. Probe and attach

Everything in this table is in `xtdigvid_attach` and `xtdigvid_init_board` of K35 (established). "Free" means the value is
used or printed but no branch depends on it.

| Step | Access | Required | If not |
|---|---|---|---|
| 1 | widget identification: part `0xc102`, manufacturer 682 | the kernel matches the driver on it | no attach |
| 2 | 16 MiB PIO window at offset 0 (`xtalk_piomap_alloc(widget, 0, 0, 0x1000000)`) | mappable | attach fails (-1) |
| 3 | `+0x64` bits 2:0 | equal to 1 (printed at debug level above 0: `mapram %dk`, code, type) | `xg not an xtalk video device`, window unmapped, attach fails (-1) |
| 4 | one-wire identity text through the accessor at `+0x9c` | contains `Name:XT-DIGVID`, or `page A data not available` | attach fails (-1); message only at debug level above 0 |
| 5 | widget status `+0x0c` bit 5 | free: set prints a 400 MB/s warning | |
| 6 | per pipe: status page, DMA map for 2048 bytes, four 16 MiB slot maps; three interrupt objects (XG error, video 0, video 1); `xtdigvid_init_xg`: control, destinations, vectors, water mark, a read of the cause word | cause word reads 0 | a message; the error interrupt is armed anyway |
| 7 | map RAM invalidated entry by entry (`0x8000` entries) | stores accepted | |
| 8 | the GIF window `0x800000` and `0x120000` | **not touched at attach** | |

So the minimum hardware for "attaches" is the widget block, the NIC text, a cause word that reads 0, the configuration word and
a store-only map RAM. The GIF, the FPGAs and the box are needed only when a library opens the board.

## 3. Nodes, the unit number and the hardware graph

| Item | Value |
|---|---|
| Registration | `xtdigvid_reg` adds the path `video/xt-digvid` under the hardware-graph root and registers the widget driver; failing prints `can't add /hw/video/xt-digvid path` |
| Board vertex | `xtdigvid_attach` creates a character device `xtdigvid` (mode 0666) on the widget's vertex, adds the inventory entry (class 12, type 14, controller -1, unit 0, state 0) and registers the one-wire accessor as the vertex's NIC info |
| Pipe vertices | `xtdigvid_init_board` creates `pipe1` then `pipe0`, siblings of the board vertex under the widget |
| `ioconfig` | the utility sends ioctl `0x6d687767` (`'mhwg'`); the handler takes a controller number from the kernel, stores it as the unit (board `+0x20`, -1 at attach), adds the link `video/xt-digvid/<unit>` and `<unit>p<pipe>` links to the two pipe vertices, and exports the label `irix_unit`. An invalid unit prints `unit number %d from ioconfig is invalid` |
| `dm_index` | ioctl `0x68647609` fails with `EINVAL` while the unit is still -1; otherwise stores the ML layer's index as the label `dm_index` and updates the inventory entry |
| `/dev` | none: user space opens `/hw/video/xt-digvid/<n>` and `/hw/video/xt-digvid/<n>p<k>` |
| Guest check | the `hinv` line of [README](README.md) section 1, `/hw/video/xt-digvid` present, `mlquery -d all` listing `xt-digvid:0` |

`hinv` shows `controller 0, unit 0, version 0x0` after `ioconfig`; the `version 0x0` is the inventory state word set to 0 at the
add (**inferred**), not the widget revision.

Driver ioctl numbers the library uses, `0x686476nn` (established): `01` read word, `02` write word (range-checked below
`0xc00000`, multiple of 4), `03` DMA, `04` raster, `05` get event, `06` set event mask, `07` flush events, `09` set `dm_index`,
`0b` board reset, `0e` kernel byte-write to the GIF port, `0f` get NIC text, `14` VBOB send, `16` pipe ownership, `19` store a
jack-control block, `1f` get custom-format definitions.

## 4. Enumeration and open, in the library

| Step | Who | What |
|---|---|---|
| 1 | `mldaemon` (started by `/etc/init.d/mldaemon` if the flag is on, or on demand) | daemonises, opens its log, creates a shared capability segment, scans `/usr/lib32/mlmodule`, connects each module |
| 2 | `libdigvid` `ddInterrogate` | `opendir("/hw/video/xt-digvid/")`, keeps entries whose name has no leading `.` and no `p`; none: `Information - no XT-DIGVID boards appear to be present on this system.` |
| 3 | same | for each numeric entry: `open(".../<n>", O_RDWR)`, `dm_index` ioctl, `xhdInit(fd)`, close, `mlDINewPhysicalDevice`. Failures print `can't open`, `can't initialize` or `can't add` and skip the board |
| 4 | `xhdInit` | get-NIC; parse `Part`; load the GIF; reset ioctl 3; the seven other FPGAs; reset ioctl 4 ([firmware-load.md](firmware-load.md)) |
| 5 | `mlquery`, `libML` clients | the system's device list; each device's name parameter is `xt-digvid` |
| 6 | an application's `mlOpen` | reopens the node, opens the pipe nodes, maps the 16 MiB window only for FPGA reloads, then `xhdOpenPath` |

The FPGA download therefore runs inside the daemon's enumeration, before any application opens the device. A model that fails any
poll of [firmware-load.md](firmware-load.md) section 3.3 gives an empty ML device list, not a partly working board.

## 5. How Discreet's video layer finds it

Read from Discreet Flame 9.0 and 9.5.1's video I/O libraries (the sibling repository's notes; the 9.0 and 9.5.1 libraries were
read, 9.2.5 and 7.6 were not):

- The `Video` line of `cfg/init.cfg` names the device; the word `XT-DIGVID` is in the parser's table. The 9.0 line is
  `Video XT-DIGVID, Default, Serial1`.
- `DlVideoListImp::_detectDevice` calls the ML detection first, then the Video Library probe, then the DVS probe. If all three
  counts are 0 it throws and the product prints `VIDEO : DlVideo Error: No video list`.
- ML detection asks `mlGetCapabilities` on the local-host system reference; on failure it starts the daemon
  (`/etc/init.d/mldaemon start`), sleeps one second and asks again; for each device id it compares the device's name parameter
  with **`xt-digvid`**. So the board's capability call (which needs enumeration to have succeeded) must run.
- `getDeviceByName` upper-cases the configured word and the device names and takes the first device whose name contains it.
- The device type for `XT-DIGVID` is the ML library (`libDlVideoDeviceMl`), which imports `mlOpen`, `mlSetControls`,
  `mlBeginTransfer`, `mlSendBuffers`, `mlReceiveMessage` and the wait-handle calls and no Video Library call. Discreet's
  separate `XTHD` device type is the Video Library board of the HD I/O option, not this board.
- Flame asks for 8-bit memory packings with the 4:4:4 natural order (3 bytes per pixel, loading `packer_444_8` and `unpacker_444_8`)
  and a 4:2:2 serial interface on the jack for `SERIAL1`; for 10-bit frames `444_10_10_10_2`. The library maps its own packing names
  to the ML constants of [video-paths.md](video-paths.md) section 5; the two classes for DM2 and DM3 in its device layer print that the
  12-bit `444_16L` packing "is fixed by SGI on DM2/DM3" and use `444_10_10_10_2` meanwhile. Jacks are chosen by name from the
  standard and direction (SD or HD, serial digital, input or output). All path controls are set in one `mlSetControls` batch.

What a model must present for it: the ML device named exactly `xt-digvid`, the three products installed, `mldaemon` running or
startable, a VBOB endpoint with a locked reference for the standard in use, and the interrupts and status ring of
[interrupts.md](interrupts.md) so a started transfer completes.

## 6. What a model run showed (not hardware)

A model of the DM2 on an Octane2, running Flame 9.0 and 7.6, was taken through start-up. These are observations of the model and
say what the guest asks for, never what hardware does: without a reference lock the application reported
`ML_EVENT_VIDEO_SYNC_LOST` about 3 s after the memory-to-video thread started and `ML_EVENT_DEVICE_ERROR` about 2 s later; reporting a
locked 525-line reference removed both. No guest run exists on a Tezro, an Onyx 350 or an Origin 3000.

## 7. What Flame counts as a dropped frame

Read from Flame 2008 SP6 (64-bit libraries). This release also reaches the board through ML, not the Video Library.

Established:

- "too many frames dropped" is status 11 of the VTR input or output process (`libDlVIOapi.so`, the table built at
  0xbb68920 to 0xbb68938; status 10 is "max retry exceeded").
- `libDlVtrIO.so` runs a capture or output as an attempt in a retry loop (input process from 0xbd98570, output process
  from 0xbd9ab30). An attempt can end with "Video device dropped.", "Framestore is slow." or a servo error. If no retry
  follows and no other status was set, the status becomes 11 (0xbd9a458 to 0xbd9a468; output 0xbd9ddb8). So the text does
  not by itself say the board dropped anything: a slow frame store ends in it too.
- The device layer (`libDlVideoDeviceMl.so`, thread from 0xc0a4310, dispatch at 0xc0a5004) handles ML messages:
  SEQUENCE_LOST (0x40300) and QUEUE_OVERFLOW (0x40100) are logged and, while running, mark the path. That this mark is what
  the VTR process reports as "Video device dropped." is **inferred**.
- No UST or field-time tolerance is applied on that path: the milliseconds-since-last-frame figure at 0xc0a66ac is debug
  logging. SEQUENCE_LOST comes from the library's MSC check ([video-paths.md](video-paths.md) section 9).

So per interleaved frame the board has to give: two field interrupts a field period apart with FIF alternating, the field
counter word advancing by one field, and each armed buffer's DONE in arming order on its frame's last field, so that
successive buffers' MSC differ by exactly 2 ([dma.md](dma.md) section 6, [interrupts.md](interrupts.md)). A frame boundary
reached with no buffer armed is a real loss and shows as a step of 4.

Unknown: how many retries the application allows and in which modes (the deciding call, a virtual method tested at
0xbd99da0, was not traced).
