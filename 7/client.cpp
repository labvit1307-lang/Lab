/*
 * Q7. Write a program to simulate Selective Repeat mode of Sliding Window
 *     Protocol in peer to peer mode and demonstrate the packets captured traces
 *     using Wireshark Packet Analyzer Tool for peer to peer mode. (Client)
 */

#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

bool sendAll(SOCKET s, const char data[], int size)
{
    int total = 0;

    while(total < size)
    {
        int n = send(s, data + total, size - total, 0);
        if(n <= 0) return false;
        total += n;
    }

    return true;
}

bool receiveAll(SOCKET s, char data[], int size)
{
    int total = 0;

    while(total < size)
    {
        int n = recv(s, data + total, size - total, 0);
        if(n <= 0) return false;
        total += n;
    }

    return true;
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    string message;

    cout << "Enter message (maximum 8 characters): ";
    getline(cin, message);

    if(message.empty() || message.length() > 8)
    {
        cout << "Enter 1 to 8 characters!";
        WSACleanup();
        return 0;
    }

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(connect(s, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR)
    {
        cout << "Connection failed!";
        closesocket(s);
        WSACleanup();
        return 0;
    }

    int windowSize = 4;
    int totalFrames = message.length();
    bool ack[8] = {false};

    char count = '0' + totalFrames;
    if(!sendAll(s, &count, 1)) { closesocket(s); WSACleanup(); return 1; }
    for(int base = 0; base < totalFrames; base += windowSize)
    {
        int end = base + windowSize;
        if(end > totalFrames) end = totalFrames;
        for(int i = base; i < end; i++)
        {
            char frame[2] = {char('0' + i), message[i]};
            cout << "Sending Frame " << i << " Data: " << message[i] << endl;
            if(!sendAll(s, frame, 2)) { closesocket(s); WSACleanup(); return 1; }
        }
        for(int i = base; i < end; i++)
        {
            char a;
            if(!receiveAll(s, &a, 1)) { closesocket(s); WSACleanup(); return 1; }
            if(a == '0' + i) { ack[i] = true; cout << "Received ACK for Frame " << i << endl; }
            else if(a == 'N') cout << "Received NACK for Frame " << i << endl;
            else { closesocket(s); WSACleanup(); return 1; }
        }
        for(int i = base; i < end; i++)
        {
            if(!ack[i])
            {
                char frame[2] = {char('0' + i), message[i]};
                cout << "Retransmitting Frame " << i << endl;
                char a;
                if(!sendAll(s, frame, 2) || !receiveAll(s, &a, 1) || a != '0' + i)
                { closesocket(s); WSACleanup(); return 1; }
                ack[i] = true;
                cout << "Received ACK for Frame " << i << endl;
            }
        }
    }

    bool success = true;

    for(int i = 0; i < totalFrames; i++)
    {
        if(!ack[i])
            success = false;
    }

    if(success)
        cout << "\nAll frames sent successfully!" << endl;

    closesocket(s);
    WSACleanup();

    return 0;
}
