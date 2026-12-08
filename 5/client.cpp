/*
 * Q5. Write a program to simulate One Bit ARQ of Sliding Window Protocol in
 *     peer to peer mode and demonstrate the packets captured traces using
 *     Wireshark Packet Analyzer Tool for peer to peer mode. (Client)
 */

#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

// Send all bytes
bool sendAll(SOCKET s, const char data[], int size)
{
    int total = 0;

    while(total < size)
    {
        int n = send(s, data + total, size - total, 0);

        if(n <= 0)
            return false;

        total += n;
    }

    return true;
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    string message;

    cout << "Enter message: ";
    getline(cin, message);

    if(message.empty())
    {
        cout << "Message cannot be empty!" << endl;
        WSACleanup();
        return 0;
    }

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);
    if(s == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(connect(s, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR)
    {
        cout << "Connection failed!" << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }

    // Set ACK timeout to 2 seconds
    DWORD timeout = 2000;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    char seq = '0';
    bool failed = false;

    for(size_t i = 0; i < message.length(); i++)
    {
        char frame[2];

        frame[0] = seq;
        frame[1] = message[i];

        cout << "\nSending Frame: " << seq
             << " Data: " << message[i] << endl;

        while(true)
        {
            if(!sendAll(s, frame, 2))
            {
                cout << "Send failed!" << endl;
                failed = true;
                break;
            }

            char ack;
            int n = recv(s, &ack, 1, 0);

            if(n == 1 && ack == seq)
            {
                cout << "ACK " << ack << " received!" << endl;
                break;
            }

            if(n == 0 || (n == SOCKET_ERROR && WSAGetLastError() != WSAETIMEDOUT))
            {
                cout << "Connection closed or error!" << endl;
                failed = true;
                break;
            }

            cout << "ACK lost! Timeout. Resending frame..."
                 << endl;
        }

        if(failed)
            break;

        // Change sequence number 0 to 1 or 1 to 0
        if(seq == '0')
            seq = '1';
        else
            seq = '0';
    }

    if(!failed)
        cout << "\nMessage sent successfully!" << endl;

    closesocket(s);
    WSACleanup();

    return 0;
}
