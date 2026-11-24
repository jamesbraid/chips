# IP20: the "VME bus: adapter 0" line

`hinv` on a model Indigo prints `VME bus: adapter 0`. The Indigo has no VME slot and no published R4000 Indigo `hinv` shows the line, so the
model is reporting a state a working board with audio never reaches. This page says what the kernel reads and what the model must do so the line goes away.
Labels follow [AGENTS.md](../../AGENTS.md); **[binary]** means read in a shipped object, with image, function and address.

## What decides it (established)

| Step | Fact | Source |
|---|---|---|
| 1 | The line is an inventory entry (class bus, type VME, one per adapter) that `vme_init` adds for each adapter `readadapters(VME)` reports; `hinv` prints "VME bus: adapter N" from it. | **established** [binary]: IRIX 5.3 IP20 `io.a` member `vme.o` (sha256 `1ed64a67...`), `vme_init` `0x10000098`, the `add_to_inventory` call at `0x100000d0` with class `0xd`, type 0; IRIX 6.5 IP20 `io.a` member `vme.o` (sha256 `c71174d1...`), `vme_init` `0x7c` with the same call at `0xbc`. `hinv` 5.3 (`sbin/hinv`, sha256 `64dff415...`) carries the strings "VME bus: adapter %d" and "VME bus: adapter 0 mapped to adapter %d". |
| 2 | On IP20 `readadapters` returns for VME the value of a one-word flag read by `is_v50`; for SCSI the `wd93cnt` count; for local and GIO buses 1. No INT2 register, no MC or PIC register, no bus-error probe of a VME window and no `master.d`/`system` line is consulted. | **established** [binary]: 5.3 `kernel.o` (sha256 `499ce905...`) `readadapters` `0x10008db4`, `is_v50` `0x10008aac`; 6.5 `kernel.o` (sha256 `d67a044d...`) `readadapters` `0x6048`, `is_v50` `0x5d48`. The edt types come from the shipped `usr/include/sys/edt.h`: VME 1, SCSI 3, local 4, GIO 5. |
| 3 | The flag is written once, at the end of `mlreset`: it is set to 1 **only when `dsp_rev_level` is -1**. Nothing else writes it, so it is otherwise 0 and no VME adapter exists. | **established** [binary]: 5.3 `mlreset` store at `0x100051ec` (guarded by the compare at `0x100051e4`); 6.5 `mlreset` stores at `0x2334` (taken from the compare at `0x230c`). |
| 4 | `dsp_rev_level` is set by `get_dsp_hinv_info`: it walks the ARCS configuration tree from the root (`arcs_getchild`, `arcs_getpeer`, recursive `arcs_findtype`) for a component of **type `0x18`** and stores that component's `Key` (offset `0x10`); with no such component it stores -1. | **established** [binary]: 5.3 `get_dsp_hinv_info` `0x10007fc0`, `arcs_findtype` `0x100092fc`; 6.5 `get_dsp_hinv_info` `0x5304`. |
| 5 | Type `0x18` is the ARC audio controller: the PROM's own path-name table maps `audio` to `0x18` (entry at `0xbfc5a5fc` in 4.0.5D, next to `par` `0x15`, `pointer` `0x16`, `key` `0x17`) and its configuration template for the identifier `HAL1` (`0xbfc43c10`) is class 5, type `0x18`, with the revision in `Key`. | **established** [binary]: PROM 070-8116-004 (sha256 `e6e1f1ed...`). |
| 6 | The PROM adds that component only when its audio probe succeeds, with `Key` = the probe's result (the low byte of SRAM word 1). The probe, its success test and the minimal model are in [audio.md](audio.md#minimal-model-prom-level). | **established** [binary]: PROM 4.0.5D `0xbfc01ed0` (AddChild call `0xbfc01f30`, `Key` stored from the probe result at `0xbfc01f28`), probe `0xbfc01f5c`. |
| 7 | The audio driver `hdsp.o` reads the same variable: when it is not -1 it adds the "Iris Audio Processor: revision N" inventory entry with `N` = the low byte; when it is -1 it runs its own SRAM test and adds no entry. | **established** [binary]: 5.3 `hdsp.o` (sha256 `37ccd66a...`) `hdspinit` `0x10000000`, compare at `0x10000058`, `add_to_inventory` at `0x10000060`. |

So the rule on an IP20 kernel (5.3 and 6.5 alike) is: **no audio controller in the PROM's configuration tree gives one VME adapter and no
"Iris Audio Processor" line; an audio controller gives no VME line and "Iris Audio Processor: revision N".** The flag's symbol name `is_v50`
does not say this; what it means in the vendor's design is **unknown**, but the behaviour is read in full above.

## What real boards show (observed)

Every published Indigo `hinv` found that lists audio has no VME line: "Iris Audio Processor: revision 10" and no `VME bus`, in Usenet
`alnr2m$ta$1@netlx020.civ.utwente.nl` (R4000, IRIX 6.2 era), `user-386EA9.23243014062002@news.east.cox.net` and `a6cg92$85b$02$3@news.t-online.com`
(R4400, 6.5.15), `1049818078.1929@aruba.homeunix.intern` (R4400, IRIX 6.2). That fits the rule above: audio present, no VME adapter.

One capture does not fit and is **unresolved**: `ZuidncgjFbCIKxXZnZ2dnUVZ_vednZ2d@comcast.com` (R4400 Indigo, IRIX 6.5.22) lists neither an audio line nor
a VME line. The held IP20 kernels are the 5.3 one and the 6.5 base (6.5.0) one, which agree with each other; no 6.5.22 or 6.5.30 IP20 kernel is held, so
whether the later kernels changed the rule (or that board's audio was simply not reported) cannot be settled from the binaries held. Routes: an IP20
`kernel.o` from a 6.5.22 or 6.5.30 overlay disc.

The R3000 Indigo (IP12) differs: `Pine.LNX.3.91.960618150216.6274A-100000@dosgod.mi.org` shows "Iris Audio Processor: revision 3" **and**
"VME bus: adapter 0", so the IP12 kernel does not use this rule (not read here; see the [IP12 page](../ip12/README.md)). `VME bus: adapter 0` with a real
VME bus is the Crimson (IP17) and Challenge (IP19) output.

So `VME bus: adapter 0` is not printed by a real R4000 Indigo with working audio under the 5.3 and 6.5.0 kernels, and **revision 10** (decimal) is the value
every R4000/R4400 capture with an audio line carries; the 4D/35 value 3 quoted on the [audio page](audio.md) is an R3000 board.

## What the model must do (inferred)

Make the PROM's audio probe succeed: after the PROM stores 8 to HPC1 `+0x1b0` (DSP released from reset) and waits 50 microseconds, SRAM word 0 must
read 1 (or 2 once the volume word is 0) in its low 24 bits and SRAM word 1 must read with bit 7 clear and low byte 10. Then the PROM adds the audio
node with `Key` = 10, `get_dsp_hinv_info` stores 10, `readadapters(VME)` returns 0, no `vme_init` inventory entry is added, and `hdsp` adds
"Iris Audio Processor: revision 10". Grade: the chain is **established** [binary] and the premise that the model's audio probe currently fails
is **inferred** from the observed `VME bus: adapter 0` line (the model's PROM tree was not dumped). Faking SRAM words without modelling the DSP
program is an approximation under the project rules: it needs the stated limitation, a discriminating test and independent review before it lands.

Qtest discriminator: with HPC1 `+0x1b0` stored as 1 and then as 8, SRAM word 0 (`0x1fbe0000`, big-endian CPU address `0xbfbe0000`) reads `0x00000001` or `0x00000002` and word 1 reads `0x0000000a` (bit 7 clear). Functional discriminator: PROM `hinv` lists audio, and the IRIX `hinv` has no `VME bus` line.

## Questions left

- Whether the 6.5.22 and 6.5.30 IP20 kernels keep this rule (see above): **unknown**.
- The vendor meaning of the flag name `is_v50` and whether some Indigo variant ships without audio and reports a VME adapter on purpose: **unknown**; no capture of such a board.
- The revision number for a board whose DSP program differs from the one in the held PROMs: **unknown**.

## Binaries read

IRIX 5.3 (install disc sha256 `a194caea63d280109c37d50be929c34a0f80a23c3e951c3cfa2af1315a0d8cad`, `dist/eoe1.sw` sha256 `070ab3b3447879f5c7e44fbe27430d9d2bc6db7d2983b096e2010e1ea7b45780`, extracted per the [disc notes](../../references/ip12-binaries.md)); the 6.5 base set's IP20 objects; PROMs 4.0.5D and 4.0.5G. Readings by hand from a MIPS decoder over the ECOFF and ELF objects, cross-checked between the two kernels and two PROMs; Ghidra was not run.

| Object | sha256 |
|---|---|
| 5.3 `usr/cpu/sysgen/IP20boot/kernel.o` | `499ce905329b5a9888db2db6d23c3f1679144f9ecb35c63ef7d03820b883c2d2` |
| 5.3 `usr/cpu/sysgen/IP20boot/io.a` (member `vme.o` `1ed64a67bfb5e07ac8666e44e5455c0436006b2bf75c41167a66cf3515d7ae7d`) | `8825ff982195d29492060ca6a2e74b40692f18e43eeb895d9a77168997a08aea` |
| 5.3 `usr/cpu/sysgen/IP20boot/hdsp.o` | `37ccd66aafb43ca974b5ebf1875ff81c9c22d0346dad328286c2af4bfc6384da` |
| 5.3 `sbin/hinv` | `64dff41528f59dc96da3c3bc43f01df5f881c1daf10785ee3f5b708432dd7ba2` |
| 5.3 `usr/include/sys/edt.h`, `invent.h` | `4f49a806...e051e`, `e0158fbb...c333a` |
| 6.5 base `usr/cpu/sysgen/IP20boot/kernel.o` | `d67a044d547c3275be37ec62551bdf340a2c89e2dd39312127945b9f68e40dfe` |
| 6.5 base `usr/cpu/sysgen/IP20boot/io.a` (member `vme.o` `c71174d1e4ddd51f43e5c768e912478b88697aa91da84df17445aaa4bf60f1ce`) | `e1a7b001aa6ecb5c5c3017686bef57c331a2746c94d6b989a919587ad412ed51` |
| PROM 070-8116-004 (4.0.5D) / 070-8116-005 (4.0.5G) | `e6e1f1ed90d5979ef5829f823c2a4ff65ea24c3273a2b065a8b71abeba97f82f` / `ae35c0971b594c9f028f79e2fd97bf45fbf170697b334d2ca8a4f46349d939bd` |
