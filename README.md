# IoT Environmental Monitoring Node
 
Designed and prototyped an IoT-enabled environmental monitoring node around an ESP32 microcontroller to track ambient temperature, humidity, and volatile organic compounds (VOCs) in industrial workspaces. Sensor data is published over WiFi to an MQTT broker as a JSON payload for real-time monitoring.
 
---
## Requirements
 
```bash
# PlatformIO
pip install platformio --break-system-packages
pio platform install espressif32
 
# Wokwi CLI
wget -O wokwi-cli https://github.com/wokwi/wokwi-cli/releases/latest/download/wokwi-cli-linuxstatic-x64
chmod +x wokwi-cli
sudo mv wokwi-cli /usr/local/bin/
 
# Wokwi token (get from wokwi.com/dashboard/ci)
export WOKWI_CLI_TOKEN=your_token_here
 
# MQTT client
sudo dnf install mosquitto
```
 
---
## Run
 
```bash
pio run && wokwi-cli .
```
 
```bash
mosquitto_sub -h broker.hivemq.com -t "enviro/data" -v
``
`
