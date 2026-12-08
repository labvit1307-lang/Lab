# Hamming Code Error Detection and Correction

## Compile (Windows - MinGW)

Open Command Prompt in the project folder:

```bash
g++ server.cpp -o server.exe -lws2_32
g++ client.cpp -o client.exe -lws2_32
```

## Run

Open two Command Prompt windows in the project folder.

**Terminal 1 - Server**
```bash
server.exe
```

**Terminal 2 - Client**
```bash
client.exe
```

Enter a character in the client and choose `y` to introduce an error or `n` for no error.

## Wireshark Steps

1. Open Wireshark.
2. Select **Npcap Loopback Adapter** (the program uses `127.0.0.1`).
3. Enter this capture filter:
   ```text
   tcp port 8080
   ```
4. Click **Start** to begin capturing.
5. Run the server first, then run the client in the two terminals.
6. Enter a character in the client and send the Hamming code.
7. Stop the capture in Wireshark.
8. Use the display filter:
   ```text
   tcp.port == 8080
   ```
9. Select a TCP packet and expand **Transmission Control Protocol** and **Data** to view the captured traffic.
