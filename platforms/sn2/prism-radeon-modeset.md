# Silicon Graphics Prism: how Linux radeon finds a monitor, sets a mode and gets a framebuffer on an R350 with no option ROM

What the DRM `radeon` driver needs from an AGP R350 (FireGL X2) after its probe has finished, in order: which connectors it creates without a video BIOS, how it decides each is connected (DDC over two GPIO pads, then DAC load detect), what its legacy mode set writes, what the generic framebuffer client needs, which registers the probe and mode set touch beyond those the earlier page names, where the option ROM would come from, and which waits need the card's interrupt. The probe itself is on [the radeon probe page](prism-radeon-probe.md); the windows a processor reaches the card through are on [the TIOCA PIO windows page](../../devices/tioca/pio-windows.md); the PROM and EFI side of the VGA text console is on [the VGA page](../../software/firmware/snprom/efi-vga.md).

**Grades.** *established*: read in a public source file at the pinned commit (software definitions, never silicon measurements). *software expectation*: what the driver does or needs. *inferred*: reasoned, reason given. *unknown*: not settled, with the route. No capture of a real Prism or R350 is held, so nothing here is a hardware measurement; a comparator or status bit "reads 1" means the driver needs it to. Source: Linux `linux-sn2` commit `eb5ca12536d3551d919e5cb07a8b8eb0c2eafe03`, the kernel on the live ISO. Paths under `drivers/gpu/drm/radeon/` are written `radeon/…`, others `drm/…`; line numbers are from that commit. Nothing was run on hardware.

## 1. Connectors without a BIOS

`radeon_setup_enc_conn` calls the BIOS-table builder only when the card has a ROM; with none, a non-AVIVO chip goes straight to `radeon_get_legacy_connector_info_from_table` (`radeon/radeon_display.c:855-880`, `radeon/radeon_combios.c:1435`). With the module parameter `connector_table` at its default 0 and no PowerMac match the table is `CT_GENERIC` (`radeon_combios.c:1436-1517`, `radeon/radeon_drv.c:128`, `:179`). With a ROM the order reverses: the ROM's connector words (`radeon_combios.c:2290`), whose 4-bit DDC code (`DDC_MONID`, `DDC_DVI`, `DDC_VGA`, `DDC_CRT2`, `DDC_LCD`, `DDC_GPIO`, `:98-106`) `combios_setup_i2c_bus` maps to a GPIO register by chip family, are used first and the generic table only if they fail (`radeon_display.c:866-868`).

**What `CT_GENERIC` creates on an R350** (two CRTCs, not mobile; `radeon_combios.c:1519-1621`), all *established*:

| # | Connector | Encoders | DDC | HPD | Load-detect flag | Polled by the 10 s output poll | Source |
|---|---|---|---|---|---|---|---|
| 0 | DVI-I-1 | internal TMDS1 and the TV DAC (`INTERNAL_DAC2`) | `GPIO_DVI_DDC` `0x64` | `RADEON_HPD_1` | true | no (`DRM_CONNECTOR_POLL_HPD`) | `radeon_combios.c:1569-1588`, `radeon/radeon_connectors.c:2453`, `:2520` |
| 1 | VGA-1 | primary DAC (`INTERNAL_DAC1`) | `GPIO_VGA_DDC` `0x60` | none | true | yes (`POLL_CONNECT\|POLL_DISCONNECT`) | `:1590-1605`, `:2407-2412`, `:2516` |
| 2 | SVIDEO-1 | TV DAC (`INTERNAL_DAC2`) | none | none | true | no | `:1607-1621`, `:2473-2488` |

Every encoder can drive CRTC 0 or 1 (`radeon/radeon_legacy_encoders.c:1761-1763`). The TV DAC is shared by DVI-I-1's analog half and SVIDEO-1, so one of them at a time (`radeon_connectors.c:364-420`). With no ROM the encoders take default TMDS and DAC settings (the driver logs "No TMDS info found in BIOS" and "No TV DAC info found in BIOS").

## 2. DDC on `GPIO_VGA_DDC` and `GPIO_DVI_DDC`

Both pads are `hw_capable` on an R350 (`radeon_combios.c:578-587`) but the hardware I2C engine is used only with the module parameter `hw_i2c=1` (default 0: `radeon_drv.c:132`, `:191`; `radeon/radeon_i2c.c:925-930`), so the adapter is a bit-banged one (`udelay` 10 µs, timeout 2200 µs, `radeon_i2c.c:946-962`). On an R350 only these two pads are created (`radeon_combios.c:671-690`).

| Item | Value | Source |
|---|---|---|
| Registers | `GPIO_VGA_DDC` `0x60`, `GPIO_DVI_DDC` `0x64`. `0x68` (`GPIO_MONID`) and `0x6c` (`GPIO_CRT2_DDC`) are not used on an R350: the DDC codes `DDC_MONID` and `DDC_CRT2` both map to `0x64` there | `radeon/radeon_reg.h:1042-1046`, `radeon_combios.c:446-473` |
| Data line (SDA) | bit 0 output value (A), bit 8 pin level read-back (Y), bit 16 output enable (EN), bit 24 software-control mask (MASK) | `radeon_reg.h:1047-1055`, `radeon_combios.c:526-536` |
| Clock line (SCL) | bit 1 (A), 9 (Y), 17 (EN), 25 (MASK) | same |
| Before each transfer | `DVI_I2C_CNTL_0` (`0x2e0`) := `I2C_SOFT_RST` (bit 5) \| pin select << 3 (`SEL_DDC1` 0 for `GPIO_DVI_DDC`, `SEL_DDC3` 2 otherwise); A &= ~mask (both pins' output value 0); EN &= ~mask (both pins released); MASK \|= mask, each read back | `radeon_i2c.c:85-153`, `radeon_reg.h:1090`, `:1108-1112` |
| After | MASK &= ~mask, read back | `radeon_i2c.c:155-172` |
| Drive a line low / release | `set_data(0)`, `set_clock(0)` set the line's EN bit (pin driven to the cleared A value, 0); `set_data(1)`, `set_clock(1)` clear EN (the pin floats high on a pull-up) | `radeon_i2c.c:203-225` |
| Read a line | `(reg & Y_bit) != 0`: the pin level, so the lower of master drive and slave drive | `radeon_i2c.c:174-201` |
| Clock stretching | `sclhi` sets SCL then polls the Y bit until it reads 1 for up to 2.2 ms, else `-ETIMEDOUT`; the Y bit must read 1 whenever EN is clear | `drivers/i2c/algos/i2c-algo-bit.c:76-111` |
| Algorithm | START = SDA low with SCL high; each byte eight pulses MSB first, then SDA released and SCL raised, **ACK = SDA reads 0**; reads sample SDA with SCL high; the master ACKs every byte but the last; STOP = SDA low, SCL high, SDA high. `bit_test` is 0, so the bus self-test does not run | `i2c-algo-bit.c:116-141`, `:153-222`, `:386-465`, `:36-38`, `:642` |
| Retries | a NAKed address is tried 4 times (`retries = 3`); a failed EDID block up to 5 times | `i2c-algo-bit.c:650`, `drm/drm_edid.c:2165-2214` |

A slave at address `0x50` is needed (`DDC_ADDR`, `include/drm/drm_edid.h:39`). The driver's presence probe writes one byte `0x00` and reads 8 (`radeon_ddc_probe`, `radeon_i2c.c:37-81`); the EDID read writes the offset byte `0x00`, restarts and reads 128 bytes (for block 0 the segment-pointer message to `0x30` is not sent, `drm_edid.c:2165-2214`).

## 3. How each connector decides "connected"

The 10 s poll worker calls `detect(connector, force=false)` (`drm/drm_probe_helper.c:812`); the fbdev client's probe, the sysfs `status` file and the connector ioctl call it with `force=true` (`:598`, `drm/drm_client_modeset.c:869`). **DAC load detect runs only with `force=true`.**

| Connector | Decision, in order | Source |
|---|---|---|
| VGA-1 | (1) `radeon_ddc_probe`: both messages ACKed and at least 6 of the first 8 bytes equal to `00 ff ff ff ff ff ff 00`. (2) If so, read the EDID; the connector is **connected whether or not the EDID turns out valid** (an invalid one logs "probed a monitor but no\|invalid EDID" and the default modes are used); EDID byte `0x14` bit 7 sets digital. (3) Probe failed and `force` false: disconnected. (4) Probe failed, `force` true, load-detect flag set: the primary-DAC test (section 4) | `radeon_connectors.c:977-1065` |
| DVI-I-1 | (1) HPD is trusted only from the R600 on, so not here (`radeon_check_hpd_status_unchanged`). (2) DDC probe on `0x64`; a failed probe without `force` retries in 1 s. (3) A digital EDID = connected digital; an analog EDID = connected analog; an ACK with no valid EDID = connected, digital assumed unless the DAC test says analog. (4) With none of those and `force` true: the TV-DAC test (section 4) on the CRT2 encoder | `radeon_connectors.c:1170-1188`, `:1203-1396` |
| SVIDEO-1 | no DDC; the TV-DAC test runs whatever `force` is | `radeon_connectors.c:1119-1150`, `radeon_legacy_encoders.c:1370-1380` |

**DVI hot-plug detect.** `RADEON_HPD_1` is bit 8 `FP_DETECT_SENSE` of `FP_GEN_CNTL` (`0x284`; `radeon_reg.h:904-911`, `radeon/r100.c:541-555`; HPD_2 is `FP2_GEN_CNTL` `0x288` bit 8). On an R350 the level decides nothing: it is read only to set the interrupt polarity (`FP_GEN_CNTL` bit 9, `r100.c:568-595`) and by code for DisplayPort and shared DDC that legacy chips do not use. It matters as an interrupt: `GEN_INT_CNTL` bit 4 enables it (`r100.c:604-618`), `GEN_INT_STATUS` bit 4 queues the hot-plug work (`r100.c:781-830`, `radeon/radeon_irq_kms.c:79-96`), which re-runs detection. **Force rules:** `connector->force` from the sysfs `status` file (`on`, `on-digital`, `off`, `detect`: `drm/drm_sysfs.c:188-222`) or from `video=VGA-1:e` on the kernel command line at connector creation (`drm/drm_connector.c:158-186`, `:295`) makes the status follow the force without calling `detect` (`drm_probe_helper.c:589-597`) and makes the poll worker skip the connector (`:794`); `radeon_dvi_force` sets `use_digital` accordingly (`radeon_connectors.c:1431-1438`). A forced connector with no EDID gets the default modes up to 1024x768 (`drm_probe_helper.c:649-654`).

## 4. DAC and TV-DAC load detect

Offsets and bits are *established* as the driver's definitions; what a real chip's comparator reads for a connected or an absent monitor is **unknown** (no capture).

| Test | Writes | Wait | The bit that must read 1 for "connected" | Source |
|---|---|---|---|---|
| Primary DAC (VGA-1; also DVI-I-1's first DAC path) | `VCLK_ECP_CNTL` (PLL 8) clear bits 6 and 7; `CRTC_EXT_CNTL` (`0x54`) \|= bit 15 (`CRT_ON`); `DAC_EXT_CNTL` (`0x280`) := `FORCE_BLANK_OFF_EN` (bit 4) \| `FORCE_DATA_EN` (bit 5) \| `FORCE_DATA_SEL_RGB` (3<<6) \| `0x1b6<<8`; `DAC_CNTL` (`0x58`) := (old & ~(range mask 3 \| `PDWN` bit 15)) \| range 2 \| `CMP_EN` (bit 3); `DAC_MACRO_CNTL` (`0xd04`) with bits 16-18 cleared. All five restored afterwards | 2 ms | **`DAC_CNTL` bit 7 (`DAC_CMP_OUTPUT`)** | `radeon_legacy_encoders.c:634-707` |
| TV DAC for DVI-I-1's analog half (R3xx) | `PIXCLKS_CNTL` (PLL `0x2d`) clear the two always-on bits; `GPIOPAD_A` (`0x19c`) bit 0 := 1; `CRTC2_GEN_CNTL` (`0x3f8`) := (old & ~pixel-width mask) \| `CRT2_ON` (bit 7) \| 2<<8; `DISP_OUTPUT_CNTL` (`0xd64`) TV-DAC source := CRTC2; `TV_DAC_CNTL` (`0x88c`) := `NBLANK` \| `NHOLD` \| `MONITOR_DETECT_EN` (bit 4) \| `STD_PS2` (2<<8); `DAC_EXT_CNTL` := `DAC2_FORCE_BLANK_OFF_EN` (bit 0) \| `DAC2_FORCE_DATA_EN` (bit 1) \| `FORCE_DATA_SEL_RGB` \| `0x1b6<<8`; `DAC_CNTL2` (`0x7c`) \|= `DAC2_CLK_SEL` (bit 1) \| `DAC2_CMP_EN` (bit 7) | 10 ms | **`DAC_CNTL2` bit 10 (`DAC2_CMP_OUT_B`)** (bit 11 on earlier chips) | `:1524-1673` (`:1581-1650`) |
| TV DAC for SVIDEO-1 (R3xx) | `GPIOPAD_A` bit 0 := 0; `DAC_CNTL2` := `DAC2_DAC2_CLK_SEL`; `CRTC2_GEN_CNTL` := `CRT2_ON` \| bit 6; TV-DAC source := CRTC2; `DAC_EXT_CNTL` as above with `0xec<<8`; `TV_DAC_CNTL` := NTSC (1<<8) \| `BGADJ` 8 \| `DACADJ` 6, read, 4 ms, then with `NBLANK`, `NHOLD`, `MONITOR_DETECT_EN`, read, 6 ms | 4 + 6 ms | **`TV_DAC_CNTL` bit 30 (`GDACDET`, S-video) or bit 31 (`BDACDET`, composite)** | `:1299-1368` |

## 5. What a minimal EDID needs

`drm_edid_read_ddc` reads 128 bytes at offset 0 (`radeon_connectors.c:258-315`). `drm/drm_edid.c` requires:

| Field | Offset | Requirement | Source |
|---|---|---|---|
| Header | `0x00-0x07` | `00 ff ff ff ff ff ff 00`; at least 6 of 8 bytes (the default `edid_fixup`), 6 or 7 are repaired | `drm_edid.c:1808-1820`, `:1892-1925` |
| Version | `0x12` | exactly 1 | `:1921-1924` |
| Revision | `0x13` | any; 4 makes the first detailed timing preferred, below 4 the preferred-timing feature bit (`0x18` bit 1) does | `:4157-4172` |
| Checksum | `0x7f` | the 128 bytes sum to 0 modulo 256; a bad block is re-read up to 4 times | `:1827-1839`, `:2356-2390` |
| Extension count | `0x7e` | 0 for one block | |
| Input | `0x14` bit 7 | 0 = analog | `:7718` |
| A mode | `0x36` onward | a detailed timing with a non-zero pixel clock (10 kHz units, little endian), `hactive` and `vactive` at least 64, non-zero sync pulse widths, no stereo bit; or established timings (`0x23-0x25`), or standard timings (`0x26-0x35`) | `:3521-3615`, `:3951-3985` |
| Clock limit | | `mode clock / 10 <= 35000` (`max_pixel_clock` in the generic clock info) | `radeon_connectors.c:962-974`, `radeon/radeon_clocks.c:148`, `:228` |

A block that meets these for one 1024x768 at 60 Hz analog mode (65 MHz, negative syncs, 340 by 270 mm), derived from the checks above and *inferred* (not read from a monitor, not fed to a kernel):

```
00 ff ff ff ff ff ff 00 63 18 01 00 00 00 00 00
01 1e 01 03 0f 22 1b 78 0a ee 95 a3 54 4c 99 26
0f 50 54 00 00 00 01 01 01 01 01 01 01 01 01 01
01 01 01 01 01 01 64 19 00 40 41 00 26 30 18 88
36 00 54 0e 11 00 00 18 00 00 00 fc 00 54 45 53
54 20 43 52 54 0a 20 20 20 20 00 00 00 fd 00 3c
4b 1e 50 08 00 0a 20 20 20 20 20 20 00 00 00 10
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 f9
```

## 6. The mode set and the framebuffer client

**Client.** `radeon_drv.c:361` calls `drm_client_setup` after `drm_dev_register`; with `CONFIG_DRM_FBDEV_EMULATION` the fbdev client registers and its `hotplug` runs once inside the probe (`drm/clients/drm_client_setup.c:35-58`, `drm/drm_client.c:124-146`, `drm/clients/drm_fbdev_client.c:58-86`). `drm_client_modeset_probe` runs `fill_modes` on every connector (so `detect(force=true)`), picks one connector per CRTC and needs a connected connector with a mode (`drm/drm_client_modeset.c:817-945`). With none it prints "Cannot find any crtc or sizes", disables all CRTCs once and waits for the next hot-plug event (`drm/drm_fb_helper.c:1487-1489`, `:1525-1547`, `:1707-1756`). Otherwise `radeon_fbdev_driver_fbdev_probe` allocates a VRAM object of `pitch × height` (pitch 4096 for 1024 at 32 bpp), pins it below 128 MiB (the legacy CRTC's 27-bit offset), maps it and **clears it with `memset_io`**, which on ia64 is a byte loop (`radeon/radeon_fbdev.c:55-132`, `:199-270`, `arch/ia64/lib/io.c:41-50`); `register_framebuffer` then lets fbcon take over, whose `set_par` runs the mode set (`drm_fb_helper.c:1746`, `:1228-1259`). The format is XRGB8888 for `preferred_depth` 24 or 0 (`drm_fbdev_client.c:134-175`).

**The legacy mode set** (`drm/drm_crtc_helper.c:370-413`: encoder prepare, CRTC prepare, CRTC mode set, encoder mode set, CRTC commit, encoder commit), all *established*:

| Phase | Register (offset) and value | Source |
|---|---|---|
| Cursor off, for every CRTC | `MM_INDEX` (`0x0`) := `0x50` (head 2 `0x3f8`); read `MM_DATA` (`0x4`); `MM_INDEX` again; `MM_DATA` := old & ~`CRTC_CUR_EN`. `RREG32_IDX`/`WREG32_IDX` always use this pair | `radeon/radeon_cursor.c:62-88`, `radeon/radeon.h:2454-2470`, `r100.c:4127-4148`, `drm_client_modeset.c:1145` |
| Encoder prepare | `DAC_CNTL` bit 15 (`PDWN`) set; `DAC_MACRO_CNTL` bits 16-18 set; `CRTC_EXT_CNTL` bit 15 cleared; `BIOS_6_SCRATCH` (`0x28`) lock bit | `radeon_legacy_encoders.c:512-563`, `radeon_combios.c:3421-3435` |
| CRTC prepare | every CRTC off: `CRTC_GEN_CNTL` (`0x50`) bit 26 set, bit 25 (`EN`) cleared; `CRTC_EXT_CNTL` (`0x54`) bits 8-10 set (and `CRTC2_GEN_CNTL` `0x3f8`) | `radeon/radeon_legacy_crtc.c:1051-1062`, `:297-362` |
| Scanout base | `CRTC_GEN_CNTL` bits 11:8 := format; `DISPLAY_BASE_ADDR` (`0x23c`, head 2 `0x33c`) := VRAM start (0 on this kernel); `CRTC_OFFSET_CNTL` (`0x228`) := bit 4's left-trigger enable and, on an R300, the tile bits cleared; `CRTC_OFFSET` (`0x224`) := the fb's byte offset from the display base plus `y×pitch + x×bytes`, rounded down to 8; `CRTC_PITCH` (`0x22c`) := pixels/8, repeated in bits 31:16; R300: `CRTC_TILE_X0_Y0` (`0x350`) := 0; then the bandwidth update | `radeon_legacy_crtc.c:366-561` |
| Surface registers | not written: a linear fb has no tiling flags, so `SURFACEn_*` (`0xb04` + 0x10 n) and `SURFACE_CNTL` (`0xb00`) stay as the init left them | `radeon_fbdev.c:55-132`, `r300.c:1520` |
| Formats (`CRTC_GEN_CNTL` bits 11:8) | 2 = 8 bpp palette, 3 = 15 bpp, **4 = 16 bpp (565)**, 5 = 24 bpp packed, **6 = 32 bpp xRGB**; `CRTC_PITCH` = `pitch_pixels/8` (1024 px: `0x80`, written `0x00800080`) | `radeon_legacy_crtc.c:393-410`, `:467-470` |
| Timing | `CRTC_GEN_CNTL` := (old & `0x00718000`) \| `EXT_DISP_EN` (bit 24) \| format<<8 \| `DISP_REQ_EN_B` (bit 26) \| double-scan, composite sync, interlace flags; `CRTC_EXT_CNTL` \|= bit 6 (`XCRT_CNT_EN`) and bits 8-10; `DISP_MERGE_CNTL` (`0xd60`) bit 8 cleared; `CRTC_H_TOTAL_DISP` (`0x200`) := `((htotal/8)-1)&0x3ff \| ((hdisplay/8)-1)&0x1ff <<16`; `CRTC_H_SYNC_STRT_WID` (`0x204`) := `(hsync_start-8)&0x1fff \| (hsync_width/8 & 0x3f)<<16 \| bit 23 if negative`; `CRTC_V_TOTAL_DISP` (`0x208`) := `(vtotal-1)&0xffff \| (vdisplay-1)<<16`; `CRTC_V_SYNC_STRT_WID` (`0x20c`) := `(vsync_start-1)&0xfff \| (vsync_width&0x1f)<<16 \| bit 23 if negative` | `:563-722` |
| Pixel PLL (head 1) | through the PLL index port (`CLOCK_CNTL_INDEX` `0x8`, a byte write of `index \| 0x80` to write; `CLOCK_CNTL_DATA` `0xc`; `r100.c:2914-2940`): `VCLK_ECP_CNTL` (index 8) clock source := CPU clock; `PPLL_CNTL` (2) := `RESET` (bit 0) \| `ATOMIC_UPDATE_EN` (bit 16) \| `VGA_ATOMIC_UPDATE_EN` (bit 17) \| gain<<11; `CLOCK_CNTL_INDEX` bits 9:8 := 3 (a 32-bit read-modify-write); `PPLL_REF_DIV` (3) := `ref_div<<18` (R300/R350); `PPLL_DIV_3` (7) := feedback bits 10:0, post divider bits 18:16; **spin without bound until `PPLL_REF_DIV` bit 15 reads 0** (`:232`), set bit 15, poll up to 10000 reads for it to clear (`:213-226`); `HTOTAL_CNTL` (9) := htotal & 7; `PPLL_CNTL` bits cleared; **`mdelay(50)`** (there is no lock-status poll); `VCLK_ECP_CNTL` clock source := PPLL (3). Head 2 is the same on `P2PLL_*` (indexes `0x2a`-`0x2e`) | `:723-1010`; `radeon_reg.h:1527-1535`, `:1565-1578` |
| Overscan, scaler | `OVR_CLR`, `OVR_WID_LEFT_RIGHT`, `OVR_WID_TOP_BOTTOM` (`0x230-0x238`) := 0; for head 1: `FP_HORZ_STRETCH` (`0x28c`), `FP_VERT_STRETCH` (`0x290`), `CRTC_MORE_CNTL` (`0x27c`), `FP_HORZ_VERT_ACTIVE` (`0x278`), `FP_H_SYNC_STRT_WID`, `FP_V_SYNC_STRT_WID`, `FP_CRTC_H_TOTAL_DISP` (`0x250`), `FP_CRTC_V_TOTAL_DISP` (`0x254`); the active field is 0 unless the scaler centres | `radeon_legacy_crtc.c:37-47`, `:49-210` |
| DAC | `DISP_OUTPUT_CNTL` (`0xd64`) DAC source := CRTC 0 or 1; `DAC_CNTL` := `MASK_ALL` (0xff<<24) \| `VGA_ADR_EN` (bit 13) \| `8BIT_EN` (bit 8) through a masked write; `DAC_MACRO_CNTL` := the DAC adjust with bits 16-18 set; `BIOS_5_SCRATCH` (`0x24`) CRT1 CRTC field | `radeon_legacy_encoders.c:577-632`, `radeon_combios.c:3541-3575` |
| CRTC commit | `CRTC_GEN_CNTL` bit 25 (`EN`) set, bit 26 cleared; `CRTC_EXT_CNTL` bits 8-10 cleared; `drm_crtc_vblank_on` (no wait); the gamma table: `DAC_CNTL2` (`0x7c`) bit 5 := 0 for head 1, a byte write `PALETTE_INDEX` (`0xb0`) := 0, then 256 writes of `PALETTE_30_DATA` (`0xb8`) = `(r&0xffc0)<<14 \| (g&0xffc0)<<4 \| b>>6` | `radeon_legacy_crtc.c:297-345`, `radeon/radeon_display.c:194-221` |
| Encoder commit | `DAC_CNTL` bit 15 cleared; `DAC_MACRO_CNTL` bits 16-18 cleared; `CRTC_EXT_CNTL` bit 15 (`CRT_ON`) set; scratch unlocked | `radeon_legacy_encoders.c:565-575` |

**Timing of the first framebuffer.** In one run of this kernel against an emulated card (not hardware evidence) a forced VGA-1 produced `fb0` more than 10 s after the force, past the 10 s the script watched. The code offers three candidates, none timed (*unknown*): the byte-wise `memset_io` of 3 MiB; the output poll worker, which takes `mode_config.mutex` with `mutex_trylock` and reschedules itself 10 s later if it fails (`drm_probe_helper.c:786-788`, `:266`), the same 10 s that separates two "Cannot find any crtc or sizes" lines in that boot; and fbcon's 32-bit stores plus the 50 ms PLL wait. The mode set itself ran to its end, so a missing CRTC, a pending flip or a vblank wait did not stop it. `video=VGA-1:1024x768e` on the kernel command line forces the connector from creation (section 3), so the first client probe finds it and no 10 s hot-plug retry is involved (*inferred*, not run).

## 7. Registers the probe and mode set touch that the earlier page does not list

Names are from `radeon_reg.h`, `r100d.h`, `r300_reg.h` and `r500_reg.h`. Reset values and real side effects are *unknown* unless a row says otherwise; the expected values are what the driver does or accepts.

| Offset | Name | Access | Why, and where | What the driver expects |
|---|---|---|---|---|
| `0x0`, `0x4` | `MM_INDEX`, `MM_DATA` | write `0x50`, then read and write | indexed register access (section 6, "Cursor off"); `radeon_ttm.c:809` also writes `index \| 0x80000000` for a VRAM access by register (the meaning of bit 31 is *unknown*) | `MM_DATA` reaches the register `MM_INDEX` names |
| `0x130` | `HOST_PATH_CNTL` | read | saved at start-up (`r300.c:1429`), written back by CP packets as `hdp_cntl \| HDP_READ_BUFFER_INVALIDATE` (bit 27) then `hdp_cntl` (`r300.c:234-237`) | reads back; bit 27 invalidates the host read buffer |
| `0x170c` | `R300_DST_PIPE_CONFIG` (`r500_reg.h:87`; `FLUSH_3` in `radeon_reg.h:876`) | read-modify-write | `r300_gpu_init` sets `R300_PIPE_AUTO_CONFIG` (bit 31) (`r300.c:398-399`); a CP packet at `:285-286` | reads back; the driver takes the pipe count from `GB_TILE_CONFIG`, which it writes |
| `0x3c2` (byte) | `GENMO_WT` / `GENS0` | byte read, then byte write | `r100_vga_render_disable` clears `VGA_RAM_EN` (bit 1) (`r100.c:3853-3858`, first from `r300_init`, `r300.c:1516`); `r100_mc_stop` and `_resume` save and restore it (`:3804`, `:3814`, `:3845`) | which of the write register and the read register the chip returns at this address is *unknown* |
| `0xf5c` | `AGP_STATUS` (config-space mirror at `+0xf00`) | read | `radeon_agp_init` on chips up to the RV350 (`radeon_agp.c:258`) ORs `AGPv3_MODE` (8) and masks with the bridge mode | any value works |
| `0x15c` | `AGP_BASE_2` (`NB_TOM` on the R100) | write 0 | `r300_mc_program`: `upper_32_bits(agp_base) & 0xff` with the AGP aperture at `0x80000000` (`r300.c:1347-1353`) | stores |
| `0xb8` | `PALETTE_30_DATA` | 256 writes | gamma load (section 6) | an auto-incrementing 10-bit palette port behind `PALETTE_INDEX` |
| `0x278` | `FP_HORZ_VERT_ACTIVE` | write 0 | head 1 scaler setup at every mode set (`radeon_legacy_crtc.c:206`); non-zero only when centring (`:182-186`) | stores |
| `0x33c` | `CRTC2_DISPLAY_BASE_ADDR` (`0x23c + 0x100`) | write 0 | `r100_mc_resume` (`r100.c:3842`) and head 2 base set (`radeon_legacy_crtc.c:536`) | stores; head 2's offset is relative to it |
| `0x180` | `R300_MC_INIT_MISC_LAT_TIMER` | read-modify-write | `r100_bandwidth_update` on an R3xx with display priority 2 (the R3xx default, `radeon_display.c:1482-1500`) changes the `DISP0R`/`DISP1R` latency fields (bits 11:8, 15:12) at every base set (`r100.c:3270-3279`, `radeon_legacy_crtc.c:558`) | stores |

The same bandwidth routine prints "You may not have enough display bandwidth for current mode" when the memory and engine clocks read as 0 (`r100.c:3283-3313`); those come from `M_SPLL_REF_FB_DIV` (PLL index `0xa`), `SCLK_CNTL` (`0xd`) and `MCLK_CNTL` (`0x12`) in the generic clock info (`radeon_clocks.c:40-100`, `:271-274`). It is only a message.

## 8. The option ROM and physical `0xc0000`

**Who chooses `0xc0000`.** `pci_fixup_video` (`arch/ia64/pci/fixup.c:30-78`), a class-header fixup for every VGA-class function: when no bridge on the path clears the VGA-enable bit, the function is (or becomes) the default VGA device and its command register enables I/O or memory, **Linux itself** sets the ROM resource to `0xC0000` with length `0x20000` and `IORESOURCE_ROM_SHADOW`, and logs "Video device with shadowed ROM at [mem 0x000c0000-0x000dffff]" (`fixup.c:61-76`). It says nothing about a ROM being there. The SN fixup replaces the resource only when the PROM's per-device record has a non-zero `pdi_pio_mapped_addr[PCI_ROM_RESOURCE]` ("a valid ROM image exists and has been shadowed by the PROM": `arch/ia64/sn/kernel/io_acpi_init.c:440-458`; the non-ACPI path `io_init.c:224-226`). A Prism boot that ends with `0xc0000-0xdffff` therefore means the PROM gave no ROM address (*inferred*; one with a ROM is *unknown*).

**What the PROM or SAL_B put there.** Nothing is known to be written to CPU physical `0xc0000`. The PROM's x86 BIOS emulator copies the first 64 KiB of a ROM to `0xc0000` of its **own** 1 MiB emulated memory ([the VGA page](../../software/firmware/snprom/efi-vga.md#5-option-rom-and-the-x86-bios-emulator)); the EFI copies a ROM into pool memory and does not place it at `0xc0000`. What physical `0xc0000` is on a SHub 1 node (RAM, PROM-owned or compatibility space) is *unknown*; the route is the PROM's EFI memory map and its ROM shadow routine (strings "pciio_pio_addr: ROM shadow failed").

**What radeon does with it.** `radeon_get_bios` tries ATRM, ACPI VFCT, a copy in VRAM, `pci_map_rom`, the disabled-ROM routine and the platform ROM (`radeon/radeon_bios.c:708-758`). On a shadow resource `pci_map_rom` skips the enable step, maps `0xc0000` for 128 KiB and wants `0xaa55` at the first image (`drivers/pci/rom.c`), else logs "Invalid PCI ROM header signature: expecting 0xaa55, got 0x0000". It logs **twice** because `radeon_read_bios` runs at `radeon_bios.c:719` and again inside `legacy_read_disabled_bios` (`:504-585`, which temporarily clears `CRTC_EN` and writes `SEPROM_CNTL1`, `VIPH_CONTROL` and `BUS_CNTL` and restores them) at `:567`; then "Unable to locate a BIOS ROM".

**Does radeon need it?** No, for an R350 that is already posted: `r300_init` carries on without a BIOS for a non-AVIVO chip and rejects an AtomBIOS (`radeon/r300.c:1525-1531`), and the posted test passes on a non-zero `CONFIG_MEMSIZE` (`radeon_device.c:657-770`). It gives up the clock tables (generic values: reference 2700, `max_pixel_clock` 35000, `radeon_clocks.c:221-300`), the real connector table (section 1), TMDS and TV-DAC defaults, a hard-coded EDID (`radeon_connectors.c:298-313`, only from a ROM) and power states (`radeon_pm.c:1352-1400`). A combios ROM would also change behaviour: it replaces the connector table, may add power states (with two or more, `radeon_pm_compute_clocks_old` runs `radeon_pm_set_clocks`, which waits for the ring to drain with no timeout and takes vblank references: `radeon_pm.c:1698`, `:253-310`) and, on an unposted card, runs the init tables. *Inferred.*

## 9. Is the card interrupt required?

Not for the mode set, the framebuffer or fences; yes for a vertical-blank wait and for a page flip.

| Wait | Bound | Needs the card IRQ? | Source |
|---|---|---|---|
| ring test and IB test: poll the scratch register, 1 µs steps | `usec_timeout` | no | `radeon/r100.c:3675-3782`, `radeon_device.c:1292` |
| fence wait: first reads the fence value from the scratch register (write-back is off on AGP), then sleeps | caller's timeout: 1 s (IB test, `radeon.h:132`), none (`radeon_fence_wait_empty`) | **no**: `radeon_fence_emit` queues `radeon_fence_check_lockup` every `HZ/2` (`radeon.h:131`), which polls the fence and wakes the sleepers | `radeon_fence.c:112-121`, `:154`, `:267-299`, `:477-520` |
| mode set: `drm_crtc_vblank_on`/`off`, PLL `mdelay(50)` and register polls | none | no | `radeon_legacy_crtc.c:338`, `:345`, `:213-232`; `drm_crtc_helper.c:370-413` |
| fbdev creation | none | no | section 6 |
| `drm_crtc_wait_one_vblank`: `wait_event_timeout` 1000 ms then a warning; reached from `FBIO_WAITFORVSYNC` and the fb damage worker, which radeon's fbdev never queues (its `drm_fb_helper_funcs` is empty) | 1 s | **yes**: the count advances only from `drm_handle_vblank` in the interrupt handler (`GEN_INT_STATUS` bits 0 and 9) | `drm/drm_vblank.c:1310-1334`, `drm_fb_helper.c:327`, `:1010`, `radeon_fbdev.c:187-197`, `r100.c:781-830` |
| page flip: waits for the fence, then for the vblank counter; completed from the vblank interrupt | | yes, for user-space flips only | `radeon_display.c:283-395`, `:407-470` |
| hot-plug | VGA-1 polled every 10 s; DVI-I-1 only from `GEN_INT_STATUS` bit 4 | DVI-I-1 only | section 3 |

The probe installs a shared handler on the legacy line (`radeon_irq_kms.c:198-215`); an asserted line that is never delivered cannot hang the probe or the client (*inferred*).

## Still unknown, and what would settle it

| Unknown | Route |
|---|---|
| What a real R350's DAC and TV-DAC comparators read with and without a monitor | a capture of one; none held |
| What a real PROM puts at physical `0xc0000` and in `pdi_pio_mapped_addr[ROM]` for a TIOCA function with a ROM | the PROM's per-device record builder and ROM shadow routine; a boot log of a Prism |
| Whether a FireGL X2 carries a combios ROM and what its connector table says | a ROM image; none held |
| The meaning of `MM_INDEX` bit 31, and what `0x3c2` returns | AMD's register guide or a capture |
| What makes the first framebuffer slow when a connector is forced | a timed boot with `printk.time=1`, or the command-line force above |
