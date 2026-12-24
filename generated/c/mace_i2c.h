/* generated from devices/mace_i2c/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 fb0644220b008313cdddb5cbbac8deba5bd7b509608bd0123a2ba25ea8207d84 */
/* O2 MACE two-wire (I2C) bus interface */
#ifndef MACE_I2C_GEN_H
#define MACE_I2C_GEN_H

#include <stdint.h>


/*
 * Bus configuration and reset, bits 5:0 (established, printed pages 150 and
 * 151, tables 76 and 79). Bits 0 to 3 are read/write and reset to zero. Bits 4
 * and 5 are read-only input levels with no fixed reset value, so the register
 * has no single reset value and the generated reset column reads unknown (table
 * 79 marks bits 4 and 5 X; bits 3:0 are zero after reset). The shipped IRIX
 * video driver's configuration helper reads it and writes it back with the bits
 * selected by its mask replaced, only the low four bits; it writes 1 to request
 * a bus reset.
 */
/* config: rw64, reset unknown; published MACE 2.0 I/O ASIC specification
 * (printed pages 149 to 156 and 181; pages 151 to 156 are the example source of
 * the bus engine) */
#define MACE_I2C_CONFIG_OFFSET                       0x0u /* established */
#define MACE_I2C_CONFIG_CLOCK_IN_SHIFT               5 /* established */
#define MACE_I2C_CONFIG_CLOCK_IN_MASK                0x1ull
#define MACE_I2C_CONFIG_CLOCK_IN_INPLACE (MACE_I2C_CONFIG_CLOCK_IN_MASK << MACE_I2C_CONFIG_CLOCK_IN_SHIFT)
#define MACE_I2C_CONFIG_DATA_IN_SHIFT                4 /* established */
#define MACE_I2C_CONFIG_DATA_IN_MASK                 0x1ull
#define MACE_I2C_CONFIG_DATA_IN_INPLACE (MACE_I2C_CONFIG_DATA_IN_MASK << MACE_I2C_CONFIG_DATA_IN_SHIFT)
#define MACE_I2C_CONFIG_CLOCK_PIN_OVERRIDE_SHIFT     3 /* established */
#define MACE_I2C_CONFIG_CLOCK_PIN_OVERRIDE_MASK      0x1ull
#define MACE_I2C_CONFIG_CLOCK_PIN_OVERRIDE_INPLACE (MACE_I2C_CONFIG_CLOCK_PIN_OVERRIDE_MASK << MACE_I2C_CONFIG_CLOCK_PIN_OVERRIDE_SHIFT)
#define MACE_I2C_CONFIG_DATA_PIN_OVERRIDE_SHIFT      2 /* established */
#define MACE_I2C_CONFIG_DATA_PIN_OVERRIDE_MASK       0x1ull
#define MACE_I2C_CONFIG_DATA_PIN_OVERRIDE_INPLACE (MACE_I2C_CONFIG_DATA_PIN_OVERRIDE_MASK << MACE_I2C_CONFIG_DATA_PIN_OVERRIDE_SHIFT)
#define MACE_I2C_CONFIG_FAST_MODE_SHIFT              1 /* established */
#define MACE_I2C_CONFIG_FAST_MODE_MASK               0x1ull
#define MACE_I2C_CONFIG_FAST_MODE_INPLACE (MACE_I2C_CONFIG_FAST_MODE_MASK << MACE_I2C_CONFIG_FAST_MODE_SHIFT)
#define MACE_I2C_CONFIG_RESET_SHIFT                  0 /* established */
#define MACE_I2C_CONFIG_RESET_MASK                   0x1ull
#define MACE_I2C_CONFIG_RESET_INPLACE (MACE_I2C_CONFIG_RESET_MASK << MACE_I2C_CONFIG_RESET_SHIFT)

/*
 * Labelled reserved in the register table, typed RW, bits 5:0, with the note
 * that it aliases the configuration register above (established, printed page
 * 150, table 76). Its reset is the configuration register's. No held software
 * accesses it.
 */
/* config_alias: rw64, reset unknown; published MACE 2.0 I/O ASIC specification
 * (printed pages 149 to 156 and 181; pages 151 to 156 are the example source of
 * the bus engine) */
#define MACE_I2C_CONFIG_ALIAS_OFFSET                 0x8u /* established */

/*
 * Control and status, bits 7:0. Bits 0, 1 and 2 are read/write; bits 4, 5 and 7
 * are read-only status; bits 3 and 6 are reserved read-only, kept for
 * compatibility with the VINO interface (established, printed page 150, table
 * 77). Every bit resets to zero. The shipped IRIX video driver's transfer
 * routines poll the status bits; it writes 1, 3 and 5 as commands, whose
 * meanings the reading of the IRIX kernel's video driver infers.
 */
/* control: rw64, reset 0x0; census: 13 sites, 4 routines */
#define MACE_I2C_CONTROL_OFFSET                      0x10u /* established */
#define MACE_I2C_CONTROL_BUS_ERROR_SHIFT             7 /* established */
#define MACE_I2C_CONTROL_BUS_ERROR_MASK              0x1ull
#define MACE_I2C_CONTROL_BUS_ERROR_INPLACE (MACE_I2C_CONTROL_BUS_ERROR_MASK << MACE_I2C_CONTROL_BUS_ERROR_SHIFT)
#define MACE_I2C_CONTROL_ACK_MISSING_SHIFT           5 /* established */
#define MACE_I2C_CONTROL_ACK_MISSING_MASK            0x1ull
#define MACE_I2C_CONTROL_ACK_MISSING_INPLACE (MACE_I2C_CONTROL_ACK_MISSING_MASK << MACE_I2C_CONTROL_ACK_MISSING_SHIFT)
#define MACE_I2C_CONTROL_TRANSFER_BUSY_SHIFT         4 /* established */
#define MACE_I2C_CONTROL_TRANSFER_BUSY_MASK          0x1ull
#define MACE_I2C_CONTROL_TRANSFER_BUSY_INPLACE (MACE_I2C_CONTROL_TRANSFER_BUSY_MASK << MACE_I2C_CONTROL_TRANSFER_BUSY_SHIFT)
#define MACE_I2C_CONTROL_HOLD_SHIFT                  2 /* established */
#define MACE_I2C_CONTROL_HOLD_MASK                   0x1ull
#define MACE_I2C_CONTROL_HOLD_INPLACE (MACE_I2C_CONTROL_HOLD_MASK << MACE_I2C_CONTROL_HOLD_SHIFT)
#define MACE_I2C_CONTROL_DIRECTION_SHIFT             1 /* established */
#define MACE_I2C_CONTROL_DIRECTION_MASK              0x1ull
#define MACE_I2C_CONTROL_DIRECTION_INPLACE (MACE_I2C_CONTROL_DIRECTION_MASK << MACE_I2C_CONTROL_DIRECTION_SHIFT)
#define MACE_I2C_CONTROL_FORCE_IDLE_SHIFT            0 /* established */
#define MACE_I2C_CONTROL_FORCE_IDLE_MASK             0x1ull
#define MACE_I2C_CONTROL_FORCE_IDLE_INPLACE (MACE_I2C_CONTROL_FORCE_IDLE_MASK << MACE_I2C_CONTROL_FORCE_IDLE_SHIFT)

/*
 * Bus data, bits 7:0, reset to zero (established, printed page 150, table 78).
 * The register text says a write starts a write cycle when control bit 1 is
 * one, and a read starts a new read cycle. Control bit 1 is one for read in
 * table 77 (printed page 150), so the two tables disagree about the write case.
 * The VINO specification has the same sentence and the same control table, and
 * IRIX sends every byte with bit 1 clear, so the control table's sense is used;
 * what a data write with bit 1 set does on silicon is unknown. The shipped IRIX
 * video driver's read and write routines store the chip address byte and the
 * register number byte through it and read it back after the transfer.
 */
/* data: rw64, reset 0x0; census: 5 sites, 1 routines */
#define MACE_I2C_DATA_OFFSET                         0x18u /* established */
#define MACE_I2C_DATA_BYTE_SHIFT                     0 /* established */
#define MACE_I2C_DATA_BYTE_MASK                      0xffull
#define MACE_I2C_DATA_BYTE_INPLACE (MACE_I2C_DATA_BYTE_MASK << MACE_I2C_DATA_BYTE_SHIFT)

/* established */
#define MACE_I2C_BASE                                0x1f330000u

#endif /* MACE_I2C_GEN_H */
