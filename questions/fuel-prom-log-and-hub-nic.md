# Fuel: the factory contents of the PROM log, and where the base I/O's node identity value comes from

Open: what a shipped Fuel's second boot flash holds (the PROM variable log with `LastModule`), and the origin of the base I/O
candidate that the IP35 PROM uses when the node's own identity read fails.

What is read ([the PROM page](../software/firmware/ip35/ip34-prom-node-identity-and-module-number.md)): a blank or unwritten log makes
`LastModule` read as the fallback `0`, which becomes module number 0 in the node board record and stops the boot at the "rack and
bay position not assigned" banner. The node identity read tries the variable `OverrideNIC`, then the controller's request 4. On
failure the PROM prints that the identity is broken and substitutes the base I/O's value (stack word at `+0x48` of the routine
at `0x1fc6a4e0`) or a value from the real-time counter.

What is unknown:

1. The contents of a Fuel's PROM log blocks at flash offsets `0x9e0000` and `0x9f0000` before and after a first boot, including
   `LastModule`. No Fuel flash dump is held.
2. Where the base I/O candidate at stack `+0x48` is filled, and the stored word whose bit 1 selects between it and the counter
   value.
3. The formula of the counter-derived value after the first twelve instructions of `0x1fc6b73c`.

Routes: a flash read-back of a Fuel (reads only), or reading the callers of `0x1fc6a4e0` for the `+0x48` store.
