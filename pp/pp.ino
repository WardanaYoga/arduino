#include <LiquidCrystal_I2C.h>
#include <DHT11.h>

const int ledM = 2;
const int ledH = 7;
const int buz = 11;
int pb = 4;
int pindht = 8;

DHT11 dht(8);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(9600);
  pinMode(ledM, OUTPUT);
  pinMode(ledH, OUTPUT);
  pinMode(pb, INPUT);
  pinMode(buz, OUTPUT);
  lcd.init();
  lcd.backlight();
}

void loop() {

  int pbvalue = digitalRead(pb);
  int kelembapan = dht.readHumidity();
  int suhu = dht.readTemperature();

  Serial.println(pbvalue);

  if(pbvalue == 1){
    digitalRead(ledM, HIGH);
    digitalRead(ledH, LOW);
    digitalRead(buz, LOW);
  }
  if(pbvalue == 0){
    digitalRead(ledM, LOW);
    digitalRead(ledH, HIGH);
    dhtset();


  }

  void dhtset(){
    digitalRead(buz, HIGH);
    lcd.setCursor(0,0);
    lcd.print("KELEMBAPAN: ");
    lcd.setCursor(13,0);
    lcd.print(kelembapan);
    lcd.setCursor(0,1);
    lcd.print("SUHU: ");
    lcd.setCursor(13, 1);
    lcd.print(suhu);
    delay(5000);
  }
}
