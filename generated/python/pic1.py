"""generated from devices/pic1/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 48ca2de40dc74f82fae2cbd2f39eaaa12697856665a755c49c848b1a401d13a5
PIC1 processor interface controller (R3000 Indigo and Personal IRIS 4D/3x)"""

UNIT = 'pic1'
REGISTERS = {'cpuctrl': {'offset': 0, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'mode': {'offset': 4, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'sysid': {'offset': 8, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'memcfg0': {'offset': 65536, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'memcfg1': {'offset': 65540, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'refresh_timer': {'offset': 65792, 'access': 'w', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'inferred'}, 'parity_error': {'offset': 66048, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'parity_addr_cpu': {'offset': 66052, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'inferred'}, 'parity_addr_dma': {'offset': 66056, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'inferred'}, 'parity_clear': {'offset': 66064, 'access': 'w', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'gio_slot0': {'offset': 131072, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'gio_slot1': {'offset': 131076, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'gio_burst': {'offset': 131080, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'gio_delay': {'offset': 131084, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'tw_trig': {'offset': 458752, 'access': 'w', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'inferred'}, 'tw_status': {'offset': 524288, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'inferred'}, 'tw_start': {'offset': 524292, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'inferred'}, 'tw_mask': {'offset': 524296, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'inferred'}, 'tw_subs': {'offset': 524300, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'inferred'}, 'vme_rmw': {'offset': 589824, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'dabr': {'offset': 655360, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'gdma_bufadr': {'offset': 655364, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'inferred'}, 'gdma_buflen': {'offset': 655368, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'inferred'}, 'gdma_dest': {'offset': 655372, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'inferred'}, 'gdma_stride': {'offset': 655376, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'inferred'}, 'gdma_nextdesc': {'offset': 655380, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'inferred'}, 'gdma_start': {'offset': 655616, 'access': 'w', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}}
WORDS = {}
FIELDS = {'cpuctrl': {'gfx_reset_n': (15, 15), 'wdog': (14, 14), 'wpr': (13, 13), 'vmearb': (12, 12), 'slave': (11, 11), 'mpr': (10, 10), 'sysreset': (9, 9), 'gr2_mode': (8, 8), 'fast_refresh_old': (7, 7), 'fast_refresh': (6, 6), 'gdma_sync': (5, 5), 'gdma_intr': (4, 4), 'ibrefill': (3, 3), 'dbrefill': (2, 2), 'bigendian': (1, 1), 'refresh': (0, 0)}, 'mode': {'busdrive': (7, 7), 'storepartial': (6, 6), 'nocache': (5, 5), 'istream': (4, 4), 'ibsiz': (3, 2), 'dbsiz': (1, 0)}, 'sysid': {'rev': (8, 6), 'vme_rmw': (5, 5), 'gdma_done': (3, 3), 'gdma_err': (2, 2), 'fp_pin': (0, 0)}, 'memcfg0': {'bank0_size': (27, 24), 'bank0_addr': (21, 16), 'bank1_size': (11, 8), 'bank1_addr': (5, 0)}, 'memcfg1': {'bank2_size': (27, 24), 'bank2_addr': (21, 16), 'bank3_size': (11, 8), 'bank3_addr': (5, 0)}, 'refresh_timer': {}, 'parity_error': {'byte0': (7, 7), 'byte1': (6, 6), 'byte2': (5, 5), 'byte3': (4, 4), 'vme': (3, 3), 'cpu': (2, 2), 'dma': (1, 1), 'gdma': (0, 0)}, 'parity_addr_cpu': {}, 'parity_addr_dma': {}, 'parity_clear': {}, 'gio_slot0': {'long_burst': (1, 1), 'slave_only': (0, 0)}, 'gio_slot1': {'long_burst': (1, 1), 'slave_only': (0, 0)}, 'gio_burst': {}, 'gio_delay': {}, 'tw_trig': {}, 'tw_status': {}, 'tw_start': {}, 'tw_mask': {}, 'tw_subs': {}, 'vme_rmw': {}, 'dabr': {}, 'gdma_bufadr': {}, 'gdma_buflen': {}, 'gdma_dest': {}, 'gdma_stride': {}, 'gdma_nextdesc': {}, 'gdma_start': {}}
ENUMS = {}
FIELD_ENUM = {}
CONSTANTS = {'ADDR_MASK': {'value': 536870911, 'count': 1, 'stride': 1}, 'BANK_UNIT': {'value': 4194304, 'count': 1, 'stride': 1}, 'BASE': {'value': 530579456, 'count': 1, 'stride': 1}, 'DESC_SIZE': {'value': 20, 'count': 1, 'stride': 1}, 'GDMA_ACCUM': {'value': 4096, 'count': 1, 'stride': 1}, 'GDMA_COUNT_MASK': {'value': 4095, 'count': 1, 'stride': 1}, 'GDMA_FULLPG': {'value': 1073741824, 'count': 1, 'stride': 1}, 'GDMA_GTOH': {'value': 8192, 'count': 1, 'stride': 1}, 'GDMA_LAST': {'value': 32768, 'count': 1, 'stride': 1}, 'GDMA_LINC': {'value': 16384, 'count': 1, 'stride': 1}, 'GDMA_MODE_MASK': {'value': 12288, 'count': 1, 'stride': 1}, 'GDMA_SINC': {'value': 2147483648, 'count': 1, 'stride': 1}, 'GIO_BURST_DEFAULT': {'value': 1, 'count': 1, 'stride': 1}, 'GIO_CONFIG_LONG': {'value': 2, 'count': 1, 'stride': 1}, 'GIO_CONFIG_SLAVE': {'value': 1, 'count': 1, 'stride': 1}, 'GIO_DELAY_DEFAULT': {'value': 242, 'count': 1, 'stride': 1}, 'GIO_PERIOD_STEP_NS': {'value': 150, 'count': 1, 'stride': 1}, 'MEMCFG_INIT0': {'value': 251662096, 'count': 1, 'stride': 1}, 'MEMCFG_INIT1': {'value': 253759280, 'count': 1, 'stride': 1}, 'MEMCFG_NONE': {'value': 63, 'count': 1, 'stride': 1}, 'TW_ARM': {'value': 2147483648, 'count': 1, 'stride': 1}, 'TW_STVALID': {'value': 536870912, 'count': 1, 'stride': 1}}
TESTS = [('memcfg0', 251662096, {'bank0_addr': 0, 'bank0_size': 15, 'bank1_addr': 16, 'bank1_size': 15}), ('memcfg1', 253759280, {'bank2_addr': 32, 'bank2_size': 15, 'bank3_addr': 48, 'bank3_size': 15})]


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
