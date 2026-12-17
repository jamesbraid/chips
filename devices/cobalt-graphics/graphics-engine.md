# Cobalt graphics: the rendering engine

The rendering engine's register window, the packet queue in main memory and the packet headers. The page moved to the cobalt repository: [devices/cobalt-graphics/graphics-engine.md](https://github.com/jamesbraid/cobalt/blob/main/devices/cobalt-graphics/graphics-engine.md).

In short (inferred from driver use): the window is `0xc8000000`, `0x19000` bytes; software builds a chain of packets in main memory and sets an ownership bit (bit 0 of a header word) on each node it hands over, and the engine clears it; the engine interrupts on Cobalt pin 25 with a cause word at window `+0x10018`. The register table is the [rendering engine's registers](https://github.com/jamesbraid/cobalt/blob/main/devices/rendering-engine/registers.md).
