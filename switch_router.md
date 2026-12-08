# Experiment 1(b): Switch and Router Configuration Using Cisco Packet Tracer and Switch Port Assignment

## Aim
To configure a switch and router using Cisco Packet Tracer, assign switch ports to a VLAN, configure IP addresses and test network connectivity.

## 1. Components Required

1. 2 PCs (PC0 and PC1)
2. 1 Cisco 2960 Switch
3. 1 Cisco 1941 Router
4. Copper Straight-Through cables

## 2. Create Network Topology

1. Open Cisco Packet Tracer.
2. Select File → New to create a blank workspace.
3. Add two PCs from End Devices → PC-PT.
4. Add a Cisco 2960 switch from Network Devices → Switches.
5. Add a Cisco 1941 router from Network Devices → Routers.
6. Arrange the devices in the workspace.

## 3. Connect the Devices

Select Connections (lightning bolt) → Copper Straight-Through.

Make the following connections:

| From Device | Port | To Device | Port |
|---|---|---|---|
| PC0 | FastEthernet0 | Switch | FastEthernet0/1 |
| PC1 | FastEthernet0 | Switch | FastEthernet0/2 |
| Switch | FastEthernet0/24 | Router | GigabitEthernet0/0 |

## 4. Activate Router Interface

Router interfaces are often disabled by default.

1. Click Router0.
2. Open the CLI tab.
3. Press Enter.
4. Execute the following commands:

```text
enable
configure terminal
interface gigabitEthernet 0/0
no shutdown
exit
```

The router interface becomes active.

## 5. Configure Switch

1. Click the Cisco 2960 Switch.
2. Open the Config tab.
3. Select VLAN Database.
4. Create a new VLAN.

| Setting | Value |
|---|---|
| VLAN Number | 10 |
| VLAN Name | STUDENTS |

## 6. Assign Switch Ports to VLAN 10

Open Switch → Config.

Select FastEthernet0/1:

- Port Status: On
- Port Mode: Access
- VLAN: 10

Select FastEthernet0/2:

- Port Status: On
- Port Mode: Access
- VLAN: 10

Select FastEthernet0/24 (connected to router):

- Port Status: On
- Port Mode: Access
- VLAN: 10

Thus, all three ports are assigned to VLAN 10.

## 7. Configure IP Addresses

Open each PC → Desktop → IP Configuration → Static.

### PC0

| Field | Value |
|---|---|
| IP Address | 192.168.10.1 |
| Subnet Mask | 255.255.255.0 |
| Default Gateway | 192.168.10.254 |

### PC1

| Field | Value |
|---|---|
| IP Address | 192.168.10.2 |
| Subnet Mask | 255.255.255.0 |
| Default Gateway | 192.168.10.254 |

## 8. Configure Router IP Address

1. Click Router0.
2. Open Config.
3. Select GigabitEthernet0/0.
4. Configure the following:

| Field | Value |
|---|---|
| Port Status | On |
| IP Address | 192.168.10.254 |
| Subnet Mask | 255.255.255.0 |

The router acts as the default gateway for both PCs.

## 9. Test Connectivity Between PCs

Open PC0 → Desktop → Command Prompt.

Execute:

```cmd
ping 192.168.10.2
```

Successful replies indicate that PC0 can communicate with PC1.

## 10. Test Connectivity With Router

On PC0, execute:

```cmd
ping 192.168.10.254
```

The first ping may show one lost packet because of ARP address resolution.

Run the command again to verify connectivity.

Successful replies indicate that PC0 can communicate with the router.

## 11. Verify VLAN Configuration

Open Switch → CLI.

Execute:

```text
enable
show vlan brief
```

The output should show:

| VLAN | Name | Assigned Ports |
|---|---|---|
| 1 | default | Unused ports |
| 10 | STUDENTS | Fa0/1, Fa0/2, Fa0/24 |

This verifies that the required switch ports are assigned to VLAN 10.

## 12. Save the Project

1. Click File → Save As.
2. Choose the practical folder.
3. Save the file as `Experiment_1b_Switch_Router.pkt`.
4. Press Ctrl + S after making further changes.

## Result

Successfully created a network using Cisco Packet Tracer, configured a Cisco 2960 switch and Cisco 1941 router, assigned switch ports to VLAN 10, configured IP addresses and verified connectivity using the ping command.