## Compilation commands

```cmd
g++ server.cpp -o server.exe -lws2_32
g++ client.cpp -o client.exe -lws2_32
```

## Execution commands

Terminal 1:

```cmd
server.exe
```

Terminal 2:

```cmd
client.exe
```

## Wireshark steps

1. Open Wireshark.
2. Select Adapter for loopback traffic capture (Npcap Loopback Adapter).
3. Start capturing before executing the client.
4. Apply the display filter `tcp.port == 8080`.
5. Run the server and client. Enter `AB` in the client.
6. Enter `n` in the server to demonstrate normal transmission.
7. Restart both programs and enter `y` in the server to simulate first ACK loss.
8. Apply `tcp.port == 8080 && tcp.len > 0` to view application data and acknowledgements.
9. Expand TCP payload or right-click a packet and select Follow > TCP Stream.
10. Observe frames `0A` and `1B` and application ACKs `0` and `1`. With ACK loss, observe `0A` twice, approximately 2 seconds apart, before ACK `0` and frame `1B`. TCP-level ACKs may still appear; the simulated loss is of the application ACK.
11. Stop capture and save using File > Save As (`OneBitARQ.pcapng`).

## Expected output without ACK loss

Client:

```text
Enter message: AB

Sending Frame: 0 Data: A
ACK 0 received!

Sending Frame: 1 Data: B
ACK 1 received!

Message sent successfully!
```

Server:

```text
Simulate loss of first ACK? (y/n): n
Server waiting...

Received Frame: 0 Data: A
New frame received successfully!
Received Data: A
ACK 0 sent!

Received Frame: 1 Data: B
New frame received successfully!
Received Data: B
ACK 1 sent!
```

## Expected output with ACK loss

Client:

```text
Enter message: AB

Sending Frame: 0 Data: A
ACK lost! Timeout. Resending frame...
ACK 0 received!

Sending Frame: 1 Data: B
ACK 1 received!

Message sent successfully!
```

Server:

```text
Simulate loss of first ACK? (y/n): y
Server waiting...

Received Frame: 0 Data: A
New frame received successfully!
Received Data: A
First ACK lost!

Received Frame: 0 Data: A
Duplicate frame received!
ACK 0 sent!

Received Frame: 1 Data: B
New frame received successfully!
Received Data: B
ACK 1 sent!
```
