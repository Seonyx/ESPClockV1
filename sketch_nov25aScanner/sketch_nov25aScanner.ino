#include <ESP8266WiFi.h>
#include <time.h>
#include <U8g2lib.h>
#include <Wire.h>

#include "credentials.h"

// Use SSD1306 constructor for SH1106 compatibility (fixes left garbage band)
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

const char* ntpServer = "pool.ntp.org";
const char* tzString  = "CET-1CEST,M3.5.0,M10.5.0/3";

void setup() {
  Serial.begin(115200);
  Wire.begin(14, 12);          // SDA=D5, SCL=D6

  u8g2.begin();
  u8g2.setContrast(200);

  // Startup splash
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x10_tr);
  u8g2.drawStr(25, 35, "Madrid");
  u8g2.sendBuffer();
  delay(1500);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  configTzTime(tzString, ntpServer);
}

void loop() {
  static time_t last = 0;
  time_t now = time(nullptr);
  if (now == last) { delay(100); return; }
  last = now;

  struct tm *t = localtime(&now);

  u8g2.clearBuffer();

  char buf[32];

  // Date – start at x=0
  strftime(buf, sizeof(buf), "%a  %d %b %Y", t);
  u8g2.setFont(u8g2_font_6x10_tr);
  u8g2.drawStr(0, 12, buf);

  // Time – big, safe, beautiful
  strftime(buf, sizeof(buf), "%H:%M:%S", t);
  u8g2.setFont(u8g2_font_profont22_tr);
  int w = u8g2.getStrWidth(buf);
  u8g2.drawStr((128 - w) / 2, 43, buf);

  // Bottom
  u8g2.setFont(u8g2_font_6x10_tr);
  snprintf(buf, sizeof(buf), "Madrid %s", t->tm_isdst ? "CEST" : "CET");
  u8g2.drawStr(0, 62, buf);

  u8g2.sendBuffer();
}
