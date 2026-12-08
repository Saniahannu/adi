# Experiment 2: Dynamic Routing Deployment Using Single-Area OSPFv2

## Aim
To implement dynamic routing using Single-Area OSPFv2 in Cisco Packet Tracer and establish communication between two different networks.

## Software Required
- Cisco Packet Tracer

## 1. Network Topology

Devices used:
- 2 Routers (Cisco 1941)
- 2 Switches (Cisco 2960)
- 2 PCs

**Topology:**

PC0 → Switch0 → Router0 → Router1 → Switch1 → PC1

## 2. IP Address Configuration

| Device | Interface | IP Address | Subnet Mask |
|---|---|---|---|
| PC0 | FastEthernet0 | 192.168.1.1 | 255.255.255.0 |
| Router0 | G0/0 | 192.168.1.254 | 255.255.255.0 |
| Router0 | G0/1 | 10.0.0.1 | 255.255.255.252 |
| Router1 | G0/0 | 192.168.2.254 | 255.255.255.0 |
| Router1 | G0/1 | 10.0.0.2 | 255.255.255.252 |
| PC1 | FastEthernet0 | 192.168.2.1 | 255.255.255.0 |

**Default Gateways:**
- PC0: 192.168.1.254
- PC1: 192.168.2.254

## 3. Connect the Devices

Connect using cables:

1. PC0 to Switch0.
2. Switch0 to Router0 G0/0.
3. Router0 G0/1 to Router1 G0/1.
4. Router1 G0/0 to Switch1.
5. Switch1 to PC1.

Use Copper Straight-Through cables for PC-to-switch and switch-to-router connections. Use a suitable cable for the router-to-router connection.

## 4. Configure Router0

Open Router0 → CLI.

Enter the following commands:

```text
enable
configure terminal

interface gigabitEthernet 0/0
ip address 192.168.1.254 255.255.255.0
no shutdown
exit

interface gigabitEthernet 0/1
no shutdown
ip address 10.0.0.1 255.255.255.252
exit
```

## 5. Configure Router1

Open Router1 → CLI.

Enter:

```text
enable
configure terminal

interface gigabitEthernet 0/0
ip address 192.168.2.254 255.255.255.0
no shutdown
exit

interface gigabitEthernet 0/1
ip address 10.0.0.2 255.255.255.252
no shutdown
exit
```

## 6. Configure OSPF on Router0

Enter:

```text
enable
configure terminal
router ospf 1
network 192.168.1.0 0.0.0.255 area 0
network 10.0.0.0 0.0.0.3 area 0
exit
```

## 7. Configure OSPF on Router1

Enter:

```text
enable
configure terminal
router ospf 1
network 192.168.2.0 0.0.0.255 area 0
network 10.0.0.0 0.0.0.3 area 0
exit
```

## 8. Test Connectivity

Open PC0 → Desktop → Command Prompt.

Enter:

```cmd
ping 192.168.2.1
```

Successful replies indicate that communication between PC0 and PC1 has been established.

## 9. Verify OSPF Routing

Open Router0 → CLI.

Enter:

```text
show ip route
```

Look for routes marked with **O**.

- O = Route learned through OSPF.
- This confirms that OSPF has learned the remote network.

To check router interfaces:

```text
show ip interface brief
```

Both GigabitEthernet interfaces should show `up/up`.

## 10. Result

Successfully implemented Single-Area OSPFv2 dynamic routing in Cisco Packet Tracer and established communication between two different networks.

---

## Quick Exam Revision

### Important OSPF Commands

| Command | Purpose |
|---|---|
| `enable` | Enters privileged mode |
| `configure terminal` | Enters configuration mode |
| `interface gigabitEthernet 0/0` | Selects router interface |
| `ip address` | Assigns IP address |
| `no shutdown` | Activates interface |
| `router ospf 1` | Starts OSPF process |
| `network` | Advertises a network |
| `area 0` | Assigns backbone area |
| `show ip route` | Displays routing table |

### Remember the OSPF Pattern

```text
router ospf 1
network NETWORK WILDCARD area 0
```

### Important Viva Questions

**1. What is OSPF?**

OSPF stands for Open Shortest Path First. It is a dynamic routing protocol used to find the best path for sending data.

**2. What type of routing protocol is OSPF?**

It is a Link-State routing protocol.

**3. What is Area 0?**

Area 0 is the backbone area of OSPF.

**4. What is the administrative distance of OSPF?**

110.

**5. What is the route code for OSPF?**

O.

**6. Which algorithm does OSPF use?**

Dijkstra's Shortest Path First algorithm.

**7. What is the purpose of `no shutdown`?**

It activates a router interface.

**8. What is a wildcard mask?**

It is the inverse of a subnet mask and is used by OSPF to identify matching network addresses.

**9. What is the difference between static and dynamic routing?**

Static routing is configured manually, whereas dynamic routing automatically learns routes using routing protocols.

**10. What is the OSPF process ID in this experiment?**

1, specified using `router ospf 1`.