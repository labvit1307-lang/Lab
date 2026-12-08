# Experiment 8: Dynamic Routing Deployment via Single-Area OSPFv2

## Objective
To implement Open Shortest Path First (OSPF) dynamic routing protocol in a single area network, understand how OSPF discovers routes, and verify multi-hop connectivity between routers.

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

## Equipment Required
- Cisco Packet Tracer
- 3-4 Routers (Cisco 2811 or higher)
- End Devices (PCs or Servers)
- Network Cables
- Serial/Ethernet interfaces

## Network Topology

```
        Area 0 (Backbone)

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
```

## Step-by-Step Configuration

### Part 1: Physical Topology Setup in Cisco Packet Tracer

#### Step 1: Add Devices
1. Add **3 Routers** (2811 models)
2. Add **3 PCs** (one connected to each router)
3. Add required modules:
   - Each router needs **WIC-2T (Serial interface module)** if not present
   - Click on router → Add Module → WIC-2T

#### Step 2: Connect Devices
1. Connect PC1 to Router1 Fa0/0 (Copper Straight-Through cable)
2. Connect PC2 to Router2 Fa0/0 (Copper Straight-Through cable)
3. Connect PC3 to Router3 Fa0/0 (Copper Straight-Through cable)

4. Connect routers with Serial cables (DCE/DTE):
   - Router1 S0/0/0 → Router2 S0/0/0
   - Router2 S0/0/1 → Router3 S0/0/1

#### Step 3: Verify Connections
- All cables should show **green lights**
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

**Step 3: Configure Fast Ethernet Interface (LAN)**
```
Router1(config)#interface fastethernet 0/0
Router1(config-if)#ip address 192.168.1.1 255.255.255.0
Router1(config-if)#no shutdown
Router1(config-if)#exit
```

**Step 4: Configure Serial Interface (WAN to Router2)**
```
Router1(config)#interface serial 0/0/0
Router1(config-if)#ip address 192.168.12.1 255.255.255.0
Router1(config-if)#clock rate 64000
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
Router1(config)#exit
Router1#copy running-config startup-config
```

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
Router2(config)#exit
Router2#copy running-config startup-config
```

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
Router3(config)#exit
Router3#copy running-config startup-config
```

---

### Part 3: Configure End Devices (PCs)

#### PC1 Configuration
1. Right-click **PC1** → Desktop → IP Configuration
2. Static IP:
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

### Part 4: Verify OSPF Configuration

#### Wait for OSPF Convergence
- Wait **30-60 seconds** for routers to discover each other
- Check router console for OSPF neighbor messages

#### Check OSPF Status on Router1
```
Router1#show ip ospf neighbor
```

**Expected Output:**
```
Neighbor ID    Pri   State     Dead Time   Address        Interface
192.168.2.1     0   FULL/  -    00:00:35   192.168.12.2   Serial0/0/0
```

#### View OSPF Routing Table
```
Router1#show ip route ospf
```

**Expected Output:**
```
     192.168.2.0/24 [110/65] via 192.168.12.2, 00:00:25, Serial0/0/0
     192.168.3.0/24 [110/129] via 192.168.12.2, 00:00:25, Serial0/0/0
     192.168.23.0/24 [110/128] via 192.168.12.2, 00:00:25, Serial0/0/0
```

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

#### Test from PC1
1. Click on **PC1** → Desktop → Command Prompt
2. Test local network:
   ```
   ping 192.168.1.1          # Ping default gateway
   ```
3. Test remote networks:
   ```
   ping 192.168.2.10         # PC2 (via Router2)
   ping 192.168.3.10         # PC3 (via Router2→Router3)
   ```

#### Trace Route Test
```
tracert 192.168.3.10          # Shows path: PC1→R1→R2→R3→PC3
```

#### Advanced OSPF Verification

**View OSPF Topology Database:**
```
Router1#show ip ospf database
```

**View OSPF Neighbors on All Interfaces:**
```
Router2#show ip ospf neighbor detail
```

**Check Interface OSPF Status:**
```
Router1#show ip ospf interface serial 0/0/0
```

---

## Configuration Summary Table

| Device | Interface | IP Address | Subnet Mask | Function |
|--------|-----------|-----------|------------|----------|
| Router1 | Fa0/0 | 192.168.1.1 | 255.255.255.0 | LAN |
| Router1 | S0/0/0 | 192.168.12.1 | 255.255.255.0 | WAN to R2 |
| Router2 | Fa0/0 | 192.168.2.1 | 255.255.255.0 | LAN |
| Router2 | S0/0/0 | 192.168.12.2 | 255.255.255.0 | WAN to R1 |
| Router2 | S0/0/1 | 192.168.23.1 | 255.255.255.0 | WAN to R3 |
| Router3 | Fa0/0 | 192.168.3.1 | 255.255.255.0 | LAN |
| Router3 | S0/0/1 | 192.168.23.2 | 255.255.255.0 | WAN to R2 |
| PC1 | Fa0/0 | 192.168.1.10 | 255.255.255.0 | - |
| PC2 | Fa0/0 | 192.168.2.10 | 255.255.255.0 | - |
| PC3 | Fa0/0 | 192.168.3.10 | 255.255.255.0 | - |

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
