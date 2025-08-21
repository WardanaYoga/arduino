#include <Servo.h>

Servo servo1;
Servo servo2;

int receiverPin = 2;  // Pin input dari receiver RC
int servoPin1 = 9;    // Pin PWM untuk servo 1
int servoPin2 = 10;   // Pin PWM untuk servo 2

void setup() {
  pinMode(receiverPin, INPUT);
  servo1.attach(servoPin1);
  servo2.attach(servoPin2);
  Serial.begin(9600);
}

void loop() {
  int duration = pulseIn(receiverPin, HIGH);
  int angle = map(duration, 1000, 2000, 0, 180);  // Sesuaikan nilai sesuai sinyal receiver RC
  
  servo1.write(angle);
  servo2.write(angle);
  
  Serial.print("PWM Duration: ");
  Serial.print(duration);
  Serial.print(" - Servo Angle: ");
  Serial.println(angle);
  
  delay(20);  // Delay untuk memastikan pembacaan stabil
}
