/*
 * Robot El 2 - Kontrol Sistemi
 * PCA9685 PWM Sürücü ile İnsansı Hareketler
 * 
 * Donanım: Arduino + PCA9685
 * Servo Sayısı: 7 (5 parmak + bilek)
 * 
 * NOT: Bu ikinci robot el için pin ve pulse değerleri farklıdır!
 */

#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

// PCA9685 başlatma (varsayılan adres 0x40)
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

// ==================== SERVO PIN TANIMLARI ====================
#define BAS_PARMAK_YANAL    11
#define BAS_PARMAK_DIKEY    15
#define ISARET_PARMAK       10
#define ORTA_PARMAK         12
#define YUZUK_PARMAK        14
#define SERCE_PARMAK        13
#define BILEK               9

// ==================== PULSE DEĞERLERİ ====================
// Baş parmak yanal (1400-2200, 2200=kapalı)
#define BAS_YANAL_MIN       1400
#define BAS_YANAL_MAX       2200

// Baş parmak dikey (500-2500, 2500=kapalı)
#define BAS_DIKEY_MIN       500
#define BAS_DIKEY_MAX       2500

// İşaret parmak (500=açık, 2500=kapalı) - TERSİNE!
#define ISARET_ACIK         500
#define ISARET_KAPALI       2500

// Orta parmak (500=açık, 2500=kapalı) - TERSİNE!
#define ORTA_ACIK           500
#define ORTA_KAPALI         2500

// Yüzük parmak (500=açık, 2500=kapalı) - TERSİNE!
#define YUZUK_ACIK          500
#define YUZUK_KAPALI        2500

// Serçe parmak (500=açık, 2500=kapalı) - TERSİNE!
#define SERCE_ACIK          500
#define SERCE_KAPALI        2500

// Bilek (500-2500)
#define BILEK_MIN           500
#define BILEK_ORTA          1500
#define BILEK_MAX           2500

// ==================== ANİMASYON AYARLARI ====================
#define HAREKET_HIZI        15    // Her adımda bekleme (ms) - düşük = hızlı
#define ADIM_BOYUTU         20    // PWM adım büyüklüğü

// ==================== MEVCUT POZİSYONLAR ====================
int mevcutPozisyonlar[7] = {
  1800,  // Baş parmak yanal (orta)
  1500,  // Baş parmak dikey (orta)
  1500,  // İşaret parmak (orta)
  1500,  // Orta parmak (orta)
  1500,  // Yüzük parmak (orta)
  1500,  // Serçe parmak (orta)
  1500   // Bilek (orta)
};

// Servo indeksleri
enum ServoIndex {
  IDX_BAS_YANAL = 0,
  IDX_BAS_DIKEY,
  IDX_ISARET,
  IDX_ORTA,
  IDX_YUZUK,
  IDX_SERCE,
  IDX_BILEK
};

// Servo pinleri dizisi
const int servoPinleri[7] = {
  BAS_PARMAK_YANAL,
  BAS_PARMAK_DIKEY,
  ISARET_PARMAK,
  ORTA_PARMAK,
  YUZUK_PARMAK,
  SERCE_PARMAK,
  BILEK
};

// ==================== EASING FONKSİYONLARI ====================
// Yumuşak başlangıç ve bitiş için (ease-in-out)
float easeInOutCubic(float t) {
  return t < 0.5 ? 4 * t * t * t : 1 - pow(-2 * t + 2, 3) / 2;
}

// Sadece yumuşak bitiş (ease-out)
float easeOutQuad(float t) {
  return 1 - (1 - t) * (1 - t);
}

// Sadece yumuşak başlangıç (ease-in)
float easeInQuad(float t) {
  return t * t;
}

// Elastik efekt (doğal hareket hissi)
float easeOutElastic(float t) {
  if (t == 0 || t == 1) return t;
  float p = 0.3;
  return pow(2, -10 * t) * sin((t - p / 4) * (2 * PI) / p) + 1;
}

// ==================== TEMEL HAREKET FONKSİYONLARI ====================

// PWM pulse değerini mikrosaniyeden PCA9685 değerine çevir
int pulseToPWM(int pulse) {
  // PCA9685 4096 adımlık çözünürlük, 50Hz'de 20ms periyot
  return map(pulse, 0, 20000, 0, 4096);
}

// Tek servo için yumuşak hareket (easing ile)
void yumusakHareket(int servoIdx, int hedefPulse, int sure, float (*easingFunc)(float) = easeInOutCubic) {
  int pin = servoPinleri[servoIdx];
  int baslangic = mevcutPozisyonlar[servoIdx];
  int fark = hedefPulse - baslangic;
  
  if (fark == 0) return;
  
  int adimSayisi = sure / 10;  // 10ms'lik adımlar
  if (adimSayisi < 1) adimSayisi = 1;
  
  for (int i = 1; i <= adimSayisi; i++) {
    float t = (float)i / adimSayisi;
    float easedT = easingFunc(t);
    int yeniPozisyon = baslangic + (int)(fark * easedT);
    
    pwm.writeMicroseconds(pin, yeniPozisyon);
    mevcutPozisyonlar[servoIdx] = yeniPozisyon;
    delay(10);
  }
  
  // Son pozisyonu garantile
  pwm.writeMicroseconds(pin, hedefPulse);
  mevcutPozisyonlar[servoIdx] = hedefPulse;
}

// Birden fazla servo için eşzamanlı yumuşak hareket
void cokluYumusakHareket(int hedefler[], int sure) {
  int baslangiclar[7];
  int farklar[7];
  
  // Başlangıç değerlerini ve farkları hesapla
  for (int i = 0; i < 7; i++) {
    baslangiclar[i] = mevcutPozisyonlar[i];
    farklar[i] = hedefler[i] - baslangiclar[i];
  }
  
  int adimSayisi = sure / 10;
  if (adimSayisi < 1) adimSayisi = 1;
  
  for (int adim = 1; adim <= adimSayisi; adim++) {
    float t = (float)adim / adimSayisi;
    float easedT = easeInOutCubic(t);
    
    for (int i = 0; i < 7; i++) {
      if (farklar[i] != 0) {
        int yeniPozisyon = baslangiclar[i] + (int)(farklar[i] * easedT);
        pwm.writeMicroseconds(servoPinleri[i], yeniPozisyon);
        mevcutPozisyonlar[i] = yeniPozisyon;
      }
    }
    delay(10);
  }
  
  // Son pozisyonları garantile
  for (int i = 0; i < 7; i++) {
    pwm.writeMicroseconds(servoPinleri[i], hedefler[i]);
    mevcutPozisyonlar[i] = hedefler[i];
  }
}

// Sıralı parmak hareketi (dalga efekti)
void siraliParmakHareketi(bool kapat, int gecikme) {
  int hedef;
  
  // İşaret parmak
  hedef = kapat ? ISARET_KAPALI : ISARET_ACIK;
  yumusakHareket(IDX_ISARET, hedef, 200);
  delay(gecikme);
  
  // Orta parmak
  hedef = kapat ? ORTA_KAPALI : ORTA_ACIK;
  yumusakHareket(IDX_ORTA, hedef, 200);
  delay(gecikme);
  
  // Yüzük parmak
  hedef = kapat ? YUZUK_KAPALI : YUZUK_ACIK;
  yumusakHareket(IDX_YUZUK, hedef, 200);
  delay(gecikme);
  
  // Serçe parmak
  hedef = kapat ? SERCE_KAPALI : SERCE_ACIK;
  yumusakHareket(IDX_SERCE, hedef, 200);
  delay(gecikme);
  
  // Baş parmak (son)
  yumusakHareket(IDX_BAS_DIKEY, kapat ? BAS_DIKEY_MAX : BAS_DIKEY_MIN, 250);
}

// ==================== HAZIR HAREKETLER / JESTLER ====================

// 1. Eli tamamen aç
void eliAc() {
  Serial.println("Hareket: El Aciliyor");
  int hedefler[7] = {
    BAS_YANAL_MIN,      // Baş parmak yanal açık
    BAS_DIKEY_MIN,      // Baş parmak dikey açık
    ISARET_ACIK,        // İşaret açık
    ORTA_ACIK,          // Orta açık
    YUZUK_ACIK,         // Yüzük açık
    SERCE_ACIK,         // Serçe açık
    mevcutPozisyonlar[IDX_BILEK]  // Bilek aynı kalır
  };
  cokluYumusakHareket(hedefler, 500);
}

// 2. Eli tamamen kapat (yumruk)
void eliKapat() {
  Serial.println("Hareket: Yumruk");
  int hedefler[7] = {
    BAS_YANAL_MAX,      // Baş parmak içe
    BAS_DIKEY_MAX,      // Baş parmak kapalı
    ISARET_KAPALI,      // İşaret kapalı
    ORTA_KAPALI,        // Orta kapalı
    YUZUK_KAPALI,       // Yüzük kapalı
    SERCE_KAPALI,       // Serçe kapalı
    mevcutPozisyonlar[IDX_BILEK]
  };
  cokluYumusakHareket(hedefler, 500);
}

// 3. İşaret parmağı ile gösterme
void isaretle() {
  Serial.println("Hareket: Isaret");
  // Önce yumruk yap
  int hedefler1[7] = {
    BAS_YANAL_MAX, BAS_DIKEY_MAX,
    ISARET_KAPALI, ORTA_KAPALI, YUZUK_KAPALI, SERCE_KAPALI,
    mevcutPozisyonlar[IDX_BILEK]
  };
  cokluYumusakHareket(hedefler1, 300);
  delay(100);
  
  // Sadece işaret parmağını aç
  yumusakHareket(IDX_ISARET, ISARET_ACIK, 300);
}

// 4. Zafer işareti (V işareti)
void zaferIsareti() {
  Serial.println("Hareket: Zafer (V)");
  int hedefler[7] = {
    BAS_YANAL_MAX, BAS_DIKEY_MAX,  // Baş parmak kapalı
    ISARET_ACIK,                    // İşaret açık
    ORTA_ACIK,                      // Orta açık
    YUZUK_KAPALI,                   // Yüzük kapalı
    SERCE_KAPALI,                   // Serçe kapalı
    mevcutPozisyonlar[IDX_BILEK]
  };
  cokluYumusakHareket(hedefler, 400);
}

// 5. Rock işareti 🤘
void rockIsareti() {
  Serial.println("Hareket: Rock!");
  int hedefler[7] = {
    BAS_YANAL_MIN, BAS_DIKEY_MIN,  // Baş parmak açık/dışa
    ISARET_ACIK,                    // İşaret açık
    ORTA_KAPALI,                    // Orta kapalı
    YUZUK_KAPALI,                   // Yüzük kapalı
    SERCE_ACIK,                     // Serçe açık
    mevcutPozisyonlar[IDX_BILEK]
  };
  cokluYumusakHareket(hedefler, 400);
}

// 6. Tamam işareti (OK) 👌
void tamamIsareti() {
  Serial.println("Hareket: Tamam (OK)");
  // Baş parmak ve işaret parmağı birleşik, diğerleri açık
  int hedefler[7] = {
    1800,                           // Baş parmak yanal (orta)
    1800,                           // Baş parmak yarı kapalı
    2200,                           // İşaret yarı kapalı
    ORTA_ACIK,                      // Orta açık
    YUZUK_ACIK,                     // Yüzük açık
    SERCE_ACIK,                     // Serçe açık
    mevcutPozisyonlar[IDX_BILEK]
  };
  cokluYumusakHareket(hedefler, 400);
}

// 7. Başparmak yukarı (Like) 👍
void basparmakYukari() {
  Serial.println("Hareket: Basparmak Yukari");
  int hedefler[7] = {
    BAS_YANAL_MIN,                  // Baş parmak dışa
    BAS_DIKEY_MIN,                  // Baş parmak açık/yukarı
    ISARET_KAPALI,
    ORTA_KAPALI,
    YUZUK_KAPALI,
    SERCE_KAPALI,
    mevcutPozisyonlar[IDX_BILEK]
  };
  cokluYumusakHareket(hedefler, 400);
}

// 8. El sallama (veda)
void elSalla() {
  Serial.println("Hareket: El Sallama");
  // Önce eli aç
  eliAc();
  delay(200);
  
  // Bileği sağa sola salla
  for (int i = 0; i < 3; i++) {
    yumusakHareket(IDX_BILEK, BILEK_MIN + 300, 200, easeOutQuad);
    yumusakHareket(IDX_BILEK, BILEK_MAX - 300, 200, easeOutQuad);
  }
  yumusakHareket(IDX_BILEK, BILEK_ORTA, 200);
}

// 9. Dalga hareketi (parmaklar sırayla)
void dalgaHareketi() {
  Serial.println("Hareket: Dalga");
  // Eli aç
  eliAc();
  delay(300);
  
  // Dalga efekti - 2 kez tekrar
  for (int tekrar = 0; tekrar < 2; tekrar++) {
    // Serçeden başla
    yumusakHareket(IDX_SERCE, SERCE_KAPALI, 150, easeOutQuad);
    yumusakHareket(IDX_YUZUK, YUZUK_KAPALI, 150, easeOutQuad);
    yumusakHareket(IDX_SERCE, SERCE_ACIK, 150, easeOutQuad);
    yumusakHareket(IDX_ORTA, ORTA_KAPALI, 150, easeOutQuad);
    yumusakHareket(IDX_YUZUK, YUZUK_ACIK, 150, easeOutQuad);
    yumusakHareket(IDX_ISARET, ISARET_KAPALI, 150, easeOutQuad);
    yumusakHareket(IDX_ORTA, ORTA_ACIK, 150, easeOutQuad);
    yumusakHareket(IDX_ISARET, ISARET_ACIK, 150, easeOutQuad);
  }
}

// 10. Sayı gösterme (1-5)
void sayiGoster(int sayi) {
  Serial.print("Hareket: Sayi ");
  Serial.println(sayi);
  
  int hedefler[7] = {
    BAS_YANAL_MAX, BAS_DIKEY_MAX,  // Baş parmak varsayılan kapalı
    ISARET_KAPALI, ORTA_KAPALI, YUZUK_KAPALI, SERCE_KAPALI,
    mevcutPozisyonlar[IDX_BILEK]
  };
  
  switch(sayi) {
    case 1:
      hedefler[IDX_ISARET] = ISARET_ACIK;
      break;
    case 2:
      hedefler[IDX_ISARET] = ISARET_ACIK;
      hedefler[IDX_ORTA] = ORTA_ACIK;
      break;
    case 3:
      hedefler[IDX_ISARET] = ISARET_ACIK;
      hedefler[IDX_ORTA] = ORTA_ACIK;
      hedefler[IDX_YUZUK] = YUZUK_ACIK;
      break;
    case 4:
      hedefler[IDX_ISARET] = ISARET_ACIK;
      hedefler[IDX_ORTA] = ORTA_ACIK;
      hedefler[IDX_YUZUK] = YUZUK_ACIK;
      hedefler[IDX_SERCE] = SERCE_ACIK;
      break;
    case 5:
      hedefler[IDX_BAS_YANAL] = BAS_YANAL_MIN;
      hedefler[IDX_BAS_DIKEY] = BAS_DIKEY_MIN;
      hedefler[IDX_ISARET] = ISARET_ACIK;
      hedefler[IDX_ORTA] = ORTA_ACIK;
      hedefler[IDX_YUZUK] = YUZUK_ACIK;
      hedefler[IDX_SERCE] = SERCE_ACIK;
      break;
  }
  
  cokluYumusakHareket(hedefler, 400);
}

// 11. Parmak şıklatma benzeri hareket
void parmakSiklatma() {
  Serial.println("Hareket: Parmak Siklatma");
  // Başlangıç pozisyonu
  int hedef1[7] = {
    1800, 1500,
    ISARET_ACIK, ORTA_ACIK, YUZUK_KAPALI, SERCE_KAPALI,
    mevcutPozisyonlar[IDX_BILEK]
  };
  cokluYumusakHareket(hedef1, 300);
  delay(200);
  
  // Hızlı kapanma
  yumusakHareket(IDX_ORTA, ORTA_KAPALI, 100, easeInQuad);
  delay(50);
  yumusakHareket(IDX_BAS_DIKEY, BAS_DIKEY_MAX, 80, easeInQuad);
}

// 12. Kavrama hareketi
void kavra() {
  Serial.println("Hareket: Kavrama");
  // Eli aç
  eliAc();
  delay(400);
  
  // Yavaşça kapat (bir şey tutuyor gibi)
  siraliParmakHareketi(true, 80);
}

// 13. Bırakma hareketi
void birak() {
  Serial.println("Hareket: Birakma");
  // Sıralı açılma
  siraliParmakHareketi(false, 60);
}

// 14. Düşünme pozu (çene altı)
void dusunmePozu() {
  Serial.println("Hareket: Dusunme Pozu");
  int hedefler[7] = {
    1800,                           // Baş parmak orta
    1200,                           // Baş parmak hafif açık
    1200,                           // İşaret yarı
    1200,                           // Orta yarı
    YUZUK_KAPALI,
    SERCE_KAPALI,
    mevcutPozisyonlar[IDX_BILEK]
  };
  cokluYumusakHareket(hedefler, 500);
}

// 15. Telefon işareti 🤙
void telefonIsareti() {
  Serial.println("Hareket: Telefon");
  int hedefler[7] = {
    BAS_YANAL_MIN, BAS_DIKEY_MIN,  // Baş parmak açık
    ISARET_KAPALI,
    ORTA_KAPALI,
    YUZUK_KAPALI,
    SERCE_ACIK,                     // Serçe açık
    mevcutPozisyonlar[IDX_BILEK]
  };
  cokluYumusakHareket(hedefler, 400);
}

// 16. Rahat pozisyon (doğal duruş)
void rahatPozisyon() {
  Serial.println("Hareket: Rahat Pozisyon");
  int hedefler[7] = {
    1800,   // Baş parmak yanal orta
    1500,   // Baş parmak dikey orta
    1200,   // İşaret hafif bükük
    1300,   // Orta hafif bükük
    1400,   // Yüzük hafif bükük
    1500,   // Serçe hafif bükük
    BILEK_ORTA
  };
  cokluYumusakHareket(hedefler, 600);
}

// 17. Piyano çalma hareketi
void piyanoCal() {
  Serial.println("Hareket: Piyano");
  // Hafif bükük başlangıç
  int baslangic[7] = {
    1800, 1500,
    1200, 1200, 1200, 1200,
    BILEK_ORTA
  };
  cokluYumusakHareket(baslangic, 300);
  delay(200);
  
  // Parmakları sırayla bastır
  for (int tekrar = 0; tekrar < 2; tekrar++) {
    // Serçe -> İşaret
    yumusakHareket(IDX_SERCE, SERCE_KAPALI, 100);
    yumusakHareket(IDX_SERCE, 1200, 100);
    
    yumusakHareket(IDX_YUZUK, YUZUK_KAPALI, 100);
    yumusakHareket(IDX_YUZUK, 1200, 100);
    
    yumusakHareket(IDX_ORTA, ORTA_KAPALI, 100);
    yumusakHareket(IDX_ORTA, 1200, 100);
    
    yumusakHareket(IDX_ISARET, ISARET_KAPALI, 100);
    yumusakHareket(IDX_ISARET, 1200, 100);
  }
}

// 18. Silah işareti 👉
void silahIsareti() {
  Serial.println("Hareket: Silah");
  int hedefler[7] = {
    BAS_YANAL_MIN, BAS_DIKEY_MIN,  // Baş parmak yukarı (namlu)
    ISARET_ACIK,                    // İşaret düz
    ORTA_KAPALI,
    YUZUK_KAPALI,
    SERCE_KAPALI,
    mevcutPozisyonlar[IDX_BILEK]
  };
  cokluYumusakHareket(hedefler, 300);
  delay(500);
  
  // Ateş etme (baş parmak aşağı)
  yumusakHareket(IDX_BAS_DIKEY, 1800, 100, easeInQuad);
  delay(100);
  yumusakHareket(IDX_BAS_DIKEY, BAS_DIKEY_MIN, 200);
}

// 19. Hayır işareti (işaret parmağı sallama)
void hayirIsareti() {
  Serial.println("Hareket: Hayir");
  isaretle();
  delay(200);
  
  // Bilek ile sağa sola
  for (int i = 0; i < 3; i++) {
    yumusakHareket(IDX_BILEK, BILEK_ORTA - 400, 150);
    yumusakHareket(IDX_BILEK, BILEK_ORTA + 400, 150);
  }
  yumusakHareket(IDX_BILEK, BILEK_ORTA, 150);
}

// 20. Demo sekansı - tüm hareketleri göster
void demoSekansi() {
  Serial.println("=== DEMO BASLADI ===");
  
  rahatPozisyon();
  delay(1000);
  
  eliAc();
  delay(800);
  
  eliKapat();
  delay(800);
  
  basparmakYukari();
  delay(800);
  
  zaferIsareti();
  delay(800);
  
  rockIsareti();
  delay(800);
  
  tamamIsareti();
  delay(800);
  
  isaretle();
  delay(800);
  
  telefonIsareti();
  delay(800);
  
  silahIsareti();
  delay(800);
  
  for(int i = 1; i <= 5; i++) {
    sayiGoster(i);
    delay(600);
  }
  
  dalgaHareketi();
  delay(800);
  
  elSalla();
  delay(800);
  
  piyanoCal();
  delay(800);
  
  kavra();
  delay(800);
  
  birak();
  delay(800);
  
  rahatPozisyon();
  
  Serial.println("=== DEMO BITTI ===");
}

// ==================== SETUP VE LOOP ====================

void setup() {
  Serial.begin(9600);
  Serial.println("Robot El 2 - Kontrol Sistemi Baslatiliyor...");
  
  // PCA9685 başlat
  pwm.begin();
  pwm.setOscillatorFrequency(27000000);
  pwm.setPWMFreq(50);  // Servo için 50Hz
  
  delay(100);
  
  // Başlangıç pozisyonuna git
  Serial.println("Baslangic pozisyonuna gidiliyor...");
  rahatPozisyon();
  
  Serial.println("Sistem hazir!");
  Serial.println("");
  Serial.println("Komutlar:");
  Serial.println("  1 - Eli Ac");
  Serial.println("  2 - Eli Kapat (Yumruk)");
  Serial.println("  3 - Isaretle");
  Serial.println("  4 - Zafer (V) Isareti");
  Serial.println("  5 - Rock Isareti");
  Serial.println("  6 - Tamam (OK) Isareti");
  Serial.println("  7 - Basparmak Yukari");
  Serial.println("  8 - El Salla");
  Serial.println("  9 - Dalga Hareketi");
  Serial.println("  a - Sayi 1");
  Serial.println("  b - Sayi 2");
  Serial.println("  c - Sayi 3");
  Serial.println("  d - Sayi 4");
  Serial.println("  e - Sayi 5");
  Serial.println("  f - Parmak Siklatma");
  Serial.println("  g - Kavra");
  Serial.println("  h - Birak");
  Serial.println("  i - Dusunme Pozu");
  Serial.println("  j - Telefon Isareti");
  Serial.println("  k - Rahat Pozisyon");
  Serial.println("  l - Piyano Cal");
  Serial.println("  m - Silah Isareti");
  Serial.println("  n - Hayir Isareti");
  Serial.println("  0 - Demo Sekansi");
  Serial.println("");
}

void loop() {
  if (Serial.available() > 0) {
    char komut = Serial.read();
    
    switch(komut) {
      case '1': eliAc(); break;
      case '2': eliKapat(); break;
      case '3': isaretle(); break;
      case '4': zaferIsareti(); break;
      case '5': rockIsareti(); break;
      case '6': tamamIsareti(); break;
      case '7': basparmakYukari(); break;
      case '8': elSalla(); break;
      case '9': dalgaHareketi(); break;
      case 'a': sayiGoster(1); break;
      case 'b': sayiGoster(2); break;
      case 'c': sayiGoster(3); break;
      case 'd': sayiGoster(4); break;
      case 'e': sayiGoster(5); break;
      case 'f': parmakSiklatma(); break;
      case 'g': kavra(); break;
      case 'h': birak(); break;
      case 'i': dusunmePozu(); break;
      case 'j': telefonIsareti(); break;
      case 'k': rahatPozisyon(); break;
      case 'l': piyanoCal(); break;
      case 'm': silahIsareti(); break;
      case 'n': hayirIsareti(); break;
      case '0': demoSekansi(); break;
    }
  }
}

