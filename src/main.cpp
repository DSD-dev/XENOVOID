#include "main.h"

#include <Arduino.h>

#include "beacon.h"
#include "bruteforce.h"
#include "scanner.h"
#include "webserver.h"

namespace xenovoid {

namespace {

bool serialReady = false;

void ensureSerial() {
  if (serialReady) return;
  Serial.begin(115200);
  serialReady = true;
}

}  // namespace

void setup() {
  ensureSerial();
  Serial.println("[xenovoid] boot initializing");

  bruteforce::setupAccessPoint();
  // BLE-сканер NimBLE отключён в HID-сборке, чтобы не конфликтовать со стандартным BLE HID.
  // scanner::setupBle();
  web::setupWebServer();

  Serial.println("[xenovoid] subsystems ready");
}

void loop() {
  web::loop();
  
  // Оптимизация памяти: при активном beacon flood уменьшаем частоту других процессов
  if (beaconState.running) {
    // При активном beacon flood вызываем bruteforce реже (каждые 10 циклов)
    static int bruteCounter = 0;
    if (++bruteCounter >= 10) {
      bruteforce::loop();
      bruteCounter = 0;
    }
    // Beacon flood имеет приоритет
    processBeaconFlood();
  } else {
    // В обычном режиме все процессы работают нормально
    bruteforce::loop();
    processBeaconFlood();
  }
}

}  // namespace xenovoid

