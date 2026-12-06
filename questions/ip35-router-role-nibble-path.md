# Origin 3000 router role: how the L1's router-type nibble reaches the PROM's register `0x50`

Question. The L1 stores a router type (`0xf` ordinary, `0xe` meta, `0xc` repeater) and the IP35 PROM decodes bits 23:20 of router register `0x50` into the same three classes. What carries the value from one to the other, and are the register bits role flags or position bits?

What is settled is on [the role-flags page](../platforms/ip35/prom-router-role-flags.md): the decode, the class precedence and the L1 report text. The R-brick page already records that the L1's reset release writes the nibble to the router-control expander ([R-brick page](../platforms/bricks/rbrick.md)); a prior note that searched the L1 listing found no other hardware write of it (carried from a prior note; not re-read here).

Open parts:

- Which router-chip input each of the four expander pins reaches, and so whether the nibble lands in bits 23:20 of register `0x50`. The match of three values to three decoded classes is a correlation, **inferred**. Route that would settle it: a router board drawing or a power-up trace of the expander and register `0x50` on one R-brick.
- Whether register `0x50` of the Origin 3800 router is the register the published SN1 router header calls the control register with a four-bit position field. The PROM reads offset `0x50` either way; the name rests on the public header. **Unknown.**
- The source of the fat-tree bits 14:12 of the PROM's flag halfword, and what the third class (neither flag) means for a router reached through a hub. **Unknown**; nothing in the router discovery routine sets bits 14:12.
- What a nibble other than `0xc`, `0xe` or `0xf` does. The L1 rewrites such a value to `0xf`; the PROM decode would give repeater for `0xd` and both flags for `0x0` to `0x3`. **Inferred** from the instructions, never seen.
- The PROM-side wording: the published header calls bits 23:20 position bits, while the PROM uses bits 21:20 as role flags. The role reading is the one the code supports.
