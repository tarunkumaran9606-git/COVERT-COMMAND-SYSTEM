# 🛡️ COVERT COMMAND SYSTEM
### Gesture-Controlled Wireless Command Transmission via LoRa & ESP32

<div align="center">

![Platform](https://img.shields.io/badge/Platform-ESP32-blue?style=for-the-badge&logo=espressif)
![Language](https://img.shields.io/badge/Language-Arduino%20C++-orange?style=for-the-badge&logo=arduino)
![Protocol](https://img.shields.io/badge/Protocol-LoRa%20433MHz-green?style=for-the-badge)
![Sensor](https://img.shields.io/badge/Sensor-MPU6050-red?style=for-the-badge)
![License](https://img.shields.io/badge/License-MIT-yellow?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Completed%20Prototype-brightgreen?style=for-the-badge)

**A secure, gesture-driven wireless communication system for covert command transmission using embedded hardware and LoRa long-range radio.**

</div>

---

## 📌 Project Overview

The **Covert Command System** is an embedded systems prototype developed as part of college project work in the **Electrical & Electronics Engineering** domain. It enables **real-time, wireless command transmission** using hand gestures — without any physical interface or conventional communication infrastructure.

The system uses an **MPU6050 gesture sensor** worn on the hand to detect tilt/orientation. Based on the gesture, the **ESP32 transmitter** encodes and sends a command packet over **LoRa 433MHz** radio. The **ESP32 receiver** decodes the packet and displays the command in real time on an **LCD screen**, along with RSSI signal strength feedback.

> **Core Concept:** Gesture → Encode → LoRa Transmit → Decode → LCD Display

---

## 🎯 Key Features

| Feature | Description |
|--------|-------------|
| 🤚 Gesture-Based Control | Commands triggered by wrist tilt using MPU6050 accelerometer |
| 📡 LoRa Long-Range Radio | 433MHz transmission with RSSI monitoring |
| 🔐 Arm / Disarm Logic | 5-second forward hold activates/deactivates the system |
| 🖥️ Real-Time LCD Display | 16x2 I2C LCD shows received command + RSSI value |
| 🔁 Packet Deduplication | Prevents repeated execution of the same command |
| ⚠️ Signal Loss Detection | Receiver alerts after 5 seconds of no signal |
| 💰 Cost-Effective | Built with accessible, low-cost embedded components |

---

## 🗂️ Repository Structure

```
COVERT-COMMAND-SYSTEM/
├── src/
│   ├── transmitter/
│   │   └── transmitter.ino        # Gesture reader + LoRa sender (ESP32)
│   └── receiver/
│       └── receiver.ino           # LoRa receiver + LCD display (ESP32)
├── docs/
│   ├── wiring_diagram.md          # Pin connection reference
│   └── system_architecture.md    # Architecture overview
├── media/
│   ├── demo_01_receiver_unit.jpg
│   ├── demo_02_full_setup.jpg
│   ├── demo_03_gesture_input.jpg
│   └── demo_04_working_demo.jpg
├── report/
│   └── covert_command_system_report.pdf
├── LICENSE
└── README.md
```

---

## 🔧 Hardware Requirements

### Transmitter Unit
| Component | Specification | Quantity |
|-----------|--------------|----------|
| ESP32 Dev Module | 240MHz Dual-Core, Wi-Fi + BT | 1 |
| MPU6050 | 6-DOF IMU (Accelerometer + Gyroscope), I2C | 1 |
| LoRa Ra-02 / SX1278 | 433MHz, SPI Interface | 1 |
| Li-Po Battery | 3.7V / 1000mAh | 1 |
| Toggle Switch | ON/OFF Power | 1 |
| Custom Enclosure | 3D Printed / Wrist-Mounted Box | 1 |

### Receiver Unit
| Component | Specification | Quantity |
|-----------|--------------|----------|
| ESP32 Dev Module | 240MHz Dual-Core | 1 |
| LoRa Ra-02 / SX1278 | 433MHz, SPI Interface | 1 |
| LCD 16x2 I2C | Address: 0x27, 5V | 1 |
| Li-Po Battery | 3.7V / 1000mAh | 1 |
| Toggle Switch | ON/OFF Power | 1 |
| Custom Enclosure | Desktop/Field Box | 1 |

---

## 🔌 Pin Configuration

### Transmitter (ESP32 → MPU6050 + LoRa)

```
MPU6050  ──────────────────  ESP32
VCC      ──────────────────  3.3V
GND      ──────────────────  GND
SDA      ──────────────────  GPIO 21
SCL      ──────────────────  GPIO 22

LoRa SX1278  ──────────────  ESP32
VCC          ──────────────  3.3V
GND          ──────────────  GND
NSS (CS)     ──────────────  GPIO 5
RST          ──────────────  GPIO 14
DIO0         ──────────────  GPIO 26
SCK          ──────────────  GPIO 18
MOSI         ──────────────  GPIO 23
MISO         ──────────────  GPIO 19
```

### Receiver (ESP32 → LoRa + LCD)

```
LoRa SX1278  ──────────────  ESP32
VCC          ──────────────  3.3V
GND          ──────────────  GND
NSS (CS)     ──────────────  GPIO 5
RST          ──────────────  GPIO 14
DIO0         ──────────────  GPIO 26
SCK          ──────────────  GPIO 18
MOSI         ──────────────  GPIO 23
MISO         ──────────────  GPIO 19

LCD I2C (0x27)  ───────────  ESP32
VCC             ───────────  5V
GND             ───────────  GND
SDA             ───────────  GPIO 21
SCL             ───────────  GPIO 22
```

---

## 🧠 Gesture → Command Mapping

| Gesture (Wrist Tilt) | Axis Threshold | Command Code | LCD Display |
|----------------------|---------------|-------------|-------------|
| Tilt Backward | AX > +10000 | `B` | `MISSION ABORT` |
| Tilt Left | AY > +8000 | `C` | `PHASE ALPHA` |
| Tilt Right | AY < -8000 | `D` | `PHASE BETA` |
| Forward Hold (5 sec) | AX < -10000 | ARM Toggle | `SYSTEM ARMED / DISARMED` |

---

## ⚙️ Software Dependencies (Arduino Libraries)

Install the following libraries via **Arduino IDE → Library Manager**:

```
- LoRa             by Sandeep Mistry    (v0.8.0+)
- LiquidCrystal_I2C by Frank de Brabander (v1.1.2+)
- Wire             (Built-in with ESP32 board package)
- SPI              (Built-in with ESP32 board package)
```

**Board Package:** ESP32 by Espressif Systems  
Add this URL in Arduino IDE Preferences:  
```
https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
```

---

## 🚀 How to Flash & Run

### Step 1 — Setup Arduino IDE
1. Install Arduino IDE 2.x from [arduino.cc](https://www.arduino.cc/en/software)
2. Add ESP32 board package via Board Manager
3. Install all required libraries listed above

### Step 2 — Flash Transmitter
1. Open `src/transmitter/transmitter.ino`
2. Select Board: **ESP32 Dev Module**
3. Set Upload Speed: **115200**
4. Connect ESP32 via USB → Select the correct COM port
5. Click Upload ✅

### Step 3 — Flash Receiver
1. Open `src/receiver/receiver.ino`
2. Repeat the same process on the second ESP32
3. Upload ✅

### Step 4 — Power & Test
1. Power both units via battery or USB
2. Open Serial Monitor (115200 baud) to debug
3. **Arm the system:** Hold wrist forward for 5 seconds
4. Tilt wrist to trigger commands
5. Observe LCD on receiver displaying real-time commands + RSSI

---

## 📸 Project Demo

| Receiver Unit — LCD Output | Full Setup |
|---------------------------|-----------|
| ![Demo 1](media/demo_01_receiver_unit.jpg) | ![Demo 2](media/demo_02_full_setup.jpg) |

| Gesture Input — Serial Monitor | Working Demo |
|-------------------------------|-------------|
| ![Demo 3](media/demo_03_gesture_input.jpg) | ![Demo 4](media/demo_04_working_demo.jpg) |

---

## 📡 System Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                      TRANSMITTER UNIT                        │
│                                                              │
│  [Wrist Gesture]                                             │
│       │                                                      │
│  [MPU6050 IMU] ──I2C──► [ESP32 MCU]                         │
│                              │                               │
│                          Encode + Packetize                  │
│                              │                               │
│                         [LoRa SX1278] ──433MHz──────────┐   │
└─────────────────────────────────────────────────────────|───┘
                                                          │
                                               Wireless LoRa Channel
                                                          │
┌─────────────────────────────────────────────────────────|───┐
│                      RECEIVER UNIT                      │    │
│                                                         │    │
│                         [LoRa SX1278] ◄────────────────┘   │
│                              │                               │
│                         [ESP32 MCU] ──Parse + Decode──►      │
│                              │                               │
│                         [LCD 16x2] ── Display Command        │
│                                        + RSSI Value          │
└─────────────────────────────────────────────────────────────┘
```

---

## 👨‍💻 Team

| Name | Roll Number |
|------|------------|
| Nafeez Ahamed H | 727723EUEE075 |
| Sachin V | 727723EUEE101 |
| **Tarunkumaran P** | **727723EUEE127** |
| Pranav S K | 727724EUEE511 |

**Institution:** Sri Krishna College of Engineering and Technology, Coimbatore  
**Department:** Electrical and Electronics Engineering  
**Academic Year:** 2025–2026  
**Course:** 23EE605 — Prototype Lab  

---

## 📄 License

This project is licensed under the **MIT License** — see the [LICENSE](LICENSE) file for details.

---

## ⚠️ Disclaimer

This project is an academic prototype developed for educational purposes in embedded systems and wireless communication. It is not intended for actual covert or surveillance operations.

---

<div align="center">

**Built with 🔧 Hardware + 💻 Code + 🧠 Embedded Systems Knowledge**  
*Sri Krishna College of Engineering and Technology — EEE Department, 2026*

</div>
