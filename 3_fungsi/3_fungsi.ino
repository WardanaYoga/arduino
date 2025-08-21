const int ledM = 11;
const int ledK = 12;
const int ledH = 13;

void setup() {
  pinMode(ledM, OUTPUT);
  pinMode(ledK, OUTPUT);
  pinMode(ledH, OUTPUT);

}

void loop() {
  kedip(1, 5, ledM, 100);
  kedip(1, 3, ledK, 100);
  kedip(1, 2, ledH, 100);

}

//membuat led berkedip
//semua yang tergantung pada kondisi akan dimasukan ke parameter

void kedip(int batasbawah, int batasatas, int led, int lama){
  for(int i = batasbawah; i <= batasatas; i++)// nama parameter di ganti di dalam isi fungsinya
  {
    digitalWrite(led, HIGH);
    delay(lama);
    digitalWrite(led, LOW);
    delay(lama);
  }
}