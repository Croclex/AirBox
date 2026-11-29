// //Display settings
// Adafruit_SSD1306 display(128, 64, &Wire, -1);  //Display object creation
// bool DarkTheme = true;
// #define SSD1306_Address 0x3C //(usually 0x3C)
// //I2C_SDA 4
// //I2C_SCL 5 

// //Logo at startup
// #define LOGO_HEIGHT 32
// #define LOGO_WIDTH 32
// //const byte PROGMEM settings_logo[] = { 0, 0, 0, 0, 0, 0, 56, 0, 0, 0, 120, 0, 0, 0, 238, 0, 0, 7, 135, 192, 0, 14, 1, 192, 0, 12, 120, 192, 0, 4, 204, 192, 0, 4, 196, 192, 0, 4, 196, 192, 0, 4, 108, 192, 0,
// //12, 120, 192, 0, 15, 1, 192, 1, 231, 199, 192, 1, 240, 204, 0, 7, 58, 120, 0, 60, 15, 59, 128, 48, 195, 7, 192, 51, 227, 14, 240, 19, 50, 120, 60, 50, 18, 192, 6, 19, 50, 103, 198, 49, 243, 102, 68, 32, 131,
// //108, 100, 60, 15, 100, 108, 7, 56, 103, 198, 3, 96, 67, 134, 1, 224, 120, 30, 0, 0, 62, 124, 0, 0, 6, 192, 0, 0, 3, 192, 0, 0, 0, 0 };

// void SSD1306_Start() {
//   if (!display.begin(SSD1306_SWITCHCAPVCC, SSD1306_Address)) {
//     while (1) {
//       //зависаем
//     }
//   } else {
//     display.setTextColor(SSD1306_WHITE);
//     //SSD1306_DrawBitmapLogo();
//   }
// }

// void SSD1306_DrawBitmapLogo() {
//   display.clearDisplay();
//   display.drawBitmap(
//     (display.width() - LOGO_WIDTH) / 2,
//     (display.height() - LOGO_HEIGHT) / 2,
//     settings_logo, LOGO_WIDTH, LOGO_HEIGHT, 1);
//   display.display();
//   delay(1000);
//   display.clearDisplay();
// }

// void SSD1306_ChangeTheme() {
//   display.invertDisplay(DarkTheme);
//   DarkTheme = !DarkTheme;
// }

// //Pretty charging animation
// void SSD1306_DrawChargingPicture() {
//   /*When USB-C power connected
//   display.clearDisplay();
//   display.setCursor(0, 0);
//   display.display();
//   */
// }

// void SSD1306_DrawWifiConnectedPicture() {}

// void SSD1306_DrawTGBotConnectedPicture() {}

// void SSD1306_DrawBluetoothConnected() {}

// void SSD1306_Display_EnviromentData() {
//   display.clearDisplay();
//   display.setCursor(0, 0);
//   display.setTextSize(2);
//   display.println(WhatTime());
//   display.setTextSize(1);
//   display.println("Temperature " + BME280_Temperature + "c");
//   display.println("Humidity " + BME280_Humidity + " %");
//   display.println("Pressure " + BME280_Pressure_mmHg + " mmHg");
//   //display.println("Altitude " + BME280_Altitude + " m");
//   display.println("CO2 " + MHZ19B_CO2 + " ppm");
//   //display.println("MHZ-19B temp. " + String(myMHZ19.getTemperature()) + " *C");
//   display.println("PM2.5 " + String(PM25) + ", PM10 " + String(PM10));
//   display.display();
// }

// void SSD1306_DisplayTime() {
//   display.clearDisplay();
//   display.setCursor(0, 0);
//   display.setTextSize(2);
//   display.println(WhatTime());
//   display.display();
// }