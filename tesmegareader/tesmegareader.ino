#include <SoftwareSerial.h>
#define rx 10  // Ubah pin RX ke 10
#define tx 11  // Ubah pin TX ke 11

SoftwareSerial Serial2(rx, tx);a web
int data;

void setup() {
  Serial.begin(9600);  // Serial komunikasi ke komputer
  Serial2.begin(9600); // SoftwareSerial ke perangkat eksternal
  Serial.println("Start Loop!");
}

void loop() {
  if (Serial2.available()) {
    data = Serial2.read();
    Serial.print(" ");
    if (data < 16) {
      Serial.print("0");
    }
    Serial.print(data, HEX);
  }
}
