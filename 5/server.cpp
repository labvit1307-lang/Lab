/*
 * Q5. Write a program to simulate One Bit ARQ of Sliding Window Protocol in
 *     peer to peer mode and demonstrate the packets captured traces using
 *     Wireshark Packet Analyzer Tool for peer to peer mode. (Server)
 */

#include <iostream>
#include <winsock2.h>
using namespace std;

// Receive all bytes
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

    SOCKET s, c;

    s = socket(AF_INET, SOCK_STREAM, 0);
    if(s == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    if(bind(s, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR ||
       listen(s, 1) == SOCKET_ERROR)
    {
        cout << "Bind/Listen failed!" << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }

    char choice;
    cout << "Simulate loss of first ACK? (y/n): ";
    cin >> choice;

    bool dropACK = (choice == 'y' || choice == 'Y');
    bool firstACK = true;

    cout << "Server waiting..." << endl;

    c = accept(s, NULL, NULL);
    if(c == INVALID_SOCKET)
    {
        cout << "Accept failed!" << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }

    char expected = '0';

    while(true)
    {
        char frame[2];

        if(!receiveAll(c, frame, 2))
            break;

        char seq = frame[0];
        char data = frame[1];

        cout << "\nReceived Frame: " << seq
             << " Data: " << data << endl;

        if(seq == expected)
        {
            cout << "New frame received successfully!" << endl;

            cout << "Received Data: " << data << endl;

            // Change expected sequence number
            if(expected == '0')
                expected = '1';
            else
                expected = '0';
        }
        else
        {
            cout << "Duplicate frame received!" << endl;
        }

        // Simulate losing first ACK
        if(dropACK && firstACK)
        {
            cout << "First ACK lost!" << endl;
            firstACK = false;
            continue;
        }

        // Send acknowledgement
        send(c, &seq, 1, 0);

        cout << "ACK " << seq << " sent!" << endl;
    }

    closesocket(c);
    closesocket(s);
    WSACleanup();

    return 0;
}
