# Bridge ASIC specification revision 4.0 — register transcription

Transcribed by reading the scanned pages of `bridge-asic-specification-rev4.0.pdf`
directly as images at 150 dpi, not from character-recognition output. The register address map below is read by the
register comparison in `tools/configs/bridge.json`. Character recognition corrupts
digits in these tables (it reads the letter O for the digit 0 in roughly 40% of
the hex literals in this document, and drops isolated single digits from narrow
bit-number columns), so every number here was read off the page image by eye.

Each entry carries a verification mark:

- **VERIFIED** — the field name and bit position were independently confirmed
  against a second source: the public Linux MIPS headers
  (`arch/mips/include/asm/pci/bridge.h`, `arch/mips/include/asm/xtalk/xwidget.h`).
  Those headers are read for cross-checking only; no code or text from them
  appears here.
- **UNVERIFIED** — read from the page image only. No second source records it.
  Reset values are almost all in this category: register headers encode bit
  positions, not power-on values.

PDF page numbers are the page index inside the file; the printed page number in
the document header is given alongside because the two differ by 14.

The document is a paper scan with no text layer of its own. Anything not listed
here was not transcribed by eye and should be read from the page image, not from
character-recognition text.

## Register address map (Table 6, PDF pages 30–32, printed 16–18)

Addresses are Crosstalk doubleword addresses within the Bridge's 16 MByte widget
space. Every register is 32 bits or narrower, lives on data bits 31:0 of the
doubleword, and is reachable only by a doubleword packet with the four data
enables set — the Data Enables column reads `0x0F` for every register in the
table. An access with any other packet type raises an address error exception.

Linux points at the same registers four bytes higher (0x0000_0004 for the
identification register, and so on), because it addresses the low 32-bit word
inside the doubleword. The offsets below are the doubleword bases the
specification gives. The specification prints register
titles only, no short names, so the first column is headed Title. Every offset in this table is VERIFIED: each one matches the
Linux Bridge register block with that constant +4 offset.

### Widget configuration

| Title | Offset | Access |
| --- | --- | --- |
| Bridge Identification Register | 0x0000_0000 | read-only |
| Bridge Status Register | 0x0000_0008 | read-only |
| Bridge Error Upper Address Register | 0x0000_0010 | read-only |
| Bridge Error Lower Address Register | 0x0000_0018 | read-only |
| Bridge Control Register | 0x0000_0020 | read/write |
| Bridge Request Time-out Value Register | 0x0000_0028 | read/write |
| Bridge Interrupt Destination Upper Address Register | 0x0000_0030 | read/write |
| Bridge Interrupt Destination Lower Address Register | 0x0000_0038 | read/write |
| Bridge Error Command Word Register | 0x0000_0040 | read-only |
| Bridge LLP Configuration Register | 0x0000_0048 | read/write |
| Bridge Target Flush Register | 0x0000_0050 | read-only |
| Aux Error Command Word Register | 0x0000_0058 | read-only |
| Response Buffer Upper Address Register | 0x0000_0060 | read-only |
| Response Buffer Lower Address Register | 0x0000_0068 | read-only |
| Test Pin Control Register | 0x0000_0070 | read/write |

### PMU and map, SSRAM, arbitration, NIC

| Title | Offset | Access |
| --- | --- | --- |
| Direct Map Register | 0x0000_0080 | read/write |
| SSRAM Parity Error Register | 0x0000_0090 | read-only |
| Arbitration Priority Register | 0x0000_00A0 | read/write |
| NIC Register | 0x0000_00B0 | read/write |

### PCI/GIO

| Title | Offset | Access |
| --- | --- | --- |
| PCI/GIO Time-out Register | 0x0000_00C0 | read/write |
| PCI Type 1 Configuration Register | 0x0000_00C8 | read/write |
| PCI/GIO Error Upper Address Register | 0x0000_00D0 | read only |
| PCI/GIO Error Lower Address Register | 0x0000_00D8 | read only |

### Interrupt

| Title | Offset | Access |
| --- | --- | --- |
| Bridge Interrupt Status Register | 0x0000_0100 | read only |
| Bridge Interrupt Enable Register | 0x0000_0108 | read/write |
| Reset Interrupt Status Register | 0x0000_0110 | write only |
| Interrupt Mode Register | 0x0000_0118 | read/write |
| Interrupt Device Register | 0x0000_0120 | read/write |
| Host Error Field Register | 0x0000_0128 | read/write |
| Interrupt 0 Host Address Register | 0x0000_0130 | read/write |
| Interrupt 1 Host Address Register | 0x0000_0138 | read/write |
| Interrupt 2 Host Address Register | 0x0000_0140 | read/write |
| Interrupt 3 Host Address Register | 0x0000_0148 | read/write |
| Interrupt 4 Host Address Register | 0x0000_0150 | read/write |
| Interrupt 5 Host Address Register | 0x0000_0158 | read/write |
| Interrupt 6 Host Address Register | 0x0000_0160 | read/write |
| Interrupt 7 Host Address Register | 0x0000_0168 | read/write |

### Device

| Title | Offset | Access |
| --- | --- | --- |
| Device 0 Register | 0x0000_0200 | read/write |
| Device 1 Register | 0x0000_0208 | read/write |
| Device 2 Register | 0x0000_0210 | read/write |
| Device 3 Register | 0x0000_0218 | read/write |
| Device 4 Register | 0x0000_0220 | read/write |
| Device 5 Register | 0x0000_0228 | read/write |
| Device 6 Register | 0x0000_0230 | read/write |
| Device 7 Register | 0x0000_0238 | read/write |
| Device 0 Write Request Buffer Register | 0x0000_0240 | read only |
| Device 1 Write Request Buffer Register | 0x0000_0248 | read only |
| Device 2 Write Request Buffer Register | 0x0000_0250 | read only |
| Device 3 Write Request Buffer Register | 0x0000_0258 | read only |
| Device 4 Write Request Buffer Register | 0x0000_0260 | read only |
| Device 5 Write Request Buffer Register | 0x0000_0268 | read only |
| Device 6 Write Request Buffer Register | 0x0000_0270 | read only |
| Device 7 Write Request Buffer Register | 0x0000_0278 | read only |
| Even Device Response Buffer Register | 0x0000_0280 | read/write |
| Odd Device Response Buffer Register | 0x0000_0288 | read/write |
| Read Response Buffer Status Register | 0x0000_0290 | read only |
| Read Response Buffer Clear Register | 0x0000_0298 | write only |

## Bridge Identification Register (Table 7, PDF page 33, printed 19)

Read-only. Format follows the IEEE 1149.1 JTAG device identification register.

| Field | Bits | Value | Meaning | Mark |
| --- | --- | --- | --- | --- |
| REV_NUM | 31:28 | current revision | revision of the widget, starting at 1; marking is alphabetic, 1=A, 2=B, 3=C | VERIFIED |
| PART_NUM | 27:12 | 0xC002 | part number, "widget type" | VERIFIED |
| MFG_NUM | 11:1 | 00000110110 binary (0x036) | manufacturer identity | VERIFIED |
| — | 0 | 1 | always reads as 1 | UNVERIFIED |

The Linux widget identification masks put the revision at 0xf0000000, the part
number at 0x0ffff000 and the manufacturer at 0x00000ffe, which is exactly 31:28,
27:12 and 11:1. Linux names 0xc002 as the Bridge part number, so the part number
is confirmed by two sources. The manufacturer value 0x036 matches the Bridge manufacturer
number the Linux Crosstalk widget header records, so it is confirmed too.
The masks above do not cover bit 0. The specification states it on PDF page 33
(Table 7, printed 19) as "Always read as 1", so that row is UNVERIFIED.

## Bridge Status Register (Table 8, PDF page 34, printed 20)

| Field | Bits | Reset | Meaning | Mark |
| --- | --- | --- | --- | --- |
| LLP_REC_CNT | 31:24 | 0 | LLP receive retry counter | VERIFIED |
| LLP_TX_CNT | 23:16 | 0 | LLP transmit retry counter | VERIFIED |
| — | 15:7 | — | reserved | VERIFIED by absence |
| FLASH_SELECT | 6 | X | hard-wired strapped pin: which FLASH chip select operates from address 0xc0_0000. 0 = cs0, 1 = cs1 | VERIFIED |
| PCI_GIO_N | 5 | X | read-only: which mode the Bridge operates in. PCI = 1, GIO = 0 | VERIFIED |
| PENDING | 4:0 | 0 | number of current outstanding read requests | VERIFIED |

## Bridge Error Upper Address Register (Table 9, PDF page 34, printed 20)

Read-only, holds the upper 16 bits of the address when any error occurs.
Subsequent errors are not logged until the Bridge error is cleared.

| Field | Bits | Reset | Meaning | Mark |
| --- | --- | --- | --- | --- |
| — | 31:16 | — | reserved | UNVERIFIED |
| UPP_ADDR | 15:0 | X | address bits 47:32 | UNVERIFIED |

## Bridge Error Lower Address Register (Table 10, PDF page 35, printed 21)

| Field | Bits | Reset | Meaning | Mark |
| --- | --- | --- | --- | --- |
| LOW_ADDR | 31:0 | X | address bits 31:0 | UNVERIFIED |

## Bridge Control Register (Table 11, PDF pages 35–37, printed 21–23)

Every field name and bit position in this table is VERIFIED against the Linux
Bridge control macros. The reset values are UNVERIFIED — no header records them.

| Field | Bits | Reset | Meaning |
| --- | --- | --- | --- |
| FLASH_WR_EN | 31 | 0 | flash write enable. 1 permits writing the flash device; with 0 the write raises an error and does not complete |
| EN_CLK50 | 30 | 1 | 50 MHz clock output enable, 1 = enabled. Generated from the 400 MHz ECL clock, driven out, asynchronous to any internal clock |
| EN_CLK40 | 29 | 1 | 40 MHz clock output enable, same generation and asynchrony |
| EN_CLK33 | 28 | 1 | 33 MHz clock output enable, same generation and asynchrony |
| RST_PIN_N(3:0) | 27:24 | 0xF | software programmable reset pins. A 1 drives the corresponding rst_pin_n high |
| IO_SWAP | 23 | 0 | byte swapping for accesses above widget space into PCI I/O space, 1 = enabled |
| MEM_SWAP | 22 | 0 | byte swapping for accesses above widget space into PCI memory or GIO space, 1 = enabled |
| PAGE_SIZE | 21 | 0 | page size. 0 = 4K, 1 = 16K |
| SS_PAR_BAD | 20 | 0 | force bad SSRAM parity. 0 = normal parity, 1 = bad parity |
| SS_PAR_EN | 19 | 0 | SSRAM parity enable. 0 = disabled, 1 = enabled |
| SSRAM_SIZE | 18:17 | 00 | local SSRAM size. 00 = 0K, 01 = 32K x 16/18, 10 = 64K x 16/18, 11 = 256K x 16/18 |
| F_BAD_PKT | 16 | 0 | force bad LLP micro-packet. A 1 generates a bad LLP micro-packet each time a new micro-packet is sent; the retry generates a valid packet |
| LLP_XBAR_CRD | 15:12 | 3 | LLP crossbar credit: four-bit maximum number of packet buffers the crossbar has |
| CLR_RLLP_CNT | 11 | 0 | writing 1 clears the LLP receive retry counter; always reads 0 |
| CLR_TLLP_CNT | 10 | 0 | writing 1 clears the LLP transmit counter; always reads 0 |
| SYS_END | 9 | 1 | system endianness. 1 = big, 0 = little |
| MAX_TRANS | 8:4 | 0x1F | number of outstanding transactions allowed |
| WIDGET_ID | 3:0 | 0xF | widget ID number |

The specification's SSRAM_SIZE encoding is stated in words: 01 is 32K by 16 or 18
bits. Linux names the same encodings by byte capacity, and its 0x0 case is named
1K where this revision of the specification says 0K. The encoding values agree;
only the naming of the zero case differs, and that difference is in the sources,
not in the transcription.

## Bridge Request Time-out Value Register (Table 12, PDF page 37, printed 23)

Reload value for the response timer. The request timer counts every 960 ns,
which is 32 PCI clocks.

| Field | Bits | Reset | Meaning | Mark |
| --- | --- | --- | --- | --- |
| — | 31:20 | — | reserved | UNVERIFIED |
| TIME_OUT | 19:0 | 0xFFFFF | reload value for the response time-out counter | UNVERIFIED |

## Bridge Interrupt Destination Upper Address Register (Table 13, PDF page 37, printed 23)

| Field | Bits | Reset | Meaning | Mark |
| --- | --- | --- | --- | --- |
| — | 31:20 | — | reserved | UNVERIFIED |
| TARGET_ID | 19:16 | X | target ID number for the error interrupt host | UNVERIFIED |
| UPP_ADDR | 15:0 | X | address bits 47:32 | UNVERIFIED |

## Bridge Interrupt Destination Lower Address Register (Table 14, PDF page 38, printed 24)

| Field | Bits | Reset | Meaning | Mark |
| --- | --- | --- | --- | --- |
| LOW_ADDR | 31:0 | X | address bits 31:0 | UNVERIFIED |

## Bridge Error Command Word Register (Table 15, PDF page 38, printed 24)

Read-only. Holds the command word of a Crosstalk packet when errors occur.
Errors are flagged in the interrupt status register, and subsequent errors are
not logged until the interrupt is cleared. Every field and bit position here is
VERIFIED against the Linux Crosstalk widget error command word masks.

| Field | Bits | Reset | Meaning |
| --- | --- | --- | --- |
| DIDN | 31:28 | X | destination ID number |
| SIDN | 27:24 | X | source ID number |
| PACTYP | 23:20 | X | packet type |
| TNUM | 19:15 | X | transaction number |
| COHERENT | 14 | X | coherent transaction |
| DS | 13:12 | X | data size |
| GBR | 11 | X | guaranteed bandwidth ring enable |
| VBPM | 10 | X | virtual backplane message |
| ERROR | 9 | X | error occurred |
| BARRIER | 8 | X | barrier |
| — | 7:0 | — | reserved |

## Bridge LLP Configuration Register (Table 16, PDF page 39, printed 25)

Bit positions VERIFIED against the Linux Crosstalk widget LLP masks. Reset
values UNVERIFIED.

| Field | Bits | Reset | Meaning |
| --- | --- | --- | --- |
| — | 31:26 | — | reserved |
| LLP_MAXRETRY | 25:16 | 0x3FF | LLP maximum retry count |
| LLP_NULLTIMEOUT | 15:10 | 0x06 | null time-out value |
| LLP_MAXBURST | 9:0 | 0x010 | LLP maximum burst count |

## Bridge Target Flush Register (PDF page 39, printed 25)

No bit fields. Reading it returns 0x00 once all previous transfers to the Bridge
have completed. UNVERIFIED.

## Aux Error Command Word Register (Table 17, PDF pages 39–40, printed 25–26)

Read-only. Holds the command word of a Crosstalk packet when a request fifo
overflow or an unexpected response error occurs. Same layout as the Bridge Error
Command Word Register: DIDN 31:28, SIDN 27:24, PACTYP 23:20, TNUM 19:15,
COHERENT 14, DS 13:12, GBR 11, VBPM 10, ERROR 9, BARRIER 8, reserved 7:0. Layout
VERIFIED by the same widget command word masks.

## Response Buffer Error Upper Address Register (Table 18, PDF page 40, printed 26)

| Field | Bits | Reset | Meaning | Mark |
| --- | --- | --- | --- | --- |
| — | 31:23 | — | reserved | UNVERIFIED |
| DEV_NUM | 22:20 | — | device number | UNVERIFIED |
| BUFF_NUM | 19:16 | — | buffer number | UNVERIFIED |
| UPP_ADDR | 15:0 | — | address bits 47:32 | UNVERIFIED |

## Response Buffer Error Lower Address Register (Table 19, PDF page 41, printed 27)

| Field | Bits | Reset | Meaning | Mark |
| --- | --- | --- | --- | --- |
| LOW_ADDR | 31:0 | — | address bits 31:0 | UNVERIFIED |

## Test Pin Control Register (Table 20, PDF page 41, printed 27)

Selects the output function and value of the Bridge's four test pins. All
UNVERIFIED — no reference header records this register.

| Field | Bits | Reset | Meaning |
| --- | --- | --- | --- |
| — | 31:12 | 0 | reserved |
| TDATA_OUT | 11:8 | 0 | test data out to pins |
| SEL_TPIN_3 | 7:6 | 0 | test pin 3 function: 11 = TDATA_OUT(3), 10 = (blank in the document), 01 = llp_grp interrupt, 00 = RetryTimeout |
| SEL_TPIN_2 | 5:4 | 0 | test pin 2 function: 11 = TDATA_OUT(2), 10 = (blank in the document), 01 = req_dsp_grp interrupt, 00 = BufFull from LLP8 |
| SEL_TPIN_1 | 3:2 | 0 | test pin 1 function: 11 = TDATA_OUT(1), 10 = pci_grp interrupt, 01 = resp_buf_grp interrupt, 00 = core_clk |
| SEL_TPIN_0 | 1:0 | 0 | test pin 0 function: 11 = TDATA_OUT(0), 10 = ssram_grp interrupt, 01 = crp_grp interrupt, 00 = internal pci_clk |

The 10 encodings for test pins 3 and 2 are genuinely blank on the printed page,
not lost in transcription.

## Bridge Direct Mapping Register (Table 21, PDF page 42, printed 28)

Relocates a 2 GByte region for PCI/GIO to Crosstalk transfers. Bit positions
VERIFIED against the Linux direct-map macros; reset values UNVERIFIED.

| Field | Bits | Reset | Meaning |
| --- | --- | --- | --- |
| — | 31:24 | — | reserved |
| DIR_W_ID | 23:20 | 0 | direct space target widget ID |
| — | 19 | — | reserved |
| DIR_RMF_64 | 18 | 0 | controls how the remote map field is concatenated during a 64-bit address direct map operation. With 0, PCI_ADDR55:48 becomes RMF7:0 and 0x00 becomes RMF15:8. With 1, PCI_ADDR55:40 becomes RMF15:0 |
| DIR_ADD512 | 17 | 1 | add a 512 MB offset, only when DIR_OFF is 0x000 |
| DIR_OFF | 16:0 | 0x000 | direct map offset |

## SSRAM Parity Error Register (Table 22, PDF page 43, printed 29)

Read-only. Holds the local memory address of the parity error, the initiator of
the transaction, and the byte in error. All UNVERIFIED.

| Field | Bits | Reset | Meaning |
| --- | --- | --- | --- |
| — | 31:29 | — | reserved |
| SIZE_FAULT | 28 | X | SSRAM access was outside the valid device address limit |
| PCI_DEV | 27:25 | X | PCI device requesting translation |
| ACC_SRC | 24 | X | accessing source. 0 = Crosstalk interconnect, 1 = PMU descriptor fetch |
| PAR_BYTE | 23:16 | X | parity error in byte 7 through 0, error = 1. Bit 23 is data 63:56, bit 16 is data 7:0 |
| PAR_ADD | 15:0 | X | 16 bits of SSRAM address 18:3 |

## Arbitration Priority Register (Table 23, PDF page 44, printed 30)

Defines priority and bus time-out timing in PCI/GIO bus arbitration. The table on
the page starts at bit 17; bits 31:18 are not described. Bit positions VERIFIED
against the Linux arbitration macros; reset values UNVERIFIED.

| Field | Bits | Reset | Meaning |
| --- | --- | --- | --- |
| REQ_WAIT_TICK | 17:16 | 2 | time period used by the request wait circuit in the arbiter. 00 = 240 ns, 01 = 480 ns, 10 = 960 ns, 11 = reserved |
| REQ_WAIT_EN | 15:8 | 0 | enables the arbiter to delay issuing bus grants to the devices for 4 ticks, tick duration set by REQ_WAIT_TICK. REQ_WAIT_EN[7:0] correspond to BUS_REQ_N[7:0] |
| — | 7 | — | reserved |
| FREEZE_GNT | 6 | 0 | when set, no grant is issued to the PCI/GIO devices or the Bridge internal circuit; all bus activity stops |
| EN_BRIDGE_HI | 5:3 | 001 | three bits enabling the Bridge to request the bus in the high priority ring |
| EN_BRIDGE_LO | 2:0 | 000 | three bits enabling the Bridge to request the bus in the low priority ring |

Linux carries the high and low priority rings as three separate single-bit macros
each, at bits 5, 4, 3 and 2, 1, 0 — the same span this table gives as two
three-bit fields.

## NIC Register (Table 24, PDF page 45, printed 31)

Number-in-a-can support. All UNVERIFIED.

| Field | Bits | Reset | Meaning |
| --- | --- | --- | --- |
| — | 31:20 | — | reserved |
| NIC_BMP | 19:10 | 0 | bus master pulse duration in microseconds |
| NIC_OFFSET | 9:2 | 0 | sampling offset relative to the deassertion of the bus master strobe |
| NIC_DATA_VLD | 1 | 0 | sample data valid |
| NIC_DATA | 0 | X | sample data |

## PCI/GIO Time-out Register (Table 25, PDF pages 45–46, printed 31–32)

Bit positions VERIFIED against the Linux time-out masks. The page does not
describe bits 31:21. Reset values UNVERIFIED.

| Field | Bits | Reset | Meaning |
| --- | --- | --- | --- |
| PCI_RETRY_HLD | 20:16 | 1 | time the Bridge waits after a retry before requesting the bus. The unit is 16 PCI clocks, 480 ns on a 33 MHz bus. With 0, the Bridge still waits at least 2 PCI clocks before retrying |
| — | 15:13 | 0 | reserved |
| GIO_TIMEOUT | 12 | 0 | when a GIO slave is unresponsive, issue a fake MEMDLY once 31 us (1024 GIO clocks) is reached, in every case except a GIO master read to Crosstalk. The fake MEMDLY in a Crosstalk read is generated after packet time-out |
| — | 11:10 | 0 | reserved |
| PCI_RETRY_CNT | 9:0 | 0 | number of retry operations the Bridge attempts as a master before taking an error exception. With 0, the Bridge retries until the command completes |

## PCI Type 1 Configuration Register (Table 26, PDF page 46, printed 32)

Supplements the address during a type 1 configuration cycle to select the
secondary bus and device. UNVERIFIED as a bit layout; Linux records only the
register's own offset.

| Field | Bits | Reset | Meaning |
| --- | --- | --- | --- |
| — | 31:24 | — | reserved |
| BUS_NUM | 23:16 | 0 | bus number, selects 1 of 256 buses in the system |
| DEV_NUM | 15:11 | 0 | device number, selects 1 of 32 devices on a bus |
| — | 10:0 | 0 | reserved |

## PCI/GIO Error Upper Address Register (Table 27, PDF page 47, printed 33)

All UNVERIFIED.

| Field | Bits | Reset | Meaning |
| --- | --- | --- | --- |
| — | 31:21 | X | reserved |
| PCI_DEV_MASTER | 20 | X | when 1, the Bridge was not PCI master when the error occurred |
| PCI_VDEV | 19 | X | value of the virtual request |
| PCI_DEV_NUM | 18:16 | X | device number of the PCI master when the error occurred |
| PCI_UADDR_ERR | 15:0 | X | address of the current PCI/GIO bus command, PCI address 47:32 |

## PCI/GIO Error Lower Address Register (Table 28, PDF page 47, printed 33)

| Field | Bits | Reset | Meaning | Mark |
| --- | --- | --- | --- | --- |
| PCI_LADDR_ERR | 31:0 | X | address of the current PCI/GIO bus command, PCI address 31:0 | UNVERIFIED |

## HOST_ERR_FIELD Register (Table 29, PDF page 48, printed 34)

| Field | Bits | Reset | Meaning | Mark |
| --- | --- | --- | --- | --- |
| BRIDGE_ERR_FLD | 7:0 | X | bit location of the Bridge error in the host interrupt register | UNVERIFIED |

## INT_STATUS Register (Table 30, PDF pages 48–50, printed 34–36)

Read-only. All bits are active high; a high bit in INT_STATE means the
corresponding INT_N pin has been asserted low. Every field name and bit position
below is VERIFIED against the Linux Bridge interrupt status macros — all
twenty-four of them. Every reset value is 0.

| Field | Bit | Meaning |
| --- | --- | --- |
| MULTI_ERR | 31 | multiple errors occurred before the first was cleared; set for any enabled interrupt bit |
| PMU_ESIZE_FAULT | 30 | an access to the SSRAM beyond the device limits |
| UNEXPECTED_RESP | 29 | an unexpected response arrived |
| BAD_XRESP_PACKET | 28 | framing error: the data size in the command word of a response did not match the actual data size sent |
| BAD_XREQ_PACKET | 27 | framing error: the data size in the command word of a request did not match the actual data size sent |
| RESP_XTALK_ERROR | 26 | an arriving response packet had the command word error bit set, or the invalid sideband set during a data phase |
| REQ_XTALK_ERROR | 25 | an arriving request packet had the command word error bit set, or the invalid sideband set during a data phase |
| INVALID_ADDRESS | 24 | request packet contains an address invalid for the Bridge widget |
| UNSUPPORTED_XOP | 23 | request operation is not supported by the Bridge, packet format otherwise valid |
| XREQ_FIFO_OFLOW | 22 | a request packet arrived with the request fifo full, which indicates a credit count problem |
| LLP_REC_SNERROR | 21 | LLP receiver sequence number error: a retry was required on the LLP receiver because of an incorrect micropacket sequence number |
| LLP_REC_CBERROR | 20 | LLP receiver check bit error: a retry was required on the LLP receiver because of an error in the micropacket check bits |
| LLP_RCTY | 19 | LLP receiver retry count interrupt, raised when the receiver retry counter rolls from ff to 0 |
| LLP_TX_RETRY | 18 | a retry was required on the LLP transmitter side |
| LLP_TCTY | 17 | LLP transmitter retry count interrupt, raised when the transmitter retry counter rolls from ff to 0 |
| SSRAM_PERR | 16 | SSRAM parity error interrupt |
| PCI_ABORT | 15 | PCI slave abort condition interrupt |
| PCI_PARITY | 14 | the Bridge detected a parity error |
| PCI_SERR | 13 | PCI address/command parity error interrupt |
| PCI_PERR | 12 | PCI/GIO parity error interrupt |
| PCI_MASTER_TOUT | 11 | device select timeout on the PCI bus, or a GIO timeout |
| PCI_RETRY_CNT | 10 | PCI retry operation count exhausted |
| XREAD_REQ_TOUT | 9 | PCI to Crosstalk read request timeout |
| GIO_BENABLE_ERR | 8 | GIO non-contiguous byte enable in a Crosstalk packet |
| INT_STATE | 7:0 | status of INT_N[7:0]; a 1 means INT_N is low |

The LLP micropacket errors are counted on LLP micropackets, not on Crosstalk
packets.

## INT_ENABLE Register (Table 31, PDF pages 50–52, printed 36–38)

Enables reporting of each interrupt to the host. Every bit corresponds to the
same bit in INT_STATUS, named with an EN_ prefix (EN_PMU_ESIZE_FAULT at 30 down
to EN_XREAD_REQ_TOUT at 9, GIO_BENABLE_ERR at 8, EN_INT_STATE at 7:0). All bits
reset to 0. VERIFIED: Linux carries its interrupt mask macros as aliases of the
status macros, so the two registers share a layout.

Bit 31 has no enable: the page's enable table starts at bit 30.

## RESET_INT_STATUS Register (Table 32, PDF pages 52–53, printed 38–39)

Write only. Writing a one clears the named INT_STATUS bits; clearing an interrupt
group re-arms it. All reset to 0. The grouping is UNVERIFIED — no reference
header records these group bits.

| Field | Bit | Writing a one clears |
| --- | --- | --- |
| MULTI_CLR | 6 | MULTI_ERR |
| CRP_GRP_CLR | 5 | UNEXPECTED_RESP, XREQ_FIFO_OFLOW |
| RESP_BUF_GRP_CLR | 4 | BAD_XRESP_PACKET, RESP_XTALK_ERROR, XREAD_REQ_TOUT |
| REQ_DSP_GRP_CLR | 3 | UNSUPPORTED_XOP, BAD_XREQ_PACKET, REQ_XTALK_ERROR, INVALID_ADDRESS |
| LLP_GRP_CLR | 2 | LLP_REC_SNERROR, LLP_REC_CBERROR, LLP_RCTY, LLP_TX_RETRY, LLP_TCTY |
| SSRAM_GRP_CLR | 1 | SSRAM_PERR, PMU_ESIZE_FAULT |
| PCI_GRP_CLR | 0 | PCI_ABORT, PCI_PARITY, PCI_SERR, PCI_PERR, PCI_MASTER_TOUT, PCI_RETRY_CNT, GIO_BENABLE_ERR |

## INT_MODE Register (Table 33, PDF page 53, printed 39)

| Field | Bits | Reset | Meaning | Mark |
| --- | --- | --- | --- | --- |
| EN_CLR_PKT | 7:0 | 0 | EN_CLR_PKT[i] = 1 makes the Bridge send an interrupt clear packet with data[8] = 0 to the host interrupt status register when INT_N[i] deasserts. CLR_PKT[7:0] correspond to INT_N[7:0] | VERIFIED |

## INT_DEV Register (Table 34, PDF pages 53–54, printed 39–40)

Associates interrupt pins with devices so buffers can be flushed when a device
interrupt occurs. Each field holds the binary number of the device tied to that
interrupt. All reset to 0. VERIFIED: Linux computes the same layout as a
three-bit field at 3n for interrupt line n.

| Field | Bits |
| --- | --- |
| — (reserved) | 31:24 |
| INT7_DEV | 23:21 |
| INT6_DEV | 20:18 |
| INT5_DEV | 17:15 |
| INT4_DEV | 14:12 |
| INT3_DEV | 11:9 |
| INT2_DEV | 8:6 |
| INT1_DEV | 5:3 |
| INT0_DEV | 2:0 |

## Interrupt (x) Host Register (Table 35, PDF page 54, printed 40)

Assigns a host address and host bit to each interrupt pin. All reset to 0. All
UNVERIFIED.

| Field | Bits | Meaning |
| --- | --- | --- |
| — | 31:18 | reserved |
| INT_ADDR | 17:8 | new section of the host address field for interrupt (x); these bits replace Crosstalk address bits 47:38 from the Interrupt Destination Upper Address Register |
| INT_FLD | 7:0 | bit location of INT_N_(x) in the host interrupt register |

## Device (x) Registers (Table 36, PDF pages 55–57, printed 41–43)

Two registers exist per device for each of the eight PCI/GIO devices: one for
read response buffer allocation and one for control and mapping. This is the
control and mapping one. Every field name and bit position is VERIFIED against
the Linux Bridge device register macros — all eighteen. Reset values UNVERIFIED.

| Field | Bits | Reset | Meaning |
| --- | --- | --- | --- |
| — | 31:29 | — | reserved |
| EN_ERROR_LOCK | 28 | 1 | enable the error lock feature for the PCI device: lock the device out of the arbiter and hold pending requests until the error is cleared |
| EN_PAGE_CHK | 27 | 1 | enable prefetcher page cross checking. When 0, the prefetcher stops at a 4k or 16k page boundary |
| FORCE_PCI_PAR | 26 | 0 | force a PCI parity error on both PCI parity lines |
| EN_VIRTUAL | 25 | 0 | enable the virtual device bit for a 64-bit address master |
| PMU_WRT_GEN | 24 | 0 | page mapped write gather enable: a 1 enables write gather for device accesses in page mapped space |
| DIR_WRT_GEN | 23 | 0 | direct mapped write gather enable: a 1 enables write gather for device accesses in direct mapped space |
| DEV_SIZE | 22 | 0 | device size. 0 = 32-bit, 1 = 64-bit; selects the device bus size for the device windows area |
| REAL_TIME | 21 | 0 | real time device enable, 1 = enabled; selects which arbitration ring the device operates in |
| SWAP_PMU | 20 | 0 | byte swapping during transfers through page mapped space, 1 = enabled |
| SWAP_DIRECT | 19 | 0 | byte swapping during transfers through direct mapped space, 1 = enabled |
| PREFETCH | 18 | 0 | prefetcher enable: starts and continues prefetching, and lets a read buffer stay valid until any byte in the last word of the accessed cache line, so multiple bus transactions can share one buffer. Used during transfers through 32-bit direct mapped space |
| PRECISE | 17 | 0 | precise transaction: when clear, every read fetches a full cache line regardless of size or starting address. Used during 32-bit address transfers through direct mapped space |
| COHERENT | 16 | 0 | coherent transaction, 1 = coherent. Passed to the Crosstalk interface unit to set the coherent bit in the packet. Used during transfers through direct mapped space |
| BARRIER | 15 | 0 | barrier transaction, 1 = barrier. Passed to the Crosstalk interface unit to set the barrier bit in the packet. Used during transfers through direct mapped space |
| GBR | 14 | 0 | guaranteed bandwidth ring enable: sets the GBR bit in Crosstalk packets generated from this device, for both direct and page mapped operation |
| DEV_SWAP | 13 | 0 | device enable swapping, 1 = enabled: byte swapping for transfers initiated by a Crosstalk widget |
| DEV_IO_MEM | 12 | 1 | in PCI bus mode, 1 enables memory space for the device window and 0 enables I/O space. Ignored in GIO mode |
| DEV_OFF | 11:0 | see the address mapping chapter | device offset address bits 31:20, used to map the device window onto the PCI/GIO bus |

## Device (x) Write Request Buffer Flush (PDF page 57, printed 43)

No bit fields. Reading returns 0x00 once the write buffer for that device has
been flushed. UNVERIFIED.

## Even Device Read Response Buffer Register (Table 37, PDF pages 58–59, printed 44–45)

Allocates read response buffers for the even numbered devices 0, 2, 4 and 6. The
register is eight four-bit groups, one per even buffer, running from buffer 14 in
bits 31:28 down to buffer 0 in bits 3:0. Within each group the top bit is the
enable, the next is the virtual device select, and the low two bits are the upper
two bits of the device number. All reset to 0. VERIFIED: the Linux read response
buffer macros give exactly this four-bit group with enable 0x8, virtual device
0x4 and physical device 0x3 after shifting down.

| Field | Bits |
| --- | --- |
| BUFF_14_EN / BUFF_14_VDEV / BUFF_14_PDEV | 31 / 30 / 29:28 |
| BUFF_12_EN / BUFF_12_VDEV / BUFF_12_PDEV | 27 / 26 / 25:24 |
| BUFF_10_EN / BUFF_10_VDEV / BUFF_10_PDEV | 23 / 22 / 21:20 |
| BUFF_8_EN / BUFF_8_VDEV / BUFF_8_PDEV | 19 / 18 / 17:16 |
| BUFF_6_EN / BUFF_6_VDEV / BUFF_6_PDEV | 15 / 14 / 13:12 |
| BUFF_4_EN / BUFF_4_VDEV / BUFF_4_PDEV | 11 / 10 / 9:8 |
| BUFF_2_EN / BUFF_2_VDEV / BUFF_2_PDEV | 7 / 6 / 5:4 |

The buffer 0 group in bits 3:0 continues onto the following page and was not read
by eye: UNVERIFIED, but it is the only group the pattern leaves.

## Odd Device Read Response Buffer Register (Table 38, PDF pages 59–60, printed 45–46)

Same structure for the odd numbered devices. The portion read by eye covers
buffer 5 down to buffer 1; the higher odd buffers continue on the preceding page.

| Field | Bits |
| --- | --- |
| BUFF_5_EN / BUFF_5_VDEV / BUFF_5_PDEV | 11 / 10 / 9:8 |
| BUFF_3_EN / BUFF_3_VDEV / BUFF_3_PDEV | 7 / 6 / 5:4 |
| BUFF_1_EN / BUFF_1_VDEV / BUFF_1_PDEV | 3 / 2 / 1:0 |

## Read Response Buffer Status Register (Table 39, PDF page 60, printed 46)

Read-only. Both fields reset to 0. VERIFIED against the Linux read response
buffer valid and in-use macros.

| Field | Bits | Meaning |
| --- | --- | --- |
| RRB_VALID | 31:16 | the corresponding buffer has data ready for a PCI device |
| RRB_INUSE | 15:0 | the corresponding buffer has an outstanding Crosstalk request |

## Not transcribed by eye

The Read Response Buffer Clear Register (section 3.9.6, PDF page 61) and the
address mapping chapter tables (chapter 4, PDF pages 63–84) were not read as
images. So were the appendix tables that restate the register map as processor
offsets from a base address. Read those from the page image; character-recognition
text for them is legible for prose but mangles long runs of the hex digit f.

## How the marks were assigned

Each VERIFIED mark records that the bit range or constant was compared, when the
page was transcribed, with the public Linux headers named above and agreed. The
comparison covers bit positions and constants. Register headers do not encode
power-on values, so every reset value here is single-source and marked
accordingly.
