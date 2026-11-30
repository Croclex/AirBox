// BME280 — температура, влажность, давление (I2C, адрес 0x76, запасной 0x77)
// Для SPI: Adafruit_BME280 BME280(BME280_CS); // hardware SPI
Adafruit_BME280 BME280;
bool BME280_Ok = false;

const float HPA_TO_MMHG = 0.750062F;

void BME280_Start() {
  BME280_Ok = BME280.begin(BME280_ADDRESS, &Wire) || BME280.begin(BME280_ADDRESS_ALT, &Wire);
  Serial.println(BME280_Ok ? "BME280 connected" : "BME280 NOT found (0x76/0x77)");
}

void BME280_UpdateData() {
  if (!BME280_Ok) {
    BME280_Start();  // повторная попытка, если датчик подключили позже
    if (!BME280_Ok) return;
  }
  Data.temperature = BME280.readTemperature();
  Data.humidity    = BME280.readHumidity();
  Data.pressure    = BME280.readPressure() / 100.0F * HPA_TO_MMHG;
}

// Режимы питания через библиотеку (сон ~0.1 мкА)
void BME280_SleepMode() {
  BME280.setSampling(Adafruit_BME280::MODE_SLEEP);
}

void BME280_ForcedMode() {
  // после измерения датчик сам уходит в сон; перед чтением вызвать BME280.takeForcedMeasurement()
  BME280.setSampling(Adafruit_BME280::MODE_FORCED);
}

void BME280_NormalMode() {
  BME280.setSampling(Adafruit_BME280::MODE_NORMAL);
}

void BME280_PrintDataToSerial() {
  Serial.printf("Temperature %.1f C\nHumidity %.1f %%\nPressure %.1f mmHg\n\n",
                Data.temperature, Data.humidity, Data.pressure);
}
