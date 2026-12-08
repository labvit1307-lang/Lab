# Assignment 14 --- Packet Analysis Using Wireshark

## Aim

To capture and analyze Ethernet, IP, TCP and UDP packets using
Wireshark.

## Requirements

-   Windows PC
-   CMD
-   Wireshark with Npcap
-   Wi-Fi connection

## Part A --- Wireless capture (Wi-Fi)

### 1. Find your IP address and gateway

Open CMD and run:

``` cmd
ipconfig
```

Under the Wi-Fi adapter, note the IPv4 Address and Default Gateway.

### 2. Start Wireshark

1.  Open Wireshark.
2.  Double-click the **Wi-Fi** interface.
3.  Keep the capture running.

### 3. Generate traffic

Open CMD and run these commands:

``` cmd
ping <your-default-gateway>
curl -4 http://example.com
nslookup google.com
```

Replace `<your-default-gateway>` with the Default Gateway shown by
`ipconfig`, for example `192.168.1.1`.

### 4. Stop and save

1.  Click the red Stop button in Wireshark.
2.  Select **File → Save As**.
3.  Save as `Assignment14_WiFi.pcapng`.

## Part B --- Localhost capture (one PC)

Use this part to capture local TCP and UDP chat traffic between programs
running on the same PC. This is loopback traffic, not a physical
Ethernet cable capture.

### 1. Start loopback capture

1.  Open Wireshark.
2.  Double-click **Adapter for loopback traffic capture** / **Npcap
    Loopback Adapter**.
3.  Keep capturing.

### 2. Generate local traffic

Use your existing TCP chat and UDP chat programs from the earlier
practicals.

For each program:
1. Open two CMD or VS Code terminals in its project folder.
2. Run the server first.
3. Run the client in the second terminal.
4. Exchange a few messages.

Use these Wireshark filters:

TCP chat:

``` text
tcp.port == 8080
```

UDP chat:

``` text
udp.port == 8080
```

If your program uses another port, replace `8080` with that port.

### 3. Stop and save

Stop the capture and save it as `Assignment14_Loopback.pcapng`.

## Part C --- Analyze packet formats

Enter a filter in Wireshark's display-filter bar and press Enter. Select
a packet and expand the protocol in the packet details panel.

### 1. Ethernet

Filter:

``` text
eth
```

Expand **Ethernet II**.

  Field                   Size Purpose
  ----------------- ---------- ----------------------------------
  Destination MAC      6 bytes Destination device on local link
  Source MAC           6 bytes Sender device
  EtherType            2 bytes Identifies upper-layer protocol
  Payload             Variable Carries data

Ethernet II header: **14 bytes**. Common EtherTypes: IPv4 `0x0800`, ARP
`0x0806`, IPv6 `0x86DD`.

Note: Loopback capture does not contain normal physical Ethernet MAC
headers. Inspect Ethernet II using the Wi-Fi capture if Wireshark
exposes that header.

### 2. IPv4

Filter:

``` text
ip
```

Expand **Internet Protocol Version 4**.

  Field                  Size Purpose
  ----------------- --------- ---------------------------
  Version              4 bits IP version
  IHL                  4 bits Header length
  DSCP/ECN             8 bits Traffic handling
  Total Length        16 bits Total IP packet length
  Identification      16 bits Fragment identification
  Flags                3 bits Fragmentation control
  Fragment Offset     13 bits Fragment position
  TTL                  8 bits Limits packet lifetime
  Protocol             8 bits Identifies TCP, UDP, etc.
  Header Checksum     16 bits Header error check
  Source IP           32 bits Sender IP
  Destination IP      32 bits Receiver IP

IPv4 header: **20--60 bytes**. Protocol numbers: ICMP `1`, TCP `6`, UDP
`17`.

### 3. TCP

Filter:

``` text
tcp
```

Expand **Transmission Control Protocol**.

  Field                        Size Purpose
  ----------------------- --------- ---------------------------
  Source Port               16 bits Sender application port
  Destination Port          16 bits Receiver application port
  Sequence Number           32 bits Byte sequence position
  Acknowledgment Number     32 bits Next expected byte
  Data Offset                4 bits TCP header length
  Flags                      9 bits Connection control
  Window Size               16 bits Flow control
  Checksum                  16 bits Error detection
  Urgent Pointer            16 bits Urgent data information

TCP header: **20--60 bytes**. TCP is connection-oriented and provides
reliable, ordered delivery.

Important flags: SYN, ACK, FIN, RST, PSH and URG.

To find SYN packets:

``` text
tcp.flags.syn == 1
```

TCP three-way handshake:
1. Client sends SYN.
2. Server replies with SYN, ACK.
3. Client sends ACK.

To view one connection:

``` text
tcp.stream == 0
```

Replace `0` with the stream number for the selected connection.

### 4. UDP

Filter:

``` text
udp
```

Expand **User Datagram Protocol**.

  Field                   Size Purpose
  ------------------ --------- ----------------------
  Source Port          2 bytes Sender port
  Destination Port     2 bytes Receiver port
  Length               2 bytes UDP header plus data
  Checksum             2 bytes Error detection

UDP header: **8 bytes**. UDP is connectionless and does not use a
TCP-style handshake.

## Part D --- Useful Wireshark filters

  Filter                 Purpose
  ---------------------- -------------------------------
  `eth`                  Ethernet packets
  `ip`                   IPv4 packets
  `tcp`                  TCP packets
  `udp`                  UDP packets
  `icmp`                 Ping packets
  `arp`                  ARP packets
  `dns`                  DNS packets
  `tcp.port == 80`       TCP traffic on port 80
  `udp.port == 53`       UDP traffic on port 53
  `tcp.flags.syn == 1`   TCP SYN packets
  `tcp.port == 8080`     TCP chat traffic on port 8080
  `udp.port == 8080`     UDP chat traffic on port 8080

## Part E --- Save captures

Use **File → Save As** and save:
- `Assignment14_WiFi.pcapng`
- `Assignment14_Loopback.pcapng`

## Result

Captured network traffic using Wireshark and analyzed Ethernet, IPv4,
TCP and UDP packet fields. Wireless traffic was captured on the Wi-Fi
interface, and local TCP/UDP chat traffic was captured using the Npcap
Loopback Adapter.

## Note

Only one PC is available: - Use **Wi-Fi** to capture wireless traffic
generated by `ping`, `curl` and `nslookup`. - Use **Npcap Loopback
Adapter** to capture local TCP and UDP chat traffic between server and
client programs on the same PC. - Loopback is not a physical wired
Ethernet connection and does not show physical Ethernet MAC frames. A
real wired peer-to-peer demonstration requires another computer and an
Ethernet connection.
