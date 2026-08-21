#ifndef FETCH_CARD_H
#define FETCH_CARD_H

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "config.h"

BusinessCard card;

String urlEncode(String str) {
  String encoded = "";
  for (int i = 0; i < str.length(); i++) {
    char c = str.charAt(i);
    if ((c >= '0' && c <= '9') ||
        (c >= 'a' && c <= 'z') ||
        (c >= 'A' && c <= 'Z') ||
        c == '-' || c == '_' || c == '.' || c == '~') {
      encoded += c;
    } else {
      char buf[4];
      sprintf(buf, "%%%02X", (unsigned char)c);
      encoded += buf;
    }
  }
  return encoded;
}

bool fetchCardData() {
  HTTPClient http;

  String queryUrl = supabaseUrl + "/rest/v1/profiles"
                  + "?select=name,job,phone,email,intro,github"
                  + "&name=eq." + urlEncode(queryName);

  Serial.println("========== 调试信息 ==========");
  Serial.print("查询姓名: ");
  Serial.println(queryName);
  Serial.print("编码后: ");
  Serial.println(urlEncode(queryName));
  Serial.print("查询URL: ");
  Serial.println(queryUrl);

  http.begin(queryUrl);
  http.addHeader("apikey", supabaseKey);
  http.addHeader("Authorization", "Bearer " + supabaseKey);

  int httpResponseCode = http.GET();
  Serial.print("HTTP状态码: ");
  Serial.println(httpResponseCode);

  if (httpResponseCode != 200) {
    String errBody = http.getString();
    Serial.print("错误响应: ");
    Serial.println(errBody);
    http.end();
    return false;
  }

  String response = http.getString();
  http.end();

  Serial.print("原始响应(");
  Serial.print(response.length());
  Serial.println("字节):");
  Serial.println(response);

  DynamicJsonDocument doc(2048);
  DeserializationError error = deserializeJson(doc, response);

  if (error) {
    Serial.print("JSON解析失败: ");
    Serial.println(error.c_str());
    return false;
  }

  JsonArray arr = doc.as<JsonArray>();
  Serial.print("匹配条数: ");
  Serial.println(arr.size());

  if (arr.size() == 0) {
    Serial.println("未找到匹配的姓名！");
    return false;
  }

  JsonObject obj = arr[0];
  card.name    = obj["name"]    | "未知";
  card.job     = obj["job"]     | "";
  card.intro   = obj["intro"]   | "";
  card.phone   = obj["phone"]   | "";
  card.email   = obj["email"]   | "";
  card.github  = obj["github"]  | "";

  Serial.printf("姓名:%s 职位:%s 电话:%s 邮箱:%s\n",
    card.name.c_str(), card.job.c_str(),
    card.phone.c_str(), card.email.c_str());

  Serial.println("========== 调试结束 ==========");
  return true;
}

#endif