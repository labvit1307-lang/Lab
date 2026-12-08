/*
 * Q3. Write a program for error detection and correction for 7/8 bits ASCII
 *     codes using Hamming Codes or CRC. Demonstrate the packets captured traces
 *     using Wireshark Packet Analyzer Tool for peer to peer mode. (Server)
 */

#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET server, client;
    char code[13];

    // Create socket
    server = socket(AF_INET, SOCK_STREAM, 0);
    if(server == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if(bind(server, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR)
    {
        cout << "Bind failed!" << endl;
        closesocket(server);
        WSACleanup();
        return 1;
    }

    // Listen for client
    if(listen(server, 1) == SOCKET_ERROR)
    {
        cout << "Listen failed!" << endl;
        closesocket(server);
        WSACleanup();
        return 1;
    }

    cout << "Server waiting for client..." << endl;

    client = accept(server, NULL, NULL);
    if(client == INVALID_SOCKET)
    {
        cout << "Accept failed!" << endl;
        closesocket(server);
        WSACleanup();
        return 1;
    }

    // Receive all 12 bytes
    int total = 0;
    while(total < 12)
    {
        int n = recv(client, code + total, 12 - total, 0);
        if(n <= 0)
            break;
        total += n;
    }

    if(total != 12)
    {
        cout << "Data reception failed!" << endl;
        closesocket(client);
        closesocket(server);
        WSACleanup();
        return 1;
    }

    code[12] = '\0';

    cout << "Received Code: " << code << endl;

    // Check parity bits
    int error = 0;

    for(int p = 1; p <= 8; p *= 2)
    {
        int parity = 0;

        for(int i = 1; i <= 12; i++)
        {
            if(i & p)
                parity ^= (code[i-1] - '0');
        }

        if(parity)
            error += p;
    }

    // Correct error
    if(error > 0 && error <= 12)
    {
        cout << "Error at position: " << error << endl;

        code[error-1] =
            (code[error-1] == '0') ? '1' : '0';

        cout << "Error corrected!" << endl;
    }
    else if(error > 12)
    {
        cout << "Uncorrectable multi-bit error detected!" << endl;
    }
    else
    {
        cout << "No error detected!" << endl;
    }

    // Extract original data
    int pos[] = {3,5,6,7,9,10,11,12};
    int ascii = 0;

    for(int i = 0; i < 8; i++)
    {
        ascii = ascii * 2 + (code[pos[i]-1] - '0');
    }

    cout << "Corrected Code: " << code << endl;
    cout << "Original Character: " << char(ascii) << endl;

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
