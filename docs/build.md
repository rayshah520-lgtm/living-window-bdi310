# Build documentation — Living Window

## Hardware
- ESP32 development board (PlatformIO esp32dev / Arduino), USB-powered, two breadboards.
- Green LED: GPIO25, series 220 ohm resistor, common ground.
- Photoresistor: 3.3 V voltage divider with 10 kΩ pull-down, midpoint GPIO34.
- Physical button: onboard BOOT, GPIO0, internal pull-up; active LOW. Press after boot.
- Active buzzer: GPIO26 controls 2N2222 NPN base through 1 kΩ; emitter to common ground, collector to buzzer negative. Buzzer positive supplied through the temporary 220 Ω current-limiting resistor from 3.3 V; protection diode across buzzer, striped end toward positive. Buzzer voltage rating was not independently verified. Preserve the tested circuit; do not increase voltage without a verified rating.

## Communication
ESP32 hosts its own access point and HTTP server. Join LivingWindow (password window123), then open http://192.168.4.1. This is a local address, not a public website. Browser polls GET /api/state for light, day and press count; POST /api/led flashes the LED for 220 ms; POST /api/chime sounds the active buzzer for 300 ms. PlatformIO embeds the HTML during build.

## Implementation notes
Sample every 50 ms, smooth with 0.8 previous + 0.2 new; 1900 initial threshold, switch night below 1800 and day above 2000. BOOT debounce 30 ms. Browser polls again 160 ms after each response. Phone layout changes at 520 px; footer stacks. See pseudocode.md for full logic and error handling.
