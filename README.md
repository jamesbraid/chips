# chips

Register maps for the system chips in SGI's machines: the memory controllers, node controllers, I/O bridges,
peripheral controllers and interrupt controllers that sit between the CPU and everything else. Covered are the MIPS
workstations and servers (Indigo, Indy, Indigo2, O2, Octane, Onyx, Challenge, Origin, Fuel and Tezro), the
IA-64 Altix and Prism machines and the x86 Visual Workstation 320 and 540.

Most of SGI's own silicon has no public datasheet, so this is worked out the long way. IRIX 6.5.30's kernels,
PROMs and diags, the public IRIX source, old SGI manuals and the Linux and BSD drivers all get read, and every
fact notes where it came from and whether it's established, inferred or still unknown.

What comes out the other end is headers you can build against, in C, Rust, Python, JSON and XML.

## Machines and their chips

| Machine (introduced) | Board | System chips |
|---|---|---|
| Indigo R3000 (1991), Indigo R4000 (1992) | IP12, IP20 | HPC1, INT2, the MC memory controller on the R4000 board, PIC1 on the R3000 board, HAL1 audio |
| Indigo2 (1992), Indy (1993) | IP22, IP24, IP28 | MC, HPC3, INT2, HAL2 audio |
| Challenge and Onyx (1993) | IP19, IP21, IP25 | MC3 memory boards, IO4 board (IA and ID ASICs, EPC peripheral controller) |
| Origin 200, Origin 2000, Onyx2 (1996) | IP29, IP27 | Hub, Crossbow (Origin 2000 and Onyx2), Bridge, IOC3, router |
| O2 (1996) | IP32 | CRIME, MACE, GBE, VICE |
| Octane (1997), Octane2 (2000) | IP30 | HEART, Crossbow, Bridge, IOC3 |
| Visual Workstation 320 and 540 (1999) | Cobalt | Cobalt memory and CPU ASIC, Lithium I/O ASIC |
| Origin 3000, Onyx 3000 (2000) | IP35 | Bedrock, XBridge, PIC (later bricks), IOC3, router, L1 |
| Fuel (2002), Origin 300 | IP34, IP45 | Bedrock, XBridge, IOC3, L1 |
| Tezro (2003), Origin 350, Onyx 350 | IP53 | Bedrock, PXBOW, PIC, IOC4, L1 |
| Altix 3000 (2003), then Altix 330, 350, 450, 3700 Bx2, 4700 and Prism | SN2 | SHub (called Super-Bedrock in the Altix manual), TIO, PIC, IOC4, router |
| Altix UV (announced 2009) | UV | UV hub (generations UV1 to UV5) |

Years are from Wikipedia ([O2](https://en.wikipedia.org/wiki/SGI_O2), [Octane](https://en.wikipedia.org/wiki/SGI_Octane),
[Origin 2000](https://en.wikipedia.org/wiki/SGI_Origin_2000), [Origin 200](https://en.wikipedia.org/wiki/SGI_Origin_200),
[Origin 3000](https://en.wikipedia.org/wiki/SGI_Origin_3000_and_Onyx_3000), [Fuel](https://en.wikipedia.org/wiki/SGI_Fuel),
[Tezro](https://en.wikipedia.org/wiki/SGI_Tezro), [Altix](https://en.wikipedia.org/wiki/SGI_Altix),
[Visual Workstation](https://en.wikipedia.org/wiki/SGI_Visual_Workstation), [Indigo](https://en.wikipedia.org/wiki/SGI_Indigo),
[Indigo2](https://en.wikipedia.org/wiki/SGI_Indigo2), [Challenge](https://en.wikipedia.org/wiki/SGI_Challenge),
[Onyx](https://en.wikipedia.org/wiki/SGI_Onyx), [Indy](https://en.wikipedia.org/wiki/SGI_Indy)). The board names (IP numbers) and codenames are in [references/sgi-codenames.md](references/sgi-codenames.md).

## The main chips

| Chip | What it is | Where |
|---|---|---|
| CRIME | O2 memory controller, CPU interface, interrupt controller, timer and 3D rendering engine | O2 |
| MACE | O2 I/O ASIC: PCI, ISA, PS/2, 10/100 Ethernet, audio, video in and out, serial ports | O2 |
| GBE | O2 graphics display back end (revision 2 is called Arsenic) | O2, Visual Workstation |
| VICE | O2 video imaging and compression engine | O2 |
| HEART | Octane memory controller, interrupt controller, timer and XIO port | Octane, Octane2 |
| Hub | Origin 200, Origin 2000 and Onyx2 node controller: processor interface, memory and directory, I/O interface, NUMAlink (CrayLink) interface | Origin 200, 2000, Onyx2 |
| Bedrock | Origin 3000 node controller, the Hub's successor, with two processor interfaces and an internal crossbar | Origin 3000, 300, 350, Fuel, Tezro |
| SHub | Altix node controller (SHub 1 and SHub 2) | Altix, Prism |
| Crossbow (Xbow) | XIO crossbar, widget 0 of the Crosstalk fabric; PXBOW is the PCI-X variant | Octane, Origin 2000 |
| Bridge, XBridge, PIC, TIO | XIO-to-PCI bridges: Bridge (PCI), XBridge (PCI), PIC (PCI-X), TIO and its bridges (Altix I/O) | Octane to Altix |
| IOC3, IOC4 | base I/O controllers: serial, Ethernet, keyboard and mouse, parallel, one-wire, GPIO | Octane, Origin, Fuel, Altix |
| Router | CrayLink and NUMAlink routers | Origin, Onyx2, Origin 3000, Altix |
| L1, L2, L3 | system controllers (brick, rack and console host) | Origin 3000, Altix |
| MC, HPC1, HPC3, INT2 | memory controller, peripheral controllers and interrupt controller | Indigo, Indy, Indigo2 |
| HAL1, HAL2 | audio of the Indigo and of the Indy and Indigo2 | Indigo, Indy, Indigo2 |
| Cobalt, Lithium | Visual Workstation system ASIC and I/O ASIC | Visual Workstation |
| UV hub | Altix UV node controller | Altix UV |

Names come from the machines themselves (`hinv` and PROM banners), SGI manuals, the Linux, NetBSD and OpenBSD SGI ports,
and the Wikipedia pages above; [references/sgi-codenames-sources.md](references/sgi-codenames-sources.md) lists where each
name came from. Besides these, [devices/](devices/README.md) has pages for the CPUs (R5000, RM5271, RM7000A, and the
R10000 family through R16000), the SCSI, Ethernet, USB, FireWire and audio controllers, clocks, NVRAM and flash parts, and the
XIO option boards (MENET, MSCSI, DIVO, DMediaPro).

## Layout

Every chip has a page under [devices/](devices/README.md). Machines and bricks are under
[platforms/](platforms/README.md); the Altix and Prism machines are in [platforms/sn2/](platforms/sn2/README.md), where
the SHub has a partial register map in [devices/shub/](devices/shub/README.md) (machine pages and cross-checks of the I/O
chips against SGI's Linux code for the rest). Everest (Challenge and Onyx) has machine pages only so far: the CPU PROM and
byte order, the address map, the IO4 and the IO4 PROM monitor, under [platforms/everest/](platforms/README.md#everest).
Wire formats are under [formats/](formats/README.md), and the firmware and kernel code is under [software/](software/README.md).
Every SGI name, by kind, and the IP number of each CPU board: [references/sgi-codenames.md](references/sgi-codenames.md).

## How they fit together

<!-- Question: what does each machine family's node look like, from processors and memory out to I/O, and which chip
sits where? A reader of a device page needs to know what is upstream of the chip before an address or an interrupt
makes sense.
Evidence: devices/hub_pi/README.md (the node's two processors), devices/hub_md, devices/bedrock_pi/README.md (PI0 and PI1,
two processors each), devices/bedrock_md, devices/heart/README.md (memory controller, XIO port), devices/crime/README.md
and devices/mace/README.md (O2 memory and I/O), devices/r5000/README.md (O2 R5000), devices/crosstalk/host-ends.md 2.1
(HEART widget 8, Crossbow widget 0, BaseIO Bridge widget 15), devices/xbow/family.md (parts 0x0000, 0xd000, 0xd100; no
crossbar in the Origin 200 base; midplane Crossbow), devices/baseio/README.md, devices/router/README.md,
devices/bedrock_ni/README.md (NUMAlink), devices/l1/README.md (UART), platforms/bricks/pbrick.md, xbrick.md, ixbrick.md and pxbrick.md (I/O bricks and their
bridge chips), devices/crosstown-ktown/README.md. Dotted edges are inferred. -->
```mermaid
%%{init: {"flowchart": {"curve": "basis", "nodeSpacing": 28, "rankSpacing": 36}}}%%
flowchart TB
  classDef cpu fill:#dbeafe,stroke:#1d4ed8,stroke-width:1.5px,color:#0b1f4d
  classDef mem fill:#dcfce7,stroke:#15803d,stroke-width:1.5px,color:#052e16
  classDef asic fill:#ede9fe,stroke:#6d28d9,stroke-width:2px,color:#2e1065,font-weight:bold
  classDef xio fill:#fef3c7,stroke:#b45309,stroke-width:1.5px,color:#451a03
  classDef io fill:#fee2e2,stroke:#b91c1c,stroke-width:1.5px,color:#450a0a
  classDef net fill:#e0f2fe,stroke:#0369a1,stroke-width:1.5px,color:#082f49

  subgraph O2["O2 &nbsp;·&nbsp; IP32"]
    direction LR
    o2cpu(["CPU<br/>R5000 or R10000 family"]):::cpu --- CRIME["CRIME"]:::asic
    CRIME --- o2mem[("memory")]:::mem
    CRIME --- GBE["GBE<br/>display"]:::io
    CRIME --- MACE["MACE"]:::asic
    MACE --- o2io["PCI, Ethernet, serial,<br/>audio, video"]:::io
  end

  subgraph OCT["Octane, Octane2 &nbsp;·&nbsp; IP30"]
    direction LR
    octcpu(["CPUs"]):::cpu --- HEART["HEART<br/>widget 8"]:::asic
    HEART --- octmem[("memory")]:::mem
    HEART ---|XIO| octxb{{"Crossbow<br/>widget 0"}}:::xio
    octxb ---|"widget 15"| octbr["Bridge<br/>BaseIO"]:::xio
    octbr ---|PCI| octioc["IOC3"]:::io
  end

  subgraph O200["Origin 200 &nbsp;·&nbsp; IP29"]
    direction LR
    o200cpu(["CPU A, CPU B"]):::cpu --- HUB29["Hub"]:::asic
    HUB29 --- o200mem[("memory")]:::mem
    HUB29 ---|"XIO, no crossbar"| o200br["Bridge"]:::xio
    o200br ---|PCI| o200ioc["IOC3"]:::io
  end

  subgraph O2K["Origin 2000, Onyx2 &nbsp;·&nbsp; IP27"]
    direction LR
    o2kcpu(["CPU A, CPU B"]):::cpu --- HUB["Hub"]:::asic
    HUB --- o2kmem[("memory")]:::mem
    HUB ---|XIO| o2kxb{{"Crossbow<br/>midplane"}}:::xio
    o2kxb --- o2kbr["Bridge<br/>BaseIO"]:::xio
    o2kbr ---|PCI| o2kioc["IOC3"]:::io
    HUB ---|CrayLink| o2krt["Router"]:::net
  end

  subgraph O300["Origin 300, Fuel &nbsp;·&nbsp; IP45, IP34"]
    direction LR
    o300cpu(["CPUs<br/>PI0, PI1"]):::cpu --- BED45["Bedrock"]:::asic
    BED45 --- o300mem[("memory")]:::mem
    BED45 ---|XIO| o300xbr{{"XBridge<br/>crossbar inside"}}:::xio
    o300xbr ---|PCI| o300pci["PCI devices"]:::io
  end

  subgraph O350["Origin 350, Tezro &nbsp;·&nbsp; IP53"]
    direction LR
    o350cpu(["CPUs<br/>PI0, PI1"]):::cpu --- BED53["Bedrock"]:::asic
    BED53 --- o350mem[("memory")]:::mem
    BED53 -.->|XIO| o350pxb{{"PXBOW<br/>part 0xd100"}}:::xio
    o350pxb -.-> o350pic["PIC"]:::xio
    o350pic ---|PCI| o350pci["PCI devices"]:::io
  end

  subgraph O3K["Origin 3000, Onyx 3000 &nbsp;·&nbsp; IP35"]
    direction LR
    o3kcpu(["CPUs<br/>PI0, PI1"]):::cpu --- BED35["Bedrock<br/>C-brick"]:::asic
    BED35 --- o3kmem[("memory")]:::mem
    BED35 ---|NUMAlink| o3krt["Router<br/>R-brick"]:::net
    BED35 ---|UART| o3kl1["L1<br/>system controller"]:::net
    BED35 ---|"XIO over<br/>Crosstown2 cable"| o3kio{{"I/O bricks"}}:::xio
    o3kio --- o3kp["P-brick<br/>3 XBridge, 12 PCI slots"]:::io
    o3kio --- o3kx["X-brick<br/>XBridge, 4 XIO slots"]:::io
    o3kio --- o3kix["IX-, PX-brick<br/>3 PIC, PCI-X"]:::io
  end

  O2 ~~~ OCT ~~~ O200 ~~~ O2K ~~~ O300 ~~~ O350 ~~~ O3K
```

Blue is CPUs, green is memory, purple is SGI's node chips, yellow is crossbars and bridges, red is I/O.

## Using it

The headers and the crate live in [generated/](generated/). Don't edit them; they're built from the
`registers.toml` next to each device page.

To run the checks yourself:

```sh
git clone https://github.com/jamesbraid/chips && cd chips
tools/setup-clone.sh --root /path/to/your/irix/files
retools/tools/re-run retools/tools/defs/ci-check
```

You'll need Podman, git, python3 and your own IRIX 6.5.30 files. [references/irix-files.md](references/irix-files.md)
lists which ones.

<!-- re-status:begin -->
<!-- Generated by `retools/tools/inventory.py status`. Do not edit. -->
## Reverse-engineering status

Done is a role written, graded and cited; Partial is located but not yet explained; To do is named or not yet mentioned. Rows the binaries have, matched against this repository's pages ([definitions](generated/inventory/README.md)). Functions count distinct routines: copies with the same name and identical code count once and are Done when any copy is; Copies counts every function row, with the Done ones in brackets.

| Table | Rows | To do | Partial | Done | % Done | Copies |
|---|---:|---:|---:|---:|---:|---:|
| binaries | 3380 | 2747 | 5 | 628 | 18.6 | - |
| functions | 21862 | 18015 | 2578 | 1269 | 5.8 | 24390 (1784) |
| mmio | 87 | 0 | 4 | 83 | 95.4 | - |
| tokens | 0 | 0 | 0 | 0 | 0.0 | - |
| ioctls | 6 | 0 | 0 | 6 | 100.0 | - |
| ucode | 0 | 0 | 0 | 0 | 0.0 | - |
| spec-registers | 174 | 0 | 0 | 174 | 100.0 | - |

Checklist key `e9f17b6bb9a3` (3380 files in scope); cross-workspace check: skipped.
<!-- re-status:end -->

## How far along

Still a long way to go on the functions. The open questions are in [questions/](questions/README.md).
If you spot a mistake or have a manual we don't, [open an issue](https://github.com/jamesbraid/chips/issues).

<!-- coverage:begin. Regenerate: retools/tools/re-run python3 retools/tools/inventory.py status, then re-extract these rows from COVERAGE.md. Never type them. -->
| Table | Rows | % Done | % Partial or done |
|---|---:|---:|---:|
| [binaries](generated/inventory/binaries.jsonl) | 3092 | 20.2 | 20.4 |
| [functions](generated/inventory/functions.jsonl) | 6836 | 17.6 | 74.4 |
| functions (distinct names) | 2570 | 25.4 | 97.7 |
| [mmio](generated/inventory/mmio.jsonl) | 87 | 69.0 | 69.0 |
| [ioctls](generated/inventory/ioctls.jsonl) | 6 | 100.0 | 100.0 |
| [spec-registers](generated/inventory/spec-registers.jsonl) | 174 | 100.0 | 100.0 |
<!-- coverage:end -->

## License

[BSD 3-Clause](LICENSE). The `retools/` scripts started life as gr4's and keep its notice. No SGI binaries in
here; bring your own.

## Credits

James Braid, plus a lot of Claude and Codex reading MIPS disassembly so I didn't have to.

Thanks to -

* Dominik Behr ([@techomancer](https://github.com/techomancer)) for [gr2](https://github.com/techomancer/gr2)
  and [gr4](https://github.com/techomancer/gr4), where the layout and working style come from
* The Linux-MIPS, OpenBSD and NetBSD folks, whose SGI ports get checked against constantly
* MAME and GXemul, for second opinions on how the hardware behaves
* Everyone keeping SGI manuals, `hinv` dumps and IRIX media online
