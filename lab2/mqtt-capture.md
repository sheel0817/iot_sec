# MQTT Capture - Mosquitto Container

## Command Used
```bash
docker exec -it mosquitto tcpdump -i eth0 port 1883 -A
```

## Trigger Command (Terminal 2)
```bash
mosquitto_pub -h 192.168.1.129 -t test/topic -m "hello"
```

## tcpdump Output (One MQTT Message)

## Screenshot

![tcpdump MQTT capture](<images/Screenshot_2026-04-12_041119.png>)