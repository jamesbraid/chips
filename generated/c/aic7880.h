/* generated from devices/aic7880/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 34d1cfef8c7bdfdef20a62dc33f43102e610ac0f7d949e0332efb7d84e29d41c */
/* Adaptec AIC-7880 SCSI controller on the O2: PCI configuration and device
 * registers */
#ifndef AIC7880_GEN_H
#define AIC7880_GEN_H

#include <stdint.h>


/*
 * SCSI sequence control. Each bit enables one hardware selection or reselection
 * sequence, or drives SCSI RESET#. A SCSI bus reset clears every bit except
 * SCSIRSTO. The register reads back, so software can set and clear bits without
 * a scratch copy.
 */
/* scsiseq: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 72, 73, 64
 * (printed 4-3, 4-4, 3-10); sibling */
#define AIC7880_SCSISEQ_OFFSET                       0x0u /* inferred */
#define AIC7880_SCSISEQ_TEMODEO_SHIFT                7 /* inferred */
#define AIC7880_SCSISEQ_TEMODEO_MASK                 0x1u
#define AIC7880_SCSISEQ_TEMODEO_INPLACE (AIC7880_SCSISEQ_TEMODEO_MASK << AIC7880_SCSISEQ_TEMODEO_SHIFT)
#define AIC7880_SCSISEQ_ENSELO_SHIFT                 6 /* inferred */
#define AIC7880_SCSISEQ_ENSELO_MASK                  0x1u
#define AIC7880_SCSISEQ_ENSELO_INPLACE (AIC7880_SCSISEQ_ENSELO_MASK << AIC7880_SCSISEQ_ENSELO_SHIFT)
#define AIC7880_SCSISEQ_ENSELI_SHIFT                 5 /* inferred */
#define AIC7880_SCSISEQ_ENSELI_MASK                  0x1u
#define AIC7880_SCSISEQ_ENSELI_INPLACE (AIC7880_SCSISEQ_ENSELI_MASK << AIC7880_SCSISEQ_ENSELI_SHIFT)
#define AIC7880_SCSISEQ_ENRSELI_SHIFT                4 /* inferred */
#define AIC7880_SCSISEQ_ENRSELI_MASK                 0x1u
#define AIC7880_SCSISEQ_ENRSELI_INPLACE (AIC7880_SCSISEQ_ENRSELI_MASK << AIC7880_SCSISEQ_ENRSELI_SHIFT)
#define AIC7880_SCSISEQ_ENAUTOATNO_SHIFT             3 /* inferred */
#define AIC7880_SCSISEQ_ENAUTOATNO_MASK              0x1u
#define AIC7880_SCSISEQ_ENAUTOATNO_INPLACE (AIC7880_SCSISEQ_ENAUTOATNO_MASK << AIC7880_SCSISEQ_ENAUTOATNO_SHIFT)
#define AIC7880_SCSISEQ_ENAUTOATNI_SHIFT             2 /* inferred */
#define AIC7880_SCSISEQ_ENAUTOATNI_MASK              0x1u
#define AIC7880_SCSISEQ_ENAUTOATNI_INPLACE (AIC7880_SCSISEQ_ENAUTOATNI_MASK << AIC7880_SCSISEQ_ENAUTOATNI_SHIFT)
#define AIC7880_SCSISEQ_ENAUTOATNP_SHIFT             1 /* inferred */
#define AIC7880_SCSISEQ_ENAUTOATNP_MASK              0x1u
#define AIC7880_SCSISEQ_ENAUTOATNP_INPLACE (AIC7880_SCSISEQ_ENAUTOATNP_MASK << AIC7880_SCSISEQ_ENAUTOATNP_SHIFT)
#define AIC7880_SCSISEQ_SCSIRSTO_SHIFT               0 /* inferred */
#define AIC7880_SCSISEQ_SCSIRSTO_MASK                0x1u
#define AIC7880_SCSISEQ_SCSIRSTO_INPLACE (AIC7880_SCSISEQ_SCSIRSTO_MASK << AIC7880_SCSISEQ_SCSIRSTO_SHIFT)

/*
 * SCSI transfer control 0. The book's table gives six writable bits (size 6/6):
 * DFON, DFPEXP, CLRSTCNT, SPIOEN, SCAMEN and CLRCHN. The public Linux register
 * file adds FAST20 at bit 5 for the Ultra parts, which the AIC-7870 book calls
 * not used.
 */
/* sxfrctl0: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 74, 75, 58
 * (printed 4-5, 4-6, 3-4); sibling */
#define AIC7880_SXFRCTL0_OFFSET                      0x1u /* inferred */
#define AIC7880_SXFRCTL0_DFON_SHIFT                  7 /* inferred */
#define AIC7880_SXFRCTL0_DFON_MASK                   0x1u
#define AIC7880_SXFRCTL0_DFON_INPLACE (AIC7880_SXFRCTL0_DFON_MASK << AIC7880_SXFRCTL0_DFON_SHIFT)
#define AIC7880_SXFRCTL0_DFPEXP_SHIFT                6 /* inferred */
#define AIC7880_SXFRCTL0_DFPEXP_MASK                 0x1u
#define AIC7880_SXFRCTL0_DFPEXP_INPLACE (AIC7880_SXFRCTL0_DFPEXP_MASK << AIC7880_SXFRCTL0_DFPEXP_SHIFT)
#define AIC7880_SXFRCTL0_FAST20_SHIFT                5 /* established */
#define AIC7880_SXFRCTL0_FAST20_MASK                 0x1u
#define AIC7880_SXFRCTL0_FAST20_INPLACE (AIC7880_SXFRCTL0_FAST20_MASK << AIC7880_SXFRCTL0_FAST20_SHIFT)
#define AIC7880_SXFRCTL0_CLRSTCNT_SHIFT              4 /* inferred */
#define AIC7880_SXFRCTL0_CLRSTCNT_MASK               0x1u
#define AIC7880_SXFRCTL0_CLRSTCNT_INPLACE (AIC7880_SXFRCTL0_CLRSTCNT_MASK << AIC7880_SXFRCTL0_CLRSTCNT_SHIFT)
#define AIC7880_SXFRCTL0_SPIOEN_SHIFT                3 /* inferred */
#define AIC7880_SXFRCTL0_SPIOEN_MASK                 0x1u
#define AIC7880_SXFRCTL0_SPIOEN_INPLACE (AIC7880_SXFRCTL0_SPIOEN_MASK << AIC7880_SXFRCTL0_SPIOEN_SHIFT)
#define AIC7880_SXFRCTL0_SCAMEN_SHIFT                2 /* inferred */
#define AIC7880_SXFRCTL0_SCAMEN_MASK                 0x1u
#define AIC7880_SXFRCTL0_SCAMEN_INPLACE (AIC7880_SXFRCTL0_SCAMEN_MASK << AIC7880_SXFRCTL0_SCAMEN_SHIFT)
#define AIC7880_SXFRCTL0_CLRCHN_SHIFT                1 /* inferred */
#define AIC7880_SXFRCTL0_CLRCHN_MASK                 0x1u
#define AIC7880_SXFRCTL0_CLRCHN_INPLACE (AIC7880_SXFRCTL0_CLRCHN_MASK << AIC7880_SXFRCTL0_CLRCHN_SHIFT)

/*
 * SCSI transfer control 1. Holds the bit-bucket and wrap controls, the parity
 * check enable, the selection timer and its interval, active negation and the
 * termination power enable. Every bit reads zero after reset.
 */
/* sxfrctl1: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 75, 76, 58
 * (printed 4-6, 4-7, 3-4); sibling */
#define AIC7880_SXFRCTL1_OFFSET                      0x2u /* inferred */
#define AIC7880_SXFRCTL1_BITBUCKET_SHIFT             7 /* inferred */
#define AIC7880_SXFRCTL1_BITBUCKET_MASK              0x1u
#define AIC7880_SXFRCTL1_BITBUCKET_INPLACE (AIC7880_SXFRCTL1_BITBUCKET_MASK << AIC7880_SXFRCTL1_BITBUCKET_SHIFT)
#define AIC7880_SXFRCTL1_SWRAPEN_SHIFT               6 /* inferred */
#define AIC7880_SXFRCTL1_SWRAPEN_MASK                0x1u
#define AIC7880_SXFRCTL1_SWRAPEN_INPLACE (AIC7880_SXFRCTL1_SWRAPEN_MASK << AIC7880_SXFRCTL1_SWRAPEN_SHIFT)
#define AIC7880_SXFRCTL1_ENSPCHK_SHIFT               5 /* inferred */
#define AIC7880_SXFRCTL1_ENSPCHK_MASK                0x1u
#define AIC7880_SXFRCTL1_ENSPCHK_INPLACE (AIC7880_SXFRCTL1_ENSPCHK_MASK << AIC7880_SXFRCTL1_ENSPCHK_SHIFT)
#define AIC7880_SXFRCTL1_STIMESEL_SHIFT              3 /* inferred */
#define AIC7880_SXFRCTL1_STIMESEL_MASK               0x3u
#define AIC7880_SXFRCTL1_STIMESEL_INPLACE (AIC7880_SXFRCTL1_STIMESEL_MASK << AIC7880_SXFRCTL1_STIMESEL_SHIFT)
#define AIC7880_SXFRCTL1_STIMESEL_T256               0 /* inferred */
#define AIC7880_SXFRCTL1_STIMESEL_MS128              1 /* inferred */
#define AIC7880_SXFRCTL1_STIMESEL_MS64               2 /* inferred */
#define AIC7880_SXFRCTL1_STIMESEL_MS32               3 /* inferred */
#define AIC7880_SXFRCTL1_ENSTIMER_SHIFT              2 /* inferred */
#define AIC7880_SXFRCTL1_ENSTIMER_MASK               0x1u
#define AIC7880_SXFRCTL1_ENSTIMER_INPLACE (AIC7880_SXFRCTL1_ENSTIMER_MASK << AIC7880_SXFRCTL1_ENSTIMER_SHIFT)
#define AIC7880_SXFRCTL1_ACTNEGEN_SHIFT              1 /* inferred */
#define AIC7880_SXFRCTL1_ACTNEGEN_MASK               0x1u
#define AIC7880_SXFRCTL1_ACTNEGEN_INPLACE (AIC7880_SXFRCTL1_ACTNEGEN_MASK << AIC7880_SXFRCTL1_ACTNEGEN_SHIFT)
#define AIC7880_SXFRCTL1_STPWEN_SHIFT                0 /* inferred */
#define AIC7880_SXFRCTL1_STPWEN_MASK                 0x1u
#define AIC7880_SXFRCTL1_STPWEN_INPLACE (AIC7880_SXFRCTL1_STPWEN_MASK << AIC7880_SXFRCTL1_STPWEN_SHIFT)

/*
 * SCSI control signal read: the state of the bus signals on the pins, gated to
 * the internal bus and not latched. The write side of the same offset is
 * SCSISIGO. The book gives no reset value (init xx).
 */
/* scsisigi: r8, reset unknown; Adaptec AIC-7870 Data Book, PDF pp. 77, 58, 64
 * (printed 4-8, 3-4, 3-10); sibling */
#define AIC7880_SCSISIGI_OFFSET                      0x3u /* inferred */
#define AIC7880_SCSISIGI_CDI_SHIFT                   7 /* inferred */
#define AIC7880_SCSISIGI_CDI_MASK                    0x1u
#define AIC7880_SCSISIGI_CDI_INPLACE (AIC7880_SCSISIGI_CDI_MASK << AIC7880_SCSISIGI_CDI_SHIFT)
#define AIC7880_SCSISIGI_IOI_SHIFT                   6 /* inferred */
#define AIC7880_SCSISIGI_IOI_MASK                    0x1u
#define AIC7880_SCSISIGI_IOI_INPLACE (AIC7880_SCSISIGI_IOI_MASK << AIC7880_SCSISIGI_IOI_SHIFT)
#define AIC7880_SCSISIGI_MSGI_SHIFT                  5 /* inferred */
#define AIC7880_SCSISIGI_MSGI_MASK                   0x1u
#define AIC7880_SCSISIGI_MSGI_INPLACE (AIC7880_SCSISIGI_MSGI_MASK << AIC7880_SCSISIGI_MSGI_SHIFT)
#define AIC7880_SCSISIGI_ATNI_SHIFT                  4 /* inferred */
#define AIC7880_SCSISIGI_ATNI_MASK                   0x1u
#define AIC7880_SCSISIGI_ATNI_INPLACE (AIC7880_SCSISIGI_ATNI_MASK << AIC7880_SCSISIGI_ATNI_SHIFT)
#define AIC7880_SCSISIGI_SELI_SHIFT                  3 /* inferred */
#define AIC7880_SCSISIGI_SELI_MASK                   0x1u
#define AIC7880_SCSISIGI_SELI_INPLACE (AIC7880_SCSISIGI_SELI_MASK << AIC7880_SCSISIGI_SELI_SHIFT)
#define AIC7880_SCSISIGI_BSYI_SHIFT                  2 /* inferred */
#define AIC7880_SCSISIGI_BSYI_MASK                   0x1u
#define AIC7880_SCSISIGI_BSYI_INPLACE (AIC7880_SCSISIGI_BSYI_MASK << AIC7880_SCSISIGI_BSYI_SHIFT)
#define AIC7880_SCSISIGI_REQI_SHIFT                  1 /* inferred */
#define AIC7880_SCSISIGI_REQI_MASK                   0x1u
#define AIC7880_SCSISIGI_REQI_INPLACE (AIC7880_SCSISIGI_REQI_MASK << AIC7880_SCSISIGI_REQI_SHIFT)
#define AIC7880_SCSISIGI_ACKI_SHIFT                  0 /* inferred */
#define AIC7880_SCSISIGI_ACKI_MASK                   0x1u
#define AIC7880_SCSISIGI_ACKI_INPLACE (AIC7880_SCSISIGI_ACKI_MASK << AIC7880_SCSISIGI_ACKI_SHIFT)

/*
 * SCSI rate: the synchronous data-phase rate and the maximum REQ/ACK offset. An
 * offset of zero selects asynchronous transfer. The rates in the book's table
 * are for a 40 MHz input clock T; the clock of the O2's controller is not
 * established. Every bit resets to zero.
 */
/* scsirate: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 79, 58 (printed
 * 4-10, 3-4); sibling */
#define AIC7880_SCSIRATE_OFFSET                      0x4u /* inferred */
#define AIC7880_SCSIRATE_WIDEXFER_SHIFT              7 /* inferred */
#define AIC7880_SCSIRATE_WIDEXFER_MASK               0x1u
#define AIC7880_SCSIRATE_WIDEXFER_INPLACE (AIC7880_SCSIRATE_WIDEXFER_MASK << AIC7880_SCSIRATE_WIDEXFER_SHIFT)
#define AIC7880_SCSIRATE_SXFR_SHIFT                  4 /* inferred */
#define AIC7880_SCSIRATE_SXFR_MASK                   0x7u
#define AIC7880_SCSIRATE_SXFR_INPLACE (AIC7880_SCSIRATE_SXFR_MASK << AIC7880_SCSIRATE_SXFR_SHIFT)
#define AIC7880_SCSIRATE_SXFR_MHZ10                  0 /* inferred */
#define AIC7880_SCSIRATE_SXFR_MHZ8                   1 /* inferred */
#define AIC7880_SCSIRATE_SXFR_MHZ6_7                 2 /* inferred */
#define AIC7880_SCSIRATE_SXFR_MHZ5_7                 3 /* inferred */
#define AIC7880_SCSIRATE_SXFR_MHZ5                   4 /* inferred */
#define AIC7880_SCSIRATE_SXFR_MHZ4_4                 5 /* inferred */
#define AIC7880_SCSIRATE_SXFR_MHZ4                   6 /* inferred */
#define AIC7880_SCSIRATE_SXFR_MHZ3_6                 7 /* inferred */
#define AIC7880_SCSIRATE_SOFS_SHIFT                  0 /* inferred */
#define AIC7880_SCSIRATE_SOFS_MASK                   0xfu
#define AIC7880_SCSIRATE_SOFS_INPLACE (AIC7880_SCSIRATE_SOFS_MASK << AIC7880_SCSIRATE_SOFS_SHIFT)

/*
 * SCSI ID: the other device's ID in the upper nibble and this controller's own
 * ID in the lower nibble, for selection and reselection in either role. Reset
 * clears both nibbles.
 */
/* scsiid: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 80, 58 (printed
 * 4-11, 3-4); sibling */
#define AIC7880_SCSIID_OFFSET                        0x5u /* inferred */
#define AIC7880_SCSIID_TID_SHIFT                     4 /* inferred */
#define AIC7880_SCSIID_TID_MASK                      0xfu
#define AIC7880_SCSIID_TID_INPLACE (AIC7880_SCSIID_TID_MASK << AIC7880_SCSIID_TID_SHIFT)
#define AIC7880_SCSIID_OID_SHIFT                     0 /* inferred */
#define AIC7880_SCSIID_OID_MASK                      0xfu
#define AIC7880_SCSIID_OID_INPLACE (AIC7880_SCSIID_OID_MASK << AIC7880_SCSIID_OID_SHIFT)

/*
 * SCSI latched data, low byte: the read/write latch for automatic or manual
 * PIO. Access drives ACK (initiator) or REQ (target). In 8-bit mode only this
 * register is used. The value after reset is unknown (init xx) until the first
 * REQ/ACK in. Bit n holds data line n.
 */
/* scsidatl: rw8, reset unknown; Adaptec AIC-7870 Data Book, PDF pp. 81, 58
 * (printed 4-12, 3-4); sibling */
#define AIC7880_SCSIDATL_OFFSET                      0x6u /* inferred */

/*
 * SCSI latched data, high byte, for 16-bit transfers; write or read it before
 * SCSIDATL. The value after reset is unknown (init xx). Bit n holds data line
 * n+8.
 */
/* scsidath: rw8, reset unknown; Adaptec AIC-7870 Data Book, PDF pp. 81, 58
 * (printed 4-12, 3-4); sibling */
#define AIC7880_SCSIDATH_OFFSET                      0x7u /* inferred */

/*
 * SCSI transfer count, three byte registers at 0x08 to 0x0a, least significant
 * byte first (element n holds bits 8n+7 to 8n of the 24-bit count). In
 * initiator mode it is loaded with the number of ACKs to send, in target mode
 * the number of REQs. It counts down once per transferred byte. A load of zero
 * means a count of 16777216 when SXFRCTL1 SWRAPEN is set and zero when it is
 * clear. Reset clears it.
 */
/* stcnt: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 82, 58 (printed
 * 4-13, 3-4); sibling */
#define AIC7880_STCNT_OFFSET                         0x8u /* inferred */
#define AIC7880_STCNT_COUNT                          3
#define AIC7880_STCNT_STRIDE                         1

/*
 * SCSI status 0. Any bit may be read at any time, enabled in SIMODE0 or not; an
 * enabled set bit asserts SCSIINT, except TARGET, which is status only. The
 * write side of the same offset is CLRSINT0.
 */
/* sstat0: r8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 84, 58 (printed
 * 4-15, 3-4); sibling */
#define AIC7880_SSTAT0_OFFSET                        0xbu /* inferred */
#define AIC7880_SSTAT0_TARGET_SHIFT                  7 /* inferred */
#define AIC7880_SSTAT0_TARGET_MASK                   0x1u
#define AIC7880_SSTAT0_TARGET_INPLACE (AIC7880_SSTAT0_TARGET_MASK << AIC7880_SSTAT0_TARGET_SHIFT)
#define AIC7880_SSTAT0_SELDO_SHIFT                   6 /* inferred */
#define AIC7880_SSTAT0_SELDO_MASK                    0x1u
#define AIC7880_SSTAT0_SELDO_INPLACE (AIC7880_SSTAT0_SELDO_MASK << AIC7880_SSTAT0_SELDO_SHIFT)
#define AIC7880_SSTAT0_SELDI_SHIFT                   5 /* inferred */
#define AIC7880_SSTAT0_SELDI_MASK                    0x1u
#define AIC7880_SSTAT0_SELDI_INPLACE (AIC7880_SSTAT0_SELDI_MASK << AIC7880_SSTAT0_SELDI_SHIFT)
#define AIC7880_SSTAT0_SELINGO_SHIFT                 4 /* inferred */
#define AIC7880_SSTAT0_SELINGO_MASK                  0x1u
#define AIC7880_SSTAT0_SELINGO_INPLACE (AIC7880_SSTAT0_SELINGO_MASK << AIC7880_SSTAT0_SELINGO_SHIFT)
#define AIC7880_SSTAT0_SWRAP_SHIFT                   3 /* inferred */
#define AIC7880_SSTAT0_SWRAP_MASK                    0x1u
#define AIC7880_SSTAT0_SWRAP_INPLACE (AIC7880_SSTAT0_SWRAP_MASK << AIC7880_SSTAT0_SWRAP_SHIFT)
#define AIC7880_SSTAT0_SDONE_SHIFT                   2 /* inferred */
#define AIC7880_SSTAT0_SDONE_MASK                    0x1u
#define AIC7880_SSTAT0_SDONE_INPLACE (AIC7880_SSTAT0_SDONE_MASK << AIC7880_SSTAT0_SDONE_SHIFT)
#define AIC7880_SSTAT0_SPIORDY_SHIFT                 1 /* inferred */
#define AIC7880_SSTAT0_SPIORDY_MASK                  0x1u
#define AIC7880_SSTAT0_SPIORDY_INPLACE (AIC7880_SSTAT0_SPIORDY_MASK << AIC7880_SSTAT0_SPIORDY_SHIFT)
#define AIC7880_SSTAT0_DMADONE_SHIFT                 0 /* inferred */
#define AIC7880_SSTAT0_DMADONE_MASK                  0x1u
#define AIC7880_SSTAT0_DMADONE_INPLACE (AIC7880_SSTAT0_DMADONE_MASK << AIC7880_SSTAT0_DMADONE_SHIFT)

/*
 * SCSI status 1. All bits clear through CLRSINT1 except PHASEMIS and SCSIPERR;
 * any bit may be read at any time.
 */
/* sstat1: r8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 86, 87, 58
 * (printed 4-17, 4-18, 3-4); sibling */
#define AIC7880_SSTAT1_OFFSET                        0xcu /* inferred */
#define AIC7880_SSTAT1_SELTO_SHIFT                   7 /* inferred */
#define AIC7880_SSTAT1_SELTO_MASK                    0x1u
#define AIC7880_SSTAT1_SELTO_INPLACE (AIC7880_SSTAT1_SELTO_MASK << AIC7880_SSTAT1_SELTO_SHIFT)
#define AIC7880_SSTAT1_ATNTARG_SHIFT                 6 /* inferred */
#define AIC7880_SSTAT1_ATNTARG_MASK                  0x1u
#define AIC7880_SSTAT1_ATNTARG_INPLACE (AIC7880_SSTAT1_ATNTARG_MASK << AIC7880_SSTAT1_ATNTARG_SHIFT)
#define AIC7880_SSTAT1_SCSIRSTI_SHIFT                5 /* inferred */
#define AIC7880_SSTAT1_SCSIRSTI_MASK                 0x1u
#define AIC7880_SSTAT1_SCSIRSTI_INPLACE (AIC7880_SSTAT1_SCSIRSTI_MASK << AIC7880_SSTAT1_SCSIRSTI_SHIFT)
#define AIC7880_SSTAT1_PHASEMIS_SHIFT                4 /* inferred */
#define AIC7880_SSTAT1_PHASEMIS_MASK                 0x1u
#define AIC7880_SSTAT1_PHASEMIS_INPLACE (AIC7880_SSTAT1_PHASEMIS_MASK << AIC7880_SSTAT1_PHASEMIS_SHIFT)
#define AIC7880_SSTAT1_BUSFREE_SHIFT                 3 /* inferred */
#define AIC7880_SSTAT1_BUSFREE_MASK                  0x1u
#define AIC7880_SSTAT1_BUSFREE_INPLACE (AIC7880_SSTAT1_BUSFREE_MASK << AIC7880_SSTAT1_BUSFREE_SHIFT)
#define AIC7880_SSTAT1_SCSIPERR_SHIFT                2 /* inferred */
#define AIC7880_SSTAT1_SCSIPERR_MASK                 0x1u
#define AIC7880_SSTAT1_SCSIPERR_INPLACE (AIC7880_SSTAT1_SCSIPERR_MASK << AIC7880_SSTAT1_SCSIPERR_SHIFT)
#define AIC7880_SSTAT1_PHASECHG_SHIFT                1 /* inferred */
#define AIC7880_SSTAT1_PHASECHG_MASK                 0x1u
#define AIC7880_SSTAT1_PHASECHG_INPLACE (AIC7880_SSTAT1_PHASECHG_MASK << AIC7880_SSTAT1_PHASECHG_SHIFT)
#define AIC7880_SSTAT1_REQINIT_SHIFT                 0 /* inferred */
#define AIC7880_SSTAT1_REQINIT_MASK                  0x1u
#define AIC7880_SSTAT1_REQINIT_INPLACE (AIC7880_SSTAT1_REQINIT_MASK << AIC7880_SSTAT1_REQINIT_SHIFT)

/*
 * SCSI status 2: the state of the SCSI FIFO.
 */
/* sstat2: r8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 88, 58 (printed
 * 4-19, 3-4); sibling */
#define AIC7880_SSTAT2_OFFSET                        0xdu /* inferred */
#define AIC7880_SSTAT2_OVERRUN_SHIFT                 7 /* inferred */
#define AIC7880_SSTAT2_OVERRUN_MASK                  0x1u
#define AIC7880_SSTAT2_OVERRUN_INPLACE (AIC7880_SSTAT2_OVERRUN_MASK << AIC7880_SSTAT2_OVERRUN_SHIFT)
#define AIC7880_SSTAT2_SFCNT_SHIFT                   0 /* inferred */
#define AIC7880_SSTAT2_SFCNT_MASK                    0x1fu
#define AIC7880_SSTAT2_SFCNT_INPLACE (AIC7880_SSTAT2_SFCNT_MASK << AIC7880_SSTAT2_SFCNT_SHIFT)

/*
 * SCSI status 3: the synchronous transfer counters. Do not read it unless
 * transfers are stopped.
 */
/* sstat3: r8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 89, 58 (printed
 * 4-20, 3-4); sibling */
#define AIC7880_SSTAT3_OFFSET                        0xeu /* inferred */
#define AIC7880_SSTAT3_SCSICNT_SHIFT                 4 /* inferred */
#define AIC7880_SSTAT3_SCSICNT_MASK                  0xfu
#define AIC7880_SSTAT3_SCSICNT_INPLACE (AIC7880_SSTAT3_SCSICNT_MASK << AIC7880_SSTAT3_SCSICNT_SHIFT)
#define AIC7880_SSTAT3_OFFCNT_SHIFT                  0 /* inferred */
#define AIC7880_SSTAT3_OFFCNT_MASK                   0xfu
#define AIC7880_SSTAT3_OFFCNT_INPLACE (AIC7880_SSTAT3_OFFCNT_MASK << AIC7880_SSTAT3_OFFCNT_SHIFT)

/*
 * SCSI test control: forces test modes in the SCSI module. The table gives four
 * writable bits (size 4/4).
 */
/* scsitest: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 90, 58 (printed
 * 4-21, 3-4); sibling */
#define AIC7880_SCSITEST_OFFSET                      0xfu /* inferred */
#define AIC7880_SCSITEST_DATALOOP_SHIFT              4 /* inferred */
#define AIC7880_SCSITEST_DATALOOP_MASK               0x1u
#define AIC7880_SCSITEST_DATALOOP_INPLACE (AIC7880_SCSITEST_DATALOOP_MASK << AIC7880_SCSITEST_DATALOOP_SHIFT)
#define AIC7880_SCSITEST_RQAKCNT_SHIFT               2 /* inferred */
#define AIC7880_SCSITEST_RQAKCNT_MASK                0x1u
#define AIC7880_SCSITEST_RQAKCNT_INPLACE (AIC7880_SCSITEST_RQAKCNT_MASK << AIC7880_SCSITEST_RQAKCNT_SHIFT)
#define AIC7880_SCSITEST_CNTRTEST_SHIFT              1 /* inferred */
#define AIC7880_SCSITEST_CNTRTEST_MASK               0x1u
#define AIC7880_SCSITEST_CNTRTEST_INPLACE (AIC7880_SCSITEST_CNTRTEST_MASK << AIC7880_SCSITEST_CNTRTEST_SHIFT)
#define AIC7880_SCSITEST_CMODE_SHIFT                 0 /* inferred */
#define AIC7880_SCSITEST_CMODE_MASK                  0x1u
#define AIC7880_SCSITEST_CMODE_INPLACE (AIC7880_SCSITEST_CMODE_MASK << AIC7880_SCSITEST_CMODE_SHIFT)

/*
 * SCSI interrupt mask 0. Each set bit lets the matching SSTAT0 status assert
 * SCSIINT on IRQA#. The table gives seven writable bits (size 7/7).
 */
/* simode0: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 91, 58 (printed
 * 4-22, 3-4); sibling */
#define AIC7880_SIMODE0_OFFSET                       0x10u /* inferred */
#define AIC7880_SIMODE0_ENSELDO_SHIFT                6 /* inferred */
#define AIC7880_SIMODE0_ENSELDO_MASK                 0x1u
#define AIC7880_SIMODE0_ENSELDO_INPLACE (AIC7880_SIMODE0_ENSELDO_MASK << AIC7880_SIMODE0_ENSELDO_SHIFT)
#define AIC7880_SIMODE0_ENSELDI_SHIFT                5 /* inferred */
#define AIC7880_SIMODE0_ENSELDI_MASK                 0x1u
#define AIC7880_SIMODE0_ENSELDI_INPLACE (AIC7880_SIMODE0_ENSELDI_MASK << AIC7880_SIMODE0_ENSELDI_SHIFT)
#define AIC7880_SIMODE0_ENSELINGO_SHIFT              4 /* inferred */
#define AIC7880_SIMODE0_ENSELINGO_MASK               0x1u
#define AIC7880_SIMODE0_ENSELINGO_INPLACE (AIC7880_SIMODE0_ENSELINGO_MASK << AIC7880_SIMODE0_ENSELINGO_SHIFT)
#define AIC7880_SIMODE0_ENSWRAP_SHIFT                3 /* inferred */
#define AIC7880_SIMODE0_ENSWRAP_MASK                 0x1u
#define AIC7880_SIMODE0_ENSWRAP_INPLACE (AIC7880_SIMODE0_ENSWRAP_MASK << AIC7880_SIMODE0_ENSWRAP_SHIFT)
#define AIC7880_SIMODE0_ENSDONE_SHIFT                2 /* inferred */
#define AIC7880_SIMODE0_ENSDONE_MASK                 0x1u
#define AIC7880_SIMODE0_ENSDONE_INPLACE (AIC7880_SIMODE0_ENSDONE_MASK << AIC7880_SIMODE0_ENSDONE_SHIFT)
#define AIC7880_SIMODE0_ENSPIORDY_SHIFT              1 /* inferred */
#define AIC7880_SIMODE0_ENSPIORDY_MASK               0x1u
#define AIC7880_SIMODE0_ENSPIORDY_INPLACE (AIC7880_SIMODE0_ENSPIORDY_MASK << AIC7880_SIMODE0_ENSPIORDY_SHIFT)
#define AIC7880_SIMODE0_ENDMADONE_SHIFT              0 /* inferred */
#define AIC7880_SIMODE0_ENDMADONE_MASK               0x1u
#define AIC7880_SIMODE0_ENDMADONE_INPLACE (AIC7880_SIMODE0_ENDMADONE_MASK << AIC7880_SIMODE0_ENDMADONE_SHIFT)

/*
 * SCSI interrupt mask 1. Each set bit lets the matching SSTAT1 status assert
 * SCSIINT on IRQA#.
 */
/* simode1: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 92, 58 (printed
 * 4-23, 3-4); sibling */
#define AIC7880_SIMODE1_OFFSET                       0x11u /* inferred */
#define AIC7880_SIMODE1_ENSELTIMO_SHIFT              7 /* inferred */
#define AIC7880_SIMODE1_ENSELTIMO_MASK               0x1u
#define AIC7880_SIMODE1_ENSELTIMO_INPLACE (AIC7880_SIMODE1_ENSELTIMO_MASK << AIC7880_SIMODE1_ENSELTIMO_SHIFT)
#define AIC7880_SIMODE1_ENATNTARG_SHIFT              6 /* inferred */
#define AIC7880_SIMODE1_ENATNTARG_MASK               0x1u
#define AIC7880_SIMODE1_ENATNTARG_INPLACE (AIC7880_SIMODE1_ENATNTARG_MASK << AIC7880_SIMODE1_ENATNTARG_SHIFT)
#define AIC7880_SIMODE1_ENSCSIRST_SHIFT              5 /* inferred */
#define AIC7880_SIMODE1_ENSCSIRST_MASK               0x1u
#define AIC7880_SIMODE1_ENSCSIRST_INPLACE (AIC7880_SIMODE1_ENSCSIRST_MASK << AIC7880_SIMODE1_ENSCSIRST_SHIFT)
#define AIC7880_SIMODE1_ENPHASEMIS_SHIFT             4 /* inferred */
#define AIC7880_SIMODE1_ENPHASEMIS_MASK              0x1u
#define AIC7880_SIMODE1_ENPHASEMIS_INPLACE (AIC7880_SIMODE1_ENPHASEMIS_MASK << AIC7880_SIMODE1_ENPHASEMIS_SHIFT)
#define AIC7880_SIMODE1_ENBUSFREE_SHIFT              3 /* inferred */
#define AIC7880_SIMODE1_ENBUSFREE_MASK               0x1u
#define AIC7880_SIMODE1_ENBUSFREE_INPLACE (AIC7880_SIMODE1_ENBUSFREE_MASK << AIC7880_SIMODE1_ENBUSFREE_SHIFT)
#define AIC7880_SIMODE1_ENSCSIPERR_SHIFT             2 /* inferred */
#define AIC7880_SIMODE1_ENSCSIPERR_MASK              0x1u
#define AIC7880_SIMODE1_ENSCSIPERR_INPLACE (AIC7880_SIMODE1_ENSCSIPERR_MASK << AIC7880_SIMODE1_ENSCSIPERR_SHIFT)
#define AIC7880_SIMODE1_ENPHASECHG_SHIFT             1 /* inferred */
#define AIC7880_SIMODE1_ENPHASECHG_MASK              0x1u
#define AIC7880_SIMODE1_ENPHASECHG_INPLACE (AIC7880_SIMODE1_ENPHASECHG_MASK << AIC7880_SIMODE1_ENPHASECHG_SHIFT)
#define AIC7880_SIMODE1_ENREQINIT_SHIFT              0 /* inferred */
#define AIC7880_SIMODE1_ENREQINIT_MASK               0x1u
#define AIC7880_SIMODE1_ENREQINIT_INPLACE (AIC7880_SIMODE1_ENREQINIT_MASK << AIC7880_SIMODE1_ENREQINIT_SHIFT)

/*
 * SCSI data bus, low byte: reads the data lines directly, not latched. Bit n is
 * data line n. The value after reset is unknown (init xx).
 */
/* scsibusl: r8, reset unknown; Adaptec AIC-7870 Data Book, PDF pp. 93, 58
 * (printed 4-24, 3-4); sibling */
#define AIC7880_SCSIBUSL_OFFSET                      0x12u /* inferred */

/*
 * SCSI data bus, high byte: reads data lines 15 to 8 directly. The value after
 * reset is unknown (init xx).
 */
/* scsibush: r8, reset unknown; Adaptec AIC-7870 Data Book, PDF pp. 93, 58
 * (printed 4-24, 3-4); sibling */
#define AIC7880_SCSIBUSH_OFFSET                      0x13u /* inferred */

/*
 * SCSI-side host address, four bytes at 0x14 to 0x17, least significant byte
 * first (element n holds address bits 8n+7 to 8n). Loaded when the host address
 * at 0x88 to 0x8b is written with HADDLDSEL 0. Counts up while STCNT counts
 * down; saved by the Save Data Pointers message; cleared by reset and by
 * CLRSTCNT.
 */
/* shaddr: r8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 93, 58, 59
 * (printed 4-24, 3-4, 3-5); sibling */
#define AIC7880_SHADDR_OFFSET                        0x14u /* inferred */
#define AIC7880_SHADDR_COUNT                         4
#define AIC7880_SHADDR_STRIDE                        1

/*
 * Selection time-out timer and SCAM timer monitor. The description and the
 * table call it read-only (7 bits); the bit summary and the box title print
 * R/W.
 */
/* seltimer: r8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 94, 59, 65
 * (printed 4-25, 3-5, 3-11); sibling */
#define AIC7880_SELTIMER_OFFSET                      0x18u /* inferred */
#define AIC7880_SELTIMER_CLKOUT_SHIFT                7 /* inferred */
#define AIC7880_SELTIMER_CLKOUT_MASK                 0x1u
#define AIC7880_SELTIMER_CLKOUT_INPLACE (AIC7880_SELTIMER_CLKOUT_MASK << AIC7880_SELTIMER_CLKOUT_SHIFT)
#define AIC7880_SELTIMER_STAGE6_SHIFT                5 /* inferred */
#define AIC7880_SELTIMER_STAGE6_MASK                 0x1u
#define AIC7880_SELTIMER_STAGE6_INPLACE (AIC7880_SELTIMER_STAGE6_MASK << AIC7880_SELTIMER_STAGE6_SHIFT)
#define AIC7880_SELTIMER_STAGE5_SHIFT                4 /* inferred */
#define AIC7880_SELTIMER_STAGE5_MASK                 0x1u
#define AIC7880_SELTIMER_STAGE5_INPLACE (AIC7880_SELTIMER_STAGE5_MASK << AIC7880_SELTIMER_STAGE5_SHIFT)
#define AIC7880_SELTIMER_STAGE4_SHIFT                3 /* inferred */
#define AIC7880_SELTIMER_STAGE4_MASK                 0x1u
#define AIC7880_SELTIMER_STAGE4_INPLACE (AIC7880_SELTIMER_STAGE4_MASK << AIC7880_SELTIMER_STAGE4_SHIFT)
#define AIC7880_SELTIMER_STAGE3_SHIFT                2 /* inferred */
#define AIC7880_SELTIMER_STAGE3_MASK                 0x1u
#define AIC7880_SELTIMER_STAGE3_INPLACE (AIC7880_SELTIMER_STAGE3_MASK << AIC7880_SELTIMER_STAGE3_SHIFT)
#define AIC7880_SELTIMER_STAGE2_SHIFT                1 /* inferred */
#define AIC7880_SELTIMER_STAGE2_MASK                 0x1u
#define AIC7880_SELTIMER_STAGE2_INPLACE (AIC7880_SELTIMER_STAGE2_MASK << AIC7880_SELTIMER_STAGE2_SHIFT)
#define AIC7880_SELTIMER_STAGE1_SHIFT                0 /* inferred */
#define AIC7880_SELTIMER_STAGE1_MASK                 0x1u
#define AIC7880_SELTIMER_STAGE1_INPLACE (AIC7880_SELTIMER_STAGE1_MASK << AIC7880_SELTIMER_STAGE1_SHIFT)

/*
 * Selection and reselection ID. Holds the ID of the device that selected or
 * reselected this controller on the last such phase. Bits 2:0 read zero.
 */
/* selid: r8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 95, 59 (printed
 * 4-26, 3-5); sibling */
#define AIC7880_SELID_OFFSET                         0x19u /* inferred */
#define AIC7880_SELID_SELID_SHIFT                    4 /* inferred */
#define AIC7880_SELID_SELID_MASK                     0xfu
#define AIC7880_SELID_SELID_INPLACE (AIC7880_SELID_SELID_MASK << AIC7880_SELID_SELID_SHIFT)
#define AIC7880_SELID_ONEBIT_SHIFT                   3 /* inferred */
#define AIC7880_SELID_ONEBIT_MASK                    0x1u
#define AIC7880_SELID_ONEBIT_INPLACE (AIC7880_SELID_ONEBIT_MASK << AIC7880_SELID_ONEBIT_SHIFT)

/*
 * Sleep control. The sequencer sets SLP bits to sleep until a chosen status
 * wakes it; the host disables sleeping with SLEEPDIS. SLP bits clear when the
 * awaited status occurs and on any host write to HCNTRL.
 */
/* sleepctl: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 152, 61, 69
 * (printed 4-83, 3-7, 3-15); sibling */
#define AIC7880_SLEEPCTL_OFFSET                      0x1cu /* inferred */
#define AIC7880_SLEEPCTL_SLEEPDIS_SHIFT              7 /* inferred */
#define AIC7880_SLEEPCTL_SLEEPDIS_MASK               0x1u
#define AIC7880_SLEEPCTL_SLEEPDIS_INPLACE (AIC7880_SLEEPCTL_SLEEPDIS_MASK << AIC7880_SLEEPCTL_SLEEPDIS_SHIFT)
#define AIC7880_SLEEPCTL_SLP1_SHIFT                  1 /* inferred */
#define AIC7880_SLEEPCTL_SLP1_MASK                   0x1u
#define AIC7880_SLEEPCTL_SLP1_INPLACE (AIC7880_SLEEPCTL_SLP1_MASK << AIC7880_SLEEPCTL_SLP1_SHIFT)
#define AIC7880_SLEEPCTL_SLP0_SHIFT                  0 /* inferred */
#define AIC7880_SLEEPCTL_SLP0_MASK                   0x1u
#define AIC7880_SLEEPCTL_SLP0_INPLACE (AIC7880_SLEEPCTL_SLP0_MASK << AIC7880_SLEEPCTL_SLP0_SHIFT)

/*
 * Board control: reads and writes external board logic on the memory port, only
 * while SEECTL SEEMS is set and EXTARBACK# is asserted. The table gives eight
 * read bits and six write bits (size 8/6). BRDSTB and BRDCS drive their pins
 * inverted.
 */
/* brdctl: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 163, 63, 69
 * (printed 4-94, 3-9, 3-15); sibling */
#define AIC7880_BRDCTL_OFFSET                        0x1du /* inferred */
#define AIC7880_BRDCTL_BRDDAT_SHIFT                  5 /* inferred */
#define AIC7880_BRDCTL_BRDDAT_MASK                   0x7u
#define AIC7880_BRDCTL_BRDDAT_INPLACE (AIC7880_BRDCTL_BRDDAT_MASK << AIC7880_BRDCTL_BRDDAT_SHIFT)
#define AIC7880_BRDCTL_BRDSTB_SHIFT                  4 /* inferred */
#define AIC7880_BRDCTL_BRDSTB_MASK                   0x1u
#define AIC7880_BRDCTL_BRDSTB_INPLACE (AIC7880_BRDCTL_BRDSTB_MASK << AIC7880_BRDCTL_BRDSTB_SHIFT)
#define AIC7880_BRDCTL_BRDCS_SHIFT                   3 /* inferred */
#define AIC7880_BRDCTL_BRDCS_MASK                    0x1u
#define AIC7880_BRDCTL_BRDCS_INPLACE (AIC7880_BRDCTL_BRDCS_MASK << AIC7880_BRDCTL_BRDCS_SHIFT)
#define AIC7880_BRDCTL_BRDRW_SHIFT                   2 /* inferred */
#define AIC7880_BRDCTL_BRDRW_MASK                    0x1u
#define AIC7880_BRDCTL_BRDRW_INPLACE (AIC7880_BRDCTL_BRDRW_MASK << AIC7880_BRDCTL_BRDRW_SHIFT)
#define AIC7880_BRDCTL_BRDCTL_SHIFT                  0 /* inferred */
#define AIC7880_BRDCTL_BRDCTL_MASK                   0x3u
#define AIC7880_BRDCTL_BRDCTL_INPLACE (AIC7880_BRDCTL_BRDCTL_MASK << AIC7880_BRDCTL_BRDCTL_SHIFT)

/*
 * Serial EEPROM control on the memory port. The reset value depends on the
 * EXTARBACK# and EXTARBREQ# pins and is not a fixed value. The table gives
 * eight read bits and four write bits (size 8/4). SEERDY doubles as an 800 ns
 * timer after each write.
 */
/* seectl: rw8, reset unknown; Adaptec AIC-7870 Data Book, PDF pp. 161, 162, 63
 * (printed 4-92, 4-93, 3-9); sibling */
#define AIC7880_SEECTL_OFFSET                        0x1eu /* inferred */
#define AIC7880_SEECTL_EXTARBACK_SHIFT               7 /* inferred */
#define AIC7880_SEECTL_EXTARBACK_MASK                0x1u
#define AIC7880_SEECTL_EXTARBACK_INPLACE (AIC7880_SEECTL_EXTARBACK_MASK << AIC7880_SEECTL_EXTARBACK_SHIFT)
#define AIC7880_SEECTL_EXTARBREQ_SHIFT               6 /* inferred */
#define AIC7880_SEECTL_EXTARBREQ_MASK                0x1u
#define AIC7880_SEECTL_EXTARBREQ_INPLACE (AIC7880_SEECTL_EXTARBREQ_MASK << AIC7880_SEECTL_EXTARBREQ_SHIFT)
#define AIC7880_SEECTL_SEEMS_SHIFT                   5 /* inferred */
#define AIC7880_SEECTL_SEEMS_MASK                    0x1u
#define AIC7880_SEECTL_SEEMS_INPLACE (AIC7880_SEECTL_SEEMS_MASK << AIC7880_SEECTL_SEEMS_SHIFT)
#define AIC7880_SEECTL_SEERDY_SHIFT                  4 /* inferred */
#define AIC7880_SEECTL_SEERDY_MASK                   0x1u
#define AIC7880_SEECTL_SEERDY_INPLACE (AIC7880_SEECTL_SEERDY_MASK << AIC7880_SEECTL_SEERDY_SHIFT)
#define AIC7880_SEECTL_SEECS_SHIFT                   3 /* inferred */
#define AIC7880_SEECTL_SEECS_MASK                    0x1u
#define AIC7880_SEECTL_SEECS_INPLACE (AIC7880_SEECTL_SEECS_MASK << AIC7880_SEECTL_SEECS_SHIFT)
#define AIC7880_SEECTL_SEECK_SHIFT                   2 /* inferred */
#define AIC7880_SEECTL_SEECK_MASK                    0x1u
#define AIC7880_SEECTL_SEECK_INPLACE (AIC7880_SEECTL_SEECK_MASK << AIC7880_SEECTL_SEECK_SHIFT)
#define AIC7880_SEECTL_SEEDO_SHIFT                   1 /* inferred */
#define AIC7880_SEECTL_SEEDO_MASK                    0x1u
#define AIC7880_SEECTL_SEEDO_INPLACE (AIC7880_SEECTL_SEEDO_MASK << AIC7880_SEECTL_SEEDO_SHIFT)
#define AIC7880_SEECTL_SEEDI_SHIFT                   0 /* inferred */
#define AIC7880_SEECTL_SEEDI_MASK                    0x1u
#define AIC7880_SEECTL_SEEDI_INPLACE (AIC7880_SEECTL_SEEDI_MASK << AIC7880_SEECTL_SEEDI_SHIFT)

/*
 * SCSI block control: the diagnostic LED, auto flush and wide selection. Bits 7
 * and 6 reset to one and bit 5 to zero; SELWIDE follows the WIDEPS# input at
 * reset, so the reset value of the register depends on the board and is not
 * recorded here. The table gives four writable bits (size 4/4).
 */
/* sblkctl: rw8, reset unknown; Adaptec AIC-7870 Data Book, PDF pp. 96, 97, 59
 * (printed 4-27, 4-28, 3-5); sibling */
#define AIC7880_SBLKCTL_OFFSET                       0x1fu /* inferred */
#define AIC7880_SBLKCTL_DIAGLEDEN_SHIFT              7 /* inferred */
#define AIC7880_SBLKCTL_DIAGLEDEN_MASK               0x1u
#define AIC7880_SBLKCTL_DIAGLEDEN_INPLACE (AIC7880_SBLKCTL_DIAGLEDEN_MASK << AIC7880_SBLKCTL_DIAGLEDEN_SHIFT)
#define AIC7880_SBLKCTL_DIAGLEDON_SHIFT              6 /* inferred */
#define AIC7880_SBLKCTL_DIAGLEDON_MASK               0x1u
#define AIC7880_SBLKCTL_DIAGLEDON_INPLACE (AIC7880_SBLKCTL_DIAGLEDON_MASK << AIC7880_SBLKCTL_DIAGLEDON_SHIFT)
#define AIC7880_SBLKCTL_AUTOFLUSHDIS_SHIFT           5 /* inferred */
#define AIC7880_SBLKCTL_AUTOFLUSHDIS_MASK            0x1u
#define AIC7880_SBLKCTL_AUTOFLUSHDIS_INPLACE (AIC7880_SBLKCTL_AUTOFLUSHDIS_MASK << AIC7880_SBLKCTL_AUTOFLUSHDIS_SHIFT)
#define AIC7880_SBLKCTL_SELBUSB_SHIFT                3 /* inferred */
#define AIC7880_SBLKCTL_SELBUSB_MASK                 0x1u
#define AIC7880_SBLKCTL_SELBUSB_INPLACE (AIC7880_SBLKCTL_SELBUSB_MASK << AIC7880_SBLKCTL_SELBUSB_SHIFT)
#define AIC7880_SBLKCTL_SELWIDE_SHIFT                1 /* inferred */
#define AIC7880_SBLKCTL_SELWIDE_MASK                 0x1u
#define AIC7880_SBLKCTL_SELWIDE_INPLACE (AIC7880_SBLKCTL_SELWIDE_MASK << AIC7880_SBLKCTL_SELWIDE_SHIFT)

/*
 * Scratch RAM, 64 dual-ported bytes at 0x20 to 0x5f. The sequencer may
 * read-modify-write in one access; the host does a read or a write per access.
 * Byte odd parity is stored and checked when DSCOMMAND MPARCKEN is set, and
 * every used location must be written after power-up to set its parity. The
 * contents are firmware convention, not chip registers.
 */
/* scratch: rw8, reset unknown; Adaptec AIC-7870 Data Book, PDF pp. 59, 128
 * (printed 3-5, 4-59); sibling */
#define AIC7880_SCRATCH_OFFSET                       0x20u /* inferred */
#define AIC7880_SCRATCH_COUNT                        64
#define AIC7880_SCRATCH_STRIDE                       1

/*
 * Sequencer control: error detection and clock mode. Resets to 0x90, PERRORDIS
 * and FASTMODE set.
 */
/* seqctl: rw8, reset 0x90; Adaptec AIC-7870 Data Book, PDF pp. 98, 60 (printed
 * 4-29, 3-6); sibling */
#define AIC7880_SEQCTL_OFFSET                        0x60u /* inferred */
#define AIC7880_SEQCTL_PERRORDIS_SHIFT               7 /* inferred */
#define AIC7880_SEQCTL_PERRORDIS_MASK                0x1u
#define AIC7880_SEQCTL_PERRORDIS_INPLACE (AIC7880_SEQCTL_PERRORDIS_MASK << AIC7880_SEQCTL_PERRORDIS_SHIFT)
#define AIC7880_SEQCTL_PAUSEDIS_SHIFT                6 /* inferred */
#define AIC7880_SEQCTL_PAUSEDIS_MASK                 0x1u
#define AIC7880_SEQCTL_PAUSEDIS_INPLACE (AIC7880_SEQCTL_PAUSEDIS_MASK << AIC7880_SEQCTL_PAUSEDIS_SHIFT)
#define AIC7880_SEQCTL_FAILDIS_SHIFT                 5 /* inferred */
#define AIC7880_SEQCTL_FAILDIS_MASK                  0x1u
#define AIC7880_SEQCTL_FAILDIS_INPLACE (AIC7880_SEQCTL_FAILDIS_MASK << AIC7880_SEQCTL_FAILDIS_SHIFT)
#define AIC7880_SEQCTL_FASTMODE_SHIFT                4 /* inferred */
#define AIC7880_SEQCTL_FASTMODE_MASK                 0x1u
#define AIC7880_SEQCTL_FASTMODE_INPLACE (AIC7880_SEQCTL_FASTMODE_MASK << AIC7880_SEQCTL_FASTMODE_SHIFT)
#define AIC7880_SEQCTL_BRKADRINTEN_SHIFT             3 /* inferred */
#define AIC7880_SEQCTL_BRKADRINTEN_MASK              0x1u
#define AIC7880_SEQCTL_BRKADRINTEN_INPLACE (AIC7880_SEQCTL_BRKADRINTEN_MASK << AIC7880_SEQCTL_BRKADRINTEN_SHIFT)
#define AIC7880_SEQCTL_STEP_SHIFT                    2 /* inferred */
#define AIC7880_SEQCTL_STEP_MASK                     0x1u
#define AIC7880_SEQCTL_STEP_INPLACE (AIC7880_SEQCTL_STEP_MASK << AIC7880_SEQCTL_STEP_SHIFT)
#define AIC7880_SEQCTL_SEQRESET_SHIFT                1 /* inferred */
#define AIC7880_SEQCTL_SEQRESET_MASK                 0x1u
#define AIC7880_SEQCTL_SEQRESET_INPLACE (AIC7880_SEQCTL_SEQRESET_MASK << AIC7880_SEQCTL_SEQRESET_SHIFT)
#define AIC7880_SEQCTL_LOADRAM_SHIFT                 0 /* inferred */
#define AIC7880_SEQCTL_LOADRAM_MASK                  0x1u
#define AIC7880_SEQCTL_LOADRAM_INPLACE (AIC7880_SEQCTL_LOADRAM_MASK << AIC7880_SEQCTL_LOADRAM_SHIFT)

/*
 * Sequencer RAM data port: one byte at the address SEQADDR selects. A program
 * is loaded by writing the start address to SEQADDR then a stream of bytes,
 * least significant byte of each word first; the address increments after every
 * fourth byte and the byte index clears when SEQADDR is written. The
 * instruction RAM is 512 words (see the parameter unit). The value after reset
 * is unknown (init xx).
 */
/* seqram: rw8, reset unknown; Adaptec AIC-7870 Data Book, PDF pp. 99, 60
 * (printed 4-30, 3-6); sibling */
#define AIC7880_SEQRAM_OFFSET                        0x61u /* inferred */

/*
 * Sequencer RAM address, low byte: the address that executes on the next clock
 * edge; also the load start address. Cleared by RST# and CHIPRST.
 */
/* seqaddr0: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 99, 60 (printed
 * 4-30, 3-6); sibling */
#define AIC7880_SEQADDR0_OFFSET                      0x62u /* inferred */

/*
 * Sequencer RAM address, high bit. The table gives one bit (size 1/1).
 */
/* seqaddr1: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 99, 60 (printed
 * 4-30, 3-6); sibling */
#define AIC7880_SEQADDR1_OFFSET                      0x63u /* inferred */
#define AIC7880_SEQADDR1_SEQADDR8_SHIFT              0 /* inferred */
#define AIC7880_SEQADDR1_SEQADDR8_MASK               0x1u
#define AIC7880_SEQADDR1_SEQADDR8_INPLACE (AIC7880_SEQADDR1_SEQADDR8_MASK << AIC7880_SEQADDR1_SEQADDR8_SHIFT)

/*
 * Accumulator: the sequencer's temporary register for arithmetic and logic.
 * Cleared by reset.
 */
/* accum: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 100, 60 (printed
 * 4-31, 3-6); sibling */
#define AIC7880_ACCUM_OFFSET                         0x64u /* inferred */

/*
 * Source index: temporary register or indirect address of the source operand.
 * Cleared by reset.
 */
/* sindex: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 100, 60 (printed
 * 4-31, 3-6); sibling */
#define AIC7880_SINDEX_OFFSET                        0x65u /* inferred */

/*
 * Destination index: temporary register or indirect address of the destination
 * operand. Cleared by reset.
 */
/* dindex: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 101, 60 (printed
 * 4-32, 3-6); sibling */
#define AIC7880_DINDEX_OFFSET                        0x66u /* inferred */

/*
 * Break address, low byte: the diagnostic breakpoint compare value. Cleared by
 * RST# and CHIPRST.
 */
/* brkaddr0: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 101, 60
 * (printed 4-32, 3-6); sibling */
#define AIC7880_BRKADDR0_OFFSET                      0x67u /* inferred */

/*
 * Break address, high bit, and the breakpoint disable. Resets to 0x80:
 * breakpoints disabled. The table gives two bits (size 2/2).
 */
/* brkaddr1: rw8, reset 0x80; Adaptec AIC-7870 Data Book, PDF pp. 102, 60
 * (printed 4-33, 3-6); sibling */
#define AIC7880_BRKADDR1_OFFSET                      0x68u /* inferred */
#define AIC7880_BRKADDR1_BRKDIS_SHIFT                7 /* inferred */
#define AIC7880_BRKADDR1_BRKDIS_MASK                 0x1u
#define AIC7880_BRKADDR1_BRKDIS_INPLACE (AIC7880_BRKADDR1_BRKDIS_MASK << AIC7880_BRKADDR1_BRKDIS_SHIFT)
#define AIC7880_BRKADDR1_BRKADDR8_SHIFT              0 /* inferred */
#define AIC7880_BRKADDR1_BRKADDR8_MASK               0x1u
#define AIC7880_BRKADDR1_BRKADDR8_INPLACE (AIC7880_BRKADDR1_BRKADDR8_MASK << AIC7880_BRKADDR1_BRKADDR8_SHIFT)

/*
 * All ones: a source port that reads 0xff, for logical and arithmetic
 * functions.
 */
/* allones: r8, reset 0xff; Adaptec AIC-7870 Data Book, PDF pp. 102, 60 (printed
 * 4-33, 3-6); sibling */
#define AIC7880_ALLONES_OFFSET                       0x69u /* inferred */

/*
 * All zeros: a source port that reads 0x00, for logical and arithmetic
 * functions. The write side of the same offset is NONE.
 */
/* allzeros: r8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 102, 60 (printed
 * 4-33, 3-6); sibling */
#define AIC7880_ALLZEROS_OFFSET                      0x6au /* inferred */

/*
 * Flags: the sequencer's zero and carry flags. Bits 7:2 read zero.
 */
/* flags: r8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 103, 60 (printed
 * 4-34, 3-6); sibling */
#define AIC7880_FLAGS_OFFSET                         0x6bu /* inferred */
#define AIC7880_FLAGS_ZERO_SHIFT                     1 /* inferred */
#define AIC7880_FLAGS_ZERO_MASK                      0x1u
#define AIC7880_FLAGS_ZERO_INPLACE (AIC7880_FLAGS_ZERO_MASK << AIC7880_FLAGS_ZERO_SHIFT)
#define AIC7880_FLAGS_CARRY_SHIFT                    0 /* inferred */
#define AIC7880_FLAGS_CARRY_MASK                     0x1u
#define AIC7880_FLAGS_CARRY_INPLACE (AIC7880_FLAGS_CARRY_MASK << AIC7880_FLAGS_CARRY_SHIFT)

/*
 * Source index indirect: a read returns the byte at the address in SINDEX, then
 * increments SINDEX. Usable only by the sequencer, not by the host.
 */
/* sindir: r8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 103, 60 (printed
 * 4-34, 3-6); sibling */
#define AIC7880_SINDIR_OFFSET                        0x6cu /* inferred */

/*
 * Function 1: a write supplies a three-bit value in bits 6:4, and a read
 * returns that value decoded into one bit position of eight (value n sets bit
 * n). Lets sequencer code test or build a single bit in one instruction. The
 * table gives three bits (size 3/3) and no reset value (init xx).
 */
/* function1: rw8, reset unknown; Adaptec AIC-7870 Data Book, PDF pp. 104, 60
 * (printed 4-35, 3-6); sibling */
#define AIC7880_FUNCTION1_OFFSET                     0x6eu /* inferred */
#define AIC7880_FUNCTION1_FUN1DAT_SHIFT              4 /* inferred */
#define AIC7880_FUNCTION1_FUN1DAT_MASK               0x7u
#define AIC7880_FUNCTION1_FUN1DAT_INPLACE (AIC7880_FUNCTION1_FUN1DAT_MASK << AIC7880_FUNCTION1_FUN1DAT_SHIFT)

/*
 * Stack: the sequencer's return stack read one byte per access, low byte then
 * high byte of each entry, newest entry first. Four entries: eight reads
 * restore the read pointer, which advances after each high-byte read. Reads
 * zero after reset.
 */
/* stack: r8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 105, 60 (printed
 * 4-36, 3-6); sibling */
#define AIC7880_STACK_OFFSET                         0x6fu /* inferred */

/*
 * Device-space vendor ID, low byte: the PCI vendor ID 0x9004 read without
 * pausing the sequencer, once I/O or memory decode is enabled.
 */
/* dsvendid0: r8, reset 0x4; Adaptec AIC-7870 Data Book, PDF pp. 131, 61
 * (printed 4-62, 3-7); sibling */
#define AIC7880_DSVENDID0_OFFSET                     0x80u /* inferred */

/*
 * Device-space vendor ID, high byte.
 */
/* dsvendid1: r8, reset 0x90; Adaptec AIC-7870 Data Book, PDF pp. 131, 61
 * (printed 4-62, 3-7); sibling */
#define AIC7880_DSVENDID1_OFFSET                     0x81u /* inferred */

/*
 * Device-space device ID, low byte: 0x78 in every product code in the sources.
 */
/* dsdevid0: r8, reset 0x78; Adaptec AIC-7870 Data Book, PDF pp. 132, 61
 * (printed 4-63, 3-7); sibling */
#define AIC7880_DSDEVID0_OFFSET                      0x82u /* inferred */

/*
 * Device-space device ID, high byte. The AIC-7870 book gives 0x70 and says the
 * value may be changed by a metal change or loaded after reset from the IDDAT
 * pin. The public Linux driver and the shipped IRIX driver bind the AIC-7880 to
 * device ID 0x8078, so 0x80 is recorded here.
 */
/* dsdevid1: r8, reset 0x80; Adaptec AIC-7870 Data Book, PDF pp. 132, 61
 * (printed 4-63, 3-7); sibling */
#define AIC7880_DSDEVID1_OFFSET                      0x83u /* inferred */

/*
 * Device-space command. Bits 3:0 are a read-only view of the PCI configuration
 * COMMAND bits; bits 7:4 are read/write. The table gives eight read bits and
 * four write bits (size 8/4). The public Linux register file names the same
 * offset DSCOMMAND0.
 */
/* dscommand: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 133, 134, 61
 * (printed 4-64, 4-65, 3-7); sibling */
#define AIC7880_DSCOMMAND_OFFSET                     0x84u /* inferred */
#define AIC7880_DSCOMMAND_CACHETHEN_SHIFT            7 /* inferred */
#define AIC7880_DSCOMMAND_CACHETHEN_MASK             0x1u
#define AIC7880_DSCOMMAND_CACHETHEN_INPLACE (AIC7880_DSCOMMAND_CACHETHEN_MASK << AIC7880_DSCOMMAND_CACHETHEN_SHIFT)
#define AIC7880_DSCOMMAND_DPARCKEN_SHIFT             6 /* inferred */
#define AIC7880_DSCOMMAND_DPARCKEN_MASK              0x1u
#define AIC7880_DSCOMMAND_DPARCKEN_INPLACE (AIC7880_DSCOMMAND_DPARCKEN_MASK << AIC7880_DSCOMMAND_DPARCKEN_SHIFT)
#define AIC7880_DSCOMMAND_MPARCKEN_SHIFT             5 /* inferred */
#define AIC7880_DSCOMMAND_MPARCKEN_MASK              0x1u
#define AIC7880_DSCOMMAND_MPARCKEN_INPLACE (AIC7880_DSCOMMAND_MPARCKEN_MASK << AIC7880_DSCOMMAND_MPARCKEN_SHIFT)
#define AIC7880_DSCOMMAND_EXTREQLCK_SHIFT            4 /* inferred */
#define AIC7880_DSCOMMAND_EXTREQLCK_MASK             0x1u
#define AIC7880_DSCOMMAND_EXTREQLCK_INPLACE (AIC7880_DSCOMMAND_EXTREQLCK_MASK << AIC7880_DSCOMMAND_EXTREQLCK_SHIFT)
#define AIC7880_DSCOMMAND_DSSERRESPEN_SHIFT          3 /* inferred */
#define AIC7880_DSCOMMAND_DSSERRESPEN_MASK           0x1u
#define AIC7880_DSCOMMAND_DSSERRESPEN_INPLACE (AIC7880_DSCOMMAND_DSSERRESPEN_MASK << AIC7880_DSCOMMAND_DSSERRESPEN_SHIFT)
#define AIC7880_DSCOMMAND_DSPERRESPEN_SHIFT          2 /* inferred */
#define AIC7880_DSCOMMAND_DSPERRESPEN_MASK           0x1u
#define AIC7880_DSCOMMAND_DSPERRESPEN_INPLACE (AIC7880_DSCOMMAND_DSPERRESPEN_MASK << AIC7880_DSCOMMAND_DSPERRESPEN_SHIFT)
#define AIC7880_DSCOMMAND_DSMWRICEN_SHIFT            1 /* inferred */
#define AIC7880_DSCOMMAND_DSMWRICEN_MASK             0x1u
#define AIC7880_DSCOMMAND_DSMWRICEN_INPLACE (AIC7880_DSCOMMAND_DSMWRICEN_MASK << AIC7880_DSCOMMAND_DSMWRICEN_SHIFT)
#define AIC7880_DSCOMMAND_DSMASTEREN_SHIFT           0 /* inferred */
#define AIC7880_DSCOMMAND_DSMASTEREN_MASK            0x1u
#define AIC7880_DSCOMMAND_DSMASTEREN_INPLACE (AIC7880_DSCOMMAND_DSMASTEREN_MASK << AIC7880_DSCOMMAND_DSMASTEREN_SHIFT)

/*
 * Device-space latency timer: a read-only view of the configuration latency
 * timer, plus the host address page select HADDLDSEL in the two low bits. A
 * write affects only HADDLDSEL. The register table prints it read-only; the bit
 * summary and the description make HADDLDSEL read/write. The public Linux
 * register file names the same offset DSCOMMAND1.
 */
/* dslattime: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 135, 61, 68
 * (printed 4-66, 3-7, 3-14); sibling */
#define AIC7880_DSLATTIME_OFFSET                     0x85u /* inferred */
#define AIC7880_DSLATTIME_DSLATT_SHIFT               2 /* inferred */
#define AIC7880_DSLATTIME_DSLATT_MASK                0x3fu
#define AIC7880_DSLATTIME_DSLATT_INPLACE (AIC7880_DSLATTIME_DSLATT_MASK << AIC7880_DSLATTIME_DSLATT_SHIFT)
#define AIC7880_DSLATTIME_HADDLDSEL_SHIFT            0 /* inferred */
#define AIC7880_DSLATTIME_HADDLDSEL_MASK             0x3u
#define AIC7880_DSLATTIME_HADDLDSEL_INPLACE (AIC7880_DSLATTIME_HADDLDSEL_MASK << AIC7880_DSLATTIME_HADDLDSEL_SHIFT)
#define AIC7880_DSLATTIME_HADDLDSEL_LOW              0 /* inferred */
#define AIC7880_DSLATTIME_HADDLDSEL_HIGH             1 /* inferred */

/*
 * Data FIFO threshold select, with a read-only view of six PCI status bits.
 * Power-on reset forces the threshold select to zero. Writes change only bits 7
 * and 6. The public Linux register file uses the offset for other registers on
 * other chips.
 */
/* dspcistatus: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 136, 61
 * (printed 4-67, 3-7); sibling */
#define AIC7880_DSPCISTATUS_OFFSET                   0x86u /* inferred */
#define AIC7880_DSPCISTATUS_DFTHRSH_SHIFT            6 /* inferred */
#define AIC7880_DSPCISTATUS_DFTHRSH_MASK             0x3u
#define AIC7880_DSPCISTATUS_DFTHRSH_INPLACE (AIC7880_DSPCISTATUS_DFTHRSH_MASK << AIC7880_DSPCISTATUS_DFTHRSH_SHIFT)
#define AIC7880_DSPCISTATUS_DFTHRSH_BYTES16          0 /* inferred */
#define AIC7880_DSPCISTATUS_DFTHRSH_PCT50            1 /* inferred */
#define AIC7880_DSPCISTATUS_DFTHRSH_PCT75            2 /* inferred */
#define AIC7880_DSPCISTATUS_DFTHRSH_PCT100           3 /* inferred */
#define AIC7880_DSPCISTATUS_DSDPR_SHIFT              5 /* inferred */
#define AIC7880_DSPCISTATUS_DSDPR_MASK               0x1u
#define AIC7880_DSPCISTATUS_DSDPR_INPLACE (AIC7880_DSPCISTATUS_DSDPR_MASK << AIC7880_DSPCISTATUS_DSDPR_SHIFT)
#define AIC7880_DSPCISTATUS_DSDPE_SHIFT              4 /* inferred */
#define AIC7880_DSPCISTATUS_DSDPE_MASK               0x1u
#define AIC7880_DSPCISTATUS_DSDPE_INPLACE (AIC7880_DSPCISTATUS_DSDPE_MASK << AIC7880_DSPCISTATUS_DSDPE_SHIFT)
#define AIC7880_DSPCISTATUS_DSSSE_SHIFT              3 /* inferred */
#define AIC7880_DSPCISTATUS_DSSSE_MASK               0x1u
#define AIC7880_DSPCISTATUS_DSSSE_INPLACE (AIC7880_DSPCISTATUS_DSSSE_MASK << AIC7880_DSPCISTATUS_DSSSE_SHIFT)
#define AIC7880_DSPCISTATUS_DSRMA_SHIFT              2 /* inferred */
#define AIC7880_DSPCISTATUS_DSRMA_MASK               0x1u
#define AIC7880_DSPCISTATUS_DSRMA_INPLACE (AIC7880_DSPCISTATUS_DSRMA_MASK << AIC7880_DSPCISTATUS_DSRMA_SHIFT)
#define AIC7880_DSPCISTATUS_DSRTA_SHIFT              1 /* inferred */
#define AIC7880_DSPCISTATUS_DSRTA_MASK               0x1u
#define AIC7880_DSPCISTATUS_DSRTA_INPLACE (AIC7880_DSPCISTATUS_DSRTA_MASK << AIC7880_DSPCISTATUS_DSRTA_SHIFT)
#define AIC7880_DSPCISTATUS_DSSTA_SHIFT              0 /* inferred */
#define AIC7880_DSPCISTATUS_DSSTA_MASK               0x1u
#define AIC7880_DSPCISTATUS_DSSTA_INPLACE (AIC7880_DSPCISTATUS_DSSTA_MASK << AIC7880_DSPCISTATUS_DSSTA_SHIFT)

/*
 * Host control. RST# or a CHIPRST write sets it to 0x05: the sequencer is
 * requested paused and chip reset is acknowledged. A write that changes PAUSE
 * is not complete until a read returns the written value. A write to HCNTRL
 * clears the SLP bits in SLEEPCTL. The table gives seven bits (size 7/7).
 */
/* hcntrl: rw8, reset 0x5; Adaptec AIC-7870 Data Book, PDF pp. 137, 138, 61
 * (printed 4-68, 4-69, 3-7); sibling */
#define AIC7880_HCNTRL_OFFSET                        0x87u /* inferred */
#define AIC7880_HCNTRL_POWRDN_SHIFT                  6 /* inferred */
#define AIC7880_HCNTRL_POWRDN_MASK                   0x1u
#define AIC7880_HCNTRL_POWRDN_INPLACE (AIC7880_HCNTRL_POWRDN_MASK << AIC7880_HCNTRL_POWRDN_SHIFT)
#define AIC7880_HCNTRL_SWINT_SHIFT                   4 /* inferred */
#define AIC7880_HCNTRL_SWINT_MASK                    0x1u
#define AIC7880_HCNTRL_SWINT_INPLACE (AIC7880_HCNTRL_SWINT_MASK << AIC7880_HCNTRL_SWINT_SHIFT)
#define AIC7880_HCNTRL_HCNTRL3_SHIFT                 3 /* inferred */
#define AIC7880_HCNTRL_HCNTRL3_MASK                  0x1u
#define AIC7880_HCNTRL_HCNTRL3_INPLACE (AIC7880_HCNTRL_HCNTRL3_MASK << AIC7880_HCNTRL_HCNTRL3_SHIFT)
#define AIC7880_HCNTRL_PAUSE_SHIFT                   2 /* inferred */
#define AIC7880_HCNTRL_PAUSE_MASK                    0x1u
#define AIC7880_HCNTRL_PAUSE_INPLACE (AIC7880_HCNTRL_PAUSE_MASK << AIC7880_HCNTRL_PAUSE_SHIFT)
#define AIC7880_HCNTRL_INTEN_SHIFT                   1 /* inferred */
#define AIC7880_HCNTRL_INTEN_MASK                    0x1u
#define AIC7880_HCNTRL_INTEN_INPLACE (AIC7880_HCNTRL_INTEN_MASK << AIC7880_HCNTRL_INTEN_SHIFT)
#define AIC7880_HCNTRL_CHIPRST_SHIFT                 0 /* inferred */
#define AIC7880_HCNTRL_CHIPRST_MASK                  0x1u
#define AIC7880_HCNTRL_CHIPRST_INPLACE (AIC7880_HCNTRL_CHIPRST_MASK << AIC7880_HCNTRL_CHIPRST_SHIFT)

/*
 * Low host address, four bytes at 0x88 to 0x8b (selected when DSLATTIME
 * HADDLDSEL is 0), least significant byte first (element n holds address bits
 * 8n+7 to 8n). The low 32 bits of the memory address of the data moved to or
 * from the data FIFO; counts up per byte; issued on AD[31:0] in the address
 * phase. Writing it also loads SHADDR. Cleared by CHIPRST and RST#. Load only
 * while HDMAEN is clear; after loading write FIFORESET, which takes the
 * starting byte offset from bits 2:0.
 */
/* lhaddr: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 139, 61, 68
 * (printed 4-70, 3-7, 3-14); sibling */
#define AIC7880_LHADDR_OFFSET                        0x88u /* inferred */
#define AIC7880_LHADDR_COUNT                         4
#define AIC7880_LHADDR_STRIDE                        1

/*
 * Host count, three bytes at 0x8c to 0x8e, least significant byte first
 * (element n holds bits 8n+7 to 8n): the number of bytes still to move between
 * host memory and the data FIFO. Counts down per byte; transfers are inhibited
 * at zero. Loading a nonzero count clears HDONE. Cleared by reset.
 */
/* hcnt: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 140, 61 (printed
 * 4-71, 3-7); sibling */
#define AIC7880_HCNT_OFFSET                          0x8cu /* inferred */
#define AIC7880_HCNT_COUNT                           3
#define AIC7880_HCNT_STRIDE                          1

/*
 * Reserved, the fourth byte of the host count: always reads zero and writes are
 * ignored. A read of any other unassigned device address returns the last value
 * on the internal data bus, except this one.
 */
/* rsvd_8f: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 140, 130
 * (printed 4-71, 4-61); sibling */
#define AIC7880_RSVD_8F_OFFSET                       0x8fu /* inferred */

/*
 * SCB page select latch. All eight bits read back as written (a write of 0xff
 * reads 0xff) whether or not external SRAM is selected and however much is
 * fitted. Selects one 32-byte page for the SCB window and for SCBCNT-addressed
 * accesses. Reset is zero.
 */
/* scbptr: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 153, 63 (printed
 * 4-84, 3-9); sibling */
#define AIC7880_SCBPTR_OFFSET                        0x90u /* inferred */
#define AIC7880_SCBPTR_SCBVAL_SHIFT                  0 /* inferred */
#define AIC7880_SCBPTR_SCBVAL_MASK                   0xffu
#define AIC7880_SCBPTR_SCBVAL_INPLACE (AIC7880_SCBPTR_SCBVAL_MASK << AIC7880_SCBPTR_SCBVAL_SHIFT)

/*
 * Interrupt status. The sequencer writes these causes and the host reads them
 * without pausing the sequencer; the host may write only with the sequencer
 * paused. SEQINT, SCSIINT and BRKADRINT pause the sequencer at once; CMDCMPLT
 * does not. Bits 3 to 0 clear individually through CLRINT. Reset clears it.
 */
/* intstat: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 141, 142, 61
 * (printed 4-72, 4-73, 3-7); sibling */
#define AIC7880_INTSTAT_OFFSET                       0x91u /* inferred */
#define AIC7880_INTSTAT_INTCODE_SHIFT                4 /* inferred */
#define AIC7880_INTSTAT_INTCODE_MASK                 0xfu
#define AIC7880_INTSTAT_INTCODE_INPLACE (AIC7880_INTSTAT_INTCODE_MASK << AIC7880_INTSTAT_INTCODE_SHIFT)
#define AIC7880_INTSTAT_BRKADRINT_SHIFT              3 /* inferred */
#define AIC7880_INTSTAT_BRKADRINT_MASK               0x1u
#define AIC7880_INTSTAT_BRKADRINT_INPLACE (AIC7880_INTSTAT_BRKADRINT_MASK << AIC7880_INTSTAT_BRKADRINT_SHIFT)
#define AIC7880_INTSTAT_SCSIINT_SHIFT                2 /* inferred */
#define AIC7880_INTSTAT_SCSIINT_MASK                 0x1u
#define AIC7880_INTSTAT_SCSIINT_INPLACE (AIC7880_INTSTAT_SCSIINT_MASK << AIC7880_INTSTAT_SCSIINT_SHIFT)
#define AIC7880_INTSTAT_CMDCMPLT_SHIFT               1 /* inferred */
#define AIC7880_INTSTAT_CMDCMPLT_MASK                0x1u
#define AIC7880_INTSTAT_CMDCMPLT_INPLACE (AIC7880_INTSTAT_CMDCMPLT_MASK << AIC7880_INTSTAT_CMDCMPLT_SHIFT)
#define AIC7880_INTSTAT_SEQINT_SHIFT                 0 /* inferred */
#define AIC7880_INTSTAT_SEQINT_MASK                  0x1u
#define AIC7880_INTSTAT_SEQINT_INPLACE (AIC7880_INTSTAT_SEQINT_MASK << AIC7880_INTSTAT_SEQINT_SHIFT)

/*
 * Error status, the read side of offset 0x92: errors that stop normal
 * operation. All but the PCI error pause the sequencer through BRKADRINT.
 * CLRPARERR clears SQPARERR, MPARERR and DPARERR; a CHIPRST write clears
 * ILLOPCODE; RST# clears every latched bit. PCIERRSTAT clears only when the PCI
 * status causes clear. The book prints no ILLSADDR or ILLHADDR bits (the public
 * Linux register file names bits 1 and 0 that way for other chips).
 */
/* error: r8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 144, 61 (printed
 * 4-75, 3-7); sibling */
#define AIC7880_ERROR_OFFSET                         0x92u /* inferred */
#define AIC7880_ERROR_PCIERRSTAT_SHIFT               6 /* inferred */
#define AIC7880_ERROR_PCIERRSTAT_MASK                0x1u
#define AIC7880_ERROR_PCIERRSTAT_INPLACE (AIC7880_ERROR_PCIERRSTAT_MASK << AIC7880_ERROR_PCIERRSTAT_SHIFT)
#define AIC7880_ERROR_MPARERR_SHIFT                  5 /* inferred */
#define AIC7880_ERROR_MPARERR_MASK                   0x1u
#define AIC7880_ERROR_MPARERR_INPLACE (AIC7880_ERROR_MPARERR_MASK << AIC7880_ERROR_MPARERR_SHIFT)
#define AIC7880_ERROR_DPARERR_SHIFT                  4 /* inferred */
#define AIC7880_ERROR_DPARERR_MASK                   0x1u
#define AIC7880_ERROR_DPARERR_INPLACE (AIC7880_ERROR_DPARERR_MASK << AIC7880_ERROR_DPARERR_SHIFT)
#define AIC7880_ERROR_SQPARERR_SHIFT                 3 /* inferred */
#define AIC7880_ERROR_SQPARERR_MASK                  0x1u
#define AIC7880_ERROR_SQPARERR_INPLACE (AIC7880_ERROR_SQPARERR_MASK << AIC7880_ERROR_SQPARERR_SHIFT)
#define AIC7880_ERROR_ILLOPCODE_SHIFT                2 /* inferred */
#define AIC7880_ERROR_ILLOPCODE_MASK                 0x1u
#define AIC7880_ERROR_ILLOPCODE_INPLACE (AIC7880_ERROR_ILLOPCODE_MASK << AIC7880_ERROR_ILLOPCODE_SHIFT)

/*
 * Data FIFO control. Bits 5 and 4 enable SCSI and SCSI-block DMA, bit 3 enables
 * host DMA, bit 2 selects the direction, bit 1 flushes the FIFO and bit 0
 * resets it, and bits 1 and 0 self-clear. The enable bits read back as the
 * hardware acknowledge: a cleared enable must read back clear before the
 * transfer is guaranteed stopped. Cleared by RST# and CHIPRST. The table gives
 * seven bits (size 7/7).
 */
/* dfcntrl: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 145, 146, 61
 * (printed 4-76, 4-77, 3-7); sibling */
#define AIC7880_DFCNTRL_OFFSET                       0x93u /* inferred */
#define AIC7880_DFCNTRL_WIDEODD_SHIFT                6 /* inferred */
#define AIC7880_DFCNTRL_WIDEODD_MASK                 0x1u
#define AIC7880_DFCNTRL_WIDEODD_INPLACE (AIC7880_DFCNTRL_WIDEODD_MASK << AIC7880_DFCNTRL_WIDEODD_SHIFT)
#define AIC7880_DFCNTRL_SCSIEN_SHIFT                 5 /* inferred */
#define AIC7880_DFCNTRL_SCSIEN_MASK                  0x1u
#define AIC7880_DFCNTRL_SCSIEN_INPLACE (AIC7880_DFCNTRL_SCSIEN_MASK << AIC7880_DFCNTRL_SCSIEN_SHIFT)
#define AIC7880_DFCNTRL_SDMAEN_SHIFT                 4 /* inferred */
#define AIC7880_DFCNTRL_SDMAEN_MASK                  0x1u
#define AIC7880_DFCNTRL_SDMAEN_INPLACE (AIC7880_DFCNTRL_SDMAEN_MASK << AIC7880_DFCNTRL_SDMAEN_SHIFT)
#define AIC7880_DFCNTRL_HDMAEN_SHIFT                 3 /* inferred */
#define AIC7880_DFCNTRL_HDMAEN_MASK                  0x1u
#define AIC7880_DFCNTRL_HDMAEN_INPLACE (AIC7880_DFCNTRL_HDMAEN_MASK << AIC7880_DFCNTRL_HDMAEN_SHIFT)
#define AIC7880_DFCNTRL_DIRECTION_SHIFT              2 /* inferred */
#define AIC7880_DFCNTRL_DIRECTION_MASK               0x1u
#define AIC7880_DFCNTRL_DIRECTION_INPLACE (AIC7880_DFCNTRL_DIRECTION_MASK << AIC7880_DFCNTRL_DIRECTION_SHIFT)
#define AIC7880_DFCNTRL_FIFOFLUSH_SHIFT              1 /* inferred */
#define AIC7880_DFCNTRL_FIFOFLUSH_MASK               0x1u
#define AIC7880_DFCNTRL_FIFOFLUSH_INPLACE (AIC7880_DFCNTRL_FIFOFLUSH_MASK << AIC7880_DFCNTRL_FIFOFLUSH_SHIFT)
#define AIC7880_DFCNTRL_FIFORESET_SHIFT              0 /* inferred */
#define AIC7880_DFCNTRL_FIFORESET_MASK               0x1u
#define AIC7880_DFCNTRL_FIFORESET_INPLACE (AIC7880_DFCNTRL_FIFORESET_MASK << AIC7880_DFCNTRL_FIFORESET_SHIFT)

/*
 * Data FIFO status. Resets to 0x21: FIFOQWDEMP and FIFOEMP set. MREQPEND is a
 * pending need, not a PCI request in flight.
 */
/* dfstatus: r8, reset 0x21; Adaptec AIC-7870 Data Book, PDF pp. 147, 148, 61
 * (printed 4-78, 4-79, 3-7); sibling */
#define AIC7880_DFSTATUS_OFFSET                      0x94u /* inferred */
#define AIC7880_DFSTATUS_DFCACHETH_SHIFT             6 /* inferred */
#define AIC7880_DFSTATUS_DFCACHETH_MASK              0x1u
#define AIC7880_DFSTATUS_DFCACHETH_INPLACE (AIC7880_DFSTATUS_DFCACHETH_MASK << AIC7880_DFSTATUS_DFCACHETH_SHIFT)
#define AIC7880_DFSTATUS_FIFOQWDEMP_SHIFT            5 /* inferred */
#define AIC7880_DFSTATUS_FIFOQWDEMP_MASK             0x1u
#define AIC7880_DFSTATUS_FIFOQWDEMP_INPLACE (AIC7880_DFSTATUS_FIFOQWDEMP_MASK << AIC7880_DFSTATUS_FIFOQWDEMP_SHIFT)
#define AIC7880_DFSTATUS_MREQPEND_SHIFT              4 /* inferred */
#define AIC7880_DFSTATUS_MREQPEND_MASK               0x1u
#define AIC7880_DFSTATUS_MREQPEND_INPLACE (AIC7880_DFSTATUS_MREQPEND_MASK << AIC7880_DFSTATUS_MREQPEND_SHIFT)
#define AIC7880_DFSTATUS_HDONE_SHIFT                 3 /* inferred */
#define AIC7880_DFSTATUS_HDONE_MASK                  0x1u
#define AIC7880_DFSTATUS_HDONE_INPLACE (AIC7880_DFSTATUS_HDONE_MASK << AIC7880_DFSTATUS_HDONE_SHIFT)
#define AIC7880_DFSTATUS_DFTHRSH_SHIFT               2 /* inferred */
#define AIC7880_DFSTATUS_DFTHRSH_MASK                0x1u
#define AIC7880_DFSTATUS_DFTHRSH_INPLACE (AIC7880_DFSTATUS_DFTHRSH_MASK << AIC7880_DFSTATUS_DFTHRSH_SHIFT)
#define AIC7880_DFSTATUS_FIFOFULL_SHIFT              1 /* inferred */
#define AIC7880_DFSTATUS_FIFOFULL_MASK               0x1u
#define AIC7880_DFSTATUS_FIFOFULL_INPLACE (AIC7880_DFSTATUS_FIFOFULL_MASK << AIC7880_DFSTATUS_FIFOFULL_SHIFT)
#define AIC7880_DFSTATUS_FIFOEMP_SHIFT               0 /* inferred */
#define AIC7880_DFSTATUS_FIFOEMP_MASK                0x1u
#define AIC7880_DFSTATUS_FIFOEMP_INPLACE (AIC7880_DFSTATUS_FIFOEMP_MASK << AIC7880_DFSTATUS_FIFOEMP_SHIFT)

/*
 * Data FIFO write address: the write pointer, in 64-bit quad word units;
 * increments on the high byte of a quad word written through DFDAT or moved by
 * the data path. Bit 7 reads the cache threshold look-ahead status. The table
 * gives seven read and six write bits (size 7/6).
 */
/* dfwaddr: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 157, 63 (printed
 * 4-88, 3-9); sibling */
#define AIC7880_DFWADDR_OFFSET                       0x95u /* inferred */
#define AIC7880_DFWADDR_CACHETHLA_SHIFT              7 /* inferred */
#define AIC7880_DFWADDR_CACHETHLA_MASK               0x1u
#define AIC7880_DFWADDR_CACHETHLA_INPLACE (AIC7880_DFWADDR_CACHETHLA_MASK << AIC7880_DFWADDR_CACHETHLA_SHIFT)
#define AIC7880_DFWADDR_DFWADDR_SHIFT                0 /* inferred */
#define AIC7880_DFWADDR_DFWADDR_MASK                 0x3fu
#define AIC7880_DFWADDR_DFWADDR_INPLACE (AIC7880_DFWADDR_DFWADDR_MASK << AIC7880_DFWADDR_DFWADDR_SHIFT)

/*
 * Reserved address: reads zero after RST# or CHIPRST, otherwise the previous
 * read value of the internal bus.
 */
/* rsvd_96: rw8, reset unknown; Adaptec AIC-7870 Data Book, PDF p. 158 (printed
 * 4-89); sibling */
#define AIC7880_RSVD_96_OFFSET                       0x96u /* inferred */

/*
 * Data FIFO read address: the read pointer, in quad word units; increments on
 * the high byte of a quad word read through DFDAT or moved by the data path.
 * Bit 7 reads the stored-data-high status.
 */
/* dfraddr: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 159, 63 (printed
 * 4-90, 3-9); sibling */
#define AIC7880_DFRADDR_OFFSET                       0x97u /* inferred */
#define AIC7880_DFRADDR_DFSDH_SHIFT                  7 /* inferred */
#define AIC7880_DFRADDR_DFSDH_MASK                   0x1u
#define AIC7880_DFRADDR_DFSDH_INPLACE (AIC7880_DFRADDR_DFSDH_MASK << AIC7880_DFRADDR_DFSDH_SHIFT)
#define AIC7880_DFRADDR_DFRADDR_SHIFT                0 /* inferred */
#define AIC7880_DFRADDR_DFRADDR_MASK                 0x3fu
#define AIC7880_DFRADDR_DFRADDR_INPLACE (AIC7880_DFRADDR_DFRADDR_MASK << AIC7880_DFRADDR_DFRADDR_SHIFT)

/*
 * Reserved address: reads zero after RST# or CHIPRST, otherwise the previous
 * read value. The book's register table prints the queue-in FIFO here; its
 * description and bit summary place QINFIFO at 0x9b.
 */
/* rsvd_98: rw8, reset unknown; Adaptec AIC-7870 Data Book, PDF pp. 160, 63
 * (printed 4-91, 3-9); sibling */
#define AIC7880_RSVD_98_OFFSET                       0x98u /* inferred */

/*
 * Data FIFO port, one byte per access: a write stores one byte at the write
 * address and a read takes one from the read address. Load the host address and
 * write FIFORESET first. The value after reset is unknown (init xx).
 */
/* dfdat: rw8, reset unknown; Adaptec AIC-7870 Data Book, PDF pp. 160, 63
 * (printed 4-91, 3-9); sibling */
#define AIC7880_DFDAT_OFFSET                         0x99u /* inferred */

/*
 * SCB byte counter. With SCBAUTO clear the window offset selects the byte and
 * the counter is unused. With SCBAUTO set the counter replaces the window
 * offset, advances once per completed byte access and wraps within the 32-byte
 * page. Reset is zero. The table gives six bits (size 6/6).
 */
/* scbcnt: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 153, 154, 63
 * (printed 4-84, 4-85, 3-9); sibling */
#define AIC7880_SCBCNT_OFFSET                        0x9au /* inferred */
#define AIC7880_SCBCNT_SCBAUTO_SHIFT                 7 /* inferred */
#define AIC7880_SCBCNT_SCBAUTO_MASK                  0x1u
#define AIC7880_SCBCNT_SCBAUTO_INPLACE (AIC7880_SCBCNT_SCBAUTO_MASK << AIC7880_SCBCNT_SCBAUTO_SHIFT)
#define AIC7880_SCBCNT_SCBCNT_SHIFT                  0 /* inferred */
#define AIC7880_SCBCNT_SCBCNT_MASK                   0x1fu
#define AIC7880_SCBCNT_SCBCNT_INPLACE (AIC7880_SCBCNT_SCBCNT_MASK << AIC7880_SCBCNT_SCBCNT_SHIFT)

/*
 * Queue-in FIFO: the host writes the SCB IDs of new commands and the sequencer
 * removes them. 16 entries with internal SCB RAM and 255 with external SRAM
 * (RAMPSM); a write when full and a read when empty are ignored. With RAMPSM
 * clear bits 7:4 read zero. The table prints the address as 0x98 in one place
 * and 0x9b in another; the descriptions and the bit summary use 0x9b, as does
 * the public Linux register file. The table gives reset 00 where the bit
 * definitions give x.
 */
/* qinfifo: rw8, reset unknown; Adaptec AIC-7870 Data Book, PDF pp. 155, 63, 69
 * (printed 4-86, 3-9, 3-15); sibling */
#define AIC7880_QINFIFO_OFFSET                       0x9bu /* inferred */
#define AIC7880_QINFIFO_QIN_SHIFT                    0 /* inferred */
#define AIC7880_QINFIFO_QIN_MASK                     0xffu
#define AIC7880_QINFIFO_QIN_INPLACE (AIC7880_QINFIFO_QIN_MASK << AIC7880_QINFIFO_QIN_SHIFT)

/*
 * Queue-in count: the entries in QINFIFO (range 1 to 255; zero is empty). With
 * RAMPSM clear, bits 7:5 only show roll-over of bits 4:0.
 */
/* qincnt: r8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 156, 63 (printed
 * 4-87, 3-9); sibling */
#define AIC7880_QINCNT_OFFSET                        0x9cu /* inferred */
#define AIC7880_QINCNT_QINCNT_SHIFT                  0 /* inferred */
#define AIC7880_QINCNT_QINCNT_MASK                   0xffu
#define AIC7880_QINCNT_QINCNT_INPLACE (AIC7880_QINCNT_QINCNT_MASK << AIC7880_QINCNT_QINCNT_SHIFT)

/*
 * Queue-out FIFO, the host read side: the sequencer writes the SCB ID of each
 * completed command and the host reads and removes it, without pausing the
 * sequencer. 16 entries with internal SCB RAM and 255 with external SRAM; a
 * write when full and a read when empty are ignored. With RAMPSM clear bits 7:4
 * read zero. The register table prints the address as 0x9c in one place, which
 * is QINCNT's; the description, the SCB table and the bit summary use 0x9d, as
 * does the public Linux register file.
 */
/* qoutfifo: r8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 149, 61, 63
 * (printed 4-80, 3-7, 3-9); sibling */
#define AIC7880_QOUTFIFO_OFFSET                      0x9du /* inferred */
#define AIC7880_QOUTFIFO_QOUT_SHIFT                  0 /* inferred */
#define AIC7880_QOUTFIFO_QOUT_MASK                   0xffu
#define AIC7880_QOUTFIFO_QOUT_INPLACE (AIC7880_QOUTFIFO_QOUT_MASK << AIC7880_QOUTFIFO_QOUT_SHIFT)

/*
 * Queue-out count: the entries in QOUTFIFO (range 1 to 255; zero is empty),
 * readable without pausing the sequencer. With RAMPSM clear, bits 7:5 only show
 * roll-over of bits 4:0.
 */
/* qoutcnt: r8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 150, 61 (printed
 * 4-81, 3-7); sibling */
#define AIC7880_QOUTCNT_OFFSET                       0x9eu /* inferred */
#define AIC7880_QOUTCNT_QOUTCNT_SHIFT                0 /* inferred */
#define AIC7880_QOUTCNT_QOUTCNT_MASK                 0xffu
#define AIC7880_QOUTCNT_QOUTCNT_INPLACE (AIC7880_QOUTCNT_QOUTCNT_MASK << AIC7880_QOUTCNT_QOUTCNT_SHIFT)

/*
 * Special function: selects blocks for test. Bits 7:5 only have meaning with a
 * bit in 4:0 set, and may be used as software flags when 4:0 are zero. Cleared
 * by reset.
 */
/* sfunct: rw8, reset 0x0; Adaptec AIC-7870 Data Book, PDF pp. 151, 61 (printed
 * 4-82, 3-7); sibling */
#define AIC7880_SFUNCT_OFFSET                        0x9fu /* inferred */
#define AIC7880_SFUNCT_SFUNCT_SHIFT                  5 /* inferred */
#define AIC7880_SFUNCT_SFUNCT_MASK                   0x7u
#define AIC7880_SFUNCT_SFUNCT_INPLACE (AIC7880_SFUNCT_SFUNCT_MASK << AIC7880_SFUNCT_SFUNCT_SHIFT)
#define AIC7880_SFUNCT_TESTRAM_SHIFT                 4 /* inferred */
#define AIC7880_SFUNCT_TESTRAM_MASK                  0x1u
#define AIC7880_SFUNCT_TESTRAM_INPLACE (AIC7880_SFUNCT_TESTRAM_MASK << AIC7880_SFUNCT_TESTRAM_SHIFT)
#define AIC7880_SFUNCT_TESTHOST_SHIFT                3 /* inferred */
#define AIC7880_SFUNCT_TESTHOST_MASK                 0x1u
#define AIC7880_SFUNCT_TESTHOST_INPLACE (AIC7880_SFUNCT_TESTHOST_MASK << AIC7880_SFUNCT_TESTHOST_SHIFT)
#define AIC7880_SFUNCT_TESTSEQ_SHIFT                 2 /* inferred */
#define AIC7880_SFUNCT_TESTSEQ_MASK                  0x1u
#define AIC7880_SFUNCT_TESTSEQ_INPLACE (AIC7880_SFUNCT_TESTSEQ_MASK << AIC7880_SFUNCT_TESTSEQ_SHIFT)
#define AIC7880_SFUNCT_TESTFIFO_SHIFT                1 /* inferred */
#define AIC7880_SFUNCT_TESTFIFO_MASK                 0x1u
#define AIC7880_SFUNCT_TESTFIFO_INPLACE (AIC7880_SFUNCT_TESTFIFO_MASK << AIC7880_SFUNCT_TESTFIFO_SHIFT)
#define AIC7880_SFUNCT_TESTSCSI_SHIFT                0 /* inferred */
#define AIC7880_SFUNCT_TESTSCSI_MASK                 0x1u
#define AIC7880_SFUNCT_TESTSCSI_INPLACE (AIC7880_SFUNCT_TESTSCSI_MASK << AIC7880_SFUNCT_TESTSCSI_SHIFT)

/*
 * SCB window: 32 byte positions of the page that SCBPTR selects, at 0xa0 to
 * 0xbf. Sequencer accesses are byte wide. Host reads are byte wide. Host writes
 * are byte wide in either SCBAUTO mode, and a full four-byte write is accepted
 * only with SCBAUTO set, filling four successive positions. Host access needs a
 * paused sequencer or the automatic access pause. Internally 16 pages exist,
 * with external SRAM up to 256. Byte odd parity is kept and checked with
 * DSCOMMAND MPARCKEN (and DEVCONFIG EXTSCBPEN for external SRAM). The contents
 * are driver and firmware convention.
 */
/* scb: rw8, reset unknown; Adaptec AIC-7870 Data Book, PDF pp. 63, 64, 153
 * (printed 3-9, 3-10, 4-84); sibling */
#define AIC7880_SCB_OFFSET                           0xa0u /* inferred */
#define AIC7880_SCB_COUNT                            32
#define AIC7880_SCB_STRIDE                           1

/*
 * High host address, four bytes at 0x88 to 0x8b when DSLATTIME HADDLDSEL is 1,
 * least significant byte first. The high 32 bits of a 64-bit address; a 32-bit
 * page register. When nonzero and DEVCONFIG DACEN is set the chip issues dual
 * address cycles; when zero it issues single address cycles. With DACEN clear
 * it is general-purpose storage. Cleared by CHIPRST and RST#.
 */
/* hhaddr: rw8, space aic7880_haddr_high, reset 0x0; Adaptec AIC-7870 Data Book,
 * PDF pp. 140, 61, 68 (printed 4-71, 3-7, 3-14); sibling */
#define AIC7880_HHADDR_OFFSET                        0x88u /* inferred */
#define AIC7880_HHADDR_COUNT                         4
#define AIC7880_HHADDR_STRIDE                        1

/*
 * PCI vendor ID: 0x9004, the compressed characters A D P. Read at any time in
 * configuration space.
 */
/* vendorid: r16, space aic7880_pci_config, reset 0x9004; Adaptec AIC-7870 Data
 * Book, PDF pp. 106, 107, 62 (printed 4-37, 4-38, 3-8); sibling */
#define AIC7880_VENDORID_OFFSET                      0x0u /* inferred */

/*
 * PCI device ID. The AIC-7870 book gives 0x7078 and says the high byte may be
 * changed by a metal change or loaded after reset from the IDDAT pin. The
 * public Linux driver and the shipped IRIX driver bind the AIC-7880 to 0x8078,
 * which is recorded here.
 */
/* deviceid: r16, space aic7880_pci_config, reset 0x8078; Adaptec AIC-7870 Data
 * Book, PDF pp. 108, 62 (printed 4-39, 3-8); sibling */
#define AIC7880_DEVICEID_OFFSET                      0x2u /* inferred */

/*
 * PCI command. A write of zero logically disconnects the chip from PCI
 * transactions other than configuration accesses. Bits 9, 7, 5 and 3 read zero:
 * the chip supports no fast back-to-back master cycles, wait control, VGA
 * snooping or special cycles. Every writable bit is inactive after RST#. Bits
 * 3:0 are mirrored read-only in DSCOMMAND.
 */
/* command: rw16, space aic7880_pci_config, reset 0x0; Adaptec AIC-7870 Data
 * Book, PDF pp. 109, 110, 62 (printed 4-40, 4-41, 3-8); sibling */
#define AIC7880_COMMAND_OFFSET                       0x4u /* inferred */
#define AIC7880_COMMAND_MFBTBEN_SHIFT                9 /* inferred */
#define AIC7880_COMMAND_MFBTBEN_MASK                 0x1u
#define AIC7880_COMMAND_MFBTBEN_INPLACE (AIC7880_COMMAND_MFBTBEN_MASK << AIC7880_COMMAND_MFBTBEN_SHIFT)
#define AIC7880_COMMAND_SERRESPEN_SHIFT              8 /* inferred */
#define AIC7880_COMMAND_SERRESPEN_MASK               0x1u
#define AIC7880_COMMAND_SERRESPEN_INPLACE (AIC7880_COMMAND_SERRESPEN_MASK << AIC7880_COMMAND_SERRESPEN_SHIFT)
#define AIC7880_COMMAND_WAITCTLEN_SHIFT              7 /* inferred */
#define AIC7880_COMMAND_WAITCTLEN_MASK               0x1u
#define AIC7880_COMMAND_WAITCTLEN_INPLACE (AIC7880_COMMAND_WAITCTLEN_MASK << AIC7880_COMMAND_WAITCTLEN_SHIFT)
#define AIC7880_COMMAND_PERRESPEN_SHIFT              6 /* inferred */
#define AIC7880_COMMAND_PERRESPEN_MASK               0x1u
#define AIC7880_COMMAND_PERRESPEN_INPLACE (AIC7880_COMMAND_PERRESPEN_MASK << AIC7880_COMMAND_PERRESPEN_SHIFT)
#define AIC7880_COMMAND_VSNOOPEN_SHIFT               5 /* inferred */
#define AIC7880_COMMAND_VSNOOPEN_MASK                0x1u
#define AIC7880_COMMAND_VSNOOPEN_INPLACE (AIC7880_COMMAND_VSNOOPEN_MASK << AIC7880_COMMAND_VSNOOPEN_SHIFT)
#define AIC7880_COMMAND_MWRICEN_SHIFT                4 /* inferred */
#define AIC7880_COMMAND_MWRICEN_MASK                 0x1u
#define AIC7880_COMMAND_MWRICEN_INPLACE (AIC7880_COMMAND_MWRICEN_MASK << AIC7880_COMMAND_MWRICEN_SHIFT)
#define AIC7880_COMMAND_SPCYCEN_SHIFT                3 /* inferred */
#define AIC7880_COMMAND_SPCYCEN_MASK                 0x1u
#define AIC7880_COMMAND_SPCYCEN_INPLACE (AIC7880_COMMAND_SPCYCEN_MASK << AIC7880_COMMAND_SPCYCEN_SHIFT)
#define AIC7880_COMMAND_MASTEREN_SHIFT               2 /* inferred */
#define AIC7880_COMMAND_MASTEREN_MASK                0x1u
#define AIC7880_COMMAND_MASTEREN_INPLACE (AIC7880_COMMAND_MASTEREN_MASK << AIC7880_COMMAND_MASTEREN_SHIFT)
#define AIC7880_COMMAND_MSPACEEN_SHIFT               1 /* inferred */
#define AIC7880_COMMAND_MSPACEEN_MASK                0x1u
#define AIC7880_COMMAND_MSPACEEN_INPLACE (AIC7880_COMMAND_MSPACEEN_MASK << AIC7880_COMMAND_MSPACEEN_SHIFT)
#define AIC7880_COMMAND_ISPACEEN_SHIFT               0 /* inferred */
#define AIC7880_COMMAND_ISPACEEN_MASK                0x1u
#define AIC7880_COMMAND_ISPACEEN_INPLACE (AIC7880_COMMAND_ISPACEEN_MASK << AIC7880_COMMAND_ISPACEEN_SHIFT)

/*
 * PCI status. The book numbers these bits 31 to 16 of the doubleword at 0x04;
 * the numbers here are within the halfword at 0x06. A write of one to a status
 * bit clears it, and RST# clears them all. DSEL timing is fixed at medium. The
 * book's register table gives the low byte reset as 00 while its bit list gives
 * TFBTBC (bit 7 here) as 1, so the reset value is 0x0200 or 0x0280 and is not
 * recorded.
 */
/* status: rw16, space aic7880_pci_config, reset unknown; Adaptec AIC-7870 Data
 * Book, PDF pp. 111, 112, 62 (printed 4-42, 4-43, 3-8); sibling */
#define AIC7880_STATUS_OFFSET                        0x6u /* inferred */
#define AIC7880_STATUS_DPE_SHIFT                     15 /* inferred */
#define AIC7880_STATUS_DPE_MASK                      0x1u
#define AIC7880_STATUS_DPE_INPLACE (AIC7880_STATUS_DPE_MASK << AIC7880_STATUS_DPE_SHIFT)
#define AIC7880_STATUS_SSE_SHIFT                     14 /* inferred */
#define AIC7880_STATUS_SSE_MASK                      0x1u
#define AIC7880_STATUS_SSE_INPLACE (AIC7880_STATUS_SSE_MASK << AIC7880_STATUS_SSE_SHIFT)
#define AIC7880_STATUS_RMA_SHIFT                     13 /* inferred */
#define AIC7880_STATUS_RMA_MASK                      0x1u
#define AIC7880_STATUS_RMA_INPLACE (AIC7880_STATUS_RMA_MASK << AIC7880_STATUS_RMA_SHIFT)
#define AIC7880_STATUS_RTA_SHIFT                     12 /* inferred */
#define AIC7880_STATUS_RTA_MASK                      0x1u
#define AIC7880_STATUS_RTA_INPLACE (AIC7880_STATUS_RTA_MASK << AIC7880_STATUS_RTA_SHIFT)
#define AIC7880_STATUS_STA_SHIFT                     11 /* inferred */
#define AIC7880_STATUS_STA_MASK                      0x1u
#define AIC7880_STATUS_STA_INPLACE (AIC7880_STATUS_STA_MASK << AIC7880_STATUS_STA_SHIFT)
#define AIC7880_STATUS_DST_SHIFT                     9 /* inferred */
#define AIC7880_STATUS_DST_MASK                      0x3u
#define AIC7880_STATUS_DST_INPLACE (AIC7880_STATUS_DST_MASK << AIC7880_STATUS_DST_SHIFT)
#define AIC7880_STATUS_DPR_SHIFT                     8 /* inferred */
#define AIC7880_STATUS_DPR_MASK                      0x1u
#define AIC7880_STATUS_DPR_INPLACE (AIC7880_STATUS_DPR_MASK << AIC7880_STATUS_DPR_SHIFT)
#define AIC7880_STATUS_TFBTBC_SHIFT                  7 /* inferred */
#define AIC7880_STATUS_TFBTBC_MASK                   0x1u
#define AIC7880_STATUS_TFBTBC_INPLACE (AIC7880_STATUS_TFBTBC_MASK << AIC7880_STATUS_TFBTBC_SHIFT)

/*
 * Device revision ID. The AIC-7870 book gives 0x01 and says revision changes
 * are metal only. A public console capture of an O2 shows an AIC-7880 revision
 * 0x00, so no value is recorded.
 */
/* devrevid: r8, space aic7880_pci_config, reset unknown; Adaptec AIC-7870 Data
 * Book, PDF pp. 113, 62 (printed 4-44, 3-8); sibling */
#define AIC7880_DEVREVID_OFFSET                      0x8u /* inferred */

/*
 * Programming interface: 0x00, not VGA compatible.
 */
/* proginfc: r8, space aic7880_pci_config, reset 0x0; Adaptec AIC-7870 Data
 * Book, PDF pp. 113, 62 (printed 4-44, 3-8); sibling */
#define AIC7880_PROGINFC_OFFSET                      0x9u /* inferred */

/*
 * Sub class: 0x00, SCSI bus controller.
 */
/* subclass: r8, space aic7880_pci_config, reset 0x0; Adaptec AIC-7870 Data
 * Book, PDF pp. 114, 62 (printed 4-45, 3-8); sibling */
#define AIC7880_SUBCLASS_OFFSET                      0xau /* inferred */

/*
 * Base class: 0x01, mass storage controller.
 */
/* baseclass: r8, space aic7880_pci_config, reset 0x1; Adaptec AIC-7870 Data
 * Book, PDF pp. 114, 62 (printed 4-45, 3-8); sibling */
#define AIC7880_BASECLASS_OFFSET                     0xbu /* inferred */

/*
 * Cache line size in doublewords. 0 disables the cache-line commands. Valid
 * sizes are 4, 8, 16 and 32 doublewords; other values default to the next lower
 * valid size. Bits 1:0 read zero. Reset clears it.
 */
/* cachesize: rw8, space aic7880_pci_config, reset 0x0; Adaptec AIC-7870 Data
 * Book, PDF pp. 115, 116, 62 (printed 4-46, 4-47, 3-8); sibling */
#define AIC7880_CACHESIZE_OFFSET                     0xcu /* inferred */
#define AIC7880_CACHESIZE_CDWDSIZE_SHIFT             0 /* inferred */
#define AIC7880_CACHESIZE_CDWDSIZE_MASK              0x3fu
#define AIC7880_CACHESIZE_CDWDSIZE_INPLACE (AIC7880_CACHESIZE_CDWDSIZE_MASK << AIC7880_CACHESIZE_CDWDSIZE_SHIFT)

/*
 * Master latency timer in PCI clocks, in steps of four: bits 1:0 read zero.
 * Reset clears it. Bits 7:2 are shown read-only in DSLATTIME.
 */
/* lattime: rw8, space aic7880_pci_config, reset 0x0; Adaptec AIC-7870 Data
 * Book, PDF pp. 117, 62 (printed 4-48, 3-8); sibling */
#define AIC7880_LATTIME_OFFSET                       0xdu /* inferred */
#define AIC7880_LATTIME_LATT_SHIFT                   0 /* inferred */
#define AIC7880_LATTIME_LATT_MASK                    0xffu
#define AIC7880_LATTIME_LATT_INPLACE (AIC7880_LATTIME_LATT_MASK << AIC7880_LATTIME_LATT_SHIFT)

/*
 * Header type: 0x00, a single-function type 0 header.
 */
/* hdrtype: r8, space aic7880_pci_config, reset 0x0; Adaptec AIC-7870 Data Book,
 * PDF pp. 118, 62 (printed 4-49, 3-8); sibling */
#define AIC7880_HDRTYPE_OFFSET                       0xeu /* inferred */
#define AIC7880_HDRTYPE_MFDEV_SHIFT                  7 /* inferred */
#define AIC7880_HDRTYPE_MFDEV_MASK                   0x1u
#define AIC7880_HDRTYPE_MFDEV_INPLACE (AIC7880_HDRTYPE_MFDEV_MASK << AIC7880_HDRTYPE_MFDEV_SHIFT)
#define AIC7880_HDRTYPE_HTYPE_SHIFT                  0 /* inferred */
#define AIC7880_HDRTYPE_HTYPE_MASK                   0x7fu
#define AIC7880_HDRTYPE_HTYPE_INPLACE (AIC7880_HDRTYPE_HTYPE_MASK << AIC7880_HDRTYPE_HTYPE_SHIFT)

/*
 * Base address 0: where the device registers appear in I/O space, on 256-byte
 * boundaries. Bits 7:2 always read zero and bit 1 is reserved. Resets to 1.
 */
/* baseadr0: rw32, space aic7880_pci_config, reset 0x1; Adaptec AIC-7870 Data
 * Book, PDF pp. 119, 62 (printed 4-50, 3-8); sibling */
#define AIC7880_BASEADR0_OFFSET                      0x10u /* inferred */
#define AIC7880_BASEADR0_IBMADR_SHIFT                8 /* inferred */
#define AIC7880_BASEADR0_IBMADR_MASK                 0xffffffu
#define AIC7880_BASEADR0_IBMADR_INPLACE (AIC7880_BASEADR0_IBMADR_MASK << AIC7880_BASEADR0_IBMADR_SHIFT)
#define AIC7880_BASEADR0_ISPACEIND_SHIFT             0 /* inferred */
#define AIC7880_BASEADR0_ISPACEIND_MASK              0x1u
#define AIC7880_BASEADR0_ISPACEIND_INPLACE (AIC7880_BASEADR0_ISPACEIND_MASK << AIC7880_BASEADR0_ISPACEIND_SHIFT)

/*
 * Base address 1: where the device registers appear in memory space, on
 * 4096-byte boundaries within the low 32 bits. Bits 11:0 always read zero (the
 * book names bits 11:4 MEMADR[07:00]). Resets to zero. An access when it equals
 * EXROMCTL with EXROMEN set gets a target abort. Software must not use
 * instructions that move data across 32-bit boundaries.
 */
/* baseadr1: rw32, space aic7880_pci_config, reset 0x0; Adaptec AIC-7870 Data
 * Book, PDF pp. 120, 62 (printed 4-51, 3-8); sibling */
#define AIC7880_BASEADR1_OFFSET                      0x14u /* inferred */
#define AIC7880_BASEADR1_MBMADR_SHIFT                12 /* inferred */
#define AIC7880_BASEADR1_MBMADR_MASK                 0xfffffu
#define AIC7880_BASEADR1_MBMADR_INPLACE (AIC7880_BASEADR1_MBMADR_MASK << AIC7880_BASEADR1_MBMADR_SHIFT)
#define AIC7880_BASEADR1_PREFETCH_SHIFT              3 /* inferred */
#define AIC7880_BASEADR1_PREFETCH_MASK               0x1u
#define AIC7880_BASEADR1_PREFETCH_INPLACE (AIC7880_BASEADR1_PREFETCH_MASK << AIC7880_BASEADR1_PREFETCH_SHIFT)
#define AIC7880_BASEADR1_MSPACTYP_SHIFT              1 /* inferred */
#define AIC7880_BASEADR1_MSPACTYP_MASK               0x3u
#define AIC7880_BASEADR1_MSPACTYP_INPLACE (AIC7880_BASEADR1_MSPACTYP_MASK << AIC7880_BASEADR1_MSPACTYP_SHIFT)
#define AIC7880_BASEADR1_MSPACTYP_ANYWHERE32         0 /* inferred */
#define AIC7880_BASEADR1_MSPACTYP_BELOW1M            1 /* inferred */
#define AIC7880_BASEADR1_MSPACTYP_ANYWHERE64         2 /* inferred */
#define AIC7880_BASEADR1_MSPACEIND_SHIFT             0 /* inferred */
#define AIC7880_BASEADR1_MSPACEIND_MASK              0x1u
#define AIC7880_BASEADR1_MSPACEIND_INPLACE (AIC7880_BASEADR1_MSPACEIND_MASK << AIC7880_BASEADR1_MSPACEIND_SHIFT)

/*
 * External ROM control: the expansion ROM base, up to 64 KiB, and its enable.
 * Bits 15:11 always read zero, fixing the ROM at 64 KiB. Resets to zero. The
 * description prints the writable bits as 31-15 and the always-zero bits as
 * 14-11 while the bit diagram shows 31-16 and 15-11, which is recorded here.
 */
/* exromctl: rw32, space aic7880_pci_config, reset 0x0; Adaptec AIC-7870 Data
 * Book, PDF pp. 121, 122, 62 (printed 4-52, 4-53, 3-8); sibling */
#define AIC7880_EXROMCTL_OFFSET                      0x30u /* inferred */
#define AIC7880_EXROMCTL_MBAXROM_SHIFT               16 /* inferred */
#define AIC7880_EXROMCTL_MBAXROM_MASK                0xffffu
#define AIC7880_EXROMCTL_MBAXROM_INPLACE (AIC7880_EXROMCTL_MBAXROM_MASK << AIC7880_EXROMCTL_MBAXROM_SHIFT)
#define AIC7880_EXROMCTL_EXROMEN_SHIFT               0 /* inferred */
#define AIC7880_EXROMCTL_EXROMEN_MASK                0x1u
#define AIC7880_EXROMCTL_EXROMEN_INPLACE (AIC7880_EXROMCTL_EXROMEN_MASK << AIC7880_EXROMCTL_EXROMEN_SHIFT)

/*
 * Interrupt line select: the system interrupt number the driver is told the
 * IRQA# pin uses. Reset clears it.
 */
/* intlinsel: rw8, space aic7880_pci_config, reset 0x0; Adaptec AIC-7870 Data
 * Book, PDF pp. 123, 62 (printed 4-54, 3-8); sibling */
#define AIC7880_INTLINSEL_OFFSET                     0x3cu /* inferred */
#define AIC7880_INTLINSEL_INTLS_SHIFT                0 /* inferred */
#define AIC7880_INTLINSEL_INTLS_MASK                 0xffu
#define AIC7880_INTLINSEL_INTLS_INPLACE (AIC7880_INTLINSEL_INTLS_MASK << AIC7880_INTLINSEL_INTLS_SHIFT)

/*
 * Interrupt pin select: 1, the chip uses IRQA#.
 */
/* intpinsel: r8, space aic7880_pci_config, reset 0x1; Adaptec AIC-7870 Data
 * Book, PDF pp. 124, 62 (printed 4-55, 3-8); sibling */
#define AIC7880_INTPINSEL_OFFSET                     0x3du /* inferred */

/*
 * Minimum grant, in 0.25 microsecond units: 8.
 */
/* mingnt: r8, space aic7880_pci_config, reset 0x8; Adaptec AIC-7870 Data Book,
 * PDF pp. 125, 62 (printed 4-56, 3-8); sibling */
#define AIC7880_MINGNT_OFFSET                        0x3eu /* inferred */

/*
 * Maximum latency, in 0.25 microsecond units: 8. The summary diagram (PDF 67)
 * prints bit 27 as one, the description diagram (PDF 126) as zero, which would
 * read 0; the table and the description text say 8.
 */
/* maxlat: r8, space aic7880_pci_config, reset 0x8; Adaptec AIC-7870 Data Book,
 * PDF pp. 126, 62 (printed 4-57, 3-8); sibling */
#define AIC7880_MAXLAT_OFFSET                        0x3fu /* inferred */

/*
 * Device configuration: mode selection. Reset to zero by RST# only; CHIPRST
 * leaves it alone. Bit 7 is a read/write bit with no assigned function in the
 * book; the public Linux driver names it SCBRAMSEL (it writes it on non-Ultra2
 * chips), and the public register layout reads this offset as a 32-bit word.
 * The book numbers 0x41 DEVSTATUS in the same doubleword.
 */
/* devconfig: rw8, space aic7880_pci_config, reset 0x0; Adaptec AIC-7870 Data
 * Book, PDF pp. 127, 128, 62 (printed 4-58, 4-59, 3-8); sibling */
#define AIC7880_DEVCONFIG_OFFSET                     0x40u /* inferred */
#define AIC7880_DEVCONFIG_DECONFIG7_SHIFT            7 /* inferred */
#define AIC7880_DEVCONFIG_DECONFIG7_MASK             0x1u
#define AIC7880_DEVCONFIG_DECONFIG7_INPLACE (AIC7880_DEVCONFIG_DECONFIG7_MASK << AIC7880_DEVCONFIG_DECONFIG7_SHIFT)
#define AIC7880_DEVCONFIG_MRDCEN_SHIFT               6 /* inferred */
#define AIC7880_DEVCONFIG_MRDCEN_MASK                0x1u
#define AIC7880_DEVCONFIG_MRDCEN_INPLACE (AIC7880_DEVCONFIG_MRDCEN_MASK << AIC7880_DEVCONFIG_MRDCEN_SHIFT)
#define AIC7880_DEVCONFIG_EXTSCBTIME_SHIFT           5 /* inferred */
#define AIC7880_DEVCONFIG_EXTSCBTIME_MASK            0x1u
#define AIC7880_DEVCONFIG_EXTSCBTIME_INPLACE (AIC7880_DEVCONFIG_EXTSCBTIME_MASK << AIC7880_DEVCONFIG_EXTSCBTIME_SHIFT)
#define AIC7880_DEVCONFIG_EXTSCBPEN_SHIFT            4 /* inferred */
#define AIC7880_DEVCONFIG_EXTSCBPEN_MASK             0x1u
#define AIC7880_DEVCONFIG_EXTSCBPEN_INPLACE (AIC7880_DEVCONFIG_EXTSCBPEN_MASK << AIC7880_DEVCONFIG_EXTSCBPEN_SHIFT)
#define AIC7880_DEVCONFIG_BERREN_SHIFT               3 /* inferred */
#define AIC7880_DEVCONFIG_BERREN_MASK                0x1u
#define AIC7880_DEVCONFIG_BERREN_INPLACE (AIC7880_DEVCONFIG_BERREN_MASK << AIC7880_DEVCONFIG_BERREN_SHIFT)
#define AIC7880_DEVCONFIG_DACEN_SHIFT                2 /* inferred */
#define AIC7880_DEVCONFIG_DACEN_MASK                 0x1u
#define AIC7880_DEVCONFIG_DACEN_INPLACE (AIC7880_DEVCONFIG_DACEN_MASK << AIC7880_DEVCONFIG_DACEN_SHIFT)
#define AIC7880_DEVCONFIG_STPWLEVEL_SHIFT            1 /* inferred */
#define AIC7880_DEVCONFIG_STPWLEVEL_MASK             0x1u
#define AIC7880_DEVCONFIG_STPWLEVEL_INPLACE (AIC7880_DEVCONFIG_STPWLEVEL_MASK << AIC7880_DEVCONFIG_STPWLEVEL_SHIFT)
#define AIC7880_DEVCONFIG_DIFACTNEGEN_SHIFT          0 /* inferred */
#define AIC7880_DEVCONFIG_DIFACTNEGEN_MASK           0x1u
#define AIC7880_DEVCONFIG_DIFACTNEGEN_INPLACE (AIC7880_DEVCONFIG_DIFACTNEGEN_MASK << AIC7880_DEVCONFIG_DIFACTNEGEN_SHIFT)

/*
 * Device status, the second byte of the doubleword at 0x40: the book numbers
 * its bits 10 to 8. The values depend on the board (the RAMPS#, EXTARBACK# and
 * PCI voltage pins at reset), so no reset value is recorded. The book says bits
 * 7:3 read zero; the public Linux driver names bit 4 (configuration bit 12)
 * REXTVALID, read on Ultra parts to check the external precision resistor, so
 * the AIC-7880 may keep a bit there.
 */
/* devstatus: r8, space aic7880_pci_config, reset unknown; Adaptec AIC-7870 Data
 * Book, PDF pp. 129, 62 (printed 4-60, 3-8); sibling */
#define AIC7880_DEVSTATUS_OFFSET                     0x41u /* inferred */
#define AIC7880_DEVSTATUS_MPORTMODE_SHIFT            2 /* inferred */
#define AIC7880_DEVSTATUS_MPORTMODE_MASK             0x1u
#define AIC7880_DEVSTATUS_MPORTMODE_INPLACE (AIC7880_DEVSTATUS_MPORTMODE_MASK << AIC7880_DEVSTATUS_MPORTMODE_SHIFT)
#define AIC7880_DEVSTATUS_RAMPSM_SHIFT               1 /* inferred */
#define AIC7880_DEVSTATUS_RAMPSM_MASK                0x1u
#define AIC7880_DEVSTATUS_RAMPSM_INPLACE (AIC7880_DEVSTATUS_RAMPSM_MASK << AIC7880_DEVSTATUS_RAMPSM_SHIFT)
#define AIC7880_DEVSTATUS_VOLSENSE_SHIFT             0 /* inferred */
#define AIC7880_DEVSTATUS_VOLSENSE_MASK              0x1u
#define AIC7880_DEVSTATUS_VOLSENSE_INPLACE (AIC7880_DEVSTATUS_VOLSENSE_MASK << AIC7880_DEVSTATUS_VOLSENSE_SHIFT)

/*
 * SCSI control signal write, the write side of offset 0x03. Only the signals
 * appropriate to the current mode (initiator, target or SCAM) reach the bus.
 * The three upper bits are the phase expected on the next REQ in initiator
 * mode. Every bit is cleared by chip reset, SCSI bus reset and bus free.
 */
/* scsisigo: w8, space aic7880_wr, reset 0x0; Adaptec AIC-7870 Data Book, PDF
 * pp. 78, 58, 64 (printed 4-9, 3-4, 3-10); sibling */
#define AIC7880_SCSISIGO_OFFSET                      0x3u /* inferred */
#define AIC7880_SCSISIGO_CDO_SHIFT                   7 /* inferred */
#define AIC7880_SCSISIGO_CDO_MASK                    0x1u
#define AIC7880_SCSISIGO_CDO_INPLACE (AIC7880_SCSISIGO_CDO_MASK << AIC7880_SCSISIGO_CDO_SHIFT)
#define AIC7880_SCSISIGO_IOO_SHIFT                   6 /* inferred */
#define AIC7880_SCSISIGO_IOO_MASK                    0x1u
#define AIC7880_SCSISIGO_IOO_INPLACE (AIC7880_SCSISIGO_IOO_MASK << AIC7880_SCSISIGO_IOO_SHIFT)
#define AIC7880_SCSISIGO_MSGO_SHIFT                  5 /* inferred */
#define AIC7880_SCSISIGO_MSGO_MASK                   0x1u
#define AIC7880_SCSISIGO_MSGO_INPLACE (AIC7880_SCSISIGO_MSGO_MASK << AIC7880_SCSISIGO_MSGO_SHIFT)
#define AIC7880_SCSISIGO_ATNO_SHIFT                  4 /* inferred */
#define AIC7880_SCSISIGO_ATNO_MASK                   0x1u
#define AIC7880_SCSISIGO_ATNO_INPLACE (AIC7880_SCSISIGO_ATNO_MASK << AIC7880_SCSISIGO_ATNO_SHIFT)
#define AIC7880_SCSISIGO_SELO_SHIFT                  3 /* inferred */
#define AIC7880_SCSISIGO_SELO_MASK                   0x1u
#define AIC7880_SCSISIGO_SELO_INPLACE (AIC7880_SCSISIGO_SELO_MASK << AIC7880_SCSISIGO_SELO_SHIFT)
#define AIC7880_SCSISIGO_BSYO_SHIFT                  2 /* inferred */
#define AIC7880_SCSISIGO_BSYO_MASK                   0x1u
#define AIC7880_SCSISIGO_BSYO_INPLACE (AIC7880_SCSISIGO_BSYO_MASK << AIC7880_SCSISIGO_BSYO_SHIFT)
#define AIC7880_SCSISIGO_REQO_SHIFT                  1 /* inferred */
#define AIC7880_SCSISIGO_REQO_MASK                   0x1u
#define AIC7880_SCSISIGO_REQO_INPLACE (AIC7880_SCSISIGO_REQO_MASK << AIC7880_SCSISIGO_REQO_SHIFT)
#define AIC7880_SCSISIGO_ACKO_SHIFT                  0 /* inferred */
#define AIC7880_SCSISIGO_ACKO_MASK                   0x1u
#define AIC7880_SCSISIGO_ACKO_INPLACE (AIC7880_SCSISIGO_ACKO_MASK << AIC7880_SCSISIGO_ACKO_SHIFT)

/*
 * Clear SCSI interrupt 0, the write side of offset 0x0b. A one written to a bit
 * clears the matching SSTAT0 interrupt bit; a zero has no effect.
 */
/* clrsint0: w8, space aic7880_wr, reset unknown; Adaptec AIC-7870 Data Book,
 * PDF pp. 83, 58 (printed 4-14, 3-4); sibling */
#define AIC7880_CLRSINT0_OFFSET                      0xbu /* inferred */
#define AIC7880_CLRSINT0_CLRSELDO_SHIFT              6 /* inferred */
#define AIC7880_CLRSINT0_CLRSELDO_MASK               0x1u
#define AIC7880_CLRSINT0_CLRSELDO_INPLACE (AIC7880_CLRSINT0_CLRSELDO_MASK << AIC7880_CLRSINT0_CLRSELDO_SHIFT)
#define AIC7880_CLRSINT0_CLRSELDI_SHIFT              5 /* inferred */
#define AIC7880_CLRSINT0_CLRSELDI_MASK               0x1u
#define AIC7880_CLRSINT0_CLRSELDI_INPLACE (AIC7880_CLRSINT0_CLRSELDI_MASK << AIC7880_CLRSINT0_CLRSELDI_SHIFT)
#define AIC7880_CLRSINT0_CLRSELINGO_SHIFT            4 /* inferred */
#define AIC7880_CLRSINT0_CLRSELINGO_MASK             0x1u
#define AIC7880_CLRSINT0_CLRSELINGO_INPLACE (AIC7880_CLRSINT0_CLRSELINGO_MASK << AIC7880_CLRSINT0_CLRSELINGO_SHIFT)
#define AIC7880_CLRSINT0_CLRSWRAP_SHIFT              3 /* inferred */
#define AIC7880_CLRSINT0_CLRSWRAP_MASK               0x1u
#define AIC7880_CLRSINT0_CLRSWRAP_INPLACE (AIC7880_CLRSINT0_CLRSWRAP_MASK << AIC7880_CLRSINT0_CLRSWRAP_SHIFT)
#define AIC7880_CLRSINT0_CLRSPIORDY_SHIFT            1 /* inferred */
#define AIC7880_CLRSINT0_CLRSPIORDY_MASK             0x1u
#define AIC7880_CLRSINT0_CLRSPIORDY_INPLACE (AIC7880_CLRSINT0_CLRSPIORDY_MASK << AIC7880_CLRSINT0_CLRSPIORDY_SHIFT)

/*
 * Clear SCSI interrupt 1, the write side of offset 0x0c. A one written to a bit
 * clears the matching SSTAT1 interrupt bit; a zero has no effect.
 */
/* clrsint1: w8, space aic7880_wr, reset unknown; Adaptec AIC-7870 Data Book,
 * PDF pp. 85, 58 (printed 4-16, 3-4); sibling */
#define AIC7880_CLRSINT1_OFFSET                      0xcu /* inferred */
#define AIC7880_CLRSINT1_CLRSELTIMO_SHIFT            7 /* inferred */
#define AIC7880_CLRSINT1_CLRSELTIMO_MASK             0x1u
#define AIC7880_CLRSINT1_CLRSELTIMO_INPLACE (AIC7880_CLRSINT1_CLRSELTIMO_MASK << AIC7880_CLRSINT1_CLRSELTIMO_SHIFT)
#define AIC7880_CLRSINT1_CLRATNO_SHIFT               6 /* inferred */
#define AIC7880_CLRSINT1_CLRATNO_MASK                0x1u
#define AIC7880_CLRSINT1_CLRATNO_INPLACE (AIC7880_CLRSINT1_CLRATNO_MASK << AIC7880_CLRSINT1_CLRATNO_SHIFT)
#define AIC7880_CLRSINT1_CLRSCSIRSTI_SHIFT           5 /* inferred */
#define AIC7880_CLRSINT1_CLRSCSIRSTI_MASK            0x1u
#define AIC7880_CLRSINT1_CLRSCSIRSTI_INPLACE (AIC7880_CLRSINT1_CLRSCSIRSTI_MASK << AIC7880_CLRSINT1_CLRSCSIRSTI_SHIFT)
#define AIC7880_CLRSINT1_CLRBUSFREE_SHIFT            3 /* inferred */
#define AIC7880_CLRSINT1_CLRBUSFREE_MASK             0x1u
#define AIC7880_CLRSINT1_CLRBUSFREE_INPLACE (AIC7880_CLRSINT1_CLRBUSFREE_MASK << AIC7880_CLRSINT1_CLRBUSFREE_SHIFT)
#define AIC7880_CLRSINT1_CLRSCSIPERR_SHIFT           2 /* inferred */
#define AIC7880_CLRSINT1_CLRSCSIPERR_MASK            0x1u
#define AIC7880_CLRSINT1_CLRSCSIPERR_INPLACE (AIC7880_CLRSINT1_CLRSCSIPERR_MASK << AIC7880_CLRSINT1_CLRSCSIPERR_SHIFT)
#define AIC7880_CLRSINT1_CLRPHASECHG_SHIFT           1 /* inferred */
#define AIC7880_CLRSINT1_CLRPHASECHG_MASK            0x1u
#define AIC7880_CLRSINT1_CLRPHASECHG_INPLACE (AIC7880_CLRSINT1_CLRPHASECHG_MASK << AIC7880_CLRSINT1_CLRPHASECHG_SHIFT)
#define AIC7880_CLRSINT1_CLRREQINIT_SHIFT            0 /* inferred */
#define AIC7880_CLRSINT1_CLRREQINIT_MASK             0x1u
#define AIC7880_CLRSINT1_CLRREQINIT_INPLACE (AIC7880_CLRSINT1_CLRREQINIT_MASK << AIC7880_CLRSINT1_CLRREQINIT_SHIFT)

/*
 * No destination, the write side of offset 0x6a: a write changes no location
 * and the byte is discarded.
 */
/* none: w8, space aic7880_wr, reset unknown; Adaptec AIC-7870 Data Book, PDF
 * pp. 103, 60 (printed 4-34, 3-6); sibling */
#define AIC7880_NONE_OFFSET                          0x6au /* inferred */

/*
 * Destination index indirect: a write goes to the address in DINDEX, then
 * DINDEX increments. Usable only by the sequencer, not by the host.
 */
/* dindir: w8, space aic7880_wr, reset unknown; Adaptec AIC-7870 Data Book, PDF
 * pp. 104, 60 (printed 4-35, 3-6); sibling */
#define AIC7880_DINDIR_OFFSET                        0x6du /* inferred */

/*
 * Clear interrupt, the write side of offset 0x92. A one written to a bit clears
 * the matching INTSTAT cause; the bits self-clear and read zero, and the
 * sequencer cannot write this register. Reset forces every clear bit active.
 */
/* clrint: w8, space aic7880_wr, reset unknown; Adaptec AIC-7870 Data Book, PDF
 * pp. 143, 61 (printed 4-74, 3-7); sibling */
#define AIC7880_CLRINT_OFFSET                        0x92u /* inferred */
#define AIC7880_CLRINT_CLRPARERR_SHIFT               4 /* inferred */
#define AIC7880_CLRINT_CLRPARERR_MASK                0x1u
#define AIC7880_CLRINT_CLRPARERR_INPLACE (AIC7880_CLRINT_CLRPARERR_MASK << AIC7880_CLRINT_CLRPARERR_SHIFT)
#define AIC7880_CLRINT_CLRBRKADRINT_SHIFT            3 /* inferred */
#define AIC7880_CLRINT_CLRBRKADRINT_MASK             0x1u
#define AIC7880_CLRINT_CLRBRKADRINT_INPLACE (AIC7880_CLRINT_CLRBRKADRINT_MASK << AIC7880_CLRINT_CLRBRKADRINT_SHIFT)
#define AIC7880_CLRINT_CLRSCSIINT_SHIFT              2 /* inferred */
#define AIC7880_CLRINT_CLRSCSIINT_MASK               0x1u
#define AIC7880_CLRINT_CLRSCSIINT_INPLACE (AIC7880_CLRINT_CLRSCSIINT_MASK << AIC7880_CLRINT_CLRSCSIINT_SHIFT)
#define AIC7880_CLRINT_CLRCMDINT_SHIFT               1 /* inferred */
#define AIC7880_CLRINT_CLRCMDINT_MASK                0x1u
#define AIC7880_CLRINT_CLRCMDINT_INPLACE (AIC7880_CLRINT_CLRCMDINT_MASK << AIC7880_CLRINT_CLRCMDINT_SHIFT)
#define AIC7880_CLRINT_CLRSEQINT_SHIFT               0 /* inferred */
#define AIC7880_CLRINT_CLRSEQINT_MASK                0x1u
#define AIC7880_CLRINT_CLRSEQINT_INPLACE (AIC7880_CLRINT_CLRSEQINT_MASK << AIC7880_CLRINT_CLRSEQINT_SHIFT)

/*
 * One sequencer instruction word in the layout the public driver downloads to
 * the pre-Ultra2 parts: 29 bits used, written to SEQRAM as four bytes, least
 * significant first. The ALU and shift forms (opcodes 0 to 7). Bits 31:29 are
 * not used. The public Linux download code rewrites BMOV (6) to AND with 0xff
 * on chips without a command channel, which the AIC-7880 feature set lacks, and
 * rejects MVI16 (7), so neither is downloaded for this chip.
 */
/* word SEQ_ALU_INSTRUCTION: 32 bits; Linux drivers/scsi/aic7xxx (Library
 * checkout db2ddb87143519e20a95aa36c60b36107b736a58), the sequencer download
 * code; the opcode map from the same driver tree's assembler opcode table;
 * instruction RAM 512 words of 29 bits, Adaptec AIC-7870 Data Book PDF p. 4
 * (printed 1-5); sibling */
#define AIC7880_SEQ_ALU_INSTRUCTION_WIDTH            32 /* inferred */
#define AIC7880_SEQ_ALU_INSTRUCTION_OPCODE_SHIFT     25 /* inferred */
#define AIC7880_SEQ_ALU_INSTRUCTION_OPCODE_MASK      0xfu
#define AIC7880_SEQ_ALU_INSTRUCTION_OPCODE_INPLACE (AIC7880_SEQ_ALU_INSTRUCTION_OPCODE_MASK << AIC7880_SEQ_ALU_INSTRUCTION_OPCODE_SHIFT)
#define AIC7880_SEQ_ALU_INSTRUCTION_OPCODE_OR        0 /* inferred */
#define AIC7880_SEQ_ALU_INSTRUCTION_OPCODE_AND       1 /* inferred */
#define AIC7880_SEQ_ALU_INSTRUCTION_OPCODE_XOR       2 /* inferred */
#define AIC7880_SEQ_ALU_INSTRUCTION_OPCODE_ADD       3 /* inferred */
#define AIC7880_SEQ_ALU_INSTRUCTION_OPCODE_ADC       4 /* inferred */
#define AIC7880_SEQ_ALU_INSTRUCTION_OPCODE_ROL       5 /* inferred */
#define AIC7880_SEQ_ALU_INSTRUCTION_OPCODE_BMOV      6 /* inferred */
#define AIC7880_SEQ_ALU_INSTRUCTION_OPCODE_MVI16     7 /* inferred */
#define AIC7880_SEQ_ALU_INSTRUCTION_RET_SHIFT        24 /* inferred */
#define AIC7880_SEQ_ALU_INSTRUCTION_RET_MASK         0x1u
#define AIC7880_SEQ_ALU_INSTRUCTION_RET_INPLACE (AIC7880_SEQ_ALU_INSTRUCTION_RET_MASK << AIC7880_SEQ_ALU_INSTRUCTION_RET_SHIFT)
#define AIC7880_SEQ_ALU_INSTRUCTION_DESTINATION_SHIFT 16 /* inferred */
#define AIC7880_SEQ_ALU_INSTRUCTION_DESTINATION_MASK 0xffu
#define AIC7880_SEQ_ALU_INSTRUCTION_DESTINATION_INPLACE (AIC7880_SEQ_ALU_INSTRUCTION_DESTINATION_MASK << AIC7880_SEQ_ALU_INSTRUCTION_DESTINATION_SHIFT)
#define AIC7880_SEQ_ALU_INSTRUCTION_SOURCE_SHIFT     8 /* inferred */
#define AIC7880_SEQ_ALU_INSTRUCTION_SOURCE_MASK      0xffu
#define AIC7880_SEQ_ALU_INSTRUCTION_SOURCE_INPLACE (AIC7880_SEQ_ALU_INSTRUCTION_SOURCE_MASK << AIC7880_SEQ_ALU_INSTRUCTION_SOURCE_SHIFT)
#define AIC7880_SEQ_ALU_INSTRUCTION_IMMEDIATE_SHIFT  0 /* inferred */
#define AIC7880_SEQ_ALU_INSTRUCTION_IMMEDIATE_MASK   0xffu
#define AIC7880_SEQ_ALU_INSTRUCTION_IMMEDIATE_INPLACE (AIC7880_SEQ_ALU_INSTRUCTION_IMMEDIATE_MASK << AIC7880_SEQ_ALU_INSTRUCTION_IMMEDIATE_SHIFT)

/*
 * One sequencer instruction word of the branch forms (opcodes 8 to 15), in the
 * pre-Ultra2 download layout: the branch address takes the destination field's
 * bits, nine bits for 512 words. Bits 31:29 are not used.
 */
/* word SEQ_BRANCH_INSTRUCTION: 32 bits; Linux drivers/scsi/aic7xxx (Library
 * checkout db2ddb87143519e20a95aa36c60b36107b736a58), the sequencer download
 * code; the opcode map from the same driver tree's assembler opcode table;
 * instruction RAM 512 words of 29 bits, Adaptec AIC-7870 Data Book PDF p. 4
 * (printed 1-5); sibling */
#define AIC7880_SEQ_BRANCH_INSTRUCTION_WIDTH         32 /* inferred */
#define AIC7880_SEQ_BRANCH_INSTRUCTION_OPCODE_SHIFT  25 /* inferred */
#define AIC7880_SEQ_BRANCH_INSTRUCTION_OPCODE_MASK   0xfu
#define AIC7880_SEQ_BRANCH_INSTRUCTION_OPCODE_INPLACE (AIC7880_SEQ_BRANCH_INSTRUCTION_OPCODE_MASK << AIC7880_SEQ_BRANCH_INSTRUCTION_OPCODE_SHIFT)
#define AIC7880_SEQ_BRANCH_INSTRUCTION_OPCODE_JMP    8 /* inferred */
#define AIC7880_SEQ_BRANCH_INSTRUCTION_OPCODE_JC     9 /* inferred */
#define AIC7880_SEQ_BRANCH_INSTRUCTION_OPCODE_JNC    10 /* inferred */
#define AIC7880_SEQ_BRANCH_INSTRUCTION_OPCODE_CALL   11 /* inferred */
#define AIC7880_SEQ_BRANCH_INSTRUCTION_OPCODE_JNE    12 /* inferred */
#define AIC7880_SEQ_BRANCH_INSTRUCTION_OPCODE_JNZ    13 /* inferred */
#define AIC7880_SEQ_BRANCH_INSTRUCTION_OPCODE_JE     14 /* inferred */
#define AIC7880_SEQ_BRANCH_INSTRUCTION_OPCODE_JZ     15 /* inferred */
#define AIC7880_SEQ_BRANCH_INSTRUCTION_ADDRESS_SHIFT 16 /* inferred */
#define AIC7880_SEQ_BRANCH_INSTRUCTION_ADDRESS_MASK  0x1ffu
#define AIC7880_SEQ_BRANCH_INSTRUCTION_ADDRESS_INPLACE (AIC7880_SEQ_BRANCH_INSTRUCTION_ADDRESS_MASK << AIC7880_SEQ_BRANCH_INSTRUCTION_ADDRESS_SHIFT)
#define AIC7880_SEQ_BRANCH_INSTRUCTION_SOURCE_SHIFT  8 /* inferred */
#define AIC7880_SEQ_BRANCH_INSTRUCTION_SOURCE_MASK   0xffu
#define AIC7880_SEQ_BRANCH_INSTRUCTION_SOURCE_INPLACE (AIC7880_SEQ_BRANCH_INSTRUCTION_SOURCE_MASK << AIC7880_SEQ_BRANCH_INSTRUCTION_SOURCE_SHIFT)
#define AIC7880_SEQ_BRANCH_INSTRUCTION_IMMEDIATE_SHIFT 0 /* inferred */
#define AIC7880_SEQ_BRANCH_INSTRUCTION_IMMEDIATE_MASK 0xffu
#define AIC7880_SEQ_BRANCH_INSTRUCTION_IMMEDIATE_INPLACE (AIC7880_SEQ_BRANCH_INSTRUCTION_IMMEDIATE_MASK << AIC7880_SEQ_BRANCH_INSTRUCTION_IMMEDIATE_SHIFT)

#define AIC7880_PHASE_MASK                           0xe0u /* inferred */
#define AIC7880_P_COMMAND                            0x80u /* inferred */
#define AIC7880_P_DATAIN                             0x40u /* inferred */
#define AIC7880_P_DATAOUT                            0x0u /* inferred */
#define AIC7880_P_MESGIN                             0xe0u /* inferred */
#define AIC7880_P_MESGOUT                            0xa0u /* inferred */
#define AIC7880_P_STATUS                             0xc0u /* inferred */
#define AIC7880_STACK_SIZE                           0x4u /* inferred */

#endif /* AIC7880_GEN_H */
