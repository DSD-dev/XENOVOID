#ifndef BEACON_H
#define BEACON_H

#include <Arduino.h>
#include <array>
#include "esp_wifi.h"

// Константы для beacon flood
constexpr unsigned long BEACON_FLOOD_INTERVAL_US = 5000;  // 5ms для быстрой отправки
constexpr uint8_t BEACON_FLOOD_FAIL_LIMIT = 8;

// Структура состояния beacon flood
struct BeaconFloodState {
  bool running = false;
  String ssidBase = "";
  bool prefix = true;
  int targetCount = 0;
  int sentCount = 0;
  int droppedCount = 0;
  unsigned long lastEmit = 0;
  uint16_t seq = 0;
  std::array<uint8_t, 6> baseBssid{};
  int currentIndex = 0;
  uint8_t failStreak = 0;
  String lastError = "";
  uint8_t channel = 1;
};

// Глобальное состояние
extern BeaconFloodState beaconState;

// Функции beacon flood
void resetBeaconState();
String makeBeaconSsid(int index);
void computeBeaconBssid(int index, uint8_t out[6]);
uint8_t currentWifiChannel();
void ensureBeaconChannel();
esp_err_t transmitBeaconFrame(const String &ssid, const uint8_t bssid[6], uint16_t seq);
void processBeaconFlood();

#endif // BEACON_H
