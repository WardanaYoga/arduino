#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

#define Sensor1 A1
#define Sensor2 A2

const int ledHijau1 = 4;
const int ledMerah1 = 5; 
const int ledHijau2 = 6;
const int ledMerah2 = 7; 
const int buzzer = 8; // Pin untuk Buzzer

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  pinMode(ledHijau1, OUTPUT);
  pinMode(ledMerah1, OUTPUT);
  pinMode(ledHijau2, OUTPUT);
  pinMode(ledMerah2, OUTPUT);
  pinMode(buzzer, OUTPUT); // Mengatur pin buzzer sebagai output
}

void loop() {
  int sensor1_value = analogRead(Sensor1);
  int sensor2_value = analogRead(Sensor2);
  int average_value = (sensor1_value + sensor2_value) / 2; // Menghitung rata-rata

  // Menampilkan nilai sensor 1
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Sensor1: ");
  lcd.print(sensor1_value);
  lcd.print("   ");
  digitalWrite(ledHijau1, HIGH);
  if (sensor1_value > 450) {
    lcd.setCursor(0, 1);
    lcd.print("Gas Terdeteksi!");
    digitalWrite(ledMerah1, HIGH);
    digitalWrite(ledHijau1, LOW);
  } else {
    lcd.setCursor(0, 1);
    lcd.print("Gas Normal    ");
    digitalWrite(ledMerah1, LOW);
    digitalWrite(ledHijau1, HIGH);
  }

  delay(2000); // Jeda 2 detik

  // Menampilkan nilai sensor 2
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Sensor2: ");
  lcd.print(sensor2_value);
  lcd.print("   ");

  if (sensor2_value > 450) {
    lcd.setCursor(0, 1);
    lcd.print("Gas Terdeteksi!");
    digitalWrite(ledMerah2, HIGH);
    digitalWrite(ledHijau2, LOW);
  } else {
    lcd.setCursor(0, 1);
    lcd.print("Gas Normal    ");
    digitalWrite(ledMerah2, LOW);
    digitalWrite(ledHijau2, HIGH);
  }

  delay(2000); // Jeda 2 detik

  // Menampilkan rata-rata nilai sensor
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Rata-rata: ");
  lcd.print(average_value);
  lcd.print("   ");

  if (average_value > 450) {
    lcd.setCursor(0, 1);
    lcd.print("Gas Terdeteksi!");
    digitalWrite(buzzer, HIGH); // Buzzer berbunyi
  } else {
    lcd.setCursor(0, 1);
    lcd.print("Gas Normal    ");
    digitalWrite(buzzer, LOW);  // Buzzer mati
  }

  delay(2000); // Jeda 2 detik
}
