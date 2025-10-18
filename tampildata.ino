#include "variabel.h"
 //Menampilkan Logo
 void logo(){
for (int i = 0; i < 46; i++) {
    Serial.print("Menampilkan bitmap ke-");
    Serial.println(i);
    display.clearDisplay(); // Membersihkan layar sebelum menggambar
    display.drawBitmap(0, 0, myBitmapallArray[i], 128, 64, SSD1306_WHITE);
    display.display();
    delay(100);
}}
 
 //Menampilkan DATA SENSOR DAN WAKTU DI OLED
 void tampilkanData(){
 int16_t x1, y1;
  uint16_t width, height;
  display.clearDisplay();  // Hapus layar sebelum menampilkan data
  display.setTextSize(1);  // Ukuran font 1
  display.setTextColor(SSD1306_WHITE);  // Warna teks putih
  
  // Menampilkan "SENSOR GAS" di tengah layar
  display.getTextBounds("SENSOR GAS", 0, 0, &x1, &y1, &width, &height);
  display.setCursor((SCREEN_WIDTH - width) / 2, 10);
  display.println("SENSOR GAS");

  // Menampilkan nilai Gas Korek
 // Koefisien untuk gas korek
  String gasLPGString = "Gas : " + String(gasLPG, 1) + " ppm";
  display.getTextBounds(gasLPGString, 0, 0, &x1, &y1, &width, &height);
  display.fillRect(0, 15, SCREEN_WIDTH, 8, SSD1306_BLACK); // Hapus area gas korek
  display.setCursor((SCREEN_WIDTH - width) / 2, 25);
  display.println(gasLPGString);

    // Menampilkan waktu di tengah layar
  display.getTextBounds(timeString, 0, 0, &x1, &y1, &width, &height);
  display.fillRect(0, 45, SCREEN_WIDTH, 8, SSD1306_BLACK);
  display.setCursor((SCREEN_WIDTH - width) / 2, 40);
  display.println(timeString);

  display.display(); 
  
 }

void tampilTulisan(String teks, int x, int y) {
  display.clearDisplay();
  display.setTextSize(1);        // Ukuran teks (1 = kecil, 2 = sedang, dst)
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(x, y);       // Posisi teks
  display.print(teks);
  display.display();             // Tampilkan di OLED
  delay(1500);
}

void tampilwifi() {
  int16_t x1, y1;
  uint16_t width, height;
  display.clearDisplay();  // Bersihkan layar dulu
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  // Tulis WIFI
  display.getTextBounds("WIFI = CYBER JHONSON", 0, 0, &x1, &y1, &width, &height);
  display.setCursor((SCREEN_WIDTH - width) / 2, 15);
  display.println("WIFI = CYBER JHONSON");

  // Tulis Password
  display.getTextBounds("PW = jayajaya", 0, 0, &x1, &y1, &width, &height);
  display.setCursor((SCREEN_WIDTH - width) / 2, 30);
  display.println("PW = jayajaya");

  display.display();
}

void tampilWiFiTersambung() {
  int16_t x1, y1;
  uint16_t width, height;
  display.clearDisplay();  // Bersihkan layar dulu
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

 // wifi tersambung
  display.getTextBounds("WIFI TERSAMBUNG:", 0, 0, &x1, &y1, &width, &height);
  display.setCursor((SCREEN_WIDTH - width) / 2, 15);
  display.println("WIFI TERSAMBUNG:");

  // nama wifi yg telah tersambung
  display.getTextBounds(ssid, 0, 0, &x1, &y1, &width, &height);
  display.setCursor((SCREEN_WIDTH - width) / 2, 15);
  display.println(ssid);

  display.display();
 
}

