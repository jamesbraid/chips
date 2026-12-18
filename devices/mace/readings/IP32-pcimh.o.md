# Readings: `IP32/usr/cpu/sysgen/IP32boot/pcimh.o`

One entry per routine, filed here from the reading batches by binary.

- `pcimh_attach` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x0 (n32).
  **Established.** Builds the PCI host provider and starts the first bus scan. It adds a `pci` vertex under its argument (`hwgraph_path_add` at 0x10) and a `controller` character device node below it with the name prefix `pcimh_` (0x2c), registers the provider function table at `.data`+0x160 (0x3c) and starts the provider (0x44). It installs `mace_pci_error` as the handler of CRIME vector 7 at interrupt level 1 (`setcrimevector` at 0x60); the specification puts the PCI error group in CRIME slot 7. It then allocates one 0x210-byte device record (0x70) for the bridge itself, with bus 0 at +0xc, slot and function bytes at +0xd and +0xe set to 0xff (0x90, 0x8c), vendor and device words at +0x10 and +0x14 set to -1, a zero config pointer at +0x128, the provider vertex at +0x18, its fast info at +0x20 and function table at +0x24 (0xa4, 0xb0), and zero host and secondary-bus words at +0x208 and +0x20c. It registers the record as a device vertex (0xc8, result stored at +0x4), appends it to the device list through the tail pointer at `.sdata`+0x14 (0xd0 to 0xe8; the store at 0xe8 sits in the delay slot of the scan call, so it runs first) and returns the result of `pcimh_scan_bus` on it (0xe4). Basis: the shipped object, with the record layout checked against `IP32_hinv_location` and the scan routines.
  Range: 0x0-0xfc (252 bytes).

- `pcimh_scan_bus` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0xfc (n32).
  **Inferred.** Walks one bus of the PCI host, sizes and assigns each device's address windows and attaches its driver; read from the call and branch list, with the structure taken from the public IRIX source and checked against every call, constant and branch below. Bus 0 is walked over slots 1 to 5 (loop bounds `li 5` at 0x194 and the first-slot test at 0x158); a secondary bus is walked over slots 0 to 32 (`li 32` at 0x150). For each of 8 functions it forms the configuration address word as bit 31, bus in bits 23:16, slot number in bits 15:11 and function in bits 10:8 (shifts at 0x17c, 0x1c0 and 0x1ec, `lui 0x8000` at 0x174; `pcimh_config_ptr_get` adds the register offset) and reads the vendor word (offset 0, two bytes, 0x200), the device word (offset 2, 0x220) and the header-type byte (offset 0xe, 0x234); a vendor of 0 or 0xffff ends the slot on function 0 and skips the function otherwise (0x20c, 0x214), header-type bit 7 (0x324) says whether more functions follow, and a header type of 1 (a PCI-to-PCI bridge, 0x248) is only recorded in a bitmap and not configured here. For a type-0 device it allocates a 0x210-byte record (0x25c), fills the bus, slot, function, vendor, device and bridge-parent fields, registers it (0x2bc), optionally runs `do_bist_for` when `enable_pci_BIST` is set (0x2ec), prints the report line when `showconfig` is set, and appends it to the device list (0x31c). For each of up to six base-address registers it writes all ones and reads back (`pcimh_config_ptr_setget`, a1 = offset, a3 = -1 at 0x350), stops on a read of 0 or all ones (0x35c, 0x36c), takes bit 0 as I/O or memory, derives the size from the lowest set address bit with a floor of 4 KB (0x3a4), advances a bump allocator (memory from 0x80000000, I/O from 4, both in `.sdata`) to a size-aligned address and writes that back (0x3e8); for a 64-bit memory register the following register is zeroed (0x430, a3 = 0). It sizes the expansion ROM at offset 0x30 the same way with write 0, write `0xfffff000` (0x44c, 0x46c) and writes the assigned address (0x4d4). It then sets cache-line size 0x20 (offset 0xc, 0x508) and latency timer 0x30 (offset 0xd, 0x51c), ORs 7 into the command word (I/O, memory and bus-master enable, `ori 7` at 0x53c, write at 0x54c) and calls `pciio_device_attach` (0x55c). When a bridge was seen it finishes by calling `pcimh_scan_subbus` (0x5d4). The `cmn_err` calls at 0x688, 0x6bc, 0x6e8, 0x6fc and 0x714 print the report and are reached only through branches on `showconfig` (0x134, 0x2d8, 0x3f4, 0x4f4, 0x5e0). Not read instruction by instruction: the loop exits and the per-iteration register use.
  Range: 0xfc-0x72c (1584 bytes).

- `pcimh_scan_subbus` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x72c (n32).
  **Inferred.** Finds each PCI-to-PCI bridge (header type 1) on a bus, programs it with fresh bus numbers and address ranges and recursively scans the bus behind it. It uses the same slot, function, vendor and header-type reads as `pcimh_scan_bus` (0x7fc, 0x81c, 0x830) and skips every header type other than 1 (0x844). For a bridge it allocates and registers a 0x210-byte record (0x858, 0x8c0), runs `do_bist_for` when `enable_pci_BIST` is set (0x8e0), rounds the memory bump pointer up to 1 MB and the I/O pointer up to 4 KB when they have moved from their starting values (0x8ec to 0x928, constants `0xfffff` and `0xfff`), and writes the bridge's configuration: command byte 0x87 (0x938), cache line 8 (offset 0xc), latency 0x30 (offset 0xd), primary bus (offset 0x18), a new secondary bus from the global bus counter (offset 0x19, 0x988), subordinate bus 0xff (offset 0x1a), secondary latency 0x30 (offset 0x1b), the memory base and I/O base from the bump pointers (offsets 0x20, 0x1c, 0x30), memory limit 0xfff0, I/O limit 0xf0, upper I/O limit 0xffff, prefetchable base 0xfff0 and limit 0 (offsets 0x22, 0x1d, 0x32, 0x24, 0x26) and zero upper prefetchable base (offset 0x28, four bytes). The call at 0xa8c writes offset 0x2c with size 0, which `pcimh_config_ptr_set` turns into a read-modify-write of the word with nothing changed (see that entry). It then ORs 0x87 into the command word (read at 0xa9c, `ori 0x87` at 0xaac, write at 0xabc), attaches the bridge (0xac8), scans the secondary bus recursively (0xad0) and rewrites the subordinate bus number and the three limits from the final bump pointers (offsets 0x1a, 0x22, 0x1d, 0x32 at 0xae4, 0xb04, 0xb24, 0xb40).
  Range: 0x72c-0xbb8 (1164 bytes).

- `do_bist_for` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0xbb8 (n32).
  **Established.** Runs a PCI device's built-in self test when `pcimh_scan_bus` or `pcimh_scan_subbus` asks for it (`enable_pci_BIST`, default off). It reads the BIST byte (config offset 0xf, 0xbd8); a clear bit 7 means the device has none, so it prints a line when `showconfig` is set and returns (0xbf4). Otherwise it writes 0x40 to start the test (0xc14), then up to 3000 times waits 1000 microseconds (`drv_usecwait(0x3e8)` at 0xc24) and rereads the byte until bit 6 clears (0xc34, 0xc44, loop bound 0xbb8 at 0xc6c and 0xc78). If it ran out it raises an alert-level message (0xcfc); if the low four bits are non-zero it raises an alert with the code (0xd10); on a zero code it prints a pass line when `showconfig` is set (0xd20). It returns nothing the callers use.
  Range: 0xbb8-0xd48 (400 bytes).

- `pcimh_piomap_alloc` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0xd48 (n32).
  **Established.** Allocates and fills a 0x1c-byte PIO map record without touching the bus. `kmem_zalloc` (0xd6c) is asked to sleep or not according to bit 1 of the flags argument (`andi 2` at 0xd5c); on failure the null result is returned (0xda4). The record gets the flags at +0x0 (0xd94), the device vertex at +0x4 (0xda0), the space code at +0xc (0xd9c), the PCI offset at +0x10 (0xd98) and the maximum mapping size at +0x14 (0xd80); `pcimh_piomap_addr` reads the same offsets back.
  Range: 0xd48-0xdac (100 bytes).

- `pcimh_piomap_addr` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0xdc8 (n32).
  **Established.** Turns a PIO map plus an extra offset and length into a kernel address by calling `pcimh_piotrans_addr` (0xdf0) with the record's device (+0x4), space (+0xc), PCI offset plus the argument offset (+0x10 plus a1) and flags (+0x0); the descriptor argument is 0 and the length is passed through. Returns that result (0xdfc).
  Range: 0xdc8-0xe04 (60 bytes).

- `pcimh_piotrans_addr` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0xe0c (n32).
  **Inferred.** Translates a PCI address on a device into a CPU-accessible kernel address. Read from the call and branch list and the constants it compares, with the structure from the public IRIX source. It fetches the device record (`device_info_get` at 0xe2c). Space code 7 is configuration space and returns the record's config pointer (+0x128) plus the offset (branch at 0xe40, result at the return at 0xed0). Codes 8 to 13 select one of the six base-address windows and codes 20 to 25 one of six software-allocated windows (`a2 - 8`, `a2 - 14` at the loads from +0x12c to +0x138); each window record is 16 bytes (space, size, PCI address, cached kernel address) starting at +0x12c, and the expansion ROM record sits at +0x1ec to +0x1f8. If the window already has a cached kernel address it is returned plus the offset (0xeec to 0xef8, 0xf00). For I/O (code 2) and memory (code 4) it uses a fixed uncached CPU address when the window ends inside 32 MB (compares against `0x2000000` at 0x1090 to 0x10a4 for I/O and 0x1118 to 0x1138 for memory) and `peer_peer_dma` is zero (0xf2c): I/O at `0x18000000 + addr` in KSEG1 (`lui 0x1800` at 0x10b4) and memory at `0x1a000000 + (addr - 0x80000000)` (`lui 0x9a00` at 0x10f0, the same sum after the wraparound), and a memory address below 0x80000000 gives 0 (0x10cc). Otherwise it allocates uncached kernel pages with `kvalloc` (flags 0x80011, 0xf6c), fills each page-table entry with the page frame of the high CPU window address (I/O at `0x100000000`, memory at `0x280000000` plus the offset above 0x80000000; the 64-bit bases are loaded from the literal pool at 0xf38 and 0x1034; their values here are the public source's), ORing flag bits `0x78000002` and `0x80000004` into the entry with load-linked and store-conditional loops (0xfc0 to 0xfe4) and writing the frame number from bit 6 up (0xfe8 to 0x100c), then caches the result in the window record (0xea8) and returns it plus the offset. These CPU windows agree with the CPU-window table on the PCI page. What the two flag words mean in the page-table format is inferred.
  Range: 0xe0c-0x11b0 (932 bytes).

- `pcimh_piospace_alloc` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x11b0 (n32).
  **Established.** Lets a driver reserve an extra I/O or memory range on the PCI bus after the scan. It refuses with -1 and a message on a zero size (0x1320), when a PCI-to-PCI bridge exists on the system (the bus counter at `.sdata`+0x18 is non-zero, 0x1200; the message at 0x1330), or for a space code other than I/O (2), memory (4) or the 32-bit memory alias (5, treated as memory at 0x12ec; message for anything else at 0x136c). It looks for an unused software-allocated window record among the six at +0x190 onward (loop to 0xc at 0x1234, 0x123c), refusing when none is free (0x1348). The alignment is raised to at least 0x1000 (0x1268); under `spl7` (0x1274, `splx` at 0x12a8) it rounds the I/O or memory bump pointer up to the alignment, takes the address and adds the size, stores space, address and size in the window record (0x12b8, 0x12bc, 0x12c4) and returns the address. Freed space is not reused (see `pcimh_piospace_free`).
  Range: 0x11b0-0x137c (460 bytes).

- `pcimh_piospace_free` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x137c (n32).
  **Inferred.** Releases a software-allocated PCI window record. A space code 20 to 25 (`a1 - 20 < 6` at 0x13b0) names the record directly; otherwise the I/O or memory code (2, or 5 treated as 4, 0x13b8, 0x13c0) is searched for in the six records at +0x18c onward by matching space and PCI address (loop at 0x13d0 to 0x13ec). The chosen record's four words (space, size, cached address, PCI address) are zeroed (0x141c to 0x142c). Nothing is returned to the bump allocator, so the address range is lost. Read from the facts list; the match order is not traced beyond the two compares.
  Range: 0x137c-0x1438 (188 bytes).

- `pcimh_dmamap_alloc` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x14c8 (n32).
  **Established.** Allocates a 12-byte DMA map record. It looks up the device's PCI info (`pciio_info_get` at 0x14dc), calls `kmem_zalloc(12)` (0x14f4) with no-sleep chosen by bit 1 of the flags (`andi 2` at 0x14ec), and on success stores the flags at +0x0 (0x151c), the device vertex at +0x4 (0x1534) and the slot number from `pciio_info_slot_get` at +0x8 (0x1520, 0x1528). A failed allocation returns the null result (0x1514).
  Range: 0x14c8-0x1538 (112 bytes).

- `pcimh_dmamap_addr` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x1554 (n32).
  **Established.** Maps a physical address for DMA by applying `pcimh_endian_apply` (0x1568) to it with the map's device (+0x4) and flags (+0x0), and returns that value (0x1574). No length check and no table: the PCI-visible address is the physical address with the endian-view bit adjusted.
  Range: 0x1554-0x157c (40 bytes).

- `pcimh_dmamap_list` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x157c (n32).
  **Established.** Converts a list of physical address and length pairs into PCI-visible DMA addresses. With bit 2 of the flags set it edits the list in place, otherwise it creates a new list (`alenlist_create` at 0x16a8, chosen by the test at 0x15b0). It resets the source cursor (0x15c0) and loops over each pair (`alenlist_get` at 0x15dc and 0x1690), passes the address through `pcimh_endian_apply` with the map's device and the flags (0x161c), and either replaces the entry (0x163c) or appends it to the new list (0x1670). A new list consumes the source with `alenlist_done` (0x16c4); on a failed replace or append the new list is destroyed (0x16d4) and 0 is returned. Lengths are never changed.
  Range: 0x157c-0x16e4 (360 bytes).

- `pcimh_dmatrans_addr` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x16ec (n32).
  **Established.** Same translation as `pcimh_dmamap_addr` without a map: calls `pcimh_endian_apply` (0x16fc) with the physical address, the device vertex and the flags and returns the result (0x1708).
  Range: 0x16ec-0x1710 (36 bytes).

- `pcimh_dmatrans_list` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x1710 (n32).
  **Established.** Same list conversion as `pcimh_dmamap_list`, taking the device vertex as the first argument instead of a map: in-place when bit 2 of the flags is set (test at 0x173c), otherwise into a new list (`alenlist_create` at 0x1838), applying `pcimh_endian_apply` to each address (0x17ac), replacing (0x17cc) or appending (0x1800), and destroying the new list on failure (0x1864).
  Range: 0x1710-0x1874 (356 bytes).

- `pcimh_flush_buffers` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x188c (n32).
  **Established.** Requests a flush of the PCI bridge's read buffers. When either kernel variable `ip32_pci_enable_prefetch` (0x1898) or `ip32_pci_flush_prefetch` (0x18a0) is non-zero it writes 1 through `pciio_pio_write32` to `0xbf08000c`, which is physical `0x1f08000c`, the host bridge read-buffer flush and revision register (0x18ac); otherwise it does nothing. It returns 0 either way (0x18bc). In the stock tuning file of the public source `ip32_pci_enable_prefetch` is 0 and `ip32_pci_flush_prefetch` is 1, so the write happens by default; the shipped object's own tuning file was not checked.
  Range: 0x188c-0x18c4 (56 bytes).

- `pcimh_endian_apply` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x18c4 (n32).
  **Established.** Picks the byte-swap view of a DMA address by setting or clearing bit 30 (`0x40000000`) of it. The device record's stored endian setting (+0x200, 0x18e4) is applied first: 0, the zeroed default, sets the bit (0x1938), 1 clears it (0x1940). The flags then override: bit 13 (`0x2000`, test at 0x18e8) sets it and bit 12 (`0x1000`, 0x1910) clears it, the clear taking priority when both are given. PCI bus-master addresses with bit 30 set are the native, unswapped view of host memory and those with it clear the byte-swapped view (the DMA windows on the PCI page), so the default is the native view.
  Range: 0x18c4-0x194c (136 bytes).

- `pcimh_intr_alloc` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x194c (n32).
  **Established.** Prepares a PCI interrupt connection. It asks `mace_ivecs` for the bit set of MACE interrupt vectors that the device's requested lines (a2) reach (0x1978) and `mace_level` for the priority code (0x1988); if the vector set is empty it returns null (0x1990). Otherwise it allocates a 0x38-byte record (0x199c) and fills it: flags 0 (+0x0), device vertex (+0x4), descriptor (+0x8), requested lines (+0xc), vector set (+0x30) and level (+0x34); `pcimh_intr_connect` and `pcimh_intr_disconnect` use +0x10 and +0x14 for the handler and its argument.
  Range: 0x194c-0x19f0 (164 bytes).

- `pcimh_intr_connect` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x1a0c (n32).
  **Established.** Hooks a handler to every vector in the connection's vector set. It stores the handler at +0x10 and its argument at +0x14 of the record (0x1a0c, 0x1a10), then for each of vectors 0 to 15 whose bit is set in +0x30 calls `setcrimevector(vector, level (+0x34), handler, argument, 0)` (0x1a74). A refusal prints an alert naming the vector and level (0x1b0c). It returns 0 when at least one vector was set and none failed, otherwise -1 (0x1ad4, 0x1ad8, 0x1aec). The vector numbers are CRIME interrupt bits.
  Range: 0x1a0c-0x1b1c (272 bytes).

- `pcimh_intr_disconnect` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x1b1c (n32).
  **Established.** Undoes `pcimh_intr_connect`. For each vector 0 to 15 in the record's vector set (+0x30) it calls `unsetcrimevector(vector, handler)` with the stored handler from +0x10 (0x1b50); a zero result prints an alert with the vector (0x1bc0). Only after the loop does it clear the handler and its argument (0x1b94, 0x1b9c). The public source passes no handler to the unset call, so the shipped object differs from the source in this routine.
  Range: 0x1b1c-0x1bd0 (180 bytes).

- `mace_ivecs` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x1bd8 (n32).
  **Established.** Maps a device's requested PCI interrupt lines (bit 0 INTA to bit 3 INTD) to the bit set of CRIME interrupt vectors they reach. For a device on a secondary bus (host pointer +0x208 and bus byte +0xc both non-zero, 0x1be0, 0x1bf8) it rotates the line mask left by the slot number modulo 4 within four bits (0x1bec to 0x1c10) and recurses on the bridge's own record (0x1c14), which models the usual INTA to INTD swizzle across a bridge. Otherwise it looks each requested line up in a table of one byte per line at `.data`+0x0, four bytes per slot, indexed by slot - 1 (0x1c30 to 0x1c78), and ORs `1 << vector`. The table is, by slot: 1 gives 8 for INTA and 0 for the others; 2 gives 9 and 0s; 3 gives 10, 13, 14, 15; 4 gives 11, 15, 13, 14; 5 gives 12, 14, 15, 13 (bytes dumped from `.data`). Vectors 8 and 9 are the two SCSI inputs, 10 to 12 the slot INTA inputs and 13 to 15 the shared lines, which matches the interrupt routing table on the platform page; the unlisted INTB to INTD entries of slots 1 and 2 are zero in the table, so a request for them would select vector 0.
  Range: 0x1bd8-0x1c90 (184 bytes).

- `mace_level` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x1c90 (n32).
  **Established.** Chooses the CRIME interrupt priority code for a PCI interrupt from the device descriptor. It uses the passed descriptor, or the device's default (`device_desc_default_get` at 0x1c9c) when none is given, then reads its interrupt software level (`device_desc_intr_swlevel_get` at 0x1cc0) and compares it with the addresses of the kernel's `spl0`, `spl1`, `spl3`, `spl5`, `spl6` and `spl7` (branches 0x1ce8 to 0x1d24). The result is 0 for `spl0`, 3 for `spl7` and 1 for every other case, including a missing descriptor or level (return at 0x1cb8, the `li 3` at 0x1d2c). The value is the level argument of `setcrimevector` in `pcimh_intr_connect`.
  Range: 0x1c90-0x1d70 (224 bytes).

- `pcimh_endian_set` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x1da4 (n32).
  **Established.** Records the DMA endian setting requested for a device. It stores its third argument in the device record at +0x200 (`device_info_get` at 0x1db0, store at 0x1dbc) and returns it (0x1dc8). The first argument after the vertex, the device's native endianness, is ignored. `pcimh_endian_apply` reads the value back.
  Range: 0x1da4-0x1dd0 (44 bytes).

- `pcimh_config_get` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x1dd8 (n32).
  **Established.** Reads a configuration register of a registered device. It fetches the device record (`device_info_get` at 0x1de8), takes its configuration address (+0x128, 0x1df0) and returns `pcimh_config_ptr_get` of it with the register offset and size (0x1df8).
  Range: 0x1dd8-0x1e10 (56 bytes).

- `pcimh_config_ptr_get` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x1e2c (n32).
  **Established.** Reads 1, 2 or 4 bytes of configuration space. Under `spl7` (0x1e4c, `splx` at 0x1e80) it writes the configuration address plus the register offset with its low two bits cleared (`andi 0xfc` at 0x1e58) to `0xbf080cf8` with `pciio_pio_write32` (0x1e64) and reads the data word from `0xbf080cfc` with `pciio_pio_read32` (0x1e70). It then shifts the word right by 8 times the low two bits of the offset (0x1e8c to 0x1eb0) and, for sizes under 4, masks it to the requested width (0x1ea0, 0x1ebc). It never issues a byte or halfword access to the data port; narrow reads are done in software on a whole word.
  Range: 0x1e2c-0x1edc (176 bytes).

- `pcimh_config_set` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x1edc (n32).
  **Established.** Writes a configuration register of a registered device: fetches the device record (0x1ef0), takes its configuration address (+0x128, 0x1ef8) and returns `pcimh_config_ptr_set` of it with the offset, size and value (0x1f04).
  Range: 0x1edc-0x1f1c (64 bytes).

- `pcimh_config_ptr_set` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x1f1c (n32).
  **Established.** Writes 1, 2 or 4 bytes of configuration space with whole-word cycles. Under `spl7` (0x1f88 and 0x1fd4, `splx` at 0x2008) it writes the configuration address plus the offset with its low two bits cleared to `0xbf080cf8` (0x1f98, 0x1fe4) and, for sizes under 4 (0x1f54), first reads the data word from `0xbf080cfc` (0x1fa0), keeps the bytes outside the written field, shifts the new value into place and ORs it in; the final word goes to `0xbf080cfc` (0x1ff8). When the register offset with low bits cleared is 4 (the command and status word) the old word is masked to its low 16 bits first (`andi 0xffff` at 0x2024), so a write never stores ones into the status half. A size of 0 gives an empty field mask and so rewrites the word it read unchanged; `pcimh_scan_subbus` makes such a call for offset 0x2c.
  Range: 0x1f1c-0x2028 (268 bytes).

- `pcimh_config_ptr_setget` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x2028 (n32).
  **Established.** Writes a configuration register and reads it straight back: calls `pcimh_config_ptr_set` (0x2044) and then `pcimh_config_ptr_get` (0x2054) with the same configuration address, offset and size, returning the read value (0x2068). It is how the scan routines size base-address registers (write all ones, read the sizing bits back).
  Range: 0x2028-0x2070 (72 bytes).

- `pciio_pio_read8` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x2080 (n32).
  **Established.** Byte read through a delay wrapper. Under `spl7` (0x208c) it waits `ip32_pio_predelay` microseconds (`us_delay` at 0x2098), loads the byte (`lbu` at 0x20a4), waits `ip32_pio_postdelay` microseconds (0x20a8), restores the level (0x20b4) and returns the byte. The public source's own comment says these delays are a workaround for a CRIME 1.1 fault that can issue extra reads towards MACE, and that the delay after the read stops following back-to-back writes from hanging MACE; the stock tuning file of the public source sets both delays to 5. The shipped object's own tuning values were not checked. Most MACE and PCI register reads in the IP32 kernel go through these four accessors; a few routines (LED, timer, bus probes) use plain loads.
  Range: 0x2080-0x20d0 (80 bytes).

- `pciio_pio_read16` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x20d0 (n32).
  **Established.** Halfword read through the same delay wrapper as `pciio_pio_read8`: `spl7` (0x20dc), `us_delay(ip32_pio_predelay)` (0x20e8), `lhu` (0x20f4), `us_delay(ip32_pio_postdelay)` (0x20f8), `splx` (0x2104), then returns the halfword.
  Range: 0x20d0-0x2120 (80 bytes).

- `pciio_pio_read32` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x2120 (n32).
  **Established.** Word read through the same delay wrapper as `pciio_pio_read8`: `spl7` (0x212c), `us_delay(ip32_pio_predelay)` (0x2138), `lw` (0x2144), `us_delay(ip32_pio_postdelay)` (0x2148), `splx` (0x2154), then returns the word.
  Range: 0x2120-0x2170 (80 bytes).

- `pciio_pio_read64` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x2170 (n32).
  **Established.** Doubleword read through the same delay wrapper as `pciio_pio_read8`: `spl7` (0x217c), `us_delay(ip32_pio_predelay)` (0x2188), `ld` (0x2194), `us_delay(ip32_pio_postdelay)` (0x2198), `splx` (0x21a4), then returns the doubleword. The ISA interrupt mask and the PS/2 registers are read through this accessor.
  Range: 0x2170-0x21c0 (80 bytes).

- `pciio_pio_write8` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x21c0 (n32).
  **Established.** Byte store, two instructions: the `sb` of the first argument to the address in the second (0x21c4) in the delay slot of the return. No delay and no level change, unlike the reads.
  Range: 0x21c0-0x21c8 (8 bytes).

- `pciio_pio_write16` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x21c8 (n32).
  **Established.** Halfword store of the first argument to the address in the second (`sh` at 0x21cc, in the delay slot of the return). No delay and no level change.
  Range: 0x21c8-0x21d0 (8 bytes).

- `pciio_pio_write32` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x21d0 (n32).
  **Established.** Word store of the first argument to the address in the second (`sw` at 0x21d4, in the delay slot of the return). No delay and no level change; the configuration address and data ports are written through it.
  Range: 0x21d0-0x21d8 (8 bytes).

- `pciio_pio_write64` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x21d8 (n32).
  **Established.** Doubleword store of the first argument to the address in the second (`sd` at 0x21dc, in the delay slot of the return). No delay and no level change.
  Range: 0x21d8-0x21e0 (8 bytes).

- `mace_pci_error` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x21e0 (n32).
  **Established.** The handler of CRIME vector 7, the MACE PCI error group. It reads the error flags at `0xbf080004` (0x21f4), then the error address at `0xbf080000` (0x2204), and writes 0 to the flags (0x2218) before looking at either value, which clears every flag software can clear. If the flags show a master abort on a configuration cycle with a valid master-abort address (flags `& 0x80180000` equal to 0x80180000, 0x2230) it returns silently unless the `pcimh_verbose` variable is non-zero (0x22f8). With none of the four address-valid bits (`0xf0000`, 0x2240) it prints an alert "no PCI address logged" only when `pcimh_verbose` is set (0x230c, 0x259c) and returns. Otherwise flag bit 20 (config space, tested through `dsll32` by 11 at 0x2244) selects the configuration decode: the slot is the lowest of 1 to 5 whose address bit `11 + slot` is set (loop 0x225c to 0x2284), the function is address bits 10:8 and the register bits 7:0; it walks the device list for a bus-0 record with that slot and function, where function 0 matches a single-function device (0x22b8 to 0x22e4), and prints "Config reg ... for <vertex>" (0x2508) for a match, the "no device present" form when none matches (0x2468 with a function, 0x24cc without), or the form that names no slot when no address bit from 12 to 16 is set (0x24a8 with a function, 0x24f4 without). With bit 20 clear it takes space 4 (memory) when flag bit 21 is set and 2 (I/O) otherwise (0x2330, 0x2424), looks through the devices' six base-address windows (winmap at +0x1fc, windows from +0x12c, 16 bytes each) for one of that space containing the error address (0x238c to 0x23d4), fills an error record with the address and the slot, and calls `pciio_error_handler` with mode 2 when the saved status register has a previous-mode bit (`& 0x18` at 0x23f8) set and 1 otherwise (0x2408). When the handler returns 9 (compare at 0x2410), the code for unhandled, it prints "Address owned by <vertex>" naming the window (0x25fc); any other return ends silently. With no matching window it prints "(no associated PCI device)" (0x257c). The error-flag names printed with `%r` come from a decode table at `.data`+0x70.
  Range: 0x21e0-0x261c (1084 bytes).

- `IP32_hinv_location` in `IP32/usr/cpu/sysgen/IP32boot/pcimh.o` at 0x261c (n32).
  **Established.** Returns the device's hardware-inventory location word for the O2. After `device_info_get` (0x2624) it loads the three bytes of the device record at +0xc (bus), +0xd (slot) and +0xe (function) and returns `bus << 16 | function << 8 | slot` (0x264c).
  Range: 0x261c-0x2654 (56 bytes).
