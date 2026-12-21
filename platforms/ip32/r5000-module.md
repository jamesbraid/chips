# O2 R5000-200 module: product evidence, identity words, Config inputs and what the stock software does

The O2 offering with one 200 MHz R5000 and a 1 MiB secondary cache: the public evidence for it, the observed identity and cache tuple, which Config fields are known and which are not, what the stock PROM and the IRIX 6.5.30 kernel read and assume on an R5000, and the board and firmware boundaries. Related: [PROM and the R5000](../../software/firmware/ip32/prom-r5000.md), [CPU modules](cpu-modules.md), [cache](cpu-cache.md), [R10000 module](r10000-module.md).

## Product and specimen evidence

| Source | Claim and limit |
|---|---|
| SGI July 6, 1999 RM5200 announcement | It identifies preceding 200 MHz R5000 O2 systems and compares an earlier 180 MHz offering. It does not identify their reset straps. |
| SGI remanufactured product guide 1065, January 1999 | PDF pages 4,12. R5000, 32 KiB I/D and 1 MB L2 offering, 64 MB–1 GB in this product range. No specific module number or clock/reset map. |
| Private collector's catalogue | Associates `030-1276-00x` with 200 MHz R5000 and 1 MiB L2. This is catalogue evidence, not an exact suffix/PCB/CPU-marking observation. |
| Andreas Backhaus public inventory, November 15, 2003 | public mail posting. Reports one 200 MHz IP32, CPU revision 2.1, FPU 1.0, 32 KiB I/D and 1 MiB L2, 384 MiB RAM, PROM 4.18 and IRIX 6.5.19m. No raw Config or assembly label. |
| James Srinivasan public inventory, August 29, 2003 | public mail posting. Independent 200 MHz IP32 inventory reports the same CPU/FPU/cache tuple, 192 MiB RAM and PROM 4.8. No raw Config or assembly label. |
| Kumba public Linux boot report, July 7, 2004 | public mail posting. Direct raw CPU `0x00002321`, FPU `0x00002310`, 32 KiB/two-way/32-byte primaries, 1024 KiB/32-byte secondary, nominal 200 MHz detection and 100.250 MHz calibrated high-precision timer. This is software-observed hardware data, not a cold-reset trace. |

The independently read raw IDs agree with applying the published identity
encoding to the two inventories. They give an observed ID pair without making every R5000-200 a particular die stepping. A
separate public IP32 report, mail posting of 2007, repeats both raw words
without specifying this module's clock. No original message,
vendor code or private implementation name is copied into this contract.

## Proposed tuple and unresolved inputs

| Input | Proposed value or requirement | Confidence |
|---|---|---|
| Processor count/family | One R5000, not an R10000 or RM5271 alias | Published product, observed inventory |
| Nominal processor clock | 200,000,000 Hz | Published offering. Not an exact oscillator measurement |
| PRId/FCR0 | `0x00002321` / `0x00002310` | Observed raw IP32 pair, corroborated by reported revision 2.1 / 1.0 |
| Primary caches | Separate 32 KiB, two-way, 32-byte lines | Original MIPS/NEC documentation and matching boot report |
| Secondary cache | Present, 1 MiB, 32-byte lines | Observed capacity and line size. Direct mapping follows the applicable NEC manual (inferred) |
| Memory endianness | Big endian | The SGI board runs the chip big-endian; the chip supports other modes |
| Count rate | Count at half the pipeline clock: nominal 100 MHz for a 200 MHz CPU | NEC default and the observed approximately 100 MHz timer. Not a factory strap measurement |
| EC, processor/system divisor | **Unknown physical value.** No factory value was captured | CPU speed alone allows multiple legal system clocks. No factory EC value was captured. Stock PROM and IRIX 6.5.30 never read it ([below](#what-the-stock-prom-and-irix-kernel-do-on-an-r5000)), so any legal value is an approximation for guest-visible behavior. `x-r5000-ec` overrides it for development |
| EP, writeback timing | **Unknown physical value.** No factory value was captured | No factory mode-stream or raw Config evidence. Never read by that software, same limit. `x-r5000-ep` overrides it for development |
| Software Config K0/SE at cold reset | Hardware undefined. Cleared CPU policy selects K0=2/SE=0 | Functional defaults, not factory values. Stock PROM overwrites K0 and clears SE before using any cache, so the defaults do not conflict with it |
| Exact PCA suffix/PCB and processor marking | **Unresolved** | Catalogue establishes a family, not an exact manufactured assembly/vendor/stepping |

If the detailed NEC Config map is confirmed applicable, the known 1 MiB
geometry/parity/endian fields imply SB=1, SS=1, EW=0, SC=0, bit16=1,
BE=1, EM=1, EB=1, IC=DC=3 and IB=DB=1. These are derived field values,
not a captured reset word. EC and EP remain unspecified. The unused/
reserved-bit rules and software fields retain the CPU contract's source
limits. Mode-ROM cache-presence and size inputs can be constrained from
this geometry, but the full serial stream cannot be reconstructed from it.

The CPU speed alone allows several legal system clocks, so EC cannot be derived from the 200 MHz rating, and the R10000 module's reset tuple does not transfer to this part. The full factory cold-reset mode word is not known (unknown; a PROM mode-stream capture or raw Config read from an identified module would settle it).

## What the stock PROM and IRIX kernel do on an R5000

Sources: the chips reverse-engineering notes on the PROM ([PROM and the R5000](../../software/firmware/ip32/prom-r5000.md); images 4.8 and 4.18 read routine by routine, sixteen others surveyed) and a reading of the IRIX 6.5.30 IP32 kernel objects (earlier kernels not read). The authors read shipped binaries and ran no hardware. Every row below is a **software expectation** at the notes' established grade unless it says otherwise; a software expectation is not a hardware contract. Identifiers from the binaries are omitted.

**Identity and CPU workarounds.**

- The PROM and kernel read PRId and branch on the implementation byte. Both
  rewrite `0x28` to `0x23` (PROM 4.8 passes the raw PRId, and the rewrite
  starts in 4.11), so `0x23` takes the R5000 route everywhere
  found. Nothing found refuses an R5000. Many kernel sites split
  below `0x23` against `0x23` and above, in memory, DMA and cache-flush code.
- FCR0 `0x2310` is recorded and never compared. Only the implementation byte
  is tested. FCR0 must be nonzero, because the kernel skips floating-point
  initialisation when it is zero.
- The kernel's floating-point convert workaround runs only when
  `PRId & 0xfff0 == 0x2310`, revision 1.x. PRId `0x2321` goes straight to the
  general trap path. Why the workaround exists is inferred.
- The PROM's first stage writes Status `0x34410080` (CU0, CU1, FR, DE, BEV,
  KX), then zeros Cause, PageMask, WatchLo and WatchHi.
- TLB: 48 entries. The PROM's post1 stage writes all 48. Its first stage writes entries 47 down to 1 with distinct kseg0
  page pairs and the valid bit clear. The kernel sets Wired to 10, PageMask
  to 0 and 38 random entries. The kernel's R5000 refill handler executes
  `tlbp` and executes `tlbwr` only when the probe missed. If the probe hit,
  it jumps to the general exception vector. The `tlbp` result and Index.P matter inside the refill handler. Why it probes is
  inferred (avoiding a duplicate entry).
- The clock interrupt uses Compare and IP7, with a two-interval path for
  implementation `0x23` and above.

**Clock.** Config is not consulted. Both the PROM and the kernel zero Count
and the CRIME timer (offset `0x38`), poll the timer until 23,496 ticks, read
Count, and repeat four times. Count rate is the Count average times
66,666,500 over the timer average, rounded to a table of nominal rates. PROM
4.8 calibrates against 66,000,000 instead, with a table that tops out at
137.5 MHz. Both
then assume Count runs at half the pipeline clock for every CPU and report
twice the Count rate. A 100 MHz Count against a 66,666,500 Hz timer prints
200 MHz in the PROM. The kernel rounds the same input to 100.227 MHz and rates
it a 200 MHz CPU. That kernel result is **inferred** from a hand trace, not
executed. What the guest reports depends on the ratio of Count to the CRIME timer, because the software assumes a 66,666,500 Hz timer.

**Caches.** The list is not exhaustive. Operations seen on the R5000 route, by CACHE instruction code:
`0x00` Index Invalidate I, `0x09` Index Store Tag D, `0x01` Index Writeback
Invalidate D, `0x03` Index Writeback Invalidate S and `0x05` Index Load Tag D
(the PROM probes with it whether a line is present). After setting SE the
kernel invalidates the secondary cache with Page Invalidate S (`0x17`) at a
4 KiB stride over the cache size. A boot argument makes it do `0x03` at index
0 instead, which clears the whole cache only by **inference**. The kernel's
flush routines also contain the hit operations `0x10`, `0x11`, `0x13`, `0x14`,
`0x15` and `0x19`, and the data-cache write-back routine also uses `0x1b`. The
notes list two more groups outside the R5000 path by their reading: `0x0b`
(Index Store Tag S) in helpers for the R4600 family, and `0x16` and `0x02` on
the RM7000 path only. Which subset an R5000 with a 1 MiB secondary reaches was
not traced (inferred). The coherent-RAM approximation must still execute all
of the operations on the R5000 route, `0x1b` included, without a fault.
Unsupported combinations stay undefined in the
[CPU contract](../../devices/r5000/README.md).

**Early boot RAM.** On `0x23` and `0x28`, with SE just cleared, the PROM clears
TagHi and writes an Index Store Tag D for every 32-byte line of the 4 KiB at
`0x80000000` with TagLo `0xc0`, then places the stack at `0x80001000` and
fills the 4 KiB with a pattern. In PROM 4.8, which was read, every CPU but `0x09`
does this; earlier images are inferred to by the survey. The secondary cache is not touched, unlike the R10000 route. The
state field's meaning (dirty exclusive) is **inferred**. This route needs only
D-cache tags that can be stored, loaded and then hit for physical
`0x0`-`0xfff`. 

**CRIME programming by CPU type.** The kernel's start-up routine writes CRIME
CONTROL from the PRId implementation byte. See the CRIME IRIX start-up notes. Nothing
found on MACE or PCI depends on the CPU type. The graphics driver's interface-buffer
thresholds are 48 and 24 for an R5000 and 20 and 0 below `0x23` or for
`0x27`. This comes from a page of the crime workspace that the kernel note cites
and that was not re-read here.

**PROM versions and RAM.** First-stage CPU tests, from survey of all 18
images and **inferred** except where 4.8 and 4.18 were read: 2.3 to 4.8 test
only for `0x09`; 4.9 and 4.10 test `0x23`; 4.11 to 4.13 test `0x23` and `0x28`;
4.14 and later also `0x27`. The memory sizing has no CPU test in 4.8 and
4.18, and nothing in the PROM or the kernel objects read refuses an R5000
at any RAM size. Bank 0 must hold a module. RAM populations are on the [PROM memory sizing page](../../software/firmware/ip32/prom-memory.md). The banner naming
R5000 in a release is a label, not evidence of behavior.

**Still unknown in the notes.** The meaning of one PROM routine that returns
`0x30` for `0x23`. The POST secondary-cache test body and what its result does.
Differences in R5000 routines between the sixteen unread images and 4.8/4.18.
Kernels before 6.5.30.

## Board, RAM and peripherals

SGI *O2 Workstation Hardware Reference Guide* 007-3275-003, printed
pages 28–31, 
uses the same DIMM installation procedure for R5000/R10000. It specifies
matched-capacity pairs, mandatory slots 1/2, high-density DIMMs in the
lowest sockets and consecutive pair installation. Its early minimum is
32 MiB, two 16 MiB modules. The later product-guide range is 64 MB–1 GB.


The 200 MHz public inventories report two onboard AIC controllers and
AV1, without establishing every ASIC/board revision. One specimen has two
internal disks and a CD-ROM. This supports the R5000-class chassis option,
not universal option interchangeability. Keep absent/present storage,
AV, camera, PCI and display options under their separate contracts.
R10000 and R12000 mechanical support and taller-riser constraints are not known to apply to an R5000 board.

## Reset and firmware boundary

The actual O2 clock and mode straps and the board's warm-reset wiring are unknown. The R5000 route stores D-cache tags rather than the R10000 route's secondary-cache tags (see the section above).

PROM 4.8 and 4.18 are observed on the two 200 MHz inventories. They are
not established minimums or evidence that any binary with the same banner
works on every module revision. IRIX 6.5.19m is one observed inventory
condition, not a universal minimum. The notes above read
PROM 4.8 and 4.18 only. They say 2.3 to 4.8 take the non-R10000 route for any
CPU that is not `0x09`, and 4.9 and later test `0x23` explicitly. Those
statements, and that nothing refuses an R5000, are not a minimum-version
finding. The minimum PROM for this module stays unknown.


