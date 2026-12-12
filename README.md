# T15 CS147 Project - ChillACS

Our ESP32 publishes BMP280 temperature/pressure and the knob position to our
**EMQX** broker over MQTT on port 8883 (TLS). **Node-RED** on one of our team member's laptop subscribes, draws a live dashboard, and raises an alert when the broker reports our device **offline**
(its Last Will).

```
BMP280 + pot -> ESP32 --Wi-Fi/TLS/MQTT:8883--> EMQX Serverless broker --> Node-RED (dashboard + alert)
```

## Build and run
1. Open this folder in VS Code with PlatformIO. Build once to download the libraries.
2. Set `TEAM_ID` at the top of `src/main.cpp` (e.g. `"T07"`).
3. Complete TODOs 1-6 in `src/main.cpp` (search for TODO). It compiles before you start.
   Until TODO 1 and 2 are done, the board asks for credentials on every boot.
4. Upload, open the Serial Monitor (115200). On first boot, type your Wi-Fi and EMQX
   credentials when asked. They are stored in NVS flash, not in the code.
5. Node-RED: import `nodered/flows.json`, set the broker host and credentials, finish the
   two TODOs in the flow (gauge/chart, offline alert), Deploy, open
   http://localhost:1880/dashboard/lab5

Serial commands: at startup `PROVISION` / `FORGET` (3 s window, press EN to reboot);
while running `HELP`, `STATUS`, `PUB`, `PROVISION`, `FORGET`.

Our device's wiring: BMP280 on I2C (SDA 21, SCL 22, 0x76), potentiometer wiper on GPIO 34, ATECC608A secure element on I2C (SDA 21, SCL 22, address 0x60), SPI OLED (SCK 18, SDA 23, CS 5, DC 16, RES 17), Red LED (GPIO 2), Green LED (GPIO 15), L293D Motor Driver & Fan (ENA 25, IN1 26, IN2 27).

L293D Pin         Connection
-------------------------------------
Pin 1 (Enable)    GPIO 25
Pin 2 (IN1)       GPIO 26
Pin 3 (OUT1)      DC fan terminal 1
Pins 4, 5, 12, 13 Ground (GND)
Pin 6 (OUT2)      DC fan terminal 2
Pin 7 (IN2)       GPIO 27
Pin 8 (VCC2)      External regulated 5V motor supply
Pin 16 (VCC1)     Regulated 5V logic supply

Power Supply module should be connected to the ground and 5v rails respectively and should include the power adapter to actually power the device.

**Never commit passwords.** `.gitignore` is included. Type `FORGET` before you return the kit.
