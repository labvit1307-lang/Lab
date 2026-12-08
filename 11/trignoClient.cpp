/*
 * Q11(b). Write a program using TCP Berkeley socket primitives for wired /
 *         wireless network for Calculator (Trigonometry). Demonstrate the packets
 *         captured traces using Wireshark/Fiddler in peer to peer mode. (Client)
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

    SOCKET sock;
    int choice;
    double angle, result;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8083);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR)
    {
        cout << "Connection failed!" << endl;
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    cout << "Trigonometry Calculator" << endl;
    cout << "1. Sin" << endl;
    cout << "2. Cos" << endl;
    cout << "3. Tan" << endl;

    cout << "Enter your choice: ";
    cin >> choice;

    cout << "Enter angle in degrees: ";
    cin >> angle;

    if (!sendAll(sock, (char*)&choice, sizeof(choice)) ||
        !sendAll(sock, (char*)&angle, sizeof(angle)) ||
        !receiveAll(sock, (char*)&result, sizeof(result)))
    {
        cout << "Communication failed!" << endl;
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    if (choice < 1 || choice > 3)
        cout << "Invalid choice!" << endl;
    else
        cout << "Result = " << result << endl;

    closesocket(sock);
    WSACleanup();

    return 0;
}
