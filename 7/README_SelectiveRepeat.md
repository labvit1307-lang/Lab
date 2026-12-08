# Compilation commands

```cmd
g++ server.cpp -o server.exe -lws2_32
g++ client.cpp -o client.exe -lws2_32
```

# Execution commands

Terminal 1:
```cmd
.\server.exe
```
Terminal 2:
```cmd
.\client.exe
```

# Wireshark steps

1. Select the Adapter for loopback traffic capture (Npcap).
2. Start capture before executing the server and client.
3. Apply display filter `tcp.port == 8080`.
4. Enter `ABCD` on the client and `2` on the server to simulate frame loss.
5. Apply `tcp.port == 8080 && tcp.len > 0` to view application data.
6. Right-click a packet and select Follow > TCP Stream. Observe frame payloads `0A`, `1B`, `2C`, `3D`, replies `0`, `1`, `N`, `3`, and retransmitted `2C` followed by `2`. The NACK is an application-level reply; TCP may combine multiple frames into one segment.
7. Stop capture and save as `SelectiveRepeat.pcapng`.
8. Restart both programs and repeat with `-1` on the server for no loss.

# Expected output without frame loss

Client:
```text
Enter message (maximum 8 characters): ABCD
Sending Frame 0 Data: A
Sending Frame 1 Data: B
Sending Frame 2 Data: C
Sending Frame 3 Data: D
Received ACK for Frame 0
Received ACK for Frame 1
Received ACK for Frame 2
Received ACK for Frame 3

All frames sent successfully!
```

Server:
```text
Enter frame number to lose (0-7), or -1 for no loss: -1
Server waiting...
Received Frame 0 Data: A
Frame accepted and stored!
ACK 0 sent!
Received Frame 1 Data: B
Frame accepted and stored!
ACK 1 sent!
Received Frame 2 Data: C
Frame accepted and stored!
ACK 2 sent!
Received Frame 3 Data: D
Frame accepted and stored!
ACK 3 sent!

All frames received successfully!
Received message: ABCD
```

# Expected output with frame loss

Client:
```text
Enter message (maximum 8 characters): ABCD
Sending Frame 0 Data: A
Sending Frame 1 Data: B
Sending Frame 2 Data: C
Sending Frame 3 Data: D
Received ACK for Frame 0
Received ACK for Frame 1
Received NACK for Frame 2
Received ACK for Frame 3
Retransmitting Frame 2
Received ACK for Frame 2

All frames sent successfully!
```

Server:
```text
Enter frame number to lose (0-7), or -1 for no loss: 2
Server waiting...
Received Frame 0 Data: A
Frame accepted and stored!
ACK 0 sent!
Received Frame 1 Data: B
Frame accepted and stored!
ACK 1 sent!
Received Frame 2 Data: C
Frame 2 lost!
NACK 2 sent!
Received Frame 3 Data: D
Frame accepted and stored!
ACK 3 sent!
Retransmitted Frame 2
Frame accepted!
ACK 2 sent!

All frames received successfully!
Received message: ABCD
```
