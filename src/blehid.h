#ifndef BLEHID_H
#define BLEHID_H

#include <Arduino.h>
#include <map>

/*
 * ВАЖНО: Установите библиотеки ESP32-BLE-Keyboard и ESP32-BLE-Mouse!
 * 
 * Инструкция по установке:
 * 1. Откройте Arduino IDE
 * 2. Перейдите: Sketch -> Include Library -> Manage Libraries...
 * 3. В поиске введите: "ESP32-BLE-Keyboard"
 * 4. Установите библиотеку от автора "T-vK"
 * 5. В поиске введите: "ESP32-BLE-Mouse"  
 * 6. Установите библиотеку от автора "T-vK"
 * 
 * Или через GitHub:
 * https://github.com/T-vK/ESP32-BLE-Keyboard
 * https://github.com/T-vK/ESP32-BLE-Mouse
 * 
 * ВАЖНО: BleKeyboard и BleMouse включаются в blehid.cpp, а не здесь,
 * чтобы избежать конфликта с NimBLE из scanner.h
 */

// Forward declarations - реальные включения в .cpp файле
class BleKeyboard;
class BleMouse;
class BLEServer;

// Структура записи HID клиента
struct HidClientRecord {
  String addr = "";
  unsigned long connectedAt = 0;
  unsigned long disconnectedAt = 0;
  bool connected = false;
};

// Менеджер BLE HID устройства
class HidManager {
 public:
  HidManager();
  bool start(const String &deviceName);
  void stop();
  bool isRunning() const { return running; }
  size_t clientCount() const;
  String clientJson() const;
  bool sendText(const String &text);
  bool sendMediaShortcut(const String &command);
  bool sendMouseAction(int8_t dx, int8_t dy, uint8_t buttons = 0);
  bool sendNavigateKey(const String &key);
  bool sendCombination(const String &combo);
  bool sendHidAction(const String &action, const String &value, int dx, int dy, uint8_t buttons,
                     int count = 0, int interval = 0);
  bool triggerKeyboardShortcut(uint8_t usage, uint8_t modifier = 0);
  bool triggerConsumerKey(uint16_t usage);
  bool triggerMouseButton(uint8_t buttons);
  bool sendRandomMovement();
  bool isReady() const;
  void handleClientConnect(BLEServer* server);
  void handleClientDisconnect(BLEServer* server);

 private:
  void registerClient(const String &addr);
  void deregisterClient(const String &addr);
  static String formatBleAddress(const uint8_t addr[6]);
  static bool charToKeycode(char c, uint8_t &usage, bool &shift);
  bool sendKeyboardPayload(uint8_t modifier, uint8_t keyUsage);

  // Указатели, чтобы избежать проблем с порядком инициализации и конфликтами библиотек
  // Реальные типы определены в .cpp файле (используем void* чтобы избежать включения заголовков)
  void* keyboard;
  void* mouse;
  std::map<String, HidClientRecord> clients;
  bool running = false;
  String deviceName;
};

// Глобальный экземпляр
extern HidManager hidManager;

#endif // BLEHID_H
