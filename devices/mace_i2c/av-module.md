# MACE I2C on the O2 A/V module

The transaction shapes the IRIX video driver puts on the [MACE two-wire bus](README.md) for the [module chips](../../platforms/ip32/media-modules.md#module-chips-and-how-irix-identifies-them). Source: IRIX 6.5.30 `mvp.o`, SHA-256 `214b4dfbf57dcdc0dd7a71ff45ce79ae5ab09f2243076c6338436d9d684c5431`. **Established** as driver behaviour.

| Operation | On the bus | Chips |
|---|---|---|
| write (`0x9098`) | start, address, subaddress, data, stop | all |
| table load (`0x92ec`) | start, address, first subaddress, data for each consecutive register, stop | decoder, encoder, camera |
| read with subaddress (`0x8cbc`) | start, address, subaddress, repeated start, address + 1, data, stop | decoder, camera, `0x68`, `0xb6` |
| read without subaddress | start, address + 1, data, stop | encoder, expander `0x70`, the `0x40` chip |

A missing acknowledge is what tells the driver a chip is absent, so a model must not acknowledge addresses it does not implement. The bus runs at 400 kHz only if every answering chip is the decoder or the encoder, and at 100 kHz otherwise.
