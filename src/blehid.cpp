#include "blehid.h"
#include <BLEServer.h>

// ВНИМАНИЕ:
// Legacy HID-менеджер XENOVOID отключён.
// Реальный BLE HID реализован в модуле hidpanel.cpp по адресу /hid
// с использованием BleComboKeyboard/BleComboMouse.
// Этот файл содержит только заглушки, чтобы не тянуть в прошивку
// библиотеки ESP32-BLE-Keyboard/ESP32-BLE-Mouse и избежать конфликтов линковки.

HidManager hidManager;

HidManager::HidManager() : keyboard(nullptr), mouse(nullptr) {}

bool HidManager::isReady() const {
  return false;
}

bool HidManager::start(const String&) {
  Serial.println("[hid] LEGACY HidManager::start() called, ignored (use /hid panel)");
  Serial.flush();
  running = false;
  return false;
}

void HidManager::stop() {
  running = false;
  clients.clear();
  Serial.println("[hid] LEGACY HidManager::stop() (no-op)");
  Serial.flush();
}

size_t HidManager::clientCount() const {
  return 0;
}

String HidManager::clientJson() const {
  return "[]";
}

bool HidManager::sendText(const String&) { return false; }
bool HidManager::sendMediaShortcut(const String&) { return false; }
bool HidManager::sendMouseAction(int8_t, int8_t, uint8_t) { return false; }
bool HidManager::sendNavigateKey(const String&) { return false; }
bool HidManager::sendCombination(const String&) { return false; }
bool HidManager::sendHidAction(const String&, const String&, int, int, uint8_t, int, int) { return false; }
bool HidManager::triggerKeyboardShortcut(uint8_t, uint8_t) { return false; }
bool HidManager::triggerConsumerKey(uint16_t) { return false; }
bool HidManager::triggerMouseButton(uint8_t) { return false; }
bool HidManager::sendRandomMovement() { return false; }

void HidManager::registerClient(const String&) {}
void HidManager::deregisterClient(const String&) {}

String HidManager::formatBleAddress(const uint8_t[6]) {
  return "";
}

bool HidManager::charToKeycode(char, uint8_t&, bool&) {
  return false;
}

bool HidManager::sendKeyboardPayload(uint8_t, uint8_t) {
  return false;
}

void HidManager::handleClientConnect(BLEServer*) {}
void HidManager::handleClientDisconnect(BLEServer*) {}


