#include <Arduino.h>
#include <RadioLib.h>

#define PIN_SCK   18
#define PIN_MISO  19
#define PIN_MOSI  23
#define PIN_NSS    5
#define PIN_DIO1  27
#define PIN_RST   13
#define PIN_BUSY   4
#define PIN_TXEN  25
#define PIN_RXEN  26

Module radioModule(PIN_NSS, PIN_DIO1, PIN_RST, PIN_BUSY);
SX1280 radio(&radioModule);

const int8_t TX_POWER_DBM = -18;  // the RFX2401C adds about 25 dB; never set above 0

uint32_t counter = 0;

void setup() {
  Serial.begin(115200);
  SPI.begin(PIN_SCK, PIN_MISO, PIN_MOSI, PIN_NSS);

  radio.setRfSwitchPins(PIN_RXEN, PIN_TXEN);

  // 2440 MHz, 812.5 kHz BW, SF9, CR 4/7, private sync word
  int state = radio.begin(2440.0, 812.5, 9, 7, RADIOLIB_SX128X_SYNC_WORD_PRIVATE, TX_POWER_DBM);
  if (state != RADIOLIB_ERR_NONE) {
    Serial.print("SX1280 init failed, code ");
    Serial.println(state);
    while (true) delay(1000);
  }
  // No DC-DC inductor on this board, so switch the SX1280 back to LDO mode.
  // RadioLib's begin() sets DC-DC mode, and has no LDO setter, so send the command directly.
  uint8_t regulator = RADIOLIB_SX128X_REGULATOR_LDO;
  state = radioModule.SPIwriteStream(RADIOLIB_SX128X_CMD_SET_REGULATOR_MODE, &regulator, 1);
  if (state != RADIOLIB_ERR_NONE) {
    Serial.print("LDO mode failed, code ");
    Serial.println(state);
    while (true) delay(1000);
  }
  Serial.println("Transmitter ready");
}

void loop() {
  String msg = "Hello #" + String(counter++);
  int state = radio.transmit(msg);
  if (state == RADIOLIB_ERR_NONE) {
    Serial.print("Sent: ");
    Serial.println(msg);
  } else {
    Serial.print("Send failed, code ");
    Serial.println(state);
  }
  delay(1000);
}
