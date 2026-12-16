#ifndef APP_PET_H
#define APP_PET_H

#include "System.h"

uint8_t petHunger = 80;
uint8_t petHappy  = 80;
uint8_t petEnergy = 90;
bool petSleeping  = false;
unsigned long lastPetDecay = 0;
unsigned long lastPetBlink = 0;
bool petEyesClosed = false;

void savePetStats() {
  EEPROM.update(1030, 0x77);
  EEPROM.update(1031, petHunger);
  EEPROM.update(1032, petHappy);
  EEPROM.update(1033, petEnergy);
}

void loadPetStats() {
  if (EEPROM.read(1030) == 0x77) {
    petHunger = constrain(EEPROM.read(1031), 0, 100);
    petHappy  = constrain(EEPROM.read(1032), 0, 100);
    petEnergy = constrain(EEPROM.read(1033), 0, 100);
  }
}

void drawPetAvatar(int bounceY, bool eating, bool playing) {
  uint16_t bgCol = petSleeping ? dimColor(DK_GRAY) : dimColor(BLUE);
  tft.fillRoundRect(25, 32, 190, 130, 14, bgCol);
  tft.drawRoundRect(25, 32, 190, 130, 14, dimColor(CYAN));

  int cx = 120;
  int cy = 102 + bounceY;

  // Petryk's Body (Cute Cyan Blob with Little Ears & Feet)
  tft.fillCircle(cx - 18, cy - 28, 8, dimColor(CYAN));
  tft.fillCircle(cx + 18, cy - 28, 8, dimColor(CYAN));
  tft.fillRoundRect(cx - 32, cy - 26, 64, 52, 22, dimColor(CYAN));
  tft.fillRoundRect(cx - 24, cy + 22, 16, 8, 4, dimColor(YELLOW));
  tft.fillRoundRect(cx + 8,  cy + 22, 16, 8, 4, dimColor(YELLOW));

  // Eyes
  if (petSleeping || petEyesClosed) {
    tft.drawLine(cx - 18, cy - 6, cx - 8, cy - 6, BLACK);
    tft.drawLine(cx + 8,  cy - 6, cx + 18, cy - 6, BLACK);
  } else {
    tft.fillCircle(cx - 13, cy - 7, 5, BLACK);
    tft.fillCircle(cx + 13, cy - 7, 5, BLACK);
    tft.fillCircle(cx - 14, cy - 9, 2, dimColor(WHITE));
    tft.fillCircle(cx + 12, cy - 9, 2, dimColor(WHITE));
  }

  // Cheeks & Mouth
  tft.fillCircle(cx - 21, cy + 3, 4, dimColor(MAGENTA));
  tft.fillCircle(cx + 21, cy + 3, 4, dimColor(MAGENTA));

  if (eating) {
    tft.fillCircle(cx, cy + 8, 6, dimColor(RED));
    // Draw a tasty dumpling (varenyk) next to him
    tft.fillCircle(cx + 46, cy + 5, 11, dimColor(WHITE));
    tft.drawCircle(cx + 46, cy + 5, 11, dimColor(YELLOW));
  } else if (petHunger < 30 || petHappy < 30) {
    tft.drawLine(cx - 8, cy + 12, cx + 8, cy + 12, BLACK); // Sad/hungry flat mouth
  } else {
    tft.drawLine(cx - 8, cy + 7, cx, cy + 13, BLACK);      // Happy smile
    tft.drawLine(cx, cy + 13, cx + 8, cy + 7, BLACK);
  }

  if (playing) {
    tft.fillCircle(cx - 48, cy - 18, 9, dimColor(RED));
    tft.fillCircle(cx - 50, cy - 20, 3, dimColor(WHITE));
  }

  if (petSleeping) {
    tft.setTextColor(dimColor(YELLOW));
    tft.setTextSize(2);
    tft.setCursor(162, 46);
    tft.print("Zzz");
  }
}

void drawStatBar(int y, const char* label, uint8_t val, uint16_t col) {
  tft.setTextColor(dimColor(WHITE));
  tft.setTextSize(1);
  tft.setCursor(20, y + 3);
  tft.print(label);

  tft.fillRoundRect(75, y, 145, 14, 4, dimColor(DK_GRAY));
  int w = map(constrain(val, 0, 100), 0, 100, 4, 141);
  tft.fillRoundRect(77, y + 2, w, 10, 3, dimColor(col));
}

void drawPetStats() {
  drawStatBar(172, "HUNGER", petHunger, (petHunger < 30) ? RED : GREEN);
  drawStatBar(192, "HAPPY ", petHappy,  (petHappy  < 30) ? RED : CYAN);
  drawStatBar(212, "ENERGY", petEnergy, (petEnergy < 30) ? RED : YELLOW);
}

void drawPetApp() {
  tft.fillScreen(BLACK);
  drawStatusBar("Petryk");
  drawPetAvatar(0, false, false);
  drawPetStats();

  // Action Buttons: FEED | PLAY | SLEEP
  tft.fillRoundRect(15, 242, 64, 48, 8, dimColor(GREEN));
  tft.setTextColor(BLACK); tft.setTextSize(1);
  tft.setCursor(35, 262); tft.print("FEED");

  tft.fillRoundRect(88, 242, 64, 48, 8, dimColor(YELLOW));
  tft.setTextColor(BLACK);
  tft.setCursor(108, 262); tft.print("PLAY");

  tft.fillRoundRect(161, 242, 64, 48, 8, petSleeping ? dimColor(CYAN) : dimColor(MAGENTA));
  tft.setTextColor(petSleeping ? BLACK : dimColor(WHITE));
  tft.setCursor(178, 262); tft.print(petSleeping ? "WAKE" : "SLEEP");
}

void handlePetApp() {
  // Periodic stat decay & idle blink animation
  if (millis() - lastPetDecay > 15000) {
    lastPetDecay = millis();
    if (petSleeping) {
      petEnergy = min(100, petEnergy + 8);
      if (petHunger > 0) petHunger--;
    } else {
      if (petHunger > 0) petHunger -= 2;
      if (petHappy > 0)  petHappy -= 2;
      if (petEnergy > 0) petEnergy -= 1;
    }
    savePetStats();
    drawPetStats();
  }

  if (!petSleeping && millis() - lastPetBlink > 3200) {
    lastPetBlink = millis();
    petEyesClosed = true;
    drawPetAvatar(0, false, false);
    delay(120);
    petEyesClosed = false;
    drawPetAvatar(0, false, false);
  }

  if (checkHomeButton() || !isTouched) return;

  if (touchY >= 242 && touchY <= 290) {
    // 1. FEED
    if (touchX >= 15 && touchX <= 79) {
      petSleeping = false;
      petHunger = min(100, petHunger + 20);
      savePetStats();
      drawPetAvatar(-4, true, false);
      drawPetStats();
      delay(400);
      drawPetApp();
    }
    // 2. PLAY
    else if (touchX >= 88 && touchX <= 152) {
      if (petEnergy >= 10) {
        petSleeping = false;
        petHappy = min(100, petHappy + 18);
        petEnergy -= 10;
        savePetStats();
        drawPetAvatar(-8, false, true);
        drawPetStats();
        delay(400);
        drawPetApp();
      }
    }
    // 3. SLEEP / WAKE
    else if (touchX >= 161 && touchX <= 225) {
      petSleeping = !petSleeping;
      delay(200);
      drawPetApp();
    }
  }
}

#endif
