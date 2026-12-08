# Compilation (Windows MinGW, CMD)

```cmd
g++ UDPserver.cpp -o UDPserver.exe -lws2_32
g++ UDPclient.cpp -o UDPclient.exe -lws2_32
```

# Execution

Place `script.cpp`, `text.txt`, `audio.mp3` and `video.mp4` in the client working directory.

Terminal 1:

```cmd
UDPserver.exe
```

Terminal 2:

```cmd
UDPclient.exe
```

# Expected output

## Client

```text
Sending script.cpp
script.cpp sent successfully!
Sending text.txt
text.txt sent successfully!
Sending audio.mp3
audio.mp3 sent successfully!
Sending video.mp4
video.mp4 sent successfully!
All files sent!
```

## Server

```text
Server waiting for client...
received_script.cpp received successfully!
received_text.txt received successfully!
received_audio.mp3 received successfully!
received_video.mp4 received successfully!
All files received!
```

# File verification (same working directory)

```cmd
fc /b script.cpp received_script.cpp
fc /b text.txt received_text.txt
fc /b audio.mp3 received_audio.mp3
fc /b video.mp4 received_video.mp4
```

Expected result for each comparison: no differences encountered.

# Wireshark steps

1. Open Wireshark with Npcap installed.
2. Select Adapter for loopback traffic capture for same-machine execution, or Wi-Fi/Ethernet for two-machine execution.
3. Start capture before running the server and client.
4. Run the server and then the client using the commands above.
5. Stop capture after the transfer completes.
6. Apply the display filter:

   ```text
   udp.port == 8086
   ```

7. Inspect client-to-server data datagrams and server-to-client application ACK datagrams. Expand User Datagram Protocol and inspect the packet bytes. With the usual Windows MinGW structure layout, UDP payloads are 1040 bytes for data and 8 bytes for ACKs.
8. Right-click a matching packet and select Follow > UDP Stream.
9. Save the capture as `UDP_FileTransfer.pcapng`.

# Two-machine execution (Wi-Fi/Ethernet)

1. Connect both computers to the same network.
2. On the server computer, run:

   ```cmd
   ipconfig
   ```

3. Replace `127.0.0.1` in `UDPclient.cpp` with the server's IPv4 address.
4. If required, allow inbound UDP port 8086 on the server's private network firewall (administrator CMD):

   ```cmd
   netsh advfirewall firewall add rule name="UDP Lab 8086" dir=in action=allow protocol=UDP localport=8086 profile=private
   ```

5. Compile and run the server on the receiving computer and the client on the sending computer using the commands above.
6. Select the active Wi-Fi or Ethernet interface in Wireshark and apply `udp.port == 8086`.
7. Verify each original and received file using matching SHA-256 hashes on the respective computers, for example:

   ```cmd
   certutil -hashfile audio.mp3 SHA256
   certutil -hashfile received_audio.mp3 SHA256
   ```

8. Remove the temporary firewall rule after the lab if it was added:

   ```cmd
   netsh advfirewall firewall delete rule name="UDP Lab 8086"
   ```
