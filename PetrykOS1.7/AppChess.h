#ifndef APP_CHESS_H
#define APP_CHESS_H

#include "System.h"

void drawPiece(int r, int c, int8_t piece) {
  if (piece == 0) return;
  int cx = c * 30 + 15, cy = 28 + r * 30 + 15;
  bool isBlack = (piece > 10);
  uint16_t fillCol = isBlack ? BLACK : dimColor(WHITE);
  uint16_t outCol  = isBlack ? dimColor(WHITE) : BLACK;

  switch (piece % 10) {
    case 1:
      tft.fillCircle(cx, cy - 4, 5, fillCol); tft.drawCircle(cx, cy - 4, 5, outCol);
      tft.fillTriangle(cx - 7, cy + 10, cx + 7, cy + 10, cx, cy - 1, fillCol);
      tft.drawTriangle(cx - 7, cy + 10, cx + 7, cy + 10, cx, cy - 1, outCol);
      break;
    case 2:
      tft.fillRect(cx - 7, cy - 7, 14, 17, fillCol); tft.drawRect(cx - 7, cy - 7, 14, 17, outCol);
      tft.fillRect(cx - 9, cy - 10, 4, 4, fillCol); tft.fillRect(cx - 2, cy - 10, 4, 4, fillCol); tft.fillRect(cx + 5, cy - 10, 4, 4, fillCol);
      break;
    case 3:
      tft.fillTriangle(cx - 7, cy + 10, cx + 7, cy + 10, cx - 2, cy - 8, fillCol);
      tft.fillTriangle(cx - 2, cy - 8, cx + 8, cy - 2, cx, cy + 3, fillCol);
      tft.drawTriangle(cx - 7, cy + 10, cx + 7, cy + 10, cx - 2, cy - 8, outCol);
      break;
    case 4:
      tft.fillTriangle(cx - 7, cy + 10, cx + 7, cy + 10, cx, cy - 9, fillCol);
      tft.drawTriangle(cx - 7, cy + 10, cx + 7, cy + 10, cx, cy - 9, outCol);
      tft.fillCircle(cx, cy - 10, 2, fillCol);
      break;
    case 5:
      tft.fillTriangle(cx - 8, cy + 10, cx + 8, cy + 10, cx - 8, cy - 7, fillCol);
      tft.fillTriangle(cx - 8, cy + 10, cx + 8, cy + 10, cx + 8, cy - 7, fillCol);
      tft.fillTriangle(cx - 8, cy + 10, cx + 8, cy + 10, cx, cy - 10, fillCol);
      tft.drawTriangle(cx - 8, cy + 10, cx + 8, cy + 10, cx, cy - 10, outCol);
      break;
    case 6:
      tft.fillRect(cx - 7, cy - 3, 14, 13, fillCol); tft.drawRect(cx - 7, cy - 3, 14, 13, outCol);
      tft.fillRect(cx - 2, cy - 11, 4, 9, fillCol); tft.fillRect(cx - 5, cy - 8, 10, 3, fillCol);
      break;
  }
}

void drawSquare(int r, int c) {
  uint16_t sqCol = ((r + c) % 2 == 0) ? dimColor(BOARD_LIGHT) : dimColor(BOARD_DARK);
  if (r == selR && c == selC) sqCol = dimColor(YELLOW);
  tft.fillRect(c * 30, 28 + r * 30, 30, 30, sqCol);
  drawPiece(r, c, board[r][c]);
}

void drawChessBoard() {
  for (int r = 0; r < 8; r++)
    for (int c = 0; c < 8; c++) drawSquare(r, c);
}

void drawChessUI() {
  tft.fillRect(0, 272, 240, 48, dimColor(DK_GRAY));
  tft.setTextColor(dimColor(WHITE)); tft.setTextSize(2); tft.setCursor(10, 288); tft.print(chessStatus);
  tft.fillRect(175, 278, 58, 34, dimColor(RED)); tft.setTextSize(1); tft.setCursor(188, 291); tft.print("RESET");
}

void initChess() {
  int8_t setupRow[8] = {2, 3, 4, 5, 6, 4, 3, 2};
  for (int c = 0; c < 8; c++) {
    board[0][c] = setupRow[c] + 10;
    board[1][c] = 11;
    for (int r = 2; r < 6; r++) board[r][c] = 0;
    board[6][c] = 1;
    board[7][c] = setupRow[c];
  }
  whiteTurn = true; selR = -1; selC = -1; chessStatus = "White's Turn";
  tft.fillScreen(BLACK); drawStatusBar("Chess"); drawChessBoard(); drawChessUI();
}

bool isPathClear(int r1, int c1, int r2, int c2) {
  int dr = (r2 > r1) ? 1 : (r2 < r1) ? -1 : 0, dc = (c2 > c1) ? 1 : (c2 < c1) ? -1 : 0;
  int r = r1 + dr, c = c1 + dc;
  while (r != r2 || c != c2) { if (board[r][c] != 0) return false; r += dr; c += dc; }
  return true;
}

bool isPseudoLegalMove(int r1, int c1, int r2, int c2) {
  int8_t p = board[r1][c1], target = board[r2][c2];
  if (p == 0 || (r1 == r2 && c1 == c2)) return false;
  bool isBlack = (p > 10);
  if (target != 0 && ((target > 10) == isBlack)) return false;
  int dr = r2 - r1, dc = c2 - c1, adr = abs(dr), adc = abs(dc);
  switch (p % 10) {
    case 1: {
      int dir = isBlack ? 1 : -1, startRow = isBlack ? 1 : 6;
      if (dc == 0 && target == 0) return (dr == dir) || (r1 == startRow && dr == 2 * dir && board[r1 + dir][c1] == 0);
      return (adc == 1 && dr == dir && target != 0);
    }
    case 2: return (dr == 0 || dc == 0) && isPathClear(r1, c1, r2, c2);
    case 3: return (adr == 2 && adc == 1) || (adr == 1 && adc == 2);
    case 4: return (adr == adc) && isPathClear(r1, c1, r2, c2);
    case 5: return (dr == 0 || dc == 0 || adr == adc) && isPathClear(r1, c1, r2, c2);
    case 6: return adr <= 1 && adc <= 1;
  }
  return false;
}

bool isKingInCheck(bool blackKing) {
  int kr = -1, kc = -1, kingCode = blackKing ? 16 : 6;
  for (int r = 0; r < 8; r++)
    for (int c = 0; c < 8; c++) if (board[r][c] == kingCode) { kr = r; kc = c; }
  if (kr == -1) return true;
  for (int r = 0; r < 8; r++)
    for (int c = 0; c < 8; c++)
      if (board[r][c] != 0 && ((board[r][c] > 10) != blackKing) && isPseudoLegalMove(r, c, kr, kc)) return true;
  return false;
}

bool tryMakeMove(int r1, int c1, int r2, int c2) {
  if (!isPseudoLegalMove(r1, c1, r2, c2)) return false;
  int8_t saved = board[r2][c2], moving = board[r1][c1];
  board[r2][c2] = moving; board[r1][c1] = 0;
  if (isKingInCheck(!whiteTurn)) { board[r1][c1] = moving; board[r2][c2] = saved; return false; }
  if (moving == 1 && r2 == 0) board[r2][c2] = 5;
  if (moving == 11 && r2 == 7) board[r2][c2] = 15;
  return true;
}

bool hasAnyLegalMoves(bool forBlack) {
  for (int r1 = 0; r1 < 8; r1++)
    for (int c1 = 0; c1 < 8; c1++)
      if (board[r1][c1] != 0 && ((board[r1][c1] > 10) == forBlack))
        for (int r2 = 0; r2 < 8; r2++)
          for (int c2 = 0; c2 < 8; c2++)
            if (isPseudoLegalMove(r1, c1, r2, c2)) {
              int8_t saved = board[r2][c2], p = board[r1][c1];
              board[r2][c2] = p; board[r1][c1] = 0;
              bool chk = isKingInCheck(forBlack);
              board[r1][c1] = p; board[r2][c2] = saved;
              if (!chk) return true;
            }
  return false;
}

void handleChessApp() {
  if (checkHomeButton() || !isTouched) return;
  if (touchX >= 175 && touchY >= 278) { delay(200); initChess(); return; }
  if (touchY >= 28 && touchY < 268) {
    int c = touchX / 30, r = (touchY - 28) / 30;
    if (r < 0 || r > 7 || c < 0 || c > 7) return;
    int8_t clicked = board[r][c];
    bool isFriendly = (clicked != 0) && ((clicked > 10) == !whiteTurn);

    if (selR == -1) {
      if (isFriendly) { selR = r; selC = c; drawSquare(r, c); delay(180); }
    } else if (r == selR && c == selC) {
      int oR = selR, oC = selC; selR = -1; selC = -1; drawSquare(oR, oC); delay(180);
    } else if (isFriendly) {
      int oR = selR, oC = selC; selR = r; selC = c; drawSquare(oR, oC); drawSquare(r, c); delay(180);
    } else {
      int oR = selR, oC = selC;
      if (tryMakeMove(oR, oC, r, c)) {
        selR = -1; selC = -1; drawSquare(oR, oC); drawSquare(r, c);
        whiteTurn = !whiteTurn;
        bool inChk = isKingInCheck(!whiteTurn), canMv = hasAnyLegalMoves(!whiteTurn);
        chessStatus = !canMv ? (inChk ? "CHECKMATE!" : "STALEMATE!") : inChk ? (whiteTurn ? "White CHECK!" : "Black CHECK!") : (whiteTurn ? "White's Turn" : "Black's Turn");
        drawChessUI();
      }
      delay(180);
    }
  }
}

#endif
