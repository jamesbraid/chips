# Firmware: PROM pages by family

One directory per PROM family: what each PROM does from reset to the boot loader, read from the shipped images. Which held images have IRIX source, and how they match it, is in [source-coverage.md](source-coverage.md). Which other shipped binaries carry symbol tables that can label PROM routines is in [symbol-sources.md](symbol-sources.md).

## Families

- [io4/](io4/README.md): Challenge, Onyx and Power Challenge (Everest): the IO4 PROM monitor and the CPU PROMs it carries
- [ip5/](ip5/README.md): IRIS 4D Power Series (IP5)
- [ip17/](ip17/README.md): Crimson (IP17)
- [ip20/](ip20/README.md): Indigo with an R4000 (IP20), with the IP12 and IP6 monitors
- [ip22/](ip22/README.md): Indy, Indigo2 and Power Indigo2 (IP22, IP24)
- [ip27/](ip27/README.md): Origin 2000 and Onyx2 (IP27)
- [ip30/](ip30/README.md): Octane and Octane2 (IP30)
- [ip32/](ip32/README.md): O2 (IP32)
- [ip35/](ip35/README.md): Origin 300, Origin 3000, Onyx 300, Onyx 3000, Fuel and Tezro (IP34, IP35)
- [l1-sysco/](l1-sysco/README.md): the L1 and L2 module controller firmware images
- [sn1-ia64/](sn1-ia64/README.md): SN1 IA-64: the simulator fake PROM
- [snprom/](snprom/README.md): Altix and Prism (SN2): PAL, SAL and EFI in the SN2 firmware images
- [visws/](visws/README.md): Visual Workstation 320 and 540

## Pages that span families

- [byte-order.md](byte-order.md): Byte order in shipped SGI MIPS firmware and tools: what exists and what does not
- [prom-environment-compared.md](prom-environment-compared.md): PROM environment stores compared: where each family keeps `console`, how it writes, and what is unknown
- [prom-images.md](prom-images.md): SGI MIPS PROM images we hold
- [source-coverage.md](source-coverage.md): Which SGI PROMs have IRIX source, and how the held images match it

## Generated output

Each family directory with a `generated/` directory holds the PROM toolkit's output for the published and the held (unpublished) images of that family: `<image>.prom.json` (segment table with load addresses and checks, decoded tables, strings) and `<image>.code.json` (routine and table names recovered from the IRIX 6.5.7 PROM source). [generated-index.json](generated-index.json) lists every image with its family, sha256, version, the steps that ran and the toolkit commit, and records images skipped (no family directory here, or an unpublished image not supplied). The files carry no segment bytes, assets, timestamps, paths or source file names, and are the same bytes on every run of the same toolkit commit on the same inputs. The held IO4 images that carry no banner have no version and are named `<board>prom-unknown-<sha8>`; the toolkit reads them as a single raw segment. The L1 and L2 controller images are named the same way (`l1prom-unknown-<sha8>`, `l2prom-unknown-<sha8>`) because their catalogue rows carry no version, although the toolkit reads each image's release; the IRIX 6.5.9 pair has no suffix. They are generated; do not edit them. The fonts, icons and sounds `promkit assets` extracts are SGI artwork and are not committed.

Regenerate from the repository root, with `SOURCE_DIR` the IRIX 6.5.7 PROM source directory (read only) and `--refresh` to pick up new catalogue rows. The command needs only the Python standard library and a network for the published images:

```sh
python3 retools/tools/prom/promkit publish --target . --source SOURCE_DIR [--refresh] [--images DIR] [--held DIR] [--board BOARD]
```

`--images` and `--held` name directories of local copies matched by sha256, `--board` limits a run to a catalogue board and keeps the other index entries. It takes about fifteen minutes for the 170 published images.

Routine boundaries the generator gets wrong are fixed in `<family>/corrections/<image>.toml`, one file per image keyed by its sha256, never by editing a generated file. `publish` applies the file to the map before names are matched, so a regeneration keeps the fixes, and refuses a correction that no longer fits the map. `promkit bounds IMAGE --out FILE` finds candidates from the image's instructions (merged halves, shared tails written as `"kind":"tail"`, fragments to trim or remove, code that runs into data to cut); each correction says why. A `[[rename]]` correction names an entry, for a name the matcher gets wrong.
