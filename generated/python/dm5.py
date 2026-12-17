"""generated from devices/dm5/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 75b1e717e1ba7064a87ed380830182c30ad3e73867cf6a4bbd126a5e7db27727
DMediaPro DM5 graphics-to-video-out option (VBOB daughterboard): the command set of its control chip, reached over the VPro option port's two-wire bus"""

UNIT = 'dm5'
REGISTERS = {'probe': {'offset': 64, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'denali_cmd', 'reset': 'unknown', 'grade': 'software expectation'}, 'format_info': {'offset': 152, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'denali_cmd', 'reset': 'unknown', 'grade': 'software expectation'}, 'format_select': {'offset': 153, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'denali_cmd', 'reset': 'unknown', 'grade': 'software expectation'}, 'blank': {'offset': 155, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'denali_cmd', 'reset': 'unknown', 'grade': 'software expectation'}, 'reg_9d': {'offset': 157, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'denali_cmd', 'reset': 'unknown', 'grade': 'software expectation'}, 'reg_a0': {'offset': 160, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'denali_cmd', 'reset': 'unknown', 'grade': 'software expectation'}, 'reg_a1': {'offset': 161, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'denali_cmd', 'reset': 'unknown', 'grade': 'software expectation'}, 'reg_a2': {'offset': 162, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'denali_cmd', 'reset': 'unknown', 'grade': 'software expectation'}, 'reg_a4': {'offset': 164, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'denali_cmd', 'reset': 'unknown', 'grade': 'software expectation'}, 'input_rect': {'offset': 169, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'denali_cmd', 'reset': 'unknown', 'grade': 'software expectation'}, 'clock_ctl': {'offset': 0, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'option_clock', 'reset': 'unknown', 'grade': 'software expectation'}, 'clock_route': {'offset': 5, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'option_clock', 'reset': 'unknown', 'grade': 'software expectation'}}
WORDS = {}
FIELDS = {'probe': {}, 'format_info': {}, 'format_select': {}, 'blank': {}, 'reg_9d': {}, 'reg_a0': {}, 'reg_a1': {}, 'reg_a2': {}, 'reg_a4': {}, 'input_rect': {}, 'clock_ctl': {}, 'clock_route': {}}
ENUMS = {}
FIELD_ENUM = {}
CONSTANTS = {'CLOCK_ADDR_BYTE': {'value': 31, 'count': 1, 'stride': 1}, 'IOCTL_I2C_CMD': {'value': 1868824609, 'count': 1, 'stride': 1}, 'MSG_OVERHEAD': {'value': 2, 'count': 1, 'stride': 1}, 'PORT': {'value': 1, 'count': 1, 'stride': 1}, 'REPLY_LEN_FIVE': {'value': 5, 'count': 1, 'stride': 1}, 'SLAVE_ADDR': {'value': 119, 'count': 1, 'stride': 1}, 'SLAVE_READ': {'value': 239, 'count': 1, 'stride': 1}, 'SLAVE_WRITE': {'value': 238, 'count': 1, 'stride': 1}}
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
