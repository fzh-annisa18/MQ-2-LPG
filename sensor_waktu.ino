#include "variabel.h"
//==========WAKTU RTC=========//
void ambilWaktu() {
  struct tm timeinfo;
  if (getLocalTime(&timeinfo)) {
    // Jika NTP tersedia, ambil waktu dari internet
    strftime(timeString, sizeof(timeString), "%d/%m/%Y %H:%M:%S", &timeinfo);
    Serial.println("AMBIL WAKTU WIFI");
  } else {
    // Jika NTP belum tersedia, pakai RTC
    now = rtc.now();
    sprintf(timeString, "%02d/%02d/%04d %02d:%02d:%02d",
            now.day(), now.month(), now.year(),
            now.hour(), now.minute(), now.second());
    Serial.println("AMBIL WAKRU RTC");
  }
}


//==========SENSOR GAS=========//
void sensorGas() {
  gasLPG = bacaGas(1056.3, -2.467);  // LPG
}

//=========WAKTU INTERNET=========//
void koneksiWifi() {
  WiFiManager wm;
  tampilwifi();

  if (!wm.autoConnect("CYBER JHONSON", "jayajaya")) {
    Serial.println("Gagal konek dan tidak ada konfigurasi WiFi.");
  tampilTulisan("Menyambung WiFi...", 10, 28);
    // Bisa reset atau lanjut offline
  } else {
    Serial.print("Terhubung ke WiFi: ");
    Serial.println(WiFi.localIP());
    tampilWiFiTersambung();
  delay(1000);
  }

  // Konfig NTP
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  delay(1000);  // beri sedikit waktu

  // Coba sync pertama kali langsung
  syncTimeAndSetRTC();
  lastNtpSyncMillis = millis();
}

void syncTimeAndSetRTC() {
  struct tm timeinfo;
  // coba dapatkan waktu (tunggu beberapa detik bila perlu)
  int tries = 0;
  while (!getLocalTime(&timeinfo) && tries < 5) {
    Serial.println("Menunggu NTP...");
    delay(1000);
    tries++;
  }

  if (!getLocalTime(&timeinfo)) {
    Serial.println("Sinkron NTP gagal.");
    return;
  }
  char buf[64];
  strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &timeinfo);
  Serial.print("Waktu NTP: ");
  Serial.println(buf);

  // Set RTC (DS3231) jika tersedia
  if (rtc.begin()) {
    DateTime dt(
      timeinfo.tm_year + 1900,
      timeinfo.tm_mon + 1,
      timeinfo.tm_mday,
      timeinfo.tm_hour,
      timeinfo.tm_min,
      timeinfo.tm_sec);
    rtc.adjust(dt);
    Serial.println("RTC diset dari NTP.");
  } else {
    Serial.println("RTC tidak bisa diset (tidak terdeteksi).");
  }
}

//
void kirimDataUbidots() {
  // Kirim data ke Ubidots tiap interval
  if ((millis() - timer) > PUBLISH_FREQUENCY) {
    ubidots.add(VAR_gasLpg, gasLPG);
    ubidots.publish(DEVICE_LABEL);
    timer = millis();
  }
  ubidots.loop();
}

