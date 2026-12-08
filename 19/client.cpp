/*
 * Q19. Write a program using UDP Berkeley socket primitives for wired /
 *      wireless network for Multithreaded chat. Demonstrate the packets captured
 *      traces using Wireshark/Fiddler in peer to peer mode. (Client)
 */

#include <iostream>
#include <winsock2.h>
#include <windows.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

SOCKET client;
sockaddr_in serverAddr;
volatile bool running = true;

DWORD WINAPI receiveMsg(LPVOID arg)
{
    char msg[1024];
    sockaddr_in sender;
    int len = sizeof(sender);

    while (running)
    {
        int n = recvfrom(client, msg, 1023, 0,
                         (sockaddr*)&sender, &len);

        if (n > 0)
        {
            msg[n] = '\0';
            cout << "\nServer: " << msg << endl;
        }
    }

    return 0;
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    client = socket(AF_INET, SOCK_DGRAM, 0);
    if (client == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    cout << "UDP Client Started!" << endl;

    // Register client with server
    string hello = "Client connected";
    sendto(client, hello.c_str(), hello.length(), 0,
           (sockaddr*)&serverAddr, sizeof(serverAddr));

    int timeout = 500;
    setsockopt(client, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    HANDLE t = CreateThread(NULL, 0, receiveMsg,
                            NULL, 0, NULL);

    string msg;

    while (true)
    {
        getline(cin, msg);

        if (msg == "exit")
            break;

        sendto(client, msg.c_str(), msg.length(), 0,
               (sockaddr*)&serverAddr,
               sizeof(serverAddr));
    }

    running = false;
    WaitForSingleObject(t, INFINITE);

    CloseHandle(t);
    closesocket(client);
    WSACleanup();

    return 0;
}
