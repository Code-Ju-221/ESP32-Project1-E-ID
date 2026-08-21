#ifndef OLED_DISPLAY_H
#define OLED_DISPLAY_H

#include "config.h"

void displayCard() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_wqy12_t_gb2312);

  u8g2.drawUTF8(0, 12, ("【" + card.name + "】").c_str());

  if (card.job.length() > 0) {
    u8g2.drawUTF8(0, 22, ("职位:" + card.job).c_str());
  }
  if (card.phone.length() > 0) {
    u8g2.drawUTF8(0, 32, ("TEL:" + card.phone).c_str());
  }
  if (card.email.length() > 0) {
    u8g2.drawUTF8(0, 42, ("Mail:" + card.email).c_str());
  }
  if (card.intro.length() > 0) {
    u8g2.drawUTF8(0, 52, ("简介:" + card.intro).c_str());
  }
  if (card.github.length() > 0) {
    u8g2.drawUTF8(0, 62, ("Git:" + card.github).c_str());
  }

  u8g2.sendBuffer();
}

void displayError(String msg) {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_wqy12_t_gb2312);
  u8g2.drawUTF8(0, 24, "获取失败");
  u8g2.drawUTF8(0, 44, msg.c_str());
  u8g2.sendBuffer();
}

void displayStatus(String msg) {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_wqy12_t_gb2312);
  u8g2.drawUTF8(0, 32, msg.c_str());
  u8g2.sendBuffer();
}

#endif