# L1 firmware images shipped with IRIX 6.5.12 to 6.5.30

Which L1 (system controller) firmware versions the IRIX installs and the two public patches carry, how the `l1.bin` container is laid out, and what each release's image contains in the way of the chunk transport and the Chimera brick labels. Version 1.48.1 from patch SG0007149 is the image the other L1 pages read in full.

Evidence. Every `usr/cpu/firmware/sysco/l1.bin` of IRIX 6.5.12 to 6.5.30 and of patches SG0005762 and SG0007149, searched by byte pattern and string (no decoding except for SG0007149's first image, see [../../../devices/l1/irouter-chunk-transport.md](../../../devices/l1/irouter-chunk-transport.md)). Versions are the literals following the "L1 booting %s" format in each image. Grades follow [AGENTS.md](../../../AGENTS.md).

## Container (established)

- The file starts with the magic `ESTFBINR`, then the load address `0xffe00000`, an end address and an entry word; the first image's data starts at file offset `0x68` and its entry word `0xffe00400` is at `0x6c`. In SG0007149 the magic recurs at file offsets `0`, `0xefdd0`, `0x1dfb5c`, `0x38c508`, `0x53d154`, `0x8e1250` and `0xa90dfc`: seven images.
- Five of the seven load at `0xffe00000` and are 68k/ColdFire code with the image labels `Base 1MB image`, `Fuel/PE/O300 1MB image`, `MIPS 2MB image`, `Legacy 2MB image` and `2MB image` (label string offsets in SG0007149 `0x79b38`, `0x169824`, `0x283536`, `0x435060`, `0x98938c`; the IRIX 6.5.30 file has the same five labels, the second also `Fuel/PE/O300 1MB image`). Each such image appears in two banks inside its range (the dispatch pattern repeats at a fixed offset: first image at `0x3571a` and `0xa571a`). The other two start at load address 0 and carry the labels `Legacy Linux L1 image` and `Linux L1 image`; they were not examined.
- Which image a given L1 hardware revision loads is **unknown**. The labels name a board class or flash size; they do not say which product runs which.

## Releases

| IRIX release | Version | Size in bytes | sha256 prefix | Images | Chunk compare | Chimera labels | Rackmount WS |
|---|---|---:|---|---:|---|---|---|
| 6.5.12 | 1.4.1 | 947,836 | `8a6b608cdd4b` | 1 | yes | no | no |
| 6.5.13 | 1.6.0 | 957,104 | `b69671ddfc24` | 1 | yes | no | no |
| 6.5.14 | 1.8.0 or 1.8.1 | 954,016 | `e94bee926c0a` | 1 | yes | no | no |
| 6.5.15 | 1.10.0 or 1.10.1 | 972,844 | `5929d259064c` | 1 | yes | no | no |
| 6.5.16 | 1.12.3 | 2,564,616 | `7579eea4f23f` | 2 | yes | no | no |
| 6.5.17 | 1.14.1 | 2,618,232 | `bb4b3fc7b394` | 2 | yes | no | no |
| 6.5.18 | 1.16.0 | 2,627,188 | `496d9a1ec82d` | 2 | yes | no | no |
| 6.5.19 | 1.18.3 | 2,668,016 | `9b9fbe440979` | 2 | yes | yes | no |
| 6.5.20 | 1.20.6 | 2,752,144 | `adc39a287c52` | 2 | yes | yes | no |
| 6.5.21 | 1.22.2 | 2,766,272 | `d5aaba306f71` | 2 | yes | yes | yes |
| 6.5.22 | 1.24.8 | 3,723,916 | `5b90997945da` | 3 | yes | yes | yes |
| 6.5.23 | 1.26.5 | 3,763,312 | `15fe4284aa15` | 3 | yes | yes | yes |
| 6.5.24 | 1.28.3 | 3,759,416 | `12e1052718a3` | 3 | yes | yes | yes |
| 6.5.25 | 1.30.6 | 3,817,584 | `239378307da8` | 3 | yes | yes | yes |
| 6.5.26 | 1.32.6 | 3,846,136 | `1fdcc3409f4e` | 3 | yes | yes | yes |
| 6.5.27 | 1.34.2 | 7,523,600 | `45c872a661d4` | 4 | yes | yes | yes |
| 6.5.28 | 1.38.4 | 9,293,972 | `e5b65e5f28d7` | 5 | yes | yes | yes |
| 6.5.29 | 1.40.5 | 9,295,164 | `80f4a616601d` | 5 | yes | yes | yes |
| 6.5.30 | 1.44.0 | 15,988,636 | `c355c542554a` | 7 | yes | yes | yes |
| patch SG0005762 | 1.32.15 | 7,406,448 | `2399ea17dfeb` | 4 | yes | yes | yes |
| patch SG0007149 | 1.48.1 (one bank labelled 1.48.0) | 16,027,376 | `536bfa4c6d02` | 7 | yes | yes | yes |

"Chunk compare" is the byte pattern of the three-way command-word test; "Chimera labels" is the string `Chimera Server`; "Rackmount WS" the string of that name. The board-record literals `WS_INT_53` and `2U_INT_53` appear from 6.5.19 on. All of these are string and pattern facts (software expectation as presence); behaviour was read only for SG0007149's first and "MIPS 2MB" images. A release's file holds the version the IRIX of that release installed, not the firmware a given machine ran.

- SG0005762: its release note says it carries version 1.32.14 and replaces 1.32.6 in IRIX 6.5.26; the image's own version literal, in the boot message and the version string, is 1.32.15 (file offsets `0x10ae8`, `0x13e3c`), with build digits `20041222113047`. The binary decides: the image is 1.32.15, and the note's 1.32.14 is either a typo or an earlier build. Which is **unknown**.
- SG0007149: the release note covers IP35 and IRIX 6.5.24 to 6.5.30 and "System Controller Software 1.7 to 1.16", and names SG0005762 as the patch it replaces. The five 68k images carry build stamps `20070122113334`, `...113420`, `...113434`, `...113457` and `...113527` (a version string `1.48.1`, with the boot message of one image saying 1.48.0).
- The IRIX 6.5.30 release carries 1.44.0, and its first image has the chunk compare and the `rack:` format at the same addresses as 1.48.1's first image (`0xffe356b2`, `0xffe23f8c`). The rest of that image was not compared.

## Sources

- IRIX 6.5.12 to 6.5.30 `usr/cpu/firmware/sysco/l1.bin`; patches SG0005762 and SG0007149 `l1.bin` (SG0007149 sha256 `536bfa4c6d0240b7afbc25bef94e160bdf1a675016c35e68ec52e1bfb1b451f9`, SG0005762 sha256 `2399ea17dfeb2af20fae4286f0cfeeffae6d3d9f637fcc02e880e5689f662656`).
- Release notes of patches SG0005762 and SG0007149 (`README.patch.5762`, `README.patch.7149`).
