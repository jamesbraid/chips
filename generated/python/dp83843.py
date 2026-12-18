"""generated from devices/dp83843/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 a6f3d43214672876d57f33793a3a7582aaf024392400b739430b75a18c04c311
National DP83843 PHYTER 10/100 Mb/s transceiver, MII registers (Origin 300 IO-8)"""

UNIT = 'dp83843'
REGISTERS = {'bmcr': {'offset': 0, 'access': 'rw', 'width': 16, 'count': 1, 'stride': 1, 'space': 'mii', 'reset': 'unknown', 'grade': 'inferred'}, 'bmsr': {'offset': 1, 'access': 'r', 'width': 16, 'count': 1, 'stride': 1, 'space': 'mii', 'reset': 30793, 'grade': 'inferred'}, 'aner': {'offset': 6, 'access': 'r', 'width': 16, 'count': 1, 'stride': 1, 'space': 'mii', 'reset': 4, 'grade': 'inferred'}, 'pcsr': {'offset': 22, 'access': 'rw', 'width': 16, 'count': 1, 'stride': 1, 'space': 'mii', 'reset': 'unknown', 'grade': 'established'}, 'lbr': {'offset': 23, 'access': 'rw', 'width': 16, 'count': 1, 'stride': 1, 'space': 'mii', 'reset': 0, 'grade': 'established'}, 'btscr': {'offset': 24, 'access': 'rw', 'width': 16, 'count': 1, 'stride': 1, 'space': 'mii', 'reset': 0, 'grade': 'established'}, 'phyctrl': {'offset': 25, 'access': 'rw', 'width': 16, 'count': 1, 'stride': 1, 'space': 'mii', 'reset': 'unknown', 'grade': 'established'}}
WORDS = {}
FIELDS = {'bmcr': {'loopback': (14, 14), 'speed_100': (13, 13), 'an_enable': (12, 12), 'power_down': (11, 11), 'isolate': (10, 10), 'restart_an': (9, 9), 'duplex': (8, 8), 'collision_test': (7, 7)}, 'bmsr': {'preamble_suppression': (6, 6), 'an_complete': (5, 5), 'link_status': (2, 2)}, 'aner': {'next_page_able': (2, 2)}, 'pcsr': {'single_sd': (15, 15), 'fefi_en': (14, 14), 'descr_to_rst': (13, 13), 'descr_to_sel': (12, 12), 'descr_to_dis': (11, 11), 'ld_scr_sd': (10, 10), 'tx_quiet': (9, 9), 'tx_pattern': (8, 7), 'f_link_100': (6, 6), 'cim_dis': (5, 5), 'cim_status': (4, 4), 'code_err': (3, 3), 'pme_err': (2, 2), 'link_err': (1, 1), 'pkt_err': (0, 0)}, 'lbr': {'bp_stretch': (14, 14), 'bp_4b5b': (13, 13), 'bp_scr': (12, 12), 'bp_rx': (11, 11), 'bp_tx': (10, 10), 'data_path_100': (9, 7), 'tw_loopback': (5, 5), 'endec_10_loopback': (4, 4)}, 'btscr': {'aui_tpi': (13, 13), 'rx_serial': (12, 12), 'tx_serial': (11, 11), 'pol_ds': (10, 10), 'autosw_en': (9, 9), 'lp_ds': (8, 8), 'full_duplex_or_repeater_readback': (7, 7), 'ls_sel': (6, 6), 'aui_sel': (5, 5), 'jab_ds': (4, 4), 'thin_sel': (3, 3), 'rx_filt_ds': (2, 2)}, 'phyctrl': {'tw_eqsel': (13, 12), 'tw_blw_ds': (11, 11), 'repeater': (9, 9), 'led_txrx_mode': (8, 7), 'led_dup_mode': (6, 6), 'fx_en': (5, 5), 'phyaddr': (4, 0)}}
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
