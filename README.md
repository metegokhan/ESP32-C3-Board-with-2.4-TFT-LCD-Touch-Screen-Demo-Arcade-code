# ESP32-C3 Board with 2.4" TFT LCD Touch Screen — Demo Arcade

Estardyn ESP32-C3 2.4" TFT Touch board üzerinde çalışan, dokunmatik menülü mini arcade sistemi: 4 oyun + 1 serbest çizim uygulaması.

![platform](https://img.shields.io/badge/platform-ESP32--C3-blue) ![display](https://img.shields.io/badge/display-ST7789%20240x320-orange) ![touch](https://img.shields.io/badge/touch-CST816-green)

## İçindekiler

- 🐹 **Köstebek** — 30 saniyelik köstebek vurma turu, 3x3 delik
- 🧱 **Brick Breaker** — parmakla sürüklenen paddle, tuğla kırma, 3 can
- 🎾 **Tenis** — Pong tarzı, üstte rakip, altta oyuncu, rally skoru
- 🦖 **Dino Run** — zıplayarak kaktüslerden kaçma, artan hız
- ➕ **Matematik** — 4 modlu (Toplama-Çıkarma, Çarpma-Bölme, 4 İşlem, 2 Bilinmeyenli Denklem) çoktan seçmeli dokunmatik matematik oyunu
- 🎨 **Çizim** — 8 renkli palet, silgi ve temizle ile serbest çizim
- ⏻ **Bekleme / Standby Modu** — Ana menüdeki güç butonu ile ekran ve arka aydınlatma kapanır, ESP32-C3 Light Sleep moduna geçer, ekrana dokunulduğunda uyanır.

Tüm ekranlar arasında geçiş bir ana menüden yapılır; her oyunda yüksek skorlar cihazın flash hafızasında (NVS/`Preferences`) kalıcı olarak saklanır.

## Donanım

- **Board**: Estardyn ESP32-C3 2.4" TFT LCD Touch Screen (ESP32-C3F4, ST7789 driver, 240x320, CST816-family touch @ I2C 0x15)
- `arduino-cli` ile flash edilir (FQBN: `esp32:esp32:esp32c3:CDCOnBoot=cdc`)

### Doğrulanmış pin haritası (board'un basılı manuelinden farklı yerler not edildi)

| Fonksiyon | GPIO | Not |
|---|---|---|
| LCD SCLK | 6 | |
| LCD MOSI | 7 | board'da "SDI" yazar |
| LCD DC | 10 | board'da yanıltıcı şekilde "SDA" yazar |
| LCD RESET | 8 | |
| LCD CS | -1 (sabit GND) | GPIO ile kontrol edilmez |
| LCD Backlight | 0 | HIGH = açık |
| Touch SDA | 4 | |
| Touch SCL | **5** | **manuel yanlış: GPIO3 yazıyor, gerçeği GPIO5** |
| Touch RESET | 2 | |
| Touch I2C adresi | 0x15 | CST816 ailesi |

### Kritik yazılım ayarları

- `tft.init(240, 320, SPI_MODE3)` — **SPI_MODE0 (varsayılan) ile ekran tamamen siyah kalıyor**, mutlaka MODE3 kullanılmalı. Backlight açık, kod çökmeden çalışıyor ama ekranda hiçbir şey görünmüyorsa kök neden genelde budur (SPI clock polarity/phase).
- `CDCOnBoot=cdc` board seçeneği açılmadan `Serial.print()` çıktısı USB'ye değil UART0 (TXO/RXO) pinlerine gidiyor — debug için mutlaka bu FQBN seçeneğiyle derlenmeli.
- Dokunma kalibrasyonu: `dispX = 240 - rawX`, `dispY = 320 - rawY` (her iki eksen de ham veriye göre ters/mirror; swap gerekmiyor).

## Kurulum / Derleme

Gerekli kütüphaneler (Arduino Library Manager veya `arduino-cli lib install`):
- `Adafruit GFX Library`
- `Adafruit ST7735 and ST7789 Library`
- (`Wire`, `SPI`, `Preferences` ESP32 core'un parçası, ayrıca kurulum gerekmez)

```bash
arduino-cli core install esp32:esp32
arduino-cli lib install "Adafruit GFX Library" "Adafruit ST7735 and ST7789 Library"

arduino-cli compile --fqbn "esp32:esp32:esp32c3:CDCOnBoot=cdc" esp32c3_arcade
arduino-cli upload -p COM8 --fqbn "esp32:esp32:esp32c3:CDCOnBoot=cdc" esp32c3_arcade
```

Arduino IDE kullanıyorsanız: **Tools > Board > ESP32C3 Dev Module**, **Tools > USB CDC On Boot > Enabled** seçin, `esp32c3_arcade/esp32c3_arcade.ino` dosyasını açıp yükleyin.

## Proje yapısı

`esp32c3_arcade/` — tek Arduino sketch, çoklu tab dosyası:

| Dosya | İçerik |
|---|---|
| `esp32c3_arcade.ino` | Donanım init, global state machine (`AppState`), `setup()`/`loop()`, fonksiyon prototipleri |
| `helpers.ino` | Dokunma okuma + kalibrasyon (`readTouchRaw`), geri butonu, yüksek skor (NVS/Preferences) yardımcıları |
| `menu.ino` | Ana menü: kutucuklar, vektör ikonlar, dokunma yönlendirme |
| `game_mole.ino` | Köstebek oyunu |
| `game_breaker.ino` | Brick Breaker |
| `game_tennis.ino` | Tenis/Pong |
| `game_dino.ino` | Dino Run |
| `game_math.ino` | Dokunmatik Matematik Oyunu (4 mod, seviye, sure cubugu, can sistemi) |
| `game_draw.ino` | Serbest çizim uygulaması |

## Ortak mimari

- `currentState` (enum `AppState`) hangi ekranın aktif olduğunu tutar: `STATE_MENU`, `STATE_MOLE`, `STATE_BREAKER`, `STATE_TENNIS`, `STATE_DINO`, `STATE_DRAW`.
- `loop()` her turda `pollTouch()` çağırır (global `touched`, `tapped` [kenar tetiklemeli tek dokunuş], `touchX/Y` günceller), sonra `currentState`'e göre ilgili `xxxUpdate()` fonksiyonunu çağırır.
- Her ekran kendi `xxxInit()` (menüden girişte tam ekran çizer) ve `xxxUpdate()` (her `loop()` turunda çağrılır, kendi iç zamanlamasını `millis()` ile yönetir) fonksiyonlarına sahip.
- Performans için hiçbir ekran her karede tam ekranı silmiyor (Dino Run hariç — o sabit bir "bant" alanını temizleyip yeniden çiziyor); top/paddle gibi hareketli nesneler *eski konumunu arka plan rengiyle silip yeni konumunu çiziyor* şeklinde çalışıyor. Bu, SPI bant genişliği sınırlı olduğu için gerekliydi.
- Yüksek skorlar `Preferences` (ESP32 NVS, flash'ta kalıcı) ile `"arcade"` namespace'i altında saklanıyor — güç kesilse de kalıcı.
- Her oyun ekranının sol üstünde ortak bir "◄" geri butonu var (`drawBackButton()` / `backButtonTapped()`), her an menüye dönmeyi sağlıyor.

## Bilinen sınırlamalar / geliştirilebilecek noktalar

- **Tenis**: üstteki rakip (AI) paddle şu an kozmetik — top ona her zaman geri sekiyor, gerçek "kaçırma" mantığı yok.
- **Çizim uygulaması**: çizim kaydedilmiyor, sadece ekranda kalıcı; menüye dönüp tekrar girildiğinde tuval sıfırlanır. Kalıcı kayıt istenirse SD kart modülü (board üzerindeki soket) kullanılabilir.
- **Dino Run**: engeller tek tip; farklı engel türleri eklenebilir.
- **Breaker**: tek seviye; power-up yok.
- **Köstebek**: zamanla artan zorluk yok.
- Ses/haptik geri bildirim yok.
- Ekran her zaman portrait (240x320, rotation 0); landscape'e geçilirse touch kalibrasyonu yeniden yapılmalı.

## Debug ipuçları (aynı board için tekrar sorun çıkarsa)

- Seri çıktı görünmüyorsa: `CDCOnBoot=cdc` FQBN seçeneğinin derlemede kullanıldığından emin olun.
- Ekran siyah kalırsa: `SPI_MODE3` kullanıldığından, backlight `GPIO0=HIGH` olduğundan emin olun.
- Touch çalışmazsa: I2C adresi 0x15 olmalı (`Wire.begin(4,5,100000)` ile scan edin); dokunma konumu "ters" geliyorsa `dispX = 240 - rawX, dispY = 320 - rawY` formülünü kontrol edin.

## Lisans

Bu proje kişisel/eğitim amaçlı bir demo olarak paylaşılmıştır.
