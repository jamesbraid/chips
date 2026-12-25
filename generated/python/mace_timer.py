"""generated from devices/mace_timer/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 650f4307abfef4bfa7daeb3ce804948833dbf14cb46ce3575f05591976889277
O2 MACE free-running counter, three compare registers and audio and video time stamps"""

UNIT = 'mace_timer'
REGISTERS = {'ust': {'offset': 0, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 0, 'grade': 'established'}, 'compare1': {'offset': 8, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'compare2': {'offset': 16, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'compare3': {'offset': 24, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'audio_in': {'offset': 32, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'audio_out1': {'offset': 40, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'audio_out2': {'offset': 48, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'video_in1': {'offset': 56, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'video_in2': {'offset': 64, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'video_out': {'offset': 72, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}}
WORDS = {}
FIELDS = {'ust': {'count': (31, 0)}, 'compare1': {'value': (31, 0)}, 'compare2': {'value': (31, 0)}, 'compare3': {'value': (31, 0)}, 'audio_in': {'msc': (63, 32), 'ust': (31, 0)}, 'audio_out1': {'msc': (63, 32), 'ust': (31, 0)}, 'audio_out2': {'msc': (63, 32), 'ust': (31, 0)}, 'video_in1': {'frame_count': (63, 33), 'field_id': (32, 32), 'ust': (31, 0)}, 'video_in2': {'frame_count': (63, 33), 'field_id': (32, 32), 'ust': (31, 0)}, 'video_out': {'frame_count': (63, 33), 'field_id': (32, 32), 'ust': (31, 0)}}
ENUMS = {}
FIELD_ENUM = {}
CONSTANTS = {'BASE': {'value': 523501568, 'count': 1, 'stride': 1}, 'COMPARE1_ALIAS': {'value': 523567104, 'count': 1, 'stride': 1}, 'COMPARE2_ALIAS': {'value': 523632640, 'count': 1, 'stride': 1}, 'COMPARE3_ALIAS': {'value': 523698176, 'count': 1, 'stride': 1}, 'VIN1_MSC_UST_OFF': {'value': 56, 'count': 1, 'stride': 1}, 'VIN2_MSC_UST_OFF': {'value': 64, 'count': 1, 'stride': 1}, 'VOUT_MSC_UST_OFF': {'value': 72, 'count': 1, 'stride': 1}}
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
