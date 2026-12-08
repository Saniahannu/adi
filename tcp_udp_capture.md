# Experiment 14 -- Analyze Ethernet, IP, TCP and UDP Packets Using Wireshark

## Aim

To capture and analyze Ethernet, IPv4, TCP and UDP packet formats using
Wireshark on a wired or wireless network.

## Requirements

-   Wireshark installed
-   Npcap installed on Windows
-   Active Wi-Fi or Ethernet connection
-   Command Prompt

## 1. Start a capture

1.  Open Wireshark.
2.  Select the active network interface:
    -   **Wi-Fi** for a wireless network.
    -   **Ethernet** for a wired network.
3.  Double-click the interface to start capturing.
4.  Enter the display filter in the filter bar and press Enter.
5.  Select a packet in the packet list.
6.  Expand the relevant protocol in the **Packet Details** pane.

> Use the interface that carries the traffic. Do not select the loopback
> adapter for ordinary internet traffic.

## 2. Ethernet and IP packet analysis

### Generate traffic

Open Command Prompt and run:

``` cmd
ping google.com
```

In Wireshark, use this display filter:

``` text
icmp
```

Select an ICMP packet and expand these sections: - **Ethernet II** -
**Internet Protocol Version 4**

### Ethernet II fields

  Field         Meaning
  ------------- -------------------------------------------------------
  Destination   Destination MAC address
  Source        Source MAC address
  Type          Identifies the payload protocol, e.g. IPv4 (`0x0800`)

### IPv4 fields

  Field                 Meaning
  --------------------- -----------------------------------------------------
  Version               IP version; IPv4 is 4
  Header Length         Length of the IP header
  Total Length          Total size of the IPv4 packet
  TTL                   Time To Live; reduced by routers
  Protocol              Identifies the next protocol, e.g. TCP, UDP or ICMP
  Source Address        Sender's IP address
  Destination Address   Receiver's IP address

**Note:** A ping packet is useful for examining Ethernet and IP headers,
but its transport/control protocol is ICMP, not TCP or UDP.

## 3. TCP packet analysis

### Generate TCP traffic

Start a new capture on the same active Wi-Fi or Ethernet interface. In
Command Prompt, run:

``` cmd
curl http://example.com
```

Apply this display filter:

``` text
tcp
```

Select a TCP packet and expand **Transmission Control Protocol**.

### TCP fields

  -----------------------------------------------------------------------
  Field                               Meaning
  ----------------------------------- -----------------------------------
  Source Port                         Sender's application port

  Destination Port                    Receiver's application port

  Sequence Number                     Byte sequence position in the TCP
                                      stream

  Acknowledgment Number               Next byte expected by the receiver

  Header Length                       Size of the TCP header

  Flags                               Control bits such as SYN, ACK, FIN,
                                      RST and PSH

  Window Size                         Amount of data the receiver is
                                      currently willing to accept

  Checksum                            Error-detection value
  -----------------------------------------------------------------------

To view the conversation, right-click a TCP packet and select:

**Follow → TCP Stream**

## 4. UDP packet analysis

### Generate UDP traffic

Start a new capture. In Command Prompt, run:

``` cmd
nslookup google.com
```

Apply this display filter:

``` text
udp
```

Select a DNS packet and expand **User Datagram Protocol**.

### UDP fields

  Field              Meaning
  ------------------ ----------------------------------------
  Source Port        Sender's port
  Destination Port   Receiver's port
  Length             Length of the UDP header plus UDP data
  Checksum           Error-detection value

DNS commonly uses UDP port 53, although DNS can also use TCP.

## 5. Useful Wireshark display filters

  Filter                 Displays
  ---------------------- --------------------------------------
  `icmp`                 ICMP packets, including ping
  `ip`                   IPv4 packets
  `tcp`                  TCP packets
  `udp`                  UDP packets
  `dns`                  DNS packets
  `tcp.port == 80`       TCP packets using port 80
  `udp.port == 53`       UDP packets using port 53
  `ip.addr == 8.8.8.8`   IPv4 packets to or from this address

## 6. Quick protocol comparison

  -----------------------------------------------------------------------
  Protocol                Main addressing/fields  Purpose
  ----------------------- ----------------------- -----------------------
  Ethernet                MAC addresses           Delivery on a local
                                                  network

  IP                      IP addresses            Addressing and routing
                                                  between networks

  TCP                     Port numbers, sequence  Reliable,
                          and acknowledgment      connection-oriented
                          numbers                 transport

  UDP                     Port numbers, length    Connectionless
                          and checksum            transport
  -----------------------------------------------------------------------

## 7. Practical procedure checklist

-   [ ] Open Wireshark and select the active network interface.
-   [ ] Capture `ping google.com` traffic and inspect Ethernet II and
    IPv4.
-   [ ] Capture `curl http://example.com` traffic and inspect TCP.
-   [ ] Capture `nslookup google.com` traffic and inspect UDP.
-   [ ] Apply the relevant display filters.
-   [ ] Record the source/destination addresses and important header
    fields from the packets.
-   [ ] Stop each capture after collecting the required packets.

## 8. Important points for the viva

1.  **MAC address:** Hardware address used for delivery on a local
    network.
2.  **IP address:** Logical address used to identify a device/interface
    across networks.
3.  **TTL:** Limits how many router hops an IPv4 packet can make.
4.  **TCP:** Connection-oriented and provides reliable, ordered
    byte-stream delivery.
5.  **UDP:** Connectionless and does not guarantee delivery or ordering.
6.  **Port number:** Identifies the sending or receiving application
    endpoint.
7.  **Wireshark display filter:** Filters packets shown in the packet
    list; it does not change the captured traffic.

## Notes

-   The exact IP addresses, MAC addresses, ports, TTL values and packet
    lengths depend on the network and capture.
-   `curl http://example.com` may be redirected or behave differently
    depending on network conditions. If it does not produce TCP traffic,
    try `curl https://example.com` and filter with `tcp`.
-   If DNS traffic is not visible because of caching, use a different
    hostname or run the lookup again.
-   On a real two-machine peer-to-peer setup, capture on the interface
    carrying the traffic. On one computer communicating with itself
    using `127.0.0.1`, capture loopback traffic instead.
