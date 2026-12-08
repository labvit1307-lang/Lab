/*
 * Q13. Write a program using UDP Berkeley Sockets for wired/wireless network
 *      to enable file transfer (Script, Text, Audio and Video one file each)
 *      between two machines. Demonstrate the packets captured traces using
 *      Wireshark/Fiddler in peer to peer mode. (Client)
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

    SOCKET client;
    client = socket(AF_INET, SOCK_DGRAM, 0);
    if(client == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    int timeout = 1000;
    setsockopt(client, SOL_SOCKET, SO_RCVTIMEO,
        (char*)&timeout, sizeof(timeout));

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8086);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    string files[] = {
        "script.cpp",
        "text.txt",
        "audio.mp3",
        "video.mp4"
    };

    for(int f = 0; f < 4; f++)
    {
        ifstream file(files[f], ios::binary);

        if(!file)
        {
            cout << files[f] << " not found!" << endl;
            closesocket(client);
            WSACleanup();
            return 1;
        }

        cout << "Sending " << files[f] << endl;

        int seq = 0;
        bool done = false;

        while(!done)
        {
            Packet p = {};
            p.fileNo = f;
            p.seq = seq;

            file.read(p.data, sizeof(p.data));
            p.size = file.gcount();
            p.last = file.eof() || file.peek() == EOF;

            bool received = false;

            while(!received)
            {
                sendto(client, (char*)&p, sizeof(p), 0,
                    (sockaddr*)&server, sizeof(server));

                Ack ack;
                sockaddr_in from;
                int fromLen = sizeof(from);

                int n = recvfrom(client, (char*)&ack, sizeof(ack), 0,
                    (sockaddr*)&from, &fromLen);

                if(n == sizeof(ack) &&
                   ack.fileNo == f && ack.seq == seq)
                {
                    received = true;
                }
                else
                {
                    cout << "Resending packet " << seq << endl;
                }
            }

            if(p.last == 1)
                done = true;

            seq++;
        }

        file.close();
        cout << files[f] << " sent successfully!" << endl;
    }

    cout << "All files sent!" << endl;

    closesocket(client);
    WSACleanup();

    return 0;
}
