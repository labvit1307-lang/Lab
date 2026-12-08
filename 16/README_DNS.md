# Experiment 16: DNS Lookup (URL to IP and IP to URL)

## Compilation (Windows CMD / PowerShell - MinGW)

```cmd
g++ dns_lookup.cpp -o dns_lookup.exe -lws2_32
```

## Execution

```cmd
dns_lookup.exe
```

## Expected Output

```text
--- DNS Lookup Utility ---
1. URL / Domain to IP Address
2. IP Address to URL / Hostname
3. Exit
Enter your choice: 1
Enter URL or domain (e.g., https://www.google.com): https://dns.google
Host: dns.google
  IPv4: 8.8.8.8
  IPv4: 8.8.4.4

--- DNS Lookup Utility ---
1. URL / Domain to IP Address
2. IP Address to URL / Hostname
3. Exit
Enter your choice: 2
Enter IP address (e.g., 8.8.8.8): 8.8.8.8
IP: 8.8.8.8 -> Hostname/URL: dns.google

--- DNS Lookup Utility ---
1. URL / Domain to IP Address
2. IP Address to URL / Hostname
3. Exit
Enter your choice: 3
```

## Notes

- Uses Winsock `getaddrinfo()` for forward DNS lookup (accepts both full URLs like `https://example.com/page` and plain hostnames like `example.com`) and `getnameinfo()` with `NI_NAMEREQD` for reverse PTR lookup.
- Some IPs (especially shared CDN/cloud hosts) do not have a reverse DNS (PTR) record, in which case the program reports that no PTR record was found.
- To inspect DNS packets in Wireshark while running the program, capture on your active Wi-Fi/Ethernet interface and apply the display filter `dns` (or `udp.port == 53`).
