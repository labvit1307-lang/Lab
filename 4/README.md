## Compilation (Windows -- MinGW)

``` cmd
g++ server.cpp -o server.exe -lws2_32
g++ client.cpp -o client.exe -lws2_32
```

## Terminal 1 -- Server

``` cmd
.\server.exe
```

## Terminal 2 -- Client

``` cmd
.\client.exe
```

Enter 8-bit binary data: `10101010`

Introduce error? (y/n): `y`

For the no-error case, restart both programs and enter `n` instead.

## Wireshark Steps

1.  Open Wireshark.
2.  Select **Adapter for loopback traffic capture** (Npcap Loopback
    Adapter).
3.  Start capturing before running the server and client.
4.  Apply the display filter: `tcp.port == 8080`
5.  Run the server and client using the above commands.
6.  Enter the binary data and select `y` to introduce an error.
7.  Stop the capture after transmission completes.
8.  Apply the filter: `tcp.port == 8080 && tcp.len > 0`
9.  Right-click a captured data packet and select **Follow \> TCP
    Stream**.
10. Observe the corrupted frame, `N` (negative acknowledgement),
    retransmitted correct frame and `A` (acknowledgement).
11. Repeat with `n` to capture error-free transmission.
12. Save the capture using **File \> Save As** with the `.pcapng`
    extension.

## Expected Output (With Error)

### Client

```text
Enter 8-bit binary data: 10101010
CRC: 01011111
Final Frame: 1010101001011111
Introduce error? (y/n): y
Frame sent: 0010101001011111
Error detected! Sending correct frame again.
Data received successfully!
```

### Server

```text
Server waiting...
Received Frame: 0010101001011111
CRC Remainder: 10001001
Error Detected!
Retransmitted Frame: 1010101001011111
Error Corrected by Retransmission!
Correct Data: 10101010
```

## Expected Output (Without Error)

### Client

```text
Enter 8-bit binary data: 10101010
CRC: 01011111
Final Frame: 1010101001011111
Introduce error? (y/n): n
Frame sent: 1010101001011111
Data received successfully!
```

### Server

```text
Server waiting...
Received Frame: 1010101001011111
CRC Remainder: 00000000
No Error Detected!
```
