/* generated from devices/bcm5701/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 4f7987d9ab3f1b0737124233a86bb719a0bb5c386badebf288ab7bef12da7195 */
/* Broadcom BCM5701 gigabit Ethernet controller (PCI 14e4:1645), identity and
 * the values IRIX's driver programs */
#ifndef BCM5701_GEN_H
#define BCM5701_GEN_H

#include <stdint.h>


#define BCM5701_CHIP_ID_A0                           0x0u /* established */
#define BCM5701_CHIP_ID_B0                           0x100u /* established */
#define BCM5701_CHIP_ID_B2                           0x102u /* established */
#define BCM5701_CHIP_ID_B5                           0x105u /* established */
/* established */
#define BCM5701_FIRMWARE_MAILBOX_DONE                0xb49a89abu
/* established */
#define BCM5701_FIRMWARE_MAILBOX_MAGIC               0x4b657654u
#define BCM5701_FIRMWARE_MAILBOX_NIC_ADDRESS         0xb50u /* established */
#define BCM5701_FIRMWARE_PROGRESS_REGISTER           0x5034u /* established */
#define BCM5701_INTERRUPT_MAILBOX_0_LOW              0x204u /* established */
#define BCM5701_IRIX_DMA_FLAG_BYTE_STREAM            0x1000u /* established */
/* established */
#define BCM5701_IRIX_DMA_RW_CTRL_5704_PCI            0x769b0480u
/* established */
#define BCM5701_IRIX_DMA_RW_CTRL_5704_PCIX           0x769b1280u
/* established */
#define BCM5701_IRIX_DMA_RW_CTRL_PCI                 0x765b0480u
/* established */
#define BCM5701_IRIX_DMA_RW_CTRL_PCIX                0x764b0080u
#define BCM5701_IRIX_FIRMWARE_POLL_PASSES            0x2eeu /* established */
#define BCM5701_IRIX_GRC_MODE_CLEAR                  0x36u /* established */
/* established */
#define BCM5701_IRIX_GRC_MODE_SET                    0x10030000u
#define BCM5701_IRIX_HOSTCC_MODE                     0x502u /* established */
#define BCM5701_IRIX_MBUF_POOL_BASE                  0x8000u /* established */
#define BCM5701_IRIX_MBUF_POOL_LENGTH                0x18000u /* established */
#define BCM5701_IRIX_MISC_HOST_CTRL                  0xbau /* established */
#define BCM5701_IRIX_RECEIVE_MAX_FRAME               0x5eeu /* established */
#define BCM5701_IRIX_RETURN_RING_ENTRIES             0x800u /* established */
#define BCM5701_IRIX_RX_COAL_TICKS                   0x384u /* established */
#define BCM5701_IRIX_RX_MAX_FRAMES                   0x82u /* established */
#define BCM5701_IRIX_SEND_RING_ENTRIES               0x200u /* established */
#define BCM5701_IRIX_SUBSYSTEM_DEVICE_A              0x8010u /* established */
#define BCM5701_IRIX_SUBSYSTEM_DEVICE_B              0x8011u /* established */
#define BCM5701_IRIX_SUBSYSTEM_DEVICE_C              0x8012u /* established */
#define BCM5701_IRIX_SUBSYSTEM_VENDOR                0x10a9u /* established */
#define BCM5701_IRIX_TX_COAL_TICKS                   0x1194u /* established */
#define BCM5701_IRIX_TX_MAX_FRAMES                   0x40u /* established */
#define BCM5701_MAC_ADDRESS_0_OFFSET                 0x410u /* established */
#define BCM5701_PCISTATE_CONV_PCI_MODE               0x4u /* established */
#define BCM5701_PCI_DEVICE_ID                        0x1645u /* established */
#define BCM5701_PCI_VENDOR_ID                        0x14e4u /* established */
#define BCM5701_PHY_MII_ADDRESS                      0x1u /* established */

#endif /* BCM5701_GEN_H */
