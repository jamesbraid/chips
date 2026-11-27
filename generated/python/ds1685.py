"""generated from devices/ds1685/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 cc1ddedde321ed68fc26b0e73713eef7065870d4021c96e7821b0c3c2024f0e1
Dallas DS1685/DS1687 real-time clock and battery-backed RAM (Octane and Octane2 system boards)"""

UNIT = 'ds1685'
REGISTERS = {'user_ram_bank0': {'offset': 64, 'access': 'rw', 'width': 8, 'count': 64, 'stride': 1, 'space': 'bank0', 'reset': 'unknown', 'grade': 'established'}, 'model_number': {'offset': 64, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': 'bank1', 'reset': 113, 'grade': 'established'}, 'serial_number': {'offset': 65, 'access': 'r', 'width': 8, 'count': 6, 'stride': 1, 'space': 'bank1', 'reset': 'unknown', 'grade': 'established'}, 'crc_byte': {'offset': 71, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': 'bank1', 'reset': 'unknown', 'grade': 'established'}, 'century': {'offset': 72, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'bank1', 'reset': 'unknown', 'grade': 'established'}, 'date_alarm': {'offset': 73, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'bank1', 'reset': 'unknown', 'grade': 'established'}, 'ext_ctrl_4a': {'offset': 74, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'bank1', 'reset': 'unknown', 'grade': 'established'}, 'ext_ctrl_4b': {'offset': 75, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'bank1', 'reset': 'unknown', 'grade': 'established'}, 'reserved_4c': {'offset': 76, 'access': 'r', 'width': 8, 'count': 2, 'stride': 1, 'space': 'bank1', 'reset': 0, 'grade': 'established'}, 'smi_stack': {'offset': 78, 'access': 'r', 'width': 8, 'count': 2, 'stride': 1, 'space': 'bank1', 'reset': 'unknown', 'grade': 'established'}, 'extended_ram_address': {'offset': 80, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'bank1', 'reset': 'unknown', 'grade': 'established'}, 'reserved_51': {'offset': 81, 'access': 'r', 'width': 8, 'count': 2, 'stride': 1, 'space': 'bank1', 'reset': 0, 'grade': 'established'}, 'extended_ram_data_port': {'offset': 83, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'bank1', 'reset': 'unknown', 'grade': 'established'}, 'reserved_54': {'offset': 84, 'access': 'r', 'width': 8, 'count': 44, 'stride': 1, 'space': 'bank1', 'reset': 0, 'grade': 'established'}, 'seconds': {'offset': 0, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'common', 'reset': 'unknown', 'grade': 'established'}, 'seconds_alarm': {'offset': 1, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'common', 'reset': 'unknown', 'grade': 'established'}, 'minutes': {'offset': 2, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'common', 'reset': 'unknown', 'grade': 'established'}, 'minutes_alarm': {'offset': 3, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'common', 'reset': 'unknown', 'grade': 'established'}, 'hours': {'offset': 4, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'common', 'reset': 'unknown', 'grade': 'established'}, 'hours_alarm': {'offset': 5, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'common', 'reset': 'unknown', 'grade': 'established'}, 'day': {'offset': 6, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'common', 'reset': 'unknown', 'grade': 'established'}, 'date': {'offset': 7, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'common', 'reset': 'unknown', 'grade': 'established'}, 'month': {'offset': 8, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'common', 'reset': 'unknown', 'grade': 'established'}, 'year': {'offset': 9, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'common', 'reset': 'unknown', 'grade': 'established'}, 'control_a': {'offset': 10, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'common', 'reset': 'unknown', 'grade': 'established'}, 'control_b': {'offset': 11, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'common', 'reset': 'unknown', 'grade': 'established'}, 'control_c': {'offset': 12, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': 'common', 'reset': 'unknown', 'grade': 'established'}, 'control_d': {'offset': 13, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': 'common', 'reset': 'unknown', 'grade': 'established'}, 'user_ram_common': {'offset': 14, 'access': 'rw', 'width': 8, 'count': 50, 'stride': 1, 'space': 'common', 'reset': 'unknown', 'grade': 'established'}, 'extended_ram': {'offset': 0, 'access': 'rw', 'width': 8, 'count': 128, 'stride': 1, 'space': 'extram', 'reset': 'unknown', 'grade': 'established'}}
WORDS = {}
FIELDS = {'user_ram_bank0': {}, 'model_number': {}, 'serial_number': {}, 'crc_byte': {}, 'century': {'value': (7, 0)}, 'date_alarm': {'value': (5, 0)}, 'ext_ctrl_4a': {'vrt2': (7, 7), 'incr': (6, 6), 'reserved': (5, 4), 'pab': (3, 3), 'rf': (2, 2), 'wf': (1, 1), 'kf': (0, 0)}, 'ext_ctrl_4b': {'abe': (7, 7), 'e32k': (6, 6), 'cs': (5, 5), 'rce': (4, 4), 'prs': (3, 3), 'rie': (2, 2), 'wie': (1, 1), 'kse': (0, 0)}, 'reserved_4c': {}, 'smi_stack': {'dv0': (7, 7), 'address': (6, 0)}, 'extended_ram_address': {'address': (6, 0)}, 'reserved_51': {}, 'extended_ram_data_port': {}, 'reserved_54': {}, 'seconds': {'value': (6, 0)}, 'seconds_alarm': {'dont_care': (7, 6), 'value': (5, 0)}, 'minutes': {'value': (6, 0)}, 'minutes_alarm': {'dont_care': (7, 6), 'value': (5, 0)}, 'hours': {'pm': (7, 7), 'value': (6, 0)}, 'hours_alarm': {'dont_care': (7, 6), 'value': (5, 0)}, 'day': {'value': (2, 0)}, 'date': {'value': (5, 0)}, 'month': {'value': (4, 0)}, 'year': {'value': (7, 0)}, 'control_a': {'uip': (7, 7), 'dv2': (6, 6), 'dv1': (5, 5), 'dv0': (4, 4), 'rs': (3, 0)}, 'control_b': {'set': (7, 7), 'pie': (6, 6), 'aie': (5, 5), 'uie': (4, 4), 'sqwe': (3, 3), 'dm': (2, 2), 'mode_24_12': (1, 1), 'dse': (0, 0)}, 'control_c': {'irqf': (7, 7), 'pf': (6, 6), 'af': (5, 5), 'uf': (4, 4)}, 'control_d': {'vrt': (7, 7)}, 'user_ram_common': {}, 'extended_ram': {}}
ENUMS = {'control_a.dv2': {0: 'enabled', 1: 'reset'}, 'control_a.dv1': {0: 'off', 1: 'on'}, 'control_a.dv0': {0: 'bank0', 1: 'bank1'}, 'rate_select': {0: 'none', 1: 'hz_256_alias', 2: 'hz_128_alias', 3: 'hz_8192', 4: 'hz_4096', 5: 'hz_2048', 6: 'hz_1024', 7: 'hz_512', 8: 'hz_256', 9: 'hz_128', 10: 'hz_64', 11: 'hz_32', 12: 'hz_16', 13: 'hz_8', 14: 'hz_4', 15: 'hz_2'}, 'control_b.dm': {0: 'bcd', 1: 'binary'}, 'control_b.mode_24_12': {0: 'hours_12', 1: 'hours_24'}}
FIELD_ENUM = {'control_a.dv2': 'control_a.dv2', 'control_a.dv1': 'control_a.dv1', 'control_a.dv0': 'control_a.dv0', 'control_a.rs': 'rate_select', 'control_b.dm': 'control_b.dm', 'control_b.mode_24_12': 'control_b.mode_24_12'}
CONSTANTS = {'ALARM_DONT_CARE_MIN': {'value': 192, 'count': 1, 'stride': 1}, 'BANK0_RAM_BYTES': {'value': 114, 'count': 1, 'stride': 1}, 'BANK_WINDOW_BYTES': {'value': 64, 'count': 1, 'stride': 1}, 'COMMON_BYTES': {'value': 64, 'count': 1, 'stride': 1}, 'COUNTDOWN_START_DELAY_MS': {'value': 500, 'count': 1, 'stride': 1}, 'EXT_4A_FLAG_MASK': {'value': 7, 'count': 1, 'stride': 1}, 'EXT_RAM_BYTES': {'value': 128, 'count': 1, 'stride': 1}, 'INCR_LEAD_US': {'value': 122, 'count': 1, 'stride': 1}, 'KICKSTART_MIN_PULSE_US': {'value': 2, 'count': 1, 'stride': 1}, 'MODEL_NUMBER_DS1685': {'value': 113, 'count': 1, 'stride': 1}, 'POWER_ON_TIMEOUT_MIN_S': {'value': 2, 'count': 1, 'stride': 1}, 'RAM_CLEAR_RECOVERY_MS': {'value': 150, 'count': 1, 'stride': 1}, 'RAM_TOTAL_BYTES': {'value': 242, 'count': 1, 'stride': 1}, 'UPDATE_LEAD_US': {'value': 244, 'count': 1, 'stride': 1}}
TESTS = [('control_a', 48, {'dv2': 0, 'dv1': 1, 'dv0': 1, 'rs': 0}), ('control_b', 6, {'set': 0, 'dm': 1, 'mode_24_12': 1}), ('control_b', 134, {'set': 1, 'dm': 1, 'mode_24_12': 1, 'dse': 0})]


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
