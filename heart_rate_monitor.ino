#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); // LCD adresi 0x27, olmazsa 0x3F dene

const int pulsePin = A0;
int threshold = 550;

int beatCount = 0;
unsigned long lastBeat = 0;
unsigned long startTime = 0;
int BPM = 0;

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Nabiz Olcer");
  lcd.setCursor(0, 1);
  lcd.print("Hazirlaniyor");
  delay(2000);
  lcd.clear();
}

void loop() {

  // -------- Ölçülüyor Animasyonu --------
  for (int i = 0; i < 3; i++) {
    lcd.setCursor(0, 0);
    lcd.print("Olculuyor");
    for (int j = 0; j <= i; j++) lcd.print(".");
    lcd.setCursor(0, 1);
    lcd.print("Lutfen Bekleyin ");
    delay(500);
    lcd.clear();
  }

  // -------- 5 Saniyelik Ölçüm --------
  beatCount = 0;
  startTime = millis();
  while (millis() - startTime < 5000) {
    int signal = analogRead(pulsePin);

    if (signal > threshold && (millis() - lastBeat > 300)) {
      beatCount++;
      lastBeat = millis();
    }
  }

  BPM = beatCount * 12; // 5 saniyeyi dakikaya çevir

  // -------- Sonuç Ekranı --------
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Nabiz: ");
  lcd.print(BPM);
  lcd.print(" BPM");

  lcd.setCursor(0, 1);
  if (BPM >= 50 && BPM <= 80) {
    lcd.print("Durum: Normal ");
  } else {
    lcd.print("Durum: Uyari! ");
  }

  delay(5000);
  lcd.clear();
}
