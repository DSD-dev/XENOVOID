#ifndef STYLE_CSS_H
#define STYLE_CSS_H

const char STYLE_CSS[] PROGMEM = R"rawliteral(
:root {
  color-scheme: dark;
  --bg: #020409;
  --panel: #050d12;
  --panel-bright: #0a1b24;
  --accent: #5ef3b5;
  --accent-2: #4cc1ff;
  --text: #d6ffe2;
  --muted: #5c8472;
  --warning: #f9b44d;
  --danger: #ff6b6b;
  font-family: "IBM Plex Mono", "Fira Code", ui-monospace, SFMono-Regular, Menlo, Consolas, monospace;
}
* {
  box-sizing: border-box;
}
body {
  margin: 0;
  min-height: 100vh;
  background: radial-gradient(circle at top, rgba(6,48,38,0.45), transparent 65%), var(--bg);
  color: var(--text);
  display: flex;
  align-items: center;
  justify-content: center;
  padding: 24px;
  position: relative;
  overflow-x: hidden;
}
body::before {
  content: '';
  position: fixed;
  inset: -150%;
  background: repeating-linear-gradient(0deg, rgba(94,243,181,0.035) 0px, rgba(94,243,181,0.02) 2px, transparent 3px);
  animation: scan 14s linear infinite;
  opacity: 0.25;
  pointer-events: none;
}
body::after {
  content: '';
  position: fixed;
  inset: 0;
  background-image: radial-gradient(circle at 10% 20%, rgba(76,193,255,0.15), transparent 45%), radial-gradient(circle at 80% 10%, rgba(94,243,181,0.15), transparent 40%);
  opacity: 0.45;
  filter: blur(120px);
  pointer-events: none;
}
.blur-target {
  transition: filter 0.35s ease, opacity 0.35s ease;
}
body.dialog-open .blur-target {
  filter: blur(8px) saturate(0.75);
  opacity: 0.35;
}
.container {
  width: min(960px, 100%);
  z-index: 1;
}
.terminal-frame {
  background: linear-gradient(135deg, var(--panel), #030608);
  border: 1px solid rgba(94,243,181,0.18);
  border-radius: 24px;
  box-shadow: 0 30px 70px rgba(0,0,0,0.75), inset 0 0 30px rgba(76,193,255,0.08);
  overflow: hidden;
  position: relative;
}
.terminal-frame::before {
  content: '';
  position: absolute;
  inset: 0;
  background: linear-gradient(120deg, rgba(76,193,255,0.08), transparent 55%);
  opacity: 0.6;
  pointer-events: none;
}
.terminal-bar {
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding: 0.65rem 1.2rem;
  background: rgba(3,10,12,0.9);
  border-bottom: 1px solid rgba(94,243,181,0.15);
  font-size: 0.85rem;
  letter-spacing: 0.05em;
  text-transform: uppercase;
  color: var(--muted);
  flex-wrap: wrap;
  gap: 0.5rem;
}
.terminal-title {
  white-space: nowrap;
  overflow: hidden;
  text-overflow: ellipsis;
  flex: 1 1 auto;
  min-width: 0;
}
.terminal-clock {
  white-space: nowrap;
  font-size: 0.75rem;
  flex-shrink: 0;
}
.terminal-bar__dots {
  display: flex;
  gap: 0.4rem;
}
.terminal-bar__dot {
  width: 12px;
  height: 12px;
  border-radius: 50%;
  filter: drop-shadow(0 0 6px rgba(94,243,181,0.6));
}
.terminal-bar__dot.red { background: #ff5f56; }
.terminal-bar__dot.yellow { background: #ffbd2e; }
.terminal-bar__dot.green { background: #27c93f; }
.hero {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(260px, 1fr));
  gap: 28px;
  padding: 32px 32px 16px;
}
.hero--compact {
  padding: 24px 32px 8px;
}
.hero--compact .hero-meta {
  gap: 0.4rem;
}
.prompt-line {
  font-size: 0.85rem;
  color: var(--muted);
  letter-spacing: 0.05em;
}
.prompt-line .prompt-user { color: var(--accent); }
.prompt-line .prompt-path { color: var(--accent-2); margin-left: 0.15rem; }
.prompt-line .prompt-caret { margin: 0 0.35rem; color: var(--warning); animation: blink 1.2s steps(2) infinite; }
.hero h1 {
  font-size: clamp(1.4rem, 2vw, 1.9rem);
  margin: 0.45rem 0 0.35rem;
  letter-spacing: 0.08em;
}
.hero-logo-badge {
  display: inline-flex;
  align-items: center;
  gap: 0.6rem;
  border: 1px solid rgba(94,243,181,0.35);
  border-radius: 999px;
  padding: 0.35rem 0.8rem;
  margin-top: 1rem;
  background: rgba(4,15,14,0.8);
  text-transform: uppercase;
  font-size: 0.75rem;
  letter-spacing: 0.35em;
  color: var(--accent);
}
.hero-logo-badge img {
  width: 36px;
  height: 36px;
  object-fit: contain;
  filter: drop-shadow(0 0 6px rgba(94,243,181,0.5));
}
.subtitle {
  margin: 0;
  font-size: 0.9rem;
  color: var(--muted);
  line-height: 1.5;
}
.console-hint {
  margin: 0 32px;
  color: var(--muted);
  font-size: 0.8rem;
  letter-spacing: 0.05em;
  text-transform: uppercase;
}
.buttons {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(220px, 1fr));
  gap: 12px;
  padding: 20px 32px 8px;
}
.buttons button {
  border-radius: 14px;
  border: 1px solid rgba(94,243,181,0.25);
  background: rgba(4,12,12,0.9);
  color: var(--text);
  font-family: inherit;
  text-align: left;
  padding: 1rem 1.1rem;
  display: flex;
  flex-direction: column;
  gap: 0.2rem;
  cursor: pointer;
  transition: border-color 0.2s ease, transform 0.1s ease, box-shadow 0.2s ease;
  position: relative;
  overflow: hidden;
}
.buttons button::before {
  content: '';
  position: absolute;
  inset: 0;
  background: radial-gradient(circle at 10% 20%, rgba(94,243,181,0.15), transparent 45%);
  opacity: 0;
  transition: opacity 0.3s ease;
}
.buttons button:hover::before {
  opacity: 1;
}
.buttons button:hover {
  border-color: rgba(76,193,255,0.4);
  box-shadow: 0 0 20px rgba(94,243,181,0.25);
}
.buttons button:active {
  transform: scale(0.98);
}
.buttons button:disabled {
  opacity: 0.45;
  cursor: not-allowed;
  box-shadow: none;
}
.buttons button.primary {
  background: linear-gradient(135deg, rgba(5,26,21,0.95), rgba(5,12,18,0.95));
}
.buttons button.danger {
  border-color: rgba(255,107,107,0.4);
  background: linear-gradient(135deg, rgba(38,7,7,0.95), rgba(20,5,5,0.95));
}
.buttons button.danger:hover {
  border-color: rgba(255,159,159,0.6);
  box-shadow: 0 0 20px rgba(255,107,107,0.3);
}
.status-block {
  padding: 12px 32px 0;
}
.status-label {
  font-size: 0.75rem;
  text-transform: uppercase;
  letter-spacing: 0.3em;
  color: var(--muted);
  margin-bottom: 0.35rem;
}
.status {
  min-height: 1.4rem;
  font-size: 0.95rem;
  color: var(--accent);
  background: rgba(3,7,8,0.8);
  border: 1px solid rgba(94,243,181,0.2);
  border-radius: 12px;
  padding: 0.8rem 1rem;
  font-family: inherit;
  box-shadow: inset 0 0 20px rgba(0,0,0,0.5);
}
.list-shell {
  padding: 20px 32px 32px;
}
.list-header {
  display: flex;
  justify-content: space-between;
  font-size: 0.75rem;
  letter-spacing: 0.2em;
  text-transform: uppercase;
  color: var(--muted);
  margin-bottom: 0.5rem;
}
#list {
  list-style: none;
  padding: 0;
  margin: 0;
  border: 1px solid rgba(94,243,181,0.15);
  border-radius: 16px;
  overflow: hidden;
  background: rgba(4,10,12,0.9);
}
#list li {
  display: flex;
  justify-content: space-between;
  gap: 1rem;
  padding: 0.9rem 1rem;
  border-bottom: 1px solid rgba(94,243,181,0.08);
  cursor: pointer;
  transition: background 0.15s ease;
}
#list li:hover {
  background: rgba(94,243,181,0.08);
}
#list li:last-child {
  border-bottom: none;
}
.name {
  font-size: 0.95rem;
  color: var(--text);
}
.meta {
  font-size: 0.8rem;
  color: var(--muted);
  text-align: right;
}
.empty {
  padding: 1rem;
  color: var(--muted);
}
.attack-window {
  position: fixed;
  top: 50%;
  left: 50%;
  transform: translate(-50%, -50%) scale(0.95);
  width: min(520px, calc(100% - 40px));
  border-radius: 28px;
  border: 1px solid rgba(94,243,181,0.35);
  background: radial-gradient(circle at top, rgba(7,27,31,0.98), rgba(2,8,10,0.96));
  box-shadow: 0 35px 90px rgba(0,0,0,0.85);
  padding: 22px;
  z-index: 160;
  opacity: 0;
  pointer-events: none;
  transition: opacity 0.25s ease, transform 0.25s ease;
}
.attack-window.visible {
  opacity: 1;
  pointer-events: auto;
  transform: translate(-50%, -50%) scale(1);
}
.attack-window__status {
  display: flex;
  justify-content: space-between;
  font-size: 0.9rem;
  color: var(--text);
  margin-bottom: 12px;
}
.attack-window__body {
  display: flex;
  gap: 20px;
  align-items: center;
}
.attack-progress {
  position: relative;
  width: 160px;
  height: 160px;
}
.attack-circle {
  width: 160px;
  height: 160px;
}
.attack-circle__bg,
.attack-circle__meter {
  fill: none;
  stroke-width: 10;
  stroke-linecap: round;
}
.attack-circle__bg {
  stroke: rgba(94,243,181,0.15);
}
.attack-circle__meter {
  stroke: url(#attackProgressGradient);
  stroke-dasharray: 439.6;
  stroke-dashoffset: 439.6;
  transition: stroke-dashoffset 0.3s ease;
}
.attack-progress__value {
  position: absolute;
  top: 50%;
  left: 50%;
  transform: translate(-50%, -50%);
  font-size: 1.8rem;
  letter-spacing: 0.08em;
  color: var(--text);
}
.attack-stats {
  flex: 1;
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(140px, 1fr));
  gap: 12px;
}
.attack-stat {
  padding: 12px;
  border-radius: 16px;
  border: 1px solid rgba(94,243,181,0.2);
  background: rgba(0,0,0,0.35);
}
.attack-stat__label {
  display: block;
  font-size: 0.7rem;
  letter-spacing: 0.12em;
  text-transform: uppercase;
  color: rgba(255,255,255,0.55);
  margin-bottom: 4px;
}
.attack-stat__value {
  font-size: 0.95rem;
  color: var(--text);
}
.attack-window__actions {
  display: flex;
  justify-content: flex-end;
  margin-top: 18px;
}
.attack-window__stop {
  border-radius: 999px;
  border: 1px solid rgba(255,99,99,0.6);
  background: rgba(38,7,7,0.8);
  color: rgba(255,199,199,0.9);
  padding: 0.55rem 1.2rem;
  cursor: pointer;
  font-size: 0.85rem;
  letter-spacing: 0.05em;
  transition: transform 0.1s ease, border-color 0.2s ease;
}
.attack-window__stop:hover {
  border-color: rgba(255,159,159,0.9);
}
.attack-window__stop:active {
  transform: scale(0.97);
}
#toast {
  position: fixed;
  left: 50%;
  bottom: 18px;
  transform: translateX(-50%);
  background: rgba(3,8,10,0.95);
  border: 1px solid rgba(94,243,181,0.3);
  color: var(--text);
  padding: 10px 18px;
  border-radius: 999px;
  font-size: 0.8rem;
  opacity: 0;
  pointer-events: none;
  transition: opacity 0.25s ease;
  z-index: 50;
}
#dialog-backdrop {
  position: fixed;
  inset: 0;
  background: rgba(1,4,8,0.82);
  display: none;
  align-items: center;
  justify-content: center;
  z-index: 40;
  backdrop-filter: blur(6px);
}
#dialog {
  background: #030b0f;
  border: 1px solid rgba(94,243,181,0.2);
  border-radius: 16px;
  padding: 20px 18px;
  width: min(380px, 90%);
  box-shadow: 0 25px 60px rgba(0,0,0,0.7);
}
#dialog-title {
  font-size: 1rem;
  letter-spacing: 0.1em;
  margin-bottom: 6px;
}
#dialog-text {
  font-size: 0.85rem;
  color: var(--muted);
  margin-bottom: 16px;
  line-height: 1.4;
}
#beacon-dialog-backdrop {
  position: fixed;
  inset: 0;
  display: none;
  align-items: center;
  justify-content: center;
  background: rgba(2, 6, 10, 0.92);
  backdrop-filter: blur(8px);
  z-index: 140;
  padding: 16px;
}
#beacon-dialog-backdrop.visible {
  display: flex;
}
.beacon-dialog {
  width: min(520px, 100%);
  max-height: min(520px, 90vh);
  background: linear-gradient(145deg, rgba(5,18,22,0.96), rgba(3,10,12,0.96));
  border: 1px solid rgba(76,193,255,0.35);
  border-radius: 22px;
  padding: 22px;
  box-shadow: 0 25px 70px rgba(0,0,0,0.85);
  display: flex;
  flex-direction: column;
  gap: 16px;
}
.beacon-dialog__title {
  font-size: 1.1rem;
  letter-spacing: 0.2em;
  text-transform: uppercase;
  margin: 0;
}
.beacon-dialog__stats {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(140px, 1fr));
  gap: 8px;
  font-size: 0.85rem;
  color: var(--muted);
}
.beacon-dialog__stats span {
  color: var(--accent);
}
.beacon-dialog__error {
  display: none;
  font-size: 0.8rem;
  color: var(--danger);
  background: rgba(38,7,7,0.35);
  border: 1px solid rgba(255,107,107,0.35);
  border-radius: 12px;
  padding: 8px 12px;
}
.beacon-dialog__form {
  display: flex;
  flex-direction: column;
  gap: 12px;
}
.beacon-field {
  display: flex;
  flex-direction: column;
  gap: 6px;
}
.beacon-field label {
  font-size: 0.78rem;
  letter-spacing: 0.1em;
  text-transform: uppercase;
  color: var(--muted);
}
.beacon-field input[type="text"],
.beacon-field input[type="number"] {
  border-radius: 12px;
  border: 1px solid rgba(94,243,181,0.25);
  background: rgba(5,14,16,0.9);
  color: var(--text);
  font-family: inherit;
  padding: 0.6rem 0.8rem;
}
.beacon-field__inline {
  display: flex;
  gap: 12px;
  flex-wrap: wrap;
}
.beacon-checkbox {
  display: flex;
  align-items: center;
  gap: 8px;
  font-size: 0.85rem;
  color: var(--text);
}
.beacon-dialog__log {
  flex: 1;
  min-height: 120px;
  max-height: 220px;
  overflow-y: auto;
  border: 1px solid rgba(94,243,181,0.2);
  border-radius: 14px;
  padding: 12px;
  background: rgba(2,6,8,0.75);
  font-size: 0.8rem;
}
.beacon-log__item {
  display: grid;
  grid-template-columns: 90px 1fr;
  gap: 6px;
  padding: 4px 0;
}
.beacon-log__time {
  color: var(--muted);
  font-size: 0.75rem;
}
.beacon-log__msg {
  color: var(--text);
}
.beacon-dialog__actions {
  display: flex;
  gap: 10px;
  flex-wrap: wrap;
  justify-content: flex-end;
}
.beacon-dialog__actions button {
  flex: 1;
  min-width: 120px;
  border-radius: 14px;
  border: 1px solid rgba(94,243,181,0.25);
  background: rgba(4,12,12,0.9);
  color: var(--text);
  font-family: inherit;
  font-size: 0.85rem;
  padding: 0.65rem 0.8rem;
  cursor: pointer;
  transition: border-color 0.2s ease, transform 0.1s ease;
}
.beacon-dialog__actions button.primary {
  border-color: rgba(76,193,255,0.4);
  background: linear-gradient(135deg, rgba(5,23,29,0.95), rgba(4,12,12,0.95));
}
.beacon-dialog__actions button.danger {
  border-color: rgba(255,107,107,0.4);
  background: linear-gradient(135deg, rgba(38,7,7,0.95), rgba(20,5,5,0.95));
}
.beacon-dialog__actions button.secondary {
  border-color: rgba(94,243,181,0.15);
  color: var(--muted);
}
.beacon-dialog__actions button:active {
  transform: scale(0.97);
}
@media (max-width: 480px) {
  .beacon-dialog {
    padding: 18px;
    border-radius: 18px;
  }
  .beacon-log__item {
    grid-template-columns: 1fr;
  }
}
#dialog-actions {
  display: flex;
  gap: 8px;
  justify-content: flex-end;
  flex-wrap: wrap;
}
.dialog-btn {
  flex: 1;
  min-width: 120px;
  border-radius: 12px;
  border: 1px solid rgba(94,243,181,0.2);
  background: rgba(4,12,12,0.9);
  color: var(--text);
  font-family: inherit;
  font-size: 0.82rem;
  padding: 0.55rem 0.9rem;
  cursor: pointer;
  transition: border-color 0.2s ease, transform 0.1s ease;
}
.dialog-btn.primary {
  border-color: rgba(76,193,255,0.4);
  background: linear-gradient(135deg, rgba(5,23,29,0.95), rgba(4,12,12,0.95));
}
.dialog-btn.danger {
  border-color: rgba(255,107,107,0.4);
  background: linear-gradient(135deg, rgba(38,7,7,0.95), rgba(20,5,5,0.95));
}
.dialog-btn.cancel {
  flex: 0 0 auto;
  border-color: rgba(94,243,181,0.15);
  color: var(--muted);
}
.dialog-btn:active {
  transform: scale(0.98);
}
.file-upload-area {
  margin: 14px 0;
  padding: 18px;
  border: 1px dashed rgba(94,243,181,0.3);
  border-radius: 16px;
  background: rgba(3,10,12,0.7);
  text-align: center;
  cursor: pointer;
  transition: border-color 0.2s ease, background 0.2s ease;
}
.file-upload-area.dragover {
  border-color: rgba(76,193,255,0.8);
  background: rgba(4,20,24,0.85);
}
.file-upload-title {
  font-size: 0.9rem;
  color: var(--text);
}
.file-upload-hint {
  font-size: 0.75rem;
  color: var(--muted);
  margin-top: 4px;
}
.file-info {
  font-size: 0.8rem;
  color: var(--muted);
  margin-top: 8px;
}
#file-input,
#brute-file-input {
  display: none;
}
.brute-grid {
  display: flex;
  flex-wrap: wrap;
  gap: 16px;
  margin-top: 16px;
}
.brute-card {
  flex: 1 1 260px;
  border: 1px solid rgba(94,243,181,0.25);
  border-radius: 18px;
  padding: 16px;
  background: linear-gradient(135deg, rgba(5,28,22,0.8), rgba(4,14,16,0.8));
  box-shadow: inset 0 0 12px rgba(0,0,0,0.45);
}
.brute-card__header {
  display: flex;
  align-items: center;
  justify-content: space-between;
  margin-bottom: 8px;
}
.brute-card h3 {
  margin: 0;
  font-size: 1rem;
  letter-spacing: 0.08em;
  text-transform: uppercase;
}
.brute-chip {
  font-size: 0.75rem;
  padding: 2px 8px;
  border-radius: 999px;
  border: 1px solid rgba(94,243,181,0.4);
  color: var(--accent);
  text-transform: uppercase;
}
.brute-card p {
  margin: 0 0 12px;
  color: var(--muted);
  line-height: 1.4;
}
.brute-field {
  display: flex;
  flex-direction: column;
  gap: 6px;
  font-size: 0.85rem;
  margin-bottom: 12px;
}
.brute-field input {
  border-radius: 12px;
  border: 1px solid rgba(94,243,181,0.3);
  background: rgba(0,0,0,0.35);
  color: var(--text);
  padding: 8px 12px;
  font-family: inherit;
}
.brute-card button {
  width: 100%;
  margin-top: 4px;
}
.brute-note {
  font-size: 0.75rem;
  color: rgba(255,255,255,0.5);
}
.disclaimer-backdrop {
  position: fixed;
  inset: 0;
  background: rgba(0,0,0,0.85);
  display: none;
  align-items: center;
  justify-content: center;
  z-index: 100;
}
.disclaimer-backdrop.visible {
  display: flex;
}
.disclaimer-card {
  width: min(460px, 90%);
  padding: 30px;
  border-radius: 22px;
  background: linear-gradient(145deg, rgba(4,14,16,0.95), rgba(5,28,22,0.95));
  border: 1px solid rgba(94,243,181,0.25);
  box-shadow: 0 30px 60px rgba(0,0,0,0.75), inset 0 0 30px rgba(76,193,255,0.08);
}
.disclaimer-card h2 {
  margin: 0 0 10px;
  letter-spacing: 0.2em;
  text-transform: uppercase;
}
.disclaimer-card p {
  margin: 0 0 16px;
  font-size: 0.85rem;
  color: var(--muted);
  line-height: 1.6;
}
.disclaimer-card button {
  width: 100%;
  border-radius: 14px;
  border: 1px solid rgba(94,243,181,0.4);
  padding: 0.9rem;
  background: linear-gradient(120deg, rgba(5,28,22,0.95), rgba(4,15,10,0.95));
  color: var(--accent);
  font-family: inherit;
  font-size: 0.9rem;
  letter-spacing: 0.1em;
  cursor: pointer;
  transition: transform 0.15s ease, box-shadow 0.2s ease;
}
.disclaimer-card button:hover {
  box-shadow: 0 0 20px rgba(94,243,181,0.35);
}
.disclaimer-card button:active {
  transform: translateY(1px);
}
@keyframes blink {
  0%, 50% { opacity: 1; }
  50.01%, 100% { opacity: 0; }
}
@keyframes drift {
  0% { transform: translateY(0); }
  100% { transform: translateY(-15px); }
}
@keyframes scan {
  0% { transform: translateY(0); }
  100% { transform: translateY(50%); }
}
@media (max-width: 720px) {
  body { padding: 12px; }
  .hero { padding: 20px 16px 8px; gap: 16px; }
  .console-hint { margin: 0 16px; font-size: 0.75rem; }
  .buttons { padding: 16px; gap: 10px; }
  .status-block { padding: 10px 16px 0; }
  .list-shell { padding: 12px 16px 20px; }
  .attack-window {
    width: calc(100% - 24px);
  }
  .terminal-bar {
    padding: 0.5rem 0.8rem;
    font-size: 0.7rem;
    flex-wrap: wrap;
  }
  .terminal-title {
    font-size: 0.65rem;
    max-width: 50%;
    white-space: nowrap;
    overflow: hidden;
    text-overflow: ellipsis;
  }
  .terminal-clock {
    font-size: 0.65rem;
    white-space: nowrap;
  }
  .prompt-line {
    font-size: 0.75rem;
  }
  .prompt-command {
    display: none;  /* Скрываем длинную команду на мобильных */
  }
  .hero h1 {
    font-size: 1.2rem;
  }
  .subtitle {
    font-size: 0.8rem;
  }
}

.hid-field {
  display: flex;
  flex-direction: column;
  gap: 6px;
  margin-top: 12px;
}
.hid-field input,
.hid-field textarea {
  border-radius: 12px;
  border: 1px solid rgba(94,243,181,0.3);
  background: rgba(3,10,12,0.9);
  color: var(--text);
  font-family: inherit;
  padding: 0.6rem 0.8rem;
}
.hid-dialog-grid {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(120px, 1fr));
  gap: 10px;
  margin-top: 12px;
}
.attack-window {
  position: fixed;
  top: 50%;
  left: 50%;
  transform: translate(-50%, -50%) scale(0.95);
  width: min(520px, calc(100% - 40px));
  border-radius: 28px;
  border: 1px solid rgba(94,243,181,0.35);
  background: radial-gradient(circle at top, rgba(7,27,31,0.98), rgba(2,8,10,0.96));
  box-shadow: 0 35px 90px rgba(0,0,0,0.85);
  padding: 22px;
  z-index: 160;
  opacity: 0;
  pointer-events: none;
  transition: opacity 0.25s ease, transform 0.25s ease;
}
.attack-window.visible {
  opacity: 1;
  pointer-events: auto;
  transform: translate(-50%, -50%) scale(1);
}
.attack-window__status {
  display: flex;
  justify-content: space-between;
  font-size: 0.9rem;
  color: var(--text);
  margin-bottom: 12px;
}
.attack-window__body {
  display: flex;
  gap: 20px;
  align-items: center;
}
.attack-progress {
  position: relative;
  width: 160px;
  height: 160px;
}
.attack-circle {
  width: 160px;
  height: 160px;
}
.attack-circle__bg,
.attack-circle__meter {
  fill: none;
  stroke-width: 10;
  stroke-linecap: round;
}
.attack-circle__bg {
  stroke: rgba(94,243,181,0.15);
}
.attack-circle__meter {
  stroke: url(#attackProgressGradient);
  stroke-dasharray: 439.6;
  stroke-dashoffset: 439.6;
  transition: stroke-dashoffset 0.3s ease;
}
.attack-progress__value {
  position: absolute;
  top: 50%;
  left: 50%;
  transform: translate(-50%, -50%);
  font-size: 1.8rem;
  letter-spacing: 0.08em;
  color: var(--text);
}
.attack-stats {
  flex: 1;
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(140px, 1fr));
  gap: 12px;
}
.attack-stat {
  padding: 12px;
  border-radius: 16px;
  border: 1px solid rgba(94,243,181,0.2);
  background: rgba(0,0,0,0.35);
}
.attack-stat__label {
  display: block;
  font-size: 0.7rem;
  letter-spacing: 0.12em;
  text-transform: uppercase;
  color: rgba(255,255,255,0.55);
  margin-bottom: 4px;
}
.attack-stat__value {
  font-size: 0.95rem;
  color: var(--text);
}
.attack-window__actions {
  display: flex;
  justify-content: flex-end;
  margin-top: 18px;
}
.attack-window__stop {
  border-radius: 999px;
  border: 1px solid rgba(255,99,99,0.6);
  background: rgba(38,7,7,0.8);
  color: rgba(255,199,199,0.9);
  padding: 0.55rem 1.2rem;
  cursor: pointer;
  font-size: 0.85rem;
  letter-spacing: 0.05em;
  transition: transform 0.1s ease, border-color 0.2s ease;
}
.attack-window__stop:hover {
  border-color: rgba(255,159,159,0.9);
}
.attack-window__stop:active {
  transform: scale(0.97);
}
#toast {
  position: fixed;
  left: 50%;
  bottom: 18px;
  transform: translateX(-50%);
  background: rgba(3,8,10,0.95);
  border: 1px solid rgba(94,243,181,0.3);
  color: var(--text);
  padding: 10px 18px;
  border-radius: 999px;
  font-size: 0.8rem;
  opacity: 0;
  pointer-events: none;
  transition: opacity 0.25s ease;
  z-index: 50;
}
#dialog-backdrop {
  position: fixed;
  inset: 0;
  background: rgba(1,4,8,0.82);
  display: none;
  align-items: center;
  justify-content: center;
  z-index: 40;
  backdrop-filter: blur(6px);
}
#dialog {
  background: #030b0f;
  border: 1px solid rgba(94,243,181,0.2);
  border-radius: 16px;
  padding: 20px 18px;
  width: min(380px, 90%);
  box-shadow: 0 25px 60px rgba(0,0,0,0.7);
}
#dialog-title {
  font-size: 1rem;
  letter-spacing: 0.1em;
  margin-bottom: 6px;
}
#dialog-text {
  font-size: 0.85rem;
  color: var(--muted);
  margin-bottom: 16px;
  line-height: 1.4;
}
#beacon-dialog-backdrop {
  position: fixed;
  inset: 0;
  display: none;
  align-items: center;
  justify-content: center;
  background: rgba(2, 6, 10, 0.92);
  backdrop-filter: blur(8px);
  z-index: 140;
  padding: 16px;
}
#beacon-dialog-backdrop.visible {
  display: flex;
}
.beacon-dialog {
  width: min(520px, 100%);
  max-height: min(520px, 90vh);
  background: linear-gradient(145deg, rgba(5,18,22,0.96), rgba(3,10,12,0.96));
  border: 1px solid rgba(76,193,255,0.35);
  border-radius: 22px;
  padding: 22px;
  box-shadow: 0 25px 70px rgba(0,0,0,0.85);
  display: flex;
  flex-direction: column;
  gap: 16px;
}
.beacon-dialog__title {
  font-size: 1.1rem;
  letter-spacing: 0.2em;
  text-transform: uppercase;
  margin: 0;
}
.beacon-dialog__stats {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(140px, 1fr));
  gap: 8px;
  font-size: 0.85rem;
  color: var(--muted);
}
.beacon-dialog__stats span {
  color: var(--accent);
}
.beacon-dialog__error {
  display: none;
  font-size: 0.8rem;
  color: var(--danger);
  background: rgba(38,7,7,0.35);
  border: 1px solid rgba(255,107,107,0.35);
  border-radius: 12px;
  padding: 8px 12px;
}
.beacon-dialog__form {
  display: flex;
  flex-direction: column;
  gap: 12px;
}
.beacon-field {
  display: flex;
  flex-direction: column;
  gap: 6px;
}
.beacon-field label {
  font-size: 0.78rem;
  letter-spacing: 0.1em;
  text-transform: uppercase;
  color: var(--muted);
}
.beacon-field input[type="text"],
.beacon-field input[type="number"] {
  border-radius: 12px;
  border: 1px solid rgba(94,243,181,0.25);
  background: rgba(5,14,16,0.9);
  color: var(--text);
  font-family: inherit;
  padding: 0.6rem 0.8rem;
}
.beacon-field__inline {
  display: flex;
  gap: 12px;
  flex-wrap: wrap;
}
.beacon-checkbox {
  display: flex;
  align-items: center;
  gap: 8px;
  font-size: 0.85rem;
  color: var(--text);
}
.beacon-dialog__log {
  flex: 1;
  min-height: 120px;
  max-height: 220px;
  overflow-y: auto;
  border: 1px solid rgba(94,243,181,0.2);
  border-radius: 14px;
  padding: 12px;
  background: rgba(2,6,8,0.75);
  font-size: 0.8rem;
}
.beacon-log__item {
  display: grid;
  grid-template-columns: 90px 1fr;
  gap: 6px;
  padding: 4px 0;
}
.beacon-log__time {
  color: var(--muted);
  font-size: 0.75rem;
}
.beacon-log__msg {
  color: var(--text);
}
.beacon-dialog__actions {
  display: flex;
  gap: 10px;
  flex-wrap: wrap;
  justify-content: flex-end;
}
.beacon-dialog__actions button {
  flex: 1;
  min-width: 120px;
  border-radius: 14px;
  border: 1px solid rgba(94,243,181,0.25);
  background: rgba(4,12,12,0.9);
  color: var(--text);
  font-family: inherit;
  font-size: 0.85rem;
  padding: 0.65rem 0.8rem;
  cursor: pointer;
  transition: border-color 0.2s ease, transform 0.1s ease;
}
.beacon-dialog__actions button.primary {
  border-color: rgba(76,193,255,0.4);
  background: linear-gradient(135deg, rgba(5,23,29,0.95), rgba(4,12,12,0.95));
}
.beacon-dialog__actions button.danger {
  border-color: rgba(255,107,107,0.4);
  background: linear-gradient(135deg, rgba(38,7,7,0.95), rgba(20,5,5,0.95));
}
.beacon-dialog__actions button.secondary {
  border-color: rgba(94,243,181,0.15);
  color: var(--muted);
}
.beacon-dialog__actions button:active {
  transform: scale(0.97);
}
@media (max-width: 480px) {
  .beacon-dialog {
    padding: 18px;
    border-radius: 18px;
  }
  .beacon-log__item {
    grid-template-columns: 1fr;
  }
}
#dialog-actions {
  display: flex;
  gap: 8px;
  justify-content: flex-end;
  flex-wrap: wrap;
}
.dialog-btn {
  flex: 1;
  min-width: 120px;
  border-radius: 12px;
  border: 1px solid rgba(94,243,181,0.2);
  background: rgba(4,12,12,0.9);
  color: var(--text);
  font-family: inherit;
  font-size: 0.82rem;
  padding: 0.55rem 0.9rem;
  cursor: pointer;
  transition: border-color 0.2s ease, transform 0.1s ease;
}
.dialog-btn.primary {
  border-color: rgba(76,193,255,0.4);
  background: linear-gradient(135deg, rgba(5,23,29,0.95), rgba(4,12,12,0.95));
}
.dialog-btn.danger {
  border-color: rgba(255,107,107,0.4);
  background: linear-gradient(135deg, rgba(38,7,7,0.95), rgba(20,5,5,0.95));
}
.dialog-btn.cancel {
  flex: 0 0 auto;
  border-color: rgba(94,243,181,0.15);
  color: var(--muted);
}
.dialog-btn:active {
  transform: scale(0.98);
}
.file-upload-area {
  margin: 14px 0;
  padding: 18px;
  border: 1px dashed rgba(94,243,181,0.3);
  border-radius: 16px;
  background: rgba(3,10,12,0.7);
  text-align: center;
  cursor: pointer;
  transition: border-color 0.2s ease, background 0.2s ease;
}
.file-upload-area.dragover {
  border-color: rgba(76,193,255,0.8);
  background: rgba(4,20,24,0.85);
}
.file-upload-title {
  font-size: 0.9rem;
  color: var(--text);
}
.file-upload-hint {
  font-size: 0.75rem;
  color: var(--muted);
  margin-top: 4px;
}
.file-info {
  font-size: 0.8rem;
  color: var(--muted);
  margin-top: 8px;
}
#file-input,
#brute-file-input {
  display: none;
}
.brute-grid {
  display: flex;
  flex-wrap: wrap;
  gap: 16px;
  margin-top: 16px;
}
.brute-card {
  flex: 1 1 260px;
  border: 1px solid rgba(94,243,181,0.25);
  border-radius: 18px;
  padding: 16px;
  background: linear-gradient(135deg, rgba(5,28,22,0.8), rgba(4,14,16,0.8));
  box-shadow: inset 0 0 12px rgba(0,0,0,0.45);
}
.brute-card__header {
  display: flex;
  align-items: center;
  justify-content: space-between;
  margin-bottom: 8px;
}
.brute-card h3 {
  margin: 0;
  font-size: 1rem;
  letter-spacing: 0.08em;
  text-transform: uppercase;
}
.brute-chip {
  font-size: 0.75rem;
  padding: 2px 8px;
  border-radius: 999px;
  border: 1px solid rgba(94,243,181,0.4);
  color: var(--accent);
  text-transform: uppercase;
}
.brute-card p {
  margin: 0 0 12px;
  color: var(--muted);
  line-height: 1.4;
}
.brute-field {
  display: flex;
  flex-direction: column;
  gap: 6px;
  font-size: 0.85rem;
  margin-bottom: 12px;
}
.brute-field input {
  border-radius: 12px;
  border: 1px solid rgba(94,243,181,0.3);
  background: rgba(0,0,0,0.35);
  color: var(--text);
  padding: 8px 12px;
  font-family: inherit;
}
.brute-card button {
  width: 100%;
  margin-top: 4px;
}
.brute-note {
  font-size: 0.75rem;
  color: rgba(255,255,255,0.5);
}
.disclaimer-backdrop {
  position: fixed;
  inset: 0;
  background: rgba(0,0,0,0.85);
  display: none;
  align-items: center;
  justify-content: center;
  z-index: 100;
}
.disclaimer-backdrop.visible {
  display: flex;
}
.disclaimer-card {
  width: min(460px, 90%);
  padding: 30px;
  border-radius: 22px;
  background: linear-gradient(145deg, rgba(4,14,16,0.95), rgba(5,28,22,0.95));
  border: 1px solid rgba(94,243,181,0.25);
  box-shadow: 0 30px 60px rgba(0,0,0,0.75), inset 0 0 30px rgba(76,193,255,0.08);
}
.disclaimer-card h2 {
  margin: 0 0 10px;
  letter-spacing: 0.2em;
  text-transform: uppercase;
}
.disclaimer-card p {
  margin: 0 0 16px;
  font-size: 0.85rem;
  color: var(--muted);
  line-height: 1.6;
}
.disclaimer-card button {
  width: 100%;
  border-radius: 14px;
  border: 1px solid rgba(94,243,181,0.4);
  padding: 0.9rem;
  background: linear-gradient(120deg, rgba(5,28,22,0.95), rgba(4,15,10,0.95));
  color: var(--accent);
  font-family: inherit;
  font-size: 0.9rem;
  letter-spacing: 0.1em;
  cursor: pointer;
  transition: transform 0.15s ease, box-shadow 0.2s ease;
}
.disclaimer-card button:hover {
  box-shadow: 0 0 20px rgba(94,243,181,0.35);
}
.disclaimer-card button:active {
  transform: translateY(1px);
}
@keyframes blink {
  0%, 50% { opacity: 1; }
  50.01%, 100% { opacity: 0; }
}
@keyframes drift {
  0% { transform: translateY(0); }
  100% { transform: translateY(-15px); }
}
@keyframes scan {
  0% { transform: translateY(0); }
  100% { transform: translateY(50%); }
}
@media (max-width: 720px) {
  body { padding: 12px; }
  .hero { padding: 20px 16px 8px; gap: 16px; }
  .console-hint { margin: 0 16px; font-size: 0.75rem; }
  .buttons { padding: 16px; gap: 10px; }
  .status-block { padding: 10px 16px 0; }
  .list-shell { padding: 12px 16px 20px; }
  .attack-window {
    width: calc(100% - 24px);
  }
  .terminal-bar {
    padding: 0.5rem 0.8rem;
    font-size: 0.7rem;
    flex-wrap: wrap;
  }
  .terminal-title {
    font-size: 0.65rem;
    max-width: 50%;
    white-space: nowrap;
    overflow: hidden;
    text-overflow: ellipsis;
  }
  .terminal-clock {
    font-size: 0.65rem;
    white-space: nowrap;
  }
  .prompt-line {
    font-size: 0.75rem;
  }
  .prompt-command {
    display: none;  /* Скрываем длинную команду на мобильных */
  }
  .hero h1 {
    font-size: 1.2rem;
  }
  .subtitle {
    font-size: 0.8rem;
  }
  .hid-panel {
    margin: 0 16px 20px;
    padding: 14px 16px;
  }
}

.hid-panel {
  margin: 0 32px 32px;
  padding: 18px 20px;
  border-radius: 20px;
  background: linear-gradient(135deg, rgba(4,12,12,0.95), rgba(3,8,10,0.95));
  border: 1px solid rgba(94,243,181,0.25);
  box-shadow: inset 0 0 20px rgba(0,0,0,0.4);
}
.hid-panel.hidden {
  display: none;
}
.hid-panel__header {
  display: flex;
  justify-content: space-between;
  align-items: center;
  margin-bottom: 12px;
}
.hid-panel__title {
  font-size: 0.95rem;
  letter-spacing: 0.2em;
  text-transform: uppercase;
  color: var(--accent);
}
.hid-panel__status {
  font-size: 0.75rem;
  color: var(--muted);
}
.hid-panel__clients {
  font-size: 0.8rem;
  margin-bottom: 12px;
  color: rgba(255,255,255,0.65);
}
.hid-panel__grid {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(170px, 1fr));
  gap: 10px;
}
.hid-panel__grid button {
  border-radius: 14px;
  border: 1px solid rgba(94,243,181,0.25);
  background: rgba(3,10,12,0.9);
  color: var(--text);
  font-family: inherit;
  font-size: 0.85rem;
  padding: 0.65rem 0.9rem;
  text-align: left;
  cursor: pointer;
  transition: border-color 0.2s ease, transform 0.1s ease, box-shadow 0.2s ease;
}
.hid-panel__grid button:hover {
  border-color: rgba(76,193,255,0.6);
  box-shadow: 0 0 15px rgba(76,193,255,0.15);
}
.hid-panel__grid button:active {
  transform: scale(0.98);
}

.hid-field {
  display: flex;
  flex-direction: column;
  gap: 6px;
  margin-top: 12px;
}
.hid-field input,
.hid-field textarea {
  border-radius: 12px;
  border: 1px solid rgba(94,243,181,0.3);
  background: rgba(3,10,12,0.9);
  color: var(--text);
  font-family: inherit;
  padding: 0.6rem 0.8rem;
}
.hid-dialog-grid {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(120px, 1fr));
  gap: 10px;
  margin-top: 12px;
}
...)rawliteral";

#endif
