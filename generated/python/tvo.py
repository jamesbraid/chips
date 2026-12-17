"""generated from devices/tvo/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 f502ee0735665b70e7b2c2b9e082be99efb3faab1546ca037c88ac91e4f0740c
TVO option board (HD GVO) of the InfiniteReality DG5-2: the display-bus words and the serial controller the shipped firmware uses for it"""

UNIT = 'tvo'
REGISTERS = {'pixel_mux': {'offset': 25344, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'dg_bus', 'reset': 'unknown', 'grade': 'software expectation'}, 'option_mode': {'offset': 33792, 'access': 'w', 'width': 32, 'count': 1, 'stride': 1, 'space': 'dg_bus', 'reset': 'unknown', 'grade': 'software expectation'}, 'i2c_data': {'offset': 40960, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'dg_bus', 'reset': 'unknown', 'grade': 'software expectation'}, 'i2c_ctl': {'offset': 40961, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'dg_bus', 'reset': 'unknown', 'grade': 'software expectation'}}
WORDS = {}
FIELDS = {'pixel_mux': {'bit6': (6, 6), 'mux': (5, 0)}, 'option_mode': {'board_type': (12, 11)}, 'i2c_data': {}, 'i2c_ctl': {}}
ENUMS = {}
FIELD_ENUM = {}
CONSTANTS = {'BOARD_TYPE': {'value': 3, 'count': 1, 'stride': 1}, 'I2C_CTRL_ENABLE': {'value': 193, 'count': 1, 'stride': 1}, 'I2C_CTRL_RESET': {'value': 128, 'count': 1, 'stride': 1}, 'I2C_CTRL_START': {'value': 197, 'count': 1, 'stride': 1}, 'I2C_CTRL_STOP': {'value': 195, 'count': 1, 'stride': 1}, 'I2C_STATUS_BUSY': {'value': 128, 'count': 1, 'stride': 1}, 'I2C_STATUS_NOACK': {'value': 8, 'count': 1, 'stride': 1}, 'SLAVE_READ': {'value': 239, 'count': 1, 'stride': 1}, 'SLAVE_WRITE': {'value': 238, 'count': 1, 'stride': 1}, 'VOC_ID_0': {'value': 94, 'count': 1, 'stride': 1}, 'VOC_ID_1': {'value': 95, 'count': 1, 'stride': 1}, 'VOC_ID_2': {'value': 96, 'count': 1, 'stride': 1}}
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
