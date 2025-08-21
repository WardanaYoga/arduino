#include <Stepper.h>
#include <WiFi.h>

// Definisi pin
#define raindrop 35     // Pin GPIO35 untuk sensor hujan
#define POWER_PIN 32    // Pin GPIO32 untuk menghidupkan/mematikan sensor hujan
#define ldrpin 33       // Pin GPIO33 untuk sensor cahaya
#define pinled 25       // Pin GPIO25 untuk LED
#define IN1 26          // Pin GPIO26 untuk motor stepper
#define IN2 27         // Pin GPIO27 untuk motor stepper
#define IN3 14          // Pin GPIO14 untuk motor stepper
#define IN4 12          // Pin GPIO12 untuk motor stepper

int lightState;
int prevLightState = -1; // Menyimpan kondisi sebelumnya untuk sensor cahaya
int rainState;
int prevRainState = -1;  // Menyimpan kondisi sebelumnya untuk sensor hujan

Stepper stepper(2048, IN1, IN3, IN2, IN4); // Jumlah langkah: 2048 (motor 28BYJ-48)

void setup() {
  Serial.begin(115200);
  pinMode(POWER_PIN, OUTPUT);  // Mengatur pin daya sensor hujan sebagai OUTPUT
  pinMode(raindrop, INPUT);    // Mengatur pin sensor hujan sebagai INPUT
  pinMode(ldrpin, INPUT);      // Mengatur pin sensor cahaya sebagai INPUT
  pinMode(pinled, OUTPUT);     // Mengatur pin LED sebagai OUTPUT
  pinMode(IN1, OUTPUT);        // Mengatur pin motor stepper sebagai OUTPUT
  pinMode(IN2, OUTPUT);        // Mengatur pin motor stepper sebagai OUTPUT
  pinMode(IN3, OUTPUT);        // Mengatur pin motor stepper sebagai OUTPUT
  pinMode(IN4, OUTPUT);        // Mengatur pin motor stepper sebagai OUTPUT
}

void loop() {
  lightState = digitalRead(ldrpin); // Membaca kondisi sensor cahaya
  rainsensor();                     // Memanggil fungsi untuk membaca sensor hujan

  // Memeriksa apakah ada perubahan pada sensor cahaya atau sensor hujan
  if (lightState != prevLightState || rainState != prevRainState) {
    handleCases(); // Menangani kasus berdasarkan kondisi sensor
    prevLightState = lightState; // Memperbarui kondisi sebelumnya untuk sensor cahaya
    prevRainState = rainState;   // Memperbarui kondisi sebelumnya untuk sensor hujan
  }
}

void rainsensor() {
  digitalWrite(POWER_PIN, HIGH);  // Menghidupkan daya sensor hujan
  delay(10);                      // Menunggu 10 milidetik
  rainState = digitalRead(raindrop); // Membaca kondisi sensor hujan
  digitalWrite(POWER_PIN, LOW);   // Mematikan daya sensor hujan
  delay(3000);                    // Menunggu 3 detik untuk memperpanjang umur sensor
}

void handleCases() {
  if (lightState == LOW && rainState == HIGH) {
    Serial.println("Cuaca Cerah");
    Serial.println("...............");
    digitalWrite(pinled, LOW); // Mematikan LED
    stepper.setSpeed(14.5);      // Mengatur kecepatan motor
    stepper.step(2048);        // Memutar motor 2048 langkah (satu putaran)
    stopMotor();
  } else if (lightState == LOW && rainState == LOW) {
    Serial.println("Terang dan Cuaca Hujan");
    Serial.println("...............");
    digitalWrite(pinled, LOW); // Mematikan LED
    stepper.setSpeed(10);      // Mengatur kecepatan motor
    stepper.step(-2048);       // Memutar motor 2048 langkah berlawanan arah jarum jam (satu putaran)
    stopMotor();
  } else if (lightState == HIGH) {
    Serial.println("Gelap");
    Serial.println("...............");
    digitalWrite(pinled, HIGH); // Menyalakan LED
    stepper.setSpeed(10);       // Mengatur kecepatan motor
    stepper.step(-2048);        // Memutar motor 2048 langkah berlawanan arah jarum jam (satu putaran)
    stopMotor();
  }
}

// Fungsi untuk memberhentikan motor stepper
void stopMotor() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
