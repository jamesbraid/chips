# IRIX 6.5.30 IP35: how the USB OHCI host driver sets up the controller

What the IRIX 6.5.30 IP35 kernel does to a PCI OHCI USB controller, and what it asks of the bridge so the controller can reach memory. It is the software expectation that [the Lucent page](../../../devices/lucent_ohci/README.md), [the OPTi page](../../../devices/opti_82c861/README.md) and [the IP35 placement page](../../../platforms/ip35/usb-ohci.md) rest on. Nothing was run, and a reading of shipped code is not a measurement of the part.

Evidence: the objects `usb_irix.o`, `usb_ohci.o`, `usb_hub.o` and `usb.o`, members of `usr/cpu/sysgen/IP35boot/usb.a` of IRIX 6.5.30, and `xbridge.o`, `pciio.o` in the same directory. All are relocatable objects with symbols. Offsets are into each object's `.text`. The public 6.5.7 source tree holds no USB driver (its only mentions of OHCI are the IEEE 1394 inventory names in the `hinv` command source and `sys/invent.h`), so nothing below has a source citation; the PCI layer's flag meanings are from the PCI I/O header and the kernel PCI Bridge driver of that tree. Routines were read with the repository's Capstone-based host tools and a plain listing of each function, relocations named.

Ratings follow [AGENTS.md](../../../AGENTS.md): established, observed, software expectation, inferred, approximation, unknown.

## Attach: which PCI functions the driver takes

`usb_init` registers `usb_attach` with the PCI layer for every vendor and device (both wildcards, `usb_reg` 0x68), so the match is made inside `usb_attach` (`usb_irix.o` 0xbc to 0x3a8, read in full).

| Step | What the code does | Grade |
|---|---|---|
| 1 | Skips a function whose slot number is `0xff`. | established |
| 2 | Reads configuration bytes `0xb`, `0xa`, `0x9` (base class, subclass, programming interface) and attaches only when they are `0x0c`, `0x03`, `0x10`: serial bus, USB, OHCI. The vendor and device ids play no part in the match. | established |
| 3 | Reads the vendor and device ids. For vendor `0x1045`, device `0xc861` (OPTi 82C861) it reads configuration byte `0x52` and writes `6` there when it is not already `6`. No other part gets a configuration write here. | established; what register `0x52` does is **unknown** |
| 4 | Adds a hardware-graph entry named `usb` under the function, an inventory record of class 26, and attaches the controller (`usb_bus_attach`, which ends in `usb_ohci_bus_attach`). | established |
| 5 | Reads the interrupt pin from configuration byte `0x3d`, allocates an interrupt for the lines mask `1 << (pin - 1)` of this function (`pciio_intr_alloc`, `pciio_intr_connect`) and registers a PIO error callback. | established |
| 6 | Scans the bus for devices (`usb_bus_scan`). | established |

The driver never writes the PCI command register: enabling I/O space, memory space and bus mastering is the bridge layer's job. In the 6.5.7 Bridge source's base-address setup loop (the kernel PCI Bridge driver, about lines 2774 to 2800) ORs all three into every function's command register after sizing its base registers, with one exception for a Fibre Channel part (established for the Bridge source; the XBridge and PIC paths of 6.5.30 were not read for it, so inferred there).

## Register access: PIO

- `usb_piomap` (0x5f4, read in full) maps the controller through the PCI layer with space 8 (`PCIIO_SPACE_WIN0`, base address register 0), offset 0, length `0x94`, and the flag `PCIIO_WORD_VALUES` (`0x2000`). The length ends at the last root-hub port status register an OHCI part can have (`0x54 + 4 * 15 + 4`). It excludes the legacy-support registers that sit at `0x100` and above, so IRIX never reads or writes them (established).
- Every register access goes through `usb_pio32` (0x890, read in full): 32-bit loads and stores only, wrapped in the PCI layer's PIO error handler. A failed access is retried up to 16 times, with a clock check of 0.5 ms against the first try (read, but the exact retry rule was not traced; inferred). All OHCI registers are therefore touched as host-order 32-bit values.
- WORD_VALUES for PIO means the bridge keeps 32-bit quantities intact. The public header text (`pciio.h`, lines 140 to 150) says the flag is for a little-endian device and that sub-word accesses then need their address low bits flipped (xor 2 for halfwords, xor 3 for bytes). `usb_ohci_frame_get` (0x4248) reads the 32-bit `HcFmNumber` and keeps the low halfword of the host-order value, and nothing else in the driver uses a narrow access to a register (established).

## DMA: which memory is swapped

`usb_dmamap` (0x710, read in full) calls `pciio_dma_addr` with flags `PCIIO_DMA_CMD` (`0x10`) by default, and with `PCIIO_DMA_DATA | PCIIO_BYTE_STREAM` (`0x1020`) when its caller says the buffer is data. The 64-bit address flag is never set, so addresses are 32-bit. `pciio_dma_addr` (`pciio.o` 0x31c, read in full) first tries the direct translation (`pciio_dmatrans_addr`) and falls back to allocating a map (`pciio_dmamap_alloc`, `pciio_dmamap_addr`).

| Memory | Mapped at | Flags | Meaning (public header text) | Grade |
|---|---|---|---|---|
| Host-controller communication area (256 bytes, 256-byte aligned allocation), endpoint descriptors and transfer descriptors | `usb_ohci_bus_attach` 0x3cc, one block from `usb_ohci_mem_alloc` | `0x10`, no endian flag | command stream (prefetch and write gather off, barrier on in the Bridge flag routine). With neither endian flag the Bridge flag routine (`pcibr_try_set_device`, the kernel PCI Bridge driver) leaves the Device swap bits as they were, so the word-values result is inferred, not requested | established for the flags; the area's size and alignment come from the allocation call and the driver's own size checks, inferred |
| Control transfer setup packets (8 bytes) and data stages, interrupt transfer data | `usb_ohci_command_start` 0x2a00 and 0x2dcc (control), `usb_ohci_schedule_interrupt` 0x26a0 (interrupt), each with the data argument set | `0x1020` | byte stream: bytes arrive in memory in the order the device sent them; data stream (prefetch on, barrier off) | established |
| Bulk and isochronous data buffers | no mapping call: `usb_ohci_schedule_bulk` (0x3fa8) writes the transfer's buffer address field into the descriptor as it stands, and `usb_ohci_schedule_iso` calls no mapping routine; `usb_hub.o`, `usb_hid.o`, `usb.o` and `usb_debug.o` never call `usb_dmamap` | not seen | how these buffers reach the controller was not traced; no bulk-class driver is among the members | **unknown** |

What follows from it, and what does not:

- Descriptor words are built and read as host 32-bit values (`sw`/`lw` of whole words, for example the transfer descriptor control word at `usb_ohci_schedule_interrupt` 0x2680 and the done-queue walk at `process_done_queue` 0xa6c). There is no swap of a descriptor field anywhere in `usb_ohci.o`. The only byte swapper the object imports, `bswap_16`, is for USB descriptor fields such as the maximum packet size, which are bytes from the device. Combined with the flag meaning, the controller sees a big-endian host's 32-bit words as the same 32-bit values, and sees data buffers as byte sequences (inferred from the flag text; the bridge-side effect of each flag on this part is the bridge pages' subject).
- The driver never reads the 16-bit frame number in the communication area (it reads the `HcFmNumber` register instead), so the xor-2 rule of the header never arises in this driver. It reads the done-queue head word at area offset `0x84` as a whole word, masks the low four bits as status bits and the rest as a 16-byte aligned address, and zeroes the word after use (`process_done_queue`, read in full; established).
- Whether the two kinds of mapping take the direct 32-bit window (per-device swap bit in the Device register) or a translated map (swap selected per mapping by a PCI address bit on XBridge and PIC, see [the PIC page](../../../devices/pic/README.md)) is **unknown**: it depends on a run-time path of `pcibr_dmatrans_addr` and `pcibr_dmamap_alloc` that was not traced for these two flag values. The requested end state is established; the mechanism is not.
- For comparison, OpenBSD (public `sys/arch/sgi/xbow/xbridge.c`, `2df91d80c104636deeef8124252ddd5951b55fbf`, lines 2456 to 2467) sets both Device swap bits for every device except the SGI IOC3, IOC4 and RAD1, so the OHCI there sees all of memory byte-swapped and the host writes little-endian descriptors. Both conventions drive the same hardware; they are different bridge configurations, not different parts.

## Controller bring-up, in order (`usb_ohci_bus_attach` 0x218 to 0x74c, read in full)

Register names are the OpenHCI 1.0a names; offsets are the specification's.

| # | Access | Value | Note |
|---|---|---|---|
| 1 | read `HcRevision` (0x00) | | only printed at the debug level; never tested. IRIX does not check the revision or the legacy bit. |
| 2 | write `HcCommandStatus` (0x08) | `0x1` (controller reset) | then wait 10 microseconds |
| 3 | read, then write `HcControl` (0x04) | `0` | functional state "USB reset", every list and interrupt-routing bit clear; wait 10 ms. IRIX never checks or hands over the interrupt-routing ownership bit. |
| 4 | write `HcHCCA` (0x18) | bus address of the communication area | |
| 5 | write `HcControl` | `0x3c` | periodic, isochronous, control and bulk list enables set, state still "USB reset" |
| 6 | read, modify `HcFmInterval` (0x34) | largest-data-packet field (bits 30:16) set to `(6 * FI - 1260) / 7`, FI the frame interval read back (reset `0x2edf`) | the specification's formula, so the driver does not rely on the part's reset value of that field |
| 7 | write `HcPeriodicStart` (0x40) | `FI * 9 / 10` (14 bits) | 90 per cent of the frame |
| 8 | build the 32-leaf interrupt endpoint tree (`init_periodic_lists`) | | the communication area's interrupt table is filled here |
| 9 | read, modify `HcControl` | state bits 7:6 = `10` (operational) | |
| 10 | read `HcFmNumber` (0x3c) | up to two reads, 1 ms apart, until the low 16 bits are non-zero | "SOF did not start within 2 ms" fails the attach |
| 11 | write `HcInterruptStatus` (0x0c) | `0xffffffff` | clear everything pending |
| 12 | read, modify `HcInterruptEnable` (0x10) | OR `0xc000001b`: master enable, ownership change, scheduling overrun, writeback done head, resume detect, unrecoverable error | start-of-frame and frame-number-overflow are not enabled; the root-hub status change bit is added later, by the root hub setup |

`HcControlHeadED`, `HcBulkHeadED` and `HcDoneHead` are not written in this routine (the head pointers are set when the first endpoint of each list is opened, and the part supplies `HcDoneHead` itself); not traced further (inferred).

## Root hub: power, over-current, reset (`usb_ohci_rh_init` 0x10b8 and the routines it feeds, read in full)

| Step | What the code does | Grade |
|---|---|---|
| Descriptor A | writes `HcRhDescriptorA` (0x48) = `0x900`: per-port power switching (bit 8), per-port over-current reporting (bit 11), no-power-switching and no-over-current-protection bits clear, power-on-to-power-good time `0`. The port count is read-only; the write keeps the two mode bits at the value the Lucent data sheet gives as the reset state and clears the power-good time from that reset value (`0x10`). | established |
| Descriptor B | writes `HcRhDescriptorB` (0x4c) = `0xffff0000`: every port's power-control mask set, no port marked non-removable. | established |
| Port count | reads descriptor A back, takes the low byte as the number of ports and bits 31:24 as the power-on-to-power-good time. It builds a USB hub descriptor from them with `wHubCharacteristics` zero and the power-good byte set to what it read back (so zero after the write above). | established |
| Port power at start | writes `0x200` to each `HcRhPortStatus` (0x54 + 4n): that is the clear-port-power command, so every port starts unpowered. Waits 10 ms. | established |
| Status change | writes `HcInterruptStatus` = `0x40` (root hub status change), then sets bit `0x40` in `HcInterruptEnable`. | established |
| Power a port | `usb_ohci_set_port_feature` (0x37ac): feature 8 writes `0x100` (set port power). If the caller asked to wait it polls the status every 10 ms, at most 100 times, for the power bit; failing that it reports "did not power up in 1 sec". After it, it waits power-good-time x 2 ms (zero). | established |
| Reset a port | feature 4 writes `0x10` (set port reset), polls every 10 ms up to 100 times for the port-reset status change (bit 20, `0x100000`), clears it by writing it back and waits 10 ms. Failure reports "did not reset in 1 second". | established |
| Over-current | `usb_ohci_rh_event` (0x1594) reads `HcRhStatus` (0x50); on the over-current change bit (bit 17) it writes that bit back to clear it and, when the over-current indicator (bit 1) is set, calls the hub over-current handler. Per port it clears and reports the over-current change (status bit 19, `0x80000`) the same way. Inside `usb_ohci.o` nothing further is done to the hardware on an over-current: port power is not cleared there (what the hub layer's handlers in `usb_hub.o` do was not read). | established |
| Interrupts handled | `usb_ohci_intr` (0x774, read) masks `HcInterruptStatus` with its copy of the enable mask, handles writeback-done-head through `process_done_queue` (writes `HcInterruptStatus` = 2 after clearing the area's done word) and root hub status change, and clears any other bit it finds with a debug line. | established for the reads named; the handler was not traced bit by bit (inferred) |

Suspend and resume (`usb_ohci_bus_suspend` 0x3b14, `usb_ohci_bus_resume` 0x3b7c) set `HcControl` state bits to suspend (`0xc0` ORed in) and back to resume then operational with 10 ms waits; nothing in attach calls them.

## Where the bridge is changed for a USB part

`xbridge_attach` (`xbridge.o`, the block at 0x9c8 to 0xdac; the rest of the function is covered by [the bridge driver page](../bridge-pci-driver-windows.md)) runs after every device on the bus has been attached. It looks at each slot's first function; when the vendor is `0x11c1` and the device is `0x5801` or `0x5802` (Lucent USB host controllers) it:

1. prints the notice "pcibr_attach: <path> Bus holds a usb part - settingbridge PCI_RETRY_HLD to 4" (the missing space is in the shipped string and in the published console log);
2. clears bits 20:16 of the bridge's bus timeout register (offset `0xc0`) and sets the field to 4 (`pcireg_timeout_bit_clr` with `0x1f0000`, `pcireg_timeout_bit_set` with `0x40000`). The field is the PCI retry hold interval in the public OpenBSD header (`xbridgereg.h`, `BRIDGE_BUS_PCI_RETRY_HOLD_*`);
3. reads the Hub register the kernel calls `ixtt` (the II_IXTT timeout register of the Hub's I/O interface), replaces a field in its high word with `0x4e20` (20000) and writes it back (`hubii_ixtt_get`, `hubii_ixtt_set`), and prints "Setting hub ixtt.rrsp_ps field to 0x4e20" with the value read back. The printed name is the read-response prescale, bits 54:32 of the register (23 bits; software expectation for the name, from the kernel's own message; inferred for the position, which comes from the [Bedrock II I/O interface register map](../../../devices/bedrock_ii/registers.md#register-crosstalk_timeout_threshold)). The unit of the prescale is not stated, so what 20000 changes in time is unknown.

It stops at the first matching slot, and the OPTi 82C861 does not trigger it. Both the notice and the second print appear in a published IRIX 6.5.22 console log of a Fuel (see [the placement page](../../../platforms/ip35/usb-ohci.md)). OpenBSD does the retry-hold part for the same two ids with the comment that the USS-302 and USS-312 need a larger retry hold interval (`xbridge.c` lines 2115 to 2133); it does not touch the Hub register. Established for the code and the notice; what the Hub field is and why the part needs it is **unknown**.

## Open

- The attach and bring-up routines of the stand-alone USB driver inside the I/O PROM were not read: it carries strings from the same driver family (`ohci_bus_attach`, `usb_ohci_rh_init`, `kl_usb_install`) but whether it repeats the OPTi write, the retry-hold change or the power-good setting is **unknown**.
- Bit-by-bit handling in `usb_ohci_intr`, the endpoint list head set-up in `usb_ohci_pipe_open`, and error recovery (`usb_ohci_transfer_abort`) were not read.
