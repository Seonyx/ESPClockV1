#include <ESP8266WiFi.h>
#include <time.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "credentials.h"

// Display settings
#define OLED_RESET -1
Adafruit_SSD1306 display(OLED_RESET);

// NTP settings
const char* ntpServer = "pool.ntp.org";
const char* tzString  = "CET-1CEST,M3.5.0,M10.5.0/3";

void setup() {
Serial.begin(115200);
delay(10);

// Initialize display
display.begin(SSD1306_SWITCHCAPVCC, 0x3C);

display.clearDisplay();
display.setTextSize(1);
display.setTextColor(WHITE);
display.setCursor(0, 0);
display.println("Connecting WiFi...");
display.display();

// Connect to WiFi
Serial.println();
Serial.print("Connecting to ");
Serial.println(ssid);

WiFi.begin(ssid, password);

while (WiFi.status() != WL_CONNECTED) {
delay(500);
Serial.print(".");
}

Serial.println("");
Serial.println("WiFi connected");
Serial.println("IP address: ");
Serial.println(WiFi.localIP());

display.clearDisplay();
display.setCursor(0, 0);
display.println("WiFi Connected!");
display.print("IP: ");
display.println(WiFi.localIP());
display.display();
delay(2000);

// Configure time with NTP
configTzTime(tzString, ntpServer);

Serial.println("Waiting for time sync...");
display.clearDisplay();
display.setCursor(0, 0);
display.println("Syncing time...");
display.display();

// Wait for time to be set
time_t now = time(nullptr);
while (now < 24 * 3600) {
delay(500);
Serial.print(".");
now = time(nullptr);
}

Serial.println("\nTime synchronized!");
display.clearDisplay();
display.setCursor(0, 0);
display.println("Time synced!");
display.display();
delay(1000);
}

void loop() {
time_t now = time(nullptr);
struct tm* timeinfo = localtime(&now);

// Clear display
display.clearDisplay();

// Display date
display.setTextSize(1);
display.setCursor(0, 0);
char dateStr[32];
strftime(dateStr, sizeof(dateStr), "%A, %d %B %Y", timeinfo);
display.println(dateStr);

// Display time (large)
display.setTextSize(3);
display.setCursor(10, 25);
char timeStr[10];
strftime(timeStr, sizeof(timeStr), "%H:%M:%S", timeinfo);
display.println(timeStr);

// Display timezone info
display.setTextSize(1);
display.setCursor(0, 56);
display.print("Madrid (");
display.print(timeinfo->tm_isdst ? "CEST" : "CET");
display.print(")");

display.display();

delay(1000);
}
