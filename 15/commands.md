# Experiment 15: Subnetting Commands Reference

> **Updated for:** Cisco Packet Tracer with PT8200 and Cisco 2811 routers, GigabitEthernet/FastEthernet interfaces, 2 or 4 routers

---

## Part A: Basic Subnetting (Single Router Scenario)

### Quick Reference Table (Part A)

| Item | Subnet 1 | Subnet 2 |
|------|----------|----------|
| Network | 192.168.1.0/29 | 192.168.1.8/29 |
| Mask | 255.255.255.248 | 255.255.255.248 |
| Gateway (Router) | 192.168.1.1 | 192.168.1.9 |
| PC1 | 192.168.1.2 | 192.168.1.10 |
| PC2 | 192.168.1.3 | 192.168.1.11 |
| Broadcast | 192.168.1.7 | 192.168.1.15 |

### Router Configuration (Part A: PT8200)

```cisco
enable
configure terminal

interface GigabitEthernet0/0/0
 ip address 192.168.1.1 255.255.255.248
 no shutdown
 exit

interface GigabitEthernet0/0/1
 ip address 192.168.1.9 255.255.255.248
 no shutdown
 exit

end
write memory
```

**Verification:**
```cisco
Router0#show ip interface brief
```

Expected output:
```
Interface            IP-Address      OK? Method Status                Protocol
GigabitEthernet0/0/0 192.168.1.1     YES manual up                    up
GigabitEthernet0/0/1 192.168.1.9     YES manual up                    up
```

### PC Configuration (Part A)

**PC0:**
- IP Address: 192.168.1.2
- Subnet Mask: 255.255.255.248
- Default Gateway: 192.168.1.1

**PC1:**
- IP Address: 192.168.1.3
- Subnet Mask: 255.255.255.248
- Default Gateway: 192.168.1.1

**PC2:**
- IP Address: 192.168.1.10
- Subnet Mask: 255.255.255.248
- Default Gateway: 192.168.1.9

**PC3:**
- IP Address: 192.168.1.11
- Subnet Mask: 255.255.255.248
- Default Gateway: 192.168.1.9

### Testing Commands (Part A)

**From PC0, test within subnet:**
```cmd
ping 192.168.1.3
```

**From PC0, test cross-subnet:**
```cmd
ping 192.168.1.10
ping 192.168.1.11
```

**Traceroute:**
```cmd
tracert 192.168.1.10
```

---

## Part B: Advanced Multi-Router Subnetting

### IP Addressing Summary (Part B)

| Router | Subnet | Gateway | CIDR | Subnet Mask |
|--------|--------|---------|------|-------------|
| Router1 (HQ) | 192.168.0.0 | 192.168.0.1 | /25 | 255.255.255.128 |
| Router2 (Finance) | 192.168.0.128 | 192.168.0.129 | /25 | 255.255.255.128 |
| Router3 (Sales) | 192.168.2.0 | 192.168.2.1 | /26 | 255.255.255.192 |
| Router4 (Engineering) | 192.168.1.0 | 192.168.1.1 | /24 | 255.255.255.0 |
| WAN R1-R2 | 192.168.3.0 | - | /30 | 255.255.255.252 |
| WAN R2-R4 | 192.168.3.4 | - | /30 | 255.255.255.252 |
| WAN R1-R3 | 192.168.3.8 | - | /30 | 255.255.255.252 |

### Router1 (HQ) Configuration (Part B)

```cisco
enable
configure terminal

hostname Router1

! LAN Interface - HQ Subnet (192.168.0.0/25)
interface fastethernet 0/0
 ip address 192.168.0.1 255.255.255.128
 no shutdown
 exit

! Serial Interface to Router2 - WAN Subnet 1 (192.168.3.0/30)
interface serial 0/0/0
 ip address 192.168.3.1 255.255.255.252
 clock rate 64000
 no shutdown
 exit

! Serial Interface to Router3 - WAN Subnet 2 (192.168.3.8/30)
interface serial 0/0/1
 ip address 192.168.3.9 255.255.255.252
 clock rate 64000
 no shutdown
 exit

! Enable OSPF routing
router ospf 1
 network 192.168.0.0 0.0.0.127 area 0
 network 192.168.3.0 0.0.0.3 area 0
 network 192.168.3.8 0.0.0.3 area 0
 exit

end
write memory
```

### Router2 (Finance) Configuration (Part B)

```cisco
enable
configure terminal

hostname Router2

! LAN Interface - Finance Subnet (192.168.0.128/25)
interface fastethernet 0/0
 ip address 192.168.0.129 255.255.255.128
 no shutdown
 exit

! Serial Interface to Router1 - WAN Subnet 1 (192.168.3.0/30)
interface serial 0/0/0
 ip address 192.168.3.2 255.255.255.252
 no shutdown
 exit

! Serial Interface to Router4 - WAN Subnet 3 (192.168.3.4/30)
interface serial 0/0/1
 ip address 192.168.3.5 255.255.255.252
 clock rate 64000
 no shutdown
 exit

! Enable OSPF
router ospf 1
 network 192.168.0.128 0.0.0.127 area 0
 network 192.168.3.0 0.0.0.3 area 0
 network 192.168.3.4 0.0.0.3 area 0
 exit

end
write memory
```

### Router3 (Sales) Configuration (Part B)

```cisco
enable
configure terminal

hostname Router3

! LAN Interface - Sales Subnet (192.168.2.0/26)
interface fastethernet 0/0
 ip address 192.168.2.1 255.255.255.192
 no shutdown
 exit

! Serial Interface to Router1 - WAN Subnet 2 (192.168.3.8/30)
interface serial 0/0/1
 ip address 192.168.3.10 255.255.255.252
 no shutdown
 exit

! Enable OSPF
router ospf 1
 network 192.168.2.0 0.0.0.63 area 0
 network 192.168.3.8 0.0.0.3 area 0
 exit

end
write memory
```

### Router4 (Engineering) Configuration (Part B)

```cisco
enable
configure terminal

hostname Router4

! LAN Interface - Engineering Subnet (192.168.1.0/24)
interface fastethernet 0/0
 ip address 192.168.1.1 255.255.255.0
 no shutdown
 exit

! Serial Interface to Router2 - WAN Subnet 3 (192.168.3.4/30)
interface serial 0/0/1
 ip address 192.168.3.6 255.255.255.252
 no shutdown
 exit

! Enable OSPF
router ospf 1
 network 192.168.1.0 0.0.0.255 area 0
 network 192.168.3.4 0.0.0.3 area 0
 exit

end
write memory
```

---

## PC Configuration (Part B)

### HQ Department (Router1 LAN) - Subnet: 192.168.0.0/25

| PC | IP Address | Subnet Mask | Gateway |
|----|-----------|------------|---------|
| PC1 | 192.168.0.10 | 255.255.255.128 | 192.168.0.1 |
| PC2 | 192.168.0.11 | 255.255.255.128 | 192.168.0.1 |
| PC3 | 192.168.0.12 | 255.255.255.128 | 192.168.0.1 |

### Finance Department (Router2 LAN) - Subnet: 192.168.0.128/25

| PC | IP Address | Subnet Mask | Gateway |
|----|-----------|------------|---------|
| PC4 | 192.168.0.140 | 255.255.255.128 | 192.168.0.129 |
| PC5 | 192.168.0.141 | 255.255.255.128 | 192.168.0.129 |
| PC6 | 192.168.0.142 | 255.255.255.128 | 192.168.0.129 |

### Sales Department (Router3 LAN) - Subnet: 192.168.2.0/26

| PC | IP Address | Subnet Mask | Gateway |
|----|-----------|------------|---------|
| PC7 | 192.168.2.10 | 255.255.255.192 | 192.168.2.1 |
| PC8 | 192.168.2.11 | 255.255.255.192 | 192.168.2.1 |
| PC9 | 192.168.2.12 | 255.255.255.192 | 192.168.2.1 |

### Engineering Department (Router4 LAN) - Subnet: 192.168.1.0/24

| PC | IP Address | Subnet Mask | Gateway |
|----|-----------|------------|---------|
| PC10 | 192.168.1.10 | 255.255.255.0 | 192.168.1.1 |
| PC11 | 192.168.1.11 | 255.255.255.0 | 192.168.1.1 |
| PC12 | 192.168.1.12 | 255.255.255.0 | 192.168.1.1 |

---

## Verification Commands (Part B)

### Check Router Interfaces

**On Router1:**
```cisco
Router1#show ip interface brief
```

Expected:
```
Interface    IP-Address      OK? Method Status    Protocol
Fa0/0        192.168.0.1     YES manual up        up
S0/0/0       192.168.3.1     YES manual up        up
S0/0/1       192.168.3.9     YES manual up        up
```

---

### View OSPF Routes

```cisco
Router1#show ip route ospf
```

Expected:
```
     192.168.0.128/25 [110/65] via 192.168.3.2, 00:00:35, Serial0/0/0
     192.168.1.0/24 [110/129] via 192.168.3.2, 00:00:35, Serial0/0/0
     192.168.2.0/26 [110/65] via 192.168.3.10, 00:00:35, Serial0/0/1
     192.168.3.4/30 [110/128] via 192.168.3.2, 00:00:35, Serial0/0/0
```

---

### View All Routes

```cisco
Router1#show ip route
```

---

### View OSPF Configuration

```cisco
Router1#show running-config | section ospf
```

Expected:
```
router ospf 1
 network 192.168.0.0 0.0.0.127 area 0
 network 192.168.3.0 0.0.0.3 area 0
 network 192.168.3.8 0.0.0.3 area 0
```

---

### View Interface Configuration

```cisco
Router1#show running-config | section interface
```

---

## Testing Commands (Part B)

### Test Within Subnet (HQ Department)

**From PC1:**
```cmd
ping 192.168.0.11      # PC2 (same subnet)
ping 192.168.0.12      # PC3 (same subnet)
```

Expected: Immediate responses (TTL=128)

---

### Test Between Different Departments

**From PC1 (HQ) to PC4 (Finance):**
```cmd
ping 192.168.0.140
```

Expected: Responses with TTL=127 (crossed one router hop)

---

**From PC1 (HQ) to PC10 (Engineering):**
```cmd
ping 192.168.1.10
```

Expected: Responses with TTL=127 (crossed one router hop, via Finance router)

---

**From PC1 (HQ) to PC7 (Sales):**
```cmd
ping 192.168.2.10
```

Expected: Responses with TTL=127 (crossed one router hop, direct to Sales)

---

### Trace Multi-Hop Paths

**From PC1 (HQ) to PC10 (Engineering):**
```cmd
tracert 192.168.1.10
```

Expected:
```
Tracing route to 192.168.1.10 over a maximum of 30 hops:
  1    <1 ms      192.168.0.1       (Router1 - gateway)
  2    <1 ms      192.168.3.2       (Router2 - intermediate)
  3    <1 ms      192.168.3.6       (Router4 - next hop)
  4    <1 ms      192.168.1.10      (Destination PC10)
```

---

**From PC7 (Sales) to PC11 (Engineering):**
```cmd
tracert 192.168.1.11
```

Expected:
```
Tracing route to 192.168.1.11 over a maximum of 30 hops:
  1    <1 ms      192.168.2.1       (Router3 - gateway)
  2    <1 ms      192.168.3.10      (Router1 - intermediate)
  3    <1 ms      192.168.3.2       (Router2 - next hop)
  4    <1 ms      192.168.3.6       (Router4 - next hop)
  5    <1 ms      192.168.1.11      (Destination PC11)
```

---

## Subnetting Calculations Reference

### Formula: 2^n (where n = number of host bits)

| CIDR | Subnet Mask | Total Addresses | Usable Hosts | Host Bits |
|------|------------|-----------------|------------|-----------|
| /24 | 255.255.255.0 | 256 | 254 | 8 |
| /25 | 255.255.255.128 | 128 | 126 | 7 |
| /26 | 255.255.255.192 | 64 | 62 | 6 |
| /27 | 255.255.255.224 | 32 | 30 | 5 |
| /28 | 255.255.255.240 | 16 | 14 | 4 |
| /29 | 255.255.255.248 | 8 | 6 | 3 |
| /30 | 255.255.255.252 | 4 | 2 | 2 |

### How to Calculate Subnet Increment

**Example: 192.168.1.0/29**

```
/29 = 3 host bits
2^3 = 8 (increment)

Subnets:
192.168.1.0/29   (0-7)
192.168.1.8/29   (8-15)
192.168.1.16/29  (16-23)
192.168.1.24/29  (24-31)
```

---

## Wildcard Mask Reference (For OSPF network commands)

**Wildcard Mask = 255.255.255.255 - Subnet Mask**

| Subnet Mask | Wildcard Mask |
|-------------|---------------|
| 255.255.255.0 | 0.0.0.255 |
| 255.255.255.128 | 0.0.0.127 |
| 255.255.255.192 | 0.0.0.63 |
| 255.255.255.224 | 0.0.0.31 |
| 255.255.255.240 | 0.0.0.15 |
| 255.255.255.248 | 0.0.0.7 |
| 255.255.255.252 | 0.0.0.3 |

---

## Common Issues & Solutions

| Issue | Solution |
|-------|----------|
| "No route to host" | Check router has OSPF configured; Verify network statements; Run `clear ip ospf process` |
| Cannot ping within subnet | Verify gateway IP matches first usable address; Check PC gateway assignment |
| Cannot ping between subnets | Verify routers are connected (serial/WAN links); Check OSPF is running on all routers |
| "Reply from X.X.X.1" immediately, then timeout | First packet arp resolution; Normal behavior for first ping |
| Wrong TTL in ping response | Expected: TTL decreases by 1 per router hop |

