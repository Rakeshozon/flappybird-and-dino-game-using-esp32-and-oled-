#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Active-Low Button Pins (connect other leg to GND)
#define BTN_SELECT 18  // Switch game / Return to menu
#define BTN_ACTION 19  // Jump / Flap / Start game

// --- PIXEL ART BITMAPS ---
// 16x16 T-Rex Dino
const unsigned char dinoBitmap[] PROGMEM = {
  0x00, 0xFC, 0x01, 0xFE, 0x01, 0xBE, 0x01, 0xFE,
  0x01, 0xF0, 0x01, 0xFC, 0x83, 0xE0, 0x87, 0xF8,
  0xCF, 0xE8, 0xFF, 0xE0, 0x7F, 0xC0, 0x3F, 0x80,
  0x1D, 0x80, 0x18, 0x80, 0x10, 0x80, 0x18, 0xC0
};

// 8x16 Cactus
const unsigned char cactusBitmap[] PROGMEM = {
  0x18, 0x18, 0x18, 0x98, 0x99, 0x99, 0xF9, 0x79,
  0x1F, 0x1E, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18
};

// 12x8 Flappy Bird
const unsigned char birdBitmap[] PROGMEM = {
  0x1E, 0x00, 0x3F, 0x00, 0x7D, 0x80, 0xCF, 0xE0,
  0xCF, 0xC0, 0x7F, 0x00, 0x3E, 0x00, 0x1C, 0x00
};

// Game States
enum State { MENU, DINO, FLAPPY, GAME_OVER };
State currentState = MENU;
int selectedGame = 0; // 0 = Dino, 1 = Flappy Bird
int lastPlayedGame = 0;
int score = 0;

// Button Debounce & Timing
bool lastSelectState = HIGH;
bool lastActionState = HIGH;
unsigned long lastFrameTime = 0;
const int frameDelay = 30; // ~33 FPS

// --- DINO GAME VARIABLES ---
const int groundY = 56;
const int dinoW = 16, dinoH = 16;
const int cactusW = 8, cactusH = 16;
float dinoY = groundY - dinoH;
float dinoVel = 0;
int cactusX = 128;
int dinoSpeed = 4;

// --- FLAPPY BIRD VARIABLES (EASIER TUNING) ---
const int birdW = 12, birdH = 8;
float birdY = 28;
float birdVel = 0;
int pipeX = 128;
int pipeGapY = 16;
const int pipeGapH = 32; // Wider gap for easier play
const int pipeW = 12;

void setup() {
  pinMode(BTN_SELECT, INPUT_PULLUP);
  pinMode(BTN_ACTION, INPUT_PULLUP);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    for (;;); // Try 0x3D if your OLED uses that address
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  randomSeed(analogRead(0));
}

bool isPressed(int pin, bool &lastState) {
  bool currentState = digitalRead(pin);
  bool pressed = (lastState == HIGH && currentState == LOW);
  lastState = currentState;
  return pressed;
}

void resetDino() {
  dinoY = groundY - dinoH;
  dinoVel = 0;
  cactusX = 128;
  dinoSpeed = 4;
  score = 0;
}

void resetFlappy() {
  birdY = 28;
  birdVel = 0;
  pipeX = 128;
  pipeGapY = random(8, SCREEN_HEIGHT - pipeGapH - 8);
  score = 0;
}

void loop() {
  if (millis() - lastFrameTime < frameDelay) return;
  lastFrameTime = millis();

  bool selectPressed = isPressed(BTN_SELECT, lastSelectState);
  bool actionPressed = isPressed(BTN_ACTION, lastActionState);

  display.clearDisplay();

  // ---------------- MENU ----------------
  if (currentState == MENU) {
    if (selectPressed) selectedGame = !selectedGame;

    if (actionPressed) {
      lastPlayedGame = selectedGame;
      if (selectedGame == 0) {
        resetDino();
        currentState = DINO;
      } else {
        resetFlappy();
        currentState = FLAPPY;
      }
    }

    display.setTextSize(1);
    display.setCursor(24, 6);
    display.println("SELECT A GAME");
    display.drawLine(0, 18, 128, 18, SSD1306_WHITE);

    display.setCursor(20, 28);
    display.print(selectedGame == 0 ? "> " : "  ");
    display.println("1. Dino Run");

    display.setCursor(20, 42);
    display.print(selectedGame == 1 ? "> " : "  ");
    display.println("2. Flappy Bird");
  }

  // ---------------- DINO GAME ----------------
  else if (currentState == DINO) {
    if (selectPressed) currentState = MENU;

    if (actionPressed && dinoY >= groundY - dinoH) {
      dinoVel = -8.2; // Jump height adjusted for 16px cactus
    }

    dinoY += dinoVel;
    dinoVel += 0.8; // Gravity
    if (dinoY >= groundY - dinoH) {
      dinoY = groundY - dinoH;
      dinoVel = 0;
    }

    cactusX -= dinoSpeed;
    if (cactusX < -cactusW) {
      cactusX = 128 + random(0, 35);
      score++;
      if (score % 5 == 0 && dinoSpeed < 8) dinoSpeed++;
    }

    // Forgiving hitbox (trimmed 3px off edges of Dino sprite)
    if (cactusX + 1 < 16 + dinoW - 3 && cactusX + cactusW - 1 > 16 + 3 &&
        dinoY + dinoH > groundY - cactusH + 2) {
      currentState = GAME_OVER;
    }

    // Draw Ground, Dino, Cactus, Score
    display.drawLine(0, groundY, 128, groundY, SSD1306_WHITE);
    display.drawBitmap(16, (int)dinoY, dinoBitmap, dinoW, dinoH, SSD1306_WHITE);
    display.drawBitmap(cactusX, groundY - cactusH, cactusBitmap, cactusW, cactusH, SSD1306_WHITE);
    display.setCursor(90, 2);
    display.print("S:");
    display.print(score);
  }

  // ---------------- FLAPPY BIRD ----------------
  else if (currentState == FLAPPY) {
    if (selectPressed) currentState = MENU;

    if (actionPressed) {
      birdVel = -3.2; // Gentler flap
    }

    birdY += birdVel;
    birdVel += 0.30; // Lighter gravity

    pipeX -= 2; // Slower pipes
    if (pipeX < -pipeW) {
      pipeX = 128;
      pipeGapY = random(8, SCREEN_HEIGHT - pipeGapH - 8);
      score++;
    }

    // Forgiving hitbox (trimmed 1px off edges of Bird sprite)
    bool hitWall = (birdY < -1 || birdY + birdH > SCREEN_HEIGHT + 1);
    bool hitPipeX = (pipeX < 24 + birdW - 2 && pipeX + pipeW > 24 + 2);
    bool hitPipeY = (birdY + 1 < pipeGapY || birdY + birdH - 1 > pipeGapY + pipeGapH);

    if (hitWall || (hitPipeX && hitPipeY)) {
      currentState = GAME_OVER;
    }

    // Draw Bird, Pipes with Caps, Score
    display.drawBitmap(24, (int)birdY, birdBitmap, birdW, birdH, SSD1306_WHITE);

    // Top pipe + cap
    display.fillRect(pipeX, 0, pipeW, pipeGapY, SSD1306_WHITE);
    display.fillRect(pipeX - 1, pipeGapY - 3, pipeW + 2, 3, SSD1306_WHITE);

    // Bottom pipe + cap
    display.fillRect(pipeX, pipeGapY + pipeGapH, pipeW, SCREEN_HEIGHT - (pipeGapY + pipeGapH), SSD1306_WHITE);
    display.fillRect(pipeX - 1, pipeGapY + pipeGapH, pipeW + 2, 3, SSD1306_WHITE);

    display.setCursor(90, 2);
    display.print("S:");
    display.print(score);
  }

  // ---------------- GAME OVER ----------------
  else if (currentState == GAME_OVER) {
    if (selectPressed) currentState = MENU;

    if (actionPressed) {
      if (lastPlayedGame == 0) {
        resetDino();
        currentState = DINO;
      } else {
        resetFlappy();
        currentState = FLAPPY;
      }
    }

    display.setTextSize(2);
    display.setCursor(10, 10);
    display.println("GAME OVER");
    display.setTextSize(1);
    display.setCursor(38, 32);
    display.print("Score: ");
    display.println(score);
    display.setCursor(6, 48);
    display.println("BTN1:Menu  BTN2:Retry");
  }

  display.display();
}
