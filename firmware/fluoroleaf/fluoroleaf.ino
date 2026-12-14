#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <RTClib.h>
#include <esp_timer.h>
#include <math.h>
RTC_DS3231 rtc;
File logFile;
int64_t baseUs;
uint32_t baseUtc;
int64_t nextFlush;
void stopNode(const char *why) {
  Serial.println(why);
  if (logFile) logFile.close();
  while (true) delay(1000);
}
void setupStorage() {
  Serial.begin(115200);
  Wire.begin(8, 9);
  SPI.begin(12, 13, 11, 10);
  pinMode(15, OUTPUT);
  digitalWrite(15, HIGH);
  if (!rtc.begin()) stopNode("RTC missing");
  Serial.setTimeout(200);
  // Send a POSIX second over USB during the first eight seconds of boot.
  for (int i=0; i<80; ++i) {
    if (Serial.available()) {
      String line=Serial.readStringUntil('\n');
      line.trim();
      if (line.length()==10 && line.toInt()>=1704067200L) {
        rtc.adjust(DateTime((uint32_t)line.toInt()));
        break;
      }
    }
    delay(100);
  }
  if (rtc.lostPower()) stopNode("Set RTC in UTC over USB and restart");
  uint32_t old=rtc.now().unixtime();
  int64_t deadline=esp_timer_get_time()+1500000;
  do {
    baseUtc=rtc.now().unixtime();
    baseUs=esp_timer_get_time();
    if (baseUs>deadline) stopNode("RTC did not tick");
  } while (baseUtc==old);
  if (!SD.begin(10)) stopNode("SD mount failed");
  char path[24];
  for (unsigned i=0; i<100000; ++i) {
    snprintf(path,sizeof(path),"/run%05u.csv",i);
    if (!SD.exists(path)) {
      logFile=SD.open(path,FILE_WRITE);
      break;
    }
  }
  if (!logFile) stopNode("Cannot create run file");
  analogReadResolution(12);
}
uint64_t utcMs() {
  return uint64_t(baseUtc)*1000+(esp_timer_get_time()-baseUs)/1000;
}
void row(const char *line) {
  if (!logFile.println(line)) stopNode("SD write failed");
  if (esp_timer_get_time()>=nextFlush) {
    logFile.flush();
    if (logFile.getWriteError()) stopNode("SD flush failed");
    nextFlush=esp_timer_get_time()+1000000;
  }
}
void waitSlot(int64_t &next, int64_t period) {
  int64_t now=esp_timer_get_time();
  if (next==0) next=now;
  while (next<now-period) next+=period;
  while (next-esp_timer_get_time()>3000) delay(1);
  while (esp_timer_get_time()<next) delayMicroseconds(80);
  next+=period;
}
void setup() {
  pinMode(1,INPUT_PULLUP);
  setupStorage();
  Serial1.begin(115200,SERIAL_8N1,16,17); Serial1.setTimeout(2000);
  row("utc_ms,status,dark_code,fo,fj,fi,fm,tfm_us,trace");
  Serial.println("Send M after dark adaptation and closing the clip");
}
void loop() {
  bool pressed=digitalRead(1)==LOW;
  bool serialRequest=Serial.available() && Serial.read()=='M';
  if (!pressed && !serialRequest) {delay(10);return;}
  while (digitalRead(1)==LOW) delay(10);
  while (Serial1.available()) Serial1.read();
  uint64_t start=utcMs();
  Serial1.write('F');
  String summary=Serial1.readStringUntil('\n');
  String trace=Serial1.readStringUntil('\n');
  summary.trim(); trace.trim();
  if (summary.length()==0) summary="capture_lost,,,,,,";
  String line=String((unsigned long long)start)+","+summary+","+trace;
  row(line.c_str());
  logFile.flush(); Serial.println(summary);
}
