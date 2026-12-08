# Computer Networks Practical — Wireshark Quick Notes

## 1. Two terminals on one laptop
For socket-based experiments, use two terminals:
- Terminal 1 runs the server.
- Terminal 2 runs the client.
- Use `127.0.0.1` as the IP address on both sides.
- Use the same port number in the client and server.

This simulates two programs communicating over the same computer. It does not require a second physical computer.

## 2. Starting a Wireshark capture
1. Open Wireshark.
2. For localhost socket programs, select **Npcap Loopback Adapter**.
3. Double-click the interface to start capturing.
4. Run the server in Terminal 1.
5. Run the client in Terminal 2.
6. Stop the capture using the red square button.
7. Enter a display filter to find the packets.

For pinging the internet, capture on your **Wi-Fi** interface instead.

## 3. Useful display filters

| Filter | Purpose |
|---|---|
| `icmp` | Ping packets |
| `tcp` | TCP packets |
| `udp` | UDP packets |
| `dns` | DNS packets |
| `ip.addr == 127.0.0.1` | Packets involving localhost |
| `tcp.port == 5000` | TCP traffic on port 5000 |
| `udp.port == 5000` | UDP traffic on port 5000 |

Change `5000` if the program uses a different port.

## 4. How to inspect a packet
1. Click a packet in the top packet list.
2. Expand **Frame** to see capture/frame information.
3. Expand **Ethernet II** when present.
4. Expand **Internet Protocol Version 4** to see source IP, destination IP and TTL.
5. Expand **Transmission Control Protocol** to see source port, destination port, sequence number and flags.
6. For UDP traffic, expand **User Datagram Protocol** to see source port, destination port and length.
7. Expand **Data** or inspect the packet bytes to see application data when it is available.

On localhost, the capture may show a loopback header instead of Ethernet II. That is normal.

## 5. Important TCP flags
- `SYN`: starts a TCP connection.
- `SYN, ACK`: server acknowledges the connection request.
- `ACK`: acknowledges received data.
- `PSH, ACK`: commonly seen when application data is pushed.
- `FIN, ACK`: closes a TCP connection.
- `RST`: resets a connection.

A normal TCP connection commonly begins with the three-way handshake:
1. SYN
2. SYN, ACK
3. ACK

## 6. Important commands
### Check IP configuration (Windows)
```powershell
ipconfig
```

### Ping an address
```powershell
ping 8.8.8.8
```

### Find DNS information
```powershell
nslookup google.com
```

### See ARP table
```powershell
arp -a
```

### See active connections
```powershell
netstat -ano
```

## 7. Common problems
- **No packets appear:** confirm the correct interface is selected and capture is running.
- **No Npcap Loopback Adapter:** check that Npcap was installed with loopback support.
- **Client says connection refused:** start the server first and check that both programs use the same port.
- **Address already in use:** close the earlier server process or choose another unused port in both programs.
- **Filter shows no packets:** clear the display filter and check whether packets were captured.

## 8. Important exam explanation
Wireshark is a packet analyzer. It captures network traffic from a selected interface and allows us to inspect packet headers and data. For socket programs on one computer, the client and server can communicate through `127.0.0.1`, and Wireshark can capture this traffic using the Npcap Loopback Adapter.

A console-only simulation does not create network packets. To demonstrate frames in Wireshark, the program must send data through actual network sockets.
