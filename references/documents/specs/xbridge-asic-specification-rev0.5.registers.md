# XBridge ASIC specification revision 0.5 — register transcription

Transcribed by reading the scanned pages of `xbridge-asic-specification-rev0.5.pdf`
directly as images at 150 dpi, not from character-recognition output. The PCI
Bridge register address map below is read by the register comparison in
`tools/configs/bridge.json`. On this document character recognition read the
letter O for the digit 0 in roughly 38% of hex literals,
including inside address digits — it turned 0x0000_00A0 into 0x0000_O00A0 and
0x0000_00B0 into 0x0000_00BO — so nothing here comes from the recognised text.

XBridge is one chip containing two subsections: a crossbar that behaves as a
Crossbow, and a PCI host bridge that behaves as a Bridge. Each has its own widget
identification and its own register block, so this document carries two register
address maps.

Verification marks:

- **VERIFIED** — field or offset independently confirmed against the Crosstalk
  and Bridge headers in the public Linux sources (`xtalk/xbow.h` in the Linux
  history tree's IA-64 SN headers, and `arch/mips/include/asm/pci/bridge.h` and
  `arch/mips/include/asm/xtalk/xwidget.h` in the MIPS tree). Those headers are
  read for cross-checking only; nothing from them is reproduced here.
- **UNVERIFIED** — read from the page image only. No public Linux header
  models it.

The PDF page index and the printed page number are the same throughout this
document.

## Priority of coverage

This transcription covers the two register address maps in full, the two
identification registers and the bit fields of the XBridge-only registers,
because those carry the offsets, the widget type constants and the layouts a
reader needs first. The per-register bit-field tables of
the PCI Bridge subsection were not read by eye where they repeat the Bridge
revision 4.0 tables, which are transcribed and verified in the Bridge register
transcription beside this file (`bridge-asic-specification-rev4.0.registers.md`). Where XBridge adds registers that Bridge does not
have, that is called out below and marked UNVERIFIED, since the public Linux header
treats the whole 0x000170 to 0x0001FF and 0x000300 to 0x00FFFF span as padding
and models none of them — which is also why those additions can never become
VERIFIED, however carefully they are read.

## Crossbar subsection: Widget 0 register address map (Table 10, PDF pages 58–62)

All registers are 32 bits or narrower, aligned on a 64-bit boundary with the data
on bits 31:0, and the Crosstalk data enable is 0x0F. Only a doubleword packet may
access them; a reserved address, or any other packet type, raises an error. An
access to a read-only or read-and-clear register by a write is also flagged.

The common registers start at 0x00_0000_0000. Link 8's registers start at
0x00_0000_0100 and each subsequent link's group is 0x40 higher.

### Common registers

| Register | Hwreg name | Offset | Access | Mark |
| --- | --- | --- | --- | --- |
| Crossbow Identification | XB_ID | 0x00_0000_0000 | read-only | VERIFIED |
| Crossbow Widget 0 Status | XB_STAT | 0x00_0000_0008 | read-only | VERIFIED |
| Crossbow Error Upper Addr | XB_ERR_UPPER | 0x00_0000_0010 | read-only | VERIFIED |
| Crossbow Error Lower Addr | XB_ERR_LOWER | 0x00_0000_0018 | read-only | VERIFIED |
| Crossbow Widget 0 Control | XB_CTRL | 0x00_0000_0020 | read/write | VERIFIED |
| Crossbow Packet Time-out | XB_PKT_TO | 0x00_0000_0028 | read/write | VERIFIED |
| Crossbow Interrupt Destination Upper Address | XB_INT_UPPER | 0x00_0000_0030 | read/write | VERIFIED |
| Crossbow Interrupt Destination Lower Address | XB_INT_LOWER | 0x00_0000_0038 | read/write | VERIFIED |
| Crossbow Error Command | XB_ERR_CMDWORD | 0x00_0000_0040 | read/write | VERIFIED |
| Crossbow LLP Control | XB_LLP_CTRL | 0x00_0000_0048 | read/write | VERIFIED |
| Crossbow Widget 0 Status (read and clear) | XB_STAT_CLR | 0x00_0000_0050 | read&clear | VERIFIED |
| Crossbow Arbitration Reload | XB_ARB_RELOAD | 0x00_0000_0058 | read/write | VERIFIED |
| Crossbow Perf Counter A | XB_PERF_CTR_A | 0x00_0000_0060 | read/write | VERIFIED |
| Crossbow Perf Counter B | XB_PERF_CTR_B | 0x00_0000_0068 | read/write | VERIFIED |
| Crossbow NIC register | XB_NIC | 0x00_0000_0070 | read/write | VERIFIED |

### Registers XBridge adds that Crossbow does not have

Every offset in this group is VERIFIED. The public Linux header marks these same
registers as XBridge-only and records them at exactly four bytes above the
doubleword offsets below, which is the low word of each doubleword.

| Register | Hwreg name | Offset | Access |
| --- | --- | --- | --- |
| Crossbow Widget 0 Reset Fence | XB_W0_RST_FNC | 0x00_0000_0078 | read/write |
| Crossbow Link 8 Reset Fence | XB_L8_RST_FNC | 0x00_0000_0080 | read/write |
| Crossbow Link 9 Reset Fence | XB_L9_RST_FNC | 0x00_0000_0088 | read/write |
| Crossbow Link A Reset Fence | XB_LA_RST_FNC | 0x00_0000_0090 | read/write |
| Crossbow Link B Reset Fence | XB_LB_RST_FNC | 0x00_0000_0098 | read/write |
| Crossbow Link C Reset Fence | XB_LC_RST_FNC | 0x00_0000_00A0 | read/write |
| Crossbow Link D Reset Fence | XB_LD_RST_FNC | 0x00_0000_00A8 | read/write |
| Crossbow Link E Reset Fence | XB_LE_RST_FNC | 0x00_0000_00B0 | read/write |
| Crossbow Link F Reset Fence | XB_LF_RST_FNC | 0x00_0000_00B8 | read/write |
| Crossbow Lock register | XB_LOCK | 0x00_0000_00C0 | read/write |
| Crossbow Lock register clear | XB_LOCK_CLR | 0x00_0000_00C8 | read/write |

0x00_0000_00D0 through 0x00_0000_00F8 is reserved.

### Link-specific registers

Identical in layout and stride to Crossbow revision 12.0. Eight registers per
link at the link base plus 0x00, 0x08, 0x10, 0x18, 0x20, 0x28, 0x30 and 0x38:
input buffer flush (read-only), control (read/write), status (read-only),
arbitration upper (read/write), arbitration lower (read/write), status read-and-
clear, reset (write-only) and auxiliary status (read-only). Link 8 is at
0x00_0000_0100 and each subsequent link is 0x40 higher, so link F is at
0x00_0000_02C0. VERIFIED against the header's link register base of 0x100, stride
of 0x40 and per-register offsets.

## Crossbar subsection: Crossbow Identification Register (Table 16, PDF page 71)

Read-only, IEEE 1149.1 JTAG device identification format.

| Bits | Field | Value | Mark |
| --- | --- | --- | --- |
| 31:28 | Revision Number, current revision of the crossbow, starting at 1 | — | VERIFIED |
| 27:12 | Part Number, "Crossbow Type" | 0xD000 | VERIFIED |
| 11:1 | Manufacturer Identity | 0x00 | VERIFIED |
| 0 | always reads as 1 | 1 | UNVERIFIED |

The public Linux header records 0xd000 as the XBridge crossbar part number, against
0x0 for a real Crossbow. Two sources agree on both the field spans and the
constant. This is the cleanest way for firmware to tell an XBridge crossbar from
a Crossbow. The header comparison above does not cover bit 0. The specification
states it on PDF page 71 (Table 16) as "Always read as 1", so that row is UNVERIFIED.

The register set behind this identification is the Crossbow set: the link control,
link status, link auxiliary status, link arbitration, widget 0 status, widget 0
control and LLP control registers are those of the Crossbow specification, whose
address map is transcribed in `crossbow-asic-specification-rev12.0.registers.md`. The Crossbow revision 12.0 status
register calls bits 9:6, 4, 3 and 1 reserved, and the public Linux header names
exactly those four spans as XBridge additions — a source ID field at 9:6, a
receive time-out at bit 4, an arbitration time-out at bit 3 and a destination
time-out at bit 1.

## PCI Bridge subsection: PCI Bridge Identification Register (Table 38, PDF page 132)

Read-only, IEEE 1149.1 JTAG device identification format.

| Bits | Field | Value | Mark |
| --- | --- | --- | --- |
| 31:28 | REV_NUM, current revision of the widget, starting at 1; marking is alphabetic, 1=A, 2=B, 3=C | — | VERIFIED |
| 27:12 | PART_NUM, part number "widget type" | 0xD002 | VERIFIED |
| 11:1 | MFG_NUM, manufacturer identity | 00000100100 binary (0x024) | VERIFIED |
| 0 | always reads as 1 | 1 | UNVERIFIED |

The public Linux header records 0xd002 as the XBridge part number against 0xc002 for
a Bridge, so the part number is confirmed by two sources. The manufacturer value 0x024 matches the
XBridge manufacturer number in the same header, which is a different value from
the 0x036 the header gives for a Bridge — so the two identification registers are
confirmed to differ in both fields, exactly as read off the two page images.
The header comparison above does not cover bit 0. The specification states it on
PDF page 132 (Table 38) as "Always read as 1", so that row is UNVERIFIED.

## PCI Bridge subsection: register address map (Table 37, PDF pages 124–131)

Same conventions as the crossbar map: doubleword addresses, data enables 0x0F,
doubleword packet access only. Offsets from 0x0000_0000 through 0x0000_0298
duplicate the Bridge revision 4.0 map exactly and are VERIFIED: the public Linux
Bridge header, which supports both Bridge and XBridge, models this whole block at
the same offsets plus four. The register groups below are set out as tables so the
census can read them. The first column is headed Title
because the specification prints register titles only, no short names.

### Widget configuration, PMU and map, arbitration, NIC, PCI

Identical to Bridge revision 4.0.

| Title | Offset | Mark |
| --- | --- | --- |
| Identification | 0x0000_0000 | VERIFIED |
| Status | 0x0000_0008 | VERIFIED |
| Error upper address | 0x0000_0010 | VERIFIED |
| Error lower address | 0x0000_0018 | VERIFIED |
| Control | 0x0000_0020 | VERIFIED |
| Request time-out | 0x0000_0028 | VERIFIED |
| Interrupt destination upper address | 0x0000_0030 | VERIFIED |
| Interrupt destination lower address | 0x0000_0038 | VERIFIED |
| Error command word | 0x0000_0040 | VERIFIED |
| LLP configuration | 0x0000_0048 | VERIFIED |
| Target flush | 0x0000_0050 | VERIFIED |
| Aux error command word | 0x0000_0058 | VERIFIED |
| Response buffer error upper address | 0x0000_0060 | VERIFIED |
| Response buffer error lower address | 0x0000_0068 | VERIFIED |
| Test pin control | 0x0000_0070 | VERIFIED |
| Direct map | 0x0000_0080 | VERIFIED |
| Map fault address | 0x0000_0090 | VERIFIED |
| Arbitration priority | 0x0000_00A0 | VERIFIED |
| NIC | 0x0000_00B0 | VERIFIED |
| PCI time-out | 0x0000_00C0 | VERIFIED |
| PCI type 1 configuration | 0x0000_00C8 | VERIFIED |
| PCI error upper address | 0x0000_00D0 | VERIFIED |
| PCI error lower address | 0x0000_00D8 | VERIFIED |

XBridge renames the SSRAM parity error register at 0x0090 to the map fault address
register, and drops the GIO naming from the PCI time-out and PCI error registers.
The renaming is UNVERIFIED; the offsets are VERIFIED.

### Interrupt

| Title | Offset | Access | Mark |
| --- | --- | --- | --- |
| PCI Bridge Interrupt Status Register | 0x0000_0100 | read only | VERIFIED |
| PCI Bridge Interrupt Enable Register | 0x0000_0108 | read/write | VERIFIED |
| Reset Interrupt Status Register | 0x0000_0110 | write only | VERIFIED |
| Interrupt Mode Register | 0x0000_0118 | read/write | VERIFIED |
| Interrupt Device Register | 0x0000_0120 | read/write | VERIFIED |
| Host Error Field Register | 0x0000_0128 | read/write | VERIFIED |
| Interrupt 0 through 7 Host Address Register | 0x0000_0130 to 0x0000_0168, 8 apart | read/write | VERIFIED |
| Error Interrupt View Register | 0x0000_0170 | read only | UNVERIFIED |
| Multiple Interrupt Register | 0x0000_0178 | read only | UNVERIFIED |
| Force Always Interrupt 0 through 7 Register | 0x0000_0180 to 0x0000_01B8, 8 apart | write only | UNVERIFIED |
| Force w/Pin Interrupt 0 through 7 Register | 0x0000_01C0 to 0x0000_01F8, 8 apart | write only | UNVERIFIED |

The last four groups are XBridge additions. The public Linux Bridge header leaves
0x000170 through 0x0001FF as unnamed padding, which is consistent with these
registers occupying it but does not confirm any of them individually.

### Device

Identical to Bridge revision 4.0 and VERIFIED.

| Title | Offset | Access | Mark |
| --- | --- | --- | --- |
| Device 0 through 7 Register | 0x0000_0200 to 0x0000_0238, 8 apart | | VERIFIED |
| Device 0 through 7 Write Request Buffer Register | 0x0000_0240 to 0x0000_0278, 8 apart | | VERIFIED |
| Even Device Response Buffer Register | 0x0000_0280 | | VERIFIED |
| Odd Device Response Buffer Register | 0x0000_0288 | | VERIFIED |
| Read Response Buffer Status Register | 0x0000_0290 | read only | VERIFIED |
| Read Response Buffer Clear Register | 0x0000_0298 | write only | VERIFIED |

### Buffer address match registers

XBridge addition. Sixteen buffers, two read-only registers each, 0x10 apart:
buffer x upper address match at 0x0000_0300 + 0x10 times x, and buffer x lower
address match 8 bytes above it. Buffer 0 upper is at 0x0000_0300 and buffer 15
upper is at 0x0000_03F0. UNVERIFIED: the public Linux Bridge header pads this whole range.

| Title | Offset | Access | Mark |
| --- | --- | --- | --- |
| Buffer x Upper Address Match Register (n = 0 to 15) | 0x0000_0300 + 16xn | read only | UNVERIFIED |
| Buffer x Lower Address Match Register (n = 0 to 15) | 0x0000_0308 + 16xn | read only | UNVERIFIED |

### Buffer performance registers

XBridge addition. Eight read/write registers per even-numbered buffer, in a 0x40
group. The group for buffer 2n starts at 0x0000_0400 + 0x40 times n, so buffer 0
is at 0x0400, buffer 2 at 0x0440, buffer 4 at 0x0480, buffer 6 at 0x04C0, buffer
8 at 0x0500, buffer 10 at 0x0540, buffer 12 at 0x0580 and buffer 14 at 0x05C0.
Within each group the order is flush count with data touch, flush count without
data touch, request in flight count, prefetch request count, total PCI retry
count, max PCI retry count, max latency count, clear all, at group base plus
0x00, 0x08, 0x10, 0x18, 0x20, 0x28, 0x30 and 0x38. The map ends at 0x0000_05F8,
the buffer 14 clear all register. UNVERIFIED: the public Linux Bridge header pads this range too.

| Title | Offset | Access | Mark |
| --- | --- | --- | --- |
| Buffer 2n Flush Count With Data Touch (n = 0 to 7) | 0x0000_0400 + 64xn | read/write | UNVERIFIED |
| Buffer 2n Flush Count Without Data Touch (n = 0 to 7) | 0x0000_0408 + 64xn | read/write | UNVERIFIED |
| Buffer 2n Request In Flight Count (n = 0 to 7) | 0x0000_0410 + 64xn | read/write | UNVERIFIED |
| Buffer 2n Prefetch Request Count (n = 0 to 7) | 0x0000_0418 + 64xn | read/write | UNVERIFIED |
| Buffer 2n Total PCI Retry Count (n = 0 to 7) | 0x0000_0420 + 64xn | read/write | UNVERIFIED |
| Buffer 2n Max PCI Retry Count (n = 0 to 7) | 0x0000_0428 + 64xn | read/write | UNVERIFIED |
| Buffer 2n Max Latency Count (n = 0 to 7) | 0x0000_0430 + 64xn | read/write | UNVERIFIED |
| Buffer 2n Clear All (n = 0 to 7) | 0x0000_0438 + 64xn | read/write | UNVERIFIED |

## Bit fields of the XBridge-only registers

The address map above gives these registers' offsets. This section gives what is
inside them, read off the page images at 600 dpi. **Every field here is
UNVERIFIED and always will be** — no public Linux header models any of these
registers, so there is nothing to check them against. That is a property of the
registers, not a gap in the reading.

### Crossbow Widget 0 Reset Fence, and Link 8 through F Reset Fence

Sections 4.3.22 and 4.3.23, Tables 32 and 33, PDF pages 81 and 82. **All ten
registers share one layout**, which the specification states rather than leaving
to inference: *"The same register definition follows for Crossbow Link 9 - F Reset
Fence registers."*

The register selects which widgets a given widget or link will accept a warm reset
from. SGI's stated intent is to *"establish reset fences which will restrict where
warm resets are propagated to in the crossbow."*

| Bits | Field | Reset | Meaning |
| --- | --- | --- | --- |
| 31:8 | — | — | reserved |
| 7 | Warm reset from widget F Ok | 1 | 1 enables accepting a warm reset from widget F, 0 disables it |
| 6 | Warm reset from widget E Ok | 1 | as above, widget E |
| 5 | Warm reset from widget D Ok | 1 | as above, widget D |
| 4 | Warm reset from widget C Ok | 1 | as above, widget C |
| 3 | Warm reset from widget B Ok | 1 | as above, widget B |
| 2 | Warm reset from widget A Ok | 1 | as above, widget A |
| 1 | Warm reset from widget 9 Ok | 1 | as above, widget 9 |
| 0 | Warm reset from widget 8 Ok | 1 | as above, widget 8 |

**So bit *n* names widget 8+*n*, and every bit defaults to enabled.**

**An operating constraint the specification states and a reader would otherwise
miss**, quoted because it is the kind of rule that reads as optional and is not:

> Please note for normal operation a link 8 should always be enabled to accept a
> warm reset from itself. In other words, bit 0 should always be enabled.
> Similarly bit 1 should be enabled in the Crossbow Link 9 Reset Fence register,
> bit 2 should be enabled in the Crossbow Link A Reset Fence register ...etc.

That is: in each link's own fence register, **the bit naming that same link should
stay set.** The widget 0 fence carries no such self-bit, since widget 0 is not one
of the eight links.

### Crossbow Lock Register, and its clear address

Section 4.3.24, Table 34, PDF pages 82 and 83.

| Bits | Field | Reset | Meaning |
| --- | --- | --- | --- |
| 31:8 | — | — | reserved |
| 7:0 | Lock Value | `0x00` | the lock holder's non-zero identifier |

**The protocol is in the prose and none of it is inferable from the field alone.**
The register is a general resource for software to lock crossbar resources such as
the widget 0 registers. It is cleared at power-on reset. **It may only be written
when its current value is zero**, so a device takes the lock by writing its own
non-zero identifier, and any other device's write is refused while it is held.
**A writer must then read the register back and compare it against its own
identifier to learn whether it actually got the lock** — the write does not report
failure. The holder releases by writing to the **Crossbow Lock register clear**
address, and the value can be read from either address.

### Error Interrupt View Register, and Multiple Interrupt Register

Sections 6.7.8 and 6.7.9, PDF pages 155 to 157.

**The two share one bit layout** and differ only in what the bits mean about
timing. The view register *"contains the view of which interrupt occur even if
they are not currently enabled"*, cleared by the same group clear as the interrupt
status register. The multiple register *"indicates if any interrupt occurs more
than once without being cleared"*.

| Bits | Field | Reset | Meaning |
| --- | --- | --- | --- |
| 31 | — | `X` | reserved, and its reset value is printed as X rather than 0 |
| 30 | PMU_PAGE_FAULT | 0 | an invalid page access |
| 29 | UNEXPECTED_RESP | 0 | an unexpected response arrived |
| 28 | BAD_XRESP_PACKET | 0 | framing error: a response's command-word data size did not match the data actually sent |
| 27 | BAD_XREQ_PACKET | 0 | framing error: a request's command-word data size did not match the data actually sent |
| 26 | RESP_XTALK_ERROR | 0 | an arriving response had its command-word error bit set, or the invalid sideband set during a data phase |
| 25 | REQ_XTALK_ERROR | 0 | an arriving request had its command-word error bit set, or the invalid sideband set during a data phase |
| 24 | INVALID_ADDRESS | 0 | a request packet carried an address invalid for the bridge widget |
| 23 | UNSUPPORTED_XOP | 0 | the request operation is not supported by the bridge, packet format otherwise valid |
| 22 | XREQ_FIFO_OFLOW | 0 | a request arrived with the request FIFO full, which indicates a credit-count problem |
| 8:0 | — | 0 | reserved |

**Bits 21:9 are not transcribed here.** They run across a page break in the
scan and were not read; the Bridge revision 4.0 transcription beside this file
carries the equivalent span for the interrupt status register, which is the same
bit assignment, and should be used rather than guessed at.

### Force Always Interrupt (x) and Force Interrupt (x)

Sections 6.7.10 and 6.7.11, PDF page 159. **Neither has any bit fields, and that
is the finding rather than an omission.** Both are described as *data independent
write only* registers: the write itself is the operation and the value written is
ignored.

**Force Always Interrupt** forces a set interrupt as if the interrupt line had
transitioned, and sends an additional set-interrupt packet even when the line is
already active. **Force Interrupt** does the same only *in conjunction with the
corresponding interrupt line being asserted* — if the line is not active the write
is ignored entirely. **All buffer flush operations occur on both.**

**A naming difference worth carrying**, since the two names describe the same
register from different angles: the address map calls the second group *Force
w/Pin Interrupt*, and the register definition calls it *Force Interrupt (x)*. The
address map's name is the one that says what distinguishes it.

### Buffer address match registers: an upper and a lower, carrying a 48-bit address

Sections 6.8.7 and 6.8.8, Tables 73 and 74, PDF pages 167 and 168. Both read-only.
**The pair reports the address that selected a buffer for a PCI transaction, and
the upper register carries the buffer's status in the same word.**

The upper register:

| Bits | Field | Reset | Meaning |
| --- | --- | --- | --- |
| 31 | FILLED | `X` | the buffer holds valid data |
| 30 | ARMED | `X` | the request has been sent and the data has not arrived |
| 29 | FLUSH | `X` | the outstanding buffer is marked to be flushed as soon as data arrives |
| 28 | XERR | `X` | a crosstalk command-word error bit, or an invalid sideband error, occurred |
| 27 | PKTERR | `X` | the incoming packet was the wrong size |
| 26 | TIMEOUT | `X` | the response did not arrive within the time limits |
| 25 | PREFETCH | `X` | the request type is prefetch |
| 24 | PRECISE | `X` | the request type is precise |
| 23:16 | DW_BE | `X` | the byte enables used for precise transactions |
| 15:0 | UPP_ADDR | `X` | address bits 47:32 |

The lower register is one field: **LOW_ADDR at bits 31:0, address bits 31:0**,
reset `X`.

**So the two together give a 48-bit address** — bits 47:32 from the upper
register's low half and bits 31:0 from the lower register. **Every reset value in
both is printed as X rather than as a number**, which is consistent with registers
that report transient state rather than hold a configured one.

### Performance counters, seven of one shape and one that is not a counter

Section 6.9, PDF pages 168 to 171. **They monitor PCI-generated reads to the host
environment**, and SGI states one scoping fact that a register map alone would not
give and that a reader would otherwise get wrong:

> Because of the size of the register file only the even registers were
> instrumented.

**So the counters exist for even-numbered buffers only.**

**Seven counters share one layout exactly** — bits 31:16 reserved, bits 15:0 the
count, reset `X`, and **a word write to the register's own address clears it**:

| Section | Table | Field | What increments it |
| --- | --- | --- | --- |
| 6.9.1 | 75 | TOUCH_CNT | the response buffer was flushed after at least one data element in it was used |
| 6.9.2 | 76 | NOTOUCH_CNT | the response buffer was flushed without any data element being used |
| 6.9.3 | 77 | INFLIGHT_CNT | each bus clock while the request is in flight |
| 6.9.4 | 78 | PREFETCH_CNT | the request using this buffer came from the prefetcher |
| 6.9.5 | 79 | RETRY_CNT | a PCI bus retry occurred whose address matched the tag for this buffer, with this buffer's request in flight |
| 6.9.6 | 80 | MAX_RETRY_CNT | holds the maximum retry count for a single request in flight for this buffer |
| 6.9.7 | 81 | MAX_LATENCY_CNT | holds the maximum count, in bus clocks, for a single request in flight for this buffer |

**The last two are maxima rather than running totals**, which is why their
descriptions read as *contains* where the first five read as *incremented*.

**The eighth has no fields at all.** Section 6.9.8, the Buffer (x) Clear All
Register: *"Any access to this register clears all the count values for the (x)
registers."* **Any access, not a write** — a read clears the counters too, which
is the kind of behaviour that makes an innocent-looking dump destructive.

### Two caption defects in SGI's own pages, recorded as observed rather than corrected

**Table 34 is captioned *Crossbow Link 8 Reset Fence* and is the Lock Register's
table** — it carries the Lock Value field, and it sits under the heading *4.3.24
Crossbow Lock Register*. The caption repeats the one from Table 33.

**Table 67 is captioned *Bridge INT_STATUS Register* and sits under the heading
*6.7.9 Multiple Interrupt Register***, spanning PDF pages 157 to 159. The content
is consistent with the Multiple Interrupt Register sharing the interrupt status
register's bit layout, which is what its own description implies, so the caption
names the register whose layout it copies rather than the register being defined.
**Recorded without resolving which reading SGI intended** — both leave the bit
assignments unchanged, and that is what a transcription is for.

## Not transcribed by eye

The per-register bit-field tables of the PCI Bridge subsection (sections 6.2
through 6.9, PDF pages 132–172) and of the crossbar subsection (sections 4.3.1
through 4.3.24, PDF pages 63–83) were not read as images beyond the two
identification registers and the XBridge-only registers transcribed above. For
the fields those tables share with Bridge revision 4.0, use the Bridge
transcription beside this file, which is verified field by field; the Crossbow
revision 12.0 field tables are not transcribed in this repository.

**Every XBridge-only register is transcribed**, including the buffer address
match registers and the buffer performance counters.

**One span remains unread: bits 21:9 of the error interrupt view and multiple
interrupt registers**, which cross a page break in the scan. The Bridge revision
4.0 transcription beside this file carries the equivalent span of the interrupt
status register, which is the same bit assignment, and is the right source for it
rather than a guess.

## How the marks were assigned

Each VERIFIED mark records that the offset, bit range or constant was compared,
when the page was transcribed, with the public Linux headers named above and
agreed. The comparison covers offsets, bit positions and constants. Register
headers do not encode power-on values, so every reset value here is single-source
and marked accordingly.
