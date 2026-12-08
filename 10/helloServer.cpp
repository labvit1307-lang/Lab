/*
 * Q10(a). Write a program using TCP Berkeley socket primitives for wired /
 *         wireless network to Say Hello to Each Other. Demonstrate the packets
 *         captured traces using Wireshark/Fiddler in peer to peer mode. (Server)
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

    SOCKET server, client;
    char msg[100] = {0};

    server = socket(AF_INET, SOCK_STREAM, 0);
    if (server == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR ||
        listen(server, 5) == SOCKET_ERROR)
    {
        cout << "Bind/Listen failed!" << endl;
        closesocket(server);
        WSACleanup();
        return 1;
    }

    cout << "Waiting for client..." << endl;

    client = accept(server, NULL, NULL);
    if (client == INVALID_SOCKET)
    {
        cout << "Accept failed!" << endl;
        closesocket(server);
        WSACleanup();
        return 1;
    }

    cout << "Client connected!" << endl;

    int n = recv(client, msg, sizeof(msg) - 1, 0);
    if (n > 0)
    {
        msg[n] = '\0';
        cout << "Client: " << msg << endl;

        string reply = "Hello Client!";
        send(client, reply.c_str(), reply.length() + 1, 0);
    }

    closesocket(client);
    closesocket(server);

    WSACleanup();

    return 0;
}
