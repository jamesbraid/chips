# Tezro rack: what is in the optional second enclosure, and how is it seen by the PROM and IRIX?

Question. The rack Tezro guide describes a second enclosure with no processors, up to eight local DIMMs, four more PCI/PCI-X slots and a NUMAlink to the first enclosure's Bedrock. What board and ASICs does it carry, how does the PROM identify it (module, NASID, memory and CPU records), which PIC hosts its slots, and how is remote memory addressed?

What is on file. [tezro-fitment.md](../platforms/ip53/tezro-fitment.md) holds the guide facts, the captures, and the photographs of an owner-modified enclosure (an `IP53 Node Board` layout card labelling Bedrock and memory banks). None of it identifies the stock enclosure.

## Open items

| Item | State | What would settle it |
|---|---|---|
| Stock second-enclosure board assembly and silicon | the layout card names the board class only; stickers on added boards do not identify the node board | a legible assembly label or chip photograph of an unmodified enclosure, or a service parts list |
| Module and NASID of the second enclosure and its memory and CPU records | no capture; the two-module rack listing is a rack joined to a separate server, and the single-enclosure PROM control found no peer | a stock two-enclosure PROM or L1 inventory with both modules, NASIDs and memory-bank sizes |
| Whether the PROM treats it as a node with memory and no CPU | public Linux and OpenBSD firmware formats can describe one; PROM 6.210 has a "CPU-less nodes" initialization path | the same inventory |
| PIC count, widget and head for its four slots | the guide's Figure 2-4 draws one PIC on the first enclosure only; its repeated bus and slot labels are local names | the same inventory with hardware-graph paths |
| NUMAlink endpoint, routing and remote memory addressing | the guide gives the rate and the connector only | not found in any held document |
| Where the rack's VPro board sits in the PROM's widget space | the rack guide draws VPro on the PCI riser; the deskside capture lists a V12 at widget 12 | a rack capture listing the graphics board with its path |
