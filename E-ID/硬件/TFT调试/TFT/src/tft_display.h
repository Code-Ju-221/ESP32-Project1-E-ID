#ifndef TFT_DISPLAY_H
#define TFT_DISPLAY_H

#include "config.h"
#include <WiFi.h>

int currentPage = 1;

// ---- 通用：绘制姓名头部 ----
void drawNameHeader() {
  u8g2.setFont(u8g2_font_wqy12_t_gb2312);
  u8g2.setForegroundColor(ST7735_CYAN);
  int w = u8g2.getUTF8Width(card.name.c_str());
  u8g2.setCursor((160 - w) / 2, 16);
  u8g2.print(card.name);
  tft.drawFastHLine(0, 22, 160, ST7735_WHITE);
  // 左右装饰小方块
  tft.fillRect(2, 18, 4, 4, ST7735_CYAN);
  tft.fillRect(154, 18, 4, 4, ST7735_CYAN);
}

// ---- 通用：绘制页码指示器 ----
void drawPageIndicator(int page) {
  tft.drawFastHLine(0, 104, 160, ST7735_WHITE);
  u8g2.setFont(u8g2_font_wqy12_t_gb2312);
  // 左下：品牌
  u8g2.setForegroundColor(ST7735_MAGENTA);
  u8g2.setCursor(2, 122);
  u8g2.print("ESP32");
  // 中间：页码
  u8g2.setForegroundColor(ST7735_WHITE);
  String ind = String(page) + "/2";
  int iw = u8g2.getUTF8Width(ind.c_str());
  u8g2.setCursor((160 - iw) / 2, 122);
  u8g2.print(ind);
  // 右箭头（第1页提示可往后翻）
  if (page == 1) {
    tft.fillTriangle(112, 113, 112, 123, 120, 118, ST7735_WHITE);
  }
  // 左箭头（第2页提示可往前翻）
  if (page == 2) {
    tft.fillTriangle(48, 118, 56, 113, 56, 123, ST7735_WHITE);
  }
}

// ---- 收集所有能放下的候选，随机挑一个（每次启动都不同）----
bool funSeeded = false;
const char* fitTextRandom(int remainingPx, const char** candidates, int count) {
  if (!funSeeded) {
    randomSeed(esp_random());  // ESP32硬件随机数，每次启动不同
    funSeeded = true;
  }
  const char* fits[24];
  int fitCount = 0;
  for (int i = 0; i < count && fitCount < 24; i++) {
    int w = u8g2.getUTF8Width(candidates[i]);
    if (w <= remainingPx) {
      fits[fitCount++] = candidates[i];
    }
  }
  if (fitCount == 0) return "";
  return fits[random(fitCount)];
}

// ---- 在文字末尾用装饰点填充剩余空间 ----
void fillTrail(int startX, int y, int rightEdge, uint16_t color) {
  u8g2.setForegroundColor(color);
  int x = startX;
  while (x < rightEdge - 2) {
    tft.drawPixel(x, y - 4, color);  // 中点位置画小点
    x += 4;
  }
}

// ---- 通用：绘制一行信息（标签+值+随机匹配趣味文字）----
void drawInfoLine(int y, const char* label, String value, uint16_t labelColor,
                  uint16_t valueColor,
                  const char** funOptions, int funCount,
                  uint16_t funColor) {
  const int RIGHT_MARGIN = 3;
  const int LEFT_X = 12;

  // 彩色小圆点
  tft.fillCircle(5, y - 4, 2, funColor);

  // 标签
  u8g2.setForegroundColor(labelColor);
  u8g2.setCursor(LEFT_X, y);
  u8g2.print(label);

  // 值
  String displayVal = value.length() > 0 ? value : "---";
  u8g2.setForegroundColor(valueColor);
  u8g2.print(displayVal);

  // 精确计算已用宽度
  int labelW = u8g2.getUTF8Width(label);
  int valueW = u8g2.getUTF8Width(displayVal.c_str());
  int usedW = LEFT_X + labelW + valueW;
  int available = 160 - RIGHT_MARGIN - usedW;

  // 从所有能放下的候选中随机选一个
  int spaceW = u8g2.getUTF8Width(" ");
  const char* fun = fitTextRandom(available - spaceW, funOptions, funCount);

  if (strlen(fun) > 0) {
    u8g2.setForegroundColor(funColor);
    u8g2.print(" ");
    u8g2.print(fun);
  }
}

// ---- 各字段的趣味文案候选池（每个字段16-20个，各种长度混合）----
const char* FUN_JOB[] = {
  "!", "v", "*", "^", "Go!", "Yes!", "At work!", "My job!",
  "On it!", "Working~", "My dream job!", "Doing what I love!",
  "Building the future!", "Making things happen!", "Living the dream!",
  "Passion at work!", "Creating every day!", "Hard at work!",
  "Doing my best!", "On a mission!"
};
const char* FUN_PHONE[] = {
  "~", "#", "*", ">", "ring~", "call me", "ping me~", "say hi~",
  "ring ring~", "let's talk!", "call me maybe!", "reach me here!",
  "let's chat soon!", "always connected!", "give me a ring!",
  "text me anytime!", "don't be shy!", "let's catch up!",
  "waiting for you!", "stay in touch!"
};
const char* FUN_EMAIL[] = {
  "@", "*", "<3", "~", "@me", "write~", "mail me!", "say hi!",
  "write to me!", "drop a line!", "let's connect!", "send a note!",
  "say hello anytime!", "always happy to read!", "my inbox is open!",
  "write me soon!", "let's collaborate!", "ideas welcome!",
  "ping me by mail!", "let's stay in touch!"
};
const char* FUN_INTRO[] = {
  "^", ":)", "hi~", "yo!", "hey~", "hello!", "that's me", "it's me!",
  "nice to meet u!", "hello world!", "glad to see u!", "this is who I am!",
  "welcome to my card!", "a quick hello!", "let me introduce~",
  "thanks for reading!", "nice to connect!", "here I am!",
  "enjoy your stay!", "hello friend!"
};
const char* FUN_GIT[] = {
  "</>", "*", "#", "_", "code", "push~", "coding!", "ship it!",
  "keep coding!", "build & ship!", "code never lies!", "commit often!",
  "push it real good!", "git push --force!", "merge request!",
  "code all day!", "bugs begone!", "debug mode on!",
  "open source lover!", "there's no place like 127.0.0.1!"
};
const char* FUN_HONOR[] = {
  "*", "+", "<3", "yes!", "Great!", "Bravo!", "shining!", "so proud!",
  "well done!", "amazing!", "keep shining!", "you did it!",
  "the best is yet to come!", "on top of the world!", "reach for the stars!",
  "sky is the limit!", "champion energy!", "hard work pays off!",
  "shining bright!", "go get it!"
};
const int FUN_JOB_CNT   = 20;
const int FUN_PHONE_CNT = 20;
const int FUN_EMAIL_CNT = 20;
const int FUN_INTRO_CNT = 20;
const int FUN_GIT_CNT   = 20;
const int FUN_HONOR_CNT = 20;

// 无荣誉时的鼓励语（第一行：橙+青双色，第二行：白色小字）
const char* NOHONOR_LINE1_A[] = {"未来可期", "蓄势待发", "潜力无限", "来日方长", "正在路上", "初露锋芒", "静待花开", "厚积薄发"};
const char* NOHONOR_LINE1_B[] = {"加油!", "冲鸭!", "奥利给!", "向前冲!", "别停下!", "你可以!", "继续走!", "发光吧!"};
const char* NOHONOR_LINE2[] = {
  "每一步都算数 ^_^", "未来的你会感谢现在", "慢慢来比较快 ~", "每一天都在进步",
  "最好的尚未到来!", "你的时代会来的!", "悄悄拔尖惊艳所有人", "星光不问赶路人",
  "保持热爱奔赴山海", "你比想象中更强大", "一切都是最好的安排", "努力会开花结果的"
};
const int NOHONOR_L1A_CNT = 8;
const int NOHONOR_L1B_CNT = 8;
const int NOHONOR_L2_CNT  = 12;

// ---- 第1页：基本信息 ----
void displayPage1() {
  tft.fillScreen(ST7735_BLACK);
  drawNameHeader();
  u8g2.setFont(u8g2_font_wqy12_t_gb2312);

  drawInfoLine(42, "职位:", card.job, ST7735_WHITE, ST7735_GREEN,
               FUN_JOB, FUN_JOB_CNT, ST7735_YELLOW);
  drawInfoLine(62, "电话:", card.phone, ST7735_WHITE, ST7735_GREEN,
               FUN_PHONE, FUN_PHONE_CNT, ST7735_CYAN);
  drawInfoLine(82, "邮箱:", card.email, ST7735_WHITE, ST7735_GREEN,
               FUN_EMAIL, FUN_EMAIL_CNT, ST7735_MAGENTA);

  drawPageIndicator(1);
}

// ---- 第2页：简介+GitHub+荣誉 ----
void displayPage2() {
  tft.fillScreen(ST7735_BLACK);
  drawNameHeader();
  u8g2.setFont(u8g2_font_wqy12_t_gb2312);

  drawInfoLine(40, "简介:", card.intro, ST7735_WHITE, ST7735_GREEN,
               FUN_INTRO, FUN_INTRO_CNT, ST7735_CYAN);
  drawInfoLine(58, "Git:", card.github, ST7735_WHITE, ST7735_GREEN,
               FUN_GIT, FUN_GIT_CNT, ST7735_GREEN);

  // 荣誉行（始终显示，随机匹配鼓励文案）
  tft.fillCircle(5, 76 - 4, 2, ST7735_YELLOW);
  u8g2.setForegroundColor(ST7735_WHITE);
  u8g2.setCursor(12, 76);
  u8g2.print("荣誉:");

  if (card.honor.length() > 0) {
    u8g2.setForegroundColor(ST7735_YELLOW);
    u8g2.print(card.honor);

    int usedW = 12 + u8g2.getUTF8Width("荣誉:") + u8g2.getUTF8Width(card.honor.c_str());
    int available = 157 - usedW;
    int spaceW = u8g2.getUTF8Width(" ");
    const char* cheer = fitTextRandom(available - spaceW, FUN_HONOR, FUN_HONOR_CNT);
    if (strlen(cheer) > 0) {
      u8g2.setForegroundColor(0xFD20);
      u8g2.print(" ");
      u8g2.print(cheer);
    }

    for (int i = 0; i < 3; i++) {
      int sx = 10 + i * 10;
      int sy = 88;
      tft.fillCircle(sx, sy, 1, ST7735_YELLOW);
      tft.drawPixel(sx, sy - 2, ST7735_YELLOW);
      tft.drawPixel(sx, sy + 2, ST7735_YELLOW);
      tft.drawPixel(sx - 2, sy, ST7735_YELLOW);
      tft.drawPixel(sx + 2, sy, ST7735_YELLOW);
    }
    u8g2.setForegroundColor(ST7735_YELLOW);
    u8g2.setCursor(28, 92);
    u8g2.print("太棒了!");
  } else {
    // 随机选一组鼓励语（确保第一行两部分加起来不超宽）
    int idx1A = random(NOHONOR_L1A_CNT);
    int idx1B = random(NOHONOR_L1B_CNT);
    int idx2  = random(NOHONOR_L2_CNT);
    String line1 = String(NOHONOR_LINE1_A[idx1A]) + " " + String(NOHONOR_LINE1_B[idx1B]);
    // 如果第一行太宽，换短的组合
    if (u8g2.getUTF8Width(line1.c_str()) > 140) {
      line1 = "未来可期 加油!";
      idx2 = random(NOHONOR_L2_CNT);
    }

    u8g2.setForegroundColor(0xFD20);  // 橙色
    u8g2.print(NOHONOR_LINE1_A[idx1A]);
    u8g2.print(" ");
    u8g2.setForegroundColor(ST7735_CYAN);
    u8g2.print(NOHONOR_LINE1_B[idx1B]);

    // 随机颜色的装饰星星（青/黄/品红三选一）
    uint16_t starColors[] = {ST7735_CYAN, ST7735_YELLOW, ST7735_MAGENTA};
    uint16_t sc = starColors[random(3)];
    for (int i = 0; i < 5; i++) {
      int sx = 15 + i * 14;
      int sy = 88;
      tft.drawPixel(sx, sy - 2, sc);
      tft.drawPixel(sx - 1, sy, sc);
      tft.drawPixel(sx, sy, sc);
      tft.drawPixel(sx + 1, sy, sc);
      tft.drawPixel(sx, sy + 2, sc);
      tft.drawPixel(sx - 1, sy + 1, sc);
      tft.drawPixel(sx + 1, sy - 1, sc);
    }
    u8g2.setForegroundColor(ST7735_WHITE);
    u8g2.setCursor(12, 92);
    u8g2.print(NOHONOR_LINE2[idx2]);
  }

  drawPageIndicator(2);
}

// ---- 切换页面 ----
void switchPage() {
  currentPage = (currentPage == 1) ? 2 : 1;
  if (currentPage == 1) displayPage1();
  else displayPage2();
}

// ---- 初始显示（第1页）----
void displayCard() {
  currentPage = 1;
  displayPage1();
}

void displayError(String msg) {
  tft.fillScreen(ST7735_BLACK);
  u8g2.setFont(u8g2_font_wqy12_t_gb2312);
  u8g2.setForegroundColor(ST7735_RED);
  int w = u8g2.getUTF8Width("获取失败");
  u8g2.setCursor((160 - w) / 2, 55);
  u8g2.print("获取失败");
  u8g2.setForegroundColor(ST7735_WHITE);
  w = u8g2.getUTF8Width(msg.c_str());
  u8g2.setCursor((160 - w) / 2, 80);
  u8g2.print(msg);
}

void displayStatus(String msg) {
  tft.fillScreen(ST7735_BLACK);
  u8g2.setFont(u8g2_font_wqy12_t_gb2312);
  u8g2.setForegroundColor(ST7735_WHITE);
  int w = u8g2.getUTF8Width(msg.c_str());
  u8g2.setCursor((160 - w) / 2, 60);
  u8g2.print(msg);
}
void displayWiFiConnecting() {
  for (int i = 0; WiFi.status() != WL_CONNECTED; i++) {
    tft.fillScreen(ST7735_BLACK);

    // WiFi 信号条（4根柱子逐个亮）
    int cx = 64, baseY = 60;
    int lit = (i % 5);  // 0,1,2,3,4 循环
    for (int j = 0; j < 4; j++) {
      int h = (j + 1) * 8;
      uint16_t color = (j < lit) ? ST7735_GREEN : 0x2104;
      tft.fillRect(cx + j * 10, baseY - h, 6, h, color);
    }

    // 跳动文字
    u8g2.setFont(u8g2_font_wqy12_t_gb2312);
    u8g2.setForegroundColor(ST7735_WHITE);
    String dots = "";
    int dotCount = (i % 4);  // 0,1,2,3 个点
    for (int d = 0; d < dotCount; d++) dots += ".";
    String txt = "WiFi接入中" + dots;
    int w = u8g2.getUTF8Width(txt.c_str());
    u8g2.setCursor((160 - w) / 2, 90);
    u8g2.print(txt);

    delay(400);
  }
}



void drawThickLine(int x0, int y0, int x1, int y1, uint16_t color) {
  for (int dx = -1; dx <= 1; dx++) {
    for (int dy = -1; dy <= 1; dy++) {
      tft.drawLine(x0 + dx, y0 + dy, x1 + dx, y1 + dy, color);
    }
  }
}

void displayWiFiConnected() {
  tft.fillScreen(ST7735_BLACK);

  int x1 = 55, y1 = 52, x2 = 70, y2 = 65, x3 = 100, y3 = 38;

  // 第一段：左下 → 顶点
  for (float t = 0.08; t <= 1; t += 0.08) {
    drawThickLine(x1, y1, x1 + (x2 - x1) * t, y1 + (y2 - y1) * t, ST7735_GREEN);
    delay(25);
  }

  // 第二段：顶点 → 右上
  for (float t = 0.06; t <= 1; t += 0.06) {
    drawThickLine(x2, y2, x2 + (x3 - x2) * t, y2 + (y3 - y2) * t, ST7735_GREEN);
    delay(25);
  }

  delay(200);

  // 文字
  u8g2.setFont(u8g2_font_wqy12_t_gb2312);
  u8g2.setForegroundColor(ST7735_GREEN);
  int w = u8g2.getUTF8Width("WiFi已接入");
  u8g2.setCursor((160 - w) / 2, 95);
  u8g2.print("WiFi已接入");
  delay(600);
}

void displayLoading() {
  const int cx = 80, cy = 48;       // 圆环中心
  const int radius = 20;            // 圆环半径
  const int dotCount = 10;          // 圆点数量
  const int barX = 25, barY = 82;   // 进度条位置
  const int barW = 110, barH = 6;   // 进度条尺寸
  const int totalFrames = 50;       // 总帧数（约5秒）

  for (int frame = 0; frame < totalFrames; frame++) {
    tft.fillScreen(ST7735_BLACK);

    // ---- 旋转圆环 ----
    for (int i = 0; i < dotCount; i++) {
      float angle = (i * 2 * PI / dotCount) + (frame * 0.25);
      int dx = cx + cos(angle) * radius;
      int dy = cy + sin(angle) * radius;

      // 每个点根据与"领头点"的距离产生亮度渐变
      int dist = (i - frame % dotCount + dotCount) % dotCount;
      uint16_t color;
      if (dist == 0) color = ST7735_WHITE;
      else if (dist <= 2) color = ST7735_CYAN;
      else if (dist <= 4) color = 0x0380;  // 中蓝
      else color = 0x2104;                 // 暗灰

      tft.fillRect(dx - 1, dy - 1, 3, 3, color);
    }

    // ---- 进度条外框 ----
    tft.drawRect(barX - 1, barY - 1, barW + 2, barH + 2, 0x4208);
    tft.fillRect(barX, barY, barW, barH, 0x1082);  // 深蓝底

    // ---- 进度条填充（颜色渐变：青→蓝→紫）----
    int progress = (frame * barW) / totalFrames;
    for (int x = 0; x < progress; x++) {
      float ratio = (float)x / barW;
      uint16_t c;
      if (ratio < 0.5) {
        c = tft.color565(0, (int)(255 * ratio * 2), 255);  // 青→蓝
      } else {
        c = tft.color565((int)(255 * (ratio - 0.5) * 2), 0, 255);  // 蓝→紫
      }
      tft.drawPixel(barX + x, barY, c);
      tft.drawPixel(barX + x, barY + 1, c);
      tft.drawPixel(barX + x, barY + 2, c);
      tft.drawPixel(barX + x, barY + 3, c);
      tft.drawPixel(barX + x, barY + 4, c);
      tft.drawPixel(barX + x, barY + 5, c);
    }

    // ---- 百分比文字 ----
    u8g2.setFont(u8g2_font_wqy12_t_gb2312);
    u8g2.setForegroundColor(ST7735_WHITE);
    String pct = String((frame * 100) / totalFrames) + "%";
    int pw = u8g2.getUTF8Width(pct.c_str());
    u8g2.setCursor((160 - pw) / 2, barY + barH + 16);
    u8g2.print(pct);

    // ---- 状态文字（带跳动省略号）----
    u8g2.setForegroundColor(ST7735_CYAN);
    String dots = "";
    int dotPhase = (frame / 4) % 4;
    for (int d = 0; d < dotPhase; d++) dots += ".";
    String txt = "获取名片中" + dots;
    int tw = u8g2.getUTF8Width(txt.c_str());
    u8g2.setCursor((160 - tw) / 2, 118);
    u8g2.print(txt);

    delay(80);
  }

  // ---- 完成提示 ----
  tft.fillScreen(ST7735_BLACK);
  // 画一个小对号
  drawThickLine(70, 55, 78, 64, ST7735_GREEN);
  drawThickLine(78, 64, 95, 45, ST7735_GREEN);
  u8g2.setFont(u8g2_font_wqy12_t_gb2312);
  u8g2.setForegroundColor(ST7735_GREEN);
  int w = u8g2.getUTF8Width("名片就绪");
  u8g2.setCursor((160 - w) / 2, 90);
  u8g2.print("名片就绪");
  delay(500);
}
#endif


