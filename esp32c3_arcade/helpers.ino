// Ortak yardimci fonksiyonlar: dokunma okuma, geri butonu, yuksek skor (NVS)

bool readTouchRaw(uint16_t &x, uint16_t &y) {
  Wire.beginTransmission(TOUCH_ADDR);
  Wire.write(0x01);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((int)TOUCH_ADDR, 6) != 6) return false;
  Wire.read(); // gesture id
  uint8_t fingers = Wire.read();
  uint8_t xh = Wire.read();
  uint8_t xl = Wire.read();
  uint8_t yh = Wire.read();
  uint8_t yl = Wire.read();
  if (fingers == 0) return false;

  uint16_t rawX = ((xh & 0x0F) << 8) | xl;
  uint16_t rawY = ((yh & 0x0F) << 8) | yl;

  int cx = SCREEN_W - (int)rawX;
  int cy = SCREEN_H - (int)rawY;
  if (cx < 0) cx = 0; if (cx > SCREEN_W - 1) cx = SCREEN_W - 1;
  if (cy < 0) cy = 0; if (cy > SCREEN_H - 1) cy = SCREEN_H - 1;
  x = cx; y = cy;
  return true;
}

void pollTouch() {
  uint16_t x, y;
  bool now = readTouchRaw(x, y);
  tapped = now && !prevTouchedGlobal;
  if (now) { touchX = x; touchY = y; }
  touched = now;
  prevTouchedGlobal = now;
}

bool pointInRect(int px, int py, int rx, int ry, int rw, int rh) {
  return px >= rx && px <= rx + rw && py >= ry && py <= ry + rh;
}

#define BACK_BTN_X 5
#define BACK_BTN_Y 5
#define BACK_BTN_W 34
#define BACK_BTN_H 26

void drawBackButton() {
  tft.fillRoundRect(BACK_BTN_X, BACK_BTN_Y, BACK_BTN_W, BACK_BTN_H, 5, RGB(50, 50, 55));
  tft.drawLine(BACK_BTN_X + 22, BACK_BTN_Y + 6, BACK_BTN_X + 10, BACK_BTN_Y + 13, ST77XX_WHITE);
  tft.drawLine(BACK_BTN_X + 22, BACK_BTN_Y + 20, BACK_BTN_X + 10, BACK_BTN_Y + 13, ST77XX_WHITE);
}

bool backButtonTapped() {
  return tapped && pointInRect(touchX, touchY, BACK_BTN_X, BACK_BTN_Y, BACK_BTN_W, BACK_BTN_H);
}

uint32_t loadHighScore(const char* key) {
  prefs.begin("arcade", true);
  uint32_t v = prefs.getUInt(key, 0);
  prefs.end();
  return v;
}

void saveHighScoreIfBetter(const char* key, uint32_t score) {
  uint32_t cur = loadHighScore(key);
  if (score > cur) {
    prefs.begin("arcade", false);
    prefs.putUInt(key, score);
    prefs.end();
  }
}

void drawHUDText(int x, int y, const char* label, int value, uint16_t color) {
  tft.fillRect(x, y, 110, 16, ST77XX_BLACK);
  tft.setCursor(x, y);
  tft.setTextSize(1);
  tft.setTextColor(color);
  tft.print(label);
  tft.print(value);
}
