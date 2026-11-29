# Smart Water Pipeline Leakage Detection System

**ESP32 | IoT | Blynk | Automatic Water Shut-off**

## 1. Project Overview

The Smart Water Pipeline Leakage Detection System is an IoT-based project designed to detect water leakage in pipelines and prevent water wastage.

This project uses an ESP32 microcontroller, a water flow sensor, and a soil moisture sensor to monitor pipeline conditions.

When water leakage is detected, the ESP32 automatically activates a relay to close the solenoid valve and stop the water supply. The system also sends leakage notifications to a mobile phone through the Blynk IoT application.

Users can monitor water flow rate, soil moisture, total water consumption, leakage status, and valve status through the Blynk mobile dashboard. They can also control the valve remotely.

### Main Objectives

- Detect water leakage automatically.
- Monitor real-time water flow.
- Measure total water consumption.
- Detect moisture around the pipeline.
- Automatically stop water supply during leakage.
- Send instant mobile notifications.
- Allow remote valve control using an IoT application.

## 2. Project Working Principle

1. The water flow sensor measures the amount of water flowing through the pipeline.
2. The soil moisture sensor monitors the surrounding area for water leakage.
3. The ESP32 receives and processes sensor readings.
4. When the configured leakage condition is detected, the ESP32 activates the leakage alert.
5. The relay controls the 12V solenoid valve to stop the water supply.
6. The Blynk application displays live sensor readings and leakage notifications.
7. Users can monitor the system and control the valve through their mobile phones.

## 3. Components Used

| No. | Component | Quantity | Purpose |
|---|---|---:|---|
| 1 | ESP32 Development Board | 1 | Main controller |
| 2 | Water Flow Sensor | 1 | Measures water flow rate and consumption |
| 3 | Soil Moisture Sensor | 1 | Detects moisture around the pipeline |
| 4 | 1-Channel Relay Module | 1 | Controls the solenoid valve |
| 5 | 12V DC Solenoid Valve | 1 | Automatically stops water flow |
| 6 | 12V DC Power Supply | 1 | Supplies power to the valve |
| 7 | Connecting Wires | As required | Electrical connections |
| 8 | Water Pipes and Connectors | As required | Pipeline demonstration |
| 9 | Breadboard / PCB | 1 | Circuit connections |
| 10 | Smartphone | 1 | Blynk monitoring and control |

### Software and Platforms

- Arduino IDE
- ESP32 Board Package
- Blynk IoT Platform
- Blynk Mobile Application
- Wi-Fi Internet Connection

## 4. ESP32 Pin Connections

### A. Water Flow Sensor

| Flow Sensor Pin | ESP32 Pin |
|---|---|
| VCC | Sensor-rated supply voltage |
| GND | GND |
| Signal / OUT | GPIO 27 |

### B. Soil Moisture Sensor

| Soil Moisture Sensor Pin | ESP32 Pin |
|---|---|
| VCC | 3.3V |
| GND | GND |
| AO | GPIO 34 |

### C. Relay Module

| Relay Pin | ESP32 Pin |
|---|---|
| VCC | Module-rated supply |
| GND | GND |
| IN | GPIO 5 |

### D. Solenoid Valve Connections

The solenoid valve is controlled through the relay module.

| Connection | Description |
|---|---|
| 12V Supply Positive | Relay COM |
| Relay NO | Solenoid Valve Positive |
| Solenoid Valve Negative | 12V Supply Negative |

The relay switches the 12V supply to the valve. In this normally closed arrangement, the valve opens when powered and closes when power is removed.

**Important:** Check the relay's active HIGH/LOW logic and the solenoid valve's actual operating type before connecting. Test the relay separately before connecting the valve.

For full wiring notes and schematic details, see [Circuit/connection_details.md](Circuit/connection_details.md) and [Circuit/circuit_diagram.png](Circuit/circuit_diagram.png).

## 5. Complete Pin Configuration

| Function | ESP32 GPIO |
|---|---|
| Flow Sensor Signal | GPIO 27 |
| Soil Moisture Analog Output | GPIO 34 |
| Relay Control | GPIO 5 |

## 6. Blynk IoT Setup Guide

### Step 1: Create a Blynk Account

1. Visit https://blynk.cloud
2. Create a new account or log in.
3. Open the Blynk Console.

### Step 2: Create a New Template

1. Open the Templates section.
2. Click **New Template**.
3. Enter the following details:

- Template Name: Water Pipeline Monitoring
- Hardware: ESP32
- Connection Type: WiFi

4. Save the template.

### Step 3: Create Datastreams

Open the template and select **Datastreams**.

Create the following Virtual Pin datastreams:

| Virtual Pin | Name | Data Type | Function |
|---|---|---|---|
| V0 | Flow Rate | Double | Live water flow (L/s) |
| V1 | Soil Moisture | Integer | Moisture percentage |
| V2 | Valve Control | Integer | Mobile valve control (0/1) |
| V3 | Valve Status | Integer | Current valve status |
| V4 | Total Water | Double | Total water consumption (L) |
| V5 | Leakage Status | Integer | 0 = Normal, 1 = Leakage |
| V6 | Reset Leakage | Integer | Reset leakage alert |

### Step 4: Configure the Event

1. Open the template's **Events** section.
2. Create a new event.
3. Set the Event Code to:

`water_leakage`

4. Enable push notifications for this event.
5. Save the event.

### Step 5: Create a Device

1. Open the Devices section.
2. Click **New Device**.
3. Select **From Template**.
4. Choose the Water Pipeline Monitoring template.
5. Create the device.
6. Copy the following credentials:

- `BLYNK_TEMPLATE_ID`
- `BLYNK_TEMPLATE_NAME`
- `BLYNK_AUTH_TOKEN`

These credentials are required in the ESP32 Arduino code ([Firmware/Smart_Water_Leakage_ESP32.ino](Firmware/Smart_Water_Leakage_ESP32.ino)).

### Step 6: Configure the Mobile Dashboard

Open the Blynk mobile application and add the created device.

Add widgets connected to these datastreams:

| Widget | Virtual Pin |
|---|---|
| Flow Rate Gauge | V0 |
| Soil Moisture Gauge | V1 |
| Valve Control Switch | V2 |
| Valve Status LED | V3 |
| Total Water Display | V4 |
| Leakage Status Indicator | V5 |
| Reset Leakage Button | V6 |

### Step 7: Configure Arduino IDE

1. Open Arduino IDE.
2. Install the ESP32 board package.
3. Select your ESP32 board.
4. Install the Blynk library.
5. Connect the ESP32 to your computer.
6. Open the project firmware: `Firmware/Smart_Water_Leakage_ESP32.ino`.
7. Enter your Blynk credentials and Wi-Fi details.
8. Upload the code to the ESP32.

### Step 8: Test the System

1. Power on the ESP32.
2. Check Wi-Fi and Blynk connection.
3. Run water through the pipeline.
4. Check live flow rate and total water consumption.
5. Wet the soil moisture sensor to simulate leakage.
6. Check whether the leakage alert is activated.
7. Verify that the relay closes the solenoid valve.
8. Check the mobile notification.
9. Test remote valve control through Blynk.

## 7. Blynk Virtual Pin Summary

| Pin | Data | Direction |
|---|---|---|
| V0 | Flow Rate | ESP32 → Blynk |
| V1 | Soil Moisture | ESP32 → Blynk |
| V2 | Valve Control | Blynk → ESP32 |
| V3 | Valve Status | ESP32 → Blynk |
| V4 | Total Water | ESP32 → Blynk |
| V5 | Leakage Status | ESP32 → Blynk |
| V6 | Reset Leakage | Blynk → ESP32 |

## 8. Safety and Testing Notes

- Never connect a 5V sensor output directly to an ESP32 GPIO. ESP32 GPIO pins are designed for 3.3V logic.
- Use a suitable level shifter or voltage divider if the flow sensor produces a 5V signal.
- Use a separate, properly rated power supply for the solenoid valve.
- Ensure that the relay contacts can handle the valve's voltage and current.
- Use suitable flyback protection across the DC solenoid coil if it is not already built into the module.
- Calibrate the soil moisture sensor using dry and wet readings.
- Calibrate the flow sensor according to its model and actual water flow.
- Test with a low-voltage water demonstration setup.

## 9. Visual Documentation

### Circuit Schematic
![Circuit Diagram](Circuit/circuit_diagram.png)

### Hardware Setup & ESP32 Connections
| Pipeline Demonstration Setup | ESP32 & Breadboard Wiring |
|---|---|
| ![Project Setup](Images/project_setup.jpg) | ![ESP32 Connections](Images/esp32_connections.jpg) |

### Blynk Mobile Dashboard
![Blynk Dashboard](Images/blynk_dashboard.jpg)

Full technical report: [Documentation/project_report.pdf](Documentation/project_report.pdf)

## 10. Repository Structure

```text
Smart-Water-Pipeline-Leakage-Detection/
│
├── README.md
│
├── Firmware/
│   └── Smart_Water_Leakage_ESP32.ino
│
├── Circuit/
│   ├── circuit_diagram.png
│   └── connection_details.md
│
├── Images/
│   ├── project_setup.jpg
│   ├── esp32_connections.jpg
│   └── blynk_dashboard.jpg
│
└── Documentation/
    └── project_report.pdf
```

## 11. Future Improvements

- Multiple pipeline monitoring zones.
- GPS-based pipeline location tracking.
- Water usage history and reports.
- Leak detection analytics.
- Cloud-based monitoring.
- Solar-powered operation.
- Predictive leakage detection using AI.

## 12. Conclusion

The Smart Water Pipeline Leakage Detection System combines sensors, automation, and IoT technology to identify possible water leakage and automatically stop water supply.

It provides real-time monitoring, mobile notifications, and remote control, helping reduce water wastage and improve water management.

**Project Category:** IoT / Embedded Systems / Smart Water Management

**Main Controller:** ESP32

**IoT Platform:** Blynk
