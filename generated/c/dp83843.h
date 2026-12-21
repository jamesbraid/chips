/* generated from devices/dp83843/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 2287be8d3503997f839c53e8cd213934c1b3397ec1fcfdc13842f47acda00388 */
/* National DP83843 PHYTER 10/100 Mb/s transceiver, MII registers (Origin 300
 * IO-8) */
#ifndef DP83843_GEN_H
#define DP83843_GEN_H

#include <stdint.h>


/*
 * Basic mode control. Table 6 gives a per-bit default, not one reset value:
 * bits 15, 14, 11, 9, 7 and 6:0 reset to zero, bit 10 to one only when the PHY
 * address latches 00000, and bits 13, 12 and 8 are strap-set (the datasheet
 * also says in section 3.1.2 that the AN pins do not affect BMCR, which it does
 * not reconcile), so the whole-register reset is unknown.
 */
/* bmcr: rw16, space mii, reset unknown; DP83843 revision B datasheet, basic
 * mode control register; register number from Table 5, PDF p. 46 (printed p.
 * 45) */
#define DP83843_BMCR_OFFSET                          0x0u /* inferred */
#define DP83843_BMCR_LOOPBACK_SHIFT                  14 /* established */
#define DP83843_BMCR_LOOPBACK_MASK                   0x1u
#define DP83843_BMCR_LOOPBACK_INPLACE (DP83843_BMCR_LOOPBACK_MASK << DP83843_BMCR_LOOPBACK_SHIFT)
#define DP83843_BMCR_SPEED_100_SHIFT                 13 /* established */
#define DP83843_BMCR_SPEED_100_MASK                  0x1u
#define DP83843_BMCR_SPEED_100_INPLACE (DP83843_BMCR_SPEED_100_MASK << DP83843_BMCR_SPEED_100_SHIFT)
#define DP83843_BMCR_AN_ENABLE_SHIFT                 12 /* established */
#define DP83843_BMCR_AN_ENABLE_MASK                  0x1u
#define DP83843_BMCR_AN_ENABLE_INPLACE (DP83843_BMCR_AN_ENABLE_MASK << DP83843_BMCR_AN_ENABLE_SHIFT)
#define DP83843_BMCR_POWER_DOWN_SHIFT                11 /* established */
#define DP83843_BMCR_POWER_DOWN_MASK                 0x1u
#define DP83843_BMCR_POWER_DOWN_INPLACE (DP83843_BMCR_POWER_DOWN_MASK << DP83843_BMCR_POWER_DOWN_SHIFT)
#define DP83843_BMCR_ISOLATE_SHIFT                   10 /* established */
#define DP83843_BMCR_ISOLATE_MASK                    0x1u
#define DP83843_BMCR_ISOLATE_INPLACE (DP83843_BMCR_ISOLATE_MASK << DP83843_BMCR_ISOLATE_SHIFT)
#define DP83843_BMCR_RESTART_AN_SHIFT                9 /* established */
#define DP83843_BMCR_RESTART_AN_MASK                 0x1u
#define DP83843_BMCR_RESTART_AN_INPLACE (DP83843_BMCR_RESTART_AN_MASK << DP83843_BMCR_RESTART_AN_SHIFT)
#define DP83843_BMCR_DUPLEX_SHIFT                    8 /* established */
#define DP83843_BMCR_DUPLEX_MASK                     0x1u
#define DP83843_BMCR_DUPLEX_INPLACE (DP83843_BMCR_DUPLEX_MASK << DP83843_BMCR_DUPLEX_SHIFT)
#define DP83843_BMCR_COLLISION_TEST_SHIFT            7 /* established */
#define DP83843_BMCR_COLLISION_TEST_MASK             0x1u
#define DP83843_BMCR_COLLISION_TEST_INPLACE (DP83843_BMCR_COLLISION_TEST_MASK << DP83843_BMCR_COLLISION_TEST_SHIFT)

/*
 * Basic mode status, read only. The reset value is the one the datasheet gives
 * with no link and no completed autonegotiation, not a value read from a
 * running part.
 */
/* bmsr: r16, space mii, reset 0x7849; DP83843 revision B datasheet, basic mode
 * status register; register number from Table 5, PDF p. 46 (printed p. 45) */
#define DP83843_BMSR_OFFSET                          0x1u /* inferred */
#define DP83843_BMSR_PREAMBLE_SUPPRESSION_SHIFT      6 /* established */
#define DP83843_BMSR_PREAMBLE_SUPPRESSION_MASK       0x1u
#define DP83843_BMSR_PREAMBLE_SUPPRESSION_INPLACE (DP83843_BMSR_PREAMBLE_SUPPRESSION_MASK << DP83843_BMSR_PREAMBLE_SUPPRESSION_SHIFT)
#define DP83843_BMSR_AN_COMPLETE_SHIFT               5 /* established */
#define DP83843_BMSR_AN_COMPLETE_MASK                0x1u
#define DP83843_BMSR_AN_COMPLETE_INPLACE (DP83843_BMSR_AN_COMPLETE_MASK << DP83843_BMSR_AN_COMPLETE_SHIFT)
#define DP83843_BMSR_LINK_STATUS_SHIFT               2 /* established */
#define DP83843_BMSR_LINK_STATUS_MASK                0x1u
#define DP83843_BMSR_LINK_STATUS_INPLACE (DP83843_BMSR_LINK_STATUS_MASK << DP83843_BMSR_LINK_STATUS_SHIFT)

/*
 * Autonegotiation expansion, read only. The reset value is the datasheet's
 * value with no completed negotiation.
 */
/* aner: r16, space mii, reset 0x4; DP83843 revision B datasheet,
 * autonegotiation expansion register; register number from Table 5, PDF p. 46
 * (printed p. 45) */
#define DP83843_ANER_OFFSET                          0x6u /* inferred */
#define DP83843_ANER_NEXT_PAGE_ABLE_SHIFT            2 /* established */
#define DP83843_ANER_NEXT_PAGE_ABLE_MASK             0x1u
#define DP83843_ANER_NEXT_PAGE_ABLE_INPLACE (DP83843_ANER_NEXT_PAGE_ABLE_MASK << DP83843_ANER_NEXT_PAGE_ABLE_SHIFT)

/*
 * 100 Mb/s PCS configuration and status. Every bit resets to zero except
 * FEFI_EN (bit 14) and CIM_DIS (bit 5), which are latched from straps, and the
 * read-only CIM_STATUS (bit 4), which reads zero. CIM_DIS latches the
 * complement of the THIN/REPEATER strap, so a node strap gives one and the
 * register reads 0x0020 (inferred: the board's strap is not held). The register
 * is the PCS block of the 100 Mb/s path; none of it is needed for the MII
 * management traffic a driver does.
 */
/* pcsr: rw16, space mii, reset unknown; DP83843 revision B datasheet, 100 Mb/s
 * PCS configuration and status register, PDF pp. 57-59 (printed pp. 56-58),
 * Table 20; register number from Table 5, PDF p. 46 (printed p. 45) */
#define DP83843_PCSR_OFFSET                          0x16u /* established */
#define DP83843_PCSR_SINGLE_SD_SHIFT                 15 /* established */
#define DP83843_PCSR_SINGLE_SD_MASK                  0x1u
#define DP83843_PCSR_SINGLE_SD_INPLACE (DP83843_PCSR_SINGLE_SD_MASK << DP83843_PCSR_SINGLE_SD_SHIFT)
#define DP83843_PCSR_FEFI_EN_SHIFT                   14 /* established */
#define DP83843_PCSR_FEFI_EN_MASK                    0x1u
#define DP83843_PCSR_FEFI_EN_INPLACE (DP83843_PCSR_FEFI_EN_MASK << DP83843_PCSR_FEFI_EN_SHIFT)
#define DP83843_PCSR_DESCR_TO_RST_SHIFT              13 /* established */
#define DP83843_PCSR_DESCR_TO_RST_MASK               0x1u
#define DP83843_PCSR_DESCR_TO_RST_INPLACE (DP83843_PCSR_DESCR_TO_RST_MASK << DP83843_PCSR_DESCR_TO_RST_SHIFT)
#define DP83843_PCSR_DESCR_TO_SEL_SHIFT              12 /* established */
#define DP83843_PCSR_DESCR_TO_SEL_MASK               0x1u
#define DP83843_PCSR_DESCR_TO_SEL_INPLACE (DP83843_PCSR_DESCR_TO_SEL_MASK << DP83843_PCSR_DESCR_TO_SEL_SHIFT)
#define DP83843_PCSR_DESCR_TO_DIS_SHIFT              11 /* established */
#define DP83843_PCSR_DESCR_TO_DIS_MASK               0x1u
#define DP83843_PCSR_DESCR_TO_DIS_INPLACE (DP83843_PCSR_DESCR_TO_DIS_MASK << DP83843_PCSR_DESCR_TO_DIS_SHIFT)
#define DP83843_PCSR_LD_SCR_SD_SHIFT                 10 /* established */
#define DP83843_PCSR_LD_SCR_SD_MASK                  0x1u
#define DP83843_PCSR_LD_SCR_SD_INPLACE (DP83843_PCSR_LD_SCR_SD_MASK << DP83843_PCSR_LD_SCR_SD_SHIFT)
#define DP83843_PCSR_TX_QUIET_SHIFT                  9 /* established */
#define DP83843_PCSR_TX_QUIET_MASK                   0x1u
#define DP83843_PCSR_TX_QUIET_INPLACE (DP83843_PCSR_TX_QUIET_MASK << DP83843_PCSR_TX_QUIET_SHIFT)
#define DP83843_PCSR_TX_PATTERN_SHIFT                7 /* established */
#define DP83843_PCSR_TX_PATTERN_MASK                 0x3u
#define DP83843_PCSR_TX_PATTERN_INPLACE (DP83843_PCSR_TX_PATTERN_MASK << DP83843_PCSR_TX_PATTERN_SHIFT)
#define DP83843_PCSR_F_LINK_100_SHIFT                6 /* established */
#define DP83843_PCSR_F_LINK_100_MASK                 0x1u
#define DP83843_PCSR_F_LINK_100_INPLACE (DP83843_PCSR_F_LINK_100_MASK << DP83843_PCSR_F_LINK_100_SHIFT)
#define DP83843_PCSR_CIM_DIS_SHIFT                   5 /* established */
#define DP83843_PCSR_CIM_DIS_MASK                    0x1u
#define DP83843_PCSR_CIM_DIS_INPLACE (DP83843_PCSR_CIM_DIS_MASK << DP83843_PCSR_CIM_DIS_SHIFT)
#define DP83843_PCSR_CIM_STATUS_SHIFT                4 /* established */
#define DP83843_PCSR_CIM_STATUS_MASK                 0x1u
#define DP83843_PCSR_CIM_STATUS_INPLACE (DP83843_PCSR_CIM_STATUS_MASK << DP83843_PCSR_CIM_STATUS_SHIFT)
#define DP83843_PCSR_CODE_ERR_SHIFT                  3 /* established */
#define DP83843_PCSR_CODE_ERR_MASK                   0x1u
#define DP83843_PCSR_CODE_ERR_INPLACE (DP83843_PCSR_CODE_ERR_MASK << DP83843_PCSR_CODE_ERR_SHIFT)
#define DP83843_PCSR_PME_ERR_SHIFT                   2 /* established */
#define DP83843_PCSR_PME_ERR_MASK                    0x1u
#define DP83843_PCSR_PME_ERR_INPLACE (DP83843_PCSR_PME_ERR_MASK << DP83843_PCSR_PME_ERR_SHIFT)
#define DP83843_PCSR_LINK_ERR_SHIFT                  1 /* established */
#define DP83843_PCSR_LINK_ERR_MASK                   0x1u
#define DP83843_PCSR_LINK_ERR_INPLACE (DP83843_PCSR_LINK_ERR_MASK << DP83843_PCSR_LINK_ERR_SHIFT)
#define DP83843_PCSR_PKT_ERR_SHIFT                   0 /* established */
#define DP83843_PCSR_PKT_ERR_MASK                    0x1u
#define DP83843_PCSR_PKT_ERR_INPLACE (DP83843_PCSR_PKT_ERR_MASK << DP83843_PCSR_PKT_ERR_SHIFT)

/*
 * Loopback register. Reset zero is the value in the nominal table for copper,
 * nibble-mode straps. Bits 13 to 7 are bypass bits that the datasheet marks
 * strap-dependent, so the reset of those bits on a board depends on its straps;
 * the board's straps are unverified. Bit 6 is a digital loopback selection that
 * the register table marks reserved and read only, which conflicts with the
 * loopback prose (section 3.10, PDF p. 34); whether the bit works is unknown,
 * the route is on the chip page, and it has no field here.
 */
/* lbr: rw16, space mii, reset 0x0; DP83843 revision B datasheet, loopback
 * register, PDF pp. 59-61 (printed pp. 58-60), Table 21 */
#define DP83843_LBR_OFFSET                           0x17u /* established */
#define DP83843_LBR_BP_STRETCH_SHIFT                 14 /* established */
#define DP83843_LBR_BP_STRETCH_MASK                  0x1u
#define DP83843_LBR_BP_STRETCH_INPLACE (DP83843_LBR_BP_STRETCH_MASK << DP83843_LBR_BP_STRETCH_SHIFT)
#define DP83843_LBR_BP_4B5B_SHIFT                    13 /* established */
#define DP83843_LBR_BP_4B5B_MASK                     0x1u
#define DP83843_LBR_BP_4B5B_INPLACE (DP83843_LBR_BP_4B5B_MASK << DP83843_LBR_BP_4B5B_SHIFT)
#define DP83843_LBR_BP_SCR_SHIFT                     12 /* established */
#define DP83843_LBR_BP_SCR_MASK                      0x1u
#define DP83843_LBR_BP_SCR_INPLACE (DP83843_LBR_BP_SCR_MASK << DP83843_LBR_BP_SCR_SHIFT)
#define DP83843_LBR_BP_RX_SHIFT                      11 /* established */
#define DP83843_LBR_BP_RX_MASK                       0x1u
#define DP83843_LBR_BP_RX_INPLACE (DP83843_LBR_BP_RX_MASK << DP83843_LBR_BP_RX_SHIFT)
#define DP83843_LBR_BP_TX_SHIFT                      10 /* established */
#define DP83843_LBR_BP_TX_MASK                       0x1u
#define DP83843_LBR_BP_TX_INPLACE (DP83843_LBR_BP_TX_MASK << DP83843_LBR_BP_TX_SHIFT)
#define DP83843_LBR_DATA_PATH_100_SHIFT              7 /* established */
#define DP83843_LBR_DATA_PATH_100_MASK               0x7u
#define DP83843_LBR_DATA_PATH_100_INPLACE (DP83843_LBR_DATA_PATH_100_MASK << DP83843_LBR_DATA_PATH_100_SHIFT)
#define DP83843_LBR_TW_LOOPBACK_SHIFT                5 /* established */
#define DP83843_LBR_TW_LOOPBACK_MASK                 0x1u
#define DP83843_LBR_TW_LOOPBACK_INPLACE (DP83843_LBR_TW_LOOPBACK_MASK << DP83843_LBR_TW_LOOPBACK_SHIFT)
#define DP83843_LBR_ENDEC_10_LOOPBACK_SHIFT          4 /* established */
#define DP83843_LBR_ENDEC_10_LOOPBACK_MASK           0x1u
#define DP83843_LBR_ENDEC_10_LOOPBACK_INPLACE (DP83843_LBR_ENDEC_10_LOOPBACK_MASK << DP83843_LBR_ENDEC_10_LOOPBACK_SHIFT)

/*
 * 10BASE-T status and control. Reset zero is the nominal-table value for
 * copper, nibble-mode straps, with the strap-dependent serial bits 12 and 11
 * left out.
 */
/* btscr: rw16, space mii, reset 0x0; DP83843 revision B datasheet, 10BASE-T
 * status and control register, PDF pp. 61-62 (printed pp. 60-61), Table 22 */
#define DP83843_BTSCR_OFFSET                         0x18u /* established */
#define DP83843_BTSCR_AUI_TPI_SHIFT                  13 /* established */
#define DP83843_BTSCR_AUI_TPI_MASK                   0x1u
#define DP83843_BTSCR_AUI_TPI_INPLACE (DP83843_BTSCR_AUI_TPI_MASK << DP83843_BTSCR_AUI_TPI_SHIFT)
#define DP83843_BTSCR_RX_SERIAL_SHIFT                12 /* established */
#define DP83843_BTSCR_RX_SERIAL_MASK                 0x1u
#define DP83843_BTSCR_RX_SERIAL_INPLACE (DP83843_BTSCR_RX_SERIAL_MASK << DP83843_BTSCR_RX_SERIAL_SHIFT)
#define DP83843_BTSCR_TX_SERIAL_SHIFT                11 /* established */
#define DP83843_BTSCR_TX_SERIAL_MASK                 0x1u
#define DP83843_BTSCR_TX_SERIAL_INPLACE (DP83843_BTSCR_TX_SERIAL_MASK << DP83843_BTSCR_TX_SERIAL_SHIFT)
#define DP83843_BTSCR_POL_DS_SHIFT                   10 /* established */
#define DP83843_BTSCR_POL_DS_MASK                    0x1u
#define DP83843_BTSCR_POL_DS_INPLACE (DP83843_BTSCR_POL_DS_MASK << DP83843_BTSCR_POL_DS_SHIFT)
#define DP83843_BTSCR_AUTOSW_EN_SHIFT                9 /* established */
#define DP83843_BTSCR_AUTOSW_EN_MASK                 0x1u
#define DP83843_BTSCR_AUTOSW_EN_INPLACE (DP83843_BTSCR_AUTOSW_EN_MASK << DP83843_BTSCR_AUTOSW_EN_SHIFT)
#define DP83843_BTSCR_LP_DS_SHIFT                    8 /* established */
#define DP83843_BTSCR_LP_DS_MASK                     0x1u
#define DP83843_BTSCR_LP_DS_INPLACE (DP83843_BTSCR_LP_DS_MASK << DP83843_BTSCR_LP_DS_SHIFT)
#define DP83843_BTSCR_FULL_DUPLEX_OR_REPEATER_READBACK_SHIFT 7 /* established */
#define DP83843_BTSCR_FULL_DUPLEX_OR_REPEATER_READBACK_MASK 0x1u
#define DP83843_BTSCR_FULL_DUPLEX_OR_REPEATER_READBACK_INPLACE (DP83843_BTSCR_FULL_DUPLEX_OR_REPEATER_READBACK_MASK << DP83843_BTSCR_FULL_DUPLEX_OR_REPEATER_READBACK_SHIFT)
#define DP83843_BTSCR_LS_SEL_SHIFT                   6 /* established */
#define DP83843_BTSCR_LS_SEL_MASK                    0x1u
#define DP83843_BTSCR_LS_SEL_INPLACE (DP83843_BTSCR_LS_SEL_MASK << DP83843_BTSCR_LS_SEL_SHIFT)
#define DP83843_BTSCR_AUI_SEL_SHIFT                  5 /* established */
#define DP83843_BTSCR_AUI_SEL_MASK                   0x1u
#define DP83843_BTSCR_AUI_SEL_INPLACE (DP83843_BTSCR_AUI_SEL_MASK << DP83843_BTSCR_AUI_SEL_SHIFT)
#define DP83843_BTSCR_JAB_DS_SHIFT                   4 /* established */
#define DP83843_BTSCR_JAB_DS_MASK                    0x1u
#define DP83843_BTSCR_JAB_DS_INPLACE (DP83843_BTSCR_JAB_DS_MASK << DP83843_BTSCR_JAB_DS_SHIFT)
#define DP83843_BTSCR_THIN_SEL_SHIFT                 3 /* established */
#define DP83843_BTSCR_THIN_SEL_MASK                  0x1u
#define DP83843_BTSCR_THIN_SEL_INPLACE (DP83843_BTSCR_THIN_SEL_MASK << DP83843_BTSCR_THIN_SEL_SHIFT)
#define DP83843_BTSCR_RX_FILT_DS_SHIFT               2 /* established */
#define DP83843_BTSCR_RX_FILT_DS_MASK                0x1u
#define DP83843_BTSCR_RX_FILT_DS_INPLACE (DP83843_BTSCR_RX_FILT_DS_MASK << DP83843_BTSCR_RX_FILT_DS_SHIFT)

/*
 * PHY control. Bits 4:0 latch the PHYAD pins at reset, bit 9 the REPEATER strap
 * and bit 5 the FX_EN strap; the other defined fields reset to zero and bits
 * 15, 14 and 10 are reserved and read as zero. On an Origin 300 IO-8 board the
 * address field reads 1 (established, from the boot log on the chip page); with
 * the repeater and fibre straps low, as a copper node, the register reads
 * 0x0001 (inferred: those straps are not held).
 */
/* phyctrl: rw16, space mii, reset unknown; DP83843 revision B datasheet, PHY
 * control register, PDF pp. 62-63 (printed pp. 61-62), Table 23; register
 * number from Table 5, PDF p. 46 (printed p. 45) */
#define DP83843_PHYCTRL_OFFSET                       0x19u /* established */
#define DP83843_PHYCTRL_TW_EQSEL_SHIFT               12 /* established */
#define DP83843_PHYCTRL_TW_EQSEL_MASK                0x3u
#define DP83843_PHYCTRL_TW_EQSEL_INPLACE (DP83843_PHYCTRL_TW_EQSEL_MASK << DP83843_PHYCTRL_TW_EQSEL_SHIFT)
#define DP83843_PHYCTRL_TW_BLW_DS_SHIFT              11 /* established */
#define DP83843_PHYCTRL_TW_BLW_DS_MASK               0x1u
#define DP83843_PHYCTRL_TW_BLW_DS_INPLACE (DP83843_PHYCTRL_TW_BLW_DS_MASK << DP83843_PHYCTRL_TW_BLW_DS_SHIFT)
#define DP83843_PHYCTRL_REPEATER_SHIFT               9 /* established */
#define DP83843_PHYCTRL_REPEATER_MASK                0x1u
#define DP83843_PHYCTRL_REPEATER_INPLACE (DP83843_PHYCTRL_REPEATER_MASK << DP83843_PHYCTRL_REPEATER_SHIFT)
#define DP83843_PHYCTRL_LED_TXRX_MODE_SHIFT          7 /* established */
#define DP83843_PHYCTRL_LED_TXRX_MODE_MASK           0x3u
#define DP83843_PHYCTRL_LED_TXRX_MODE_INPLACE (DP83843_PHYCTRL_LED_TXRX_MODE_MASK << DP83843_PHYCTRL_LED_TXRX_MODE_SHIFT)
#define DP83843_PHYCTRL_LED_DUP_MODE_SHIFT           6 /* established */
#define DP83843_PHYCTRL_LED_DUP_MODE_MASK            0x1u
#define DP83843_PHYCTRL_LED_DUP_MODE_INPLACE (DP83843_PHYCTRL_LED_DUP_MODE_MASK << DP83843_PHYCTRL_LED_DUP_MODE_SHIFT)
#define DP83843_PHYCTRL_FX_EN_SHIFT                  5 /* established */
#define DP83843_PHYCTRL_FX_EN_MASK                   0x1u
#define DP83843_PHYCTRL_FX_EN_INPLACE (DP83843_PHYCTRL_FX_EN_MASK << DP83843_PHYCTRL_FX_EN_SHIFT)
#define DP83843_PHYCTRL_PHYADDR_SHIFT                0 /* established */
#define DP83843_PHYCTRL_PHYADDR_MASK                 0x1fu
#define DP83843_PHYCTRL_PHYADDR_INPLACE (DP83843_PHYCTRL_PHYADDR_MASK << DP83843_PHYCTRL_PHYADDR_SHIFT)

#endif /* DP83843_GEN_H */
