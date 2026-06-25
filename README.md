# 🌱 ESP32 Transistor-Driven LED Control with Alphanumeric LCD

An ESP32-based **Automated Switching System** that utilizes a BC547 NPN transistor as a solid-state driver to switch an LED load on Pin 41, while writing live execution status diagnostics to a 16x2 I2C LCD using custom pins 21 and 20.

---

## 📌 Project Overview

This project demonstrates how microcontrollers manage isolated external loads safely using intermediate transistor switches.  
The ESP32 controls the switching cycle over fixed intervals without drawing heavy electrical current directly from its sensitive GPIO rails.

- When Pin 41 is **HIGH**, the transistor enters saturation and turns the LED **ON**
- When Pin 41 is **LOW**, the transistor enters cutoff and turns the LED **OFF**

The system displays:

- A persistent operation title on the first row
- Current live physical switching loop states (LED: ON / LED: OFF)

on the 16x2 character LCD display framework.

---

## 🖼️ Circuit Diagram

![Circuit Diagram](circuit_diagram.png)

---

# 🛠️ Components Used

| Component                  | Quantity |
| -------------------------- | -------- |
| ESP32 Development Board    | 1        |
| BC547 NPN Transistor       | 1        |
| 1k Ohm Base Resistor       | 1        |
| LED (Target Load)          | 1        |
| 220 Ohm Current Limiting Resistor | 1 |
| 16x2 I2C LCD Display Module| 1        |
| Jumper Wires & Breadboard  | As Required |

---

# ⚙️ Working Principle

1. The ESP32 initialization map configures custom I2C master channels (`SDA=21, SCL=20`) to lock the LCD data stream.
2. The core system loop executes a non-terminating routine that toggles digital register states every 3 seconds.
3. When Pin 41 transitions to a high logical voltage state ($3.3\text{V}$):
   - Current travels through a 1k$\Omega$ protection resistor directly into the BC547 Base pin.
   - The transistor shifts ON, creating a low-resistance current path from Collector to Emitter.
   - The circuit loop completes, allowing current to flow to ground and illuminate the LED.
4. Concurrently, the code pushes character modifications to update the I2C LCD text to "LED: ON".
5. When Pin 41 clears down to a zero voltage state ($0\text{V}$), the base gate locks down, opening the physical load path to switch the LED off cleanly.

---

# 🔌 Pin Connections

Ensure all common ground tracks are safely bridged across your breadboard layout.

## BC547 Transistor Circuit Drive Layout

| Transistor Pin | Hardware Connection Target | ESP32 Driver Pin Target |
| -------------- | -------------------------- | ----------------------- |
| Pin 1 (Collector) | LED Cathode Terminal (via 220$\Omega$ resistor) | N/A (Load Side) |
| Pin 2 (Base)   | 1k Ohm Current Limiting Resistor | GPIO41 |
| Pin 3 (Emitter)| Common System Ground (GND) | System GND |

---

## 16x2 I2C LCD Display Module

| LCD Hardware Pin | Power Line Connection Target | ESP32 Target Interface Pin |
| ---------------- | --------------------------- | ------------------------- |
| VCC              | 5V High Current Power Rail  | 5V / Vin Power Pin        |
| GND              | Common Ground Return Rail   | System GND                |
| SDA              | Shared Data Line Interconnect | GPIO21                    |
| SCL              | Clock Synchronization Rail  | GPIO20                    |

---

# 💻 Features

- Safe isolated load-handling design protecting against high current spikes
- Custom-configured high-efficiency I2C bus footprints minimizing overall pin counts
- Explicit space padding on text string updates completely eliminating visual row artifacts
- Persistent high-visibility alphanumeric real-time diagnostic indicators
- Solid-state physical hardware gating running without programmatic latency

---

# 🧠 ESP32 Code Logic

The ESP32 performs the following tasks:

- Overrides standard system defaults to map custom I2C channels 21 and 20 safely
- Drives sequential automated timing loops across digital logic terminal pin GPIO41
- Outlines string text conversions over serial links to command alpha display panels
- Holds system execution states using internal low-power delay timers across 3-second blocks

---

# 📊 Transistor Base Current Formula

The protection parameters limiting current traveling from the digital rail into the transistor gate follow standard Ohm's Law estimations:

```math
I_{Base} \(= \frac{V_{GPIO} - V_{Base-Emitter}}{R_{Base}} = \frac{3.3V - 0.7V}{1000\Omega} = 2.6mA\)
```

---

# 🚀 Installation Steps

1. Construct the basic BC547 switching logic bridge onto the breadboard framework safely.
2. Secure a 1k-ohm resistor from the transistor base pin directly into the ESP32 port GPIO41.
3. Bridge the I2C display network pins precisely into the customized SDA (21) and SCL (20) channels.
4. Install necessary Arduino IDE software libraries:
   - Wire.h
   - LiquidCrystal_I2C.h
5. Deploy the customized code directly down into your connected ESP32 module.
6. The system will immediately begin cycling through its 3-second automated power toggles.

---

# 📚 Required Libraries

```cpp
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
```

Install the **LiquidCrystal_I2C** toolkit framework inside your active Arduino Library Manager utility panel.

---

# 🔮 Future Improvements

- Implementation of active network controls to toggle the transistor via local Wi-Fi dashboards
- Add adjustable duration controls via external push-button interrupts
- Incorporate a 5V relay stack to switch high-voltage mains AC wall lamps safely
- Introduce PWM-based dimming profiles to smooth out the transition cycles

---

# 🎯 Applications

- Isolated heavy relay driver blocks for robotics and smart appliances
- Signal conditioning modules matching low-voltage microcontrollers to external loads
- Industrial automated timing warning indicators
- Educational laboratory hardware models demonstrating transistor saturation dynamics

---

# 👨‍💻 Author

**Muhammad Zulqarnain**  
BS Intelligent Systems & Robotics

---

# 📄 License

This project is open-source and free to use for educational purposes.
