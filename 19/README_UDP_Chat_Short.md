# Practical 19 - UDP Multithreaded Chat

## Compilation (PowerShell)

```powershell
g++ server.cpp -o server.exe -lws2_32
g++ client.cpp -o client.exe -lws2_32
```

## Terminal 1 - Server

```powershell
.\server.exe
```

## Terminal 2 - Client

```powershell
.\client.exe
```

## Expected output

Type `Hello Server!` in the client, then `Hello Client!` in the server.

Server terminal:

```text
UDP Server Started...
Waiting for client...

Client: Client connected

Client: Hello Server!
Hello Client!
exit
```

Client terminal:

```text
UDP Client Started!
Hello Server!

Server: Hello Client!
exit
```

Type `exit` in both terminals to stop the programs.

## Wireshark steps

1. Open Wireshark and start capture on **Adapter for loopback traffic capture** (Npcap Loopback Adapter).
2. Run the server first, then the client.
3. Exchange chat messages.
4. Apply the display filter:

```text
udp.port == 8080
```

5. Inspect the UDP source port, destination port, length, checksum and payload. Look for `Client connected`, `Hello Server!` and `Hello Client!`.
6. Right-click a chat packet and select **Follow > UDP Stream** to view messages.
7. Enter `exit` in both terminals, stop capture and save as `UDP_Chat_Capture.pcapng`.

## Two computers (Wi-Fi/Ethernet)

1. Connect both computers to the same Wi-Fi or wired LAN.
2. On the server computer run:

```powershell
ipconfig
```

3. Replace `127.0.0.1` in `client.cpp` with the server's actual IPv4 address and recompile the client.
4. Allow inbound UDP port 8080 or the server application on the private network in Windows Firewall if required.
5. Start capture on the active Wi-Fi/Ethernet interface, run the server and then the client, and exchange messages.
6. Apply `udp.port == 8080`, inspect the packets and save the capture.
