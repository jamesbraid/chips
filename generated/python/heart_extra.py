"""generated from devices/heart/registers-extra.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 189e7fa9ecefa172f0e241d791ba09c972fbdd69db03706a5ac043de76587a1e
HEART registers outside the census"""

UNIT = 'heart_extra'
REGISTERS = {'sdram_mode': {'offset': 8, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'mem_ref': {'offset': 16, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'mlan_ctl': {'offset': 184, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'inferred'}}
WORDS = {}
FIELDS = {'sdram_mode': {}, 'mem_ref': {}, 'mlan_ctl': {}}
ENUMS = {}
FIELD_ENUM = {}
CONSTANTS = {'MEMCFG_ADDR_MASK': {'value': 511, 'count': 1, 'stride': 1}, 'MEMCFG_SIZE_MASK': {'value': 4128768, 'count': 1, 'stride': 1}, 'MEMCFG_SIZE_SHIFT': {'value': 16, 'count': 1, 'stride': 1}, 'MEMCFG_UNIT_SHIFT': {'value': 25, 'count': 1, 'stride': 1}, 'MEMCFG_VALID': {'value': 2147483648, 'count': 1, 'stride': 1}, 'MLAN_DATA_SHIFT': {'value': 2, 'count': 1, 'stride': 1}, 'MLAN_DONE': {'value': 2, 'count': 1, 'stride': 1}, 'MLAN_PULSE_SHIFT': {'value': 10, 'count': 1, 'stride': 1}, 'MLAN_SAMPLE': {'value': 1, 'count': 1, 'stride': 1}, 'WIDGET_ERR_LOWER': {'value': 120, 'count': 1, 'stride': 1}, 'WIDGET_ERR_TYPE': {'value': 96, 'count': 1, 'stride': 1}, 'WIDGET_ERR_UPPER': {'value': 112, 'count': 1, 'stride': 1}, 'WIDGET_RD_TIMEOUT_LATCH': {'value': 144, 'count': 1, 'stride': 1}, 'WIDGET_REQ_TIMEOUT': {'value': 40, 'count': 1, 'stride': 1}}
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
