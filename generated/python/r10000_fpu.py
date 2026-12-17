"""generated from devices/r10000_fpu/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 0eb8df2d49de84f3256f34ac030b2591ff1ffce3fe3694c30515373b78198591
R10000 family floating-point control register (FCSR) fields"""

UNIT = 'r10000_fpu'
REGISTERS = {}
WORDS = {}
FIELDS = {}
ENUMS = {}
FIELD_ENUM = {}
CONSTANTS = {'FCSR_CAUSE_E_BIT': {'value': 17, 'count': 1, 'stride': 1}, 'FCSR_CAUSE_E_MASK': {'value': 131072, 'count': 1, 'stride': 1}, 'FCSR_CAUSE_MASK': {'value': 258048, 'count': 1, 'stride': 1}, 'FCSR_ENABLE_MASK': {'value': 3968, 'count': 1, 'stride': 1}, 'FCSR_FLAG_MASK': {'value': 124, 'count': 1, 'stride': 1}, 'FCSR_FS_BIT': {'value': 24, 'count': 1, 'stride': 1}, 'FCSR_FS_MASK': {'value': 16777216, 'count': 1, 'stride': 1}, 'FCSR_RM_MASK': {'value': 3, 'count': 1, 'stride': 1}, 'FCSR_UNIMPL_MASK': {'value': 8126464, 'count': 1, 'stride': 1}}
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
