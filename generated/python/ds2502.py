"""generated from devices/ds2502/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 867fad32182b83e7fed4265948039a3a35d91743874aac594f0fc2a93160f188
Maxim DS2502 1 Kbit add-only 1-Wire memory: ROM, commands, memory layout and timing"""

UNIT = 'ds2502'
REGISTERS = {'data_byte': {'offset': 0, 'access': 'rw', 'width': 8, 'count': 128, 'stride': 1, 'space': 'data', 'reset': 255, 'grade': 'established'}, 'rom_family_code': {'offset': 0, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': 'rom', 'reset': 9, 'grade': 'established'}, 'rom_serial': {'offset': 1, 'access': 'r', 'width': 8, 'count': 6, 'stride': 1, 'space': 'rom', 'reset': 'unknown', 'grade': 'established'}, 'rom_crc': {'offset': 7, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': 'rom', 'reset': 'unknown', 'grade': 'established'}, 'scratchpad': {'offset': 0, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'scratch', 'reset': 'unknown', 'grade': 'established'}, 'status_write_protect': {'offset': 0, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'status', 'reset': 255, 'grade': 'established'}, 'status_redirect': {'offset': 1, 'access': 'rw', 'width': 8, 'count': 4, 'stride': 1, 'space': 'status', 'reset': 255, 'grade': 'established'}, 'status_reserved': {'offset': 5, 'access': 'rw', 'width': 8, 'count': 2, 'stride': 1, 'space': 'status', 'reset': 255, 'grade': 'established'}, 'status_factory': {'offset': 7, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': 'status', 'reset': 0, 'grade': 'established'}}
WORDS = {'ADDRESS': {'width': 16, 'grade': 'established'}}
FIELDS = {'data_byte': {'value': (7, 0)}, 'rom_family_code': {}, 'rom_serial': {}, 'rom_crc': {}, 'scratchpad': {}, 'status_write_protect': {'used_pages': (7, 4), 'protect_page3': (3, 3), 'protect_page2': (2, 2), 'protect_page1': (1, 1), 'protect_page0': (0, 0)}, 'status_redirect': {'new_page_complement': (7, 0)}, 'status_reserved': {}, 'status_factory': {}, 'ADDRESS': {'forced_zero': (15, 7), 'byte_address': (6, 0)}}
ENUMS = {}
FIELD_ENUM = {}
CONSTANTS = {'DS2502_ADDRESS_MAX': {'value': 127, 'count': 1, 'stride': 1}, 'DS2502_BLANK_BYTE': {'value': 255, 'count': 1, 'stride': 1}, 'DS2502_BUS_LOW_RESET_US': {'value': 120, 'count': 1, 'stride': 1}, 'DS2502_BUS_RATE_MAX_BPS': {'value': 16300, 'count': 1, 'stride': 1}, 'DS2502_CMD_MATCH_ROM': {'value': 85, 'count': 1, 'stride': 1}, 'DS2502_CMD_READ_DATA_CRC': {'value': 195, 'count': 1, 'stride': 1}, 'DS2502_CMD_READ_MEMORY': {'value': 240, 'count': 1, 'stride': 1}, 'DS2502_CMD_READ_ROM': {'value': 51, 'count': 1, 'stride': 1}, 'DS2502_CMD_READ_STATUS': {'value': 170, 'count': 1, 'stride': 1}, 'DS2502_CMD_SEARCH_ROM': {'value': 240, 'count': 1, 'stride': 1}, 'DS2502_CMD_SKIP_ROM': {'value': 204, 'count': 1, 'stride': 1}, 'DS2502_CMD_WRITE_MEMORY': {'value': 15, 'count': 1, 'stride': 1}, 'DS2502_CMD_WRITE_STATUS': {'value': 85, 'count': 1, 'stride': 1}, 'DS2502_CRC16_POLY': {'value': 32773, 'count': 1, 'stride': 1}, 'DS2502_CRC16_VALID': {'value': 45057, 'count': 1, 'stride': 1}, 'DS2502_CRC8_HEADER_BYTES': {'value': 3, 'count': 1, 'stride': 1}, 'DS2502_CRC8_POLY_REFLECTED': {'value': 140, 'count': 1, 'stride': 1}, 'DS2502_CRC8_ROM_BYTES': {'value': 7, 'count': 1, 'stride': 1}, 'DS2502_CRC8_STATUS_BYTES': {'value': 8, 'count': 1, 'stride': 1}, 'DS2502_CRC_INIT': {'value': 0, 'count': 1, 'stride': 1}, 'DS2502_CRC_POLY': {'value': 49, 'count': 1, 'stride': 1}, 'DS2502_EPROM_BYTES': {'value': 128, 'count': 1, 'stride': 1}, 'DS2502_FAMILY_CODE': {'value': 9, 'count': 1, 'stride': 1}, 'DS2502_FAMILY_CODE_UNW': {'value': 137, 'count': 1, 'stride': 1}, 'DS2502_PAGE0_BASE': {'value': 0, 'count': 1, 'stride': 1}, 'DS2502_PAGE1_BASE': {'value': 32, 'count': 1, 'stride': 1}, 'DS2502_PAGE2_BASE': {'value': 64, 'count': 1, 'stride': 1}, 'DS2502_PAGE3_BASE': {'value': 96, 'count': 1, 'stride': 1}, 'DS2502_PAGE_BYTES': {'value': 32, 'count': 1, 'stride': 1}, 'DS2502_PAGE_COUNT': {'value': 4, 'count': 1, 'stride': 1}, 'DS2502_PROGRAM_CURRENT_MIN_MA': {'value': 10, 'count': 1, 'stride': 1}, 'DS2502_PROGRAM_PULSE_US': {'value': 480, 'count': 1, 'stride': 1}, 'DS2502_REDIRECT_NONE': {'value': 255, 'count': 1, 'stride': 1}, 'DS2502_ROM_BITS': {'value': 64, 'count': 1, 'stride': 1}, 'DS2502_SERIAL_BITS': {'value': 48, 'count': 1, 'stride': 1}, 'DS2502_STATUS_BYTES': {'value': 8, 'count': 1, 'stride': 1}, 'DS2502_STATUS_FACTORY_LAST': {'value': 0, 'count': 1, 'stride': 1}, 'DS2502_STATUS_PROGRAMMABLE_BYTES': {'value': 7, 'count': 1, 'stride': 1}, 'DS2502_STATUS_WP_MASK': {'value': 15, 'count': 1, 'stride': 1}, 'DS2502_T_DP_MIN_US': {'value': 5, 'count': 1, 'stride': 1}, 'DS2502_T_DV_MIN_US': {'value': 5, 'count': 1, 'stride': 1}, 'DS2502_T_FP_MAX_NS': {'value': 5000, 'count': 1, 'stride': 1}, 'DS2502_T_FP_MIN_NS': {'value': 500, 'count': 1, 'stride': 1}, 'DS2502_T_LOW0_MIN_US': {'value': 60, 'count': 1, 'stride': 1}, 'DS2502_T_LOW1_MAX_US': {'value': 15, 'count': 1, 'stride': 1}, 'DS2502_T_LOW1_MIN_US': {'value': 1, 'count': 1, 'stride': 1}, 'DS2502_T_LOWR_MAX_US': {'value': 15, 'count': 1, 'stride': 1}, 'DS2502_T_LOWR_MIN_US': {'value': 1, 'count': 1, 'stride': 1}, 'DS2502_T_PDH_MAX_US': {'value': 60, 'count': 1, 'stride': 1}, 'DS2502_T_PDH_MIN_US': {'value': 15, 'count': 1, 'stride': 1}, 'DS2502_T_PDL_MAX_US': {'value': 240, 'count': 1, 'stride': 1}, 'DS2502_T_PDL_MIN_US': {'value': 60, 'count': 1, 'stride': 1}, 'DS2502_T_PP_MAX_US': {'value': 5000, 'count': 1, 'stride': 1}, 'DS2502_T_PP_MIN_US': {'value': 480, 'count': 1, 'stride': 1}, 'DS2502_T_RDV_US': {'value': 15, 'count': 1, 'stride': 1}, 'DS2502_T_REC_MIN_US': {'value': 1, 'count': 1, 'stride': 1}, 'DS2502_T_RELEASE_MAX_US': {'value': 45, 'count': 1, 'stride': 1}, 'DS2502_T_RELEASE_MIN_US': {'value': 0, 'count': 1, 'stride': 1}, 'DS2502_T_RELEASE_TYP_US': {'value': 15, 'count': 1, 'stride': 1}, 'DS2502_T_RP_MAX_NS': {'value': 5000, 'count': 1, 'stride': 1}, 'DS2502_T_RP_MIN_NS': {'value': 500, 'count': 1, 'stride': 1}, 'DS2502_T_RSTH_MIN_US': {'value': 480, 'count': 1, 'stride': 1}, 'DS2502_T_RSTL_MAX_US': {'value': 960, 'count': 1, 'stride': 1}, 'DS2502_T_RSTL_MIN_US': {'value': 480, 'count': 1, 'stride': 1}, 'DS2502_T_SLOT_MAX_US': {'value': 120, 'count': 1, 'stride': 1}, 'DS2502_T_SLOT_MIN_US': {'value': 60, 'count': 1, 'stride': 1}, 'DS2502_T_SU_MAX_US': {'value': 1, 'count': 1, 'stride': 1}, 'DS2502_VPP_MAX_MV': {'value': 12000, 'count': 1, 'stride': 1}, 'DS2502_VPP_MIN_MV': {'value': 11500, 'count': 1, 'stride': 1}, 'DS2502_VPUP_MAX_MV': {'value': 6000, 'count': 1, 'stride': 1}, 'DS2502_VPUP_MIN_MV': {'value': 2800, 'count': 1, 'stride': 1}}
TESTS = []


def decode(name, value):
    """Field name -> value for a register or word."""
    return {f: (value >> lo) & ((1 << (hi - lo + 1)) - 1) for f, (hi, lo) in FIELDS[name].items()}


def encode(name, **fields):
    v = 0
    for f, x in fields.items():
        hi, lo = FIELDS[name][f]
        if x >> (hi - lo + 1):
            raise ValueError('%s.%s: %d does not fit' % (name, f, x))
        v |= x << lo
    return v


def describe(name, value):
    """decode, with enum labels where the field has an enum."""
    out = {}
    for f, x in decode(name, value).items():
        e = ENUMS.get(FIELD_ENUM.get('%s.%s' % (name, f)))
        out[f] = e.get(x, x) if e else x
    return out


def selftest():
    for name, value, expect in TESTS:
        got = decode(name, value)
        for f, want in expect.items():
            assert got[f] == want, (name, hex(value), f, got[f], want)
    return len(TESTS)


if __name__ == '__main__':
    print('%s: %d vectors ok' % (UNIT, selftest()))
