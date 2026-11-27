"""generated from devices/uv5/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 8993ab7dfd44166551161add392c877a885cd768dbb0fec5b47295afa7457b29
UV5 (UV 500 generation) hub MMR map"""

UNIT = 'uv5'
REGISTERS = {'node_id': {'offset': 0, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'node_present_0': {'offset': 5120, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'node_present_1': {'offset': 5128, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'int_cmpb': {'offset': 139392, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'ipi_int': {'offset': 394496, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'extio_int0_broadcast': {'offset': 398408, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rtc1_int_config': {'offset': 398784, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'event_occurred0': {'offset': 458752, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'event_occurred0_alias': {'offset': 458760, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'event_occurred1': {'offset': 458880, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'event_occurred1_alias': {'offset': 458888, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'event_occurred2': {'offset': 459008, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'event_occurred2_alias': {'offset': 459016, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'scratch5': {'offset': 721408, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'scratch5_alias': {'offset': 721416, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'scratch5_alias_2': {'offset': 721424, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rtc': {'offset': 917504, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rh10_gam_addr_map_config': {'offset': 4653056, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rh10_gam_mmr_overlay_config': {'offset': 4653200, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rh10_gam_gru_overlay_config': {'offset': 4653232, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rh10_gam_mmioh_overlay_config0': {'offset': 4665344, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rh10_gam_mmioh_redirect_config0': {'offset': 4667392, 'access': 'rw', 'width': 64, 'count': 128, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rh10_gam_mmioh_overlay_config1': {'offset': 4669440, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'rh10_gam_mmioh_redirect_config1': {'offset': 4671488, 'access': 'rw', 'width': 64, 'count': 128, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'gr0_gam_gr_config': {'offset': 6291496, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}}
WORDS = {}
FIELDS = {'node_id': {'ni_port': (62, 57), 'node_id': (38, 32), 'revision': (31, 28), 'part_number': (27, 12), 'manufacturer': (11, 1), 'force1': (0, 0)}, 'node_present_0': {'nodes': (63, 0)}, 'node_present_1': {'nodes': (63, 0)}, 'int_cmpb': {'real_time_cmpb': (55, 0)}, 'ipi_int': {'send': (63, 63), 'apic_id': (47, 16), 'destmode': (11, 11), 'delivery_mode': (10, 8), 'vector': (7, 0)}, 'extio_int0_broadcast': {'enable': (0, 0)}, 'rtc1_int_config': {'apic_id': (63, 32), 'm': (16, 16), 't': (15, 15), 'p': (13, 13), 'status': (12, 12), 'destmode': (11, 11), 'dm': (10, 8), 'vector': (7, 0)}, 'event_occurred0': {'la_seq_trigger': (61, 61), 'l1_to_asic': (60, 60), 'asic_to_l1': (59, 59), 'stop_clock': (58, 58), 'l1_nmi_int': (57, 57), 'lb_irq_int_15': (56, 56), 'lb_irq_int_14': (55, 55), 'lb_irq_int_13': (54, 54), 'lb_irq_int_12': (53, 53), 'lb_irq_int_11': (52, 52), 'lb_irq_int_10': (51, 51), 'lb_irq_int_9': (50, 50), 'lb_irq_int_8': (49, 49), 'lb_irq_int_7': (48, 48), 'lb_irq_int_6': (47, 47), 'lb_irq_int_5': (46, 46), 'lb_irq_int_4': (45, 45), 'lb_irq_int_3': (44, 44), 'lb_irq_int_2': (43, 43), 'lb_irq_int_1': (42, 42), 'lb_irq_int_0': (41, 41), 'system_shutdown_int': (40, 40), 'ni1_aoerr1': (39, 39), 'ni0_aoerr1': (38, 38), 'rt1_aoerr1': (37, 37), 'rt0_aoerr1': (36, 36), 'rdm_aoerr1': (35, 35), 'xb_aoerr1': (34, 34), 'lh3_aoerr1': (33, 33), 'lh2_aoerr1': (32, 32), 'lh1_aoerr1': (31, 31), 'lh0_aoerr1': (30, 30), 'rh1_aoerr1': (29, 29), 'rh0_aoerr1': (28, 28), 'kt_aoerr1': (27, 27), 'lb_aoerr1': (26, 26), 'ni1_aoerr0': (25, 25), 'ni0_aoerr0': (24, 24), 'rt1_aoerr0': (23, 23), 'rt0_aoerr0': (22, 22), 'rdm_aoerr0': (21, 21), 'xb_aoerr0': (20, 20), 'lh3_aoerr0': (19, 19), 'lh2_aoerr0': (18, 18), 'lh1_aoerr0': (17, 17), 'lh0_aoerr0': (16, 16), 'rh1_aoerr0': (15, 15), 'rh0_aoerr0': (14, 14), 'kt_aoerr0': (13, 13), 'lb_aoerr0': (12, 12), 'ni1_hcerr': (11, 11), 'ni0_hcerr': (10, 10), 'rdm_hcerr': (9, 9), 'xb_hcerr': (8, 8), 'lh3_hcerr': (7, 7), 'lh2_hcerr': (6, 6), 'lh1_hcerr': (5, 5), 'lh0_hcerr': (4, 4), 'rh1_hcerr': (3, 3), 'rh0_hcerr': (2, 2), 'kt_hcerr': (1, 1), 'lb_hcerr': (0, 0)}, 'event_occurred0_alias': {}, 'event_occurred1': {'rdm_tlb_int23': (37, 37), 'rdm_tlb_int22': (36, 36), 'rdm_tlb_int21': (35, 35), 'rdm_tlb_int20': (34, 34), 'rdm_tlb_int19': (33, 33), 'rdm_tlb_int18': (32, 32), 'rdm_tlb_int17': (31, 31), 'rdm_tlb_int16': (30, 30), 'rdm_tlb_int15': (29, 29), 'rdm_tlb_int14': (28, 28), 'rdm_tlb_int13': (27, 27), 'rdm_tlb_int12': (26, 26), 'rdm_tlb_int11': (25, 25), 'rdm_tlb_int10': (24, 24), 'rdm_tlb_int9': (23, 23), 'rdm_tlb_int8': (22, 22), 'rdm_tlb_int7': (21, 21), 'rdm_tlb_int6': (20, 20), 'rdm_tlb_int5': (19, 19), 'rdm_tlb_int4': (18, 18), 'rdm_tlb_int3': (17, 17), 'rdm_tlb_int2': (16, 16), 'rdm_tlb_int1': (15, 15), 'rdm_tlb_int0': (14, 14), 'xh_tlb_int5': (13, 13), 'xh_tlb_int4': (12, 12), 'xh_tlb_int3': (11, 11), 'xh_tlb_int2': (10, 10), 'xh_tlb_int1': (9, 9), 'xh_tlb_int0': (8, 8), 'proc_general': (7, 7), 'bau_data': (6, 6), 'profile_int': (5, 5), 'extio_int3': (4, 4), 'extio_int2': (3, 3), 'extio_int1': (2, 2), 'extio_int0': (1, 1), 'ipi_int': (0, 0)}, 'event_occurred1_alias': {}, 'event_occurred2': {'rtc_31': (33, 33), 'rtc_30': (32, 32), 'rtc_29': (31, 31), 'rtc_28': (30, 30), 'rtc_27': (29, 29), 'rtc_26': (28, 28), 'rtc_25': (27, 27), 'rtc_24': (26, 26), 'rtc_23': (25, 25), 'rtc_22': (24, 24), 'rtc_21': (23, 23), 'rtc_20': (22, 22), 'rtc_19': (21, 21), 'rtc_18': (20, 20), 'rtc_17': (19, 19), 'rtc_16': (18, 18), 'rtc_15': (17, 17), 'rtc_14': (16, 16), 'rtc_13': (15, 15), 'rtc_12': (14, 14), 'rtc_11': (13, 13), 'rtc_10': (12, 12), 'rtc_9': (11, 11), 'rtc_8': (10, 10), 'rtc_7': (9, 9), 'rtc_6': (8, 8), 'rtc_5': (7, 7), 'rtc_4': (6, 6), 'rtc_3': (5, 5), 'rtc_2': (4, 4), 'rtc_1': (3, 3), 'rtc_0': (2, 2), 'bau_dashboard_int': (1, 1), 'rtc_interval_int': (0, 0)}, 'event_occurred2_alias': {}, 'scratch5': {'scratch5': (63, 0)}, 'scratch5_alias': {}, 'scratch5_alias_2': {}, 'rtc': {'real_time_clock': (55, 0)}, 'rh10_gam_addr_map_config': {'mk_tme_keyid_bits': (19, 16), 'ls_enable': (12, 12), 'n_skt': (8, 6)}, 'rh10_gam_mmr_overlay_config': {'enable': (63, 63), 'base': (51, 25)}, 'rh10_gam_gru_overlay_config': {'enable': (63, 63), 'n_gru': (54, 52), 'base': (51, 25)}, 'rh10_gam_mmioh_overlay_config0': {'enable': (63, 63), 'n_io': (61, 58), 'm_io': (57, 52), 'base': (51, 26)}, 'rh10_gam_mmioh_redirect_config0': {'nasid': (6, 0)}, 'rh10_gam_mmioh_overlay_config1': {'enable': (63, 63), 'n_io': (61, 58), 'm_io': (57, 52), 'base': (51, 26)}, 'rh10_gam_mmioh_redirect_config1': {'nasid': (6, 0)}, 'gr0_gam_gr_config': {'subspace': (10, 10)}}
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
