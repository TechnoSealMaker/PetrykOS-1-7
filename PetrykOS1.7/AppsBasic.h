#ifndef APPS_BASIC_H
#define APPS_BASIC_H

#include "System.h"

void redrawCanvas() {
  for (int r = 0; r < CANVAS_RES; r++)
    for (int c = 0; c < CANVAS_RES; c++)
      tft.fillRect(CANVAS_X + c * PIXEL_SIZE, CANVAS_Y + r * PIXEL_SIZE, PIXEL_SIZE, PIXEL_SIZE, dimColor(palette[currentCanvas[r][c]]));
}

void initDrawApp() {
  tft.fillScreen(dimColor(DK_GRAY)); drawStatusBar("Paint");
  tft.drawRect(CANVAS_X - 1, CANVAS_Y - 1, CANVAS_RES * PIXEL_SIZE + 2, CANVAS_RES * PIXEL_SIZE + 2, dimColor(WHITE));
  redrawCanvas();
  for (int i = 0; i < 8; i++) {
    int px = 12 + i * 27;
    tft.fillRect(px, 248, 24, 24, dimColor(palette[i]));
    if (i == selectedColorIdx) tft.drawRect(px - 1, 247, 26, 26, dimColor(WHITE));
  }
  tft.fillRect(15, 282, 60, 28, dimColor(RED)); tft.setTextColor(dimColor(WHITE)); tft.setTextSize(1); tft.setCursor(30, 292); tft.print("CLEAR");
  tft.fillRect(85, 282, 140, 28, dimColor(GREEN)); tft.setTextColor(BLACK); tft.setCursor(110, 292); tft.print("SAVE TO GALLERY");
}

void handleDrawApp() {
  if (checkHomeButton() || !isTouched) return;
  if (touchX >= CANVAS_X && touchX < CANVAS_X + CANVAS_RES * PIXEL_SIZE && touchY >= CANVAS_Y && touchY < CANVAS_Y + CANVAS_RES * PIXEL_SIZE) {
    int c = (touchX - CANVAS_X) / PIXEL_SIZE, r = (touchY - CANVAS_Y) / PIXEL_SIZE;
    if (currentCanvas[r][c] != selectedColorIdx) {
      currentCanvas[r][c] = selectedColorIdx;
      tft.fillRect(CANVAS_X + c * PIXEL_SIZE, CANVAS_Y + r * PIXEL_SIZE, PIXEL_SIZE, PIXEL_SIZE, dimColor(palette[selectedColorIdx]));
    }
  } else if (touchY >= 245 && touchY <= 275) {
    int idx = (touchX - 12) / 27;
    if (idx >= 0 && idx < 8) {
      selectedColorIdx = idx;
      for (int i = 0; i < 8; i++) tft.drawRect(11 + i * 27, 247, 26, 26, (i == selectedColorIdx) ? dimColor(WHITE) : dimColor(DK_GRAY));
      delay(150);
    }
  } else if (touchX >= 15 && touchX <= 75 && touchY >= 282 && touchY <= 310) {
    memset(currentCanvas, 0, sizeof(currentCanvas)); redrawCanvas(); delay(200);
  } else if (touchX >= 85 && touchX <= 225 && touchY >= 282 && touchY <= 310) {
    memcpy(gallery[2], gallery[1], sizeof(currentCanvas));
    memcpy(gallery[1], gallery[0], sizeof(currentCanvas));
    memcpy(gallery[0], currentCanvas, sizeof(currentCanvas));
    EEPROM.update(0, 0x42); int addr = 1;
    for (int r = 0; r < CANVAS_RES; r++)
      for (int c = 0; c < CANVAS_RES; c++) EEPROM.update(addr++, gallery[0][r][c]);
    tft.fillRect(85, 282, 140, 28, dimColor(WHITE)); tft.setTextColor(BLACK); tft.setCursor(135, 292); tft.print("SAVED!");
    delay(500); initDrawApp();
  }
}

void drawGalleryApp() {
  tft.fillScreen(BLACK); drawStatusBar("Gallery");
  tft.setTextColor(dimColor(WHITE)); tft.setTextSize(1); tft.setCursor(75, 32);
  tft.print("Viewing Slot "); tft.print(viewingSlot + 1); tft.print(" / 3");
  tft.drawRect(CANVAS_X - 1, CANVAS_Y - 1, CANVAS_RES * PIXEL_SIZE + 2, CANVAS_RES * PIXEL_SIZE + 2, dimColor(WHITE));
  for (int r = 0; r < CANVAS_RES; r++)
    for (int c = 0; c < CANVAS_RES; c++)
      tft.fillRect(CANVAS_X + c * PIXEL_SIZE, CANVAS_Y + r * PIXEL_SIZE, PIXEL_SIZE, PIXEL_SIZE, dimColor(palette[gallery[viewingSlot][r][c]]));

  tft.fillRect(15, 246, 62, 28, dimColor(DK_GRAY)); tft.setTextColor(dimColor(WHITE)); tft.setCursor(28, 256); tft.print("< PREV");
  tft.fillRect(89, 246, 62, 28, dimColor(CYAN)); tft.setTextColor(BLACK); tft.setCursor(108, 256); tft.print("EDIT");
  tft.fillRect(163, 246, 62, 28, dimColor(DK_GRAY)); tft.setTextColor(dimColor(WHITE)); tft.setCursor(176, 256); tft.print("NEXT >");
  tft.fillRect(15, 282, 210, 28, dimColor(RED)); tft.setTextColor(dimColor(WHITE)); tft.setCursor(86, 292); tft.print("DELETE SLOT");
}

void handleGalleryApp() {
  if (checkHomeButton() || !isTouched) return;
  if (touchY >= 246 && touchY <= 274) {
    if (touchX >= 15 && touchX <= 77) { viewingSlot = (viewingSlot + 2) % 3; delay(200); drawGalleryApp(); }
    else if (touchX >= 163 && touchX <= 225) { viewingSlot = (viewingSlot + 1) % 3; delay(200); drawGalleryApp(); }
    else if (touchX >= 89 && touchX <= 151) { memcpy(currentCanvas, gallery[viewingSlot], sizeof(currentCanvas)); delay(200); currentApp = APP_DRAW; initDrawApp(); }
  } else if (touchY >= 282 && touchY <= 310 && touchX >= 15 && touchX <= 225) {
    if (viewingSlot == 0) { memcpy(gallery[0], gallery[1], sizeof(currentCanvas)); memcpy(gallery[1], gallery[2], sizeof(currentCanvas)); }
    else if (viewingSlot == 1) memcpy(gallery[1], gallery[2], sizeof(currentCanvas));
    memset(gallery[2], 0, sizeof(currentCanvas));
    int addr = 1;
    for (int r = 0; r < CANVAS_RES; r++)
      for (int c = 0; c < CANVAS_RES; c++) EEPROM.update(addr++, gallery[0][r][c]);
    tft.fillRect(15, 282, 210, 28, dimColor(WHITE)); tft.setTextColor(BLACK); tft.setCursor(95, 292); tft.print("DELETED!");
    delay(450); drawGalleryApp();
  }
}

const char* calcLabels[4][4] = {{"7","8","9","/"},{"4","5","6","*"},{"1","2","3","-"},{"C","0","=","+"}};

void updateCalcDisplay() {
  tft.fillRect(12, 32, 216, 50, dimColor(WHITE)); tft.setTextColor(BLACK); tft.setTextSize(3); tft.setCursor(20, 46); tft.print(calcCurrent);
}

void drawCalcApp() {
  tft.fillScreen(BLACK); drawStatusBar("Calculator"); updateCalcDisplay();
  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 4; c++) {
      int bx = 12 + c * 55, by = 95 + r * 54;
      tft.fillRoundRect(bx, by, 50, 48, 6, (c == 3) ? dimColor(YELLOW) : (r == 3 && c == 0) ? dimColor(RED) : dimColor(DK_GRAY));
      tft.setTextColor((c == 3) ? BLACK : dimColor(WHITE)); tft.setTextSize(2); tft.setCursor(bx + 19, by + 16); tft.print(calcLabels[r][c]);
    }
  }
}

void handleCalcApp() {
  if (checkHomeButton() || !isTouched) return;
  if (touchY >= 95 && touchY <= 310) {
    int c = (touchX - 12) / 55, r = (touchY - 95) / 54;
    if (c >= 0 && c < 4 && r >= 0 && r < 4) {
      char key = calcLabels[r][c][0];
      if (key >= '0' && key <= '9') {
        if (calcNewInput || calcCurrent == "0") { calcCurrent = String(key); calcNewInput = false; }
        else if (calcCurrent.length() < 10) calcCurrent += key;
      } else if (key == 'C') { calcCurrent = "0"; calcPrev = 0; calcOp = 0; calcNewInput = true; }
      else if (key == '=') {
        double v = calcCurrent.toDouble();
        if (calcOp == '+') calcPrev += v; else if (calcOp == '-') calcPrev -= v;
        else if (calcOp == '*') calcPrev *= v; else if (calcOp == '/') calcPrev = (v != 0) ? calcPrev / v : 0;
        calcCurrent = String(calcPrev, 2);
        if (calcCurrent.endsWith(".00")) calcCurrent.remove(calcCurrent.length() - 3);
        calcOp = 0; calcNewInput = true;
      } else { calcPrev = calcCurrent.toDouble(); calcOp = key; calcNewInput = true; }
      updateCalcDisplay(); delay(200);
    }
  }
}void drawSettingsApp() {
  tft.fillScreen(BLACK); drawStatusBar("Settings");
  tft.setTextColor(dimColor(CYAN)); tft.setTextSize(1); tft.setCursor(20, 44); tft.print("DISPLAY BRIGHTNESS");
  tft.fillRoundRect(20, 62, 200, 24, 6, dimColor(DK_GRAY));
  tft.fillRoundRect(22, 64, map(brightnessPct, 20, 100, 10, 196), 20, 5, dimColor(YELLOW));
  tft.setTextColor(dimColor(WHITE)); tft.setCursor(170, 44); tft.print(brightnessPct); tft.print("%");

  tft.fillRoundRect(15, 105, 210, 195, 10, dimColor(DK_GRAY)); tft.drawRoundRect(15, 105, 210, 195, 10, dimColor(GRAY));
  tft.setTextColor(dimColor(CYAN)); tft.setCursor(28, 118); tft.print("ABOUT DEVICE");
  tft.drawLine(25, 130, 215, 130, dimColor(GRAY));
  tft.setTextColor(dimColor(GRAY)); tft.setCursor(28, 142); tft.print("Device Name:");
  tft.setTextColor(dimColor(WHITE)); tft.setCursor(28, 155); tft.print("kapustochkaPhone2560");
  tft.setTextColor(dimColor(GRAY)); tft.setCursor(28, 178); tft.print("OS Version:");
  tft.setTextColor(dimColor(WHITE)); tft.setCursor(28, 191); tft.print("PetrykOS 1.6 (Mega 2560)");
  tft.setTextColor(dimColor(GRAY)); tft.setCursor(28, 214); tft.print("Battery Health:");
  tft.setTextColor(dimColor(GREEN)); tft.setCursor(28, 227); tft.print("98% - Peak Performance");
  tft.setTextColor(dimColor(GRAY)); tft.setCursor(28, 250); tft.print("UART1 Port:");
  tft.setTextColor(dimColor(WHITE)); tft.setCursor(28, 263); tft.print("Pins 18/19 @ "); tft.print(termBaud); tft.print(" baud");
}

void handleSettingsApp() {
  if (checkHomeButton() || !isTouched) return;
  if (touchY >= 52 && touchY <= 95 && touchX >= 15 && touchX <= 225) {
    int newB = map(constrain(touchX, 20, 220), 20, 220, 20, 100);
    if (abs(newB - brightnessPct) >= 3) { brightnessPct = newB; drawSettingsApp(); delay(40); }
  }
}

const char* termKeys[4][10] = {
  {"1","2","3","4","5","6","7","8","9","0"},
  {"Q","W","E","R","T","Y","U","I","O","P"},
  {"A","S","D","F","G","H","J","K","L","<"},
  {"Z","X","C","V","B","N","M"," ","SEND",""}
};

void drawTermScreen() {
  tft.fillRect(4, 28, 232, 134, BLACK); tft.drawRect(4, 28, 232, 134, dimColor(GREEN));
  tft.setTextSize(1);
  for (int i = 0; i < TERM_LINES; i++) {
    tft.setTextColor(termLog[i].startsWith(">") ? dimColor(CYAN) : dimColor(GREEN));
    tft.setCursor(9, 33 + i * 12); tft.print(termLog[i]);
  }
  tft.fillRect(6, 144, 228, 16, dimColor(DK_GRAY));
  tft.setTextColor(dimColor(WHITE)); tft.setCursor(9, 148); tft.print("$ "); tft.print(termInput); tft.print("_");
}

void termPrint(String msg) {
  for (int i = 0; i < TERM_LINES - 1; i++) termLog[i] = termLog[i + 1];
  termLog[TERM_LINES - 1] = msg.substring(0, 36);
  if (currentApp == APP_TERM) drawTermScreen();
}

void initTermApp() {
  tft.fillScreen(BLACK); drawStatusBar("Terminal"); drawTermScreen();
  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 10; c++) {
      if (r == 3 && c == 9) continue;
      int kx = 3 + c * 23, ky = 168 + r * 37, kw = (r == 3 && c == 8) ? 45 : 21;
      tft.fillRoundRect(kx, ky, kw, 34, 4, (r == 3 && c == 8) ? dimColor(GREEN) : (r == 2 && c == 9) ? dimColor(RED) : dimColor(DK_GRAY));
      tft.setTextColor((r == 3 && c == 8) ? BLACK : dimColor(WHITE)); tft.setTextSize(1);
      tft.setCursor(kx + (kw > 25 ? 10 : 7), ky + 13); tft.print(termKeys[r][c]);
    }
  }
}

void executeTermCommand(String cmd) {
  cmd.trim(); if (cmd.length() == 0) return;
  termPrint("> " + cmd); Serial1.println(cmd);
  if (cmd == "HELP") { termPrint("CMDS: INFO, PIN22, PIN23,"); termPrint("A8, BAUD, CLEAR"); }
  else if (cmd == "INFO") { termPrint("kapustochkaPhone2560"); termPrint("Uptime: " + String(millis() / 1000) + "s"); }
  else if (cmd == "PIN22") { pin22State = !pin22State; digitalWrite(22, pin22State); termPrint(String("Pin 22 -> ") + (pin22State ? "HIGH" : "LOW")); }
  else if (cmd == "PIN23") { pin23State = !pin23State; digitalWrite(23, pin23State); termPrint(String("Pin 23 -> ") + (pin23State ? "HIGH" : "LOW")); }
  else if (cmd == "A8") { termPrint("Analog A8: " + String(analogRead(A8) * (5.0 / 1023.0), 2) + "V"); }
  else if (cmd == "BAUD") { termBaud = (termBaud == 9600) ? 115200 : 9600; Serial1.end(); Serial1.begin(termBaud); termPrint("UART1 Baud: " + String(termBaud)); }
  else if (cmd == "CLEAR") { for (int i = 0; i < TERM_LINES; i++) termLog[i] = ""; drawTermScreen(); }
  else termPrint("Sent to TX1 (" + String(termBaud) + ")");
}

void handleTermApp() {
  if (Serial1.available()) {
    String inc = Serial1.readStringUntil('\n'); inc.trim();
    if (inc.length() > 0) termPrint("RX: " + inc);
  }
  if (checkHomeButton() || !isTouched) return;
  if (touchY >= 168 && touchY <= 316) {
    int r = (touchY - 168) / 37, c = (touchX - 3) / 23;
    if (r >= 0 && r < 4 && c >= 0 && c < 10) {
      if (r == 3 && c >= 8) { String run = termInput; termInput = ""; executeTermCommand(run); drawTermScreen(); }
      else if (r == 2 && c == 9) { if (termInput.length() > 0) termInput.remove(termInput.length() - 1); drawTermScreen(); }
      else if (termInput.length() < 24) { termInput += termKeys[r][c]; drawTermScreen(); }
      delay(160);
    }
  }
}

#endif
