# IP27 PROM: pair timing, the port-reset restart and the peer exception flag

Open points left by [software/firmware/ip27/prom-multiprocessor-start.md](../software/firmware/ip27/prom-multiprocessor-start.md).

1. **How long is the pair liveness poll in real time, and how far apart do slices A and B leave reset?** *[route: hardware residue]*
   The PROM reads the other slice's compare register 200,000 times. The published manual says only that the PROM times out;
   nothing held gives a read latency or a release skew. Next: Hub documentation not held, or a timed read on a physical node
   board (needs the owner's agreement first).
2. **Does the Hub port reset the PROM triggers at reset restart both slices?** *[route: hardware residue]* The PROM source says the
   store restarts the writer and stores a marker that must survive; the effect on the other slice is unread. See
   [prom-soft-reset-and-node-number.md](../software/firmware/ip27/prom-soft-reset-and-node-number.md). Next: a Hub register manual page or
   a read on a node board.
3. The inflated monitor image (gzip stream at payload offset 0x75e00) was not read; whether it touches the slice-private
   or flipped low memory is unknown.
