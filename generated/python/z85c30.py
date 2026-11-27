"""generated from devices/z85c30/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 e00496e3c118b6ac977b873365852d977ef1ba8d6cc602ed4f3367966c3f96a4
Zilog Z85C30 serial communications controller (one dual-channel chip), as wired on the Indigo"""

UNIT = 'z85c30'
REGISTERS = {'rr0': {'offset': 0, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_rr', 'reset': 'unknown', 'grade': 'established'}, 'rr1': {'offset': 1, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_rr', 'reset': 'unknown', 'grade': 'established'}, 'rr2': {'offset': 2, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_rr', 'reset': 'unknown', 'grade': 'established'}, 'rr3': {'offset': 3, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_rr', 'reset': 'unknown', 'grade': 'established'}, 'rr5': {'offset': 5, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_rr', 'reset': 'unknown', 'grade': 'inferred'}, 'rr8': {'offset': 8, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_rr', 'reset': 'unknown', 'grade': 'established'}, 'rr10': {'offset': 10, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_rr', 'reset': 'unknown', 'grade': 'established'}, 'rr12': {'offset': 12, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_rr', 'reset': 'unknown', 'grade': 'established'}, 'rr13': {'offset': 13, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_rr', 'reset': 'unknown', 'grade': 'established'}, 'rr14': {'offset': 14, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_rr', 'reset': 'unknown', 'grade': 'inferred'}, 'rr15': {'offset': 15, 'access': 'r', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_rr', 'reset': 'unknown', 'grade': 'established'}, 'ctrl_b': {'offset': 3, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_window', 'reset': 'unknown', 'grade': 'established'}, 'data_b': {'offset': 7, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_window', 'reset': 'unknown', 'grade': 'established'}, 'ctrl_a': {'offset': 11, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_window', 'reset': 'unknown', 'grade': 'established'}, 'data_a': {'offset': 15, 'access': 'rw', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_window', 'reset': 'unknown', 'grade': 'established'}, 'wr0': {'offset': 0, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_wr', 'reset': 'unknown', 'grade': 'established'}, 'wr1': {'offset': 1, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_wr', 'reset': 'unknown', 'grade': 'established'}, 'wr2': {'offset': 2, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_wr', 'reset': 'unknown', 'grade': 'established'}, 'wr3': {'offset': 3, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_wr', 'reset': 'unknown', 'grade': 'established'}, 'wr4': {'offset': 4, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_wr', 'reset': 'unknown', 'grade': 'established'}, 'wr5': {'offset': 5, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_wr', 'reset': 'unknown', 'grade': 'established'}, 'wr6': {'offset': 6, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_wr', 'reset': 'unknown', 'grade': 'established'}, 'wr7': {'offset': 7, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_wr', 'reset': 'unknown', 'grade': 'established'}, 'wr8': {'offset': 8, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_wr', 'reset': 'unknown', 'grade': 'established'}, 'wr9': {'offset': 9, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_wr', 'reset': 'unknown', 'grade': 'established'}, 'wr10': {'offset': 10, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_wr', 'reset': 'unknown', 'grade': 'established'}, 'wr11': {'offset': 11, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_wr', 'reset': 'unknown', 'grade': 'established'}, 'wr12': {'offset': 12, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_wr', 'reset': 'unknown', 'grade': 'established'}, 'wr13': {'offset': 13, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_wr', 'reset': 'unknown', 'grade': 'established'}, 'wr14': {'offset': 14, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_wr', 'reset': 'unknown', 'grade': 'established'}, 'wr15': {'offset': 15, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_wr', 'reset': 'unknown', 'grade': 'established'}, 'wr7p': {'offset': 7, 'access': 'w', 'width': 8, 'count': 1, 'stride': 1, 'space': 'z85c30_wr_prime', 'reset': 'unknown', 'grade': 'inferred'}}
WORDS = {}
FIELDS = {'rr0': {'break_abort': (7, 7), 'tx_underrun': (6, 6), 'cts': (5, 5), 'sync_hunt': (4, 4), 'dcd': (3, 3), 'tx_empty': (2, 2), 'zero_count': (1, 1), 'rx_available': (0, 0)}, 'rr1': {'end_of_frame': (7, 7), 'crc_framing_error': (6, 6), 'rx_overrun': (5, 5), 'parity_error': (4, 4), 'residue': (3, 1), 'all_sent': (0, 0)}, 'rr2': {}, 'rr3': {'a_rx_ip': (5, 5), 'a_tx_ip': (4, 4), 'a_ext_ip': (3, 3), 'b_rx_ip': (2, 2), 'b_tx_ip': (1, 1), 'b_ext_ip': (0, 0)}, 'rr5': {}, 'rr8': {}, 'rr10': {}, 'rr12': {}, 'rr13': {}, 'rr14': {}, 'rr15': {}, 'ctrl_b': {}, 'data_b': {}, 'ctrl_a': {}, 'data_a': {}, 'wr0': {'crc': (7, 6), 'command': (5, 3), 'pointer': (2, 0)}, 'wr1': {'wait_dma_enable': (7, 7), 'wait_dma_function': (6, 6), 'wait_dma_on_rx': (5, 5), 'rx_int_mode': (4, 3), 'parity_special': (2, 2), 'tx_int_enable': (1, 1), 'ext_int_enable': (0, 0)}, 'wr2': {}, 'wr3': {'rx_bits': (7, 6), 'auto_enables': (5, 5), 'enter_hunt': (4, 4), 'rx_crc_enable': (3, 3), 'address_search': (2, 2), 'sync_load_inhibit': (1, 1), 'rx_enable': (0, 0)}, 'wr4': {'clock_mode': (7, 6), 'sync_mode': (5, 4), 'stop_bits': (3, 2), 'parity_even': (1, 1), 'parity_enable': (0, 0)}, 'wr5': {'dtr': (7, 7), 'tx_bits': (6, 5), 'send_break': (4, 4), 'tx_enable': (3, 3), 'crc16': (2, 2), 'rts': (1, 1), 'tx_crc_enable': (0, 0)}, 'wr6': {}, 'wr7': {}, 'wr8': {}, 'wr9': {'reset': (7, 6), 'soft_intack': (5, 5), 'status_high': (4, 4), 'mie': (3, 3), 'dlc': (2, 2), 'nv': (1, 1), 'vis': (0, 0)}, 'wr10': {}, 'wr11': {'rtxc_xtal': (7, 7), 'rx_clock': (6, 5), 'tx_clock': (4, 3), 'trxc_out': (2, 2), 'trxc_source': (1, 0)}, 'wr12': {}, 'wr13': {}, 'wr14': {'dpll_command': (7, 5), 'local_loopback': (4, 4), 'auto_echo': (3, 3), 'dtr_req_function': (2, 2), 'brg_source': (1, 1), 'brg_enable': (0, 0)}, 'wr15': {'break_abort_ie': (7, 7), 'tx_underrun_ie': (6, 6), 'cts_ie': (5, 5), 'sync_hunt_ie': (4, 4), 'dcd_ie': (3, 3), 'sdlc_fifo_enable': (2, 2), 'zero_count_ie': (1, 1), 'wr7p_enable': (0, 0)}, 'wr7p': {'extended_read_enable': (6, 6), 'complete_crc_rx': (5, 5), 'dtr_req_fast': (4, 4), 'force_txd_high': (3, 3), 'auto_rts_deactivate': (2, 2), 'auto_eom_reset': (1, 1), 'auto_tx_flag': (0, 0)}}
ENUMS = {}
FIELD_ENUM = {}
CONSTANTS = {'CMD_ENABLE_INT_NEXT_RX': {'value': 32, 'count': 1, 'stride': 1}, 'CMD_ERROR_RESET': {'value': 48, 'count': 1, 'stride': 1}, 'CMD_NULL': {'value': 0, 'count': 1, 'stride': 1}, 'CMD_POINT_HIGH': {'value': 8, 'count': 1, 'stride': 1}, 'CMD_RESET_EXT_STATUS': {'value': 16, 'count': 1, 'stride': 1}, 'CMD_RESET_IUS': {'value': 56, 'count': 1, 'stride': 1}, 'CMD_RESET_TX_INT': {'value': 40, 'count': 1, 'stride': 1}, 'RESET_CHANNEL_A': {'value': 128, 'count': 1, 'stride': 1}, 'RESET_CHANNEL_B': {'value': 64, 'count': 1, 'stride': 1}, 'RESET_HARDWARE': {'value': 192, 'count': 1, 'stride': 1}}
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
