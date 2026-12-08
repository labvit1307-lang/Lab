# RIP Configuration Commands (Cisco 2911 with GigabitEthernet)

> **Updated for:** Cisco 2911 routers, 2960 Switches, 6 PCs (PC0–PC5), GigabitEthernet cables, RIPv2
>
> **Key Points:**
> - No `clock rate` configuration needed (GigabitEthernet is symmetric)
> - 2 PCs per LAN (instead of 1)
> - Hop count metric (1 per router hop)
> - 30-second update interval

---

## Part 1: Router Interface Configuration

### Router0 (Top Router)

```cisco
enable
configure terminal

hostname Router0

interface gigabitethernet 0/0
 ip address 192.168.1.1 255.255.255.0
 no shutdown
 exit

interface gigabitethernet 0/1
 ip address 192.168.12.1 255.255.255.0
 no shutdown
 exit

end
write memory
```

---

### Router1 (Middle Router)

```cisco
enable
configure terminal

hostname Router1

interface gigabitethernet 0/0
 ip address 192.168.2.1 255.255.255.0
 no shutdown
 exit

interface gigabitethernet 0/1
 ip address 192.168.12.2 255.255.255.0
 no shutdown
 exit

interface gigabitethernet 0/2
 ip address 192.168.23.1 255.255.255.0
 no shutdown
 exit

end
write memory
```

---

### Router2 (Bottom Router)

```cisco
enable
configure terminal

hostname Router2

interface gigabitethernet 0/0
 ip address 192.168.3.1 255.255.255.0
 no shutdown
 exit

interface gigabitethernet 0/1
 ip address 192.168.23.2 255.255.255.0
 no shutdown
 exit

end
write memory
```

---

## Part 2: RIPv2 Configuration

### Router0

```cisco
enable
configure terminal

router rip
 version 2
 network 192.168.1.0
 network 192.168.12.0
 no auto-summary
 exit

end
write memory
```

---

### Router1

```cisco
enable
configure terminal

router rip
 version 2
 network 192.168.2.0
 network 192.168.12.0
 network 192.168.23.0
 no auto-summary
 exit

end
write memory
```

---

### Router2

```cisco
enable
configure terminal

router rip
 version 2
 network 192.168.3.0
 network 192.168.23.0
 no auto-summary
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

### Quick Check: All Interfaces UP

```cisco
Router0#show ip interface brief
```

Expected: All interfaces show `up | up`

---

### View RIP Database

```cisco
Router0#show ip rip database
```

**Expected Output:**
```
     192.168.2.0/24    [1] via 192.168.12.2, 00:00:12, GigabitEthernet0/1
     192.168.3.0/24    [2] via 192.168.12.2, 00:00:12, GigabitEthernet0/1
     192.168.23.0/24   [1] via 192.168.12.2, 00:00:08, GigabitEthernet0/1
```

---

### View RIP Routes in Routing Table

```cisco
Router0#show ip route rip
```

**Expected Output:**
```
     192.168.2.0/24 [120/1] via 192.168.12.2, 00:00:25, GigabitEthernet0/1
     192.168.3.0/24 [120/2] via 192.168.12.2, 00:00:25, GigabitEthernet0/1
     192.168.23.0/24 [120/1] via 192.168.12.2, 00:00:28, GigabitEthernet0/1
```

**Metric Explanation:**
- `[120/1]` = AD 120, Hop count 1
- `[120/2]` = AD 120, Hop count 2 (through 1 intermediate router)

---

### Display All Routes

```cisco
Router0#show ip route
```

---

### Check RIP Configuration

```cisco
Router0#show running-config | section rip
```

---

### Display RIP Process Details

```cisco
Router0#show ip protocols
```

**Expected Output:**
```
Routing Protocol is "rip"
  Sending updates every 30 seconds, next due in 25 seconds
  Invalid after 180 seconds, hold down 180, flushed after 240
  Default version control: send version 2, receive version 2
    Interface             Send  Recv  Triggered RIP
    GigabitEthernet0/0    2     2
    GigabitEthernet0/1    2     2
```

---

### View All Running Configuration

```cisco
Router0#show running-config
```

---

### View Startup Configuration

```cisco
Router0#show startup-config
```

---

## Part 5: End-to-End Connectivity Tests

### From PC0

```cmd
ping 192.168.1.1          # Local gateway (immediate response)
ping 192.168.1.11         # PC1 on same LAN
ping 192.168.2.10         # PC2 (1 hop: Router0 → Router1)
ping 192.168.3.10         # PC4 (2 hops: Router0 → Router1 → Router2)
ping 192.168.2.11         # PC3
ping 192.168.3.11         # PC5
tracert 192.168.3.10      # Trace path
```

**Expected:** All pings succeed; tracert shows 4 hops total.

---

### From PC2

```cmd
ping 192.168.2.1          # Local gateway
ping 192.168.1.10         # PC0 (via Router0)
ping 192.168.3.10         # PC4 (via Router2)
tracert 192.168.1.11      # Trace path to PC1
```

---

### From PC4

```cmd
ping 192.168.3.1          # Local gateway
ping 192.168.1.11         # PC1 (2 hops: Router2 → Router1 → Router0)
ping 192.168.2.11         # PC3 (1 hop: Router2 → Router1)
tracert 192.168.1.10      # Trace path
```

---

## Part 6: Debugging & Monitoring

### Monitor RIP Updates in Real-time

```cisco
Router0#debug ip rip
```

You'll see all RIP update messages, including:
- Updates sent every 30 seconds
- Routes learned from neighbors
- Metric values

**Stop debugging:**
```cisco
Router0#undebug all
```

---

### Monitor RIP Events (Startup, Convergence)

```cisco
Router0#debug ip rip events
```

Observe:
- RIP process startup
- Neighbor discoveries
- Route convergence
- Timer events

---

### View Neighbor Information

```cisco
Router0#show ip protocols
```

Shows interfaces running RIP and their send/receive versions.

---

## Part 7: Troubleshooting Commands

### Check Specific Interface Status

```cisco
Router0#show ip interface gigabitethernet 0/1
```

Verify:
- IP address assigned
- Line protocol is UP
- MTU and encapsulation

---

### Reset RIP Process (if needed)

```cisco
Router0#clear ip rip process
Router0#(confirm with 'Y')
```

---

### Display Interface Statistics

```cisco
Router0#show interface gigabitethernet 0/1
```

---

### Check ARP Table (neighbor MAC addresses)

```cisco
Router0#show arp
```

---

### Display Routing Updates Sent/Received

```cisco
Router0#show ip protocols
```

---

## Part 8: Link Failure Testing

### Simulate Link Failure (via CLI)

**Disable interface on Router1:**
```cisco
Router1#configure terminal
Router1(config)#interface gigabitethernet 0/2
Router1(config-if)#shutdown
Router1(config-if)#exit
Router1(config)#exit
```

**Observe on Router0:**
```cisco
Router0#show ip route rip
```

Routes to `192.168.3.0/24` will:
1. Become unreachable (metric = 16)
2. Enter hold-down for 180 seconds
3. Flush after 240 seconds

**Re-enable the interface:**
```cisco
Router1#configure terminal
Router1(config)#interface gigabitethernet 0/2
Router1(config-if)#no shutdown
Router1(config-if)#exit
Router1(config)#exit
```

**Observe on Router0:**
```cisco
Router0#show ip route rip
```

Routes reappear within 30 seconds (next RIP update).

---

## Common Issues & Solutions

| Issue | Solution |
|-------|----------|
| Routes not appearing after 90 seconds | Check `show ip interface brief` (all UP?); Verify `network` commands match subnets; Check `show ip protocols` |
| Ping fails between PCs | Verify default gateway on PCs; Check `show ip route` for missing routes; Run `no shutdown` on interfaces |
| Wrong hop count in routing table | Verify router topology is linear (R0 ↔ R1 ↔ R2); Check all routers have RIP enabled |
| Cannot see RIP debug output | Run `debug ip rip` on the correct router; Check `undebug all` hasn't disabled it |
| Interface shows `down` | Check cable connections; Run `no shutdown` on the interface; Verify no `shutdown` in config |
| RIP updates every 60 seconds (not 30) | This is normal if interfaces are connected; RIP may suppress updates if no changes detected |

---

## RIP Convergence Timeline

| Time | Event |
|------|-------|
| 0–30 sec | Routers exchange initial updates (each learns 1-hop neighbors) |
| 30–60 sec | 2-hop routes learned (Router0 learns about Router2) |
| 60–90 sec | Full convergence; all routes present in all routing tables |
| Each 30 sec after | Periodic updates maintain routes; timers reset |
| If link fails | Routes marked unreachable (metric 16); hold-down timer started |
| 180+ sec after failure | Routes flushed from routing table if no update received |

---

## RIP Timers Reference

| Timer | Default | Description |
|-------|---------|-------------|
| **Update** | 30 seconds | How often RIP sends full routing table updates |
| **Invalid** | 180 seconds | Mark route as unreachable if no update in this time |
| **Hold-down** | 180 seconds | Don't accept worse route during this period |
| **Flush** | 240 seconds | Remove unreachable route from table if no update |

---

## Key Configuration Elements

### Why `no auto-summary`?

- **Disables** automatic route aggregation
- Allows classless subnetting (CIDR)
- Necessary for non-standard subnets
- **Recommended** for all modern RIP deployments

### Why `version 2`?

- **Supports** VLSM and CIDR
- **Sends** subnet masks in updates
- **Uses** multicast (224.0.0.9) instead of broadcast
- **More efficient** than RIPv1

### Why all three networks?

- Each router must advertise **all directly connected networks**
- Other routers learn these via RIP updates
- Gradual learning builds complete routing topology

