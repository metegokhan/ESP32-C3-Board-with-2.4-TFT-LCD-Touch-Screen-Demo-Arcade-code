// Ana menu: 6 oyun kutucugu (2 sutun x 3 satir), ikonlar, yuksek skorlar

struct MenuTile { int x, y, w, h; uint16_t bg; const char* label; const char* hsKey; int icon; };

#define ICON_MOLE    0
#define ICON_BREAKER 1
#define ICON_TENNIS  2
#define ICON_DINO    3
#define ICON_MATH    4
#define ICON_DRAW    5

#define MENU_TILES_COUNT 6

MenuTile tiles[MENU_TILES_COUNT] = {
  { 15,  32, 100, 80, 0, "KOSTEBEK",  "mole",    ICON_MOLE },
  { 125, 32, 100, 80, 0, "BREAKER",   "breaker", ICON_BREAKER },
  { 15,  118, 100, 80, 0, "TENIS",    "tennis",  ICON_TENNIS },
  { 125, 118, 100, 80, 0, "DINO",     "dino",    ICON_DINO },
  { 15,  204, 100, 80, 0, "MATEMATIK", "math",   ICON_MATH },
  { 125, 204, 100, 80, 0, "CIZIM",    "",        ICON_DRAW },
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

void drawMathIcon(int cx, int cy) {
  // Kart zemin cercevesi
  tft.fillRoundRect(cx - 16, cy - 15, 32, 30, 4, RGB(25, 20, 50));
  tft.drawRoundRect(cx - 16, cy - 15, 32, 30, 4, RGB(100, 120, 180));

  // Bolum cizgileri
  tft.drawFastHLine(cx - 13, cy, 26, RGB(60, 70, 100));
  tft.drawFastVLine(cx, cy - 12, 24, RGB(60, 70, 100));

  // Sol-ust: '+' (Yesil)
  tft.drawFastHLine(cx - 11, cy - 7, 7, ST77XX_GREEN);
  tft.drawFastVLine(cx - 8, cy - 10, 7, ST77XX_GREEN);

  // Sag-ust: '-' (Sari)
  tft.drawFastHLine(cx + 4, cy - 7, 7, ST77XX_YELLOW);

  // Sol-alt: 'x' (Camgobegi)
  tft.drawLine(cx - 10, cy + 4, cx - 5, cy + 9, ST77XX_CYAN);
  tft.drawLine(cx - 10, cy + 9, cx - 5, cy + 4, ST77XX_CYAN);

  // Sag-alt: ':' (Bolme) (Turuncu)
  tft.drawFastHLine(cx + 4, cy + 7, 7, RGB(255, 140, 40));
  tft.drawPixel(cx + 7, cy + 4, RGB(255, 140, 40));
  tft.drawPixel(cx + 7, cy + 10, RGB(255, 140, 40));
}

void drawTileIcon(int icon, int cx, int cy) {
  switch (icon) {
    case ICON_MOLE:    drawMoleIcon(cx, cy);    break;
    case ICON_BREAKER: drawBreakerIcon(cx, cy); break;
    case ICON_TENNIS:  drawTennisIcon(cx, cy);  break;
    case ICON_DINO:    drawDinoIcon(cx, cy);    break;
    case ICON_MATH:    drawMathIcon(cx, cy);    break;
    case ICON_DRAW:    drawPencilIcon(cx, cy);  break;
  }
}

#define PWR_BTN_X 192
#define PWR_BTN_Y 4
#define PWR_BTN_W 36
#define PWR_BTN_H 24

void drawPowerButton() {
  tft.fillRoundRect(PWR_BTN_X, PWR_BTN_Y, PWR_BTN_W, PWR_BTN_H, 5, RGB(35, 30, 45));
  tft.drawRoundRect(PWR_BTN_X, PWR_BTN_Y, PWR_BTN_W, PWR_BTN_H, 5, RGB(220, 60, 60));

  int cx = PWR_BTN_X + PWR_BTN_W / 2;
  int cy = PWR_BTN_Y + PWR_BTN_H / 2 + 1;
  tft.drawCircle(cx, cy, 6, RGB(255, 90, 90));
  tft.fillRect(cx - 2, cy - 7, 5, 4, RGB(35, 30, 45));
  tft.drawFastVLine(cx, cy - 7, 7, RGB(255, 90, 90));
}

void enterStandbyMode() {
  // 1. Ekran arka aydinlatmasini kapat ve ST7789 kontrolcusunu uyku moduna al
  digitalWrite(TFT_BL, LOW);
  tft.enableSleep(true);

  // Parmagin kapatma butonundan cekilmesini bekle
  uint16_t dummyX, dummyY;
  while (readTouchRaw(dummyX, dummyY)) {
    delay(20);
  }
  delay(100);

  // 2. En dusuk guc: Hafif uyku zamanlayicisi ayarla (80 ms)
  esp_sleep_enable_timer_wakeup(80000); // 80.000 us = 80 ms

  // 3. Ekrana dokunulana kadar light sleep ile bekle (CPU durdurulur, akim minimuma iner)
  while (true) {
    esp_light_sleep_start();
    // 80ms sonra uyanip dokunma sorgula
    if (readTouchRaw(dummyX, dummyY)) {
      break; // Ekrana dokunuldu!
    }
  }

  // 4. Ekrani uyandir ve arka aydinlatmayi ac
  tft.enableSleep(false);
  digitalWrite(TFT_BL, HIGH);

  // Parmagin ekrandan cekilmesini bekle (menudeki oyunlara kazara tiklanmasin)
  while (readTouchRaw(dummyX, dummyY)) {
    delay(20);
  }
  delay(50);

  // Dokunma durumunu sifirla
  touched = false;
  tapped = false;
  prevTouchedGlobal = false;

  // Ana menuyu yeniden ciz
  drawMenu();
}

void drawMenu() {
  tft.fillScreen(RGB(15, 15, 25));
  tft.setTextColor(ST77XX_CYAN);
  tft.setTextSize(2);
  tft.setCursor(20, 8);
  tft.print("MINI ARCADE");
  drawPowerButton();

  uint16_t bgColors[MENU_TILES_COUNT] = {
    RGB(70, 40, 15),
    RGB(20, 55, 90),
    RGB(15, 75, 45),
    RGB(85, 55, 15),
    RGB(35, 25, 75),
    RGB(65, 20, 65)
  };

  for (int i = 0; i < MENU_TILES_COUNT; i++) {
    MenuTile &t = tiles[i];
    tft.fillRoundRect(t.x, t.y, t.w, t.h, 10, bgColors[i]);
    tft.drawRoundRect(t.x, t.y, t.w, t.h, 10, ST77XX_WHITE);

    drawTileIcon(t.icon, t.x + t.w / 2, t.y + 24);

    tft.setTextSize(1);
    tft.setTextColor(ST77XX_WHITE);
    int labelW = strlen(t.label) * 6;
    tft.setCursor(t.x + (t.w - labelW) / 2, t.y + 48);
    tft.print(t.label);

    if (strlen(t.hsKey) > 0) {
      uint32_t hs = loadHighScore(t.hsKey);
      char buf[24];
      snprintf(buf, sizeof(buf), "Rekor: %lu", (unsigned long)hs);
      int hsW = strlen(buf) * 6;
      tft.setTextColor(ST77XX_YELLOW);
      tft.setCursor(t.x + (t.w - hsW) / 2, t.y + 64);
      tft.print(buf);
    } else {
      const char* sub = "Serbest";
      int subW = strlen(sub) * 6;
      tft.setTextColor(RGB(180, 200, 220));
      tft.setCursor(t.x + (t.w - subW) / 2, t.y + 64);
      tft.print(sub);
    }
  }

  tft.setTextColor(RGB(140, 140, 140));
  tft.setTextSize(1);
  tft.setCursor(38, 298);
  tft.print("Bir oyuna dokunun");
}

void handleMenuTouch() {
  if (!tapped) return;

  // Kapatma / Bekleme Butonu kontrolu
  if (pointInRect(touchX, touchY, PWR_BTN_X - 4, PWR_BTN_Y - 2, PWR_BTN_W + 8, PWR_BTN_H + 6)) {
    enterStandbyMode();
    return;
  }

  for (int i = 0; i < MENU_TILES_COUNT; i++) {
    MenuTile &t = tiles[i];
    if (pointInRect(touchX, touchY, t.x, t.y, t.w, t.h)) {
      switch (t.icon) {
        case ICON_MOLE:    currentState = STATE_MOLE;    moleInit();    break;
        case ICON_BREAKER: currentState = STATE_BREAKER; breakerInit(); break;
        case ICON_TENNIS:  currentState = STATE_TENNIS;  tennisInit();  break;
        case ICON_DINO:    currentState = STATE_DINO;    dinoInit();    break;
        case ICON_MATH:    currentState = STATE_MATH;    mathInit();    break;
        case ICON_DRAW:    currentState = STATE_DRAW;    drawAppInit(); break;
      }
      return;
    }
  }
}
