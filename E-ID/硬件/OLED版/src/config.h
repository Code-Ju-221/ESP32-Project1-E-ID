#ifndef CONFIG_H
#define CONFIG_H

// ==================== WiFi 配置 ====================
const char* ssid = "ChinaNet-b2Ti";
const char* password = "mwi9m54v";

// ==================== Supabase 配置 ====================
String supabaseUrl = "https://qzxzsnxrjppfjnxxmxkt.supabase.co";
String supabaseKey = "sb_publishable_Ik24Q_jg-mxVutTdXqjbbw_Kn0xohJu";

// ==================== 查询配置 ====================
// 要查询的姓名，和天气项目里 String city = "富平" 一样用法
String queryName = "鞠泽轩";

// ==================== OLED 引脚定义 (7针 SPI) ====================
// OLED引脚: GND  VCC  D0(SCK)  D1(MOSI)  RES  DC  CS
// 对应ESP32: GND  3.3V  GPIO18   GPIO23   GPIO4   GPIO15  GPIO5
#define OLED_CS   5    // CS  片选
#define OLED_DC   15   // DC  数据/命令
#define OLED_RES  4    // RES 复位

// SSD1306 128x64 SPI 模式，硬件SPI（SCK=18, MOSI=23）
#include <U8g2lib.h>
U8G2_SSD1306_128X64_NONAME_F_4W_HW_SPI u8g2(U8G2_R0, OLED_CS, OLED_DC, OLED_RES);

// ==================== 名片数据结构 ====================
struct BusinessCard {
  String name;
  String job;
  String intro;
  String phone;
  String email;
  String github;
};

extern BusinessCard card;

#endif