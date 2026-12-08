/*
 * Q18. Write a program using TCP Berkeley socket primitives for wired /
 *      wireless network for Multithreaded chat. Demonstrate the packets captured
 *      traces using Wireshark/Fiddler in peer to peer mode. (Client)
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
        cout << "\nServer: " << msg << endl;
    }

    return 0;
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    sockaddr_in addr;

    client = socket(AF_INET, SOCK_STREAM, 0);
    if (client == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    cout << "Connecting to server..." << endl;

    if (connect(client, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR)
    {
        cout << "Connection failed!" << endl;
        closesocket(client);
        WSACleanup();
        return 1;
    }

    cout << "Connected to server!" << endl;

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
    WSACleanup();

    return 0;
}
