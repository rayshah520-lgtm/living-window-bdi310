# Pseudocode — actual firmware and browser logic

## ESP32
    initialize LED and buzzer OFF; BOOT input pull-up; ADC 12-bit
    light = read GPIO34; day = (light >= 1900)
    start local Wi-Fi AP; if failed, log failure; no automatic AP retry
    start HTTP server
    repeat:
      every 50 ms: light = 0.8 * light + 0.2 * ADC reading
      if day and light < 1800: day = false
      else if night and light > 2000: day = true
      if BOOT stable for >= 30 ms and changes to LOW: presses += 1
      if LED on for >= 220 ms: LED OFF
      if buzzer on for >= 300 ms: buzzer OFF
      handle HTTP requests
    GET /api/state -> {light, day, presses}
    POST /api/led -> LED ON; restart timer; return OK
    POST /api/chime -> if not already sounding, buzzer ON; start timer; return OK

## Browser
    start with Connecting... and disabled Play Chime
    poll /api/state; on success:
      set day target from server; animate blend toward target
      enable chime unless busy
      first response establishes press baseline (no replay)
      if press count increased: spawn up to 12 particles (day: firefly; night: shooting star)
      send POST /api/led; if failed, show LED command failed
      update baseline
    on rejected state request: show Waiting for ESP32; disable chime; retain last scene
    schedule next poll after 160 ms once current request settles
    on chime click while online and not busy:
      disable button; POST /api/chime
      success: Chime sent; failure: Try again
      after 800 ms: restore Play Chime; enable only if online

Known limitation: no explicit fetch timeout, no sensor-disconnect detection, and LED error status may be overwritten by the next successful poll. A pending fetch can leave the previous display visible. HTTP OK acknowledges a command, not independent physical feedback.
