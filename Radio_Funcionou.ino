#include  <SPI.h>
#include <mcp2515.h>

#define PIN_SCK  18
#define PIN_MISO 19
#define PIN_MOSI 23
#define PIN_CS   5

MCP2515 mcp2515(PIN_CS);

unsigned long timer100ms  = 0;
unsigned long timer200ms  = 0;
unsigned long timer500ms  = 0;
unsigned long timer2000ms = 0;
unsigned long bootTime    = 0;

bool volumeGravado = false;

void sendFrame(uint32_t id, uint8_t dlc, const uint8_t *data) {
  struct can_frame frame;
  frame.can_id = id;
  frame.can_dlc = dlc;
  for (uint8_t i = 0; i < dlc; i++) {
    frame.data[i] = data[i];
  }

  unsigned long startWait = micros();
  while (mcp2515.sendMessage(&frame) == MCP2515::ERROR_ALLTXBUSY) {
    if (micros() - startWait > 3000) break;
    delayMicroseconds(100);
  }
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\n--- Emulador CAN Ford Sync 2 + ACM (Teste Volume 100% via DID 0xFDFA) ---");

  SPI.begin(PIN_SCK, PIN_MISO, PIN_MOSI, PIN_CS);
  mcp2515.reset();
  mcp2515.setBitrate(CAN_500KBPS, MCP_8MHZ);
  mcp2515.setNormalMode();
  bootTime = millis();
}

void loop() {
  unsigned long currentMillis = millis();

  // 0. Leitura CAN: Mantém anel NM vivo + imprime respostas UDS do ACM (0x72F)
  struct can_frame rxMsg;
  if (mcp2515.readMessage(&rxMsg) == MCP2515::ERROR_OK) {
    if (rxMsg.can_id == 0x50C || rxMsg.can_id == 0x5E2) {
      const uint8_t d501[] = {0x0C, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
      sendFrame(0x501, 8, d501);
    }
    if (rxMsg.can_id == 0x72F) {
      Serial.print("ACM UDS 0x72F: ");
      for (int i = 0; i < rxMsg.can_dlc; i++) {
        if (rxMsg.data[i] < 0x10) Serial.print("0");
        Serial.print(rxMsg.data[i], HEX);
        Serial.print(" ");
      }
      Serial.println();
    }
  }

  // 1. Ciclo rápido (100 ms): Ignição e BCM Power
  if (currentMillis - timer100ms >= 100) {
    timer100ms = currentMillis;
    const uint8_t d048[] = {0x00, 0x00, 0x00, 0x00, 0x07, 0x00, 0xE0, 0x00};
    const uint8_t d213[] = {0xFF, 0xFF, 0x08, 0x21, 0x80, 0x11, 0xFF, 0x41};
    const uint8_t d167[] = {0x00, 0x80, 0x00, 0x00, 0x00, 0x1A, 0x39, 0x00};
    const uint8_t d202[] = {0x04, 0xF3, 0x48, 0x00, 0x60, 0x00, 0x00, 0x00};
    const uint8_t d204[] = {0xC0, 0x00, 0x7D, 0x00, 0x00, 0x00, 0x00, 0x00};

    sendFrame(0x048, 8, d048);
    sendFrame(0x213, 8, d213);
    sendFrame(0x167, 8, d167);
    sendFrame(0x202, 8, d202);
    sendFrame(0x204, 8, d204);
  }

  // 2. Ciclo médio (200 ms): Presença FCIM + Handshake
  if (currentMillis - timer200ms >= 200) {
    timer200ms = currentMillis;
    const uint8_t d2A1[] = {0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00};
    const uint8_t d2D3[] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    const uint8_t d2D4[] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    const uint8_t d2DA[] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    const uint8_t d20A[] = {0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x07, 0xD0};

    sendFrame(0x2A1, 8, d2A1);
    sendFrame(0x2D3, 8, d2D3);
    sendFrame(0x2D4, 8, d2D4);
    sendFrame(0x2DA, 8, d2DA);
    sendFrame(0x20A, 8, d20A);
  }

  // 3. Ciclo lento (500 ms): Iluminação, Velocidade e Keep-Alive NM
  if (currentMillis - timer500ms >= 500) {
    timer500ms = currentMillis;
    const uint8_t d415[] = {0x0F, 0xFF, 0x00, 0x08, 0xC8, 0xFA, 0x0F, 0xFF};
    const uint8_t d109[] = {0x00, 0x03, 0x01, 0x00, 0x00, 0x00, 0x00, 0x28};
    const uint8_t d501[] = {0x62, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

    sendFrame(0x415, 8, d415);
    sendFrame(0x109, 8, d109);
    sendFrame(0x501, 8, d501);
  }

  // 4. Testa gravação UDS no DID 0xFDFA (00 11 -> 00 1E = 30) após 6 segundos
  if (!volumeGravado && (currentMillis - bootTime >= 6000)) {
    volumeGravado = true;
    Serial.println("Testando Volume = 30 (0x1E) no DID 0xFDFA do ACM...");

    const uint8_t udsExt[]  = {0x02, 0x10, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00};
    sendFrame(0x727, 8, udsExt);
    delay(60);

    // IO Control (0x2F) no 0xFDFA -> 00 1E 00 00
    const uint8_t udsIO[]   = {0x07, 0x2F, 0xFD, 0xFA, 0x03, 0x00, 0x1E, 0x00};
    sendFrame(0x727, 8, udsIO);
    delay(60);

    // WriteDataByIdentifier (0x2E) no 0xFDFA -> 00 1E 00 00
    const uint8_t udsWr[]   = {0x07, 0x2E, 0xFD, 0xFA, 0x00, 0x1E, 0x00, 0x00};
    sendFrame(0x727, 8, udsWr);
    delay(60);

    // Lê de volta o 0xFDFA para confirmar no Serial
    const uint8_t udsRead[] = {0x03, 0x22, 0xFD, 0xFA, 0x00, 0x00, 0x00, 0x00};
    sendFrame(0x727, 8, udsRead);
  }

  // 5. Mantém sessão UDS viva a cada 2s
  if (volumeGravado && (currentMillis - timer2000ms >= 2000)) {
    timer2000ms = currentMillis;
    const uint8_t testerPresent[] = {0x02, 0x3E, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00};
    sendFrame(0x727, 8, testerPresent);
  }
}