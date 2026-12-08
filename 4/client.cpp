/*
 * Q4. Write a program for error detection and correction using CRC.
 *     Demonstrate the packets captured traces using Wireshark Packet Analyzer
 *     Tool for peer to peer mode. (Client)
 */

#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    string data, temp;
    string generator = "100000111";

    // Take binary input
    cout << "Enter 8-bit binary data: ";
    cin >> data;

    // Check input
    if(data.length() != 8 ||
       data.find_first_not_of("01") != string::npos)
    {
        cout << "Enter exactly 8 binary bits!";
        WSACleanup();
        return 0;
    }

    // Append 8 zeros
    temp = data + "00000000";

    // Calculate CRC using XOR division
    for(int i = 0; i < 8; i++)
    {
        if(temp[i] == '1')
        {
            for(int j = 0; j < 9; j++)
            {
                if(temp[i+j] == generator[j])
                    temp[i+j] = '0';
                else
                    temp[i+j] = '1';
            }
        }
    }

    // Get CRC remainder
    string crc = temp.substr(8);

    cout << "CRC: " << crc << endl;

    // Create final frame
    string frame = data + crc;

    cout << "Final Frame: " << frame << endl;

    // Introduce error
    char choice;
    cout << "Introduce error? (y/n): ";
    cin >> choice;

    string sendData = frame;

    if(choice == 'y' || choice == 'Y')
    {
        if(sendData[0] == '0')
            sendData[0] = '1';
        else
            sendData[0] = '0';
    }

    // Create socket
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

    // Connect to server
    if(connect(s, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR)
    {
        cout << "Connection failed!" << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }

    // Send frame
    if(send(s, sendData.c_str(), 16, 0) != 16)
    {
        cout << "Send failed!" << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }

    cout << "Frame sent: " << sendData << endl;

    // Receive server reply
    char reply;
    int n = recv(s, &reply, 1, 0);

    if(n == 1 && reply == 'N')
    {
        cout << "Error detected! Sending correct frame again." << endl;

        // Retransmit original frame
        send(s, frame.c_str(), 16, 0);

        n = recv(s, &reply, 1, 0);
    }

    if(n == 1 && reply == 'A')
        cout << "Data received successfully!" << endl;
    else
        cout << "Data transmission failed!" << endl;

    closesocket(s);
    WSACleanup();

    return 0;
}
