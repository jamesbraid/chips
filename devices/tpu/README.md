# TPU: the SGI Tensor Processing Unit XIO board

The SGI Tensor Processing Unit (TPU) is a real, documented XIO option board for the Origin 2000 family, documented by SGI in 1999 and 2000 (the guide's copyright years). This page records what the held
public documents and shipped IRIX 6.5.30 software say about it, with ratings, and what is not held. It is a scoping stub: no register, ASIC or firmware
fact is held, and nothing here is a hardware measurement.

Ratings as in [AGENTS.md](../../AGENTS.md): **established**, **inferred**, **unknown**.

## What it is

| Fact | Rating | Source |
|---|---|---|
| A digital signal processor board with the name "SGI Tensor Processing Unit (TPU)", implemented as a Crosstalk I/O (XIO) board. It works as a shared-memory coprocessor for signal and image processing and uses mastered DMA to read and write the host node's memory. | established | *SGI Tensor Processing Unit (TPU) XIO Board Introduction*, 007-4222-002, page 1 |
| Product number `XT-TPU-ORIGIN-1`; board part number `013-2590-xxx`. | established | same, page 2 ("Part Verification"); the sale post below gives the same product number |
| The printed circuit assembly is listed as `030-1452-003` "PCA XIO TPU", used on the Origin 2000. | established | *Illustrated Parts Catalog* HMM-408-B (Origin 2000, Onyx2, Cray Origin 2000, MetaRouter), December 1999, pages 4 and 33 |
| Supported chassis: Origin 2000 deskside and SGI 2200, Origin 2000 rackmount, SGI 2400 and 2800, Onyx2 deskside, Origin 200 GIGAchannel. At most 3 boards per node board; per chassis 11 (deskside), 11 per module with BaseIO installed or 12 per module (rackmount), 3 (Onyx2 deskside), 3 (GIGAchannel). Slot rules: Onyx2 deskside slots 3, 5 and 6 only (not 2 or 4); GIGAchannel any three of the five slots 11 to 15; rackmount any usable XIO slot including 1 and 2. | established | same, pages 2 and 5 to 12 |
| Power: 44 W average; at most 2.7 A at 5 V and 11.0 A at 3.3 V. The panel plate has no ports and three LEDs: 2.5 PWR, 3.3 PWR, LINK UP (green when normal, amber on a fault). | established | same, pages 2 and 3 |
| Needs IRIX 6.5.5 or later and an IP27 PROM at revision 6.25 or later (`hinv -mv` shows the PROM revision). The manual's steps: set `INCLUDE: tpu`, `INCLUDE: tpuidbg`, `INCLUDE: tpusim` in `/var/sysgen/system/irix.sm`, add `DRIVER_ADMIN: tpu_ XBAR_CREDITS=3` and `DRIVER_ADMIN: tpusim_ NDEV=144`, then `systune percent_totalmem_16m_pages 20`, `percent_totalmem_256k_pages 20`, `maxlkmem 0`, then `autoconfig`. | established | same, page 4 |
| The driver objects `tpu.o`, `tpuidbg.o` and `tpusim.o` ship in the IRIX 6.5.30 kernel object sets for **IP27, IP30 and IP35** (`usr/cpu/sysgen/IP27boot`, `IP30boot`, `IP35boot`), and the shipped `/var/sysgen/system/irix.sm` of 6.5.30 lists the three as `EXCLUDE` (the state the manual tells the user to change). Object sizes for IP27: 77,664, 36,080 and 14,960 bytes. Only the IP27 board has a documented slot rule; whether a TPU works in an IP30 or IP35 machine is unknown. | established for the files; unknown for the use | IRIX 6.5.30 media listing (names and sizes only) |
| After boot the guide has the user run `hinv` and look for lines with "Tensor", and shows one line per board of the form `External Tensor Processing Unit, module 1 slot 11`. The device directories for the boards are under `/hw/tpu`, and the software also needs `/hw/tpu/any`. The lines are the manual's example, not a capture. | established (what the guide says); unknown what a real machine printed | same, page 12 ("Startup") |
| A constant `INV_TPU` with value 24 and the comment "Tensor Processing Unit" exists in the inventory header the Linux IA-64 SN code carries (`include/asm-ia64/sn/invent.h`, line 111, `linux-2.4` branch of the Linux/MIPS tree); the same header has `INV_TPU_EXT` (0, "External XIO Tensor Processing Unit") at line 594, matching the guide's `hinv` wording. | established | public Linux file |
| Not a shipping volume product: a 2000 sale-wanted post asks for "SGI Tensor Processing Unit (XT-TPU-ORIGIN-1)", and a 2002 post by a DSP engineer says SGI "has made an XIO board called the TPU ... very difficult to get any information on this board, and according to SGI it will probably not be available as a product" and points to an SGI developer newsletter page. | inferred (hearsay) | Usenet `39EFE59F.79E2B144@aol.com` (20 October 2000), `3D63BDBE.D09892E4@tcelectronic.com` (21 August 2002) |

## Held

| Item | Identity |
|---|---|
| *SGI Tensor Processing Unit (TPU) XIO Board Introduction*, 007-4222-002 | 571,891 bytes, SHA-256 `0b2d500c17d3d2a02034ab8723cc8d263567fbf28a0bfe5751e7668b30c8d86d` |
| *Illustrated Parts Catalog* HMM-408-B | December 1999 |
| IRIX 6.5.30 driver objects and `irix.sm` | installed paths `usr/cpu/sysgen/IP27boot/tpu.o` (and `IP30boot`, `IP35boot`; also `tpuidbg.o`, `tpusim.o`), `var/sysgen/system/irix.sm` |
| IRIX source tree (6.5.7, `irix-657m-src`): driver, headers and master files (paths only here, **not read**; their existence was checked by listing, and what each holds is a guess from its name) | `irix/kern/io/tpu.c`, `tpuidbg.c`, `tpusim.c`; `irix/kern/sys/tpureg.h`, `tpudrv.h`, `tpucom.h`, `tpuerrno.h`; `irix/kern/master.d/tpu`, `tpuidbg`, `tpusim` |
| Linux inventory header constant | `include/asm-ia64/sn/invent.h` of the Linux/MIPS 2.4 tree |

## Not held

No IRIX release notes chapter, `hinv` capture of a real machine, board schematic, ASIC datasheet, DSP part name, performance figure, programming guide, library (`libtpu` or similar) or
installation media for the TPU software subsystem were found by searches of the project's reference holdings on "Tensor Processing Unit", "TPU", `XT-TPU-ORIGIN-1`, `013-2590`, `tpusim` and
`tpu.sw`. The manual says nothing about the board's processors or memory, and names no software interface beyond the `/hw/tpu` device directories. The 2002 post's pointer, an SGI developer newsletter page (`DevNews/g-imagery-q4_99.html`
on the `toolbox.sgi.com` site), is not held and was not fetched.

## What would settle the rest

- What the board contains and how software drives it: read the IRIX source files named above (`tpureg.h` for the register layout, `tpudrv.h` and `tpucom.h` for the driver interface) and the shipped `tpu.o`
  against them; a source reader writes the datasheet and a different person implements from it ([AGENTS.md](../../AGENTS.md) clean-room rules).
- Which machines load it: the IP30 and IP35 copies of `tpu.o`, compared with the IP27 one.
- What `hinv` prints on a real machine: the guide's example line is the only text held; `hinv`'s own inventory code or a published listing from a machine with the board would confirm it.
- Whether the product existed outside SGI's own use: SGI price lists and order catalogues of 1999 and 2000, and the newsletter page above.
