# Experiment 1(a): Setting Up Small Computer Networks and Hands-on Networking Commands

## Aim
To set up a small wired and wireless network of four computers using a switch and access point, assign IP addresses, test connectivity using ping, and perform basic networking commands.

## 1. Network Components Required

1. 3 PCs
2. 1 Laptop
3. 1 Cisco 2960 Switch
4. 1 Access Point (AccessPoint-PT)
5. Copper Straight-Through cables

## 2. Network Topology

- Connect PC0, PC1 and PC2 to the Cisco 2960 switch.
- Connect the Access Point to the switch.
- Connect Laptop0 wirelessly to the Access Point.
- Use Copper Straight-Through cables for wired connections.

## 3. Cable Connections

| Device | Device Port | Switch Port |
|---|---|---|
| PC0 | FastEthernet0 | FastEthernet0/1 |
| PC1 | FastEthernet0 | FastEthernet0/2 |
| PC2 | FastEthernet0 | FastEthernet0/3 |
| Access Point | Port 0 | FastEthernet0/4 |

Wait until all wired connection indicators turn green.

## 4. IP Address Configuration

Assign the following static IP addresses:

| Device | IP Address | Subnet Mask |
|---|---|---|
| PC0 | 192.168.1.1 | 255.255.255.0 |
| PC1 | 192.168.1.2 | 255.255.255.0 |
| PC2 | 192.168.1.3 | 255.255.255.0 |
| Laptop0 | 192.168.1.4 | 255.255.255.0 |

Default gateway: Leave blank.

### Steps to assign IP address

1. Click the device.
2. Open Desktop.
3. Select IP Configuration.
4. Select Static.
5. Enter the IP address and subnet mask.

## 5. Access Point Configuration

1. Open the Access Point.
2. Go to the Config tab.
3. Configure the wireless network.

| Setting | Value |
|---|---|
| SSID | CN_WIFI |
| Security | WPA2-PSK |
| Password | network123 |

## 6. Wireless Laptop Configuration

1. Open Laptop0.
2. Go to Desktop → PC Wireless.
3. Select the Connect tab.
4. Select CN_WIFI.
5. Enter password network123.
6. Connect to the wireless network.
7. Open Desktop → IP Configuration.
8. Assign IP address 192.168.1.4 and subnet mask 255.255.255.0.

If required, install the WPC300N wireless module through the Physical tab while the laptop is powered off.

## 7. Testing Connectivity Using PING

Open PC0 → Desktop → Command Prompt.

Execute the following commands:

```cmd
ping 192.168.1.2
ping 192.168.1.3
ping 192.168.1.4
```

**Result:** Successful replies indicate that all four computers can communicate with each other.

## 8. Networking Commands

### 1. PING

```cmd
ping google.com
```
Used to test connectivity between two devices.

### 2. PATHPING

```cmd
pathping google.com
```
Combines ping and route tracing to identify packet loss and network delays.

### 3. IPCONFIG

```cmd
ipconfig
ipconfig /all
```
Displays IP address, subnet mask, default gateway and other network configuration details.

### 4. IFCONFIG

```bash
ifconfig
```
Used in Linux to display and configure network interfaces. Modern Linux systems may also use `ip addr`.

### 5. ARP

```cmd
arp -a
```
Displays the ARP table, which maps IP addresses to MAC addresses.

### 6. NETSTAT

```cmd
netstat -an
```
Displays active network connections and listening ports.

### 7. NBTSTAT

```cmd
nbtstat -n
```
Displays local NetBIOS names and their status.

### 8. NSLOOKUP

```cmd
nslookup google.com
```
Used to find the IP address associated with a domain name using DNS.

### 9. ROUTE

```cmd
route print
```
Displays the routing table of the computer.

### 10. TRACERT / TRACEROUTE

Windows:
```cmd
tracert google.com
```

Linux:
```bash
traceroute google.com
```

Displays the path taken by packets to reach a destination.

### 11. NMAP

```cmd
nmap --version
nmap 192.168.1.1
```
Used to scan networks and identify active devices and open ports. Nmap must be installed before execution.

## 9. Result

Successfully created a wired and wireless network using Cisco Packet Tracer, assigned unique IP addresses to four computers, tested connectivity using the ping utility, and executed basic networking commands.