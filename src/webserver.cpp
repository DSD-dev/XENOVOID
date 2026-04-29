#include "webserver.h"

#include <WiFi.h>
#include <esp_system.h>

#include "beacon.h"
#include "bruteforce.h"
#include "../logo_asset.h"
#include "hidpanel.h"
#include "scanner.h"

namespace xenovoid {
namespace web {

WebServer server(80);

namespace {

using xenovoid::scanner::BLE_AGGRESSIVE_CYCLES;
using xenovoid::scanner::BLE_FAST_CONNECT_MS;
using xenovoid::scanner::BLE_MIN_PAUSE_MS;
using xenovoid::scanner::BLE_SCAN_CACHE_MS;
using xenovoid::scanner::BLE_STRESS_CONNECT_MS;
using xenovoid::scanner::BLE_STRESS_CYCLES;
using xenovoid::scanner::BLE_STRESS_PAUSE_MS;
using xenovoid::scanner::lastBleScanJson;
using xenovoid::scanner::lastBleScanTs;
using xenovoid::scanner::nimbleStackReady;
using xenovoid::scanner::pBLEScan;

constexpr unsigned long WIFI_SCAN_CACHE_MS = 15000;

String lastWifiScanJson = "[]";
unsigned long lastWifiScanTs = 0;

// Включаем веб-файлы через заголовочные файлы
#include "../web/index_html.h"
#include "../web/style_css.h"
#include "../web/app_js.h"

void sendJson(int code, const String &payload) {
  server.send(code, "application/json", payload);
}

void handleRoot() {
  server.send_P(200, "text/html; charset=utf-8", INDEX_HTML);
}

void handleStyle() {
  server.send_P(200, "text/css; charset=utf-8", STYLE_CSS);
}

void handleApp() {
  server.send_P(200, "application/javascript; charset=utf-8", APP_JS);
}

void handleLogo() {
  server.sendHeader("Content-Type", "image/png");
  server.sendHeader("Content-Length", String(LOGO_PNG_SIZE));
  server.send_P(200, "image/png", reinterpret_cast<const char *>(LOGO_PNG_DATA), LOGO_PNG_SIZE);
}

void handleScanWifi() {
  if (bruteforce::isTestRunning()) {
    sendJson(200, lastWifiScanJson);
    return;
  }

  unsigned long now = millis();
  if (lastWifiScanJson.length() > 2 && (now - lastWifiScanTs) < WIFI_SCAN_CACHE_MS) {
    sendJson(200, lastWifiScanJson);
    return;
  }

  int n = WiFi.scanNetworks(false, true);
  String json = "[";
  for (int i = 0; i < n; ++i) {
    if (i) json += ",";
    json += "{";
    json += "\"name\":\"" + WiFi.SSID(i) + "\",";
    json += "\"rssi\":" + String(WiFi.RSSI(i)) + ",";
    json += "\"channel\":" + String(WiFi.channel(i)) + ",";
    json += "\"bssid\":\"" + WiFi.BSSIDstr(i) + "\",";

    wifi_auth_mode_t sec = WiFi.encryptionType(i);
    String secStr;
    switch (sec) {
      case WIFI_AUTH_OPEN: secStr = "open"; break;
      case WIFI_AUTH_WEP: secStr = "WEP"; break;
      case WIFI_AUTH_WPA_PSK: secStr = "WPA"; break;
      case WIFI_AUTH_WPA2_PSK: secStr = "WPA2"; break;
      case WIFI_AUTH_WPA_WPA2_PSK: secStr = "WPA/WPA2"; break;
      case WIFI_AUTH_WPA2_ENTERPRISE: secStr = "WPA2-E"; break;
      default: secStr = "secured";
    }
    json += "\"sec\":\"" + secStr + "\"";
    json += "}";
  }
  json += "]";
  WiFi.scanDelete();

  lastWifiScanJson = json;
  lastWifiScanTs = now;

  sendJson(200, json);
}

void ensureBleReady() {
  // NimBLE-сканер в этой сборке отключён, BLE-сканирование недоступно
  Serial.println("[ble] ensureBleReady called but BLE scanner is disabled in HID build");
}

void handleScanBle() {
  sendJson(500, "{\"status\":\"error\",\"message\":\"BLE scanner disabled in HID build\"}");
}

void handleStressBle() {
  sendJson(500, "{\"status\":\"error\",\"message\":\"BLE stress test disabled in HID build\"}");
}

void handleStressBleAggressive() {
  sendJson(500, "{\"status\":\"error\",\"message\":\"BLE aggressive stress test disabled in HID build\"}");
}

String beaconStatusJson() {
  String json = "{";
  json += "\"running\":" + String(beaconState.running ? "true" : "false") + ",";
  json += "\"target\":" + String(beaconState.targetCount) + ",";
  json += "\"sent\":" + String(beaconState.sentCount) + ",";
  json += "\"dropped\":" + String(beaconState.droppedCount) + ",";
  json += "\"current\":" + String(beaconState.currentIndex) + ",";
  json += "\"fail_streak\":" + String(beaconState.failStreak) + ",";
  json += "\"error\":\"" + xenovoid::scanner::jsonEscape(beaconState.lastError) + "\"";
  json += "}";
  return json;
}

void handleBeaconFloodStart() {
  Serial.println("[beacon] HTTP /beacon_flood/start");
  Serial.flush();
  
  if (!server.hasArg("ssid") || !server.hasArg("count")) {
    Serial.println("[beacon] ERROR: missing ssid/count");
    Serial.flush();
    sendJson(400, "{\"status\":\"error\",\"message\":\"missing ssid/count\"}");
    return;
  }

  String ssid = server.arg("ssid");
  ssid.trim();
  if (ssid.length() == 0) ssid = "Test_wifi";
  
  // Для UTF-8 проверяем длину в байтах, а не символах
  // WiFi SSID может быть до 32 байт UTF-8
  String ssidUtf8 = ssid;
  size_t byteLen = 0;
  for (size_t i = 0; i < ssidUtf8.length(); i++) {
    unsigned char c = static_cast<unsigned char>(ssidUtf8[i]);
    if (c < 0x80) byteLen += 1;
    else if ((c & 0xE0) == 0xC0) byteLen += 2;
    else if ((c & 0xF0) == 0xE0) byteLen += 3;  // Кириллица
    else if ((c & 0xF8) == 0xF0) byteLen += 4;
    else byteLen += 1;
    
    if (byteLen > 32) {
      ssidUtf8 = ssidUtf8.substring(0, i);
      break;
    }
  }
  
  int count = server.arg("count").toInt();
  count = max(1, min(count, 200));
  bool prefix = !server.hasArg("prefix") || server.arg("prefix") != "0";

  Serial.printf("[beacon] starting flood: ssid='%s' count=%d prefix=%d\n", 
                ssidUtf8.c_str(), count, prefix ? 1 : 0);
  Serial.flush();

  // Оптимизация памяти: останавливаем BLE scan при запуске beacon flood
  if (pBLEScan && pBLEScan->isScanning()) {
    Serial.println("[beacon] stopping BLE scan to free memory");
    Serial.flush();
    pBLEScan->stop();
    delay(50);
  }

  resetBeaconState();
  beaconState.running = true;
  beaconState.ssidBase = ssidUtf8;  // Используем UTF-8 строку
  beaconState.prefix = prefix;
  beaconState.targetCount = count;
  beaconState.sentCount = 0;
  beaconState.lastEmit = micros();
  beaconState.seq = 0;
  esp_fill_random(beaconState.baseBssid.data(), beaconState.baseBssid.size());
  beaconState.baseBssid[0] |= 0x02;
  beaconState.currentIndex = 0;
  beaconState.failStreak = 0;
  beaconState.lastError = "";
  beaconState.channel = currentWifiChannel();
  // Устанавливаем канал один раз при старте
  if (beaconState.channel == 0) {
    beaconState.channel = 1;
  }
  uint8_t current = currentWifiChannel();
  if (current != beaconState.channel) {
    esp_wifi_set_channel(beaconState.channel, WIFI_SECOND_CHAN_NONE);
    delay(50);  // Даем время на установку канала
  }

  Serial.println("[beacon] flood started successfully");
  Serial.flush();
  sendJson(200, "{\"running\":true,\"target\":" + String(count) + ",\"sent\":0,\"error\":\"\"}");
}

void handleBeaconFloodStop() {
  Serial.println("[beacon] HTTP /beacon_flood/stop");
  Serial.flush();
  
  bool wasRunning = beaconState.running;
  int prevTarget = beaconState.targetCount;
  int prevSent = beaconState.sentCount;
  String prevError = beaconState.lastError;
  
  Serial.printf("[beacon] stopping flood: wasRunning=%d sent=%d\n", wasRunning ? 1 : 0, prevSent);
  Serial.flush();
  
  // Останавливаем flood
  beaconState.running = false;
  resetBeaconState();
  
  Serial.println("[beacon] flood stopped");
  Serial.flush();
  
  String json = "{\"running\":false,\"target\":" + String(wasRunning ? prevTarget : 0) + ",\"sent\":" +
                String(wasRunning ? prevSent : 0) + ",\"error\":\"" + xenovoid::scanner::jsonEscape(prevError) + "\"}";
  sendJson(200, json);
}

void handleBeaconFloodStatus() {
  sendJson(200, beaconStatusJson());
}

}  // namespace

void handleSystemStats() {
  // Получаем статистику системы
  uint32_t freeHeap = ESP.getFreeHeap();
  uint32_t totalHeap = ESP.getHeapSize();
  uint32_t usedHeap = totalHeap - freeHeap;
  uint32_t heapPercent = totalHeap > 0 ? (usedHeap * 100 / totalHeap) : 0;
  
  // CPU загрузка (приблизительно через время выполнения loop)
  static unsigned long lastStatsTime = 0;
  static unsigned long lastLoopTime = 0;
  unsigned long currentTime = millis();
  unsigned long statsInterval = currentTime - lastStatsTime;
  lastStatsTime = currentTime;
  
  // Процент загрузки CPU (чем меньше интервал между вызовами, тем выше загрузка)
  // Нормальный интервал ~2000ms (вызывается каждые 2 сек), при загрузке меньше
  uint32_t cpuPercent = 50;  // Базовое значение
  if (statsInterval < 2000) {
    cpuPercent = 50 + ((2000 - statsInterval) / 20);  // Чем меньше интервал, тем выше %
  }
  if (cpuPercent > 95) cpuPercent = 95;
  if (cpuPercent < 10) cpuPercent = 10;
  
  // Температура (ESP32 имеет встроенный датчик)
  float temp = temperatureRead();  // В градусах Цельсия
  
  String json = "{";
  json += "\"ram_percent\":" + String(heapPercent) + ",";
  json += "\"ram_free\":" + String(freeHeap) + ",";
  json += "\"ram_total\":" + String(totalHeap) + ",";
  json += "\"cpu_percent\":" + String(cpuPercent) + ",";
  json += "\"temp\":" + String(temp, 1);
  json += "}";
  
  sendJson(200, json);
}

void setupWebServer() {
  server.on("/", HTTP_GET, handleRoot);
  server.on("/style.css", HTTP_GET, handleStyle);
  server.on("/app.js", HTTP_GET, handleApp);
  server.on("/logo.png", HTTP_GET, handleLogo);
  server.on("/scan_wifi", HTTP_GET, handleScanWifi);
  server.on("/scan_ble", HTTP_GET, handleScanBle);
  server.on("/beacon_flood/start", HTTP_POST, handleBeaconFloodStart);
  server.on("/beacon_flood/stop", HTTP_POST, handleBeaconFloodStop);
  server.on("/beacon_flood/status", HTTP_GET, handleBeaconFloodStatus);
  server.on("/system_stats", HTTP_GET, handleSystemStats);
  server.on("/stress_ble", HTTP_GET, handleStressBle);
  server.on("/stress_ble_aggressive", HTTP_GET, handleStressBleAggressive);

  server.on("/system_stats", HTTP_GET, handleSystemStats);
  bruteforce::registerHttpEndpoints();
  hidpanel::setup(server);
  server.begin();
}

void loop() {
  server.handleClient();
}

}  // namespace web
}  // namespace xenovoid

