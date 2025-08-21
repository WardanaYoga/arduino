#include <elapsedMillis.h>
#include <AccelStepper.h>
#include <MultiStepper.h>

const int In1 = 8;
const int In2 = 9;
const int In3 = 10;
const int In4 = 11;

const int dirPin = 4;
const int stepPin = 5;

AccelStepper mystep(AccelStepper::DRIVER, stepPin, dirPin);
elapsedMillis printTime; // satu detik mnegeprint info

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  mystep.setMaxSpeed(1000);
  mystep.setSpeed(100);
}

void loop() {
  // put your main code here, to run repeatedly:
  if (printTime >= 1000){
    printTime = 0;
    float mSpeed = mystep.speed();
    Serial.print(mSpeed);
    Serial.print(" ");
    Serial.println(mystep.currentPosition());
  }
  mystep.runSpeed(); // menjalankan Motor

}
