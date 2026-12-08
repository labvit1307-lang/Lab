# OSPF Configuration Commands (Cisco 2911 with GigabitEthernet)

> **Updated for:** Cisco 2911 routers, 2960 Switches, 6 PCs (PC0–PC5), GigabitEthernet cables
> 
> **Key Differences from Old Lab Manual:**
> - No `clock rate` configuration needed (GigabitEthernet is symmetric)
> - 2 PCs per LAN (instead of 1)
> - DR/BDR election on Ethernet links (not point-to-point)
> - Lower OSPF costs (1 per link vs. 64 for Serial)

---

## Part 1: Router Interface Configuration

### Router 1 (R1) - Top Router

```cisco
enable
configure terminal

hostname Router1

interface gigabitEthernet 0/0
 ip address 192.168.1.1 255.255.255.0
 no shutdown
 exit

interface gigabitEthernet 0/1
 ip address 192.168.12.1 255.255.255.0
 no shutdown
 exit

end
write memory
```

---

### Router 2 (R2) - Middle Router

```cisco
enable
configure terminal

hostname Router2

interface gigabitEthernet 0/0
 ip address 192.168.2.1 255.255.255.0
 no shutdown
 exit

interface gigabitEthernet 0/1
 ip address 192.168.12.2 255.255.255.0
 no shutdown
 exit

interface gigabitEthernet 0/2
 ip address 192.168.23.1 255.255.255.0
 no shutdown
 exit

end
write memory
```

---

### Router 3 (R3) - Bottom Router

```cisco
enable
configure terminal

hostname Router3

interface gigabitEthernet 0/0
 ip address 192.168.3.1 255.255.255.0
 no shutdown
 exit

interface gigabitEthernet 0/1
 ip address 192.168.23.2 255.255.255.0
 no shutdown
 exit

end
write memory
```

---

## Part 2: OSPF Configuration

### Router 1 (R1)

```cisco
enable
configure terminal

router ospf 1
 network 192.168.1.0 0.0.0.255 area 0
 network 192.168.12.0 0.0.0.255 area 0
 exit

end
write memory
```

---

### Router 2 (R2)

```cisco
enable
configure terminal

router ospf 1
 network 192.168.2.0 0.0.0.255 area 0
 network 192.168.12.0 0.0.0.255 area 0
 network 192.168.23.0 0.0.0.255 area 0
 exit

end
write memory
```

---

### Router 3 (R3)

```cisco
enable
configure terminal

router ospf 1
 network 192.168.3.0 0.0.0.255 area 0
 network 192.168.23.0 0.0.0.255 area 0
 exit

end
write memory
```

---

## Part 3: PC Configuration

Configure each PC with **Static IP** via Desktop → IP Configuration:

| PC | IP Address | Subnet Mask | Default Gateway |
|---|---|---|---|
| PC0 | 192.168.1.10 | 255.255.255.0 | 192.168.1.1 |
| PC1 | 192.168.1.11 | 255.255.255.0 | 192.168.1.1 |
| PC2 | 192.168.2.10 | 255.255.255.0 | 192.168.2.1 |
| PC3 | 192.168.2.11 | 255.255.255.0 | 192.168.2.1 |
| PC4 | 192.168.3.10 | 255.255.255.0 | 192.168.3.1 |
| PC5 | 192.168.3.11 | 255.255.255.0 | 192.168.3.1 |

---

## Part 4: Verification Commands

### Quick Verification

```cisco
Router1#show ip interface brief
```

Expected: All interfaces should show `up` and `up` (line protocol up).

---

### Check OSPF Neighbors

```cisco
Router1#show ip ospf neighbor
```

**Expected Output:**
```
Neighbor ID    Pri   State     Dead Time   Address        Interface
192.168.2.1     1   FULL/DR   00:00:35   192.168.12.2   GigabitEthernet0/1
```

**Note:** `FULL/DR` indicates a Designated Router (elected on Ethernet links).

---

### View OSPF Routes

```cisco
Router1#show ip route ospf
```

**Expected Output:**
```
     192.168.2.0/24 [110/2] via 192.168.12.2, 00:00:25, GigabitEthernet0/1
     192.168.3.0/24 [110/3] via 192.168.12.2, 00:00:25, GigabitEthernet0/1
     192.168.23.0/24 [110/2] via 192.168.12.2, 00:00:25, GigabitEthernet0/1
```

**Cost Explanation:**
- Each GigabitEthernet link has cost `1`
- Route to `192.168.3.0/24`: 3 hops = cost `3`

---

### Display All Routes

```cisco
Router1#show ip route
```

---

### Check OSPF Configuration

```cisco
Router1#show running-config | section ospf
```

---

### Display OSPF Process Info

```cisco
Router1#show ip ospf
```

---

### View OSPF Interface Details

```cisco
Router1#show ip ospf interface gigabitEthernet 0/1
```

**Expected details:**
- Interface: GigabitEthernet0/1
- Network Type: Broadcast
- Router ID, DR, BDR
- Hello interval: 10 seconds
- Dead interval: 40 seconds

---

### View OSPF Topology Database

```cisco
Router1#show ip ospf database
```

---

### Check Detailed Neighbor Info

```cisco
Router2#show ip ospf neighbor detail
```

---

## Part 5: End-to-End Connectivity Tests

### From PC0 (LAN 1)

```cmd
ping 192.168.1.1          # Local gateway
ping 192.168.2.10         # PC2 (remote)
ping 192.168.3.11         # PC5 (remote)
tracert 192.168.3.11      # Trace path
```

**Expected:** All pings succeed; tracert shows 4 hops.

---

### From PC2 (LAN 2)

```cmd
ping 192.168.2.1          # Local gateway
ping 192.168.1.10         # PC0 (remote)
ping 192.168.3.10         # PC4 (remote)
tracert 192.168.1.11      # Trace path
```

---

### From PC4 (LAN 3)

```cmd
ping 192.168.3.1          # Local gateway
ping 192.168.1.11         # PC1 (remote)
ping 192.168.2.11         # PC3 (remote)
tracert 192.168.1.10      # Trace path
```

---

## Part 6: Troubleshooting Commands

### Check if Interfaces Are Up

```cisco
Router1#show ip interface brief
```

Expected: All interfaces should show `up | up`

---

### Check Specific Interface Status

```cisco
Router1#show ip interface gigabitEthernet 0/1
```

---

### Restart OSPF Process (if needed)

```cisco
Router1#clear ip ospf process
Router1#(confirm with 'Y')
```

---

### Display Current Running Config

```cisco
Router1#show running-config
```

---

### Display Startup Config

```cisco
Router1#show startup-config
```

---

## Common Issues & Solutions

| Issue | Solution |
|-------|----------|
| Neighbors not showing in `FULL` state | Wait 30–40 seconds for convergence; Check all interfaces are `up` |
| Cannot ping remote network | Verify default gateway on PCs; Check routing table with `show ip route` |
| Routes not in OSPF table | Verify `network` commands match subnets; Check OSPF process ID is `1` |
| Interface shows `down` | Verify cable connections; Run `no shutdown` on the interface |
| DR/BDR not electing properly | Confirm OSPF priority and Router IDs; this is normal behavior on Ethernet |

---

## Key Differences: GigabitEthernet vs. Serial

| Feature | GigabitEthernet (This Lab) | Serial (Old Lab) |
|---------|---|---|
| **Cables** | Copper Straight-Through | Serial DTE/DCE |
| **Clock Rate** | Not needed | Required on DCE end |
| **Link Cost** | 1 per link | 64 per link |
| **Network Type** | Broadcast (DR/BDR elected) | Point-to-Point |
| **Routers** | Cisco 2911 | Cisco 2811 |
| **PCs per LAN** | 2 (via Switch) | 1 (direct) |
| **Speed** | 1 Gbps theoretical | Depends on config |

