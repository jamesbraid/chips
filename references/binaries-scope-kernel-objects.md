# Excluded kernel objects of the IP27 build

Each entry classifies one shipped object of the IP27 kernel build that the scope list removes from the function table
by a role rule (network, process core, device driver). It says what the object is, which chip it drives if any, and
which rule removes its routines. Object sizes and routine counts come from the file's symbol table; the routine
names, data symbols and undefined imports are read from the file under `root/`.

Labels: every entry here is inferred. It classifies from the symbol table and the imports. No routine body was read in
full. "Excluded" means the rule named in the entry takes the object's routines out of the function table; the rule texts
are in the [function scope section](../generated/inventory/README.md#function-scope). Objects with no routine rows say so.

## Network, STREAMS and cluster objects (scope rule 2)

- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(if.o)` (inferred): the generic network interface layer, a 49380-byte member with 47
  routines. `ifioctl` (2672 bytes) is the largest, and `if_detach`, `ifunit` and `if_create_linkaddr` keep the interface
  list and the link-level addresses. It imports the hardware-graph calls `hwgraph_path_add` and `hwgraph_edge_add`. No
  chip is driven here; the drivers below it are the chips. Rule 2 excludes the 47 routines.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(if_loop.o)` (inferred): the software loopback interface, three routines in an
  8740-byte member: `looutput` (756 bytes) sends a packet back into the receive path, `loioctl` configures the interface
  and `loattach` registers it. It moves mbufs with `m_get` and `m_datacopy`, and drives no hardware.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(multi.o)` (inferred): the link-layer multicast address list, nine routines in an
  8676-byte member. `mfadd` and `mfdel` add and remove an address, `mflookup` and `mfmatch` search the list, and the member
  allocates its entries from the kernel heap. It touches no chip.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(netisr.o)` (inferred): the network software interrupt threads, 15 routines in an
  18292-byte member. `netisr_init` starts the threads, `network_input` queues an inbound packet, and `netproc` and `sockd`
  are the thread bodies. It creates its threads with `sthread_create` and reads the processor count from `maxcpus`.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(raw.o)` (inferred): the raw link-level socket, 21 routines in a 24916-byte member.
  `rawioctl` (2164 bytes), `rawopen` and `rawclose` serve the socket, and `snoop_input2` and `drain_input` feed the
  snoop path. It drives no chip.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(raw_cb.o)` (inferred): the control-block list for raw sockets, eight routines in an
  11028-byte member. `raw_attach`, `raw_detach` and `raw_bind` create and bind a block, `rawcb_hold` and `rawcb_rele`
  count its references, and `raw_pcbpurgeif` drops blocks that belong to a removed interface.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(raw_proto.o)` (inferred): the protocol switch entry for the raw domain. The member
  holds no routine rows. Its data symbols `rawprotosw` (192 bytes) and `rawdomain` (80 bytes) are the table the socket
  layer indexes, and its imports are the raw protocol routines `raw_init`, `raw_output` and `raw_usrreq`.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(raw_usrreq.o)` (inferred): the request dispatch for raw sockets, five routines in a
  13172-byte member. `raw_usrreq` (916 bytes) switches on the request type, `raw_protocol_input` (792 bytes) receives
  packets, and `raw_input` and `raw_ctlinput` handle delivery and control messages.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(radix.o)` (inferred): the radix tree that holds routes and netmasks, 19 routines in
  a 23828-byte member. `rn_addroute` and `rn_delete` (1068 and 1316 bytes) insert and remove leaves, `rn_match` (808
  bytes) does the longest-prefix lookup, and `rn_addmask` (916 bytes) keeps the netmask tree.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(route.o)` (inferred): the routing table code, 22 routines in a 26308-byte member.
  `rtrequest1` (1052 bytes) adds, changes and deletes routes, `rtalloc1` (776 bytes) finds one, `rtinit` and `rtredirect`
  handle interface and redirect updates, and `rtioctl` is the control entry. No chip is driven.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(rtsock.o)` (inferred): the routing socket, which sends route changes to user
  programs. Sixteen routines in a 27988-byte member: `route_output` (2368 bytes) takes route requests, `sysctl_iflist`
  (1160 bytes) reports the interface list, and `rt_msg1`, `rt_msg2` and `rt_newaddrmsg` build the replies.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(slcompress.o)` (inferred): Van Jacobson TCP and IP header compression for serial
  links, four routines in a 10916-byte member. `vj_compress` (2500 bytes) and `vj_uncompress` (1364 bytes) do the work,
  and `vj_comp_init` and `vj_uncomp_init` set up their state. It drives no chip.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(compat.o)` (inferred): a one-routine compatibility member, `schednetisr` in a
  4740-byte object. It schedules the network software interrupt, and its only import of note is `network_input`.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(rsvp.o)` (inferred): RSVP resource reservation, 39 routines in a 33988-byte member.
  `ps_init` (848 bytes) and `ps_output` (720 bytes) run the packet scheduler, `ps_tick_maint` maintains its timers, and
  `rsvp_addflow` (488 bytes) adds a reserved flow. It calls the packet queues in `bsd.a(rsvp_qo.o)`.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(rsvp_qo.o)` (inferred): the packet queues under RSVP, five routines in a 7268-byte
  member. `psqo_init`, `psqo_alloc_queue` and `psqo_free_queue` manage the queues, and `psqo_enq_pkt` and
  `psqo_get_next_pkt` add and take packets.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(if_is.o)` (inferred): an interface-striping driver, 41 routines in a 47284-byte
  member. Its `is_*` routines, such as `is_output` (1576 bytes), `is_reorder_drain` (1352 bytes) and
  `is_input_reorder_entry`, spread output over several links and put input back in order with the stripe vector. It
  attaches to the interface list with `if_attach` and `if_detach`. No chip is driven directly.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(igmp.o)` (inferred): IGMP group membership, 14 routines in an 18516-byte member.
  `igmp_input` (1256 bytes) handles membership reports, `igmp_sendpkt` sends them, and the `igmp_update_host_*` routines
  keep the host's group state in a hash table.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(if_ether.o)` (inferred): ARP, 27 routines in a 35844-byte member. `in_arpinput`
  (1596 bytes) and `arpresolve` (1560 bytes) answer and resolve address requests, `arptimer` (836 bytes) ages entries,
  and `arpioctl` is the control entry. It calls the routing tree through `rtalloc1` and the interface lookup
  `ifa_ifwithnet`.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(in.o)` (inferred): IPv4 interface addressing, 73 routines in a 52404-byte member.
  `in_control` (3452 bytes) is the address ioctl, `in_ifinit` (964 bytes) sets an interface address, and `inet_addr` and
  `inet_ntop` convert text. It also carries the generic tunnel attach `gifattach` and the IPv6 start-up `in6_init`.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(in_pcb.o)` (inferred): the protocol control blocks for IPv4 sockets, 38 routines in a
  46724-byte member. `in_pcblookupx` (3580 bytes) finds the block for an arriving packet, `in_pcballoc` and `in_pcbbind`
  create and bind one, and `udp_full_assign` and `tcp_full_assign` set the full endpoint.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(in_proto.o)` (inferred): the IPv4 protocol switch, a member with no routine rows.
  Its data symbols `inetsw` (1152 bytes), `inetdomain` (80 bytes) and `in_gif_protosw` (96 bytes) are the table that
  maps protocol numbers to the TCP, UDP, ICMP and IGMP entry points.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(ip_icmp.o)` (inferred): ICMP, nine routines in a 17156-byte member. `icmp_input`
  (1472 bytes) handles inbound messages, `icmp_reflect` (944 bytes) builds replies, and `icmp_send` sends errors. It
  uses the redirect routine `rtredirect` from the routing code.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(ip_input.o)` (inferred): the IPv4 input path, 21 routines in a 34516-byte member.
  `ip_input` (2740 bytes) validates each packet, `ip_reass` and `ip_reass_strict` reassemble fragments, and `ip_forward`
  and `ip_dooptions` route and process options.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(ip_output.o)` (inferred): the IPv4 output path, nine routines in a 32292-byte
  member. `ip_output` is the transmit entry, `ip_setmoptions` and `ip_getmoptions` (1524 and 460 bytes) manage multicast
  options, and `ip_ctloutput` (1244 bytes) is the socket option entry.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(raw_ip.o)` (inferred): raw IP sockets, three routines in an 11204-byte member:
  `rip_input`, `rip_output` (516 bytes) and `rip_ctloutput` (736 bytes). It imports `ip_mrouter_set` and `ip_mrouter_get`
  for multicast control.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(tcp_debug.o)` (inferred): the TCP trace hook, one routine `tcp_trace` in an
  11092-byte member. It records state transitions for the debug printout and imports `printf`, `iptime` and `bzero`.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(tcp_input.o)` (inferred): TCP input processing, 13 routines in a 43972-byte member.
  `tcp_input_private` (10032 bytes) is the segment handler, `tcp_input` (1164 bytes) is its entry, `tcp_dooptions`
  parses options, and `tcp_mss` (1556 bytes) sets the segment size. It calls `in_pcblookupx` for the connection.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(tcp_output.o)` (inferred): TCP output, two routines in a 16100-byte member. `tcp_output`
  builds and sends segments, and `tcp_setpersist` arms the persist timer. It imports the checksum routine `in_cksum` and
  the IPv6 output routine `tcp6_output`.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(tcp_subr.o)` (inferred): TCP support routines, 29 routines in a 30388-byte member.
  `tcp_close` (1168 bytes), `tcp_respond` (876 bytes) and `tcp_template` (608 bytes) close a connection and build reply
  packets, and the `sack_sndupdate` routine (676 bytes) keeps the selective-acknowledgement list. `iss_hash` derives the
  initial sequence number from an MD5 digest.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(tcp_timer.o)` (inferred): the TCP timers, five routines in a 16244-byte member.
  `tcp_timers` (1392 bytes) runs the per-connection timers, `tcp_slowtimo` and `tcp_fasttimo` are the periodic entries,
  and `tcp_zaptw` (684 bytes) clears TIME_WAIT blocks.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(tcp_usrreq.o)` (inferred): the TCP socket requests, five routines in a 15732-byte
  member. `tcp_usrreq`, `tcp_attach` and `tcp_disconnect` are the socket entry points, and `tcp_ctloutput` (624 bytes)
  handles socket options.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(udp_usrreq.o)` (inferred): UDP, eight routines in a 23620-byte member. `udp_input`
  (2724 bytes) demultiplexes datagrams, `udp_usrreq` (2088 bytes) is the socket entry, and `udp_output` (1296 bytes)
  sends them. Its import `nfs_input` shows that NFS traffic is passed up from here.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(rsvp_input.o)` (inferred): the RSVP input path, two routines in an 8852-byte member:
  `rsvp_input` (620 bytes) receives reservation messages and `socket_send` hands them to the socket layer.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(offload.o)` (inferred): fragment vectors for checksum and segmentation offload, ten
  routines in a 14836-byte member. `build_frag_vec` (1664 bytes) builds the vector and `frag_vec_coalesce_long_chain`
  merges long chains. `tcp_max_tso_len` (276 bytes) is the segment-size routine of the same path. The member imports no
  chip routine.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(bsdinit.o)` (inferred): network start-up, five routines in an 8724-byte member.
  `bsd_init` calls the protocol and interface initialisers, `sethostid` and `gethostid` (116 and 72 bytes) read and set the
  host identifier, and `phost_gethostid` (12 bytes) is a second routine of the same kind.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(uipc_domain.o)` (inferred): the protocol domain table, 12 routines in a 13332-byte
  member. `domaininit` installs the domains, `pffindproto` and `pffindtype` search the protocol switch, and
  `ifdown_pfctlinput` tells the protocols that an interface went down.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(uipc_socket.o)` (inferred): the socket core, 21 routines in a 31764-byte member.
  `soreceive` (3040 bytes) and `sosend` (1808 bytes) move the data, `soclose` (976 bytes) closes a socket, and
  `sogetopt` and `sosetopt` handle options. It takes locks with `mutex_spinlock`.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(uipc_socket2.o)` (inferred): socket buffers and wakeups, 27 routines in a 28676-byte
  member. `sbappendaddr` (2100 bytes), `sbappendrights` and `sbappend` add to the receive buffer, `sonewconn` (908 bytes)
  makes a socket for a new connection, and `soisconnected` and related routines change its state.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(uipc_syscalls.o)` (inferred): the socket system calls, 33 routines in a 26820-byte
  member. `socket`, `bind`, `listen` and `accept` are the call entries, `recvit` (1132 bytes) and `sendit` (636 bytes)
  carry the data, and the `xpg4_recvmsg` and `xpg5_recvmsg` variants serve the newer interfaces.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(uipc_socket1.o)` (inferred): socket control, nine routines in a 17252-byte member.
  `soioctl` (952 bytes) is the socket ioctl, `uipc_connect` (432 bytes) and `uipc_getpeername` and `uipc_getsockname`
  answer the address calls, and `sopoll` (428 bytes) supports poll.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(bitswap.o)` (inferred): one routine, `bitswapcopy`, in a 3940-byte member. The loop
  reads each source byte, uses it as an index into a 256-entry table whose pointer is loaded from `gp-30720`, and stores the
  table entry at the destination. The table's contents were not read, so the bit order it applies is the one the routine's
  name gives. The member has no imports.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(ether.o)` (inferred): the common Ethernet layer, 16 routines in a 21348-byte member.
  `ether_output` (1140 bytes) and `ether_input` (1136 bytes) carry frames, `ether_ioctl` (1028 bytes) configures the
  interface, and `ether_selfsnoop` copies frames to packet capture. It attaches interfaces with `if_attach`.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(in_cksum.o)` (inferred): the Internet checksum, one routine `in_cksum` in a 4692-byte
  member, with `in_cksum_sub` for the partial sum. It is a software checksum and touches no chip.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(lance.o)` (inferred): a driver for the LANCE Ethernet controller, three routines in
  a 5828-byte member. `lance_init` starts the chip, `lance_ioctl` (452 bytes) handles configuration, and `laf_hash` (128
  bytes) computes the address filter bit. It is a network-interface driver outside the IOC3 and IOC4 set, so rule 2
  removes it.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(mclance.o)` (inferred): the multicast filter for the LANCE, three routines in a
  4724-byte member: `AddMulti`, `DeleteMulti` and `CalcIndex` maintain the filter table. It imports the multicast list
  calls `mfadd`, `mfdel` and `mfmatch` from `bsd.a(multi.o)`.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(remque.o)` (inferred): two queue primitives, `_insque` and `_remque`, in a 3716-byte
  member. They splice an element into or out of a doubly linked list and do not touch a chip.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(hashing.o)` (inferred): the generic hash tables, 14 routines in a 14772-byte member.
  `hash_enum_bestmatch` and `hash_enum_getnext` walk a table, `hash_lookup_refcnt` and `hash_remove_refcnt` find and drop
  entries with a reference count, and `compute_crc32` builds the CRC table.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(bsd_icrash.o)` (inferred): a crash-analysis hook, one routine `bsd_icrash` in a
  77364-byte member. It reads the network state of a dump, including the `tcb`, `udb`, `rawcb` and `rt_tables` data
  symbols, and calls no chip routine.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(md5.o)` (inferred): the MD5 digest, six routines in a 10644-byte member.
  `MD5Transform` (3340 bytes) is the core, `_BSD_MD5Init`, `_BSD_MD5Update` and `_BSD_MD5Final` wrap it, and `Encode` and
  `Decode` convert words. The TCP initial sequence code in `bsd.a(tcp_subr.o)` calls it.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(ppsratecheck.o)` (inferred): one routine, `ppsratecheck`, in a 3908-byte member. It
  limits how often an event may happen in a given interval and imports only `time`.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(vsocket.o)` (inferred): the virtual socket object, six routines in a 9300-byte
  member. `vsocreate_internal` (208 bytes) creates one, `vsocket_hold` and `vsocket_release` count references, and
  `vsocket_free` releases it. `vsocket.o` joins the object to a behaviour chain with `bhv_insert_initial`.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(lsock.o)` (inferred): the local socket glue for kernel users, two routines
  `lcreate` and `lclose` in an 8564-byte member. It wraps `socreate`, `sobind`, `soconnect2` and `solisten` and does not
  drive a chip.
- `IP27/usr/cpu/sysgen/IP27boot/bsd.a(vsock_lp.o)` (inferred): one routine, `vsock_hinit`, in a 2916-byte member. It
  sets up the virtual socket head and has no imports. No chip is driven.
- `IP27/usr/cpu/sysgen/IP27boot/bsdidbg.o` (inferred): the debugger commands for the network stack, 83 routines in a
  132464-byte object. `idbg_mbcache`, `idbg_rawif`, `idbg_soc`, `idbg_hashtable` and `idbg_ifnet` print the mbuf cache,
  raw interfaces, sockets, hash tables and interfaces. It imports the `tcb` and `rt_tables` data symbols it prints.
- `IP27/usr/cpu/sysgen/IP27boot/cl.o` (inferred): the cluster device driver that carries data between partitions. Its
  14 routines include `cl_write` (732 bytes), `cl_read` (684 bytes), `cl_part_activate` and `cl_create_alenlist`, and it
  imports the cross-partition calls `xpc_send`, `xpc_receive` and `xpc_connect`. It drives no chip directly.
- `IP27/usr/cpu/sysgen/IP27boot/clone.o` (inferred): the clone device, two routines in a 7800-byte object. `clnopen`
  (484 bytes) opens the real driver named by the major number, and `clone_get_cdevsw` finds its switch entry through
  `hwgraph_cdevsw_get`.
- `IP27/usr/cpu/sysgen/IP27boot/clshm.o` (inferred): cross-partition shared memory, 36 routines in a 46864-byte object.
  `ctl_ioctl` (1488 bytes) is the control entry, `allocate_remote_shmid` (1192 bytes) and `allocate_local_shmid` set up a
  segment, and the page routines `part_page_allocate` and `part_permit_page` come from the partition layer. It converts
  node IDs with `nasid_to_compact_node`.
- `IP27/usr/cpu/sysgen/IP27boot/cn.o` (inferred): the console STREAMS multiplexer, 29 routines in a 25200-byte object.
  `cnopen`, `cnclose`, `cnread` and `cnwrite` serve the console device, `cn_link` (400 bytes) joins the console stream,
  and `cn_write_stream` writes to it. It imports `gfx_earlyinit`, the graphics console's early start-up.
- `IP27/usr/cpu/sysgen/IP27boot/connld.o` (inferred): the STREAMS connection module that lets a pipe be opened by name,
  four routines in a 12880-byte object: `connopen`, `connclose`, `connput` and `connvnode`. It imports `makepipe` and
  `fifo_stropen`. No chip is driven.
- `IP27/usr/cpu/sysgen/IP27boot/if_cl.o` (inferred): the network interface over the cluster link, 35 routines in a 49024-byte
  object. `ifcl_output` (2768 bytes) sends packets, `ifcl_ioctl` (1488 bytes) configures the interface, `ifcl_xpc_async`
  (1400 bytes) handles the cross-partition completion, and `ifcl_xmit_arp` sends ARP requests over it. It uses the
  cluster calls and no network chip.

- `IP27/usr/cpu/sysgen/IP27boot/ipv6.a(dest6.o)` (inferred): the IPv6 destination-options header handler, one routine,
  `dest6_input` (492 bytes), in a 5460-byte member. It calls `ip6_unknown_opt` for an option it does not know, and
  `m_pullup` and `m_freem` manage the mbuf chain. No chip is driven. Rule 2 excludes the routine.
- `IP27/usr/cpu/sysgen/IP27boot/ipv6.a(frag6.o)` (inferred): the IPv6 fragment reassembly queue, nine routines in a
  12868-byte member. `frag6_input` (1904 bytes) takes a fragment, `frag6_enq` and `frag6_deq` queue and dequeue the
  reassembly entries, `frag6_slowtimo` (236 bytes) ages them, and `frag6_drain` and `frag6_freef` free them. It calls
  `mutex_lock`, `mutex_unlock`, `kmem_alloc` and `kmem_free`. No chip is driven.
- `IP27/usr/cpu/sysgen/IP27boot/ipv6.a(if_gif.o)` (inferred): the generic tunnel interface, five routines in a
  12948-byte member. `gifattach` (460 bytes) registers the interface, `gif_output` (336 bytes) and `gif_input`
  (304 bytes) move packets, `gif_ioctl` (1740 bytes) configures it, and `gif_encapcheck` (368 bytes) tests an
  encapsulated packet. It calls `if_attach` and `network_input`, and imports the protocol switches `in_gif_protosw` and
  `in6_gif_protosw`.
- `IP27/usr/cpu/sysgen/IP27boot/ipv6.a(if_ndp6.o)` (inferred): the IPv6 neighbour discovery code, 23 routines in a
  44292-byte member. `ndp6_rtrequest` (1572 bytes) keeps neighbour routes, `ndsol6_input` (1536 bytes) and
  `ndadv6_input` (1532 bytes) handle solicitations and advertisements, `redirect6_input` (1224 bytes) handles
  redirects, and `ndp6_do_dad` runs duplicate address detection. It calls `ip6_output`, `rtrequest1` and `timeout`, and
  imports 58 symbols in all. Rule 2 excludes the 23 routines.
- `IP27/usr/cpu/sysgen/IP27boot/ipv6.a(if_sit6.o)` (inferred): the IPv6-over-IPv4 tunnel interface, six routines in a
  14020-byte member. `sitattach` registers the interface, `sitoutput` (640 bytes) encapsulates a packet, `sit_input`
  (448 bytes) strips the outer header, `sit_rtrequest` (1156 bytes) handles tunnel routes, and `sitioctl` (424 bytes)
  configures it. It calls `ip_output` and `network_input`.
- `IP27/usr/cpu/sysgen/IP27boot/ipv6.a(in6.o)` (inferred): the IPv6 interface address code, 27 routines in a 33444-byte
  member. `in6_control` (3720 bytes) handles the address ioctls, `in6_ifinit` (616 bytes) sets up an interface address,
  `in6_addmulti` and `in6_delmulti` join and leave multicast groups, `in6_ifconf` (452 bytes) reports the address list,
  and `in6_init` starts the protocol. It calls `rtinit`, `ndp6_ifinit` and `ndp6_do_dad`. It defines the 16-byte data
  symbols `in6addr_any`, `in6addr_loopback`, `in6addr_linklocal_allnodes` and `in6addr_linklocal_allrouters`.
- `IP27/usr/cpu/sysgen/IP27boot/ipv6.a(in6_gif.o)` (inferred): the tunnel path for IPv6 carried in IPv6, three routines in
  a 9460-byte member. `in6_gif_output` (784 bytes) wraps a packet, `in6_gif_input` (268 bytes) unwraps one, and
  `gif_encapcheck6` (608 bytes) matches a tunnel. It calls `ip6_output`, `rtalloc1` and `gif_input`. It defines the
  4-byte data symbol `ip6_gif_hlim`.
- `IP27/usr/cpu/sysgen/IP27boot/ipv6.a(in6_pcb.o)` (inferred): the IPv6 socket address binding code, eight routines in an
  18836-byte member. `in6_pcbbind` (1132 bytes) binds a local address and port, `in6_pcbconnect` (740 bytes) connects,
  `in6_pcbrebind` (652 bytes) rebinds, and `in6_pcbnotify` (2236 bytes) passes an error to the sockets it concerns. It
  calls `in_pcbbind`, `in_pcbconnect` and `rtalloc1`, which are the IPv4 counterparts. It defines the 16-byte data
  symbol `zeroin6_addr`.
- `IP27/usr/cpu/sysgen/IP27boot/ipv6.a(in6_proto.o)` (inferred): the IPv6 protocol switch table. The member holds no
  routines. Its data symbols are `inet6sw` (1344 bytes), `inet6domain` (80 bytes) and `in6_gif_protosw` (96 bytes), and
  its imports are the protocol entry points `tcp6_input`, `udp6_input`, `icmp6_input`, `rip6_input` and `frag6_input`.
- `IP27/usr/cpu/sysgen/IP27boot/ipv6.a(in6_src.o)` (inferred): the IPv6 source address and route selection code, seven
  routines in a 13412-byte member. `in6_selectsrc` (1116 bytes) picks a source address, `in6_selectroute` (1236 bytes)
  picks the outgoing route, `in6_selecthlim` picks the hop limit, `common_prefixlen` (152 bytes) compares prefixes, and
  `in6_pcbsetport` (464 bytes) assigns a local port. It calls `rtalloc1` and `in_pcbnextport`, and imports
  `read_random_real` for the port choice.
- `IP27/usr/cpu/sysgen/IP27boot/ipv6.a(in_gif.o)` (inferred): the tunnel path for IPv6 carried in IPv4, three routines in
  an 8916-byte member. `in_gif_output` (664 bytes) wraps a packet, `in_gif_input` (240 bytes) unwraps one, and
  `gif_encapcheck4` (384 bytes) matches a tunnel. It calls `ip_output` and `rtalloc1`. It defines the 4-byte data symbol
  `ip_gif_ttl`.
- `IP27/usr/cpu/sysgen/IP27boot/ipv6.a(ip6_icmp.o)` (inferred): the ICMPv6 protocol, 15 routines in a 30164-byte member.
  `icmp6_input` (3604 bytes) dispatches received messages, `icmp6_error` (908 bytes) builds error replies,
  `icmp6_reflect` (688 bytes) returns echo replies, `icmp6_sendgroup` (712 bytes) and `icmp6_send` transmit, and
  `icmp6_filter_set` and `icmp6_filter_get` keep the socket filter. It calls `ip6_output` and `in6_multi_match`, and
  imports the neighbour message handlers `ndsol6_input`, `ndadv6_input` and `redirect6_input`.

- `IP27/usr/cpu/sysgen/IP27boot/ipv6.a(ip6_input.o)` (inferred): the IPv6 receive path, 23 routines in a 28388-byte
  member. `ip6_input` (1528 bytes) takes a packet from the queue, `ip6_forward` (1080 bytes) forwards one,
  `ip6_process_hopopts` (692 bytes) parses the hop-by-hop options, `ip6_savecontrol` (824 bytes) builds the ancillary
  data for a socket, and `ip6_init` starts the module. It calls `frag6_init` and `ip6_output`, and imports
  `network_input` and `ip6_mforward`. It also holds the authentication and encapsulating-security header inputs
  `ah6_input` and `esp6_input`.
- `IP27/usr/cpu/sysgen/IP27boot/ipv6.a(ip6_mroute.o)` (inferred): the IPv6 multicast routing interface, 20 routines in a
  22292-byte member. `ip6_mrouter_set` and `ip6_mrouter_get` take the routing daemon's socket options, `mfc6_create`
  and `mfc6_delete` maintain forwarding cache entries, `ip6_mforward` (568 bytes) forwards a multicast packet, and
  `user_add_mfc6` and `user_add_dsif` (468 bytes) are the daemon's add calls. It calls `ip6_output` and `sbappendaddr`.
- `IP27/usr/cpu/sysgen/IP27boot/ipv6.a(ip6_output.o)` (inferred): the IPv6 output path and the socket option code, 28
  routines in a 48420-byte member. `ip6_output` (3676 bytes) builds and sends a packet, `ip6_setpktoption` (1724 bytes),
  `ip6_setmoptions` (1580 bytes) and `ip6_ctloutput` (1308 bytes) set and read options, and `ip6_splithdr` and
  `ip6_insertfraghdr` split and fragment. It calls `ah6_build`, `esp6_build`, `ipsec_lookup` and `in6_selectroute`.
- `IP27/usr/cpu/sysgen/IP27boot/ipv6.a(raw_ip6.o)` (inferred): the raw IPv6 socket protocol, six routines in a 19348-byte
  member. `rip6_input` (1508 bytes) delivers a packet to raw sockets, `rip6_usrreq` (1492 bytes) handles socket
  requests, `rip6_ctloutput` (1044 bytes) and `rip6_ctlinput` (800 bytes) carry options and control messages, and
  `rip6_init` sets it up. It calls `icmp6_error`, `ip6_output` and `in6_control`.
- `IP27/usr/cpu/sysgen/IP27boot/ipv6.a(route6.o)` (inferred): the IPv6 routing header handler, two routines in a
  7668-byte member. `route6_input` (480 bytes) processes a routing header, and `ipv6_rthdr0` (624 bytes) handles the
  type 0 form. It calls `ip6_forward` and `icmp6_error`, and imports the forwarding flag `ip6forwsrcrt`.
- `IP27/usr/cpu/sysgen/IP27boot/ipv6.a(tcp6_input.o)` (inferred): the TCP receive path for IPv6, three routines in a
  24468-byte member. `tcp6_input` (8120 bytes) processes an arriving segment, `tcp6_reass` (832 bytes) reassembles
  out-of-order data, and `tcp6_mssopt` (84 bytes) reads the maximum segment size. It calls `tcp6_output`, `tcp_respond`
  and `tcp_close`, and imports the IPv4 TCP state and counters `tcp_reass_numseg` and `tcp_reass_overflows`.
- `IP27/usr/cpu/sysgen/IP27boot/ipv6.a(tcp6_output.o)` (inferred): the TCP send path for IPv6, one routine, `tcp6_output`
  (3220 bytes), in an 11140-byte member. It calls `ip6_output` and `ip6_getpmtu`, and imports `tcp_quench` and
  `tcp_setpersist` from the IPv4 TCP code.
- `IP27/usr/cpu/sysgen/IP27boot/ipv6.a(tcp6_subr.o)` (inferred): two routines in a 7140-byte member, `tcp6_ctlinput`
  (260 bytes) handles ICMP errors for TCP over IPv6, and `tcp6_rtlookup` (200 bytes) finds a route. It imports
  `in6_pcbnotify` and `tcp_notify`.
- `IP27/usr/cpu/sysgen/IP27boot/ipv6.a(tcp6_usrreq.o)` (inferred): three routines in a 12340-byte member. `tcp6_usrreq`
  (1596 bytes) handles socket requests, `tcp6_ctloutput` (448 bytes) sets options, and `tcp6_connect` (444 bytes)
  starts a connection. It calls `in6_pcbbind`, `in6_pcbconnect` and `tcp_attach`, and imports `tcp_output` and
  `tcp_timers`.
- `IP27/usr/cpu/sysgen/IP27boot/ipv6.a(udp6_usrreq.o)` (inferred): the UDP protocol for IPv6, three routines in a
  15396-byte member. `udp6_input` (2868 bytes) receives datagrams, `udp6_output` (1580 bytes) sends them, and
  `udp6_ctlinput` (148 bytes) handles errors. It calls `ip6_output` and `in6_pcbnotify`. It imports `nfs_input` and
  `nfs_port`, so the receive path hands some datagrams to the NFS input routine.
- `IP27/usr/cpu/sysgen/IP27boot/ipv6.a(ip_encap.o)` (inferred): the encapsulation dispatch table, eight routines in a
  12596-byte member. `encap_attach` (1020 bytes) and `encap_attach_func` add a tunnel, `encap_detach` removes one,
  `encap4_input` (528 bytes) and `encap6_input` (468 bytes) pass packets to the tunnels, and `mask_match` (808 bytes)
  matches the address masks. It calls `sit_input`, `rip6_input` and `rip_input`. It defines the 8-byte table `encaptab`.
- `IP27/usr/cpu/sysgen/IP27boot/ipv6.a(ipsec.o)` (inferred): eleven entry points for IPsec, in a 7412-byte member. Each
  is 8 bytes long and reads as `jr ra` with `move v0,zero`, so it returns 0 and does nothing. The entries are
  `ipsec_lookup`, `ipsec_create`, `ipsec_change`, `ipsec_delete`, `ipsec_attach`, `ipsec_detach`, `ipsec_match`,
  `ah6_build`, `esp6_build`, `ipsec_duplist` and `ipsec_init`. `ip6_output.o` imports `ah6_build`, `esp6_build` and
  `ipsec_lookup`, so these stand in for the IPsec code at the call sites.

- `IP27/usr/cpu/sysgen/IP27boot/if_eg.o` (inferred): a network interface driver, 55 routines in a 77856-byte object.
  `eg_ioctl` (3124 bytes), `eg_transmit` (2124 bytes), `eg_init` (1532 bytes) and `eg_recv` (1492 bytes) are the
  driver entry points. The routine names `eg_loadFW` and `eg_startFW` say it loads and starts an on-card firmware
  image, and `read_serial_eeprom` reads the station address from a serial EEPROM. It calls `ether_attach` and
  `ether_input`, and `hwgraph_char_device_add` registers the device. Rule 2 excludes the 55 routines.
- `IP27/usr/cpu/sysgen/IP27boot/if_ppp.o` (inferred): the PPP STREAMS driver, 25 routines in a 53480-byte object.
  `ppp_wput` (7156 bytes) takes downstream messages, `ppp_oframe` (2640 bytes) frames an outbound packet, `pc_rsrv`
  (2012 bytes) and `ppp_wsrvs` (1808 bytes) run the queues, and `ppp_ioctl` configures the link. It calls `vj_compress`
  and `vj_uncompress` for TCP/IP header compression, and imports the compression modules `pf_bsd_comp` and
  `pf_pred1_comp`. It calls `if_attach`.
- `IP27/usr/cpu/sysgen/IP27boot/if_ptr.o` (inferred): a token-ring network interface driver, 69 routines in a 129544-byte
  object. The `mtr_*` routines carry the ring logic, for example `mtr_participant_claim_toke` (claim token), and
  `mtr_ioctl` (3788 bytes), `mtr_receive` (3464 bytes) and `driver_prepare_adapter` (2648 bytes) are the largest. The
  `if_mtr*` routines are the interface entry points, `hwi_pci_install_card` and `PCI_setup_cfg` set up the PCI card,
  and the `at24_serial_*` routines read the EEPROM. It calls `if_attach` and `arpresolve`.
- `IP27/usr/cpu/sysgen/IP27boot/if_rns.o` (inferred): a network interface driver for an FDDI ring, 61 routines in a
  71800-byte object. The routine names use the FDDI management terms `rns_pcm_off` (physical connection management),
  `rns_lem_accum` (link error monitor) and `rns_lct_on` (link confidence test), and `rns_output` (1612 bytes) and
  `rns_reset` (1452 bytes) are the largest. It calls `if_attach` and `arpresolve`, and imports `pciio_intr_connect`
  and `pciio_dmamap_alloc` for the PCI adapter. Rule 2 excludes the routines.
- `IP27/usr/cpu/sysgen/IP27boot/if_sl.o` (inferred): the serial-line IP STREAMS driver, 17 routines in a 33048-byte
  object. `sl_cout` (2504 bytes) and `sl_output` (1376 bytes) send, `sl_mbin` (1324 bytes) takes received frames,
  `sl_wsrv` (1904 bytes) runs the write queue, and `sl_set_mtu` sets the MTU. It calls `vj_compress`, `vj_uncompress`
  and `in_cksum_sub`, and `if_attach`.
- `IP27/usr/cpu/sysgen/IP27boot/if_tg.o` (inferred): a gigabit Ethernet driver with copper and fibre PHY code, 92
  routines in a 199984-byte object. `tg_transmit` (5148 bytes), `tg_ioctl` (4932 bytes), `tg_init_card` (3384 bytes) and
  `tg_recv` (3272 bytes) are the largest. `tg_init_copper_phy` and `tg_init_fiber_phy` set up the two media, and
  `tg_8023z` is the fibre negotiation. It calls `ether_attach` and `ether_input`, and carries the trace buffer routines
  `ftrc_dump` and `ftrc_event`.
- `IP27/usr/cpu/sysgen/IP27boot/ip_mroute.o` (inferred): the IPv4 multicast routing interface, 34 routines in a 41232-byte
  object. `ip_mrouter_set` and `ip_mrouter_get` take the routing daemon's options, `add_vif` and `add_mfc` (1436 bytes)
  install interfaces and forwarding entries, `ip_mforward` (1772 bytes) forwards multicast packets, and `tbf_queue` and
  `tbf_process_q` run a token-bucket rate limiter. It calls `ip_output` and `m_copy`, and imports `viftable` and
  `numvifs`.
- `IP27/usr/cpu/sysgen/IP27boot/ipfilter.o` (inferred): the packet filter control device and kernel filter hook, nine
  routines in an 18880-byte object. `ipfilter_kernel` (1424 bytes) and `ipfilter_kernel_match` run the filter on a
  packet, `ipfilterioctl` (1244 bytes) takes the control requests, `ipfiltertimer` (312 bytes) ages the cache, and
  `log_packet` (360 bytes) writes a log line. It calls `in_cksum`, `hash_lookup` and `network_input`.

## Process, memory, scheduler, lock and debugger objects (scope rule 3)

- `IP27/usr/cpu/sysgen/IP27boot/capability.a(capability.o)` (inferred): the capability set for processes, 11 routines in a
  14372-byte member. `cap_set` (812 bytes) and `cap_setpcap` (552 bytes) change the set, `cap_get` (456 bytes) reads it,
  and `cap_exec_newcap` (248 bytes) gives a new program its set at exec. It imports the auditing calls `sat_*`.
- `IP27/usr/cpu/sysgen/IP27boot/capability.a(cap_able.o)` (inferred): the capability checks, three routines in a
  6164-byte member: `cap_able` (48 bytes) and `cap_able_cred` (204 bytes) answer whether a credential holds a capability,
  and `cap_able_any` tests a set of them.
- `IP27/usr/cpu/sysgen/IP27boot/cdl.o` (inferred): the connection-point layer that attaches device drivers, 23 routines in
  a 24576-byte object. `cdl_add_driver` (836 bytes) registers a driver, `cdl_call_attach` (492 bytes) attaches it to a
  connection point, and `cdl_add_connpt_reg_locked` (1316 bytes) records the point. It imports the hardware-graph
  calls and drives no chip itself.
- `IP27/usr/cpu/sysgen/IP27boot/compression.a(compression.o)` (inferred): the compression front end, five routines in a
  7060-byte member: `compress` and `uncompress` (132 bytes each) select a method, `compression_init` and
  `compression_end` start and stop it. It calls the three coders in the same archive.
- `IP27/usr/cpu/sysgen/IP27boot/compression.a(rle1.o)` (inferred): a run-length coder, two routines `rle1_comp` and
  `rle1_uncomp` (208 bytes) in a 5140-byte member. It works on memory buffers only.
- `IP27/usr/cpu/sysgen/IP27boot/compression.a(zp.o)` (inferred): a second coder with `zp_comp` and `zp_uncomp` (56 bytes)
  in a 3588-byte member. It works on memory buffers and imports nothing from the chip layer.
- `IP27/usr/cpu/sysgen/IP27boot/compression.a(lzf.o)` (inferred): an LZF coder, `lzf_comp` and `lzf_uncomp` (332 bytes) in
  a 5140-byte member. It works on memory buffers only.
- `IP27/usr/cpu/sysgen/IP27boot/crypto.a(sha2.o)` (inferred): SHA-256 and SHA-512, 18 routines in a 16644-byte member.
  `SHA256_Transform` and `SHA512_Transform` (824 bytes each) are the compression functions, and the `_Init`, `_Update`
  and `_Final` entries wrap them. It imports only `bcopy` and `bzero`.
- `IP27/usr/cpu/sysgen/IP27boot/crypto.a(rijndael-alg-fst.o)` (inferred): the AES block cipher core, four routines in a
  25540-byte member: `rijndaelEncrypt` (1428 bytes), `rijndaelDecrypt` (1344 bytes), `rijndaelKeySched` and
  `rijndaelKeyEncToDec` (364 bytes).
- `IP27/usr/cpu/sysgen/IP27boot/crypto.a(rijndael-api-fst.o)` (inferred): the AES interface over the core above, six
  routines in a 12324-byte member. `rijndael_makeKey` and `rijndael_cipherInit` set up a key and mode,
  `rijndael_blockEncrypt` and `rijndael_padEncrypt` (1096 and 844 bytes) run it, and the member imports `panic`.
- `IP27/usr/cpu/sysgen/IP27boot/devpoll.o` (inferred): the `/dev/poll` interface, 27 routines in a 31936-byte object.
  `devpoll_scan` (1916 bytes) checks the descriptors, `devpoll_register` (868 bytes) adds one, and the `pollblock_*`
  routines keep the wait records. It registers its device with `hwgraph_char_device_add`.
- `IP27/usr/cpu/sysgen/IP27boot/dhardlocks.a(dhardlocks.o)` (inferred): the lock metering and debug layer, 63 routines in a
  41892-byte member. `bitlockdebug`, `_64bitlockdebug` and `spinlockdebug` (612, 612 and 600 bytes) check lock use,
  `lockmeter_insert` (308 bytes) records contention, and `initsplocks` starts the tables. It uses AVL trees through
  `avl_insert` and `avl_find`.
- `IP27/usr/cpu/sysgen/IP27boot/dhardlocks.a(dhardlocksasm.o)` (inferred): the assembler try-lock routines, three in a
  4580-byte member: `try_spinlock`, `try_bitlock` and `try_64bitlock` (44 bytes each for the bit forms). Each takes a lock
  if it is free and returns without waiting.
- `IP27/usr/cpu/sysgen/IP27boot/dial.o` (inferred): the dial box input driver, 14 routines in a 29928-byte object.
  `dial_wioctl` (2016 bytes) is the control entry, `dial_intr` (716 bytes) takes the device interrupt, and
  `dial_set_resolution` and `dial_set_LEDs` drive the box. Its imports are the input event calls `idevGenValEvents`
  and `idevSetValDesc`. It also imports `idevChangeLineSettings`, which points to a serial line. The object is listed
  under rule 3, although rule 4 names input devices.
- `IP27/usr/cpu/sysgen/IP27boot/dialbox.o` (inferred): a second copy of the dial box driver, 14 routines in a 27448-byte
  object with the same entry names as `dial.o`. Its largest routines match `dial.o`'s, except that `dial_init_device`
  (408 bytes) appears where `dial.o` has `dial_set_str_dpy` (260 bytes here, 504 bytes in `dial.o`).
- `IP27/usr/cpu/sysgen/IP27boot/disp.a(gang.o)` (inferred): gang scheduling, 34 routines in a 34308-byte member.
  `gang_startrun` (1348 bytes) starts a gang, `gang_find_bindings` (812 bytes) places its threads, and `gang_schedule`
  (440 bytes) picks the next one. It locks with `nested_spinlock` and reads the processor set with `cpu_to_cpuset`.
- `IP27/usr/cpu/sysgen/IP27boot/disp.a(runq.o)` (inferred): the run queues, 29 routines in a 29316-byte member.
  `putrunq` (492 bytes) puts a thread on a queue, `pick_q` (460 bytes) takes one off, `idler` (412 bytes) runs when no
  thread is ready, and `setinfoRunq` (784 bytes) sets the queue data. It moves threads between CPUs with `cpu_insert_localq`.
- `IP27/usr/cpu/sysgen/IP27boot/disp.a(utility.o)` (inferred): scheduler start-up, three routines in a 7892-byte member:
  `schedinit`, `force_resched` and `_disp_sanity`. The member imports `makeRunq`, `init_batchsys` and `init_rt`, the
  set-up routines for the run queues and the batch and realtime classes.
- `IP27/usr/cpu/sysgen/IP27boot/disp.a(psched.o)` (inferred): the POSIX scheduling calls, six routines in a 10036-byte
  member: `sched_setscheduler`, `sched_getscheduler`, `sched_setparam` and `sched_getparam` read and set a thread's policy,
  and `sched_rr_get_interval` and `sched_yield` complete the set. It checks rights with `pcred_access`.
- `IP27/usr/cpu/sysgen/IP27boot/disp.a(wtree.o)` (inferred): the weighted-tree scheduler, nine routines in an 11604-byte
  member. `wtree_sched_tick` (780 bytes) is its largest routine, `wt_run_time` and `wt_set_weight` handle each job's
  share, and `wtree_init` sets the tree up.
- `IP27/usr/cpu/sysgen/IP27boot/disp.a(job.o)` (inferred): job objects that group threads for scheduling, ten routines in
  a 10564-byte member. `job_attach_thread` (96 bytes) and `job_unlink_thread` (148 bytes) add and remove a thread,
  `job_create` makes a job and `job_uncache` drops a cached one.
- `IP27/usr/cpu/sysgen/IP27boot/disp.a(q.o)` (inferred): the doubly linked queue primitives, six routines in a 4324-byte
  member: `pushq`, `popq`, `rmq`, `q_insert_before`, `q_move_after` and `init_q_element`. The member has no imports.
- `IP27/usr/cpu/sysgen/IP27boot/disp.a(batch.o)` (inferred): the batch scheduling class, 34 routines in a 31796-byte
  member. `batchd` (704 bytes) is the batch daemon, `batch_set_binding` (520 bytes) binds a batch job to processors, and
  `batch_pass_binding` and `batch_critical_meter` (332 and 488 bytes) pass and measure the binding.
- `IP27/usr/cpu/sysgen/IP27boot/disp.a(cpu.o)` (inferred): the per-CPU dispatch helpers, 18 routines in a 22468-byte
  member. `cpu_select_q` (1192 bytes) and `cpu_select_rq` (672 bytes) choose the queue for a thread, `global_find_work`
  looks across CPUs, and `cpu_insert_localq` (424 bytes) fills a local queue. It reads node placement with
  `cpuid_to_compact_node`.
- `IP27/usr/cpu/sysgen/IP27boot/disp.a(miser.o)` (inferred): the resource-guarantee scheduler, 35 routines in a 34340-byte
  member. `miser_send_request_scall` (1224 bytes) takes a system call request, `miser_set_quantum` and `miser_set_resources`
  set a job's share, and `miser_respond` (408 bytes) answers the requester. It uses the batch queue calls.
- `IP27/usr/cpu/sysgen/IP27boot/disp.a(rt.o)` (inferred): the realtime scheduling class, 22 routines in a 27044-byte member.
  `rt_add_gq` (1640 bytes) adds a thread to the realtime queue, `rt_thread_select` (908 bytes) picks the next one,
  `start_rt` and `rt_nonpreemptable` manage the class, and `rt_queued_pri` reports the priority of the head.
- `IP27/usr/cpu/sysgen/IP27boot/disp.a(cpuset.o)` (inferred): processor sets, 69 routines in an 83988-byte member.
  `cpuset_create` (3016 bytes) makes a set, `cpuset_attach_pid` (1796 bytes) and `cpuset_move_pid` (1096 bytes) move
  processes into it, and `failsoft_purge_cpu` (1312 bytes) empties a set whose CPU failed. It flushes the TLB through
  `da_flush_tlb`.
- `IP27/usr/cpu/sysgen/IP27boot/failover.o` (inferred): multipath failover for SCSI paths, 49 routines in a 57080-byte
  object. `fo_start` starts the path manager, `fo_scsi_device_switch_new` (1312 bytes) moves a device to a new path, and
  `lsi_switch_func` (1772 bytes) is the switch routine. It walks the hardware graph with `hwgraph_traverse`. The rule
  text names no device class, so the object is listed under rule 3.
- `IP27/usr/cpu/sysgen/IP27boot/fru.a(sn0_fru_analysis.o)` (inferred): the field-replaceable-unit analysis for IP27 errors,
  34 routines in a 37476-byte member. `kf_analysis_print` (852 bytes), `kf_memory_bank_disable` (660 bytes) and
  `kf_node_tables_build` (648 bytes) print results and build the node tables, and `kf_cpu_err_info_get` and
  `kf_hub_err_info_get` read the error records of the CPU and the Hub. Its rule tables are in `sn0_fru_tables.o`.
  Scope question: see [the scope questions](#scope-questions).
- `IP27/usr/cpu/sysgen/IP27boot/fru.a(sn0_fru_node.o)` (inferred): the per-node FRU analysis, 14 routines in a 21444-byte
  member. `kf_hub_analyze` (876 bytes) and `kf_ii_crb_analyze` (540 bytes) analyse the Hub and its interface registers,
  `kf_pi_analyze` (1484 bytes) and `kf_md_analyze` (968 bytes) analyse the processor and memory interfaces, and
  `kf_board_analyze` is also a routine here. It imports `kf_hub_err_info_get` from `sn0_fru_analysis.o`.
- `IP27/usr/cpu/sysgen/IP27boot/fru.a(sn0_fru_io.o)` (inferred): the FRU analysis of the I/O side, four routines in a
  12404-byte member. `kf_xbow_analyze` (1676 bytes) analyses the Xbow crossbar, `kf_bridge_analyze` (1416 bytes) the
  Bridge, `kf_io_analyze` the I/O board, and `kf_pci_slave_dev_present` checks a PCI slave. It imports `pciio_error_extract`.
  Scope question: see [the scope questions](#scope-questions).
- `IP27/usr/cpu/sysgen/IP27boot/fru.a(sn0_fru_tables.o)` (inferred): the rule tables for the FRU analysis. The member
  holds no routine rows; its data symbols are `kf_cond_tab` (1632 bytes), `kf_action_set_tab` (360 bytes) and
  `kf_rule_tab` (136 bytes), and its five rule indexes are 4-byte constants `KF_BRIDGE_RULE_INDEX`, `KF_XBOW_RULE_INDEX`,
  `KF_MD_RULE_INDEX`, `KF_NI_RULE_INDEX` and `KF_PI_RULE_INDEX`.
- `IP27/usr/cpu/sysgen/IP27boot/graph.a(graph.o)` (inferred): the graph vertex and edge primitives, 26 routines in a
  32916-byte member. `graph_vertex_allocate` (1668 bytes) makes a vertex, `graph_edge_add` (876 bytes) and
  `graph_edge_remove` (852 bytes) link vertices, and the `graph_info_*_LBL` routines (about 900 bytes each) attach labelled
  information.
- `IP27/usr/cpu/sysgen/IP27boot/graph.a(hwgraph.o)` (inferred): the hardware graph, the device tree the kernel keeps. Its
  76 routines in a 51956-byte member include `hwgraph_inventory_add` (580 bytes), `hwgraph_vertex_name_get` (528 bytes) and
  `hwgraph_vpath_create` (484 bytes). It imports no chip routine; the chip drivers import its calls to publish their vertices.
- `IP27/usr/cpu/sysgen/IP27boot/graph.a(strtbl.o)` (inferred): the string table used by the graph, three routines in a
  6180-byte member: `string_table_init`, `string_table_insert` (536 bytes) and `string_table_destroy`.
- `IP27/usr/cpu/sysgen/IP27boot/graphidbg.o` (inferred): debugger commands for the graph, six routines in a 15288-byte
  object. `idbg_graph_vertex` (896 bytes) and `idbg_graph_handles` (900 bytes) print vertices and handles, `idbg_graph_summ`
  prints a summary, and `idbg_graph_help` lists the commands.
- `IP27/usr/cpu/sysgen/IP27boot/grio.a(grio.o)` (inferred): the guaranteed-rate I/O scheduler for block devices, 11 routines
  in a 19252-byte member. `griostrategy` (868 bytes) is the block entry, `grio_config` (668 bytes) sets the reservations,
  and `grio_start_next_rtdisk_io` and `grio_start_next_nonrtdisk_io` pick the next request. It finds block devices through
  `hwgraph_bdevsw_get`.
- `IP27/usr/cpu/sysgen/IP27boot/grio.a(grio_comm.o)` (inferred): the message path of the first guaranteed-rate scheduler,
  11 routines in a 15284-byte member. `grio_read_grio_req` (468 bytes) and `grio_resp_grio_req` (388 bytes) carry requests
  to the daemon and back, and `grio_add_msg_to_q_and_wait` waits for the reply.
- `IP27/usr/cpu/sysgen/IP27boot/grio.a(grio_sub.o)` (inferred): the stream and disk bookkeeping of the first scheduler, 52
  routines in a 41108-byte member. `grio_get_priority_bp` (812 bytes), `grio_determine_stream_priority` (472 bytes) and
  `grio_add_disk_info` (436 bytes) set priorities and record each disk's streams.
- `IP27/usr/cpu/sysgen/IP27boot/grio.a(grio_vod.o)` (inferred): the video-on-demand slot allocator of the first scheduler,
  seven routines in an 8212-byte member. `grio_determine_vod_priority` (576 bytes), `grio_find_closest_slot` (272 bytes) and
  `grio_vod_get_least_used_slot` pick a time slot for a stream.
- `IP27/usr/cpu/sysgen/IP27boot/grio.a(grio_monitor.o)` (inferred): the monitor of the first scheduler, five routines in an
  8180-byte member: `grio_monitor_start`, `grio_monitor_stop`, `grio_monitor_read`, and the I/O start and end hooks
  `grio_monitor_io_start` (240 bytes) and `grio_monitor_io_end` (228 bytes).
- `IP27/usr/cpu/sysgen/IP27boot/grio2.a(grio2.o)` (inferred): the second guaranteed-rate scheduler's start and stop, four
  routines in a 10436-byte member. `grio2init` and `grio2shutdown` start and stop it, `grio2_forced_shutdown` (528 bytes)
  stops it on error, and `grio2_version` reports the version.
- `IP27/usr/cpu/sysgen/IP27boot/grio2.a(grio2_comm.o)` (inferred): the command queue of the second scheduler, 16 routines in
  a 24276-byte member. `grio2_comm_send_cmds_local` (744 bytes) sends commands, `grio2_comm_insert_cmds` and
  `grio2_comm_remove_cmds` manage the queue, and `I_grio2_client_kern_notify` (800 bytes) tells a client of an event.
- `IP27/usr/cpu/sysgen/IP27boot/grio2.a(grio2_config.o)` (inferred): the reservation and configuration code of the second
  scheduler, 28 routines in a 52628-byte member. `grio2_config` (1436 bytes), `grio2_reserve` (912 bytes) and
  `grio2_reserve_fd` (1084 bytes) set reservations, and `grio2_modify` (948 bytes) changes one.
- `IP27/usr/cpu/sysgen/IP27boot/grio2.a(grio2_dbg.o)` (inferred): the debug printout of the second scheduler, 28 routines in
  a 31172-byte member. `grio2_dbg_stream` (500 bytes), `grio2_dbg_io_hist` (500 bytes) and `grio2_dbg_cmd` print its state.
- `IP27/usr/cpu/sysgen/IP27boot/grio2.a(grio2_fs.o)` (inferred): the file-system side of the second scheduler, ten routines
  in a 23588-byte member. `grio2_fs_dba` (1220 bytes) and `grio2_fs_dba_alloc` (792 bytes) allocate disk blocks for a
  managed file, and `grio2_fs_manage` and `grio2_fs_unmanage` (724 and 688 bytes) enrol and remove it.
- `IP27/usr/cpu/sysgen/IP27boot/grio2.a(grio2_misc.o)` (inferred): device name and identifier conversions for the second
  scheduler, four routines in an 11044-byte member: `grio2_devname_to_id` (612 bytes), `grio2_dev_to_id` (300 bytes),
  `grio2_xfs_vn_to_id` (532 bytes) and `grio2_id_hash`. It finds devices with `hwgraph_path_to_dev`.
- `IP27/usr/cpu/sysgen/IP27boot/grio2.a(grio2_icrash.o)` (inferred): one routine, `grio2_icrash`, in a 28004-byte member,
  a crash-analysis hook for the second scheduler. It has no imports.
- `IP27/usr/cpu/sysgen/IP27boot/grio2.a(grio2_irix.o)` (inferred): the kernel glue of the second scheduler, eight routines in
  a 10916-byte member. `grio2_fd_to_id` (572 bytes) maps a file descriptor to its stream, `grio2_filep_make_grio` and
  `grio2_filep_make_nongrio` change a file's class, and `grio2_nanotime` reads the clock.
- `IP27/usr/cpu/sysgen/IP27boot/grio2.a(grio2_sched.o)` (inferred): the dispatch loop of the second scheduler, nine routines
  in a 19076-byte member. `grio2_start_io` (1144 bytes) starts a request, `grio2strategy` (656 bytes) is the block entry,
  `grio2_iodone` (544 bytes) completes one, and `grio2_sched_thread` runs the loop. It finds block devices with
  `hwgraph_bdevsw_get`.
- `IP27/usr/cpu/sysgen/IP27boot/grio2.a(grio2_stream.o)` (inferred): stream reservations of the second scheduler, 36
  routines in a 45236-byte member. `grio2_stream_bw_reserve` and `grio2_stream_bw_release` account bandwidth,
  `grio2_stream_new` (520 bytes) creates a stream, and `grio2_stream_send_local_reservations` (908 bytes) sends them out.
- `IP27/usr/cpu/sysgen/IP27boot/grio2.a(grio2_qos.o)` (inferred): the quality-of-service samples of the second scheduler,
  12 routines in an 18548-byte member. `grio2_qos_add_sample` (1544 bytes) records a sample, `grio2_qos_get_hist` (452
  bytes) returns the history, and `grio2_qos_reset` (284 bytes) clears the state.
- `IP27/usr/cpu/sysgen/IP27boot/grio2idbg.o` (inferred): the debugger commands of the second scheduler, 26 routines in a
  23632-byte object: `idbg_grio2_grstreams`, `idbg_grio2_grcache`, `idbg_grio2_grq` and `idbg_grio2_grhelp` print its
  tables and queues.
- `IP27/usr/cpu/sysgen/IP27boot/grioidbg.o` (inferred): the debugger commands of the first scheduler, 11 routines in a
  17448-byte object. `idbg_griodiskstreamsum` (504 bytes) and `idbg_griodsum` (300 bytes) print disk and stream summaries,
  and `idbg_griohelp` lists the commands.
- `IP27/usr/cpu/sysgen/IP27boot/hardlocks.a(chardlocks.o)` (inferred): the spin and bit lock routines, 19 routines in a
  10084-byte member: `spinlock_alloc`, `spinlock_dealloc`, `init_spinlock`, `bitlock64bit_islocked` and
  `bitlock_islocked`. The member also defines `meter_spinlock`.
- `IP27/usr/cpu/sysgen/IP27boot/hardlocks.a(llsclocks.o)` (inferred): the spin and bit locks of the load-linked and
  store-conditional kind (the archive holds 28 `ll` or `sc` instructions in its disassembly), 22 routines in a 10868-byte member. `nested_spintrylock` and `nested_bittrylock` (156 bytes
  each) and `mutex_spinlock_spl` (84 bytes) are the try and blocking forms.
- `IP27/usr/cpu/sysgen/IP27boot/hardlocks_statistics.a(chardlocks.o)` (inferred): the statistics build of `chardlocks.o`,
  19 routines in a 10100-byte member with the same names. `bitlock64bit_islocked` (72 bytes) and `bitlock_islocked` (64
  bytes) are the sizes of the plain build.
- `IP27/usr/cpu/sysgen/IP27boot/hardlocks_statistics.a(llsclocks.o)` (inferred): the statistics build of `llsclocks.o`, 22
  routines in a 12308-byte member. Its `nested_spintrylock` and `nested_bittrylock` are 172 bytes each, against 156 bytes in
  the plain build.
- `IP27/usr/cpu/sysgen/IP27boot/i2c.o` (inferred): the I2C bus master, seven routines in a 12224-byte object.
  `i2c_master_xmit_recv` (964 bytes), `i2c_master_recv` (680 bytes) and `i2c_master_xmit` (600 bytes) move bytes on the bus,
  `i2c_arb` (528 bytes) handles arbitration, and `i2c_probe` checks for a device. It imports `node_can_talk_to_elsc`, which
  tells it whether the controller on that node is reachable. Scope question: see [the scope questions](#scope-questions).
- `IP27/usr/cpu/sysgen/IP27boot/idbg.o` (inferred): the kernel debugger, 304 routines in a 991696-byte object, the largest
  in the batch. `btrace` (9364 bytes), `dumppda` (4764 bytes), `idbg_mrlockfull` and `_idbg_utrace` are its large
  commands. It imports `compact_to_nasid_node` and `get_routername` among its 281 imports, and reads the process and
  memory structures for display.
- `IP27/usr/cpu/sysgen/IP27boot/idev.o` (inferred): the input-device event layer that the tablet and dial drivers
  use, 22 routines in a 25896-byte object. `idevGenPtrEvent` (736 bytes), `idevGenBtnEvents` (624 bytes) and
  `idevGenValEvents` (748 bytes) build events, `idevSetValDesc` (560 bytes) sets a valuator, and `idev_ioctl_name` names
  the requests. It drives no chip itself.

- `IP27/usr/cpu/sysgen/IP27boot/ipc.o` (inferred): the System V IPC permission checks, five routines in a 6680-byte
  object. `ipcget` (660 bytes) finds or creates an IPC key, `ipcaccess` (228 bytes) tests a request against the owner
  and mode bits, and `ipc_init` starts the table. `irix5_to_ipc_perm` and `ipc_perm_to_irix5` (60 bytes each) convert
  the permission structure for IRIX 5 callers. It calls `mutex_lock` and `mutex_unlock`, and imports the access checks
  `cap_able_cred`, `groupmember` and `sat_svipc_access`. No device is driven. Rule 3 excludes the five routines.
- `IP27/usr/cpu/sysgen/IP27boot/io.a(alenlist.o)` (inferred): the address-and-length list library for
  scatter-gather transfers, 22 routines in a 15540-byte member. `alenlist_create` (104 bytes) and `alenlist_grow`
  (168 bytes) build and extend a list, `alenlist_append` (352 bytes) and `alenlist_replace` (172 bytes) edit it,
  `alenlist_get` (428 bytes) reads an entry, and `kvaddr_to_alenlist` (372 bytes) turns a kernel virtual range
  into a list. `alenlist_cursor_init` (228 bytes) starts a cursor over it. Storage comes from the zone allocator
  (`kmem_zone_alloc`, `kmem_zone_init`), and `kvtophys` gives the physical addresses. It drives no chip. Rule 3
  excludes the 22 routines.
- `IP27/usr/cpu/sysgen/IP27boot/io.a(ddi.o)` (inferred): the device-driver support calls, 29 routines in a
  17972-byte member. `makedevice` (24 bytes), `getmajor` (28 bytes), `getminor` (16 bytes) and
  `etoimajor` (112 bytes) convert between device numbers, `splstr`, `spltimeout` and
  `spldisk` (28 bytes each) wrap the priority levels, and `drv_getparm` (404 bytes) and `drv_setparm` (260 bytes)
  read and write the system parameters a driver needs. `physiock` (356 bytes) is the raw-device transfer entry and
  `drv_priv` (36 bytes) tests for the superuser. It imports `cap_able_cred` and the switch lookups
  `hwgraph_cdevsw_get` and `hwgraph_bdevsw_get`. No chip is driven.
- `IP27/usr/cpu/sysgen/IP27boot/io.a(devsupport.o)` (inferred): the device descriptors and the driver
  administration tables, 47 routines in a 32500-byte member. `device_desc_dup` (160 bytes) and
  `device_desc_default_set` (184 bytes) copy and set a device's descriptor, the `edt_*_get` accessors (8 bytes
  each) read its fields, and `dev_admin_registry_add` (296 bytes) adds an entry to the administration registry.
  `device_admin_info_set` (320 bytes) takes a property name and value. It treats the names `INTR_TARGET` and
  `INTR_SWLEVEL` specially, updating the device's descriptor (one value is resolved with `hwgraph_path_to_vertex`, the
  other parsed with `atoi`), and stores any other name as a hardware-graph label. `device_driver_getbydev` (356 bytes) looks a driver up, and
  `device_driver_sysgen_thread_pri_get` (436 bytes) reads a driver's thread priority from the system
  configuration. Interrupt priorities come from named tables such as `disk_intr_pri` and `serial_intr_pri`. It
  imports the hardware-graph calls and the string-table routines. No chip is driven.
- `IP27/usr/cpu/sysgen/IP27boot/io.a(disksub.o)` (inferred): the disk request ordering and volume-header checks,
  eight routines in an 8708-byte member. `disksort` (272 bytes) and `macsisort` (760 bytes) order queued requests,
  `fair_disk_dequeue` (648 bytes) takes the next one, and `nosort` (48 bytes) keeps arrival order. `vh_checksum`
  (80 bytes) and `is_vh` (60 bytes) check a volume header. The member imports no other routine.
- `IP27/usr/cpu/sysgen/IP27boot/io.a(dma.o)` (inferred): the mapping of a buffer's pages into kernel virtual space, six
  routines in a 9140-byte member. `iomap` (52 bytes) passes a buffer record to `iomap_vector` (440 bytes), which
  allocates kernel virtual pages with `kvalloc`, enters the buffer's pages with `maputokptbl` (or returns a direct
  address for a one-page buffer) and sets a mapped flag in the record. `mapkvector` (432 bytes) copies a vector of
  page-table entries into the kernel table, and `iounmap` (108 bytes) and `unmaputokv` (48 bytes) free the virtual
  pages, while `maputokv` (184 bytes) maps a user range. No DMA is programmed and no chip register is touched. It imports `pg_setcachable` and `pte_cachebits` for the cache
  attributes, and `kptbl` for the page table.
- `IP27/usr/cpu/sysgen/IP27boot/io.a(sgset.o)` (inferred): a single-routine wrapper, `sgset` (104 bytes), in a
  3588-byte member. Its only import is `kvsgset`. It drives no chip.
- `IP27/usr/cpu/sysgen/IP27boot/io.a(lan.o)` (inferred): two interrupt entries, `lan_intr` (36 bytes) and
  `fram_intr` (40 bytes), in a 4276-byte member. Each prints a level-5 `cmn_err` message that the local I/O
  interrupt (LAN chip, frame buffer) is not supported and returns 0; `cmn_err` is the only import.
- `IP27/usr/cpu/sysgen/IP27boot/io.a(vme.o)` (inferred): the VME adapter set-up and interrupt-vector allocator, 12
  routines in a 12004-byte member. `vme_init` (216 bytes) and `vme_adap_setup` (244 bytes) bring up an adapter,
  `vme_ivec_alloc` (228 bytes) and `vme_ivec_free` (32 bytes) manage vectors, `vme_ivec_set_ext` (184 bytes) sets
  one, and `vme_handler` (112 bytes) dispatches an interrupt. It imports `intr`, `iointr_at_cpu`,
  `readadapters` and `add_to_inventory`.
- `IP27/usr/cpu/sysgen/IP27boot/io.a(volume_support.o)` (inferred): the volume lookup that returns the device
  numbers of a logical volume's subvolumes, one routine, `volume_get_devts` (244 bytes), in a 4180-byte member. It
  imports `xlv_get_subvolumes`, `xvm_get_subvolumes` and `xvm_dev`, the volume-manager calls it wraps.
- `IP27/usr/cpu/sysgen/IP27boot/io.a(dbg.o)` (inferred): the debug-monitor loader and its string helpers, five
  routines in a 12676-byte member. `_check_dbg` (1536 bytes) decides whether to load a debugger image from environment
  variables and a list of disk and network boot paths, trying an alternate list when the first fails, and loads it
  with `arcs_load`. `chkenv` (184 bytes) looks a name up in an environment-string array and returns the text after
  the `=`. `new_str1` (208 bytes) appends a string to a table limited to 47 entries in a 1408-byte pool and reports an
  error through `dprintf` when either limit is passed, `fill_dbg` (180 bytes) copies the leading part of a path with `strncpy`, cutting off the file name after the last `)`, and
  `init_str` (20 bytes) empties the table. It imports `arcs_load`, `get_nasid`, `dbgmon_loadstop` and
  `dbgmon_nmiprom`. Rule 3 excludes the five routines.
- `IP27/usr/cpu/sysgen/IP27boot/io.a(idbgentry.o)` (inferred): the entry points of the kernel debugger's command
  interface, 19 routines in an 11572-byte member, almost all of them stubs. Fifteen are 36-byte routines that load
  the pointer `idbgfuncs` (an 8-byte data symbol the member defines) and call through a fixed slot of the table it
  points to: `idbg_addfunc`, `idbg_delfunc`, `idbg_dofunc`, `prsymoff` and the rest. `qprintf` (72 bytes) spills its
  arguments and does the same through another slot, and `idbg_setup` (56 bytes) calls slot 1, then calls `debug` if
  the flag `dbgmon_symstop` is set. The member holds no command table of its own and no routine body for
  registering or running a command; the real routines sit behind the pointer. The one body of its own is
  `ROUNDPC` (280 bytes), which searches the symbol table through `symmax`. It imports `dbstab`, `idbgdefault`,
  `symmax`, `_ftext` and `_end`.
- `IP27/usr/cpu/sysgen/IP27boot/io.a(ioerror_handling.o)` (inferred): the I/O error-action records kept per
  hardware-graph vertex, 18 routines in a 17172-byte member. `error_action_set` (396 bytes), `error_priority_set`
  (244 bytes) and `error_state_set` (200 bytes) record what to do with a fault, `error_action_perform` (140 bytes)
  carries it out, and the `error_retry_count_*` routines count retries. `sys_critical_graph_vertex_add` (212
  bytes) marks vertices that must stay up. It imports `hwgraph_edge_add`, `hwgraph_traverse` and the
  `hwgraph_info_*` calls.
- `IP27/usr/cpu/sysgen/IP27boot/io.a(hwcopy.o)` (inferred): the copy routines for a buffer that is reached in 16-bit
  units, two routines in a 4404-byte member. `hwcpout` (436 bytes) reads the source as words or halfwords and stores
  halfwords, and `hwcpin` (360 bytes) loads halfwords and stores words. Both fall back to a byte loop when the length
  is under four or the two addresses differ in bit 0. The member imports no other routine.
- `IP27/usr/cpu/sysgen/IP27boot/jlimits.a(jlimits.o)` (inferred): the job-limit system calls behind `syssgi`, 17
  routines in a 28580-byte member. `syssgi_makenewjob` (1632 bytes), `syssgi_setjlimit` (1052 bytes) and
  `syssgi_waitjob` (904 bytes) are the largest, `syssgi_getjlimit` (656 bytes) reads a limit, `jlimits_init` (68
  bytes) starts the table, and `set_jl_enforce_flag` (468 bytes) turns enforcement on. It moves its argument
  blocks with `copyin` and `copyout` and imports the accounting hooks `csa_jstart` and
  `do_csaacct`.
- `IP27/usr/cpu/sysgen/IP27boot/jlimits.a(jid.o)` (inferred): the job-ID table, eight routines in a 15508-byte
  member. `jid_alloc` (808 bytes) hands out a job ID, `jid_job_free` (584 bytes) releases one, `rm_zombiejobs`
  (608 bytes) removes jobs with no live processes, and `jidtab_init` (300 bytes) builds the table. It allocates
  its entries from a private zone that `jidtab_init` creates with `kmem_zone_init`, not from `jobtab_zone` (which
  `syssgi_makenewjob` allocates from and `rm_zombiejobs` frees to), and sleeps on condition variables with `sv_wait`
  and `sv_broadcast`.
- `IP27/usr/cpu/sysgen/IP27boot/jlimits.a(jl_pproc.o)` (inferred): the per-process side of job membership, 11
  routines in a 13812-byte member. `proc_joinjob` (176 bytes) and `proc_as_joinjob` (284 bytes) put a process into
  a job, `proc_leavejob` (752 bytes) takes it out, `proc_job_accum` (492 bytes) adds a usage change to the job's counter under a spin lock, checks it against a
  limit and, when enforcement is on, sends signal 9 to the process (`sigtopid`, with an error message when the send
  fails). `job_as_exit` (272 bytes) is not about usage: under a mutex it unlinks one record from a list hanging off
  the process, releases the address space the record holds with `as_rele` and frees the 32-byte record with
  `kmem_free`. It imports the accounting hooks `csa_jexit` and `do_csaacct`
  and frees job IDs through `jid_job_free`.
- `IP27/usr/cpu/sysgen/IP27boot/kmem.a(kern_heap.o)` (inferred): the kernel heap entry points and the arenas
  behind them, 37 routines in a 36436-byte member. `kmem_alloc` (108 bytes), `kern_malloc` (112 bytes) and
  `kern_free` (88 bytes) are the allocation calls, `kmem_arena_create` (76 bytes) makes an arena, and
  `arena_malloc` (2376 bytes) and `arena_free` (1484 bytes) do its bookkeeping. `heapzone_malloc` (1032 bytes)
  serves the heap from zones. It imports `kmem_zone_alloc`, `kmem_zone_free` and the page allocators `kvpalloc`
  and `kvpffree`.
- `IP27/usr/cpu/sysgen/IP27boot/kmem.a(kmem_zone.o)` (inferred): the zone allocator, 48 routines in a 42500-byte
  member. `kmem_zone_alloc` (1932 bytes) and `kmem_zone_free` (1132 bytes) are the main calls,
  `kmem_zone_quick_alloc` (676 bytes) is the fast path, and `zone_shake` (1332 bytes) returns memory when the
  system is short of it. `kmem_zoneset_create` (220 bytes) builds a set of zones, and `kmem_zone_init` (104 bytes)
  starts one. It registers a debugger command with `idbg_addfunc` and places zones by node with `numa_zone_radius`
  and `physmem_select_neighbor_node`.
- `IP27/usr/cpu/sysgen/IP27boot/kmem.a(kern_mbuf.o)` (inferred): the network buffer (mbuf) allocator, 40 routines
  in a 37940-byte member. `m_get` (344 bytes), `m_vget` (588 bytes) and `m_free` (704 bytes) hand out and return
  buffers, `m_copy` (440 bytes), `m_pullup` (472 bytes) and `m_datacopy` (268 bytes) copy and rearrange them, and
  `mbflush` (608 bytes) and `m_shake` (504 bytes) reclaim memory. It draws its zones from `kmem_zone_alloc` and
  `kmem_zone_fill` and registers a shake routine with `shake_register`.
- `IP27/usr/cpu/sysgen/IP27boot/kmem_debug.a(kern_heap.o)` (inferred): the checking build of the kernel heap, 37
  routines in a 38724-byte member. The same 37 routine names as the production heap, with `kern_free` at 620 bytes
  against 88 bytes there and `arena_malloc` (2376 bytes) the same size. It additionally imports `assfail`, the
  assertion-failure call, and `nasid_to_compact_node`, which the production member does not import.
- `IP27/usr/cpu/sysgen/IP27boot/kmem_debug.a(kmem_zone.o)` (inferred): the checking build of the zone allocator,
  48 routines in a 53204-byte member. `kmem_zone_quick_alloc` is 4388 bytes here against 676 bytes in the
  production member. It imports `kmem_poison`, `kmem_split_zone`, `kmem_make_zones_private_min` and
  `kmem_make_zones_private_max`, which the production member does not import, and also `cmn_err` and
  `nested_64bitunlock`. Rule 3 excludes
  the 48 routines.
- `IP27/usr/cpu/sysgen/IP27boot/kmem_debug.a(kern_mbuf.o)` (inferred): the checking build of the mbuf allocator,
  42 routines in a 39508-byte member. Its `m_free` (32 bytes) is a wrapper over `_m_free` (936 bytes), where the
  production member has one `m_free` (704 bytes). It also has `m_poison` (68 bytes), which the production member
  lacks, and it imports `kmem_poison`.

## Device drivers and input objects (scope rule 4)

- `IP27/usr/cpu/sysgen/IP27boot/calcomp.o` (inferred): a driver for a Calcomp digitizer, judging by its `cal_` routines and input-event imports, eight routines in a 26256-byte
  object. `cal_other_control` (2216 bytes) and `cal_wioctl` (1452 bytes) are the control entries, `cal_intr` (836 bytes)
  takes the device interrupt, and `cal_init` starts the device. It delivers input events through `idevGenValEvents` and
  `idevSetPtr`. No system chip is driven.
- `IP27/usr/cpu/sysgen/IP27boot/cserialio.o` (inferred): the serial line driver, 22 routines in a 21768-byte object.
  `csio_ioctl` (992 bytes), `csio_open` (864 bytes), `csio_read` and `csio_write` serve the port, `csio_config` (276 bytes)
  sets the line, and `sio_lock_port` and `sio_unlock_port` guard it. It takes its port from the device info of the
  caller and does not program a system chip.
- `IP27/usr/cpu/sysgen/IP27boot/ecpplp.o` (inferred): the parallel-port driver, 33 routines in a 57304-byte object.
  `plpintr` (1708 bytes) takes the port interrupt, `plpio` (1452 bytes) moves data, `plpattach` (1300 bytes) attaches the
  port, and `plp_dma` (780 bytes) runs a transfer. It imports `ioc3_intr_connect`, `ioc3_subdev_enabled` and
  `ioc3_write_ireg`, so the port is an IOC3 subdevice. Scope question: see [the scope questions](#scope-questions).
- `IP27/usr/cpu/sysgen/IP27boot/fcadp.a(fcadp.o)` (inferred): the Fibre Channel host adapter driver, 93 routines in a
  98820-byte member. `fcadpioctl` (1404 bytes) is the control entry, `ulm_event` (1100 bytes) and `fc_scsi_complete`
  (1068 bytes) handle completions, and `fcadp_ctlrinit` (920 bytes) starts the controller. It reaches the adapter over PCI
  and reserves Bridge buffers through `pcibr_alloc_all_rrbs`, like the PCI driver `pciba.o` in the chip-driver page.
- `IP27/usr/cpu/sysgen/IP27boot/fcadp.a(hwlip.o)` (inferred): the loop initialisation sequence of the adapter, six routines
  in an 8708-byte member. `sh_check_loopfailure` (344 bytes) and `sh_timer_checking` (64 bytes) watch for failures,
  `sh_start_lip_sequencer` and `sh_send_lip_primitive_in_lip` send the primitives, and `sh_get_vaddr_lip_code` gives the
  firmware location.
- `IP27/usr/cpu/sysgen/IP27boot/fcadp.a(hwutil.o)` (inferred): the adapter's utility routines, 45 routines in a 46916-byte
  member. `sh_loadnrun_lip` (1012 bytes) loads and starts the loop firmware, `sh_reload_mainline_firmware` (692 bytes)
  reloads the main firmware, and `sh_access_scratch` reads the scratch memory of the adapter.
- `IP27/usr/cpu/sysgen/IP27boot/fcadp.a(hwconfig.o)` (inferred): the adapter configuration, 10 routines in a 16148-byte
  member. `sh_init_1160_ram` (1776 bytes) sets up the adapter's memory, `sh_initialize` (916 bytes) brings it up,
  `sh_read_link_speed` reads the link rate, and `sh_invalidate_tcbs` clears its command blocks.
- `IP27/usr/cpu/sysgen/IP27boot/fcadp.a(hwintr.o)` (inferred): the adapter's interrupt routines, five routines in a 15476-byte
  member. `sh_frontend_isr` takes the front-end interrupt, `sh_backend_isr` (1040 bytes) the back-end one, `sh_int_error`
  (1940 bytes) decodes errors, and `sh_pci_errout` reports PCI errors.
- `IP27/usr/cpu/sysgen/IP27boot/fcadp.a(hwtrans.o)` (inferred): the transfer routines, two routines in a 9108-byte member:
  `sh_deliver_tcb` hands a command block to the adapter and `sh_special_tcb` (1668 bytes) handles the special ones.
- `IP27/usr/cpu/sysgen/IP27boot/fcadp.a(ulmutil.o)` (inferred): the byte and word accessors for the adapter's memory,
  seven routines in a 5156-byte member: `inMemByte`, `inMemWord`, `outMemWord`, `outMemByte` and the swap helpers
  `ulm_swap8` and `ULM_SWAP_SHORT`.
- `IP27/usr/cpu/sysgen/IP27boot/fcal.o` (inferred): the Fibre Channel arbitrated-loop address tables, a member with no
  routine rows. Its data symbols are `alpa_to_tid` (256 bytes, the map from loop address to target number) and
  `tid_to_alpa` (127 bytes, the reverse map), both in a 2192-byte object.
- `IP27/usr/cpu/sysgen/IP27boot/fcidbg.o` (inferred): the debugger commands of the Fibre Channel driver, two routines
  `fcidbg_init` and `idbg_fc` (1008 bytes) in a 9040-byte object. `idbg_fc` prints the adapter state; it reads the
  `fcadp_init_time` symbol.
- `IP27/usr/cpu/sysgen/IP27boot/gentty.o` (inferred): the generic terminal driver for the controlling terminal, eight
  routines in an 11944-byte object. `syopen` (380 bytes), `syread` and `sywrite` (288 bytes each) serve `/dev/tty`,
  and `sypoll` (332 bytes) handles poll. It finds the real terminal through `hwgraph_cdevsw_get`.
- `IP27/usr/cpu/sysgen/IP27boot/hitachi.o` (inferred): an input device driver, nine routines in a 26296-byte object.
  `htchi_wioctl` (1520 bytes) is the control entry, `htchi_pressure_intr` (856 bytes) and `htchi_intr` (724 bytes) take
  the device interrupts, and `htchi_init_device` sets it up. Its events go through the input-event layer `idev`.
- `IP27/usr/cpu/sysgen/IP27boot/htport.o` (inferred): a display port driver for a text and graphics terminal, 38 routines
  in a 59440-byte object. `txPaint` (1152 bytes), `txShdOutline` (1188 bytes) and `txCsistuff` (1244 bytes) draw text and
  shapes, `txInitfonts` loads the fonts, and `txDialog` (864 bytes) shows a dialog. It drives a display, not a system chip.

## IP35 build: network, STREAMS and cluster objects (scope rule 2)

The IP35 kernel carries most of the network members of the IP27 build above, built into its own `bsd.a` and `socket.a`
archives. Where an IP35 member is byte-identical to the `socket.a` member of the same name, the row is written once under
`bsd.a`, the path the table uses. Routine names and sizes come from the IP35 symbol table, so they can differ from the
IP27 entries: `bsd.a(if.o)` is 49300 bytes here and 49380 bytes in the IP27 build. Labels are inferred, from the symbol
table and undefined imports. No routine body was read in full.

- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(if.o)` (inferred): the generic network interface layer, 47 routines in a 49300-byte
  member. `ifioctl` (2672 bytes) is the largest; `if_create_linkaddr`, `if_detach` and `ifunit` keep the interface list and
  the link-level addresses. It imports the hardware-graph calls `hwgraph_path_add`, `hwgraph_edge_add` and
  `hwgraph_traverse`. No chip is driven directly.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(if_loop.o)` (inferred): the software loopback interface, three routines in an 8644-byte
  member. `looutput` (756 bytes) hands a packet back to `network_input`, `loioctl` configures the interface and `loattach`
  registers it with `if_attach`. It drives no hardware.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(netisr.o)` (inferred): the network software interrupt threads, 15 routines in an
  18212-byte member. `netisr_init` starts them through `xthread_setup` and `xthread_set_func`, `network_input` queues an
  inbound packet, and `netproc` and `sockd` are the thread bodies. It reads `maxcpus` and calls no chip routine.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(raw.o)` (inferred): the raw link-level socket, 21 routines in a 24836-byte member.
  `rawioctl` (2164 bytes) is the control entry, `snoop_input2` (1208 bytes) feeds the packet-capture path, and `rawopen`,
  `rawclose`, `drain_input` and `rawif_attach` serve the socket and the interface. It imports `bitswapcopy` from the
  bit-order copy routine and drives no chip.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(raw_cb.o)` (inferred): the control-block list for raw sockets, eight routines in a
  10948-byte member. `raw_attach` (188 bytes) and `raw_bind` (260 bytes) create and bind a block, `raw_disconnect` and
  `raw_pcbpurgeif` (292 bytes) drops the blocks tied to a removed interface, and `rawcb_free` and `rawcb_rele` drop
  references. It links blocks with
  `_insque` and `_remque`.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(raw_usrreq.o)` (inferred): the request dispatch for raw sockets, five routines in a
  13092-byte member. `raw_usrreq` (916 bytes) is the entry, `raw_protocol_input` (792 bytes) receives packets, and
  `raw_input`, `raw_init` and `raw_ctlinput` (8 bytes) deliver and initialise. Its imports are the raw routines it
  dispatches to and the socket buffer calls `sbappendaddr` and `sowakeup`.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(radix.o)` (inferred): the radix tree that holds routes and netmasks, 19 routines in a
  23732-byte member. `rn_delete` (1316 bytes), `rn_addroute` (1068 bytes) and `rn_addmask` (916 bytes) change the tree,
  `rn_match` (808 bytes) does the longest-prefix lookup, and `rn_insert` (496 bytes) places a leaf. It takes the route lock
  through `mrupdatef` and `mrunlock`. No chip is driven.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(route.o)` (inferred): the routing table code, 22 routines in a 26212-byte member.
  `rtrequest1` (1052 bytes) adds, changes and deletes routes, `rtioctl` (1028 bytes) is the control entry, and `rtalloc1`
  (776 bytes) finds a route. `rtinit` and `rtredirect` handle interface and redirect updates, and `rt_missmsg` and
  `rt_newaddrmsg` report changes to the routing socket.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(rtsock.o)` (inferred): the routing socket, which sends route changes to user programs.
  16 routines in a 27892-byte member. `route_output` (2368 bytes) takes route requests, `sysctl_iflist` (1160 bytes) reports
  the interface list, and `rt_msg1`, `rt_msg2` and `rt_newaddrmsg` build the replies. It imports the `rt_tables` data symbol that holds the routing tables.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(rsvp.o)` (inferred): RSVP resource reservation and the packet scheduler, 39 routines in
  a 33908-byte member. `ps_init` (848 bytes) sets up the packet scheduler, `ps_send_down` (844 bytes) and `ps_output`
  (720 bytes) send packets down to the interface, `ps_tick_maint` maintains its timers and `rsvp_addflow` (488 bytes) adds a reserved flow.
  It calls the packet queues in `bsd.a(rsvp_qo.o)` through `psqo_enq_pkt` and `psqo_get_next_pkt`.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(rsvp_qo.o)` (inferred): the packet queues under RSVP, five routines in a 7188-byte
  member. `psqo_init` (60 bytes), `psqo_alloc_queue` (128 bytes) and `psqo_free_queue` (116 bytes) manage the queues, and
  `psqo_enq_pkt` (352 bytes) and `psqo_get_next_pkt` (368 bytes) add and take packets. It imports `kmem_zalloc`,
  `kmem_free`, `bzero` and the spin-lock calls, and no chip routine.

- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(if_is.o)` (inferred): the interface-striping driver, 41 routines in a 47204-byte member.
  `is_output` (1576 bytes) spreads output over several links, `is_reorder_drain` (1352 bytes) and `is_input_reorder_entry`
  (792 bytes) put input back in order, and `is_add_link` (672 bytes) adds a member link. It attaches and detaches with
  `if_attach` and `if_detach`, starts its threads with `xthread_set_func`, and reaches the raw interface through
  `rawif_attach` and `rawif_detach`. No chip is driven directly.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(igmp.o)` (inferred): IGMP group membership, 14 routines in an 18420-byte member.
  `igmp_input` (1256 bytes) handles membership reports, `igmp_sendpkt` (392 bytes) sends them, and
  `igmp_update_host_membership` and `igmp_update_host_new_membership` keep the host's group state, found through the hash
  calls `hash_lookup` and `hash_enum`. It calls `ip_mroute_init` and `ip_mroute_slowtimo` for the multicast router.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(if_ether.o)` (inferred): ARP, 27 routines in a 35764-byte member. `in_arpinput`
  (1596 bytes) answers requests, `arpresolve` (1560 bytes) resolves an address, `arp_rtrequest` (1016 bytes) keeps the
  route entries, and `arptimer` (836 bytes) ages them. It looks up interfaces with `ifa_ifwithnet`. No chip is driven.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(in.o)` (inferred): IPv4 interface addressing, 73 routines in a 52324-byte member.
  `in_control` (3452 bytes) is the address ioctl, `in_ifinit` (964 bytes) sets an interface address, and `inet_addr`
  (712 bytes) and `inet_ntop` (888 bytes) convert text. It starts IPv6 with `in6_init`, joins and leaves groups with
  `igmp_joingroup` and `igmp_leavegroup`, and imports the tunnel switches `auto_tunnel_enable` and `config_tunnel_enable`.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(in_pcb.o)` (inferred): the protocol control blocks for IPv4 sockets, 38 routines in a
  46628-byte member. `in_pcblookupx` (3580 bytes) finds the block for an arriving packet, `in_pcbnotify` (1388 bytes)
  reports errors to it, and `udp_full_assign` and `tcp_full_assign` set the full endpoint. It draws ports with
  `inpcb_randomize_ports` and reads the port limit `ipport_maxport`.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(ip_icmp.o)` (inferred): ICMP, nine routines in a 17076-byte member. `icmp_input`
  (1472 bytes) handles inbound messages, `icmp_reflect` (944 bytes) builds replies, `icmp_error` (956 bytes) reports a
  failed datagram, and `icmp_send` (232 bytes) sends one. It imports the settings `icmp_respond_to_timestamp` and
  `icmp_respond_to_address_mask`, which decide whether those requests get replies.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(ip_input.o)` (inferred): the IPv4 input path, 21 routines in a 34436-byte member.
  `ip_input` (2740 bytes) validates each packet, `ip_reass` (1176 bytes) and `ip_reass_strict` (1452 bytes) reassemble
  fragments, and `ip_dooptions` (1320 bytes) and `ip_forward` (1316 bytes) process options and forward. It looks up the
  next protocol through `inetsw`.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(ip_output.o)` (inferred): the IPv4 output path, nine routines in a 32196-byte member.
  `ip_output` (3664 bytes) is the transmit entry, `ip_setmoptions` (1524 bytes) and `ip_getmoptions` (460 bytes) set and
  read multicast options, `ip_ctloutput` (1244 bytes) is the socket option entry, and `ip_pcbopts` (448 bytes) keeps the
  option block. It calls `in_addmulti2` and `in_delmulti` for group changes.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(raw_ip.o)` (inferred): raw IP sockets, three routines in an 11124-byte member:
  `rip_input` (172 bytes), `rip_output` (516 bytes) and `rip_ctloutput` (736 bytes). It imports the multicast router
  switches `ip_mrouter_set` and `ip_mrouter_get` and the RSVP virtual-interface calls `ip_rsvp_vif_init` and
  `ip_rsvp_vif_done`.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(tcp_debug.o)` (inferred): the TCP trace hook, one routine `tcp_trace` (1128 bytes) in an
  11012-byte member. It prints state changes with `printf`, reads the time with `iptime`, and carries the state, timer and
  request name tables `tcpstates`, `tcptimers` and `prurequests`.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(tcp_input.o)` (inferred): TCP input processing, 13 routines in a 43876-byte member.
  `tcp_input_private` (10032 bytes) is the segment handler, `tcp_input` (1160 bytes) is its entry, `tcp_dooptions` (820
  bytes) parses options, `tcp_mss` (1556 bytes) sets the segment size and `tcp_reass` (1292 bytes) reassembles out-of-order
  data. It finds the connection with `in_pcblookupx` and picks initial sequence numbers with `iss_hash`.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(tcp_output.o)` (inferred): TCP output, two routines in a 16004-byte member. `tcp_output`
  (5216 bytes) builds and sends segments, and `tcp_setpersist` (180 bytes) arms the persist timer. It imports the checksum
  `in_cksum`, the IP output routines `ip_output` and `tcp6_output`, and `tcp_max_tso_len`, the segment-size routine of the
  offload path.

- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(tcp_subr.o)` (inferred): TCP support routines, 29 routines in a 30308-byte member.
  `tcp_close` (1168 bytes) closes a connection, `tcp_respond` (876 bytes) and `tcp_template` (608 bytes) build reply
  packets, `tcp_msgsize` (772 bytes) sizes a message, and `sack_sndupdate` (676 bytes) keeps the selective-acknowledgement
  list. It imports the MD5 routines `_BSD_MD5Init`, `_BSD_MD5Update` and `_BSD_MD5Final` and sets up its zones with
  `kmem_zone_init`.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(tcp_timer.o)` (inferred): the TCP timers, five routines in a 16148-byte member.
  `tcp_timers` (1392 bytes) runs the per-connection timers, `tcp_fasttimo` (988 bytes) and `tcp_slowtimo` (884 bytes) are
  the periodic entries, `tcp_zaptw` (684 bytes) clears TIME_WAIT blocks, and `tcp_canceltimers` (36 bytes) stops them. It
  imports `tcp_close`, `tcp_drop`, `tcp_output` and `tcp_respond` to act on expired timers.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(tcp_usrreq.o)` (inferred): the TCP socket requests, five routines in a 15652-byte
  member. `tcp_usrreq` (1860 bytes) is the socket entry, `tcp_attach` and `tcp_disconnect` (180 bytes each) create and drop
  a connection, `tcp_usrclosed` (380 bytes) handles a closed socket, and `tcp_ctloutput` (624 bytes) handles options. It
  calls the IPv4 block routines `in_pcballoc`, `in_pcbbind`, `in_pcbconnect` and `in_pcbdetach`.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(udp_usrreq.o)` (inferred): UDP, eight routines in a 23540-byte member. `udp_input`
  (2724 bytes) demultiplexes datagrams, `udp_usrreq` (2088 bytes) is the socket entry, `udp_output` (1296 bytes) sends them,
  and `udp_ctlinput` (236 bytes) handles control messages. It finds the block with `in_pcblookupx`, reports errors through
  `icmp_error`, and reads the NFS port `nfs_port` from its data.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(rsvp_input.o)` (inferred): the RSVP input path, two routines in an 8772-byte member:
  `rsvp_input` (620 bytes) receives reservation messages and `socket_send` (176 bytes) hands them to the socket layer
  through `sbappendaddr` and `sowakeup`. It passes raw packets to `rip_input` and checks `rsvp_on`.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(offload.o)` (inferred): fragment vectors for checksum and segmentation offload, ten
  routines in a 14740-byte member. `build_frag_vec` (1664 bytes) builds the vector, `frgvec_header_copy` (744 bytes) copies
  the header into it, `frag_vec_coalesce_long_chain` (344 bytes) merges long chains, and `udp_to_frag_vec_cksum` (300 bytes)
  builds one for UDP. `tcp_max_tso_len` (276 bytes) gives the segment size. It imports no chip routine.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(bsdinit.o)` (inferred): network start-up, five routines in an 8628-byte member.
  `bsd_init` (192 bytes) calls the protocol, interface and socket initialisers, `sethostid` (116 bytes) and `gethostid`
  (72 bytes) set and read the host identifier, and `phost_sethostid` and `phost_gethostid` (8 and 12 bytes) are the
  smaller counterparts. It imports `netisr_init`, `loattach` and `sockd_init` among the start-up calls.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(uipc_domain.o)` (inferred): the protocol domain table, 12 routines in a 13236-byte
  member. `domaininit` (276 bytes) installs the domains, `pffindproto` (304 bytes) searches the protocol switch,
  `domain_add` and `domain_drain` (264 and 232 bytes) add a domain and drain its queues, and `pfctlinput2` (216 bytes)
  passes a control input to the protocols. It imports the domain records `inetdomain`, `inet6domain`, `routedomain`,
  `rawdomain` and `atmarpdomain`.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(uipc_socket.o)` (inferred): the socket core, 21 routines in a 31684-byte member.
  `soreceive` (3040 bytes) and `sosend` (1808 bytes) move the data, `soclose` (976 bytes) closes a socket, and `sogetopt`
  and `sosetopt` (852 and 840 bytes) handle options. It takes locks with `mutex_spinlock` and sends and receives mbuf
  chains with `m_copy`, `m_flip` and `m_shget`.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(uipc_socket2.o)` (inferred): socket buffers and wakeups, 27 routines in a 28596-byte
  member. `sbappendaddr` (2100 bytes), `sbappendrights` (1460 bytes) and `sbappend` (1008 bytes) add to the receive buffer,
  `sonewconn` (908 bytes) makes a socket for a new connection, and `sbcompress` (504 bytes) packs the buffer. It imports
  `mp_streams_interrupt` and the atomic add-with-wrap calls.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(uipc_syscalls.o)` (inferred): the socket system calls, 33 routines in a 26740-byte
  member. `recvit` (1132 bytes) and `sendit` (636 bytes) carry the data for the receive and send calls, `xpg4_recvmsg` and
  `xpg5_recvmsg` (464 bytes each) serve the newer message interfaces, and `irix5_to_cmsghdr` (352 bytes) converts the
  control header from the IRIX 5 layout. It moves user data with `copyin` and `copyout`.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(uipc_socket1.o)` (inferred): socket control, nine routines in a 17156-byte member.
  `uipc_accept` (1528 bytes) takes a connection, `soioctl` (952 bytes) is the socket ioctl, `uipc_connect` (432 bytes) and
  `uipc_getpeername` (368 bytes) answer the address calls, and `sopoll` (428 bytes) supports poll. It forwards interface
  and route ioctls to `ifioctl` and `rtioctl`.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(hashing.o)` (inferred): the generic hash tables, 14 routines in a 14676-byte member.
  `hash_enum_bestmatch` (340 bytes) and `hash_enum_getnext` (332 bytes) walk a table, and `hash_lookup_refcnt`,
  `hash_remove_refcnt` and `hash_lookup_remove` (308 bytes each) find and drop entries. It guards its tables with the
  `mrlock` calls and `splimp` and `splx`.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(bsd_icrash.o)` (inferred): a crash-analysis hook, one routine `bsd_icrash` (8 bytes) in a
  77060-byte member. Most of the member is not code in its symbol table. It imports the network tables `tcb`, `udb`,
  `rawcb`, `rt_tables`, the hash tables and `ifnet`, plus the stream and page counters, so the crash tools can read the
  network state of a dump. It calls no chip routine.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(vsocket.o)` (inferred): the virtual socket object, six routines in a 9220-byte member.
  `vsocreate_internal` (208 bytes) creates one, `vsocket_alloc` (128 bytes) takes it from the zone, `vsocket_hold` and
  `vsocket_release` (68 and 148 bytes) count references, and `vso_initialize` (88 bytes) sets it up. It joins the object
  to a behaviour chain with `bhv_insert_initial`.
- `IP35/usr/cpu/sysgen/IP35boot/bsd.a(lsock.o)` (inferred): the local socket glue for kernel users, two routines `lcreate`
  (112 bytes) and `lclose` (272 bytes) in an 8484-byte member. It wraps the socket calls `socreate`, `sobind`, `soconnect2`
  and `solisten`, and it drives no chip.

- `IP35/usr/cpu/sysgen/IP35boot/bsdidbg.o` (inferred): the debugger commands for the network stack, 83 routines in a
  132376-byte object. `idbg_mbcache` (1000 bytes), `idbg_rawif` (860 bytes), `idbg_soc` (788 bytes), `idbg_hashtable`
  (720 bytes) and `idbg_inpcb` (712 bytes) print the mbuf cache, raw interfaces, sockets, hash tables and protocol blocks.
  It registers them with `idbg_addfunc` and reads the ARP, IGMP and mbuf state through `llinfo_arp`,
  `igmp_router_info_head` and `mb_source_cache`. It drives no chip.
- `IP35/usr/cpu/sysgen/IP35boot/cl.o` (inferred): the cluster device driver that carries data between partitions, 14 routines
  in a 17296-byte object. `cl_write` (732 bytes) and `cl_read` (684 bytes) move data, `cl_create_device` (428 bytes) and
  `cl_create_alenlist` (384 bytes) set up a device and its scatter list, and `cl_part_activate` and `cl_async_thread`
  follow the partition. It imports the cross-partition calls `xpc_send`, `xpc_receive` and `xpc_connect`, and
  `part_register_handlers` and `part_id`. It drives no chip directly. The same bytes are also at `cl_part.o`.
- `IP35/usr/cpu/sysgen/IP35boot/clone.o` (inferred): the clone device, two routines in a 7712-byte object. `clnopen` (484
  bytes) opens the real driver named by the major number, and `clone_get_cdevsw` (152 bytes) finds its switch entry
  through `hwgraph_cdevsw_get`.
- `IP35/usr/cpu/sysgen/IP35boot/clshm.o` (inferred): cross-partition shared memory, 36 routines in a 46784-byte object.
  `ctl_ioctl` (1496 bytes) is the control entry, `allocate_remote_shmid` (1192 bytes) and `allocate_local_shmid` (1188 bytes)
  set up a segment, and `allocate_cross_pages` (912 bytes) maps pages for it. It registers its device with
  `hwgraph_char_device_add`, and it finds the partition's memory object through `getpmo_ns`. No chip is driven directly.
- `IP35/usr/cpu/sysgen/IP35boot/cn.o` (inferred): the console STREAMS multiplexer, 29 routines in a 25752-byte object.
  `cnwrite` (604 bytes), `cnioctl` (420 bytes) and `cn_write_stream` (404 bytes) serve the console device, and `cn_link`
  (400 bytes) joins the console stream. It selects among the console back ends through the data symbols
  `sio_cons_funcs`, `pckm_cons_funcs` and `console_is_tport`, and it imports `ducons_write` and `gfx_earlyinit`.
- `IP35/usr/cpu/sysgen/IP35boot/connld.o` (inferred): the STREAMS connection module that lets a pipe be opened by name, four
  routines in a 12800-byte object: `connopen` (1964 bytes), `connvnode`, `connput` and `connclose`. It imports `makepipe`,
  `fifo_stropen` and `fifo_vnodeops`. No chip is driven.

## IP35 build: process, memory, scheduler, lock and debugger objects (scope rule 3)

The members below are the process, scheduler, lock and debugger objects of the IP35 build, listed under rule 3. Labels are
inferred, from each member's symbol table and undefined imports. No routine body was read in full.

- `IP35/usr/cpu/sysgen/IP35boot/capability.a(capability.o)` (inferred): the capability set for processes, 11 routines in a
  14276-byte member. `cap_set` (812 bytes) and `cap_setpcap` (552 bytes) change the set, `cap_get` (456 bytes) reads it, and
  `cap_exec_newcap` (248 bytes) computes the set after an exec. It imports the credential locks `pcred_lock` and `pcred_push`.
- `IP35/usr/cpu/sysgen/IP35boot/capability.a(cap_able.o)` (inferred): the capability checks, three routines in a 6084-byte
  member. `cap_able_cred` (204 bytes), `cap_able_any` (64 bytes) and `cap_able` (48 bytes) test whether a credential holds a
  capability. It reads the enable flags `cap_enabled` and `sat_enabled` and calls `get_current_cred`.
- `IP35/usr/cpu/sysgen/IP35boot/cdl.o` (inferred): the driver and connection-point registry of the hardware graph, 23 routines
  in a 24488-byte object. `cdl_add_connpt_reg_locked` (1316 bytes) and `cdl_del_connpt_reg_locked` (648 bytes) keep the
  connection-point table, `cdl_add_driver` (836 bytes) and `cdl_del_driver` (504 bytes) register drivers, and it imports
  `device_driver_get` and `device_driver_devsw_get`. It drives no chip.
- `IP35/usr/cpu/sysgen/IP35boot/devpoll.o` (inferred): the `/dev/poll` interface, 27 routines in a 31848-byte object.
  `devpoll_scan` (1916 bytes) checks the registered descriptors, `devpoll_register` (868 bytes) adds one, and
  `pollblock_attach` and `pollblock_close` (444 and 532 bytes) manage the poll blocks. It registers its device with
  `hwgraph_char_device_add`. No chip is driven.
- `IP35/usr/cpu/sysgen/IP35boot/dhardlocks.a(dhardlocks.o)` (inferred): the lock-debugging layer for hardware locks, 63 routines
  in a 41812-byte member. `bitlockdebug` and `_64bitlockdebug` (612 bytes each) and `spinlockdebug` (600 bytes) are the debug forms of the
  bit-lock and spin-lock calls, and `initsplocks` (340 bytes) sets the tables up. Its records are kept in an AVL tree
  (`avl_insert` and `avl_find`), and the member defines the tree's ops and root, `lockmeter_avlops`, `lockmeter_chain` and
  `lockmeter_tree`.
- `IP35/usr/cpu/sysgen/IP35boot/dhardlocks.a(dhardlocksasm.o)` (inferred): three try-lock primitives, `try_spinlock`,
  `try_bitlock` and `try_64bitlock` (44 bytes each), in a 4836-byte member. The member imports nothing, and no chip is driven.
- `IP35/usr/cpu/sysgen/IP35boot/dial.o` (inferred): the dial-box input driver, 14 routines in a 29840-byte object. `dial_wioctl`
  (2016 bytes) is the control entry, `dial_open` (1028 bytes) opens the device, `dial_intr` (716 bytes) takes its interrupts
  and `dial_set_resolution` (612 bytes) sets the value scale. It imports the input-device layer (`idevSetPtr`,
  `idevGenValEvent` and related calls). The entry sits under rule 3, a label that does not match an input device; the in or
  out result is unchanged (see the scope questions below).
- `IP35/usr/cpu/sysgen/IP35boot/dialbox.o` (inferred): the same dial-box driver family as `dial.o`, 14 routines in a 27368-byte
  object. `dial_wioctl`, `dial_open`, `dial_intr` and `dial_set_resolution` have the same sizes as in `dial.o`. The two differ
  in `dial_set_LEDs` (72 bytes here, 300 bytes in `dial.o`) and in `dial_enable_buttons` (72 bytes here, 472 bytes in `dial.o`). It imports the same input-device layer.
- `IP35/usr/cpu/sysgen/IP35boot/disp.a(gang.o)` (inferred): gang scheduling, 34 routines in a 34468-byte member. `gang_startrun`
  (1348 bytes) starts a gang on its processors, `gang_find_bindings` (924 bytes) finds the processor set, `dogang` (484 bytes)
  and `gang_schedule` (440 bytes) run the scheduling step. It uses the processor-set calls `cpu_to_cpuset` and the lock
  bit calls. No chip is driven.
- `IP35/usr/cpu/sysgen/IP35boot/disp.a(runq.o)` (inferred): the run queues, 29 routines in a 29284-byte member. `setinfoRunq`
  (784 bytes), `idlerunq` (624 bytes), `putrunq` (492 bytes) and `pick_q` (460 bytes) place threads on the queues and pick the
  next one. It imports the local-queue calls `cpu_insert_localq` and `cpu_remove_localq` and the NUMA affinity call
  `cpu_numa_affinity`.
- `IP35/usr/cpu/sysgen/IP35boot/disp.a(utility.o)` (inferred): scheduler start-up, three routines in a 7908-byte member.
  `schedinit` (172 bytes) initialises the dispatcher, `_disp_sanity` (132 bytes) checks its state and `force_resched` (12
  bytes) requests a reschedule. It imports `kmem_zone_init` and `makeRunq`, and the init routines of the batch, gang and
  real-time classes.
- `IP35/usr/cpu/sysgen/IP35boot/disp.a(psched.o)` (inferred): the POSIX scheduling calls, six routines in a 9956-byte member.
  `sched_setscheduler` (340 bytes), `sched_setparam` (312 bytes), `sched_getparam` (264 bytes) and `sched_rr_get_interval`
  (368 bytes) set and read a thread's policy and parameters. It copies data with `copyin` and `copyout`.
- `IP35/usr/cpu/sysgen/IP35boot/disp.a(wtree.o)` (inferred): the weighted run-time tree that the scheduler's tick walks, nine
  routines in an 11620-byte member. `wtree_sched_tick` (780 bytes) is the tick step, `wt_run_time` (184 bytes) accounts run
  time, and `wtree_init` and `wt_init` (168 bytes each) set the tree up. It uses the atomic 64-bit add `atomicAddInt64Hot2`.
- `IP35/usr/cpu/sysgen/IP35boot/disp.a(job.o)` (inferred): job objects, ten routines in a 10484-byte member. `job_create`
  (164 bytes) makes a job, `job_unlink_thread` (148 bytes) and `job_locked_unlink_thread` (96 bytes) detach a thread, and
  `job_uncache` (124 bytes) drops a cached job. It imports `init_batch` and `wt_init`.
- `IP35/usr/cpu/sysgen/IP35boot/disp.a(batch.o)` (inferred): the batch scheduler, 34 routines in a 32244-byte member. `batchd`
  (704 bytes) is the batch daemon, `batch_set_binding` (680 bytes) and `batch_find_bindings` (412 bytes) bind batch work to
  processors, and `batch_critical_meter` (492 bytes) measures critical load. The member defines the isolated-processor
  mask `batch_cpumask` and the batch queue `batch_queue`.
- `IP35/usr/cpu/sysgen/IP35boot/disp.a(cpu.o)` (inferred): processor selection, 18 routines in a 22420-byte member.
  `cpu_select_q` (1192 bytes) and `cpu_select_rq` (672 bytes) choose a run queue for a thread, `cpu_clean_localq` (488 bytes)
  empties a processor's local queue, and `global_find_work` (452 bytes) takes work from the global queues. It imports the
  NUMA calls `memaff_getbestnode` and `memaff_getaff`. No chip is driven.
- `IP35/usr/cpu/sysgen/IP35boot/disp.a(miser.o)` (inferred): the miser resource-guarantee scheduler, 35 routines in a 34244-byte
  member. `miser_send_request_scall` (1224 bytes) is the system-call entry, `miser_reset_job` (564 bytes) resets a job's
  guarantee, `miser_set_quantum` (452 bytes) sets its time slice and `miser_respond` (408 bytes) answers the request. It
  imports the batch calls `batch_create` and `batch_set_params`.
- `IP35/usr/cpu/sysgen/IP35boot/disp.a(rt.o)` (inferred): the real-time scheduler, 22 routines in a 26948-byte member.
  `rt_add_gq` (1652 bytes) adds a thread to a real-time group queue, `rt_thread_select` (908 bytes) picks the next thread,
  `rt_nonpreemptable` (708 bytes) handles non-preemptable sections, and `start_rt` (704 bytes) starts the real-time
  subsystem. It uses the processor-set calls and `physmem_select_masked_neighb`.
- `IP35/usr/cpu/sysgen/IP35boot/disp.a(cpuset.o)` (inferred): processor sets, 69 routines in an 86868-byte member. `cpuset_create`
  (3744 bytes) builds a set, `cpuset_attach_pid` (1836 bytes) and `cpuset_attach` (1516 bytes) move processes into it, and
  `cpuset_destroy` (1432 bytes) removes one. It imports the batch isolation calls `batch_isolate` and `batch_unisolate`, the
  address-space migration calls `as_migrate` and `as_migrate_close`, and the access-control checks `acl_vtoacl` and
  `cap_able_cred`.

## IP35 build: device drivers and input objects (scope rule 4)

The members below are the IP35 device drivers that rule 4 removes. Labels are inferred, from each object's symbol table and undefined imports. No routine body was read in full.

- `IP35/usr/cpu/sysgen/IP35boot/alp.o` (inferred): a STREAMS driver named `alp`, which the object does not expand. Ten routines
  in a 9656-byte object: `alpioc` (464 bytes) is the ioctl entry, `alpopen` (100 bytes) and `alp_con` and `alp_discon`
  (128 and 120 bytes) handle connections, `alpwput` (80 bytes) is the write-side put routine, and `alp_query` (96 bytes)
  answers queries. It imports `qreply`, `kmem_zalloc`, `kmem_free` and `printf`. It names no chip. Rule 4 removes it as a
  driver that drives no system ASIC.
- `IP35/usr/cpu/sysgen/IP35boot/bpqueue.o` (inferred): a queue with its own daemon, five routines in a 6968-byte object.
  `bp_enqueue` (184 bytes), `bp_dequeue` (64 bytes) and `bp_dequeue_wait` (228 bytes) add and take entries, and
  `bpqueuedaemon` (192 bytes) runs the queue. It imports only the bit-lock and sync-variable calls. It drives no device,
  so the rule 4 label (a driver) does not fit it; the in or out result is unchanged.
- `IP35/usr/cpu/sysgen/IP35boot/calcomp.o` (inferred): an input driver for a digitizer tablet, eight routines in a 26168-byte
  object. `cal_other_control` (2216 bytes) and `cal_wioctl` (1452 bytes) are the control entries, `cal_open` (948 bytes)
  opens the device, and `cal_pressure_intr` (872 bytes) handles pen pressure. The `cal_` prefix and the pressure routine
  suggest a CalComp tablet; that is read from the name only. It imports the input-device layer (`idevSetPtr`,
  `idevGetValDesc` and related calls) and names no chip.
- `IP35/usr/cpu/sysgen/IP35boot/cserialio.o` (inferred): a serial-port driver, 22 routines in a 21688-byte object. `csio_ioctl`
  (992 bytes) is the control entry, `csio_open` (864 bytes) opens a port, and `csio_read` and `csio_write` (548 and 552
  bytes) move data. It works through the common port layer `sio_lock_port`, `sio_unlock_port` and `sio_sleep`, and it sets
  the line discipline with `def_stty_ld`. The object names no chip.
- `IP35/usr/cpu/sysgen/IP35boot/ecpplp.o` (inferred): the parallel-port driver, 33 routines in a 57232-byte object. `plpintr`
  (1708 bytes) handles the port interrupt, `plpio` (1452 bytes) runs transfers, `plpattach` (1300 bytes) attaches the port,
  and `plp_dma` (780 bytes) moves data by DMA. It imports `ioc3_intr_connect`, `ioc3_intr_disconnect`,
  `ioc3_subdev_enabled` and `ioc3_write_ireg`, so it drives the parallel port of the IOC3 chip, and it reaches the bus
  through `pciio_dmatrans_addr`, `pciio_piotrans_addr` and `pciio_driver_register`. Rule 4 removes it; the scope questions
  below flag it as a candidate to keep.
- `IP35/usr/cpu/sysgen/IP35boot/emu_dd.o` (inferred): a PCI sound-card driver with an on-card DSP, 59 routines in a 65616-byte
  object. `emu_init_device` (1808 bytes), `emu_create_device` (688 bytes), `emu_init_efx` (864 bytes) and `emu_voice_write`
  (788 bytes) set up the card and its voices. It imports the PCI calls `pciio_config_get`, `pciio_config_set`,
  `pciio_dmamap_alloc` and `pciio_error_register`, and the DSP calls `kdsp_create_device`, `kdsp_add_device` and
  `kdsp_fetch_external`. The `emu_` and `kdsp_` names point to an E-mu family chip; the object does not name it. It drives
  a PCI card, not a system ASIC, so rule 4 removes it.

## IP30 build: network, STREAMS and cluster objects (scope rule 2)

The IP30 kernel builds the same network members as the IP27 build above into its own `bsd.a` archive. Each member
listed here is byte-identical to the `socket.a` member of the same name, and the row is written under `bsd.a`, the path
the table uses. Routine names and sizes come from the IP30 symbol table. Labels are inferred, from the symbol table and
the undefined imports. No routine body was read in full.

- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(if.o)` (inferred): the generic network interface layer, 47 routines in a 49332-byte
  member. `ifioctl` (2672 bytes) is the largest, and `if_create_linkaddr`, `if_detach` and `ifunit` keep the interface
  list and the link-level addresses. It imports the hardware-graph calls `hwgraph_path_add`, `hwgraph_edge_add`,
  `hwgraph_edge_remove` and `hwgraph_traverse`, and the route calls `rtrequest` and `rt_ifmsg`. No chip driver is
  imported. Scope rule 2 removes the 47 routines.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(if_loop.o)` (inferred): the software loopback interface, three routines in an
  8708-byte member. `looutput` (756 bytes) passes a packet back into the receive path through `network_input`, and
  `loioctl` (136 bytes) is the control entry. The member imports `if_attach` and `rawif_attach` to register the interface,
  and `m_datacopy` and `snoop_input` to copy and tap packets. It drives no hardware.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(netisr.o)` (inferred): the network software interrupt threads, 15 routines in an
  18164-byte member. `network_input` (340 bytes) queues an inbound packet, `netisr_init` (336 bytes) starts the threads,
  and `netproc` (268 bytes) and `sockd` (220 bytes) are the thread bodies. It creates them with `sthread_create` and
  `xthread_setup`, and its imports `pffasttimo`, `pfslowtimo` and `if_slowtimo` are the protocol timer entries it runs.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(raw.o)` (inferred): the raw link-level socket, 21 routines in a 24900-byte member.
  `rawioctl` (2164 bytes) is the largest, `snoop_input2` (1208 bytes) feeds the snoop tap, and `rawopen` (552 bytes) and
  `rawclose` (448 bytes) open and close the socket. It imports `raw_input`, `log_snoop_or_drain` and `ifa_ifwithlink_ifp`,
  and no chip driver.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(raw_cb.o)` (inferred): the control-block list for raw sockets, eight routines in an
  11012-byte member. `raw_pcbpurgeif` (292 bytes) drops blocks that belong to a removed interface, `raw_bind` (260 bytes)
  binds one, `rawcb_free` (244 bytes) releases one, and `rawcb_rele` (80 bytes) drops a reference. It takes the list lock
  `rawcblist_lock` through `mrupdatef` and `mrunlock`.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(raw_usrreq.o)` (inferred): the request dispatch for raw sockets, five routines in a
  13156-byte member. `raw_usrreq` (916 bytes) switches on the request type, `raw_protocol_input` (792 bytes) takes inbound
  packets and `raw_input` (224 bytes) queues them, and `raw_ctlinput` (8 bytes) is the control-message hook. It imports the
  socket wake-ups `sowakeup` and `soisconnected` and the raw attach and bind routines `raw_attach` and `raw_bind`.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(radix.o)` (inferred): the radix tree that holds routes and netmasks, 19 routines in
  a 23796-byte member. `rn_delete` (1316 bytes) and `rn_addroute` (1068 bytes) insert and remove leaves, `rn_match` (808
  bytes) does the longest-prefix lookup, and `rn_addmask` (916 bytes) keeps the netmask tree. It allocates with `kmem_alloc`
  and `kmem_free` and calls `m_rtinc` and `m_rtdec`.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(route.o)` (inferred): the routing table code, 22 routines in a 26276-byte member.
  `rtrequest1` (1052 bytes) adds, changes and deletes routes, `rtioctl` (1028 bytes) is the control entry, `rtalloc1`
  (776 bytes) finds one, and `rtinit` (796 bytes) and `rtredirect` (680 bytes) handle interface and redirect updates. It
  reports changes with `rt_missmsg` and `rt_newaddrmsg`, and copies control data with `bsd_copyin` and `bsd_copyout`.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(rtsock.o)` (inferred): the routing socket, which sends route changes to user
  programs. Sixteen routines in a 27956-byte member: `route_output` (2368 bytes) takes route requests, `sysctl_iflist`
  (1160 bytes) reports the interface list, and `rt_msg2` (664 bytes) and `rt_msg1` (496 bytes) build the replies. It
  imports `raw_attach`, `raw_input` and `raw_usrreq` from the raw socket layer and reads the route tables `rt_tables`.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(rsvp.o)` (inferred): RSVP resource reservation, 39 routines in a 33972-byte member.
  `ps_init` (848 bytes) and `ps_output` (720 bytes) run the packet scheduler, `ps_tick_maint` (616 bytes) maintains its
  timers, and `rsvp_addflow` (488 bytes) adds a reserved flow. It calls the packet queues `psqo_init`, `psqo_enq_pkt` and
  `psqo_get_next_pkt`, which the member `bsd.a(rsvp_qo.o)` defines.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(rsvp_qo.o)` (inferred): the packet queues under RSVP, five routines in a 7252-byte
  member. `psqo_get_next_pkt` (368 bytes) and `psqo_enq_pkt` (352 bytes) take and add packets, and `psqo_alloc_queue`
  (128 bytes) and `psqo_free_queue` (116 bytes) create and release a queue. It allocates with `kmem_zalloc` and `kmem_free`
  and locks with `mutex_spinlock` and `mutex_spinunlock`.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(if_is.o)` (inferred): an interface-striping driver, 41 routines in a 47268-byte
  member. `is_output` (1576 bytes), `is_reorder_drain` (1352 bytes), `is_output_bottom` (1164 bytes) and
  `is_input_reorder_entry` (792 bytes) spread output over several links and put input back in order with the stripe vector
  `ip_to_stripe_vec`. It attaches with `if_attach`, detaches with `if_detach`, starts its threads with `xthread_setup` and
  `xthread_set_func`, and registers debugger hooks with `idbg_addfunc`. It drives no chip.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(igmp.o)` (inferred): IGMP group membership, 14 routines in an 18484-byte member.
  `igmp_input` (1256 bytes) handles membership reports, `igmp_sendpkt` (392 bytes) sends them, and `igmp_fasttimo` (172
  bytes) runs on the fast timer. The `igmp_update_host_*` routines (212 and 176 bytes) keep the host's group state, and
  they search the table with `hash_lookup` and `hashinfo_inaddr`.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(if_ether.o)` (inferred): ARP, 27 routines in a 35828-byte member. `in_arpinput`
  (1596 bytes) and `arpresolve` (1560 bytes) answer and resolve address requests, `arptimer` (836 bytes) ages entries, and
  `arpioctl` (1008 bytes) is the control entry. It reaches the routing layer through `rtalloc1`, `rtrequest` and
  `rt_setgate`, and it finds the interface with `ifa_ifwithnet`.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(in.o)` (inferred): IPv4 interface addressing, 73 routines in a 52388-byte member.
  `in_control` (3452 bytes) is the address ioctl, `in_ifinit` (964 bytes) sets an interface address, and `inet_ntop` (888
  bytes) and `inet_addr` (712 bytes) convert text. It imports the IPv6 start-up `in6_init`, the tunnel attach `gifattach`
  and the group calls `igmp_joingroup` and `igmp_leavegroup`.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(in_pcb.o)` (inferred): the protocol control blocks for IPv4 sockets, 38 routines in a
  46692-byte member. `in_pcblookupx` (3580 bytes) finds the block for an arriving packet, `in_pcbnotify` (1388 bytes) passes
  errors to the owner, and `udp_full_assign` (1264 bytes) and `tcp_full_assign` (1068 bytes) set the full endpoint. Its
  imports include the connection tables `tcb` and `udb` and the port randomiser `inpcb_randomize_ports`.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(ip_icmp.o)` (inferred): ICMP, nine routines in a 17140-byte member. `icmp_input`
  (1472 bytes) handles inbound messages, `icmp_reflect` (944 bytes) builds replies, `icmp_send` (232 bytes) sends errors,
  and `iptime` (104 bytes) stamps times. Replies go out through `ip_output`, redirects go to `rtredirect`, and raw copies
  go to `rip_input`.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(ip_input.o)` (inferred): the IPv4 input path, 21 routines in a 34468-byte member.
  `ip_input` (2740 bytes) is the entry for arriving packets, `ip_dooptions` (1320 bytes) handles IP options, `ip_forward`
  (1316 bytes) forwards packets, and `ip_reass` (1176 bytes) and `ip_reass_strict` (1452 bytes) reassemble fragments. It
  reports errors through `icmp_error` and sends forwarded packets with `ip_output`.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(ip_output.o)` (inferred): IPv4 output and multicast options, nine routines in a
  32260-byte member. `ip_setmoptions` (1524 bytes) and `ip_getmoptions` (460 bytes) set and read multicast options,
  `ip_ctloutput` (1244 bytes) is the socket option entry, `ip_pcbopts` (448 bytes) and `ip_insertoptions` (428 bytes)
  build option lists, and `ip_optcopy` (296 bytes) copies them. It joins and leaves groups with `in_addmulti2` and
  `in_delmulti`.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(raw_ip.o)` (inferred): the raw IP protocol, three routines in an 11188-byte member.
  `rip_output` (516 bytes) sends a raw packet and `rip_ctloutput` (736 bytes) handles its options. The member imports the
  multicast routing entries `ip_mrouter_set` and `ip_mrouter_get`, the RSVP virtual interface hooks `ip_rsvp_vif_init` and
  `ip_rsvp_vif_done`, and it hands inbound packets to `raw_input`.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(tcp_debug.o)` (inferred): the TCP trace support, one routine, `tcp_trace`, in an
  11076-byte member. The member also carries a 48000-byte common block `tcp_debug` (0xbb80 bytes) and the data tables
  `tcpstates`, `tcptimers` and `tanames`, which hold names for the TCP states, timers and actions. It imports `bzero`,
  `iptime` and `printf`, and drives no chip.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(tcp_input.o)` (inferred): the inbound TCP segment code, 13 routines in a 43940-byte
  member. `tcp_input_private` (10032 bytes) is the largest routine, `tcp_input` (1160 bytes) is the segment entry,
  `tcp_mss` (1556 bytes) sets the segment size, and `tcp_dooptions` (820 bytes) parses the TCP options. The deferral pair
  `tcp_defer_segment` (504 bytes) and `tcp_process_deferred` (264 bytes) queue segments and drain the queue. It imports
  the selective-acknowledgement updates `sack_rcvupdate` and `sack_sndacked` and the socket wake-ups `sowakeup` and
  `soisconnected`.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(tcp_output.o)` (inferred): the TCP transmit side, two routines in a 16068-byte
  member: `tcp_setpersist` (180 bytes) arms the persist timer, and `tcp_output` (5216 bytes) is the send routine. It
  passes segments to `ip_output` and `tcp6_output`, and it reads the segment limit `tcp_max_tso_len` and the default
  segment size `tcp_mssdflt`.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(tcp_subr.o)` (inferred): TCP support routines, 29 routines in a 30324-byte member.
  `tcp_close` (1168 bytes) tears a connection down, `tcp_respond` (876 bytes) sends a reply segment, `tcp_template`
  (608 bytes) builds the header template, and `sack_sndupdate` (676 bytes) and `sack_rcvupdate` (508 bytes) keep the
  selective-acknowledgement state. The member calls the MD5 routines `_BSD_MD5Init`, `_BSD_MD5Update` and
  `_BSD_MD5Final` with the two words `tcpiss_md5_secret_hi` and `tcpiss_md5_secret_lo`, which points to a keyed hash for
  the initial sequence numbers.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(tcp_timer.o)` (inferred): TCP timers, five routines in a 16212-byte member.
  `tcp_timers` (1392 bytes) runs a connection's timers, `tcp_slowtimo` (884 bytes) runs the slow timer over the
  connection list, `tcp_zaptw` (684 bytes) releases connections in the TIME_WAIT state, and `tcp_canceltimers` (36 bytes)
  clears them. It reads the keep-alive and persist settings `tcp_keepidle`, `tcp_keepintvl` and `tcp_maxpersistidle`.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(tcp_usrreq.o)` (inferred): the TCP request dispatch, five routines in a 15716-byte
  member. `tcp_ctloutput` (624 bytes) handles socket options, `tcp_usrclosed` (380 bytes) closes the send side, and
  `tcp_attach` (180 bytes) and `tcp_disconnect` (180 bytes) start and end a connection. The dispatch routine `tcp_usrreq`
  (1860 bytes) is the largest. It imports the protocol control block calls `in_pcballoc`, `in_pcbbind`,
  `in_pcbconnect` and `in_pcblisten`, and `tcp_newtcpcb`, which creates the connection state.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(udp_usrreq.o)` (inferred): UDP, eight routines in a 23604-byte member. `udp_input`
  (2724 bytes) takes inbound datagrams, `udp_usrreq` (2088 bytes) is the request dispatch, `udp_output` (1296 bytes)
  transmits, and `udp_ctlinput` (236 bytes) handles control messages. It hands NFS datagrams to `nfs_input`, and its
  imports include the IPv6 output `udp6_output` and the connection calls `in_pcbconnect` and `in_pcbdetach`.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(rsvp_input.o)` (inferred): the RSVP receive path, two routines in an 8836-byte
  member. `rsvp_input` (620 bytes) takes an RSVP packet from the raw IP layer through `rip_input` and queues it with
  `sbappendaddr` and `sowakeup`. The second routine, `socket_send`, is 176 bytes. The member holds a
  5632-byte table `viftable`, which the virtual interface lookups use.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(offload.o)` (inferred): fragment vectors for transmit offload, ten routines in a
  14804-byte member. `build_frag_vec` (1664 bytes) is the largest, `frag_vec_coalesce_long_chain` (344 bytes) merges a long
  buffer chain, `udp_to_frag_vec_cksum` (300 bytes) builds a UDP vector with its checksum, and `frgvec_payload_map` (236
  bytes) and `frgvec_add_linkhdrs` (212 bytes) map the payload and add the link headers. Its imports `in_cksum` and
  `in_cksum_sub` compute the checksums.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(bsdinit.o)` (inferred): network start-up, five routines in an 8692-byte member.
  It calls the initialisers `arp_init`, `domaininit`, `ifinit`, `in_init`, `loattach`, `netisr_init` and `sockd_init`,
  and it sets up the socket zone with `kmem_zone_init`. `sethostid` (116 bytes) and `gethostid` (72 bytes) read and set
  the host identity, and the short `phost_gethostid` (12 bytes) and `phost_sethostid` (8 bytes) sit beside them.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(uipc_domain.o)` (inferred): the protocol domain table, 12 routines in a 13300-byte
  member. `pffindproto` (304 bytes) searches a domain's protocol switch, `domain_add` (264 bytes) registers a domain, and
  `domain_drain` (232 bytes) drains the domains through `mbdrain` and `mbuf_reclaim_needed`. `pfctlinput` (172 bytes),
  `pfctlinput2` (216 bytes) and `ifdown_pfctlinput` (184 bytes) send control notifications to the protocols. The member
  names the domains `inetdomain`, `inet6domain`, `rawdomain`, `routedomain`, `atmarpdomain` and `stpdomain`, and it calls
  `uds_add` to add the local domain.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(uipc_socket.o)` (inferred): the generic socket layer, 21 routines in a 31732-byte
  member. `soreceive` (3040 bytes) and `sosend` (1808 bytes) move data, `soclose` (976 bytes) closes, `socreate` (768
  bytes) creates a socket, and `sogetopt` (852 bytes) and `sosetopt` (840 bytes) read and set options. Data moves through
  `uiomove`, the STREAMS variants `st_soreceive` and `st_sosend` are imported beside them, and waiters sleep on `sv_wait_sig`.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(uipc_socket2.o)` (inferred): socket buffers, 27 routines in a 28660-byte member.
  `sbappendaddr` (2100 bytes) queues an address-tagged record, `sbappendrights` (1460 bytes) queues one that carries access
  rights, `sbappend` (1008 bytes) appends data, `sbcompress` (504 bytes) packs small buffers, and `sbdrop` (344 bytes)
  removes data. `sonewconn` (908 bytes) creates the connection socket for a listener. The member sleeps and wakes with
  the `sv_` routines and reports readiness through `pollwakeup`.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(uipc_syscalls.o)` (inferred): the socket system calls, 33 routines in a 26804-byte
  member. `recvit` (1132 bytes) and `sendit` (636 bytes) carry the receive and send calls, and `xpg4_recvmsg` and
  `xpg5_recvmsg` (464 bytes each) are the receive variants for the XPG4 and XPG5 levels. `irix5_to_cmsghdr` and
  `cmsghdr_to_irix5` (352 bytes each) convert control headers to and from the IRIX 5 layout, and `irix5_to_iovec` converts
  the I/O vector. Descriptors come from `getf`, and user data moves with `copyin` and `copyout`. The member imports the
  audit calls `sat_bsdipc_create` and `sat_bsdipc_addr` and the audit switch `sat_enabled`.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(uipc_socket1.o)` (inferred): the socket file operations, nine routines in a
  17220-byte member. `soioctl` (952 bytes) passes interface and routing requests to `ifioctl` and `rtioctl`,
  `uipc_connect` (432 bytes) and `sopoll` (428 bytes) connect and poll, and `uipc_getpeername`, `uipc_getsockname` and
  `uipc_setfl1` (368, 252 and 192 bytes) read addresses and set file flags. The member imports the label checks
  `sesmgr_connect` and `sesmgr_accept`, and the routing privilege test `check_rtioctl_priv`.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(hashing.o)` (inferred): a generic hash table, 14 routines in a 14740-byte member.
  `hash_enum` (304 bytes), `hash_enum_getnext` (332 bytes) and `hash_enum_bestmatch` (340 bytes) walk the table, and
  `hash_lookup_refcnt` and `hash_remove_refcnt` (308 bytes each) take and drop references on entries. The table is guarded
  by the multi-reader lock, through `mrupdatef`, `mrunlock`, `mraccessf` and `mraccunlock`.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(bsd_icrash.o)` (inferred): the network part of the crash-dump support, one routine,
  `bsd_icrash`, in a 76868-byte member. Its imports are all data symbols: the network tables `rawcb`, `tcb`, `udb`, `unixsw`,
  `rtstat`, `rt_tables`, `ifnet` and `stpcb_head`, and the memory constants `kernel_magic`, `_physmem_start` and
  `str_page_max`. The object calls no routine.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(vsocket.o)` (inferred): socket objects behind a file, six routines in a 9284-byte
  member. `vsocreate_internal` (208 bytes) and `vsocket_alloc` (128 bytes) create one, `vsocket_hold` (68 bytes) and
  `vsocket_release` (148 bytes) count references, and `vsocket_free` (64 bytes) frees it. It builds the behaviour chain
  with `bhv_head_init` and `bhv_insert_initial`, and it allocates from the zone `kmem_zone_alloc`.
- `IP30/usr/cpu/sysgen/IP30boot/bsd.a(lsock.o)` (inferred): the local (UNIX-domain) socket file operations, two routines in
  an 8548-byte member: `lclose` (272 bytes) closes the file. The member's imports are the `uipc_` file operations
  (`uipc_accept`, `uipc_connect`, `uipc_fcntl1`, `uipc_getattr1`, `uipc_getpeername`, `uipc_getsockname`, `uipc_setfl1`)
  and the socket calls they reach, `sobind`, `soconnect2`, `solisten`, `soreceive`, `sosend` and `soshutdown`. It also
  imports `fs_pathconf`, the path-configuration query, and `vsocket_release`.

## IP32 build: network, STREAMS and cluster objects (scope rule 2)

The IP32 kernel carries the network members of the IP27 and IP35 builds in its own `bsd.a` archive. Each member is
byte-identical to the `socket.a` member of the same name, so each row is written once under `bsd.a`, the path the table
uses. The sizes differ from the other builds: `bsd.a(if.o)` is 38468 bytes here, against 49380 bytes in the IP27 build and
49300 in the IP35 build. The members are n32 objects, and the routine tables and imports below come from their n32 symbol
tables. Labels are inferred, from the symbol table and the undefined imports. No routine body was read in full.

- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(if.o)` (inferred): the generic network interface layer, 45 routines in a 38468-byte
  member. `ifioctl` (2656 bytes) is the largest, and `if_detach` (772 bytes) and `if_create_linkaddr` (684 bytes) keep the
  interface list and the link-level addresses. It imports the hardware-graph calls `hwgraph_path_add`, `hwgraph_edge_add`
  and `hwgraph_traverse`, and the routing calls `rtrequest`, `rt_ifmsg` and `rt_ifannouncemsg`. No chip is driven directly.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(if_loop.o)` (inferred): the software loopback interface, three routines in a 6564-byte
  member. `looutput` (756 bytes) sends a packet back into `network_input`, `loioctl` (140 bytes) configures the interface,
  and `loattach` registers it with `if_attach`. It moves mbufs with `m_get` and `m_datacopy` and drives no hardware.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(multi.o)` (inferred): the link-layer multicast address list, nine routines in a 6884-byte
  member. `mfdel` (588 bytes) and `mfadd` (360 bytes) change the list, `mflookup` (184 bytes) searches it, and the member
  takes its storage from `kern_malloc` and returns it with `kern_free`. It touches no chip.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(netisr.o)` (inferred): the network software interrupt threads, 15 routines in a
  13108-byte member. `netisr_init` (344 bytes) starts the threads through `xthread_setup` and `xthread_set_func`,
  `network_input` (296 bytes) queues an inbound packet, and `netproc` and `sockd` are the thread bodies. It reads the
  thread settings `netthread_pri` and `netthread_qmax` and calls `maxcpus`, and calls no chip routine.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(raw.o)` (inferred): the raw link-level socket, 21 routines in a 20420-byte member.
  `rawioctl` (2088 bytes) is the control entry, `snoop_input2` (1228 bytes) feeds the packet-capture path, and `rawopen`
  (552 bytes), `rawclose` (452 bytes) and `drain_input` (348 bytes) serve the socket. It imports `bitswapcopy` from the
  bit-order copy routine and `microtime` for timestamps, and drives no chip.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(raw_cb.o)` (inferred): the control-block list for raw sockets, eight routines in an
  8212-byte member. `raw_pcbpurgeif` (300 bytes) drops the blocks tied to a removed interface, `raw_bind` (276 bytes) binds
  one, and `rawcb_free` (240 bytes) releases it. It links blocks with `_insque` and `_remque`, and imports the multicast and
  RSVP teardown calls `ip_mrouter_done`, `ip_rsvp_force_done` and `ip_freemoptions`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(raw_proto.o)` (inferred): the protocol switch entry for the raw domain. The member has
  no routine rows. Its four imports are the raw protocol entry points: `raw_init`, `raw_usrreq` and `raw_ctlinput` are
  defined in `bsd.a(raw_usrreq.o)`, and `raw_output` is defined in `bsd.a(raw.o)`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(raw_usrreq.o)` (inferred): the request dispatch for raw sockets, five routines in a
  10004-byte member. `raw_usrreq` (908 bytes) switches on the request, `raw_protocol_input` (812 bytes) receives packets, and
  `raw_input` (224 bytes) and `raw_ctlinput` (8 bytes) deliver packets and control messages. It imports the socket buffer
  calls `sbappendaddr` and `sowakeup` and the raw block calls `raw_attach`, `raw_bind` and `raw_disconnect`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(radix.o)` (inferred): the radix tree that holds routes and netmasks, 19 routines in a
  19476-byte member. `rn_delete` (1344 bytes), `rn_addroute` (1068 bytes) and `rn_addmask` (904 bytes) change the tree,
  `rn_match` (848 bytes) does the longest-prefix lookup, and `rn_insert` (492 bytes) places a leaf. It allocates nodes with
  `kmem_alloc`, frees them with `kmem_free`, and imports `m_rtinc` and `m_rtdec`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(route.o)` (inferred): the routing table code, 20 routines in a 20276-byte member.
  `rtrequest1` (1084 bytes) adds, changes and deletes routes, `rtioctl` (952 bytes) is the control entry, `rtinit` (828
  bytes) sets up interface routes, and `rtalloc1` (772 bytes) finds one. `rtredirect` (728 bytes) handles redirects. It
  imports the address lookups `ifa_ifwithaddr`, `ifa_ifwithnet` and `ifaof_ifpforaddr`, and `sysctl_rtable` for the
  sysctl interface. No chip is driven.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(rtsock.o)` (inferred): the routing socket, which sends route changes to user
  programs. Sixteen routines in a 23316-byte member: `route_output` (2404 bytes) takes route requests and calls
  `rtrequest1`, `sysctl_iflist` (1192 bytes) reports the interface list, and `rt_msg2` (644 bytes) and `rt_newaddrmsg`
  (632 bytes) build the replies. It imports `raw_attach`, `raw_init`, `raw_input` and `raw_usrreq` from the raw socket
  code and `rt_setgate` for gateway addresses.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(slcompress.o)` (inferred): Van Jacobson TCP and IP header compression for serial
  links, four routines in a 9844-byte member. `vj_compress` (2456 bytes) and `vj_uncompress` (1312 bytes) do the work,
  `vj_uncomp_init` (264 bytes) sets up the decompressor state, and `vj_comp_init` sets up the compressor. Its state comes
  from `kern_malloc` and goes back through `kern_free`. It drives no chip.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(compat.o)` (inferred): a one-routine compatibility member, `schednetisr`, in a
  3476-byte object. It imports `network_input` and `m_freem` and brackets its work with the priority-level calls `splhi`
  and `splx`, and it drives no chip.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(rsvp.o)` (inferred): RSVP resource reservation, 39 routines in a 27268-byte member.
  `ps_init` (860 bytes) and `ps_output` (708 bytes) run the packet scheduler, `ps_send_down` (844 bytes) passes packets to
  the interface, `ps_tick_maint` (604 bytes) maintains its timers, and `rsvp_addflow` (488 bytes) adds a reserved flow. It
  calls the packet queues in `bsd.a(rsvp_qo.o)` through the `psqo_*` imports, and reads the settings `ps_enabled`,
  `ps_num_batch_pkts` and `ps_rsvp_bandwidth`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(rsvp_qo.o)` (inferred): the packet queues under RSVP, five routines in a 5460-byte
  member. `psqo_enq_pkt` (324 bytes) and `psqo_get_next_pkt` (372 bytes) add and take packets, `psqo_alloc_queue` (136
  bytes) and `psqo_free_queue` (124 bytes) manage the queues, and `psqo_init` sets up the member. Its storage comes from
  `kmem_zalloc` and `kmem_free`, and it guards the queues with `init_spinlock`, `splhi` and `splx`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(if_is.o)` (inferred): an interface-striping driver, 41 routines in a 38692-byte
  member. `is_output` (1556 bytes), `is_reorder_drain` (1356 bytes) and `is_output_bottom` (1172 bytes) send and drain
  packets, `is_input_reorder_entry` (784 bytes) puts input back in order, and `is_add_link` (668 bytes) adds a link to a
  stripe. It attaches to the interface list with `if_attach` and `if_detach`, starts its threads with `xthread_setup` and
  `xthread_set_func`, and reads the thread priorities `is_outq_thread_priority` and `is_reorder_thread_priority`. It
  calls `ip_to_stripe_vec` and drives no chip directly.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(igmp.o)` (inferred): IGMP group membership, 14 routines in a 14676-byte member.
  `igmp_input` (1368 bytes) handles membership reports, `igmp_sendpkt` (396 bytes) sends them, and the
  `igmp_update_host_*` routines keep the host's group state, which the member reaches through `hash_lookup` and
  `hash_enum`. It starts the multicast router with `ip_mroute_init` and `ip_mroute_slowtimo`, and sends with `ip_output`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(if_ether.o)` (inferred): ARP, 27 routines in a 28996-byte member. `in_arpinput`
  (1592 bytes) and `arpresolve` (1564 bytes) answer and resolve address requests, `arp_rtrequest` (1032 bytes) manages
  the ARP routes, `arpioctl` (1012 bytes) is the control entry, and `arptimer` (872 bytes) ages entries. It calls the
  routing tree through `rtalloc1`, `rtrequest` and `rtrequest_promote`, and sets its timer with `dtimeout`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(in.o)` (inferred): IPv4 interface addressing, 73 routines in a 42388-byte member.
  `in_control` (3524 bytes) is the address ioctl, `in_ifinit` (988 bytes) sets an interface address, and `inet_ntop` (876
  bytes) and `inet_addr` (704 bytes) convert addresses to and from text. It imports the tunnel attach `gifattach`, the
  tunnel switches `config_tunnel_enable` and `auto_tunnel_enable`, the IPv6 start-up `in6_init`, and the group calls
  `igmp_joingroup` and `igmp_leavegroup`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(in_pcb.o)` (inferred): the protocol control blocks for IPv4 sockets, 38 routines in a
  38980-byte member. `in_pcblookupx` (3560 bytes) finds the block for an arriving packet, `in_pcbnotify` (1376 bytes)
  passes an error to the blocks it matches, and `udp_full_assign` (1264 bytes) and `tcp_full_assign` (1060 bytes) set the
  full endpoint. It draws ports with `read_random_real` and `inpcb_randomize_ports`, and works on the `tcb` and `udb` tables.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(in_proto.o)` (inferred): the IPv4 protocol switch, a member with no routine rows.
  Its 32 imports are the entry points of the IPv4 protocols: `tcp_input`, `udp_input`, `icmp_input`, `igmp_input` and
  `rsvp_input` for receive, their control hooks, and the timer and drain hooks `tcp_slowtimo`, `tcp_fasttimo`, `ip_drain`
  and `igmp_init`. It imports `rn_inithead`, the radix tree head set-up, and the software interface entry points `swinit`,
  `swinput` and `swoutput`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(ip_icmp.o)` (inferred): ICMP, nine routines in a 13620-byte member. `icmp_input`
  (1536 bytes) handles inbound messages, `icmp_reflect` (928 bytes) builds replies, `icmp_send` (236 bytes) sends errors,
  and `iptime` (100 bytes) returns the time stamp for timestamp replies. It takes its settings from
  `icmp_respond_to_timestamp`, `icmp_respond_to_address_mask` and `icmp_dropredirects`, calls `rtredirect` for redirects,
  and sends with `ip_output`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(ip_input.o)` (inferred): IPv4 input, 20 routines in a 27860-byte member. `ip_input`
  (2764 bytes) is the receive entry, `ip_reass_strict` (1548 bytes) and `ip_reass` (1124 bytes) reassemble fragments, with
  the strict variant chosen by `ipv4_strict_reassembly`, `ip_forward` (1412 bytes) forwards packets, and `ip_dooptions`
  (1316 bytes) handles IP options. It reads `ipforwarding`, `ipsendredirects` and `ipv4_frag_timeout`, and reports errors
  through `icmp_error`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(ip_output.o)` (inferred): IPv4 output and options, nine routines in a 25204-byte
  member. `ip_setmoptions` (1532 bytes) and `ip_getmoptions` (468 bytes) set and read the multicast options, `ip_ctloutput`
  (1224 bytes) is the socket option entry, and `ip_pcbopts` (440 bytes) and `ip_insertoptions` (384 bytes) hold the option
  list and insert it into an outgoing header. It joins and leaves groups with `in_addmulti2` and `in_delmulti`, passes
  multicast packets to `ip_mforward`, and loops packets back through `looutput`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(raw_ip.o)` (inferred): raw sockets on the IPv4 protocol, three routines in an
  8404-byte member. `rip_output` (528 bytes) sends a raw packet through `ip_output`, `rip_ctloutput` (732 bytes) is the
  option entry and passes the multicast router and RSVP options to `ip_mrouter_set`, `ip_mrouter_get`, `ip_rsvp_vif_init`
  and `ip_rsvp_vif_done`, and `rip_input` receives packets for the raw socket through `raw_input`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(tcp_debug.o)` (inferred): TCP trace support, one routine, `tcp_trace`, in an 8612-byte
  member. It imports `printf` and `iptime`, so it prints trace lines with a time stamp. The routine is 1192 bytes.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(tcp_input.o)` (inferred): TCP segment input, 13 routines in a 36612-byte member.
  `tcp_input_private` (9992 bytes) is the largest. `tcp_input` (1172 bytes) is the entry, `tcp_dooptions` (820 bytes)
  parses the options, `tcp_mss` (1440 bytes) sets the segment size, and `tcp_defer_segment` (480 bytes) holds segments
  back. It calls the SACK routines `sack_rcvupdate`, `sack_rcvacked` and `sack_sndlist`, wakes sockets with `sowakeup`,
  and sends replies with `tcp_output`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(tcp_output.o)` (inferred): TCP output, two routines in a 14036-byte member.
  `tcp_output` (5464 bytes) is the send routine. `tcp_setpersist` (188 bytes) arms the persist
  timer. It builds segments with `m_copy` and `m_datacopy`, sends through `ip_output` for IPv4 and `tcp6_output` for IPv6,
  and reads the settings `tcp_sack`, `tcp_timestamps` and `tcp_mss`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(tcp_subr.o)` (inferred): TCP support routines, 29 routines in a 24356-byte member.
  `tcp_close` (1100 bytes) tears a connection down, `tcp_respond` (820 bytes) sends a reply segment, `tcp_msgsize` (744
  bytes) sizes a segment, `sack_sndupdate` (660 bytes) updates the SACK scoreboard, and `tcp_template` (608 bytes) builds
  the header template. The MD5 calls `_BSD_MD5Init`, `_BSD_MD5Update` and `_BSD_MD5Final` take the keys
  `tcpiss_md5_secret_hi` and `tcpiss_md5_secret_lo`, which points to a digest of the initial sequence number. It allocates
  from the zone `tcp_pcb_cache` through `kmem_zone_alloc`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(tcp_timer.o)` (inferred): TCP timers, five routines in a 13060-byte member.
  `tcp_timers` (1440 bytes) runs the per-connection timers, `tcp_slowtimo` (896 bytes) walks the connection list on the
  slow clock, `tcp_zaptw` (712 bytes) reaps connection blocks chosen by `tcp_zaptw_secs`, and `tcp_canceltimers` (36
  bytes) clears them. It reads `tcp_keepidle`, `tcp_keepintvl` and `tcp_maxpersistidle`, and calls `tcp_close`, `tcp_drop`
  and `tcp_respond`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(tcp_usrreq.o)` (inferred): the user request entry for TCP sockets, five routines in a
  12436-byte member. `tcp_usrreq` is the request switch, `tcp_ctloutput` (624 bytes) handles socket options,
  `tcp_usrclosed` (380 bytes) handles a close from the user side, and `tcp_attach` (184 bytes) and `tcp_disconnect`
  (180 bytes) create and tear down a connection. It creates protocol blocks with `in_pcballoc`, binds and connects them
  with `in_pcbbind`, `in_pcbconnect` and `tcp_pcbconnect`, and sets the socket buffer sizes from `tcp_sendspace` and
  `tcp_recvspace`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(udp_usrreq.o)` (inferred): UDP, eight routines in a 19332-byte member. `udp_input`
  (2824 bytes) receives datagrams, `udp_usrreq` (2092 bytes) is the request switch, `udp_output` (1328 bytes) builds and
  sends them through `ip_output` and `udp6_output`, `udp_ctlinput` (252 bytes) passes ICMP errors to the sockets, and
  `udp_saveopt` (148 bytes) keeps the socket options. `udp_input` also hands datagrams to `nfs_input` and `is_input`,
  which the member imports by name.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(rsvp_input.o)` (inferred): RSVP message input for IPv4, two routines in a 6596-byte
  member. `rsvp_input` (592 bytes) takes an RSVP message and hands it to the RSVP daemon's socket, through `ip_rsvpd`,
  `sbappendaddr` and `sowakeup`, and passes a copy to the raw path through `rip_input`. The second routine, `socket_send`,
  is 176 bytes.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(offload.o)` (inferred): fragment-vector builders for transmit offload, six routines in
  a 4804-byte member. `frgvec_add_linkhdrs` (212 bytes) is the largest, and `ip_to_frag_vec`, `tcp_to_frag_vec`,
  `udp_to_frag_vec_cksum` and `ip_to_stripe_vec` build the vectors for the IP, TCP, UDP and stripe paths. `tcp_max_tso_len`
  (12 bytes) reports the largest TCP segment the offload path takes. The member copies header bytes with `bcopy` and
  frees mbufs with `m_freem`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(bsdinit.o)` (inferred): network start-up and the host identity, five routines in a
  6356-byte member. `bsd_init` calls the start-up routines the member imports: `domaininit`, `ifinit`, `arp_init`,
  `in_init`, `loattach`, `netisr_init`, `sockd_init` and `tpisockd_init`, and `kmem_zone_init` for the socket zone.
  `sethostid` (116 bytes) and `gethostid` (72 bytes) set and read the host ID, and `phost_sethostid` and
  `phost_gethostid` (8 and 12 bytes) are its short accessors. The member also imports `sat_hostid_set`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(uipc_domain.o)` (inferred): the protocol domain table, 12 routines in a 9844-byte
  member. `pffindproto` (308 bytes) looks up a protocol, `domain_add` (272 bytes) and `domain_drain` (232 bytes) manage
  the domain list, and `pfctlinput2` (216 bytes) and `ifdown_pfctlinput` (184 bytes) pass control messages to the
  protocols. It refers to the domains `inetdomain`, `inet6domain`, `rawdomain`, `routedomain` and `atmarpdomain`, and calls
  `mbdrain` when `mbuf_reclaim_needed` is set.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(uipc_socket.o)` (inferred): the socket layer's send and receive core, 21 routines in a
  26404-byte member. `soreceive` (2888 bytes) and `sosend` (1780 bytes) move data to and from user buffers with `uiomove`,
  `soclose` (976 bytes) closes a socket, and `sogetopt` (852 bytes) and `sosetopt` (840 bytes) handle the options. It waits
  for buffer space with `sv_wait_sig` and `sv_timedwait_sig`, wakes poll waiters with `pollwakeup`, and looks up protocols
  with `pffindproto` and `pffindtype`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(uipc_socket2.o)` (inferred): socket buffers and the connection queue, 27 routines in a
  22948-byte member. `sbappendaddr` (2052 bytes) queues a datagram with its address, `sbappendrights` (1420 bytes) queues
  one with access rights, `sbappend` (984 bytes) appends data, and `sbcompress` (504 bytes) merges mbufs. `sonewconn` (900
  bytes) makes a new socket for a listening one, taking its storage from `socket_zone` through `kmem_zone_zalloc`. It wakes
  waiters with `sv_broadcast` and `pollwakeup`, and reports a failed assertion through `assfail`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(uipc_syscalls.o)` (inferred): the socket system calls, 28 routines in a 17748-byte
  member. `recvit` (1024 bytes) and `sendit` (636 bytes) do the receive and send calls for the user, `xpg4_recvmsg` and
  `xpg5_recvmsg` (312 bytes each) are the message-receive variants, and `getsockopt` (276 bytes) reads an option. It copies
  arguments with `copyin` and `copyout`, takes descriptors with `getf`, and allocates files through `vfile_alloc` and
  `vfile_ready`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(uipc_socket1.o)` (inferred): socket ioctls, connect and address calls, nine routines in a
  13572-byte member. `soioctl` (952 bytes) handles socket ioctls, passing interface requests to `ifioctl` and routing
  requests to `rtioctl`. `uipc_connect` (432 bytes) starts a connection, `sopoll` (380 bytes) reports readiness, and
  `uipc_getpeername` (368 bytes) and `uipc_getsockname` (252 bytes) return addresses. It imports `check_rtioctl_priv` for
  the routing requests.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(bitswap.o)` (inferred): the bit-order copy, one routine, `bitswapcopy`, in a 2804-byte
  member. It imports nothing. `bsd.a(raw.o)` imports `bitswapcopy` for its raw packet copy.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(bsd_icrash.o)` (inferred): a crash-analysis extension of the network stack, one
  routine, `bsd_icrash`, in a 62612-byte member. Its name ends in `_icrash`, as do `cachefs_icrash.o` and
  `autofs_icrash.o` in the same build, and its 23 imports are the tables it reads: the connection lists `tcb` and `udb`, the
  raw block list `rawcb`, the routing tables `rt_tables`, the interface list `ifnet`, the hash tables
  `hashtable_inaddr` and `hashtable_in6addr`, and the stream and page counters `str_page_cur`, `str_page_max` and
  `str_min_pages`. It drives no chip.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(ether.o)` (inferred): the Ethernet interface layer, 16 routines in a 16916-byte
  member. `ether_input` (1108 bytes) takes a received frame, `ether_output` (1000 bytes) sends one, `ether_ioctl` (1028
  bytes) is the control entry, and `ether_start` (224 bytes) starts the transmit path. The member imports `arpresolve` and
  `ndp6_resolve` for destination addresses, keeps the multicast list with `mfadd`, `mfdel` and `mfethermatch`, passes
  frames to packet capture through `snoop_input` and `snoop_input2`, and registers the interface with `if_attach`. No chip
  is driven here; the driver below it is a separate object.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(in_cksum.o)` (inferred): the Internet checksum entry, one routine, `in_cksum`, in a
  3540-byte member. It calls `in_cksum_sub` to compute the sum and reports a fault through `panic`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(lance.o)` (inferred): the glue for the LANCE Ethernet driver, three routines in a
  4772-byte member: `lance_init`, `lance_ioctl` (452 bytes) and `laf_hash` (128 bytes). The member's only import,
  `mfhasvalue`, tests the multicast list, and `laf_hash` computes a hash of a multicast address for the driver's filter.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(mclance.o)` (inferred): the multicast address glue for the same driver, three routines
  in a 3700-byte member. `AddMulti` (196 bytes) and `DeleteMulti` (152 bytes) add and remove a multicast address through
  `mfadd` and `mfdel`, and `CalcIndex` (152 bytes) gives the filter index. The member also
  imports `mfhasvalue` and `mfmatch`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(remque.o)` (inferred): the queue primitives, two routines, `_insque` and `_remque`, in a
  2948-byte member. `_remque` (28 bytes) unlinks an entry from a doubly linked list and `_insque` links one in. The member
  imports nothing, and the protocol control-block members `bsd.a(in_pcb.o)` and `bsd.a(raw_cb.o)` import both names.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(hashing.o)` (inferred): the generic hash table the protocols share, 14 routines in an
  11268-byte member. `hash_enum_bestmatch` (328 bytes) and `hash_enum_getnext` (320 bytes) walk the table,
  `hash_remove_refcnt` (304 bytes) and `hash_lookup_refcnt` (292 bytes) find and drop counted entries, and
  `hash_lookup_remove` (292 bytes) finds and unlinks one. It guards the table with the multi-reader lock calls
  `mrlock_init`, `mraccessf`, `mrupdatef` and `mrunlock`, and links entries with `_insque` and `_remque`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(md5.o)` (inferred): the MD5 digest, six routines in an 8628-byte member. `_BSD_MD5Init`,
  `_BSD_MD5Update` (280 bytes) and `_BSD_MD5Final` (156 bytes) are the digest entry points, `MD5Transform` (3340 bytes) is
  the block transform, and `Encode` and `Decode` (84 bytes each) convert between bytes and words. It imports `bcopy` and
  `bzero`. `bsd.a(tcp_subr.o)` imports the three digest entry points.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(ppsratecheck.o)` (inferred): the packets-per-second limit check, one routine,
  `ppsratecheck`, in a 3044-byte member. It reads the clock through `time` to measure the interval it limits over.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(vsocket.o)` (inferred): the virtual socket objects that wrap a socket, six routines in a
  6884-byte member. `vsocreate_internal` (212 bytes) creates one, `vsocket_alloc` (128 bytes) takes it from its zone,
  `vsocket_release` (152 bytes) and `vsocket_hold` (68 bytes) count its references, and `vsocket_free` (64 bytes) returns
  it. It sets up its behaviour head with `bhv_head_init` and `bhv_insert_initial`, and its zone with `kmem_zone_init`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(lsock.o)` (inferred): the local socket file operations, two routines in a 6116-byte
  member: `lcreate` (116 bytes) and `lclose` (272 bytes). Its 28 imports are socket calls, `socreate`,
  `sosend`, `soreceive`, `soioctl`, `sopoll` and the `uipc_*` entry points, so it forwards file operations to the socket
  layer. It binds its behaviour through `bhv_insert_initial`.
- `IP32/usr/cpu/sysgen/IP32boot/bsd.a(vsock_lp.o)` (inferred): one routine, `vsock_hinit`, in a 2164-byte member that
  imports nothing. `bsd.a(vsocket.o)` imports the same name, so the member supplies the routine that the virtual socket code
  calls.

The IPv6 stack of this build is in its own `ipv6.a` archive, with no byte-identical copy in `socket.a`. Its members are n32 objects, and labels are inferred from the symbol table and undefined imports. No routine body was read in full.

- `IP32/usr/cpu/sysgen/IP32boot/ipv6.a(if_gif.o)` (inferred): the generic tunnel interface for IPv4 and IPv6 encapsulation,
  five routines in a 10468-byte member. `gif_ioctl` (1736 bytes) is the control entry, `gif_encapcheck` (368 bytes) checks
  an incoming tunnel packet, `gif_output` (336 bytes) and `gif_input` (304 bytes) carry packets, and `gifattach` attaches
  the interface. It imports `gif_encapcheck4`, `gif_encapcheck6`, `in_gif_output` and `in6_gif_output`, and registers the
  interface with `if_attach`. No chip is driven.
- `IP32/usr/cpu/sysgen/IP32boot/ipv6.a(dest6.o)` (inferred): the IPv6 destination options header, one routine, `dest6_input`
  (496 bytes), in a 4132-byte member. It imports `ip6_unknown_opt` for options it does not know, and
  `m_pullup` and `m_freem` for the header mbuf.
- `IP32/usr/cpu/sysgen/IP32boot/ipv6.a(frag6.o)` (inferred): IPv6 fragment reassembly, nine routines in a 9860-byte member.
  `frag6_input` (1940 bytes) takes a fragment, `frag6_freef` (208 bytes) frees a reassembly queue, `frag6_enq` (28 bytes)
  queues a fragment, and `frag6_slowtimo` (228 bytes) and `frag6_drain` (152 bytes) age and reclaim queues. It reports
  errors through `icmp6_error` and holds its queues under `init_mutex`, `mutex_lock` and `mutex_unlock`.
- `IP32/usr/cpu/sysgen/IP32boot/ipv6.a(if_ndp6.o)` (inferred): IPv6 neighbour discovery, 23 routines in a 37844-byte member.
  `ndp6_rtrequest` (1588 bytes) manages neighbour routes, `ndsol6_input` (1576 bytes) and `ndadv6_input` (1552 bytes)
  answer solicitations and advertisements, `redirect6_input` (1248 bytes) handles redirects, and `ndsol6_output` (1220
  bytes) sends solicitations. It finds neighbour entries with `hash_lookup` and `hash_enum`, resolves routes with
  `rtalloc1`, and sends replies with `ip6_output`.
- `IP32/usr/cpu/sysgen/IP32boot/ipv6.a(if_sit6.o)` (inferred): the IPv6-in-IPv4 tunnel interface (`sit`), six routines in an
  11012-byte member. `sit_rtrequest` (1160 bytes) manages its routes, `sitoutput` (648 bytes) encapsulates a packet,
  `sit_input` (448 bytes) decapsulates one, `sitioctl` (428 bytes) is the control entry, and `sitadd` (304 bytes) adds a
  tunnel. It sends the encapsulated packet with `ip_output` and passes received packets to `network_input`.
- `IP32/usr/cpu/sysgen/IP32boot/ipv6.a(in6.o)` (inferred): IPv6 interface addressing, 27 routines in an 27508-byte member.
  `in6_control` (3700 bytes) is the address ioctl, `in6_ifinit` (624 bytes) sets an interface address, `if_assign_linklocal`
  (504 bytes) assigns a link-local address, and `in6_validaddr` and `in6_addmulti2` (428 bytes each) check and join. It
  joins the all-nodes group through `icmp6_joingroup` and `icmp6_leavegroup`, runs duplicate address detection with
  `ndp6_do_dad`, and uses the tunnel attach `sitattach` and the switch `auto_tunnel_enable`.
- `IP32/usr/cpu/sysgen/IP32boot/ipv6.a(in6_gif.o)` (inferred): the IPv6 side of the generic tunnel, three routines in a
  7252-byte member: `in6_gif_output` (800 bytes), `in6_gif_input` (268 bytes) and `gif_encapcheck6` (612
  bytes). It carries packets to and from `ip6_output` and `gif_input`.
- `IP32/usr/cpu/sysgen/IP32boot/ipv6.a(in6_pcb.o)` (inferred): IPv6 protocol control blocks, eight routines in a 15492-byte
  member. `in6_pcbnotify` (2260 bytes) passes an error to the matching blocks, `in6_pcbconnect` (748 bytes) and
  `in6_pcbrebind` (668 bytes) set the endpoint, and `in6_rtalloc` (492 bytes) and `in6_rthost` (380 bytes) find routes. It
  shares the IPv4 block code through `in_pcbbind`, `in_pcbconnect` and `in_pcblookupx`.
- `IP32/usr/cpu/sysgen/IP32boot/ipv6.a(in6_proto.o)` (inferred): the IPv6 protocol switch, a member with no routine rows. Its
  32 imports are the IPv6 protocol entry points: `tcp6_input`, `udp6_input`, `icmp6_input`, `frag6_input`, `route6_input`,
  `dest6_input`, the IPsec headers `ah6_input` and `esp6_input`, and the raw socket calls `rip6_input` and `rip6_usrreq`.
- `IP32/usr/cpu/sysgen/IP32boot/ipv6.a(ip6_icmp.o)` (inferred): ICMPv6, 15 routines in a 24276-byte member. `icmp6_input`
  (3816 bytes) is the receive entry, `icmp6_error` (940 bytes) reports errors, `icmp6_sendgroup` (732 bytes) and
  `icmp6_reflect` (704 bytes) send group and echo messages, and `icmp6_checktimer_enummatch` (468 bytes) walks the timers.
  It checks the link-local all-nodes and all-routers groups and passes neighbour messages to `ndadv6_input` and
  `ndsol6_input`.
- `IP32/usr/cpu/sysgen/IP32boot/ipv6.a(ip6_input.o)` (inferred): IPv6 input, 23 routines in a 23348-byte member. `ip6_input`
  (1604 bytes) is the receive entry, `ip6_forward` (1100 bytes) forwards packets, `ip6_savecontrol` (844 bytes) keeps
  ancillary data, `ip6_process_hopopts` (724 bytes) handles hop-by-hop options, and `ip6_saveexthdr` (604 bytes) keeps
  extension headers. It walks the routing table with `rn_walktree` and passes packets to `network_input`.
- `IP32/usr/cpu/sysgen/IP32boot/ipv6.a(ip6_mroute.o)` (inferred): the IPv6 multicast router, 20 routines in a 17444-byte
  member. `ip6_mforward` (576 bytes) forwards multicast packets, `user_add_dsif` (480 bytes) and `user_delete_dsif` (400
  bytes) add and remove interface entries for the daemon, and `mfc6_create` (372 bytes) builds a forwarding cache entry. It
  queues to the IPv4 input with `schednetisr` and `ipintrq`, and raises the priority with `splhi`, `splimp` and `splnet`.
- `IP32/usr/cpu/sysgen/IP32boot/ipv6.a(ip6_output.o)` (inferred): IPv6 output and options, 28 routines in a 39236-byte member.
  `ip6_output` (3724 bytes) is the send entry, `ip6_setpktoption` (1720 bytes) and `ip6_setmoptions` (1576 bytes) set
  packet and multicast options, `ip6_ctloutput` (1304 bytes) is the socket option entry, and `ip6_copypktopts` (1068 bytes)
  copies an option list. It imports the IPsec hooks `ipsec_attach`, `ipsec_change`, `ipsec_create`, `ipsec_delete`,
  `ipsec_detach` and `ipsec_lookup`, the headers `ah6_build` and `esp6_build`, and the group calls `in6_joingroup` and
  `in6_delmulti`.
- `IP32/usr/cpu/sysgen/IP32boot/ipv6.a(raw_ip6.o)` (inferred): raw IPv6 sockets, six routines in a 15620-byte member.
  `rip6_usrreq` (1536 bytes) is the request switch, `rip6_input` (1508 bytes) delivers packets, `rip6_ctloutput` (1036 bytes)
  is the option entry, `rip6_ctlinput` (804 bytes) passes errors, and `rip6_output` (492 bytes) sends. It sets filters with
  `icmp6_filter_set` and `icmp6_filter_get`, uses the IPv4 block code through `in_pcballoc` and `in_pcbdetach`, and
  passes the multicast router calls `ip6_mrouter_set`, `ip6_mrouter_get` and `ip6_mrouter_done`.
- `IP32/usr/cpu/sysgen/IP32boot/ipv6.a(route6.o)` (inferred): the IPv6 routing header handler, two routines in a 5604-byte
  member. `route6_input` (488 bytes) processes a routing header, and `ipv6_rthdr0` (640 bytes) handles
  type 0 headers. It forwards with `ip6_forward` and uses `ip6forwsrcrt` for source routes.
- `IP32/usr/cpu/sysgen/IP32boot/ipv6.a(tcp6_input.o)` (inferred): TCP over IPv6 input, three routines in a 20644-byte member.
  `tcp6_input` (8204 bytes) is the receive path, `tcp6_mssopt` (80 bytes) sets the segment size, and `tcp6_reass` (796
  bytes) is the reassembly routine. It shares the TCP state code with the IPv4 path through `tcp_dooptions`,
  `tcp_close`, `tcp_drop` and `tcp_canceltimers`, and looks up its block with `in_pcblookupx`.
- `IP32/usr/cpu/sysgen/IP32boot/ipv6.a(tcp6_output.o)` (inferred): TCP over IPv6 output, one routine, `tcp6_output`, in a
  9188-byte member; the routine is 3192 bytes. It sends segments through `ip6_output`, computes the checksum with
  `ip6_cksum`, reads the path MTU through `ip6_getpmtu`, and arms its persist timer through `tcp_setpersist`.
- `IP32/usr/cpu/sysgen/IP32boot/ipv6.a(tcp6_subr.o)` (inferred): TCP over IPv6 support, two routines in a 5332-byte member.
  `tcp6_rtlookup` (208 bytes) finds a route for a connection and `tcp6_ctlinput` (292 bytes) passes
  errors. It notifies blocks through `in6_pcbnotify` and calls `tcp_notify` and `tcp_quench`.
- `IP32/usr/cpu/sysgen/IP32boot/ipv6.a(tcp6_usrreq.o)` (inferred): the user request entry for TCP over IPv6, three routines in
  a 9556-byte member. `tcp6_connect` (448 bytes) and `tcp6_ctloutput` (448 bytes) connect a socket and handle options, and
  `tcp6_usrreq` (1596 bytes) is the request switch. It creates the TCP block through `tcp_attach` and
  closes it through `tcp_close` and `tcp_disconnect`.
- `IP32/usr/cpu/sysgen/IP32boot/ipv6.a(udp6_usrreq.o)` (inferred): UDP over IPv6, three routines in a 12500-byte member.
  `udp6_output` (1496 bytes) builds and sends datagrams through `ip6_output`, `udp6_ctlinput` (164 bytes) passes errors, and
  `udp6_input` (2868 bytes) receives. It hands datagrams to `nfs_input` for the NFS port `nfs_port`, and it
  imports `sesmgr_enabled`.
- `IP32/usr/cpu/sysgen/IP32boot/ipv6.a(ip_encap.o)` (inferred): the encapsulation switch that routes tunnelled packets to the
  right decapsulator, eight routines in a 10244-byte member. `encap_attach` (1028 bytes) and `encap_detach` (160 bytes)
  register and remove a handler, `mask_match` (836 bytes) matches a packet against the handler's masks, and `encap4_input`
  (528 bytes) and `encap6_input` (468 bytes) dispatch IPv4 and IPv6 packets. It hands packets to `sit_input`, `rip_input`,
  `rip6_input` and `ipip_input`.
- `IP32/usr/cpu/sysgen/IP32boot/ipv6.a(in_gif.o)` (inferred): the IPv4 side of the generic tunnel, three routines in a
  6676-byte member: `in_gif_output` (676 bytes), `in_gif_input` (240 bytes) and `gif_encapcheck4` (408
  bytes). It sends with `ip_output` and passes packets to `gif_input`.
- `IP32/usr/cpu/sysgen/IP32boot/ipv6.a(ipsec.o)` (inferred): IPsec entry stubs, eleven routines in a 5332-byte member:
  `ipsec_create`, `ipsec_change`, `ipsec_delete`, `ipsec_attach`, `ipsec_detach` and six more. Each is 8 bytes in the symbol
  table, the size of a return-only routine, and the member has no imports. The IPv6 output path,
  `ipv6.a(ip6_output.o)`, imports these names, so this member supplies them in this build.
- `IP32/usr/cpu/sysgen/IP32boot/ipv6.a(in6_src.o)` (inferred): IPv6 source address selection, seven routines in a 10804-byte
  member. `in6_selectroute` (1236 bytes) chooses the outgoing interface and route, `in6_selectsrc` (1152 bytes) picks the
  source address, and `in6_pcbsetport` (468 bytes) assigns a port. It draws ports with `read_random_real` and
  `inpcb_randomize_ports`, and reads the port limit `ipport_maxport`.

## Scope questions

Each object below is listed under the rule shown, but its imports or routine names match a class the scope text keeps.
These are questions for the scope list; nothing here changes `tools/config/inventory-config.json`.

- `fru.a` (sn0_fru_analysis.o, sn0_fru_node.o, sn0_fru_io.o) is listed under rule 3, the core rule. The function-scope
  text keeps objects that report errors for the Hub, Xbow, Bridge and router. These routines cover the Hub
  (`kf_hub_err_info_get`, `kf_hub_analyze`), the Xbow (`kf_xbow_analyze`), the Bridge (`kf_bridge_analyze`) and the
  router (`kf_router_analyze`), and `sn0_fru_io.o` imports `pciio_error_extract`. Candidates for the keep list.
- The I2C bus master (`i2c.o`) is listed under rule 3. It is the I2C master on the node's bus, and the scope text
  keeps controller objects on the same buses. The ELSC controller object `elsc.o` calls these routines and is also
  listed under rule 3; the [chip-driver page](binaries-scope-chip-drivers.md) flags it for the same follow-up. Candidates
  for the keep list.
- The parallel-port driver (`ecpplp.o`) is listed under rule 4, which removes drivers that do not drive a system ASIC.
  It imports `ioc3_intr_connect`, `ioc3_subdev_enabled` and `ioc3_write_ireg`, so it drives the IOC3 parallel port. The
  IOC3 Ethernet and keyboard objects are kept for the same reason. Candidate for the keep list.
- `IP27/usr/cpu/sysgen/IP27boot/fcadp.a` members reserve Bridge read-response buffers through `pcibr_alloc_all_rrbs`. Rule 4
  removes them, as it removes the PCI driver `pciba.o`, so this is consistent with the existing decision.
- Rule labels that do not match the class of the object (the in/out result does not change): `fddi.a` is listed under
  rule 1 but is a network interface; `dksc.o` and `ds.a` are device drivers under rule 1; `dial.o` and `dialbox.o` are
  input devices under rule 3; `compression.a` and `crypto.a` are under rule 3, which names no coder or cipher class.
- The IP35 parallel-port driver (`ecpplp.o`, listed under rule 4) imports the same IOC3 routines as the IP27 object and
  drives the IOC3 parallel port. It is the same candidate for the keep list as the IP27 object above.
- `bpqueue.o` in the IP35 build is listed under rule 4, but it is a queue with a daemon and drives no device. Its label
  does not match the class; the in or out result does not change.
- `IP27/usr/cpu/sysgen/IP27boot/imon.o` (inferred) is listed under rule 2, the network rule. Its routines are a
  file-change monitor layered on the vnode operations: 49 routines in a 43408-byte object (10096 bytes of
  code). Its vnode operations pass each request on to the file system. It calls `vn_passthru_vop_create`
  and `vn_passthru_vop_remove` for that. It imports `efs_fstype`, `udf_fstype` and `nfstype` from the
  file-system type tables, and no network symbol. Rule 1, the file-system rule, fits the object better. Both
  rules exclude it, so the in or out result does not change.
- `IP27/usr/cpu/sysgen/IP27boot/imp.o` (inferred) is listed under rule 2 too, but its imports are input-device calls.
  It calls `idevSetPtr` and `idevGenBtnEvents`, and imports `idevSetPtrBounds`, `idevGenValEvents`,
  `idev_rput` and `idev_wput`. The event calls belong to the event layer described under `idev.o` in the
  device-driver section. Its 10 routines, `imp_intr` at 1608 bytes and `imp_wioctl` at 1432 bytes among
  them, form a STREAMS driver with open, close and ioctl entries, and no network import. Rule 4, the
  device-driver rule, fits it. Both rules exclude it, so the in or out result does not change.
