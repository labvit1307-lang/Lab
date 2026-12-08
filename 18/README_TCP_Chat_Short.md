# TCP Multithreaded Chat

## Compilation (PowerShell)

```powershell
g++ server.cpp -o server.exe -lws2_32
g++ client.cpp -o client.exe -lws2_32
```

## Execution

Terminal 1:

```powershell
.\server.exe
```

Terminal 2:

```powershell
.\client.exe
```

## Expected output

Server terminal (type `Hello Client!` after receiving the client message):

```text
Waiting for client...
Client connected!

Client: Hello Server!
Hello Client!
exit
```

Client terminal (type `Hello Server!` first):

```text
Connecting to server...
Connected to server!
Hello Server!

Server: Hello Client!
exit
```

Type `exit` in both terminals after exchanging messages. Typed input is shown alongside program output; blank lines and timing may vary.

## Wireshark steps

1. Open Wireshark and start capturing on **Adapter for loopback traffic capture** (Npcap).
2. Start the server, then the client.
3. Exchange the sample messages and enter `exit` in both terminals.
4. Apply the display filter:

```text
tcp.port == 8080
```

5. Inspect SYN, SYN-ACK and ACK packets for the TCP handshake, data segments for chat messages, and FIN/ACK or RST packets for connection closure.
6. To inspect data segments, apply:

```text
tcp.port == 8080 && tcp.len > 0
```

7. Right-click a data packet and select **Follow > TCP Stream**. Verify `Hello Server!` and `Hello Client!` in the exchanged data.
8. Stop capture and save as `TCP_Chat_Capture.pcapng`.

## Wired/Wireless communication between two machines

1. Connect both computers to the same Wi-Fi or Ethernet LAN.
2. On the server computer, run:

```powershell
ipconfig
```

3. Replace `127.0.0.1` in `client.cpp` with the server computer's actual IPv4 address.
4. Allow the server application on the private network through Windows Firewall if required.
5. Recompile the client and run the server first, then the client on the other computer.
6. Capture on the active Wi-Fi/Ethernet interface and apply `tcp.port == 8080`.
7. Exchange messages, inspect the TCP stream and save the capture.
