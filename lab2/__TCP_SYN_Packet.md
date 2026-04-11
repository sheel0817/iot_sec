# TCP SYN Packet

## Capture Details

- **Source IP**: 192.168.1.41 (Kali VM)
- **Destination IP**: 192.168.1.129 (Mosquitto container)
- **Source Port**: 41886
- **Destination Port**: 1880
- **Flags**: SYN
- **Result**: RST, ACK (no service running on port 1880)

## Wireshark Screenshot

### Port 1880 (closed - RST,ACK response)
![TCP SYN Capture](<images/Screenshot_2026-04-11_051310.png>)

### Port 1883 (open - full TCP handshake)
![TCP Handshake](<images/Screenshot_2026-04-11_051534.png>)

## SYN Packet Hex Dump
0000   c6 90 d7 f9 fd 8d 08 00 27 8a 35 d2 08 00 45 00   ........'.5...E.
0010   00 3c 8a 7b 40 00 40 06 2c 46 c0 a8 01 29 c0 a8   .<.{@.@.,F...)..
0020   01 81 bf 54 07 5b c7 5c af c7 00 00 00 00 a0 02   ...T.[.\........
0030   fa f0 84 29 00 00 02 04 05 b4 04 02 08 0a 77 bd   ...)..........w.
0040   e6 4c 00 00 00 00 01 03 03 0a                     .L........
