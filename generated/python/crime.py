"""generated from devices/crime/registers.toml by defs-gen - do not edit, change the source
defs-gen 4
input sha256 4a2cbc038faee9260adce754fb92038c9ec94e1634ff37b201a5855738fc1593
CRIME (O2 memory controller, CPU interface and interrupts)"""

UNIT = 'crime'
REGISTERS = {'crm_id': {'offset': 0, 'access': 'r', 'width': 64, 'count': 1, 'stride': 8, 'space': 'crime', 'reset': 'unknown', 'grade': 'established'}, 'crm_control': {'offset': 8, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': 'crime', 'reset': 'unknown', 'grade': 'established'}, 'crm_intstat': {'offset': 16, 'access': 'r', 'width': 64, 'count': 1, 'stride': 8, 'space': 'crime', 'reset': 'unknown', 'grade': 'established'}, 'crm_intmask': {'offset': 24, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': 'crime', 'reset': 'unknown', 'grade': 'established'}, 'crm_softint': {'offset': 32, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': 'crime', 'reset': 'unknown', 'grade': 'established'}, 'crm_hardint': {'offset': 40, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': 'crime', 'reset': 'unknown', 'grade': 'established'}, 'crm_watchdog': {'offset': 48, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': 'crime', 'reset': 'unknown', 'grade': 'established'}, 'crm_timer': {'offset': 56, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': 'crime', 'reset': 'unknown', 'grade': 'established'}, 'crm_cpu_error_addr': {'offset': 64, 'access': 'r', 'width': 64, 'count': 1, 'stride': 8, 'space': 'crime', 'reset': 'unknown', 'grade': 'established'}, 'crm_cpu_error_stat_1_1': {'offset': 72, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': 'crime', 'reset': 'unknown', 'grade': 'established'}, 'cpu_error_enable': {'offset': 80, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': 'crime', 'reset': 'unknown', 'grade': 'inferred'}, 'vice_error_addr': {'offset': 88, 'access': 'r', 'width': 64, 'count': 1, 'stride': 8, 'space': 'crime', 'reset': 'unknown', 'grade': 'inferred'}, 'mc_control': {'offset': 512, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': 'crime', 'reset': 'unknown', 'grade': 'established'}, 'mc_bank_control': {'offset': 520, 'access': 'rw', 'width': 64, 'count': 8, 'stride': 8, 'space': 'crime', 'reset': 'unknown', 'grade': 'established'}, 'mc_refresh': {'offset': 584, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': 'crime', 'reset': 'unknown', 'grade': 'established'}, 'mc_mem_error_stat': {'offset': 592, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': 'crime', 'reset': 'unknown', 'grade': 'established'}, 'mc_mem_error_addr': {'offset': 600, 'access': 'r', 'width': 64, 'count': 1, 'stride': 8, 'space': 'crime', 'reset': 'unknown', 'grade': 'established'}, 'mc_ecc_syndrome': {'offset': 608, 'access': 'r', 'width': 64, 'count': 1, 'stride': 8, 'space': 'crime', 'reset': 'unknown', 'grade': 'established'}, 'mc_ecc_check': {'offset': 616, 'access': 'r', 'width': 64, 'count': 1, 'stride': 8, 'space': 'crime', 'reset': 'unknown', 'grade': 'established'}, 'mc_ecc_replace': {'offset': 624, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': 'crime', 'reset': 'unknown', 'grade': 'established'}, 'crm_cpu_error_stat': {'offset': 16456, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': 'crime', 'reset': 'unknown', 'grade': 'established'}}
WORDS = {}
FIELDS = {'crm_id': {'id_value': (7, 4), 'revision': (3, 0)}, 'crm_control': {'r5000_sysad_parity_gen': (13, 13), 'crime_sysad_check': (12, 12), 'cold_reset': (11, 11), 'soft_reset': (10, 10), 'watchdog_enable': (9, 9), 'endianness': (8, 8), 'juice_mode': (7, 5)}, 'crm_intstat': {'vice': (31, 31), 'cpu_syscorerr': (30, 30), 'software': (29, 28), 're_idle_level': (27, 27), 're_fifo_full_level': (26, 26), 're_fifo_empty_level': (25, 25), 're_idle_edge': (24, 24), 're_fifo_full_edge': (23, 23), 're_fifo_empty_edge': (22, 22), 'memory_error': (21, 21), 'cpu_interface_error': (20, 20), 'gbe': (19, 16), 'mace': (15, 0)}, 'crm_intmask': {'enable': (31, 0)}, 'crm_softint': {'software': (29, 28), 'interrupts': (24, 0)}, 'crm_hardint': {'vice': (31, 31), 'cpu_syscorerr_edge': (30, 30), 'software': (29, 28), 're_idle_level': (27, 27), 're_fifo_full_level': (26, 26), 're_fifo_empty_level': (25, 25), 're_idle_edge': (24, 24), 're_fifo_full_edge': (23, 23), 're_fifo_empty_edge': (22, 22), 'memory_error': (21, 21), 'cpu_interface_error': (20, 20), 'gbe_edge': (19, 16), 'mace': (15, 0)}, 'crm_watchdog': {'soft_timeout': (20, 20), 'value': (19, 0)}, 'crm_timer': {'value': (31, 0)}, 'crm_cpu_error_addr': {'address': (31, 0)}, 'crm_cpu_error_stat_1_1': {'pio_address_39_34': (8, 3), 'cpu_illegal_address': (2, 2), 'vice_write_parity': (1, 1), 'cpu_write_parity': (0, 0)}, 'cpu_error_enable': {}, 'vice_error_addr': {}, 'mc_control': {'ecc_replacement_select': (1, 1), 'ecc_enable': (0, 0)}, 'mc_bank_control': {'sdram_size': (8, 8), 'bank_select': (4, 0)}, 'mc_refresh': {'refresh_count': (10, 0)}, 'mc_mem_error_stat': {'rmw_invalid_address': (27, 27), 'write_invalid_address': (26, 26), 'read_invalid_address': (25, 25), 'rmw_ecc_read_error': (24, 24), 'ecc_read_error': (23, 23), 'multiple_hard_errors': (22, 22), 'hard_error': (21, 21), 'soft_error': (20, 20), 'cpu_access': (18, 18), 'vice_access': (17, 17), 'gbe_access': (16, 16), 're_access': (15, 15), 're_source_id': (14, 8), 'mace_access': (7, 7), 'mace_source_id': (6, 0)}, 'mc_mem_error_addr': {'address': (29, 0)}, 'mc_ecc_syndrome': {'syndrome_255_192': (31, 24), 'syndrome_191_128': (23, 16), 'syndrome_127_64': (15, 8), 'syndrome_63_0': (7, 0)}, 'mc_ecc_check': {'check_255_192': (31, 24), 'check_191_128': (23, 16), 'check_127_64': (15, 8), 'check_63_0': (7, 0)}, 'mc_ecc_replace': {'replacement_check': (7, 0)}, 'crm_cpu_error_stat': {'pio_address_39_34': (8, 3), 'cpu_illegal_address': (2, 2), 'vice_write_parity': (1, 1), 'cpu_write_parity': (0, 0)}}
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
