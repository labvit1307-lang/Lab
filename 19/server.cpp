/*
 * Q19. Write a program using UDP Berkeley socket primitives for wired /
 *      wireless network for Multithreaded chat. Demonstrate the packets captured
 *      traces using Wireshark/Fiddler in peer to peer mode. (Server)
 */

#include <iostream>
#include <winsock2.h>
#include <windows.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

SOCKET server;
sockaddr_in clientAddr;
bool clientKnown = false;
volatile bool running = true;
CRITICAL_SECTION cs;

DWORD WINAPI receiveMsg(LPVOID arg)
{
    char msg[1024];
    sockaddr_in sender;
    int len = sizeof(sender);

    while (running)
    {
        int n = recvfrom(server, msg, 1023, 0,
                         (sockaddr*)&sender, &len);

        if (n > 0)
        {
            msg[n] = '\0';
            EnterCriticalSection(&cs);
            clientAddr = sender;
            clientKnown = true;
            LeaveCriticalSection(&cs);

            cout << "\nClient: " << msg << endl;
        }
    }

    return 0;
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
    InitializeCriticalSection(&cs);

    sockaddr_in addr;

    server = socket(AF_INET, SOCK_DGRAM, 0);
    if (server == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
        DeleteCriticalSection(&cs);
        WSACleanup();
        return 1;
    }

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR)
    {
        cout << "Bind failed!" << endl;
        closesocket(server);
        DeleteCriticalSection(&cs);
        WSACleanup();
        return 1;
    }

    cout << "UDP Server Started..." << endl;
    cout << "Waiting for client..." << endl;

    int timeout = 500;
    setsockopt(server, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    HANDLE t = CreateThread(NULL, 0, receiveMsg,
                            NULL, 0, NULL);

    string msg;

    while (true)
    {
        getline(cin, msg);

        if (msg == "exit")
            break;

        EnterCriticalSection(&cs);
        bool known = clientKnown;
        sockaddr_in target = clientAddr;
        LeaveCriticalSection(&cs);

        if (known)
        {
            sendto(server, msg.c_str(), msg.length(), 0,
                   (sockaddr*)&target,
                   sizeof(target));
        }
        else
        {
            cout << "Waiting for client message first!" << endl;
        }
    }

    running = false;
    WaitForSingleObject(t, INFINITE);

    CloseHandle(t);
    closesocket(server);
    DeleteCriticalSection(&cs);
    WSACleanup();

    return 0;
}
