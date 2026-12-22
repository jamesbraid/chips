"""generated from devices/bedrock/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 42fffc78d6b2a47998b14d024a01558a6ec4737cb10155f5b1418b07a3d764d9
Bedrock (node controller), Origin 3000 family"""

UNIT = 'bedrock'
REGISTERS = {'pi1_cpu_protect': {'offset': 2097152, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_io_protect': {'offset': 2097168, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_region_present': {'offset': 2097176, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_calias_size': {'offset': 2097192, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_crb_scale_factor': {'offset': 2097208, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_cpu_present_a': {'offset': 2097216, 'access': 'r', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_cpu_present_b': {'offset': 2097224, 'access': 'r', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_cpu_enable_a': {'offset': 2097232, 'access': 'r', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_cpu_enable_b': {'offset': 2097240, 'access': 'r', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_int_pend_mod': {'offset': 2097296, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_int_pend0': {'offset': 2097304, 'access': 'r', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_int_mask0_a': {'offset': 2097320, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_int_mask1_a': {'offset': 2097328, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_int_mask0_b': {'offset': 2097336, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_int_mask1_b': {'offset': 2097344, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_cc_mask': {'offset': 2097384, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_int_pend1_remap': {'offset': 2097392, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_rt_compare_a': {'offset': 2097416, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_rt_compare_b': {'offset': 2097424, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_rt_int_en_a': {'offset': 2097472, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_rt_int_en_b': {'offset': 2097480, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_prof_int_en_a': {'offset': 2097488, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_prof_int_en_b': {'offset': 2097496, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_err_int_pend': {'offset': 2098176, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_err_int_mask_a': {'offset': 2098184, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_err_int_mask_b': {'offset': 2098192, 'access': 'rw', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_err_stack_addr_a': {'offset': 2098200, 'access': 'r', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_err_stack_addr_b': {'offset': 2098208, 'access': 'r', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_err_stack_size': {'offset': 2098216, 'access': 'r', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_err_status0_a_clr': {'offset': 2098232, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_err_status1_a_clr': {'offset': 2098248, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_err_status0_b_clr': {'offset': 2098264, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_err_status1_b_clr': {'offset': 2098280, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_spurious_hdr_0': {'offset': 2098376, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'pi1_spurious_hdr_1': {'offset': 2098384, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'reg_210000': {'offset': 2162688, 'access': 'w', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'reg_4002c8': {'offset': 4195016, 'access': 'r', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'reg_682008': {'offset': 6823944, 'access': 'r', 'width': 64, 'count': 1, 'stride': 8, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'boot_space_off_000064': {'offset': 100, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': 'bedrock_boot_space', 'reset': 'unknown', 'grade': 'established'}, 'boot_space_off_000078': {'offset': 120, 'access': 'r', 'width': 64, 'count': 1, 'stride': 8, 'space': 'bedrock_boot_space', 'reset': 'unknown', 'grade': 'established'}, 'boot_space_off_000080': {'offset': 128, 'access': 'r', 'width': 64, 'count': 1, 'stride': 8, 'space': 'bedrock_boot_space', 'reset': 'unknown', 'grade': 'established'}, 'boot_space_off_00008c': {'offset': 140, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': 'bedrock_boot_space', 'reset': 'unknown', 'grade': 'established'}, 'boot_space_off_00009c': {'offset': 156, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': 'bedrock_boot_space', 'reset': 'unknown', 'grade': 'established'}, 'boot_space_off_0000a0': {'offset': 160, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': 'bedrock_boot_space', 'reset': 'unknown', 'grade': 'established'}, 'boot_space_off_0000a4': {'offset': 164, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': 'bedrock_boot_space', 'reset': 'unknown', 'grade': 'established'}}
WORDS = {}
FIELDS = {'pi1_cpu_protect': {}, 'pi1_io_protect': {}, 'pi1_region_present': {}, 'pi1_calias_size': {}, 'pi1_crb_scale_factor': {}, 'pi1_cpu_present_a': {}, 'pi1_cpu_present_b': {}, 'pi1_cpu_enable_a': {}, 'pi1_cpu_enable_b': {}, 'pi1_int_pend_mod': {}, 'pi1_int_pend0': {}, 'pi1_int_mask0_a': {}, 'pi1_int_mask1_a': {}, 'pi1_int_mask0_b': {}, 'pi1_int_mask1_b': {}, 'pi1_cc_mask': {}, 'pi1_int_pend1_remap': {}, 'pi1_rt_compare_a': {}, 'pi1_rt_compare_b': {}, 'pi1_rt_int_en_a': {}, 'pi1_rt_int_en_b': {}, 'pi1_prof_int_en_a': {}, 'pi1_prof_int_en_b': {}, 'pi1_err_int_pend': {}, 'pi1_err_int_mask_a': {}, 'pi1_err_int_mask_b': {}, 'pi1_err_stack_addr_a': {}, 'pi1_err_stack_addr_b': {}, 'pi1_err_stack_size': {}, 'pi1_err_status0_a_clr': {}, 'pi1_err_status1_a_clr': {}, 'pi1_err_status0_b_clr': {}, 'pi1_err_status1_b_clr': {}, 'pi1_spurious_hdr_0': {}, 'pi1_spurious_hdr_1': {}, 'reg_210000': {}, 'reg_4002c8': {}, 'reg_682008': {}, 'boot_space_off_000064': {}, 'boot_space_off_000078': {}, 'boot_space_off_000080': {}, 'boot_space_off_00008c': {}, 'boot_space_off_00009c': {}, 'boot_space_off_0000a0': {}, 'boot_space_off_0000a4': {}}
ENUMS = {}
FIELD_ENUM = {}
CONSTANTS = {'BOOT_SPACE_OFF_000064_B_15_0': {'value': 65535, 'count': 1, 'stride': 1}, 'BOOT_SPACE_OFF_000064_B_8_0': {'value': 511, 'count': 1, 'stride': 1}, 'PI1_INT_PEND_MOD_V_100': {'value': 256, 'count': 1, 'stride': 1}, 'PI1_INT_PEND_MOD_V_64': {'value': 100, 'count': 1, 'stride': 1}}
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
