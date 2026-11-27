"""generated from devices/hal2/registers-extra.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 743c1d66a1428d931669fcf7893cfa18102c402276845c82f86070d3b4d6a9e0
HPC3 registers used by the HAL2 audio path (peripheral-bus DMA, PIO timing, interrupt status)"""

UNIT = 'hal2_hpc3'
REGISTERS = {'pbus_bp': {'offset': 0, 'access': 'r', 'width': 32, 'count': 8, 'stride': 8192, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pbus_dp': {'offset': 4, 'access': 'rw', 'width': 32, 'count': 8, 'stride': 8192, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pbus_ctrl': {'offset': 4096, 'access': 'rw', 'width': 32, 'count': 8, 'stride': 8192, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'intstat': {'offset': 196608, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'misc': {'offset': 196612, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'intstat_hi': {'offset': 196620, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'cfgdma': {'offset': 376832, 'access': 'rw', 'width': 32, 'count': 8, 'stride': 512, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'cfgpio': {'offset': 380928, 'access': 'rw', 'width': 32, 'count': 10, 'stride': 256, 'space': None, 'reset': 'unknown', 'grade': 'established'}}
WORDS = {'DMA_DESC_COUNT': {'width': 32, 'grade': 'established'}, 'PBUS_CTRL_READ': {'width': 32, 'grade': 'established'}}
FIELDS = {'pbus_bp': {}, 'pbus_dp': {}, 'pbus_ctrl': {'fifo_end': (29, 24), 'fifo_beg': (21, 16), 'highwater': (15, 8), 'real_time': (6, 6), 'ch_act_ld': (5, 5), 'ch_act': (4, 4), 'flush': (3, 3), 'receive': (2, 2), 'little': (1, 1)}, 'intstat': {'pbus': (4, 0)}, 'misc': {'des_endian': (1, 1), 'en_real_time': (0, 0)}, 'intstat_hi': {'upper': (9, 5)}, 'cfgdma': {'drq_live': (27, 27), 'burst_count': (26, 22), 'real_time': (21, 21), 'even_high': (19, 19), 'ds_16': (18, 18), 'wr_d5': (17, 14), 'wr_d4': (13, 10), 'wr_d3': (9, 9), 'rd_d5': (8, 5), 'rd_d4': (4, 1), 'rd_d3': (0, 0)}, 'cfgpio': {'even_high': (19, 19), 'ds_16': (18, 18), 'wr_p4': (17, 14), 'wr_p3': (13, 10), 'wr_p2': (9, 9), 'rd_p4': (8, 5), 'rd_p3': (4, 1), 'rd_p2': (0, 0)}, 'DMA_DESC_COUNT': {'eox': (31, 31), 'xie': (29, 29), 'byte_count': (13, 0)}, 'PBUS_CTRL_READ': {'active': (1, 1), 'interrupt': (0, 0)}}
ENUMS = {}
FIELD_ENUM = {}
CONSTANTS = {'AUDIO_FIFO_ROWS': {'value': 48, 'count': 1, 'stride': 1}, 'CFGDMA_AUDIO_PUBLIC_DRIVERS': {'value': 136349764, 'count': 1, 'stride': 1}, 'CFGDMA_AUDIO_SPEC': {'value': 136611908, 'count': 1, 'stride': 1}, 'HPC3_IO_BASE': {'value': 532152320, 'count': 1, 'stride': 1}, 'INT3_LOCAL1_HPC3_BIT': {'value': 16, 'count': 1, 'stride': 1}}
TESTS = [('cfgdma', 136349764, {'rd_d3': 0, 'rd_d4': 2, 'rd_d5': 2, 'wr_d3': 0, 'wr_d4': 2, 'wr_d5': 2, 'ds_16': 0, 'even_high': 0, 'real_time': 1, 'burst_count': 0, 'drq_live': 1}), ('cfgdma', 136611908, {'rd_d3': 0, 'rd_d4': 2, 'rd_d5': 2, 'wr_d3': 0, 'wr_d4': 2, 'wr_d5': 2, 'ds_16': 1, 'even_high': 0, 'real_time': 1, 'burst_count': 0, 'drq_live': 1})]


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
