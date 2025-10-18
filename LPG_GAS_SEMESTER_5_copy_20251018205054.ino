#include "variabel.h"

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  // Inisialisasi
  inisialisasi();

  //==============LOGO===========
  logo();

  // ================= WI-FI MANAGER =================
  koneksiWifi();

  //=================WAKTU=================
  ambilWaktu();

  //=================MQ2============
  MQ2.init();

  // ================= UBIDOTS SETUP =================
  ubidots.setup();
  ubidots.reconnect();
  timer = millis();

  //buat file baru setiap 1 hari
  buatFile();
}

void loop() {
  // Pastikan Ubidots tetap terhubung
  if (!ubidots.connected()) {
    ubidots.reconnect();
  }

  // Baca sensor gas
  sensorGas();

  //Kirim data ke ubidots
  kirimDataUbidots();

  // Baca waktu dari RTC, simpan ke SD, dan tampilkan di OLED
  simpanData();
  display.clearDisplay();
  tampilkanData();

  // Kontrol LED & buzzer
  if (gasLPG > 30.0) {
    digitalWrite(LED_RED_PIN, HIGH);
    digitalWrite(LED_GREEN_PIN, LOW);
    digitalWrite(BUZZER_PIN, HIGH);
  } else {
    digitalWrite(LED_RED_PIN, LOW);
    digitalWrite(LED_GREEN_PIN, HIGH);
    digitalWrite(BUZZER_PIN, LOW);
  }
delay(500);
}
