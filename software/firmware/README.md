# Firmware: PROM pages by family

One directory per PROM family: what each PROM does from reset to the boot loader, read from the shipped images. Which held images have IRIX source, and how they match it, is in [source-coverage.md](source-coverage.md).

## Families

- [io4/](io4/README.md): Challenge, Onyx and Power Challenge (Everest): the IO4 PROM monitor and the CPU PROMs it carries
- [ip17/](ip17/README.md): Crimson (IP17)
- [ip20/](ip20/README.md): Indigo with an R4000 (IP20)
- [ip22/](ip22/README.md): Indy, Indigo2 and Power Indigo2 (IP22, IP24)
- [ip27/](ip27/README.md): Origin 2000 and Onyx2 (IP27)
- [ip30/](ip30/README.md): Octane and Octane2 (IP30)
- [ip32/](ip32/README.md): O2 (IP32)
- [ip35/](ip35/README.md): Origin 300, Origin 3000, Onyx 300, Onyx 3000, Fuel and Tezro (IP34, IP35)
- [l1-sysco/](l1-sysco/README.md): the L1 system controller firmware images
- [sn1-ia64/](sn1-ia64/README.md): SN1 IA-64: the simulator fake PROM
- [snprom/](snprom/README.md): Altix and Prism (SN2): PAL, SAL and EFI in the SN2 firmware images
- [visws/](visws/README.md): Visual Workstation 320 and 540

## Pages that span families

- [byte-order.md](byte-order.md): Byte order in shipped SGI MIPS firmware and tools: what exists and what does not
- [prom-environment-compared.md](prom-environment-compared.md): PROM environment stores compared: where each family keeps `console`, how it writes, and what is unknown
- [prom-images.md](prom-images.md): SGI MIPS PROM images we hold
- [source-coverage.md](source-coverage.md): Which SGI PROMs have IRIX source, and how the held images match it
