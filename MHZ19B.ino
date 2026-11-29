// MH-Z19B — CO2 (UART1, GPIO19/20). На ESP32-C6 только два HP UART: UART0 (PMS9103M) и UART1 (MH-Z19B).
// Serial-монитор работает через встроенный USB (USB CDC On Boot: Enabled).
// После включения датчику нужно ~3 минуты на прогрев — первые показания неточные.
MHZ19 MHZ19B;
HardwareSerial& MHZ19B_Serial = Serial1;
#define MHZ19B_RX_PIN 19  // к TX датчика
#define MHZ19B_TX_PIN 20  // к RX датчика

void MHZ19B_Start() {
  MHZ19B_Serial.begin(9600, SERIAL_8N1, MHZ19B_RX_PIN, MHZ19B_TX_PIN);
  MHZ19B.begin(MHZ19B_Serial);
  MHZ19B.autoCalibration(false);  // ABC выкл. — для помещений без регулярного проветривания до 400 ppm
  Serial.println("MH-Z19B started");
}

void MHZ19B_UpdateCO2() {
  int co2 = MHZ19B.getCO2();
  Data.co2 = (MHZ19B.errorCode == RESULT_OK) ? co2 : -1;
}

void MHZ19B_Sleep() {
  // Команда 0x06 из исходного черновика (поддерживается не всеми ревизиями датчика)
  byte cmd[9] = { 0xFF, 0x01, 0x06, 0x00, 0, 0, 0, 0, 0 };
  MHZ19B_SendCommand(cmd);
}

void MHZ19B_Wake() {
  byte cmd[9] = { 0xFF, 0x01, 0x06, 0x01, 0, 0, 0, 0, 0 };
  MHZ19B_SendCommand(cmd);
}

// Калибровка нуля (400 ppm): датчик должен ≥20 минут пробыть на свежем воздухе
void MHZ19B_SetZeroLevel() {
  MHZ19B.calibrate();
}

void MHZ19B_SendCommand(byte* cmd) {
  byte sum = 0;
  for (int i = 1; i < 8; i++) sum += cmd[i];
  cmd[8] = 0xFF - sum + 1;
  MHZ19B_Serial.write(cmd, 9);
}
