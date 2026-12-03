# Development journal — reconstructed from actual Dec 3 session

- Set up two breadboards to expose ESP32 pins; wired and tested green LED.
- Upload failed because the CP2102 serial driver was unavailable; installed driver and uploaded successfully. Avoided assuming COM3.
- Added light sensor voltage divider; measured changing analog readings, including about 3000 in bright light.
- Tested onboard BOOT input. Duplicate constants caused compilation errors; replaced entire main.cpp rather than appending. LED later failed because resistor leads touched; separated the leads, and retest succeeded.
- Built active buzzer driver with 2N2222. Continuous ringing remained after grounding the base and replacing the transistor. Removing the transistor stopped the sound; moved switching circuit to an unused breadboard area and restored signal through the base resistor. Automatic buzzer test worked.
- Integrated the local ESP32 web server and canvas artwork. VS Code Restricted Mode prevented PlatformIO from loading; opened trusted project. Final LED does not blink continuously: it flashes after a webpage command following BOOT. Student confirmed seven integration tests passed.

## LLM use and corrections
ChatGPT helped draft the code, propose wiring, diagnose faults and prepare documentation. Suggested COM3 was only an example and did not exist on the computer. Early breadboard coordinates and transistor orientation were uncertain; these were not reliable substitutes for checking real pins and testing the circuit. Incremental hardware tests, visual checks and rebuilding the driver in a clear area made the result work. The final documentation was assembled after testing. No WIP Week 11/12 attendance or commit dates are claimed.
