# A. Say Hello to Each Other

## Compilation commands
```cmd
g++ helloServer.cpp -o helloServer.exe -lws2_32
g++ helloClient.cpp -o helloClient.exe -lws2_32
```

## Execution commands (Command Prompt)
Terminal 1:
```cmd
helloServer.exe
```
Terminal 2:
```cmd
helloClient.exe
```

## Expected output
Server:
```text
Waiting for client...
Client connected!
Client: Hello Server!
```
Client:
```text
Server: Hello Client!
```

## Wireshark steps
1. Open Wireshark and select the Adapter for loopback traffic capture (Npcap Loopback Adapter).
2. Start capturing before running the server and client.
3. Execute the server followed by the client.
4. Apply the display filter `tcp.port == 8080`.
5. Observe SYN, SYN-ACK, ACK, data packets and connection termination.
6. Right-click a data packet and select Follow > TCP Stream.
7. Observe `Hello Server!` and `Hello Client!`.
8. Stop capture and save as `Hello.pcapng`.

# B. File Transfer

## Compilation commands
```cmd
g++ fileServer.cpp -o fileServer.exe -lws2_32
g++ fileClient.cpp -o fileClient.exe -lws2_32
```

## Execution commands (Command Prompt)
Terminal 1:
```cmd
echo Hello, this is a sample file.>sample.txt
fileServer.exe
```
Terminal 2 (same directory):
```cmd
fileClient.exe
type received.txt
fc /b sample.txt received.txt
```

## Expected output
Server:
```text
Waiting for client...
Client connected!
File sent successfully!
```
Client:
```text
File received successfully!
```
Received file (`received.txt`):
```text
Hello, this is a sample file.
```

## Wireshark steps
1. Open Wireshark and select the Adapter for loopback traffic capture (Npcap Loopback Adapter).
2. Start capturing before executing the server and client.
3. Run the file server followed by the file client.
4. Apply the display filter `tcp.port == 8081`.
5. Observe the TCP handshake, file data, acknowledgements and connection termination.
6. Right-click a data packet and select Follow > TCP Stream.
7. Observe the transferred file contents.
8. Stop capture and save as `FileTransfer.pcapng`.

## Wireshark steps for two computers (wired/wireless)
1. Run `ipconfig` on the server computer and note its IPv4 address.
2. Replace `127.0.0.1` in the client source files with that address and recompile.
3. Connect both computers to the same network and allow the server application through Windows Firewall on the private network if prompted.
4. Select the active Ethernet or Wi-Fi interface in Wireshark instead of the loopback adapter.
5. Start capture, run the server on one computer and the client on the other, and apply the corresponding port filter above.
