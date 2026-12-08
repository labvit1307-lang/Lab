# Experiment 17: Wired Packet Format Analyzer (Ethernet, IPv4, TCP, UDP)

## Compilation (Windows CMD / PowerShell - MinGW)

```cmd
g++ packet_analyzer.cpp -o packet_analyzer.exe
```

## Capture in Wireshark (Wired Ethernet)

1. Open Wireshark and start capturing on the **Ethernet** interface.
2. Generate wired network traffic (e.g., `ping`, `curl`, or TCP/UDP client-server traffic).
3. Stop the capture.
4. Select **File > Save As**.
5. In **Save as type**, choose **Wireshark/tcpdump/... - pcap** (`.pcap`, **not** `.pcapng`) and save as `capture.pcap` in this folder.

## Execution

Analyze a Wireshark `.pcap` file:

```cmd
packet_analyzer.exe capture.pcap
```

Or run without arguments and press **Enter** to test with the built-in sample Ethernet/IPv4/TCP and UDP frames:

```cmd
packet_analyzer.exe
```

## Expected Output (Built-in Sample)

```text
================ Packet #1 (54 bytes) ================
[1] Ethernet II Header:
    Destination MAC : aa:bb:cc:dd:ee:ff
    Source MAC      : 11:22:33:44:55:66
    EtherType       : 0x0800 (IPv4)
[2] IPv4 Header:
    Version         : 4
    Header Length   : 20 bytes
    Total Length    : 40 bytes
    Identification  : 0x1234
    Flags / Offset  : 0x4000
    TTL             : 64
    Protocol        : 6 (TCP)
    Checksum        : 0x0000
    Source IP       : 192.168.1.10
    Destination IP  : 192.168.1.20
[3] TCP Header:
    Source Port     : 49153
    Destination Port: 80
    Sequence Number : 1
    Ack Number      : 0
    Header Length   : 20 bytes
    Flags           : SYN (0x02)
    Window Size     : 64240
    Checksum        : 0x0000
    Payload Size    : 0 bytes
```
