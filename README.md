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
## Prerequisites
Before building ChillACS, make sure you have:

- ESP32 DevKit V1
- BMP280 temperature and pressure sensor
- ATECC608A secure element (configured for signing)
- L293D motor driver and DC fan
- Potentiometer, SPI OLED display, and red/green LEDs with appropriate resistors
- Breadboard, jumper wires, and a regulated power supply
- 9V wall adapter and USB cable
- VS Code with the PlatformIO extension
- An available Wi-Fi network
- An EMQX Serverless deployment with MQTT credentials
- Node-RED installed on a computer

The ESP32 firmware is built using the Arduino framework through PlatformIO. Required C++ libraries are listed in platformio.ini.

## Firmware Implementation

The main program (`src/main.cpp`) manages temperature monitoring, fan control, Wi-Fi connectivity, MQTT communication, and security.

### Temperature Monitoring and Fan Control

The BMP280 measures temperature and atmospheric pressure. The ESP32 converts temperature readings from Celsius to Fahrenheit and compares them with the threshold selected using the potentiometer.

The potentiometer adjusts the target temperature between **65°F and 85°F**.

- When the temperature exceeds the threshold, the ESP32 activates the fan through the L293D motor driver and turns on the red LED.
- When the temperature is at or below the threshold, the fan turns off and the green LED turns on.
- The OLED displays the current temperature, threshold, fan state, and network connection information.

The ESP32 updates the local fan control approximately every second, while telemetry is published every 60 seconds.

### Main C++ Functions

| Function | Purpose |
|---|---|
| `setup()` | Initializes the ESP32, sensors, OLED, motor driver, security components, and network settings. |
| `loop()` | Manages connectivity, sensor readings, fan control, display updates, and telemetry publishing. |
| `Fan_Setup()` | Configures the motor driver GPIO pins and initializes the fan in the OFF state. |
| `readPotPercent()` | Reads the potentiometer and converts its analog value to a percentage. |
| `publishTelemetry()` | Creates a JSON message with sensor readings, signs the message, and publishes it over MQTT. |
| `maintainWiFi()` | Monitors Wi-Fi connectivity and attempts reconnection when disconnected. |
| `maintainMqtt()` | Maintains the MQTT connection using exponential backoff. |
| `mqttConnect()` | Connects to the MQTT broker and publishes the device's online status. |
| `signPayload()` | Generates a SHA-256 hash and uses the ATECC608A to sign the message. |
| `loadCredentials()` | Retrieves Wi-Fi and MQTT credentials stored in NVS. |
| `saveCredentials()` | Saves credentials in the ESP32's non-volatile storage. |
| `handleCommand()` | Processes commands entered through the Serial Monitor. |


### Telemetry Publishing

Every 60 seconds (`PERIOD_MS = 60000`), the ESP32 constructs a JSON payload containing:

- Temperature in Fahrenheit
- Target temperature
- Atmospheric pressure
- Potentiometer percentage
- Fan status
- Wi-Fi signal strength (RSSI)
- Device uptime
- Session ID and message sequence number

The message is signed using the ATECC608A secure element before being published to the MQTT broker.

## MQTT Communication and Security

ChillACS uses MQTT over TLS on port 8883 to transmit data to an EMQX Serverless broker.

### MQTT Topics

| Topic | Purpose |
|---|---|
| `chillacs/T15/telemetry` | Publishes environmental readings and fan status. |
| `chillacs/T15/telemetry/sig` | Publishes the corresponding digital signature. |
| `chillacs/T15/pubkey` | Publishes the device's public key for signature verification. |
| `chillacs/T15/status` | Reports whether the device is online or offline. |

### Security Features

- **TLS Encryption:** Uses `WiFiClientSecure` and `setCACert()` to verify the MQTT broker and encrypt communication.
- **NVS Flash Credential Storage:** Stores Wi-Fi and MQTT credentials in non-volatile memory rather than hardcoding them into the firmware.
- **ATECC608A Digital Signatures:** Signs telemetry using a protected private key to support verification of message authenticity and integrity.
- **MQTT Last Will:** Allows the broker to publish an offline status when the ESP32 unexpectedly disconnects.
- **Automatic Reconnection:** Uses Wi-Fi retries and MQTT exponential backoff to recover from network interruptions.

The ESP32 continues to control the fan locally even when its cloud connection is unavailable.


## Build and Run

1. Clone the repository and open the project in VS Code with the PlatformIO extension installed.
2. Check `platformio.ini` to verify the ESP32 board configuration and required libraries.
3. Verify that `TEAM_ID` in `src/main.cpp` is set to `"T15"`.
4. Connect the ESP32 to your computer using USB.
5. Build and upload the firmware using PlatformIO.
6. Open the Serial Monitor at **115200 baud**.
7. On the first boot, enter the Wi-Fi SSID, Wi-Fi password, EMQX broker hostname, MQTT username, and MQTT password when prompted.
8. Credentials are stored in NVS so they do not need to be entered again after restarting.
9. Start Node-RED on the team's laptop, import `nodered/flows.json`, configure the MQTT broker connection, and deploy the flow.
10. Open the Node-RED dashboard to monitor incoming readings and device status.

### Serial Monitor Commands

| Command | Description |
|---|---|
| `HELP` | Displays available commands. |
| `STATUS` | Displays Wi-Fi status, MQTT connection state, and publishing statistics. |
| `PUB` | Immediately publishes a telemetry message. |
| `PUBKEY` | Displays the ATECC608A public key. |
| `PROVISION` | Updates saved Wi-Fi and MQTT credentials. |
| `FORGET` | Erases stored credentials and restarts the ESP32. |

At startup, `PROVISION` and `FORGET` can also be entered during the three-second configuration window.

### EMQX and Node-RED Configuration 

1. In Node-RED: menu > Import > select the file `nodered/flows.json` or paste its contents > Import.
2. Double-click the 'telemetry' MQTT-in node, click the pencil next to 'HiveMQ Cloud' or 'EMQX'.
   Connection tab: Server = your HiveMQ cluster URL/EMQX address, Port 8883, 'Use TLS' ticked.
   Security tab: your HiveMQ/EMQX username and password.
3. Click Update, Done, then Deploy. Open http://localhost:1880/dashboard/chillacs











## Hardware and Wiring

ChillACS uses an ESP32, BMP280 sensor, potentiometer, OLED display, red and green LEDs, ATECC608A secure element, L293D motor driver, and DC fan.

### ESP32 Connections

BMP280 on I2C (SDA 21, SCL 22, 0x76), potentiometer wiper on GPIO 34, ATECC608A secure element on I2C (SDA 21, SCL 22, address 0x60), SPI OLED (SCK 18, SDA 23, CS 5, DC 16, RES 17), Red LED (GPIO 2), Green LED (GPIO 15), L293D Motor Driver & Fan (ENA 25, IN1 26, IN2 27).

All components must be connected to their appropriate power and ground connections.

### L293D Motor Driver

| L293D Pin | Connection |
|---|---|
| Pin 1 (Enable) | ESP32 GPIO 25 |
| Pin 2 (IN1) | ESP32 GPIO 26 |
| Pin 3 (OUT1) | DC fan terminal 1 |
| Pins 4, 5, 12, 13 | Ground (GND) |
| Pin 6 (OUT2) | DC fan terminal 2 |
| Pin 7 (IN2) | ESP32 GPIO 27 |
| Pin 8 (VCC2) | External regulated 5V motor supply |
| Pin 16 (VCC1) | Regulated 5V logic supply |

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
| `nodered/flows.json` | Contains the Node-RED dashboard, temperature gauge, historical charts, MQTT subscriptions, and offline alerts. |
| `tools/check_secrets.sh` | Checks tracked Git files for exposed Wi-Fi/MQTT credentials and insecure TLS settings before pushing code. |
| `tools/verify_signature.py` | Verifies ATECC608A ECDSA signatures on telemetry messages using the device's public key. |

## Important Security Note

Never commit Wi-Fi passwords, MQTT passwords, or private keys to the repository. Credentials are entered through the Serial Monitor and stored in NVS instead of the source code.

Use the `FORGET` command to erase stored credentials before returning or transferring the ESP32.
