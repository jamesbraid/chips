# XT-HD (XT-HDIO) open questions

Every unknown of the [HD I/O board unit](README.md), with the smallest read-only test or the document that settles it. "Held
media" means the IRIX releases and software sets examined. Physical reads need the repository owner's agreement first; none is proposed
here because every question below has a software or document route that has not been tried yet.

| # | Unknown | Smallest test | Route class |
|---|---|---|---|
| 1 | The kernel driver, its widget part and manufacturer numbers, register window, interrupts and DMA | obtain the HD I/O inst product (the software CD that ships with the board); read the attach routine for the widget registration call | missing source |
| 2 | Which XIO slots take the board in an Onyx2, an Origin 2000 and a GIGAchannel | the owner's guide (007-3968-002 and -003, held) names only the host families (SGI 2000 and 3000 series and the Origin200 GIGAchannel) and gives no slot table; an Onyx2 or Origin 2000 hardware guide table of XIO option slots would | missing document |
| 3 | The hardware-graph path and device node names | a published `hwgraph` or `ls /hw` listing of a system with the board, or the driver registration strings | missing source |
| 4 | Whether `controller 2` in the guide's `hinv` sample is fixed or depends on the system | a second published `hinv` from a system with the board | missing capture |
| 5 | What the `version 0x0` word of the `hinv` line counts | the driver's inventory registration call | missing source |
| 6 | Whether the board loads FPGA images at attach and from which files | the inst product's file list (`.idb` manifest); the driver's attach path | missing source |
| 7 | Whether the XG and GIF of this board are the DM2 designs | compare the HD I/O driver's register accessors with the [DM2 pages](../dm2/README.md); until then a hypothesis | missing source |
| 8 | The Onyx 350, Tezro and Fuel fit | a hinv capture of such a system with the board; the DM3 guide names the DM3 as those systems' video option and mentions no HD I/O | missing capture |
| 9 | The name and file list of the inst product, and whether it installs a Video Library module beside `DIVO.so` in the same directory | the `.idb` manifest from the HD I/O CD; the owner's guide (007-3968-003, appendix E, held) says only that the board installs with `inst` from the CD set under IRIX 6.5.4 or later and that the Video Library setup needs the `dmedia_dev` and `dmedia_eoe` options (headers `dmedia/vl.h` and `dmedia/vl_xthd.h`), so it names neither the product nor its files | missing source |
| 10 | Which controls and formats Inferno 5.x and 6.x set at start-up, and what a missing board does after the `vlOpenVideo` failure message | read Inferno 6.2.5's video classes for the `XTHD` family; no Inferno program binary is among the media examined (the Discreet application notes read 4.7.2 earlier) | missing binary |
| 11 | Whether `libDlVideoDeviceXthd` of Flame 9.0 and 7.6 OCT2 opens the same Video Library device as Inferno's `XTHD` class | read `libDlVideoDeviceXthd` and `libDlVideoDeviceVl` from the open call down. Neither library is in this repository's binary set or the Library (a Library search for the name on 2026-12-17 found nothing); both are on Flame media the Discreet application notes have seen | missing binary |
| 12 | The reason the DM2 driver kept the HD I/O names (`xthd_`, `XTHD_GIF_*`) | no shipped file says; a driver for the older board would show whether the code is shared | missing source |
| 13 | What the guide's UST and MSC statement means for a model (software-maintained pairs valid during a transfer) | none beyond the driver; record as a model-author choice until the driver is held | missing source |
| 14 | Whether the Linux klconfig and OpenBSD tables carry any widget identity for the component type | answered in the [identity table](README.md#2-identity-as-the-software-prints-it): the Linux 5.3 header gives the board type and structure numbers but no widget part or manufacturer number; the OpenBSD SGI port (pin `7011342f6a72`) names structure type 31 and the HDTV board class but no board type or widget number, and NetBSD's `sgimips` has no Origin code, so neither adds an identity | answered: none carries one |

Tried and empty: a string search of the held IRIX trees (6.5.22 and 6.5.30 for IP27, IP30, IP32 and IP35, and the graphics releases)
for `XT-HDIO`, `xt-hd`, `XTHD_`, `xthd_` and `HDTV1` finds the line in `sbin/hinv` and nothing else; `hinv` is the positive control for
that search. The DM2 driver's leftover strings came from a separate read of that set. The DIVO set holds one Video Library module, `DIVO.so`.

Tried and empty, second search (by product name, not by file): a name-only listing of 190 held IRIX 6.5, video and digital-media install discs found no product or subsystem named `xthd`, `hdio`, `xt-hd` or `vl_xthd`. The one match is a documentation figure, `XTHD.cable.gif`, on the IRIX 6.5.6 Overlays disc; it is a picture of the cabling, not a driver. The HD I/O 1.2 software disc (part 812-0958-004) is not among the discs held. The listing shows product and subsystem names, not the files inside them, so a driver packaged inside a general subsystem is not ruled out; only opening the subsystem file lists, or obtaining the HD I/O disc, settles that. Rating: software expectation (absence from the media examined), not established.
