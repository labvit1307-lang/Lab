# Experiment 8: Dynamic Routing Deployment via Single-Area OSPFv2

## Objective
To implement Open Shortest Path First (OSPF) dynamic routing protocol in a single area network, understand how OSPF discovers routes, and verify multi-hop connectivity between routers using modern Cisco 2911 routers with GigabitEthernet interfaces.

## Concepts

### What is OSPF?
- **OSPF**: Open Shortest Path First
- **Type**: Link-state routing protocol
- **Algorithm**: Dijkstra's shortest path algorithm
- **Metric**: Cost (based on bandwidth)
- **Hop Limit**: Unlimited (uses cost metric instead of hop count)
- **Convergence Time**: Fast (typically <10 seconds)

### Key OSPF Features
- Uses **Link State advertisements (LSAs)** to share network topology
- Builds a **topology database** on each router
- Each router independently calculates shortest path tree
- More efficient than Distance Vector protocols (like RIP)
- **DR/BDR Election**: On GigabitEthernet links, routers elect a Designated Router (DR) and Backup Designated Router (BDR) unlike Serial links

## Equipment Required
- Cisco Packet Tracer
- 3 Routers (Cisco 2911)
- 3 Switches (Cisco 2960)
- 6 End Devices (PCs: PC0–PC5)
- GigabitEthernet Cables (Copper Straight-Through)
- No Serial cables or clock rate configuration needed

## Network Topology

```
        Area 0 (Backbone)

PC0  PC1          PC2  PC3          PC4  PC5
 |    |            |    |            |    |
Fa0  Fa0          Fa0  Fa0          Fa0  Fa0
 |    |            |    |            |    |
 +----+            +----+            +----+
     |                 |                 |
   Switch0           Switch1           Switch2
     |                 |                 |
   Gig0              Gig0              Gig0
     |                 |                 |
  Router1           Router2           Router3
  (Gig0/0)          (Gig0/0)          (Gig0/0)
     |                 |                 |
  Gig0/1            Gig0/1   Gig0/2   Gig0/1
     |                 |        |        |
     +------Gig0/1-----+        +------Gig0/1-----+
        (192.168.12.0/24)   (192.168.23.0/24)
```

### IP Addressing Table

| Device | Interface | IP Address | Subnet Mask | Default Gateway | Connected To |
| --- | --- | --- | --- | --- | --- |
| **Router1** | `Gig0/0` | `192.168.1.1` | `255.255.255.0` | — | `Switch0` (LAN 1) |
| **Router1** | `Gig0/1` | `192.168.12.1` | `255.255.255.0` | — | `Router2` (`Gig0/1`) |
| **Router2** | `Gig0/0` | `192.168.2.1` | `255.255.255.0` | — | `Switch1` (LAN 2) |
| **Router2** | `Gig0/1` | `192.168.12.2` | `255.255.255.0` | — | `Router1` (`Gig0/1`) |
| **Router2** | `Gig0/2` | `192.168.23.1` | `255.255.255.0` | — | `Router3` (`Gig0/1`) |
| **Router3** | `Gig0/0` | `192.168.3.1` | `255.255.255.0` | — | `Switch2` (LAN 3) |
| **Router3** | `Gig0/1` | `192.168.23.2` | `255.255.255.0` | — | `Router2` (`Gig0/2`) |
| **PC0** | `Fa0` | `192.168.1.10` | `255.255.255.0` | `192.168.1.1` | `Switch0` |
| **PC1** | `Fa0` | `192.168.1.11` | `255.255.255.0` | `192.168.1.1` | `Switch0` |
| **PC2** | `Fa0` | `192.168.2.10` | `255.255.255.0` | `192.168.2.1` | `Switch1` |
| **PC3** | `Fa0` | `192.168.2.11` | `255.255.255.0` | `192.168.2.1` | `Switch1` |
| **PC4** | `Fa0` | `192.168.3.10` | `255.255.255.0` | `192.168.3.1` | `Switch2` |
| **PC5** | `Fa0` | `192.168.3.11` | `255.255.255.0` | `192.168.3.1` | `Switch2` |

## Step-by-Step Configuration

### Part 1: Physical Topology Setup in Cisco Packet Tracer

#### Step 1: Add Devices
1. Add **3 Routers** (Cisco 2911 models)
2. Add **3 Switches** (Cisco 2960)
3. Add **6 PCs** (PC0–PC5):
   - PC0, PC1 connected to Switch0
   - PC2, PC3 connected to Switch1
   - PC4, PC5 connected to Switch2

#### Step 2: Connect Devices with GigabitEthernet Cables
**Connect PCs to Switches (Copper Straight-Through):**
1. PC0 Fa0 → Switch0 Fa0/1
2. PC1 Fa0 → Switch0 Fa0/2
3. PC2 Fa0 → Switch1 Fa0/1
4. PC3 Fa0 → Switch1 Fa0/2
5. PC4 Fa0 → Switch2 Fa0/1
6. PC5 Fa0 → Switch2 Fa0/2

**Connect Switches to Routers (Copper Straight-Through):**
1. Switch0 Gig0/1 → Router1 Gig0/0
2. Switch1 Gig0/1 → Router2 Gig0/0
3. Switch2 Gig0/1 → Router3 Gig0/0

**Connect Routers with GigabitEthernet cables (Copper Straight-Through):**
1. Router1 Gig0/1 → Router2 Gig0/1 (192.168.12.0/24)
2. Router2 Gig0/2 → Router3 Gig0/1 (192.168.23.0/24)

#### Step 3: Verify Connections
- All cables should show **green lights**
- **Important**: No `clock rate` configuration needed for GigabitEthernet links (unlike Serial)
- Wait 2-3 minutes for devices to initialize

---

### Part 2: Router Configuration

#### Router 1 Configuration

**Step 1: Access CLI**
```
Router>enable
Router#configure terminal
Router(config)#
```

**Step 2: Hostname**
```
Router(config)#hostname Router1
Router1(config)#
```

**Step 3: Configure GigabitEthernet Interface (LAN to Switch0)**
```
Router1(config)#interface gigabitEthernet 0/0
Router1(config-if)#ip address 192.168.1.1 255.255.255.0
Router1(config-if)#no shutdown
Router1(config-if)#exit
```

**Step 4: Configure GigabitEthernet Interface (WAN to Router2)**
```
Router1(config)#interface gigabitEthernet 0/1
Router1(config-if)#ip address 192.168.12.1 255.255.255.0
Router1(config-if)#no shutdown
Router1(config-if)#exit
```

**Step 5: Enable OSPF Routing**
```
Router1(config)#router ospf 1
Router1(config-router)#network 192.168.1.0 0.0.0.255 area 0
Router1(config-router)#network 192.168.12.0 0.0.0.255 area 0
Router1(config-router)#exit
Router1(config)#
```

**Step 6: Save Configuration**
```
Router1(config)#end
Router1#copy running-config startup-config
```

**Verification:** Both `Gig0/0` and `Gig0/1` status messages show `changed state to up`.

---

#### Router 2 Configuration

**Step 1: Enable and Configure**
```
Router>enable
Router#configure terminal
Router(config)#hostname Router2
Router2(config)#
```

**Step 2: LAN Interface**
```
Router2(config)#interface gigabitEthernet 0/0
Router2(config-if)#ip address 192.168.2.1 255.255.255.0
Router2(config-if)#no shutdown
Router2(config-if)#exit
```

**Step 3: GigabitEthernet Interface to Router1**
```
Router2(config)#interface gigabitEthernet 0/1
Router2(config-if)#ip address 192.168.12.2 255.255.255.0
Router2(config-if)#no shutdown
Router2(config-if)#exit
```

**Step 4: GigabitEthernet Interface to Router3**
```
Router2(config)#interface gigabitEthernet 0/2
Router2(config-if)#ip address 192.168.23.1 255.255.255.0
Router2(config-if)#no shutdown
Router2(config-if)#exit
```

**Step 5: Enable OSPF**
```
Router2(config)#router ospf 1
Router2(config-router)#network 192.168.2.0 0.0.0.255 area 0
Router2(config-router)#network 192.168.12.0 0.0.0.255 area 0
Router2(config-router)#network 192.168.23.0 0.0.0.255 area 0
Router2(config-router)#exit
Router2(config)#
```

**Step 6: Save Configuration**
```
Router2(config)#end
Router2#copy running-config startup-config
```

**Verification:** All link triangles connected to `Router2` turn green and an `%OSPF-5-ADJCHG` neighbor message appears in the CLI.

---

#### Router 3 Configuration

**Step 1: Enable and Configure**
```
Router>enable
Router#configure terminal
Router(config)#hostname Router3
Router3(config)#
```

**Step 2: LAN Interface**
```
Router3(config)#interface gigabitEthernet 0/0
Router3(config-if)#ip address 192.168.3.1 255.255.255.0
Router3(config-if)#no shutdown
Router3(config-if)#exit
```

**Step 3: GigabitEthernet Interface to Router2**
```
Router3(config)#interface gigabitEthernet 0/1
Router3(config-if)#ip address 192.168.23.2 255.255.255.0
Router3(config-if)#no shutdown
Router3(config-if)#exit
```

**Step 4: Enable OSPF**
```
Router3(config)#router ospf 1
Router3(config-router)#network 192.168.3.0 0.0.0.255 area 0
Router3(config-router)#network 192.168.23.0 0.0.0.255 area 0
Router3(config-router)#exit
Router3(config)#
```

**Step 5: Save Configuration**
```
Router3(config)#end
Router3#copy running-config startup-config
```

**Verification:** All link triangles across the entire topology turn green and `Router3` logs an OSPF adjacency with `Router2`.

---

### Part 3: Configure End Devices (6 PCs)

#### PC Configuration Steps
For each PC (`PC0` through `PC5`):
1. Right-click the PC → **Desktop** → **IP Configuration**
2. Select **Static**
3. Enter the IP address, subnet mask, and default gateway from the table below

| PC | IP Address | Subnet Mask | Default Gateway |
|---|---|---|---|
| **PC0** | 192.168.1.10 | 255.255.255.0 | 192.168.1.1 |
| **PC1** | 192.168.1.11 | 255.255.255.0 | 192.168.1.1 |
| **PC2** | 192.168.2.10 | 255.255.255.0 | 192.168.2.1 |
| **PC3** | 192.168.2.11 | 255.255.255.0 | 192.168.2.1 |
| **PC4** | 192.168.3.10 | 255.255.255.0 | 192.168.3.1 |
| **PC5** | 192.168.3.11 | 255.255.255.0 | 192.168.3.1 |

**Verification for PC0:**
- Open **PC0** → **Desktop** → **Command Prompt**
- Run: `ping 192.168.1.1`
- Expected: 4 replies from `192.168.1.1`

---

### Part 4: Verify OSPF Configuration

**Wait for OSPF Convergence:** 30–40 seconds for routers to discover each other and establish adjacencies.

#### Check OSPF Neighbors on Router1
```
Router1#show ip ospf neighbor
```

**Expected Output:**
```
Neighbor ID    Pri   State     Dead Time   Address        Interface
192.168.2.1     1   FULL/DR    00:00:35   192.168.12.2   GigabitEthernet0/1
```

**Note:** On GigabitEthernet links, routers elect a DR (Designated Router) and BDR, so you'll see `FULL/DR` or `FULL/BDR` state (unlike Serial links which show `FULL/-`).

#### Check OSPF Routes on Router1
```
Router1#show ip route ospf
```

**Expected Output:**
```
     192.168.2.0/24 [110/2] via 192.168.12.2, 00:00:25, GigabitEthernet0/1
     192.168.3.0/24 [110/3] via 192.168.12.2, 00:00:25, GigabitEthernet0/1
     192.168.23.0/24 [110/2] via 192.168.12.2, 00:00:25, GigabitEthernet0/1
```

**Note:** GigabitEthernet links have an OSPF cost of `1` per link (vs. `64` for Serial), so total costs are lower:
- Route to `192.168.2.0/24`: Cost = `2` (1 for `192.168.12.0` + 1 for `192.168.2.0`)
- Route to `192.168.3.0/24`: Cost = `3` (1 for `192.168.12.0` + 1 for `192.168.23.0` + 1 for `192.168.3.0`)

#### View All Routes
```
Router1#show ip route
```

#### Check OSPF Configuration
```
Router1#show running-config | section ospf
```

#### Check OSPF Process Status
```
Router1#show ip ospf
```

---

### Part 5: Testing Connectivity

#### Test from PC0 (LAN 1 → LAN 2)
1. Click on **PC0** → Desktop → Command Prompt
2. Test local gateway:
   ```
   ping 192.168.1.1
   ```
3. Test remote networks:
   ```
   ping 192.168.2.10          # PC2 (via Router2)
   ping 192.168.3.11          # PC5 (via Router2→Router3)
   ```

#### Test from PC2 (LAN 2 → LAN 3)
1. Click on **PC2** → Desktop → Command Prompt
2. Run:
   ```
   ping 192.168.1.10          # PC0 (via Router1←Router2)
   ping 192.168.3.10          # PC4 (via Router3)
   ```

#### Traceroute Test from PC0
```
tracert 192.168.3.11
```

**Expected Output:** Shows 4 hops
```
Tracing route to 192.168.3.11 over a maximum of 30 hops:
  1    <1 ms      192.168.1.1       (Router1 Gig0/0)
  2    <1 ms      192.168.12.2      (Router2 Gig0/1)
  3    <1 ms      192.168.23.2      (Router3 Gig0/1)
  4    <1 ms      192.168.3.11      (PC5)
```

#### Advanced OSPF Verification

**View OSPF Topology Database:**
```
Router1#show ip ospf database
```

**View OSPF Neighbors on All Interfaces (Router2):**
```
Router2#show ip ospf neighbor detail
```

**Check Interface OSPF Status:**
```
Router1#show ip ospf interface gigabitEthernet 0/1
```

**Expected details:**
- Router ID
- Network Type: Broadcast (for GigabitEthernet, unlike Point-to-Point for Serial)
- DR/BDR election information
- Hello/Dead timers

---

## Configuration Summary Table

| Device | Interface | IP Address | Subnet Mask | Function |
|--------|-----------|-----------|------------|----------|
| Router1 | Gig0/0 | 192.168.1.1 | 255.255.255.0 | LAN (to Switch0) |
| Router1 | Gig0/1 | 192.168.12.1 | 255.255.255.0 | WAN to Router2 |
| Router2 | Gig0/0 | 192.168.2.1 | 255.255.255.0 | LAN (to Switch1) |
| Router2 | Gig0/1 | 192.168.12.2 | 255.255.255.0 | WAN to Router1 |
| Router2 | Gig0/2 | 192.168.23.1 | 255.255.255.0 | WAN to Router3 |
| Router3 | Gig0/0 | 192.168.3.1 | 255.255.255.0 | LAN (to Switch2) |
| Router3 | Gig0/1 | 192.168.23.2 | 255.255.255.0 | WAN to Router2 |
| PC0 | Fa0 | 192.168.1.10 | 255.255.255.0 | LAN 1 |
| PC1 | Fa0 | 192.168.1.11 | 255.255.255.0 | LAN 1 |
| PC2 | Fa0 | 192.168.2.10 | 255.255.255.0 | LAN 2 |
| PC3 | Fa0 | 192.168.2.11 | 255.255.255.0 | LAN 2 |
| PC4 | Fa0 | 192.168.3.10 | 255.255.255.0 | LAN 3 |
| PC5 | Fa0 | 192.168.3.11 | 255.255.255.0 | LAN 3 |

---

## OSPF Configuration Commands Reference

```
router ospf <process-id>              # Enable OSPF routing
network <network> <wildcard> area <id> # Add networks to OSPF
show ip ospf                          # Display OSPF process info
show ip ospf neighbor                 # View neighboring routers
show ip ospf database                 # View topology database
show ip route ospf                    # View OSPF-learned routes
show ip ospf interface                # View OSPF interface status
clear ip ospf process                 # Restart OSPF process
```

---

## Expected Results

✓ All routers form OSPF neighbors (FULL state)
✓ Each router learns all network subnets via OSPF
✓ Routing table shows correct paths with metric (cost)
✓ All PCs can ping each other (even multi-hop)
✓ Traceroute shows correct path through routers

## Troubleshooting

| Issue | Solution |
|-------|----------|
| Neighbors not appearing | Check interfaces are UP; Verify IP addresses on serial links; Check clock rate on DCE end |
| Routes not learned | Verify network commands in OSPF; Check OSPF process ID matches; Wait for convergence (30-60 sec) |
| Cannot ping remote network | Verify default gateway on PCs; Check routing table on routers; Verify all interfaces are UP |
| Stuck in EXSTART/EXCHANGE | May be normal; If persistent, restart OSPF with `clear ip ospf process` |

## Lab Report Submission Checklist

- [ ] Network topology diagram
- [ ] All router configurations (running-config)
- [ ] OSPF neighbor relationships screenshot
- [ ] OSPF routing table on each router
- [ ] Ping test results (intra and inter-network)
- [ ] Traceroute results showing multi-hop paths
- [ ] OSPF database information
- [ ] Cost calculation explanation
- [ ] Screenshots of test commands
- [ ] Observations and analysis

## Learning Outcomes

After completing this experiment, you will understand:
- ✓ How OSPF discovers and maintains network topology
- ✓ Neighbor relationship formation and states
- ✓ Cost metric calculation based on bandwidth
- ✓ Dynamic route learning and convergence
- ✓ Troubleshooting OSPF routing issues
- ✓ Advantages over distance-vector protocols

## References
- Cisco OSPF Configuration Guide
- RFC 2328 (OSPF Protocol Standard)
- Cisco Packet Tracer Tutorial
- OSI Model and Routing Concepts

---
**Note:** Save your .pkt file frequently. Document convergence time and route changes for analysis.
