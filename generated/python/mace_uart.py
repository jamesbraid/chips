"""generated from devices/mace_uart/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 44bd198b84a94775480bb82080661f75c0f85e570a972e202e1c92da4e1cf335
O2 MACE external 16550-compatible serial port: modem control and scratch registers"""

UNIT = 'mace_uart'
REGISTERS = {'mcr': {'offset': 1024, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 0, 'grade': 'inferred'}, 'scratch': {'offset': 1792, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'inferred'}}
WORDS = {}
FIELDS = {'mcr': {'ext_int_enable': (3, 3)}, 'scratch': {}}
ENUMS = {}
FIELD_ENUM = {}
CONSTANTS = {'REG_STRIDE': {'value': 256, 'count': 1, 'stride': 1}, 'SERIAL_A_BASE': {'value': 523829248, 'count': 1, 'stride': 1}, 'SERIAL_B_BASE': {'value': 523862016, 'count': 1, 'stride': 1}}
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
