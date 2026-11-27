"""generated from devices/ics1890/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 52545871a4e54a1aca0f24f7514741921bd377cec31fddd0bdc8372addafab54
ICS1890 10Base-T/100Base-TX PHYceiver, MII management registers (Octane base I/O)"""

UNIT = 'ics1890'
REGISTERS = {'physid1': {'offset': 2, 'access': 'rw', 'width': 16, 'count': 1, 'stride': 1, 'space': 'mii', 'reset': 21, 'grade': 'established'}, 'physid2': {'offset': 3, 'access': 'rw', 'width': 16, 'count': 1, 'stride': 1, 'space': 'mii', 'reset': 62499, 'grade': 'established'}, 'extended_control': {'offset': 16, 'access': 'rw', 'width': 16, 'count': 1, 'stride': 1, 'space': 'mii', 'reset': 'unknown', 'grade': 'established'}}
WORDS = {}
FIELDS = {'physid1': {'oui_bits_3_18': (15, 0)}, 'physid2': {'oui_bits_19_24': (15, 10), 'model_number': (9, 4), 'revision_number': (3, 0)}, 'extended_control': {'command_override': (15, 15), 'phy_address': (10, 6), 'reserved_for_ics_4': (4, 4)}}
ENUMS = {'model_number': {1: 'ics1889', 2: 'ics1890'}, 'revision_number': {0: 'ics_internal_release', 1: 'first_alpha_customer_samples', 2: 'first_general_release', 3: 'ics1890_j_release_and_above'}}
FIELD_ENUM = {'physid2.model_number': 'model_number', 'physid2.revision_number': 'revision_number'}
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
