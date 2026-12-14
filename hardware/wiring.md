# Wiring and installation

```
ESP32-S3 DevKitC-1      Connection
5V / GND                Regulated 5 V input / common return
3V3                     RTC and SD logic
GPIO8 / GPIO9           SDA / SCL, 4.7 kΩ pull-ups to 3.3 V total
GPIO12 / 11 / 13 / 10   SD SCK / MOSI / MISO / CS
DS3231                  I²C 0x68, VBAT to backup cell
GPIO16 / GPIO17         UART from Pico GP0 (TX) / to Pico GP1 (RX)
GPIO1                   Push button to ground
```

Pico: GP15 → 100 Ω → gate of an AO3400A N-channel MOSFET, with 100 kΩ gate to ground. 5 V → 5.6 Ω (1 W) → LED anode; LED cathode → drain; source → ground. Put 470 µF across the 5 V rail at the LED. Measure the LED current and adjust the resistor to stay within its rating (nominally about 0.35 A). The LED lights a 5 mm spot at 45°; the photodiode looks straight down at the leaf behind the >685 nm filter, with a black baffle between them.

BPW34 anode to ground, cathode to the OPA320 inverting input. Non-inverting input at 0.30 V (100 kΩ from 3.3 V, 10 kΩ to ground, 1 µF bypass). Feedback 100 kΩ in parallel with 22 pF. Output → Pico GP26/ADC0. Change the feedback resistor so the leaf peak lands between 1 and 2.5 V. Common ground; 5 V to Pico VSYS.

Decouple each board with 100 nF and 10 µF. Use sealed cable entries and keep the sensing surfaces clear of coating. Keep the shutter closed over the viewing aperture until the clip is docked on the leaf. Use the unit unplugged from mains.

[OPA320](https://www.ti.com/product/OPA320) · [RP2040 data sheet](https://datasheets.raspberrypi.com/rp2040/rp2040-datasheet.pdf)
