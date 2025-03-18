
# Lab 2a: Networks and protocols

## 1. Local Area Networks

Local Area Network (LAN) can be wired (ethernet) or wireless (WLAN, WiFi). In both cases the operation is more or less similar.

All the devices that belong to same LAN can send messages to each other. Those messages are called **frames** and the frame header contains sender and receiver MAC addresses, so that receiver knows where to send the reply. Each device has a unique physical MAC address that is set by device manufacturer. In most typical case the payload of the message is a IP protocol packet.

So in ethernet network there are only ethernet frames passed between devices.

![alt](<assets/Untitled.png>)

![alt](<assets/Pasted image 20250313134956.png>)
###  1.1. DHCP protocol

To achieve IP address based messaging it is necessary to bind device physical MAC address to logical IP address. Devices can get IP addresses with three main methods:
1. **Manual (static) IP address** is set by the operator
2. **Automatic address** is given by DHCP server of the LAN (new device sends ethernet broadcast frame (DHCP discovery), and DHCP replies to that with an IP offer and so on, see diagram below)
3. if there is no DHCP server and no static IP set, then the device picks a random IP from range 169.254.0.0/16 and hopes that all other devices are doing the same, so everyone will end up in same LAN... this **IP autoconfiguration** mechanism is not used in managed networks, so an IP of this range is usually like an error message.

```mermaid
sequenceDiagram
    participant Client
    participant Network Broadcast
    participant Server
    Client->>Network Broadcast: DHCPDISCOVER
    Server-->>Client: DHCPOFFER
    Client->>Server: DHCPREQUEST
    Server-->>Client: DHCPACK with IP, mask and gateway

```

> **DHCP is is very vulnerable protocol because it does not require any authentication from DHCP server.** Anyone having access to network, can set up a **rogue DHCP server** that might be fast enough to serve the discover request first, giving a false gateway --> all traffic from victim to WAN will be routed through attacker node.
> **Why is it so?** Early LAN systems were built with trusted nodes, running only software that was installed by operators. Later a WAN connection was added, and a firewall to limit access from WAN. In modern network most of the data and executable code is installed from WAN so it is no longer possible to fully control what software is being run in LAN nodes --> the users and nodes should no longer be trusted.
> --> **Zero trust Security model** Assumes that threats exist both **inside and outside** the network, meaning no user or device is inherently trusted (every node uses security certificates and strict user authentication as if being in public internet).
> --> **Defense in Depth (DiD) Security Model**  Uses multiple overlapping security layers so that if one fails, others provide protection (each node has firewall rules to allow necessary access only).

**DHCP vulnerability mitigation**: 
 - Most modern switches can be configured to allow DHCP replies only from trusted ports (**DHCP Snooping**). 
 - Monitor and log DHCP activity.

### 1.2. ARP protocol

In order to connect to other LAN devices using IP addresses, the new device needs to know how to map the LAN IP addresses to devices and their MAC addresses. ARP protocol is for that purpose (Address Resolution Protocol). Once new MAC-IP pair is learned, it is stored on device local ARP table.

```mermaid
sequenceDiagram
    participant Host A
    participant Network Broadcast
    participant Host B
    Host A->>Network Broadcast: ARP Request: Who has IP 192.168.1.2?
    Host B->>Host A: ARP Reply: MAC address is 00:11:22:33:44:55
```


> **ARP protocol is very vulnerable.** Any device on a LAN can send an ARP reply **without being requested** (unsolicited ARP updates, gratuitous ARP). That can be either unicast (to single receiver) or a broadcast message. This can be abused by attackers for **ARP spoofing** or **MITM (Man-in-the-Middle) attacks**.



```mermaid
sequenceDiagram
    participant Attacker
    participant Victim
    participant Gateway

	Victim ->> Gateway: Web request
	Gateway ->> Victim: Web page
    note over Attacker: Attacker sends fake GARP
    Attacker ->> Victim: ARP Reply: "192.168.1.1 is at AA:BB:CC:DD:EE:FF"
    note over Victim: Updates ARP cache with attacker's MAC
    Attacker ->> Gateway: ARP Reply: "192.168.1.100 is at AA:BB:CC:DD:EE:FF"
    note over Gateway: Updates ARP cache with attacker's MAC
	Victim ->> Attacker: Web request
	Attacker ->> Gateway: Web request
	Gateway ->> Attacker: Web page
	Attacker ->> Victim: Web page modified

```

**ARP vulnerability mitigation**: 
 - Modern switches support **Dynamic ARP Inspection (DAI)**: The switch checks ARP requests/replies and ensures they match the legitimate DHCP leases
 - Use **Static ARP Entries** for Critical Devices: For example setting in your raspberry pi the gateway ARP at boot scripts using command like `sudo arp -s 192.168.1.1 00:11:22:33:44:55` Evil gratuitous ARPs do not override the static setting.
 - Use ARP spoofing detection tools in network

### 1.3. IP protocol

OSI network layer contains IP protocol, that provides addressed packet delivery globally.  
IP protocol packet contains sender and receiver IP addresses. There is no guarantee that the sender IP in packet is actual sender's IP.

![alt](<assets/Pasted image 20250313135112.png>)
### 1.4. TCP protocol

TCP and UDP protocols allow the sharing of single IP address between multiple applications. Each application gets its own port number 1-65535. For example, when you open a web session browser tab, then new tcp connection is started to the web server. Server responses come to your host IP, and the operating system network stack forwards the reply packets to correct application based on TCP port so that the web content is shown on the right browser tab.  

In TCP every received packet is acknowledged with ACK packet, so both parties know when packets are delivered successfully.

TCP connections start with **handshake** and after connection is not needed any more, it is **terminated**.
 
```mermaid
sequenceDiagram
    participant Client
    participant Server

    %% TCP Three-Way Handshake (Connection Establishment)
    note over Client: Establishes TCP Connection
    Client ->> Server: SYN (Seq=X)
    note over Server: Acknowledges and Responds
    Server ->> Client: SYN-ACK (Seq=Y, Ack=X+1)
    note over Client: Acknowledges connection
    Client ->> Server: ACK (Ack=Y+1)
    note over Client,Server: Ongoing TCP Connection

    %% TCP Connection Termination (Four-Way Handshake)
    note over Client: Terminates TCP Connection
    Client ->> Server: FIN (Seq=A)
    note over Server: Acknowledges FIN
    Server ->> Client: ACK (Ack=A+1)
    note over Server: Server initiates termination
    Server ->> Client: FIN (Seq=B)
    note over Client: Acknowledges and closes
    Client ->> Server: ACK (Ack=B+1)
    note over Client,Server: Connection Closed
```

In **port scanning** the attacker sends SYN packet to host find out if that port is open.

**TCP protocol vulnerabilities:**
 - **Denial of Service (DoS) Attacks:**
    - **SYN Flooding:** Attackers send numerous SYN packets without completing the handshake, leading servers to allocate resources for half-open connections, potentially exhausting resources and denying service to legitimate users. ​[en.wikipedia.org+1en.wikipedia.org+1](https://en.wikipedia.org/wiki/SYN_flood)
- **Connection Hijacking:**
    - **Session Hijacking:** By predicting TCP sequence numbers, attackers can inject malicious packets into an active session, gaining unauthorized access or disrupting communication. ​[en.wikipedia.org](https://en.wikipedia.org/wiki/Transmission_Control_Protocol)
- **TCP Reset (RST) Attacks:**
    - **Forged TCP Resets:** Attackers send counterfeit TCP reset packets to terminate active connections abruptly, disrupting services like BGP routing or streaming media. ​[en.wikipedia.org](https://en.wikipedia.org/wiki/TCP_reset_attack)
- **Man-in-the-Middle (MitM) Attacks:**
    - **Interception and Modification:** Attackers position themselves between communicating parties, intercepting and potentially altering data transmitted over TCP connections. ​[techtarget.com](https://www.techtarget.com/searchsecurity/answer/Security-risks-of-TCP-IP)
- **Vulnerabilities in TCP/IP Implementations:**
    - **Ripple20:** A set of 19 vulnerabilities in a widely used TCP/IP software library, affecting millions of IoT devices, allowing remote code execution or denial of service. ​[en.wikipedia.org+1hits.medicine.umich.edu+1](https://en.wikipedia.org/wiki/Ripple20)

**Mitigation Strategies:**
- **Implement Security Protocols:** Utilize encryption and authentication mechanisms, such as TLS, to secure data transmitted over TCP, mitigating risks from MitM attacks.
- **Employ Network Security Measures:** Deploy firewalls and intrusion detection systems to monitor and filter malicious traffic, reducing the likelihood of successful attacks.
- **Keep Systems Updated:** Regularly apply patches to address known vulnerabilities in TCP/IP implementations, minimizing exposure to exploits like Ripple20.

### 1.5 UDP protocol

UDP is connectionless **best effort** delivery protocol, and there are no reception ACK messages. There no session handshake+termination either.

**UDP Vulnerabilities:**

1. **UDP Flood Attacks:** 
    - **Mechanism:** Attackers inundate the target with a high volume of UDP packets to random ports. The target system, upon receiving these packets, checks for applications listening on the respective ports. Finding none, it responds with ICMP Destination Unreachable packets. This process can exhaust system resources, leading to degraded performance or complete denial of service. ​[en.wikipedia.org+1pt.wikipedia.org+1](https://en.wikipedia.org/wiki/UDP_flood_attack)
2. **Amplification Attacks:**
    - **Mechanism:** Attackers exploit UDP-based services that generate larger responses than the initial request. By sending small queries with a spoofed source IP (the victim's address), they trigger substantial responses directed at the victim, amplifying the attack's impact. Notable UDP services susceptible to amplification include:​[en.wikipedia.org](https://en.wikipedia.org/wiki/Denial-of-service_attack)
        - **DNS Amplification:** Exploits the Domain Name System to produce amplified traffic towards the victim.
        - **NTP Amplification:** Utilizes the Network Time Protocol's monlist command to generate large responses.
        - **Memcached Amplification:** Abuses exposed Memcached servers to produce massive amplification factors.
            
**Mitigation Strategies:**
- **Implement Rate Limiting:** Configure systems to limit the rate of ICMP responses, mitigating the impact of potential UDP flood attacks.​[en.wikipedia.org+1pt.wikipedia.org+1](https://en.wikipedia.org/wiki/UDP_flood_attack)
- **Deploy Firewalls and Filtering:** Utilize firewalls to filter or block unwanted UDP traffic, preventing malicious packets from reaching internal systems.​[en.wikipedia.org](https://en.wikipedia.org/wiki/UDP_flood_attack)
- **Disable Unnecessary UDP Services:** Turn off UDP services that are not in use to reduce the attack surface.​
- **Apply Patches and Updates:** Regularly update software to address known vulnerabilities that could be exploited in amplification attacks.