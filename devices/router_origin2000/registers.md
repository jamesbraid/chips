<!-- generated from devices/router_origin2000/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 bc9107e7457a268c437566bd553ab07fe48fcf33c69945df8d1e3b069c86d33d -->

# network router as the Origin 2000 kernel reaches it (register numbers of a vector access)

Offsets and widths are established: a load or store in the cited routine reaches that offset with that width. Names are inferred from the accessor routine names the shipped objects carry. Constants are masks and values the code applies; their meaning is not read. Reset values are unknown throughout.

Unit `router_origin2000`, macro prefix `ROUTER_ORIGIN2000`.
Default source: census: loads and stores in the shipped binaries; names from the register names of the public Linux router header, matched by offset, except for three Origin 2000 names taken from the IRIX register description (global parameters, one-wire master, per-port histogram); the offsets, widths and roles were read from the shipped routines first.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `status_rev_id_led_write_path` | 0x0 | rw | 64 |  |  | unknown | established | census: 6 sites, 6 routines |
| `port_status_error` | 0x8 | r | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `prot_conf` | 0x10 | rw | 64 |  |  | unknown | established | census: 2 sites, 1 routines |
| `global_parms` | 0x18 | rw | 64 |  |  | unknown | established | census: 4 sites, 2 routines |
| `nic_ulan` | 0x38 | rw | 64 |  |  | unknown | established | census: 3 sites, 1 routines |
| `port_error_clear` | 0x88 | r | 64 |  |  | unknown | established | census: 2 sites, 2 routines |

### Register `status_rev_id_led_write_path`

### Register `port_status_error`

### Register `prot_conf`

### Register `global_parms`

### Register `nic_ulan`

### Register `port_error_clear`
