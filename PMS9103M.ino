// PMS9103M — частицы PM1.0 / PM2.5 / PM10 (UART0, 9600 8N1, активный режим — кадр раз в ~1 сек)
// Кадр 32 байта: 0x42 0x4D, длина(2)=28, 13 слов данных, контрольная сумма(2)
//
// UART0 выведен через GPIO-матрицу на свободные пины. Штатные пины UART0 (GPIO16/17) не используем:
// туда пишет загрузчик при старте, а на платах с двумя USB-C они ещё и заняты USB-UART мостом.
HardwareSerial& PMS9103M_Serial = Serial0;
#define PMS9103M_RX_PIN 15  // к TX датчика (пин 9 разъёма)
#define PMS9103M_TX_PIN 14  // к RX датчика (пин 7 разъёма)
#define PMS_FRAME_LEN 32

uint8_t PMS_Frame[PMS_FRAME_LEN];
uint8_t PMS_Index = 0;
uint16_t PMS_PM1 = 0, PMS_PM25 = 0, PMS_PM10 = 0;
unsigned long PMS_LastFrame = 0;  // millis() последнего корректного кадра, 0 = ещё не было

void PMS9103M_Start() {
  // Отладочные сообщения ядра по умолчанию идут в UART0 — отключаем, чтобы они не уходили в датчик
  PMS9103M_Serial.setDebugOutput(false);
  PMS9103M_Serial.begin(9600, SERIAL_8N1, PMS9103M_RX_PIN, PMS9103M_TX_PIN);
  Serial.println("PMS9103M started");
}

static uint16_t PMS_Word(uint8_t i) {
  return ((uint16_t)PMS_Frame[i] << 8) | PMS_Frame[i + 1];
}

// Вызывать в loop(): забирает байты из UART и разбирает кадры без блокировки
void PMS9103M_Poll() {
  while (PMS9103M_Serial.available()) {
    uint8_t b = PMS9103M_Serial.read();

    // синхронизация по заголовку 0x42 0x4D
    if (PMS_Index == 0 && b != 0x42) continue;
    if (PMS_Index == 1 && b != 0x4D) {
      PMS_Index = (b == 0x42) ? 1 : 0;
      continue;
    }

    PMS_Frame[PMS_Index++] = b;
    if (PMS_Index < PMS_FRAME_LEN) continue;
    PMS_Index = 0;

    uint16_t sum = 0;
    for (uint8_t i = 0; i < PMS_FRAME_LEN - 2; i++) sum += PMS_Frame[i];
    if (PMS_Word(2) != 28 || sum != PMS_Word(30)) continue;  // битый кадр

    // байты 10..15 — концентрации при атмосферных условиях, мкг/м³
    PMS_PM1  = PMS_Word(10);
    PMS_PM25 = PMS_Word(12);
    PMS_PM10 = PMS_Word(14);
    PMS_LastFrame = millis();
  }
}

// Копирует последние значения в Data; если датчик молчит >30 сек — «нет данных»
void PMS9103M_UpdateData() {
  bool fresh = PMS_LastFrame != 0 && millis() - PMS_LastFrame < 30000UL;
  Data.pm1  = fresh ? PMS_PM1 : -1;
  Data.pm25 = fresh ? PMS_PM25 : -1;
  Data.pm10 = fresh ? PMS_PM10 : -1;
}

static void PMS9103M_SendCommand(uint8_t cmd, uint8_t dataH, uint8_t dataL) {
  uint8_t frame[7] = { 0x42, 0x4D, cmd, dataH, dataL, 0, 0 };
  uint16_t sum = 0;
  for (uint8_t i = 0; i < 5; i++) sum += frame[i];
  frame[5] = sum >> 8;
  frame[6] = sum & 0xFF;
  PMS9103M_Serial.write(frame, sizeof(frame));
}

void PMS9103M_Sleep() { PMS9103M_SendCommand(0xE4, 0x00, 0x00); }
void PMS9103M_Wake()  { PMS9103M_SendCommand(0xE4, 0x00, 0x01); }  // после пробуждения ~30 сек до стабильных данных

void PMS9103M_PrintDataToSerial() {
  Serial.printf("PM1.0 %d, PM2.5 %d, PM10 %d ug/m3\n", Data.pm1, Data.pm25, Data.pm10);
}
