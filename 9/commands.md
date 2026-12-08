# **RIP Commands (for `RIP.pkt` / 10.0.0.0 Topology)**

> Note: These commands correspond to the `10.0.0.0` topology used in `RIP.pkt`. For the Serial `192.168.x.0/24` walkthrough, see `README.md`.

On R1:

```text
enable
configure terminal
router rip
version 2
no auto-summary
network 10.0.0.0
passive-interface gigabitEthernet 0/0
exit
end
```

On R2:

```text
enable
configure terminal
router rip
version 2
no auto-summary
network 10.0.0.0
passive-interface gigabitEthernet 0/0
exit
end
```

On R3:

```text
enable
configure terminal
router rip
version 2
no auto-summary
network 10.0.0.0
passive-interface gigabitEthernet 0/0
exit
end
```

Verification:

```text
show ip protocols
show ip route
```




