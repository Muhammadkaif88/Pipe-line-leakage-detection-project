# Circuit Connection Details

This document describes the hardware wiring, power distribution, and safety precautions for the **Smart Water Pipeline Leakage Detection System**.

![Circuit Diagram](circuit_diagram.png)

## 1. Master ESP32 Pin Mapping

| Peripheral | Module Pin | ESP32 Pin | Signal Type | Notes |
|---|---|---|---|---|
| Water Flow Sensor | Signal / OUT | `GPIO 27` | Digital Input (`INPUT_PULLUP`) | Interrupt-driven (`FALLING` edge); use voltage divider / level shifter if 5V output |
| Water Flow Sensor | VCC | Sensor-rated VCC | Power | Check sensor datasheet (3.3V or 5V) |
| Water Flow Sensor | GND | `GND` | Ground | Common ground with ESP32 |
| Soil Moisture Sensor | AO | `GPIO 34` | Analog Input (ADC1_CH6) | Input-only ADC pin; 12-bit resolution (`0–4095`) |
| Soil Moisture Sensor | VCC | `3.3V` | Power | Keeps analog output within ESP32 3.3V limit |
| Soil Moisture Sensor | GND | `GND` | Ground | Common ground with ESP32 |
| 1-Channel Relay Module | IN | `GPIO 5` | Digital Output | Active HIGH (`RELAY_ON = HIGH`, `RELAY_OFF = LOW`) in firmware |
| 1-Channel Relay Module | VCC | Module-rated VCC | Power | Typically 5V (`VIN`) or 3.3V depending on relay module |
| 1-Channel Relay Module | GND | `GND` | Ground | Common ground with ESP32 |

## 2. Solenoid Valve & 12V Power Wiring

The 12V DC solenoid valve is isolated from the ESP32 GPIO and switched through the relay's dry contacts:

| From | To | Wire Function |
|---|---|---|
| 12V DC Power Supply (`+12V`) | Relay `COM` | Switched positive supply input |
| Relay `NO` (Normally Open) | Solenoid Valve (`+` / Red) | Energizes valve only when relay is activated |
| Solenoid Valve (`-` / Black) | 12V DC Power Supply (`GND / -`) | Return path to 12V supply |
| Flyback Diode (`1N4007`) Cathode | Solenoid Valve (`+`) | Optional external inductive spike protection |
| Flyback Diode (`1N4007`) Anode | Solenoid Valve (`-`) | Reverse-biased across DC coil |

> **Operating Behavior (Normally Closed Solenoid Valve):**
> - **Relay OFF (`LOW`)**: Relay `COM` to `NO` is open → Solenoid de-energized → **Valve CLOSED** (Water OFF).
> - **Relay ON (`HIGH`)**: Relay `COM` to `NO` is closed → 12V applied to solenoid → **Valve OPEN** (Water ON).

## 3. Logic-Level & Electrical Safety Checklist

1. **3.3V GPIO Protection:** ESP32 pins are **not 5V-tolerant**. If your Hall-effect water flow sensor is powered from 5V and pulls its `OUT` line to 5V, insert a resistor voltage divider (e.g., `10 kΩ` series + `20 kΩ` to `GND`) or a bidirectional logic level shifter before `GPIO 27`.
2. **ADC1 Selection (`GPIO 34`):** `GPIO 34` belongs to ADC1, which continues operating reliably alongside Wi-Fi (unlike ADC2 pins, which conflict with the ESP32 Wi-Fi driver).
3. **Inductive Kickback Suppression:** Place a `1N4007` flyback diode across the 12V solenoid valve terminals (cathode stripe to `+`, anode to `-`) to suppress voltage spikes when the relay opens.
4. **Relay Polarity Verification:** Many hobby relay modules are active-LOW while others are active-HIGH. The firmware defines `RELAY_ON HIGH` and `RELAY_OFF LOW`—verify relay switching with an LED or multimeter before wiring the 12V solenoid valve.
5. **Sensor Calibration:**
   - Record dry and submerged ADC values on the Serial Monitor (`115200` baud) and update `SOIL_DRY_ADC` and `SOIL_WET_ADC` in `Firmware/Smart_Water_Leakage_ESP32.ino`.
   - Measure known water volume (e.g., 1 liter) and calibrate `PULSES_PER_LITRE` (default `450.0`) for your flow sensor model.
