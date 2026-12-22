#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <RF24.h>
#include <U8g2lib.h>

// ESP8266 (NodeMCU) pinleri
const uint8_t PIN_CE  = 16; // D0
const uint8_t PIN_CSN = 15; // D8
const uint8_t PIN_SDA = 4;  // D2
const uint8_t PIN_SCL = 5;  // D1

U8G2_SH1106_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);
RF24 radio(PIN_CE, PIN_CSN);

const uint8_t NUM_CHANNELS = 126; // 2400 - 2525 MHz
uint8_t hits[NUM_CHANNELS];
const uint8_t SAMPLES_PER_CH = 120;

bool rfOk = false;

void setup() {
  Serial.begin(115200);
  delay(200);

  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.setClock(400000);

  u8g2.setI2CAddress(0x3C << 1);
  u8g2.begin();
  u8g2.setFont(u8g2_font_6x10_tf);

  SPI.begin();
  rfOk = radio.begin();

  if (!rfOk) {
    Serial.println(F("RF24 FAIL"));
  } else {
    radio.setAutoAck(false);
    radio.stopListening();
    radio.setAddressWidth(3);
    radio.setPALevel(RF24_PA_LOW);
    radio.setDataRate(RF24_1MBPS);
    Serial.println(F("RF24 OK"));
  }
}

void scanChannels() {
  memset(hits, 0, sizeof(hits));
  if (!rfOk) return;

  for (uint8_t ch = 0; ch < NUM_CHANNELS; ch++) {
    radio.setChannel(ch);
    radio.startListening();
    delayMicroseconds(130);

    uint8_t c = 0;
    for (uint8_t i = 0; i < SAMPLES_PER_CH; i++) {
      if (radio.testRPD() || radio.testCarrier()) {
        if (c < 255) c++;
      }
      delayMicroseconds(20);
    }
    radio.stopListening();
    hits[ch] = c;
    yield(); // ESP8266 WDT besleme
  }
}

void drawSpectrum() {
  const int baseY = 63;
  const int maxBarH = 48;

  u8g2.firstPage();
  do {
    u8g2.setCursor(0, 10);
    if (!rfOk) {
      u8g2.print(F("RF24 FAIL"));
    } else {
      u8g2.print(F("2.4G RPD ESP8266"));
    }

    for (uint8_t ch = 0; ch < NUM_CHANNELS; ch++) {
      uint8_t v = hits[ch];
      if (v > SAMPLES_PER_CH) v = SAMPLES_PER_CH;
      int h = (v * maxBarH) / SAMPLES_PER_CH;
      if (h > 0) {
        u8g2.drawVLine(ch, baseY - h, h);
      }
    }

    // Yaklasik Wi-Fi 1 / 6 / 11 referans isaretleri
    u8g2.drawPixel(12, 13);
    u8g2.drawPixel(37, 13);
    u8g2.drawPixel(62, 13);
  } while (u8g2.nextPage());
}

void loop() {
  scanChannels();
  drawSpectrum();

  if (rfOk) {
    for (uint8_t ch = 0; ch < NUM_CHANNELS; ch++) {
      Serial.print(hits[ch]);
      Serial.print(ch < NUM_CHANNELS - 1 ? ',' : '\n');
    }
  }
  delay(100);
}
