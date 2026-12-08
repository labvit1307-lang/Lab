/*
 * Q13. Write a program using UDP Berkeley Sockets for wired/wireless network
 *      to enable file transfer (Script, Text, Audio and Video one file each)
 *      between two machines. Demonstrate the packets captured traces using
 *      Wireshark/Fiddler in peer to peer mode. (Server)
 */

#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
using namespace std;

struct Packet
{
    int fileNo, seq, size, last;
    char data[1024];
};

struct Ack
{
    int fileNo, seq;
};

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server;
    server = socket(AF_INET, SOCK_DGRAM, 0);
    if(server == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in addr, client;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8086);
    addr.sin_addr.s_addr = INADDR_ANY;

    if(bind(server, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR)
    {
        cout << "Bind failed!" << endl;
        closesocket(server);
        WSACleanup();
        return 1;
    }

    cout << "Server waiting for client..." << endl;

    string names[] = {
        "received_script.cpp",
        "received_text.txt",
        "received_audio.mp3",
        "received_video.mp4"
    };

    for(int f = 0; f < 4; f++)
    {
        ofstream file(names[f], ios::binary);
        if(!file)
        {
            cout << "Cannot create " << names[f] << "!" << endl;
            closesocket(server);
            WSACleanup();
            return 1;
        }
        int expected = 0;
        bool done = false;

        while(!done)
        {
            Packet p;
            int clientLen = sizeof(client);

            int n = recvfrom(server, (char*)&p, sizeof(p), 0,
                (sockaddr*)&client, &clientLen);

            if(n != sizeof(p))
                continue;

            // Re-ACK packets from an earlier file if its final ACK was lost
            if(p.fileNo < f)
            {
                Ack ack;
                ack.fileNo = p.fileNo;
                ack.seq = p.seq;
                sendto(server, (char*)&ack, sizeof(ack), 0,
                    (sockaddr*)&client, clientLen);
                continue;
            }

            if(p.fileNo != f)
                continue;

            if(p.seq == expected)
            {
                if(p.size > 0 && p.size <= 1024)
                    file.write(p.data, p.size);

                expected++;

                if(p.last == 1)
                    done = true;
            }

            if(p.seq < expected)
            {
                Ack ack;
                ack.fileNo = f;
                ack.seq = p.seq;

                sendto(server, (char*)&ack, sizeof(ack), 0,
                    (sockaddr*)&client, clientLen);
            }
        }

        file.close();
        cout << names[f] << " received successfully!" << endl;
    }

    // Briefly re-ACK duplicate final packets if the last ACK was lost
    int drainTimeout = 1500;
    setsockopt(server, SOL_SOCKET, SO_RCVTIMEO,
        (char*)&drainTimeout, sizeof(drainTimeout));
    while(true)
    {
        Packet p;
        int clientLen = sizeof(client);
        int n = recvfrom(server, (char*)&p, sizeof(p), 0,
            (sockaddr*)&client, &clientLen);
        if(n != sizeof(p))
            break;
        if(p.fileNo >= 0 && p.fileNo < 4)
        {
            Ack ack;
            ack.fileNo = p.fileNo;
            ack.seq = p.seq;
            sendto(server, (char*)&ack, sizeof(ack), 0,
                (sockaddr*)&client, clientLen);
        }
    }

    cout << "All files received!" << endl;

    closesocket(server);
    WSACleanup();

    return 0;
}
