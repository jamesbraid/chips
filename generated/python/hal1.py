"""generated from devices/hal1/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 39b23416d3b3049bd7a950ffd322ed0b6a41135c146902e29202cb56c0bc0f60
HAL1 audio gate array behind the Indigo's DSP56001 (R3000 and R4000 boards)"""

UNIT = 'hal1'
REGISTERS = {'adc_left': {'offset': 0, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'hal1', 'reset': 'unknown', 'grade': 'inferred'}, 'adc_right': {'offset': 1, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'hal1', 'reset': 'unknown', 'grade': 'inferred'}, 'aes_ctl': {'offset': 2, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'hal1', 'reset': 'unknown', 'grade': 'inferred'}, 'rx_nonaudio_data': {'offset': 3, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': 'hal1', 'reset': 'unknown', 'grade': 'established'}, 'revision': {'offset': 5, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': 'hal1', 'reset': 'unknown', 'grade': 'inferred'}, 'sim': {'offset': 6, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'hal1', 'reset': 'unknown', 'grade': 'inferred'}, 'int_enable': {'offset': 7, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'hal1', 'reset': 'unknown', 'grade': 'inferred'}, 'int_status': {'offset': 8, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'hal1', 'reset': 'unknown', 'grade': 'inferred'}, 'adc_ctl': {'offset': 9, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'hal1', 'reset': 'unknown', 'grade': 'inferred'}, 'tx_ctl': {'offset': 10, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'hal1', 'reset': 'unknown', 'grade': 'inferred'}, 'nonaudio_data': {'offset': 11, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'hal1', 'reset': 'unknown', 'grade': 'inferred'}, 'nonaudio_type': {'offset': 12, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'hal1', 'reset': 'unknown', 'grade': 'inferred'}}
WORDS = {}
FIELDS = {'adc_left': {'gain': (7, 2), 'input_select': (1, 0)}, 'adc_right': {'gain': (7, 2)}, 'aes_ctl': {'go': (4, 4)}, 'rx_nonaudio_data': {}, 'revision': {'absent': (7, 7), 'revision': (6, 0)}, 'sim': {}, 'int_enable': {}, 'int_status': {'soft': (4, 4), 'tx_nonaudio': (3, 3), 'tx_block': (2, 2), 'rx_nonaudio': (1, 1), 'rx_block': (0, 0)}, 'adc_ctl': {'rate': (6, 1), 'enable': (0, 0)}, 'tx_ctl': {'no_diag': (7, 7), 'divide': (6, 4), 'clock_source': (3, 2), 'ratio': (1, 1), 'go': (0, 0)}, 'nonaudio_data': {}, 'nonaudio_type': {'reset_address_clock': (6, 6), 'type': (1, 0)}}
ENUMS = {}
FIELD_ENUM = {}
CONSTANTS = {'INT_CLEAR_ALL': {'value': 31, 'count': 1, 'stride': 1}, 'INT_STATUS_RX_BLOCK': {'value': 1, 'count': 1, 'stride': 1}, 'INT_STATUS_RX_NONAUDIO': {'value': 2, 'count': 1, 'stride': 1}, 'INT_STATUS_SOFT': {'value': 16, 'count': 1, 'stride': 1}, 'INT_STATUS_TX_BLOCK': {'value': 4, 'count': 1, 'stride': 1}, 'INT_STATUS_TX_NONAUDIO': {'value': 8, 'count': 1, 'stride': 1}, 'PORTB_DDR_READ': {'value': 32512, 'count': 1, 'stride': 1}, 'PORTB_DDR_WRITE': {'value': 32767, 'count': 1, 'stride': 1}, 'PORTB_IDLE': {'value': 24576, 'count': 1, 'stride': 1}, 'PORTB_RD_STROBE': {'value': 8192, 'count': 1, 'stride': 1}, 'PORTB_REG_SHIFT': {'value': 8, 'count': 1, 'stride': 1}, 'PORTB_WR_STROBE': {'value': 16384, 'count': 1, 'stride': 1}, 'REVISION_ABSENT_BIT': {'value': 128, 'count': 1, 'stride': 1}}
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
