/* generated from devices/tigon/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 5ff5ec6069d90fee3ba50bd2a7115512161496b4511c99c0c562dee13adde267 */
/* Alteon Tigon PCI/Gigabit Ethernet controller (SGI IRIS Gigabit Ethernet
 * board) */
#ifndef TIGON_GEN_H
#define TIGON_GEN_H

#include <stdint.h>


/*
 * Miscellaneous Host Control. The read-write bits sit in the low byte, so a
 * host that writes a byte-wide No Swap value can copy that byte into every
 * lane. The manual gives no reset value for this register.
 */
/* misc_host_ctl: rw32, reset unknown */
#define TIGON_MISC_HOST_CTL_OFFSET                   0x40u /* established */
#define TIGON_MISC_HOST_CTL_GATE_ARRAY_REVISION_SHIFT 28 /* established */
#define TIGON_MISC_HOST_CTL_GATE_ARRAY_REVISION_MASK 0xfu
#define TIGON_MISC_HOST_CTL_GATE_ARRAY_REVISION_INPLACE (TIGON_MISC_HOST_CTL_GATE_ARRAY_REVISION_MASK << TIGON_MISC_HOST_CTL_GATE_ARRAY_REVISION_SHIFT)
#define TIGON_MISC_HOST_CTL_MASK_PCI_INTERRUPT_SHIFT 6 /* established */
#define TIGON_MISC_HOST_CTL_MASK_PCI_INTERRUPT_MASK  0x1u
#define TIGON_MISC_HOST_CTL_MASK_PCI_INTERRUPT_INPLACE (TIGON_MISC_HOST_CTL_MASK_PCI_INTERRUPT_MASK << TIGON_MISC_HOST_CTL_MASK_PCI_INTERRUPT_SHIFT)
#define TIGON_MISC_HOST_CTL_ENDIAN_WORD_SWAP_SHIFT   5 /* established */
#define TIGON_MISC_HOST_CTL_ENDIAN_WORD_SWAP_MASK    0x1u
#define TIGON_MISC_HOST_CTL_ENDIAN_WORD_SWAP_INPLACE (TIGON_MISC_HOST_CTL_ENDIAN_WORD_SWAP_MASK << TIGON_MISC_HOST_CTL_ENDIAN_WORD_SWAP_SHIFT)
#define TIGON_MISC_HOST_CTL_ENDIAN_BYTE_SWAP_SHIFT   4 /* established */
#define TIGON_MISC_HOST_CTL_ENDIAN_BYTE_SWAP_MASK    0x1u
#define TIGON_MISC_HOST_CTL_ENDIAN_BYTE_SWAP_INPLACE (TIGON_MISC_HOST_CTL_ENDIAN_BYTE_SWAP_MASK << TIGON_MISC_HOST_CTL_ENDIAN_BYTE_SWAP_SHIFT)
#define TIGON_MISC_HOST_CTL_HARD_RESET_SHIFT         3 /* established */
#define TIGON_MISC_HOST_CTL_HARD_RESET_MASK          0x1u
#define TIGON_MISC_HOST_CTL_HARD_RESET_INPLACE (TIGON_MISC_HOST_CTL_HARD_RESET_MASK << TIGON_MISC_HOST_CTL_HARD_RESET_SHIFT)
#define TIGON_MISC_HOST_CTL_CLEAR_INTERRUPT_SHIFT    1 /* established */
#define TIGON_MISC_HOST_CTL_CLEAR_INTERRUPT_MASK     0x1u
#define TIGON_MISC_HOST_CTL_CLEAR_INTERRUPT_INPLACE (TIGON_MISC_HOST_CTL_CLEAR_INTERRUPT_MASK << TIGON_MISC_HOST_CTL_CLEAR_INTERRUPT_SHIFT)
#define TIGON_MISC_HOST_CTL_INTERRUPT_STATE_SHIFT    0 /* established */
#define TIGON_MISC_HOST_CTL_INTERRUPT_STATE_MASK     0x1u
#define TIGON_MISC_HOST_CTL_INTERRUPT_STATE_INPLACE (TIGON_MISC_HOST_CTL_INTERRUPT_STATE_MASK << TIGON_MISC_HOST_CTL_INTERRUPT_STATE_SHIFT)

/*
 * Miscellaneous Local Control. The IRIX eg driver sets the SRAM bank size field
 * to 512 KB at start-up and uses the four serial EEPROM bits to clock the
 * station address out of the card.
 */
/* misc_local_control: rw32, reset 0x0 */
#define TIGON_MISC_LOCAL_CONTROL_OFFSET              0x44u /* established */
#define TIGON_MISC_LOCAL_CONTROL_EEPROM_DATA_IN_SHIFT 23 /* established */
#define TIGON_MISC_LOCAL_CONTROL_EEPROM_DATA_IN_MASK 0x1u
#define TIGON_MISC_LOCAL_CONTROL_EEPROM_DATA_IN_INPLACE (TIGON_MISC_LOCAL_CONTROL_EEPROM_DATA_IN_MASK << TIGON_MISC_LOCAL_CONTROL_EEPROM_DATA_IN_SHIFT)
#define TIGON_MISC_LOCAL_CONTROL_EEPROM_DATA_OUT_SHIFT 22 /* established */
#define TIGON_MISC_LOCAL_CONTROL_EEPROM_DATA_OUT_MASK 0x1u
#define TIGON_MISC_LOCAL_CONTROL_EEPROM_DATA_OUT_INPLACE (TIGON_MISC_LOCAL_CONTROL_EEPROM_DATA_OUT_MASK << TIGON_MISC_LOCAL_CONTROL_EEPROM_DATA_OUT_SHIFT)
/* established */
#define TIGON_MISC_LOCAL_CONTROL_EEPROM_DATA_OUT_ENABLE_SHIFT 21
#define TIGON_MISC_LOCAL_CONTROL_EEPROM_DATA_OUT_ENABLE_MASK 0x1u
#define TIGON_MISC_LOCAL_CONTROL_EEPROM_DATA_OUT_ENABLE_INPLACE (TIGON_MISC_LOCAL_CONTROL_EEPROM_DATA_OUT_ENABLE_MASK << TIGON_MISC_LOCAL_CONTROL_EEPROM_DATA_OUT_ENABLE_SHIFT)
#define TIGON_MISC_LOCAL_CONTROL_EEPROM_CLOCK_OUT_SHIFT 20 /* established */
#define TIGON_MISC_LOCAL_CONTROL_EEPROM_CLOCK_OUT_MASK 0x1u
#define TIGON_MISC_LOCAL_CONTROL_EEPROM_CLOCK_OUT_INPLACE (TIGON_MISC_LOCAL_CONTROL_EEPROM_CLOCK_OUT_MASK << TIGON_MISC_LOCAL_CONTROL_EEPROM_CLOCK_OUT_SHIFT)
#define TIGON_MISC_LOCAL_CONTROL_SRAM_BANK_SIZE_SHIFT 8 /* established */
#define TIGON_MISC_LOCAL_CONTROL_SRAM_BANK_SIZE_MASK 0x3u
#define TIGON_MISC_LOCAL_CONTROL_SRAM_BANK_SIZE_INPLACE (TIGON_MISC_LOCAL_CONTROL_SRAM_BANK_SIZE_MASK << TIGON_MISC_LOCAL_CONTROL_SRAM_BANK_SIZE_SHIFT)
#define TIGON_MISC_LOCAL_CONTROL_SET_INTERRUPT_SHIFT 2 /* established */
#define TIGON_MISC_LOCAL_CONTROL_SET_INTERRUPT_MASK  0x1u
#define TIGON_MISC_LOCAL_CONTROL_SET_INTERRUPT_INPLACE (TIGON_MISC_LOCAL_CONTROL_SET_INTERRUPT_MASK << TIGON_MISC_LOCAL_CONTROL_SET_INTERRUPT_SHIFT)
#define TIGON_MISC_LOCAL_CONTROL_CLEAR_INTERRUPT_SHIFT 1 /* established */
#define TIGON_MISC_LOCAL_CONTROL_CLEAR_INTERRUPT_MASK 0x1u
#define TIGON_MISC_LOCAL_CONTROL_CLEAR_INTERRUPT_INPLACE (TIGON_MISC_LOCAL_CONTROL_CLEAR_INTERRUPT_MASK << TIGON_MISC_LOCAL_CONTROL_CLEAR_INTERRUPT_SHIFT)
#define TIGON_MISC_LOCAL_CONTROL_INTERRUPT_STATE_SHIFT 0 /* established */
#define TIGON_MISC_LOCAL_CONTROL_INTERRUPT_STATE_MASK 0x1u
#define TIGON_MISC_LOCAL_CONTROL_INTERRUPT_STATE_INPLACE (TIGON_MISC_LOCAL_CONTROL_INTERRUPT_STATE_MASK << TIGON_MISC_LOCAL_CONTROL_INTERRUPT_STATE_SHIFT)

/*
 * PCI State. All bits are zero at reset. The Miscellaneous Host Control reset
 * does not change this register. Bit 20 and the bits under it are the ones the
 * host-bus rules turn on.
 */
/* pci_state: rw32, reset 0x0 */
#define TIGON_PCI_STATE_OFFSET                       0x5cu /* established */
#define TIGON_PCI_STATE_DEFAULT_PCI_WRITE_COMMAND_SHIFT 28 /* established */
#define TIGON_PCI_STATE_DEFAULT_PCI_WRITE_COMMAND_MASK 0xfu
#define TIGON_PCI_STATE_DEFAULT_PCI_WRITE_COMMAND_INPLACE (TIGON_PCI_STATE_DEFAULT_PCI_WRITE_COMMAND_MASK << TIGON_PCI_STATE_DEFAULT_PCI_WRITE_COMMAND_SHIFT)
#define TIGON_PCI_STATE_DEFAULT_PCI_READ_COMMAND_SHIFT 24 /* established */
#define TIGON_PCI_STATE_DEFAULT_PCI_READ_COMMAND_MASK 0xfu
#define TIGON_PCI_STATE_DEFAULT_PCI_READ_COMMAND_INPLACE (TIGON_PCI_STATE_DEFAULT_PCI_READ_COMMAND_MASK << TIGON_PCI_STATE_DEFAULT_PCI_READ_COMMAND_SHIFT)
#define TIGON_PCI_STATE_ASSERT_ALL_PBE_ON_WRITES_SHIFT 23 /* established */
#define TIGON_PCI_STATE_ASSERT_ALL_PBE_ON_WRITES_MASK 0x1u
#define TIGON_PCI_STATE_ASSERT_ALL_PBE_ON_WRITES_INPLACE (TIGON_PCI_STATE_ASSERT_ALL_PBE_ON_WRITES_MASK << TIGON_PCI_STATE_ASSERT_ALL_PBE_ON_WRITES_SHIFT)
#define TIGON_PCI_STATE_PCI_ROM_RETRY_SHIFT          22 /* established */
#define TIGON_PCI_STATE_PCI_ROM_RETRY_MASK           0x1u
#define TIGON_PCI_STATE_PCI_ROM_RETRY_INPLACE (TIGON_PCI_STATE_PCI_ROM_RETRY_MASK << TIGON_PCI_STATE_PCI_ROM_RETRY_SHIFT)
#define TIGON_PCI_STATE_PCI_ROM_DESIRED_SHIFT        21 /* established */
#define TIGON_PCI_STATE_PCI_ROM_DESIRED_MASK         0x1u
#define TIGON_PCI_STATE_PCI_ROM_DESIRED_INPLACE (TIGON_PCI_STATE_PCI_ROM_DESIRED_MASK << TIGON_PCI_STATE_PCI_ROM_DESIRED_SHIFT)
#define TIGON_PCI_STATE_BUS_32BIT_SHIFT              20 /* established */
#define TIGON_PCI_STATE_BUS_32BIT_MASK               0x1u
#define TIGON_PCI_STATE_BUS_32BIT_INPLACE (TIGON_PCI_STATE_BUS_32BIT_MASK << TIGON_PCI_STATE_BUS_32BIT_SHIFT)
#define TIGON_PCI_STATE_PCI_66MHZ_BUS_SHIFT          19 /* established */
#define TIGON_PCI_STATE_PCI_66MHZ_BUS_MASK           0x1u
#define TIGON_PCI_STATE_PCI_66MHZ_BUS_INPLACE (TIGON_PCI_STATE_PCI_66MHZ_BUS_MASK << TIGON_PCI_STATE_PCI_66MHZ_BUS_SHIFT)
#define TIGON_PCI_STATE_NO_WORD_SWAP_DMA_SHIFT       18 /* established */
#define TIGON_PCI_STATE_NO_WORD_SWAP_DMA_MASK        0x1u
#define TIGON_PCI_STATE_NO_WORD_SWAP_DMA_INPLACE (TIGON_PCI_STATE_NO_WORD_SWAP_DMA_MASK << TIGON_PCI_STATE_NO_WORD_SWAP_DMA_SHIFT)
#define TIGON_PCI_STATE_USE_MEM_READ_MULTIPLE_SHIFT  17 /* established */
#define TIGON_PCI_STATE_USE_MEM_READ_MULTIPLE_MASK   0x1u
#define TIGON_PCI_STATE_USE_MEM_READ_MULTIPLE_INPLACE (TIGON_PCI_STATE_USE_MEM_READ_MULTIPLE_MASK << TIGON_PCI_STATE_USE_MEM_READ_MULTIPLE_SHIFT)
#define TIGON_PCI_STATE_DMA_WRITE_MAX_SHIFT          5 /* established */
#define TIGON_PCI_STATE_DMA_WRITE_MAX_MASK           0x7u
#define TIGON_PCI_STATE_DMA_WRITE_MAX_INPLACE (TIGON_PCI_STATE_DMA_WRITE_MAX_MASK << TIGON_PCI_STATE_DMA_WRITE_MAX_SHIFT)
#define TIGON_PCI_STATE_DMA_READ_MAX_SHIFT           2 /* established */
#define TIGON_PCI_STATE_DMA_READ_MAX_MASK            0x7u
#define TIGON_PCI_STATE_DMA_READ_MAX_INPLACE (TIGON_PCI_STATE_DMA_READ_MAX_MASK << TIGON_PCI_STATE_DMA_READ_MAX_SHIFT)
#define TIGON_PCI_STATE_FORCE_RESET_SHIFT            0 /* established */
#define TIGON_PCI_STATE_FORCE_RESET_MASK             0x1u
#define TIGON_PCI_STATE_FORCE_RESET_INPLACE (TIGON_PCI_STATE_FORCE_RESET_MASK << TIGON_PCI_STATE_FORCE_RESET_SHIFT)

/*
 * Window Base Address, the card-local address that the 2 KB memory window
 * shows; the low 11 bits are ignored for window use. The eg driver parks it at
 * the send ring pointer address (hex 3800) after each firmware download or
 * EEPROM read and moves it to load firmware text, rodata and data. The manual
 * gives no reset value.
 */
/* window_base: rw32, reset unknown */
#define TIGON_WINDOW_BASE_OFFSET                     0x68u /* established */

/*
 * DMA Write State, the state of the write channel that moves data from the card
 * to the host. The manual gives no reset value.
 */
/* dma_write_state: rw32, reset unknown */
#define TIGON_DMA_WRITE_STATE_OFFSET                 0xa0u /* established */
#define TIGON_DMA_WRITE_STATE_FORCE_32BIT_PCI_SHIFT  3 /* established */
#define TIGON_DMA_WRITE_STATE_FORCE_32BIT_PCI_MASK   0x1u
#define TIGON_DMA_WRITE_STATE_FORCE_32BIT_PCI_INPLACE (TIGON_DMA_WRITE_STATE_FORCE_32BIT_PCI_MASK << TIGON_DMA_WRITE_STATE_FORCE_32BIT_PCI_SHIFT)
#define TIGON_DMA_WRITE_STATE_DMA_ACTIVE_SHIFT       2 /* established */
#define TIGON_DMA_WRITE_STATE_DMA_ACTIVE_MASK        0x1u
#define TIGON_DMA_WRITE_STATE_DMA_ACTIVE_INPLACE (TIGON_DMA_WRITE_STATE_DMA_ACTIVE_MASK << TIGON_DMA_WRITE_STATE_DMA_ACTIVE_SHIFT)
#define TIGON_DMA_WRITE_STATE_DMA_NO_SWAP_SHIFT      1 /* established */
#define TIGON_DMA_WRITE_STATE_DMA_NO_SWAP_MASK       0x1u
#define TIGON_DMA_WRITE_STATE_DMA_NO_SWAP_INPLACE (TIGON_DMA_WRITE_STATE_DMA_NO_SWAP_MASK << TIGON_DMA_WRITE_STATE_DMA_NO_SWAP_SHIFT)
#define TIGON_DMA_WRITE_STATE_DMA_RESET_SHIFT        0 /* established */
#define TIGON_DMA_WRITE_STATE_DMA_RESET_MASK         0x1u
#define TIGON_DMA_WRITE_STATE_DMA_RESET_INPLACE (TIGON_DMA_WRITE_STATE_DMA_RESET_MASK << TIGON_DMA_WRITE_STATE_DMA_RESET_SHIFT)

/*
 * DMA Read State, the state of the read channel that moves data from the host
 * to the card. The manual gives no reset value.
 */
/* dma_read_state: rw32, reset unknown */
#define TIGON_DMA_READ_STATE_OFFSET                  0xb0u /* established */
#define TIGON_DMA_READ_STATE_FORCE_32BIT_PCI_SHIFT   3 /* established */
#define TIGON_DMA_READ_STATE_FORCE_32BIT_PCI_MASK    0x1u
#define TIGON_DMA_READ_STATE_FORCE_32BIT_PCI_INPLACE (TIGON_DMA_READ_STATE_FORCE_32BIT_PCI_MASK << TIGON_DMA_READ_STATE_FORCE_32BIT_PCI_SHIFT)
#define TIGON_DMA_READ_STATE_DMA_ACTIVE_SHIFT        2 /* established */
#define TIGON_DMA_READ_STATE_DMA_ACTIVE_MASK         0x1u
#define TIGON_DMA_READ_STATE_DMA_ACTIVE_INPLACE (TIGON_DMA_READ_STATE_DMA_ACTIVE_MASK << TIGON_DMA_READ_STATE_DMA_ACTIVE_SHIFT)
#define TIGON_DMA_READ_STATE_DMA_NO_SWAP_SHIFT       1 /* established */
#define TIGON_DMA_READ_STATE_DMA_NO_SWAP_MASK        0x1u
#define TIGON_DMA_READ_STATE_DMA_NO_SWAP_INPLACE (TIGON_DMA_READ_STATE_DMA_NO_SWAP_MASK << TIGON_DMA_READ_STATE_DMA_NO_SWAP_SHIFT)
#define TIGON_DMA_READ_STATE_DMA_RESET_SHIFT         0 /* established */
#define TIGON_DMA_READ_STATE_DMA_RESET_MASK          0x1u
#define TIGON_DMA_READ_STATE_DMA_RESET_INPLACE (TIGON_DMA_READ_STATE_DMA_RESET_MASK << TIGON_DMA_READ_STATE_DMA_RESET_SHIFT)

/*
 * CPU A State. The eg driver halts the processor before loading firmware,
 * writes the start address to the CPU A program counter, clears halt to start
 * it, and one second after a reset tests the ROM fail bit to decide whether the
 * card passed its own start-up. The manual gives no reset value for the whole
 * register; the ROM fail bit alone is stated to be set by reset.
 */
/* cpu_state: rw32, reset unknown */
#define TIGON_CPU_STATE_OFFSET                       0x140u /* established */
#define TIGON_CPU_STATE_HALT_CPU_SHIFT               16 /* established */
#define TIGON_CPU_STATE_HALT_CPU_MASK                0x1u
#define TIGON_CPU_STATE_HALT_CPU_INPLACE (TIGON_CPU_STATE_HALT_CPU_MASK << TIGON_CPU_STATE_HALT_CPU_SHIFT)
#define TIGON_CPU_STATE_ROM_FAIL_SHIFT               4 /* established */
#define TIGON_CPU_STATE_ROM_FAIL_MASK                0x1u
#define TIGON_CPU_STATE_ROM_FAIL_INPLACE (TIGON_CPU_STATE_ROM_FAIL_MASK << TIGON_CPU_STATE_ROM_FAIL_SHIFT)
#define TIGON_CPU_STATE_SINGLE_STEP_SHIFT            1 /* established */
#define TIGON_CPU_STATE_SINGLE_STEP_MASK             0x1u
#define TIGON_CPU_STATE_SINGLE_STEP_INPLACE (TIGON_CPU_STATE_SINGLE_STEP_MASK << TIGON_CPU_STATE_SINGLE_STEP_SHIFT)
#define TIGON_CPU_STATE_RESET_CPU_SHIFT              0 /* established */
#define TIGON_CPU_STATE_RESET_CPU_MASK               0x1u
#define TIGON_CPU_STATE_RESET_CPU_INPLACE (TIGON_CPU_STATE_RESET_CPU_MASK << TIGON_CPU_STATE_RESET_CPU_SHIFT)

/*
 * Word of mailbox 0 that raises the mailbox event, read as the least
 * significant word at the higher address. Inferred: the manual contradicts
 * itself. Section 2.7 says a write to the upper half of one of the 32
 * eight-byte locations raises the event, and section 9.12.3 says a write to the
 * least significant word does and a write to the most significant word does
 * not. The Linux driver writes its producer indexes to the words at offset 4 of
 * each location, which matches 9.12.3 if the least significant word sits at the
 * higher address. Writing mailbox 0 also deasserts the PCI interrupt pin at
 * once, so a host can clear the interrupt and pass a message in one write. The
 * manual says a mailbox may be read back as often as needed. The same word of
 * mailbox n is eight bytes after that of mailbox n minus one.
 */
/* mailbox_0_low: rw32, reset unknown */
#define TIGON_MAILBOX_0_LOW_OFFSET                   0x504u /* inferred */

/*
 * Word the eg driver writes with its command ring producer index after queuing
 * a command. The command ring has 64 entries.
 */
/* mailbox_1_low: rw32, reset unknown */
#define TIGON_MAILBOX_1_LOW_OFFSET                   0x50cu /* established */

/*
 * Word the eg driver writes with its send ring producer index after posting
 * transmit descriptors. The send ring is in host memory, 512 entries of 16
 * bytes in the late driver build.
 */
/* mailbox_2_low: rw32, reset unknown */
#define TIGON_MAILBOX_2_LOW_OFFSET                   0x514u /* established */

/*
 * Word the eg driver writes with its standard receive ring producer index after
 * posting buffers. The late driver build writes it directly; the earlier source
 * sends a set-producer-index command instead.
 */
/* mailbox_3_low: rw32, reset unknown */
#define TIGON_MAILBOX_3_LOW_OFFSET                   0x51cu /* established */

/*
 * Word the eg driver writes with its jumbo receive ring producer index after
 * posting buffers. The late driver build writes it directly; the earlier source
 * sends a set-jumbo-producer-index command instead.
 */
/* mailbox_4_low: rw32, reset unknown */
#define TIGON_MAILBOX_4_LOW_OFFSET                   0x524u /* established */

/*
 * General communication block, station address, first word: two zero pad bytes
 * then the first two address bytes in the byte order the host stores them
 * (big-endian host). The eg driver writes it from the serial EEPROM value after
 * any override, before starting firmware. The second word follows at the next
 * word offset and holds the last four address bytes.
 */
/* gencom_mac_addr_high: rw32, reset unknown */
#define TIGON_GENCOM_MAC_ADDR_HIGH_OFFSET            0x600u /* established */

/*
 * General communication block, 64-bit bus address of the host general
 * information block (high word first). The firmware reads the ring control
 * blocks and the host-memory pointers (event producer, receive return producer,
 * send consumer) from that block.
 */
/* gencom_gen_info_ptr_high: rw32, reset unknown */
#define TIGON_GENCOM_GEN_INFO_PTR_HIGH_OFFSET        0x608u /* established */

/*
 * General communication block, firmware mode word. The eg driver sets
 * fatal-error reporting, warning reporting and descriptor word swap, and in the
 * late build the do-not-fragment-jumbo bit. It leaves the data byte swap bit
 * and the three suppress-interrupt bits clear.
 */
/* gencom_mode_status: rw32, reset unknown */
#define TIGON_GENCOM_MODE_STATUS_OFFSET              0x618u /* established */
#define TIGON_GENCOM_MODE_STATUS_FATAL_SHIFT         30 /* established */
#define TIGON_GENCOM_MODE_STATUS_FATAL_MASK          0x1u
#define TIGON_GENCOM_MODE_STATUS_FATAL_INPLACE (TIGON_GENCOM_MODE_STATUS_FATAL_MASK << TIGON_GENCOM_MODE_STATUS_FATAL_SHIFT)
#define TIGON_GENCOM_MODE_STATUS_DONT_RUPT_RECVS_SHIFT 14 /* established */
#define TIGON_GENCOM_MODE_STATUS_DONT_RUPT_RECVS_MASK 0x1u
#define TIGON_GENCOM_MODE_STATUS_DONT_RUPT_RECVS_INPLACE (TIGON_GENCOM_MODE_STATUS_DONT_RUPT_RECVS_MASK << TIGON_GENCOM_MODE_STATUS_DONT_RUPT_RECVS_SHIFT)
#define TIGON_GENCOM_MODE_STATUS_DONT_RUPT_SENDS_SHIFT 13 /* established */
#define TIGON_GENCOM_MODE_STATUS_DONT_RUPT_SENDS_MASK 0x1u
#define TIGON_GENCOM_MODE_STATUS_DONT_RUPT_SENDS_INPLACE (TIGON_GENCOM_MODE_STATUS_DONT_RUPT_SENDS_MASK << TIGON_GENCOM_MODE_STATUS_DONT_RUPT_SENDS_SHIFT)
#define TIGON_GENCOM_MODE_STATUS_DONT_RUPT_EVENTS_SHIFT 12 /* established */
#define TIGON_GENCOM_MODE_STATUS_DONT_RUPT_EVENTS_MASK 0x1u
#define TIGON_GENCOM_MODE_STATUS_DONT_RUPT_EVENTS_INPLACE (TIGON_GENCOM_MODE_STATUS_DONT_RUPT_EVENTS_MASK << TIGON_GENCOM_MODE_STATUS_DONT_RUPT_EVENTS_SHIFT)
#define TIGON_GENCOM_MODE_STATUS_DONT_FRAG_JUMBOS_SHIFT 9 /* established */
#define TIGON_GENCOM_MODE_STATUS_DONT_FRAG_JUMBOS_MASK 0x1u
#define TIGON_GENCOM_MODE_STATUS_DONT_FRAG_JUMBOS_INPLACE (TIGON_GENCOM_MODE_STATUS_DONT_FRAG_JUMBOS_MASK << TIGON_GENCOM_MODE_STATUS_DONT_FRAG_JUMBOS_SHIFT)
#define TIGON_GENCOM_MODE_STATUS_BYTE_SWAP_DATA_SHIFT 4 /* established */
#define TIGON_GENCOM_MODE_STATUS_BYTE_SWAP_DATA_MASK 0x1u
#define TIGON_GENCOM_MODE_STATUS_BYTE_SWAP_DATA_INPLACE (TIGON_GENCOM_MODE_STATUS_BYTE_SWAP_DATA_MASK << TIGON_GENCOM_MODE_STATUS_BYTE_SWAP_DATA_SHIFT)
#define TIGON_GENCOM_MODE_STATUS_WARN_SHIFT          3 /* established */
#define TIGON_GENCOM_MODE_STATUS_WARN_MASK           0x1u
#define TIGON_GENCOM_MODE_STATUS_WARN_INPLACE (TIGON_GENCOM_MODE_STATUS_WARN_MASK << TIGON_GENCOM_MODE_STATUS_WARN_SHIFT)
#define TIGON_GENCOM_MODE_STATUS_WORD_SWAP_BD_SHIFT  2 /* established */
#define TIGON_GENCOM_MODE_STATUS_WORD_SWAP_BD_MASK   0x1u
#define TIGON_GENCOM_MODE_STATUS_WORD_SWAP_BD_INPLACE (TIGON_GENCOM_MODE_STATUS_WORD_SWAP_BD_MASK << TIGON_GENCOM_MODE_STATUS_WORD_SWAP_BD_SHIFT)
#define TIGON_GENCOM_MODE_STATUS_BYTE_SWAP_BD_SHIFT  1 /* established */
#define TIGON_GENCOM_MODE_STATUS_BYTE_SWAP_BD_MASK   0x1u
#define TIGON_GENCOM_MODE_STATUS_BYTE_SWAP_BD_INPLACE (TIGON_GENCOM_MODE_STATUS_BYTE_SWAP_BD_MASK << TIGON_GENCOM_MODE_STATUS_BYTE_SWAP_BD_SHIFT)

/*
 * General communication block, host DMA read configuration (a DMA state
 * register image). The eg driver writes the 16-word threshold value (hex 100).
 */
/* gencom_dma_read_config: rw32, reset unknown */
#define TIGON_GENCOM_DMA_READ_CONFIG_OFFSET          0x61cu /* established */

/*
 * General communication block, host DMA write configuration. The eg driver
 * writes the same 16-word threshold value as for reads.
 */
/* gencom_dma_write_config: rw32, reset unknown */
#define TIGON_GENCOM_DMA_WRITE_CONFIG_OFFSET         0x620u /* established */

/*
 * General communication block, transmit share of card buffer memory in 64ths.
 * The eg driver writes 16, a quarter.
 */
/* gencom_tx_buf_ratio: rw32, reset unknown */
#define TIGON_GENCOM_TX_BUF_RATIO_OFFSET             0x624u /* established */

/*
 * General communication block, event consumer index: the host tells the
 * firmware how far it has read the event ring (256 entries). The eg driver
 * writes 0 at initialization. While it waits for the firmware-operational event
 * it writes the index of the event it just consumed, not the next one, so the
 * register holds 0 after the first event; the interrupt handler writes the next
 * index after each batch of events.
 */
/* gencom_event_cons_index: rw32, reset unknown */
#define TIGON_GENCOM_EVENT_CONS_INDEX_OFFSET         0x628u /* established */

/*
 * General communication block, command consumer index, which the firmware
 * advances as it takes commands from the 64-entry command ring. The eg driver
 * never reads it by name.
 */
/* gencom_command_cons_index: rw32, reset unknown */
#define TIGON_GENCOM_COMMAND_CONS_INDEX_OFFSET       0x62cu /* established */

/*
 * General communication block, receive interrupt coalescing time in
 * microseconds: how long the firmware waits after a receive completes before
 * interrupting. Default 900 for 1500-byte frames and 350 for 9000-byte frames
 * in the late driver build, 72 in the earlier source (tunable per unit).
 */
/* gencom_recv_coal_ticks: rw32, reset unknown */
#define TIGON_GENCOM_RECV_COAL_TICKS_OFFSET          0x630u /* established */

/*
 * General communication block, send interrupt coalescing time in microseconds.
 * Default 4608 (72 times 64).
 */
/* gencom_send_coal_ticks: rw32, reset unknown */
#define TIGON_GENCOM_SEND_COAL_TICKS_OFFSET          0x634u /* established */

/*
 * General communication block, interval between statistics block updates in
 * microseconds. The firmware tick is one microsecond, and the eg driver writes
 * five million, so five seconds. A stale comment in the driver source assumes a
 * coarser tick. Both public drivers (NetBSD and Linux) set it to two seconds;
 * IRIX writes five million (five seconds).
 */
/* gencom_stat_ticks: rw32, reset unknown */
#define TIGON_GENCOM_STAT_TICKS_OFFSET               0x638u /* established */

/*
 * General communication block, send coalescing threshold in descriptors.
 * Default 64.
 */
/* gencom_send_max_coalesced_bds: rw32, reset unknown */
#define TIGON_GENCOM_SEND_MAX_COALESCED_BDS_OFFSET   0x63cu /* established */

/*
 * General communication block, receive coalescing threshold in descriptors.
 * Default 130 for 1500-byte frames and 60 for 9000-byte frames in the late
 * driver build, 6 in the earlier source (tunable per unit).
 */
/* gencom_recv_max_coalesced_bds: rw32, reset unknown */
#define TIGON_GENCOM_RECV_MAX_COALESCED_BDS_OFFSET   0x640u /* established */

/*
 * General communication block, link negotiation request word the driver builds
 * from its link preference (enable, full duplex, 1000 Mb, flow control, and
 * negotiate when the user has not forced a speed). The bit values come from a
 * firmware header the sources do not include.
 */
/* gencom_link_negotiation: rw32, reset unknown */
#define TIGON_GENCOM_LINK_NEGOTIATION_OFFSET         0x648u /* established */

/*
 * General communication block, interface unit number, written for the
 * firmware's statistics. IRIX writes zero (the statistics block's ifIndex then
 * reads zero); NetBSD writes it in ti_init2 and follows it with the
 * general-communication update command; Linux writes it once. It is the host's
 * value handed to the card, not measured by it.
 */
/* gencom_if_index: rw32, reset unknown */
#define TIGON_GENCOM_IF_INDEX_OFFSET                 0x65cu /* established */

/*
 * General communication block, interface MTU plus 18 bytes of Ethernet framing
 * (so 1518 or 9018).
 */
/* gencom_if_mtu: rw32, reset unknown */
#define TIGON_GENCOM_IF_MTU_OFFSET                   0x660u /* established */

/*
 * General communication block, interrupt mask word. The eg driver writes zero
 * once during initialization and never changes it, so firmware interrupts are
 * not masked during bring-up.
 */
/* gencom_mask_rupts: rw32, reset unknown */
#define TIGON_GENCOM_MASK_RUPTS_OFFSET               0x664u /* established */

/*
 * General communication block, link state word the firmware keeps. The eg
 * driver tests its full-duplex, 1000 Mb and 100 Mb flags when a link-up event
 * arrives. The bit values come from a firmware header the sources do not
 * include.
 */
/* gencom_link_state: rw32, reset unknown */
#define TIGON_GENCOM_LINK_STATE_OFFSET               0x668u /* established */

/*
 * General communication block, receive return ring consumer index: the host
 * tells the firmware how many return descriptors it has taken. The eg driver
 * writes zero to it at initialization and its current index after processing
 * returns.
 */
/* gencom_recv_return_cons_index: rw32, reset unknown */
#define TIGON_GENCOM_RECV_RETURN_CONS_INDEX_OFFSET   0x680u /* established */

#endif /* TIGON_GEN_H */
