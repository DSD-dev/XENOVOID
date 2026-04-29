#include "scanner.h"

#include <vector>
#include <memory>

#include "esp_bt.h"
#include "esp_bt_main.h"
#include "esp_gap_ble_api.h"
#include "esp_bt_defs.h"

namespace xenovoid {
namespace scanner {

// Глобальные переменные
std::map<std::string, BleDeviceRecord> bleDeviceCache;
String lastBleScanJson = "[]";
unsigned long lastBleScanTs = 0;
NimBLEScan *pBLEScan = nullptr;
bool nimbleStackReady = false;
CachingAdvertisedDeviceCallbacks bleScanCallbacks;

String jsonEscape(const String &input) {
  String result;
  result.reserve(input.length() + 4);
  static const char *hex = "0123456789ABCDEF";
  for (size_t i = 0; i < input.length(); ++i) {
    unsigned char c = static_cast<unsigned char>(input[i]);
    switch (c) {
      case '\\': result += "\\\\"; break;
      case '"': result += "\\\""; break;
      case '\n': result += "\\n"; break;
      case '\r': result += "\\r"; break;
      case '\t': result += "\\t"; break;
      default:
        if (c < 0x20) {
          result += "\\u00";
          result += hex[(c >> 4) & 0x0F];
          result += hex[c & 0x0F];
        } else {
          result += static_cast<char>(c);
        }
    }
  }
  return result;
}

void upsertAdvertisedDevice(NimBLEAdvertisedDevice &device) {
  std::string rawName = device.getName();
  String name = rawName.length() ? String(rawName.c_str()) : "";
  NimBLEAddress addr = device.getAddress();
  std::string key = addr.toString();
  unsigned long now = millis();
  BleDeviceRecord &record = bleDeviceCache[key];
  record.addr = key;
  if (name.length() > 0 || record.name.length() == 0) {
    record.name = name;
  }
  record.rssi = device.getRSSI();
  record.lastSeenAdvertisement = now;
  record.lastTouch = now;
  record.classic = false;
}

void ensureBondedDevice(NimBLEAddress address) {
  std::string key = address.toString();
  unsigned long now = millis();
  BleDeviceRecord &record = bleDeviceCache[key];
  record.addr = key;
  record.bonded = true;
  record.lastTouch = now;
}

void refreshBondedDevices() {
  int bondedCount = NimBLEDevice::getNumBonds();
  for (int i = 0; i < bondedCount; ++i) {
    // Можно добавить логику для обработки связанных устройств
  }
}

bool runBleScanCycle() {
  if (!pBLEScan) return false;
  pBLEScan->start(BLE_SCAN_DURATION_S, false);
  NimBLEScanResults scanResults = pBLEScan->getResults();
  int deviceCount = scanResults.getCount();
  pBLEScan->clearResults();
  return deviceCount > 0;
}

String buildBleJsonPayload() {
  String json = "[";
  bool first = true;
  unsigned long now = millis();
  for (auto &entry : bleDeviceCache) {
    BleDeviceRecord &rec = entry.second;
    bool alive = rec.bonded || (now - rec.lastTouch) <= BLE_CACHE_TTL_MS;
    if (!alive) continue;
    bool advertising = (now - rec.lastSeenAdvertisement) <= BLE_CACHE_TTL_MS;
    if (!first) json += ",";
    first = false;
    String safeName = rec.name.length() ? rec.name : "(no name)";
    json += "{";
    json += "\"name\":\"" + jsonEscape(safeName) + "\",";
    json += "\"addr\":\"" + String(entry.first.c_str()) + "\",";
    json += "\"rssi\":" + String(rec.rssi) + ",";
    json += "\"bonded\":" + String(rec.bonded ? "true" : "false") + ",";
    json += "\"advertising\":" + String(advertising ? "true" : "false") + ",";
    json += "\"age_ms\":" + String(now - rec.lastTouch) + ",";
    json += "\"classic\":" + String(rec.classic ? "true" : "false");
    json += "}";
  }
  json += "]";
  return json;
}

void CachingAdvertisedDeviceCallbacks::onResult(NimBLEAdvertisedDevice *advertisedDevice) {
  if (!advertisedDevice) return;
  upsertAdvertisedDevice(*advertisedDevice);
}

void pruneBleCache() {
  unsigned long now = millis();
  std::vector<std::string> stale;
  stale.reserve(bleDeviceCache.size());
  for (auto &entry : bleDeviceCache) {
    BleDeviceRecord &rec = entry.second;
    bool expired = (now - rec.lastTouch) > BLE_CACHE_TTL_MS && (now - rec.lastSeenAdvertisement) > BLE_CACHE_TTL_MS;
    if (!rec.bonded && expired) {
      stale.push_back(entry.first);
    }
  }
  for (const auto &key : stale) {
    bleDeviceCache.erase(key);
  }
}

bool connectBleClient(NimBLEClient *client, NimBLEAddress &target) {
  if (client == nullptr) return false;
  if (client->connect(target)) return true;
  return client->connect(target, BLE_ADDR_RANDOM);
}

bool resetBleStack(bool forHid, bool dropBonds) {
  Serial.printf("[ble] resetting BLE stack (forHid=%d)\n", forHid ? 1 : 0);
  Serial.flush();
  
  // Остановить активное сканирование перед сбросом
  if (pBLEScan && pBLEScan->isScanning()) {
    Serial.println("[ble] stopping active scan");
    Serial.flush();
    pBLEScan->stop();
    delay(200);
  }
  
  nimbleStackReady = false;
  pBLEScan = nullptr;
  Serial.println("[ble] scan stopped, deinitializing");
  Serial.flush();
  
  // Деинициализация NimBLE
  NimBLEDevice::deinit(true);
  delay(200);
  Serial.println("[ble] NimBLE deinit OK");
  Serial.flush();

  // Остановка Bluetooth стека
  if (btStarted()) {
    Serial.println("[ble] stopping BT stack");
    Serial.flush();
    if (!btStop()) {
      Serial.println("[ble] ERROR: btStop failed");
      Serial.flush();
      return false;
    }
    delay(200);
    Serial.println("[ble] BT stack stopped");
    Serial.flush();
  } else {
    Serial.println("[ble] BT stack not started");
    Serial.flush();
  }
  
  if (forHid) {
    Serial.println("[ble] releasing classic BT memory for HID mode");
    Serial.flush();
    esp_err_t rel = esp_bt_controller_mem_release(ESP_BT_MODE_CLASSIC_BT);
    if (rel != ESP_OK && rel != ESP_ERR_INVALID_STATE) {
      Serial.printf("[ble] WARNING: esp_bt_controller_mem_release failed (0x%02X)\n", rel);
      Serial.flush();
    }
  }

  // Запуск Bluetooth стека
  Serial.println("[ble] starting BT stack");
  Serial.flush();
  if (!btStart()) {
    Serial.println("[ble] ERROR: btStart failed");
    Serial.flush();
    return false;
  }
  delay(400);  // Увеличена задержка после btStart (было 200ms)
  Serial.println("[ble] BT stack started");
  Serial.flush();

  if (forHid && dropBonds) {
    Serial.println("[ble] clearing bonded devices for standard BLE stack (requested)");
    Serial.flush();
    int bonded = esp_ble_get_bond_device_num();
    if (bonded > 0) {
      std::unique_ptr<esp_ble_bond_dev_t[]> list(new esp_ble_bond_dev_t[bonded]);
      if (esp_ble_get_bond_device_list(&bonded, list.get()) == ESP_OK) {
        for (int i = 0; i < bonded; ++i) {
          esp_ble_remove_bond_device(list[i].bd_addr);
        }
        Serial.printf("[ble] removed %d bonded device(s)\n", bonded);
      } else {
        Serial.println("[ble] WARNING: failed to fetch bond list");
      }
    } else {
      Serial.println("[ble] no bonded devices to remove");
    }
    Serial.flush();
  } else if (forHid) {
    Serial.println("[ble] keeping bonded devices intact");
    Serial.flush();
  }

  // Для HID режима используем стандартный BLE стек из ESP32-BLE-Keyboard/BLE,
  // NimBLE здесь больше не поднимаем
  if (forHid) {
    Serial.println("[ble] HID mode: skipping NimBLE init (using standard BLE stack)");
    Serial.flush();
    delay(300);
    Serial.println("[ble] reset complete (ready for standard BLE)");
    Serial.flush();
    return true;
  }
  
  // Повторная инициализация NimBLE для сканирования
  Serial.println("[ble] setting up NimBLE for scanning");
  Serial.flush();
  setupBle(true);
  if (!nimbleStackReady) {
    Serial.println("[ble] ERROR: setupBle() after reset failed");
    Serial.flush();
    return false;
  }
  Serial.println("[ble] BLE setup OK");
  Serial.flush();
  
  delay(300);  // Увеличена задержка для стабилизации после setupBle (было 100ms)
  Serial.println("[ble] reset complete");
  Serial.flush();
  return true;
}

void setupBle(bool initScan) {
  if (nimbleStackReady) {
    Serial.println("[ble] setupBle: already ready, skipping");
    Serial.flush();
    return;
  }
  Serial.printf("[ble] init NimBLE stack (initScan=%d)\n", initScan ? 1 : 0);
  Serial.flush();
  
  NimBLEDevice::init("XENOVOID");
  Serial.println("[ble] NimBLE init OK");
  Serial.flush();
  
  NimBLEDevice::setSecurityAuth(false, false, false);
  Serial.println("[ble] security auth set");
  Serial.flush();
  
  nimbleStackReady = true;
  
  // Инициализировать сканирование только если не для HID
  if (initScan) {
    Serial.println("[ble] initializing scan");
    Serial.flush();
    pBLEScan = NimBLEDevice::getScan();
    if (!pBLEScan) {
      Serial.println("[ble] ERROR: getScan returned null");
      Serial.flush();
      return;
    }
    pBLEScan->setAdvertisedDeviceCallbacks(&bleScanCallbacks, true);
    pBLEScan->setActiveScan(true);
    pBLEScan->setInterval(120);
    pBLEScan->setWindow(120);
    pBLEScan->setDuplicateFilter(0);
    pBLEScan->setFilterPolicy(0);
    Serial.println("[ble] scan initialized");
    Serial.flush();
  } else {
    Serial.println("[ble] scan initialization skipped (HID mode)");
    Serial.flush();
  }
  Serial.println("[ble] setupBle complete");
  Serial.flush();
}

}  // namespace scanner
}  // namespace xenovoid
