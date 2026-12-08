# Experiment 2(b): Switch and Router Configuration, Switch Port Assignment

## Objective
To configure switches and routers in Cisco Packet Tracer, perform switch port assignments, and understand VLAN configuration, port security, and inter-VLAN routing.

## Equipment Required
- Cisco Packet Tracer
- Switches (Catalyst 2960 or 3650)
- Routers (Cisco 2811 or higher)
- End Devices (PCs, Servers)
- Network Cables (Copper Straight-Through and Cross-Over)

## Network Topology

```
        Router
         |
    _____|_____
   |           |
Switch1    Switch2
  |            |
PC1,PC2    PC3,PC4
```

## Step-by-Step Procedure

### Part 1: Basic Switch Configuration

#### Step 1: Access Switch Command Line
1. Click on **Switch1** (Catalyst 2960)
2. Click on **CLI** tab
3. Enter Privileged Exec Mode:
   ```
   Switch>enable
   Switch#
   ```

#### Step 2: Enter Global Configuration Mode
```
Switch#configure terminal
Switch(config)#
```

#### Step 3: Assign Hostname to Switch
```
Switch(config)#hostname Switch1
Switch1(config)#
```

#### Step 4: Configure Switch IP Address (Management Interface)
```
Switch1(config)#interface vlan 1
Switch1(config-if)#ip address 192.168.1.1 255.255.255.0
Switch1(config-if)#no shutdown
Switch1(config-if)#exit
```

#### Step 5: Set Default Gateway
```
Switch1(config)#ip default-gateway 192.168.1.254
Switch1(config)#exit
```

#### Step 6: Save Configuration
```
Switch1#copy running-config startup-config
```

### Part 2: Switch Port Assignment and Configuration

#### Step 1: Access Fast Ethernet Ports
```
Switch1(config)#interface fastethernet 0/1
Switch1(config-if)#
```

#### Step 2: Configure Port Speed and Duplex
```
Switch1(config-if)#speed 100
Switch1(config-if)#duplex full
Switch1(config-if)#
```

#### Step 3: Add Port Description
```
Switch1(config-if)#description Connected to PC1
Switch1(config-if)#
```

#### Step 4: Enable Port (if disabled)
```
Switch1(config-if)#no shutdown
Switch1(config-if)#exit
```

#### Step 5: Configure Multiple Ports at Once (Range)
```
Switch1(config)#interface range fastethernet 0/1 - 10
Switch1(config-if-range)#speed 100
Switch1(config-if-range)#duplex full
Switch1(config-if-range)#no shutdown
Switch1(config-if-range)#exit
```

#### Step 6: Verify Port Status
```
Switch1#show interface status
```

**Expected Output:**
```
Port      Name                 Status    Vlan    Speed    Duplex
Fa0/1     Connected to PC1     connected 1       100      full
Fa0/2     Connected to PC2     connected 1       100      full
```

### Part 3: VLAN Configuration

#### Step 1: Create VLANs
On **Switch1** (Sales VLAN 10):
```
Switch1(config)#vlan 10
Switch1(config-vlan)#name Sales
Switch1(config-vlan)#exit
```

On **Switch2** (Engineering VLAN 20):
```
Switch2>enable
Switch2#configure terminal
Switch2(config)#hostname Switch2
Switch2(config)#vlan 20
Switch2(config-vlan)#name Engineering
Switch2(config-vlan)#exit
```

#### Step 2: Assign Ports to VLAN
On **Switch1**, assign PC1 (`Fa0/1`), PC2 (`Fa0/2`), and the router uplink (`Fa0/24` → Router `Gi0/0`) to **VLAN 10**:
```
Switch1(config)#interface range fastethernet 0/1 - 2, fastethernet 0/24
Switch1(config-if-range)#switchport mode access
Switch1(config-if-range)#switchport access vlan 10
Switch1(config-if-range)#exit
```

On **Switch2**, assign PC3 (`Fa0/1`), PC4 (`Fa0/2`), and the router uplink (`Fa0/24` → Router `Gi0/1`) to **VLAN 20**:
```
Switch2(config)#interface range fastethernet 0/1 - 2, fastethernet 0/24
Switch2(config-if-range)#switchport mode access
Switch2(config-if-range)#switchport access vlan 20
Switch2(config-if-range)#exit
```

#### Step 3: Optional Trunk Port (if connecting switches directly)
If linking Switch1 and Switch2 on `Fa0/23` for multiple VLANs:
```
Switch1(config)#interface fastethernet 0/23
Switch1(config-if)#switchport mode trunk
Switch1(config-if)#switchport trunk allowed vlan 10,20
Switch1(config-if)#exit
```

#### Step 4: Verify VLAN Configuration
```
Switch1#show vlan brief
```

**Expected Output (Switch1):**
```
VLAN Name                             Status    Ports
---- -------------------------------- --------- -------
1    default                          active    Fa0/3,Fa0/4
10   Sales                            active    Fa0/1,Fa0/2,Fa0/24
```

### Part 4: Router Configuration and Inter-VLAN Routing

#### Step 1: Access Router
1. Click on **Router**
2. Click **CLI** tab
3. Enter Privileged Exec Mode:
   ```
   Router>enable
   Router#
   ```

#### Step 2: Hostname Configuration
```
Router#configure terminal
Router(config)#hostname Router1
Router1(config)#
```

#### Step 3: Configure Interfaces
Connect `Router1 Gi0/0` to `Switch1 Fa0/24` (VLAN 10) and `Router1 Gi0/1` to `Switch2 Fa0/24` (VLAN 20):
```
Router1(config)#interface gigabitethernet 0/0
Router1(config-if)#ip address 192.168.1.254 255.255.255.0
Router1(config-if)#no shutdown
Router1(config-if)#exit

Router1(config)#interface gigabitethernet 0/1
Router1(config-if)#ip address 192.168.2.254 255.255.255.0
Router1(config-if)#no shutdown
Router1(config-if)#exit
Router1(config)#exit
```

#### Step 4: Save Configuration
```
Router1#copy running-config startup-config
```

### Part 5: Configure End Devices (PCs)

#### Step 1: Static IP Configuration
1. Right-click **PC1** → **Desktop** → **IP Configuration**
2. Set Static IP:
   - IP Address: 192.168.1.10
   - Subnet Mask: 255.255.255.0
   - Default Gateway: 192.168.1.254

Repeat for other PCs with appropriate IP addresses and gateways:
- **PC2:** `192.168.1.11` / `255.255.255.0`, Gateway `192.168.1.254`
- **PC3:** `192.168.2.10` / `255.255.255.0`, Gateway `192.168.2.254`
- **PC4:** `192.168.2.11` / `255.255.255.0`, Gateway `192.168.2.254`

### Part 6: Verify Configuration

#### Test Connectivity
```
Router1#ping 192.168.1.10
Router1#ping 192.168.2.10
```

From **PC1**, test:
```
ping 192.168.1.11      # Same VLAN
ping 192.168.2.10      # Different VLAN (via router)
```

#### View Running Configuration
```
Switch1#show running-config
Router1#show running-config
```

#### Check Interface Status
```
Router1#show ip interface brief
```

**Expected Output:**
```
Interface    IP-Address      OK?   Method   Status    Protocol
Gi0/0        192.168.1.254   YES   manual   up        up
Gi0/1        192.168.2.254   YES   manual   up        up
```

## Common Commands Reference

### Switch Commands
```
show vlan brief                    # Display VLAN information
show interface status              # Port status
show running-config               # Current configuration
show interface fastethernet 0/1    # Specific interface details
show mac address-table             # MAC address table
```

### Router Commands
```
show ip interface brief            # Interface summary
show ip route                      # Routing table
show running-config               # Router configuration
ping <IP>                          # Test connectivity
traceroute <IP>                    # Trace route to destination (use tracert <IP> on PC)
```

### Configuration Commands
```
configure terminal                # Enter config mode
interface <type> <number>         # Select interface
no shutdown                       # Enable interface
shutdown                          # Disable interface
exit                             # Exit current mode
```

## Network Configuration Summary

| Device | Interface | IP Address | Subnet Mask | VLAN |
|--------|-----------|-----------|-------------|------|
| Switch1 | Vlan 1 | 192.168.1.1 | 255.255.255.0 | 1 |
| Router1 | Gi0/0 | 192.168.1.254 | 255.255.255.0 | - |
| Router1 | Gi0/1 | 192.168.2.254 | 255.255.255.0 | - |
| PC1 | Fa0/0 | 192.168.1.10 | 255.255.255.0 | 10 (Sales) |
| PC2 | Fa0/0 | 192.168.1.11 | 255.255.255.0 | 10 (Sales) |
| PC3 | Fa0/0 | 192.168.2.10 | 255.255.255.0 | 20 (Engineering) |
| PC4 | Fa0/0 | 192.168.2.11 | 255.255.255.0 | 20 (Engineering) |

## Expected Results

1. ✓ All ports show "connected" status with correct speed and duplex
2. ✓ VLANs created and ports assigned correctly
3. ✓ PCs in same VLAN can ping each other without router
4. ✓ PCs in different VLANs can communicate via router (inter-VLAN routing)
5. ✓ Running configuration saved to startup-config

## Troubleshooting

| Issue | Solution |
|-------|----------|
| Port shows "err-disabled" | Use `shutdown` followed by `no shutdown`; check cable connection |
| Cannot ping between devices | Verify IP addresses are correct; Check default gateway |
| VLAN not working | Verify trunk port is configured between switches |
| Inter-VLAN communication fails | Check router interfaces are up; Verify routing is enabled |

## Lab Report Submission Checklist

- [ ] Screenshots of switch CLI configuration
- [ ] Screenshots of router CLI configuration
- [ ] VLAN configuration details
- [ ] Ping test results (intra-VLAN and inter-VLAN)
- [ ] Show interface status output
- [ ] Show running-config output
- [ ] Network topology diagram
- [ ] Observations and conclusions

## Learning Outcomes

After completing this experiment, you will understand:
- ✓ How to configure switches and routers via CLI
- ✓ Switch port assignment and management
- ✓ VLAN creation and port assignment
- ✓ Inter-VLAN routing concepts
- ✓ Basic network device troubleshooting
- ✓ Configuration backup and recovery

## References
- Cisco IOS Configuration Guide
- Cisco Packet Tracer Tutorial
- VLAN and Inter-VLAN Routing Documentation

---
**Note:** Save your .pkt file frequently and document all configuration steps for lab report.
