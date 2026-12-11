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
