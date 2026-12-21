# What the IP35 PROM's IOC4 serial-DMA diagnostic programs and expects

The IP35 CPU PROM 6.210 `serial_dma` diagnostic loops UART port 0 of an IOC4 back to itself through DMA rings behind a
PIC and checks 126 received ring entries against a fixed pattern; this page records every store its IOC4 path issues and every value
it waits for. A second path, which reads as the IOC3 variant, is summarised at the end. Ratings follow [AGENTS.md](../../../AGENTS.md): established, observed, software expectation, inferred, approximation, unknown. Nothing was run.

Image: unpacked IP35 PROM segment (sha256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`, load address
`0xc00000001fc00000`; addresses are image addresses). Global pointer `0xc00000001fd6f740`. Register names for the IOC4
are the ones in [devices/ioc4](../../ioc4/registers.md); PIC offsets are from the head's window base. All IOC4 stores
are 32-bit unless noted.

## Where it starts (established)

- Entry `0x1fc46fa0`. It returns 0 at once if the low nibble of its mode word is 2 (`0x1fc46fd8`), as `bridge_sanity`
  does. Name string "serial_dma" (`0x1fc85838`); banner "Running %s diag (Bridge base = 0x%08x  PCI dev = %d)".
- It finds the IOC4 and its configuration window with the PCI helpers `0x1fc45f7c` and `0x1fc45d10` (not read here),
  then requests an 8 KiB buffer from the PROM's bump allocator (`0x1fc47514` calling `0x1fc456a0`). The allocator
  returns an uncached node-memory address: `0xa800000000000000 | (nasid << 33) | (cursor & 0xffffffffff)`
  (`0x1fc456f0` to `0x1fc45710`).
- Ring base `B = (allocation + 0x1000) & ~0xfff` (`0x1fc47530` to `0x1fc47538`), so `B` is 4 KiB aligned and the
  8 KiB beyond it stays inside the allocation. The 8 KiB at `B` is zeroed (`0x1fc45c08`), then each of the four ports'
  TX ring (`B + 0x800 * n`) is filled with 126 entries (`0x1fc45b90`).
- TX entry for index `i` (8 bytes, big-endian memory order): data bytes `D C B A` shifted by `p = 4 * (i mod 3)`, that is
  `0x41 + p` to `0x44 + p` in the order `p+3, p+2, p+1, p+0` ("DCBA", "HGFE", "LKJI" repeating), then four status bytes
  `0x40`. The public Linux driver names `0x40` in a TX status byte "byte is valid" (`IOC4_TXCB_VALID`,
  `drivers/tty/serial/ioc4_serial.c`, linux-mips `c9bace5bce3ea330dec7696e4bf54b2f48b5cba8`, line 190).

## Register programming (established)

In order, from `0x1fc47578` (IOC4 base `a0`, PIC window `a1`, `B` in `a2`):

1. `+0x28` (`int_out`): read, clear bit 30, write back. `+0x20` (`sio_cr`) = 8.
2. `+0x38` = 0, `+0x34` = `0x000fff7f`, `+0x30` = `0x001000f0` (the GPIO data, clear and set words).
3. The UART initialiser `0x1fc45624` on the four UART blocks (`+0x380`, `+0x388`, `+0x390`, `+0x398`): divisor
   latch `0x01ad` (429), FIFO control 7, line control 7, modem control 3, as already recorded in
   [uart-clock.md](../../ioc4/uart-clock.md). Then byte stores to each block at `+1` = 0, `+7` = 8, `+4` = 3, `+2` = 7
   then 1.
4. Reset all four channels: control words `+0x310`, `+0x32c`, `+0x348`, `+0x364` = `0x80000000` (`0x1fc455d4`).
   Zero the sixteen pointer words from `+0x314` (`0x1fc45578`), then the same routine writes `0x000201ff` to the four
   control words.
5. Modem control (`UART+4`) of every port = `0x13` (loopback, DTR, RTS) and the four port shadow words (`+0x328`,
   `+0x344`, `+0x360`, `+0x37c`) = `0x13000000`; when the low nibble of the mode word is 4 the values are `3` and
   `0x03000000` instead (`0x1fc4763c` to `0x1fc47674`).
6. `0x1fc454f4(ioc4, pic, B)`:
   - PIC `+0x84` (low word of `DIR_MAP`) = `((B >> 31) & 0x1ffff) | ((II widget-control & 0xf) << 20)`: the 17 address
     bits 47:31 of `B` and the host widget number read from `+0x1400020` of the local block
     ([prom-host-xio-port.md](../../../software/firmware/ip35/prom-host-xio-port.md)).
   - `+0x300` = `0x80000000 | (low 32 bits of B)` and `+0x308` = `0x80000000 | (low 32 bits of B + 0x1000)`: the ring
     base words for the port pairs 0/1 and 2/3. The high words `+0x304` and `+0x30c` are **not** written. Bit 0 of both
     is clear, which the public Linux header defines as 1 KiB rings (`IOC4_SBBR_L_SIZE`, same file, line 195): the four
     rings of a pair are a 1 KiB TX ring at `B + 0x800 * n` and a 1 KiB RX ring at `+0x400` of it. The producer value the
     PROM writes below, `0x3f8`, is the largest index of a 1 KiB ring (bits 9:3), so this agrees (established: the code;
     the 1 KiB meaning of bit 0 is the Linux header's).
   - RX timer words `+0x324`, `+0x340`, `+0x35c`, `+0x378` = `0xfff`.
   - Control words `+0x310`, `+0x32c`, `+0x348`, `+0x364` = `0x100201ff`: the `0x000201ff` of step 4 plus bit 28
     (ring DMA enable, as named in the [IOC4 page](../../ioc4/README.md)).
   - `+0x08` (`sio_ir`) = `0xffffffff`, `+0x18` (`sio_iec`) = `0xffffffff`.
7. `+0x314` (port 0 TX producer) = `0x3f8` (`0x1fc47688`): entries 0 to 126; 126 were filled, so entry 126 is all zero,
   status byte 0 (`IOC4_TXCB_INVALID` in the Linux header, line 189).

## What it waits for (established)

- First poll: the 64-bit word at `B + 0x7e8` (entry 125 of port 0's RX ring) is loaded (`0x1fc4768c`). The literal
  `0x80808080` is read from the global table (`0x1fd6f740 - 32040`); the test is `(word & 0x80808080) == 0x80808080`:
  all four status bytes of that entry have bit 7 set. If it fails, the PROM calls its delay helper `0x1fc6b79c(100)` and
  tries again, up to `0xc350` (50000) times (`0x1fc476a0` to `0x1fc476c4`). A timeout prints "serial_dma: Timeout on uartA
  dma ...." (`0x1fc47a38`) and carries on. Bit 7 is `IOC4_RXSB_DATA_VALID` in the Linux header (line 184).
- Then it clears the four control words, restores modem control to 3, and calls the receive checker `0x1fc4572c` for
  port 0. For each of up to 126 entries starting at port 0's RX ring (`B + 0x400`) the checker loads the 64-bit entry
  and requires `(entry & 0xffffffffc0c0c0c0)` to equal the expected data word with `0xc0c0c0c0`: the four data bytes exactly
  `DCBA`, `HGFE`, `LKJI` repeating as above, and in each status byte both bit 7 and bit 6 set (`0x1fc45810` to
  `0x1fc4582c`; the mask literal `0xc0c0c0c0` is at `0x1fd6f740 - 32048`). Bit 6 is `IOC4_RXSB_MODEM_VALID` in the
  Linux header (line 183), so the PROM expects loopback data to arrive with data-valid and modem-valid both set;
  the Linux driver itself accepts either (`RING_ANY_VALID`, line 603) and does not say which a loopback receive sets. It
  prints "Serial DMA uart%c exp: %lx recv: %lx (offset %02x)" for each mismatch and stops after four.
- If the checker reports a mismatch and the saved flag at stack `+168` is zero, the diagnostic returns status 75
  (`0x4b`, `0x1fc479f8`); this is the `diag_rc = 75` a failed run prints.

## What this shows about the hardware

- The PROM drives only port 0. The other three ports are programmed and reset but sent no data.
- The expected order of events is: DMA of the TX ring through the PIC direct window (`DIR_MAP` offset plus bit 31 of the
  PCI address), UART loopback inside the IOC4, DMA of the RX ring back, with data-valid set by entry 125 before the
  PROM reads it. Which entries arrive and with which status bits is the PROM's expectation (**software expectation**);
  it is not a measurement of a real IOC4.
- Unknown: the receive status byte a real IOC4 writes for a loopback byte (`0x80`, `0xc0`, or something else). The PROM
  expects `0xc0` in all 126 entries but polls only for `0x80` in entry 125, so a part that wrote `0xc0` for data bytes and
  `0x80` for the polled entry would also pass the poll. Route: a bus capture of one run on hardware.

## The second path (inferred to be the IOC3 variant)

The code from `0x1fc4716c` to `0x1fc47390` and its poll to `0x1fc473d0` is a second implementation of the same test. Read from the listing (**established** for what the instructions do, **inferred** for the part it serves):

- It does not allocate. It takes the buffer pointer from the global where the path above stores its allocation (`0x1fc47528`), rounds it the same way, passes 4 to the zeroing helper `0x1fc45c08` where the path above passes 8, and fills only port 0's TX ring (one call to `0x1fc45b90`; the path above makes four).
- Its IOC register offsets are the IOC3's, not the IOC4's: it clears bit 30 of `+0x2c` (`int_out` in [devices/ioc3](../../ioc3/registers.toml)), writes `0x7805e` to `+0x28` (`sio_cr`), `0x3000c0` to `+0x34` (`gpcr_s`), `0xfff7f` to `+0x38` (`gpcr_c`), zero to `+0x3c`, and its UART byte stores sit at `+0x20179` and following (the IOC3's UART A is at `+0x20178`). The IOC4 path uses `+0x20`, `+0x28`, `+0x30` to `+0x38` and UART blocks at `+0x380`.
- The wait is the same shape as above: the 64-bit word at `+0x7e8` of the buffer must have bit 7 set in all four status bytes (`0x80808080`), polled up to `0xc350` times with a delay of 100 between polls; a timeout prints the same message and goes to `0x1fc47a00`. It then calls the receive checker `0x1fc4572c` on the buffer.
- Unknown: which identification dword and helper result select this path (the helpers `0x1fc45f7c` and `0x1fc45d10` were not read), and what the IOC3 DMA ring layout it assumes is. Route: read `0x1fc45f7c`, `0x1fc45d10` and `0x1fc45ae0`, `0x1fc45a2c`, `0x1fc45990` (the register writers it calls), then compare with the IOC3 page.

## Sources

- IP35 CPU PROM 6.210 (unpacked segment sha256 above): `0x1fc454f4` to `0x1fc45710`, `0x1fc4572c` to `0x1fc458d4`,
  `0x1fc46fa0` to `0x1fc47a50` (the second path was read for its stores and polls only), strings `0x1fc85790` to `0x1fc85968`.
- Linux (linux-mips) `c9bace5bce3ea330dec7696e4bf54b2f48b5cba8`: `drivers/tty/serial/ioc4_serial.c` lines 177 to 195
  and 600 to 603.
