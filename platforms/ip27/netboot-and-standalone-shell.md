# IP27 netboot and the standalone shell (sash)

Also called: sash, sash64, standalone shell, `bootp()`, `bootp()host:file`, BOOTP, TFTP, `netaddr`, `srvaddr`, `gateaddr`, `dlserver`,
`dlgate`, `OSLoader`, `OSLoadOptions`, `netinsthost`, `netinstfile`, miniroot, `mrboot`. Applies to the Origin 200, Origin 2000 and Onyx2
(IP27 PROM). The loader that starts `sash` is on [../../software/firmware/ip27/prom-boot-loader.md](../../software/firmware/ip27/prom-boot-loader.md); the variables are on
[../../software/firmware/ip27/prom-environment.md](../../software/firmware/ip27/prom-environment.md). The older-machine equivalent is [netboot on the Indy](../ip20/netboot.md).

Ratings follow [AGENTS.md](../../AGENTS.md). **established** means read in the public IRIX 6.5.7 tree (PROM libraries and `sash`) and
written in our own words. The 6.156 PROM binary was not re-read for this page.

## Short answers

| Question | Answer | Rating |
|---|---|---|
| Does the PROM load `sash` from SCSI or from the network? | Either. The boot string names the device: `dksc(...)` is a SCSI disk partition, `bootp()` the network. The PROM's default is `SystemPartition` + `/` + `OSLoader`, with `OSLoader` defaulting to `sash`. | established |
| Does netboot work without a SCSI controller? | Yes. `bootp()` resolves to the IOC3 Ethernet path (`/xwidget/alias_bridge0/pci/master_ioc3/ef/` on SN0). Only the Ethernet driver and the IOC3's MAC address (read from its NIC) are needed. | established |
| Is it BOOTP then TFTP? | Yes. | established |
| What does the client need beforehand? | Nothing, or `netaddr`; with `netaddr` and `srvaddr` both set, BOOTP is skipped. | established |
| What else does the PROM read from the network before handoff? | Nothing. | established |
| What does `sash` need to reach its prompt? | A console. To boot a kernel it needs a device path for the root file system. | established |

## Boot-string forms

A boot device string is `device(...)` plus an optional path, or `bootp()` followed by `host:file`. The parser maps the word `bootp` to the TFTP
file system and it accepts only a network device. The alias table maps the short names to ARCS component paths on SN0:

| Short name | Resolves to |
|---|---|
| `bootp()` | `/xwidget/alias_bridge0/pci/master_ioc3/ef/` |
| `dksc(c,t,l,p)` | `/xwidget/alias_bridge%d/pci/alias_ql%d/scsi_ctlr/0/target/%d/lun/0/disk/partition/%d` |
| `cdrom`, `tpsc` | the same pattern with the SCSI target |

Automatic boot builds the file name from `SystemPartition`, a `/` and `OSLoader`. Each variable is a `;`-separated list tried in turn. On
autoboot the PROM sets `OSLoadOptions` to `auto` if empty and sets `kernname`. The install menu's "Remote Directory" and "Remote Tape"
items build `bootp()host:file` from `netinsthost` and `netinstfile`, and they require `netaddr` to differ from its default
(`192.0.2.1`). Setting `diskless` to `1` marks the disk items invalid.

## The BOOTP and TFTP client

1. Parse `host:file(member)`.
2. If `netaddr` is set and non-empty, assign it to the interface (a warning is printed if it equals the default). If `srvaddr` is also set
   and valid (and `gateaddr`, optionally), BOOTP is skipped and TFTP goes straight to `srvaddr`.
3. Otherwise broadcast a BOOTP request to `255.255.255.255`, UDP port 67 from port 68: `ciaddr` is `netaddr` or 0, hardware type
   Ethernet, length 6, `chaddr` the IOC3 MAC, `sname` the host, `file` the file, `secs` 5 (grows by 5 per timeout), `xid` random in
   1024 to 65535. Timeout 5 s, 8 tries.
4. A reply is accepted if it is at least the BOOTP size, `op` is reply, `xid` matches and `chaddr` is the client's MAC. Nothing else is
   checked.
5. If `yiaddr` is non-zero the interface address is set to it and `netaddr` is updated in the environment. `siaddr` becomes `dlserver`
   and `giaddr` becomes `dlgate`. These two variables are for the miniroot installer that runs later.
6. An empty reply `file` returns "no such file". Otherwise the client sends a TFTP read request in `octet` mode to port 69 of `siaddr`.
   Block size is 512 bytes. 4 tries, 30 s timeout. The client port changes each try, and the server's first data packet fixes the
   server address and port; later packets from other sources are dropped. No options are negotiated.

**Receive filter.** The IP layer delivers only unfragmented UDP without options addressed to the interface address. It discards broadcast
packets unless the interface is promiscuous at IP level. The client turns promiscuous on only when `ciaddr` is 0. So:

- With `netaddr` unset, a broadcast reply is accepted.
- With `netaddr` set and `srvaddr` unset, a broadcast reply (IP destination 255.255.255.255) is **dropped**. The server must reply
  unicast to the client's address, or the client must be given `srvaddr`.

Release: 6.5.7 source (established).

## What `sash` is and needs

`sash` is a 64-bit big-endian ELF program linked at `0xa800000000c00000` and started by the PROM's `Execute` service. It uses only PROM
services (console I/O, environment, device open, read, ioctl) plus its own EFS, XFS and volume-header file-system code, so it does not
rely on an IRIX kernel being present. With no arguments it prints "Standalone Shell *version* (64 Bit)" and loops on the `sash: ` prompt
(`boot`, `cat`, `cp`, `go`, `help`, `hinv`, `install`, `ls`, `printenv`, `setenv`, `unsetenv`, `version`). A bare file name boots that
file. With `OSLoadOptions` `auto` it boots the kernel without prompting. With `mini` it runs the miniroot installer's boot step.

Reaching the `sash:` prompt needs only a console. Booting the kernel needs a device path for the root: a disk partition or `bootp()`.

## Progress code 0x5c

0x5c is `PLED_TEST_INTS`, posted by the early `main` before the Hub interrupt diagnostic. It follows the error-register stash codes
0x57 to 0x59 and precedes the memory bank test; see [../../software/firmware/ip27/prom-boot-status-and-cache-as-ram.md](../../software/firmware/ip27/prom-boot-status-and-cache-as-ram.md). Whether a
given run reaches it depends on the run, not on the PROM source.

## Unknown

- Whether the 6.156 PROM's BOOTP and TFTP client matches this 6.5.7 client in the reply checks and timeouts. Settled by reading the 6.156
  network boot code.
