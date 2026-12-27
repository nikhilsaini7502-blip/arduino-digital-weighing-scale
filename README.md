# Arduino-Based Digital Weighing Scale | Embedded Systems Project

An embedded systems project that uses an **Arduino**, **HX711 Load Cell Amplifier**, and an **SSD1306 128×64 I2C OLED display** to measure weight accurately in grams. It also includes a physical **Tare button** to reset the reading to zero and outputs live data to the Serial Monitor.

---

## Project Preview

### Photo
![Arduino Digital Weighing Scale](images/project-photo1.jpeg)

### Demo Video
[Watch Project Demo Video](demo/project-video2.mp4)

---

## Features
- **Real-time Weight Measurement:** Displays weight in grams (`g`) with 1 decimal place precision on an OLED screen.
- **Signal Averaging:** Averages 20 consecutive HX711 readings to minimize noise and keep values stable.
- **Tare Functionality:** Push-button support (using `INPUT_PULLUP`) to zero out container weight at any time.
- **Serial Monitor Logging:** Streams real-time weight data over USB at `9600` baud.

---

## Hardware Components
- Arduino Uno / Nano (or compatible board)
- Load Cell (e.g., 1kg / 5kg / 10kg strain gauge load cell)
- HX711 24-bit Load Cell Amplifier Module
- 0.96" SSD1306 OLED Display (128×64, I2C)
- Push Button (for Tare / Reset)
- Breadboard & Jumper Wires

---

## Circuit Connections

### HX711 Module to Arduino
| HX711 Pin | Arduino Pin |
| :--- | :--- |
| VCC | 5V |
| GND | GND |
| DT | D3 |
| SCK | D2 |

### SSD1306 OLED (I2C) to Arduino Uno/Nano
| OLED Pin | Arduino Pin |
| :--- | :--- |
| VCC | 5V (or 3.3V, depending on module) |
| GND | GND |
| SDA | A4 |
| SCL | A5 |

### Tare Push Button
| Button Terminal | Arduino Pin |
| :--- | :--- |
| Terminal 1 | D4 |
| Terminal 2 | GND |

---

## Software & Libraries Required
Install the following libraries via the **Arduino IDE Library Manager** (`Sketch` -> `Include Library` -> `Manage Libraries...`):
1. **HX711** (by Bogdan Necula)
2. **U8g2** (by oliver)
3. **Wire** (built-in with Arduino IDE)

---

## How to Use
1. Wire the load cell, HX711, OLED display, and push button according to the pin table above.
2. Open `weighing_scale.ino` in the **Arduino IDE**.
3. Select your **Board** and **Port**, then click **Upload**.
4. Open the **Serial Monitor** (`9600` baud) to inspect live readings alongside the OLED screen.
5. Press the **Tare** button to reset the display to `0.0 g`.

---

## Calibration
The current code uses:
```cpp
float calibration_factor = -705;
