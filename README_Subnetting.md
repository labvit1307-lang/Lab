# Assignment 15 - Subnetting using Cisco Packet Tracer

## Step 1: Create topology

Add 1 PT8200 router, 2 switches (2960-24TT) and 4 PCs.
Use Copper Straight-Through cables or automatic connection.

| Device | Port | Connect to | Port |
|---|---|---|---|
| PC0 | FastEthernet0 | Switch0 | Fa0/1 |
| PC1 | FastEthernet0 | Switch0 | Fa0/2 |
| PC2 | FastEthernet0 | Switch1 | Fa0/1 |
| PC3 | FastEthernet0 | Switch1 | Fa0/2 |
| Router0 | G0/0/0 | Switch0 | Fa0/3 |
| Router0 | G0/0/1 | Switch1 | Fa0/3 |

## Step 2: Assign IP addresses to PCs

Open each PC -> Desktop -> IP Configuration -> Static.

| PC | IP Address | Subnet Mask | Default Gateway |
|---|---|---|---|
| PC0 | 192.168.1.2 | 255.255.255.128 | 192.168.1.1 |
| PC1 | 192.168.1.3 | 255.255.255.128 | 192.168.1.1 |
| PC2 | 192.168.1.130 | 255.255.255.128 | 192.168.1.129 |
| PC3 | 192.168.1.131 | 255.255.255.128 | 192.168.1.129 |

## Step 3: Configure Router0

Open Router0 -> CLI. Press Enter. If asked for initial configuration dialog, enter `no`.

```text
enable
configure terminal
interface GigabitEthernet0/0/0
ip address 192.168.1.1 255.255.255.128
no shutdown
exit
interface GigabitEthernet0/0/1
ip address 192.168.1.129 255.255.255.128
no shutdown
exit
end
write memory
```

## Step 4: Configure Switch0

Open Switch0 -> CLI.

```text
enable
configure terminal
hostname Switch0
interface vlan 1
ip address 192.168.1.4 255.255.255.128
no shutdown
exit
ip default-gateway 192.168.1.1
end
write memory
```

## Step 5: Configure Switch1

Open Switch1 -> CLI.

```text
enable
configure terminal
hostname Switch1
interface vlan 1
ip address 192.168.1.132 255.255.255.128
no shutdown
exit
ip default-gateway 192.168.1.129
end
write memory
```

## Step 6: Verify configuration

Router0 CLI:

```text
show ip interface brief
show ip route
show running-config
```

Both switches CLI:

```text
show ip interface brief
show mac address-table
show vlan brief
show running-config
```

Press Space if `--More--` appears.

## Step 7: Test connectivity

Open PC0 -> Desktop -> Command Prompt. Run each command separately.

```text
ping 192.168.1.3
ping 192.168.1.1
ping 192.168.1.129
ping 192.168.1.130
ping 192.168.1.131
```

If the first packet times out, repeat the ping. Check for replies and 0% packet loss.

## Step 8: Save

File -> Save As -> Assignment15_Subnetting.pkt
