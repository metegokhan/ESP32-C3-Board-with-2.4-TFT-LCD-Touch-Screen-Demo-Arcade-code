// Estardyn ESP32-C3 2.4" TFT (ST7789) touch arcade - main sketch
// Donanim: SPI_MODE3, CS=-1, DC=10, RST=8, SCLK=6, MOSI=7, BL=0(HIGH=acik)
// Touch: CST816-family @ I2C 0x15, SDA=4, SCL=5, RST=2
// Kalibrasyon: dispX = 240 - rawX, dispY = 320 - rawY

#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <SPI.h>
#include <Wire.h>
#include <Preferences.h>
#include <esp_sleep.h>

// ---- Donanim pinleri ----
#define TFT_CS   -1
#define TFT_DC   10
#define TFT_RST  8
#define TFT_SCLK 6
#define TFT_MOSI 7
#define TFT_BL   0

#define TP_SDA     4
#define TP_SCL     5
#define TP_RST     2
#define TOUCH_ADDR 0x15

#define SCREEN_W 240
#define SCREEN_H 320

Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);
Preferences prefs;

#define RGB(r,g,b) tft.color565((r),(g),(b))

// ---- Uygulama durumu ----
enum AppState { STATE_MENU, STATE_MOLE, STATE_BREAKER, STATE_TENNIS, STATE_DINO, STATE_DRAW, STATE_MATH };
AppState currentState = STATE_MENU;

// ---- Ortak dokunma durumu ----
bool touched = false;
bool prevTouchedGlobal = false;
bool tapped = false;
uint16_t touchX = 0, touchY = 0;

// ---- helpers.ino ----
bool readTouchRaw(uint16_t &x, uint16_t &y);
void pollTouch();
bool pointInRect(int px, int py, int rx, int ry, int rw, int rh);
void drawBackButton();
bool backButtonTapped();
uint32_t loadHighScore(const char* key);
void saveHighScoreIfBetter(const char* key, uint32_t score);
void drawHUDText(int x, int y, const char* label, int value, uint16_t color);

// ---- menu.ino ----
void drawMenu();
void handleMenuTouch();
void enterStandbyMode();

// ---- game_mole.ino ----
void moleInit();
void moleUpdate();

// ---- game_breaker.ino ----
void breakerInit();
void breakerUpdate();

// ---- game_tennis.ino ----
void tennisInit();
void tennisUpdate();

// ---- game_dino.ino ----
void dinoInit();
void dinoUpdate();

// ---- game_draw.ino ----
void drawAppInit();
void drawAppUpdate();

// ---- game_math.ino ----
void mathInit();
void mathUpdate();

void returnToMenu() {
  currentState = STATE_MENU;
  drawMenu();
}

void setup() {
  Serial.begin(115200);
  delay(300);

  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);

  SPI.begin(TFT_SCLK, -1, TFT_MOSI, -1);
  tft.init(SCREEN_W, SCREEN_H, SPI_MODE3);
  tft.setSPISpeed(20000000);
  tft.setRotation(0);
  tft.setTextWrap(false);
  tft.fillScreen(ST77XX_BLACK);

  pinMode(TP_RST, OUTPUT);
  digitalWrite(TP_RST, LOW);
  delay(20);
  digitalWrite(TP_RST, HIGH);
  delay(100);
  Wire.begin(TP_SDA, TP_SCL, 100000);

  randomSeed(esp_random());

  drawMenu();
}

void loop() {
  pollTouch();

  switch (currentState) {
    case STATE_MENU:    handleMenuTouch(); break;
    case STATE_MOLE:    moleUpdate();      break;
    case STATE_BREAKER: breakerUpdate();   break;
    case STATE_TENNIS:  tennisUpdate();    break;
    case STATE_DINO:    dinoUpdate();      break;
    case STATE_DRAW:    drawAppUpdate();   break;
    case STATE_MATH:    mathUpdate();      break;
  }
}
