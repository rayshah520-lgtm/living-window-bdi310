# Findings and validation

Observed in the student's development session on December 3, 2026: the serial monitor showed light values 862–989; the student reported a reading of approximately 3000 under illumination. The LED blinked, the BOOT press/release states appeared, and the active buzzer sounded on an automatic test after the transistor circuit was relocated and reconnected. The student subsequently reported that all seven integrated tests passed: webpage loads, LED flashes after BOOT, bright mode, dark mode, day firefly, night shooting star, Play Chime sounds the physical buzzer. These are student-reported outcomes; no final live recording or independent verification is included.

Browser render checks: four screenshots were rendered from the actual HTML with controlled simulated API responses (connecting, daylight, phone-width night, and connection error). These are design/state references, not captures of the live ESP32. Phone-width render is 390 × 844 pixels. No physical phone test is independently documented.

Known limitations: no sensor validity check; pending HTTP request has no explicit timeout; LED failure text is transient; no verification that an acknowledged command physically sounded/flashed. Wi-Fi is local only. Buzzer voltage rating remains unknown.
