# Irene Sky Racer (ESP32)

Offline home Wi-Fi arcade racing game hosted from an ESP32.

## Hardware Pins
- **Steering Potentiometer:** GPIO 34
- **Gas Button:** GPIO 12 (to GND, `INPUT_PULLUP`)
- **Brake Button:** GPIO 14 (to GND, `INPUT_PULLUP`)
- **Turbo Button:** GPIO 27 (to GND, `INPUT_PULLUP`)
- **Reverse Button:** GPIO 13 (to GND, `INPUT_PULLUP`)

## Setup
1. Open `irene_sky_racer.ino` in Arduino IDE.
2. Replace `YOUR_WIFI_NAME` and `YOUR_WIFI_PASSWORD` with your Wi-Fi details.
3. Upload to your ESP32 and open the Serial Monitor (115200 baud) to see the local IP address.
4. Open that IP address in your phone or computer browser on the same Wi-Fi network.
