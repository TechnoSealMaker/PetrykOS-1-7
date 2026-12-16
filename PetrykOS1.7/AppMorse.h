#ifndef APP_MORSE_H
#define APP_MORSE_H

#include "System.h"

String morseCurrentCode = "";
String morseDecodedText = "";
bool morseKeyDown = false;
unsigned long morsePressStart = 0;
unsigned long morseReleaseTime = 0;
bool morseWordSpaceAdded = true;

const char* morseTable[36] = {
  ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..",     // A-I
  ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.",    // J-R
  "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--..",           // S-Z
  "-----", ".----", "..---", "...--", "....-",                        // 0-4
  ".....", "-....", "--...", "---..", "----."                         // 5-9
};

char decodeMorseSymbol(String code) {
  for (int i = 0; i < 26; i++) {
    if (code == morseTable[i]) return (char)('A' + i);
  }
  for (int i = 0; i < 10; i++) {
    if (code == morseTable[26 + i]) return (char)('0' + i);
  }
  return '?';
}

void drawMorseDisplay() {
  // Decoded Message Box
  tft.fillRoundRect(14, 34, 212, 64, 8, dimColor(DK_GRAY));
  tft.drawRoundRect(14, 34, 212, 64, 8, dimColor(CYAN));
  tft.setTextColor(dimColor(GRAY));
  tft.setTextSize(1);
  tft.setCursor(22, 40);
  tft.print("DECODED MESSAGE:");

  tft.setTextColor(dimColor(WHITE));
  tft.setTextSize(2);
  tft.setCursor(22, 56);
  String visibleText = morseDecodedText;
  if (visibleText.length() > 15) {
    visibleText = visibleText.substring(visibleText.length() - 15);
  }
  tft.print(visibleText);
  tft.print("_");

  // Live Dot/Dash Buffer Box
  tft.fillRoundRect(14, 106, 212, 34, 6, BLACK);
  tft.drawRoundRect(14, 106, 212, 34, 6, dimColor(YELLOW));
  tft.setTextColor(dimColor(YELLOW));
  tft.setTextSize(2);
  tft.setCursor(24, 116);
  tft.print("CODE: ");
  tft.print(morseCurrentCode);
}

void drawMorseKey(bool pressed) {
  uint16_t keyCol = pressed ? dimColor(WHITE) : dimColor(YELLOW);
  uint16_t rimCol = pressed ? dimColor(CYAN) : dimColor(0xFD20); // Gold/Orange rim

  tft.fillRoundRect(35, 152, 170, 86, 16, rimCol);
  tft.fillRoundRect(41, 158, 158, 74, 12, keyCol);

  tft.setTextColor(BLACK);
  tft.setTextSize(2);
  tft.setCursor(66, 180);
  tft.print(pressed ? "SIGNAL!" : "TAP KEY");

  tft.setTextSize(1);
  tft.setCursor(55, 206);
  tft.print("SHORT = .   HOLD = -");
}

void drawMorseApp() {
  tft.fillScreen(BLACK);
  drawStatusBar("Morse");
  drawMorseDisplay();
  drawMorseKey(false);

  // Action Buttons: SPACE & CLEAR
  tft.fillRoundRect(15, 248, 100, 32, 6, dimColor(BLUE));
  tft.setTextColor(dimColor(WHITE));
  tft.setTextSize(1);
  tft.setCursor(48, 260);
  tft.print("SPACE");

  tft.fillRoundRect(125, 248, 100, 32, 6, dimColor(RED));
  tft.setTextColor(dimColor(WHITE));
  tft.setCursor(160, 260);
  tft.print("CLEAR");

  // Mini Cheat Sheet Footer
  tft.setTextColor(dimColor(GRAY));
  tft.setCursor(18, 292);
  tft.print("SOS: ...---...  HI: .... ..");
  tft.setCursor(18, 304);
  tft.print("OK:  -----.-    YES: -.-- . ...");
}

void handleMorseApp() {
  if (checkHomeButton()) {
    digitalWrite(22, LOW);
    return;
  }

  unsigned long now = millis();

  // Check if finger is pressing the Telegraph Key
  bool pressingKey = isTouched && (touchX >= 35 && touchX <= 205 && touchY >= 152 && touchY <= 238);

  if (pressingKey && !morseKeyDown) {
    // Key just pressed down
    morseKeyDown = true;
    morsePressStart = now;
    digitalWrite(22, HIGH); // Pulse Pin 22 LED/Buzzer if connected
    drawMorseKey(true);
  } 
  else if (!pressingKey && morseKeyDown && (now - lastTouchTime > 35)) {
    // Key just released
    morseKeyDown = false;
    morseReleaseTime = now;
    digitalWrite(22, LOW);
    drawMorseKey(false);

    unsigned long duration = now - morsePressStart;
    if (morseCurrentCode.length() < 6) {
      morseCurrentCode += (duration < 240) ? "." : "-";
      drawMorseDisplay();
    }
  }

  // Auto-decode current symbol after 750ms pause
  if (!morseKeyDown && morseCurrentCode.length() > 0 && (now - morseReleaseTime > 750)) {
    char decoded = decodeMorseSymbol(morseCurrentCode);
    morseDecodedText += decoded;
    morseCurrentCode = "";
    morseWordSpaceAdded = false;
    drawMorseDisplay();
  }

  // Auto-insert word space after 1800ms pause
  if (!morseKeyDown && morseCurrentCode.length() == 0 && !morseWordSpaceAdded && morseDecodedText.length() > 0 && (now - morseReleaseTime > 1800)) {
    morseDecodedText += " ";
    morseWordSpaceAdded = true;
    drawMorseDisplay();
  }

  // Handle SPACE & CLEAR buttons
  if (isTouched && !morseKeyDown && touchY >= 248 && touchY <= 280) {
    if (touchX >= 15 && touchX <= 115) {
      morseDecodedText += " ";
      morseWordSpaceAdded = true;
      drawMorseDisplay();
      delay(200);
    } else if (touchX >= 125 && touchX <= 225) {
      morseCurrentCode = "";
      morseDecodedText = "";
      morseWordSpaceAdded = true;
      drawMorseDisplay();
      delay(200);
    }
  }
}

#endif
