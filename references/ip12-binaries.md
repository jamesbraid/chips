# R3000 Indigo (IP12): the binaries and headers read

What the [IP12 platform page](../platforms/ip12/README.md) and [PIC1 page](../devices/pic1/README.md) were read from. None is committed; each is identified by sha256.

| Item | Identity | sha256 |
|---|---|---|
| IRIX 5.3 install disc image (SGI disk label, EFS partition), the `dist/eoe1.sw` and `dist/eoe1.idb` pair, subsystem `eoe1.sw.unix` | disc, `eoe1.sw`, `eoe1.idb` | `a194caea63d280109c37d50be929c34a0f80a23c3e951c3cfa2af1315a0d8cad`, `070ab3b3447879f5c7e44fbe27430d9d2bc6db7d2983b096e2010e1ea7b45780`, `b2db306f94fb366a70fa6e07e55baa02e3924a312ddfaf05daf749271e5d344c` |
| IRIX 5.3 network-install tree `irix-5.3.tar.gz` (the tree whose `dist/eoe1.sw` and `dist/eoe1.idb` match the pair above; read for `dist/sa`, the zero-length `dist/mr`, `stand/sash.IP12`, `stand/fx.IP12` and the release notes) | gzip tar | `c1112273043468fe3a7cabf5748c55ff47cf298e52d323d98e4122b096960539`; `dist/sa` `54000d0d4004239b28054d59cf5c39229cd704d78cba303af48021f1cb96d757` |
| `usr/include/sys/IP12.h` | shipped header, cpu board defines for the R3000 Indigo | `beb33e5251627f22f3ae33e54439cc8308ab1b74ed4e25c112e57f3c09523078` |
| `usr/include/sys/IP12addrs.h` | shipped header, physical memory layout | `7bcc8d6f7f3ab46649629ba4a1bdcc1c6af26dcfb052d1a8861677ff7558023f` |
| `usr/cpu/sysgen/IP12boot/kernel.o` | linked kernel object, ECOFF, symbols present | `ca2ef95bbbdb07d1b93ee9170ffab38943192e6dccb506f750cf91d6ed0d19b9` |
| `usr/cpu/sysgen/IP12boot/io.a`, `gr1.a`, `gr2.a`, `lg1.a`, `hdsp.o`, `hpcplp.o`, `if_ec2.o`, `wd93.o` | driver archives and objects | `a99b37cc...32ce`, `43d7b34e...66d9`, `bbe461d4...8e68`, `49cdfc81...94d2`, `5c8067e4...fdd4`, `316c4e13...f83c`, `4c03fe4e...7b8a`, `2aac2320...12be` |
| `usr/cpu/sysgen/IP12boot/sduart.a` (member `zduart.o`), `keyboard.a`, `mouse.a`, `kbd.o`, `tportkbd.a` | serial, keyboard and mouse driver objects | `4a9dafbe...dca2e4cd`, `9d99c981...495871ed`, `c10f6629...b9d1a232`, `8183b69d...4f22e7c6`, `35261fb2...dd814c69` |
| `stand/ide` for the Indigo, `hw_field.ide` (package list: `ide.CPUBOARD=IP12+GFXBOARD=LIGHT+GFXBOARD=EXPRESS`) | stripped ECOFF diagnostics, 636048 bytes | `5979f1532c4e0de0208115ff47197f9023901c8a663e713ed4a3c2859323ff4c` |
| `stand/ide` for the Personal IRIS, `mg_field.ide` (`GFXBOARD=ECLIPSE+SERVER`) | stripped ECOFF diagnostics, 485744 bytes | `f75b7ca587a7c628d370b8e885f6b3f9f8dbece0c6705a15649828158bd36843` |

PROM images are in [../software/firmware/prom-images.md](../software/firmware/prom-images.md). A byte-swapped `.u56` dump is converted by swapping each pair of bytes (`b[0::2], b[1::2] = b[1::2], b[0::2]`); the swapped `070-8088-xxx.u56` equals the `.bin` of the same part byte for byte.

How the IRIX 5.3 files were taken from the disc. The `eoe1.sw` archive is a 13-byte header (`im001V530P00` and a zero byte) followed by one record per file with data: a 16-bit big-endian path length, the
path, then `cmpsize` bytes (the file's own size when the `.idb` gives `cmpsize(0)`), compress-format when `cmpsize` differs from `size`. Directories and symbolic links have no record. The ECOFF objects were read with a symbol-table
reader written for the purpose (external and local symbols from the symbolic header, relocations from the section headers); the disassembly used a standard MIPS decoder, not Ghidra, so the readings are cross-checked by hand only.

The records follow the archive's own order, which is not the `.idb` order, and a path can occur several times with different machine tags (the `stand/ide` diagnostics are four records under one path), so each record takes the next unused `.idb` entry of the same path. Read that way
the archive holds 2681 records and ends exactly at the end of the file. An independent re-extraction on 2026-11-23 reproduced every hash above (the disc, `eoe1.sw`, `eoe1.idb`, both headers, `kernel.o`, the eight driver files and both diagnostics); the same `eoe1.sw` and
`eoe1.idb` are also in the IRIX 5.3 network-install tree, with identical hashes. The `.idb` lists `hw_field.ide` as the 636048-byte record and `mg_field.ide` as the 485744-byte one.
