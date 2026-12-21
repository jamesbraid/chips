# Fuel: what the controller answers to request 0x0003, and what the PROM does with the letter

Open: the rack, bay and brick-type letter that a physical Fuel's L1 controller returns for the local request `0x0003`, and so what
the IP35 PROM's base I/O type check sees on that machine.

What is read: the Fuel/PE/Origin 300 L1 package builds the reply from a stored rack and bay and a stored letter, and sets
the letter from the node board's name (`IP34` gives `A`); the 1.44.0 and 1.48.1 packages agree on every routine involved
([the L1 page](../devices/l1/fuel-l1-brick-type.md)). The IP35 PROM converts `A` and `4` to `I` and accepts `I`, and a lower-case `a`
would not be converted ([the PROM paths page](../software/firmware/ip35/prom-fuel-class-paths.md)).

What is unknown:

1. **The letter a Fuel sends** (inferred `A`). It depends on the board name text in the Fuel node board's EEPROM, which no capture
   or held image shows, and on whether any console command changed the stored letter.
2. **The stored rack and bay** of a Fuel. Two public Fuel PROM captures print rack 1, bay 1; neither shows the request or the
   reply.
3. **What the PROM prints for the base I/O of a Fuel** ("hubii_link_good: %c-brick attached to module ..."): no Fuel capture of
   that line is held.
4. The meaning of the byte at `0x300002fa` in the L1 data area and of the console command that stores through selector 9.

Routes: a captured request-3 exchange on a Fuel (or an L1 `brick` output), the console line of a verbose PROM boot of a Fuel,
or a read of the node board's EEPROM text. The 1.48.1 package is byte-identical to 1.44.0 in the routines read, so a Fuel
running either gives the same answer from the same stored data.

Related: [PROM brick-class page](../software/firmware/ip35/ip35-prom-l1-brick-class.md), [board class and flash record](ip35-board-class-and-flash-record.md).
