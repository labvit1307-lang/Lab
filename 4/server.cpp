/*
 * Q4. Write a program for error detection and correction using CRC.
 *     Demonstrate the packets captured traces using Wireshark Packet Analyzer
 *     Tool for peer to peer mode. (Server)
 */

#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

// Receive all 16 bits of the frame
int receiveFrame(SOCKET c, char msg[], int size)
{
    int total = 0;

    while(total < size)
    {
        int n = recv(c, msg + total, size - total, 0);

        if(n <= 0)
            return n;

        total = total + n;
    }

    return total;
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    string generator = "100000111";

    // Create server socket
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
    server.sin_addr.s_addr = INADDR_ANY;

    // Bind and listen
    if(bind(s, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR ||
       listen(s, 1) == SOCKET_ERROR)
    {
        cout << "Bind/Listen failed!" << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }

    cout << "Server waiting..." << endl;

    // Accept client
    SOCKET c = accept(s, NULL, NULL);
    if(c == INVALID_SOCKET)
    {
        cout << "Accept failed!" << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }

    // Receive frame
    char msg[17] = {0};
    int n = receiveFrame(c, msg, 16);

    if(n == 16)
    {
        string frame = msg;

        cout << "Received Frame: " << frame << endl;

        // CRC checking using XOR division
        for(int i = 0; i < 8; i++)
        {
            if(frame[i] == '1')
            {
                for(int j = 0; j < 9; j++)
                {
                    if(frame[i+j] == generator[j])
                        frame[i+j] = '0';
                    else
                        frame[i+j] = '1';
                }
            }
        }

        string remainder = frame.substr(8);

        cout << "CRC Remainder: " << remainder << endl;

        // Check for error
        if(remainder == "00000000")
        {
            cout << "No Error Detected!" << endl;
            send(c, "A", 1, 0);
        }
        else
        {
            cout << "Error Detected!" << endl;
            send(c, "N", 1, 0);

            // Receive correct frame again
            char newMsg[17] = {0};

            n = receiveFrame(c, newMsg, 16);

            if(n == 16)
            {
                string newFrame = newMsg;

                cout << "Retransmitted Frame: " << newFrame << endl;

                // Check CRC again
                for(int i = 0; i < 8; i++)
                {
                    if(newFrame[i] == '1')
                    {
                        for(int j = 0; j < 9; j++)
                        {
                            if(newFrame[i+j] == generator[j])
                                newFrame[i+j] = '0';
                            else
                                newFrame[i+j] = '1';
                        }
                    }
                }

                string newRemainder = newFrame.substr(8);

                if(newRemainder == "00000000")
                {
                    cout << "Error Corrected by Retransmission!" << endl;
                    cout << "Correct Data: " << string(newMsg).substr(0, 8) << endl;

                    send(c, "A", 1, 0);
                }
                else
                {
                    cout << "Error Still Present!" << endl;
                    send(c, "E", 1, 0);
                }
            }
        }
    }
    else
    {
        cout << "Data reception failed!" << endl;
    }

    closesocket(c);
    closesocket(s);
    WSACleanup();

    return 0;
}
