// game_math.ino - Dokunmatik Matematik Oyunu
// 4 Mod: Toplama-Cikarma, Carpma-Bolme, 4 Islem, 2 Bilinmeyenli Denklem
// Dokunmatik butonlarla cevap secimi, seviye ayari, sure cubugu ve can sistemi

enum MathSubState {
  MATH_ST_SETUP = 0,
  MATH_ST_PLAYING,
  MATH_ST_FEEDBACK,
  MATH_ST_GAMEOVER
};

enum MathMode {
  MM_ADD_SUB = 0,
  MM_MUL_DIV,
  MM_FOUR_OPS,
  MM_TWO_VAR
};

static MathSubState mathState = MATH_ST_SETUP;
static MathMode mathOpMode = MM_ADD_SUB;
static int mathStartLevel = 1;
static int mathCurrentLevel = 1;
static int mathScore = 0;
static int mathLives = 3;
static int mathCorrectStreak = 0;

static char mathQLine1[32];
static char mathQLine2[32];
static char mathQAsk[16];
static int mathCorrectAns = 0;
static int mathChoices[3];
static int mathCorrectChoiceIdx = 0;

static int mathSelectedChoiceIdx = -1; // -1 = none
static bool mathLastCorrect = false;

static uint32_t mathQStartTime = 0;
static uint32_t mathQDuration = 8000;
static uint32_t mathFeedbackEndTime = 0;

// Soru ekrani buton koordinatlari (3 buyuk sik)
static const int CHOICE_X = 15;
static const int CHOICE_W = 210;
static const int CHOICE_H = 40;
static const int CHOICE_Y[3] = { 180, 226, 272 };

// ---- Forward Declarations ----
void mathGenerateQuestion();
void mathDrawSetupScreen();
void mathDrawQuestionScreen(bool redrawAll);
void mathDrawHUD();
void mathDrawTimerBar();
void mathDrawChoices(int highlightIdx, bool showCorrect);
void mathDrawGameOverScreen();
void mathEvaluateAnswer(int choiceIdx);
void mathNextQuestion();

void mathInit() {
  mathState = MATH_ST_SETUP;
  mathOpMode = MM_ADD_SUB;
  mathStartLevel = 1;
  mathDrawSetupScreen();
}

// ─────────────────────────────────────────────
//  SORU URETIM MOTORU
// ─────────────────────────────────────────────

void mathGenerateQuestion() {
  mathQLine1[0] = '\0';
  mathQLine2[0] = '\0';
  strcpy(mathQAsk, "= ?");
  mathCorrectAns = 1;

  int lv = mathCurrentLevel;

  if (mathOpMode == MM_ADD_SUB) {
    if (lv <= 5) {
      int op = random(2);
      if (op == 0) {
        int a = random(2, 10 + lv * 3);
        int b = random(2, 10 + lv * 3);
        mathCorrectAns = a + b;
        snprintf(mathQLine1, sizeof(mathQLine1), "%d + %d", a, b);
      } else {
        int a = random(5, 15 + lv * 4);
        int b = random(1, a);
        mathCorrectAns = a - b;
        snprintf(mathQLine1, sizeof(mathQLine1), "%d - %d", a, b);
      }
    } else if (lv <= 12) {
      int op = random(3);
      if (op == 0) {
        int a = random(10, 35);
        int b = random(5, 30);
        int sum = a + b;
        int c = random(2, min(sum - 1, 30));
        mathCorrectAns = a + b - c;
        snprintf(mathQLine1, sizeof(mathQLine1), "%d + %d - %d", a, b, c);
      } else if (op == 1) {
        int a = random(15, 60);
        int b = random(10, 50);
        mathCorrectAns = a + b;
        snprintf(mathQLine1, sizeof(mathQLine1), "%d + %d", a, b);
      } else {
        int a = random(25, 80);
        int b = random(10, a - 1);
        mathCorrectAns = a - b;
        snprintf(mathQLine1, sizeof(mathQLine1), "%d - %d", a, b);
      }
    } else {
      int op = random(2);
      if (op == 0) {
        int a = random(25, 90);
        int b = random(10, 40);
        int c = random(5, 35);
        mathCorrectAns = a - b + c;
        snprintf(mathQLine1, sizeof(mathQLine1), "%d - %d + %d", a, b, c);
      } else {
        int a = random(30, 95);
        int b = random(20, 85);
        mathCorrectAns = a + b;
        snprintf(mathQLine1, sizeof(mathQLine1), "%d + %d", a, b);
      }
    }
  } else if (mathOpMode == MM_MUL_DIV) {
    if (lv <= 5) {
      int op = random(2);
      if (op == 0) {
        int a = random(2, 6 + lv / 2);
        int b = random(2, 6 + lv / 2);
        mathCorrectAns = a * b;
        snprintf(mathQLine1, sizeof(mathQLine1), "%d x %d", a, b);
      } else {
        int b = random(2, 6);
        int ans = random(2, 6 + lv);
        int a = b * ans;
        mathCorrectAns = ans;
        snprintf(mathQLine1, sizeof(mathQLine1), "%d / %d", a, b);
      }
    } else if (lv <= 12) {
      int op = random(3);
      if (op == 0) {
        int a = random(4, 12);
        int b = random(3, 10);
        mathCorrectAns = a * b;
        snprintf(mathQLine1, sizeof(mathQLine1), "%d x %d", a, b);
      } else if (op == 1) {
        int b = random(3, 10);
        int ans = random(3, 20);
        int a = b * ans;
        mathCorrectAns = ans;
        snprintf(mathQLine1, sizeof(mathQLine1), "%d / %d", a, b);
      } else {
        int c = random(2, 5);
        int ans = random(2, 10);
        int a = c * random(1, 3);
        int b = (ans * c) / a;
        mathCorrectAns = ans;
        snprintf(mathQLine1, sizeof(mathQLine1), "(%dx%d) / %d", a, b, c);
      }
    } else {
      int op = random(2);
      if (op == 0) {
        int a = random(5, 15);
        int b = random(4, 12);
        mathCorrectAns = a * b;
        snprintf(mathQLine1, sizeof(mathQLine1), "%d x %d", a, b);
      } else {
        int b = random(4, 12);
        int ans = random(5, 25);
        int a = b * ans;
        mathCorrectAns = ans;
        snprintf(mathQLine1, sizeof(mathQLine1), "%d / %d", a, b);
      }
    }
  } else if (mathOpMode == MM_FOUR_OPS) {
    if (lv <= 5) {
      int op = random(2);
      if (op == 0) {
        int a = random(2, 6), b = random(2, 5), c = random(1, 15);
        mathCorrectAns = a * b + c;
        snprintf(mathQLine1, sizeof(mathQLine1), "%dx%d + %d", a, b, c);
      } else {
        int a = random(3, 6), b = random(2, 5);
        int prod = a * b;
        int c = random(1, max(2, prod - 1));
        mathCorrectAns = prod - c;
        snprintf(mathQLine1, sizeof(mathQLine1), "%dx%d - %d", a, b, c);
      }
    } else if (lv <= 12) {
      int op = random(3);
      if (op == 0) {
        int b = random(2, 5);
        int ans = random(2, 8);
        int a = b * ans;
        int c = random(2, 15);
        mathCorrectAns = ans + c;
        snprintf(mathQLine1, sizeof(mathQLine1), "%d/%d + %d", a, b, c);
      } else if (op == 1) {
        int b = random(2, 5);
        int ans = random(4, 12);
        int a = b * ans;
        int c = random(1, ans);
        mathCorrectAns = ans - c;
        snprintf(mathQLine1, sizeof(mathQLine1), "%d/%d - %d", a, b, c);
      } else {
        int a = random(2, 6), b = random(2, 5), c = random(2, 10), d = random(2, 10);
        mathCorrectAns = a * b - c + d;
        snprintf(mathQLine1, sizeof(mathQLine1), "%dx%d - %d + %d", a, b, c, d);
      }
    } else {
      int a = random(3, 8), b = random(3, 6), c = random(5, 20), d = random(2, 15);
      mathCorrectAns = a * b - c + d;
      snprintf(mathQLine1, sizeof(mathQLine1), "%dx%d - %d + %d", a, b, c, d);
    }
  } else if (mathOpMode == MM_TWO_VAR) {
    if (lv <= 5) {
      int x = random(2, 12);
      int y = random(2, 12);
      if (random(2) == 0) {
        snprintf(mathQLine1, sizeof(mathQLine1), "x + y = %d", x + y);
        snprintf(mathQLine2, sizeof(mathQLine2), "y = %d", y);
        strcpy(mathQAsk, "x = ?");
        mathCorrectAns = x;
      } else {
        snprintf(mathQLine1, sizeof(mathQLine1), "x + y = %d", x + y);
        snprintf(mathQLine2, sizeof(mathQLine2), "x = %d", x);
        strcpy(mathQAsk, "y = ?");
        mathCorrectAns = y;
      }
    } else if (lv <= 12) {
      int x = random(5, 18);
      int y = random(1, x);
      snprintf(mathQLine1, sizeof(mathQLine1), "x + y = %d", x + y);
      snprintf(mathQLine2, sizeof(mathQLine2), "x - y = %d", x - y);
      if (random(2) == 0) {
        strcpy(mathQAsk, "x = ?");
        mathCorrectAns = x;
      } else {
        strcpy(mathQAsk, "y = ?");
        mathCorrectAns = y;
      }
    } else {
      int x = random(2, 14);
      int y = random(2, 16);
      if (random(2) == 0) {
        snprintf(mathQLine1, sizeof(mathQLine1), "2x + y = %d", 2 * x + y);
        snprintf(mathQLine2, sizeof(mathQLine2), "x + y = %d", x + y);
        if (random(2) == 0) {
          strcpy(mathQAsk, "x = ?");
          mathCorrectAns = x;
        } else {
          strcpy(mathQAsk, "y = ?");
          mathCorrectAns = y;
        }
      } else {
        snprintf(mathQLine1, sizeof(mathQLine1), "2x + y = %d", 2 * x + y);
        snprintf(mathQLine2, sizeof(mathQLine2), "y = %d", y);
        strcpy(mathQAsk, "x = ?");
        mathCorrectAns = x;
      }
    }
  }

  if (mathCorrectAns < 1) mathCorrectAns = 1;

  // 3 Sik uret (1 dogru, 2 celdirici)
  mathCorrectChoiceIdx = random(3);
  mathChoices[mathCorrectChoiceIdx] = mathCorrectAns;

  int offsets[] = { -2, -1, 1, 2, 3, -3, 4, -4, 5, -5, 10, -10 };
  for (int i = 0; i < 12; i++) {
    int r = random(12);
    int tmp = offsets[i];
    offsets[i] = offsets[r];
    offsets[r] = tmp;
  }

  int d1 = -1, d2 = -1;
  for (int i = 0; i < 12; i++) {
    int cand = mathCorrectAns + offsets[i];
    if (cand >= 0 && cand != mathCorrectAns) {
      if (d1 == -1) d1 = cand;
      else if (cand != d1) { d2 = cand; break; }
    }
  }
  if (d1 == -1) d1 = mathCorrectAns + 1;
  if (d2 == -1) d2 = (d1 == mathCorrectAns + 2) ? mathCorrectAns + 3 : mathCorrectAns + 2;

  int curDist = 0;
  for (int i = 0; i < 3; i++) {
    if (i != mathCorrectChoiceIdx) {
      mathChoices[i] = (curDist == 0) ? d1 : d2;
      curDist++;
    }
  }

  mathQDuration = (mathOpMode == MM_TWO_VAR) ? 12000 : 8000;
  mathQStartTime = millis();
}

// ─────────────────────────────────────────────
//  EKRAN CIZIM FONKSIYONLARI
// ─────────────────────────────────────────────

void mathDrawSetupScreen() {
  tft.fillScreen(RGB(15, 20, 35));
  drawBackButton();

  tft.setTextSize(2);
  tft.setTextColor(ST77XX_CYAN);
  tft.setCursor(55, 10);
  tft.print("MATEMATIK");

  tft.setTextSize(1);
  tft.setTextColor(RGB(170, 185, 210));
  tft.setCursor(65, 30);
  tft.print("Mod ve Seviye Secin");

  const char* modeLabels[4] = {
    "1. Toplama - Cikarma",
    "2. Carpma - Bolme",
    "3. 4 Islem Karisik",
    "4. 2 Bilinmeyenli Denk."
  };

  for (int i = 0; i < 4; i++) {
    int y = 46 + i * 38;
    bool sel = (mathOpMode == i);
    uint16_t bg = sel ? RGB(30, 80, 130) : RGB(25, 30, 48);
    uint16_t border = sel ? ST77XX_CYAN : RGB(60, 70, 95);

    tft.fillRoundRect(15, y, 210, 32, 6, bg);
    tft.drawRoundRect(15, y, 210, 32, 6, border);

    tft.setTextSize(1);
    tft.setTextColor(sel ? ST77XX_WHITE : RGB(200, 200, 200));
    tft.setCursor(26, y + 12);
    tft.print(modeLabels[i]);

    if (sel) {
      tft.fillCircle(210, y + 16, 5, ST77XX_GREEN);
    }
  }

  // Seviye Secimi
  tft.setTextSize(1);
  tft.setTextColor(RGB(220, 220, 220));
  tft.setCursor(20, 204);
  tft.print("Baslangic Seviyesi:");

  // [-] butonu
  tft.fillRoundRect(15, 218, 48, 32, 6, RGB(45, 50, 70));
  tft.drawRoundRect(15, 218, 48, 32, 6, ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(34, 226);
  tft.print("-");

  // Seviye Kutusu
  tft.fillRoundRect(70, 218, 100, 32, 6, RGB(25, 30, 50));
  tft.drawRoundRect(70, 218, 100, 32, 6, RGB(80, 100, 140));
  char lvBuf[16];
  snprintf(lvBuf, sizeof(lvBuf), "Lv %d", mathStartLevel);
  tft.setCursor(95, 226);
  tft.setTextColor(ST77XX_YELLOW);
  tft.print(lvBuf);

  // [+] butonu
  tft.fillRoundRect(177, 218, 48, 32, 6, RGB(45, 50, 70));
  tft.drawRoundRect(177, 218, 48, 32, 6, ST77XX_WHITE);
  tft.setCursor(194, 226);
  tft.setTextColor(ST77XX_WHITE);
  tft.print("+");

  // [ BASLAT ] butonu
  tft.fillRoundRect(15, 260, 210, 46, 10, RGB(25, 140, 60));
  tft.drawRoundRect(15, 260, 210, 46, 10, ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(55, 275);
  tft.print("OYUNA BASLA");
}

void mathDrawHUD() {
  drawBackButton();

  // Seviye & Skor
  tft.fillRect(45, 6, 115, 24, RGB(15, 20, 35));
  tft.setTextSize(1);
  tft.setTextColor(ST77XX_YELLOW);
  tft.setCursor(48, 8);
  tft.print("Lv:");
  tft.print(mathCurrentLevel);

  tft.setTextColor(ST77XX_CYAN);
  tft.setCursor(48, 20);
  tft.print("Puan:");
  tft.print(mathScore);

  // Canlar (3 kalp)
  tft.fillRect(165, 6, 68, 24, RGB(15, 20, 35));
  for (int i = 0; i < 3; i++) {
    int hx = 175 + i * 18;
    int hy = 16;
    if (i < mathLives) {
      tft.fillCircle(hx - 3, hy - 3, 4, ST77XX_RED);
      tft.fillCircle(hx + 3, hy - 3, 4, ST77XX_RED);
      tft.fillTriangle(hx - 7, hy - 2, hx + 7, hy - 2, hx, hy + 6, ST77XX_RED);
    } else {
      tft.drawCircle(hx - 3, hy - 3, 4, RGB(80, 80, 80));
      tft.drawCircle(hx + 3, hy - 3, 4, RGB(80, 80, 80));
      tft.drawTriangle(hx - 7, hy - 2, hx + 7, hy - 2, hx, hy + 6, RGB(80, 80, 80));
    }
  }
}

void mathDrawTimerBar() {
  uint32_t elapsed = millis() - mathQStartTime;
  float pct = 1.0f - (float)elapsed / (float)mathQDuration;
  if (pct < 0) pct = 0;

  int fillW = (int)(pct * 208);

  uint16_t barColor = ST77XX_GREEN;
  if (pct < 0.25f) barColor = ST77XX_RED;
  else if (pct < 0.50f) barColor = ST77XX_YELLOW;

  tft.fillRect(16 + fillW, 35, 208 - fillW, 4, RGB(40, 45, 60));
  if (fillW > 0) {
    tft.fillRect(16, 35, fillW, 4, barColor);
  }
}

void mathDrawQuestionCard() {
  tft.fillRoundRect(15, 44, 210, 124, 10, RGB(22, 28, 48));
  tft.drawRoundRect(15, 44, 210, 124, 10, RGB(70, 90, 140));

  tft.setTextSize(1);
  tft.setTextColor(RGB(160, 180, 220));
  tft.setCursor(28, 54);
  if (mathOpMode == MM_ADD_SUB)       tft.print("TOPLAMA - CIKARMA");
  else if (mathOpMode == MM_MUL_DIV)  tft.print("CARPMA - BOLME");
  else if (mathOpMode == MM_FOUR_OPS) tft.print("4 ISLEM");
  else                                tft.print("2 BILINMEYENLI DENKLEM");

  tft.drawFastHLine(25, 66, 190, RGB(45, 55, 80));

  if (mathOpMode != MM_TWO_VAR) {
    tft.setTextSize(3);
    tft.setTextColor(ST77XX_WHITE);
    int len = strlen(mathQLine1);
    int qx = max(24, 120 - (len * 18) / 2);
    tft.setCursor(qx, 84);
    tft.print(mathQLine1);

    tft.setTextColor(ST77XX_YELLOW);
    tft.setCursor(95, 124);
    tft.print("= ?");
  } else {
    tft.setTextSize(2);
    tft.setTextColor(ST77XX_WHITE);
    tft.setCursor(30, 78);
    tft.print(mathQLine1);

    tft.setCursor(30, 104);
    tft.print(mathQLine2);

    tft.setTextColor(ST77XX_YELLOW);
    tft.setCursor(30, 136);
    tft.print(mathQAsk);
  }
}

void mathDrawChoices(int highlightIdx, bool showCorrect) {
  const char* labels[3] = { "A", "B", "C" };

  for (int i = 0; i < 3; i++) {
    int y = CHOICE_Y[i];
    uint16_t bg = RGB(28, 36, 58);
    uint16_t border = RGB(75, 95, 140);
    uint16_t txtCol = ST77XX_WHITE;

    if (showCorrect) {
      if (i == mathCorrectChoiceIdx) {
        bg = RGB(20, 120, 50);
        border = ST77XX_GREEN;
        txtCol = ST77XX_GREEN;
      } else if (i == highlightIdx) {
        bg = RGB(130, 30, 30);
        border = ST77XX_RED;
        txtCol = ST77XX_RED;
      }
    }

    tft.fillRoundRect(CHOICE_X, y, CHOICE_W, CHOICE_H, 8, bg);
    tft.drawRoundRect(CHOICE_X, y, CHOICE_W, CHOICE_H, 8, border);

    // Sik etiketi [A]
    tft.setTextSize(2);
    tft.setTextColor(ST77XX_CYAN);
    tft.setCursor(CHOICE_X + 16, y + 12);
    tft.print(labels[i]);
    tft.print(" )");

    // Cevap degeri
    char valBuf[16];
    snprintf(valBuf, sizeof(valBuf), "%d", mathChoices[i]);
    tft.setTextColor(txtCol);
    tft.setCursor(CHOICE_X + 80, y + 12);
    tft.print(valBuf);
  }
}

void mathDrawQuestionScreen(bool redrawAll) {
  if (redrawAll) {
    tft.fillScreen(RGB(15, 20, 35));
    mathDrawHUD();
    tft.drawRoundRect(15, 34, 210, 6, 2, RGB(80, 95, 125));
    mathDrawQuestionCard();
    mathDrawChoices(-1, false);
  } else {
    mathDrawHUD();
  }
}

void mathDrawGameOverScreen() {
  saveHighScoreIfBetter("math", mathScore);
  uint32_t hs = loadHighScore("math");

  tft.fillRoundRect(15, 55, 210, 210, 12, RGB(20, 24, 40));
  tft.drawRoundRect(15, 55, 210, 210, 12, ST77XX_WHITE);

  tft.setTextSize(2);
  tft.setTextColor(ST77XX_RED);
  tft.setCursor(55, 75);
  tft.print("OYUN BITTI");

  tft.setTextSize(1);
  tft.setTextColor(RGB(180, 180, 180));
  tft.setCursor(35, 110);
  tft.print("Toplam Skor:");
  tft.setTextSize(2);
  tft.setTextColor(ST77XX_CYAN);
  char sBuf[16]; snprintf(sBuf, sizeof(sBuf), "%d", mathScore);
  tft.setCursor(140, 106);
  tft.print(sBuf);

  tft.setTextSize(1);
  tft.setTextColor(RGB(180, 180, 180));
  tft.setCursor(35, 138);
  tft.print("En Yuksek Rekor:");
  tft.setTextSize(1);
  tft.setTextColor(ST77XX_YELLOW);
  char hsBuf[16]; snprintf(hsBuf, sizeof(hsBuf), "%lu", (unsigned long)hs);
  tft.setCursor(145, 138);
  tft.print(hsBuf);

  // [ TEKRAR OYNA ] butonu
  tft.fillRoundRect(25, 168, 190, 40, 8, RGB(30, 130, 65));
  tft.drawRoundRect(25, 168, 190, 40, 8, ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(45, 180);
  tft.print("TEKRAR OYNA");

  // [ ANA MENU ] butonu
  tft.fillRoundRect(25, 216, 190, 36, 8, RGB(45, 50, 70));
  tft.drawRoundRect(25, 216, 190, 36, 8, ST77XX_WHITE);
  tft.setTextSize(1);
  tft.setTextColor(RGB(220, 220, 220));
  tft.setCursor(85, 228);
  tft.print("ANA MENU");
}

// ─────────────────────────────────────────────
//  OYUN AKISI & GUNCELLEME
// ─────────────────────────────────────────────

void mathStartGame() {
  mathCurrentLevel = mathStartLevel;
  mathScore = 0;
  mathLives = 3;
  mathCorrectStreak = 0;
  mathState = MATH_ST_PLAYING;
  mathGenerateQuestion();
  mathDrawQuestionScreen(true);
}

void mathEvaluateAnswer(int choiceIdx) {
  mathSelectedChoiceIdx = choiceIdx;
  if (choiceIdx >= 0 && choiceIdx < 3) {
    mathLastCorrect = (mathChoices[choiceIdx] == mathCorrectAns);
  } else {
    mathLastCorrect = false; // Sure doldu
  }

  if (mathLastCorrect) {
    uint32_t elapsed = millis() - mathQStartTime;
    int timeBonus = 0;
    if (elapsed < mathQDuration) {
      timeBonus = (int)((1.0f - (float)elapsed / (float)mathQDuration) * 10.0f);
    }
    mathScore += 10 + timeBonus;
    mathCorrectStreak++;
    if (mathCorrectStreak % 3 == 0) {
      mathCurrentLevel++;
    }
  } else {
    mathLives--;
    mathCorrectStreak = 0;
  }

  mathDrawHUD();
  mathDrawChoices(choiceIdx, true);
  mathFeedbackEndTime = millis() + 850;
  mathState = MATH_ST_FEEDBACK;
}

void mathNextQuestion() {
  if (mathLives <= 0) {
    mathState = MATH_ST_GAMEOVER;
    mathDrawGameOverScreen();
  } else {
    mathState = MATH_ST_PLAYING;
    mathGenerateQuestion();
    mathDrawQuestionScreen(true);
  }
}

void mathUpdate() {
  // Geri butonu kontrolu
  if (backButtonTapped()) {
    returnToMenu();
    return;
  }

  // 1. SETUP DURUMU
  if (mathState == MATH_ST_SETUP) {
    if (tapped) {
      // 4 Mod butonlari
      for (int i = 0; i < 4; i++) {
        int y = 46 + i * 38;
        if (pointInRect(touchX, touchY, 15, y, 210, 32)) {
          mathOpMode = (MathMode)i;
          mathDrawSetupScreen();
          return;
        }
      }

      // Seviye [-]
      if (pointInRect(touchX, touchY, 15, 218, 48, 32)) {
        if (mathStartLevel > 1) {
          mathStartLevel--;
          mathDrawSetupScreen();
        }
        return;
      }

      // Seviye [+]
      if (pointInRect(touchX, touchY, 177, 218, 48, 32)) {
        if (mathStartLevel < 20) {
          mathStartLevel++;
          mathDrawSetupScreen();
        }
        return;
      }

      // [ BASLAT ]
      if (pointInRect(touchX, touchY, 15, 260, 210, 46)) {
        mathStartGame();
        return;
      }
    }
    return;
  }

  // 2. AKTIF OYUN DURUMU
  if (mathState == MATH_ST_PLAYING) {
    mathDrawTimerBar();

    // Sure kontrolu
    if (millis() - mathQStartTime >= mathQDuration) {
      mathEvaluateAnswer(-1); // Sure doldu
      return;
    }

    // Dokunmatik sik secimi
    if (tapped) {
      for (int i = 0; i < 3; i++) {
        if (pointInRect(touchX, touchY, CHOICE_X, CHOICE_Y[i], CHOICE_W, CHOICE_H)) {
          mathEvaluateAnswer(i);
          return;
        }
      }
    }
    return;
  }

  // 3. GERI BILDIRIM DURUMU (Animasyon/Gecikme)
  if (mathState == MATH_ST_FEEDBACK) {
    if (millis() >= mathFeedbackEndTime) {
      mathNextQuestion();
    }
    return;
  }

  // 4. GAME OVER DURUMU
  if (mathState == MATH_ST_GAMEOVER) {
    if (tapped) {
      // [ TEKRAR OYNA ]
      if (pointInRect(touchX, touchY, 25, 168, 190, 40)) {
        mathStartGame();
        return;
      }
      // [ ANA MENU ]
      if (pointInRect(touchX, touchY, 25, 216, 190, 36)) {
        returnToMenu();
        return;
      }
    }
    return;
  }
}
