/*
 * Q16. Write a program for DNS lookup. Given an IP address as input,
 *      it should return URL and vice versa.
 */

#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif

#include <iostream>
#include <string>
#include <vector>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

#pragma comment(lib, "Ws2_32.lib")

// Extract hostname from a URL or plain domain name
string extractHost(string input)
{
    size_t pos = input.find("://");
    if (pos != string::npos)
        input = input.substr(pos + 3);

    size_t slash = input.find('/');
    if (slash != string::npos)
        input = input.substr(0, slash);

    // Strip :port if not an IPv6 bracketed address
    if (!input.empty() && input[0] != '[')
    {
        size_t colon = input.find(':');
        if (colon != string::npos)
            input = input.substr(0, colon);
    }

    return input;
}

void lookupUrlToIp(const string& rawInput)
{
    string host = extractHost(rawInput);
    if (host.empty())
    {
        cout << "Invalid URL or domain name!" << endl;
        return;
    }

    addrinfo hints = {};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    addrinfo* res = NULL;
    int status = getaddrinfo(host.c_str(), NULL, &hints, &res);
    if (status != 0)
    {
        cout << "DNS lookup failed: " << gai_strerrorA(status) << endl;
        return;
    }

    cout << "Host: " << host << endl;
    vector<string> seen;

    for (addrinfo* p = res; p != NULL; p = p->ai_next)
    {
        char ip[NI_MAXHOST] = {0};
        if (getnameinfo(p->ai_addr, (socklen_t)p->ai_addrlen,
                        ip, sizeof(ip), NULL, 0, NI_NUMERICHOST) == 0)
        {
            string ipStr(ip);
            bool duplicate = false;
            for (const string& s : seen)
            {
                if (s == ipStr)
                {
                    duplicate = true;
                    break;
                }
            }
            if (!duplicate)
            {
                seen.push_back(ipStr);
                string ver = (p->ai_family == AF_INET) ? "IPv4" :
                             (p->ai_family == AF_INET6) ? "IPv6" : "Other";
                cout << "  " << ver << ": " << ipStr << endl;
            }
        }
    }

    freeaddrinfo(res);
}

void lookupIpToUrl(const string& ipInput)
{
    addrinfo hints = {};
    hints.ai_family = AF_UNSPEC;
    hints.ai_flags = AI_NUMERICHOST;

    addrinfo* res = NULL;
    if (getaddrinfo(ipInput.c_str(), NULL, &hints, &res) != 0)
    {
        cout << "Invalid IP address!" << endl;
        return;
    }

    char host[NI_MAXHOST] = {0};
    int status = getnameinfo(res->ai_addr, (socklen_t)res->ai_addrlen,
                             host, sizeof(host), NULL, 0, NI_NAMEREQD);

    if (status == 0)
        cout << "IP: " << ipInput << " -> Hostname/URL: " << host << endl;
    else
        cout << "Reverse DNS lookup failed (no PTR record found)." << endl;

    freeaddrinfo(res);
}

int main()
{
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cout << "WSAStartup failed!" << endl;
        return 1;
    }

    int choice = 0;
    while (true)
    {
        cout << "\n--- DNS Lookup Utility ---" << endl;
        cout << "1. URL / Domain to IP Address" << endl;
        cout << "2. IP Address to URL / Hostname" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";

        if (!(cin >> choice))
            break;
        cin.ignore();

        if (choice == 3)
            break;

        if (choice == 1)
        {
            string url;
            cout << "Enter URL or domain (e.g., https://www.google.com): ";
            getline(cin, url);
            lookupUrlToIp(url);
        }
        else if (choice == 2)
        {
            string ip;
            cout << "Enter IP address (e.g., 8.8.8.8): ";
            getline(cin, ip);
            lookupIpToUrl(ip);
        }
        else
        {
            cout << "Invalid choice!" << endl;
        }
    }

    WSACleanup();
    return 0;
}
