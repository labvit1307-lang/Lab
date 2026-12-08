/*
 * Q10(b). Write a program using TCP Berkeley socket primitives for wired /
 *         wireless network for File Transfer. Demonstrate the packets captured
 *         traces using Wireshark/Fiddler in peer to peer mode. (Server)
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

    SOCKET server, client;
    char buffer[1024];

    server = socket(AF_INET, SOCK_STREAM, 0);
    if (server == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8081);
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

    ifstream file("sample.txt", ios::binary);

    if (!file)
    {
        cout << "File not found!" << endl;
        closesocket(client);
        closesocket(server);
        WSACleanup();
        return 1;
    }

    while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0)
    {
        int total = 0;
        int size = file.gcount();

        while (total < size)
        {
            int n = send(client, buffer + total, size - total, 0);

            if (n == SOCKET_ERROR || n == 0)
                break;

            total += n;
        }

        if (total < size)
            break;
    }

    cout << "File sent successfully!" << endl;

    file.close();

    shutdown(client, SD_SEND);

    closesocket(client);
    closesocket(server);

    WSACleanup();

    return 0;
}
