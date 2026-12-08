/*
 * Q11(a). Write a program using TCP Berkeley socket primitives for wired /
 *         wireless network for Calculator (Arithmetic). Demonstrate the packets
 *         captured traces using Wireshark/Fiddler in peer to peer mode. (Server)
 */

#include <iostream>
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
    char op;
    double a, b, result;

    server = socket(AF_INET, SOCK_STREAM, 0);
    if (server == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8082);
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

    if (!receiveAll(client, &op, sizeof(op)) ||
        !receiveAll(client, (char*)&a, sizeof(a)) ||
        !receiveAll(client, (char*)&b, sizeof(b)))
    {
        cout << "Receive failed!" << endl;
        closesocket(client);
        closesocket(server);
        WSACleanup();
        return 1;
    }

    switch(op)
    {
        case '+': result = a + b; break;
        case '-': result = a - b; break;
        case '*': result = a * b; break;

        case '/':
            if(b != 0)
                result = a / b;
            else
                result = 0;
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
