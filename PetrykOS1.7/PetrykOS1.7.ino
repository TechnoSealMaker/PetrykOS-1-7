#include "System.h"
#include "HomeAndControl.h"
#include "AppsBasic.h"
#include "AppChess.h"
#include "AppPet.h"
#include "AppMorse.h"

void setup() {
  uint16_t ID = tft.readID();
  if (ID == 0xD3D3) ID = 0x9486;
  tft.begin(ID);
  tft.setRotation(0);

  Serial1.begin(termBaud);
  pinMode(22, OUTPUT);
  pinMode(23, OUTPUT);

  termLog[0] = "PetrykOS 1.7 Shell Ready";
  termLog[1] = "UART1: Pins 18(TX) 19(RX)";
  termLog[2] = "Type HELP for commands";

  if (EEPROM.read(0) == 0x42) {
    int addr = 1;
    for (int r = 0; r < CANVAS_RES; r++)
      for (int c = 0; c < CANVAS_RES; c++) gallery[0][r][c] = EEPROM.read(addr++);
  }

  loadPetStats();
  drawLockScreen();
}

void loop() {
  readTouch();
  switch (currentApp) {
    case LOCKSCREEN:     handleLockScreen(); break;
    case HOME:           handleHome(); break;
    case APP_DRAW:       handleDrawApp(); break;
    case APP_GALLERY:    handleGalleryApp(); break;
    case APP_CALC:       handleCalcApp(); break;
    case APP_CHESS:      handleChessApp(); break;
    case APP_SETTINGS:   handleSettingsApp(); break;
    case APP_TERM:       handleTermApp(); break;
    case APP_PET:        handlePetApp(); break;
    case APP_MORSE:      handleMorseApp(); break;
    case CONTROL_CENTER: handleControlCenter(); break;
    case TORCH_MODE:     handleTorchMode(); break;
  }
}
