#include <ModbusIP_ESP8266.h>

// Informasi jaringan Wi-Fi
const char* ssid = "erispro-mikrotik";
const char* password = "123456788";

// Konfigurasi IP Statis
IPAddress local_IP(192, 168, 88, 201);  // IP statis yang diinginkan
IPAddress gateway(192, 168, 88, 1);     // IP gateway jaringan
IPAddress subnet(255, 255, 255, 0);     // Subnet mask jaringan


// Inisialisasi Modbus Slave
ModbusIP modbusServer;
int SensorValue;
String incomingData;
// Data register Modbus (10 register mulai dari alamat 100)
uint16_t registers[10];

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600);
    // Mengatur IP statis
  if (!WiFi.config(local_IP, gateway, subnet)) {
    Serial.println("STA Failed to configure");
  }

  // Menghubungkan ke jaringan Wi-Fi
  Serial.print("Connecting to Wi-Fi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("Connected to Wi-Fi");

  // Menampilkan IP lokal setelah terhubung ke Wi-Fi
  Serial.print("ESP32 local IP: ");
  Serial.println(WiFi.localIP());
  
  // Menyiapkan Modbus server (Slave)
  modbusServer.server();

  // Menetapkan 10 holding registers dimulai dari alamat 100
  for (int i = 0; i < 10; i++) {
    modbusServer.addHreg(100 + i, 0);  // Alamat 100 - 109
  }
}

void loop() {
  // Menjalankan tugas modbus untuk menangani permintaan dari master (PLC)
  modbusServer.task();
  if (Serial2.available() > 0) {
    // Read incoming data
    incomingData = Serial2.readStringUntil('\n');
    SensorValue = incomingData.toInt();
    // Print the data to the Serial Monitor
    Serial.println("Received: " + incomingData);
    modbusServer.Hreg(100, SensorValue);  // Update nilai register
    Serial.print("Register 100");
    Serial.print(" = ");
    Serial.print(SensorValue);

  }
}
  // Mengisi data register secara berkala (misalnya, data acak)

  // Tunggu 2 detik sebelum update berikutnya
  delay(2000);
}