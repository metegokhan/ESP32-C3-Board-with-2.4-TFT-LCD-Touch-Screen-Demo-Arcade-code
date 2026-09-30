# Dokunmatik Matematik Oyunu (Math Arcade) - Oyun Mantığı ve Mimari Dokümantasyonu

Bu doküman, ESP32-C3 2.4" TFT dokunmatik ekran arcade projesine eklenen **Matematik Oyunu**nun (`game_math.ino`) kurallarını, soru üretim algoritmalarını, seviyeleme mekaniğini ve UI/UX dokunmatik mimarisini özetler.

---

## 1. Genel Bakış

- **Hedef Donanım**: ESP32-C3 / ST7789 240x320 TFT / CST816 Kapasitif Dokunmatik Kontrolcü.
- **Mimari**: Durum Makinesi (`MATH_ST_SETUP`, `MATH_ST_PLAYING`, `MATH_ST_FEEDBACK`, `MATH_ST_GAMEOVER`).
- **Giriş**: Tamamen dokunmatik ekran tabanlı buton ve kart seçimleri.
- **Kalıcı Hafıza**: En yüksek skor ESP32 NVS (Preferences) altında `"math"` anahtarıyla saklanır.

---

## 2. Oyun Modları

Oyun başlangıç ekranında dokunmatik olarak seçilebilen 4 farklı mod sunar:

| Mod Kodu | Adı | Açıklama |
|---|---|---|
| `MM_ADD_SUB` | **Toplama - Çıkarma** | İki veya üç terimli toplama ve çıkarma işlemleri. |
| `MM_MUL_DIV` | **Çarpma - Bölme** | Temel çarpım tablosundan çok terimli tam bölmelere kadar işlemler. |
| `MM_FOUR_OPS` | **4 İşlem Karışık** | İşlem önceliği (çarpma/bölme önce, sonra toplama/çıkarma) içeren sorular. |
| `MM_TWO_VAR` | **2 Bilinmeyenli Denklem** | $x$ ve $y$ bilinmeyenlerini içeren denklem sistemleri. |

---

## 3. Soru Üretim Algoritması ve Seviyeler

Oyun 1 ile 20 arasında seçilebilen başlangıç seviyesi sunar. Her 3 ardışık doğru cevapta (`mathCorrectStreak % 3 == 0`) seviye otomatik olarak 1 artar.

### 3.1. Toplama & Çıkarma (`MM_ADD_SUB`)
- **Lv 1 - 5**: 
  - Toplama: $a + b$ ($a, b \in [2, 10 + 3 \times lv]$)
  - Çıkarma: $a - b$ ($a \in [5, 15 + 4 \times lv]$, sonuç daima pozitif)
- **Lv 6 - 12**: 
  - Üçlü zincirleme: $a + b - c$ ($a, b \in [10, 35]$, $c < a+b$)
  - Büyük sayılarla toplama ve çıkarma ($a, b \in [15, 80]$).
- **Lv 13+**:
  - $a - b + c$ veya $a + b$ ($a, b \in [25, 95]$).

### 3.2. Çarpma & Bölme (`MM_MUL_DIV`)
- **Lv 1 - 5**:
  - Çarpma: $a \times b$ ($a, b \in [2, 6 + lv/2]$)
  - Bölme: $a / b$ ($a = b \times ans$, küsuratsız tam sayı).
- **Lv 6 - 12**:
  - İleri çarpma ($4..12 \times 3..10$) ve tam bölme.
  - Bileşik işlem: $(a \times b) / c$ (tam bölünecek şekilde üretilir).
- **Lv 13+**:
  - Hızlı çarpım ve bölme ($a \in [5, 15], b \in [4, 12]$).

### 3.3. Dört İşlem Karışık (`MM_FOUR_OPS`)
- **Lv 1 - 5**: $a \times b + c$ veya $a \times b - c$
- **Lv 6 - 12**: $a / b + c$, $a / b - c$ veya $a \times b - c + d$
- **Lv 13+**: Karmaşık dört işlem zinciri: $a \times b - c + d$

### 3.4. İki Bilinmeyenli Denklem (`MM_TWO_VAR`)
- **Lv 1 - 5 (Doğrudan Yerine Koyma)**:
  $$\begin{cases} x + y = A \\ y = B \end{cases} \implies x = ?$$
- **Lv 6 - 12 (Toplam & Fark Sistemi)**:
  $$\begin{cases} x + y = A \\ x - y = B \end{cases} \implies x = ? \text{ veya } y = ?$$
- **Lv 13+ (Katsayılı Denklem Sistemi)**:
  $$\begin{cases} 2x + y = A \\ x + y = B \end{cases} \implies x = ? \text{ veya } y = ?$$

---

## 4. Çoktan Seçmeli Şık Üretimi

- **Şık Sayısı**: 3 seçenek (A, B, C).
- **Yerleşim**: Rastgele bir indekse (`0, 1, 2`) doğru cevap konulur.
- **Çeldirici Mantığı**:
  - Doğru cevaba yakın, mantıklı çeldiriciler üretmek için rastgele karıştırılmış bir fark dizisi (`offsets`: $\pm 1, \pm 2, \pm 3, \pm 4, \pm 5, \pm 10$) taranır.
  - Negatif veya doğru cevaba eşit olmayan en yakın iki benzersiz sayı seçilir.

---

## 5. Puanlama, Süre ve Can Mekaniği

- **Can**: 3 kalp ile başlar. Yanlış cevapta veya süre dolduğunda 1 kalp eksilir.
- **Süre**:
  - Standart modlar: 8 saniye.
  - 2 Bilinmeyenli Denklem: 12 saniye.
  - Ekranın üst kısmında yeşil $\rightarrow$ sarı $\rightarrow$ kırmızı renk değiştiren dinamik progress bar.
- **Puan**:
  - Her doğru cevap: `10 puan` taban.
  - Süre Bonusu: Kalan süre yüzdesine göre `0 - 10 puan` ek bonus.
  - Seri (Streak): Her 3 doğru cevap seviyeyi bir üst basamağa taşır.

---

## 6. Arayüz ve Dokunmatik Kontroller

- **Geri Butonu**: Ekranın sol üst köşesindeki standart `drawBackButton()` ile her an ana menüye dönebilme.
- **Soru Kartı**:
  - `(15, 44, 210, 124)` boyutunda koyu lacivert zeminli modern kart.
  - Mod adı, işlem satırı ve sarı renkli `= ?` vurgusu.
- **Cevap Kartları**:
  - 3 adet geniş touch butonu (`w=210, h=40`): `A )`, `B )`, `C )`.
  - Seçim yapıldığında doğru şık **yeşil**, yanlış seçilen şık **kırmızı** renge bürünerek 850 ms geri bildirim animasyonu gösterilir.
- **Game Over**:
  - Toplam skor ve NVS'teki en yüksek rekor karşılaştırması.
  - `[ TEKRAR OYNA ]` ve `[ ANA MENU ]` dokunmatik butonları.
