# Visual Workstation PROM: legacy I/O, power-down, the L2 hook and `hinv -v`

Five narrow questions about what the 320 and 540 firmware does with the Super I/O, power-off and the processor's second-level
cache, answered from the 1.1005 image (read as an unpacked main module at `0x1100000`, the boot block, and the self-test
module; 1.0006 was not re-read for this page) and the NT 4.0 multiprocessor HAL (`halborg.dll`, SHA-256 prefix `0926cd50`).
Grades as in the [README](README.md). "Observed" below means the PROM was run on an emulated machine and the register state
at the stop was read: it shows what the PROM does with a given CPUID, never what the hardware does.

## Second serial port

- **The PROM enables both UARTs. Established (boot block `0xffffc392` to `0xffffc3b2`; pair table at flash `0x7c659`).** The
  loop writes 26 index/data pairs to ports `0x2e`/`0x2f`: logical device 0 to 8 are selected in turn (`0x07`) and enabled
  (`0x30` = 1). Logical devices 5 and 6 get nothing else, so their bases and interrupts are the part's defaults. The device
  numbering is the NS87307's standard layout (inferred; the part's datasheet was not read); the defaults would be `0x2f8` IRQ 3
  for device 5 and `0x3f8` IRQ 4 for device 6, which are the ports the main module's serial driver uses (`1.1005@0x11277d8` fills
  `0x3f8` for port 0 and `0x2f8` otherwise) and the interrupts the HAL steers (`nt-hal.md`).
- **Only COM1 is published. Established (string search of all unpacked modules).** `COM1` (`1.1005@0x1197aa0`) is the only
  port name in the image's ARC data (the self-test module has one more `COM1`, in its serial-manager text); there is no `COM2`,
  and the ARC tree gets one serial node. `serial(1)` exists as a name (`0x1190df8`), but its only user (`0x1101d40`) runs on the
  `console` = `d` path, where it returns `serial(1)` only for a first character `r`, so no `console` value reaches it in this
  image (see [boot-path.md](boot-path.md#console-selection-main-module)).
  The self-test serial manager and the loop-back plug test use `0x3f8` only.
- **Connectors. Established for the product, inferred for the board.** The owner's guides list one RS-232 port
  ([platforms/visws/README.md](../../platforms/visws/README.md), 320 guide printed pages 24 to 25 and table A-3; 540 guide
  pages 28 to 31 and table A-5; this page did not reopen the guides). The Linux 2.2 code calls UART 2 not wired
  ([interrupts.md](../../platforms/visws/interrupts.md)). So the second UART is switched on in the Super I/O with, as far as any
  source shows, no connector behind it. An emulator that leaves COM2 absent matches the product; nothing in the PROM probes it.

## Power-off after "safe to turn off" on NT 4.0

- **The NT 4.0 HAL can power the machine off. Established (`halborg.dll`).** `HalReturnToFirmware` (`0x80016dc0`) switches on
  the action in a four-entry table at `0x80016e04`: 0 is a `hlt`, 1 calls `HalpPwrMgmtSuspend` (`0x80016de9` to `0x8001f1b0`),
  2 and 3 run the restart helpers. `0x8001f1b0` writes CMOS `0x61` = `0x5a`, reads CMOS `0x60`, and when it reads `0x49` does a
  read-modify-write of port `0xfb5` bit 0 (set below board revision `0x20`), then writes `0x2000` to the PM control register
  `0xf84`. The power-button interrupt handler (`pm_intr_handler`, call at `0x8001f129`) reaches the same routine. So the earlier
  statement that this HAL never writes the PM block is wrong about the code; it is right about the shutdown run that was traced:
  nothing called the routine.
- **The HAL does not call the PROM to power down. Established.** The action table above holds local code only. No ARC
  firmware-vector call is made on that path; the restart helpers (`0x80018cd0`, `0x8001c4e0`, `0x80018560`) were not read.
- **The PROM's own PowerDown is a separate route. Established (`1.1005@0x111460b`, vector slot 4 thunk `0x1134725`).** It sets
  CMOS `0x61`/`0x5a`, clears the power-button status at `0xf80`, writes `0x2000` to `0xf84`, and waits; on Cobalt I/O generation
  1 or later it then writes the special-cycle pair `0x8000ff00` / `0x00120002` through Lithium B's window (`+0xf8`, `+0xfc`).
  The detail is in [boot-path.md](boot-path.md#the-firmware-vector-static-table-0x11d6220-35-dwords-and-what-each-entry-does). Windows 2000's HAL writes the same
  `0x2000` (RTM `HalReturnToFirmware` at `0x80015e3c`; the observed run showed the writes).
- **Whether the kernel asks. Unknown here; expectation from NT 4.0's documented behaviour, not checked in the binaries.** The
  "safe to turn off" screen is what NT 4.0 shows when shutdown ends in the halt action. As far as Microsoft's NT 4.0 notes go, the
  logon service asks for the power-down action only when the registry value `PowerdownAfterShutdown` under
  `HKLM\SOFTWARE\Microsoft\Windows NT\CurrentVersion\Winlogon` is `1`. Settling it needs the NT 4.0 `winlogon.exe` and
  `ntoskrnl.exe` (neither is held as a file here) or a guest run with that value set: if the model then sees the `0xf84` write,
  the real machine powers off the same way, because the HAL path is complete.

## PS/2 keyboard and mouse controller

- **The PROM enables the controller's two logical devices. Established (same pair table).** Pairs 0 to 3 select and enable
  devices 0 and 1 (`0x30` = 1), the Super I/O's keyboard controller and mouse; bases are defaults (inferred `0x60`/`0x64`, IRQ 1
  and 12). The HAL then steers IRQs 1 and 12 through devices 0 and 1 (`Ns307InitChip`; [nt-hal.md](nt-hal.md)).
- **The PROM drives real controller ports. Established for the instructions, inferred for the purpose.** `1.1005@0x1109e20`
  reads `0x64`/`0x60`, waits for the input buffer to empty (`0x1109780`, no timeout: an absent controller reading `0xff` would
  spin forever), writes command `0xd2` to `0x64` and a byte to `0x60`. Around it are `KBD:` strings (`kbd_enQ`, "controller passed
  byte to kbd"). The reading is that the firmware feeds USB-keyboard scan codes into the controller for the embedded legacy BIOS
  (`0x1107e40`); that path is skipped when `console` begins with `d`.
- **The keyboard queue and the repeated "buffer full" line. Established for the code (read in full from `1.1005@0x1109780` to `0x110a120` and the USB report routine), inferred for what fills it in a run.**
  The firmware carries a software PC-keyboard model for that legacy BIOS (strings `KBD: ...` at `0x1191884` to `0x1191df4`).
  - `kbd_enQ` (`1.1005@0x1109e80`) is a 16-entry byte ring: count at `0x1148620`, head at `0x1148634`, storage at `0x1148624`. With 16 entries held it prints
    "KBD: kbd_enQ(): internal keyboard buffer full, ignoring scancode.(%02x)" (`0x1191cd8`) and drops the byte, always. The "putting %02x in keyboard internal buffer" line (`0x1191c9c`) prints only
    when the debug word `0x114863c` is set.
  - The only drain is the routine at `0x110a0a0` (the count is otherwise written only by `kbd_enQ` and by the reset at `0x110970d`). It is called once per BIOS-time poll (`0x110824e`, through the stub at `0x110a120`), after every port `0x60` or `0x64` read the legacy BIOS makes (`0x1109832`, `0x11098af`), and from the enable routine and the controller-command handler (`0x1109dc3`, `0x110a020`, `0x110a03e`). It does nothing unless the keyboard-enabled word `0x1156c5c` is set (the enable and disable routine is `0x1109d90`) and the count is not zero, and it returns without
    dequeuing while bit 0 of port `0x64` (output buffer full) is set. Otherwise it hands the head byte to `0x1109e20` and decrements the count. That is the `0xd2` path: `0x1109e20` first reads and discards any byte waiting at `0x60`,
    waits for the input buffer to empty (`0x1109780`), writes `0xd2` to `0x64`, waits, writes the byte to `0x60`, waits. So the ring holds one byte for every byte nobody has read from `0x60` since the previous hand-off.
  - The producers are `0x1109d80` (called only from the USB keyboard report routine `0x111c687`) and six sites in the controller-command handler (`0x1109f98`, `0x1109fff`, `0x110a00e`, `0x110a018`, `0x110a036`, `0x110a054`) that queue the keyboard's replies.
    The report routine is called from the BIOS-time poll at `0x1108257` with a null argument, which sets the BIOS-mode word `0x114bcc8`; with a non-null argument (the USB completion, `0x111c85e`) the same bytes go to the ARC console input instead.
    In BIOS mode, when the new-data bit of `0x1188dbc` is set, it calls the transfer-completion routine `0x111de41` for the keyboard transfer (`0x1188de0`) and, only if that returns zero, queues every non-zero byte of the six at `0x1188dc0`; the loop (`0x111c6c3` to `0x111c6f5`) does not clear them.
    `0x111de41` returns 1 while the transfer is still active, except in BIOS mode once the repeat timer (`0x11c4b9c`) has expired: then it re-arms the timer from `0x1188e0c` and returns 0 without touching `0x1188dc0` (`0x111dfc8` to `0x111e026`). A completed report instead zeroes `0x1188dc0` (`0x111de8e`) and then calls a report parser with it (`0x113f4ae` in BIOS mode, not read). So unchanged bytes are queued again once per repeat interval, not once per poll.
  - **What the run shows (model behaviour).** In the Linux 2.6.0-test2 boot through the PROM and `arclx2` with `DosBoot=y` and one Esc key sent over the monitor at 42 s, the serial log holds 2,832 of these lines, every one for scancode `0x81` (the break code of Esc),
    no "putting" line, and all of them before the "Linux version" banner: they come from the PROM's BIOS-time loop while the DOS-style loader runs, not from Linux. The reading (inferred) is that nobody reads port `0x60` during the loader, so the output buffer
    stays full after the first hand-off, the ring fills, and the break code that stays in the report buffer is offered again at each repeat interval and refused every time. The ring's contents are not in the log, and the value of the repeat interval (`0x1188e0c`) was not read, so the line rate is not derived. The archived console log of that run (`serial.txt`) begins at the "Linux version" line, so it cannot show the loader phase; the earlier archive was not checked for the same trim.
- **Connectors. Unknown for PS/2.** The ARC tree names `USB KEYBOARD` and `USB PS2 MOUSE` (`0x1196ba0`, `0x1196b80`) next to
  the `pckbd`/`pcms` templates, `sgiusb00.sys` turns USB keys into i8042 events, and the 320 guide's USB keyboard-and-mouse
  combination is the one supported input ([documents.md](../../platforms/visws/documents.md)). No guide or PROM text found
  mentions a PS/2 connector. Silicon yes, connector unknown; shipped input is USB.

## The processor second-level-cache hook and its MSRs

- **Where it runs. Established.** `1.1005@0x110404d` is the third entry of a null-terminated hook table at `0x1103dce`
  (`0x1131453`, `0x1131239`, `0x110404d`, `0x1131410`, then `-1`), called with interrupts off from the processor wake-up
  (`0x1103c80`, [boot-path.md](boot-path.md#processor-wake-up-110050x1103c80)) on the boot processor, and again by each woken
  processor's stub (that stub runs its own table at `0x1103ee5`: `0x1104007`, `0x1131239`, `0x110404d`, `0x1131410`, `0x1103160`).
  The routine performs the Intel P6 back-side-cache set-up: MSR `0x11e` (control), the command registers
  `0x116` (address), `0x88` to `0x8b` (data), `0x119` (control), `0x11a` (trigger) and `0x11b` (busy), polled up to `0x100` times
  (`0x110433b`). Names for these registers are Intel's P6 ones (inferred from the access pattern; the manual was not read).
- **What it does with the results. Established (`0x110404d` to `0x110478d`).**
  - Sizes the cache: when bit 5 of cache command register 0 is clear it walks MSR `0x11e` bits 17:13 upward until a bit stops
    sticking (`0x1104635`; otherwise it computes the field from register 2), then checks the array with address-walking
    patterns `0xaaaaaaaa` and `0x55555555` through the command registers (`0x1104450`). A second check (`0x11047ce`) writes
    `0xaa55aa55` to MSR `0x118`, runs an `0xaaaaaaaa` command and reads `0x118` back.
  - Any failed command, busy time-out or data mismatch in the sizing check sets carry; a `0x118` mismatch only skips the ECC bit
    below. The exit at `0x110430d` clears `0x11e` bit 0 (cache
    disabled) and the boot goes on without L2. It is a test with a soft failure.
  - On success the size in KB (`0x80` shifted left by the bit length of the `0x11e` bits 17:13 field value, so 128 for an all-zero field) is stored per processor at `0x119c490`, `0x11e`'s final value at
    `0x119c4a0`, and `0x11e` bit 8 is set only if `l2cache` is `on` (`0x1104288`; skipped when the Cobalt byte at `0xc2000008`
    reads `0xa0` or `0xa8`). `l2cache_ecc` = `on` sets `0x11e` bit 5 (`0x110480e`; only if the `0x118` read-back matched). The size feeds the self-test's "KB L2 Cache
    size" report and the processor configuration check (inferred; consumers not all traced).
- **No fault handler covers it. Observed order, inferred contents.** First-execution order on a PROM run is `0x1103c80`, then
  `0x110404d`, and only afterwards `0x1103400` (which builds the paging tables and the main IDT, through `0x1103a60`). At hook
  time the live IDT is the boot block's: `lidt` at `0xffffd83b`, base `0xf000`, limit `0x7ff` (established). No store to that
  region was found in the boot block or the self-test, so it holds no gates (inferred): a `#GP` from `wrmsr` to `0x116` finds a
  non-present gate and ends in a double and then triple fault, which a hypervisor reports as shutdown. That matches a silent stop
  at `ECX=0x116`. The main module's own handler could not help: for a non-V86 `#GP` it goes to `0x1108fc0`, posts `0xfb` to port
  `0x80`, and then either `hlt`s (`0x1105377`) or task-switches.
- **What skips it. Established (listing).** There is no environment switch: `l2cache` and `l2cache_ecc` only choose the enable
  bits above, after the probing. The skips are all in the CPU the PROM sees:
  1. CPUID vendor not `GenuineIntel` (`0x1104052` to `0x110406a`): jump to `0x110430d`, which only reads and writes MSR `0x11e`
     bit 0. This is the route that boots when the guest reports another vendor.
  2. CPUID signature (masked `& 0xfff0`) below `0x630`, or bit 12 of the signature set (processor type): success exit
     (`0x1104081`, `0x110408b`). The common exit still reads MSR `0x11e` once and stores it at `0x119c4a0`, but writes nothing.
  3. Signature `0x680` or above: only MSR `0x2a`, `0x11e` and `0x1102330` (no `0x116`/`0x88`/`0x119`/`0x11a`/`0x11b`); size from
     `0x11e` bits 17:13 (`0x11042b6`).
  4. MSR `0x11e` bit 23 set: success exit before any probing (`0x11040ae`).
  A signature from `0x630` to `0x67f` that passes these still reads MSR `0x2a`: bits 25:22 (`0x3c00000`) equal to `0x0c00000` or
  `0x3000000` (for exactly `0x630`, mask `0x1c00000` against `0xc00000` or `0x1000000`) send it to the cache-disabled exit
  (`0x11040d9` to `0x1104125`) without any probe. Their meaning was not worked out (inferred to be a clock-ratio field).
  For signatures `0x670` and above MSR `0x2a` bit 11 set means `cli; jmp $` (`0x11040a5` to `0x11040ac`), a second silent halt.
  A separate, earlier routine at `0x1104007` (called from `0x1100020`) touches only MSR `0x11e` and `0x17`, and only for
  signatures `0x672` to `0x67f` with platform id 2.
  So for a hypervisor the only cheap choice is a CPU the PROM skips (rows 1 to 3); a CPU model of family 6 model 5 or 7 (`0x65x`,
  `0x67x`) runs the whole probe and needs `0x116`, `0x88` to `0x8b`, `0x118`, `0x119`, `0x11a` and `0x11b` to exist, with `0x11b` bit 0
  eventually reading 0, plus `0x2a` (and `0x17` above `0x630`) to read, CR0 cache-disable toggling and `wbinvd`/`invd`.

## `hinv -v` ending in "Unexpected exception in ARCS mode"

- **It is not 540-specific. Observed.** The same stop happens on a 320 (family 6 model 5) and a 540 (model 7) PROM run: the System
  and Processor lines and the two-line `Features:` list print, then the exception. The stop is a page fault at
  `1.1005@0x110b6b9` with `CR2` = 0 and `EAX` = 0, paging on, reported by `1.1005@0x1109133`.
- **What it reads. Established (`0x110b538` to `0x110b6f2`, `0x110aeed`).** Nothing from the processor: the node printer reads the
  CPU's ARC configuration data, which the firmware built at start-up from the processor table
  ([boot-path.md](boot-path.md#the-processor-table)): `+0` flags, `+4` CPUID(1) signature, `+8` CPUID(1) feature dword, `+0xc`
  CPUID(2) EAX, `+0x10` CPUID(2) EDX. After the `Features:` lines it turns the CPUID(2) descriptor bytes into text: bytes 1 to 3 of EAX
  (byte 0 is the call count and is skipped) and all four bytes of EDX, each looked up in a table (`0x110b131`: `0x01` to `0x0c` are
  TLB and L1 cache strings, `0x40` to `0x45` are L2 sizes `none`, 128 KB, 256 KB, 512 KB, 1 MB, 2 MB) and joined with `\n`.
  A zero byte is skipped; an unknown byte prints `do_descs: unknown value` and adds nothing.
- **Why it faults. Established code, inferred cause.** The caller then splits the text with `strchr(buf, '\n')`, three times for the
  EAX text and four for the EDX text (`0x110b6b4`, `0x110b704`), and writes a NUL at each result without testing it
  (`0x110b6b9` is `and byte [eax], 0`). If a descriptor byte is zero or unknown the line is missing, `strchr` returns NULL and the
  write hits address 0, which is not mapped. The emulated CPU's CPUID(2) is EAX = 1 (call count only) and EDX bytes the table does
  not know, so the first split fails. The fix needs the leaf to return what a P6 does: EAX bytes 1 to 3 and EDX bytes 0 to 3 all
  non-zero and drawn from the table (a Pentium III typically reports `0x03020101` and a `0x0c04084x`-shaped EDX; this is the usual
  Intel pattern from memory, and the PROM's own table agrees with it, but a real part's value was not read). That a corrected leaf
  stops the fault was not run, so it is inferred.
- **Left over.** 1.0006's `hinv -v` code was not compared. The 320 model run shows the fault too, so any claim that only the 540
  fails is wrong.
