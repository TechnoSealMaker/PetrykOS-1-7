#ifndef HOME_AND_CONTROL_H
#define HOME_AND_CONTROL_H

#include "System.h"

int homePage = 0;
int swipeStartX = -1;
int swipeLastX = -1;
bool isSwipingHome = false;

void drawControlCenter() {
  tft.fillScreen(BLACK);
  drawStatusBar("Control");

  tft.fillRoundRect(12, 34, 216, 232, 14, dimColor(DK_GRAY));
  tft.drawRoundRect(12, 34, 216, 232, 14, dimColor(GRAY));

  tft.fillRoundRect(24, 48, 90, 74, 10, wifiEnabled ? dimColor(CYAN) : dimColor(GRAY));
  tft.fillRect(58, 78, 3, 5, BLACK); tft.fillRect(63, 74, 3, 9, BLACK);
  tft.fillRect(68, 70, 3, 13, BLACK); tft.fillRect(73, 66, 3, 17, BLACK);
  tft.setTextColor(BLACK); tft.setTextSize(1); tft.setCursor(42, 106);
  tft.print(wifiEnabled ? "WI-FI: ON" : "WI-FI: OFF");

  tft.fillRoundRect(126, 48, 90, 74, 10, dimColor(YELLOW));
  tft.fillCircle(171, 74, 9, BLACK); tft.fillRect(167, 83, 8, 8, BLACK);
  tft.setTextColor(BLACK); tft.setCursor(154, 106); tft.print("TORCH");

  tft.setTextColor(dimColor(WHITE)); tft.setCursor(26, 138);
  tft.print("BRIGHTNESS: "); tft.print(brightnessPct); tft.print("%");

  tft.fillRoundRect(24, 154, 192, 26, 6, BLACK);
  tft.fillRoundRect(26, 156, map(brightnessPct, 20, 100, 10, 188), 22, 5, dimColor(YELLOW));

  tft.setTextColor(dimColor(GRAY)); tft.setCursor(26, 196); tft.print("kapustochkaPhone2560");
  tft.setTextColor(dimColor(GREEN)); tft.setCursor(26, 210); tft.print("Battery: 98% (Optimal)");

  tft.fillRoundRect(24, 228, 192, 28, 8, dimColor(RED));
  tft.setTextColor(dimColor(WHITE)); tft.setCursor(105, 238); tft.print("CLOSE");
}

void handleControlCenter() {
  if (!isTouched) return;
  if (touchX >= 24 && touchX <= 114 && touchY >= 48 && touchY <= 122) {
    wifiEnabled = !wifiEnabled; delay(200); drawControlCenter();
  } else if (touchX >= 126 && touchX <= 216 && touchY >= 48 && touchY <= 122) {
    delay(200); currentApp = TORCH_MODE; tft.fillScreen(WHITE);
    tft.setTextColor(GRAY); tft.setTextSize(1); tft.setCursor(55, 300);
    tft.print("TAP ANYWHERE TO EXIT");
  } else if (touchX >= 20 && touchX <= 220 && touchY >= 148 && touchY <= 186) {
    int newB = map(constrain(touchX, 24, 216), 24, 216, 20, 100);
    if (abs(newB - brightnessPct) >= 3) { brightnessPct = newB; drawControlCenter(); delay(40); }
  } else if (touchX >= 24 && touchX <= 216 && touchY >= 228 && touchY <= 258) {
    delay(180); returnToPreviousApp();
  }
}

void handleTorchMode() {
  if (isTouched) { delay(200); currentApp = CONTROL_CENTER; drawControlCenter(); }
}

void drawSliderKnob(int x) {
  tft.fillCircle(x + 18, 272, 18, dimColor(WHITE));
  tft.setTextColor(BLACK); tft.setTextSize(2); tft.setCursor(x + 13, 265); tft.print(">");
}

void drawLockScreen() {
  tft.fillScreen(BLACK);
  drawSystemIcons(236);
  tft.setTextColor(dimColor(WHITE)); tft.setTextSize(3); tft.setCursor(38, 95); tft.print("PetrykOS");
  tft.setTextColor(dimColor(CYAN)); tft.setTextSize(2); tft.setCursor(95, 130); tft.print("v1.7");

  tft.fillRoundRect(20, 250, 200, 44, 22, dimColor(DK_GRAY));
  tft.drawRoundRect(20, 250, 200, 44, 22, dimColor(WHITE));
  tft.setTextColor(dimColor(WHITE)); tft.setTextSize(1); tft.setCursor(85, 268);
  tft.print("SWIPE TO UNLOCK >");
  sliderX = 25; drawSliderKnob(sliderX);
}

void handleLockScreen() {
  if (checkControlCenterTrigger()) return;
  if (isTouched && touchY > 220) {
    int newX = constrain(touchX - 18, 25, 178);
    if (abs(newX - sliderX) > 3) {
      tft.fillRoundRect(22, 252, 196, 40, 20, dimColor(DK_GRAY));
      tft.setTextColor(dimColor(WHITE)); tft.setTextSize(1); tft.setCursor(85, 268);
      tft.print("SWIPE TO UNLOCK >");
      sliderX = newX; drawSliderKnob(sliderX);
    }
    if (sliderX >= 165) { delay(150); currentApp = HOME; drawHome(); }
  } else if (!isTouched && sliderX > 25 && (millis() - lastTouchTime > 150)) {
    drawLockScreen();
  }
}

void drawHome() {
  tft.fillScreen(BLACK);
  drawStatusBar(homePage == 0 ? "Home 1/2" : "Home 2/2");

  if (homePage == 0) {
    // 1. DRAW
    tft.fillRoundRect(25, 38, 85, 84, 12, dimColor(CYAN));
    tft.fillTriangle(52, 82, 62, 72, 50, 88, dimColor(RED));
    tft.fillRect(62, 68, 6, 6, dimColor(YELLOW));
    tft.drawLine(67, 68, 82, 53, BLACK); tft.drawLine(68, 69, 83, 54, BLACK);
    tft.setTextColor(BLACK); tft.setTextSize(1); tft.setCursor(55, 108); tft.print("DRAW");

    // 2. GALLERY
    tft.fillRoundRect(130, 38, 85, 84, 12, dimColor(MAGENTA));
    tft.fillRect(150, 50, 45, 34, dimColor(WHITE)); tft.fillRect(153, 53, 39, 28, dimColor(BLUE));
    tft.fillCircle(182, 60, 4, dimColor(YELLOW));
    tft.fillTriangle(154, 80, 174, 80, 164, 65, dimColor(GREEN));
    tft.fillTriangle(168, 80, 191, 80, 180, 68, dimColor(GREEN));
    tft.setTextColor(dimColor(WHITE)); tft.setCursor(152, 108); tft.print("GALLERY");

    // 3. CALC
    tft.fillRoundRect(25, 134, 85, 84, 12, dimColor(YELLOW));
    tft.fillRoundRect(48, 144, 38, 44, 4, dimColor(DK_GRAY)); tft.fillRect(52, 148, 30, 9, dimColor(WHITE));
    for (int r = 0; r < 2; r++)
      for (int c = 0; c < 3; c++) tft.fillRect(53 + c * 10, 162 + r * 9, 7, 6, dimColor(CYAN));
    tft.setTextColor(BLACK); tft.setCursor(55, 204); tft.print("CALC");

    // 4. CHESS
    tft.fillRoundRect(130, 134, 85, 84, 12, dimColor(GREEN));
    tft.fillCircle(172, 153, 7, dimColor(WHITE)); tft.drawCircle(172, 153, 7, BLACK);
    tft.fillTriangle(160, 182, 184, 182, 172, 159, dimColor(WHITE));
    tft.drawTriangle(160, 182, 184, 182, 172, 159, BLACK);
    tft.fillRect(157, 182, 30, 5, dimColor(WHITE));
    tft.setTextColor(BLACK); tft.setCursor(158, 204); tft.print("CHESS");
  } 
  else {
    // 5. TERMINAL
    tft.fillRoundRect(25, 38, 85, 84, 12, dimColor(BLUE));
    tft.fillRect(42, 52, 50, 36, BLACK); tft.drawRect(42, 52, 50, 36, dimColor(CYAN));
    tft.setTextColor(dimColor(GREEN)); tft.setTextSize(1); tft.setCursor(47, 60); tft.print(">_");
    tft.setTextColor(dimColor(WHITE)); tft.setCursor(44, 108); tft.print("TERMINAL");

    // 6. PETRYK VIRTUAL PET
    tft.fillRoundRect(130, 38, 85, 84, 12, dimColor(CYAN));
    tft.fillCircle(162, 56, 5, dimColor(BLUE)); tft.fillCircle(182, 56, 5, dimColor(BLUE));
    tft.fillRoundRect(152, 56, 40, 32, 12, dimColor(WHITE));
    tft.fillCircle(164, 68, 3, BLACK); tft.fillCircle(180, 68, 3, BLACK);
    tft.drawLine(168, 78, 176, 78, BLACK);
    tft.setTextColor(BLACK); tft.setCursor(154, 108); tft.print("PETRYK");

    // 7. SETTINGS
    tft.fillRoundRect(25, 134, 85, 84, 12, dimColor(GRAY));
    tft.fillCircle(67, 166, 13, dimColor(WHITE)); tft.fillRect(65, 148, 4, 36, dimColor(WHITE));
    tft.fillRect(49, 164, 36, 4, dimColor(WHITE)); tft.fillCircle(67, 166, 6, dimColor(GRAY));
    tft.setTextColor(BLACK); tft.setCursor(44, 204); tft.print("SETTINGS");

    // 8. MORSE TELEGRAPH
    tft.fillRoundRect(130, 134, 85, 84, 12, dimColor(0xFD20));
    tft.fillCircle(172, 166, 12, dimColor(YELLOW));
    tft.drawCircle(172, 166, 12, BLACK);
    tft.fillRect(156, 178, 32, 6, BLACK);
    tft.setTextColor(BLACK); tft.setTextSize(1); tft.setCursor(158, 204); tft.print("MORSE");
  }

  // Page Dots & Swipe Arrows
  tft.setTextColor(dimColor(GRAY)); tft.setTextSize(1);
  tft.setCursor(82, 232); tft.print("<");
  tft.setCursor(152, 232); tft.print(">");

  tft.fillCircle(110, 235, 4, homePage == 0 ? dimColor(WHITE) : dimColor(DK_GRAY));
  tft.fillCircle(130, 235, 4, homePage == 1 ? dimColor(WHITE) : dimColor(DK_GRAY));

  // Permanent Dock / Lock Bar
  tft.fillRoundRect(25, 252, 190, 48, 12, dimColor(DK_GRAY));
  tft.drawRoundRect(25, 252, 190, 48, 12, dimColor(GRAY));
  tft.drawRect(82, 270, 14, 12, dimColor(WHITE));
  tft.drawCircle(89, 268, 4, dimColor(WHITE));
  tft.setTextColor(dimColor(WHITE)); tft.setTextSize(1);
  tft.setCursor(104, 273); tft.print("LOCK PHONE");
}

void launchHomeTap(int tx, int ty) {
  if (tx >= 25 && tx <= 215 && ty >= 252 && ty <= 300) {
    currentApp = LOCKSCREEN; drawLockScreen(); return;
  }

  if (ty >= 222 && ty <= 248) {
    if (tx < 120 && homePage > 0) { homePage--; drawHome(); return; }
    if (tx >= 120 && homePage < 1) { homePage++; drawHome(); return; }
  }

  if (homePage == 0) {
    if (tx >= 25 && tx <= 110 && ty >= 38 && ty <= 122) { currentApp = APP_DRAW; initDrawApp(); }
    else if (tx >= 130 && tx <= 215 && ty >= 38 && ty <= 122) { currentApp = APP_GALLERY; drawGalleryApp(); }
    else if (tx >= 25 && tx <= 110 && ty >= 134 && ty <= 218) { currentApp = APP_CALC; drawCalcApp(); }
    else if (tx >= 130 && tx <= 215 && ty >= 134 && ty <= 218) { currentApp = APP_CHESS; initChess(); }
  } else {
    if (tx >= 25 && tx <= 110 && ty >= 38 && ty <= 122) { currentApp = APP_TERM; initTermApp(); }
    else if (tx >= 130 && tx <= 215 && ty >= 38 && ty <= 122) { currentApp = APP_PET; drawPetApp(); }
    else if (tx >= 25 && tx <= 110 && ty >= 134 && ty <= 218) { currentApp = APP_SETTINGS; drawSettingsApp(); }
    else if (tx >= 130 && tx <= 215 && ty >= 134 && ty <= 218) { currentApp = APP_MORSE; drawMorseApp(); }
  }
}

void handleHome() {
  if (checkControlCenterTrigger()) {
    isSwipingHome = false;
    return;
  }

  if (isTouched) {
    if (!isSwipingHome && touchY > 28) {
      isSwipingHome = true;
      swipeStartX = touchX;
      swipeLastX = touchX;
    } else if (isSwipingHome) {
      swipeLastX = touchX;
    }
  } 
  else if (isSwipingHome && (millis() - lastTouchTime > 60)) {
    int deltaX = swipeLastX - swipeStartX;
    isSwipingHome = false;

    if (deltaX < -45 && homePage < 1) {
      homePage++;
      drawHome();
    } else if (deltaX > 45 && homePage > 0) {
      homePage--;
      drawHome();
    } else if (abs(deltaX) <= 20) {
      launchHomeTap(swipeStartX, touchY);
    }
  }
}

#endif
