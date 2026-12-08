# A. Arithmetic Calculator

## Compilation commands (Windows CMD)

``` cmd
g++ arithematicServer.cpp -o arithematicServer.exe -lws2_32
g++ arithematicClient.cpp -o arithematicClient.exe -lws2_32
```

## Execution commands

Terminal 1:

``` cmd
arithematicServer.exe
```

Terminal 2:

``` cmd
arithematicClient.exe
```

## Expected output

Client:

``` text
Enter first number: 20
Enter second number: 10
Enter operator (+, -, *, /): +
Result = 30
```

Server:

``` text
Waiting for client...
Client connected!
Result: 30
```

## Wireshark steps

1.  Open Wireshark and select the Npcap loopback interface (Adapter for
    loopback traffic capture).
2.  Start capturing before executing the server and client.
3.  Execute the programs and enter the sample inputs.
4.  Apply the display filter `tcp.port == 8082`.
5.  Observe SYN, SYN-ACK, ACK, data transfer and connection termination
    packets.
6.  Right-click a data packet and select Follow \> TCP Stream. Select
    Hex Dump to inspect the binary operator, operands and result.
7.  Stop capture and save as `Arithmetic.pcapng`.

# B. Trigonometry Calculator

## Compilation commands (Windows CMD)

``` cmd
g++ trignoServer.cpp -o trignoServer.exe -lws2_32
g++ trignoClient.cpp -o trignoClient.exe -lws2_32
```

## Execution commands

Terminal 1:

``` cmd
trignoServer.exe
```

Terminal 2:

``` cmd
trignoClient.exe
```

## Expected output

Client:

``` text
Trigonometry Calculator
1. Sin
2. Cos
3. Tan
Enter your choice: 1
Enter angle in degrees: 30
Result = 0.5
```

Server:

``` text
Waiting for client...
Client connected!
Result: 0.5
```

## Wireshark steps

1.  Open Wireshark and select the Npcap loopback interface.
2.  Start capturing before executing the server and client.
3.  Execute the programs and enter the sample inputs.
4.  Apply the display filter `tcp.port == 8083`.
5.  Observe SYN, SYN-ACK, ACK, data transfer and connection termination
    packets.
6.  Right-click a data packet and select Follow \> TCP Stream. Select
    Hex Dump to inspect the binary choice, angle and result.
7.  Stop capture and save as `Trigonometry.pcapng`.

## Wi-Fi / Ethernet (two computers)

1.  Connect both computers to the same network.

2.  On the server computer, run:

    ``` cmd
    ipconfig
    ```

3.  Replace `127.0.0.1` in the relevant client source with the server's
    IPv4 address and recompile.

4.  Allow the relevant server executable through Windows Firewall on the
    trusted private network if prompted.

5.  Select the active Wi-Fi or Ethernet interface in Wireshark on either
    endpoint.

6.  Start capture, execute the server first and then the client on the
    other computer.

7.  Apply `tcp.port == 8082` or `tcp.port == 8083` as appropriate.
