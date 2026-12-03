#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

const int LED_PIN = 25, LIGHT_SENSOR = 34, BUTTON_PIN = 0, BUZZER_PIN = 26;
const int DAY_THRESHOLD = 1900, HYSTERESIS = 100;
WebServer server(80);
float lightLevel = 0;
bool day = false, stableButton = HIGH, lastRaw = HIGH;
uint32_t lastChange = 0, presses = 0, lastSample = 0, lastLog = 0;
uint32_t ledStart = 0, buzzerStart = 0;
bool ledOn = false, buzzerOn = false;

#include "webpage.h"

void noCache(){server.sendHeader("Cache-Control", "no-store");}
void setup(){
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT); pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW); digitalWrite(BUZZER_PIN, LOW);
  pinMode(LIGHT_SENSOR, INPUT); pinMode(BUTTON_PIN, INPUT_PULLUP);
  analogReadResolution(12); lightLevel=analogRead(LIGHT_SENSOR); day=lightLevel>=DAY_THRESHOLD;
  stableButton=lastRaw=digitalRead(BUTTON_PIN);
  WiFi.mode(WIFI_AP);
  if(!WiFi.softAP("LivingWindow", "window123")){Serial.println("Wi-Fi access point failed");}
  Serial.print("Open http://"); Serial.println(WiFi.softAPIP());
  server.on("/", HTTP_GET, [](){noCache();server.send_P(200,"text/html; charset=utf-8",PAGE);});
  server.on("/api/state",HTTP_GET,[](){char json[120];snprintf(json,sizeof(json),"{\"light\":%d,\"day\":%s,\"presses\":%lu}",(int)lightLevel,day?"true":"false",(unsigned long)presses);noCache();server.send(200,"application/json",json);});
  server.on("/api/led",HTTP_POST,[](){digitalWrite(LED_PIN,HIGH);ledOn=true;ledStart=millis();server.send(200,"text/plain","OK");});
  server.on("/api/chime",HTTP_POST,[](){if(!buzzerOn){digitalWrite(BUZZER_PIN,HIGH);buzzerOn=true;buzzerStart=millis();}server.send(200,"text/plain","OK");});
  server.begin();
}
void loop(){
  uint32_t now=millis();
  if(now-lastSample>=50){lastSample=now;lightLevel=.8f*lightLevel+.2f*analogRead(LIGHT_SENSOR);if(day && lightLevel<DAY_THRESHOLD-HYSTERESIS)day=false;else if(!day && lightLevel>DAY_THRESHOLD+HYSTERESIS)day=true;}
  bool raw=digitalRead(BUTTON_PIN);
  if(raw!=lastRaw){lastRaw=raw;lastChange=now;}
  if(raw!=stableButton && now-lastChange>=30){stableButton=raw;if(stableButton==LOW)presses++;}
  if(ledOn && now-ledStart>=220){digitalWrite(LED_PIN,LOW);ledOn=false;}
  if(buzzerOn && now-buzzerStart>=300){digitalWrite(BUZZER_PIN,LOW);buzzerOn=false;}
  if(now-lastLog>=1000){lastLog=now;Serial.printf("Light: %d | %s | Presses: %lu | LED: %s | Buzzer: %s\n",(int)lightLevel,day?"DAY":"NIGHT",(unsigned long)presses,ledOn?"ON":"OFF",buzzerOn?"ON":"OFF");}
  server.handleClient();delay(2);
}
