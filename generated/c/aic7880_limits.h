/* generated from devices/aic7880/registers-extra.toml by defs-gen - do not
 * edit, change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 d2baac2f4b6229c1dfc7b353eacdcc0acd2154e71c369ddd5f13d89f936922d1 */
/* Adaptec AIC-7880 SCSI controller on the O2: identity and storage sizes */
#ifndef AIC7880_LIMIT_GEN_H
#define AIC7880_LIMIT_GEN_H

#include <stdint.h>


#define AIC7880_LIMIT_DATA_FIFO_BYTES                0x100u /* inferred */
#define AIC7880_LIMIT_PCI_DEVICE_ID                  0x8078u /* established */
#define AIC7880_LIMIT_PCI_VENDOR_ID                  0x9004u /* established */
#define AIC7880_LIMIT_QUEUE_ENTRIES_EXTERNAL         0xffu /* inferred */
#define AIC7880_LIMIT_QUEUE_ENTRIES_INTERNAL         0x10u /* inferred */
#define AIC7880_LIMIT_QUEUE_IN_EMPTY_FILL            0xffu /* established */
#define AIC7880_LIMIT_REGISTER_BLOCK_BYTES           0x100u /* inferred */
#define AIC7880_LIMIT_RESET_DELAY_ROUNDS             0xfa0u /* established */
#define AIC7880_LIMIT_SCB_DOORBELL_SCRATCH_OFFSET    0x41u /* established */
#define AIC7880_LIMIT_SCB_PAGES_EXTERNAL_MAX         0x100u /* inferred */
#define AIC7880_LIMIT_SCB_PAGES_INTERNAL             0x10u /* inferred */
#define AIC7880_LIMIT_SCB_PAGE_BYTES                 0x20u /* inferred */
#define AIC7880_LIMIT_SCRATCH_RAM_BYTES              0x40u /* inferred */
#define AIC7880_LIMIT_SCSI_FIFO_BYTES                0x10u /* inferred */
#define AIC7880_LIMIT_SEQUENCER_WORDS                0x200u /* inferred */
#define AIC7880_LIMIT_SEQUENCER_WORD_BITS            0x1du /* inferred */
#define AIC7880_LIMIT_SEQUENCER_WORD_BYTES           0x4u /* inferred */

#endif /* AIC7880_LIMIT_GEN_H */
