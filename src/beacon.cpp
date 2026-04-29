#include "beacon.h"
#include "esp_wifi_types.h"
#include "esp_system.h"

// Глобальное состояние beacon flood
BeaconFloodState beaconState;

void resetBeaconState() {
  beaconState.running = false;
  beaconState.ssidBase = "";
  beaconState.prefix = true;
  beaconState.targetCount = 0;
  beaconState.sentCount = 0;
  beaconState.droppedCount = 0;
  beaconState.lastEmit = 0;
  beaconState.seq = 0;
  beaconState.baseBssid.fill(0);
  beaconState.currentIndex = 0;
  beaconState.failStreak = 0;
  beaconState.lastError = "";
}

String makeBeaconSsid(int index) {
  if (!beaconState.prefix) {
    return beaconState.ssidBase;
  }
  // Используем String для поддержки UTF-8
  String result = beaconState.ssidBase;
  result += "-";
  if (index + 1 < 10) {
    result += "00";
    result += String(index + 1);
  } else if (index + 1 < 100) {
    result += "0";
    result += String(index + 1);
  } else {
    result += String(index + 1);
  }
  return result;
}

void computeBeaconBssid(int index, uint8_t out[6]) {
  memcpy(out, beaconState.baseBssid.data(), 6);
  uint16_t idx = static_cast<uint16_t>(index);
  out[5] ^= idx & 0xFF;
  out[4] ^= (idx >> 8) & 0xFF;
}

uint8_t currentWifiChannel() {
  uint8_t primary = 1;
  wifi_second_chan_t second = WIFI_SECOND_CHAN_NONE;
  if (esp_wifi_get_channel(&primary, &second) != ESP_OK || primary == 0) {
    primary = 1;
  }
  return primary;
}

void ensureBeaconChannel() {
  if (!beaconState.running) return;
  if (beaconState.channel == 0) {
    beaconState.channel = 1;
  }
  uint8_t current = currentWifiChannel();
  if (current != beaconState.channel) {
    esp_wifi_set_channel(beaconState.channel, WIFI_SECOND_CHAN_NONE);
  }
}

esp_err_t transmitBeaconFrame(const String &ssid, const uint8_t bssid[6], uint16_t seq) {
  // Оптимизация памяти: используем статический буфер вместо стека
  // Это экономит ~256 байт стека при каждом вызове
  static uint8_t frame[256] = {0};  // Увеличено для поддержки UTF-8
  memset(frame, 0, sizeof(frame));  // Очищаем перед использованием
  
  frame[0] = 0x80;
  frame[1] = 0x00;
  memset(frame + 4, 0xFF, 6); // destination broadcast
  memcpy(frame + 10, bssid, 6); // source
  memcpy(frame + 16, bssid, 6); // BSSID
  uint16_t seqCtrl = seq << 4;
  frame[22] = seqCtrl & 0xFF;
  frame[23] = (seqCtrl >> 8) & 0xFF;

  uint8_t *ptr = frame + 24;
  memset(ptr, 0, 8); // timestamp placeholder
  ptr += 8;
  uint16_t interval = 0x0064;
  memcpy(ptr, &interval, sizeof(interval));
  ptr += 2;
  uint16_t capabilities = 0x0411; // ESS + privacy (как в старом коде для лучшей видимости)
  memcpy(ptr, &capabilities, sizeof(capabilities));
  ptr += 2;

  // SSID element с поддержкой UTF-8 (кириллица)
  // String в Arduino уже содержит UTF-8 байты как массив байтов
  // Используем length() для получения количества байтов (не символов!)
  const uint8_t* ssidBytes = reinterpret_cast<const uint8_t*>(ssid.c_str());
  size_t ssidByteLen = ssid.length();  // length() возвращает количество байтов в String
  
  // Ограничиваем до 32 байт (максимум для WiFi SSID)
  if (ssidByteLen > 32) ssidByteLen = 32;
  
  *ptr++ = 0x00;  // SSID element ID
  *ptr++ = static_cast<uint8_t>(ssidByteLen);
  
  // Копируем UTF-8 байты напрямую
  memcpy(ptr, ssidBytes, ssidByteLen);
  ptr += ssidByteLen;

  // Supported rates
  const uint8_t rates[] = {0x82, 0x84, 0x8b, 0x96, 0x8c, 0x98, 0x24, 0x30};
  *ptr++ = 0x01;
  *ptr++ = sizeof(rates);
  memcpy(ptr, rates, sizeof(rates));
  ptr += sizeof(rates);

  size_t frameLen = ptr - frame;
  esp_err_t err = esp_wifi_80211_tx(WIFI_IF_AP, frame, frameLen, false);
  if (err != ESP_OK) {
    err = esp_wifi_80211_tx(WIFI_IF_STA, frame, frameLen, false);
  }
  if (err != ESP_OK) {
    Serial.printf("[beacon] tx err=%d\n", err);
  }
  return err;
}

void processBeaconFlood() {
  // Проверяем флаг running в начале каждой итерации
  if (!beaconState.running || beaconState.targetCount <= 0) {
    if (beaconState.running) {
      // Если был запущен, но targetCount стал 0, останавливаем
      beaconState.running = false;
    }
    return;
  }
  unsigned long now = micros();
  if (now - beaconState.lastEmit < BEACON_FLOOD_INTERVAL_US) return;
  if (beaconState.currentIndex >= beaconState.targetCount) {
    beaconState.currentIndex = 0;
  }
  int idx = beaconState.currentIndex;
  String ssid = makeBeaconSsid(idx);
  uint8_t bssid[6];
  computeBeaconBssid(idx, bssid);
  
  // Устанавливаем канал только один раз при старте, не в каждом цикле
  // (как в старом коде - это быстрее)
  if (beaconState.currentIndex == 0 && beaconState.sentCount == 0) {
    ensureBeaconChannel();
  }
  
  esp_err_t err = transmitBeaconFrame(ssid, bssid, beaconState.seq++);
  if (err == ESP_OK) {
    beaconState.sentCount++;
    beaconState.currentIndex++;
    beaconState.failStreak = 0;
    beaconState.lastError = "";
    if (beaconState.sentCount % 25 == 0) {
      Serial.printf("[beacon] sent=%d dropped=%d\n", beaconState.sentCount, beaconState.droppedCount);
    }
  } else {
    beaconState.droppedCount++;
    beaconState.failStreak = (beaconState.failStreak < 255) ? beaconState.failStreak + 1 : 255;
    beaconState.lastError = "tx err " + String(static_cast<int>(err));
    Serial.printf("[beacon] drop err=%d sent=%d dropped=%d\n", static_cast<int>(err), beaconState.sentCount, beaconState.droppedCount);
    
    // При ошибках добавляем паузу, чтобы не перегружать WiFi стек
    if (err == 257) {  // ESP_ERR_INVALID_STATE - перегрузка стека
      delay(10);  // Пауза 10мс при перегрузке
    }
    
    if (beaconState.failStreak >= BEACON_FLOOD_FAIL_LIMIT) {
      Serial.println("[beacon] stopping flood: too many tx errors");
      beaconState.running = false;
    }
  }
  beaconState.lastEmit = now;
}
