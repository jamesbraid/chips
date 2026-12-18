"""generated from devices/mace_isa/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 904996c3da7666904d1f72dab8e12b8bc30f2b55f41844ed935ac1c486c98ba9
O2 MACE ISA control block: ring base, miscellaneous control, interrupt status and mask, DP-RAM and parallel DMA"""

UNIT = 'mace_isa'
REGISTERS = {'ringbase': {'offset': 0, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 1, 'grade': 'established'}, 'misc': {'offset': 8, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 32, 'grade': 'established'}, 'int_status': {'offset': 16, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'int_mask': {'offset': 24, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'dp_ram': {'offset': 8192, 'access': 'rw', 'width': 64, 'count': 1024, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'par_context_a': {'offset': 16384, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'par_context_b': {'offset': 16392, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'par_cntl_stat': {'offset': 16400, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 4, 'grade': 'established'}, 'par_diagnostic': {'offset': 16408, 'access': 'r', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 0, 'grade': 'established'}}
WORDS = {}
FIELDS = {'ringbase': {'dma_ring_base': (31, 15), 'ext_reset': (0, 0)}, 'misc': {'sa20_enable': (8, 8), 'test_ust_timer': (7, 7), 'dp_ram_enable': (6, 6), 'led_green': (5, 5), 'led_red': (4, 4), 'nic_data': (3, 3), 'nic_deassert': (2, 2), 'pwd_clear': (1, 1), 'flash_we': (0, 0)}, 'int_status': {'serial_b_rx_overrun': (31, 31), 'serial_b_rx_threshold': (30, 30), 'serial_b_tx_error': (29, 29), 'serial_b_tx_pair': (28, 28), 'serial_b_tx_threshold': (27, 27), 'serial_b': (26, 26), 'serial_a_rx_overrun': (25, 25), 'serial_a_rx_threshold': (24, 24), 'serial_a_tx_error': (23, 23), 'serial_a_tx_pair': (22, 22), 'serial_a_tx_threshold': (21, 21), 'serial_a': (20, 20), 'parallel_dma_error': (19, 19), 'parallel_dma_b_done': (18, 18), 'parallel_dma_a_done': (17, 17), 'parallel_irq': (16, 16), 'timer_compare2': (15, 15), 'timer_compare1': (14, 14), 'timer_compare0': (13, 13), 'ps2_mouse_poll': (12, 12), 'ps2_mouse_irq': (11, 11), 'ps2_kbd_poll': (10, 10), 'ps2_kbd_irq': (9, 9), 'rtc': (8, 8), 'audio_playback2_error': (7, 7), 'audio_playback2_threshold': (6, 6), 'audio_playback1_error': (5, 5), 'audio_playback1_threshold': (4, 4), 'audio_capture_overflow': (3, 3), 'audio_capture_threshold': (2, 2), 'audio_volume': (1, 1), 'audio_codec_mask': (0, 0)}, 'int_mask': {}, 'dp_ram': {}, 'par_context_a': {'last': (63, 63), 'length': (43, 32), 'base_address': (31, 0)}, 'par_context_b': {'last': (63, 63), 'length': (43, 32), 'base_address': (31, 0)}, 'par_cntl_stat': {'context_a_valid': (4, 4), 'context_b_valid': (3, 3), 'reset': (2, 2), 'dma_enable': (1, 1), 'direction': (0, 0)}, 'par_diagnostic': {'counter': (13, 2), 'context_active': (1, 1), 'context_in_use': (0, 0)}}
ENUMS = {}
FIELD_ENUM = {}
CONSTANTS = {'BASE': {'value': 523304960, 'count': 1, 'stride': 1}}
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
