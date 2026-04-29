#ifndef INDEX_HTML_H
#define INDEX_HTML_H

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <title>XENOVOID :: Ops Console</title>
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <link rel="stylesheet" href="/style.css">
  <script src="/app.js" defer></script>
</head>
<body>
  <div class="container blur-target">
    <div class="terminal-frame">
      <div class="terminal-bar">
        <div class="terminal-bar__dots">
          <span class="terminal-bar__dot red"></span>
          <span class="terminal-bar__dot yellow"></span>
          <span class="terminal-bar__dot green"></span>
        </div>
        <div class="terminal-title">root@xenovoid:~/ops-console</div>
        <div class="terminal-clock" id="system-stats">RAM: --% CPU: --% T: --°C</div>
      </div>

      <section class="hero hero--compact">
        <div class="hero-meta">
          <div class="prompt-line">
            <span class="prompt-user">root@xenovoid</span>
            <span class="prompt-path">~/panel</span>
            <span class="prompt-caret">$</span>
            <span class="prompt-command">init --mode interactive</span>
          </div>
          <h1>XENOVOID OPS CONSOLE</h1>
          <p class="subtitle">Веб-панель управления XENOVOID v1.2.1</p>
          <div class="hero-logo-badge">
            <img src="/logo.png" alt="VEOS mark" />
            <span>veos suite</span>
          </div>
        </div>
      </section>

      <p class="console-hint">› выберите модуль сканирования</p>

      <div class="buttons">
        <button class="primary" onclick="scanWifi()" disabled>
          <span class="btn-command">
            <span class="btn-icon" aria-hidden="true">
              <svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 16 16" width="18" height="18" fill="currentColor" role="img">
                <path d="M15.384 6.115a.485.485 0 0 0-.047-.736A12.44 12.44 0 0 0 8 3C5.259 3 2.723 3.882.663 5.379a.485.485 0 0 0-.048.736.52.52 0 0 0 .668.05A11.45 11.45 0 0 1 8 4c2.507 0 4.827.802 6.716 2.164.205.148.49.13.668-.049"/>
                <path d="M13.229 8.271a.482.482 0 0 0-.063-.745A9.46 9.46 0 0 0 8 6c-1.905 0-3.68.56-5.166 1.526a.48.48 0 0 0-.063.745.525.525 0 0 0 .652.065A8.46 8.46 0 0 1 8 7a8.46 8.46 0 0 1 4.576 1.336c.206.132.48.108.653-.065m-2.183 2.183c.226-.226.185-.605-.1-.75A6.5 6.5 0 0 0 8 9c-1.06 0-2.062.254-2.946.704-.285.145-.326.524-.1.75l.015.015c.16.16.407.19.611.09A5.5 5.5 0 0 1 8 10c.868 0 1.69.201 2.42.56.203.1.45.07.61-.091zM9.06 12.44c.196-.196.198-.52-.04-.66A2 2 0 0 0 8 11.5a2 2 0 0 0-1.02.28c-.238.14-.236.464-.04.66l.706.706a.5.5 0 0 0 .707 0l.707-.707z"/>
              </svg>
            </span>
            <span class="btn-label">&gt; scan --wifi</span>
          </span>
          <span class="btn-meta">802.11 discovery + brute force</span>
        </button>
        <button onclick="scanBle()" disabled>
          <span class="btn-command">
            <span class="btn-icon" aria-hidden="true">
              <svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 16 16" width="18" height="18" fill="currentColor" role="img">
                <path fill-rule="evenodd" d="m8.543 3.948 1.316 1.316L8.543 6.58zm0 8.104 1.316-1.316L8.543 9.42zm-1.41-4.043L4.275 5.133l.827-.827L7.377 6.58V1.128l4.137 4.136L8.787 8.01l2.745 2.745-4.136 4.137V9.42l-2.294 2.274-.827-.827zM7.903 16c3.498 0 5.904-1.655 5.904-8.01 0-6.335-2.406-7.99-5.903-7.99S2 1.655 2 8.01C2 14.344 4.407 16 7.904 16Z"/>
              </svg>
            </span>
            <span class="btn-label">&gt; scan --ble</span>
          </span>
          <span class="btn-meta">BLE discovery + stress cycles</span>
        </button>
        <button class="primary" onclick="openBeaconDialog()" disabled>
          <span class="btn-command">
            <span class="btn-icon" aria-hidden="true">
              <svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 16 16" width="18" height="18" fill="currentColor" role="img">
                <path d="M3.05 3.05a7 7 0 0 0 0 9.9.5.5 0 0 1-.707.707 8 8 0 0 1 0-11.314.5.5 0 0 1 .707.707m2.122 2.122a4 4 0 0 0 0 5.656.5.5 0 1 1-.708.708 5 5 0 0 1 0-7.072.5.5 0 0 1 .708.708m5.656-.708a.5.5 0 0 1 .708 0 5 5 0 0 1 0 7.072.5.5 0 1 1-.708-.708 4 4 0 0 0 0-5.656.5.5 0 0 1 0-.708m2.122-2.12a.5.5 0 0 1 .707 0 8 8 0 0 1 0 11.313.5.5 0 0 1-.707-.707 7 7 0 0 0 0-9.9.5.5 0 0 1 0-.707zM6 8a2 2 0 1 1 2.5 1.937V15.5a.5.5 0 0 1-1 0V9.937A2 2 0 0 1 6 8"/>
              </svg>
            </span>
            <span class="btn-label">&gt; beacon --flood</span>
          </span>
          <span class="btn-meta">Fake SSID broadcaster</span>
        </button>
        <button class="accent" onclick="window.open('/hid','_blank')" disabled>
          <span class="btn-command">
            <span class="btn-icon" aria-hidden="true">
              <svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 16 16" width="18" height="18" fill="currentColor" role="img">
                <path d="M14 5a1 1 0 0 1 1 1v5a1 1 0 0 1-1 1H2a1 1 0 0 1-1-1V6a1 1 0 0 1 1-1zM2 4a2 2 0 0 0-2 2v5a2 2 0 0 0 2 2h12a2 2 0 0 0 2-2V6a2 2 0 0 0-2-2z"/>
                <path d="M13 10.25a.25.25 0 0 1 .25-.25h.5a.25.25 0 0 1 .25.25v.5a.25.25 0 0 1-.25.25h-.5a.25.25 0 0 1-.25-.25zm0-2a.25.25 0 0 1 .25-.25h.5a.25.25 0 0 1 .25.25v.5a.25.25 0 0 1-.25.25h-.5a.25.25 0 0 1-.25-.25zm-5 0A.25.25 0 0 1 8.25 8h.5a.25.25 0 0 1 .25.25v.5a.25.25 0 0 1-.25.25h-.5A.25.25 0 0 1 8 8.75zm2 0a.25.25 0 0 1 .25-.25h1.5a.25.25 0 0 1 .25.25v.5a.25.25 0 0 1-.25.25h-1.5a.25.25 0 0 1-.25-.25zm1 2a.25.25 0 0 1 .25-.25h.5a.25.25 0 0 1 .25.25v.5a.25.25 0 0 1-.25.25h-.5a.25.25 0 0 1-.25-.25zm-5-2A.25.25 0 0 1 6.25 8h.5a.25.25 0 0 1 .25.25v.5a.25.25 0 0 1-.25.25h-.5A.25.25 0 0 1 6 8.75zm-2 0A.25.25 0 0 1 4.25 8h.5a.25.25 0 0 1 .25.25v.5a.25.25 0 0 1-.25.25h-.5A.25.25 0 0 1 4 8.75zm-2 0A.25.25 0 0 1 2.25 8h.5a.25.25 0 0 1 .25.25v.5a.25.25 0 0 1-.25.25h-.5A.25.25 0 0 1 2 8.75zm11-2a.25-.25 0 0 1 .25-.25h.5a.25.25 0 0 1 .25.25v.5a.25.25 0 0 1-.25.25h-.5a.25.25 0 0 1-.25-.25zm-2 0a.25.25 0 0 1 .25-.25h.5a.25.25 0 0 1 .25.25v.5a.25.25 0 0 1-.25.25h-.5a.25.25 0 0 1-.25-.25zm-2 0A.25.25 0 0 1 9.25 6h.5a.25.25 0 0 1 .25.25v.5a.25.25 0 0 1-.25.25h-.5A.25.25 0 0 1 9 6.75zm-2 0A.25.25 0 0 1 7.25 6h.5a.25.25 0 0 1 .25.25v.5a.25.25 0 0 1-.25.25h-.5A.25.25 0 0 1 7 6.75zm-2 0A.25.25 0 0 1 5.25 6h.5a.25.25 0 0 1 .25.25v.5a.25.25 0 0 1-.25.25h-.5A.25.25 0 0 1 5 6.75zm-3 0A.25.25 0 0 1 2.25 6h1.5a.25.25 0 0 1 .25.25v.5a.25.25 0 0 1-.25.25h-1.5A.25.25 0 0 1 2 6.75zm0 4a.25.25 0 0 1 .25-.25h.5a.25.25 0 0 1 .25.25v.5a.25.25 0 0 1-.25.25h-.5a.25.25 0 0 1-.25-.25zm2 0a.25.25 0 0 1 .25-.25h5.5a.25.25 0 0 1 .25.25v.5a.25.25 0 0 1-.25.25h-5.5a.25.25 0 0 1-.25-.25z"/>
              </svg>
            </span>
            <span class="btn-label">&gt; hid --panel</span>
          </span>
          <span class="btn-meta">Открыть мобильную HID панель</span>
        </button>
      </div>

      <div class="status-block">
        <div class="status-label">stdout</div>
        <div class="status" id="status">awaiting user confirmation…</div>
      </div>

      <div class="list-shell">
        <div class="list-header">
          <span>ssid / device</span>
          <span>signal · meta</span>
        </div>
        <ul id="list"></ul>
      </div>

      <div id="attack-window" class="attack-window" aria-live="polite">
        <svg width="0" height="0">
          <defs>
            <linearGradient id="attackProgressGradient" x1="0%" y1="0%" x2="100%" y2="100%">
              <stop offset="0%" stop-color="var(--accent)" />
              <stop offset="100%" stop-color="var(--accent-2)" />
            </linearGradient>
          </defs>
        </svg>
        <div class="attack-window__status">
          <span id="attack-window__title">Готово</span>
          <span id="attack-window__state">0/0</span>
        </div>
        <div class="attack-window__body">
          <div class="attack-progress">
            <svg class="attack-circle" viewBox="0 0 160 160">
              <circle class="attack-circle__bg" cx="80" cy="80" r="70" />
              <circle class="attack-circle__meter" id="attack-circle__meter" cx="80" cy="80" r="70" />
            </svg>
            <div class="attack-progress__value" id="attack-progress__value">0%</div>
          </div>
          <div class="attack-stats">
            <div class="attack-stat">
              <span class="attack-stat__label">текущий</span>
              <span class="attack-stat__value" id="attack-current">—</span>
            </div>
            <div class="attack-stat">
              <span class="attack-stat__label">осталось</span>
              <span class="attack-stat__value" id="attack-eta">—</span>
            </div>
            <div class="attack-stat">
              <span class="attack-stat__label">скорость</span>
              <span class="attack-stat__value" id="attack-rate">—</span>
            </div>
            <div class="attack-stat">
              <span class="attack-stat__label">время</span>
              <span class="attack-stat__value" id="attack-elapsed">—</span>
            </div>
          </div>
        </div>
        <div class="attack-window__info" id="attack-window__info">Ожидание...</div>
        <div class="attack-window__actions">
          <button class="attack-window__stop" id="attack-window__stop">stop process</button>
        </div>
      </div>

      <div id="toast"></div>
    </div>
  </div>

  <div id="dialog-backdrop">
    <div id="dialog">
      <div id="dialog-title">Действие</div>
      <div id="dialog-text">Текст</div>
      <div id="dialog-actions"></div>
    </div>
  </div>

  <div id="disclaimer-backdrop" class="disclaimer-backdrop">
    <div class="disclaimer-card">
      <h2>Внимание</h2>
      <p>Панель создана исключительно в образовательных целях. Любые действия с чужими сетями без согласия нарушают законодательство Республики Казахстан.</p>
      <p>Продолжая, вы подтверждаете, что понимаете ограничения и действуете на свой страх и риск.</p>
      <button id="disclaimer-accept">[ OK ] принимаю ответственность</button>
    </div>
  </div>

  <div id="beacon-dialog-backdrop" class="beacon-dialog-backdrop" aria-hidden="true">
    <div class="beacon-dialog">
      <div class="beacon-dialog__title">Beacon Flood</div>
      <div class="beacon-dialog__stats">
        <div>State: <span id="beacon-state">idle</span></div>
        <div>Sent: <span id="beacon-sent">0</span></div>
        <div>Requested: <span id="beacon-target">0</span></div>
        <div>Dropped: <span id="beacon-dropped">0</span></div>
      </div>
      <div class="beacon-dialog__error" id="beacon-error"></div>
      <div class="beacon-dialog__form">
        <div class="beacon-field">
          <label for="beacon-ssid">SSID template</label>
          <input type="text" id="beacon-ssid" placeholder="Test_wifi" maxlength="32">
        </div>
        <div class="beacon-field beacon-field__inline">
          <div class="beacon-field" style="flex:1; min-width:120px;">
            <label for="beacon-count">Количество фантомов</label>
            <input type="number" id="beacon-count" min="1" max="200" value="50">
          </div>
          <label class="beacon-checkbox">
            <input type="checkbox" id="beacon-prefix" checked>
            <span>Префиксировать (#001 ...)</span>
          </label>
        </div>
      </div>
      <div class="beacon-dialog__log" id="beacon-log"></div>
      <div class="beacon-dialog__actions">
        <button class="primary" onclick="startBeaconFlood()">Start flood</button>
        <button class="danger" onclick="stopBeaconFlood()">Stop</button>
        <button class="secondary" onclick="closeBeaconDialog()">Close</button>
      </div>
    </div>
  </div>
</body>
</html>
)rawliteral";

#endif
