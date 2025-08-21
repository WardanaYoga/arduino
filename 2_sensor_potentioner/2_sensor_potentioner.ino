const int sensor = A3;
const int ledM = 11;
int hasilsensor;

void setup() {
  Serial.begin(9600);
}

void loop() {
  Serial.println(hasilsensor);
  hasilsensor = analogRead(sensor);
  analogWrite(ledM, hasilsensor);
}
