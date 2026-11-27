"""generated from devices/ics1890/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 49e1cffaca7af17f4b9512ae6a54f6612b24178fc5e00c797904b21d7cde7466
ICS1890 10Base-T/100Base-TX PHYceiver, MII management registers (Octane base I/O)"""

UNIT = 'ics1890'
REGISTERS = {'control': {'offset': 0, 'access': 'rw', 'width': 16, 'count': 1, 'stride': 1, 'space': 'ics1890_mii', 'reset': 'unknown', 'grade': 'established'}, 'status': {'offset': 1, 'access': 'r', 'width': 16, 'count': 1, 'stride': 1, 'space': 'ics1890_mii', 'reset': 30729, 'grade': 'established'}, 'physid1': {'offset': 2, 'access': 'rw', 'width': 16, 'count': 1, 'stride': 1, 'space': 'ics1890_mii', 'reset': 21, 'grade': 'established'}, 'physid2': {'offset': 3, 'access': 'rw', 'width': 16, 'count': 1, 'stride': 1, 'space': 'ics1890_mii', 'reset': 62499, 'grade': 'established'}, 'autoneg_advertisement': {'offset': 4, 'access': 'rw', 'width': 16, 'count': 1, 'stride': 1, 'space': 'ics1890_mii', 'reset': 481, 'grade': 'established'}, 'autoneg_link_partner': {'offset': 5, 'access': 'r', 'width': 16, 'count': 1, 'stride': 1, 'space': 'ics1890_mii', 'reset': 0, 'grade': 'established'}, 'autoneg_expansion': {'offset': 6, 'access': 'r', 'width': 16, 'count': 1, 'stride': 1, 'space': 'ics1890_mii', 'reset': 0, 'grade': 'established'}, 'reserved_ieee': {'offset': 7, 'access': 'rw', 'width': 16, 'count': 9, 'stride': 1, 'space': 'ics1890_mii', 'reset': 'unknown', 'grade': 'established'}, 'extended_control': {'offset': 16, 'access': 'rw', 'width': 16, 'count': 1, 'stride': 1, 'space': 'ics1890_mii', 'reset': 'unknown', 'grade': 'established'}, 'quickpoll': {'offset': 17, 'access': 'r', 'width': 16, 'count': 1, 'stride': 1, 'space': 'ics1890_mii', 'reset': 'unknown', 'grade': 'established'}, 'tenbaset_operations': {'offset': 18, 'access': 'rw', 'width': 16, 'count': 1, 'stride': 1, 'space': 'ics1890_mii', 'reset': 'unknown', 'grade': 'established'}, 'extended_control2': {'offset': 19, 'access': 'rw', 'width': 16, 'count': 1, 'stride': 1, 'space': 'ics1890_mii', 'reset': 'unknown', 'grade': 'established'}, 'reserved_ics': {'offset': 20, 'access': 'rw', 'width': 16, 'count': 12, 'stride': 1, 'space': 'ics1890_mii', 'reset': 'unknown', 'grade': 'established'}}
WORDS = {}
FIELDS = {'control': {'reset': (15, 15), 'loopback': (14, 14), 'data_rate': (13, 13), 'autoneg_enable': (12, 12), 'power_down': (11, 11), 'isolate': (10, 10), 'restart_autoneg': (9, 9), 'duplex_mode': (8, 8), 'collision_test': (7, 7), 'reserved': (6, 0)}, 'status': {'t4_capable': (15, 15), 'tx_full_duplex': (14, 14), 'tx_half_duplex': (13, 13), 't_full_duplex': (12, 12), 't_half_duplex': (11, 11), 'reserved_ieee': (10, 7), 'mf_preamble_suppression': (6, 6), 'autoneg_complete': (5, 5), 'remote_fault': (4, 4), 'autoneg_ability': (3, 3), 'link_status': (2, 2), 'jabber_detect': (1, 1), 'extended_capability': (0, 0)}, 'physid1': {'oui_bits_3_18': (15, 0)}, 'physid2': {'oui_bits_19_24': (15, 10), 'model_number': (9, 4), 'revision_number': (3, 0)}, 'autoneg_advertisement': {'next_page': (15, 15), 'reserved_ieee_14': (14, 14), 'remote_fault': (13, 13), 'taf_reserved': (12, 10), 'taf_100base_t4': (9, 9), 'taf_100base_tx_fd': (8, 8), 'taf_100base_tx_hd': (7, 7), 'taf_10base_t_fd': (6, 6), 'taf_10base_t_hd': (5, 5), 'selector': (4, 0)}, 'autoneg_link_partner': {'next_page': (15, 15), 'reserved_ieee_14': (14, 14), 'remote_fault': (13, 13), 'taf_reserved': (12, 10), 'taf_100base_t4': (9, 9), 'taf_100base_tx_fd': (8, 8), 'taf_100base_tx_hd': (7, 7), 'taf_10base_t_fd': (6, 6), 'taf_10base_t_hd': (5, 5), 'selector': (4, 0)}, 'autoneg_expansion': {'reserved': (15, 5), 'parallel_detection_fault': (4, 4), 'link_partner_next_page_able': (3, 3), 'next_page_able': (2, 2), 'page_received': (1, 1), 'link_partner_autoneg_able': (0, 0)}, 'reserved_ieee': {}, 'extended_control': {'command_override': (15, 15), 'reserved_for_ics_14_11': (14, 11), 'phy_address': (10, 6), 'scrambler_test_mode': (5, 5), 'reserved_for_ics_4': (4, 4), 'nrz1_encoding': (3, 3), 'invalid_error_code_test': (2, 2), 'reserved_for_ics_1': (1, 1), 'stream_cipher_disable': (0, 0)}, 'quickpoll': {'data_rate': (15, 15), 'duplex': (14, 14), 'an_progress': (13, 11), 'receive_signal_error': (10, 10), 'pll_lock_error': (9, 9), 'false_carrier_detect': (8, 8), 'invalid_symbol': (7, 7), 'halt_symbol': (6, 6), 'premature_end': (5, 5), 'autoneg_complete': (4, 4), 'signal_detect': (3, 3), 'jabber_detect': (2, 2), 'remote_fault': (1, 1), 'link_status': (0, 0)}, 'tenbaset_operations': {'reserved_for_ics_15': (15, 15), 'polarity_reversed': (14, 14), 'reserved_for_ics_13_6': (13, 6), 'jabber_inhibit': (5, 5), 'reserved_for_ics_4': (4, 4), 'auto_polarity_inhibit': (3, 3), 'sqe_test_inhibit': (2, 2), 'link_loss_inhibit': (1, 1), 'squelch_inhibit': (0, 0)}, 'extended_control2': {'node_repeater_mode': (15, 15), 'hw_sw_priority': (14, 14), 'link_partner_remote_fault_capable': (13, 13), 'reserved_for_ics_12_11': (12, 11), 'transmitted_remote_fault': (10, 10), 'reserved_for_ics_9_5': (9, 5), 'autoneg_powerup_remote_fault': (4, 4), 'reserved_for_ics_3_1': (3, 1), 'auto_100base_tx_powerdown': (0, 0)}, 'reserved_ics': {}}
ENUMS = {'model_number': {1: 'ics1889', 2: 'ics1890'}, 'revision_number': {0: 'ics_internal_release', 1: 'first_alpha_customer_samples', 2: 'first_general_release', 3: 'ics1890_j_release_and_above'}, 'selector': {1: 'ieee_802_3', 2: 'ieee_802_9'}, 'an_progress': {0: 'idle', 1: 'parallel_detected', 2: 'parallel_detection_failure', 3: 'ability_matched', 4: 'acknowledge_match_failure', 5: 'acknowledge_matched', 6: 'consistency_match_failure', 7: 'consistency_matched_or_complete'}}
FIELD_ENUM = {'physid2.model_number': 'model_number', 'physid2.revision_number': 'revision_number', 'autoneg_advertisement.selector': 'selector', 'autoneg_link_partner.selector': 'selector', 'quickpoll.an_progress': 'an_progress'}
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
