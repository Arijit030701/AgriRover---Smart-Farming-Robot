# AgriRover — Smart Farming Robot

A WiFi-controlled agricultural rover built on ESP32 with Blynk IoT integration. AgriRover can drive autonomously, cut grass, drop seeds, and spray water — all controlled from mobile phone.

---

## Overview

AgriRover is an ESP32-based smart farming robot controlled via the Blynk IoT mobile app over WiFi. It is designed to automate basic farming tasks like grass cutting, seed dropping, moisture sensing, pH sensing and water spraying.

---

## Features

- WiFi control via Blynk mobile app
- Forward and backward wheel movement
- Grass blade motor ON/OFF
- Water pump ON/OFF for spraying
- Servo-based seed dropping mechanism
- Powered by 12V battery via L298N motor driver
- pH sensor to test pH of soil.
- Moisture sensor to test moisture of the soil.

---

## Components

| Component | Quantity | Purpose |
|---|---|---|
| ESP32 DevKit v1 | 1 | Main controller + WiFi |
| L298N Motor Driver | 2 | Motor + pump control |
| DC Motor | 2 | Wheel drive + grass blade |
| SG90 Servo Motor | 1 | Seed dropping |
| Mini Water Pump (12V) | 1 | Water spraying |
| 12V LiPo Battery | 1 | Main power source |
| Breadboard | 1 | Connections |
| pH sensor | 1 | pH sensing |
| Moisture sensor | 1 | Moisture sensing |
| Jumper Wires | Many | Wiring |

---

## Circuit Connections

### L298N Motor Driver 1 — Wheel + Blade Motor

```
[12V Battery]
     +  →  L298N-1  12V terminal
     −  →  L298N-1  GND terminal

L298N-1  GND     →  ESP32  GND pin 1
L298N-1  5V out  →  Servo  red wire (power)
L298N-1  ENA     →  ESP32  GPIO 14
L298N-1  IN1     →  ESP32  GPIO 27
L298N-1  IN2     →  ESP32  GPIO 26
L298N-1  IN3     →  ESP32  GPIO 13
L298N-1  IN4     →  ESP32  GPIO 15
L298N-1  ENB     →  ESP32  GPIO 12
L298N-1  OUT1    →  Wheel Motor  +
L298N-1  OUT2    →  Wheel Motor  −
L298N-1  OUT3    →  Blade Motor  +
L298N-1  OUT4    →  Blade Motor  −
```

### L298N Motor Driver 2 — Water Pump

```
[12V Battery]
     +  →  L298N-2  12V terminal
     −  →  L298N-2  GND terminal

L298N-2  GND     →  ESP32  GND pin 1  (common ground)
L298N-2  ENA     →  ESP32  GPIO 18
L298N-2  IN1     →  ESP32  GPIO 32
L298N-2  IN2     →  ESP32  GPIO 33
L298N-2  OUT1    →  Water Pump  +
L298N-2  OUT2    →  Water Pump  −
```

### SG90 Servo Motor

```
Servo  orange wire  →  ESP32  GPIO 25  (signal)
Servo  red wire     →  L298N-1  5V out (power)
Servo  brown wire   →  ESP32  GND pin 1
```

---

## Pin Map

```
ESP32 GPIO 14  →  L298N-1  ENA  (wheel speed)
ESP32 GPIO 27  →  L298N-1  IN1  (wheel forward)
ESP32 GPIO 26  →  L298N-1  IN2  (wheel backward)
ESP32 GPIO 12  →  L298N-1  ENB  (blade speed)
ESP32 GPIO 13  →  L298N-1  IN3  (blade on)
ESP32 GPIO 15  →  L298N-1  IN4  (blade off)
ESP32 GPIO 18  →  L298N-2  ENA  (pump speed)
ESP32 GPIO 32  →  L298N-2  IN1  (pump on)
ESP32 GPIO 33  →  L298N-2  IN2  (pump off)
ESP32 GPIO 25  →  Servo    signal
ESP32 GND      →  All component GNDs (common)
ESP32 VIN      →  L298N-1  5V out
```

---

## Installation

### Step 1 — Install Arduino IDE
Download from [arduino.cc/en/software](https://arduino.cc/en/software)

### Step 2 — Add ESP32 board support
Go to `File → Preferences` and paste this URL in Additional Boards Manager URLs:
```
https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
```

### Step 3 — Install ESP32 boards
Go to `Tools → Board → Boards Manager`, search **esp32**, install **esp32 by Espressif Systems**

### Step 4 — Select board
Go to `Tools → Board → esp32 → ESP32 Dev Module`

### Step 5 — Install required libraries
Go to `Sketch → Include Library → Manage Libraries` and install:

| Library | Author |
|---|---|
| Blynk | Volodymyr Shymanskyy |
| ESP32Servo | Kevin Harrington |

### Step 6 — Install CP2102 driver
Download from Silicon Labs website if COM port not detected:
```
Search: CP2102 driver Silicon Labs download
```

---

## Blynk Setup

### Desktop — blynk.cloud

1. Login at [blynk.cloud](https://blynk.cloud)
2. Go to `Templates → agriBot → Datastreams`
3. Add these Virtual Pins:

| Virtual Pin | Name | Type | Min | Max |
|---|---|---|---|---|
| V0 | Forward | Integer | 0 | 1 |
| V1 | Backward | Integer | 0 | 1 |
| V2 | Blade | Integer | 0 | 1 |
| V3 | Pump | Integer | 0 | 1 |
| V4 | Seed Drop | Integer | 0 | 1 |

4. Save the template

### Mobile App

1. Open Blynk IoT app → login → open agriBot
2. Tap pencil icon to enter edit mode
3. Add Button widgets:

| Button | Datastream | Mode |
|---|---|---|
| Forward | V0 | Push |
| Backward | V1 | Push |
| Blade | V2 | Switch |
| Pump | V3 | Switch |
| Seed Drop | V4 | Push |

4. Tap done/tick icon to save

---

## Safety Notes

- Never connect 12V battery directly to ESP32 or breadboard power rails
- Always use L298N 5V-out to power ESP32 and servo
- All GND pins must share a common ground
- Add 10A fuse on 12V battery positive line
- Keep ENA and ENB jumper caps on L298N at all times

---

##  Team Members

**Arijit Vishwakarma,**
**Rudransh,**
**Ishanvi,**
**Devyani,**
**Kuldeep Kumar,**
**Aman Sheoran**

