# Living Window — BDI310
An interactive digital window that responds to ambient light and physical interaction.

## Upload and run
1. Clone or download this repository, then open the folder containing platformio.ini in VS Code with PlatformIO installed.
2. Close Serial Monitor. Plug in the ESP32 with the tested wiring unchanged. Click PlatformIO Upload. The build script embeds website/index.html automatically; no filesystem upload is necessary.
3. Join Wi-Fi network LivingWindow with password window123. Windows may say No Internet; stay connected. Open http://192.168.4.1 in your browser. If necessary, check Serial Monitor at 115200 baud for the IP address.
4. Keep one browser tab open. Cover the sensor for night; illuminate it for day. Press BOOT after startup to create a firefly or shooting star and flash the physical green LED. Click Play Chime for a short buzzer sound. Both outputs are off by default.

## Edit or preview the website
Open website/index.html directly in a browser or through Live Server on localhost. Preview controls simulate day/night and BOOT; they do not send hardware commands. Upload again after editing the HTML to update the ESP32-hosted version. The page is self-contained and uses no external web services.

## Hardware / calibration
LED GPIO25; photoresistor GPIO34; onboard BOOT GPIO0; active buzzer GPIO26 through the tested transistor driver. Preserve the current-limited circuit; the buzzer rating was not independently confirmed. Initial day/night threshold: 1900, with 100 units of hysteresis.

## Documentation
- [Build documentation](docs/build.md)
- [Testing findings](docs/findings.md)
- [Development journal and LLM corrections](docs/journal.md)
- [Pseudocode](docs/pseudocode.md)
- [Design references](docs/design-notes.md)

All seven integration tests were reported passed by the student on December 3, 2026. The online commits document publication and packaging today; they are not earlier WIP-week commits. The live project requires the physical ESP32 and its local network.
