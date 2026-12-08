# Experiment 15: Implement Subnetting and Test IP Addressing Schemes

## Objective
To understand and implement subnetting (dividing networks into smaller subnets), calculate subnet addresses, host ranges, and configure a network with proper IP addressing schemes in Cisco Packet Tracer.

## Concepts

### What is Subnetting?
Subnetting is the process of dividing a large IP network into smaller networks (subnets). It allows:
- **Better IP address utilization**
- **Improved network security** (logical network separation)
- **Reduced broadcast domains**
- **Easier network management**

### IP Address Structure

```
Example: 192.168.1.0/24

192.168.1.0 = Network Address (All host bits = 0)
255.255.255.0 = Subnet Mask (1 = network bit, 0 = host bit)
192.168.1.1-254 = Usable Host Addresses
192.168.1.255 = Broadcast Address
```

### Subnet Mask and CIDR Notation

| CIDR | Subnet Mask | Number of Hosts |
|------|------------|-----------------|
| /24 | 255.255.255.0 | 254 |
| /25 | 255.255.255.128 | 126 |
| /26 | 255.255.255.192 | 62 |
| /27 | 255.255.255.224 | 30 |
| /28 | 255.255.255.240 | 14 |
| /29 | 255.255.255.248 | 6 |
| /30 | 255.255.255.252 | 2 |
| /31 | 255.255.255.254 | 2 (point-to-point, RFC 3021) |
| /32 | 255.255.255.255 | Host route |

### Key Subnetting Terms

- **Network Address**: First address (all host bits = 0)
- **Broadcast Address**: Last address (all host bits = 1)
- **Usable Host Addresses**: Between network and broadcast
- **Subnet Mask**: Defines network and host portions

---

## Equipment Required
- Cisco Packet Tracer
- Multiple Routers (3-4)
- Multiple PCs (8-12)
- Switches (optional)
- Network Cables

## Scenario: Company Network Subnetting

### Company Requirements
- **Headquarters**: 100 PCs
- **Finance Department**: 50 PCs
- **Engineering Department**: 75 PCs
- **Sales Department**: 25 PCs
- **WAN Links**: Point-to-point connections
- **Available Network**: 192.168.0.0/16

### Subnetting Plan

```
Original Network: 192.168.0.0/16 (65,534 usable hosts)

Divided into:
Subnet 1: 192.168.0.0/25     - Headquarters (126 hosts)
Subnet 2: 192.168.0.128/25   - Finance (126 hosts)
Subnet 3: 192.168.1.0/24     - Engineering (254 hosts)
Subnet 4: 192.168.2.0/26     - Sales (62 hosts)
Subnet 5: 192.168.3.0/30     - WAN Link R1-R2 (2 hosts)
Subnet 6: 192.168.3.4/30     - WAN Link R2-R4 (2 hosts)
Subnet 7: 192.168.3.8/30     - WAN Link R1-R3 (2 hosts)
```

---

## Part 1: Subnet Calculation Exercises

### Exercise 1: Basic Subnet Calculation

**Given:** 192.168.1.0/24 (Subnet Mask: 255.255.255.0)

**Find:**
- Network Address: 192.168.1.0
- First Usable Host: 192.168.1.1
- Last Usable Host: 192.168.1.254
- Broadcast Address: 192.168.1.255
- Number of Usable Hosts: 254

### Exercise 2: Creating Subnets from /24

**Given:** 192.168.10.0/24 - Divide into 4 subnets

**Solution:** Use /26 (256 ÷ 4 = 64 addresses per subnet)

| Subnet | Network | First Host | Last Host | Broadcast |
|--------|---------|-----------|----------|-----------|
| 1 | 192.168.10.0/26 | 192.168.10.1 | 192.168.10.62 | 192.168.10.63 |
| 2 | 192.168.10.64/26 | 192.168.10.65 | 192.168.10.126 | 192.168.10.127 |
| 3 | 192.168.10.128/26 | 192.168.10.129 | 192.168.10.190 | 192.168.10.191 |
| 4 | 192.168.10.192/26 | 192.168.10.193 | 192.168.10.254 | 192.168.10.255 |

### Exercise 3: VLSM (Variable Length Subnet Mask)

**Given:** 172.16.0.0/16 with requirements:
- Department A: 100 hosts
- Department B: 50 hosts
- Department C: 25 hosts
- WAN: 2 hosts

**Solution:**

| Department | Required | Subnet | CIDR | Usable | Subnet Mask |
|-----------|----------|--------|------|--------|------------|
| Department A | 100 | 172.16.0.0 | /25 | 126 | 255.255.255.128 |
| Department B | 50 | 172.16.0.128 | /26 | 62 | 255.255.255.192 |
| Department C | 25 | 172.16.0.192 | /27 | 30 | 255.255.255.224 |
| WAN Link | 2 | 172.16.0.224 | /30 | 2 | 255.255.255.252 |

---

## Part 2: Network Topology in Cisco Packet Tracer

### Design Network Topology

```
                    Router1 (HQ)
                   (192.168.0.1)
                    /         \
                   /           \
            Router2(Finance)   Router3(Sales)
            (192.168.0.129)    (192.168.2.1)
            /
        Router4(Engineering)
        (192.168.1.1)

Subnets:
HQ:            192.168.0.0/25
Finance:       192.168.0.128/25
Engineering:   192.168.1.0/24
Sales:         192.168.2.0/26
WAN R1-R2:     192.168.3.0/30
WAN R2-R4:     192.168.3.4/30
WAN R1-R3:     192.168.3.8/30
```

### Step 1: Create Physical Topology

1. Add **4 Routers** (2811 models)
2. Add **12 PCs** (3 per router for different departments)
3. Add **4 Switches** (optional, for LAN aggregation)
4. Add **WIC-2T modules** to routers for serial connections

### Step 2: Connect Devices

**Router1 LAN:**
- Connect PC1, PC2, PC3 to Router1 Fa0/0 via Switch1
- Configure for HQ subnet (192.168.0.0/25)

**Router2 LAN:**
- Connect PC4, PC5, PC6 to Router2 Fa0/0 via Switch2
- Configure for Finance subnet (192.168.0.128/25)

**Router3 LAN:**
- Connect PC7, PC8, PC9 to Router3 Fa0/0 via Switch3
- Configure for Sales subnet (192.168.2.0/26)

**Router4 LAN:**
- Connect PC10, PC11, PC12 to Router4 Fa0/0 via Switch4
- Configure for Engineering subnet (192.168.1.0/24)

**WAN Connections** (Serial):
- Router1 S0/0/0 ↔ Router2 S0/0/0
- Router1 S0/0/1 ↔ Router3 S0/0/1
- Router2 S0/0/1 ↔ Router4 S0/0/1

---

## Part 3: Router Configuration with Subnetting

### Router1 (Headquarters) Configuration

```
Router>enable
Router#configure terminal
Router(config)#hostname Router1

! LAN Interface - HQ Subnet (192.168.0.0/25)
Router1(config)#interface fastethernet 0/0
Router1(config-if)#ip address 192.168.0.1 255.255.255.128
Router1(config-if)#no shutdown
Router1(config-if)#exit

! Serial Interface to Router2 - WAN Subnet 1 (192.168.3.0/30)
Router1(config)#interface serial 0/0/0
Router1(config-if)#ip address 192.168.3.1 255.255.255.252
Router1(config-if)#clock rate 64000
Router1(config-if)#no shutdown
Router1(config-if)#exit

! Serial Interface to Router3 - WAN Subnet 2 (192.168.3.8/30)
Router1(config)#interface serial 0/0/1
Router1(config-if)#ip address 192.168.3.9 255.255.255.252
Router1(config-if)#clock rate 64000
Router1(config-if)#no shutdown
Router1(config-if)#exit

! Enable OSPF routing for multi-subnet communication
Router1(config)#router ospf 1
Router1(config-router)#network 192.168.0.0 0.0.0.127 area 0
Router1(config-router)#network 192.168.3.0 0.0.0.3 area 0
Router1(config-router)#network 192.168.3.8 0.0.0.3 area 0
Router1(config-router)#exit

Router1(config)#exit
Router1#copy running-config startup-config
```

### Router2 (Finance) Configuration

```
Router>enable
Router#configure terminal
Router(config)#hostname Router2

! LAN Interface - Finance Subnet (192.168.0.128/25)
Router2(config)#interface fastethernet 0/0
Router2(config-if)#ip address 192.168.0.129 255.255.255.128
Router2(config-if)#no shutdown
Router2(config-if)#exit

! Serial Interface to Router1 - WAN Subnet 1 (192.168.3.0/30)
Router2(config)#interface serial 0/0/0
Router2(config-if)#ip address 192.168.3.2 255.255.255.252
Router2(config-if)#no shutdown
Router2(config-if)#exit

! Serial Interface to Router4 - WAN Subnet 3 (192.168.3.4/30)
Router2(config)#interface serial 0/0/1
Router2(config-if)#ip address 192.168.3.5 255.255.255.252
Router2(config-if)#clock rate 64000
Router2(config-if)#no shutdown
Router2(config-if)#exit

! Enable OSPF
Router2(config)#router ospf 1
Router2(config-router)#network 192.168.0.128 0.0.0.127 area 0
Router2(config-router)#network 192.168.3.0 0.0.0.3 area 0
Router2(config-router)#network 192.168.3.4 0.0.0.3 area 0
Router2(config-router)#exit

Router2(config)#exit
Router2#copy running-config startup-config
```

### Router3 (Sales) Configuration

```
Router>enable
Router#configure terminal
Router(config)#hostname Router3

! LAN Interface - Sales Subnet (192.168.2.0/26)
Router3(config)#interface fastethernet 0/0
Router3(config-if)#ip address 192.168.2.1 255.255.255.192
Router3(config-if)#no shutdown
Router3(config-if)#exit

! Serial Interface to Router1 - WAN Subnet 2 (192.168.3.8/30)
Router3(config)#interface serial 0/0/1
Router3(config-if)#ip address 192.168.3.10 255.255.255.252
Router3(config-if)#no shutdown
Router3(config-if)#exit

! Enable OSPF
Router3(config)#router ospf 1
Router3(config-router)#network 192.168.2.0 0.0.0.63 area 0
Router3(config-router)#network 192.168.3.8 0.0.0.3 area 0
Router3(config-router)#exit

Router3(config)#exit
Router3#copy running-config startup-config
```

### Router4 (Engineering) Configuration

```
Router>enable
Router#configure terminal
Router(config)#hostname Router4

! LAN Interface - Engineering Subnet (192.168.1.0/24)
Router4(config)#interface fastethernet 0/0
Router4(config-if)#ip address 192.168.1.1 255.255.255.0
Router4(config-if)#no shutdown
Router4(config-if)#exit

! Serial Interface to Router2 - WAN Subnet 3 (192.168.3.4/30)
Router4(config)#interface serial 0/0/1
Router4(config-if)#ip address 192.168.3.6 255.255.255.252
Router4(config-if)#no shutdown
Router4(config-if)#exit

! Enable OSPF
Router4(config)#router ospf 1
Router4(config-router)#network 192.168.1.0 0.0.0.255 area 0
Router4(config-router)#network 192.168.3.4 0.0.0.3 area 0
Router4(config-router)#exit

Router4(config)#exit
Router4#copy running-config startup-config
```

---

## Part 4: Configure End Devices (PCs)

### HQ Department (Router1 LAN) - Subnet: 192.168.0.0/25

| Device | IP Address | Subnet Mask | Gateway |
|--------|-----------|------------|---------|
| PC1 | 192.168.0.10 | 255.255.255.128 | 192.168.0.1 |
| PC2 | 192.168.0.11 | 255.255.255.128 | 192.168.0.1 |
| PC3 | 192.168.0.12 | 255.255.255.128 | 192.168.0.1 |

### Finance Department (Router2 LAN) - Subnet: 192.168.0.128/25

| Device | IP Address | Subnet Mask | Gateway |
|--------|-----------|------------|---------|
| PC4 | 192.168.0.140 | 255.255.255.128 | 192.168.0.129 |
| PC5 | 192.168.0.141 | 255.255.255.128 | 192.168.0.129 |
| PC6 | 192.168.0.142 | 255.255.255.128 | 192.168.0.129 |

### Sales Department (Router3 LAN) - Subnet: 192.168.2.0/26

| Device | IP Address | Subnet Mask | Gateway |
|--------|-----------|------------|---------|
| PC7 | 192.168.2.10 | 255.255.255.192 | 192.168.2.1 |
| PC8 | 192.168.2.11 | 255.255.255.192 | 192.168.2.1 |
| PC9 | 192.168.2.12 | 255.255.255.192 | 192.168.2.1 |

### Engineering Department (Router4 LAN) - Subnet: 192.168.1.0/24

| Device | IP Address | Subnet Mask | Gateway |
|--------|-----------|------------|---------|
| PC10 | 192.168.1.10 | 255.255.255.0 | 192.168.1.1 |
| PC11 | 192.168.1.11 | 255.255.255.0 | 192.168.1.1 |
| PC12 | 192.168.1.12 | 255.255.255.0 | 192.168.1.1 |

### Configure Each PC
1. Right-click PC → Desktop → IP Configuration
2. Select Static
3. Enter IP Address, Subnet Mask, Default Gateway (from table above)

---

## Part 5: Verify Subnetting Configuration

### View Subnet Information

**On Router1:**
```
Router1#show ip interface brief
```

**Expected Output:**
```
Interface    IP-Address      OK? Method Status    Protocol
Fa0/0        192.168.0.1     YES manual up        up
S0/0/0       192.168.3.1     YES manual up        up
S0/0/1       192.168.3.9     YES manual up        up
```

### View OSPF Routes

```
Router1#show ip route ospf
```

**Expected Output:**
```
     192.168.0.128/25 [110/65] via 192.168.3.2, 00:00:35, Serial0/0/0
     192.168.1.0/24 [110/129] via 192.168.3.2, 00:00:35, Serial0/0/0
     192.168.2.0/26 [110/65] via 192.168.3.10, 00:00:35, Serial0/0/1
     192.168.3.4/30 [110/128] via 192.168.3.2, 00:00:35, Serial0/0/0
```

### Test Connectivity Within Subnet

**From PC1 (HQ):**
```
ping 192.168.0.11      # Should succeed (same subnet)
ping 192.168.0.1       # Should succeed (gateway)
```

### Test Connectivity Between Subnets

**From PC1 (HQ - 192.168.0.0/25):**
```
ping 192.168.0.140     # Finance (different subnet, via Router2)
ping 192.168.2.10      # Sales (different subnet, via Router3)
ping 192.168.1.10      # Engineering (different subnet, via Router4)
```

### Trace Multi-Hop Path

```
tracert 192.168.1.10   # Shows path through routers
```

**Expected:**
```
Tracing route to 192.168.1.10 over a maximum of 30 hops:
  1    192.168.0.1 (Router1) - 1ms
  2    192.168.3.2 (Router2) - 2ms
  3    192.168.3.6 (Router4) - 2ms
  4    192.168.1.10 (PC10) - 1ms
```

---

## Subnetting Calculations Reference Table

### How to Calculate Subnets

**Given:** Network Address, Required Hosts

**Step 1:** Find minimum CIDR
- 100 hosts needed → 128 addresses (/25)
- 50 hosts needed → 64 addresses (/26)
- 25 hosts needed → 32 addresses (/27)

**Step 2:** Calculate Host Bits
- /24 = 8 host bits = 256 addresses (254 usable)
- /25 = 7 host bits = 128 addresses (126 usable)
- /26 = 6 host bits = 64 addresses (62 usable)
- /27 = 5 host bits = 32 addresses (30 usable)
- /28 = 4 host bits = 16 addresses (14 usable)
- /29 = 3 host bits = 8 addresses (6 usable)
- /30 = 2 host bits = 4 addresses (2 usable)

**Step 3:** Calculate Increment
- Increment = 256 ÷ (number of subnets)
- Or: Increment = 2^(host bits) = 2^8 for /24

---

## Common Subnetting Errors to Avoid

| Error | Consequence | Prevention |
|-------|-----------|-----------|
| Using network address as host IP | Host unreachable | First usable = network + 1 |
| Using broadcast address as host IP | Broadcast conflict | Last usable = broadcast - 1 |
| Overlapping subnets | IP conflicts | Plan carefully with subnetting chart |
| Wrong gateway on host | No routing | Gateway = first usable on that subnet |
| Incorrect subnet mask | Routing failure | Verify mask matches CIDR |

---

## Lab Report Submission Checklist

- [ ] Subnet calculation worksheet (manual calculations)
- [ ] Network topology diagram with all IP addresses
- [ ] Router interface configurations (show running-config)
- [ ] Subnet summary table (network, gateway, hosts, broadcast)
- [ ] PC IP configuration details
- [ ] Ping test results (intra-subnet and inter-subnet)
- [ ] Traceroute output for multi-hop paths
- [ ] Screenshots of `show ip interface brief`
- [ ] Screenshots of `show ip route ospf`
- [ ] VLSM (Variable Length Subnet Mask) explanation
- [ ] Analysis of subnet utilization (% used)
- [ ] Troubleshooting observations

## Expected Results

✓ All PCs within same subnet can ping each other
✓ Routers receive all subnet routes via OSPF
✓ All PCs can ping PCs in different subnets
✓ Traceroute shows correct multi-hop paths
✓ Subnet masks match subnet calculations
✓ No IP conflicts or overlapping addresses

## Learning Outcomes

After completing this experiment, you will understand:
- ✓ IP address binary structure and subnetting
- ✓ Subnet mask calculations and CIDR notation
- ✓ Creating subnets from larger networks
- ✓ VLSM (Variable Length Subnet Mask)
- ✓ IP address planning for networks
- ✓ Practical network design with realistic requirements
- ✓ Routing between multiple subnets

## References
- RFC 4632 (Classless Inter-domain Routing - CIDR)
- RFC 3021 (Using 31-Bit Prefixes on IPv4 Point-to-Point Links)
- Cisco IP Addressing Guide
- Subnetting Calculators and Tools

## Useful Online Tools
- **ipcalc.org** - Subnet calculator
- **subnet-calculator.com** - Interactive subnetting
- **slash-32.net** - IP subnetting calculator

---
**Note:** Practice manual subnetting calculations before using tools. Understanding the concept is more important than speed.
