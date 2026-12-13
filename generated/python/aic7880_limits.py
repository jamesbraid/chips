"""generated from devices/aic7880/registers-extra.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 210d849abbd0c7690d023da448e589ceebd93c7fe8cda9d61ef7ed5447f0a394
Adaptec AIC-7880 SCSI controller on the O2: identity and storage sizes"""

UNIT = 'aic7880_limits'
REGISTERS = {}
WORDS = {}
FIELDS = {}
ENUMS = {}
FIELD_ENUM = {}
CONSTANTS = {'DATA_FIFO_BYTES': {'value': 256, 'count': 1, 'stride': 1}, 'PCI_DEVICE_ID': {'value': 32888, 'count': 1, 'stride': 1}, 'PCI_VENDOR_ID': {'value': 36868, 'count': 1, 'stride': 1}, 'QUEUE_ENTRIES_EXTERNAL': {'value': 255, 'count': 1, 'stride': 1}, 'QUEUE_ENTRIES_INTERNAL': {'value': 16, 'count': 1, 'stride': 1}, 'QUEUE_IN_EMPTY_FILL': {'value': 255, 'count': 1, 'stride': 1}, 'REGISTER_BLOCK_BYTES': {'value': 256, 'count': 1, 'stride': 1}, 'RESET_DELAY_ROUNDS': {'value': 4000, 'count': 1, 'stride': 1}, 'SCB_DOORBELL_SCRATCH_OFFSET': {'value': 65, 'count': 1, 'stride': 1}, 'SCB_PAGES_EXTERNAL_MAX': {'value': 256, 'count': 1, 'stride': 1}, 'SCB_PAGES_INTERNAL': {'value': 16, 'count': 1, 'stride': 1}, 'SCB_PAGE_BYTES': {'value': 32, 'count': 1, 'stride': 1}, 'SCRATCH_RAM_BYTES': {'value': 64, 'count': 1, 'stride': 1}, 'SCSI_FIFO_BYTES': {'value': 16, 'count': 1, 'stride': 1}, 'SEQUENCER_WORDS': {'value': 512, 'count': 1, 'stride': 1}, 'SEQUENCER_WORD_BITS': {'value': 29, 'count': 1, 'stride': 1}, 'SEQUENCER_WORD_BYTES': {'value': 4, 'count': 1, 'stride': 1}}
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
