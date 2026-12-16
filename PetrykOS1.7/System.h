#ifndef SYSTEM_H
#define SYSTEM_H

#include <Adafruit_GFX.h>
#include <MCUFRIEND_kbv.h>
#include <TouchScreen.h>
#include <EEPROM.h>

MCUFRIEND_kbv tft;

#define XP 6
#define YP A1
#define XM A2
#define YM 7

#define TS_LEFT 190
#define TS_RT   860
#define TS_TOP  925
#define TS_BOT  180

TouchScreen ts = TouchScreen(XP, YP, XM, YM, 300);

#define MINPRESSURE 50
#define MAXPRESSURE 1000

#define BLACK       0x0000
#define BLUE        0x001F
#define RED         0xF800
#define GREEN       0x07E0
#define CYAN        0x07FF
#define MAGENTA     0xF81F
#define YELLOW      0xFFE0
#define WHITE       0xFFFF
#define GRAY        0x8410
#define DK_GRAY     0x3186
#define BOARD_LIGHT 0xE71C
#define BOARD_DARK  0x6B4D

enum AppState {
  LOCKSCREEN, HOME, APP_DRAW, APP_GALLERY,
  APP_CALC, APP_CHESS, APP_SETTINGS, APP_TERM,
  APP_PET, APP_MORSE, CONTROL_CENTER, TORCH_MODE
};

AppState currentApp = LOCKSCREEN;
AppState previousApp = HOME;
int touchX, touchY;
bool isTouched = false;
unsigned long lastTouchTime = 0;

int brightnessPct = 100;
bool wifiEnabled = true;

#define CANVAS_RES 32
#define PIXEL_SIZE 6
#define CANVAS_X   24
#define CANVAS_Y   45
uint8_t gallery[3][CANVAS_RES][CANVAS_RES];
uint8_t currentCanvas[CANVAS_RES][CANVAS_RES];
uint8_t selectedColorIdx = 1;
const uint16_t palette[8] = {WHITE, BLACK, RED, GREEN, BLUE, YELLOW, CYAN, MAGENTA};
int viewingSlot = 0;

String calcCurrent = "0";
double calcPrev = 0;
char calcOp = 0;
bool calcNewInput = true;

#define TERM_LINES 9
String termLog[TERM_LINES];
String termInput = "";
long termBaud = 9600;
bool pin22State = false;
bool pin23State = false;

int8_t board[8][8];
bool whiteTurn = true;
int selR = -1, selC = -1;
String chessStatus = "White's Turn";
int sliderX = 25;

// Forward declarations
void drawLockScreen();
void drawHome();
void initDrawApp();
void drawGalleryApp();
void drawCalcApp();
void initChess();
void drawChessBoard();
void drawChessUI();
void drawSettingsApp();
void initTermApp();
void drawPetApp();
void drawMorseApp();
void drawControlCenter();

uint16_t dimColor(uint16_t color) {
  if (brightnessPct >= 100) return color;
  uint8_t r = ((color >> 11) & 0x1F) * brightnessPct / 100;
  uint8_t g = ((color >> 5) & 0x3F) * brightnessPct / 100;
  uint8_t b = (color & 0x1F) * brightnessPct / 100;
  return (r << 11) | (g << 5) | b;
}

void readTouch() {
  TSPoint p = ts.getPoint();
  pinMode(XP, OUTPUT); pinMode(YP, OUTPUT);
  pinMode(XM, OUTPUT); pinMode(YM, OUTPUT);

  if (p.z > MINPRESSURE && p.z < MAXPRESSURE) {
    touchX = constrain(map(p.x, TS_LEFT, TS_RT, 0, tft.width()), 0, 239);
    touchY = constrain(map(p.y, TS_TOP, TS_BOT, 0, tft.height()), 0, 319);
    isTouched = true;
    lastTouchTime = millis();
  } else {
    isTouched = false;
  }
}

void drawSystemIcons(int rightEdgeX) {
  int bx = rightEdgeX - 22;
  tft.drawRect(bx, 7, 18, 10, dimColor(WHITE));
  tft.fillRect(bx + 18, 10, 2, 4, dimColor(WHITE));
  tft.fillRect(bx + 2, 9, 12, 6, dimColor(GREEN));

  int wx = bx - 16;
  uint16_t wifiCol = wifiEnabled ? dimColor(CYAN) : dimColor(GRAY);
  tft.fillRect(wx, 14, 2, 3, wifiCol);
  tft.fillRect(wx + 3, 12, 2, 5, wifiCol);
  tft.fillRect(wx + 6, 10, 2, 7, wifiCol);
  tft.fillRect(wx + 9, 8, 2, 9, wifiCol);
  if (!wifiEnabled) tft.drawLine(wx - 1, 16, wx + 11, 7, dimColor(RED));
}

void drawStatusBar(String title) {
  tft.fillRect(0, 0, 240, 24, dimColor(DK_GRAY));
  tft.setTextColor(dimColor(WHITE));
  tft.setTextSize(1);
  tft.setCursor(8, 8);
  tft.print("PetrykOS 1.7");
  tft.setCursor(92, 8);
  tft.print(title);

  if (currentApp != HOME && currentApp != LOCKSCREEN && currentApp != CONTROL_CENTER) {
    drawSystemIcons(200);
    tft.fillRect(205, 2, 32, 20, dimColor(RED));
    tft.setCursor(212, 8);
    tft.print("HOME");
  } else {
    drawSystemIcons(236);
  }
}

void returnToPreviousApp() {
  currentApp = previousApp;
  switch (currentApp) {
    case LOCKSCREEN:   drawLockScreen(); break;
    case HOME:         drawHome(); break;
    case APP_DRAW:     initDrawApp(); break;
    case APP_GALLERY:  drawGalleryApp(); break;
    case APP_CALC:     drawCalcApp(); break;
    case APP_SETTINGS: drawSettingsApp(); break;
    case APP_TERM:     initTermApp(); break;
    case APP_PET:      drawPetApp(); break;
    case APP_MORSE:    drawMorseApp(); break;
    case APP_CHESS:
      tft.fillScreen(BLACK);
      drawStatusBar("Chess");
      drawChessBoard();
      drawChessUI();
      break;
    default:           currentApp = HOME; drawHome(); break;
  }
}

bool checkControlCenterTrigger() {
  if (!isTouched || touchY > 28) return false;
  if ((currentApp == HOME || currentApp == LOCKSCREEN) && touchX >= 185) {
    previousApp = currentApp; currentApp = CONTROL_CENTER;
    delay(180); drawControlCenter(); return true;
  } else if (currentApp != CONTROL_CENTER && currentApp != TORCH_MODE && touchX >= 150 && touchX <= 202) {
    previousApp = currentApp; currentApp = CONTROL_CENTER;
    delay(180); drawControlCenter(); return true;
  }
  return false;
}

bool checkHomeButton() {
  if (checkControlCenterTrigger()) return true;
  if (isTouched && touchX > 200 && touchY < 28) {
    delay(200); currentApp = HOME; drawHome(); return true;
  }
  return false;
}

#endif
