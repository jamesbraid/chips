"""generated from devices/hal2/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 7351beb4687d84d6e47371b82692d8166139fbb06cf6bb435736b2e07c8aa7b2
HAL2 audio chip (Indy and Indigo2): direct window and indirect registers"""

UNIT = 'hal2'
REGISTERS = {'synth_c': {'offset': 4356, 'access': 'rw', 'width': 16, 'count': 1, 'stride': 2, 'space': 'indirect', 'reset': 'unknown', 'grade': 'inferred'}, 'aesrx_c': {'offset': 4612, 'access': 'rw', 'width': 16, 'count': 1, 'stride': 2, 'space': 'indirect', 'reset': 'unknown', 'grade': 'established'}, 'aestx_c': {'offset': 4868, 'access': 'rw', 'width': 16, 'count': 1, 'stride': 2, 'space': 'indirect', 'reset': 'unknown', 'grade': 'established'}, 'dac_c1': {'offset': 5124, 'access': 'rw', 'width': 16, 'count': 1, 'stride': 2, 'space': 'indirect', 'reset': 'unknown', 'grade': 'established'}, 'dac_c2': {'offset': 5128, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': 'indirect', 'reset': 'unknown', 'grade': 'established'}, 'adc_c1': {'offset': 5380, 'access': 'rw', 'width': 16, 'count': 1, 'stride': 2, 'space': 'indirect', 'reset': 'unknown', 'grade': 'established'}, 'adc_c2': {'offset': 5384, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': 'indirect', 'reset': 'unknown', 'grade': 'established'}, 'synth_map_c': {'offset': 5636, 'access': 'w', 'width': 16, 'count': 1, 'stride': 2, 'space': 'indirect', 'reset': 'unknown', 'grade': 'inferred'}, 'bres_c1': {'offset': 8452, 'access': 'rw', 'width': 16, 'count': 3, 'stride': 256, 'space': 'indirect', 'reset': 'unknown', 'grade': 'established'}, 'bres_c2': {'offset': 8456, 'access': 'rw', 'width': 32, 'count': 3, 'stride': 256, 'space': 'indirect', 'reset': 'unknown', 'grade': 'established'}, 'utime': {'offset': 12548, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': 'indirect', 'reset': 'unknown', 'grade': 'inferred'}, 'relay_c': {'offset': 37120, 'access': 'rw', 'width': 16, 'count': 1, 'stride': 2, 'space': 'indirect', 'reset': 'unknown', 'grade': 'established'}, 'dma_port_en': {'offset': 37124, 'access': 'rw', 'width': 16, 'count': 1, 'stride': 2, 'space': 'indirect', 'reset': 'unknown', 'grade': 'established'}, 'dma_end': {'offset': 37128, 'access': 'rw', 'width': 16, 'count': 1, 'stride': 2, 'space': 'indirect', 'reset': 'unknown', 'grade': 'established'}, 'dma_drv': {'offset': 37132, 'access': 'rw', 'width': 16, 'count': 1, 'stride': 2, 'space': 'indirect', 'reset': 'unknown', 'grade': 'established'}, 'isr': {'offset': 16, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': 'pio', 'reset': 'unknown', 'grade': 'established'}, 'rev': {'offset': 32, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': 'pio', 'reset': 'unknown', 'grade': 'established'}, 'iar': {'offset': 48, 'access': 'w', 'width': 32, 'count': 1, 'stride': 4, 'space': 'pio', 'reset': 'unknown', 'grade': 'established'}, 'idr': {'offset': 64, 'access': 'rw', 'width': 32, 'count': 4, 'stride': 16, 'space': 'pio', 'reset': 'unknown', 'grade': 'established'}, 'aesrx_sr': {'offset': 1024, 'access': 'r', 'width': 32, 'count': 2, 'stride': 4, 'space': 'pio', 'reset': 'unknown', 'grade': 'inferred'}, 'aesrx_cr': {'offset': 1032, 'access': 'rw', 'width': 32, 'count': 2, 'stride': 4, 'space': 'pio', 'reset': 'unknown', 'grade': 'established'}, 'aesrx_ud': {'offset': 1040, 'access': 'r', 'width': 32, 'count': 4, 'stride': 4, 'space': 'pio', 'reset': 'unknown', 'grade': 'inferred'}, 'aesrx_cs': {'offset': 1056, 'access': 'r', 'width': 32, 'count': 24, 'stride': 4, 'space': 'pio', 'reset': 'unknown', 'grade': 'inferred'}, 'aestx_sr': {'offset': 1152, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': 'pio', 'reset': 'unknown', 'grade': 'inferred'}, 'aestx_cr': {'offset': 1156, 'access': 'rw', 'width': 32, 'count': 3, 'stride': 4, 'space': 'pio', 'reset': 'unknown', 'grade': 'established'}, 'aestx_ud': {'offset': 1168, 'access': 'w', 'width': 32, 'count': 4, 'stride': 4, 'space': 'pio', 'reset': 'unknown', 'grade': 'established'}, 'aestx_cs': {'offset': 1184, 'access': 'w', 'width': 32, 'count': 24, 'stride': 4, 'space': 'pio', 'reset': 'unknown', 'grade': 'established'}, 'volume': {'offset': 2048, 'access': 'w', 'width': 32, 'count': 2, 'stride': 4, 'space': 'pio', 'reset': 'unknown', 'grade': 'established'}, 'synth': {'offset': 3080, 'access': 'rw', 'width': 32, 'count': 6, 'stride': 4, 'space': 'pio', 'reset': 'unknown', 'grade': 'inferred'}}
WORDS = {}
FIELDS = {'synth_c': {}, 'aesrx_c': {}, 'aestx_c': {'data_type': (9, 8), 'clock_id': (4, 3), 'dma_channel': (2, 0)}, 'dac_c1': {'data_type': (9, 8), 'clock_id': (4, 3), 'dma_channel': (2, 0)}, 'dac_c2': {'att_left': (27, 23), 'att_right': (22, 18), 'digital_out': (17, 16), 'mute': (10, 10)}, 'adc_c1': {'data_type': (9, 8), 'clock_id': (4, 3), 'dma_channel': (2, 0)}, 'adc_c2': {'mute': (10, 10), 'select_left': (9, 9), 'select_right': (8, 8), 'gain_left': (7, 4), 'gain_right': (3, 0)}, 'synth_map_c': {}, 'bres_c1': {'master': (1, 0)}, 'bres_c2': {'mod_control': (31, 16), 'increment': (15, 0)}, 'utime': {}, 'relay_c': {}, 'dma_port_en': {'codec_rx': (4, 4), 'codec_tx': (3, 3), 'aes_tx': (2, 2), 'aes_rx': (1, 1), 'synth_in': (0, 0)}, 'dma_end': {'codec_rx': (4, 4), 'codec_tx': (3, 3), 'aes_tx': (2, 2), 'aes_rx': (1, 1), 'synth_in': (0, 0)}, 'dma_drv': {}, 'isr': {'codec_reset_n': (4, 4), 'global_reset_n': (3, 3), 'quad_mode': (2, 2), 'ustatus': (1, 1), 'tstatus': (0, 0)}, 'rev': {'audio_absent': (15, 15), 'board': (14, 12), 'chip_major': (7, 4), 'chip_minor': (3, 0)}, 'iar': {'block': (15, 12), 'instance': (11, 8), 'read': (7, 7), 'param': (3, 2), 'read_word': (1, 0)}, 'idr': {'data': (15, 0)}, 'aesrx_sr': {}, 'aesrx_cr': {}, 'aesrx_ud': {}, 'aesrx_cs': {}, 'aestx_sr': {}, 'aestx_cr': {}, 'aestx_ud': {}, 'aestx_cs': {}, 'volume': {}, 'synth': {}}
ENUMS = {'bres_master': {0: 'master_48k', 1: 'master_44k1', 2: 'aes_rx'}}
FIELD_ENUM = {'bres_c1.master': 'bres_master'}
CONSTANTS = {'AESRX_BASE': {'value': 1024, 'count': 1, 'stride': 1}, 'AESTX_BASE': {'value': 1152, 'count': 1, 'stride': 1}, 'BRES_FIELD_MAX': {'value': 65535, 'count': 1, 'stride': 1}, 'MASTER_44K1': {'value': 44100, 'count': 1, 'stride': 1}, 'MASTER_48K': {'value': 48000, 'count': 1, 'stride': 1}, 'PBUS_CHANNELS': {'value': 4, 'count': 1, 'stride': 1}, 'PIO_BASE': {'value': 532512768, 'count': 1, 'stride': 1}, 'RESET_ASSERT_US': {'value': 990, 'count': 1, 'stride': 1}, 'RESET_RELEASE_US': {'value': 70, 'count': 1, 'stride': 1}, 'REV_SERVER': {'value': 65535, 'count': 1, 'stride': 1}}
TESTS = [('bres_c2', 4294770692, {'increment': 4, 'mod_control': 65533}), ('isr', 24, {'tstatus': 0, 'ustatus': 0, 'quad_mode': 0, 'global_reset_n': 1, 'codec_reset_n': 1})]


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
