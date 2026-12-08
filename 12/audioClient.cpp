/*
 * Q12(a). Write a program using TCP Berkeley socket primitives for wired /
 *         wireless network for Audio file transfer. Demonstrate the packets
 *         captured traces using Wireshark/Fiddler in peer to peer mode. (Client)
 */

#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock;
    char buffer[1024];
    int n;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8084);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR)
    {
        cout << "Connection failed!" << endl;
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    ofstream file("received_audio.mp3", ios::binary);
    if (!file)
    {
        cout << "Cannot create output file!" << endl;
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    while ((n = recv(sock, buffer, sizeof(buffer), 0)) > 0)
    {
        file.write(buffer, n);
    }

    if (n == SOCKET_ERROR)
        cout << "Receive failed!" << endl;
    else
        cout << "Audio file received successfully!" << endl;

    file.close();

    closesocket(sock);
    WSACleanup();

    return 0;
}
