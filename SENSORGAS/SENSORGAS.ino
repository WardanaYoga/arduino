#define Sensor A1
void setup() {
  Serial.begin(9600);
}

void loop() {
  int digitalNumber = analogRead(Sensor);

  Serial.println(digitalNumber);

  if (digitalNumber <= 200) {
    Serial.print("Gas Bocor: ");
  } else { 
    Serial.print("Gas Normal: ");

  }
}
