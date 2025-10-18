#include "variabel.h"

char fileName[32];      // nama file harian, misalnya "/Data_2025-10-15.txt"

void buatFile() {
  ambilWaktu();  // Ambil waktu terbaru (dari NTP atau RTC)

  struct tm timeinfo;
  bool pakaiNTP = false;

  // Tentukan dulu sumber waktu & bentuk nama file
  if (getLocalTime(&timeinfo)) {
    sprintf(fileName, "/Data_%04d-%02d-%02d.txt",
            timeinfo.tm_year + 1900,
            timeinfo.tm_mon + 1,
            timeinfo.tm_mday);
    pakaiNTP = true;
    Serial.println("BUAT FILE DARI NTP");
  } else {
    sprintf(fileName, "/Data_%04d-%02d-%02d.txt",
            now.year(), now.month(), now.day());
    Serial.println("BUAT FILE DARI RTC");
  }

  // Setelah tahu tanggalnya → baru cek apakah hari sudah berganti
  if (!lastLogDate.isValid() ||
      now.day() != lastLogDate.day() ||
      now.month() != lastLogDate.month() ||
      now.year() != lastLogDate.year()) {

    lastLogDate = now; // update tanggal terakhir

    logFile = SD.open(fileName, FILE_WRITE);
    if (logFile) {
      logFile.println("===== LOG BARU =====");
      logFile.print("Sumber Waktu: ");
      logFile.println(pakaiNTP ? "NTP (WiFi)" : "RTC");
      logFile.print("Tanggal: ");
      logFile.println(timeString);
      logFile.println("Format: Tanggal Waktu; LPG");
      logFile.println("====================================");
      logFile.close();

      Serial.print("File baru dibuat: ");
      Serial.println(fileName);
    } else {
      Serial.println("Gagal membuat file baru harian!");
    }
  }
}

 void simpanData(){
        logFile = SD.open(fileName, FILE_APPEND);
        if (logFile) {
            logFile.print(timeString);
            logFile.print(" ");
            logFile.print("; LPG=");
            logFile.println(gasLPG);

            // Monitor serial
            Serial.print("Data disimpan ke ");
            Serial.print(fileName);
            Serial.print(" -> LPG=");
            Serial.println(gasLPG);
        } else {
            Serial.println("Gagal membuka file harian untuk menulis.");
        }
    }

