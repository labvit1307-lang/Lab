/*
 * Q6. Write a program to simulate Go-Back-N of Sliding Window Protocol in
 *     peer to peer mode and demonstrate the packets captured traces using
 *     Wireshark Packet Analyzer Tool for peer to peer mode. (Client)
 */

#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

// Send complete data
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

// Receive complete data
bool receiveAll(SOCKET s, char data[], int size)
{
    int total = 0;

    while(total < size)
    {
        int n = recv(s, data + total, size - total, 0);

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

    cout << "Enter message (maximum 8 characters): ";
    getline(cin, message);

    if(message.empty() || message.length() > 8)
    {
        cout << "Enter 1 to 8 characters!";
        WSACleanup();
        return 0;
    }

    // Create socket
    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if(connect(s, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR)
    {
        cout << "Connection failed!";
        closesocket(s);
        WSACleanup();
        return 0;
    }

    int windowSize = 4;
    int base = 0;

    // Send frames using Go-Back-N
    while(base < message.length())
    {
        int end = base + windowSize;

        if(end > message.length())
            end = message.length();

        cout << "\nSending window:" << endl;

        // Send number of frames in this window
        char count = '0' + (end - base);

        if(!sendAll(s, &count, 1))
            break;

        // Send all frames in the window
        bool sendOk = true;
        for(int i = base; i < end; i++)
        {
            char frame[2];

            frame[0] = '0' + i;
            frame[1] = message[i];

            cout << "Sending Frame " << i
                 << " Data: " << message[i] << endl;

            if(!sendAll(s, frame, 2))
            {
                sendOk = false;
                break;
            }
        }
        if(!sendOk)
            break;

        // Receive cumulative ACK
        char ack;

        if(!receiveAll(s, &ack, 1))
            break;

        int nextExpected = ack - '0';

        cout << "Received ACK: " << nextExpected << endl;

        if(nextExpected == end)
        {
            base = end;
        }
        else if(nextExpected >= base && nextExpected < end)
        {
            cout << "Frame lost! Going back to Frame "
                 << nextExpected << endl;

            base = nextExpected;
        }
        else
        {
            cout << "Invalid ACK received!" << endl;
            break;
        }
    }

    if(base == message.length())
        cout << "\nAll frames sent successfully!" << endl;

    closesocket(s);
    WSACleanup();

    return 0;
}
