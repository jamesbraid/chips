# /// script
# requires-python = ">=3.11"
# dependencies = ["unicorn>=2.1"]
# ///
"""Replay the IP27 PROM 6.156's NASID calculation, route calculation and router table distribution over a
synthetic discovery table, then forward every hub pair through the tables the PROM wrote.

    IP27_PAYLOAD=p156.ip27prom.bin uv run ip27_route_replay.py TOPOLOGY [TOPOLOGY ...]
    IP27_PAYLOAD=p156.ip27prom.bin uv run ip27_route_replay.py --check

IP27_PAYLOAD is the unpacked `firmware/ip27prom.img` payload (`retools/tools/prom/promkit unpack`). TOPOLOGY is one
of the names in TOPOLOGIES. The PROM's own code runs unchanged from 0x1fc4def0 (NASIDs), 0x1fc4dd10 (routes) and
0x1fc4d8a8 (distribution); only the console, the vector accessors, the environment lookups and the timers are
stubbed. The input table is built here in discovery order (breadth first from the master hub, ports in order),
not discovered, so a result says what the shipped code computes for that table, not what a machine's discovery
would produce.
"""
import os, re, struct, sys, collections
from unicorn import *
from unicorn.mips_const import *

P = os.environ.get("IP27_PAYLOAD", "p156.ip27prom.bin")
K0 = 0xffffffff80000000
IMG = 0x1fc00000
GP = 0x1fce5028
TAB = 0x02000000          # synthetic discovery table (physical)
STACK = 0x03800000
SENT = IMG + 0x1ffff0
ENT = 0x200               # one record per object
MAXP = 6


def build_image():
    d = bytearray(open(P, "rb").read())
    # Pool words holding 0xc00000001fXXXXXX become kseg0 addresses.
    for o in range(0, len(d) - 8, 8):
        hi, lo = struct.unpack(">II", d[o:o + 8])
        if hi == 0xc0000000 and 0x1fc00000 <= lo < 0x1fe00000:
            d[o:o + 8] = struct.pack(">Q", K0 | lo)
    # Code-built `lui rX,0xc000 ... dsll32 rX,rX,0` constants become `lui rX,0x8000`.
    for o in range(0, len(d) - 4, 4):
        w = struct.unpack(">I", d[o:o + 4])[0]
        if (w >> 16) & 0xffe0 == 0x3c00 and (w & 0xffff) == 0xc000:
            rt = (w >> 16) & 31
            for k in range(1, 80):
                w2 = struct.unpack(">I", d[o + 4 * k:o + 4 * k + 4])[0]
                if (w2 & 0x3f) == 0x3c and ((w2 >> 16) & 31) == rt and ((w2 >> 11) & 31) == rt and ((w2 >> 6) & 31) == 0:
                    d[o:o + 4] = struct.pack(">I", (w & 0xffff0000) | 0x8000)
                    d[o + 4 * k:o + 4 * k + 4] = b"\0\0\0\0"
                    break

    def put(a, *w):
        d[a - IMG:a - IMG + 4 * len(w)] = struct.pack(">%dI" % len(w), *w)
    ret0 = (0x03e00008, 0x00001025)        # jr ra ; move v0,zero
    for a in (0x1fc03f80,                  # flag word (floating-point register 0)
              0x1fc5ac1c,                  # local node number
              0x1fc57afc,                  # environment value as a number
              0x1fc58b60,                  # environment lookup
              0x1fc3c5cc, 0x1fc3c5a8,      # timeout set and clear
              0x1fc581b4):                 # string formatting (error paths only)
        put(a, *ret0)
    put(0x1fc46b84, 0x03e00008, 0x24020001)  # route-cache lookup: found
    for a in (0x1fc569cc, 0x1fc57844):     # console printf, warning printf: observe only
        put(a, 0x03e00008, 0)
    put(0x1fc5a854, 0x03e00008, 0x00001025)    # remote write by topology index: recorded
    put(0x1fc5a7a0, 0xfce00000, 0x03e00008, 0x00001025)   # remote read: sd zero,0(a3); returns 0
    put(0x1fc4d910, 0x3c188000, 0)            # table address: kseg0 form of 0xa8..., node 0 only
    put(0x1fc4d900, 0x3c028000, 0)            # local Hub table window 0x9200000001640000: a RAM address here
    return bytes(d)


class Replay:
    def __init__(self):
        self.out, self.writes = [], []
        self.uc = uc = Uc(UC_ARCH_MIPS, UC_MODE_MIPS64 | UC_MODE_BIG_ENDIAN)
        uc.ctl_set_cpu_model(UC_CPU_MIPS64_MIPS64R2_GENERIC)
        uc.mem_map(IMG, 0x200000)
        uc.mem_write(IMG, build_image())
        uc.mem_map(0, 0x5000000)
        uc.reg_write(UC_MIPS_REG_CP0_STATUS, 0x240000e0)
        uc.reg_write(UC_MIPS_REG_GP, K0 | GP)
        self.stubs = {0x1fc569cc: self.pr, 0x1fc57844: self.pr_warn, 0x1fc5a854: self.rwrite}
        uc.hook_add(UC_HOOK_CODE, self.hook)
        self.w32(self.ptr(-32608) + 0x7040, 1)   # verbose: the PROM prints each table entry it sets

    def ptr(self, disp):
        a = GP + disp
        return struct.unpack(">Q", bytes(self.uc.mem_read(a, 8)))[0] & 0x1fffffff

    def w8(self, a, v): self.uc.mem_write(a, bytes([v & 0xff]))
    def w16(self, a, v): self.uc.mem_write(a, struct.pack(">H", v & 0xffff))
    def w32(self, a, v): self.uc.mem_write(a, struct.pack(">I", v & 0xffffffff))
    def r8(self, a): return self.uc.mem_read(a, 1)[0]
    def r16(self, a): return struct.unpack(">h", bytes(self.uc.mem_read(a, 2)))[0]
    def r32(self, a): return struct.unpack(">I", bytes(self.uc.mem_read(a, 4)))[0]

    def cstr(self, va):
        a = va & 0x1fffffff if va >= K0 else va
        s = bytearray()
        while self.uc.mem_read(a, 1)[0]:
            s.append(self.uc.mem_read(a, 1)[0]); a += 1
        return s.decode("latin1")

    def regs(self):
        return [self.uc.reg_read(r) for r in (UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_A2, UC_MIPS_REG_A3,
                                              UC_MIPS_REG_T0, UC_MIPS_REG_T1, UC_MIPS_REG_T2, UC_MIPS_REG_T3)]

    def fmt(self, args):
        f, vals, i = self.cstr(args[0]), args[1:], [0]

        def rep(m):
            spec = m.group(0)
            if spec == "%%":
                return "%"
            v = vals[i[0]] if i[0] < len(vals) else 0
            i[0] += 1
            conv = spec[-1]
            flags = re.sub(r"[lhzqL]", "", spec[:-1])
            if conv in "sS":
                return (flags + "s") % self.cstr(v)
            if conv in "di":
                v &= 0xffffffffffffffff if "l" in spec else 0xffffffff
                bits = 64 if "l" in spec else 32
                return (flags + "d") % (v - (1 << bits) if v >> (bits - 1) else v)
            if conv in "xXuo":
                v &= 0xffffffffffffffff if "l" in spec else 0xffffffff
                return (flags + ("d" if conv == "u" else conv)) % v
            return spec
        return re.sub(r"%[-+ #0-9.*]*[lhzqL]*[a-zA-Z%]", rep, f)

    def pr(self, pc): self.out.append(self.fmt(self.regs()).rstrip("\n"))
    def pr_warn(self, pc): self.out.append("WARN: " + self.fmt(self.regs()).rstrip("\n"))

    def rwrite(self, pc):
        a = self.regs()
        self.writes.append((a[1], a[2], a[3] & 0xffffffffffffffff))

    def hook(self, uc, addr, size, ud):
        p = addr & 0x1fffffff
        if p in self.stubs:
            self.stubs[p](p)

    def call(self, func, args, maxinsn=500_000_000):
        uc = self.uc
        uc.reg_write(UC_MIPS_REG_SP, K0 | STACK)
        for r, a in zip((UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_A2, UC_MIPS_REG_A3), args):
            uc.reg_write(r, a)
        uc.reg_write(UC_MIPS_REG_RA, K0 | SENT)
        try:
            uc.emu_start(K0 | func, K0 | SENT, count=maxinsn)
        except UcError as e:
            self.out.append("EMU ERROR %s pc=%x" % (e, uc.reg_read(UC_MIPS_REG_PC)))
        v = uc.reg_read(UC_MIPS_REG_V0) & 0xffffffff
        return v - (1 << 32) if v >> 31 else v


class Table:
    """Discovery result in the PROM's layout: record i at TAB + 0x200 * i, object fields from +0x20."""
    def __init__(self, rp):
        self.rp, self.n, self.hubs, self.routers = rp, 0, 0, 0
        rp.uc.mem_write(TAB, bytes(ENT * 64))
        rp.w32(TAB + 4, 4096)

    def e(self, i): return TAB + ENT * i

    def _hdr(self):
        self.rp.w32(TAB + 8, self.n); self.rp.w32(TAB + 0x10, self.hubs); self.rp.w32(TAB + 0x14, self.routers)

    def add_hub(self):
        rp, i = self.rp, self.n
        e = self.e(i)
        rp.w8(e + 0x20, 1); rp.w16(e + 0x22, -1); rp.w16(e + 0x30, -1)
        for a in range(e + 0x48, e + 0x108, 4):
            rp.w32(a, 0xf)
        self.n += 1; self.hubs += 1; self._hdr()
        return i

    def add_router(self, flags=0):
        rp, i = self.rp, self.n
        e = self.e(i)
        rp.w8(e + 0x20, 2); rp.w16(e + 0x22, -1); rp.w16(e + 0x26, flags)
        for p in range(MAXP):
            rp.w16(e + 0x40 + 16 * p, -1)
        for a in range(e + 0xa4, e + 0x164, 4):
            rp.w32(a, 0xffffffff)
        self.n += 1; self.routers += 1; self._hdr()
        return i

    def link_hr(self, h, r, port):
        rp = self.rp
        rp.w16(self.e(h) + 0x30, r); rp.w8(self.e(h) + 0x32, port)
        rp.w16(self.e(r) + 0x40 + 16 * (port - 1), h); rp.w8(self.e(r) + 0x42 + 16 * (port - 1), 0)

    def link_rr(self, a, pa, b, pb):
        rp = self.rp
        for x, px, y, py in ((a, pa, b, pb), (b, pb, a, pa)):
            rp.w16(self.e(x) + 0x40 + 16 * (px - 1), y); rp.w8(self.e(x) + 0x42 + 16 * (px - 1), py)

    def id(self, i): return self.rp.r16(self.e(i) + 0x22)


def build(nodes, links, hub_ports):
    """nodes: routers as {name: flags}; hub_ports: [(router, port)] in master-first order; links: [(ra, pa, rb, pb)].
    Records are added breadth first from the master's router, hubs before router neighbours at each port."""
    rp = Replay(); t = Table(rp)
    master_hub = t.add_hub()
    first = hub_ports[0][0]
    ridx = {}
    hubs = [(master_hub, hub_ports[0][0], hub_ports[0][1])]
    order = [first]; seen = {first}
    adj = collections.defaultdict(dict)
    for (ra, pa, rb, pb) in links:
        adj[ra][pa] = ("R", rb, pb); adj[rb][pb] = ("R", ra, pa)
    for k, (r, p) in enumerate(hub_ports):
        adj[r][p] = ("H", k, 0)
    ridx[first] = t.add_router(nodes[first])
    t.link_hr(master_hub, ridx[first], hub_ports[0][1])
    q = [first]; hubidx = {0: master_hub}
    while q:
        r = q.pop(0)
        for p in sorted(adj[r]):
            kind, x, px = adj[r][p]
            if kind == "H" and x not in hubidx:
                h = t.add_hub(); hubidx[x] = h; hubs.append((h, r, p)); t.link_hr(h, ridx[r], p)
            elif kind == "R" and x not in ridx:
                ridx[x] = t.add_router(nodes[x]); q.append(x)
    for (ra, pa, rb, pb) in links:
        t.link_rr(ridx[ra], pa, ridx[rb], pb)
    return rp, t, ridx, hubs, links


def nib(w, i): return (w >> (4 * i)) & 0xf


def forward(rp, t, ridx, hubs, links):
    """Walk every hub pair through the written tables. A hub's table word is the number of clockwise turns
    from the router port it hangs on; a router's word holds one nibble per exit port of that router (port x at nibble x-1)."""
    adj = {}
    for (a, pa, b, pb) in links:
        adj[(a, pa)] = ("R", b, pb); adj[(b, pb)] = ("R", a, pa)
    for (h, rn, p) in hubs:
        adj[(rn, p)] = ("H", h, 0)
    byid = {t.id(h): h for h, _, _ in hubs}
    res = collections.Counter(); worst = 0
    for (hs, rs, ps) in hubs:
        hid = t.id(hs)
        for nd, hd in byid.items():
            if hd == hs:
                continue
            ho = t.e(hs)
            turn = rp.r32(ho + (0x48 + 4 * (nd & 0xf) if (nd >> 4) == (hid >> 4) else 0x88 + 4 * (nd >> 4)))
            cur, entry, hops, r = rs, ps, 0, "ok"
            while True:
                if turn > 5:
                    r = "unset turn"; break
                hops += 1
                if hops > 20:
                    r = "loop"; break
                ex = (entry - 1 + turn) % 6 + 1
                nb = adj.get((cur, ex))
                if nb is None:
                    r = "unwired exit"; break
                if nb[0] == "H":
                    r = "ok" if nb[1] == hd else "wrong hub"; break
                ro = t.e(ridx[cur]); rid = t.id(ridx[cur])
                loc = rp.r8(ro + 0x24) or (nd >> 4) == (rid >> 4)
                w = rp.r32(ro + (0xa4 + 4 * (nd & 0xf) if loc else 0xe4 + 4 * (nd >> 4)))
                turn = nib(w, ex - 1); cur, entry = nb[1], nb[2]
            res[r] += 1
            if r == "ok":
                worst = max(worst, hops)
    return res, worst


def topo_2node_null():
    return {"R1": 0}, [], [("R1", 1), ("R1", 2)]

def topo_4node(rp_ports=(3, 3)):
    # standard router with the star router: nodes on ports 1 and 2 of each, one link between them
    return {"R1": 0, "R2": 0}, [("R1", rp_ports[0], "R2", rp_ports[1])], [("R1", 1), ("R1", 2), ("R2", 1), ("R2", 2)]

def topo_8node_square():
    r = {"A": 0, "B": 0, "C": 0, "D": 0}
    l = [("A", 3, "B", 3), ("B", 4, "D", 4), ("D", 3, "C", 3), ("C", 4, "A", 4)]
    h = [(x, p) for x in "ABCD" for p in (1, 2)]
    return r, l, h

def topo_cube(dim):
    # hypercube of 2**dim routers: ports 3 to 2 + dim are the dimensions, two hubs on ports 1 and 2
    names = ["R%d" % i for i in range(1 << dim)]
    r = {n: 0 for n in names}
    l = []
    for i in range(1 << dim):
        for d in range(dim):
            j = i ^ (1 << d)
            if i < j:
                l.append((names[i], 3 + d, names[j], 3 + d))
    h = [(n, p) for n in names for p in (1, 2)]
    return r, l, h

def topo_16node_cube(): return topo_cube(3)
def topo_32node_cube(): return topo_cube(4)

def topo_origin2000_deskside(nodes):
    # the wiring QEMU builds: node ports 5 and 4 on each router, the routers joined on port 6 at both ends
    h = [("R1", 5), ("R1", 4), ("R2", 5), ("R2", 4)]
    return {"R1": 0, "R2": 0}, [("R1", 6, "R2", 6)], h[:nodes]

def topo_3node():
    r, l, h = topo_4node()
    return r, l, h[:3]

def topo_4node_master_port2():
    r, l, h = topo_4node()
    return r, l, [h[1], h[0], h[2], h[3]]

def topo_4node_link_ports_5_6():
    return topo_4node((5, 6))

def topo_4node_from_far_router():
    r, l, h = topo_4node()
    return r, l, [h[2], h[3], h[0], h[1]]

TOPOLOGIES = {
    "2node-null-router": topo_2node_null,
    "3node": topo_3node,
    "4node": topo_4node,
    "4node-master-port2": topo_4node_master_port2,
    "4node-link-ports-5-6": topo_4node_link_ports_5_6,
    "4node-master-on-far-router": topo_4node_from_far_router,
    "origin2000-3node": lambda: topo_origin2000_deskside(3),
    "origin2000-4node": lambda: topo_origin2000_deskside(4),
    "8node-square": topo_8node_square,
    "16node-cube": topo_16node_cube,
    "32node-cube": topo_32node_cube,
}


EXPECT = {   # hub numbers in discovery order, as recorded in prom-routing-tables.md
    "2node-null-router": [1, 0],
    "3node": [1, 0, 2],
    "4node": [1, 0, 3, 2],
    "4node-master-port2": [0, 1, 3, 2],
    "4node-master-on-far-router": [1, 0, 3, 2],
    "8node-square": [1, 0, 3, 2, 5, 4, 7, 6],
}


def vectors(rp, t, ridx, hubs):
    """The word the PROM's path search (0x1fc1dad4, skip count 0) returns for every source and target record,
    -1 for none. The PROM itself only asks with source record 0, the master Hub."""
    names = {}
    for h, rn, p in hubs:
        names[h] = "%s.p%d" % (rn, p)
    for n, i in ridx.items():
        names[i] = n
    return names, {(a, b): rp.call(0x1fc1dad4, [K0 | TAB, a, b, 0]) for a in names for b in names}


# Words for the master on router R1 port 5 (N1), then every other source, from the PROM's search.
VECTORS = {
    "origin2000-3node": {("R1.p5", "R1.p4"): 0x4, ("R1.p5", "R2.p5"): 0x56, ("R1.p5", "R1"): 0x0, ("R1.p5", "R2"): 0x6},
    "origin2000-4node": {("R1.p5", "R1.p4"): 0x4, ("R1.p5", "R2.p5"): 0x56, ("R1.p5", "R2.p4"): 0x46,
                         ("R1.p5", "R1"): 0x0, ("R1.p5", "R2"): 0x6, ("R2.p5", "R1.p5"): 0x56},
}


def check_vectors():
    bad = 0
    for name, want in VECTORS.items():
        rp, t, ridx, hubs, links = run(name, quiet=True)
        names, words = vectors(rp, t, ridx, hubs)
        inv = {v: k for k, v in names.items()}
        ok = all(words[(inv[a], inv[b])] == w for (a, b), w in want.items())
        print("%-28s vectors %s" % (name, "ok" if ok else "FAIL"))
        bad += not ok
    return bad


def check():
    bad = check_vectors()
    for name, want in EXPECT.items():
        rp, t, ridx, hubs, links = run(name, quiet=True)
        got = [t.id(h) for h, _, _ in hubs]
        res, _ = forward(rp, t, ridx, hubs, links)
        n = len(hubs)
        ok = got == want and res == {"ok": n * (n - 1)}
        print("%-28s %s" % (name, "ok" if ok else "FAIL %s %s" % (got, dict(res))))
        bad += not ok
    return bad


def run(name, quiet=False):
    nodes, links, hub_ports = TOPOLOGIES[name]()
    rp, t, ridx, hubs, links = build(nodes, links, hub_ports)
    rc = rp.call(0x1fc4def0, [K0 | TAB, 0])
    if quiet:
        if rc == 0 and rp.call(0x1fc4dd10, [K0 | TAB]) == 0:
            return rp, t, ridx, hubs, links
        raise SystemExit("%s: PROM calculation failed" % name)
    print("== %s: %d hubs, %d routers; NASID calculation returned %d" % (name, len(hubs), len(ridx), rc))
    print("   hub ids in discovery order:", [t.id(h) for h, _, _ in hubs])
    print("   hub id by router port:", [(rn, p, t.id(h)) for h, rn, p in hubs])
    print("   router ids:", {n: t.id(i) for n, i in ridx.items()})
    if rc != 0:
        print("   ", rp.out[-3:]); return rp, t, ridx, hubs, links
    rp.out.clear()
    rc = rp.call(0x1fc4dd10, [K0 | TAB])
    print("   route calculation returned", rc)
    if rc == 0:
        print("   forwarding every hub pair:", forward(rp, t, ridx, hubs, links))
    rp.out.clear(); rp.writes.clear()
    rp.uc.mem_write(0x1b00000, bytes(rp.uc.mem_read(TAB, ENT * 64)))   # the distribution reads the table at 0x1b00000
    rc = rp.call(0x1fc4d8a8, [])
    print("   distribution returned", rc, "remote writes:", len(rp.writes))
    return rp, t, ridx, hubs, links


if __name__ == "__main__":
    if len(sys.argv) < 2:
        sys.exit(__doc__ + "\nTOPOLOGY: " + ", ".join(TOPOLOGIES))
    if sys.argv[1] == "--check":
        sys.exit(1 if check() else 0)
    if sys.argv[1] == "--vectors":
        for a in sys.argv[2:]:
            rp, t, ridx, hubs, links = run(a, quiet=True)
            names, words = vectors(rp, t, ridx, hubs)
            for (a_, b_), w in sorted(words.items(), key=lambda kv: (names[kv[0][0]], names[kv[0][1]])):
                print("%-7s -> %-7s %s" % (names[a_], names[b_], "none" if w == -1 else "%#x" % w))
        sys.exit(0)
    for a in sys.argv[1:]:
        run(a)
