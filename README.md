# Automatic Plant Watering System

An Arduino-based automated irrigation system that monitors soil moisture levels in real time and controls a 12V DC water pump via a relay module, with system status displayed on an OLED screen.

---

## Simulation

Run and inspect the interactive circuit simulation on Mokxi:  
**[Open Simulation](https://app.mokxi.com/p/YwSUz1DFCLnqhGFx)**

<img width="1405" height="808" alt="Automatic Plant Watering System Circuit Simulation" src="https://github.com/user-attachments/assets/51be8b09-3411-4b5b-b236-7277984c50fd" />

---

## How It Works

1. **Moisture Sensing:** The soil moisture sensor outputs an analog voltage proportional to soil humidity to the Arduino's analog input (`A0`).
2. **Threshold Logic:** The Arduino reads the analog value (`0–1023`). When moisture drops below the calibrated threshold (`<= 300`), it triggers the relay.
3. **Pump Actuation:** The relay switches the external 12V DC power supply to run the R385 water pump until the soil reaches the target moisture level.
4. **Status Display:** A 0.96" 128x64 OLED display outputs live moisture readings and watering status.

---

## Hardware Components

### 1. Soil Moisture Sensor (SKU: 300000009374)
* **Product Link:** [Makers Electronics — Soil Moisture Sensor](https://makerselectronics.com/product/soil-moisture-sensor/)
* **Operating Voltage:** 5V DC
* **Operating Current:** < 20mA
* **Analog Output:** 0 – 4.2V (connects to Arduino `A0`)
* **Detection Depth:** 37mm
* **Operating Temperature:** 10°C – 30°C
* **Dimensions:** PCB: ~3cm × 1.5cm | Soil Probe: ~6cm × 2cm

<img width="1482" height="670" alt="Soil Moisture Sensor" src="https://github.com/user-attachments/assets/2f6664b5-3015-437a-82fe-33f6a3a15f3e" />

---

### 2. 1-Channel Relay Module (12V, High/Low Level Trigger)
* **Product Link:** [Electra Store — 1-Channel 12V Relay Module](https://electra.store/products/relay-module-1-channel-12v-with-highlow-level-trigger-selector)
* **Function:** Acts as an electrically isolated switch between the Arduino control signal and the 12V DC pump circuit.
* **Trigger Mode:** Configurable High/Low-level trigger jumper.

<img width="1345" height="760" alt="1-Channel Relay Module" src="https://github.com/user-attachments/assets/528f2701-a7a8-4d5d-9d29-fc262e58febd" />

---

### 3. R385 12V DC Water Pump
* **Product Link:** [Makers Electronics — Water Pump R385 12VDC](https://makerselectronics.com/product/water-pump-r385-12vdc/)
* **Operating Voltage:** 12V DC (powered by external 12V battery pack switched through the relay's `COM` and `NO` terminals).

<img width="997" height="573" alt="R385 Water Pump View 1" src="https://github.com/user-attachments/assets/e8113fed-8b4c-4022-81b9-411e34f0736c" />
<img width="1482" height="670" alt="R385 Water Pump View 2" src="https://github.com/user-attachments/assets/ea495fcc-3d06-4545-95c0-585607d38403" />

---

### 4. 0.96" OLED Display (128×64, I2C)
* **Interface:** I2C (`SDA` → `A4`, `SCL` → `A5`, `VCC` → `5V`, `GND` → `GND`)
* **Function:** Displays real-time soil moisture values and pump state (`Watering` / `Idle`).

---

## Pinout & Wiring Summary

| Component | Pin | Arduino / Power Connection |
| :--- | :--- | :--- |
| **Soil Moisture Sensor** | `VCC` / `GND` / `A0` | `5V` / `GND` / `A0` |
| **Relay Module** | `VCC` / `GND` / `IN` | `5V` / `GND` / `D3` |
| **Relay Switch Terminals** | `COM` / `NO` | `12V Battery (+)` / `Water Pump (+)` |
| **Water Pump** | `-` (GND) | `12V Battery (-)` |
| **OLED 128×64** | `VCC` / `GND` / `SDA` / `SCL` | `5V` / `GND` / `A4` / `A5` |

