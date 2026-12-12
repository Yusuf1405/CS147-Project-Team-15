# T15 CS147 Project - ChillACS

ChillACS is an IoT-based personal desk cooling system that automatically controls a fan based on room temperature.

Our ESP32 publishes BMP280 temperature/pressure and the knob position to our
**EMQX** broker over MQTT on port 8883 (TLS). **Node-RED** on one of our team member's laptop subscribes, draws a live dashboard, and raises an alert when the broker reports our device **offline** (its Last Will).

```text
BMP280 + Potentiometer
         |
         v
        ESP32 ------> L293D ------> DC Fan
         |
         +----------> OLED + LEDs
         |
         | Wi-Fi / MQTT / TLS (Port 8883)
         v
   EMQX Serverless Broker
         |
         v
      Node-RED
   Dashboard + Alerts
```
## Firmware Implementation

The main program (`src/main.cpp`) manages temperature monitoring, fan control, Wi-Fi connectivity, MQTT communication, and security.

### Temperature Monitoring and Fan Control

The BMP280 measures temperature and atmospheric pressure. The ESP32 converts temperature readings from Celsius to Fahrenheit and compares them with the threshold selected using the potentiometer.

The potentiometer adjusts the target temperature between **65°F and 85°F**.

- When the temperature exceeds the threshold, the ESP32 activates the fan through the L293D motor driver and turns on the red LED.
- When the temperature is at or below the threshold, the fan turns off and the green LED turns on.
- The OLED displays the current temperature, threshold, fan state, and network connection information.

The ESP32 updates the local fan control approximately every second, while telemetry is published every 60 seconds.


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

## Hardware and Wiring

ChillACS uses an ESP32, BMP280 sensor, potentiometer, OLED display, red and green LEDs, ATECC608A secure element, L293D motor driver, and DC fan.

### ESP32 Connections

BMP280 on I2C (SDA 21, SCL 22, 0x76), potentiometer wiper on GPIO 34, ATECC608A secure element on I2C (SDA 21, SCL 22, address 0x60), SPI OLED (SCK 18, SDA 23, CS 5, DC 16, RES 17), Red LED (GPIO 2), Green LED (GPIO 15), L293D Motor Driver & Fan (ENA 25, IN1 26, IN2 27).

### L293D Motor Driver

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

### Power Supply

The system uses a 9V wall adapter connected to a breadboard power supply module that provides regulated 5V power to the L293D motor driver.

The ESP32 can be powered separately through USB. The ESP32 and motor power supply share a common ground so the motor driver can correctly interpret the control signals.

The fan receives power through the L293D rather than directly from the ESP32. The 9V adapter must not be connected directly to the fan or ESP32 GPIO pins.

## Project Structure

| File | Description |
|---|---|
| `src/main.cpp` | Main firmware containing sensor monitoring, fan control, MQTT, and security logic. |
| `include/iot_pins.h` | ESP32 GPIO assignments and I2C device addresses. |
| `include/iot_common.h` | Shared initialization and timing functions. |
| `include/iot_display.h` | OLED initialization and display updates. |
| `include/iot_provision.h` | Serial utilities for entering credentials. |
| `include/iot_ca_certs.h` | Root CA certificate used for TLS verification. |
| `platformio.ini` | ESP32 configuration and required libraries. |
| `nodered/flows.json` | Node-RED dashboard and MQTT flow configuration. |

## Important Security Note

Never commit Wi-Fi passwords, MQTT passwords, or private keys to the repository. Credentials are entered through the Serial Monitor and stored in NVS instead of the source code.

Use the `FORGET` command to erase stored credentials before returning or transferring the ESP32.
