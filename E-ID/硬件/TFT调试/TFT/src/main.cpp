#include <Arduino.h>
#include <WiFi.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <U8g2_for_Adafruit_GFX.h>
#include "config.h"
#include "fetch_card.h"
#include "tft_display.h"

unsigned long lastBtnTime = 0;
const unsigned long DEBOUNCE_MS = 250;

void goToPage(int page) {
  currentPage = page;
  if (currentPage == 1) displayPage1();
  else displayPage2();
}

void setup() {
  Serial.begin(9600);
  tft.initR(INITR_BLACKTAB);
  tft.setRotation(1);
  tft.fillScreen(ST7735_BLACK);
  u8g2.begin(tft);

  // 按键初始化（内部上拉，按下为 LOW）
  pinMode(BTN_PAGE, INPUT_PULLUP);

  WiFi.begin(ssid, password);
  displayWiFiConnecting();  // 动画等待连接
  displayWiFiConnected();
  displayLoading();

  if (fetchCardData()) displayCard();
  else displayError("未找到该姓名");
}

void loop() {
  if (millis() - lastBtnTime < DEBOUNCE_MS) return;

  if (digitalRead(BTN_PAGE) == LOW) {
    goToPage(currentPage == 1 ? 2 : 1);
    lastBtnTime = millis();
  }
}
