R"rawliteral(
// Frontend logic migrated from main.ino script block

let currentMode = null;
let wifiTestInterval = null;
let selectedWifiItem = null;
let disclaimerAccepted = false;
let disclaimerBackdrop = null;
let disclaimerAcceptButton = null;
let dialogVisible = false;
let disclaimerVisible = false;
let beaconDialogVisible = false;
let beaconDialogBackdrop = null;
let beaconLogEl = null;
let beaconStateLabel = null;
let beaconSentLabel = null;
let beaconTargetLabel = null;
let beaconDroppedLabel = null;
let beaconStatusTimer = null;
let beaconStatusFailures = 0;
let beaconErrorLabel = null;
let hidPanelVisible = false;
let hidPanelEl = null;
let hidStatusLabel = null;
let hidClientLabel = null;
let hidLogEl = null;
let hidPollingTimer = null;
let hidClientListCache = [];

const HID_MACRO_DELAY_MS = 140;
const HID_MACROS = [
  {
    label: 'Выделить и скопировать',
    steps: [
      { action: 'combo', params: { combo: 'CTRL+A' } },
      { action: 'combo', params: { combo: 'CTRL+C' } }
    ]
  },
  {
    label: 'Вставить и отправить Enter',
    steps: [
      { action: 'combo', params: { combo: 'CTRL+V' } },
      { action: 'text', params: { text: '\n' } }
    ]
  },
  {
    label: 'Пауза/Плей + Mute',
    steps: [
      { action: 'media', params: { command: 'playpause' } },
      { action: 'media', params: { command: 'mute' } }
    ]
  }
];

const WIFI_AUTO_DEFAULT = 400;
const WIFI_AUTO_MIN = 50;
const WIFI_AUTO_MAX = 1200;
const ATTACK_CIRCLE_CIRC = 439.6;

function $(id) {
  return document.getElementById(id);
}

function showLoader() {
  const loader = $('global-loader');
  if (loader) loader.classList.remove('hidden');
}

function hideLoader() {
  const loader = $('global-loader');
  if (loader) loader.classList.add('hidden');
}

function formatDuration(ms) {
  if (!Number.isFinite(ms) || ms <= 0) return '—';
  const seconds = Math.floor(ms / 1000);
  if (seconds < 60) return `${seconds}s`;
  const minutes = Math.floor(seconds / 60);
  if (minutes < 60) return `${minutes}m ${seconds % 60}s`;
  const hours = Math.floor(minutes / 60);
  return `${hours}h ${minutes % 60}m`;
}

function formatRate(rate) {
  if (!Number.isFinite(rate) || rate <= 0) return '—';
  return `${rate.toFixed(1)} p/s`;
}

function setAttackProgress(percent) {
  const meter = $('attack-circle__meter');
  const value = $('attack-progress__value');
  const clamped = Math.max(0, Math.min(100, Number.isFinite(percent) ? percent : 0));
  if (meter) {
    const offset = ATTACK_CIRCLE_CIRC - (ATTACK_CIRCLE_CIRC * clamped) / 100;
    meter.style.strokeDashoffset = offset;
  }
  if (value) {
    value.textContent = `${Math.round(clamped)}%`;
  }
}

function updateAttackStats({ current = '—', eta = '—', rate = '—', elapsed = '—' } = {}) {
  const mapping = {
    'attack-current': current,
    'attack-eta': eta,
    'attack-rate': rate,
    'attack-elapsed': elapsed
  };
  Object.entries(mapping).forEach(([id, text]) => {
    const el = $(id);
    if (el) el.textContent = text;
  });
}

function prepareAttackWindow(title, infoText) {
  const attackWindow = $('attack-window');
  const titleEl = $('attack-window__title');
  const stateEl = $('attack-window__state');
  const infoEl = $('attack-window__info');
  if (!attackWindow) return;
  attackWindow.classList.add('visible');
  if (titleEl) titleEl.textContent = title;
  if (stateEl) stateEl.textContent = '0/0';
  if (infoEl) {
    infoEl.textContent = infoText;
    infoEl.style.color = 'var(--muted)';
  }
  setAttackProgress(0);
  updateAttackStats();
}

function setStatus(msg) {
  const el = document.getElementById('status');
  if (el) el.textContent = msg;
}

function updateBodyBlurState() {
  document.body.classList.toggle('dialog-open', dialogVisible || disclaimerVisible || beaconDialogVisible);
}

function closeDialog() {
  const backdrop = document.getElementById('dialog-backdrop');
  if (backdrop) {
    backdrop.style.display = 'none';
  }
  dialogVisible = false;
  updateBodyBlurState();
}

function renderList(items, mode) {
  const list = document.getElementById('list');
  if (!list) return;
  list.innerHTML = '';
  if (!items || items.length === 0) {
    const div = document.createElement('div');
    div.className = 'empty';
    div.textContent = 'Ничего не найдено.';
    list.appendChild(div);
    return;
  }
  items.forEach((item) => {
    const li = document.createElement('li');
    const left = document.createElement('div');
    left.className = 'name';
    left.textContent = item.name || '(без имени)';

    const right = document.createElement('div');
    right.className = 'meta';
    if (mode === 'wifi') {
      const bssidInfo = item.bssid ? `BSSID: ${item.bssid}` : '';
      right.textContent = `RSSI: ${item.rssi} dBm, ch ${item.channel}, ${item.sec}${bssidInfo ? `, ${bssidInfo}` : ''}`;
    } else if (mode === 'ble') {
      right.textContent = `RSSI: ${item.rssi} dBm, ${item.addr}`;
    } else {
      right.textContent = item.meta || '';
    }

    li.appendChild(left);
    li.appendChild(right);
    li.addEventListener('click', () => {
      if (mode === 'wifi') {
        openWifiDialog(item);
      } else if (mode === 'ble') {
        openBleDialog(item);
      }
    });
    list.appendChild(li);
  });
}

function showToast(message) {
  const toast = document.getElementById('toast');
  if (!toast) return;
  toast.textContent = message;
  toast.style.opacity = '1';
  clearTimeout(toast._hideTimer);
  toast._hideTimer = setTimeout(() => {
    toast.style.opacity = '0';
  }, 2000);
}

function showDisclaimer() {
  if (!disclaimerBackdrop) {
    disclaimerBackdrop = document.getElementById('disclaimer-backdrop');
  }
  if (!disclaimerBackdrop.classList.contains('visible')) {
    disclaimerBackdrop.classList.add('visible');
    disclaimerVisible = true;
    updateBodyBlurState();
  }
}

function hideDisclaimer() {
  if (disclaimerBackdrop && disclaimerBackdrop.classList.contains('visible')) {
    disclaimerBackdrop.classList.remove('visible');
    disclaimerVisible = false;
    updateBodyBlurState();
  }
}

function acceptDisclaimer() {
  disclaimerAccepted = true;
  hideDisclaimer();
  toggleButtons(true);
  showToast('Спасибо. Вы можете продолжить.');
}

function initDisclaimer() {
  disclaimerBackdrop = document.getElementById('disclaimer-backdrop');
  disclaimerAcceptButton = document.getElementById('disclaimer-accept');
  if (disclaimerAcceptButton) {
    disclaimerAcceptButton.addEventListener('click', acceptDisclaimer);
  }
  showDisclaimer();
}

function toggleButtons(enabled) {
  document.querySelectorAll('.buttons button').forEach((btn) => {
    btn.disabled = !enabled;
    btn.style.opacity = enabled ? '1' : '0.6';
  });
}

function ensureBeaconDialog() {
  if (beaconDialogBackdrop) return;
  beaconDialogBackdrop = document.getElementById('beacon-dialog-backdrop');
  beaconLogEl = document.getElementById('beacon-log');
  beaconStateLabel = document.getElementById('beacon-state');
  beaconSentLabel = document.getElementById('beacon-sent');
  beaconTargetLabel = document.getElementById('beacon-target');
  beaconDroppedLabel = document.getElementById('beacon-dropped');
  beaconErrorLabel = document.getElementById('beacon-error');
}

function appendBeaconLog(type, message) {
  ensureBeaconDialog();
  if (!beaconLogEl) return;
  const row = document.createElement('div');
  row.className = 'beacon-log__item';
  const time = document.createElement('div');
  time.className = 'beacon-log__time';
  time.textContent = new Date().toLocaleTimeString();
  const msg = document.createElement('div');
  msg.className = 'beacon-log__msg log-' + type;
  msg.textContent = message;
  row.appendChild(time);
  row.appendChild(msg);
  beaconLogEl.appendChild(row);
  beaconLogEl.scrollTop = beaconLogEl.scrollHeight;
}

function startBeaconStatusPolling() {
  stopBeaconStatusPolling();
  refreshBeaconStatus();
  beaconStatusTimer = setInterval(refreshBeaconStatus, 1500);
}

function stopBeaconStatusPolling() {
  if (beaconStatusTimer) {
    clearInterval(beaconStatusTimer);
    beaconStatusTimer = null;
  }
  beaconStatusFailures = 0;
}

async function refreshBeaconStatus() {
  try {
    const res = await fetch('/beacon_flood/status');
    if (!res.ok) throw new Error('HTTP ' + res.status);
    const data = await res.json();
    updateBeaconStats(data);
    beaconStatusFailures = 0;
    if (beaconErrorLabel) {
      beaconErrorLabel.style.display = 'none';
    }
  } catch (e) {
    const message = 'Status fail: ' + e.message;
    appendBeaconLog('warn', message);
    beaconStatusFailures++;
    if (beaconErrorLabel) {
      beaconErrorLabel.textContent = message + ' (retrying)';
      beaconErrorLabel.style.display = 'block';
    }
    if (beaconStatusFailures % 5 === 0) {
      appendBeaconLog('info', 'Polling still retrying…');
    }
  }
}

function updateBeaconStats(data) {
  ensureBeaconDialog();
  if (!beaconStateLabel) return;
  beaconStateLabel.textContent = data?.running ? 'running' : 'idle';
  if (beaconSentLabel) beaconSentLabel.textContent = data?.sent ?? 0;
  if (beaconTargetLabel) beaconTargetLabel.textContent = data?.target ?? 0;
  if (beaconDroppedLabel) beaconDroppedLabel.textContent = data?.dropped ?? 0;
  if (beaconErrorLabel) {
    const err = data?.error || '';
    beaconErrorLabel.textContent = err;
    beaconErrorLabel.style.display = err ? 'block' : 'none';
  }
}

function openBeaconDialog() {
  if (!ensureDisclaimer()) return;
  ensureBeaconDialog();
  if (!beaconDialogBackdrop) return;
  hideDisclaimer();
  beaconDialogBackdrop.classList.add('visible');
  beaconDialogBackdrop.setAttribute('aria-hidden', 'false');
  beaconDialogVisible = true;
  appendBeaconLog('info', 'Beacon flood console открыт');
  startBeaconStatusPolling();
  updateBodyBlurState();
}

function closeBeaconDialog() {
  if (!beaconDialogBackdrop) return;
  beaconDialogBackdrop.classList.remove('visible');
  beaconDialogBackdrop.setAttribute('aria-hidden', 'true');
  beaconDialogVisible = false;
  stopBeaconStatusPolling();
  updateBodyBlurState();
}

async function startBeaconFlood() {
  ensureBeaconDialog();
  const ssidInput = document.getElementById('beacon-ssid');
  const countInput = document.getElementById('beacon-count');
  const prefixInput = document.getElementById('beacon-prefix');
  let ssid = (ssidInput?.value || '').trim();
  if (!ssid) ssid = 'Test_wifi';
  let count = parseInt(countInput?.value || '50', 10);
  if (Number.isNaN(count)) count = 50;
  count = Math.max(1, Math.min(200, count));
  if (countInput) countInput.value = count;
  const prefixFlag = prefixInput.checked ? '1' : '0';
  const params = new URLSearchParams({ ssid, count: String(count), prefix: prefixFlag });
  showLoader();
  try {
    const res = await fetch('/beacon_flood/start?' + params.toString(), {
      method: 'POST'
    });
    if (!res.ok) throw new Error('HTTP ' + res.status);
    const data = await res.json();
    appendBeaconLog('success', `Запущен flood для "${ssid}" x${count}`);
    updateBeaconStats(data);
    startBeaconStatusPolling();
  } catch (e) {
    appendBeaconLog('error', 'Start fail: ' + e.message);
  } finally {
    hideLoader();
  }
}

async function stopBeaconFlood() {
  try {
    const res = await fetch('/beacon_flood/stop', { method: 'POST' });
    if (!res.ok) throw new Error('HTTP ' + res.status);
    const data = await res.json();
    appendBeaconLog('info', 'Flood stopped');
    updateBeaconStats(data);
  } catch (e) {
    appendBeaconLog('error', 'Stop fail: ' + e.message);
  } finally {
    stopBeaconStatusPolling();
  }
}

function ensureDisclaimer() {
  if (disclaimerAccepted) {
    return true;
  }
  showDisclaimer();
  showToast('Примите условия и несите ответственность за действия.');
  return false;
}

function openDialog(title, text, buttons, customContent) {
  const backdrop = document.getElementById('dialog-backdrop');
  const titleEl = document.getElementById('dialog-title');
  const textEl = document.getElementById('dialog-text');
  const actionsEl = document.getElementById('dialog-actions');

  titleEl.textContent = title;
  textEl.innerHTML = text;
  if (customContent) {
    textEl.innerHTML += customContent;
  }
  actionsEl.innerHTML = '';

  buttons.forEach((btn) => {
    const b = document.createElement('button');
    b.textContent = btn.label;
    b.className = btn.primary ? 'dialog-btn primary' : btn.danger ? 'dialog-btn danger' : 'dialog-btn';
    b.onclick = () => {
      if (btn.onClick) btn.onClick();
      if (!btn.keepOpen) closeDialog();
    };
    actionsEl.appendChild(b);
  });

  const cancelBtn = document.createElement('button');
  cancelBtn.textContent = 'Отмена';
  cancelBtn.className = 'dialog-btn cancel';
  cancelBtn.onclick = () => {
    closeDialog();
  };
  actionsEl.appendChild(cancelBtn);

  backdrop.style.display = 'flex';
  dialogVisible = true;
  updateBodyBlurState();
}

function openWifiDialog(item) {
  if (!ensureDisclaimer()) return;
  selectedWifiItem = item;
  const ssid = item.name || '(без имени)';
  openDialog(
    'Wi‑Fi сеть',
    `Сеть: <strong>${ssid}</strong><br><small style="color:#9ca3af;">Выберите метод тестирования:</small>`,
    [
      { label: 'Brute', primary: true, onClick: () => openBruteDialog(item), keepOpen: true }
    ]
  );
}

function openBruteDialog(item) {
  if (!ensureDisclaimer()) return;
  selectedWifiItem = item;
  const ssid = item.name || '(без имени)';
  const secDefault = item.sec || 'secured';
  const html = `
    <div class="brute-grid">
      <div class="brute-field">
        <label for="wifi-auto-count">Количество паролей</label>
        <input type="number" id="wifi-auto-count" min="${WIFI_AUTO_MIN}" max="${WIFI_AUTO_MAX}" value="${WIFI_AUTO_DEFAULT}">
      </div>
      <div class="brute-field">
        <label for="wifi-auto-sec">Тип сети</label>
        <input type="text" id="wifi-auto-sec" value="${secDefault}" placeholder="secured">
      </div>
      <div class="brute-field">
        <label for="brute-file-input">Словарь (.txt)</label>
        <input type="file" id="brute-file-input" accept=".txt,.lst,.log">
      </div>
    </div>
    <p class="console-hint">Auto генерирует случайные пароли, словарь позволяет загрузить собственный список.</p>
  `;
  openDialog(
    `Wi‑Fi :: ${ssid}`,
    'Выберите метод тестирования для этой сети.',
    [
      { label: 'Auto brute', primary: true, onClick: startWifiAuto },
      { label: 'Dictionary', onClick: startWifiDictionary, keepOpen: true }
    ],
    html
  );
}

function openBleDialog(item) {
  const name = item.name || '(без имени)';
  openDialog(
    'BLE устройство',
    `Устройство: <strong>${name}</strong><br>Адрес: <code>${item.addr}</code><br><small style="color:#9ca3af;">Выберите метод атаки:</small>`,
    [
      { label: 'Basic Stress', primary: true, onClick: () => startBleStress(item), keepOpen: false },
      { label: 'Aggressive Stress', danger: true, onClick: () => startBleAggressive(item), keepOpen: false }
    ]
  );
}

function ensureHidPanelElements() {
  if (hidPanelEl) return;
  hidPanelEl = document.getElementById('hid-panel');
  hidStatusLabel = document.getElementById('hid-status');
  hidClientLabel = document.getElementById('hid-client-count');
  hidLogEl = document.getElementById('hid-log');
}

function showHidPanel(running) {
  ensureHidPanelElements();
  if (!hidPanelEl) return;
  hidPanelEl.classList.toggle('hidden', !running);
  hidPanelVisible = running;
  if (!running) hidClientListCache = [];
}

function renderHidLog(clients) {
  if (!hidLogEl) hidLogEl = document.getElementById('hid-log');
  if (!hidLogEl) return;
  if (!clients || clients.length === 0) {
    hidLogEl.innerHTML = '<div class="hid-log__entry">Нет подключений</div>';
    return;
  }
  const sorted = [...clients]
    .sort((a, b) => (b.connectedAt || 0) - (a.connectedAt || 0))
    .slice(0, 8);
  hidLogEl.innerHTML = sorted
    .map((client) => {
      const addr = client.addr || '(?)';
      const connected = formatHidTimestamp(client.connectedAt);
      const disconnected = client.connected ? '—' : formatHidTimestamp(client.disconnectedAt);
      return `
        <div class="hid-log__entry">
          <div class="hid-log__addr">${addr}</div>
          <div class="hid-log__meta">conn: ${connected} · disc: ${disconnected}</div>
        </div>`;
    })
    .join('');
}

function renderHidClientList(clients) {
  hidClientListCache = Array.isArray(clients) ? clients : [];
  const list = document.getElementById('list');
  if (!list) return;
  if (!hidClientListCache.length) {
    if (currentMode === 'hid') {
      const empty = document.createElement('div');
      empty.className = 'empty';
      empty.textContent = 'HID: нет подключённых клиентов.';
      list.innerHTML = '';
      list.appendChild(empty);
      setStatus('HID: ожидание клиентов…');
    }
    return;
  }
  if (currentMode !== 'hid') return;
  list.innerHTML = '';
  hidClientListCache.forEach((client) => {
    const li = document.createElement('li');
    const left = document.createElement('div');
    left.className = 'name';
    left.textContent = client.addr || '(неизвестный)';
    const right = document.createElement('div');
    right.className = 'meta';
    const status = client.connected ? 'online' : 'offline';
    const connectedAt = client.connectedAt ? new Date(client.connectedAt).toLocaleTimeString() : '';
    const handle = client.handle != null ? `handle ${client.handle}` : '';
    right.textContent = [status, handle, connectedAt].filter(Boolean).join(' · ');
    li.appendChild(left);
    li.appendChild(right);
    list.appendChild(li);
  });
  setStatus(`HID: клиентов ${hidClientListCache.length}`);
  renderHidLog(hidClientListCache);
}

function formatHidTimestamp(ms) {
  if (!Number.isFinite(ms) || ms <= 0) return '—';
  const seconds = Math.floor(ms / 1000);
  if (seconds < 60) return `${seconds}s`;
  const minutes = Math.floor(seconds / 60);
  if (minutes < 60) return `${minutes}m ${seconds % 60}s`;
  const hours = Math.floor(minutes / 60);
  return `${hours}h ${minutes % 60}m`;
}

async function refreshHidClients() {
  try {
    const res = await fetch('/hid/clients');
    if (!res.ok) throw new Error('HTTP ' + res.status);
    const data = await res.json();
    const running = data?.running ?? false;
    showHidPanel(running);
    if (hidStatusLabel) hidStatusLabel.textContent = running ? 'Принимаются клиенты' : 'HID остановлен';
    const clientList = Array.isArray(data?.clients) ? data.clients : [];
    if (hidClientLabel) hidClientLabel.textContent = `Клиенты: ${clientList.length}`;
    renderHidClientList(clientList);
  } catch (err) {
    console.error(err);
    showToast('Не удалось получить статус HID');
  }
}

function startHidPolling() {
  stopHidPolling();
  refreshHidClients();
  hidPollingTimer = setInterval(refreshHidClients, 3000);
}

function stopHidPolling() {
  if (hidPollingTimer) {
    clearInterval(hidPollingTimer);
    hidPollingTimer = null;
  }
}

async function sendHidCommand(action, params = {}) {
  if (!hidPanelVisible) return;
  params.action = action;
  const qs = new URLSearchParams(params);
  const res = await fetch('/hid/action?' + qs.toString());
  if (!res.ok) throw new Error('HTTP ' + res.status);
  return res.json();
}

function openHidDialog() {
  if (!ensureDisclaimer()) return;
  const html = `
    <div class="hid-field">
      <label for="hid-device-name">Имя HID</label>
      <input type="text" id="hid-device-name" placeholder="XENOVOID Keyboard" maxlength="24">
    </div>
    <p class="console-hint">HID начнёт рекламироваться параллельно SoftAP. Клиенты будут отображаться ниже.</p>
  `;
  openDialog(
    'Создать HID',
    'Введите название HID-устройства и нажмите Запустить.',
    [{ label: 'Запустить', primary: true, onClick: startHid }],
    html
  );
  setTimeout(() => {
    const field = $('hid-device-name');
    if (field) field.focus();
  }, 50);
}

async function startHid() {
  const name = $('hid-device-name')?.value.trim() || 'XENOVOID HID';
  try {
    const res = await fetch('/hid/start?name=' + encodeURIComponent(name));
    if (!res.ok) throw new Error('HTTP ' + res.status);
    await res.json();
    showToast('HID запущен');
    showHidClientsView(true);
  } catch (err) {
    console.error(err);
    showToast('Не удалось запустить HID');
  }
}

async function stopHid() {
  try {
    const res = await fetch('/hid/stop');
    if (!res.ok) throw new Error('HTTP ' + res.status);
    await res.json();
    showToast('HID остановлен');
    stopHidPolling();
    showHidPanel(false);
    if (currentMode === 'hid') {
      renderHidClientList([]);
      setStatus('HID остановлен');
    }
  } catch (err) {
    console.error(err);
    showToast('Не удалось остановить HID');
  }
}

function openHidTextDialog() {
  const html = `
    <div class="hid-field">
      <label for="hid-text-value">Сообщение</label>
      <textarea id="hid-text-value" rows="3" maxlength="128" placeholder="Привет, world"></textarea>
    </div>
  `;
  openDialog(
    'Отправка текста',
    'Введите строку, которая будет отправлена как клавиатура.',
    [
      {
        label: 'Отправить',
        primary: true,
        onClick: async () => {
          const value = $('hid-text-value')?.value.trim();
          if (!value) {
            showToast('Введите текст');
            return;
          }
          try {
            await sendHidCommand('text', { text: value });
            showToast('Текст отправлен');
          } catch (err) {
            console.error(err);
            showToast('Ошибка отправки текста');
          }
        }
      }
    ],
    html
  );
}

function openHidMediaDialog() {
  const buttons = [
    { label: 'Play/Pause', cmd: 'playpause' },
    { label: 'Next', cmd: 'next' },
    { label: 'Prev', cmd: 'prev' },
    { label: 'Volume +', cmd: 'volume_up' },
    { label: 'Volume -', cmd: 'volume_down' },
    { label: 'Mute', cmd: 'mute' }
  ];
  const html = `<div class="hid-dialog-grid">${buttons
    .map((btn) => `<button type="button" onclick="sendHidMedia('${btn.cmd}')">${btn.label}</button>`)
    .join('')}</div>`;
  openDialog('Медиа управление', 'Нажмите кнопку для отправки медиа-команды.', [], html);
}

async function sendHidMedia(command) {
  try {
    await sendHidCommand('media', { command });
    showToast('Команда ' + command + ' отправлена');
  } catch (err) {
    console.error(err);
    showToast('Ошибка медиа-команды');
  }
}

function openHidMouseDialog() {
  const html = `
    <div class="hid-field">
      <label>Перемещение курсора</label>
      <div class="hid-dialog-grid">
        <input type="number" id="hid-mouse-dx" placeholder="Δx" value="0">
        <input type="number" id="hid-mouse-dy" placeholder="Δy" value="0">
      </div>
    </div>
    <div class="hid-dialog-grid">
      <button type="button" onclick="triggerHidMouse(1)">LeftClick</button>
      <button type="button" onclick="triggerHidMouse(2)">RightClick</button>
    </div>
  `;
  openDialog('Мышь', 'Введите смещение (±127) и выберите клик для отправки.', [
    {
      label: 'Применить',
      primary: true,
      onClick: async () => {
        const dx = parseInt($('hid-mouse-dx')?.value || '0', 10);
        const dy = parseInt($('hid-mouse-dy')?.value || '0', 10);
        try {
          await sendHidCommand('mouse', { dx, dy });
          showToast('Мышь перемещена');
        } catch (err) {
          console.error(err);
          showToast('Ошибка движения мыши');
        }
      }
    }
  ], html);
}

function triggerHidMouse(buttonMask) {
  const dx = parseInt($('hid-mouse-dx')?.value || '0', 10);
  const dy = parseInt($('hid-mouse-dy')?.value || '0', 10);
  sendHidCommand('mouse', { dx, dy, buttons: buttonMask }).catch((err) => {
    console.error(err);
    showToast('Ошибка кнопки мыши');
  });
}

function openHidSpamDialog() {
  const html = `
    <div class="hid-field">
      <label for="hid-spam-value">Комбинация</label>
      <input type="text" id="hid-spam-value" placeholder="CTRL+A" maxlength="32">
    </div>
    <div class="hid-dialog-grid">
      <input type="number" id="hid-spam-count" placeholder="Повторов" value="5">
      <input type="number" id="hid-spam-interval" placeholder="Интервал ms" value="120">
    </div>
  `;
  openDialog('Спам клавишами', 'Введите комбинацию и интервал.', [
    {
      label: 'Старт',
      primary: true,
      onClick: async () => {
        const combo = $('hid-spam-value')?.value.trim();
        const count = parseInt($('hid-spam-count')?.value || '5', 10);
        const interval = parseInt($('hid-spam-interval')?.value || '120', 10);
        if (!combo) {
          showToast('Введите комбинацию');
          return;
        }
        try {
          await sendHidCommand('spam', { combo, count, interval });
          showToast('Спам запущен');
        } catch (err) {
          console.error(err);
          showToast('Ошибка спама');
        }
      }
    }
  ], html);
}

function openHidAutoDialog() {
  const presets = [
    { label: 'Приветствие', value: 'Привет, как дела?' },
    { label: 'Тестовая строка', value: 'Lorem ipsum dolor sit amet' },
    { label: 'Случайные символы', value: 'q1w2e3r4t5y6u7i8o9p0' }
  ];
  const html = `<div class="hid-dialog-grid">${presets
    .map((p) => `<button type="button" onclick="sendHidAutoPreset('${encodeURIComponent(p.value)}')">${p.label}</button>`)
    .join('')}</div>`;
  openDialog('Автозаполнение', 'Выберите шаблон для вставки.', [], html);
}

function sendHidAutoPreset(text) {
  sendHidCommand('text', { text: decodeURIComponent(text) })
    .then(() => showToast('Шаблон отправлен'))
    .catch((err) => {
      console.error(err);
      showToast('Ошибка автозаполнения');
    });
}

function triggerHidRandomMovement() {
  sendHidCommand('random')
    ?.then(() => showToast('Случайное движение отправлено'))
    .catch((err) => {
      console.error(err);
      showToast('Ошибка случайного движения');
    });
}

async function startWifiAuto() {
  if (!ensureDisclaimer()) return;
  if (!selectedWifiItem) {
    showToast('Сначала выберите сеть');
    return;
  }

  const ssid = selectedWifiItem.name || '(без имени)';
  let count = parseInt($('wifi-auto-count')?.value || WIFI_AUTO_DEFAULT, 10);
  if (!Number.isFinite(count)) count = WIFI_AUTO_DEFAULT;
  count = Math.max(WIFI_AUTO_MIN, Math.min(WIFI_AUTO_MAX, count));
  const secField = $('wifi-auto-sec');
  const sec = secField?.value?.trim() || selectedWifiItem.sec || 'secured';
  const params = new URLSearchParams({ ssid, sec, count: String(count) });

  prepareAttackWindow(`Wi-Fi: ${ssid}`, 'Автогенерация паролей…');
  showLoader();

  try {
    const res = await fetch('/wifi_auto', {
      method: 'POST',
      headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
      body: params.toString()
    });
    if (!res.ok) throw new Error('HTTP ' + res.status);
    const data = await res.json();
    if (data.status === 'started') {
      showToast('Авто-брут запущен');
      startWifiTestPolling();
    } else {
      throw new Error(data.message || 'auto start fail');
    }
  } catch (err) {
    console.error(err);
    showToast('Ошибка автогенерации');
    $('attack-window')?.classList.remove('visible');
  } finally {
    hideLoader();
  }
}

async function startWifiDictionary() {
  if (!ensureDisclaimer()) return;
  if (!selectedWifiItem) {
    showToast('Сначала выберите сеть');
    return;
  }
  const fileInput = $('brute-file-input');
  if (!fileInput || !fileInput.files[0]) {
    showToast('Выберите файл с паролями');
    return;
  }

  const file = fileInput.files[0];
  const formData = new FormData();
  formData.append('file', file);
  formData.append('ssid', selectedWifiItem.name);

  closeDialog();
  prepareAttackWindow(`Wi-Fi: ${selectedWifiItem.name}`, 'Загрузка паролей...');

  try {
    const url = `/wifi_test?ssid=${encodeURIComponent(selectedWifiItem.name)}`;
    const res = await fetch(url, {
      method: 'POST',
      body: formData
    });
    if (!res.ok) throw new Error('HTTP ' + res.status);
    const data = await res.json();
    if (data.status === 'started') {
      showToast('Тест начат');
      startWifiTestPolling();
    } else {
      showToast(data.message || 'Ошибка запуска');
      $('attack-window')?.classList.remove('visible');
    }
  } catch (err) {
    console.error(err);
    showToast('Ошибка при загрузке');
    $('attack-window')?.classList.remove('visible');
  }
}

function startWifiTestPolling() {
  if (wifiTestInterval) clearInterval(wifiTestInterval);

  wifiTestInterval = setInterval(async () => {
    try {
      const res = await fetch('/wifi_status');
      if (!res.ok) throw new Error('HTTP ' + res.status);
      const data = await res.json();

      const stateEl = $('attack-window__state');
      const infoEl = $('attack-window__info');
      const attackWindow = $('attack-window');

      if (data.running) {
        const ratio = data.total > 0 ? (data.tested / data.total) * 100 : 0;
        if (stateEl) stateEl.textContent = `${data.tested}/${data.total}`;
        if (infoEl) infoEl.textContent = `Тест: ${data.current_password || '—'}`;
        setAttackProgress(Number.isFinite(ratio) ? ratio : 0);
        updateAttackStats({
          current: data.current_password || '—',
          eta: formatDuration(data.eta_ms),
          rate: formatRate(data.rate_pps),
          elapsed: formatDuration(data.elapsed_ms)
        });
      } else {
        clearInterval(wifiTestInterval);
        wifiTestInterval = null;

        if (infoEl) {
          if (data.valid_password) {
            infoEl.textContent = `✓ Найден: ${data.valid_password}`;
            infoEl.style.color = 'var(--accent)';
            showToast(`Валидный пароль: ${data.valid_password}`);
          } else {
            infoEl.textContent = 'Тест завершён. Пароль не найден.';
            infoEl.style.color = 'rgb(252, 129, 129)';
            showToast('Пароль не найден');
          }
        }
        setAttackProgress(100);
        updateAttackStats({
          current: data.valid_password || '—',
          eta: '—',
          rate: formatRate(data.rate_pps),
          elapsed: formatDuration(data.elapsed_ms)
        });

        setTimeout(() => {
          attackWindow?.classList.remove('visible');
          if (infoEl) infoEl.style.color = 'var(--muted)';
        }, 5000);
      }
    } catch (err) {
      console.error(err);
      clearInterval(wifiTestInterval);
      wifiTestInterval = null;
    }
  }, 500);
}

function stopWifiTest() {
  fetch('/wifi_stop').then(() => {
    if (wifiTestInterval) {
      clearInterval(wifiTestInterval);
      wifiTestInterval = null;
    }
    showToast('Тест остановлен');
    $('attack-window')?.classList.remove('visible');
  });
}

async function startBleStress(item) {
  const attackWindow = $('attack-window');
  const titleEl = $('attack-window__title');
  const stateEl = $('attack-window__state');
  const infoEl = $('attack-window__info');
  const name = item.name || '(без имени)';

  setStatus(`Старт стресса для ${name}…`);
  if (titleEl) titleEl.textContent = `BLE: ${name}`;
  if (stateEl) stateEl.textContent = '0/8';
  if (infoEl) infoEl.textContent = 'Выполнение...';
  attackWindow?.classList.add('visible');

  try {
    const res = await fetch(`/stress_ble?addr=${encodeURIComponent(item.addr)}`);
    if (!res.ok) throw new Error('HTTP ' + res.status);
    const data = await res.json();
    const message = data.status === 'ok' ? `Результат: ${data.cycles} циклов` : `Не удалось: ${data.cycles} циклов`;
    showToast(message);
    setStatus(message);
    if (stateEl) stateEl.textContent = `${data.cycles}/8`;
    if (infoEl) infoEl.textContent = data.status === 'ok' ? 'Выполнено' : 'Прервано';
    setTimeout(() => attackWindow?.classList.remove('visible'), 3000);
  } catch (err) {
    console.error(err);
    showToast('Ошибка при стрессе');
    setStatus('Ошибка: ' + err.message);
    if (stateEl) stateEl.textContent = 'Ошибка';
    if (infoEl) infoEl.textContent = 'Ошибка выполнения';
  }
}

async function startBleAggressive(item) {
  if (!ensureDisclaimer()) return;

  const attackWindow = $('attack-window');
  const titleEl = $('attack-window__title');
  const stateEl = $('attack-window__state');
  const infoEl = $('attack-window__info');
  setAttackProgress(0);
  updateAttackStats({ current: '—', eta: '—', rate: '—', elapsed: '—' });
  const name = item.name || '(без имени)';

  setStatus(`Агрессивный стресс для ${name}…`);
  if (titleEl) titleEl.textContent = `BLE Aggressive: ${name}`;
  if (stateEl) stateEl.textContent = '0/50';
  if (infoEl) infoEl.textContent = 'Запуск агрессивной атаки...';
  attackWindow?.classList.add('visible');

  try {
    const res = await fetch(`/stress_ble_aggressive?addr=${encodeURIComponent(item.addr)}`);
    if (!res.ok) throw new Error('HTTP ' + res.status);
    const data = await res.json();
    const message =
      data.success_cycles > 0
        ? `Успешно: ${data.success_cycles}/${data.total_attempts} циклов (${data.success_rate}%)`
        : `Не удалось: ${data.total_attempts} попыток`;
    showToast(message);
    setStatus(message);
    if (stateEl) stateEl.textContent = `${data.success_cycles}/${data.total_attempts}`;
    if (infoEl) infoEl.textContent = `Успех: ${data.success_rate}% | Время: ${data.duration_ms}ms`;
    setAttackProgress(Math.min(100, Math.max(0, data.success_rate || 0)));
    updateAttackStats({
      current: `${data.success_cycles} / ${data.total_attempts}`,
      eta: '—',
      rate: `${data.success_rate}%`,
      elapsed: `${data.duration_ms} ms`
    });
    setTimeout(() => attackWindow?.classList.remove('visible'), 5000);
  } catch (err) {
    console.error(err);
    showToast('Ошибка при агрессивном стрессе');
    setStatus('Ошибка: ' + err.message);
    if (stateEl) stateEl.textContent = 'Ошибка';
    if (infoEl) infoEl.textContent = 'Ошибка выполнения';
  }
}

async function doScan(endpoint, mode) {
  currentMode = mode;
  setStatus('Сканирование…');
  showLoader();
  try {
    const res = await fetch(endpoint);
    if (!res.ok) throw new Error('HTTP ' + res.status);
    const data = await res.json();
    renderList(data, mode);
    setStatus(`Найдено: ${data.length}`);
    showToast('Обновление списка ' + (mode === 'wifi' ? 'Wi‑Fi' : 'Bluetooth'));
  } catch (e) {
    console.error(e);
    setStatus('Ошибка: ' + e.message);
  } finally {
    hideLoader();
  }
}

function scanWifi() {
  if (!ensureDisclaimer()) return;
  doScan('/scan_wifi', 'wifi');
}

function scanBle() {
  if (!ensureDisclaimer()) return;
  doScan('/scan_ble', 'ble');
}

function showHidClientsView(forceStart = false) {
  if (!ensureDisclaimer()) return;
  currentMode = 'hid';
  if (forceStart) {
    startHidPolling();
  } else if (!hidPollingTimer) {
    refreshHidClients();
    hidPollingTimer = setInterval(refreshHidClients, 3000);
  }
  setStatus('HID: загрузка клиентов…');
  renderHidClientList(hidClientListCache);
}

async function updateSystemStats() {
  try {
    const res = await fetch('/system_stats');
    if (!res.ok) return;
    const data = await res.json();
    const statsEl = $('system-stats');
    if (statsEl) {
      statsEl.textContent = `RAM: ${data.ram_percent || 0}% CPU: ${data.cpu_percent || 0}% T: ${data.temp ? data.temp.toFixed(0) : '--'}°C`;
    }
  } catch (e) {
    console.error('Failed to fetch system stats:', e);
  }
}

document.addEventListener('DOMContentLoaded', () => {
  initDisclaimer();
  toggleButtons(false);
  const stopBtn = $('attack-window__stop');
  if (stopBtn) {
    stopBtn.onclick = () => {
      if (wifiTestInterval) {
        stopWifiTest();
      } else {
        $('attack-window')?.classList.remove('visible');
      }
    };
  }

  // Обновление системной статистики каждые 2 секунды
  updateSystemStats();
  setInterval(updateSystemStats, 2000);

  setInterval(() => {
    if (!currentMode) return;
    const att = $('attack-window');
    if (att && att.classList.contains('visible')) return;
    if (currentMode === 'wifi') {
      doScan('/scan_wifi', 'wifi');
    } else if (currentMode === 'ble') {
      doScan('/scan_ble', 'ble');
    }
  }, 5000);
});
)rawliteral"

