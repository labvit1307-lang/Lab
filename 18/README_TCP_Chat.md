# TCP Multithreaded Chat Application (C++ / Winsock)

## 1. Aim

To implement a multithreaded TCP chat application in C++ using Windows
Winsock socket primitives and capture/analyze its network traffic using
Wireshark.

## 2. Requirements

-   Windows 10/11
-   Visual Studio Code
-   MinGW-w64 / MinGW G++ compiler
-   Wireshark
-   Npcap (include loopback traffic capture support)

## 3. Project files

Keep these two source files in the same folder:

-   `server.cpp`
-   `client.cpp`

The programs use Winsock (`winsock2.h`) for TCP communication and the
Windows `CreateThread()` API to receive messages on a separate thread
while the main thread sends messages.

## 4. Compile the programs

Open the VS Code terminal in the project folder.

Compile the server:

``` powershell
g++ server.cpp -o server.exe -lws2_32
```

Compile the client:

``` powershell
g++ client.cpp -o client.exe -lws2_32
```

If compilation succeeds, `server.exe` and `client.exe` will be created
in the project folder.

> Note: This version uses Windows `CreateThread()`, not `std::thread`.
> Therefore, do not use the earlier `std::thread` source code.

## 5. Run the chat application

### Terminal 1 --- Start the server

``` powershell
.\server.exe
```

Expected message:

``` text
Waiting for client...
```

Keep this terminal open.

### Terminal 2 --- Start the client

Open a second VS Code terminal in the same project folder and run:

``` powershell
.\client.exe
```

Expected messages:

``` text
Connecting to server...
Connected to server!
```

The server terminal should display:

``` text
Client connected!
```

### Test communication

-   Type a message in the client terminal and press Enter. It should
    appear in the server terminal.
-   Type a message in the server terminal and press Enter. It should
    appear in the client terminal.
-   Type `exit` in both terminals to end the chat.

## 6. Capture packets using Wireshark

### A. For the current localhost test

The client code uses:

``` cpp
addr.sin_addr.s_addr = inet_addr("127.0.0.1");
```

`127.0.0.1` is the localhost/loopback address. The traffic stays inside
the same computer, so capture it on the **Npcap Loopback Adapter**, not
the Wi-Fi adapter.

Steps:

1.  Open Wireshark.
2.  On the welcome screen, find **Adapter for loopback traffic capture**
    / **Npcap Loopback Adapter**.
3.  Double-click that interface to start capturing.
4.  Start `server.exe` in one terminal and `client.exe` in another
    terminal.
5.  Exchange several chat messages.
6.  In Wireshark, enter this display filter:

``` text
tcp.port == 8080
```

7.  Press Enter to apply the filter.
8.  Confirm that packets appear with source and destination `127.0.0.1`.

### B. Inspect the TCP packets

Look for these TCP flags:

  -----------------------------------------------------------------------
  TCP flag                            Meaning
  ----------------------------------- -----------------------------------
  SYN                                 Client requests a TCP connection

  SYN, ACK                            Server acknowledges the request

  ACK                                 Acknowledgement; completes the
                                      three-way handshake

  PSH, ACK                            TCP segment carrying application
                                      data (such as a chat message)

  FIN, ACK                            Graceful connection termination

  RST, ACK                            Connection reset; may appear after
                                      a failed or previously closed
                                      connection
  -----------------------------------------------------------------------

The normal TCP three-way handshake is:

1.  Client → Server: `SYN`
2.  Server → Client: `SYN, ACK`
3.  Client → Server: `ACK`

After the handshake, chat data is exchanged. TCP may combine, split, or
acknowledge data differently, so do not expect exactly one packet for
every message.

### C. Read the chat messages with Follow TCP Stream

1.  Select a packet belonging to the chat connection (for example, a
    packet with `PSH, ACK` and destination/source port `8080`).
2.  Right-click the packet.
3.  Select **Follow → TCP Stream**.
4.  Wireshark opens a window showing the data exchanged in that TCP
    connection, when it is available as readable text.
5.  Close the stream window when finished.

### D. Save the capture

1.  Stop the capture using the red Stop button.
2.  Select **File → Save As**.
3.  Save the capture as `TCP_Chat_Capture.pcapng`.

## 7. Optional: Test between two computers on the same Wi-Fi/LAN

The current `127.0.0.1` address only works on the same computer. To test
between two computers:

1.  Connect both computers to the same Wi-Fi network or wired LAN.
2.  On the computer running the server, open PowerShell and run:

``` powershell
ipconfig
```

3.  Find its active Wi-Fi/Ethernet adapter's IPv4 address.
4.  In `client.cpp`, replace `127.0.0.1` with that server IPv4 address.
    For example:

``` cpp
addr.sin_addr.s_addr = inet_addr("192.168.1.10");
```

Use the actual address shown by `ipconfig`; `192.168.1.10` is only an
example. 5. Allow the server application or TCP port `8080` through
Windows Firewall on a private network, if prompted/required. 6. Run the
server on the first computer and the client on the second computer. 7.
Capture on the active Wi-Fi/Ethernet interface in Wireshark and use:

``` text
tcp.port == 8080
```

## 8. Result

A multithreaded TCP chat application was implemented in C++ using
Windows Winsock socket primitives. The server and client exchanged
messages, and Wireshark was used to capture and analyze TCP traffic.

## 9. Important viva points

-   **TCP:** A connection-oriented transport protocol that provides
    reliable, ordered byte-stream delivery.
-   **Winsock:** Windows API for network socket programming.
-   **socket():** Creates a socket.
-   **bind():** Associates the server socket with an IP address and
    port.
-   **listen():** Marks the server socket as ready to accept
    connections.
-   **accept():** Accepts an incoming client connection.
-   **connect():** Requests a connection to the server.
-   **send() / recv():** Send and receive data through the socket.
-   **CreateThread():** Creates a Windows thread. In this program, it
    handles receiving while the main thread handles sending.
-   **Wireshark:** Captures and analyzes network packets.
-   **Display filter:** `tcp.port == 8080` displays TCP packets using
    port 8080.

## 10. Troubleshooting

-   **`std::thread` is not a member of `std`:** Make sure you replaced
    the old code with the Windows `CreateThread()` version.
-   **`inet_pton` is undefined:** In this project, use
    `inet_addr("127.0.0.1")` for the IPv4 address as shown above.
-   **Client says `Connection failed!`:** Start the server first;
    confirm it is listening on port 8080 and that the client uses the
    correct server IP.
-   **Wireshark shows no packets on Wi-Fi:** If the client connects to
    `127.0.0.1`, capture on the Npcap Loopback Adapter instead.
-   **Wireshark shows no packets at all:** Confirm capture is running on
    the correct interface, generate chat traffic after capture starts,
    and reapply `tcp.port == 8080`.
