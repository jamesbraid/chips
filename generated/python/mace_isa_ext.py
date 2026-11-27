"""generated from devices/mace_isa_ext/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 0492c01116b988804a150b9ced6f69004851d15107c3c262332d48d6e5bc874d
O2 MACE external ISA space: parallel port, ECP registers and calendar clock"""

UNIT = 'mace_isa_ext'
REGISTERS = {'parallel': {'offset': 0, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'parallel_100': {'offset': 256, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'parallel_200': {'offset': 512, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'parallel_300': {'offset': 768, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'parallel_400': {'offset': 1024, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'ecp1284_8200': {'offset': 33280, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rtc_secs': {'offset': 131072, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rtc_secs_alarm': {'offset': 131328, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rtc_mins': {'offset': 131584, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rtc_mins_alarm': {'offset': 131840, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rtc_hrs': {'offset': 132096, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rtc_hrs_alarm': {'offset': 132352, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rtc_wday': {'offset': 132608, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rtc_mday': {'offset': 132864, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rtc_month': {'offset': 133120, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rtc_year': {'offset': 133376, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rtc_ctrl_a': {'offset': 133632, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rtc_ctrl_b': {'offset': 133888, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rtc_ctrl_c': {'offset': 134144, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rtc': {'offset': 134656, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rtc_century': {'offset': 149504, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rtc_mday_alarm': {'offset': 149760, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rtc_ext_ctrl_4a': {'offset': 150016, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rtc_ext_ctrl_4b': {'offset': 150272, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}}
WORDS = {}
FIELDS = {'parallel': {}, 'parallel_100': {}, 'parallel_200': {}, 'parallel_300': {}, 'parallel_400': {}, 'ecp1284_8200': {}, 'rtc_secs': {}, 'rtc_secs_alarm': {}, 'rtc_mins': {}, 'rtc_mins_alarm': {}, 'rtc_hrs': {}, 'rtc_hrs_alarm': {}, 'rtc_wday': {}, 'rtc_mday': {}, 'rtc_month': {}, 'rtc_year': {}, 'rtc_ctrl_a': {}, 'rtc_ctrl_b': {}, 'rtc_ctrl_c': {}, 'rtc': {}, 'rtc_century': {}, 'rtc_mday_alarm': {}, 'rtc_ext_ctrl_4a': {}, 'rtc_ext_ctrl_4b': {}}
ENUMS = {}
FIELD_ENUM = {}
CONSTANTS = {'BASE': {'value': 523763712, 'count': 1, 'stride': 1}, 'ECP_BASE': {'value': 523796480, 'count': 1, 'stride': 1}, 'REG_STRIDE': {'value': 256, 'count': 1, 'stride': 1}, 'RTC_BASE': {'value': 523894784, 'count': 1, 'stride': 1}}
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
