# ESP8266 2.4 GHz RPD Spectrum Scanner

A low-cost, passive 2.400–2.525 GHz RF activity scanner built with an **ESP8266 (NodeMCU)**, **nRF24L01+PA+LNA (SMA)**, and a **1.3" SH1106 I2C OLED (`0x3C`)**. Designed as an accessible hardware alternative to observe the 2.4 GHz ISM band without a dedicated SDR.

![2.4 GHz RPD Spectrum Scanner Demo](demo.jpeg)

---

## Theoretical & RF Background

### 1. 2.4 GHz ISM Band & PLL Channel Stepping
The nRF24L01+ transceiver synthesizes carrier frequencies across 126 discrete channels using an internal Phase-Locked Loop (PLL):

```math
f_{\mathrm{RF}} = 2400 + \mathrm{RF\_CH}\ (\mathrm{MHz}), \quad \mathrm{RF\_CH} \in [0, 125]
```

Each channel has a 1 MHz step size. When switching channels, the receiver requires a short PLL settling time (~130 µs) before sampling is valid.

### 2. RPD (Received Power Detector) Physics
Instead of demodulating packets, the scanner operates passively by polling the chip's **RPD** (and legacy Carrier Detect) register.
* The RPD flag triggers (`1`) whenever the in-band RF power at the receiver input exceeds approximately **$-64\text{ dBm}$** (roughly $4 \times 10^{-10}\text{ W}$).
* By sampling each channel $N$ times per sweep and plotting the hit ratio, the display approximates **duty-cycle / occupancy density** rather than instantaneous amplitude.

### 3. Observable Signal Signatures
* **Wi-Fi (802.11 b/g/n):** Occupies ~20 MHz wide blocks (primarily centered around Channels 1, 6, and 11 at 2412, 2437, and 2462 MHz). Appears as broad, sustained hills on the OLED.
* **Bluetooth (FHSS):** Uses Frequency-Hopping Spread Spectrum, jumping pseudo-randomly across 79 channels (1 MHz each) up to 1600 times per second. Appears as rapid, narrow spikes across the band—clearly visible when pairing or streaming to Bluetooth headphones.

---

## Hardware & Wiring

| Component | Details |
| :--- | :--- |
| **MCU** | ESP8266 (NodeMCU) — 3.3V logic, hardware HSPI & I2C |
| **RF Module** | nRF24L01+PA+LNA (SMA antenna) + 3.3V regulator adapter board |
| **Display** | 1.3" 128×64 SH1106 I2C OLED (`0x3C`) using `U8g2` paged buffer (`_1_`) |
| **Power** | External 5V supply to the RF adapter board with **common GND** |

* **HSPI (RF24):** `CE → GPIO16 (D0)`, `CSN → GPIO15 (D8)`, `SCK → GPIO14 (D5)`, `MISO → GPIO12 (D6)`, `MOSI → GPIO13 (D7)`
* **I2C (OLED):** `SDA → GPIO4 (D2)`, `SCL → GPIO5 (D1)`

---

## Engineering & Bring-Up Notes
* **Why ESP8266 over Arduino UNO R3:** Initial bring-up on an ATmega328P hit the 2 KB SRAM ceiling with full-buffer OLED drivers and suffered SPI bus instability (`STATUS=0x00`). Migrating to ESP8266 with native 3.3V logic and paged buffering (`U8G2_..._1_HW_I2C`) resolved both issues, verified via raw SPI register read/write tests (`STATUS=0x0E`, `CONFIG=0x03`, `RF_CH=0x4C`).
* **Limitations:** Because RPD is a binary threshold detector (~$-64\text{ dBm}$), this device is an **RF occupancy / activity monitor**, not a calibrated dBm spectrum analyzer. The PA+LNA front-end increases sensitivity, which can also saturate near strong transmitters.
