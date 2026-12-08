/*
 * Q10(a). Write a program using TCP Berkeley socket primitives for wired /
 *         wireless network to Say Hello to Each Other. Demonstrate the packets
 *         captured traces using Wireshark/Fiddler in peer to peer mode. (Client)
 */

#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock;
    char msg[100] = {0};

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR)
    {
        cout << "Connection failed!" << endl;
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    string message = "Hello Server!";
    if (send(sock, message.c_str(), message.length() + 1, 0) == SOCKET_ERROR)
    {
        cout << "Send failed!" << endl;
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    int n = recv(sock, msg, sizeof(msg) - 1, 0);
    if (n > 0)
    {
        msg[n] = '\0';
        cout << "Server: " << msg << endl;
    }
    else
    {
        cout << "Receive failed!" << endl;
    }

    closesocket(sock);

    WSACleanup();

    return 0;
}
