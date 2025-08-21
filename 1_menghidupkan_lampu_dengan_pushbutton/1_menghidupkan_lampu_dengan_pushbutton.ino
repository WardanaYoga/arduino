const int ledM = 11;
const int ledK = 12;
const int ledH = 13;
int pb = 2;

void setup() {
  pinMode(ledM, OUTPUT);
  pinMode(ledK, OUTPUT);
  pinMode(ledH, OUTPUT);
  pinMode(pb, INPUT);
  Serial.println(pb);
}

void loop() {
  int pushbutton = digitalRead(pb);
  if(pushbutton == 1)
  {
    digitalWrite(ledM, LOW);
    digitalWrite(ledK, LOW);
    digitalWrite(ledH, LOW);
  }
  else
  {
   digitalWrite(ledM, HIGH);
   digitalWrite(ledK, HIGH);
   digitalWrite(ledH, HIGH);
  }
  
  Serial.begin(9600);
}
