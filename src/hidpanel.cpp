#include "hidpanel.h"

#include <BleComboKeyboard.h>
#include <BleComboMouse.h>
#include <WiFi.h>
#include <ArduinoJson.h>
#include <BLEDevice.h>
#include <BLESecurity.h>

namespace xenovoid {
namespace hidpanel {
namespace {

constexpr const char* kDefaultDeviceName = "XENOVOID HID";
constexpr const char* kManufacturer = "XENOVOID";

WebServer* serverPtr = nullptr;
BleComboKeyboard* bleKeyboard = nullptr;
BleComboMouse* bleMouse = nullptr;
bool hidStarted = false;
String flashMessage;
String currentDeviceName = kDefaultDeviceName;
bool bleSecurityConfigured = false;

void configureBleSecurity() {
  if (bleSecurityConfigured) return;
  bleSecurityConfigured = true;

  BLEDevice::setEncryptionLevel(ESP_BLE_SEC_ENCRYPT_MITM);
  auto *security = new BLESecurity();
  security->setAuthenticationMode(ESP_LE_AUTH_REQ_SC_MITM_BOND);
  security->setCapability(ESP_IO_CAP_NONE);
  security->setInitEncryptionKey(ESP_BLE_ENC_KEY_MASK | ESP_BLE_ID_KEY_MASK);
  security->setRespEncryptionKey(ESP_BLE_ENC_KEY_MASK | ESP_BLE_ID_KEY_MASK);
}

void sendHidJsonResponse(bool ok, const String& text, int code = 200) {
  if (!serverPtr) return;
  DynamicJsonDocument doc(128);
  doc["ok"] = ok;
  doc[ok ? "message" : "error"] = text;
  String payload;
  serializeJson(doc, payload);
  serverPtr->send(code, "application/json", payload);
}

bool ensureHidStarted() {
  if (!hidStarted) {
    if (bleKeyboard) {
      delete bleKeyboard;
      bleKeyboard = nullptr;
    }
    if (bleMouse) {
      delete bleMouse;
      bleMouse = nullptr;
    }
    configureBleSecurity();
    bleKeyboard = new BleComboKeyboard(currentDeviceName.c_str(), kManufacturer, 100);
    bleMouse = new BleComboMouse(bleKeyboard);
    bleKeyboard->begin();
    bleMouse->begin();
    hidStarted = true;
    Serial.printf("[hidpanel] BLE HID started as '%s'\n", currentDeviceName.c_str());
  }
  return true;
}

bool hidConnected() {
  return hidStarted && bleKeyboard && bleKeyboard->isConnected();
}

void sendMouseClick(uint8_t button) {
  if (bleMouse) bleMouse->click(button);
}

void tapKey(uint8_t key, uint16_t holdMs = 110, uint16_t settleMs = 90) {
  if (!bleKeyboard) return;
  bleKeyboard->press(key);
  delay(holdMs);
  bleKeyboard->release(key);
  delay(settleMs);
}

void sendShortcut(const uint8_t* keys, size_t length, uint16_t holdMs = 140) {
  if (!bleKeyboard) return;
  for (size_t i = 0; i < length; ++i) {
    bleKeyboard->press(keys[i]);
    delay(12);
  }
  delay(holdMs);
  bleKeyboard->releaseAll();
  delay(40);
}

void openQuickSettings() {
  const uint8_t combo[] = {KEY_LEFT_GUI, 'a'};
  sendShortcut(combo, sizeof(combo));
}

void lockScreen() {
  const uint8_t combo[] = {KEY_LEFT_GUI, 'l'};
  sendShortcut(combo, sizeof(combo));
}

void focusAddressBar() {
  const uint8_t combo[] = {KEY_LEFT_CTRL, 'l'};
  sendShortcut(combo, sizeof(combo));
}

void openNewWindow() {
  const uint8_t combo[] = {KEY_LEFT_CTRL, 'n'};
  sendShortcut(combo, sizeof(combo));
}

void openNewTab() {
  const uint8_t combo[] = {KEY_LEFT_CTRL, 't'};
  sendShortcut(combo, sizeof(combo));
}

void closeTab() {
  const uint8_t combo[] = {KEY_LEFT_CTRL, 'w'};
  sendShortcut(combo, sizeof(combo));
}

void openFindDialog() {
  const uint8_t combo[] = {KEY_LEFT_CTRL, 'f'};
  sendShortcut(combo, sizeof(combo));
}

void switchTabForward(uint8_t cycles = 1) {
  if (!bleKeyboard) return;
  bleKeyboard->press(KEY_LEFT_CTRL);
  delay(40);
  for (uint8_t i = 0; i < cycles; ++i) {
    bleKeyboard->press(KEY_TAB);
    delay(120);
    bleKeyboard->release(KEY_TAB);
    delay(140);
  }
  bleKeyboard->release(KEY_LEFT_CTRL);
}

void sendBackStorm(uint8_t count = 8) {
  for (uint8_t i = 0; i < count; ++i) {
    tapKey(KEY_ESC);
  }
}

void sendHomeSpam(uint8_t count = 3) {
  for (uint8_t i = 0; i < count; ++i) {
    tapKey(KEY_LEFT_GUI, 90, 200);
    delay(160);
  }
}

void sendAssistantPrank() {
  tapKey(KEY_LEFT_GUI, 680, 280);
  if (!bleKeyboard) return; bleKeyboard->print("Okei Google, pozvoni mame");
  tapKey(KEY_RETURN);
}

void sendGhostSequence() {
  if (!bleKeyboard) return;
  const uint8_t combo[] = {KEY_LEFT_GUI};
  sendShortcut(combo, sizeof(combo), 80);
  delay(200);
  bleKeyboard->press(KEY_MEDIA_VOLUME_UP);
  delay(220);
  bleKeyboard->release(KEY_MEDIA_VOLUME_UP);
  tapKey(KEY_ESC);
  delay(220);
  // попытка открыть экранную клавиатуру
  bleKeyboard->press(KEY_LEFT_CTRL);
  bleKeyboard->press(' ');
  delay(120);
  bleKeyboard->release(' ');
  bleKeyboard->release(KEY_LEFT_CTRL);
  delay(120);
  bleKeyboard->press(KEY_LEFT_CTRL);
  bleKeyboard->press(KEY_LEFT_ALT);
  bleKeyboard->press(' ');
  delay(140);
  bleKeyboard->releaseAll();
  delay(260);
  bleKeyboard->print("go v dush");
  tapKey(KEY_RETURN);
}

void sendScroll(int8_t direction, uint8_t steps = 4) {
  if (!bleMouse) return;
  for (uint8_t i = 0; i < steps; ++i) {
    bleMouse->move(0, 0, direction, 0);
    delay(110);
  }
}

void triggerSoftKeyboardShortcut() {
  if (!bleKeyboard) return;
  bleKeyboard->press(KEY_LEFT_CTRL);
  bleKeyboard->press(' ');
  delay(120);
  bleKeyboard->release(' ');
  bleKeyboard->release(KEY_LEFT_CTRL);
  delay(120);

  bleKeyboard->press(KEY_LEFT_CTRL);
  bleKeyboard->press(KEY_LEFT_ALT);
  bleKeyboard->press(' ');
  delay(140);
  bleKeyboard->releaseAll();
  delay(120);

  tapKey(KEY_RETURN);
}

void sendAltTabRiot(uint8_t cycles = 3) {
  if (!bleKeyboard) return;
  bleKeyboard->press(KEY_LEFT_ALT);
  delay(40);
  for (uint8_t i = 0; i < cycles; ++i) {
    bleKeyboard->press(KEY_TAB);
    delay(120);
    bleKeyboard->release(KEY_TAB);
    delay(140);
  }
  bleKeyboard->release(KEY_LEFT_ALT);
}

void sendCtrlAltDelete() {
  if (!bleKeyboard) return;
  bleKeyboard->press(KEY_LEFT_CTRL);
  bleKeyboard->press(KEY_LEFT_ALT);
  bleKeyboard->press(KEY_DELETE);
  delay(160);
  bleKeyboard->releaseAll();
}

void sendCtrlShiftEscape() {
  if (!bleKeyboard) return;
  bleKeyboard->press(KEY_LEFT_CTRL);
  bleKeyboard->press(KEY_LEFT_SHIFT);
  bleKeyboard->press(KEY_ESC);
  delay(160);
  bleKeyboard->releaseAll();
}

void sendEscapeStorm(uint8_t count = 6) {
  for (uint8_t i = 0; i < count; ++i) {
    tapKey(KEY_ESC);
  }
}

void sendMediaKeyTap(const MediaKeyReport& key) {
  if (!bleKeyboard) return;
  bleKeyboard->press(key);
  delay(160);
  bleKeyboard->release(key);
  delay(180);
}

void sendScreenshotCombo() {
  if (!bleKeyboard) return; bleKeyboard->press(KEY_LEFT_GUI);
  if (!bleKeyboard) return; bleKeyboard->press(KEY_LEFT_SHIFT);
  if (!bleKeyboard) return; bleKeyboard->press('s');
  delay(160);
  bleKeyboard->releaseAll();
}

void blastAnarchyText() {
  if (!bleKeyboard) return;
  bleKeyboard->print("Hi ot ESP32. Anarhiya pobezhdaet!");
  bleKeyboard->write(KEY_RETURN);
}

void launchBrowserChaos() {
  if (!bleKeyboard) return;
  tapKey(KEY_LEFT_GUI, 160, 300);
  delay(480);
  bleKeyboard->print("chrome");
  tapKey(KEY_RETURN, 90, 280);
  delay(1800);
  focusAddressBar();
  delay(360);
  bleKeyboard->print("Smachnoe gey porno kartinki");
  tapKey(KEY_RETURN, 140, 360);
}

String htmlPage(const String& extraMessage = "") {
  String status;
  if (!hidStarted) {
    status = "<span class='badge warn'>HID не создан</span>";
  } else if (hidConnected()) {
    status = "<span class='badge ok'>Клиент подключен</span>";
  } else {
    status = "<span class='badge wait'>Жду подключения</span>";
  }

  String messageBlock;
  if (extraMessage.length()) {
    messageBlock += "<div class='flash'>" + extraMessage + "</div>";
  }
  if (flashMessage.length()) {
    messageBlock += "<div class='flash'>" + flashMessage + "</div>";
    flashMessage.clear();
  }

  String ssid = WiFi.softAPSSID();
  if (!ssid.length()) ssid = "XENOVOID";
  String ip = WiFi.softAPIP().toString();

  String html;
  html.reserve(6000);
  html += F(
      "<!DOCTYPE html><html lang='ru'><head><meta charset='utf-8'/>"
      "<meta name='viewport' content='width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no'/>"
      "<title>XENOVOID HID</title>"
      "<style>"
      ":root{--bg:#020409;--panel:#050d12;--panel-bright:#0a1b24;--accent:#5ef3b5;--accent-2:#4cc1ff;"
      "--text:#d6ffe2;--muted:#5c8472;--warning:#f9b44d;--danger:#ff6b6b;}"
      "*{box-sizing:border-box;-webkit-tap-highlight-color:transparent;}"
      "*:focus{outline:none!important;}"
      "body{font-family:'IBM Plex Mono','Fira Code',ui-monospace,SFMono-Regular,Menlo,Consolas,monospace;"
      "background:radial-gradient(circle at top,rgba(6,48,38,0.45),transparent 65%),var(--bg);"
      "color:var(--text);margin:0;padding:24px;min-height:100vh;position:relative;overflow-x:hidden;"
      "touch-action:manipulation;-webkit-user-select:none;user-select:none;}"
      "html{touch-action:manipulation;-ms-touch-action:manipulation;}"
      "meta[name='viewport']{content:'width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no';}"
      "body::before{content:'';position:fixed;inset:-150%;background:repeating-linear-gradient(0deg,"
      "rgba(94,243,181,0.035) 0px,rgba(94,243,181,0.02) 2px,transparent 3px);animation:scan 14s linear infinite;"
      "opacity:0.25;pointer-events:none;}"
      "body::after{content:'';position:fixed;inset:0;background-image:radial-gradient(circle at 10% 20%,"
      "rgba(76,193,255,0.15),transparent 45%),radial-gradient(circle at 80% 10%,rgba(94,243,181,0.15),transparent 40%);"
      "opacity:0.45;filter:blur(120px);pointer-events:none;}"
      "@keyframes scan{0%{transform:translateY(0);}100%{transform:translateY(100px);}}"
      ".card{background:linear-gradient(135deg,var(--panel),#030608);border:1px solid rgba(94,243,181,0.18);"
      "border-radius:24px;box-shadow:0 30px 70px rgba(0,0,0,0.75),inset 0 0 30px rgba(76,193,255,0.08);"
      "padding:28px;max-width:960px;margin:0 auto;position:relative;z-index:1;}"
      ".card::before{content:'';position:absolute;inset:0;background:linear-gradient(120deg,"
      "rgba(76,193,255,0.08),transparent 55%);opacity:0.6;pointer-events:none;border-radius:24px;}"
      "h1{font-size:1.8rem;margin:0 0 1rem;color:var(--accent);text-shadow:0 0 10px rgba(94,243,181,0.5);"
      "letter-spacing:0.05em;text-transform:uppercase;}"
      "p{margin:0 0 12px;color:var(--muted);font-size:0.9rem;line-height:1.5;}"
      ".status{margin:16px 0;font-size:0.9rem;}"
      ".badge{margin-left:6px;font-size:0.9rem;font-weight:600;}"
      ".ok{color:var(--accent);}.wait{color:var(--warning);}.warn{color:var(--danger);}"
      ".flash{margin:12px 0;padding:14px;border-radius:12px;background:rgba(3,10,12,0.9);"
      "color:var(--text);font-size:0.9rem;border:1px solid rgba(94,243,181,0.2);}"
      ".form-shell{margin:24px 0;padding:22px 24px;border-radius:20px;background:linear-gradient(135deg,"
      "rgba(5,22,28,0.95),rgba(3,8,12,0.85));border:1px solid rgba(94,243,181,0.25);box-shadow:0 25px 55px"
      " rgba(0,0,0,0.55);}"
      ".section-label{font-size:0.85rem;text-transform:uppercase;letter-spacing:0.08em;color:#7bffe1;margin-bottom:6px;}"
      ".section-note{font-size:0.85rem;color:var(--muted);margin:0 0 18px;line-height:1.5;}"
      ".form-group{margin:0 0 18px;}"
      ".form-group label{display:block;margin-bottom:8px;color:#c6ffe8;font-size:0.8rem;text-transform:uppercase;"
      "letter-spacing:0.08em;}"
      ".form-group input{width:100%;padding:13px 18px;border-radius:14px;border:1px solid rgba(94,243,181,0.4);"
      "background:rgba(4,14,20,0.6);color:var(--text);font-family:inherit;font-size:1rem;transition:all 0.2s;"
      "box-shadow:inset 0 0 0 1px rgba(0,0,0,0.45),0 10px 25px rgba(0,0,0,0.45);}"
      ".form-group input:focus{outline:none;border-color:var(--accent);box-shadow:inset 0 0 0 1px rgba(0,0,0,0.3),"
      "0 15px 30px rgba(76,193,255,0.35);}"
      ".btn{display:block;width:100%;padding:14px 20px;border:1px solid rgba(94,243,181,0.25);"
      "border-radius:12px;font-size:0.95rem;font-weight:600;color:var(--text);cursor:pointer;"
      "transition:all 0.2s;margin-bottom:10px;font-family:inherit;text-transform:uppercase;"
      "letter-spacing:0.05em;position:relative;overflow:hidden;background:rgba(4,12,12,0.9);"
      "outline:none!important;-webkit-tap-highlight-color:transparent;}"
      ".btn::before{content:'';position:absolute;inset:0;background:radial-gradient(circle at 10% 20%,"
      "rgba(94,243,181,0.15),transparent 45%);opacity:0;transition:opacity 0.3s ease;}"
      ".btn:hover::before{opacity:1;}"
      ".btn:hover{border-color:rgba(76,193,255,0.4);box-shadow:0 0 20px rgba(94,243,181,0.25);}"
      ".btn:active{transform:scale(0.98);}"
      ".btn.primary{background:linear-gradient(135deg,rgba(5,26,21,0.95),rgba(5,12,18,0.95));}"
      ".btn.cta{background:var(--accent);border-color:rgba(76,193,255,0.35);"
      "color:#041410;text-shadow:0 0 12px rgba(4,20,16,0.35);box-shadow:0 12px 35px rgba(94,243,181,0.3);}"
      ".btn.busy{opacity:0.65;cursor:wait;}"
      ".btn.secondary{background:rgba(4,12,12,0.9);}"
      ".btn.danger{border-color:rgba(255,107,107,0.4);background:linear-gradient(135deg,"
      "rgba(38,7,7,0.95),rgba(20,5,5,0.95));}"
      ".btn.accent{background:rgba(4,12,12,0.9);}"
      ".btn.alert{background:rgba(4,12,12,0.9);}" 
      ".form-actions{margin-top:18px;}"
      "form{margin:0;}"
      ".actions-panel{margin-top:28px;padding-top:22px;border-top:1px dashed rgba(94,243,181,0.25);}"
      ".actions-panel .section-label{color:#4cc1ff;}"
      ".actions{margin-top:16px;display:grid;grid-template-columns:repeat(auto-fit,minmax(140px,1fr));gap:10px;}"
      ".link-note{margin-top:20px;font-size:0.85rem;color:#b5ffe0;text-align:center;padding:12px;"
      "background:rgba(3,10,12,0.5);border-radius:10px;border:1px solid rgba(94,243,181,0.1);}" 
      "@media (max-width:768px){body{padding:16px;}.card{padding:20px;}.actions{grid-template-columns:repeat(auto-fit,minmax(120px,1fr));gap:8px;}}"
      "@media (max-width:520px){h1{font-size:1.4rem;}.actions{grid-template-columns:1fr;}}"
      "</style>"
      "<script>"
      "let statusInterval=null;"
      "function updateStatus(){"
      "fetch('/hid/status').then(r=>r.json()).then(data=>{"
      "const statusEl=document.querySelector('.status');if(statusEl){"
      "statusEl.innerHTML='Статус: '+(data.connected?'<span class=\"badge ok\">Клиент подключен</span>':"
      "'<span class=\"badge wait\">Жду подключения</span>');"
      "}}).catch(()=>{});"
      "}"
      "function showFlash(text,variant='info'){const card=document.querySelector('.card');if(!card)return;"
      "const div=document.createElement('div');div.className='flash'+(variant==='error'?' warn':'');div.textContent=text;"
      "card.insertBefore(div,card.querySelector('.form-shell'));setTimeout(()=>{div.remove();},3500);}"
      "function sendAction(cmd){"
      "const btn=window.event?.target;const orig=btn?.textContent||'...';"
      "if(btn){if(btn.dataset.lock==='1')return;btn.dataset.lock='1';btn.disabled=true;btn.classList.add('busy');btn.textContent='...';}"
      "fetch('/hid/action',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},"
      "body:'cmd='+encodeURIComponent(cmd)}).then(r=>r.json()).then(data=>{"
      "if(!data.ok)throw new Error(data.error||'Неизвестная ошибка');"
      "showFlash(data.message||'Команда выполнена');"
      "updateStatus();if(btn){btn.disabled=false;btn.classList.remove('busy');btn.textContent=orig;btn.dataset.lock='0';}"
      "}).catch(e=>{showFlash('Ошибка: '+e.message,'error');if(btn){btn.disabled=false;btn.classList.remove('busy');btn.textContent=orig;btn.dataset.lock='0';}});"
      "}"
      "function initHidPanel(){"
      "const nameForm=document.getElementById('nameForm');"
      "if(nameForm){"
      "nameForm.addEventListener('submit',function(e){"
      "e.preventDefault();const btn=this.querySelector('button[type=submit]');const orig=btn.textContent;"
      "if(btn.dataset.lock==='1')return;btn.dataset.lock='1';btn.disabled=true;btn.classList.add('busy');btn.textContent='Создание...';"
      "const formData=new FormData(this);"
      "fetch('/hid/create',{method:'POST',body:formData}).then(r=>r.json()).then(data=>{"
      "if(!data.ok)throw new Error(data.error||'Не удалось перезапустить HID');"
      "showFlash(data.message||'HID перезапущен');"
      "btn.disabled=false;btn.textContent=orig;btn.dataset.lock='0';"
      "}).catch(e=>{showFlash('Ошибка: '+e.message,'error');btn.disabled=false;btn.textContent=orig;btn.dataset.lock='0';})"
      ".finally(()=>{btn.classList.remove('busy');});"
      "});"
      "}"
      "if(statusInterval)clearInterval(statusInterval);statusInterval=setInterval(updateStatus,2000);updateStatus();"
      "}"
      "if(document.readyState==='loading'){document.addEventListener('DOMContentLoaded',initHidPanel);}else{initHidPanel();}"
      "</script>"
      "</head><body>"
      "<div class='card'>"
      "<h1>XENOVOID HID</h1>");
  html += "<p>Точка доступа: <strong style='color:var(--accent);'>" + ssid + "</strong><br/>"
          "IP: <strong style='color:var(--accent-2);'>" + ip + "</strong></p>";
  html += "<div class='status'>Статус: " + status + "</div>";
  html += messageBlock;

  html += "<div class='form-shell'>"
          "<div class='section-label'>Имя устройства</div>"
          "<p class='section-note'>Задай понятное имя, чтобы быстро найти HID в списке Bluetooth. При смене имени устройство перезапустится.</p>"
          "<form method='POST' action='/hid/create' id='nameForm'>"
          "<div class='form-group'>"
          "<label for='deviceName'>Имя HID устройства</label>"
          "<input type='text' id='deviceName' name='name' value='" + currentDeviceName + "' "
          "maxlength='32' placeholder='XENOVOID HID' required>"
          "</div>"
          "<div class='form-actions'>"
          "<button class='btn cta' type='submit'>Создать / Перезапустить HID</button>"
          "</div>"
          "</form>"
          "</div>";

  html += "<div class='actions-panel'>"
          "<div class='section-label'>Быстрые команды</div>"
          "<p class='section-note'>Управляй подключенным клиентом моментально: клики, хаос и мультимедиа — всё под рукой.</p>"
          "<div class='actions'>"
          "<button class='btn secondary' onclick='sendAction(\"open_keyboard\")'>Экранная клавиатура</button>"
          "<button class='btn secondary' onclick='sendAction(\"tap_screen\")'>Tap / ЛКМ</button>"
          "<button class='btn primary' onclick='sendAction(\"type_hi\")'>Анархичный текст</button>"
          "<button class='btn primary' onclick='sendAction(\"browser_chaos\")'>Вкусный поиск</button>"
          "<button class='btn secondary' onclick='sendAction(\"focus_bar\")'>Фокус в адрес</button>"
          "<button class='btn secondary' onclick='sendAction(\"new_tab\")'>Новая вкладка</button>"
          "<button class='btn secondary' onclick='sendAction(\"close_tab\")'>Закрыть вкладку</button>"
          "<button class='btn secondary' onclick='sendAction(\"alt_tab_riot\")'>ALT+TAB бунт</button>"
          "<button class='btn secondary' onclick='sendAction(\"escape_storm\")'>ESC шторм</button>"
          "<button class='btn secondary' onclick='sendAction(\"back_storm\")'>Back шторм</button>"
          "<button class='btn secondary' onclick='sendAction(\"home_spam\")'>Home спам</button>"
          "<button class='btn primary' onclick='sendAction(\"ctrl_alt_del\")'>Ctrl+Alt+Del</button>"
          "<button class='btn primary' onclick='sendAction(\"ctrl_shift_esc\")'>Ctrl+Shift+Esc</button>"
          "<button class='btn secondary' onclick='sendAction(\"screenshot_combo\")'>Скриншот</button>"
          "<button class='btn secondary' onclick='sendAction(\"assistant_prank\")'>Голосовой прикол</button>"
          "<button class='btn secondary' onclick='sendAction(\"ghost_sequence\")'>Призрак</button>"
          "<button class='btn secondary' onclick='sendAction(\"scroll_up\")'>Скролл вверх</button>"
          "<button class='btn secondary' onclick='sendAction(\"scroll_down\")'>Скролл вниз</button>"
          "<button class='btn primary' onclick='sendAction(\"media_volume_up\")'>Громче</button>"
          "<button class='btn primary' onclick='sendAction(\"media_volume_down\")'>Тише</button>"
          "<button class='btn secondary' onclick='sendAction(\"media_mute\")'>Mute</button>"
          "<button class='btn secondary' onclick='sendAction(\"media_play_pause\")'>Play/Pause</button>"
          "</div>"
          "</div>";

  html += "<p class='link-note'>⚡ Для полного контроля открой эту страницу с телефона, подключенного к AP XENOVOID.</p>";
  html += "</div></body></html>";
  return html;
}

void respondWithPage(const String& msg = "") {
  if (!serverPtr) return;
  serverPtr->send(200, "text/html; charset=utf-8", htmlPage(msg));
}

void handleHidRoot() {
  // Просто рендерим панель. HID поднимается только по /hid/create
  // или при первом вызове действий, чтобы пользователь успел задать имя.
  respondWithPage();
}

void handleStatus() {
  if (!serverPtr) return;
  DynamicJsonDocument doc(128);
  doc["connected"] = hidConnected();
  doc["running"] = hidStarted;
  String response;
  serializeJson(doc, response);
  serverPtr->send(200, "application/json", response);
}

void handleCreate() {
  if (!serverPtr) return;
  if (!serverPtr->hasArg("name")) {
    sendHidJsonResponse(false, "Имя HID не передано", 400);
    return;
  }

  String newName = serverPtr->arg("name");
  newName.trim();
  if (newName.isEmpty() || newName.length() > 32) {
    sendHidJsonResponse(false, "Имя HID должно быть 1-32 символа", 400);
    return;
  }

  currentDeviceName = newName;

  // Перезапускаем HID с новым именем
  if (hidStarted) {
    if (bleKeyboard) {
      delete bleKeyboard;
      bleKeyboard = nullptr;
    }
    if (bleMouse) {
      delete bleMouse;
      bleMouse = nullptr;
    }
    hidStarted = false;
  }
  ensureHidStarted();
  flashMessage = "HID перезапущен с именем: " + currentDeviceName;
  sendHidJsonResponse(true, "HID готов. Подключайтесь по Bluetooth как '" + currentDeviceName + "'.");
}

void handleAction() {
  ensureHidStarted();
  if (!serverPtr) return;

  if (!serverPtr->hasArg("cmd")) {
    sendHidJsonResponse(false, "Нет команды", 400);
    return;
  }

  String cmd = serverPtr->arg("cmd");
  cmd.trim();
  if (!hidConnected()) {
    sendHidJsonResponse(false, "Bluetooth клиент не подключен", 409);
    return;
  }

  String message;
  if (cmd == "open_keyboard") {
    triggerSoftKeyboardShortcut();
    message = "Попытался открыть экранную клавиатуру.";
  } else if (cmd == "tap_screen") {
    sendMouseClick(MOUSE_LEFT);
    message = "Сделан одиночный тап (ЛКМ).";
  } else if (cmd == "type_hi") {
    blastAnarchyText();
    message = "Отправлен анархичный текст.";
  } else if (cmd == "browser_chaos") {
    launchBrowserChaos();
    message = "Запустил браузерный хаос.";
  } else if (cmd == "focus_bar") {
    focusAddressBar();
    message = "Фокус переведён в адресную строку.";
  } else if (cmd == "new_tab") {
    openNewTab();
    message = "Создана новая вкладка.";
  } else if (cmd == "close_tab") {
    closeTab();
    message = "Закрыта вкладка.";
  } else if (cmd == "alt_tab_riot") {
    sendAltTabRiot();
    message = "ALT+TAB пройдены.";
  } else if (cmd == "escape_storm") {
    sendEscapeStorm();
    message = "ESC шторм отправлен.";
  } else if (cmd == "back_storm") {
    sendBackStorm();
    message = "Back шторм отправлен.";
  } else if (cmd == "home_spam") {
    sendHomeSpam();
    message = "Home спам отправлен.";
  } else if (cmd == "ctrl_alt_del") {
    sendCtrlAltDelete();
    message = "Ctrl+Alt+Del отправлен.";
  } else if (cmd == "ctrl_shift_esc") {
    sendCtrlShiftEscape();
    message = "Ctrl+Shift+Esc отправлен.";
  } else if (cmd == "screenshot_combo") {
    sendScreenshotCombo();
    message = "Скриншотная комбинация отправлена.";
  } else if (cmd == "assistant_prank") {
    sendAssistantPrank();
    message = "Голосовой прикол выполнен.";
  } else if (cmd == "ghost_sequence") {
    sendGhostSequence();
    message = "Режим призрака отправлен.";
  } else if (cmd == "scroll_up") {
    sendScroll(-1);
    message = "Скролл вверх.";
  } else if (cmd == "scroll_down") {
    sendScroll(1);
    message = "Скролл вниз.";
  } else if (cmd == "media_volume_up") {
    sendMediaKeyTap(KEY_MEDIA_VOLUME_UP);
    message = "Громкость +.";
  } else if (cmd == "media_volume_down") {
    sendMediaKeyTap(KEY_MEDIA_VOLUME_DOWN);
    message = "Громкость -.";
  } else if (cmd == "media_mute") {
    sendMediaKeyTap(KEY_MEDIA_MUTE);
    message = "Mute отправлен.";
  } else if (cmd == "media_play_pause") {
    sendMediaKeyTap(KEY_MEDIA_PLAY_PAUSE);
    message = "Play/Pause отправлен.";
  } else {
    sendHidJsonResponse(false, "Неизвестная команда", 400);
    return;
  }

  sendHidJsonResponse(true, message);
}

}  // namespace

void setup(WebServer& server) {
  serverPtr = &server;
  server.on("/hid", HTTP_GET, handleHidRoot);
  server.on("/hid/create", HTTP_POST, handleCreate);
  server.on("/hid/action", HTTP_POST, handleAction);
  server.on("/hid/status", HTTP_GET, handleStatus);
  Serial.println("[hidpanel] routes registered at /hid");
}

bool isRunning() {
  return hidStarted;
}

bool isClientConnected() {
  return hidConnected();
}

}  // namespace hidpanel
}  // namespace xenovoid

