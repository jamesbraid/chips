# IRIX files this repository reads

Proprietary SGI files, copied by the reader from their own IRIX 6.5.30 install or media into `root/`. They are
never committed: `root/` is ignored. Paths only; the manifest `tools/config/inventory-root.sha256` pins the exact
bytes the tables were made from, and `retools/tools/inventory.py` fails on any difference.

`root/` holds one tree per build, named by board: `IP27`, `IP30`, `IP32`, `IP35`, each mirroring the IRIX
file system, plus `spec/` (text extractions of the published specifications, see references/documents/specs.md).

```files
6.5-base/usr/cpu/sysgen/IP22boot/kernel.o
6.5-base/usr/cpu/sysgen/IP28boot/kernel.o
6.5.21/miniroot/unix.IP27
6.5.22/miniroot/unix.IP19
6.5.22/miniroot/unix.IP20
6.5.22/miniroot/unix.IP21
6.5.22/miniroot/unix.IP22
6.5.22/miniroot/unix.IP25
6.5.22/miniroot/unix.IP26
6.5.22/miniroot/unix.IP28
6.5.22/miniroot/unix.IP32
6.5.22/unix.IP27
6.5.22/unix.IP30
6.5.22/unix.IP35
6.5.30/miniroot/unix.IP27
6.5.30/miniroot/unix.IP35
IP12/stand/fx.IP12
IP12/stand/sash.IP12
IP12/unix.IP12
IP27/unix
IP30/unix
IP35/unix
firmware/IP30prom.bin
firmware/ip12prom.070-8086-002.bin
firmware/ip12prom.070-8088-002.bin
firmware/ip12prom.070-8088-002.u56
firmware/ip12prom.070-8088-xxx.bin
firmware/ip12prom.070-8088-xxx.u56
firmware/io6prom.img
firmware/ip27prom-6.11.img
firmware/ip27prom.img
firmware/ip32prom.image
firmware/ip35prom.img
firmware/mmscfw.bin
sbin/stand/ide.IP30
sbin/stand/ide.IP32
sbin/stand/sash.ARCS
sbin/stand/sash64
sbin/stand/symmon.IP30
sbin/stand/symmon.IP32
sn2/snprom-10.54-70399/boot/efi/efi/sgi/snprom/shub1snprom.bin
sn2/snprom-10.54-70399/boot/efi/efi/sgi/snprom/shub2snprom.bin
```

What is held (each remaining gap is a question in questions/README.md):

- `IP27/unix` and `IP30/unix` are linked kernels with symbols and line tables. They carry every driver,
  including the Bridge, XBridge, PIC and TIOCP register accessors, Hub, Xbow and IOC3 code (IP27) and the HEART
  code (IP30). Each is one build, so a branch for another chip in it is code the build carries, not proof that
  machine uses it.
- Every `usr/cpu/sysgen/IPxxboot/` object and archive of the four builds (IP27 292 files, IP30 274, IP32 230,
  IP35 353), including the chip driver objects (`pic.o`, `pcibr.o`, `xbow.o`, `hubspc.o`, `ioc3.o`, `ioc4.o`,
  `l1.o`, and so on).
- More kernels (all ELF with symbols and line tables). Linked kernels: `IP35/unix` (6.5.30, sha256
  `412a1aae553a348376bc30cacbaf65044de1745d30222f02ec5f88297dcb1dfa`) and, for 6.5.22, `6.5.22/unix.IP27`
  (`40e3f624...`), `6.5.22/unix.IP30` (`e913b702...`) and `6.5.22/unix.IP35` (`87563dbc...`). Installation-disc
  kernels from the miniroot: `6.5.22/miniroot/unix.IP19` (`07f6a18e...`), `unix.IP20` (`03bc26e0...`), `unix.IP21`
  (`b522f5aa...`), `unix.IP22` (`d813d1a5...`), `unix.IP25` (`97940413...`), `unix.IP26` (`01315309...`),
  `unix.IP28` (`ddf8728b...`) and `unix.IP32` (`d83f181a...`), and for 6.5.30 `6.5.30/miniroot/unix.IP27` (`cbdb02ea...`) and
  `unix.IP35` (`8404e226...`), and for 6.5.21 `6.5.21/miniroot/unix.IP27` (`e86f69cc...`, from the 6.5.21 installation
  disc). They differ from the linked kernels of the same board, so cite the path with the hash. The 6.5-base `IP22boot`
  and `IP28boot` `kernel.o` objects (`633902b9...`, `58fb61f6...`) are in the root under `6.5-base/`.
  The root holds no linked IP19, IP20, IP21, IP22, IP25, IP26, IP28 or IP32 kernel.
- PROMs: IP27, IP30, IP32 and IP35 CPU PROMs and the I/O-board PROM (`io6prom.img`), all in `firmware/`, with
  `ip27prom.img` the 6.156 build from 6.5.30 and `ip27prom-6.11.img` the 6.11 build (29 April 1998) from the 6.5
  base media (sha256 `2247a76e51d9dff359315974b25c6ba9daabdc8745caadf7756836a23072fdfe`). The
  IP35 and IP27 images are promgen64 containers; `retools/tools/prom/promkit unpack` unpacks them (checksum verified).
- Diagnostics and loaders in `sbin/stand/`: `ide` for IP30 and IP32, `symmon` for IP30 and IP32, `sash`.
  No `ide` for IP27 or IP35.
- The SN2 PROMs of snprom 10.54 (build 70399), `shub1snprom.bin` (SAL 5.04) and `shub2snprom.bin` (SAL 1.54), under
  `sn2/snprom-10.54-70399/boot/efi/efi/sgi/snprom/`; sizes and hashes are in the [SN2 table](#sn2-firmware-and-kernels).
  The shared reference root holds only these two of that table's files, pinned by the manifest rather than `SHA256SUMS`.
- System-controller firmware `l1.bin`, `l2.bin` and `mmscfw.bin` are listed on the media; only `mmscfw.bin` is a file here.
- The R3000 Indigo (IP12) build, from the IRIX 5.3 install image (sha256 `a194caea…`): `IP12/unix.IP12` is the linked
  kernel from the miniroot, `IP12/stand/sash.IP12` and `IP12/stand/fx.IP12` are standalone programs from the image's
  standalone archive. The 115 files of `IP12/usr/cpu/sysgen/IP12boot/` come from the `eoe1` subsystem's unix image:
  kernel objects, archives and `bwhen.h`. Their archive members are not unpacked. The inventory config excludes the
  `*stubs.a` archives and `gfx.o`, `gfxs.a`, `rrm.o` and `tport.a`, so those are held but not pinned or graded.
- PROMs for IP12, all in `firmware/`: `ip12prom.070-8088-xxx.bin` (4.0.1 Rev C, Indigo) and its byte-swapped
  `.u56` dump; `ip12prom.070-8088-002.u56` (4.0.1 Rev D, the swapped dump of the 070-8088-002 file) and
  `ip12prom.070-8088-002.bin`, the same image swapped back; `ip12prom.070-8086-002.bin` (4.0.1 Rev C, 4D/35 file).
  The `.bin` files are the usable images; see [prom-images](../software/firmware/prom-images.md) for their checksums.

## How the tree is filled

Copy each build's whole `usr/cpu/sysgen/IPxxboot/` directory (the three installation overlay discs hold the
files; later discs add a few objects to the same directories) into `root/IPxx/usr/cpu/sysgen/IPxxboot/`; copy
`usr/cpu/firmware/*` into `root/firmware/` and `sbin/stand/*` into `root/sbin/stand/`; put the linked kernels
`unix` for IP27, IP30 and IP35 at `root/IP27/unix`, `root/IP30/unix` and `root/IP35/unix`; the other kernels sit at the paths in the `files` block. Then unpack every archive below into `ARCHIVE_members/` beside it and link each member into `root/IPxx/members/`
(retools no longer ships a script for this).

```archives
root/IP27/usr/cpu/sysgen/IP27boot/acl.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/aclstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/asidbg.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/autofs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/autofsstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/bsd.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/cachefs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/cachefsstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/capability.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/cellstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/cfsstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/compression.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/cpr.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/cprstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/crypto.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/cryptostubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/cxfsstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/dhardlocks.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/disp.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/disp_idbg.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/dmi.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/dmistubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/dms.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/ds.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/eag.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/efs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/efsstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/failoverstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/fcadp.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/fd.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/fddi.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/fifofs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/frsstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/fru.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/gfxs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/graph.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/grio.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/grio2.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/grio2cellstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/grio2stubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/griostubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/gsnstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/hardlocks.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/hardlocks_statistics.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/hwgfs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/idbgstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/if_clstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/io.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/ipv6.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/ipv6stubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/jlimits.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/jlimitsstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/kdsp.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/keyboard.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/kmem.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/kmem_debug.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/kona.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/ksync.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/ksync_metered.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/ksync_named.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/ksync_statistics.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/llc2.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/lofs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/lofsstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/macstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/mgras.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/mgvstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/mouse.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/namefs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/nfs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/nfs3.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/nfsidbg.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/nfsstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/nlmstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/nolocks.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/noncell.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/numa.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/numa_idbg.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/numaidbgstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/odysseystubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/oncrpc.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/oncrpcidbg.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/oplockstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/os.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/partitionstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/pciiostubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/pgrpidbg.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/pipefs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/prfstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/proc.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/procidbg.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/ptc.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/qlfc.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/qlfcstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/rad1pci.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/rand.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/sat.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/satstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/sduart.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/sesmgrstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/sessionidbg.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/sgi.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/snfs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/snif.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/socket.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/spec_idbg.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/specfs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/stp.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/stpstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/stream.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/suser.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/tpisocket.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/tport.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/tportpckbd.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/tsv.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/udf.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/udfstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/uds.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/umfs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/umfsstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/vgastubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/vmidbg.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/xfs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/xfsdmapi.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/xfsdmapistubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/xfsquotas.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/xfsquotasstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/xfsrt.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/xfsrtstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/xfsstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/xlv.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/xlv_plex.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/xpcstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/xpmemstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/xtimer.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/xvm.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/xvmcellstubs.a root/IP27/members
root/IP27/usr/cpu/sysgen/IP27boot/xvmstubs.a root/IP27/members
root/IP30/usr/cpu/sysgen/IP30boot/acl.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/aclstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/asidbg.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/autofs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/autofsstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/bsd.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/cachefs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/cachefsstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/capability.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/cellstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/cfsstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/compression.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/cpr.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/cprstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/crypto.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/cryptostubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/cxfsstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/dhardlocks.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/disp.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/disp_idbg.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/dmi.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/dmistubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/dms.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/ds.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/eag.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/efs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/efsstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/failoverstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/fcadp.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/fd.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/fddi.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/fifofs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/fire.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/fireidbg.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/frsstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/gfxs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/graph.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/grio.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/grio2.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/grio2cellstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/grio2stubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/griostubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/hardlocks.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/hardlocks_statistics.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/hwgfs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/idbgstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/if_clstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/io.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/ipv6.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/ipv6stubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/jlimits.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/jlimitsstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/kdsp.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/keyboard.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/kmem.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/kmem_debug.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/ksync.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/ksync_metered.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/ksync_named.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/ksync_statistics.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/llc2.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/lofs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/lofsstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/macstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/mgras.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/mgvstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/mouse.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/namefs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/nfs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/nfs3.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/nfsidbg.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/nfsstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/nlmstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/nolocks.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/noncell.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/numa.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/odyssey.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/odysseystubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/oncrpc.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/oncrpcidbg.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/oplockstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/os.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/partitionstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/pciiostubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/pgrpidbg.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/pipefs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/prfstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/proc.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/procidbg.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/ptc.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/qlfc.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/qlfcstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/rand.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/sat.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/satstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/sduart.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/sesmgrstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/sessionidbg.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/sgi.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/snfs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/snif.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/socket.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/spec_idbg.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/specfs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/stp.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/stpstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/stream.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/suser.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/tpisocket.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/tport.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/tportpckbd.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/tsv.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/udf.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/udfstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/uds.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/umfs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/umfsstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/vgastubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/vmidbg.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/xfs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/xfsdmapi.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/xfsdmapistubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/xfsquotas.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/xfsquotasstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/xfsrt.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/xfsrtstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/xfsstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/xlv.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/xlv_plex.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/xpcstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/xpmemstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/xtimer.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/xvm.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/xvmcellstubs.a root/IP30/members
root/IP30/usr/cpu/sysgen/IP30boot/xvmstubs.a root/IP30/members
root/IP32/usr/cpu/sysgen/IP32boot/acl.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/aclstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/adphim.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/asidbg.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/autofs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/autofsstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/bsd.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/cachefs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/cachefsstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/capability.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/cellstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/compression.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/cpr.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/cprstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/crime.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/crypto.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/cryptostubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/dhardlocks.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/disp.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/disp_idbg.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/dmi.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/dmistubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/dms.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/ds.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/efs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/efsstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/failoverstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/fd.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/fddi.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/fifofs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/fire.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/fireidbg.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/frsstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/gfxs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/graph.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/grio.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/grio2.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/grio2cellstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/grio2stubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/griostubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/hwgfs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/idbgstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/if_clstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/io.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/ipv6.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/ipv6stubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/jlimits.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/jlimitsstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/kdsp.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/keyboard.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/kitchenstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/kmem.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/kmem_debug.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/ksync.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/ksync_metered.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/ksync_named.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/ksync_statistics.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/llc2.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/lofs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/lofsstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/macstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/mgvstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/mouse.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/namefs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/nfs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/nfs3.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/nfsidbg.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/nfsstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/nlmstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/nolocks.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/noncell.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/numa.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/odysseystubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/oncrpc.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/oncrpcidbg.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/oplockstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/os.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/partitionstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/pciiostubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/pgrpidbg.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/pipefs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/proc.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/procidbg.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/ptc.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/qlfc.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/qlfcstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/rand.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/sat.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/satstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/sduart.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/sesmgrstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/sessionidbg.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/sgi.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/snfs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/snif.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/socket.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/spec_idbg.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/specfs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/stream.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/suser.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/tpisocket.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/tport.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/tportpckbd.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/tsv.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/udf.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/udfstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/uds.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/umfs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/umfsstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/vgastubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/vmidbg.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/xfs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/xfsdmapi.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/xfsdmapistubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/xfsquotas.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/xfsquotasstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/xfsrt.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/xfsrtstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/xfsstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/xlv.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/xlv_plex.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/xpmemstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/xvm.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/xvmcellstubs.a root/IP32/members
root/IP32/usr/cpu/sysgen/IP32boot/xvmstubs.a root/IP32/members
root/IP35/usr/cpu/sysgen/IP35boot/acl.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/aclstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/asidbg.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/atmstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/autofs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/autofsstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/bpqueuestubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/bsd.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/cachefs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/cachefsstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/capability.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/cellstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/cfsstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/compression.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/cpr.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/cprstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/crimestubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/crypto.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/cryptostubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/cxfsstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/devicestubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/dfsstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/dhardlocks.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/disp.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/disp_idbg.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/dmi.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/dmistubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/dms.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/dnstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/ds.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/eag.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/efs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/efsstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/failoverstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/fcadp.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/fd.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/fddi.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/fifofs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/fire.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/fireidbg.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/frsstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/fru.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/frustubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/gfxs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/gfxstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/gr2stubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/graph.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/grio.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/grio2.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/grio2cellstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/grio2stubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/griostubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/hardlocks.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/hardlocks_statistics.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/hwgfs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/idbgstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/if_clstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/io.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/ipv6.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/ipv6stubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/jlimits.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/jlimitsstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/jtagio.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/kaiostubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/kdsp.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/keyboard.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/klistiostubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/kmem.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/kmem_debug.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/kona.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/ksync.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/ksync_metered.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/ksync_named.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/ksync_statistics.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/llc2.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/lockdstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/lofs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/lofsstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/macstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/mgrasstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/mgvstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/mouse.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/namefs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/nfs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/nfs3.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/nfsidbg.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/nfsstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/ng1stubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/nlmstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/nolocks.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/noncell.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/numa.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/numa_idbg.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/numaidbgstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/odyssey.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/odysseystubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/oncrpc.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/oncrpcidbg.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/oplockstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/os.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/partitionstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/pciiostubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/pgrpidbg.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/pipefs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/pipefsstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/postwaitstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/prfstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/proc.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/procidbg.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/ptc.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/pts.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/qlfc.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/qlfcstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/quotasstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/rand.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/sat.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/satstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/sduart.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/sesmgrstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/sessionidbg.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/sgi.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/snfs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/snif.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/socket.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/spec_idbg.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/specfs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/stp.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/stpstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/stream.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/suser.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/swipestubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/tpisocket.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/tpisocketstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/tport.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/tportpckbd.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/tportstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/tsv.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/udf.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/udfstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/uds.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/umfs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/umfsstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/uncstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/usb.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/usbidbg.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/usbidbgstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/vga.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/vgastubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/vidstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/vmestubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/vmidbg.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/xfs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/xfsdmapi.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/xfsdmapistubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/xfsquotas.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/xfsquotasstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/xfsrt.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/xfsrtstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/xfsstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/xlv.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/xlv_plex.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/xlvplexstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/xlvstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/xpcstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/xpmemstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/xtimer.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/xvm.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/xvmcellstubs.a root/IP35/members
root/IP35/usr/cpu/sysgen/IP35boot/xvmstubs.a root/IP35/members
```

```links
```

## SN2 firmware and kernels

Proprietary Altix firmware images and an Altix kernel, read by the SN2 firmware pages
([software/firmware/snprom](../software/firmware/snprom/README.md)). Not IRIX files, listed here because this is the
repository's list of binaries it reads. They are copied into `root/sn2/`, one directory per package, keeping the package
layout; never committed. Each package directory is named for the vendor's package name, version and build number as
extracted; the name of the container file each was extracted from was not recorded here. `root/sn2/SHA256SUMS` pins the bytes.

| File under `root/sn2/` | Package | Size (bytes) | sha256 |
|---|---|---|---|
| `snprom-4.43-44607/boot/efi/snprom.bin` | snprom 4.43 build 44607 | 6291456 | `035274812b5065bde3f1b3227a23c05637d8a13f7cab7736ddde4718d46f02eb` |
| `snprom-10.40-62478/boot/efi/efi/sgi/snprom/shub1snprom.bin` | snprom 10.40 build 62478 | 6291456 | `26170cc83c3db243601da8f55610bcdd6bb408136c3b3d19b7c4823e491b9a06` |
| `snprom-10.40-62478/boot/efi/efi/sgi/snprom/shub2snprom.bin` | snprom 10.40 build 62478 | 12582912 | `1c8144e3d318f71a7633dddc268c3ebd0f64febb87c2f234a9a917df0673dd77` |
| `snprom-10.11-52277/boot/efi/efi/sgi/ip65prom.bin` | snprom 10.11 build 52277 | 12582912 | `372e74f7201d35e56ef871c330ccbd66fda9f921376ae5dd3045cf4ae6319199` |
| `snprom-3.32-30085/boot/efi/snprom.bin` | snprom 3.32 build 30085 | 6291456 | `cce7adf38c0bb5b50d7c48c571fa4194f5b714d5c46e0e6519b2a64b2b34e0d6` |
| `snprom-4.20-40503/boot/efi/snprom.bin` | snprom 4.20 build 40503 | 6291456 | `0fdd129ecc2efdcfb875c873d67c9e18e57bc75b4500d6c1e72a1d9ca8dfa866` |
| `snprom-10.54-70399/boot/efi/efi/sgi/snprom/shub1snprom.bin` | snprom 10.54 build 70399 | 6291456 | `51ccf9ad830b85ee6c88d6d73d2512322a86454e63db51c57454679283a34617` |
| `snprom-10.54-70399/boot/efi/efi/sgi/snprom/shub2snprom.bin` | snprom 10.54 build 70399 | 12582912 | `3ea833181fda8968a5297043f2260d2fc255983ecca1d418292ee008b5e2c793` |
| `snprom-10.54-70399/boot/efi/efi/sgi/snprom/README.snprom` | snprom 10.54 build 70399, SGI's package note | 6112 | `00f0a21d82c4b3a392043b52ec77d357c84ed74bfc0eb1cf5cb76c552571bcb0` |
| `kernel-sn2-2.6.5-7.244/boot/vmlinuz-2.6.5-7.244-sn2` | SLES 9 SP3 SN2 kernel 2.6.5-7.244 (gzip-compressed vmlinux) | 3559796 | `39131bd96291fa395389c5c280b99f33a1a9d7599f1e9871fb1b812d0b51803a` |
| `kernel-sn2-2.6.5-7.244/boot/System.map-2.6.5-7.244-sn2` | same | 918159 | `ede6ed582ac6ee3e28e39cceb002b3cb63fa463d0de0cde91aca9ad648123fd8` |
| `kernel-sn2-2.6.5-7.244/boot/config-2.6.5-7.244-sn2` | same | 46258 | `ccafef299a48c8ec7be64923f9144c8b006c930d9c1f65d34c5d5d90fda30290` |
| `kernel-2.4.21-sgi300r3/boot/System.map-2.4.21-sgi300r3` | SGI Altix 2.4.21 kernel `2.4.21-sgi300r3` (symbol map only) | 980666 | `fab6f81ab66e3bd73159994573c6c488f69c741bafa2578ebffcd7a4c23e02ad` |

`root/sn2/prism-t2/` also exists: a community Linux build for IA-64 with its own `SHA256SUMS`, carrying no SGI firmware
([references/sn2-holdings.md](sn2-holdings.md)). It is not listed above.

The tooling to read the images is the `ia64-linux-gnu-objdump`, `-readelf` and `-nm` in the retools container image
(`retools/tools/re-run ia64-linux-gnu-objdump ...`; a raw flash image is read with `-b binary -m ia64 --adjust-vma=`
the address the file is mapped at). The images contain gzip-compressed IA-64 ELF components (`gzip -dc` after the
FIT gives their offsets; see the firmware page).
