# Silicon Graphics Prism: what the R420 board changes against the R350 board for Linux radeon and Mesa

The two Prism boards are inferred to carry an R350 (FireGL X2PRO-256, `1002:4e4b`) and an R420 (FireGL X3-256, `1002:4a4d`) ([pipe page](prism-pipe-enumeration.md#3-ids)). This page lists what public Linux `radeon` and Mesa's `r300` driver need differently for the second, checked against the sources rather than taken from the existing delta page, and adds the Mesa-side differences that page does not list.

**Grades.** *established*: read in the public file named. *software expectation*: what the driver needs, never a silicon fact (a public driver says what software expects, not what the chip does). *inferred*: reasoned, reason given. *unknown*: not settled. *observed* is not used: no capture is held. Sources: [voyager](https://github.com/jamesbraid/voyager) `devices/display/r350-r420-delta.md` at `ddfc4bd` (read, then each of its claims re-checked below); Linux `db2ddb871435` (`drivers/gpu/drm/radeon/r420.c`, `r300.c`, `r100.c`, `radeon_agp.c`, `radeon_asic.c`, `radeon_reg.h`, `r500_reg.h`, `r300_reg.h`, `r420d.h`, `include/drm/drm_pciids.h`); Mesa `9ce7a2ef35a` (`src/gallium/drivers/r300/r300_chipset.c`, `r300_chipset.h`, `r300_context.c`, `r300_screen.c`, `r300_emit.c`, `r300_texture_desc.c`); the held T2 Prism ISO's firmware files (hashes in [the scoping note](prism-graphics.md#2-what-the-prom-efi-and-linux-touch)). Nothing was run.

## Re-check of the delta page

Every register and behaviour in voyager's R420 section was found as stated: `R400_GB_PIPE_SELECT` `0x402c`, `R500_SU_REG_DEST` `0x42c8`, `R300_GB_TILE_CONFIG` `0x4018` with `R300_GB_TILE_PIPE_COUNT_R420` = `7 << 1`, `R300_GA_ENHANCE` `0x4274` (bits 2 and 3 set on R420), `R300_DST_PIPE_CONFIG` `0x170c`, the memory-controller index port `0x1f8` and data port `0x1fc` (`r420d.h`; 7-bit address, write-enable in `r420_mc_wreg`), `R300_CP_RESYNC_ADDR` `0x778` and `R300_CP_RESYNC_DATA` `0x77c` (`radeon_reg.h`), and `radeon_asic.c` giving R300 and R350 one ASIC table and R420 its own `r420_asic`. Nothing contradicted it. What it did not list is in sections 3 and 4.

## 1. Pipe counts

| | R350 (`4e4b`) | R420 (`4a4d`) |
|---|---|---|
| Source of the count | fixed: `r300_gpu_init` sets 2 quad pipes unless the device ID is `0x4148` (1 pipe) | read: `r420_pipes_init` reads `GB_PIPE_SELECT` (`0x402c`) and uses `((value >> 12) & 3) + 1`, forced to 1 for `0x5e4c` and `0x5e4f` only |
| Pipes | 2 (`4e4b` is not the 1-pipe part) | 1 to 4 as the register reports. `4a4d` is not forced, so four is expected (inferred; only the register reports it) |
| `GB_TILE_CONFIG` pipe field | `3 << 1` (two pipes) | 1 pipe `0`, 2 `3 << 1`, 3 `6 << 1`, 4 `7 << 1`; tiling on and 16-pixel tiles in both |
| `SU_REG_DEST` | not written by the R300 path | `(1 << pipes) - 1` |
| Z pipes | 1 | 1 (`RV530` only reads a second) |

Established for each row. Mesa takes the pipe count from the kernel, not from the chip ID.

## 2. Microcode

Linux loads `radeon/R300_cp.bin` for R300 and R350 and `radeon/R420_cp.bin` for R420 (`r100.c:57-58`, `r100_cp_init_microcode` at 1042-1055: "Loading R300 Microcode" and "Loading R400 Microcode"). The T2 Prism ISO carries both under `/lib/firmware/radeon`, 2048 bytes each (256 pairs of 32-bit words): `R300_cp.bin` sha256 `c3e2184fe221a1ee872075fef7e4a1e71860a7f87823801339d5be010d524fe5`, `R420_cp.bin` `76ca2621fe624524e4c09f4b1e7f71ae84bce435abcb50cc8e52814f7b54ca14` (established, from the scoping note's hashing of the ISO). They differ in 155 of the 256 pairs (voyager, read from a host copy of linux-firmware; not recounted here). The loader is the same for both (reset the CP microengine RAM address, write each pair). The packet types the command-stream checker accepts are the same (`r300_cs_parse` is shared); the safe-register bitmap differs (`r420_reg_safe.h` against `r300_reg_safe.h`), which is what makes the extra R420 shader registers writable. A model that stores microcode words needs only a second image; one that executes it needs R420 semantics, which no public source describes (unknown).

## 3. Register deltas Linux needs (R420 over R300, R350 being R300 as far as Linux is concerned)

All established in the files above, software expectation as to meaning.

- **Pipes**: section 1; `GA_ENHANCE` gets bits 2 and 3 (Linux's comment: a workaround for a deadlock; their meaning is unknown, a model can store them).
- **Memory controller**: an index/data pair at `0x1f8`/`0x1fc` installed as the MC accessors for R420 and later; the registers behind it are not named for R420 (unknown). `MC_FB_LOCATION`, `MC_AGP_LOCATION` and `AGP_BASE` go through the same `r300_mc_program` as R300; the memory-width probe in `r300_mc_init` is shared.
- **Command processor errata**: `r420_cp_errata_init` queues a `CP_RESYNC` packet pair pointing at a scratch register at ring start, and `_fini` ends with a `RB3D_DC_FINISH`; the registers must exist (the lock-up they avoid is a hardware fault).
- **Clocks**: `r420_clock_resume` forces CP and VIP on through `SCLK_CNTL` (PLL `0x0d`), and PX and TX too on R420 itself; the BIOS clock-gating call goes through ATOM tables.
- **Fragment shader**: voyager counts 66 more registers in `reg_srcs/r420` than in `r300` (`US_CODE_BANK`, `US_CODE_EXT`, `US_ALU_EXT_ADDR_0..63`). Mesa gives an R400-class chip 512 ALU, 512 texture and 512 total fragment instructions against 64, 32 and 96 (`r300_screen.c:448-450`) and 64 temporaries against 32 (`:464`). The instruction encoding beyond the address extension is not in these files (unknown).
- **Bus bring-up**: `r420_init` reads a BIOS (`radeon_get_bios`), initialises ATOM or COMBIOS, resets the GPU, requires a posted card (`radeon_boot_test_post_card`), initialises AGP, then `r300_mc_init` and `r420_startup`. A failed `r420_startup` leaves acceleration off but returns success. `r420_init` enables bus mastering for the R420 family. For AGP the difference with the R350 is in `radeon_agp_init`: chips up to RV350 (so the R350) AND the bridge mode with the card's own `RADEON_AGP_STATUS` register (MMIO `0x0f5c`), the R420 uses the bridge mode alone ([GART and AGP page](../../devices/tioca/gart-and-agp.md#4-what-radeon-with-agpmode8-needs-from-the-host-bridge)). The AGP GART registers on the chip side are the same as R300's.

## 4. What Mesa's `r300` driver distinguishes (not in the earlier delta page)

Mesa orders the families R300, R350, RV350, RV370, RV380, R420, ... (`amd_family.h`), and tests `family >= CHIP_RV350` for `is_rv350`, so **R350 is not "rv350" and R420 is** (`r300_chipset.c:127`). All established as source:

| Property | R350 | R420 | Where |
|---|---|---|---|
| vertex engines (`num_vert_fpus`) | 4 | 6 | `r300_chipset.c:49, 87` |
| second-pipe selector (`high_second_pipe`) | true: pipe 1 is `1 << 3` in `SU_REG_DEST` for query results | false: `1 << 1` | `r300_chipset.c:48`, `r300_emit.c:793` |
| `is_rv350` effects | no | yes: `RB3D_DISCARD_SRC_PIXEL_LTE/GTE_THRESHOLD` written (`0x01010101`, `0xFEFEFEFE`), `GB_Z_PEQ_CONFIG` := 0, a larger hyper-Z state (10 dwords against 8), 4 more invariant-state dwords, half-float vertex | `r300_context.c:186, 198, 353, 376`, `r300_chipset.h:48-53` |
| Z-mask compression | 4x4 | 8x8 | `r300_chipset.c:128` |
| `is_r400` | no | yes: extended fragment shader registers, 3Dc (RGTC2) texture compression, DXTC swizzle, point size limit 4021 (against 2560), vertex-shader compiler options for R400 | `r300_chipset.c:125-129`, `r300_screen.c:582, 723` |
| texture macro-tile switch | `family >= CHIP_R350` rule (`rv350_mode`) in both | same | `r300_texture_desc.c:225, 479` |
| Hi-Z and Z-mask RAM sizes, cmask | `R300_HIZ_LIMIT`, `PIPE_ZMASK_SIZE`, cmask | same | `r300_chipset.c:46-53, 81-88` |

The voyager page says Z compression is 4x4 for R300 and R350 and 8x8 "starts at RV350" and lists the R400 shader and 3Dc differences; it does not list the hyper-Z, discard-threshold and invariant-state differences, which an R300-based model's register blocks must accept for an R420 guest (software expectation).

## 5. What a model for each board must provide

For the R350 board an R300 model applies as it stands, plus: two pipes, `R300_cp.bin`, and the card-side AGP STATUS register at `0x0f5c` reporting AGP 3.0 and 8x (the PROM's AGP gate needs both bits; Linux also reads it for the R350 but with `agpmode=8` the value only chooses the default rate, see the radeon probe page in the voyager repository (`software/linux-sn2/radeon-r350-probe-and-modeset.md`, section 2)). For the R420 board add, in order: `GB_PIPE_SELECT` reporting four pipes (bits 13:12 = 3) and `GB_TILE_CONFIG` values 6 and 7 for the pipe field; a four-way `SU_REG_DEST` mask and four-way per-pipe state; the `0x1f8`/`0x1fc` indirect port; the `0x778`/`0x77c` pair; `GA_ENHANCE` bits 2 and 3; the Mesa-side registers above (`RB3D_DISCARD_*`, `GB_Z_PEQ_CONFIG`); the 8x8 Z-mask mode; the second microcode image; and, if guest shaders may exceed R300 limits, the code-bank and extension registers. The second function of each board is the same display-class function as in [the pipe page](prism-pipe-enumeration.md#2-the-two-functions).

## Still unknown, and what would settle it

| Unknown | Route |
|---|---|
| The silicon behind the R420-only registers (`GA_ENHANCE` bits 2 and 3, MC indirect contents, CP resync semantics) | AMD's R4xx programming guide, if held; none is |
| R420 shader instruction encoding and the microcode's packet semantics | the same; AMD R5xx references cover the CP common part only |
| Whether the Prism X3-256 reports four pipes, and what a Prism X2PRO-256 reports for AGP STATUS | a Prism `dmesg` ("radeon: 4 quad pipes, 1 z pipes initialized.") or register read |
| Whether fglrx for the X3 carries its own microcode and what it differs in | the fglrx 8.12.1 module on the held ProPack extension disc; closed and unread |
| Whether the era-correct kernel (2.6.5 `rtgfx`) differs from current `radeon` for these chips | not relevant to the ISO kernel; the 2.6.5 patches are unread for this question |
