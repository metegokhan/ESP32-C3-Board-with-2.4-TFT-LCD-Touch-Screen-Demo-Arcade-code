// Tenis (Pong tarzi): alt paddle parmakla, ust paddle rakip (AI), rallide skor yap

#define TN_PADDLE_W 50
#define TN_PADDLE_H 8
#define TN_PLAYER_Y 304
#define TN_AI_Y 40   // ust HUD seridinin (geri butonu + skor) altinda ayri bir oyun alani birakir
#define TN_BALL_R 4

int tnPlayerX, tnPrevPlayerX;
int tnAiX, tnPrevAiX;
float tnBallX, tnBallY, tnBallVX, tnBallVY, tnPrevBallX, tnPrevBallY;
int tnScore, tnLives;
bool tnOver;
uint32_t tnLastTick;
int tnLastScoreDrawn, tnLastLivesDrawn;

uint16_t tennisBg() { return RGB(8, 22, 12); }

void tennisDrawNet() {
  for (int x = 4; x < SCREEN_W - 4; x += 12) {
    tft.drawFastHLine(x, 172, 6, RGB(60, 90, 60));
  }
}

void tennisResetBall() {
  tnBallX = SCREEN_W / 2; tnBallY = SCREEN_H / 2;
  tnBallVX = (random(0, 2) ? 1.6f : -1.6f);
  tnBallVY = (random(0, 2) ? 1.8f : -1.8f);
  tnPrevBallX = tnBallX; tnPrevBallY = tnBallY;
  tft.fillCircle((int)tnBallX, (int)tnBallY, TN_BALL_R, ST77XX_YELLOW);
}

void tennisInit() {
  tnScore = 0;
  tnLives = 3;
  tnOver = false;
  tnLastScoreDrawn = -1;
  tnLastLivesDrawn = -1;

  tft.fillScreen(tennisBg());
  drawBackButton();
  tft.drawFastHLine(0, 30, SCREEN_W, RGB(50, 70, 50));
  tennisDrawNet();

  tnPlayerX = (SCREEN_W - TN_PADDLE_W) / 2;
  tnPrevPlayerX = tnPlayerX;
  tft.fillRect(tnPlayerX, TN_PLAYER_Y, TN_PADDLE_W, TN_PADDLE_H, ST77XX_CYAN);

  tnAiX = (SCREEN_W - TN_PADDLE_W) / 2;
  tnPrevAiX = tnAiX;
  tft.fillRect(tnAiX, TN_AI_Y, TN_PADDLE_W, TN_PADDLE_H, ST77XX_MAGENTA);

  tennisResetBall();
  tnLastTick = millis();
}

void tennisShowGameOver() {
  tnOver = true;
  saveHighScoreIfBetter("tennis", tnScore);
  uint32_t hs = loadHighScore("tennis");
  tft.fillRoundRect(20, 110, 200, 100, 10, RGB(20, 20, 30));
  tft.drawRoundRect(20, 110, 200, 100, 10, ST77XX_WHITE);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setCursor(45, 125);
  tft.print("OYUN BITTI");
  tft.setTextSize(1);
  tft.setTextColor(ST77XX_YELLOW);
  tft.setCursor(60, 155);
  tft.print("Skor: "); tft.print(tnScore);
  tft.setCursor(60, 175);
  tft.print("Rekor: "); tft.print(hs);
  tft.setTextColor(RGB(150, 150, 150));
  tft.setCursor(35, 195);
  tft.print("Menu icin dokunun");
}

void tennisUpdate() {
  if (backButtonTapped()) { returnToMenu(); return; }
  if (tnOver) { if (tapped) returnToMenu(); return; }

  uint32_t now = millis();
  if (now - tnLastTick < 16) return;
  tnLastTick = now;

  if (touched) {
    tnPlayerX = touchX - TN_PADDLE_W / 2;
    if (tnPlayerX < 0) tnPlayerX = 0;
    if (tnPlayerX > SCREEN_W - TN_PADDLE_W) tnPlayerX = SCREEN_W - TN_PADDLE_W;
  }
  if (tnPlayerX != tnPrevPlayerX) {
    tft.fillRect(tnPrevPlayerX, TN_PLAYER_Y, TN_PADDLE_W, TN_PADDLE_H, tennisBg());
    tft.fillRect(tnPlayerX, TN_PLAYER_Y, TN_PADDLE_W, TN_PADDLE_H, ST77XX_CYAN);
    tnPrevPlayerX = tnPlayerX;
  }

  int aiTarget = (int)tnBallX - TN_PADDLE_W / 2;
  if (aiTarget > tnAiX) tnAiX += min(3, aiTarget - tnAiX);
  else if (aiTarget < tnAiX) tnAiX -= min(3, tnAiX - aiTarget);
  if (tnAiX < 0) tnAiX = 0;
  if (tnAiX > SCREEN_W - TN_PADDLE_W) tnAiX = SCREEN_W - TN_PADDLE_W;
  if (tnAiX != tnPrevAiX) {
    tft.fillRect(tnPrevAiX, TN_AI_Y, TN_PADDLE_W, TN_PADDLE_H, tennisBg());
    tft.fillRect(tnAiX, TN_AI_Y, TN_PADDLE_W, TN_PADDLE_H, ST77XX_MAGENTA);
    tnPrevAiX = tnAiX;
  }

  tft.fillCircle((int)tnPrevBallX, (int)tnPrevBallY, TN_BALL_R + 1, tennisBg());

  tnBallX += tnBallVX;
  tnBallY += tnBallVY;

  if (tnBallX <= TN_BALL_R) { tnBallX = TN_BALL_R; tnBallVX = -tnBallVX; }
  if (tnBallX >= SCREEN_W - TN_BALL_R) { tnBallX = SCREEN_W - TN_BALL_R; tnBallVX = -tnBallVX; }

  // ust: AI duvari her zaman geri sekiyor (gorsel rakip)
  if (tnBallVY < 0 && tnBallY - TN_BALL_R <= TN_AI_Y + TN_PADDLE_H) {
    tnBallY = TN_AI_Y + TN_PADDLE_H + TN_BALL_R;
    tnBallVY = -tnBallVY;
  }

  // alt: oyuncu paddle'i
  if (tnBallVY > 0 && tnBallY + TN_BALL_R >= TN_PLAYER_Y && tnBallY + TN_BALL_R <= TN_PLAYER_Y + TN_PADDLE_H + 5 &&
      tnBallX >= tnPlayerX - TN_BALL_R && tnBallX <= tnPlayerX + TN_PADDLE_W + TN_BALL_R) {
    tnBallY = TN_PLAYER_Y - TN_BALL_R;
    float hitPos = (tnBallX - (tnPlayerX + TN_PADDLE_W / 2.0f)) / (TN_PADDLE_W / 2.0f);
    tnBallVX = hitPos * 3.0f;
    tnBallVY = -fabsf(tnBallVY);
    tnScore++;
    if (tnScore % 5 == 0) { tnBallVY *= 1.08f; tnBallVX *= 1.05f; }
  }

  if (tnBallY - TN_BALL_R > SCREEN_H) {
    tnLives--;
    if (tnLives <= 0) { tennisShowGameOver(); return; }
    else tennisResetBall();
  }

  tft.fillCircle((int)tnBallX, (int)tnBallY, TN_BALL_R, ST77XX_YELLOW);
  tnPrevBallX = tnBallX; tnPrevBallY = tnBallY;

  if (tnScore != tnLastScoreDrawn) {
    tnLastScoreDrawn = tnScore;
    drawHUDText(45, 8, "Skor: ", tnScore, ST77XX_WHITE);
  }
  if (tnLives != tnLastLivesDrawn) {
    tnLastLivesDrawn = tnLives;
    drawHUDText(150, 8, "Can: ", tnLives, ST77XX_RED);
  }
}
