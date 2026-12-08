/*
 * Q11(b). Write a program using TCP Berkeley socket primitives for wired /
 *         wireless network for Calculator (Trigonometry). Demonstrate the packets
 *         captured traces using Wireshark/Fiddler in peer to peer mode. (Server)
 */

#include <iostream>
#include <cmath>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
using namespace std;

bool sendAll(SOCKET s, const char* data, int size)
{
    int total = 0;
    while (total < size)
    {
        int n = send(s, data + total, size - total, 0);
        if (n <= 0) return false;
        total += n;
    }
    return true;
}

bool receiveAll(SOCKET s, char* data, int size)
{
    int total = 0;
    while (total < size)
    {
        int n = recv(s, data + total, size - total, 0);
        if (n <= 0) return false;
        total += n;
    }
    return true;
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server, client;
    int choice;
    double angle, result;

    server = socket(AF_INET, SOCK_STREAM, 0);
    if (server == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8083);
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

    if (!receiveAll(client, (char*)&choice, sizeof(choice)) ||
        !receiveAll(client, (char*)&angle, sizeof(angle)))
    {
        cout << "Receive failed!" << endl;
        closesocket(client);
        closesocket(server);
        WSACleanup();
        return 1;
    }

    // Convert degrees into radians
    const double PI = acos(-1.0);
    angle = angle * PI / 180.0;

    switch(choice)
    {
        case 1:
            result = sin(angle);
            break;

        case 2:
            result = cos(angle);
            break;

        case 3:
            result = tan(angle);
            break;

        default:
            result = 0;
    }

    cout << "Result: " << result << endl;

    sendAll(client, (char*)&result, sizeof(result));

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
