// Kostebek oyunu: 3x3 delik, rastgele kostebek cikar, dokunarak vur

#define MOLE_COUNT 9
#define MOLE_RADIUS 26
#define MOLE_GAME_MS 30000

struct MoleHole { int x, y; bool active; uint32_t popTime; uint32_t duration; };
MoleHole moles[MOLE_COUNT];

int moleScore = 0;
int moleActiveIdx = -1;
uint32_t moleNextSpawn = 0;
uint32_t moleEndTime = 0;
bool moleGameOver = false;
int moleLastDrawnScore = -1;
int moleLastDrawnSec = -1;

void moleDrawHoleBg(int i) {
  tft.fillCircle(moles[i].x, moles[i].y, MOLE_RADIUS, RGB(40, 28, 15));
  tft.drawCircle(moles[i].x, moles[i].y, MOLE_RADIUS, RGB(70, 50, 25));
}

void moleInit() {
  moleScore = 0;
  moleActiveIdx = -1;
  moleGameOver = false;
  moleLastDrawnScore = -1;
  moleLastDrawnSec = -1;

  tft.fillScreen(RGB(10, 30, 15));
  drawBackButton();
  tft.setTextSize(1);

  int idx = 0;
  for (int r = 0; r < 3; r++) {
    for (int c = 0; c < 3; c++) {
      moles[idx].x = 40 + c * 80;
      moles[idx].y = 100 + r * 75;
      moles[idx].active = false;
      moleDrawHoleBg(idx);
      idx++;
    }
  }

  moleEndTime = millis() + MOLE_GAME_MS;
  moleNextSpawn = millis() + 500;
}

void moleShowGameOver() {
  moleGameOver = true;
  uint32_t hs = loadHighScore("mole");
  saveHighScoreIfBetter("mole", moleScore);
  tft.fillRoundRect(20, 110, 200, 100, 10, RGB(20, 20, 30));
  tft.drawRoundRect(20, 110, 200, 100, 10, ST77XX_WHITE);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setCursor(45, 125);
  tft.print("SURE BITTI");
  tft.setTextSize(1);
  tft.setCursor(60, 155);
  tft.setTextColor(ST77XX_YELLOW);
  tft.print("Skor: ");
  tft.print(moleScore);
  tft.setCursor(60, 175);
  uint32_t best = moleScore > (int)hs ? moleScore : hs;
  tft.print("Rekor: ");
  tft.print(best);
  tft.setTextColor(RGB(150,150,150));
  tft.setCursor(35, 195);
  tft.print("Menu icin dokunun");
}

void moleUpdate() {
  if (backButtonTapped()) { returnToMenu(); return; }

  if (moleGameOver) {
    if (tapped) returnToMenu();
    return;
  }

  uint32_t now = millis();

  if (now >= moleEndTime) {
    if (moleActiveIdx >= 0) { moles[moleActiveIdx].active = false; moleDrawHoleBg(moleActiveIdx); moleActiveIdx = -1; }
    moleShowGameOver();
    return;
  }

  if (moleActiveIdx >= 0 && now - moles[moleActiveIdx].popTime > moles[moleActiveIdx].duration) {
    moles[moleActiveIdx].active = false;
    moleDrawHoleBg(moleActiveIdx);
    moleActiveIdx = -1;
    moleNextSpawn = now + random(250, 600);
  }

  if (moleActiveIdx < 0 && now >= moleNextSpawn) {
    moleActiveIdx = random(0, MOLE_COUNT);
    moles[moleActiveIdx].active = true;
    moles[moleActiveIdx].popTime = now;
    moles[moleActiveIdx].duration = random(650, 1100);
    tft.fillCircle(moles[moleActiveIdx].x, moles[moleActiveIdx].y - 4, 18, RGB(150, 105, 60));
    tft.fillCircle(moles[moleActiveIdx].x - 6, moles[moleActiveIdx].y - 8, 2, ST77XX_BLACK);
    tft.fillCircle(moles[moleActiveIdx].x + 6, moles[moleActiveIdx].y - 8, 2, ST77XX_BLACK);
    tft.fillCircle(moles[moleActiveIdx].x, moles[moleActiveIdx].y - 1, 2, RGB(80, 40, 20));
  }

  if (tapped && moleActiveIdx >= 0) {
    int dx = touchX - moles[moleActiveIdx].x;
    int dy = touchY - moles[moleActiveIdx].y;
    if (dx * dx + dy * dy <= MOLE_RADIUS * MOLE_RADIUS) {
      moleScore++;
      moles[moleActiveIdx].active = false;
      moleDrawHoleBg(moleActiveIdx);
      moleActiveIdx = -1;
      moleNextSpawn = now + random(200, 500);
    }
  }

  if (moleScore != moleLastDrawnScore) {
    moleLastDrawnScore = moleScore;
    drawHUDText(45, 8, "Skor: ", moleScore, ST77XX_WHITE);
  }
  int secLeft = (moleEndTime - now) / 1000;
  if (secLeft != moleLastDrawnSec) {
    moleLastDrawnSec = secLeft;
    drawHUDText(150, 8, "Sure: ", secLeft, ST77XX_CYAN);
  }
}
