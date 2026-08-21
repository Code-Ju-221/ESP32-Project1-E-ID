#ifndef CONFIG_H
#define CONFIG_H

#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <U8g2_for_Adafruit_GFX.h>

const char* ssid = "ChinaNet-b2Ti";
const char* password = "mwi9m54v";
const char* supabaseUrl = "https://qzxzsnxrjppfjnxxmxkt.supabase.co";
const char* supabaseKey = "sb_publishable_Ik24Q_jg-mxVutTdXqjbbw_Kn0xohJu";
const char* queryName = "鞠泽轩";

#define TFT_CS  5
#define TFT_DC  15
#define TFT_RST 4

#define BTN_PAGE  25

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);
U8G2_FOR_ADAFRUIT_GFX u8g2;

struct Card { String name, job, phone, email, intro, github, honor; };
extern Card card;

#endif