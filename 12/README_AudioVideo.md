# A. Audio file transfer

## Compilation (Windows CMD / MinGW)

```cmd
g++ audioServer.cpp -o audioServer.exe -lws2_32
g++ audioClient.cpp -o audioClient.exe -lws2_32
```

## Execution

Place an existing MP3 file named `audio.mp3` in the server's working directory.

Terminal 1:

```cmd
.\audioServer.exe
```

Terminal 2:

```cmd
.\audioClient.exe
```

## Expected output

Server:

```text
Waiting for client...
Client connected!
Audio file sent!
```

Client:

```text
Audio file received successfully!
```

## Verify transferred file (same computer)

```cmd
fc /b audio.mp3 received_audio.mp3
```

## Wireshark steps

1. Open Wireshark and select the Npcap loopback capture interface.
2. Start capturing before running the client.
3. Run the server and client using the commands above.
4. Stop capturing after the transfer finishes.
5. Apply display filter: `tcp.port == 8084`.
6. Observe SYN, SYN-ACK, ACK, TCP data segments and connection termination packets.
7. Apply `tcp.port == 8084 && tcp.len > 0` to view data segments.
8. Right-click a packet and select Follow > TCP Stream. Select the server-to-client direction and Raw to inspect the binary data.
9. Save the capture as `audio_transfer.pcapng`.


# B. Video file transfer

## Compilation (Windows CMD / MinGW)

```cmd
g++ videoServer.cpp -o videoServer.exe -lws2_32
g++ videoClient.cpp -o videoClient.exe -lws2_32
```

## Execution

Place an existing MP4 file named `video.mp4` in the server's working directory.

Terminal 1:

```cmd
.\videoServer.exe
```

Terminal 2:

```cmd
.\videoClient.exe
```

## Expected output

Server:

```text
Waiting for client...
Client connected!
Video file sent!
```

Client:

```text
Video file received successfully!
```

## Verify transferred file (same computer)

```cmd
fc /b video.mp4 received_video.mp4
```

## Wireshark steps

1. Open Wireshark and select the Npcap loopback capture interface.
2. Start capturing before running the client.
3. Run the server and client using the commands above.
4. Stop capturing after the transfer finishes.
5. Apply display filter: `tcp.port == 8085`.
6. Observe SYN, SYN-ACK, ACK, TCP data segments and connection termination packets.
7. Apply `tcp.port == 8085 && tcp.len > 0` to view data segments.
8. Right-click a packet and select Follow > TCP Stream. Select the server-to-client direction and Raw to inspect the binary data.
9. Save the capture as `video_transfer.pcapng`.

# Wi-Fi / Ethernet (two computers)

1. Connect both computers to the same network.
2. On the server computer, run:

```cmd
ipconfig
```

3. Replace `127.0.0.1` in the client source with the server's IPv4 address and recompile the client.
4. Allow the server application through Windows Firewall on the trusted private network if prompted.
5. Run the server on one computer and the client on the other.
6. In Wireshark, select the active Wi-Fi or Ethernet interface instead of loopback and repeat the capture steps.
7. Compare the SHA-256 hashes on the respective computers:

```cmd
certutil -hashfile audio.mp3 SHA256
certutil -hashfile received_audio.mp3 SHA256
certutil -hashfile video.mp4 SHA256
certutil -hashfile received_video.mp4 SHA256
```
