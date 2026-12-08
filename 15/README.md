# Experiment 15: Implement Subnetting and Test IP Addressing Schemes

## Objective
To understand and implement subnetting (dividing networks into smaller subnets), calculate subnet addresses, host ranges, and configure a network with proper IP addressing schemes in Cisco Packet Tracer. This experiment covers both basic subnetting (simple 2-subnet scenario) and advanced multi-department subnetting with VLSM.

---

# Part A: Basic Subnetting (Simple Scenario)

## Aim
To implement subnetting and configure IP addressing schemes in Cisco Packet Tracer and test connectivity between different networks.

## Software and Hardware Required
- Cisco Packet Tracer
- 1 Router (PT8200)
- 2 Switches (2960-24TT)
- 4 PCs
- Copper Straight-Through cables

## Network Topology (Part A)

Create the following network topology:

- Connect Router0 to Switch0 and Switch1.
- Connect Switch0 to PC0 and PC1.
- Connect Switch1 to PC2 and PC3.

## Subnetting Calculation (Part A)

Given Network Address: `192.168.1.0/24`

We divide the network into smaller subnets using `/29`.

- Original Subnet Mask: `255.255.255.0`
- New Subnet Mask: `255.255.255.248`
- Total IP Addresses per Subnet: 8
- Usable IP Addresses per Subnet: 6
- Number of Subnets: 32

### Subnetting Table (Part A)

| Details | Subnet 1 | Subnet 2 |
|---|---|---|
| Network Address | 192.168.1.0 | 192.168.1.8 |
| Subnet Mask | 255.255.255.248 | 255.255.255.248 |
| First Usable IP | 192.168.1.1 | 192.168.1.9 |
| Last Usable IP | 192.168.1.6 | 192.168.1.14 |
| Broadcast Address | 192.168.1.7 | 192.168.1.15 |

## IP Address Configuration (Part A)

Assign the following IP addresses to the PCs.

| Device | IP Address | Subnet Mask | Default Gateway |
|---|---|---|---|
| PC0 | 192.168.1.2 | 255.255.255.248 | 192.168.1.1 |
| PC1 | 192.168.1.3 | 255.255.255.248 | 192.168.1.1 |
| PC2 | 192.168.1.10 | 255.255.255.248 | 192.168.1.9 |
| PC3 | 192.168.1.11 | 255.255.255.248 | 192.168.1.9 |

## Procedure (Part A)

### Step 1: Create Network Topology
1. Open Cisco Packet Tracer.
2. Add one PT8200 router (Router0).
3. Add two 2960-24TT switches (Switch0, Switch1).
4. Add four PCs (PC0, PC1, PC2, PC3).
5. Connect the router to both switches using Copper Straight-Through cables.
6. Connect two PCs to each switch using Copper Straight-Through cables:
   - PC0 (Fa0) → Switch0 (Fa0/1)
   - PC1 (Fa0) → Switch0 (Fa0/2)
   - PC2 (Fa0) → Switch1 (Fa0/1)
   - PC3 (Fa0) → Switch1 (Fa0/2)

### Step 2: Configure IP Addresses on PCs
1. Click on **PC0 → Desktop → IP Configuration**
2. Select **Static**
3. Enter the IP address, subnet mask and default gateway from the table above
4. Repeat for PC1, PC2, PC3 using their respective values

**Example for PC0:**
- IP Address: `192.168.1.2`
- Subnet Mask: `255.255.255.248`
- Default Gateway: `192.168.1.1`

### Step 3: Configure Router Interfaces

Open **Router0**, select **CLI** and enter the following commands:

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

**Note:** 
- If the router has different interface names, check available interfaces using: `show ip interface brief`
- Use the correct interfaces connected to the two switches
- The gateway IP `192.168.1.1` is assigned to Gig0/0/0 (connected to Switch0, Subnet 1)
- The gateway IP `192.168.1.9` is assigned to Gig0/0/1 (connected to Switch1, Subnet 2)

### Step 4: Test Connectivity

#### Test Within Subnet 1 (PC0 → PC1)

Open **PC0 → Desktop → Command Prompt** and run:

```cmd
ping 192.168.1.3
```

**Expected Output:**
```
Reply from 192.168.1.3: bytes=32 time=5ms TTL=128
Reply from 192.168.1.3: bytes=32 time=5ms TTL=128
Reply from 192.168.1.3: bytes=32 time=5ms TTL=128
Reply from 192.168.1.3: bytes=32 time=5ms TTL=128

Packets: Sent = 4
         Received = 4
         Lost = 0 (0% loss)
```

#### Test Between Different Subnets (PC0 → PC2)

From **PC0**, run:

```cmd
ping 192.168.1.10
```

This tests connectivity between Subnet 1 (192.168.1.0/29) and Subnet 2 (192.168.1.8/29) through Router0.

**Expected Output:**
```
Reply from 192.168.1.10: bytes=32 time=5ms TTL=127
Reply from 192.168.1.10: bytes=32 time=5ms TTL=127
Reply from 192.168.1.10: bytes=32 time=5ms TTL=127
Reply from 192.168.1.10: bytes=32 time=5ms TTL=127

Packets: Sent = 4
         Received = 4
         Lost = 0 (0% loss)
```

#### Test PC3

```cmd
ping 192.168.1.11
```

**Expected Output:** Same as above with 4 successful replies.

#### Trace Route Test

```cmd
tracert 192.168.1.10
```

**Expected Output:**
```
Tracing route to 192.168.1.10 over a maximum of 30 hops:
  1    5 ms      192.168.1.1       (Router0 gateway)
  2    5 ms      192.168.1.10      (Destination PC2)
```

## Expected Output (Part A)

```
C:\> ping 192.168.1.10

Reply from 192.168.1.10: bytes=32 time=5ms TTL=127
Reply from 192.168.1.10: bytes=32 time=5ms TTL=127
Reply from 192.168.1.10: bytes=32 time=5ms TTL=127
Reply from 192.168.1.10: bytes=32 time=5ms TTL=127

Packets: Sent = 4
         Received = 4
         Lost = 0 (0% loss)
```

## Verification for Part A

### Check Router Interface Configuration

```cisco
Router0#show ip interface brief
```

**Expected Output:**
```
Interface           IP-Address      OK? Method Status                Protocol
GigabitEthernet0/0/0 192.168.1.1    YES manual up                    up
GigabitEthernet0/0/1 192.168.1.9    YES manual up                    up
```

### View Router Configuration

```cisco
Router0#show running-config
```

Should show:
```
interface GigabitEthernet0/0/0
 ip address 192.168.1.1 255.255.255.248
 no shutdown
!
interface GigabitEthernet0/0/1
 ip address 192.168.1.9 255.255.255.248
 no shutdown
```

## Result (Part A)

Subnetting was successfully implemented using Cisco Packet Tracer. The network `192.168.1.0/24` was divided into two smaller subnets using `/29`. IP addresses were assigned to all PCs and router interfaces, and connectivity between different subnets was tested using the ping command.

---

---

# Part B: Advanced Multi-Department Subnetting with VLSM

## Objective (Part B)
To understand and implement subnetting (dividing networks into smaller subnets), calculate subnet addresses, host ranges, and configure a network with proper IP addressing schemes in Cisco Packet Tracer using multiple routers and VLSM.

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

### Subnetting Quick Reference

**Example: Subnet 192.168.1.0/29**

```
Network Address: 192.168.1.0    (Binary: ...00000)
First Usable:    192.168.1.1    (Binary: ...00001)
Second Usable:   192.168.1.2    (Binary: ...00010)
Third Usable:    192.168.1.3    (Binary: ...00011)
Fourth Usable:   192.168.1.4    (Binary: ...00100)
Fifth Usable:    192.168.1.5    (Binary: ...00101)
Sixth Usable:    192.168.1.6    (Binary: ...00110)
Broadcast:       192.168.1.7    (Binary: ...00111)
```

**Subnet Mask Breakdown:**
- `/29` = 29 network bits + 3 host bits
- 3 host bits = 2^3 = 8 total addresses
- 8 - 2 (network and broadcast) = 6 usable hosts

---

---

## Equipment Required (Part B)
- Cisco Packet Tracer
- 4 Routers (Cisco 2811 or higher)
- 12 PCs (3 per router)
- 4 Switches (2960-24TT)
- Serial cables for WAN connections
- Network Cables (Copper Straight-Through)

## Concepts (Part B)

### VLSM (Variable Length Subnet Mask)
VLSM allows different subnets within the same network to have different subnet masks. This provides efficient IP utilization.

### Company Network Scenario (Part B)

**Company Requirements:**
- **Headquarters**: 100 PCs
- **Finance Department**: 50 PCs
- **Engineering Department**: 75 PCs
- **Sales Department**: 25 PCs
- **WAN Links**: Point-to-point connections
- **Available Network**: 192.168.0.0/16

### Subnetting Plan (Part B)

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

## Part 1: Subnet Calculation Exercises (Part B)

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

## Part 2: Network Topology in Cisco Packet Tracer (Part B)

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

## Part 3: Router Configuration with Subnetting (Part B)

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

## Part 4: Configure End Devices (PCs) (Part B)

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

## Part 5: Verify Subnetting Configuration (Part B)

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
