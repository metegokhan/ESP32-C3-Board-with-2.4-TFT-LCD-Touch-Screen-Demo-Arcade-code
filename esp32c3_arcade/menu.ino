// Ana menu: 4 oyun kutucugu + genis "cizim" kutucugu, ikonlar, yuksek skorlar

struct MenuTile { int x, y, w, h; uint16_t bg; const char* label; const char* hsKey; int icon; };

#define ICON_MOLE    0
#define ICON_BREAKER 1
#define ICON_TENNIS  2
#define ICON_DINO    3
#define ICON_DRAW    4

MenuTile tiles[5] = {
  { 15,  32, 100, 88, 0, "KOSTEBEK", "mole",    ICON_MOLE },
  { 125, 32, 100, 88, 0, "BREAKER",  "breaker", ICON_BREAKER },
  { 15,  128, 100, 88, 0, "TENIS",   "tennis",  ICON_TENNIS },
  { 125, 128, 100, 88, 0, "DINO",    "dino",    ICON_DINO },
  { 15,  224, 210, 70, 0, "CIZIM",   "",        ICON_DRAW },
};

void drawMoleIcon(int cx, int cy) {
  tft.fillRoundRect(cx - 22, cy + 6, 44, 14, 4, RGB(90, 60, 30));
  tft.fillCircle(cx, cy, 16, RGB(150, 105, 60));
  tft.fillCircle(cx - 5, cy - 3, 2, ST77XX_BLACK);
  tft.fillCircle(cx + 5, cy - 3, 2, ST77XX_BLACK);
  tft.fillCircle(cx, cy + 4, 2, RGB(80, 40, 20));
}

void drawBreakerIcon(int cx, int cy) {
  uint16_t cols[3] = { ST77XX_RED, ST77XX_YELLOW, ST77XX_GREEN };
  for (int r = 0; r < 3; r++) {
    for (int c = 0; c < 4; c++) {
      tft.fillRect(cx - 24 + c * 13, cy - 20 + r * 8, 11, 6, cols[r]);
    }
  }
  tft.fillRect(cx - 12, cy + 16, 24, 5, ST77XX_WHITE);
  tft.fillCircle(cx, cy + 6, 3, ST77XX_CYAN);
}

void drawTennisIcon(int cx, int cy) {
  tft.fillRect(cx - 16, cy - 18, 32, 5, ST77XX_WHITE);
  tft.fillRect(cx - 16, cy + 14, 32, 5, ST77XX_WHITE);
  for (int i = -14; i < 14; i += 6) tft.drawFastVLine(cx + i, cy - 8, 4, RGB(80,80,80));
  tft.fillCircle(cx, cy, 4, ST77XX_YELLOW);
}

void drawDinoIcon(int cx, int cy) {
  uint16_t g = RGB(60, 170, 90);
  tft.fillRect(cx - 10, cy - 4, 20, 16, g);
  tft.fillRect(cx + 4, cy - 16, 12, 14, g);
  tft.fillRect(cx - 12, cy + 10, 5, 8, g);
  tft.fillRect(cx + 2, cy + 10, 5, 8, g);
  tft.fillCircle(cx + 12, cy - 11, 1, ST77XX_BLACK);
}

void drawPencilIcon(int cx, int cy) {
  tft.fillRect(cx - 4, cy - 18, 8, 26, RGB(255, 205, 60));
  tft.fillTriangle(cx - 4, cy + 8, cx + 4, cy + 8, cx, cy + 20, RGB(210, 170, 130));
  tft.fillTriangle(cx - 1, cy + 14, cx + 1, cy + 14, cx, cy + 19, RGB(60, 60, 60));
  tft.fillRect(cx - 4, cy - 18, 8, 6, RGB(230, 90, 90));
  tft.fillCircle(cx - 14, cy - 4, 4, ST77XX_RED);
  tft.fillCircle(cx - 14, cy + 6, 4, ST77XX_CYAN);
  tft.fillCircle(cx + 14, cy - 4, 4, ST77XX_GREEN);
  tft.fillCircle(cx + 14, cy + 6, 4, ST77XX_YELLOW);
}

void drawTileIcon(int icon, int cx, int cy) {
  switch (icon) {
    case ICON_MOLE:    drawMoleIcon(cx, cy);    break;
    case ICON_BREAKER: drawBreakerIcon(cx, cy); break;
    case ICON_TENNIS:  drawTennisIcon(cx, cy);  break;
    case ICON_DINO:    drawDinoIcon(cx, cy);    break;
    case ICON_DRAW:    drawPencilIcon(cx, cy);  break;
  }
}

void drawMenu() {
  tft.fillScreen(RGB(15, 15, 25));
  tft.setTextColor(ST77XX_CYAN);
  tft.setTextSize(2);
  tft.setCursor(28, 8);
  tft.print("MINI ARCADE");

  uint16_t bgColors[5] = { RGB(70, 40, 15), RGB(20, 55, 90), RGB(15, 75, 45), RGB(85, 55, 15), RGB(60, 25, 75) };

  for (int i = 0; i < 5; i++) {
    MenuTile &t = tiles[i];
    tft.fillRoundRect(t.x, t.y, t.w, t.h, 10, bgColors[i]);
    tft.drawRoundRect(t.x, t.y, t.w, t.h, 10, ST77XX_WHITE);

    if (t.icon == ICON_DRAW) {
      drawTileIcon(t.icon, t.x + 40, t.y + t.h / 2);
      tft.setTextSize(2);
      tft.setTextColor(ST77XX_WHITE);
      tft.setCursor(t.x + 80, t.y + 20);
      tft.print(t.label);
      tft.setTextSize(1);
      tft.setTextColor(RGB(200, 200, 200));
      tft.setCursor(t.x + 80, t.y + 44);
      tft.print("Serbest cizim");
      continue;
    }

    drawTileIcon(t.icon, t.x + t.w / 2, t.y + 28);

    tft.setTextSize(1);
    tft.setTextColor(ST77XX_WHITE);
    int labelW = strlen(t.label) * 6;
    tft.setCursor(t.x + (t.w - labelW) / 2, t.y + 54);
    tft.print(t.label);

    uint32_t hs = loadHighScore(t.hsKey);
    char buf[24];
    snprintf(buf, sizeof(buf), "Rekor: %lu", (unsigned long)hs);
    int hsW = strlen(buf) * 6;
    tft.setTextColor(ST77XX_YELLOW);
    tft.setCursor(t.x + (t.w - hsW) / 2, t.y + 70);
    tft.print(buf);
  }

  tft.setTextColor(RGB(140, 140, 140));
  tft.setTextSize(1);
  tft.setCursor(30, 302);
  tft.print("Bir kutucuga dokunun");
}

void handleMenuTouch() {
  if (!tapped) return;
  for (int i = 0; i < 5; i++) {
    MenuTile &t = tiles[i];
    if (pointInRect(touchX, touchY, t.x, t.y, t.w, t.h)) {
      switch (t.icon) {
        case ICON_MOLE:    currentState = STATE_MOLE;    moleInit();    break;
        case ICON_BREAKER: currentState = STATE_BREAKER; breakerInit(); break;
        case ICON_TENNIS:  currentState = STATE_TENNIS;  tennisInit();  break;
        case ICON_DINO:    currentState = STATE_DINO;    dinoInit();    break;
        case ICON_DRAW:    currentState = STATE_DRAW;    drawAppInit(); break;
      }
      return;
    }
  }
}
