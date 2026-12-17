/* generated from devices/xframe/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 d82c327efd3b764e2088fa78c81716f3a42cf8b238ec371c207f650d7dae77c8 */
/* Neterion Xframe 10-Gigabit Ethernet controller (SGI 10-Gigabit Ethernet
 * card), the offsets, bits and layouts the held sources establish */
#ifndef XFRAME_GEN_H
#define XFRAME_GEN_H

#include <stdint.h>


#define XFRAME_ADAPTER_STATUS_OFFSET                 0x108u /* inferred */
/* inferred */
#define XFRAME_ADAPTER_STATUS_RMAC_LOCAL_FAULT       0x100000000000000ull
/* inferred */
#define XFRAME_ADAPTER_STATUS_RMAC_REMOTE_FAULT      0x200000000000000ull
#define XFRAME_DESCRIPTOR_PAGE_BYTES                 0x1000u /* inferred */
#define XFRAME_DMA_CHANNELS                          0x10u /* established */
#define XFRAME_DTX_CONTROL_OFFSET                    0x9e8u /* established */
#define XFRAME_GENERAL_INT_MASK_ENABLE               0x0u /* inferred */
#define XFRAME_GENERAL_INT_MASK_OFFSET               0x8u /* established */
#define XFRAME_GENERAL_INT_STATUS_OFFSET             0x0u /* established */
#define XFRAME_GPIO_CONTROL_OFFSET                   0x9f8u /* established */
#define XFRAME_GPIO_INT_MASK_OFFSET                  0x898u /* inferred */
#define XFRAME_GPIO_INT_STATUS_OFFSET                0x890u /* inferred */
#define XFRAME_MAC_ADDR_TABLE_ENTRIES                0x40u /* inferred */
#define XFRAME_MAC_LINK_UTIL_OFFSET                  0x2170u /* established */
#define XFRAME_MAC_RMAC_ERR_REG_OFFSET               0x2028u /* inferred */
/* inferred */
#define XFRAME_MAC_RMAC_LINK_STATE_CHANGE            0x100000000ull
#define XFRAME_MDIO_CONTROL_OFFSET                   0x9e0u /* established */
#define XFRAME_PCI_DEVICE_XFRAME_I                   0x5831u /* inferred */
#define XFRAME_PCI_DEVICE_XFRAME_II                  0x5832u /* inferred */
#define XFRAME_PCI_VENDOR_NETERION                   0x17d5u /* inferred */
/* inferred */
#define XFRAME_PIC_INT_GPIO                          0x800000000000000ull
#define XFRAME_PIC_INT_MASK_OFFSET                   0x808u /* inferred */
#define XFRAME_PIC_INT_STATUS_OFFSET                 0x800u /* inferred */
/* inferred */
#define XFRAME_PIC_INT_TX                            0x8000000000000000ull
#define XFRAME_RING_MODE_1                           0x0u /* inferred */
#define XFRAME_RING_MODE_3                           0x1u /* inferred */
#define XFRAME_RING_MODE_5                           0x2u /* inferred */
#define XFRAME_RTI_COMMAND_MEM_OFFSET                0x19b8u /* established */
#define XFRAME_RTI_DATA1_MEM_OFFSET                  0x19c0u /* established */
#define XFRAME_RTI_DATA2_MEM_OFFSET                  0x19c8u /* established */
#define XFRAME_RXD_FIVE_BUFFER_BYTES                 0x40u /* inferred */
#define XFRAME_RXD_FIVE_BUFFER_CONTROL_WORDS         0x3u /* inferred */
#define XFRAME_RXD_FIVE_BUFFER_POINTERS              0x5u /* inferred */
#define XFRAME_RX_COALESCE_COUNT_A_MAX               0x10u /* established */
#define XFRAME_RX_COALESCE_RANGE_A_DEFAULT           0x1u /* established */
#define XFRAME_RX_COALESCE_TIMER_DEFAULT             0x14au /* established */
#define XFRAME_RX_TRAFFIC_INT_OFFSET                 0x8f0u /* established */
#define XFRAME_SCHEDULED_INT_CTRL_OFFSET             0x918u /* inferred */
/* inferred */
#define XFRAME_SCHED_INT_CTRL_TIMER_EN               0x8000000000000000ull
#define XFRAME_STAT_ADDR_OFFSET                      0x9d8u /* inferred */
#define XFRAME_STAT_CFG_OFFSET                       0x9d0u /* inferred */
#define XFRAME_SWAPPER_CTRL_HIGH_OFFSET              0x90cu /* established */
/* established */
#define XFRAME_SWAPPER_CTRL_HIGH_VALUE               0xffffeaffu
#define XFRAME_SWAPPER_CTRL_LOW_OFFSET               0x908u /* established */
/* established */
#define XFRAME_SWAPPER_CTRL_LOW_VALUE                0xabffbfffu
#define XFRAME_SWAPPER_STATS_FE                      0x8000u /* inferred */
#define XFRAME_TXD_CTRL1_BUFFER0_SIZE_MASK           0xffffu /* inferred */
/* inferred */
#define XFRAME_TXD_CTRL1_GATHER_FIRST                0x20000000000ull
/* inferred */
#define XFRAME_TXD_CTRL1_GATHER_LAST                 0x10000000000ull
/* inferred */
#define XFRAME_TXD_CTRL1_OWN_BIT                     0x100000000000000ull
#define XFRAME_TXD_WORDS                             0x4u /* inferred */
#define XFRAME_TXPIC_INT_MASK_OFFSET                 0x818u /* inferred */
#define XFRAME_TXPIC_INT_REG_OFFSET                  0x810u /* inferred */
#define XFRAME_TXPIC_INT_SCHEDULED                   0x200000u /* inferred */
#define XFRAME_TX_TRAFFIC_INT_OFFSET                 0x8e0u /* established */
#define XFRAME_WATCHDOG_CHECK_SECONDS                0x1u /* inferred */
#define XFRAME_WATCHDOG_RESET_COUNT                  0xfu /* inferred */

#endif /* XFRAME_GEN_H */
