/*
 * Q3. Write a program for error detection and correction for 7/8 bits ASCII
 *     codes using Hamming Codes or CRC. Demonstrate the packets captured traces
 *     using Wireshark Packet Analyzer Tool for peer to peer mode. (Client)
 */

#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET sock;
    char ch;

    cout << "Enter a character: ";
    cin >> ch;

    // Convert character into 8-bit binary
    int ascii = (unsigned char)ch;
    int data[8];

    for(int i = 7; i >= 0; i--)
    {
        data[i] = ascii % 2;
        ascii = ascii / 2;
    }

    // Hamming code positions
    int code[13] = {0};
    int pos[] = {3,5,6,7,9,10,11,12};

    for(int i = 0; i < 8; i++)
        code[pos[i]] = data[i];

    // Calculate parity bits
    for(int p = 1; p <= 8; p *= 2)
    {
        int parity = 0;

        for(int i = 1; i <= 12; i++)
        {
            if((i & p) && i != p)
                parity ^= code[i];
        }

        code[p] = parity;
    }

    // Convert into string
    char message[13];

    for(int i = 1; i <= 12; i++)
        message[i-1] = code[i] + '0';

    message[12] = '\0';

    cout << "Hamming Code: " << message << endl;

    // Introduce error
    char choice;
    cout << "Introduce error? (y/n): ";
    cin >> choice;

    if(choice == 'y' || choice == 'Y')
    {
        message[4] = (message[4] == '0') ? '1' : '0';
        cout << "Code after error: " << message << endl;
    }

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(sock, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR)
    {
        cout << "Connection failed!" << endl;
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    // Send data
    if (send(sock, message, 12, 0) != 12)
    {
        cout << "Data send failed!" << endl;
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    cout << "Data sent successfully!" << endl;

    closesocket(sock);
    WSACleanup();

    return 0;
}
