# SHub 1 I/O interface: reset values and unused registers

Question. What are the reset values of the SHub 1 I/O interface registers, and what do the registers the kernel never touches (about 150 of the 166 in the header) do beyond the header's comments?

Status: **unknown**; the header states no reset value.

- Reset values: a read after the PROM ran is not a reset value, and no PROM or hardware read is held. Route: SHub PROM image or Altix diagnostics.
- The widths of the BTE data registers and what the interrupt-address register does (the kernel never programs it).
- Whether BTE busy is visible after the control write, and how a BTE reports an error to the notification address.
- Whether SHub 2 keeps any of this block. The kernel does not use it on SHub 2, and SHub 2's BTEs are elsewhere.

Related hypothesis, not evidence: 109 of the 119 offsets the Bedrock I/O interface records are in this block (devices/shub_ii/README.md).

From the SAL 5.04 PROM reading ([PROM II setup on the main_three path](../devices/shub_ii/README.md#prom-ii-setup-on-the-main_three-path)): the PROM never programs a translation table entry, the wrapper interrupt register or the interrupt destination, so those roles stay header-only. Still unknown: what the header's `i_f` bit of the PIO request buffers does (the PROM sets it in every entry), why an L1 module type of 111 (`0x6f`, the letter `o`, Linux's onboard I/O brick type) needs an LLP warm reset, what the hardware does with the non-II word at `0x1_1007_1080` (firmware uses it as a first-II-error time-stamp slot: inferred, [shub_ii page](../devices/shub_ii/README.md#prom-ii-setup-on-the-main_three-path)), what the header's missing offset `0x400028` is (Linux names it in an alias macro and never defines it: [timeout and prescale](../devices/crosstalk/host-ends.md#34-timeout-and-prescale)), and how a read of an absent widget is reported to the protected-read helper `0xffaeb170`. Route: the SHub 1 specification, or a PROM run past discovery with each of those observed.
