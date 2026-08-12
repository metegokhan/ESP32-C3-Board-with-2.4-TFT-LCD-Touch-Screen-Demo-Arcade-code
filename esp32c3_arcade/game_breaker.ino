// Brick Breaker: parmakla surgulenen paddle, tuglalari kirarak skor yap

#define BRICK_ROWS 5
#define BRICK_COLS 6
#define BRICK_W 36
#define BRICK_H 14
#define BRICK_GAP 3
#define BRICK_TOP 40
#define BRICK_LEFT 4

#define PADDLE_W 50
#define PADDLE_H 8
#define PADDLE_Y 302
#define BALL_R 4

#define BREAKER_BG_R 10
#define BREAKER_BG_G 10
#define BREAKER_BG_B 30

bool breakerBricks[BRICK_ROWS][BRICK_COLS];
float ballX, ballY, ballVX, ballVY, prevBallX, prevBallY;
int paddleX, prevPaddleX;
int breakerScore, breakerLives;
bool breakerOver, breakerWin;
uint32_t breakerLastTick;
int breakerLastScoreDrawn, breakerLastLivesDrawn;

uint16_t breakerBg() { return RGB(BREAKER_BG_R, BREAKER_BG_G, BREAKER_BG_B); }

void breakerDrawBrick(int row, int col) {
  int bx = BRICK_LEFT + col * (BRICK_W + BRICK_GAP);
  int by = BRICK_TOP + row * (BRICK_H + BRICK_GAP);
  uint16_t rowColors[BRICK_ROWS] = { ST77XX_RED, RGB(255,140,0), ST77XX_YELLOW, ST77XX_GREEN, ST77XX_CYAN };
  if (breakerBricks[row][col]) {
    tft.fillRect(bx, by, BRICK_W, BRICK_H, rowColors[row]);
  } else {
    tft.fillRect(bx, by, BRICK_W, BRICK_H, breakerBg());
  }
}

void breakerResetBall() {
  ballX = 120; ballY = PADDLE_Y - 10;
  ballVX = (random(0, 2) ? 1.6f : -1.6f);
  ballVY = -2.0f;
  prevBallX = ballX; prevBallY = ballY;
  tft.fillCircle((int)ballX, (int)ballY, BALL_R, ST77XX_YELLOW);
}

void breakerInit() {
  breakerScore = 0;
  breakerLives = 3;
  breakerOver = false;
  breakerWin = false;
  breakerLastScoreDrawn = -1;
  breakerLastLivesDrawn = -1;

  tft.fillScreen(breakerBg());
  drawBackButton();

  for (int r = 0; r < BRICK_ROWS; r++)
    for (int c = 0; c < BRICK_COLS; c++) {
      breakerBricks[r][c] = true;
      breakerDrawBrick(r, c);
    }

  paddleX = (SCREEN_W - PADDLE_W) / 2;
  prevPaddleX = paddleX;
  tft.fillRect(paddleX, PADDLE_Y, PADDLE_W, PADDLE_H, ST77XX_WHITE);

  breakerResetBall();
  breakerLastTick = millis();
}

void breakerShowGameOver(bool win) {
  breakerOver = true;
  saveHighScoreIfBetter("breaker", breakerScore);
  uint32_t hs = loadHighScore("breaker");
  tft.fillRoundRect(20, 110, 200, 100, 10, RGB(20, 20, 30));
  tft.drawRoundRect(20, 110, 200, 100, 10, ST77XX_WHITE);
  tft.setTextColor(win ? ST77XX_GREEN : ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setCursor(win ? 55 : 45, 125);
  tft.print(win ? "KAZANDIN!" : "OYUN BITTI");
  tft.setTextSize(1);
  tft.setTextColor(ST77XX_YELLOW);
  tft.setCursor(60, 155);
  tft.print("Skor: "); tft.print(breakerScore);
  tft.setCursor(60, 175);
  tft.print("Rekor: "); tft.print(hs);
  tft.setTextColor(RGB(150, 150, 150));
  tft.setCursor(35, 195);
  tft.print("Menu icin dokunun");
}

void breakerUpdate() {
  if (backButtonTapped()) { returnToMenu(); return; }
  if (breakerOver) { if (tapped) returnToMenu(); return; }

  uint32_t now = millis();
  if (now - breakerLastTick < 16) return;
  breakerLastTick = now;

  if (touched) {
    paddleX = touchX - PADDLE_W / 2;
    if (paddleX < 0) paddleX = 0;
    if (paddleX > SCREEN_W - PADDLE_W) paddleX = SCREEN_W - PADDLE_W;
  }
  if (paddleX != prevPaddleX) {
    tft.fillRect(prevPaddleX, PADDLE_Y, PADDLE_W, PADDLE_H, breakerBg());
    tft.fillRect(paddleX, PADDLE_Y, PADDLE_W, PADDLE_H, ST77XX_WHITE);
    prevPaddleX = paddleX;
  }

  tft.fillCircle((int)prevBallX, (int)prevBallY, BALL_R + 1, breakerBg());

  ballX += ballVX;
  ballY += ballVY;

  if (ballX <= BALL_R) { ballX = BALL_R; ballVX = -ballVX; }
  if (ballX >= SCREEN_W - BALL_R) { ballX = SCREEN_W - BALL_R; ballVX = -ballVX; }
  if (ballY <= BALL_R) { ballY = BALL_R; ballVY = -ballVY; }

  if (ballVY > 0 && ballY + BALL_R >= PADDLE_Y && ballY + BALL_R <= PADDLE_Y + PADDLE_H + 5 &&
      ballX >= paddleX - BALL_R && ballX <= paddleX + PADDLE_W + BALL_R) {
    ballY = PADDLE_Y - BALL_R;
    float hitPos = (ballX - (paddleX + PADDLE_W / 2.0f)) / (PADDLE_W / 2.0f);
    ballVX = hitPos * 3.0f;
    ballVY = -fabsf(ballVY);
    if (fabsf(ballVY) < 1.8f) ballVY = -1.8f;
  }

  bool brickHit = false;
  for (int r = 0; r < BRICK_ROWS && !brickHit; r++) {
    for (int c = 0; c < BRICK_COLS; c++) {
      if (!breakerBricks[r][c]) continue;
      int bx = BRICK_LEFT + c * (BRICK_W + BRICK_GAP);
      int by = BRICK_TOP + r * (BRICK_H + BRICK_GAP);
      if (ballX + BALL_R >= bx && ballX - BALL_R <= bx + BRICK_W &&
          ballY + BALL_R >= by && ballY - BALL_R <= by + BRICK_H) {
        breakerBricks[r][c] = false;
        breakerDrawBrick(r, c);
        ballVY = -ballVY;
        breakerScore += 10;
        brickHit = true;
        break;
      }
    }
  }

  if (ballY - BALL_R > SCREEN_H) {
    breakerLives--;
    if (breakerLives <= 0) {
      breakerShowGameOver(false);
      return;
    } else {
      breakerResetBall();
    }
  }

  int activeCount = 0;
  for (int r = 0; r < BRICK_ROWS; r++)
    for (int c = 0; c < BRICK_COLS; c++)
      if (breakerBricks[r][c]) activeCount++;
  if (activeCount == 0) { breakerShowGameOver(true); return; }

  tft.fillCircle((int)ballX, (int)ballY, BALL_R, ST77XX_YELLOW);
  prevBallX = ballX; prevBallY = ballY;

  if (breakerScore != breakerLastScoreDrawn) {
    breakerLastScoreDrawn = breakerScore;
    drawHUDText(45, 8, "Skor: ", breakerScore, ST77XX_WHITE);
  }
  if (breakerLives != breakerLastLivesDrawn) {
    breakerLastLivesDrawn = breakerLives;
    drawHUDText(150, 8, "Can: ", breakerLives, ST77XX_RED);
  }
}
