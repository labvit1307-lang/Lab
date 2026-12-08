/*
 * Q17. Write a program to analyze the following packet formats captured
 *      through Wireshark for wired network:
 *      1. Ethernet  2. IP  3. TCP  4. UDP
 */

#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <string>
#include <cstdint>
using namespace std;

uint16_t readU16(const uint8_t* p, bool swapEndian)
{
    if (!swapEndian)
        return uint16_t(p[0]) | (uint16_t(p[1]) << 8);
    return (uint16_t(p[0]) << 8) | uint16_t(p[1]);
}

uint32_t readU32(const uint8_t* p, bool swapEndian)
{
    if (!swapEndian)
        return uint32_t(p[0]) | (uint32_t(p[1]) << 8) |
               (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24);
    return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) |
           (uint32_t(p[2]) << 8) | uint32_t(p[3]);
}

uint16_t netU16(const uint8_t* p)
{
    return (uint16_t(p[0]) << 8) | uint16_t(p[1]);
}

uint32_t netU32(const uint8_t* p)
{
    return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) |
           (uint32_t(p[2]) << 8) | uint32_t(p[3]);
}

void printMac(const uint8_t* m)
{
    cout << hex << setfill('0');
    for (int i = 0; i < 6; i++)
    {
        cout << setw(2) << int(m[i]);
        if (i < 5) cout << ":";
    }
    cout << dec;
}

void printIp(const uint8_t* ip)
{
    cout << int(ip[0]) << "." << int(ip[1]) << "."
         << int(ip[2]) << "." << int(ip[3]);
}

struct Stats
{
    int total = 0;
    int ethernet = 0;
    int ipv4 = 0;
    int tcp = 0;
    int udp = 0;
    int other = 0;
};

void analyzePacket(const vector<uint8_t>& pkt, int index, Stats& stats)
{
    stats.total++;
    cout << "\n================ Packet #" << index
         << " (" << pkt.size() << " bytes) ================" << endl;

    if (pkt.size() < 14)
    {
        cout << "Truncated Ethernet frame." << endl;
        stats.other++;
        return;
    }

    // 1. Ethernet II Header (14 bytes)
    stats.ethernet++;
    uint16_t etherType = netU16(&pkt[12]);
    size_t offset = 14;

    cout << "[1] Ethernet II Header:" << endl;
    cout << "    Destination MAC : "; printMac(&pkt[0]); cout << endl;
    cout << "    Source MAC      : "; printMac(&pkt[6]); cout << endl;

    // Optional 802.1Q VLAN tag
    if (etherType == 0x8100 && pkt.size() >= 18)
    {
        etherType = netU16(&pkt[16]);
        offset = 18;
    }

    cout << "    EtherType       : 0x" << hex << setw(4) << setfill('0')
         << etherType << dec;
    if (etherType == 0x0800) cout << " (IPv4)";
    else if (etherType == 0x0806) cout << " (ARP)";
    else if (etherType == 0x86DD) cout << " (IPv6)";
    cout << endl;

    if (etherType != 0x0800)
    {
        stats.other++;
        return;
    }

    // 2. IPv4 Header (20-60 bytes)
    if (pkt.size() < offset + 20)
    {
        cout << "Truncated IPv4 header." << endl;
        stats.other++;
        return;
    }

    const uint8_t* ip = &pkt[offset];
    uint8_t version = (ip[0] >> 4) & 0x0F;
    uint8_t ihl = (ip[0] & 0x0F) * 4;
    if (version != 4 || ihl < 20 || pkt.size() < offset + ihl)
    {
        cout << "Invalid or truncated IPv4 packet." << endl;
        stats.other++;
        return;
    }

    stats.ipv4++;
    uint16_t totalLen = netU16(&ip[2]);
    uint16_t id = netU16(&ip[4]);
    uint16_t flagsFrag = netU16(&ip[6]);
    uint8_t ttl = ip[8];
    uint8_t proto = ip[9];
    uint16_t ipChecksum = netU16(&ip[10]);

    cout << "[2] IPv4 Header:" << endl;
    cout << "    Version         : " << int(version) << endl;
    cout << "    Header Length   : " << int(ihl) << " bytes" << endl;
    cout << "    Total Length    : " << totalLen << " bytes" << endl;
    cout << "    Identification  : 0x" << hex << setw(4) << setfill('0') << id << dec << endl;
    cout << "    Flags / Offset  : 0x" << hex << setw(4) << setfill('0') << flagsFrag << dec << endl;
    cout << "    TTL             : " << int(ttl) << endl;
    cout << "    Protocol        : " << int(proto);
    if (proto == 1) cout << " (ICMP)";
    else if (proto == 6) cout << " (TCP)";
    else if (proto == 17) cout << " (UDP)";
    cout << endl;
    cout << "    Checksum        : 0x" << hex << setw(4) << setfill('0') << ipChecksum << dec << endl;
    cout << "    Source IP       : "; printIp(&ip[12]); cout << endl;
    cout << "    Destination IP  : "; printIp(&ip[16]); cout << endl;

    size_t transOffset = offset + ihl;

    // 3. TCP Header (20-60 bytes)
    if (proto == 6)
    {
        if (pkt.size() < transOffset + 20)
        {
            cout << "Truncated TCP header." << endl;
            return;
        }
        const uint8_t* tcp = &pkt[transOffset];
        uint16_t srcPort = netU16(&tcp[0]);
        uint16_t dstPort = netU16(&tcp[2]);
        uint32_t seq = netU32(&tcp[4]);
        uint32_t ack = netU32(&tcp[8]);
        uint8_t dataOffset = ((tcp[12] >> 4) & 0x0F) * 4;
        uint8_t flags = tcp[13];
        uint16_t win = netU16(&tcp[14]);
        uint16_t csum = netU16(&tcp[16]);

        stats.tcp++;
        cout << "[3] TCP Header:" << endl;
        cout << "    Source Port     : " << srcPort << endl;
        cout << "    Destination Port: " << dstPort << endl;
        cout << "    Sequence Number : " << seq << endl;
        cout << "    Ack Number      : " << ack << endl;
        cout << "    Header Length   : " << int(dataOffset) << " bytes" << endl;
        cout << "    Flags           :";
        if (flags & 0x20) cout << " URG";
        if (flags & 0x10) cout << " ACK";
        if (flags & 0x08) cout << " PSH";
        if (flags & 0x04) cout << " RST";
        if (flags & 0x02) cout << " SYN";
        if (flags & 0x01) cout << " FIN";
        cout << " (0x" << hex << setw(2) << setfill('0') << int(flags) << dec << ")" << endl;
        cout << "    Window Size     : " << win << endl;
        cout << "    Checksum        : 0x" << hex << setw(4) << setfill('0') << csum << dec << endl;
        if (totalLen >= ihl + dataOffset)
            cout << "    Payload Size    : " << (totalLen - ihl - dataOffset) << " bytes" << endl;
    }
    // 4. UDP Header (8 bytes)
    else if (proto == 17)
    {
        if (pkt.size() < transOffset + 8)
        {
            cout << "Truncated UDP header." << endl;
            return;
        }
        const uint8_t* udp = &pkt[transOffset];
        uint16_t srcPort = netU16(&udp[0]);
        uint16_t dstPort = netU16(&udp[2]);
        uint16_t udpLen = netU16(&udp[4]);
        uint16_t csum = netU16(&udp[6]);

        stats.udp++;
        cout << "[4] UDP Header:" << endl;
        cout << "    Source Port     : " << srcPort << endl;
        cout << "    Destination Port: " << dstPort << endl;
        cout << "    Length          : " << udpLen << " bytes" << endl;
        cout << "    Checksum        : 0x" << hex << setw(4) << setfill('0') << csum << dec << endl;
        if (udpLen >= 8)
            cout << "    Payload Size    : " << (udpLen - 8) << " bytes" << endl;
    }
    else
    {
        stats.other++;
    }
}

void runBuiltInSample()
{
    // Sample 1: Ethernet II + IPv4 + TCP SYN
    vector<uint8_t> tcpPkt = {
        0xaa,0xbb,0xcc,0xdd,0xee,0xff, 0x11,0x22,0x33,0x44,0x55,0x66, 0x08,0x00,
        0x45,0x00, 0x00,0x28, 0x12,0x34, 0x40,0x00, 0x40,0x06, 0x00,0x00,
        192,168,1,10, 192,168,1,20,
        0xc0,0x01, 0x00,0x50, 0x00,0x00,0x00,0x01, 0x00,0x00,0x00,0x00,
        0x50,0x02, 0xfa,0xf0, 0x00,0x00, 0x00,0x00
    };

    // Sample 2: Ethernet II + IPv4 + UDP (DNS query style)
    vector<uint8_t> udpPkt = {
        0xaa,0xbb,0xcc,0xdd,0xee,0xff, 0x11,0x22,0x33,0x44,0x55,0x66, 0x08,0x00,
        0x45,0x00, 0x00,0x20, 0x56,0x78, 0x00,0x00, 0x40,0x11, 0x00,0x00,
        192,168,1,10, 8,8,8,8,
        0xd4,0x31, 0x00,0x35, 0x00,0x0c, 0x00,0x00,
        'T','E','S','T'
    };

    Stats stats;
    analyzePacket(tcpPkt, 1, stats);
    analyzePacket(udpPkt, 2, stats);

    cout << "\n=== Summary ===" << endl;
    cout << "Total: " << stats.total << ", Ethernet: " << stats.ethernet
         << ", IPv4: " << stats.ipv4 << ", TCP: " << stats.tcp
         << ", UDP: " << stats.udp << ", Other: " << stats.other << endl;
}

int main(int argc, char* argv[])
{
    string path;
    if (argc >= 2)
    {
        path = argv[1];
    }
    else
    {
        cout << "Enter .pcap file path (or press Enter for built-in sample): ";
        getline(cin, path);
    }

    if (path.empty())
    {
        runBuiltInSample();
        return 0;
    }

    ifstream file(path, ios::binary);
    if (!file)
    {
        cout << "Cannot open file: " << path << endl;
        return 1;
    }

    uint8_t ghdr[24];
    if (!file.read((char*)ghdr, 24))
    {
        cout << "Invalid or empty .pcap file!" << endl;
        return 1;
    }

    uint32_t magic = uint32_t(ghdr[0]) | (uint32_t(ghdr[1]) << 8) |
                     (uint32_t(ghdr[2]) << 16) | (uint32_t(ghdr[3]) << 24);
    bool swapEndian = false;
    if (magic == 0xa1b2c3d4 || magic == 0xa1b23c4d)
        swapEndian = false;
    else if (magic == 0xd4c3b2a1 || magic == 0x4d3cb2a1)
        swapEndian = true;
    else
    {
        cout << "Unsupported format! Export from Wireshark as standard .pcap (not .pcapng)." << endl;
        return 1;
    }

    uint32_t linkType = readU32(&ghdr[20], swapEndian);
    if (linkType != 1)
    {
        cout << "Warning: Link-layer type is " << linkType
             << " (expected 1 = Ethernet). Capture on wired Ethernet adapter." << endl;
    }

    Stats stats;
    int index = 1;
    uint8_t phdr[16];
    while (file.read((char*)phdr, 16))
    {
        uint32_t inclLen = readU32(&phdr[8], swapEndian);
        if (inclLen > 65535)
        {
            cout << "Packet #" << index << " exceeds buffer limit." << endl;
            break;
        }
        vector<uint8_t> pkt(inclLen);
        if (!file.read((char*)pkt.data(), inclLen))
            break;

        analyzePacket(pkt, index++, stats);
    }

    cout << "\n=== Summary ===" << endl;
    cout << "Total: " << stats.total << ", Ethernet: " << stats.ethernet
         << ", IPv4: " << stats.ipv4 << ", TCP: " << stats.tcp
         << ", UDP: " << stats.udp << ", Other: " << stats.other << endl;

    return 0;
}
