#ifndef SCANNER_H
#define SCANNER_H

#include <Arduino.h>
#include <NimBLEDevice.h>
#include <map>
#include <string>

namespace xenovoid {
namespace scanner {

// Константы для BLE сканирования
constexpr unsigned long BLE_CACHE_TTL_MS = 20000;
constexpr unsigned long BLE_SCAN_CACHE_MS = 2500;
constexpr uint32_t BLE_SCAN_DURATION_S = 3;

// Константы для BLE стресс тестов
constexpr int BLE_STRESS_CYCLES = 8;
constexpr int BLE_STRESS_CONNECT_MS = 40;
constexpr int BLE_STRESS_PAUSE_MS = 20;
constexpr int BLE_AGGRESSIVE_CYCLES = 50;
constexpr int BLE_FAST_CONNECT_MS = 5;
constexpr int BLE_MIN_PAUSE_MS = 2;

// Структура записи BLE устройства
struct BleDeviceRecord {
  std::string addr;
  String name;
  int rssi = -127;
  bool bonded = false;
  bool classic = false;
  unsigned long lastSeenAdvertisement = 0;
  unsigned long lastTouch = 0;
};

// Callback класс для сканирования
class CachingAdvertisedDeviceCallbacks : public NimBLEAdvertisedDeviceCallbacks {
 public:
  void onResult(NimBLEAdvertisedDevice *advertisedDevice) override;
};

// Глобальные переменные
extern std::map<std::string, BleDeviceRecord> bleDeviceCache;
extern String lastBleScanJson;
extern unsigned long lastBleScanTs;
extern NimBLEScan *pBLEScan;
extern bool nimbleStackReady;
extern CachingAdvertisedDeviceCallbacks bleScanCallbacks;

// Функции сканирования и управления
void setupBle(bool initScan = true);
bool resetBleStack(bool forHid = false, bool dropBonds = false);
void upsertAdvertisedDevice(NimBLEAdvertisedDevice &device);
void ensureBondedDevice(NimBLEAddress address);
void refreshBondedDevices();
void pruneBleCache();
bool runBleScanCycle();
String buildBleJsonPayload();
bool connectBleClient(NimBLEClient *client, NimBLEAddress &target);

// Утилиты
String jsonEscape(const String &input);

}  // namespace scanner
}  // namespace xenovoid

#endif  // SCANNER_H
