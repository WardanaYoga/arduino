#include <LiquidCrystal_I2C.h>
#include <DHT11.h>
#include <Wire.h>

const int pindht = 4;

DHT11 dht(4);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
 Serial.begin(9600);
  lcd.init();
  lcd.backlight();
}

void loop() {
  int humidity = dht.readHumidity();
  int temperature = dht.readTemperature();
  
  lcd.setCursor(4,0);
  lcd.print("HELLO WORLD! ");
  lcd.scrollDisplayLeft();
  lcd.setCursor(1, 1);
  lcd.print(" KLA LOCALGHOST");
  lcd.scrollDisplayLeft();
  
  delay(5000);

  lcd.setCursor(0,0);
  lcd.print("Kelembapan: ");
  lcd.setCursor(13, 0);
  lcd.print(humidity);
  lcd.scrollDisplayLeft();
    delay(5000);

  lcd.setCursor(0,1);
  lcd.print("Suhu: ");
  lcd.setCursor(13,1);
  lcd.print(temperature);
  lcd.scrollDisplayLeft();
    delay(5000);
}
