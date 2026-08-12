// Dino Run: zipla, kaktuslerden kac, hayatta kaldikca skor artar

#define DINO_GROUND_Y 260
#define DINO_BAND_TOP 148
#define DINO_BAND_BOTTOM 272
#define DINO_X 30
#define DINO_W 20
#define DINO_H 24
#define DINO_MAX_OBS 4

struct DinoObstacle { float x; int w, h; bool active; };
DinoObstacle dinoObs[DINO_MAX_OBS];

float dinoY, dinoVY;
bool dinoJumping;
bool dinoOver;
uint32_t dinoStartTime;
uint32_t dinoNextSpawn;
uint32_t dinoLastTick;
int dinoScore;
int dinoLastScoreDrawn;
float dinoSpeed;

uint16_t dinoSky() { return RGB(20, 24, 40); }

void dinoInit() {
  dinoY = DINO_GROUND_Y - DINO_H;
  dinoVY = 0;
  dinoJumping = false;
  dinoOver = false;
  dinoScore = 0;
  dinoLastScoreDrawn = -1;
  dinoSpeed = 2.6f;
  dinoStartTime = millis();
  dinoNextSpawn = millis() + 900;
  dinoLastTick = millis();

  for (int i = 0; i < DINO_MAX_OBS; i++) dinoObs[i].active = false;

  tft.fillScreen(RGB(10, 10, 20));
  drawBackButton();
  tft.setTextColor(RGB(150, 150, 150));
  tft.setTextSize(1);
  tft.setCursor(60, 60);
  tft.print("Ziplamak icin dokun");

  tft.fillRect(0, DINO_BAND_TOP, SCREEN_W, DINO_BAND_BOTTOM - DINO_BAND_TOP, dinoSky());
  tft.drawFastHLine(0, DINO_GROUND_Y, SCREEN_W, RGB(90, 90, 100));
}

void dinoShowGameOver() {
  dinoOver = true;
  saveHighScoreIfBetter("dino", dinoScore);
  uint32_t hs = loadHighScore("dino");
  tft.fillRoundRect(20, 100, 200, 110, 10, RGB(20, 20, 30));
  tft.drawRoundRect(20, 100, 200, 110, 10, ST77XX_WHITE);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setCursor(45, 115);
  tft.print("OYUN BITTI");
  tft.setTextSize(1);
  tft.setTextColor(ST77XX_YELLOW);
  tft.setCursor(60, 148);
  tft.print("Skor: "); tft.print(dinoScore);
  tft.setCursor(60, 168);
  tft.print("Rekor: "); tft.print(hs);
  tft.setTextColor(RGB(150, 150, 150));
  tft.setCursor(35, 190);
  tft.print("Menu icin dokunun");
}

void dinoUpdate() {
  if (backButtonTapped()) { returnToMenu(); return; }
  if (dinoOver) { if (tapped) returnToMenu(); return; }

  uint32_t now = millis();
  if (now - dinoLastTick < 20) return;
  dinoLastTick = now;

  if (tapped && !dinoJumping) {
    dinoVY = -6.5f;
    dinoJumping = true;
  }

  if (dinoJumping) {
    dinoVY += 0.35f;
    dinoY += dinoVY;
    if (dinoY >= DINO_GROUND_Y - DINO_H) {
      dinoY = DINO_GROUND_Y - DINO_H;
      dinoVY = 0;
      dinoJumping = false;
    }
  }

  uint32_t elapsed = now - dinoStartTime;
  dinoScore = elapsed / 100;
  dinoSpeed = 2.6f + (elapsed / 8000) * 0.4f;
  if (dinoSpeed > 6.0f) dinoSpeed = 6.0f;

  if (now >= dinoNextSpawn) {
    for (int i = 0; i < DINO_MAX_OBS; i++) {
      if (!dinoObs[i].active) {
        dinoObs[i].active = true;
        dinoObs[i].w = random(8, 16);
        dinoObs[i].h = random(16, 30);
        dinoObs[i].x = SCREEN_W + 4;
        break;
      }
    }
    dinoNextSpawn = now + random(900, 1700);
  }

  bool collided = false;
  for (int i = 0; i < DINO_MAX_OBS; i++) {
    if (!dinoObs[i].active) continue;
    dinoObs[i].x -= dinoSpeed;
    if (dinoObs[i].x + dinoObs[i].w < 0) { dinoObs[i].active = false; continue; }

    int ox = (int)dinoObs[i].x, ow = dinoObs[i].w, oh = dinoObs[i].h;
    int oy = DINO_GROUND_Y - oh;
    int dx = DINO_X + 3, dw = DINO_W - 6, dyv = (int)dinoY + 2, dh = DINO_H - 4;
    if (dx < ox + ow && dx + dw > ox && dyv < oy + oh && dyv + dh > oy) {
      collided = true;
    }
  }

  // band'i temizle ve yeniden ciz
  tft.fillRect(0, DINO_BAND_TOP, SCREEN_W, DINO_BAND_BOTTOM - DINO_BAND_TOP, dinoSky());
  tft.drawFastHLine(0, DINO_GROUND_Y, SCREEN_W, RGB(90, 90, 100));

  for (int i = 0; i < DINO_MAX_OBS; i++) {
    if (!dinoObs[i].active) continue;
    int oy = DINO_GROUND_Y - dinoObs[i].h;
    tft.fillRect((int)dinoObs[i].x, oy, dinoObs[i].w, dinoObs[i].h, RGB(60, 170, 90));
  }

  uint16_t dinoColor = collided ? ST77XX_RED : RGB(230, 230, 235);
  tft.fillRect(DINO_X, (int)dinoY, DINO_W, DINO_H, dinoColor);
  tft.fillRect(DINO_X + DINO_W - 6, (int)dinoY - 6, 8, 8, dinoColor);

  if (dinoScore != dinoLastScoreDrawn) {
    dinoLastScoreDrawn = dinoScore;
    drawHUDText(45, 8, "Skor: ", dinoScore, ST77XX_WHITE);
  }

  if (collided) {
    dinoShowGameOver();
  }
}
