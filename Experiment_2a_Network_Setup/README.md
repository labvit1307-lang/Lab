# Experiment 2(a): Setting Up Small Wired & Wireless Networks and Networking Commands

> Note: See also `../2/Assignment 2.pkt` and `../2/readme.md` for the Packet Tracer `.pkt` file and full combined walkthrough.

## Objective
1. Set up a small wired network (2–4 PCs via Switch/Hub) and a wireless network (Laptops via Access Point) using Cisco Packet Tracer.
2. Understand LAN card installation, UTP straight-through/crossover cable preparation (T568B/T568A), static IP addressing, and `ping` verification.
3. Practice essential OS networking commands: `ping`, `pathping`, `ipconfig`/`ifconfig`, `arp`, `netstat`, `nbtstat`, `nslookup`, `route`, `traceroute`/`tracert`, and `nmap`.

---

## Part 1: Physical Lab Concepts (LAN Card & Cable Preparation)

### LAN Card Installation
- Power off the PC, insert the PCIe/PCI NIC (or USB Ethernet adapter) into an available slot, and install/verify the driver in Device Manager.

### Ethernet Cable Color Coding (UTP Cat5e/Cat6)
- **T568B Standard:** White-Orange, Orange, White-Green, Blue, White-Blue, Green, White-Brown, Brown.
- **T568A Standard:** White-Green, Green, White-Orange, Blue, White-Blue, Orange, White-Brown, Brown.
- **Straight-Through Cable (PC ↔ Switch/Hub):** Same standard (T568B) on both ends.
- **Cross-Over Cable (PC ↔ PC / Switch ↔ Switch):** T568A on one end, T568B on the other.

---

## Part 2: Wired Network Setup (Cisco Packet Tracer)

1. Add **4 PCs** (`PC0–PC3`) and **1 Cisco 2960 Switch** (or Hub-PT).
2. Connect each PC (`FastEthernet0`) to the Switch (`Fa0/1–Fa0/4`) using **Copper Straight-Through** cables.
3. Configure Static IPs (**PC → Desktop → IP Configuration**):

| Device | Switch Port | IP Address | Subnet Mask |
|---|---|---|---|
| PC0 | Fa0/1 | 192.168.1.1 | 255.255.255.0 |
| PC1 | Fa0/2 | 192.168.1.2 | 255.255.255.0 |
| PC2 | Fa0/3 | 192.168.1.3 | 255.255.255.0 |
| PC3 | Fa0/4 | 192.168.1.4 | 255.255.255.0 |

4. From `PC0 → Desktop → Command Prompt`:
```cmd
ping 192.168.1.2
ping 192.168.1.3
ping 192.168.1.4
```

---

## Part 3: Wireless Network Setup (Cisco Packet Tracer)

1. Add **2 Laptops** (`Laptop0`, `Laptop1`) and **1 Access Point-PT**.
2. On **Access Point → Config → Port 1**: set Port Status `On`, SSID `CN_LAB`, Channel `6`, Authentication `Disabled` (or WPA2-PSK).
3. On each **Laptop → Physical**: power off → remove wired FastEthernet module → insert **WPC300N** wireless module → power on.
4. Open **Laptop → Desktop → PC Wireless → Connect**, select `CN_LAB`, and click **Connect**.
5. Assign Static IPs on Wireless0:
   - `Laptop0`: `192.168.2.1` / `255.255.255.0`
   - `Laptop1`: `192.168.2.2` / `255.255.255.0`
6. Test from `Laptop0`:
```cmd
ping 192.168.2.2
```

---

## Part 4: Hands-On Networking Commands (Windows CMD / Linux)

| Command (Windows) | Linux Equivalent | Purpose |
|---|---|---|
| `ipconfig` / `ipconfig /all` | `ifconfig` / `ip addr` | Display IP, subnet mask, gateway, and MAC address |
| `ping 127.0.0.1` / `ping google.com` | `ping` | Test local TCP/IP stack and remote reachability (ICMP) |
| `pathping google.com` | `mtr google.com` | Combines `tracert` and `ping` to measure per-hop packet loss |
| `arp -a` | `arp -a` / `ip neigh` | Display IP-to-MAC address resolution cache |
| `netstat -an` | `netstat -tuln` / `ss -tuln` | Show active connections and listening TCP/UDP ports |
| `nbtstat -n` / `nbtstat -c` | `nmblookup` (Samba) | Display local NetBIOS names and NetBIOS name cache |
| `nslookup google.com` | `nslookup` / `dig` | Query DNS records and resolve domain names to IPs |
| `route print` | `route -n` / `ip route` | View local IP routing table |
| `tracert google.com` | `traceroute google.com` | Trace hop-by-hop path to destination |
| `nmap 127.0.0.1` | `nmap 127.0.0.1` | Scan open ports and running services (requires Nmap installed) |
