# flappybird-and-dino-game-using-esp32-and-oled-
Dual-game retro console (Chrome Dino Run &amp; Flappy Bird) built with an ESP32, 0.96" I2C OLED (SSD1306), and two active-low push buttons. Features custom pixel-art sprites, tuned physics, and a built-in game selection menu.
# ESP32 OLED Dual-Game Console (Dino Run & Flappy Bird)

A lightweight, 2-button retro handheld built on the **ESP32** and a **128×64 I2C OLED (SSD1306)** display. Switch between **Dino Run** and **Flappy Bird** on the fly using a simple active-low button interface—no external resistors required.

### Features
- **Two Classic Games:** Chrome-style Dino Run (with progressive speed scaling) and Flappy Bird (tuned for smooth, forgiving gameplay).
- **Custom Pixel Art:** Uses `PROGMEM` bitmaps for the T-Rex, cactus, bird, and flanged pipes.
- **Minimal Hardware:** Uses the ESP32's internal pull-up resistors (`INPUT_PULLUP`) for active-low button wiring.
- **2-Button Navigation:** Dedicated Select/Menu button (GPIO 18) and Action/Jump/Flap button (GPIO 19).

### Hardware Required
- ESP32 Development Board
- 0.96" I2C OLED Display (SSD1306, 128×64)
- 2× Tactile Push Buttons
- Jumper wires & breadboard
## Step-by-Step Build Guide

### Step 1: Gather Components
- **ESP32 Development Board**
- **0.96" I2C OLED Display** (SSD1306, 128×64)
- **2× Tactile Push Buttons**
- **Breadboard & Jumper Wires**
- **Micro-USB / USB-C Cable** (data-capable)

---

### Step 2: Wire the Circuit
Connect the OLED display and buttons to the ESP32 as shown below. Because the code uses `INPUT_PULLUP`, the buttons are wired as **active-low** (one leg to the GPIO pin, the other directly to `GND`)—no external resistors needed.

| Component | Pin | ESP32 Pin |
| :--- | :--- | :--- |
| **OLED Display** | VCC | 3.3V |
| **OLED Display** | GND | GND |
| **OLED Display** | SCL | GPIO 22 |
| **OLED Display** | SDA | GPIO 21 |
| **Button 1 (Select / Menu)** | Leg 1 / Leg 2 | GPIO 18 / GND |
| **Button 2 (Jump / Flap)** | Leg 1 / Leg 2 | GPIO 19 / GND |

---

### Step 3: Set Up Arduino IDE
1. Open the **Arduino IDE**.
2. Install the **ESP32 Board Package** (if not already installed):
   - Go to **File → Preferences** and add `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json` to **Additional Boards Manager URLs**.
   - Go to **Tools → Board → Boards Manager**, search for `esp32`, and install **esp32 by Espressif Systems**.
3. Install the required libraries via **Sketch → Include Library → Manage Libraries**:
   - **Adafruit GFX Library**
   - **Adafruit SSD1306**

---

### Step 4: Upload the Code
1. Connect your ESP32 to your PC via USB.
2. Select your board under **Tools → Board → ESP32 Arduino** (e.g., `ESP32 Dev Module`).
3. Select the correct COM port under **Tools → Port**.
4. Open the `.ino` file from this repository and click **Upload**.
   - *Tip: If the IDE gets stuck on `Connecting...`, hold the **BOOT** button on the ESP32 until the upload begins.*

---

### Step 5: Controls & Gameplay
- **Main Menu:**
  - Press **Button 1 (GPIO 18)** to toggle between **Dino Run** and
