# Practical 19 --- UDP Multithreaded Chat (Windows C++)

## 1. Files

Keep these files in the same folder:

-   `server.cpp`
-   `client.cpp`

## 2. Compile

Open the VS Code PowerShell terminal in the project folder.

Compile the server:

``` powershell
g++ server.cpp -o server.exe -lws2_32
```

Compile the client:

``` powershell
g++ client.cpp -o client.exe -lws2_32
```

## 3. Run

### Terminal 1 --- Server

``` powershell
.\server.exe
```

Wait for:

``` text
UDP Server Started...
Waiting for client...
```

### Terminal 2 --- Client

Open a second terminal in the same folder and run:

``` powershell
.\client.exe
```

The client sends an initial registration message to the server. The
server should display:

``` text
Client: Client connected
```

## 4. Test chat

-   Type a message in the client terminal and press Enter.
-   The message should appear in the server terminal.
-   Type a reply in the server terminal and press Enter.
-   The reply should appear in the client terminal.
-   Type `exit` in either terminal to stop that program.

## 5. Capture packets using Wireshark

1.  Open Wireshark.
2.  For the current localhost test (`127.0.0.1`), select **Npcap
    Loopback Adapter** / **Adapter for loopback traffic capture**.
3.  Start packet capture.
4.  Run the server and client and exchange messages.
5.  Apply this display filter:

``` text
udp.port == 8080
```

6.  Select a UDP packet to inspect its source port, destination port,
    length, and payload.
7.  To view readable message contents, expand **User Datagram Protocol**
    and **Data** in the packet details, or use **Follow → UDP Stream**
    if available in your Wireshark version.
8.  Stop capture and save it using **File → Save As**, for example
    `UDP_Chat_Capture.pcapng`.

## 6. Optional --- Two computers on the same Wi-Fi/LAN

The current client uses `127.0.0.1`, which only connects to the same
computer.

1.  Connect both computers to the same Wi-Fi network or wired LAN.
2.  On the server computer, run `ipconfig` and find its active
    Wi-Fi/Ethernet IPv4 address.
3.  In `client.cpp`, replace `127.0.0.1` in `inet_addr("127.0.0.1")`
    with the server computer's actual IPv4 address.
4.  Allow the program or UDP port `8080` through Windows Firewall on a
    private network if required.
5.  Run the server on the first computer and the client on the second.
6.  Capture on the active Wi-Fi/Ethernet interface in Wireshark and use:

``` text
udp.port == 8080
```

## 7. Result

Implemented a multithreaded UDP chat application using C++ Winsock.
Messages were exchanged between client and server, and UDP packets were
captured and inspected using Wireshark.

## Note

UDP is connectionless and does not guarantee delivery, ordering, or
retransmission. This simple practical uses a server and client endpoint;
it demonstrates two-way UDP messaging, not automatic peer discovery.
