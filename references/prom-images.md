# SGI MIPS PROM images we hold

Inventory of the SGI MIPS workstation and server PROM images we hold, one row per image, each identified by its sha256.
The images stay on local storage and are never redistributed; this page gives only the checksum, size, banner version and
whether a boot capture is held.

| IP board | Machine | Part number or variant | Version | Size (bytes) | sha256 | Boot capture held |
|---|---|---|---|---|---|---|
| IP6 | 4D20 | BE | 4D1-3.1 Rev C, Jan 10 1989 | 524288 | `1074f41692979c3b1ccd26b948ff64033a41eb5125b804af7ac7827c5db58db0` | yes |
| IP12 | 4D35 | 070-8086-002 | 4.0.1 Rev C GR1/GR2/LG1, Feb 14 1992 (the first 256 KiB is the PROM, the rest mostly erased) | 524288 | `5fdc6b65cf60b2003b7df20cd85a6c90175fe10da68afa9fcaaf7b0a89ef6659` | no |
| IP12 | Indigo | 070-8088-xxx | 4.0.1 Rev C LG1/GR2, Jul 9 1992 | 262144 | `00b9565112db09e5d5d8a9592152bdf5bd9207dcc1986dc807e0d3b802754c01` | no |
| IP12 | Indigo | 070-8088-xxx (16-bit byte-swapped `.u56` dump of the row above) | 4.0.1 Rev C LG1/GR2, Jul 9 1992 | 262144 | `5752bcaf7d66776acc87728ee7cf4669e284b0a12f3535451ddddcf73dc18224` | no |
| IP12 | Indigo | 070-8088-002 (the file name; the source's own version note calls it 070-0800-002; byte-swapped `.u56` dump; the usable image is the swap, sha256 `3d1abc6a2f82bea43948b62d0b7c9b38834a1c1b2c0869e60f47f50e40bda294`) | 4.0.1 Rev D LG1/GR2, Mar 24 1992 (banner date, four months before Rev C's) | 262144 | `5c758f4b89dbe5607915c869363af9a231f1a2f4d99baeee7f7fd32739d1d3d0` | no |
| IP15 | 4D420 | 070-040x-008 | 4.0 IP5/IP7/IP9 OPT, Apr 26 1991 | 131072 | `49036d7d12b022494721b2666a6443306e4610946794043b2b35037d1df84010` | yes |
| IP17 | Crimson | 070-081x-005 | 4.0.3 Rev, Apr 30 1992 | 524288 | `46217a1c9a73f3e5eaec7eb955945ba4f5634c329e50063a7a08ddfa77d4ba33` | yes |
| IP20 | Indigo | 070-8116-004.BE | 4.0.5D Rev A, Aug 19 1992 | 524288 | `e6e1f1ed90d5979ef5829f823c2a4ff65ea24c3273a2b065a8b71abeba97f82f` | no |
| IP20 | Indigo | 070-8116-005-BE | 4.0.5G Rev B, Nov 10 1992 | 524288 | `ae35c0971b594c9f028f79e2fd97bf45fbf170697b334d2ca8a4f46349d939bd` | no |
| IP22 | Indigo2 | 070-8127-002 | 5.1 Rev B, Sep 16 1993 (BE) | 524288 | `be6b22c3b90adf6eebc18da11ce49e59292eeab35b694c6e8bd75ef485a40241` | yes |
| IP22 | Indigo2 | 070-1367-012 | 5.3 Rev E, Jan 29 1996 (BE) | 524288 | `7b3eb33889bcc40c3dadc7093c06d3e221b6e2a5073acc556f62932b08b6cd8a` | no |
| IP24 | Indy | 070-9101-007 | 5.0 Rev B6, Sep 28 1994 | 524288 | `ea6800820dddf98e4bdfc3b9d15d7e44e801cc10aebed2774d42171970a471ba` | no |
| IP24 | Indy | 070-9101-011 | 5.3 Rev B10 R4X00/R5000, Feb 12 1996 | 524288 | `333a0b2e39bb828a28a758b6f633ae7290030129dc747297a1be68dc317b86ae` | no |
| IP24 | Indy | indy-5.3.d7ffc8e1adf5 | 5.3 Rev B10, Feb 12 1996 (16-bit byte-swapped dump of the 070-9101-011 image) | 524288 | `d7ffc8e1adf53650672c65c871295fc45a55e6a0823ffe2e28b2aaa541c3e515` | no |
| IP26 | Indigo2 | 070-1361-003 | 6.0.1 Rev A, Dec 9 1994 | 524288 | `a7d146a3741e96c9c251605af53976864fae7878c4f4b20cc9f1089e4d4eb461` | yes |
| IP26 | Indigo2 | 070-1361-004 | 6.0.1 Rev A, Dec 23 1994 | 524288 | `78693b05d31fea43876c19e8d399a4832d329bbb1dc1ce88b4ef169128388e40` | yes |
| IP28 | Indigo2 | 070-1477-001 | 6.2 Rev A, Jun 10 1996 | 524288 | `272fe7de651977c9cfe6cdf36cf0da4147c2ef3bff17b09303c017c40a624970` | yes |
| IP28 | Indigo2 | 070-1477-002 | 6.2 Rev A, Aug 26 1996 | 524288 | `a2c1cf6a8fcfe8e0bb8a82c77a0f3e4cb9b640fa995ee8a957069c993ede9246` | no |
| IP30 | Octane | rev4.9 | 6.5 Rev 4.9, May 22 2003 | 1048576 | `a704e0a2d236e9c4ea4ce9752e974c4284135a7186226c6bd973e782238cf66c` | no |
| IP32 | O2 | IP32PROM-v2.3 (FTP) | 2.3, Fri Sep 20 18:59:33 PDT 1996 | 418560 | `32f131cdd7600d1d80a5a71a7db1af943da1cc1c5fd70e17e6fe830fe0a95b17` | unknown |
| IP32 | O2 | ip32prom.image | 3.3, Thu Nov 21 17:27:07 PST 1996 | 428800 | `c3fc77b9529ddd248d17b118f09047eae939d8e3b7f805fd9254f58a24c5ccf4` | unknown |
| IP32 | O2 | ip32prom.image | 4.0, Fri Dec 27 16:55:51 PST 1996 | 428800 | `c3c51b04ed945fa4a1f34faf6230ca3e5f66b04079fd5a39311395ae7e3d00a9` | unknown |
| IP32 | O2 | ip32prom.image | 4.3, Mon Jul 28 17:27:40 PDT 1997 | 427264 | `22dc8fdc91a98425dfec0732c7bd3fe26ffb77c728d79f4ba9b2250d39be9645` | unknown |
| IP32 | O2 | ip32prom.image | 4.4, Wed Oct 15 16:52:13 PDT 1997 | 427776 | `9bed3d4c334f3d807913ac26364b5093ecbeec7e4f7a2969b64165fd185f26b9` | unknown |
| IP32 | O2 | ip32prom.image | 4.7, Thu Feb 12 10:08:42 PST 1998 | 428288 | `9b4f5af21945ddb72da1b6a375f29e2905470ce8c6c0fba298c18212c0563f49` | unknown |
| IP32 | O2 | ip32prom.image | 4.8, Thu Apr  9 15:41:48 PDT 1998 | 428800 | `820585bed598df75dc2a1dda887b5cd336c560f0575aa065a7cdbc2edbccfab8` | unknown |
| IP32 | O2 | ip32prom.image | 4.9, Thu Jun 11 10:34:22 PDT 1998 | 428800 | `731cdbcd95b782df792d73f2dc5eacaeabcf4c6ae85909400fec26221177f91a` | unknown |
| IP32 | O2 | ip32prom.image | 4.10, Tue Sep  8 15:02:57 PDT 1998 | 429312 | `8501e017092108330af279d7c144a0178de1c26e9de4a0a890a0c6ec0abdd755` | unknown |
| IP32 | O2 | ip32prom.image | 4.11, Sun Dec 13 16:58:58 PST 1998 | 429312 | `b6b8d1673e2bd4b1c042d3d2577d71243173f4bf01f038cd7379f706f7f7fa95` | unknown |
| IP32 | O2 | ip32prom.image | 4.11, Tue Dec 15 11:47:20 PST 1998 | 429312 | `87f6d338add12bc345a02a60e372b30ce8b81ea530b06db54f6df54a0c0865fa` | unknown |
| IP32 | O2 | ip32prom.image | 4.12, Fri Feb 26 12:29:17 PST 1999 | 429312 | `56656946fe8478fbdf2e6d111324b88c7ce52b099224593e4d75855f4a99710b` | unknown |
| IP32 | O2 | ip32prom.image | 4.13, Tue May 25 14:39:15 PDT 1999 | 430848 | `572dd9788cd1e9c8a6ee4b26b1f92e3b172b90350795d143aa68a5b6983a2dcc` | unknown |
| IP32 | O2 | ip32prom.image | 4.14, Wed May 17 15:09:10 PDT 2000 | 431872 | `73ba3dbf370e622402fbeaf8b0e2072bc12cdfff25fa36da2ef3103e87a0af30` | unknown |
| IP32 | O2 | ip32prom.image | 4.15, Wed Dec  6 14:20:16 CET 2000 | 431872 | `b701ebae8c1f7a7626ec066e2f00ed6e98d4c44e560e2a9b08dc5db6cfad4122` | unknown |
| IP32 | O2 | ip32prom.image | 4.16, Mon May 14 16:46:07 PDT 2001 | 431872 | `eb4bcfdee4d21cc7ec275809971aa0ffb6072085125c69f4dbbe14fc6d882dff` | unknown |
| IP32 | O2 | ip32prom.image | 4.17, Wed Jan 30 09:30:17 PST 2002 | 431872 | `2091644bac5219a83d3f1e51d2279af6ea015db79ecf7036861758e6b0a79984` | unknown |
| IP32 | O2 | ip32prom.image | 4.18, Tue Oct 22 10:58:00 PDT 2002 | 431872 | `11230c353cb14fcc50ede286df228e169e32fc9e5a2206276ae29c259fafb23c` | unknown |
| IP32 | O2 | rev4.18 | 4.18 (no date in banner) | 524288 | `a60e19b6d0a1bd807a75383f90d088a2a0b73cf892a72f19f2e897d9c31979f0` | no |

## Held images not in the table above

A reconciliation of the firmware directories we hold against the table (2026-12-09, by sha256). The first group is in `root/firmware/` (the files the platform pages read); the second is in the document library's Challenge firmware directory, copied from SGI's IO4 PROM patch files. None is redistributed.

| Image | Size (bytes) | Version or banner | sha256 |
|---|---|---|---|
| `IP30prom.bin` (Octane) | 879312 | banners "SGI Version 6.5 Rev 4.9 IP30 Jan 20, 2004" and "6.5 Rev 4.17 IP30 Jan 20, 2004" in one file; not the 6.5 Rev 4.9 May 22 2003 image of the table | `ee4722ca6f9b821ffadf156346c4d69bf5be71fc4b911cee75e36a1f51a49972` |
| `ip27prom.img` (Origin 200 and 2000, IP27) | 912848 | SGI Version 6.156, built 11:27:56 AM Nov 18, 2003 | `0dbd5d5f7027e380383ce81523e1f614d58343ca82e07ec48bb4740b287eba0e` |
| `ip35prom.img` (Origin 300 and 350, Fuel, Tezro, IP35) | 1480360 | SGI Version 6.210, built 02:33:51 PM Aug 26, 2004 | `d74b4b7ef9c11c66692019db9af698104595be7a0573a86feae8a83441921318` |
| `io6prom.img` (Origin 2000 base I/O board) | 365328 | SGI Version 6.156, built 11:26:28 AM Nov 18, 2003 (string in the unpacked segment) | `024d2f28b526933e8f00d964fefdfcd9b0e873d504a43d9307099579e2b59ae9` |
| `mmscfw.bin` | 1023075 | strings "MMSC:" and "MMSC election"; version not read | `6c3db7ffd7fb4cc43ed02146f0c5bea0e85338def2530689c9990f877f2ddedc` |
| `io4prom-1.09reva.bin` (Challenge, Onyx and Power Challenge IO4 bundle) | 369752 | CPU monitor 1.09 (IP19) | `248cfc68422fbd9b41d41e10c1ce6e3f0b4dae941f2ba0d26fac13c484654490` |
| `io4prom-1.11reva.bin` | 381048 | monitor 1.11 (IP19) | `53f19c35205b7b1b81df2bc4e12b81da2c77f4232800ddbf18b170b328ca502b` |
| `io4prom-1.15reva.bin` | 386152 | monitor 1.15 (IP19) | `e07b482e3324b6f4b2f8effbe14f88806629a42f93a4f55aa99de19b6b0d13a2` |
| `io4prom-1.17reva.bin` | 386488 | monitor 1.17 (IP19) | `4b068858800d102cb5ab39dd676733fd1222ef513fb6c6796ef1eb7d628a46ea` |
| `io4prom-1.17reva-19940328.bin` | 386488 | monitor 1.17, March 1994 build (IP19) | `037b11747d9dca557c9e2cd1c4df2f13e3fac62d54e65713aa9eb58e57aa4247` |
| `io4prom-1.18reva.bin` | 386488 | monitor 1.18 (IP19) | `1d5986809203bab17b97ee8968789112b3dd5ff721d612b4a2cd554e744b34db` |
| `io4prom-1.0reva.bin` | 696768 | monitor 3.11 (IP19 and IP21) | `10d24938b7fcd7f62c4b1fa413781719fc6b4694aacc30653235024bb0d8ef27` |
| `io4prom-1.0reva-19940927.bin` | 697424 | monitor 3.13 (IP19 and IP21) | `cf61738815e8ca2a6ab4774250b0b6fd586fc276f93a734e5927ed5f6019bcd5` |
| `io4prom-1.0reva-19941029.bin` | 697410 | monitor 3.14 (IP19 and IP21) | `a639d23e2e1744edb054646c890a63b92965b1204ffb60bc1e2b68344ed895db` |
| `io4prom-1.0reva-19950412.bin` | 702958 | monitor 3.17 (IP19 and IP21) | `31c657b40aa15e3f684d38a3b56307e51907cf7f265a666a6bcf4d01ae0d1aca` |
| `io4prom-2.1reva-19960221.bin` | 1029914 | monitor 4.19 (IP19, IP21 and IP25) | `935cda249801d3668b6910a526b94d4c50987a51298d5f31c5416365b62e02cf` |
| `io4prom-2.1reva-19981125.bin` | 1012308 | monitor 4.21n98 (IP19, IP21 and IP25) | `bc9e654a8c05351d44e0ddb38aa35d42a4de5748c5627137213c5c49ad09254f` |
| `io4prom-4.21-SG0001591.bin` (with its flash tool `flashio-SG0001591`, 25364 bytes, sha256 `771eeab0e87ae1d58678285238dba05a7500c178f529f045860b0989123910be`) | 1035936 | monitor 4.21 (IP19, IP21 and IP25) | `7019deaeacfe5476ffb5e80c50181bb4590c39793de2fc722994ccca83d5a4f1` |
| `io4prom-1.0-graphics-re2-prom.bin` | 211936 | a graphics-related image inside the IO4 patch; not read | `f94b68cfec6731444ce900794e1a732931c062d05c789f3b0a3c09170abea164` |

Boot banner on an Origin 200 run from the 6.5.30 media image: the CPU PROM's version string is "SGI Version 6.156  built 11:27:56 AM Nov 18, 2003" (two spaces
before "built"), at payload offset `0x6ae58` (`0x1fc6ae58`); the IRIX 6.5-base image's CPU PROM reads "SGI Version 6.11  built 03:19:48 PM Apr 29, 1998" (offset `0xcd2f8`, `0x1fccd2f8`). Both strings
were read from the images (established). Whether the banner is printed before a console is found, and so reaches a given serial port, depends on console
selection ([prom-console-selection.md](../platforms/ip27/prom-console-selection.md)).

The monitor labels come from the names of the segments cut from each bundle (the library keeps them beside the bundle), not from a banner read for this table. These are the second-stage monitors that [the Everest PROM page](../platforms/everest/prom-software.md) reads; the CPU boards' own reset PROMs (IP19, IP21, IP25) are not held. No IP19, IP21 or IP25 reset PROM and no graphics-board PROM beyond the last row was found in the directories reconciled here, and the Mips Jazz NT boot ROM files in the library (`NTPROM.RAW` and a patched copy, 262144 bytes each) are not SGI images.

Notes:

- **Publication dates.** The earliest public source, URL and date of the IP12 and IP20 images are not established. The held copies came from community firmware mirrors and ROM-set archives retrieved in 2026, and the mirror file dates are mirror times, not publication dates; no SGI ftp path and no dated Usenet post naming the files was found. A dated post or an archive listing that names the part number would settle it.
- The `d7ffc8e1…` file is the 070-9101-011 image with every 16-bit pair swapped; swapping it back reproduces sha `333a0b2e…` byte for byte (checked 2026-11-22).
- The IP22 5.1 Rev B image (`be6b22c3…`) circulates both as 070-8127-002 and, in one public ROM-set archive, under the file name `ip22prom.070-1367-002.bin`; the bytes are the same. The IP22 5.3 Rev E image (`7b3eb338…`, part 070-1367-012) is a 2005 community dump of the part, and the same bytes sit in the same ROM set.
- IP32 rows with part `ip32prom.image` are the flash images shipped inside IRIX installation tools and patches (size is that of the shipped file, not the 512 KiB flash); the `rev4.18` row is a raw flash dump. Both 4.18 banners carry the same version number but are different files.
- IP12 rows: the service parts lists give 070-8088-003 the checksum 8653 and 070-8086-002 the checksum 49AF412. The 16-bit byte sum of the `070-8088-xxx` image (`00b95651...`) is `0x8653` and the 32-bit byte sum of the 512 KiB `070-8086-002` file is `0x049af412`, so the first is 070-8088-003 and the second matches its listed part ([board revisions](../platforms/ip12/board-revisions.md)).
- Files in `root/firmware/` for the IP12 rows, with their checksums: `ip12prom.070-8088-xxx.bin` (`00b95651…`), `ip12prom.070-8088-xxx.u56` (`5752bcaf…`, the swapped dump of the `.bin`), `ip12prom.070-8088-002.u56` (`5c758f4b…`), `ip12prom.070-8088-002.bin` (`3d1abc6a…`, the same image byte-swapped back from the `.u56`, derived here rather than a separate mirror file), and `ip12prom.070-8086-002.bin` (`5fdc6b65…`, 524288 bytes, from the 4D/35 mirror directory). The Rev C and Rev D images come from the Indigo mirror directory; the Rev D file is the `070-8088-002` file the source's version note lists as Rev D (`versions.txt`: 070-0800-002, Rev D, Mar 24 1992).
