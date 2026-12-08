/*
 * Q18. Write a program using TCP Berkeley socket primitives for wired /
 *      wireless network for Multithreaded chat. Demonstrate the packets captured
 *      traces using Wireshark/Fiddler in peer to peer mode. (Server)
 */

#include <iostream>
#include <winsock2.h>
#include <windows.h>
using namespace std;

SOCKET client;

DWORD WINAPI receiveMsg(LPVOID arg)
{
    char msg[1024];

    while (true)
    {
        int n = recv(client, msg, 1023, 0);

        if (n <= 0)
            break;

        msg[n] = '\0';
        cout << "\nClient: " << msg << endl;
    }

    return 0;
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server;
    sockaddr_in addr;

    server = socket(AF_INET, SOCK_STREAM, 0);
    if (server == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR ||
        listen(server, 1) == SOCKET_ERROR)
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

    HANDLE t = CreateThread(NULL, 0, receiveMsg, NULL, 0, NULL);

    string msg;

    while (true)
    {
        getline(cin, msg);

        if (msg == "exit")
            break;

        send(client, msg.c_str(), msg.length(), 0);
    }

    shutdown(client, SD_BOTH);

    WaitForSingleObject(t, INFINITE);

    CloseHandle(t);
    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
