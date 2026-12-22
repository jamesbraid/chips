"""generated from devices/hub_windows/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 bcc5d659a29662ec7e5730f2148de6abc55f3d4ff1a00b3e8cd68e2703cba80d
Hub register arrays for the runs without a name per entry"""

UNIT = 'hub_windows'
REGISTERS = {'md_perf_cnt1': {'offset': 2162712, 'access': 'rw', 'width': 64, 'count': 5, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'inferred'}, 'md_ureg0_2': {'offset': 2228240, 'access': 'rw', 'width': 64, 'count': 6, 'stride': 8, 'space': None, 'reset': 0, 'grade': 'inferred'}, 'iio_ioprb_8': {'offset': 4194720, 'access': 'rw', 'width': 64, 'count': 8, 'stride': 8, 'space': None, 'reset': 1, 'grade': 'inferred'}, 'iio_prte_1': {'offset': 4195088, 'access': 'rw', 'width': 64, 'count': 7, 'stride': 8, 'space': None, 'reset': 0, 'grade': 'inferred'}}
WORDS = {}
FIELDS = {'md_perf_cnt1': {}, 'md_ureg0_2': {}, 'iio_ioprb_8': {'error': (48, 48), 'ovflow': (47, 43), 'fire_and_forget': (42, 42), 'mode': (41, 40), 'bnakctr': (37, 24), 'anakctr': (21, 8), 'xtalkctr': (7, 0)}, 'iio_prte_1': {'valid': (56, 56), 'srcnode': (54, 46), 'initiator': (45, 44), 'addr': (40, 3)}}
ENUMS = {'iio_prb_mode': {0: 'normal', 1: 'collect_a', 2: 'service_a', 3: 'service_b'}}
FIELD_ENUM = {'iio_ioprb_8.mode': 'iio_prb_mode'}
CONSTANTS = {'BWIN_INDEX_BITS': {'value': 3, 'count': 1, 'stride': 1}, 'BWIN_SIZE_BITS_M_MODE': {'value': 29, 'count': 1, 'stride': 1}, 'BWIN_SIZE_BITS_N_MODE': {'value': 28, 'count': 1, 'stride': 1}, 'HUB_REGISTER_WIDGET': {'value': 1, 'count': 1, 'stride': 1}, 'HUB_REGISTER_WINDOW_SIZE': {'value': 8388608, 'count': 1, 'stride': 1}, 'NASID_BITS_M_MODE': {'value': 8, 'count': 1, 'stride': 1}, 'NASID_BITS_N_MODE': {'value': 9, 'count': 1, 'stride': 1}, 'NASID_LOCAL_BITS': {'value': 4, 'count': 1, 'stride': 1}, 'NASID_SHIFT_M_MODE': {'value': 32, 'count': 1, 'stride': 1}, 'NASID_SHIFT_N_MODE': {'value': 31, 'count': 1, 'stride': 1}, 'NODE_SIZE_BITS_M_MODE': {'value': 32, 'count': 1, 'stride': 1}, 'NODE_SIZE_BITS_N_MODE': {'value': 31, 'count': 1, 'stride': 1}, 'SWIN_SIZE_BITS': {'value': 24, 'count': 1, 'stride': 1}}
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
