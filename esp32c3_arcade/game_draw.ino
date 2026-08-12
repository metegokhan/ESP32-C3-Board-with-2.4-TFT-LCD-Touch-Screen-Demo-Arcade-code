// Serbest cizim uygulamasi: parmakla ciz, renk paleti, silgi, temizle

#define DRAW_SW_X 44
#define DRAW_SW_Y 6
#define DRAW_SW_SIZE 16
#define DRAW_SW_GAP 2
#define DRAW_SW_COUNT 8   // renk sayisi
#define DRAW_SW_PITCH (DRAW_SW_SIZE + DRAW_SW_GAP)
#define DRAW_ERASER_IDX DRAW_SW_COUNT      // 8
#define DRAW_CLEAR_IDX  (DRAW_SW_COUNT + 1) // 9

#define DRAW_BRUSH_R  2
#define DRAW_ERASER_R 8

uint16_t drawPalette[DRAW_SW_COUNT];
int drawSelectedIdx; // 0..7 renk, DRAW_ERASER_IDX = silgi
bool drawIsDrawing;
int drawLastX, drawLastY;

void drawSwatchBorder(int idx, bool selected) {
  int x = DRAW_SW_X + idx * DRAW_SW_PITCH;
  tft.drawRect(x - 2, DRAW_SW_Y - 2, DRAW_SW_SIZE + 4, DRAW_SW_SIZE + 4,
               selected ? ST77XX_WHITE : RGB(15, 15, 15));
}

void drawPaletteBar() {
  for (int i = 0; i < DRAW_SW_COUNT; i++) {
    int x = DRAW_SW_X + i * DRAW_SW_PITCH;
    tft.fillRect(x, DRAW_SW_Y, DRAW_SW_SIZE, DRAW_SW_SIZE, drawPalette[i]);
    drawSwatchBorder(i, drawSelectedIdx == i);
  }

  int ex = DRAW_SW_X + DRAW_ERASER_IDX * DRAW_SW_PITCH;
  tft.fillRect(ex, DRAW_SW_Y, DRAW_SW_SIZE, DRAW_SW_SIZE, RGB(70, 70, 70));
  tft.fillRoundRect(ex + 2, DRAW_SW_Y + 4, DRAW_SW_SIZE - 4, DRAW_SW_SIZE - 8, 2, RGB(235, 130, 160));
  tft.drawFastHLine(ex + 2, DRAW_SW_Y + 6, DRAW_SW_SIZE - 4, ST77XX_WHITE);
  drawSwatchBorder(DRAW_ERASER_IDX, drawSelectedIdx == DRAW_ERASER_IDX);

  int cx = DRAW_SW_X + DRAW_CLEAR_IDX * DRAW_SW_PITCH;
  tft.fillRect(cx, DRAW_SW_Y, DRAW_SW_SIZE, DRAW_SW_SIZE, RGB(40, 40, 40));
  tft.drawRect(cx, DRAW_SW_Y, DRAW_SW_SIZE, DRAW_SW_SIZE, RGB(90, 90, 90));
  tft.drawLine(cx + 3, DRAW_SW_Y + 3, cx + DRAW_SW_SIZE - 3, DRAW_SW_Y + DRAW_SW_SIZE - 3, ST77XX_RED);
  tft.drawLine(cx + DRAW_SW_SIZE - 3, DRAW_SW_Y + 3, cx + 3, DRAW_SW_Y + DRAW_SW_SIZE - 3, ST77XX_RED);
}

int drawSwatchIndexAt(int px, int py) {
  if (py < DRAW_SW_Y - 2 || py > DRAW_SW_Y + DRAW_SW_SIZE + 2) return -1;
  for (int i = 0; i <= DRAW_CLEAR_IDX; i++) {
    int x = DRAW_SW_X + i * DRAW_SW_PITCH;
    if (px >= x - 2 && px <= x + DRAW_SW_SIZE + 2) return i;
  }
  return -1;
}

void drawAppClear() {
  tft.fillRect(0, 31, SCREEN_W, SCREEN_H - 31, ST77XX_BLACK);
}

void drawStroke(int x0, int y0, int x1, int y1, uint16_t color, int r) {
  float dx = x1 - x0, dy = y1 - y0;
  float dist = sqrtf(dx * dx + dy * dy);
  int steps = (int)(dist / (r > 1 ? r : 1));
  if (steps < 1) steps = 1;
  for (int i = 0; i <= steps; i++) {
    float t = (float)i / steps;
    tft.fillCircle((int)(x0 + dx * t), (int)(y0 + dy * t), r, color);
  }
}

void drawAppInit() {
  drawPalette[0] = ST77XX_WHITE;
  drawPalette[1] = ST77XX_RED;
  drawPalette[2] = RGB(255, 140, 0);
  drawPalette[3] = ST77XX_YELLOW;
  drawPalette[4] = ST77XX_GREEN;
  drawPalette[5] = ST77XX_CYAN;
  drawPalette[6] = ST77XX_BLUE;
  drawPalette[7] = ST77XX_MAGENTA;
  drawSelectedIdx = 0;
  drawIsDrawing = false;

  tft.fillScreen(RGB(15, 15, 15));
  drawBackButton();
  drawPaletteBar();
  tft.drawFastHLine(0, 30, SCREEN_W, RGB(60, 60, 60));
  drawAppClear();
}

void drawAppUpdate() {
  if (tapped) {
    if (backButtonTapped()) { returnToMenu(); return; }
    int idx = drawSwatchIndexAt(touchX, touchY);
    if (idx >= 0) {
      if (idx == DRAW_CLEAR_IDX) {
        drawAppClear();
      } else {
        drawSelectedIdx = idx; // renk (0..7) veya silgi (DRAW_ERASER_IDX)
        drawPaletteBar();
      }
      drawIsDrawing = false;
      return;
    }
  }

  if (touched && touchY > 31) {
    bool eraser = (drawSelectedIdx == DRAW_ERASER_IDX);
    uint16_t color = eraser ? ST77XX_BLACK : drawPalette[drawSelectedIdx];
    int r = eraser ? DRAW_ERASER_R : DRAW_BRUSH_R;
    if (drawIsDrawing) {
      drawStroke(drawLastX, drawLastY, touchX, touchY, color, r);
    } else {
      tft.fillCircle(touchX, touchY, r, color);
    }
    drawLastX = touchX; drawLastY = touchY;
    drawIsDrawing = true;
  } else {
    drawIsDrawing = false;
  }
}
