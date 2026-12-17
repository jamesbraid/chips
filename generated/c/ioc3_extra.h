/* generated from devices/ioc3/registers-extra.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 7dbf603bcbeefa3ccb4db0d934e4c584e769c83c78a90ee7a33be91f51c1f5af */
/* IOC3 registers outside the census */
#ifndef IOC3_GEN_H
#define IOC3_GEN_H

#include <stdint.h>


/*
 * The 32-bit microlan control register the shipped IRIX one-wire access routine
 * drives: it writes the pulse width shifted left 10 ORed with the sample time
 * shifted left 2, polls bit 1 (done) with no limit, and returns bit 0 (the
 * sampled line level). Only the lowest bit of the pulse and sample fields is
 * recorded as a position.
 */
/* one_wire_ctl: rw32, reset unknown */
#define IOC3_ONE_WIRE_CTL                            0x000030 /* established */
#define IOC3_ONE_WIRE_CTL_PULSE_SHIFT                10 /* established */
#define IOC3_ONE_WIRE_CTL_PULSE_MASK                 0x1u
#define IOC3_ONE_WIRE_CTL_PULSE_INPLACE (IOC3_ONE_WIRE_CTL_PULSE_MASK << IOC3_ONE_WIRE_CTL_PULSE_SHIFT)
#define IOC3_ONE_WIRE_CTL_SAMPLE_SHIFT               2 /* established */
#define IOC3_ONE_WIRE_CTL_SAMPLE_MASK                0x1u
#define IOC3_ONE_WIRE_CTL_SAMPLE_INPLACE (IOC3_ONE_WIRE_CTL_SAMPLE_MASK << IOC3_ONE_WIRE_CTL_SAMPLE_SHIFT)
#define IOC3_ONE_WIRE_CTL_DONE_SHIFT                 1 /* established */
#define IOC3_ONE_WIRE_CTL_DONE_MASK                  0x1u
#define IOC3_ONE_WIRE_CTL_DONE_INPLACE (IOC3_ONE_WIRE_CTL_DONE_MASK << IOC3_ONE_WIRE_CTL_DONE_SHIFT)
#define IOC3_ONE_WIRE_CTL_RESULT_SHIFT               0 /* established */
#define IOC3_ONE_WIRE_CTL_RESULT_MASK                0x1u
#define IOC3_ONE_WIRE_CTL_RESULT_INPLACE (IOC3_ONE_WIRE_CTL_RESULT_MASK << IOC3_ONE_WIRE_CTL_RESULT_SHIFT)

/* plp_a_addr_hi: rw32, reset unknown */
#define IOC3_PLP_A_ADDR_HI                           0x000080 /* established */

/* plp_a_addr_lo: rw32, reset unknown */
#define IOC3_PLP_A_ADDR_LO                           0x000084 /* established */

/* plp_a_count: rw32, reset unknown */
#define IOC3_PLP_A_COUNT                             0x000088 /* established */

/* plp_ctl: rw32, reset unknown */
#define IOC3_PLP_CTL                                 0x00008c /* established */

/* plp_b_addr_hi: rw32, reset unknown */
#define IOC3_PLP_B_ADDR_HI                           0x000090 /* established */

/* plp_b_addr_lo: rw32, reset unknown */
#define IOC3_PLP_B_ADDR_LO                           0x000094 /* established */

/* plp_b_count: rw32, reset unknown */
#define IOC3_PLP_B_COUNT                             0x000098 /* established */

/* km_rx_kbd: r32, reset unknown */
#define IOC3_KM_RX_KBD                               0x0000a0 /* established */

/* km_rx_mouse: r32, reset unknown */
#define IOC3_KM_RX_MOUSE                             0x0000a4 /* established */

/* km_tx_kbd: w32, reset unknown */
#define IOC3_KM_TX_KBD                               0x0000a8 /* established */

/* km_tx_mouse: w32, reset unknown */
#define IOC3_KM_TX_MOUSE                             0x0000ac /* established */

/*
 * Serial port A control register; port B repeats it at 0xd4. The shipped IRIX
 * stores `0x80000000` to reset the port, `0x10180` as the record's control
 * word, and sets the pause bit `0x20000000` and polls the pause-state bit
 * `0x40000000`. Field positions are in the PORT_CTL constants.
 */
/* port_ctl_a: rw32, reset unknown; census: 113 sites in 16 routines reach 0xb8,
 * as word loads and stores and as an address taken (hence a constant in the
 * census unit) */
#define IOC3_PORT_CTL_A                              0x0000b8 /* established */

/*
 * Buffer RAM index ebir (0x124): internal produce and consume positions of the
 * transmit and receive buffers.
 */
/* word EBIR_FORMAT: 32 bits */
#define IOC3_EBIR_FORMAT_WIDTH                       32 /* inferred */
#define IOC3_EBIR_FORMAT_RXBUFCONS_SHIFT             23 /* inferred */
#define IOC3_EBIR_FORMAT_RXBUFCONS_MASK              0x1ffu
#define IOC3_EBIR_FORMAT_RXBUFCONS_INPLACE (IOC3_EBIR_FORMAT_RXBUFCONS_MASK << IOC3_EBIR_FORMAT_RXBUFCONS_SHIFT)
#define IOC3_EBIR_FORMAT_RXBUFPROD_SHIFT             14 /* inferred */
#define IOC3_EBIR_FORMAT_RXBUFPROD_MASK              0x1ffu
#define IOC3_EBIR_FORMAT_RXBUFPROD_INPLACE (IOC3_EBIR_FORMAT_RXBUFPROD_MASK << IOC3_EBIR_FORMAT_RXBUFPROD_SHIFT)
#define IOC3_EBIR_FORMAT_TXBUFCONS_SHIFT             8 /* inferred */
#define IOC3_EBIR_FORMAT_TXBUFCONS_MASK              0x1fu
#define IOC3_EBIR_FORMAT_TXBUFCONS_INPLACE (IOC3_EBIR_FORMAT_TXBUFCONS_MASK << IOC3_EBIR_FORMAT_TXBUFCONS_SHIFT)
#define IOC3_EBIR_FORMAT_TXBUFPROD_SHIFT             0 /* inferred */
#define IOC3_EBIR_FORMAT_TXBUFPROD_MASK              0x1fu
#define IOC3_EBIR_FORMAT_TXBUFPROD_INPLACE (IOC3_EBIR_FORMAT_TXBUFPROD_MASK << IOC3_EBIR_FORMAT_TXBUFPROD_SHIFT)

/*
 * Bit assignment shared by the Ethernet interrupt status register eisr (0xf4,
 * acknowledged by writing a one back) and the enable register eier (0xf8). Bit
 * 16 is the only named source the driver leaves disabled. The hardware
 * condition behind each source is inferred from its name.
 */
/* word EISR_FORMAT: 32 bits; shipped IRIX public source: the IOC3 header and
 * the Ethernet interrupt routine; the shipped object stores 0x7fe003f to the
 * enable register */
#define IOC3_EISR_FORMAT_WIDTH                       32 /* established */
#define IOC3_EISR_FORMAT_TX_PAR_ERR_SHIFT            26 /* established */
#define IOC3_EISR_FORMAT_TX_PAR_ERR_MASK             0x1u
#define IOC3_EISR_FORMAT_TX_PAR_ERR_INPLACE (IOC3_EISR_FORMAT_TX_PAR_ERR_MASK << IOC3_EISR_FORMAT_TX_PAR_ERR_SHIFT)
#define IOC3_EISR_FORMAT_TX_MEM_ERR_SHIFT            25 /* established */
#define IOC3_EISR_FORMAT_TX_MEM_ERR_MASK             0x1u
#define IOC3_EISR_FORMAT_TX_MEM_ERR_INPLACE (IOC3_EISR_FORMAT_TX_MEM_ERR_MASK << IOC3_EISR_FORMAT_TX_MEM_ERR_SHIFT)
#define IOC3_EISR_FORMAT_TX_DEFER_WRAP_SHIFT         24 /* established */
#define IOC3_EISR_FORMAT_TX_DEFER_WRAP_MASK          0x1u
#define IOC3_EISR_FORMAT_TX_DEFER_WRAP_INPLACE (IOC3_EISR_FORMAT_TX_DEFER_WRAP_MASK << IOC3_EISR_FORMAT_TX_DEFER_WRAP_SHIFT)
#define IOC3_EISR_FORMAT_TX_COLL_WRAP_SHIFT          23 /* established */
#define IOC3_EISR_FORMAT_TX_COLL_WRAP_MASK           0x1u
#define IOC3_EISR_FORMAT_TX_COLL_WRAP_INPLACE (IOC3_EISR_FORMAT_TX_COLL_WRAP_MASK << IOC3_EISR_FORMAT_TX_COLL_WRAP_SHIFT)
#define IOC3_EISR_FORMAT_TX_EXPLICIT_SHIFT           22 /* established */
#define IOC3_EISR_FORMAT_TX_EXPLICIT_MASK            0x1u
#define IOC3_EISR_FORMAT_TX_EXPLICIT_INPLACE (IOC3_EISR_FORMAT_TX_EXPLICIT_MASK << IOC3_EISR_FORMAT_TX_EXPLICIT_SHIFT)
#define IOC3_EISR_FORMAT_TX_BUF_UFLO_SHIFT           21 /* established */
#define IOC3_EISR_FORMAT_TX_BUF_UFLO_MASK            0x1u
#define IOC3_EISR_FORMAT_TX_BUF_UFLO_INPLACE (IOC3_EISR_FORMAT_TX_BUF_UFLO_MASK << IOC3_EISR_FORMAT_TX_BUF_UFLO_SHIFT)
#define IOC3_EISR_FORMAT_TX_GIANT_SHIFT              20 /* established */
#define IOC3_EISR_FORMAT_TX_GIANT_MASK               0x1u
#define IOC3_EISR_FORMAT_TX_GIANT_INPLACE (IOC3_EISR_FORMAT_TX_GIANT_MASK << IOC3_EISR_FORMAT_TX_GIANT_SHIFT)
#define IOC3_EISR_FORMAT_TX_LCOL_SHIFT               19 /* established */
#define IOC3_EISR_FORMAT_TX_LCOL_MASK                0x1u
#define IOC3_EISR_FORMAT_TX_LCOL_INPLACE (IOC3_EISR_FORMAT_TX_LCOL_MASK << IOC3_EISR_FORMAT_TX_LCOL_SHIFT)
#define IOC3_EISR_FORMAT_TX_EX_DEF_SHIFT             18 /* established */
#define IOC3_EISR_FORMAT_TX_EX_DEF_MASK              0x1u
#define IOC3_EISR_FORMAT_TX_EX_DEF_INPLACE (IOC3_EISR_FORMAT_TX_EX_DEF_MASK << IOC3_EISR_FORMAT_TX_EX_DEF_SHIFT)
#define IOC3_EISR_FORMAT_TX_RTRY_SHIFT               17 /* established */
#define IOC3_EISR_FORMAT_TX_RTRY_MASK                0x1u
#define IOC3_EISR_FORMAT_TX_RTRY_INPLACE (IOC3_EISR_FORMAT_TX_RTRY_MASK << IOC3_EISR_FORMAT_TX_RTRY_SHIFT)
#define IOC3_EISR_FORMAT_TX_EMPTY_SHIFT              16 /* established */
#define IOC3_EISR_FORMAT_TX_EMPTY_MASK               0x1u
#define IOC3_EISR_FORMAT_TX_EMPTY_INPLACE (IOC3_EISR_FORMAT_TX_EMPTY_MASK << IOC3_EISR_FORMAT_TX_EMPTY_SHIFT)
#define IOC3_EISR_FORMAT_RX_PAR_ERR_SHIFT            5 /* established */
#define IOC3_EISR_FORMAT_RX_PAR_ERR_MASK             0x1u
#define IOC3_EISR_FORMAT_RX_PAR_ERR_INPLACE (IOC3_EISR_FORMAT_RX_PAR_ERR_MASK << IOC3_EISR_FORMAT_RX_PAR_ERR_SHIFT)
#define IOC3_EISR_FORMAT_RX_MEM_ERR_SHIFT            4 /* established */
#define IOC3_EISR_FORMAT_RX_MEM_ERR_MASK             0x1u
#define IOC3_EISR_FORMAT_RX_MEM_ERR_INPLACE (IOC3_EISR_FORMAT_RX_MEM_ERR_MASK << IOC3_EISR_FORMAT_RX_MEM_ERR_SHIFT)
#define IOC3_EISR_FORMAT_RX_BUF_OFLO_SHIFT           3 /* established */
#define IOC3_EISR_FORMAT_RX_BUF_OFLO_MASK            0x1u
#define IOC3_EISR_FORMAT_RX_BUF_OFLO_INPLACE (IOC3_EISR_FORMAT_RX_BUF_OFLO_MASK << IOC3_EISR_FORMAT_RX_BUF_OFLO_SHIFT)
#define IOC3_EISR_FORMAT_RX_OFLO_SHIFT               2 /* established */
#define IOC3_EISR_FORMAT_RX_OFLO_MASK                0x1u
#define IOC3_EISR_FORMAT_RX_OFLO_INPLACE (IOC3_EISR_FORMAT_RX_OFLO_MASK << IOC3_EISR_FORMAT_RX_OFLO_SHIFT)
#define IOC3_EISR_FORMAT_RX_THRESH_SHIFT             1 /* established */
#define IOC3_EISR_FORMAT_RX_THRESH_MASK              0x1u
#define IOC3_EISR_FORMAT_RX_THRESH_INPLACE (IOC3_EISR_FORMAT_RX_THRESH_MASK << IOC3_EISR_FORMAT_RX_THRESH_SHIFT)
#define IOC3_EISR_FORMAT_RX_TIMER_SHIFT              0 /* established */
#define IOC3_EISR_FORMAT_RX_TIMER_MASK               0x1u
#define IOC3_EISR_FORMAT_RX_TIMER_INPLACE (IOC3_EISR_FORMAT_RX_TIMER_MASK << IOC3_EISR_FORMAT_RX_TIMER_SHIFT)

/*
 * Layout of the Ethernet MAC control register emcr (0xf0). Bit meanings beyond
 * the names are inferred from the names; the write order that enables the MAC
 * is in the Ethernet page.
 */
/* word EMCR_FORMAT: 32 bits; shipped IRIX public source: the IOC3 header and
 * the Ethernet driver's init and reset routines; the shipped object stores the
 * same 0xac start value */
#define IOC3_EMCR_FORMAT_WIDTH                       32 /* established */
#define IOC3_EMCR_FORMAT_RST_SHIFT                   31 /* established */
#define IOC3_EMCR_FORMAT_RST_MASK                    0x1u
#define IOC3_EMCR_FORMAT_RST_INPLACE (IOC3_EMCR_FORMAT_RST_MASK << IOC3_EMCR_FORMAT_RST_SHIFT)
#define IOC3_EMCR_FORMAT_ARB_DIAG_IDLE_SHIFT         21 /* established */
#define IOC3_EMCR_FORMAT_ARB_DIAG_IDLE_MASK          0x1u
#define IOC3_EMCR_FORMAT_ARB_DIAG_IDLE_INPLACE (IOC3_EMCR_FORMAT_ARB_DIAG_IDLE_MASK << IOC3_EMCR_FORMAT_ARB_DIAG_IDLE_SHIFT)
#define IOC3_EMCR_FORMAT_ARB_DIAG_SHIFT              18 /* inferred */
#define IOC3_EMCR_FORMAT_ARB_DIAG_MASK               0x7u
#define IOC3_EMCR_FORMAT_ARB_DIAG_INPLACE (IOC3_EMCR_FORMAT_ARB_DIAG_MASK << IOC3_EMCR_FORMAT_ARB_DIAG_SHIFT)
#define IOC3_EMCR_FORMAT_LOOPBACK_SHIFT              17 /* inferred */
#define IOC3_EMCR_FORMAT_LOOPBACK_MASK               0x1u
#define IOC3_EMCR_FORMAT_LOOPBACK_INPLACE (IOC3_EMCR_FORMAT_LOOPBACK_MASK << IOC3_EMCR_FORMAT_LOOPBACK_SHIFT)
#define IOC3_EMCR_FORMAT_RXEN_SHIFT                  16 /* established */
#define IOC3_EMCR_FORMAT_RXEN_MASK                   0x1u
#define IOC3_EMCR_FORMAT_RXEN_INPLACE (IOC3_EMCR_FORMAT_RXEN_MASK << IOC3_EMCR_FORMAT_RXEN_SHIFT)
#define IOC3_EMCR_FORMAT_RXDMAEN_SHIFT               15 /* established */
#define IOC3_EMCR_FORMAT_RXDMAEN_MASK                0x1u
#define IOC3_EMCR_FORMAT_RXDMAEN_INPLACE (IOC3_EMCR_FORMAT_RXDMAEN_MASK << IOC3_EMCR_FORMAT_RXDMAEN_SHIFT)
#define IOC3_EMCR_FORMAT_TXEN_SHIFT                  14 /* established */
#define IOC3_EMCR_FORMAT_TXEN_MASK                   0x1u
#define IOC3_EMCR_FORMAT_TXEN_INPLACE (IOC3_EMCR_FORMAT_TXEN_MASK << IOC3_EMCR_FORMAT_TXEN_SHIFT)
#define IOC3_EMCR_FORMAT_TXDMAEN_SHIFT               13 /* established */
#define IOC3_EMCR_FORMAT_TXDMAEN_MASK                0x1u
#define IOC3_EMCR_FORMAT_TXDMAEN_INPLACE (IOC3_EMCR_FORMAT_TXDMAEN_MASK << IOC3_EMCR_FORMAT_TXDMAEN_SHIFT)
#define IOC3_EMCR_FORMAT_BUFSIZ_SHIFT                12 /* inferred */
#define IOC3_EMCR_FORMAT_BUFSIZ_MASK                 0x1u
#define IOC3_EMCR_FORMAT_BUFSIZ_INPLACE (IOC3_EMCR_FORMAT_BUFSIZ_MASK << IOC3_EMCR_FORMAT_BUFSIZ_SHIFT)
#define IOC3_EMCR_FORMAT_BADPAR_SHIFT                11 /* inferred */
#define IOC3_EMCR_FORMAT_BADPAR_MASK                 0x1u
#define IOC3_EMCR_FORMAT_BADPAR_INPLACE (IOC3_EMCR_FORMAT_BADPAR_MASK << IOC3_EMCR_FORMAT_BADPAR_SHIFT)
#define IOC3_EMCR_FORMAT_RAMPAR_SHIFT                9 /* inferred */
#define IOC3_EMCR_FORMAT_RAMPAR_MASK                 0x1u
#define IOC3_EMCR_FORMAT_RAMPAR_INPLACE (IOC3_EMCR_FORMAT_RAMPAR_MASK << IOC3_EMCR_FORMAT_RAMPAR_SHIFT)
#define IOC3_EMCR_FORMAT_RXOFF_SHIFT                 3 /* established */
#define IOC3_EMCR_FORMAT_RXOFF_MASK                  0x3fu
#define IOC3_EMCR_FORMAT_RXOFF_INPLACE (IOC3_EMCR_FORMAT_RXOFF_MASK << IOC3_EMCR_FORMAT_RXOFF_SHIFT)
#define IOC3_EMCR_FORMAT_PADEN_SHIFT                 2 /* established */
#define IOC3_EMCR_FORMAT_PADEN_MASK                  0x1u
#define IOC3_EMCR_FORMAT_PADEN_INPLACE (IOC3_EMCR_FORMAT_PADEN_MASK << IOC3_EMCR_FORMAT_PADEN_SHIFT)
#define IOC3_EMCR_FORMAT_PROMISC_SHIFT               1 /* established */
#define IOC3_EMCR_FORMAT_PROMISC_MASK                0x1u
#define IOC3_EMCR_FORMAT_PROMISC_INPLACE (IOC3_EMCR_FORMAT_PROMISC_MASK << IOC3_EMCR_FORMAT_PROMISC_SHIFT)
#define IOC3_EMCR_FORMAT_DUPLEX_SHIFT                0 /* established */
#define IOC3_EMCR_FORMAT_DUPLEX_MASK                 0x1u
#define IOC3_EMCR_FORMAT_DUPLEX_INPLACE (IOC3_EMCR_FORMAT_DUPLEX_MASK << IOC3_EMCR_FORMAT_DUPLEX_SHIFT)

/*
 * Receive control and status ercsr (0xfc). The driver writes the receive
 * threshold only.
 */
/* word ERCSR_FORMAT: 32 bits; shipped IRIX public source: the IOC3 header and
 * the Ethernet init routine */
#define IOC3_ERCSR_FORMAT_WIDTH                      32 /* established */
#define IOC3_ERCSR_FORMAT_DIAG_OFLO_SHIFT            31 /* inferred */
#define IOC3_ERCSR_FORMAT_DIAG_OFLO_MASK             0x1u
#define IOC3_ERCSR_FORMAT_DIAG_OFLO_INPLACE (IOC3_ERCSR_FORMAT_DIAG_OFLO_MASK << IOC3_ERCSR_FORMAT_DIAG_OFLO_SHIFT)
#define IOC3_ERCSR_FORMAT_RX_TMR_SHIFT               30 /* inferred */
#define IOC3_ERCSR_FORMAT_RX_TMR_MASK                0x1u
#define IOC3_ERCSR_FORMAT_RX_TMR_INPLACE (IOC3_ERCSR_FORMAT_RX_TMR_MASK << IOC3_ERCSR_FORMAT_RX_TMR_SHIFT)
#define IOC3_ERCSR_FORMAT_THRESH_SHIFT               0 /* established */
#define IOC3_ERCSR_FORMAT_THRESH_MASK                0x1ffu
#define IOC3_ERCSR_FORMAT_THRESH_INPLACE (IOC3_ERCSR_FORMAT_THRESH_MASK << IOC3_ERCSR_FORMAT_THRESH_SHIFT)

/*
 * Receive produce index erpir (0x110). The index is a byte offset into the
 * receive ring in steps of 8 (ring entry size). The consume index ercir (0x10c)
 * has the same 12-bit position and is advanced by hardware.
 */
/* word ERPIR_FORMAT: 32 bits; shipped IRIX public source: the IOC3 header and
 * the receive-refill and interrupt routines */
#define IOC3_ERPIR_FORMAT_WIDTH                      32 /* established */
#define IOC3_ERPIR_FORMAT_ARM_SHIFT                  31 /* established */
#define IOC3_ERPIR_FORMAT_ARM_MASK                   0x1u
#define IOC3_ERPIR_FORMAT_ARM_INPLACE (IOC3_ERPIR_FORMAT_ARM_MASK << IOC3_ERPIR_FORMAT_ARM_SHIFT)
#define IOC3_ERPIR_FORMAT_PRODUCE_SHIFT              0 /* established */
#define IOC3_ERPIR_FORMAT_PRODUCE_MASK               0xfffu
#define IOC3_ERPIR_FORMAT_PRODUCE_INPLACE (IOC3_ERPIR_FORMAT_PRODUCE_MASK << IOC3_ERPIR_FORMAT_PRODUCE_SHIFT)

/*
 * Second word of a receive buffer: the MAC's receive status vector. The IRIX
 * header gives each bit's vector name in its comment; only goodpkt, crcerr and
 * codeerr are tested by the driver.
 */
/* word ERX_ERR_FORMAT: 32 bits; shipped IRIX public source: the IOC3 header and
 * the receive routine */
#define IOC3_ERX_ERR_FORMAT_WIDTH                    32 /* established */
#define IOC3_ERX_ERR_FORMAT_CARRIER_SHIFT            31 /* established */
#define IOC3_ERX_ERR_FORMAT_CARRIER_MASK             0x1u
#define IOC3_ERX_ERR_FORMAT_CARRIER_INPLACE (IOC3_ERX_ERR_FORMAT_CARRIER_MASK << IOC3_ERX_ERR_FORMAT_CARRIER_SHIFT)
#define IOC3_ERX_ERR_FORMAT_GOODPKT_SHIFT            30 /* established */
#define IOC3_ERX_ERR_FORMAT_GOODPKT_MASK             0x1u
#define IOC3_ERX_ERR_FORMAT_GOODPKT_INPLACE (IOC3_ERX_ERR_FORMAT_GOODPKT_MASK << IOC3_ERX_ERR_FORMAT_GOODPKT_SHIFT)
#define IOC3_ERX_ERR_FORMAT_BADPKT_SHIFT             29 /* established */
#define IOC3_ERX_ERR_FORMAT_BADPKT_MASK              0x1u
#define IOC3_ERX_ERR_FORMAT_BADPKT_INPLACE (IOC3_ERX_ERR_FORMAT_BADPKT_MASK << IOC3_ERX_ERR_FORMAT_BADPKT_SHIFT)
#define IOC3_ERX_ERR_FORMAT_LONGEVENT_SHIFT          28 /* established */
#define IOC3_ERX_ERR_FORMAT_LONGEVENT_MASK           0x1u
#define IOC3_ERX_ERR_FORMAT_LONGEVENT_INPLACE (IOC3_ERX_ERR_FORMAT_LONGEVENT_MASK << IOC3_ERX_ERR_FORMAT_LONGEVENT_SHIFT)
#define IOC3_ERX_ERR_FORMAT_BROADCAST_SHIFT          27 /* established */
#define IOC3_ERX_ERR_FORMAT_BROADCAST_MASK           0x1u
#define IOC3_ERX_ERR_FORMAT_BROADCAST_INPLACE (IOC3_ERX_ERR_FORMAT_BROADCAST_MASK << IOC3_ERX_ERR_FORMAT_BROADCAST_SHIFT)
#define IOC3_ERX_ERR_FORMAT_MULTICAST_SHIFT          26 /* established */
#define IOC3_ERX_ERR_FORMAT_MULTICAST_MASK           0x1u
#define IOC3_ERX_ERR_FORMAT_MULTICAST_INPLACE (IOC3_ERX_ERR_FORMAT_MULTICAST_MASK << IOC3_ERX_ERR_FORMAT_MULTICAST_SHIFT)
#define IOC3_ERX_ERR_FORMAT_HILEN_SHIFT              16 /* established */
#define IOC3_ERX_ERR_FORMAT_HILEN_MASK               0x3ffu
#define IOC3_ERX_ERR_FORMAT_HILEN_INPLACE (IOC3_ERX_ERR_FORMAT_HILEN_MASK << IOC3_ERX_ERR_FORMAT_HILEN_SHIFT)
#define IOC3_ERX_ERR_FORMAT_LOLEN_SHIFT              12 /* established */
#define IOC3_ERX_ERR_FORMAT_LOLEN_MASK               0x7u
#define IOC3_ERX_ERR_FORMAT_LOLEN_INPLACE (IOC3_ERX_ERR_FORMAT_LOLEN_MASK << IOC3_ERX_ERR_FORMAT_LOLEN_SHIFT)
#define IOC3_ERX_ERR_FORMAT_INVPREAMB_SHIFT          3 /* established */
#define IOC3_ERX_ERR_FORMAT_INVPREAMB_MASK           0x1u
#define IOC3_ERX_ERR_FORMAT_INVPREAMB_INPLACE (IOC3_ERX_ERR_FORMAT_INVPREAMB_MASK << IOC3_ERX_ERR_FORMAT_INVPREAMB_SHIFT)
#define IOC3_ERX_ERR_FORMAT_CODERR_SHIFT             2 /* established */
#define IOC3_ERX_ERR_FORMAT_CODERR_MASK              0x1u
#define IOC3_ERX_ERR_FORMAT_CODERR_INPLACE (IOC3_ERX_ERR_FORMAT_CODERR_MASK << IOC3_ERX_ERR_FORMAT_CODERR_SHIFT)
#define IOC3_ERX_ERR_FORMAT_FRAMERR_SHIFT            1 /* established */
#define IOC3_ERX_ERR_FORMAT_FRAMERR_MASK             0x1u
#define IOC3_ERX_ERR_FORMAT_FRAMERR_INPLACE (IOC3_ERX_ERR_FORMAT_FRAMERR_MASK << IOC3_ERX_ERR_FORMAT_FRAMERR_SHIFT)
#define IOC3_ERX_ERR_FORMAT_CRCERR_SHIFT             0 /* established */
#define IOC3_ERX_ERR_FORMAT_CRCERR_MASK              0x1u
#define IOC3_ERX_ERR_FORMAT_CRCERR_INPLACE (IOC3_ERX_ERR_FORMAT_CRCERR_MASK << IOC3_ERX_ERR_FORMAT_CRCERR_SHIFT)

/*
 * First word of a receive buffer, written by hardware, big-endian in memory.
 * Software zeroes it when it posts the buffer and tests valid first.
 */
/* word ERX_W0_FORMAT: 32 bits; shipped IRIX public source: the IOC3 header and
 * the receive routine */
#define IOC3_ERX_W0_FORMAT_WIDTH                     32 /* established */
#define IOC3_ERX_W0_FORMAT_VALID_SHIFT               31 /* established */
#define IOC3_ERX_W0_FORMAT_VALID_MASK                0x1u
#define IOC3_ERX_W0_FORMAT_VALID_INPLACE (IOC3_ERX_W0_FORMAT_VALID_MASK << IOC3_ERX_W0_FORMAT_VALID_SHIFT)
#define IOC3_ERX_W0_FORMAT_BYTECNT_SHIFT             16 /* established */
#define IOC3_ERX_W0_FORMAT_BYTECNT_MASK              0x7ffu
#define IOC3_ERX_W0_FORMAT_BYTECNT_INPLACE (IOC3_ERX_W0_FORMAT_BYTECNT_MASK << IOC3_ERX_W0_FORMAT_BYTECNT_SHIFT)
#define IOC3_ERX_W0_FORMAT_IPCKSUM_SHIFT             0 /* established */
#define IOC3_ERX_W0_FORMAT_IPCKSUM_MASK              0xffffu
#define IOC3_ERX_W0_FORMAT_IPCKSUM_INPLACE (IOC3_ERX_W0_FORMAT_IPCKSUM_MASK << IOC3_ERX_W0_FORMAT_IPCKSUM_SHIFT)

/*
 * Transmit ring base low etbr_l (0x12c). The ring is aligned to its own size.
 */
/* word ETBR_L_FORMAT: 32 bits; shipped IRIX public source: the IOC3 header and
 * the Ethernet init routine */
#define IOC3_ETBR_L_FORMAT_WIDTH                     32 /* established */
#define IOC3_ETBR_L_FORMAT_BASE_SHIFT                14 /* established */
#define IOC3_ETBR_L_FORMAT_BASE_MASK                 0x3ffffu
#define IOC3_ETBR_L_FORMAT_BASE_INPLACE (IOC3_ETBR_L_FORMAT_BASE_MASK << IOC3_ETBR_L_FORMAT_BASE_SHIFT)
#define IOC3_ETBR_L_FORMAT_RINGSZ_SHIFT              0 /* established */
#define IOC3_ETBR_L_FORMAT_RINGSZ_MASK               0x1u
#define IOC3_ETBR_L_FORMAT_RINGSZ_INPLACE (IOC3_ETBR_L_FORMAT_RINGSZ_MASK << IOC3_ETBR_L_FORMAT_RINGSZ_SHIFT)

/*
 * Transmit collision and deferral counters etcdc (0x120). The driver reads it
 * when a wrap interrupt fires and at reset.
 */
/* word ETCDC_FORMAT: 32 bits; shipped IRIX public source: the IOC3 header and
 * the counter-read routine */
#define IOC3_ETCDC_FORMAT_WIDTH                      32 /* established */
#define IOC3_ETCDC_FORMAT_DEFERS_SHIFT               16 /* established */
#define IOC3_ETCDC_FORMAT_DEFERS_MASK                0xffffu
#define IOC3_ETCDC_FORMAT_DEFERS_INPLACE (IOC3_ETCDC_FORMAT_DEFERS_MASK << IOC3_ETCDC_FORMAT_DEFERS_SHIFT)
#define IOC3_ETCDC_FORMAT_COLLISIONS_SHIFT           0 /* established */
#define IOC3_ETCDC_FORMAT_COLLISIONS_MASK            0xffffu
#define IOC3_ETCDC_FORMAT_COLLISIONS_INPLACE (IOC3_ETCDC_FORMAT_COLLISIONS_MASK << IOC3_ETCDC_FORMAT_COLLISIONS_SHIFT)

/*
 * Transmit consume index etcir (0x130). The transmit produce index etpir
 * (0x134) has the same 16-bit position. Both count bytes in steps of the
 * 128-byte descriptor.
 */
/* word ETCIR_FORMAT: 32 bits; shipped IRIX public source: the IOC3 header and
 * the transmit-reclaim routine */
#define IOC3_ETCIR_FORMAT_WIDTH                      32 /* established */
#define IOC3_ETCIR_FORMAT_IDLE_SHIFT                 31 /* inferred */
#define IOC3_ETCIR_FORMAT_IDLE_MASK                  0x1u
#define IOC3_ETCIR_FORMAT_IDLE_INPLACE (IOC3_ETCIR_FORMAT_IDLE_MASK << IOC3_ETCIR_FORMAT_IDLE_SHIFT)
#define IOC3_ETCIR_FORMAT_CONSUME_SHIFT              0 /* established */
#define IOC3_ETCIR_FORMAT_CONSUME_MASK               0xffffu
#define IOC3_ETCIR_FORMAT_CONSUME_INPLACE (IOC3_ETCIR_FORMAT_CONSUME_MASK << IOC3_ETCIR_FORMAT_CONSUME_SHIFT)

/*
 * Transmit control and status etcsr (0x118): three 7-bit inter-frame gap
 * fields.
 */
/* word ETCSR_FORMAT: 32 bits; shipped IRIX public source: the IOC3 header and
 * the Ethernet init routine */
#define IOC3_ETCSR_FORMAT_WIDTH                      32 /* established */
#define IOC3_ETCSR_FORMAT_NOTXCLK_SHIFT              31 /* inferred */
#define IOC3_ETCSR_FORMAT_NOTXCLK_MASK               0x1u
#define IOC3_ETCSR_FORMAT_NOTXCLK_INPLACE (IOC3_ETCSR_FORMAT_NOTXCLK_MASK << IOC3_ETCSR_FORMAT_NOTXCLK_SHIFT)
#define IOC3_ETCSR_FORMAT_IPGR2_SHIFT                16 /* established */
#define IOC3_ETCSR_FORMAT_IPGR2_MASK                 0x7fu
#define IOC3_ETCSR_FORMAT_IPGR2_INPLACE (IOC3_ETCSR_FORMAT_IPGR2_MASK << IOC3_ETCSR_FORMAT_IPGR2_SHIFT)
#define IOC3_ETCSR_FORMAT_IPGR1_SHIFT                8 /* established */
#define IOC3_ETCSR_FORMAT_IPGR1_MASK                 0x7fu
#define IOC3_ETCSR_FORMAT_IPGR1_INPLACE (IOC3_ETCSR_FORMAT_IPGR1_MASK << IOC3_ETCSR_FORMAT_IPGR1_SHIFT)
#define IOC3_ETCSR_FORMAT_IPGT_SHIFT                 0 /* established */
#define IOC3_ETCSR_FORMAT_IPGT_MASK                  0x7fu
#define IOC3_ETCSR_FORMAT_IPGT_INPLACE (IOC3_ETCSR_FORMAT_IPGT_MASK << IOC3_ETCSR_FORMAT_IPGT_SHIFT)

/*
 * Second word of a transmit descriptor: how many bytes each of the three data
 * sources supplies, in frame order inline, buffer 1, buffer 2.
 */
/* word ETX_BUFCNT_FORMAT: 32 bits; shipped IRIX public source: the IOC3 header
 * and the Ethernet transmit routine */
#define IOC3_ETX_BUFCNT_FORMAT_WIDTH                 32 /* established */
#define IOC3_ETX_BUFCNT_FORMAT_B2CNT_SHIFT           20 /* established */
#define IOC3_ETX_BUFCNT_FORMAT_B2CNT_MASK            0x7ffu
#define IOC3_ETX_BUFCNT_FORMAT_B2CNT_INPLACE (IOC3_ETX_BUFCNT_FORMAT_B2CNT_MASK << IOC3_ETX_BUFCNT_FORMAT_B2CNT_SHIFT)
#define IOC3_ETX_BUFCNT_FORMAT_B1CNT_SHIFT           8 /* established */
#define IOC3_ETX_BUFCNT_FORMAT_B1CNT_MASK            0x7ffu
#define IOC3_ETX_BUFCNT_FORMAT_B1CNT_INPLACE (IOC3_ETX_BUFCNT_FORMAT_B1CNT_MASK << IOC3_ETX_BUFCNT_FORMAT_B1CNT_SHIFT)
#define IOC3_ETX_BUFCNT_FORMAT_D0CNT_SHIFT           0 /* established */
#define IOC3_ETX_BUFCNT_FORMAT_D0CNT_MASK            0x7fu
#define IOC3_ETX_BUFCNT_FORMAT_D0CNT_INPLACE (IOC3_ETX_BUFCNT_FORMAT_D0CNT_MASK << IOC3_ETX_BUFCNT_FORMAT_D0CNT_SHIFT)

/*
 * First word of a 128-byte transmit descriptor, big-endian in memory.
 */
/* word ETX_CMD_FORMAT: 32 bits; shipped IRIX public source: the IOC3 header and
 * the Ethernet transmit routine */
#define IOC3_ETX_CMD_FORMAT_WIDTH                    32 /* established */
#define IOC3_ETX_CMD_FORMAT_CHKOFF_SHIFT             20 /* established */
#define IOC3_ETX_CMD_FORMAT_CHKOFF_MASK              0x7fu
#define IOC3_ETX_CMD_FORMAT_CHKOFF_INPLACE (IOC3_ETX_CMD_FORMAT_CHKOFF_MASK << IOC3_ETX_CMD_FORMAT_CHKOFF_SHIFT)
#define IOC3_ETX_CMD_FORMAT_DOCHECKSUM_SHIFT         19 /* established */
#define IOC3_ETX_CMD_FORMAT_DOCHECKSUM_MASK          0x1u
#define IOC3_ETX_CMD_FORMAT_DOCHECKSUM_INPLACE (IOC3_ETX_CMD_FORMAT_DOCHECKSUM_MASK << IOC3_ETX_CMD_FORMAT_DOCHECKSUM_SHIFT)
#define IOC3_ETX_CMD_FORMAT_B2V_SHIFT                18 /* established */
#define IOC3_ETX_CMD_FORMAT_B2V_MASK                 0x1u
#define IOC3_ETX_CMD_FORMAT_B2V_INPLACE (IOC3_ETX_CMD_FORMAT_B2V_MASK << IOC3_ETX_CMD_FORMAT_B2V_SHIFT)
#define IOC3_ETX_CMD_FORMAT_B1V_SHIFT                17 /* established */
#define IOC3_ETX_CMD_FORMAT_B1V_MASK                 0x1u
#define IOC3_ETX_CMD_FORMAT_B1V_INPLACE (IOC3_ETX_CMD_FORMAT_B1V_MASK << IOC3_ETX_CMD_FORMAT_B1V_SHIFT)
#define IOC3_ETX_CMD_FORMAT_D0V_SHIFT                16 /* established */
#define IOC3_ETX_CMD_FORMAT_D0V_MASK                 0x1u
#define IOC3_ETX_CMD_FORMAT_D0V_INPLACE (IOC3_ETX_CMD_FORMAT_D0V_MASK << IOC3_ETX_CMD_FORMAT_D0V_SHIFT)
#define IOC3_ETX_CMD_FORMAT_INTWHENDONE_SHIFT        12 /* established */
#define IOC3_ETX_CMD_FORMAT_INTWHENDONE_MASK         0x1u
#define IOC3_ETX_CMD_FORMAT_INTWHENDONE_INPLACE (IOC3_ETX_CMD_FORMAT_INTWHENDONE_MASK << IOC3_ETX_CMD_FORMAT_INTWHENDONE_SHIFT)
#define IOC3_ETX_CMD_FORMAT_BYTECNT_SHIFT            0 /* established */
#define IOC3_ETX_CMD_FORMAT_BYTECNT_MASK             0x7ffu
#define IOC3_ETX_CMD_FORMAT_BYTECNT_INPLACE (IOC3_ETX_CMD_FORMAT_BYTECNT_MASK << IOC3_ETX_CMD_FORMAT_BYTECNT_SHIFT)

/*
 * Layout of the general-purpose control set alias, gpcr_s (offset 0x34), as the
 * shipped IRIX one-wire routine writes it. Before reading the address part the
 * routine stores 0x200000 to the register address its caller passes, when that
 * address is not null; with a null address it prints that it is bypassing the
 * enable and goes on. The word is written whole, so bit 21 is the only bit the
 * routine sets. That the store enables the one-wire path to the part is read
 * from the routine's own message, and that a set alias leaves other bits alone
 * is inferred from its name.
 */
/* word GPCR_S_FORMAT: 32 bits; shipped IRIX kernel binaries, per kudzu
 * docs/nic.md */
#define IOC3_GPCR_S_FORMAT_WIDTH                     32 /* inferred */
#define IOC3_GPCR_S_FORMAT_NIC_ENABLE_SHIFT          21 /* inferred */
#define IOC3_GPCR_S_FORMAT_NIC_ENABLE_MASK           0x1u
#define IOC3_GPCR_S_FORMAT_NIC_ENABLE_INPLACE (IOC3_GPCR_S_FORMAT_NIC_ENABLE_MASK << IOC3_GPCR_S_FORMAT_NIC_ENABLE_SHIFT)

/*
 * Keyboard and mouse control and status km_csr (0x9c). Where a bit's role is
 * only its name, the name is the only evidence.
 */
/* word KM_CSR_FORMAT: 32 bits; shipped IRIX public source: the IOC3 header and
 * the keyboard and mouse driver; the shipped object stores 0xc00000 at attach
 * and sets bit 18 or 19 per port */
#define IOC3_KM_CSR_FORMAT_WIDTH                     32 /* established */
#define IOC3_KM_CSR_FORMAT_M_CLAMP_THREE_SHIFT       23 /* established */
#define IOC3_KM_CSR_FORMAT_M_CLAMP_THREE_MASK        0x1u
#define IOC3_KM_CSR_FORMAT_M_CLAMP_THREE_INPLACE (IOC3_KM_CSR_FORMAT_M_CLAMP_THREE_MASK << IOC3_KM_CSR_FORMAT_M_CLAMP_THREE_SHIFT)
#define IOC3_KM_CSR_FORMAT_K_CLAMP_THREE_SHIFT       22 /* established */
#define IOC3_KM_CSR_FORMAT_K_CLAMP_THREE_MASK        0x1u
#define IOC3_KM_CSR_FORMAT_K_CLAMP_THREE_INPLACE (IOC3_KM_CSR_FORMAT_K_CLAMP_THREE_MASK << IOC3_KM_CSR_FORMAT_K_CLAMP_THREE_SHIFT)
#define IOC3_KM_CSR_FORMAT_M_CLAMP_ONE_SHIFT         21 /* inferred */
#define IOC3_KM_CSR_FORMAT_M_CLAMP_ONE_MASK          0x1u
#define IOC3_KM_CSR_FORMAT_M_CLAMP_ONE_INPLACE (IOC3_KM_CSR_FORMAT_M_CLAMP_ONE_MASK << IOC3_KM_CSR_FORMAT_M_CLAMP_ONE_SHIFT)
#define IOC3_KM_CSR_FORMAT_K_CLAMP_ONE_SHIFT         20 /* inferred */
#define IOC3_KM_CSR_FORMAT_K_CLAMP_ONE_MASK          0x1u
#define IOC3_KM_CSR_FORMAT_K_CLAMP_ONE_INPLACE (IOC3_KM_CSR_FORMAT_K_CLAMP_ONE_MASK << IOC3_KM_CSR_FORMAT_K_CLAMP_ONE_SHIFT)
#define IOC3_KM_CSR_FORMAT_M_TO_EN_SHIFT             19 /* established */
#define IOC3_KM_CSR_FORMAT_M_TO_EN_MASK              0x1u
#define IOC3_KM_CSR_FORMAT_M_TO_EN_INPLACE (IOC3_KM_CSR_FORMAT_M_TO_EN_MASK << IOC3_KM_CSR_FORMAT_M_TO_EN_SHIFT)
#define IOC3_KM_CSR_FORMAT_K_TO_EN_SHIFT             18 /* established */
#define IOC3_KM_CSR_FORMAT_K_TO_EN_MASK              0x1u
#define IOC3_KM_CSR_FORMAT_K_TO_EN_INPLACE (IOC3_KM_CSR_FORMAT_K_TO_EN_MASK << IOC3_KM_CSR_FORMAT_K_TO_EN_SHIFT)
#define IOC3_KM_CSR_FORMAT_M_TO_SHIFT                17 /* established */
#define IOC3_KM_CSR_FORMAT_M_TO_MASK                 0x1u
#define IOC3_KM_CSR_FORMAT_M_TO_INPLACE (IOC3_KM_CSR_FORMAT_M_TO_MASK << IOC3_KM_CSR_FORMAT_M_TO_SHIFT)
#define IOC3_KM_CSR_FORMAT_K_TO_SHIFT                16 /* established */
#define IOC3_KM_CSR_FORMAT_K_TO_MASK                 0x1u
#define IOC3_KM_CSR_FORMAT_K_TO_INPLACE (IOC3_KM_CSR_FORMAT_K_TO_MASK << IOC3_KM_CSR_FORMAT_K_TO_SHIFT)
#define IOC3_KM_CSR_FORMAT_M_SM_IDLE_SHIFT           15 /* inferred */
#define IOC3_KM_CSR_FORMAT_M_SM_IDLE_MASK            0x1u
#define IOC3_KM_CSR_FORMAT_M_SM_IDLE_INPLACE (IOC3_KM_CSR_FORMAT_M_SM_IDLE_MASK << IOC3_KM_CSR_FORMAT_M_SM_IDLE_SHIFT)
#define IOC3_KM_CSR_FORMAT_K_SM_IDLE_SHIFT           14 /* inferred */
#define IOC3_KM_CSR_FORMAT_K_SM_IDLE_MASK            0x1u
#define IOC3_KM_CSR_FORMAT_K_SM_IDLE_INPLACE (IOC3_KM_CSR_FORMAT_K_SM_IDLE_MASK << IOC3_KM_CSR_FORMAT_K_SM_IDLE_SHIFT)
#define IOC3_KM_CSR_FORMAT_SIM_MODE_SHIFT            13 /* inferred */
#define IOC3_KM_CSR_FORMAT_SIM_MODE_MASK             0x1u
#define IOC3_KM_CSR_FORMAT_SIM_MODE_INPLACE (IOC3_KM_CSR_FORMAT_SIM_MODE_MASK << IOC3_KM_CSR_FORMAT_SIM_MODE_SHIFT)
#define IOC3_KM_CSR_FORMAT_EMM_MODE_SHIFT            12 /* inferred */
#define IOC3_KM_CSR_FORMAT_EMM_MODE_MASK             0x1u
#define IOC3_KM_CSR_FORMAT_EMM_MODE_INPLACE (IOC3_KM_CSR_FORMAT_EMM_MODE_MASK << IOC3_KM_CSR_FORMAT_EMM_MODE_SHIFT)
#define IOC3_KM_CSR_FORMAT_M_PULL_CLK_SHIFT          11 /* established */
#define IOC3_KM_CSR_FORMAT_M_PULL_CLK_MASK           0x1u
#define IOC3_KM_CSR_FORMAT_M_PULL_CLK_INPLACE (IOC3_KM_CSR_FORMAT_M_PULL_CLK_MASK << IOC3_KM_CSR_FORMAT_M_PULL_CLK_SHIFT)
#define IOC3_KM_CSR_FORMAT_M_PULL_DATA_SHIFT         10 /* inferred */
#define IOC3_KM_CSR_FORMAT_M_PULL_DATA_MASK          0x1u
#define IOC3_KM_CSR_FORMAT_M_PULL_DATA_INPLACE (IOC3_KM_CSR_FORMAT_M_PULL_DATA_MASK << IOC3_KM_CSR_FORMAT_M_PULL_DATA_SHIFT)
#define IOC3_KM_CSR_FORMAT_M_CLK_SHIFT               9 /* inferred */
#define IOC3_KM_CSR_FORMAT_M_CLK_MASK                0x1u
#define IOC3_KM_CSR_FORMAT_M_CLK_INPLACE (IOC3_KM_CSR_FORMAT_M_CLK_MASK << IOC3_KM_CSR_FORMAT_M_CLK_SHIFT)
#define IOC3_KM_CSR_FORMAT_M_DATA_SHIFT              8 /* inferred */
#define IOC3_KM_CSR_FORMAT_M_DATA_MASK               0x1u
#define IOC3_KM_CSR_FORMAT_M_DATA_INPLACE (IOC3_KM_CSR_FORMAT_M_DATA_MASK << IOC3_KM_CSR_FORMAT_M_DATA_SHIFT)
#define IOC3_KM_CSR_FORMAT_K_PULL_CLK_SHIFT          7 /* established */
#define IOC3_KM_CSR_FORMAT_K_PULL_CLK_MASK           0x1u
#define IOC3_KM_CSR_FORMAT_K_PULL_CLK_INPLACE (IOC3_KM_CSR_FORMAT_K_PULL_CLK_MASK << IOC3_KM_CSR_FORMAT_K_PULL_CLK_SHIFT)
#define IOC3_KM_CSR_FORMAT_K_PULL_DATA_SHIFT         6 /* inferred */
#define IOC3_KM_CSR_FORMAT_K_PULL_DATA_MASK          0x1u
#define IOC3_KM_CSR_FORMAT_K_PULL_DATA_INPLACE (IOC3_KM_CSR_FORMAT_K_PULL_DATA_MASK << IOC3_KM_CSR_FORMAT_K_PULL_DATA_SHIFT)
#define IOC3_KM_CSR_FORMAT_K_CLK_SHIFT               5 /* inferred */
#define IOC3_KM_CSR_FORMAT_K_CLK_MASK                0x1u
#define IOC3_KM_CSR_FORMAT_K_CLK_INPLACE (IOC3_KM_CSR_FORMAT_K_CLK_MASK << IOC3_KM_CSR_FORMAT_K_CLK_SHIFT)
#define IOC3_KM_CSR_FORMAT_K_DATA_SHIFT              4 /* inferred */
#define IOC3_KM_CSR_FORMAT_K_DATA_MASK               0x1u
#define IOC3_KM_CSR_FORMAT_K_DATA_INPLACE (IOC3_KM_CSR_FORMAT_K_DATA_MASK << IOC3_KM_CSR_FORMAT_K_DATA_SHIFT)
#define IOC3_KM_CSR_FORMAT_M_LCB_SHIFT               3 /* inferred */
#define IOC3_KM_CSR_FORMAT_M_LCB_MASK                0x1u
#define IOC3_KM_CSR_FORMAT_M_LCB_INPLACE (IOC3_KM_CSR_FORMAT_M_LCB_MASK << IOC3_KM_CSR_FORMAT_M_LCB_SHIFT)
#define IOC3_KM_CSR_FORMAT_K_LCB_SHIFT               2 /* inferred */
#define IOC3_KM_CSR_FORMAT_K_LCB_MASK                0x1u
#define IOC3_KM_CSR_FORMAT_K_LCB_INPLACE (IOC3_KM_CSR_FORMAT_K_LCB_MASK << IOC3_KM_CSR_FORMAT_K_LCB_SHIFT)
#define IOC3_KM_CSR_FORMAT_M_WRT_PEND_SHIFT          1 /* established */
#define IOC3_KM_CSR_FORMAT_M_WRT_PEND_MASK           0x1u
#define IOC3_KM_CSR_FORMAT_M_WRT_PEND_INPLACE (IOC3_KM_CSR_FORMAT_M_WRT_PEND_MASK << IOC3_KM_CSR_FORMAT_M_WRT_PEND_SHIFT)
#define IOC3_KM_CSR_FORMAT_K_WRT_PEND_SHIFT          0 /* established */
#define IOC3_KM_CSR_FORMAT_K_WRT_PEND_MASK           0x1u
#define IOC3_KM_CSR_FORMAT_K_WRT_PEND_INPLACE (IOC3_KM_CSR_FORMAT_K_WRT_PEND_MASK << IOC3_KM_CSR_FORMAT_K_WRT_PEND_SHIFT)

/*
 * Keyboard receive km_rx_kbd (0xa0) and mouse receive km_rx_mouse (0xa4). Up to
 * three characters received since the last read; slot 0 is the oldest. A write
 * goes to 0xa8 (keyboard) or 0xac (mouse) and carries the byte in bits 7:0.
 * That a read empties the register is the drivers' expectation (inferred): both
 * read it repeatedly until no valid bit is set.
 */
/* word KM_RD_FORMAT: 32 bits; shipped IRIX public source: the IOC3 header and
 * the keyboard and mouse driver; the public Linux keyboard driver at
 * db2ddb871435 agrees */
#define IOC3_KM_RD_FORMAT_WIDTH                      32 /* established */
#define IOC3_KM_RD_FORMAT_VALID0_SHIFT               31 /* established */
#define IOC3_KM_RD_FORMAT_VALID0_MASK                0x1u
#define IOC3_KM_RD_FORMAT_VALID0_INPLACE (IOC3_KM_RD_FORMAT_VALID0_MASK << IOC3_KM_RD_FORMAT_VALID0_SHIFT)
#define IOC3_KM_RD_FORMAT_VALID1_SHIFT               30 /* established */
#define IOC3_KM_RD_FORMAT_VALID1_MASK                0x1u
#define IOC3_KM_RD_FORMAT_VALID1_INPLACE (IOC3_KM_RD_FORMAT_VALID1_MASK << IOC3_KM_RD_FORMAT_VALID1_SHIFT)
#define IOC3_KM_RD_FORMAT_VALID2_SHIFT               29 /* established */
#define IOC3_KM_RD_FORMAT_VALID2_MASK                0x1u
#define IOC3_KM_RD_FORMAT_VALID2_INPLACE (IOC3_KM_RD_FORMAT_VALID2_MASK << IOC3_KM_RD_FORMAT_VALID2_SHIFT)
#define IOC3_KM_RD_FORMAT_OFLO_SHIFT                 28 /* established */
#define IOC3_KM_RD_FORMAT_OFLO_MASK                  0x1u
#define IOC3_KM_RD_FORMAT_OFLO_INPLACE (IOC3_KM_RD_FORMAT_OFLO_MASK << IOC3_KM_RD_FORMAT_OFLO_SHIFT)
#define IOC3_KM_RD_FORMAT_MOUSE_SHIFT                27 /* inferred */
#define IOC3_KM_RD_FORMAT_MOUSE_MASK                 0x1u
#define IOC3_KM_RD_FORMAT_MOUSE_INPLACE (IOC3_KM_RD_FORMAT_MOUSE_MASK << IOC3_KM_RD_FORMAT_MOUSE_SHIFT)
#define IOC3_KM_RD_FORMAT_FRAME_ERR0_SHIFT           26 /* established */
#define IOC3_KM_RD_FORMAT_FRAME_ERR0_MASK            0x1u
#define IOC3_KM_RD_FORMAT_FRAME_ERR0_INPLACE (IOC3_KM_RD_FORMAT_FRAME_ERR0_MASK << IOC3_KM_RD_FORMAT_FRAME_ERR0_SHIFT)
#define IOC3_KM_RD_FORMAT_FRAME_ERR1_SHIFT           25 /* established */
#define IOC3_KM_RD_FORMAT_FRAME_ERR1_MASK            0x1u
#define IOC3_KM_RD_FORMAT_FRAME_ERR1_INPLACE (IOC3_KM_RD_FORMAT_FRAME_ERR1_MASK << IOC3_KM_RD_FORMAT_FRAME_ERR1_SHIFT)
#define IOC3_KM_RD_FORMAT_FRAME_ERR2_SHIFT           24 /* established */
#define IOC3_KM_RD_FORMAT_FRAME_ERR2_MASK            0x1u
#define IOC3_KM_RD_FORMAT_FRAME_ERR2_INPLACE (IOC3_KM_RD_FORMAT_FRAME_ERR2_MASK << IOC3_KM_RD_FORMAT_FRAME_ERR2_SHIFT)
#define IOC3_KM_RD_FORMAT_DATA0_SHIFT                16 /* established */
#define IOC3_KM_RD_FORMAT_DATA0_MASK                 0xffu
#define IOC3_KM_RD_FORMAT_DATA0_INPLACE (IOC3_KM_RD_FORMAT_DATA0_MASK << IOC3_KM_RD_FORMAT_DATA0_SHIFT)
#define IOC3_KM_RD_FORMAT_DATA1_SHIFT                8 /* established */
#define IOC3_KM_RD_FORMAT_DATA1_MASK                 0xffu
#define IOC3_KM_RD_FORMAT_DATA1_INPLACE (IOC3_KM_RD_FORMAT_DATA1_MASK << IOC3_KM_RD_FORMAT_DATA1_SHIFT)
#define IOC3_KM_RD_FORMAT_DATA2_SHIFT                0 /* established */
#define IOC3_KM_RD_FORMAT_DATA2_MASK                 0xffu
#define IOC3_KM_RD_FORMAT_DATA2_INPLACE (IOC3_KM_RD_FORMAT_DATA2_MASK << IOC3_KM_RD_FORMAT_DATA2_SHIFT)

/*
 * MII management control micr (0x148). Read data is in midr_r (0x14c) and write
 * data in midr_w (0x150), 16 bits each.
 */
/* word MICR_FORMAT: 32 bits; shipped IRIX public source: the IOC3 header and
 * the MII read and write routines */
#define IOC3_MICR_FORMAT_WIDTH                       32 /* established */
#define IOC3_MICR_FORMAT_BUSY_SHIFT                  11 /* established */
#define IOC3_MICR_FORMAT_BUSY_MASK                   0x1u
#define IOC3_MICR_FORMAT_BUSY_INPLACE (IOC3_MICR_FORMAT_BUSY_MASK << IOC3_MICR_FORMAT_BUSY_SHIFT)
#define IOC3_MICR_FORMAT_READTRIG_SHIFT              10 /* established */
#define IOC3_MICR_FORMAT_READTRIG_MASK               0x1u
#define IOC3_MICR_FORMAT_READTRIG_INPLACE (IOC3_MICR_FORMAT_READTRIG_MASK << IOC3_MICR_FORMAT_READTRIG_SHIFT)
#define IOC3_MICR_FORMAT_PHYADDR_SHIFT               5 /* established */
#define IOC3_MICR_FORMAT_PHYADDR_MASK                0x1fu
#define IOC3_MICR_FORMAT_PHYADDR_INPLACE (IOC3_MICR_FORMAT_PHYADDR_MASK << IOC3_MICR_FORMAT_PHYADDR_SHIFT)
#define IOC3_MICR_FORMAT_REGADDR_SHIFT               0 /* established */
#define IOC3_MICR_FORMAT_REGADDR_MASK                0x1fu
#define IOC3_MICR_FORMAT_REGADDR_INPLACE (IOC3_MICR_FORMAT_REGADDR_MASK << IOC3_MICR_FORMAT_REGADDR_SHIFT)

#define IOC3_GPCR_S_MICROLAN_ROUTE_BIT               0x200000u /* inferred */
#define IOC3_GPCR_S_NIC_ENABLE_WORD                  0x200000u /* inferred */
#define IOC3_GPPR_LIGHTBAR_RED_PIN                   0x1u /* inferred */
#define IOC3_GPPR_LIGHTBAR_WHITE_PIN                 0x0u /* inferred */
#define IOC3_GPPR_MEANINGFUL_MASK                    0x1ffu /* inferred */
#define IOC3_GPPR_MICROLAN_PIN                       0x8u /* inferred */
#define IOC3_GPPR_PHY_RESET_PIN                      0x5u /* inferred */
#define IOC3_GPPR_UARTA_MODESEL_PIN                  0x7u /* inferred */
#define IOC3_GPPR_UARTB_MODESEL_PIN                  0x6u /* inferred */
#define IOC3_INT_OUT_COUNT_MASK                      0xffffu /* inferred */
#define IOC3_INT_OUT_DIAG_BIT                        0x40000000u /* inferred */
#define IOC3_INT_OUT_MODE_HIGH                       0x4u /* inferred */
#define IOC3_INT_OUT_MODE_LOW                        0x0u /* inferred */
#define IOC3_INT_OUT_MODE_MASK                       0x70000u /* inferred */
#define IOC3_INT_OUT_MODE_ONE_PULSE                  0x5u /* inferred */
#define IOC3_INT_OUT_MODE_PULSE_TRAIN                0x6u /* inferred */
#define IOC3_INT_OUT_MODE_SQUARE                     0x7u /* inferred */
#define IOC3_INT_OUT_PIN0_ROUTE_BIT                  0x100000u /* inferred */
#define IOC3_INT_OUT_PULSE_TICKS                     0x3u /* inferred */
#define IOC3_INT_OUT_STATE_BIT                       0x80000000u /* inferred */
#define IOC3_INT_OUT_TICK_NS                         0x1e78u /* inferred */
#define IOC3_PORT_CTL_CARRIER_REQ_BIT                0x40000u /* inferred */
#define IOC3_PORT_CTL_CTS_REQ_BIT                    0x80000u /* inferred */
#define IOC3_PORT_CTL_FLOW_CTL_BIT                   0x20000u /* inferred */
#define IOC3_PORT_CTL_HIGH_WATER_MASK                0x1ffu /* inferred */
#define IOC3_PORT_CTL_QUAD_SPEED_BIT                 0x100000u /* inferred */
#define IOC3_PORT_CTL_RING_DMA_EN_BIT                0x10000000u /* inferred */
#define IOC3_SIO_CR_ARBITER_IDLE_BIT                 0x400000u /* inferred */
#define IOC3_SIO_CR_REQUESTER_MASK                   0x380000u /* inferred */
#define IOC3_SIO_CR_RESET_BIT                        0x1u /* inferred */
#define IOC3_SIO_CR_SER_A_BASE_MASK                  0xfeu /* inferred */
#define IOC3_SIO_CR_SER_B_BASE_MASK                  0x7f00u /* inferred */
#define IOC3_SIO_CR_STROBE_MASK                      0x78000u /* inferred */
#define IOC3_SIO_IR_SRC_A_CARRIER                    0x10u /* inferred */
#define IOC3_SIO_IR_SRC_A_CTS                        0x20u /* inferred */
#define IOC3_SIO_IR_SRC_A_PCI_ERR                    0x100u /* inferred */
#define IOC3_SIO_IR_SRC_A_RX_FULL                    0x2u /* inferred */
#define IOC3_SIO_IR_SRC_A_RX_HIGH                    0x4u /* inferred */
#define IOC3_SIO_IR_SRC_A_RX_TIMER                   0x8u /* inferred */
#define IOC3_SIO_IR_SRC_A_TX_DONE                    0x80u /* inferred */
#define IOC3_SIO_IR_SRC_A_TX_EMPTY                   0x1u /* inferred */
#define IOC3_SIO_IR_SRC_A_UART                       0x40u /* inferred */
#define IOC3_SIO_IR_SRC_B_CARRIER                    0x2000u /* inferred */
#define IOC3_SIO_IR_SRC_B_CTS                        0x4000u /* inferred */
#define IOC3_SIO_IR_SRC_B_PCI_ERR                    0x20000u /* inferred */
#define IOC3_SIO_IR_SRC_B_RX_FULL                    0x400u /* inferred */
#define IOC3_SIO_IR_SRC_B_RX_HIGH                    0x800u /* inferred */
#define IOC3_SIO_IR_SRC_B_RX_TIMER                   0x1000u /* inferred */
#define IOC3_SIO_IR_SRC_B_TX_DONE                    0x10000u /* inferred */
#define IOC3_SIO_IR_SRC_B_TX_EMPTY                   0x200u /* inferred */
#define IOC3_SIO_IR_SRC_B_UART                       0x8000u /* inferred */
#define IOC3_SIO_IR_SRC_KBD                          0x400000u /* inferred */
#define IOC3_SIO_IR_SRC_PP_PASSTHRU                  0x40000u /* inferred */
#define IOC3_SIO_IR_SRC_PP_PCI_ERR                   0x200000u /* inferred */
#define IOC3_SIO_IR_SRC_RT_IN_PULSE                  0x10000000u /* inferred */
#define IOC3_SIO_IR_SRC_RT_OUT_PULSE                 0x8000000u /* inferred */

#endif /* IOC3_GEN_H */
