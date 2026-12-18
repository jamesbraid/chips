"""generated from devices/bcm5701/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 4f7987d9ab3f1b0737124233a86bb719a0bb5c386badebf288ab7bef12da7195
Broadcom BCM5701 gigabit Ethernet controller (PCI 14e4:1645), identity and the values IRIX's driver programs"""

UNIT = 'bcm5701'
REGISTERS = {}
WORDS = {}
FIELDS = {}
ENUMS = {}
FIELD_ENUM = {}
CONSTANTS = {'CHIP_ID_A0': {'value': 0, 'count': 1, 'stride': 1}, 'CHIP_ID_B0': {'value': 256, 'count': 1, 'stride': 1}, 'CHIP_ID_B2': {'value': 258, 'count': 1, 'stride': 1}, 'CHIP_ID_B5': {'value': 261, 'count': 1, 'stride': 1}, 'FIRMWARE_MAILBOX_DONE': {'value': 3030026667, 'count': 1, 'stride': 1}, 'FIRMWARE_MAILBOX_MAGIC': {'value': 1264940628, 'count': 1, 'stride': 1}, 'FIRMWARE_MAILBOX_NIC_ADDRESS': {'value': 2896, 'count': 1, 'stride': 1}, 'FIRMWARE_PROGRESS_REGISTER': {'value': 20532, 'count': 1, 'stride': 1}, 'INTERRUPT_MAILBOX_0_LOW': {'value': 516, 'count': 1, 'stride': 1}, 'IRIX_DMA_FLAG_BYTE_STREAM': {'value': 4096, 'count': 1, 'stride': 1}, 'IRIX_DMA_RW_CTRL_5704_PCI': {'value': 1989870720, 'count': 1, 'stride': 1}, 'IRIX_DMA_RW_CTRL_5704_PCIX': {'value': 1989874304, 'count': 1, 'stride': 1}, 'IRIX_DMA_RW_CTRL_PCI': {'value': 1985676416, 'count': 1, 'stride': 1}, 'IRIX_DMA_RW_CTRL_PCIX': {'value': 1984626816, 'count': 1, 'stride': 1}, 'IRIX_FIRMWARE_POLL_PASSES': {'value': 750, 'count': 1, 'stride': 1}, 'IRIX_GRC_MODE_CLEAR': {'value': 54, 'count': 1, 'stride': 1}, 'IRIX_GRC_MODE_SET': {'value': 268632064, 'count': 1, 'stride': 1}, 'IRIX_HOSTCC_MODE': {'value': 1282, 'count': 1, 'stride': 1}, 'IRIX_MBUF_POOL_BASE': {'value': 32768, 'count': 1, 'stride': 1}, 'IRIX_MBUF_POOL_LENGTH': {'value': 98304, 'count': 1, 'stride': 1}, 'IRIX_MISC_HOST_CTRL': {'value': 186, 'count': 1, 'stride': 1}, 'IRIX_RECEIVE_MAX_FRAME': {'value': 1518, 'count': 1, 'stride': 1}, 'IRIX_RETURN_RING_ENTRIES': {'value': 2048, 'count': 1, 'stride': 1}, 'IRIX_RX_COAL_TICKS': {'value': 900, 'count': 1, 'stride': 1}, 'IRIX_RX_MAX_FRAMES': {'value': 130, 'count': 1, 'stride': 1}, 'IRIX_SEND_RING_ENTRIES': {'value': 512, 'count': 1, 'stride': 1}, 'IRIX_SUBSYSTEM_DEVICE_A': {'value': 32784, 'count': 1, 'stride': 1}, 'IRIX_SUBSYSTEM_DEVICE_B': {'value': 32785, 'count': 1, 'stride': 1}, 'IRIX_SUBSYSTEM_DEVICE_C': {'value': 32786, 'count': 1, 'stride': 1}, 'IRIX_SUBSYSTEM_VENDOR': {'value': 4265, 'count': 1, 'stride': 1}, 'IRIX_TX_COAL_TICKS': {'value': 4500, 'count': 1, 'stride': 1}, 'IRIX_TX_MAX_FRAMES': {'value': 64, 'count': 1, 'stride': 1}, 'MAC_ADDRESS_0_OFFSET': {'value': 1040, 'count': 1, 'stride': 1}, 'PCISTATE_CONV_PCI_MODE': {'value': 4, 'count': 1, 'stride': 1}, 'PCI_DEVICE_ID': {'value': 5701, 'count': 1, 'stride': 1}, 'PCI_VENDOR_ID': {'value': 5348, 'count': 1, 'stride': 1}, 'PHY_MII_ADDRESS': {'value': 1, 'count': 1, 'stride': 1}}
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
