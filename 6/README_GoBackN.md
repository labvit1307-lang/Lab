# Compilation commands

```cmd
g++ server.cpp -o server.exe -lws2_32
g++ client.cpp -o client.exe -lws2_32
```

# Execution commands

Terminal 1:
```cmd
server.exe
```

Terminal 2:
```cmd
client.exe
```

# Wireshark steps

1. Open Wireshark and select Adapter for loopback traffic capture (Npcap).
2. Start capturing before running the client.
3. Run the server and client in separate terminals.
4. Enter `ABCD` on the client and `2` on the server to simulate frame loss. Use `-1` for no loss in a separate run (restart both programs).
5. Apply display filter `tcp.port == 8080`.
6. Apply `tcp.port == 8080 && tcp.len > 0` to view application data.
7. Right-click a packet and select Follow > TCP Stream. Inspect the window count, sequence numbers, data and cumulative ACKs. TCP may combine or split application frames across packets.
8. For frame loss, observe application payloads `40A1B2C3D`, ACK `2`, retransmitted window `22C3D`, and ACK `4`. The simulated loss is not an actual TCP packet loss.
9. Stop capture and save using File > Save As (`GoBackN.pcapng`).

# Expected output without frame loss

## Client
```text
Enter message (maximum 8 characters): ABCD

Sending window:
Sending Frame 0 Data: A
Sending Frame 1 Data: B
Sending Frame 2 Data: C
Sending Frame 3 Data: D
Received ACK: 4

All frames sent successfully!
```

## Server
```text
Enter frame number to lose (0-7), or -1 for no loss: -1
Server waiting...

Received Frame: 0 Data: A
Frame accepted!
Data: A

Received Frame: 1 Data: B
Frame accepted!
Data: B

Received Frame: 2 Data: C
Frame accepted!
Data: C

Received Frame: 3 Data: D
Frame accepted!
Data: D

ACK 4 sent!
```

# Expected output with frame loss

## Client
```text
Enter message (maximum 8 characters): ABCD

Sending window:
Sending Frame 0 Data: A
Sending Frame 1 Data: B
Sending Frame 2 Data: C
Sending Frame 3 Data: D
Received ACK: 2
Frame lost! Going back to Frame 2

Sending window:
Sending Frame 2 Data: C
Sending Frame 3 Data: D
Received ACK: 4

All frames sent successfully!
```

## Server
```text
Enter frame number to lose (0-7), or -1 for no loss: 2
Server waiting...

Received Frame: 0 Data: A
Frame accepted!
Data: A

Received Frame: 1 Data: B
Frame accepted!
Data: B

Received Frame: 2 Data: C
Frame 2 lost!

Received Frame: 3 Data: D
Out of order frame rejected!

ACK 2 sent!

Received Frame: 2 Data: C
Frame accepted!
Data: C

Received Frame: 3 Data: D
Frame accepted!
Data: D

ACK 4 sent!
```
