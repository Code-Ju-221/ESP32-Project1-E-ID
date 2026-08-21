#ifndef FETCH_CARD_H
#define FETCH_CARD_H

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "config.h"

Card card;

String urlEncode(String s) {
  String r = "";
  for (int i = 0; i < s.length(); i++) {
    char c = s.charAt(i);
    if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') r += c;
    else { char b[4]; sprintf(b, "%%%02X", (unsigned char)c); r += b; }
  }
  return r;
}

bool fetchCardData() {
  HTTPClient http;
  String u = String(supabaseUrl) + "/rest/v1/profiles?select=name,job,phone,email,intro,github,honor_text&name=eq." + urlEncode(queryName);
  http.begin(u);
  http.addHeader("apikey", supabaseKey);
  http.addHeader("Authorization", "Bearer " + String(supabaseKey));
  int code = http.GET();
  if (code != 200) { http.end(); return false; }
  String resp = http.getString();
  http.end();
  DynamicJsonDocument doc(2048);
  deserializeJson(doc, resp);
  JsonArray arr = doc.as<JsonArray>();
  if (arr.size() == 0) return false;
  JsonObject o = arr[0];
  card.name   = o["name"]   | "未知";
  card.job    = o["job"]    | "";
  card.phone  = o["phone"]  | "";
  card.email  = o["email"]  | "";
  card.intro  = o["intro"]  | "";
  card.github = o["github"] | "";
  card.honor  = o["honor_text"] | "";
  return true;
}

#endif