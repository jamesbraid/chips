"""generated from devices/at29c040a/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 b579a850c58bc05686fec1b9296982607d8c3a5d3888146f832100b4f86abb89
Atmel AT29C040A 4-megabit 5-volt flash (512K x 8, 256-byte sectors): command cycles, product identification, polling and timing (O2 system ROM)"""

UNIT = 'at29c040a'
REGISTERS = {'cmd_2aaa': {'offset': 10922, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'command', 'reset': 'unknown', 'grade': 'established'}, 'cmd_5555': {'offset': 21845, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'command', 'reset': 'unknown', 'grade': 'established'}, 'manufacturer_code': {'offset': 0, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': 'id', 'reset': 31, 'grade': 'established'}, 'device_code': {'offset': 1, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': 'id', 'reset': 164, 'grade': 'established'}, 'boot_lock_lower': {'offset': 2, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': 'id', 'reset': 'unknown', 'grade': 'established'}, 'boot_lock_upper': {'offset': 524274, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': 'id', 'reset': 'unknown', 'grade': 'established'}, 'poll': {'offset': 0, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': 'poll', 'reset': 'unknown', 'grade': 'established'}}
WORDS = {}
FIELDS = {'cmd_2aaa': {'data': (7, 0)}, 'cmd_5555': {'data': (7, 0)}, 'manufacturer_code': {}, 'device_code': {}, 'boot_lock_lower': {'state': (7, 0)}, 'boot_lock_upper': {'state': (7, 0)}, 'poll': {'io7_data_poll': (7, 7), 'io6_toggle': (6, 6)}}
ENUMS = {'command_byte': {32: 'sdp_disable', 64: 'boot_lockout', 128: 'erase_prefix', 144: 'id_enter', 160: 'sdp_enable', 170: 'unlock', 240: 'id_exit'}, 'boot_lock_state': {254: 'programmable', 255: 'locked'}}
FIELD_ENUM = {'cmd_5555.data': 'command_byte', 'boot_lock_lower.state': 'boot_lock_state', 'boot_lock_upper.state': 'boot_lock_state'}
CONSTANTS = {'AT29C040A_ADDRESS_BITS': {'value': 19, 'count': 1, 'stride': 1}, 'AT29C040A_ARRAY_BYTES': {'value': 524288, 'count': 1, 'stride': 1}, 'AT29C040A_BOOT_BLOCK_BYTES': {'value': 16384, 'count': 1, 'stride': 1}, 'AT29C040A_BOOT_BLOCK_LOWER_BASE': {'value': 0, 'count': 1, 'stride': 1}, 'AT29C040A_BOOT_BLOCK_UPPER_BASE': {'value': 507904, 'count': 1, 'stride': 1}, 'AT29C040A_CMD_ADDR_FIRST': {'value': 21845, 'count': 1, 'stride': 1}, 'AT29C040A_CMD_ADDR_MASK': {'value': 32767, 'count': 1, 'stride': 1}, 'AT29C040A_CMD_ADDR_SECOND': {'value': 10922, 'count': 1, 'stride': 1}, 'AT29C040A_CMD_UNLOCK_FIRST': {'value': 170, 'count': 1, 'stride': 1}, 'AT29C040A_CMD_UNLOCK_SECOND': {'value': 85, 'count': 1, 'stride': 1}, 'AT29C040A_DEVICE_CODE': {'value': 164, 'count': 1, 'stride': 1}, 'AT29C040A_ENDURANCE_TYP_CYCLES': {'value': 10000, 'count': 1, 'stride': 1}, 'AT29C040A_HW_ID_VH_MV': {'value': 12000, 'count': 1, 'stride': 1}, 'AT29C040A_LOCKOUT_LOWER_ADDR': {'value': 0, 'count': 1, 'stride': 1}, 'AT29C040A_LOCKOUT_LOWER_DATA': {'value': 0, 'count': 1, 'stride': 1}, 'AT29C040A_LOCKOUT_LOWER_ID_ADDR': {'value': 2, 'count': 1, 'stride': 1}, 'AT29C040A_LOCKOUT_UPPER_ADDR': {'value': 524287, 'count': 1, 'stride': 1}, 'AT29C040A_LOCKOUT_UPPER_DATA': {'value': 255, 'count': 1, 'stride': 1}, 'AT29C040A_LOCKOUT_UPPER_ID_ADDR': {'value': 524274, 'count': 1, 'stride': 1}, 'AT29C040A_MANUFACTURER_CODE': {'value': 31, 'count': 1, 'stride': 1}, 'AT29C040A_NOISE_FILTER_TYP_NS': {'value': 15, 'count': 1, 'stride': 1}, 'AT29C040A_PROGRAM_SEQUENCE_CYCLES': {'value': 3, 'count': 1, 'stride': 1}, 'AT29C040A_SECTOR_BYTES': {'value': 256, 'count': 1, 'stride': 1}, 'AT29C040A_SECTOR_COUNT': {'value': 2048, 'count': 1, 'stride': 1}, 'AT29C040A_T_ACC_120_MAX_NS': {'value': 120, 'count': 1, 'stride': 1}, 'AT29C040A_T_ACC_150_MAX_NS': {'value': 150, 'count': 1, 'stride': 1}, 'AT29C040A_T_ACC_200_MAX_NS': {'value': 200, 'count': 1, 'stride': 1}, 'AT29C040A_T_ACC_90_MAX_NS': {'value': 90, 'count': 1, 'stride': 1}, 'AT29C040A_T_AH_MIN_NS': {'value': 50, 'count': 1, 'stride': 1}, 'AT29C040A_T_AS_MIN_NS': {'value': 10, 'count': 1, 'stride': 1}, 'AT29C040A_T_BLC_MAX_US': {'value': 150, 'count': 1, 'stride': 1}, 'AT29C040A_T_DH_MIN_NS': {'value': 10, 'count': 1, 'stride': 1}, 'AT29C040A_T_DS_MIN_NS': {'value': 50, 'count': 1, 'stride': 1}, 'AT29C040A_T_ID_PAUSE_US': {'value': 10000, 'count': 1, 'stride': 1}, 'AT29C040A_T_OEHP_MIN_NS': {'value': 150, 'count': 1, 'stride': 1}, 'AT29C040A_T_WC_MAX_US': {'value': 10000, 'count': 1, 'stride': 1}, 'AT29C040A_T_WPH_MIN_NS': {'value': 100, 'count': 1, 'stride': 1}, 'AT29C040A_T_WP_MIN_NS': {'value': 90, 'count': 1, 'stride': 1}, 'AT29C040A_VCC_POWER_ON_DELAY_TYP_US': {'value': 5000, 'count': 1, 'stride': 1}, 'AT29C040A_VCC_SENSE_TYP_MV': {'value': 3800, 'count': 1, 'stride': 1}}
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
