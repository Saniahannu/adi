# Experiment 3: Dynamic Routing Deployment Using RIP

## Aim

To implement dynamic routing using RIP (Routing Information Protocol) in Cisco Packet Tracer and establish communication between two different networks.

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

Connect the devices in the following order:

1. PC0 to Switch0.
2. Switch0 to Router0 G0/0.
3. Router0 G0/1 to Router1 G0/1.
4. Router1 G0/0 to Switch1.
5. Switch1 to PC1.

## 4. Configure Router0

Open Router0 → CLI.

Enter:

```text
enable
configure terminal

interface gigabitEthernet 0/0
ip address 192.168.1.254 255.255.255.0
no shutdown
exit

interface gigabitEthernet 0/1
ip address 10.0.0.1 255.255.255.252
no shutdown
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

## 6. Configure RIP on Router0

Open Router0 → CLI.

Enter:

```text
enable
configure terminal
router rip
version 2
no auto-summary
network 192.168.1.0
network 10.0.0.0
exit
```

## 7. Configure RIP on Router1

Open Router1 → CLI.

Enter:

```text
enable
configure terminal
router rip
version 2
no auto-summary
network 192.168.2.0
network 10.0.0.0
exit
```

## 8. Test Connectivity

Open PC0 → Desktop → Command Prompt.

Enter:

```cmd
ping 192.168.2.1
```

Successful replies indicate that communication between PC0 and PC1 has been established.

## 9. Verify RIP Routing

Open Router0 → CLI.

Enter:

```text
show ip route
```

Look for routes marked with **R**.

- R = Route learned through RIP.
- This confirms that RIP has learned the remote network.

To check router interfaces:

```text
show ip interface brief
```

Both interfaces should show `up/up`.

## 10. Result

Successfully implemented dynamic routing using RIP version 2 in Cisco Packet Tracer and established communication between two different networks.

---

## Quick Exam Revision

### Important RIP Commands

| Command | Purpose |
|---|---|
| `enable` | Enters privileged mode |
| `configure terminal` | Enters configuration mode |
| `router rip` | Starts RIP |
| `version 2` | Enables RIP version 2 |
| `no auto-summary` | Disables automatic summarization |
| `network` | Advertises a network |
| `show ip route` | Displays routing table |

### Remember the RIP Pattern

```text
router rip
version 2
no auto-summary
network NETWORK
```

### Important Viva Questions

**1. What is RIP?**

RIP stands for Routing Information Protocol. It is a dynamic routing protocol used to exchange routing information between routers.

**2. What type of routing protocol is RIP?**

RIP is a Distance-Vector routing protocol.

**3. Which metric does RIP use?**

RIP uses hop count to select the best route.

**4. What is the maximum hop count in RIP?**

15 hops. A distance of 16 means the destination is unreachable.

**5. What is the route code for RIP?**

R.

**6. What is the difference between RIP v1 and RIP v2?**

RIP v1 is classful, whereas RIP v2 supports classless routing and carries subnet mask information.

**7. What is the purpose of `no auto-summary`?**

It disables automatic route summarization.

**8. What is the administrative distance of RIP?**

120.

**9. Is RIP a static or dynamic routing protocol?**

RIP is a dynamic routing protocol.

**10. Which command starts RIP?**

`router rip`.

---

## OSPF vs RIP – Quick Comparison

| Feature | OSPF | RIP |
|---|---|---|
| Type | Link-State | Distance-Vector |
| Metric | Cost | Hop Count |
| Route Code | O | R |
| Main Command | `router ospf 1` | `router rip` |
| Algorithm | Dijkstra | Bellman-Ford |
| Administrative Distance | 110 | 120 |