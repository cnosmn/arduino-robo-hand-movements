# 🤖 Robot El Kontrol Sistemi

Arduino ve PCA9685 PWM sürücü kartı ile kontrol edilen insansı robot el projesi. Yumuşak ve doğal geçişler için easing algoritmaları kullanılmaktadır.

![Arduino](https://img.shields.io/badge/Arduino-00979D?style=for-the-badge&logo=Arduino&logoColor=white)
![License](https://img.shields.io/badge/License-MIT-green.svg?style=for-the-badge)

---

## 📋 İçindekiler

- [Özellikler](#-özellikler)
- [Donanım Gereksinimleri](#-donanım-gereksinimleri)
- [Bağlantı Şeması](#-bağlantı-şeması)
- [Kurulum](#-kurulum)
- [Komutlar](#-komutlar)
- [Hazır Hareketler](#-hazır-hareketler)
- [Teknik Detaylar](#-teknik-detaylar)
- [Sorun Giderme](#-sorun-giderme)

---

## ✨ Özellikler

- 🖐️ **7 Servo Motor Kontrolü** - 5 parmak + bilek hareketi
- 🎭 **20 Farklı Hazır Hareket** - Yumruk, zafer işareti, rock, el sallama ve daha fazlası
- 🌊 **Yumuşak Geçişler** - Easing algoritmaları ile insansı hareketler
- 🎹 **Senkronize Hareket** - Tüm servolar eş zamanlı çalışabilir
- 📡 **Serial Kontrol** - Bilgisayardan komut gönderme
- 🔧 **İki Farklı Robot El Desteği** - Farklı pin konfigürasyonları

---

## 🔧 Donanım Gereksinimleri

| Bileşen | Adet | Açıklama |
|---------|------|----------|
| Arduino | 1 | Uno, Nano veya Mega |
| PCA9685 | 1 | 16 Kanal PWM Servo Sürücü |
| Servo Motor | 7 | MG996R veya benzeri |
| Güç Kaynağı | 1 | 5V 3A+ (servolar için) |
| Jumper Kablo | - | Bağlantılar için |

---

## 🔌 Bağlantı Şeması

### PCA9685 - Arduino Bağlantısı

```
PCA9685          Arduino
────────         ───────
VCC      ───────► 5V
GND      ───────► GND
SDA      ───────► A4 (SDA)
SCL      ───────► A5 (SCL)
```

### Robot El 1 - Servo Pin Atamaları

| Servo | PCA9685 Pin | Pulse Min | Pulse Max | Notlar |
|-------|-------------|-----------|-----------|--------|
| Baş Parmak Yanal | 12 | 800 | 1800 | 1800 = kapalı |
| Baş Parmak Dikey | 13 | 500 | 2500 | 2500 = kapalı |
| İşaret Parmak | 10 | 500 | 2500 | 500 = kapalı |
| Orta Parmak | 15 | 500 | 2500 | 500 = kapalı |
| Yüzük Parmak | 11 | 500 | 2500 | 500 = kapalı |
| Serçe Parmak | 14 | 500 | 2500 | 500 = kapalı |
| Bilek | 9 | 500 | 2500 | Sağ-sol hareket |

### Robot El 2 - Servo Pin Atamaları

| Servo | PCA9685 Pin | Pulse Min | Pulse Max | Notlar |
|-------|-------------|-----------|-----------|--------|
| Baş Parmak Yanal | 11 | 1400 | 2200 | 2200 = kapalı |
| Baş Parmak Dikey | 15 | 500 | 2500 | 2500 = kapalı |
| İşaret Parmak | 10 | 500 | 2500 | 500 = açık ⚠️ |
| Orta Parmak | 12 | 500 | 2500 | 500 = açık ⚠️ |
| Yüzük Parmak | 14 | 500 | 2500 | 500 = açık ⚠️ |
| Serçe Parmak | 13 | 500 | 2500 | 500 = açık ⚠️ |
| Bilek | 9 | 500 | 2500 | Sağ-sol hareket |

> ⚠️ **Not:** Robot El 2'de parmakların açık/kapalı yönü tersine çevrilmiştir.

---

## 📥 Kurulum

### 1. Kütüphane Yükleme

Arduino IDE'yi açın ve kütüphaneyi yükleyin:

```
Sketch → Include Library → Manage Libraries → "Adafruit PWM" ara → Yükle
```

### 2. Kod Yükleme

1. İlgili `.ino` dosyasını Arduino IDE ile açın
2. Arduino'yu bilgisayara USB ile bağlayın
3. Doğru Port ve Board seçin
4. Upload butonuna tıklayın

### 3. Test Etme

1. Serial Monitor'ü açın
2. Baud rate: `9600` seçin
3. `0` göndererek demo sekansını başlatın

---

## 🎮 Komutlar

Serial Monitor üzerinden aşağıdaki komutları gönderin:

### Temel Hareketler

| Komut | Hareket | Açıklama |
|:-----:|---------|----------|
| `1` | Eli Aç | Tüm parmaklar açılır |
| `2` | Eli Kapat | Yumruk yapar |
| `k` | Rahat Pozisyon | Doğal duruş pozisyonu |

### El İşaretleri

| Komut | Hareket | Emoji | Açıklama |
|:-----:|---------|:-----:|----------|
| `3` | İşaretle | ☝️ | Sadece işaret parmağı açık |
| `4` | Zafer | ✌️ | İşaret + orta parmak |
| `5` | Rock | 🤘 | İşaret + serçe + baş parmak |
| `6` | Tamam | 👌 | OK işareti |
| `7` | Başparmak Yukarı | 👍 | Like işareti |
| `j` | Telefon | 🤙 | Beni ara işareti |
| `m` | Silah | 👉 | Parmak tabanca |

### Sayılar

| Komut | Hareket | Açıklama |
|:-----:|---------|----------|
| `a` | Sayı 1 | Bir parmak |
| `b` | Sayı 2 | İki parmak |
| `c` | Sayı 3 | Üç parmak |
| `d` | Sayı 4 | Dört parmak |
| `e` | Sayı 5 | Beş parmak (el açık) |

### Animasyonlar

| Komut | Hareket | Açıklama |
|:-----:|---------|----------|
| `8` | El Salla | Bilek ile sağa-sola sallama |
| `9` | Dalga | Parmaklar sırayla dalga efekti |
| `l` | Piyano Çal | Parmaklar sırayla basma hareketi |
| `f` | Parmak Şıklatma | Şıklatma benzeri hareket |

### Etkileşim Hareketleri

| Komut | Hareket | Açıklama |
|:-----:|---------|----------|
| `g` | Kavra | Nesne tutma hareketi |
| `h` | Bırak | Nesne bırakma hareketi |
| `n` | Hayır | İşaret parmağı ile hayır |
| `i` | Düşünme Pozu | Çene altı düşünme pozu |

### Demo

| Komut | Hareket | Açıklama |
|:-----:|---------|----------|
| `0` | Demo Sekansı | Tüm hareketleri sırayla gösterir |

---

## 🎭 Hazır Hareketler

### 1. Eli Aç
Tüm parmaklar ve baş parmak tamamen açık pozisyona gelir.

### 2. Eli Kapat (Yumruk)
Tüm parmaklar kapalı, yumruk pozisyonu.

### 3. İşaretle ☝️
Sadece işaret parmağı açık, diğerleri kapalı.

### 4. Zafer İşareti ✌️
İşaret ve orta parmak açık (V işareti).

### 5. Rock İşareti 🤘
İşaret parmak, serçe parmak ve baş parmak açık.

### 6. Tamam İşareti 👌
Baş parmak ve işaret parmağı birleşik, diğerleri açık.

### 7. Başparmak Yukarı 👍
Sadece baş parmak açık ve yukarı bakıyor.

### 8. El Salla 👋
El açık pozisyonda, bilek sağa-sola sallanır.

### 9. Dalga Hareketi
Parmaklar serçeden başlayarak sırayla dalga efekti yapar.

### 10. Sayı Gösterme (1-5)
İstenilen sayıda parmak açılır.

### 11. Parmak Şıklatma
Orta parmak ve baş parmak ile şıklatma hareketi.

### 12. Kavrama
El açılır, sonra yavaşça kapanır (bir şey tutuyor gibi).

### 13. Bırakma
El sıralı şekilde açılır.

### 14. Düşünme Pozu
Parmaklar yarı bükük, düşünür pozisyonu.

### 15. Telefon İşareti 🤙
Baş parmak ve serçe parmak açık.

### 16. Rahat Pozisyon
Parmaklar hafif bükük, doğal duruş.

### 17. Piyano Çal 🎹
Parmaklar sırayla aşağı-yukarı hareket eder.

### 18. Silah İşareti 👉
İşaret parmak ve baş parmak açık, ateş etme animasyonu.

### 19. Hayır İşareti
İşaret parmağı açık, bilek sağa-sola sallanır.

### 20. Demo Sekansı
Tüm hareketleri sırasıyla gösterir.

---

## 🔬 Teknik Detaylar

### Easing Fonksiyonları

Kod, insansı ve doğal hareketler için 4 farklı easing algoritması içerir:

| Fonksiyon | Kullanım Alanı |
|-----------|----------------|
| `easeInOutCubic()` | Yumuşak başlangıç ve bitiş (varsayılan) |
| `easeOutQuad()` | Sadece yumuşak bitiş |
| `easeInQuad()` | Sadece yumuşak başlangıç |
| `easeOutElastic()` | Elastik/doğal hareket hissi |

### Hareket Sistemi

```cpp
// Tek servo için yumuşak hareket
yumusakHareket(servoIndex, hedefPulse, sure, easingFunc);

// Tüm servoları eş zamanlı hareket ettirme
cokluYumusakHareket(hedeflerDizisi, sure);

// Sıralı parmak hareketi (dalga efekti)
siraliParmakHareketi(kapat, gecikme);
```

---

## ❗ Sorun Giderme

### Servolar Hareket Etmiyor

- [ ] PCA9685'in V+ terminaline harici güç bağlı mı?
- [ ] I2C kabloları (SDA/SCL) doğru bağlı mı?
- [ ] Servo kabloları doğru pinlere takılı mı?

### Servolar Titriyor

- [ ] Güç kaynağı yeterli akım sağlıyor mu? (min 3A önerilir)
- [ ] Tüm GND bağlantıları ortak mı?

### Hareketler Çok Hızlı/Yavaş

Kod içinde şu değerleri ayarlayın:
```cpp
#define HAREKET_HIZI    15   // Düşük = hızlı
```

Veya fonksiyon çağrılarında süre parametresini değiştirin:
```cpp
yumusakHareket(IDX_ISARET, ISARET_ACIK, 500); // 500ms süre
```

### Parmak Limitleri Yanlış

Her servo için pulse değerlerini kalibre edin:
```cpp
#define ISARET_KAPALI   500   // Kapalı pozisyon
#define ISARET_ACIK     2500  // Açık pozisyon
```

---

## 📁 Proje Yapısı

```
robo_hand_basics/
├── README.md                 # Bu dosya
├── robot_hand/              
│   ├── robot_hand.ino        # Robot El 1 kodu
│   └── README.md             # Robot El 1 dokümantasyonu
└── robot_hand_2/            
    └── robot_hand_2.ino      # Robot El 2 kodu
```

---

## 🤝 Katkıda Bulunma

1. Bu repoyu fork edin
2. Feature branch oluşturun (`git checkout -b feature/YeniOzellik`)
3. Değişikliklerinizi commit edin (`git commit -m 'Yeni özellik eklendi'`)
4. Branch'inizi push edin (`git push origin feature/YeniOzellik`)
5. Pull Request açın

---

<p align="center">
  Made with ❤️ for robotics enthusiasts
</p>

