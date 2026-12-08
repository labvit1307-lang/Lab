# Experiment 9: Dynamic Routing Deployment via RIP (Routing Information Protocol)

## Objective

To implement Routing Information Protocol (RIP) dynamic routing on Cisco 2911 routers using GigabitEthernet interfaces, understand the distance-vector routing mechanism, and compare RIP behavior with OSPF in a multi-router network.

## Concepts

### What is RIP?

- **RIP**: Routing Information Protocol
- **Type**: Distance-Vector routing protocol
- **Versions**: RIPv1 (classful), RIPv2 (classless)
- **Metric**: Hop count (1–15 hops, max 15)
- **Update Interval**: 30 seconds (advertises routing table updates)
- **Algorithm**: Bellman-Ford algorithm
- **Convergence Time**: Slow (minutes to converge)

### RIP Characteristics

- **Simple** to configure and understand
- **Low overhead** compared to OSPF (but less efficient)
- **Limited scalability** (max 15 hops)
- **Uses broadcast (RIPv1) or multicast 224.0.0.9 (RIPv2)** to send updates
- Each router learns routes from neighbors' advertisements

### RIPv1 vs RIPv2

| Feature | RIPv1 | RIPv2 |
|---------|-------|-------|
| Subnet Mask | Not sent | Sent in updates |
| Routing Updates | Broadcast | Multicast (224.0.0.9) |
| Classful/Classless | Classful only | Classless (CIDR) |
| Authentication | None | Supported |
| VLSM Support | No | Yes |

## Equipment Required

- Cisco Packet Tracer
- 3 Routers (Cisco 2911 — built-in 3× GigabitEthernet ports: `Gig0/0`, `Gig0/1`, `Gig0/2`)
- 3 Switches (Cisco 2960-24TT)
- 6 End Devices (`PC0` to `PC5`)
- Network Cables (Copper Straight-Through and Copper Cross-Over)

## Network Topology

```
              RIP Network (Cisco 2911)

PC0     PC1             PC2     PC3             PC4     PC5
 |       |               |       |               |       |
 +---+---+               +---+---+               +---+---+
     |                       |                       |
  Switch0                  Switch1                 Switch2
     |                       |                       |
  Gig0/0                   Gig0/0                  Gig0/0
     |                       |                       |
  Router0                  Router1                 Router2
(192.168.1.1)           (192.168.2.1)           (192.168.3.1)
     |                       |                       |
  Gig0/1------------------Gig0/1                  Gig0/1
(192.168.12.1)          (192.168.12.2)               |
     |                       |                       |
     +-------Gig0/2----+Gig0/1--------Gig0/1-----+
           (192.168.23.1)      (192.168.23.2)

Hop distances:
  Router0 → Router1: 1 hop
  Router1 → Router2: 1 hop
  Router0 → Router2: 2 hops
```

## Step-by-Step Configuration

### Part 1: Physical Topology Setup

#### Step 1: Add Devices

1. Add **3 Routers** (`2911` models: `Router0`, `Router1`, `Router2`) to Cisco Packet Tracer
2. Add **3 Switches** (`2960-24TT` models: `Switch0`, `Switch1`, `Switch2`)
3. Add **6 PCs** (`PC0`, `PC1`, `PC2`, `PC3`, `PC4`, `PC5` — two PCs per switch)

#### Step 2: Connect Devices

1. **PC to Switch connections** (Copper Straight-Through):
   - `PC0` Fa0 → `Switch0` Fa0/1
   - `PC1` Fa0 → `Switch0` Fa0/2
   - `PC2` Fa0 → `Switch1` Fa0/1
   - `PC3` Fa0 → `Switch1` Fa0/2
   - `PC4` Fa0 → `Switch2` Fa0/1
   - `PC5` Fa0 → `Switch2` Fa0/2

2. **Switch to Router connections** (Copper Straight-Through):
   - `Switch0` Gig0/1 → `Router0` Gig0/0
   - `Switch1` Gig0/1 → `Router1` Gig0/0
   - `Switch2` Gig0/1 → `Router2` Gig0/0

3. **Router to Router connections** (Copper Cross-Over / Auto-Connect):
   - `Router0` Gig0/1 ↔ `Router1` Gig0/1
   - `Router1` Gig0/2 ↔ `Router2` Gig0/1

#### Step 3: Verify Initial Setup

- Enable port labels via **Options → Preferences → Interface → Always Show Port Labels in Logical Workspace**
- Confirm port mappings match the topology before applying commands

---

### Part 2: Router Configuration

#### Router0 Configuration

**Step 1: Access CLI**

```cisco
Router>enable
Router#configure terminal
Router(config)#
```

**Step 2: Hostname**

```cisco
Router(config)#hostname Router0
Router0(config)#
```

**Step 3: Configure GigabitEthernet 0/0 (LAN to Switch0)**

```cisco
Router0(config)#interface gigabitethernet 0/0
Router0(config-if)#ip address 192.168.1.1 255.255.255.0
Router0(config-if)#no shutdown
Router0(config-if)#exit
```

**Step 4: Configure GigabitEthernet 0/1 (WAN to Router1)**

```cisco
Router0(config)#interface gigabitethernet 0/1
Router0(config-if)#ip address 192.168.12.1 255.255.255.0
Router0(config-if)#no shutdown
Router0(config-if)#exit
```

**Step 5: Enable RIPv2**

```cisco
Router0(config)#router rip
Router0(config-router)#version 2
Router0(config-router)#network 192.168.1.0
Router0(config-router)#network 192.168.12.0
Router0(config-router)#no auto-summary
Router0(config-router)#exit
Router0(config)#
```

**Step 6: Save Configuration**

```cisco
Router0(config)#end
Router0#copy running-config startup-config
```

---

#### Router1 Configuration

**Step 1: Enable and Configure**

```cisco
Router>enable
Router#configure terminal
Router(config)#hostname Router1
Router1(config)#
```

**Step 2: LAN Interface (to Switch1)**

```cisco
Router1(config)#interface gigabitethernet 0/0
Router1(config-if)#ip address 192.168.2.1 255.255.255.0
Router1(config-if)#no shutdown
Router1(config-if)#exit
```

**Step 3: WAN Interface to Router0**

```cisco
Router1(config)#interface gigabitethernet 0/1
Router1(config-if)#ip address 192.168.12.2 255.255.255.0
Router1(config-if)#no shutdown
Router1(config-if)#exit
```

**Step 4: WAN Interface to Router2**

```cisco
Router1(config)#interface gigabitethernet 0/2
Router1(config-if)#ip address 192.168.23.1 255.255.255.0
Router1(config-if)#no shutdown
Router1(config-if)#exit
```

**Step 5: Enable RIPv2**

```cisco
Router1(config)#router rip
Router1(config-router)#version 2
Router1(config-router)#network 192.168.2.0
Router1(config-router)#network 192.168.12.0
Router1(config-router)#network 192.168.23.0
Router1(config-router)#no auto-summary
Router1(config-router)#exit
Router1(config)#
```

**Step 6: Save Configuration**

```cisco
Router1(config)#end
Router1#copy running-config startup-config
```

---

#### Router2 Configuration

**Step 1: Enable and Configure**

```cisco
Router>enable
Router#configure terminal
Router(config)#hostname Router2
Router2(config)#
```

**Step 2: LAN Interface (to Switch2)**

```cisco
Router2(config)#interface gigabitethernet 0/0
Router2(config-if)#ip address 192.168.3.1 255.255.255.0
Router2(config-if)#no shutdown
Router2(config-if)#exit
```

**Step 3: WAN Interface to Router1**

```cisco
Router2(config)#interface gigabitethernet 0/1
Router2(config-if)#ip address 192.168.23.2 255.255.255.0
Router2(config-if)#no shutdown
Router2(config-if)#exit
```

**Step 4: Enable RIPv2**

```cisco
Router2(config)#router rip
Router2(config-router)#version 2
Router2(config-router)#network 192.168.3.0
Router2(config-router)#network 192.168.23.0
Router2(config-router)#no auto-summary
Router2(config-router)#exit
Router2(config)#
```

**Step 5: Save Configuration**

```cisco
Router2(config)#end
Router2#copy running-config startup-config
```

---

### Part 3: Configure End Devices (6 PCs)

Click each **PC → Desktop → IP Configuration** and set **Static** IP:

#### LAN 1 (Connected to Switch0 / Router0)

- **PC0**:
  - IP Address: `192.168.1.10`
  - Subnet Mask: `255.255.255.0`
  - Default Gateway: `192.168.1.1`

- **PC1**:
  - IP Address: `192.168.1.11`
  - Subnet Mask: `255.255.255.0`
  - Default Gateway: `192.168.1.1`

#### LAN 2 (Connected to Switch1 / Router1)

- **PC2**:
  - IP Address: `192.168.2.10`
  - Subnet Mask: `255.255.255.0`
  - Default Gateway: `192.168.2.1`

- **PC3**:
  - IP Address: `192.168.2.11`
  - Subnet Mask: `255.255.255.0`
  - Default Gateway: `192.168.2.1`

#### LAN 3 (Connected to Switch2 / Router2)

- **PC4**:
  - IP Address: `192.168.3.10`
  - Subnet Mask: `255.255.255.0`
  - Default Gateway: `192.168.3.1`

- **PC5**:
  - IP Address: `192.168.3.11`
  - Subnet Mask: `255.255.255.0`
  - Default Gateway: `192.168.3.1`

**Verification for PC0:**
- Open **PC0** → **Desktop** → **Command Prompt**
- Run: `ping 192.168.1.1`
- Expected: 4 replies from `192.168.1.1`

---

### Part 4: Verify RIP Configuration

#### Wait for RIP Convergence

- **Initial state**: Each router knows only directly connected networks
- **After 30 seconds**: First RIP update sent
- **After ~90 seconds**: Convergence complete (all routes learned)

#### Check RIP Database

```cisco
Router0#show ip rip database
```

**Expected Output:**

```
     192.168.2.0/24    [1] via 192.168.12.2, 00:00:12, GigabitEthernet0/1
     192.168.3.0/24    [2] via 192.168.12.2, 00:00:12, GigabitEthernet0/1
     192.168.23.0/24   [1] via 192.168.12.2, 00:00:08, GigabitEthernet0/1
```

#### View RIP Routing Table

```cisco
Router0#show ip route rip
```

**Expected Output:**

```
     192.168.2.0/24 [120/1] via 192.168.12.2, 00:00:25, GigabitEthernet0/1
     192.168.3.0/24 [120/2] via 192.168.12.2, 00:00:25, GigabitEthernet0/1
     192.168.23.0/24 [120/1] via 192.168.12.2, 00:00:28, GigabitEthernet0/1
```

**Note:**
- **[120/1]** means: Administrative Distance = 120 (RIP default), Hop count = 1
- **[120/2]** means: Hop count = 2 (through intermediate router `Router1`)

#### View All Routes

```cisco
Router0#show ip route
```

#### Check RIP Configuration

```cisco
Router0#show running-config | section rip
```

#### Detailed RIP Process Information

```cisco
Router0#show ip protocols
```

**Expected Output:**

```
Routing Protocol is "rip"
  Sending updates every 30 seconds, next due in 25 seconds
  Invalid after 180 seconds, hold down 180, flushed after 240
  Outgoing update filter list for all interfaces is not set
  Incoming update filter list for all interfaces is not set
  Redistributing: rip
  Default version control: send version 2, receive version 2
    Interface             Send  Recv  Triggered RIP
    GigabitEthernet0/0    2     2
    GigabitEthernet0/1    2     2
```

---

### Part 5: Testing Connectivity

#### Test from PC0

1. Click **PC0 → Desktop → Command Prompt**
2. Test connectivity:

```cmd
ping 192.168.1.1          # Gateway Router0 (responds immediately)
ping 192.168.1.11         # PC1 on same LAN
ping 192.168.2.10         # PC2 (via Router1) - 1 router hop away
ping 192.168.3.10         # PC4 (via Router1 → Router2) - 2 router hops away
```

#### Trace Route Test

```cmd
tracert 192.168.3.10          # Shows path: PC0 → Router0 → Router1 → Router2 → PC4
```

#### Monitor RIP Updates in Real-time

```cisco
Router0#debug ip rip
```

Stop debugging with:

```cisco
Router0#undebug all
```

#### Check Network Traffic in Simulation Mode

1. Switch to **Simulation Mode** (bottom-right) in Cisco Packet Tracer
2. Click **Edit Filters** and select **RIP** (UDP port 520)
3. Click **Capture / Forward** to step through RIP updates between routers

---

### Part 6: Observe RIP Behavior

#### Monitor Convergence Time

```cisco
Router0#debug ip rip events
```

Observe initial RIP startup, route advertisements received, and convergence timing.

#### Test Link Failure

1. Click on the link between `Router1` (`Gig0/2`) and `Router2` (`Gig0/1`)
2. Click the **"X"** tool to disconnect the link
3. Observe on `Router0`:

```cisco
Router0#show ip route rip
```

4. Notice routes to `192.168.3.0/24` enter hold-down and disappear after the flush timer expires
5. Reconnect the link (`Router1` `Gig0/2` ↔ `Router2` `Gig0/1`) and observe reconvergence

---

## Configuration Summary Table

| Device | Interface | IP Address | Subnet Mask | Purpose |
| --- | --- | --- | --- | --- |
| Router0 | Gig0/0 | 192.168.1.1 | 255.255.255.0 | LAN 1 Gateway (`Switch0`) |
| Router0 | Gig0/1 | 192.168.12.1 | 255.255.255.0 | WAN to `Router1` |
| Router1 | Gig0/0 | 192.168.2.1 | 255.255.255.0 | LAN 2 Gateway (`Switch1`) |
| Router1 | Gig0/1 | 192.168.12.2 | 255.255.255.0 | WAN to `Router0` |
| Router1 | Gig0/2 | 192.168.23.1 | 255.255.255.0 | WAN to `Router2` |
| Router2 | Gig0/0 | 192.168.3.1 | 255.255.255.0 | LAN 3 Gateway (`Switch2`) |
| Router2 | Gig0/1 | 192.168.23.2 | 255.255.255.0 | WAN to `Router1` |
| PC0 | Fa0 | 192.168.1.10 | 255.255.255.0 | LAN 1 Host 1 (GW: `192.168.1.1`) |
| PC1 | Fa0 | 192.168.1.11 | 255.255.255.0 | LAN 1 Host 2 (GW: `192.168.1.1`) |
| PC2 | Fa0 | 192.168.2.10 | 255.255.255.0 | LAN 2 Host 1 (GW: `192.168.2.1`) |
| PC3 | Fa0 | 192.168.2.11 | 255.255.255.0 | LAN 2 Host 2 (GW: `192.168.2.1`) |
| PC4 | Fa0 | 192.168.3.10 | 255.255.255.0 | LAN 3 Host 1 (GW: `192.168.3.1`) |
| PC5 | Fa0 | 192.168.3.11 | 255.255.255.0 | LAN 3 Host 2 (GW: `192.168.3.1`) |

---

## RIP Configuration Commands Reference

```cisco
router rip                            # Enable RIP routing
version 2                             # Use RIPv2 (classless)
network <network-address>             # Advertise directly connected network via RIP
no auto-summary                       # Disable automatic classful summarization
show ip rip database                  # View RIP routing database
show ip route rip                     # View RIP-learned routes
show ip protocols                     # Show RIP process details
debug ip rip                          # Debug RIP updates
debug ip rip events                   # Debug RIP events
undebug all                           # Stop debugging
```

---

## RIP Timers

| Timer | Default | Purpose |
| --- | --- | --- |
| Update | 30 sec | Interval for sending routing updates |
| Invalid | 180 sec | Mark route as invalid if no update received |
| Holddown | 180 sec | Wait before accepting a worse/different metric |
| Flush | 240 sec | Remove unreachable route from routing table |

---

## Expected Results

✓ All routers (`Router0`, `Router1`, `Router2`) receive RIPv2 updates at 30-second intervals

✓ Routes are learned with accurate hop counts (`[120/1]` and `[120/2]`)

✓ All PCs (`PC0–PC5`) can ping each other across all three subnets

✓ Full convergence completes within 90–180 seconds

✓ Routing metric relies strictly on hop count

✓ Demonstrates slower convergence compared to OSPF

## Comparison: RIP vs OSPF

| Feature | RIP | OSPF |
| --- | --- | --- |
| Algorithm | Bellman-Ford | Dijkstra (SPF) |
| Metric | Hop count | Bandwidth-based cost |
| Max Hops | 15 | Unlimited (effectively) |
| Update Interval | 30 sec (periodic) | Event-driven (triggered) |
| Convergence Time | Slow (minutes) | Fast (seconds) |
| Update Type | Periodic routing table updates | Link-State Advertisements (LSAs) |
| Scalability | Small networks | Large enterprise networks |

## Troubleshooting

| Issue | Solution |
| --- | --- |
| `%Invalid interface type and number` | Cisco 2911 routers use `gigabitethernet 0/0`, `0/1`, `0/2` instead of `fastethernet` or `serial` |
| Routes not appearing | Wait 90+ seconds for convergence; verify `network` statements; check `show ip interface brief` shows `up/up` |
| Wrong hop count | Verify topology links (`Router0` ↔ `Router1` ↔ `Router2`); check all routers have `router rip` enabled |
| Cannot ping remote network | Verify PC Default Gateway (`192.168.1.1`, `192.168.2.1`, or `192.168.3.1`); confirm `no shutdown` on all router ports |
| Update messages not received | Verify `version 2` and `no auto-summary` are configured on all three routers |

## Lab Report Submission Checklist

- [ ] Network topology diagram with IP addresses (`Router0–Router2`, `Switch0–Switch2`, `PC0–PC5`)
- [ ] RIPv2 configuration on all routers
- [ ] `show ip rip database` output from each router
- [ ] `show ip route` outputs showing hop counts (`[120/1]`, `[120/2]`)
- [ ] Ping test results across all LANs (`PC0` to `PC2` and `PC4`)
- [ ] Traceroute (`tracert`) results
- [ ] `debug ip rip` output screenshots
- [ ] Convergence time observation
- [ ] Link failure and recovery test results
- [ ] RIP vs OSPF comparison analysis

## Learning Outcomes

After completing this experiment, you will understand:

- ✓ Distance-vector routing mechanism
- ✓ How RIP uses hop count as its metric
- ✓ RIPv2 features and configuration on Cisco 2911 routers
- ✓ RIP convergence and timers
- ✓ Advantages and limitations of RIP
- ✓ Practical troubleshooting of RIP networks
- ✓ When to use RIP vs link-state protocols like OSPF

## References

- RFC 2453 (RIPv2 Specification)
- Cisco IOS IP Routing: RIP Configuration Guide
- Cisco Packet Tracer Documentation

---
**Note:** Save your .pkt file frequently. Document convergence time and route changes for analysis.
