//Arduino Master:

#define Sensor A1
int SensorValue;
void setup() {
  // Begin serial communication at a baud rate of 9600
  Serial.begin(9600);
   

}

void loop() {
  SensorValue = analogRead(Sensor);
  // Send data over the serial port
  Serial.println(SensorValue);
  delay(1000);  // Wait for 1 second before sending again
}