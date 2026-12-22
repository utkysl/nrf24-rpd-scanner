# ESP8266 2.4 GHz RPD Spectrum Scanner

Passive 2.400–2.525 GHz (126-channel) RF activity scanner using **ESP8266 (NodeMCU)**, **nRF24L01+PA+LNA (SMA)** with a 3.3V adapter board, and a **1.3" SH1106 I2C OLED (`0x3C`)** with `U8g2` paged buffering (`_1_`) and peak-hold bars.

## Wiring & Notes
* **RF (HSPI):** `CE=GPIO16 (D0)`, `CSN=GPIO15 (D8)`, `SCK=GPIO14 (D5)`, `MISO=GPIO12 (D6)`, `MOSI=GPIO13 (D7)`
* **OLED (I2C):** `SDA=GPIO4 (D2)`, `SCL=GPIO5 (D1)`, address `0x3C`
* **Power:** Clean 5V feed to the 3.3V adapter + common `GND`
* **Caveat:** RPD/carrier checks show relative activity (e.g., Wi-Fi/Bluetooth FHSS), not a calibrated dBm spectrum analyzer; UNO R3 hit SRAM/SPI issues during bring-up before moving to ESP8266 (`STATUS=0xE`, `CONFIG=0x3`, `RF_CH=0x4C`).
