ESP32 WS2811 LED Strip

1. About: an ESP32 controls an addressable WS2811 LED strip. Firmware is updated over Wi-Fi (OTA), and the strip is controlled through a Telegram bot.

2. Hardware: ESP32, WS2811 LED strip 12 V (71 pixels), 12 V power supply, 74HCT245.

3. Wiring: GPIO 16 → 74HCT245 → strip DATA, with a common ground.
   - 74HCT245 pin 1 (DIR) → 5V
   - 74HCT245 pin 2 (A1) → ESP32 GPIO 16
   - 74HCT245 pin 10 (GND) → GND
   - 74HCT245 pin 18 (B1) → strip DATA
   - 74HCT245 pin 19 (OE) → GND
   - 74HCT245 pin 20 (VCC) → ESP32 5V
   - Strip 12V → power supply +
   - Strip GND → power supply − and ESP32 GND
   Never connect 12 V to the ESP32 or to the 74HCT245.

4. Secrets — set these in include/secrets.h:
   - your Wi-Fi name (ssid), Wi-Fi password and Telegram