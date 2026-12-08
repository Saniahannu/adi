# Experiment 15: Implement Subnetting and Test IP Addressing Schemes Using Packet Tracer

## Aim

To implement subnetting and test IP addressing schemes using Cisco Packet Tracer.

## Software Required

- Cisco Packet Tracer

## 1. Network Topology

Devices used:
- 1 Router (Cisco 1941)
- 2 Switches (Cisco 2960)
- 4 PCs

**Topology:**

```text
PC0 ----\
         Switch0 ---- Router0 ---- Switch1 ---- PC2
PC1 ----/                              \------- PC3
```

The network is divided into two subnets:
- Subnet 1 contains PC0 and PC1.
- Subnet 2 contains PC2 and PC3.

The router connects both subnets.

## 2. Understanding Subnetting

Subnetting is the process of dividing a large network into smaller networks.

Original network:

`192.168.1.0/24`

We divide it into two equal subnets:

- Subnet 1: `192.168.1.0/25`
- Subnet 2: `192.168.1.128/25`

The subnet mask for both is:

`255.255.255.128`

Each subnet supports 126 usable host addresses.

## 3. Connect the Devices

Connect the devices as follows:

| From | To |
|---|---|
| PC0 Fa0 | Switch0 Fa0/1 |
| PC1 Fa0 | Switch0 Fa0/2 |
| Switch0 Fa0/3 | Router0 G0/0 |
| PC2 Fa0 | Switch1 Fa0/1 |
| PC3 Fa0 | Switch1 Fa0/2 |
| Switch1 Fa0/3 | Router0 G0/1 |

Use Copper Straight-Through cables.

## 4. IP Address Configuration

Open each PC → Desktop → IP Configuration → Static.

| PC | IP Address | Subnet Mask | Default Gateway |
|---|---|---|---|
| PC0 | 192.168.1.2 | 255.255.255.128 | 192.168.1.1 |
| PC1 | 192.168.1.3 | 255.255.255.128 | 192.168.1.1 |
| PC2 | 192.168.1.130 | 255.255.255.128 | 192.168.1.129 |
| PC3 | 192.168.1.131 | 255.255.255.128 | 192.168.1.129 |

## 5. Configure Router0

Open Router0 → CLI.

Enter the following commands:

```text
enable
configure terminal

interface gigabitEthernet 0/0
ip address 192.168.1.1 255.255.255.128
no shutdown
exit

interface gigabitEthernet 0/1
ip address 192.168.1.129 255.255.255.128
no shutdown
exit
```

The router interfaces act as default gateways for the two subnets.

## 6. Test Connectivity

Open PC0 → Desktop → Command Prompt.

**Test communication within Subnet 1:**

```cmd
ping 192.168.1.3
```

**Test communication between Subnet 1 and Subnet 2:**

```cmd
ping 192.168.1.130
```

Successful replies indicate that communication has been established.

## 7. Verify Router Configuration

Open Router0 → CLI.

Enter:

```text
show ip interface brief
```

Both interfaces should show `up/up`.

To view the routing table:

```text
show ip route
```

Look for routes marked with **C**.

- C = Directly Connected Network.
- The router should display both subnet networks.

## 8. Subnetting Table

| Parameter | Subnet 1 | Subnet 2 |
|---|---|---|
| Network ID | 192.168.1.0 | 192.168.1.128 |
| Subnet Mask | 255.255.255.128 | 255.255.255.128 |
| CIDR | /25 | /25 |
| First Usable IP | 192.168.1.1 | 192.168.1.129 |
| Last Usable IP | 192.168.1.126 | 192.168.1.254 |
| Broadcast Address | 192.168.1.127 | 192.168.1.255 |
| Usable Hosts | 126 | 126 |

## 9. Result

Successfully implemented subnetting by dividing the network `192.168.1.0/24` into two smaller subnets using Cisco Packet Tracer and tested communication between the devices.

---

# Quick Exam Revision

## Important Concepts

| Term | Meaning |
|---|---|
| Subnetting | Dividing a large network into smaller networks |
| Network ID | Identifies a network |
| Host IP | Unique address assigned to a device |
| Broadcast Address | Address used to send data to all hosts in a subnet |
| Subnet Mask | Identifies network and host portions of an IP address |
| Default Gateway | Router address used to communicate with other networks |
| CIDR | Classless Inter-Domain Routing notation |

## Important Formulas

**Number of subnets:**

\(2^n\)

**Number of usable hosts per subnet:**

\(2^h - 2\)

Where:
- n = Number of borrowed host bits.
- h = Number of remaining host bits.

For this experiment:

- Original prefix: `/24`
- New prefix: `/25`
- Borrowed bits: 1
- Number of subnets: \(2^1 = 2\)
- Remaining host bits: 7
- Usable hosts per subnet: \(2^7 - 2 = 126\)

## Important Viva Questions

**1. What is subnetting?**

Subnetting is the process of dividing a large network into smaller networks.

**2. Why is subnetting used?**

It improves network management, reduces broadcast traffic and uses IP addresses efficiently.

**3. What is an IP address?**

An IP address is a unique logical address assigned to a device in a network.

**4. What is a subnet mask?**

A subnet mask separates the network portion and host portion of an IP address.

**5. What is CIDR?**

CIDR stands for Classless Inter-Domain Routing. It represents network prefixes using slash notation, such as `/24` or `/25`.

**6. What is a default gateway?**

It is the router address used by a device to communicate with devices outside its local network.

**7. What is a broadcast address?**

It is an address used to send data to all hosts within a particular subnet.

**8. How many usable hosts are available in a /25 network?**

126 usable hosts.

**9. What is the subnet mask of /25?**

255.255.255.128.

**10. What is the difference between a network ID and a host IP?**

A network ID identifies the network, whereas a host IP identifies an individual device within that network.

**11. What does `no shutdown` do?**

It activates a router interface.

**12. Why is a router required in this experiment?**

A router allows communication between two different subnets.