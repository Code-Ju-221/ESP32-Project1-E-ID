#include <Arduino.h>
#include <WiFi.h>
#include "config.h"
#include "fetch_card.h"
#include "oled_display.h"

void setup() {
  Serial.begin(9600);
  
  u8g2.begin();
  u8g2.enableUTF8Print();
  displayStatus("WiFi连接中...");
  
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
  }
  Serial.print("IP:");
  Serial.println(WiFi.localIP());
  
  displayStatus("WiFi已连接");
  delay(1000);
  
  if (fetchCardData()) {
    displayCard();
  } else {
    displayError("未找到该姓名");
  }
}

void loop() {
  // delay(60000);
  // if (fetchCardData()) displayCard();
}