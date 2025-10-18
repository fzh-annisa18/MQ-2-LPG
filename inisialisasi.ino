void inisialisasi () {
  // Inisialisasi LED dan buzzer
    pinMode(LED_RED_PIN, OUTPUT);
  pinMode(LED_GREEN_PIN, OUTPUT );
  pinMode(BUZZER_PIN, OUTPUT);
  
      // Inisialisasi OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // Pastikan alamat I2C sesuai
    Serial.println(F("OLED tidak terdeteksi!"));
    while (1);
  }else{
  tampilTulisan("OLED OKE", 34, 28);
  }

  // Inisialisasi kartu SD
  Serial.print("Menginisialisasi kartu SD...");
  if (!SD.begin(SD_CS_PIN)) {
    Serial.println("Inisialisasi kartu SD gagal!");
  tampilTulisan("MIKRO SD PROBLEM", 34, 28);
    while (1);
  }else {
  Serial.println("Kartu SD berhasil diinisialisasi.");
  tampilTulisan("MIKRO SD OKE", 34, 28);
  }
  
  //inisialisasi rtc
  if (!rtc.begin()) {
    Serial.println("RTC tidak terdeteksi!");
  tampilTulisan("RTC PROBLEM", 34, 28);
    while (1);
  }else {
  tampilTulisan("RTC OKE", 34, 28);
  }
  
  if (rtc.lostPower()) {
    Serial.println("RTC kehilangan daya, mengatur ulang waktu.");
  }

  // Membuat atau membuka file log
  logFile = SD.open("/data_log.txt", FILE_APPEND);
  if (logFile) {
    logFile.println("Waktu, Nilai Gas"); // Header file
    logFile.close();
    Serial.println("File log berhasil dibuat/dibuka.");
  tampilTulisan("FILE DIBUKA", 34, 28);
  } else {
    Serial.println("Gagal membuka file log.");
  tampilTulisan("FILE GAGAL", 34, 28);
  }
  
MQ2.setRegressionMethod(1); //_PPM =  a*ratio^b
  MQ2.init();

  Serial.print("Kalibrasi, harap tunggu");
  float calcR0 = 0;
  for (int i = 1; i <= 10; i++) {
    MQ2.update(); // Update data, baca tegangan dari pin analog
    calcR0 += MQ2.calibrate(RatioMQ2CleanAir);
    Serial.print(".");
  }
  MQ2.setR0(calcR0 / 10);
  Serial.println(" Selesai!");

  if (isinf(calcR0)) {
    Serial.println("Peringatan: Koneksi bermasalah, R0 tidak terdefinisi. Periksa wiring!");
    while (1);
  }
  if (calcR0 == 0) {
    Serial.println("Peringatan: Koneksi bermasalah, R0 = 0. Periksa wiring!");
    while (1);
  }
}