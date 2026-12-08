# Experiment 9: Dynamic Routing Deployment via RIP (Routing Information Protocol)

## Objective
To implement Routing Information Protocol (RIP) dynamic routing, understand distance-vector routing mechanism, and compare RIP behavior with OSPF in a multi-router network.

## Concepts

### What is RIP?
- **RIP**: Routing Information Protocol
- **Type**: Distance-Vector routing protocol
- **Versions**: RIPv1 (classful), RIPv2 (classless)
- **Metric**: Hop count (1-15 hops, max 15)
- **Update Interval**: 30 seconds (broadcasts entire routing table)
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
| Routing Updates | Broadcast | Multicast |
| Classful/Classless | Classful only | Classless (CIDR) |
| Authentication | None | Supported |
| VLSM Support | No | Yes |

## Equipment Required
- Cisco Packet Tracer
- 3-4 Routers (Cisco 2811 or higher)
- End Devices (PCs or Servers)
- Network Cables (Ethernet, Serial)
- Serial interface modules (WIC-2T)

## Network Topology

```
        RIP Network

PC1          PC2          PC3
 |            |            |
Fa0/0        Fa0/0        Fa0/0
 |            |            |
Router1      Router2      Router3
(192.168.1.1)(192.168.2.1)(192.168.3.1)
 |            |            |
S0/0/0-------S0/0/0       S0/0/0
(192.168.12.1)(192.168.12.2)|
              |           |
              S0/0/1------S0/0/1
              (192.168.23.1)(192.168.23.2)

Hop distances:
R1→R2: 1 hop
R2→R3: 1 hop
R1→R3: 2 hops
```

## Step-by-Step Configuration

### Part 1: Physical Topology Setup

#### Step 1: Add Devices
1. Add **3 Routers** (2811 models) to Cisco Packet Tracer
2. Add **3 PCs** (one per router)
3. Add **WIC-2T modules** to each router for serial interfaces
   - Right-click router → Add Module → WIC-2T

#### Step 2: Connect Devices
1. **PC to Router connections** (Copper Straight-Through):
   - PC1 → Router1 Fa0/0
   - PC2 → Router2 Fa0/0
   - PC3 → Router3 Fa0/0

2. **Router to Router connections** (Serial DCE/DTE):
   - Router1 S0/0/0 ↔ Router2 S0/0/0
   - Router2 S0/0/1 ↔ Router3 S0/0/1

#### Step 3: Verify Initial Setup
- All cables should show **green lights**
- Wait 2-3 minutes for devices to initialize

---

### Part 2: Router Configuration

#### Router1 Configuration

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

**Step 3: Configure Fast Ethernet (LAN)**
```
Router1(config)#interface fastethernet 0/0
Router1(config-if)#ip address 192.168.1.1 255.255.255.0
Router1(config-if)#no shutdown
Router1(config-if)#exit
```

**Step 4: Configure Serial Interface (to Router2)**
```
Router1(config)#interface serial 0/0/0
Router1(config-if)#ip address 192.168.12.1 255.255.255.0
Router1(config-if)#clock rate 64000
Router1(config-if)#no shutdown
Router1(config-if)#exit
```

**Step 5: Enable RIPv2**
```
Router1(config)#router rip
Router1(config-router)#version 2
Router1(config-router)#network 192.168.1.0
Router1(config-router)#network 192.168.12.0
Router1(config-router)#no auto-summary
Router1(config-router)#exit
Router1(config)#
```

**Step 6: Save Configuration**
```
Router1(config)#exit
Router1#copy running-config startup-config
```

---

#### Router2 Configuration

**Step 1: Enable and Configure**
```
Router>enable
Router#configure terminal
Router(config)#hostname Router2
Router2(config)#
```

**Step 2: LAN Interface**
```
Router2(config)#interface fastethernet 0/0
Router2(config-if)#ip address 192.168.2.1 255.255.255.0
Router2(config-if)#no shutdown
Router2(config-if)#exit
```

**Step 3: Serial Interface to Router1**
```
Router2(config)#interface serial 0/0/0
Router2(config-if)#ip address 192.168.12.2 255.255.255.0
Router2(config-if)#no shutdown
Router2(config-if)#exit
```

**Step 4: Serial Interface to Router3**
```
Router2(config)#interface serial 0/0/1
Router2(config-if)#ip address 192.168.23.1 255.255.255.0
Router2(config-if)#clock rate 64000
Router2(config-if)#no shutdown
Router2(config-if)#exit
```

**Step 5: Enable RIPv2**
```
Router2(config)#router rip
Router2(config-router)#version 2
Router2(config-router)#network 192.168.2.0
Router2(config-router)#network 192.168.12.0
Router2(config-router)#network 192.168.23.0
Router2(config-router)#no auto-summary
Router2(config-router)#exit
Router2(config)#
```

**Step 6: Save Configuration**
```
Router2(config)#exit
Router2#copy running-config startup-config
```

---

#### Router3 Configuration

**Step 1: Enable and Configure**
```
Router>enable
Router#configure terminal
Router(config)#hostname Router3
Router3(config)#
```

**Step 2: LAN Interface**
```
Router3(config)#interface fastethernet 0/0
Router3(config-if)#ip address 192.168.3.1 255.255.255.0
Router3(config-if)#no shutdown
Router3(config-if)#exit
```

**Step 3: Serial Interface to Router2**
```
Router3(config)#interface serial 0/0/1
Router3(config-if)#ip address 192.168.23.2 255.255.255.0
Router3(config-if)#no shutdown
Router3(config-if)#exit
```

**Step 4: Enable RIPv2**
```
Router3(config)#router rip
Router3(config-router)#version 2
Router3(config-router)#network 192.168.3.0
Router3(config-router)#network 192.168.23.0
Router3(config-router)#no auto-summary
Router3(config-router)#exit
Router3(config)#
```

**Step 5: Save Configuration**
```
Router3(config)#exit
Router3#copy running-config startup-config
```

---

### Part 3: Configure End Devices (PCs)

#### PC1 Configuration
1. Right-click **PC1** → Desktop → IP Configuration
2. Set Static IP:
   - IP Address: 192.168.1.10
   - Subnet Mask: 255.255.255.0
   - Default Gateway: 192.168.1.1

#### PC2 Configuration
- IP Address: 192.168.2.10
- Subnet Mask: 255.255.255.0
- Default Gateway: 192.168.2.1

#### PC3 Configuration
- IP Address: 192.168.3.10
- Subnet Mask: 255.255.255.0
- Default Gateway: 192.168.3.1

---

### Part 4: Verify RIP Configuration

#### Wait for RIP Convergence
- **Initial state**: Each router knows only directly connected networks
- **After 30 seconds**: First RIP update broadcast
- **After ~90 seconds**: Convergence complete (all routes learned)
- Observe console messages as routes are exchanged

#### Check RIP Neighbors
```
Router1#show ip rip database
```

**Expected Output:**
```
     192.168.2.0/24    [1] via 192.168.12.2, 00:00:12, Serial0/0/0
     192.168.3.0/24    [2] via 192.168.12.2, 00:00:12, Serial0/0/0
     192.168.23.0/24   [1] via 192.168.12.2, 00:00:08, Serial0/0/0
```

#### View RIP Routing Table
```
Router1#show ip route rip
```

**Expected Output:**
```
     192.168.2.0/24 [120/1] via 192.168.12.2, 00:00:25, Serial0/0/0
     192.168.3.0/24 [120/2] via 192.168.12.2, 00:00:25, Serial0/0/0
     192.168.23.0/24 [120/1] via 192.168.12.2, 00:00:28, Serial0/0/0
```

**Note:** 
- **[120/1]** means: AD=120 (RIP default), Hop count=1
- **[120/2]** means: Hop count=2 (through intermediate router)

#### View All Routes
```
Router1#show ip route
```

#### Check RIP Configuration
```
Router1#show running-config | section rip
```

#### Detailed RIP Process Information
```
Router1#show ip protocols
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
    FastEthernet0/0       2     2
    Serial0/0/0           2     2
```

---

### Part 5: Testing Connectivity

#### Test from PC1
1. Click **PC1** → Desktop → Command Prompt
2. Test connectivity:
   ```
   ping 192.168.1.1          # Gateway (should respond immediately)
   ping 192.168.2.10         # PC2 (via Router2) - 1 hop away
   ping 192.168.3.10         # PC3 (via Router2→Router3) - 2 hops away
   ```

#### Trace Route Test
```
tracert 192.168.3.10          # Shows hops: PC1→R1→R2→R3→PC3
```

#### Monitor RIP Updates in Real-time
```
Router1#debug ip rip
```

Then send ping from PC1 to watch RIP process updates.
Stop debugging with:
```
Router1#undebug all
```

#### Check Network Traffic
1. Switch to **Simulation Mode** (bottom-right) in Cisco Packet Tracer
2. Click **Edit Filters** and select **RIP** (UDP port 520)
3. Click **Capture / Forward** to step through RIP updates between routers

---

### Part 6: Observe RIP Behavior

#### Monitor Convergence Time
```
Router1#debug ip rip events
```
Then restart router to observe:
- Initial RIP startup
- Route advertisements received
- Time to convergence

#### Test Link Failure
1. Click on serial link between R2 and R3
2. Click the "X" to disconnect
3. Observe on Router1:
   ```
   Router1#show ip route rip
   ```
4. Notice routes to 192.168.3.0 disappear after hold-down timer

5. Reconnect the link and observe convergence again

---

## Configuration Summary Table

| Device | Interface | IP Address | Subnet Mask | Purpose |
|--------|-----------|-----------|------------|---------|
| Router1 | Fa0/0 | 192.168.1.1 | 255.255.255.0 | LAN Network |
| Router1 | S0/0/0 | 192.168.12.1 | 255.255.255.0 | WAN to R2 |
| Router2 | Fa0/0 | 192.168.2.1 | 255.255.255.0 | LAN Network |
| Router2 | S0/0/0 | 192.168.12.2 | 255.255.255.0 | WAN to R1 |
| Router2 | S0/0/1 | 192.168.23.1 | 255.255.255.0 | WAN to R3 |
| Router3 | Fa0/0 | 192.168.3.1 | 255.255.255.0 | LAN Network |
| Router3 | S0/0/1 | 192.168.23.2 | 255.255.255.0 | WAN to R2 |
| PC1 | Fa0/0 | 192.168.1.10 | 255.255.255.0 | - |
| PC2 | Fa0/0 | 192.168.2.10 | 255.255.255.0 | - |
| PC3 | Fa0/0 | 192.168.3.10 | 255.255.255.0 | - |

---

## RIP Configuration Commands Reference

```
router rip                            # Enable RIP routing
version 2                             # Use RIPv2 (recommended)
network <network-address>             # Advertise network via RIP
no auto-summary                       # Disable automatic summarization
show ip rip database                  # View RIP routing database
show ip route rip                     # View RIP-learned routes
show ip protocols                     # Show RIP process details
debug ip rip                          # Debug RIP updates
debug ip rip events                   # Debug RIP events
undebug all                          # Stop debugging
```

---

## RIP Timers

| Timer | Default | Purpose |
|-------|---------|---------|
| Update | 30 sec | Interval for sending routing updates |
| Invalid | 180 sec | Mark route as invalid if no update received |
| Holddown | 180 sec | Wait before accepting different metric |
| Flush | 240 sec | Remove unreachable route from table |

---

## Expected Results

✓ All routers receive RIP updates at 30-second intervals
✓ Routes learned with correct hop count
✓ All PCs can ping each other (even multi-hop)
✓ Convergence takes 90-180 seconds
✓ Routing metric based on hop count
✓ Shows slower convergence compared to OSPF

## Comparison: RIP vs OSPF

| Feature | RIP | OSPF |
|---------|-----|------|
| Algorithm | Bellman-Ford | Dijkstra (SPF) |
| Metric | Hop count | Bandwidth-based cost |
| Max Hops | 15 | Unlimited (effectively) |
| Update Interval | 30 sec (periodic) | On demand (triggered) |
| Convergence Time | Slow (minutes) | Fast (seconds) |
| Update Type | Entire routing table | Link state only |
| Scalability | Small networks | Large networks |

## Troubleshooting

| Issue | Solution |
|-------|----------|
| Routes not appearing | Wait 90+ seconds for convergence; Verify network statements; Check serial interfaces are UP |
| Wrong hop count | Verify network topology; Check all routers have RIP enabled; Look for missing network statements |
| Cannot ping remote network | Check PC default gateway; Verify RIP convergence complete; Check routing table |
| Update messages not received | Verify RIP version 2; Check no auto-summary disabled; Verify interface is active |
| Slow convergence | Normal for RIP; Observe 30-sec update intervals; Compare with OSPF |

## Lab Report Submission Checklist

- [ ] Network topology diagram with IP addresses
- [ ] RIP configuration on all routers
- [ ] RIP database output from each router
- [ ] Routing tables (with hop counts)
- [ ] Ping test results (all PCs)
- [ ] Traceroute results
- [ ] RIP debug output screenshots
- [ ] Convergence time observation
- [ ] Link failure test results
- [ ] RIP vs OSPF comparison analysis
- [ ] Observations on convergence and metric behavior

## Learning Outcomes

After completing this experiment, you will understand:
- ✓ Distance-vector routing mechanism
- ✓ How RIP uses hop count as metric
- ✓ RIPv2 features and configuration
- ✓ RIP convergence and timers
- ✓ Advantages and limitations of RIP
- ✓ Practical troubleshooting of RIP networks
- ✓ When to use RIP vs modern protocols

## References
- RFC 2453 (RIPv2 Specification)
- Cisco RIP Configuration Guide
- Cisco Packet Tracer Documentation
- Routing Protocol Comparison

---
**Note:** Observe and document the slower convergence of RIP compared to OSPF (Experiment 8). This demonstrates why modern networks prefer link-state protocols.
