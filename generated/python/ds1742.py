"""generated from devices/ds1742/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 021ab9d75ef46e191f89921c6e8c43be9794fb8875320844b37489ac025ca858
Dallas DS1742W nonvolatile timekeeping RAM (3.3 V, 2 KiB; fitted on a Fuel board, where its role is disputed)"""

UNIT = 'ds1742'
REGISTERS = {'ram': {'offset': 0, 'access': 'rw', 'width': 8, 'count': 2040, 'stride': 1, 'space': 'chip', 'reset': 'unknown', 'grade': 'inferred'}, 'clock': {'offset': 2040, 'access': 'rw', 'width': 8, 'count': 8, 'stride': 1, 'space': 'chip', 'reset': 'unknown', 'grade': 'established'}}
WORDS = {}
FIELDS = {'ram': {}, 'clock': {}}
ENUMS = {}
FIELD_ENUM = {}
CONSTANTS = {}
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
