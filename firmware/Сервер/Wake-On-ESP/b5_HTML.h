// Copyright (c) 2026 Otto
// License: GPL-3.0-or-later (see LICENSE)


//***** HTML в PROGMEM *****//

#pragma once
#include <pgmspace.h>

const char INDEX_HTML[] PROGMEM = R"=====(
<!DOCTYPE HTML>
<html lang="ru">

<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
  <meta name="apple-mobile-web-app-capable" content="yes">
  <meta name="mobile-web-app-capable" content="yes">
  <meta name="theme-color" content="#0a0e1a">
  <title>Wake-On-ESP</title>
  <style>
:root {
  --bg: #13161a;
  --bg2: #111827;
  --bg3: #1a2235;
  --bg4: #212d45;
  --border: #1e2d47;
  --border2: #253550;
  --accent: #38bdf8;
  --accent2: #0ea5e9;
  --accentD: #075985;
  --text: #e2e8f0;
  --text2: #64748b;
  --text3: #94a3b8;
  --green: #4ade80;
  --greenD: #16a34a;
  --red: #f87171;
  --redD: #b91c1c;
  --yellow: #facc15;
  --orange: #fb923c;
  --purple: #c084fc;
  --radius: 14px;
  --radius-s: 9px;
  --radius-xs: 6px;
  --shadow: 0 4px 32px rgba(0, 0, 0, 0.55);
  --tr: 0.2s ease;
}

*,
*::before,
*::after {
  box-sizing: border-box;
  margin: 0;
  padding: 0;
}

html {
  scroll-behavior: smooth;
}

body {
  background: #13161a;
  color: var(--text);
  font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', system-ui, sans-serif;
  font-size: 15px;
  min-height: 100vh;
  display: flex;
  flex-direction: column;
  align-items: center;
  padding: 14px 12px 50px;
}

.wrap {
  width: 100%;
  max-width: 430px;
}

/* СТРОКА СОСТОЯНИЯ */
.status-bar {
  display: flex;
  align-items: center;
  justify-content: center;
  gap: 8px;
  padding: 10px 0 16px;
}

.ws-pill {
  display: inline-flex;
  align-items: center;
  gap: 7px;
  background: var(--bg2);
  border: 1px solid var(--border);
  border-radius: 40px;
  padding: 6px 14px;
  font-size: 0.78rem;
  font-weight: 600;
  letter-spacing: 0.03em;
  color: var(--text3);
  transition: border-color var(--tr), color var(--tr);
  user-select: none;
}

.ws-pill.connected {
  border-color: var(--green);
  color: var(--green);
  box-shadow: 0 0 14px rgba(74, 222, 128, 0.12);
}

.ws-pill.disconnected {
  border-color: var(--red);
  color: var(--red);
  box-shadow: 0 0 14px rgba(248, 113, 113, 0.12);
}

.ws-dot {
  width: 7px;
  height: 7px;
  border-radius: 50%;
  background: currentColor;
  flex-shrink: 0;
}

.ws-pill.connected .ws-dot {
  animation: dotpulse 2s ease-in-out infinite;
}

@keyframes dotpulse {

  0%,
  100% {
    opacity: 1
  }

  50% {
    opacity: 0.35
  }
}

/* ВКЛАДКИ */
.tabs-nav {
  display: flex;
  background: var(--bg2);
  border: 1px solid var(--border);
  border-radius: var(--radius);
  padding: 4px;
  gap: 3px;
  margin-bottom: 16px;
}

.tabs-nav button {
  flex: 1;
  background: none;
  border: none;
  color: var(--text2);
  font-size: 0.82rem;
  font-weight: 600;
  padding: 9px 5px;
  border-radius: var(--radius-s);
  cursor: pointer;
  transition: all var(--tr);
  letter-spacing: 0.02em;
  white-space: nowrap;
  font-family: inherit;
}

.tabs-nav button:hover {
  color: var(--text3);
  background: var(--bg3);
}

.tabs-nav button.active {
  background: var(--bg3);
  color: var(--accent);
  box-shadow: inset 0 0 0 1px var(--border2);
}

.tab-panel {
  display: none;
}

.tab-panel.active {
  display: block;
}

/* ЗАГОЛОВКИ СЕКЦИЙ */
.sec-head {
  display: flex;
  align-items: center;
  gap: 10px;
  margin-bottom: 14px;
}

.sec-head-line {
  flex: 1;
  height: 1px;
  background: linear-gradient(90deg, var(--border2), transparent);
}

.sec-head-line.r {
  background: linear-gradient(90deg, transparent, var(--border2));
}

.sec-head-title {
  font-size: 0.72rem;
  font-weight: 700;
  text-transform: uppercase;
  letter-spacing: 0.13em;
  color: var(--text2);
  white-space: nowrap;
}

/* КАРТОЧКИ */
.card {
  background: var(--bg2);
  border: 1px solid var(--border);
  border-radius: var(--radius);
  margin-bottom: 12px;
  overflow: hidden;
  box-shadow: var(--shadow);
}

.card-body {
  padding: 16px 18px;
}

.card-label {
  font-size: 0.68rem;
  font-weight: 700;
  text-transform: uppercase;
  letter-spacing: 0.12em;
  color: var(--text2);
  margin-bottom: 13px;
  display: flex;
  align-items: center;
  gap: 7px;
}

.card-label::after {
  content: '';
  flex: 1;
  height: 1px;
  background: var(--border);
}

.row-sep {
  border: none;
  border-top: 1px solid var(--border);
  margin: 13px 0;
}

/* ВИДЖЕТ СТАТУСА ПК */
.pc-widget {
  display: flex;
  align-items: center;
  gap: 10px;
  padding: 16px 18px 14px;
}

.pc-led {
  width: 18px;
  height: 18px;
  border-radius: 50%;
  flex-shrink: 0;
  transition: background var(--tr), box-shadow var(--tr);
}

.pc-led.on {
  background: var(--green);
  box-shadow: 0 0 8px 3px rgba(74, 222, 128, 0.55);
  animation: ledpulse-on 1.6s ease-in-out infinite;
}

.pc-led.off {
  background: var(--red);
  box-shadow: 0 0 8px 3px rgba(248, 113, 113, 0.45);
  animation: ledpulse-off 2.4s ease-in-out infinite;
}

@keyframes ledpulse-on {

  0%,
  100% {
    box-shadow: 0 0 8px 3px rgba(74, 222, 128, 0.55)
  }

  50% {
    box-shadow: 0 0 20px 7px rgba(74, 222, 128, 0.85)
  }
}

@keyframes ledpulse-off {

  0%,
  100% {
    box-shadow: 0 0 8px 3px rgba(248, 113, 113, 0.45)
  }

  50% {
    box-shadow: 0 0 14px 5px rgba(248, 113, 113, 0.25)
  }
}

.status-badge {
  display: flex;
  align-items: center;
  gap: 16px;
  background: rgba(26, 34, 53, 0.7);
  border: 1px solid var(--border2);
  border-radius: var(--radius-s);
  padding: 10px 14px;
  width: 180px;
  min-width: 180px;
  max-width: 180px;
  flex-shrink: 0;
}

.pc-info {
  flex: 1;
  min-width: 0;
}

.pc-info-label {
  font-size: 0.65rem;
  color: var(--text2);
  margin-bottom: 2px;
  white-space: nowrap;
}

.pc-info-state {
  font-size: 1.25rem;
  font-weight: 800;
  line-height: 1;
  letter-spacing: 0.05em;
  transition: color var(--tr);
}

.pc-info-state.on {
  color: var(--green);
}

.pc-info-state.off {
  color: var(--red);
}

.pc-info-sub {
  font-size: 0.68rem;
  color: var(--text2);
  margin-top: 3px;
}

.btn-power-wrap {
  flex: 1;
  min-width: 0;
  display: flex;
  justify-content: center;
}

/* СТРОКА ТЕМПЕРАТУРЫ */
.temp-row {
  display: flex;
  align-items: center;
  gap: 8px;
  padding: 0 18px 16px;
}

.temp-badge {
  display: flex;
  align-items: center;
  gap: 10px;
  background: rgba(26, 34, 53, 0.7);
  border: 1px solid var(--border2);
  border-radius: var(--radius-s);
  padding: 8px 12px;
  width: 180px;
  min-width: 180px;
  max-width: 180px;
  flex-shrink: 0;
}

.temp-badge-icon {
  font-size: 18px;
  line-height: 1;
  flex-shrink: 0;
}

.temp-badge-info {
  min-width: 0;
}

.temp-badge-label {
  font-size: 0.65rem;
  color: var(--text2);
  margin-bottom: 1px;
  white-space: nowrap;
  overflow: hidden;
  text-overflow: ellipsis;
}

.temp-badge-val {
  font-size: 1rem;
  font-weight: 700;
  color: var(--accent);
  font-variant-numeric: tabular-nums;
}

.temp-badge-val.no-sensor {
  color: var(--text2);
  font-weight: 500;
}

.force-off-wrap {
  flex: 1;
  display: flex;
  justify-content: center;
  align-items: center;
}

/* КНОПКИ */
.btn {
  display: inline-flex;
  align-items: center;
  justify-content: center;
  gap: 7px;
  border: none;
  border-radius: var(--radius-s);
  font-size: 0.9rem;
  font-weight: 600;
  cursor: pointer;
  transition: all var(--tr);
  user-select: none;
  -webkit-tap-highlight-color: transparent;
  font-family: inherit;
  letter-spacing: 0.02em;
  position: relative;
  overflow: hidden;
}

.btn:active {
  transform: scale(0.96);
}

.btn::after {
  content: '';
  position: absolute;
  inset: 0;
  background: rgba(255, 255, 255, 0.07);
  opacity: 0;
  transition: opacity 0.12s;
}

.btn:active::after {
  opacity: 1;
}

.btn-full {
  width: 100%;
  padding: 13px 18px;
}

.btn-sm {
  padding: 9px 16px;
  font-size: 0.82rem;
}

.btn-xs {
  padding: 7px 12px;
  font-size: 0.78rem;
}

.pause-icon {
  display: inline-flex;
  align-items: center;
  gap: 3px;
  vertical-align: middle;
}
.pause-icon span {
  display: inline-block;
  width: 3px;
  height: 14px;
  background: currentColor;
  border-radius: 1px;
}

.btn-power {
  background: linear-gradient(135deg, #166534, #15803d);
  color: #dcfce7;
  box-shadow: 0 2px 16px rgba(74, 222, 128, 0.2);
  border: 1px solid #166534;
  padding: 23px 20px;
  font-size: 1.30rem;
  white-space: normal;
  text-align: center;
  min-width: 0;
  flex: 1;
  max-width: 190px;
}

.btn-power:hover {
  box-shadow: 0 2px 22px rgba(74, 222, 128, 0.35);
  filter: brightness(1.1);
}

.btn-power.is-on {
  background: linear-gradient(135deg, #7f1d1d, #991b1b);
  color: #fee2e2;
  box-shadow: 0 2px 16px rgba(248, 113, 113, 0.2);
  border-color: #7f1d1d;
}

.btn-power.is-on:hover {
  box-shadow: 0 2px 22px rgba(248, 113, 113, 0.35);
  filter: brightness(1.1);
}

.btn-force-off {
  background: linear-gradient(135deg, #581c87, #a855f7);
  color: #f3e8ff;
  border: 1px solid #6b21a8;
  box-shadow: 0 2px 12px rgba(168, 85, 247, 0.2);
  padding: 6px 13px;
  font-size: 0.74rem;
  white-space: nowrap;
}

.btn-force-off:hover {
  filter: brightness(1.12);
}

.btn-danger {
  background: linear-gradient(135deg, #581c87, #a855f7);
  color: #f3e8ff;
  border: 1px solid #6b21a8;
  box-shadow: 0 2px 12px rgba(168, 85, 247, 0.2);
}

.btn-danger:hover {
  filter: brightness(1.12);
}

.btn-reset {
  background: linear-gradient(135deg, #be123c, #f43f5e);
  color: #ffe4e6;
  border: 1px solid #be123c;
  box-shadow: 0 2px 12px rgba(244, 63, 94, 0.2);
}

.btn-reset:hover {
  filter: brightness(1.12);
}

.btn-delete {
  background: linear-gradient(135deg, #7f1d1d, #dc2626);
  color: #fee2e2;
  border: 1px solid #991b1b;
  box-shadow: 0 2px 12px rgba(220, 38, 38, 0.2);
}

.btn-delete:hover {
  filter: brightness(1.12);
}

.btn-accent {
  background: linear-gradient(135deg, var(--accentD), var(--accent2));
  color: #e0f2fe;
  border: 1px solid var(--accentD);
  box-shadow: 0 2px 12px rgba(56, 189, 248, 0.18);
}

.btn-accent:hover {
  filter: brightness(1.1);
}

.btn-purple {
  background: linear-gradient(135deg, #4a1d96, #7c3aed);
  color: #ede9fe;
  border: 1px solid #4a1d96;
  box-shadow: 0 2px 12px rgba(192, 132, 252, 0.15);
}

.btn-purple:hover {
  filter: brightness(1.1);
}

.btn-ghost {
  background: var(--bg3);
  color: var(--text3);
  border: 1px solid var(--border2);
}

.btn-ghost:hover {
  background: var(--bg4);
  color: var(--text);
}

.btn-row {
  display: flex;
  gap: 8px;
}

.btn-row .btn {
  flex: 1;
}

/* ФОРМЫ */
.form-group {
  margin-bottom: 12px;
}

.form-label {
  display: block;
  font-size: 0.72rem;
  font-weight: 700;
  text-transform: uppercase;
  letter-spacing: 0.08em;
  color: var(--text2);
  margin-bottom: 5px;
}

.input-wrap {
  position: relative;
}

.form-input {
  width: 100%;
  background: var(--bg3);
  border: 1px solid var(--border2);
  border-radius: var(--radius-xs);
  color: var(--text);
  font-size: 0.9rem;
  padding: 9px 12px;
  outline: none;
  transition: border-color var(--tr), box-shadow var(--tr);
  font-family: inherit;
  -webkit-appearance: none;
}

.form-input:focus {
  border-color: var(--accent);
  box-shadow: 0 0 0 3px rgba(56, 189, 248, 0.1);
}

.form-input::placeholder {
  color: var(--text2);
  opacity: 0.55;
}

.form-input.pr {
  padding-right: 40px;
}

.eye-btn {
  position: absolute;
  right: 9px;
  top: 50%;
  transform: translateY(-50%);
  background: none;
  border: none;
  color: var(--text2);
  cursor: pointer;
  font-size: 15px;
  padding: 3px;
  line-height: 1;
  transition: color var(--tr);
}

.eye-btn:hover {
  color: var(--text);
}

.form-actions {
  display: flex;
  justify-content: flex-end;
  margin-top: 10px;
}

/* QR-КОД */
.qr-wrap {
  display: flex;
  flex-direction: column;
  align-items: center;
  gap: 12px;
  padding: 4px 0 8px;
}
.qr-img {
  width: 180px;
  height: 180px;
  background: #fff;
  border-radius: var(--radius-s);
  padding: 8px;
  display: flex;
  align-items: center;
  justify-content: center;
}
.qr-img img {
  width: 100%;
  height: 100%;
}
.qr-img.loading {
  background: var(--bg3);
  border: 1px dashed var(--border2);
  color: var(--text2);
  font-size: 0.75rem;
}
.qr-btns {
  display: flex;
  gap: 8px;
  width: 100%;
}
.qr-btns .btn { flex: 1; }

/* ФАЙЛОВЫЙ МЕНЕДЖЕР */
.file-list { display: flex; flex-direction: column; gap: 3px; margin-bottom: 10px; }
.file-item {
  display: flex;
  align-items: center;
  gap: 7px;
  padding: 7px 10px;
  background: var(--bg3);
  border: 1px solid var(--border);
  border-radius: var(--radius-xs);
}
.file-name {
  flex: 1;
  font-size: 0.8rem;
  color: var(--accent);
  text-decoration: none;
  white-space: nowrap;
  overflow: hidden;
  text-overflow: ellipsis;
}

.file-size { font-size: 0.7rem; color: var(--text2); white-space: nowrap; flex-shrink: 0; }

.file-del {
  background: none; border: none; cursor: pointer;
  color: var(--red); opacity: 0.6; font-size: 14px; padding: 2px 4px;
  border-radius: 4px; transition: opacity var(--tr);
  line-height: 1; flex-shrink: 0;
}

.file-del:hover { opacity: 1; }
.storage-bar { margin: 8px 0; }
.storage-meta { display: flex; justify-content: space-between; font-size: 0.72rem; color: var(--text2); margin-bottom: 4px; }
.storage-track { width: 100%; height: 4px; background: var(--bg4); border-radius: 2px; overflow: hidden; }
.storage-fill { height: 100%; background: linear-gradient(90deg, var(--accent2), var(--accent)); border-radius: 2px; transition: width 0.4s; }

/* НАСТРОЙКИ */
.settings-grid {
  display: grid;
  grid-template-columns: 1fr 1fr;
  gap: 10px;
}

.settings-grid .form-label {
  font-size: 0.6rem;
  letter-spacing: 0.04em;
}

.settings-grid {
  display: grid;
  grid-template-columns: 1fr 1fr;
  gap: 10px;
}

.settings-grid .form-label {
  font-size: 0.6rem;
  letter-spacing: 0.04em;
}

/* ЧЕКБОКС CHACHA */
.chacha-toggle {
  display: flex;
  align-items: center;
  gap: 10px;
  cursor: pointer;
  user-select: none;
  margin: 10px 0 4px;
  width: fit-content;
}

.chacha-toggle input[type="checkbox"] {
  display: none;
}

.chacha-toggle-box {
  width: 36px;
  height: 20px;
  border-radius: 10px;
  background: var(--bg4);
  border: 1px solid var(--border2);
  position: relative;
  flex-shrink: 0;
  transition: background 0.2s, border-color 0.2s;
}

.chacha-toggle-box::after {
  content: '';
  position: absolute;
  top: 2px;
  left: 2px;
  width: 14px;
  height: 14px;
  border-radius: 50%;
  background: var(--text2);
  transition: transform 0.2s, background 0.2s;
}

.chacha-toggle input:checked + .chacha-toggle-box {
  background: var(--accent2);
  border-color: var(--accent);
}

.chacha-toggle input:checked + .chacha-toggle-box::after {
  transform: translateX(16px);
  background: #fff;
}

.chacha-toggle-text {
  font-size: 0.83rem;
  font-weight: 600;
  color: var(--text3);
  transition: color 0.2s;
}

.chacha-toggle input:checked ~ .chacha-toggle-text {
  color: var(--accent);
}

/* OTA */
.ota-lbl {
  display: flex;
  align-items: center;
  justify-content: center;
  gap: 7px;
  background: linear-gradient(135deg, #065f46, #059669);
  border: 1px solid #047857;
  border-radius: var(--radius-s);
  color: #d1fae5;
  font-size: 0.85rem;
  font-weight: 600;
  padding: 11px 18px;
  cursor: pointer;
  transition: all var(--tr);
  width: 100%;
  font-family: inherit;
  letter-spacing: 0.02em;
}

.ota-lbl:hover {
  filter: brightness(1.12);
}

.ota-lbl input[type=file] {
  display: none;
}

.progress-wrap {
  display: none;
  flex-direction: column;
  gap: 5px;
  margin-top: 10px;
}

.progress-wrap.show {
  display: flex;
}

.progress-track {
  width: 100%;
  height: 6px;
  background: var(--bg4);
  border-radius: 3px;
  overflow: hidden;
}

.progress-fill {
  height: 100%;
  width: 0%;
  background: linear-gradient(90deg, var(--accent2), var(--accent));
  border-radius: 3px;
  transition: width 0.3s ease;
}

.progress-lbl {
  font-size: 0.72rem;
  color: var(--text2);
  text-align: center;
}

/* ТАБЛИЦА ИНФОРМАЦИИ */
.info-group-label {
  font-size: 0.68rem;
  font-weight: 700;
  text-transform: uppercase;
  letter-spacing: 0.13em;
  color: var(--text2);
  padding: 14px 0 6px;
  display: flex;
  align-items: center;
  gap: 8px;
}

.info-group-label:first-child {
  padding-top: 0;
}

.info-group-label::before,
.info-group-label::after {
  content: '';
  flex: 1;
  height: 1px;
  background: var(--border);
}

.info-row {
  display: flex;
  justify-content: space-between;
  align-items: center;
  padding: 7px 0;
  border-bottom: 1px solid rgba(30, 45, 71, 0.7);
  gap: 10px;
}

.info-row:last-child {
  border-bottom: none;
}

.info-key {
  color: var(--text2);
  font-size: 0.83rem;
  flex-shrink: 0;
}

.info-val {
  font-size: 0.85rem;
  font-weight: 600;
  color: var(--text);
  text-align: right;
  word-break: break-all;
}

.info-val.c-accent {
  color: var(--accent);
}

.info-val.c-green {
  color: var(--green);
}

.info-val.c-yellow {
  color: var(--yellow);
}

.rssi-wrap {
  display: inline-flex;
  align-items: center;
  gap: 7px;
}

.rssi-bars {
  display: flex;
  align-items: flex-end;
  gap: 2px;
  height: 13px;
}

.rssi-bar {
  width: 4px;
  border-radius: 1px;
  background: var(--bg4);
  transition: background var(--tr);
}

.rssi-bar.b1 {
  height: 4px;
}

.rssi-bar.b2 {
  height: 7px;
}

.rssi-bar.b3 {
  height: 10px;
}

.rssi-bar.b4 {
  height: 13px;
}

.rssi-bar.lit {
  background: var(--green);
}

/* БАННЕР ОТКЛЮЧЕНИЯ */
.offline-banner {
  display: none;
  position: fixed;
  bottom: 16px;
  left: 50%;
  transform: translateX(-50%);
  background: #1c0a0a;
  border: 1px solid var(--red);
  color: var(--red);
  font-size: 0.78rem;
  font-weight: 700;
  padding: 9px 20px;
  border-radius: 40px;
  box-shadow: 0 4px 20px rgba(248, 113, 113, 0.25);
  z-index: 999;
  white-space: nowrap;
  animation: slideup 0.25s ease;
}

@keyframes slideup {
  from {
    opacity: 0;
    transform: translateX(-50%) translateY(8px)
  }

  to {
    opacity: 1;
    transform: translateX(-50%) translateY(0)
  }
}

.offline-banner.show {
  display: block;
}

/* ВСПЛЫВАЮЩИЕ УВЕДОМЛЕНИЯ */
.toast {
  position: fixed;
  bottom: 16px;
  left: 50%;
  transform: translateX(-50%);
  background: var(--bg3);
  border: 1px solid var(--border2);
  color: var(--text);
  font-size: 0.8rem;
  font-weight: 600;
  padding: 9px 18px;
  border-radius: 40px;
  box-shadow: var(--shadow);
  z-index: 998;
  opacity: 0;
  pointer-events: none;
  transition: opacity 0.25s, transform 0.25s;
  white-space: nowrap;
}

.toast.show {
  opacity: 1;
}

/* МОДАЛЬНОЕ ОКНО */
.modal-overlay {
  display: none;
  position: fixed;
  inset: 0;
  background: rgba(0, 0, 0, 0.7);
  z-index: 900;
  align-items: center;
  justify-content: center;
  padding: 20px;
  backdrop-filter: blur(4px);
}

.modal-overlay.show {
  display: flex;
}

.modal-box {
  background: var(--bg2);
  border: 1px solid var(--border2);
  border-radius: var(--radius);
  padding: 22px 20px 18px;
  max-width: 310px;
  width: 100%;
  box-shadow: 0 8px 48px rgba(0, 0, 0, 0.7);
  animation: modalin 0.18s ease;
}

@keyframes modalin {
  from {
    opacity: 0;
    transform: scale(0.93)
  }

  to {
    opacity: 1;
    transform: scale(1)
  }
}

.modal-title {
  font-size: 0.95rem;
  font-weight: 700;
  margin-bottom: 7px;
}

.modal-text {
  font-size: 0.83rem;
  color: var(--text3);
  line-height: 1.5;
  margin-bottom: 18px;
}

.modal-actions {
  display: flex;
  gap: 8px;
  justify-content: flex-end;
}

/* АДАПТИВНОСТЬ */
@media (max-width: 360px) {
  .tabs-nav button {
    font-size: 0.74rem;
    padding: 8px 3px;
  }

  .card-body {
    padding: 13px 13px;
  }

  .pc-widget {
    padding: 14px 14px 10px;
    gap: 8px;
  }

  .temp-row {
    padding: 0 14px 13px;
  }

  .status-badge {
    width: 130px;
    min-width: 130px;
    max-width: 130px;
  }

  .temp-badge {
    width: 130px;
    min-width: 130px;
    max-width: 130px;
  }

  .btn-power {
    font-size: 1rem;
    padding: 18px 10px;
  }
}

@media (max-width: 420px) {
  .btn-power {
    font-size: 0.85rem !important;
    padding: 14px 10px !important;
  }
  .status-badge {
    width: 155px;
    min-width: 155px;
    max-width: 155px;
  }
  .temp-badge {
    width: 155px;
    min-width: 155px;
    max-width: 155px;
  }
}

@media (max-width: 360px) {
  .btn-power {
    font-size: 0.78rem !important;
    padding: 12px 8px !important;
  }
}
  </style>
</head>

<body>
  <div class="wrap">

    <!-- СТАТУС -->
    <div class="status-bar">
      <div class="ws-pill disconnected" id="wsPill">
        <span class="ws-dot"></span>
        <span id="wsText">Wake-On-ESP</span>
      </div>
    </div>

    <!-- ВКЛАДКИ -->
    <nav class="tabs-nav">
      <button class="active" onclick="openTab('control',this)">Управление</button>
      <button onclick="openTab('settings',this)">Настройки</button>
      <button onclick="openTab('info',this)">Информация</button>
    </nav>

    <!-- ВКЛАДКА: УПРАВЛЕНИЕ -->
    <div class="tab-panel active" id="tab-control">
      <div class="sec-head">
        <span class="sec-head-line"></span>
        <span class="sec-head-title">Управление ПК</span>
        <span class="sec-head-line r"></span>
      </div>

      <div class="card">
        <!-- Строка 1: статус + кнопка питания -->
        <div class="pc-widget">
          <div class="status-badge">
            <span class="pc-led off" id="pcLed"></span>
            <div class="pc-info">
              <div class="pc-info-label">Состояние ПК</div>
              <div class="pc-info-state off" id="pcState">OFF</div>
              <div class="pc-info-sub" id="pcSub">Питание отсутствует</div>
            </div>
          </div>
          <div class="btn-power-wrap">
            <button class="btn btn-power" id="btnPower" onclick="handlePower()">
              <span id="btnIcon">&#9654;</span>
              <span id="btnText">Включить</span>
            </button>
          </div>
        </div>

        <!-- Строка 2: температура + Force Off -->
        <div class="temp-row">
          <div class="temp-badge">
            <div class="temp-badge-icon">
              <svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="#38bdf8" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
                <path d="M14 14.76V3.5a2.5 2.5 0 0 0-5 0v11.26a4.5 4.5 0 1 0 5 0z"/>
              </svg>
            </div>
            <div class="temp-badge-info">
              <div class="temp-badge-label">В корпусе ПК</div>
              <div class="temp-badge-val" id="tempVal">&#8212; &#176;C</div>
            </div>
          </div>
          <div class="force-off-wrap">
            <button class="btn btn-force-off" onclick="doForceOff()">Force Off</button>
          </div>
        </div>
      </div>
    </div>

    <!-- ВКЛАДКА: НАСТРОЙКИ -->
    <div class="tab-panel" id="tab-settings">
      <div class="sec-head">
        <span class="sec-head-line"></span>
        <span class="sec-head-title">Настройки</span>
        <span class="sec-head-line r"></span>
      </div>

      <!-- ChaCha QR-КОД -->
      <div class="card">
        <div class="card-body">
          <div class="card-label" style="color:var(--orange);">ChaCha API ключ</div>
          <div class="qr-wrap">
            <div class="qr-img loading" id="qrWrap">
              <span id="qrStatus">Загрузка QR...</span>
            </div>
            <div class="qr-btns">
              <button class="btn btn-ghost btn-sm" onclick="copyChaChaKey()">
                <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><rect x="9" y="9" width="13" height="13" rx="2"/><path d="M5 15H4a2 2 0 0 1-2-2V4a2 2 0 0 1 2-2h9a2 2 0 0 1 2 2v1"/></svg>
                Скопировать ключ
              </button>
              <button class="btn btn-reset btn-sm" onclick="confirmAction('Заменить ключ?','Старый ключ будет удалён. Все подключённые приложения потеряют доступ и потребуют новый ключ.',replaceChaChaKey,'reset')">
                <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M23 4v6h-6"/><path d="M20.49 15a9 9 0 1 1-2.12-9.36L23 10"/></svg>
                Заменить ключ
              </button>
            </div>
          </div>
        </div>
      </div>

      <!-- ФАЙЛОВЫЙ МЕНЕДЖЕР -->
      <div class="card">
        <div class="card-body">
          <div class="card-label">Файловая система</div>
          <div class="file-list" id="fileList">
            <div style="color:var(--text2);font-size:0.8rem;text-align:center;padding:8px 0">Загрузка...</div>
          </div>
          <div class="storage-bar">
            <div class="storage-meta">
              <span>Занято: <b id="fsUsed">—</b></span>
              <span>Всего: <b id="fsTotal">—</b></span>
            </div>
            <div class="storage-track"><div class="storage-fill" id="fsFill" style="width:0%"></div></div>
          </div>
          <label class="ota-lbl" style="background:linear-gradient(135deg,#1e3a5f,#1d4ed8);border-color:#1e3a5f;">
            <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M21 15v4a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2v-4"/><polyline points="17 8 12 3 7 8"/><line x1="12" y1="3" x2="12" y2="15"/></svg>
            Загрузить файл
            <input type="file" multiple onchange="uploadToFS(this)">
          </label>
        </div>
      </div>

      <!-- ПАРАМЕТРЫ УПРАВЛЕНИЯ -->
      <div class="card">
        <div class="card-body">
          <div class="card-label" style="color:var(--yellow);">Параметры управления</div>
          <div class="settings-grid">
            <div class="form-group">
                <label class="form-label" for="cfgOptoPower">Время нажатия Вкл./Выкл, мс</label>
                <input class="form-input" type="number" id="cfgOptoPower" min="100" max="10000" placeholder="500">
            </div>
            <div class="form-group">
                <label class="form-label" for="cfgOptoReset">Время нажатия FORCE OFF, мс</label>
                <input class="form-input" type="number" id="cfgOptoReset" min="1000" max="30000" placeholder="5010">
            </div>
            <div class="form-group">
                <label class="form-label" for="cfgChachaPort">Порт ChaCha API</label>
                <input class="form-input" type="number" id="cfgChachaPort" min="1024" max="65535" placeholder="8888">
            </div>
            <div class="form-group">
                <label class="form-label" for="cfgTempCorr">Коррекция темп., °C</label>
                <input class="form-input" type="number" id="cfgTempCorr" step="0.001" min="-10" max="10" placeholder="-1.0">
            </div>
        </div>
        <label class="chacha-toggle" id="chachaToggleLabel">
            <input type="checkbox" id="cfgChachaEnabled" onchange="updateChachaToggle()">
            <span class="chacha-toggle-box"></span>
            <span class="chacha-toggle-text">Включить ChaCha API</span>
        </label>
        <div class="form-actions">
            <button class="btn btn-accent btn-sm" onclick="saveRtCfg()">Применить &#10003;</button>
        </div>
        </div>
      </div>

      <!-- WIFI ПОДКЛЮЧЕНИЕ -->
      <div class="card">
        <div class="card-body">
          <div class="card-label" style="color:var(--accent);">WiFi подключение</div>
          <form onsubmit="return false;" autocomplete="on">
            <div class="form-group">
              <label class="form-label" for="inSSID">SSID</label>
              <input class="form-input" type="text" id="inSSID" name="ssid" autocomplete="username" placeholder="1&#8211;32 символов" maxlength="32">
            </div>
            <div class="form-group">
              <label class="form-label" for="inWPass">Пароль</label>
              <div class="input-wrap">
                <input class="form-input pr" type="password" id="inWPass" name="password" autocomplete="current-password" placeholder="8&#8211;64 символов" maxlength="64">
                <button class="eye-btn" type="button" tabindex="-1" onclick="toggleEye(this,'inWPass')" aria-label="Показать пароль">
                  <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
                    <path d="M1 12s4-8 11-8 11 8 11 8-4 8-11 8-11-8-11-8z"/><circle cx="12" cy="12" r="3"/>
                  </svg>
                </button>
              </div>
            </div>
            <div class="form-actions">
              <button type="button" class="btn btn-accent btn-sm" onclick="saveWiFi()">Сохранить &#10003;</button>
            </div>
          </form>
        </div>
      </div>

      <!-- WEB АВТОРИЗАЦИЯ -->
      <div class="card">
        <div class="card-body">
          <div class="card-label" style="color:var(--purple);">WEB авторизация</div>
          <form onsubmit="return false;" autocomplete="on">
            <div class="form-group">
              <label class="form-label" for="inLogin">Логин</label>
              <input class="form-input" type="text" id="inLogin" name="username" autocomplete="username" placeholder="2&#8211;32 символов" maxlength="32">
            </div>
            <div class="form-group">
              <label class="form-label" for="inWAuth">Пароль</label>
              <div class="input-wrap">
                <input class="form-input pr" type="password" id="inWAuth" name="password" autocomplete="current-password" placeholder="4&#8211;32 символов" maxlength="32">
                <button class="eye-btn" type="button" tabindex="-1" onclick="toggleEye(this,'inWAuth')" aria-label="Показать пароль">
                  <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
                    <path d="M1 12s4-8 11-8 11 8 11 8-4 8-11 8-11-8-11-8z"/><circle cx="12" cy="12" r="3"/>
                  </svg>
                </button>
              </div>
            </div>
            <div class="form-actions">
              <button type="button" class="btn btn-purple btn-sm" onclick="saveWebAuth()">Сохранить &#10003;</button>
            </div>
          </form>
        </div>
      </div>

      <!-- ОБСЛУЖИВАНИЕ ESP -->
      <div class="card">
        <div class="card-body">
          <div class="card-label">Обслуживание ESP</div>

          <label class="ota-lbl">
            &#11014;&#65039; Обновить прошивку (OTA)
            <input type="file" accept=".bin" onchange="uploadFirmware(this)">
          </label>
          <div class="progress-wrap" id="otaWrap">
            <div class="progress-track">
              <div class="progress-fill" id="otaFill"></div>
            </div>
            <div class="progress-lbl" id="otaLbl">0%</div>
          </div>

          <hr class="row-sep">

          <div class="btn-row">
            <button class="btn btn-accent btn-sm" onclick="confirmAction('Перезагрузить ESP?','Устройство будет недоступно несколько секунд.',doReboot,'accent')">
              &#128260; Перезагрузить
            </button>
            <button class="btn btn-reset btn-sm" onclick="confirmAction('Сброс настроек?','ESP сбросит настройки WiFi, авторизации и сотрёт FS, затем перейдёт в режим точки доступа (AP).',doReset,'reset')">
              &#9888;&#65039; Сброс
            </button>
          </div>
        </div>
      </div>
    </div>

    <!-- ВКЛАДКА: ИНФОРМАЦИЯ -->
    <div class="tab-panel" id="tab-info">
      <div class="sec-head">
        <span class="sec-head-line"></span>
        <span class="sec-head-title">Информация</span>
        <span class="sec-head-line r"></span>
      </div>

      <div class="card">
        <div class="card-body">

          <div class="info-group-label">Сеть</div>
          <div class="info-row"><span class="info-key">SSID</span><span class="info-val" id="i-ssid">&#8212;</span></div>
          <div class="info-row"><span class="info-key">IP адрес</span><span class="info-val c-accent" id="i-ip">&#8212;</span></div>
          <div class="info-row"><span class="info-key">Маска сети</span><span class="info-val" id="i-mask">&#8212;</span></div>
          <div class="info-row"><span class="info-key">Шлюз</span><span class="info-val" id="i-gw">&#8212;</span></div>
          <div class="info-row"><span class="info-key">MAC адрес ESP</span><span class="info-val" id="i-mac">&#8212;</span></div>
          <div class="info-row">
            <span class="info-key">RSSI</span>
            <span class="info-val c-green">
              <span class="rssi-wrap">
                <span class="rssi-bars">
                  <span class="rssi-bar b1" id="rb1"></span>
                  <span class="rssi-bar b2" id="rb2"></span>
                  <span class="rssi-bar b3" id="rb3"></span>
                  <span class="rssi-bar b4" id="rb4"></span>
                </span>
                <span id="i-rssi">&#8212;</span>
              </span>
            </span>
          </div>

          <div class="info-group-label">Память</div>
          <div class="info-row"><span class="info-key">Свободная куча</span><span class="info-val" id="i-heap">&#8212;</span></div>
          <div class="info-row"><span class="info-key">Фрагментация кучи</span><span class="info-val" id="i-frag">&#8212;</span></div>
          <div class="info-row"><span class="info-key">Размер Flash</span><span class="info-val" id="i-flash">&#8212;</span></div>

          <div class="info-group-label">Система</div>
          <div class="info-row"><span class="info-key">Частота CPU</span><span class="info-val" id="i-cpu">&#8212;</span></div>
          <div class="info-row"><span class="info-key">Дата</span><span class="info-val" id="i-date">&#8212;</span></div>
          <div class="info-row"><span class="info-key">Время</span><span class="info-val" id="i-time">&#8212;</span></div>
          <div class="info-row"><span class="info-key">Время работы ESP</span><span class="info-val" id="i-uptime">&#8212;</span></div>

          <div class="info-group-label">Версия</div>
          <div class="info-row"><span class="info-key">SDK</span><span class="info-val" id="i-sdk">&#8212;</span></div>
          <div class="info-row"><span class="info-key">Ядро ESP</span><span class="info-val" id="i-core">&#8212;</span></div>
          <div class="info-row"><span class="info-key">Дата компиляции</span><span class="info-val" id="i-compile">&#8212;</span></div>
          <div class="info-row"><span class="info-key">Прошивка</span><span class="info-val c-accent" id="i-fw">&#8212;</span></div>

        </div>
      </div>
    </div>

  </div><!-- /wrap -->

  <!-- БАННЕР ОТКЛЮЧЕНИЯ -->
  <div class="offline-banner" id="offlineBanner">&#128683; Wake-On-ESP недоступен</div>

  <!-- ВСПЛЫВАЮЩИЕ УВЕДОМЛЕНИЯ -->
  <div class="toast" id="toast"></div>

  <!-- МОДАЛЬНОЕ ОКНО -->
  <div class="modal-overlay" id="modalOverlay">
    <div class="modal-box">
      <div class="modal-title" id="modalTitle"></div>
      <div class="modal-text" id="modalText"></div>
      <div class="modal-actions">
        <button class="btn btn-ghost btn-sm" onclick="closeModal()">Отмена</button>
        <button class="btn btn-danger btn-sm" id="confirmBtn" onclick="confirmYes()">Подтвердить</button>
      </div>
    </div>
  </div>

  <script>
// ГЛОБАЛЬНОЕ СОСТОЯНИЕ
var pcOn = false;
var ws = null;
var wsTimer = null;
var _modalCb = null;
var _toastT = null;
var _modalBtnClass = 'btn-danger';
var _wsPingTimer = null;
var _wsPongTimer = null;
var _reconnectDelay = 500;

function wsReconnect(delay) {
  clearTimeout(wsTimer);
  wsTimer = setTimeout(function() {
    wsConnect();
  }, delay);
}

// ВКЛАДКИ
function openTab(id, btn) {
  document.querySelectorAll('.tab-panel').forEach(function(p) {
    p.classList.remove('active');
  });
  document.querySelectorAll('.tabs-nav button').forEach(function(b) {
    b.classList.remove('active');
  });
  document.getElementById('tab-' + id).classList.add('active');
  btn.classList.add('active');
  if (id === 'info') wsSend({ cmd: 'get_info' });
  if (id === 'settings') {
    loadChaChaQR();
    loadFS();
    loadRtCfg();
  }
}

//  WEBSOCKET
function wsConnect() {
  var host = location.hostname || '192.168.4.1';
  try {
    ws = new WebSocket('ws://' + host + ':81/');
  } catch (e) {
    setOnline(false);
    wsTimer = setTimeout(wsConnect, 1000);
    return;
  }

  ws.onopen = function() {
    setOnline(true);
    clearTimeout(wsTimer);
    _reconnectDelay = 500;   // Сбрасывает задержку при успешном подключении
    wsSend({ cmd: 'get_status' });
    startPing();
  };

  ws.onclose = function() {
    stopPing();
    setOnline(false);
    // Первая попытка через 500мс, затем каждые 2 сек
    clearTimeout(wsTimer);
    wsTimer = setTimeout(function() { wsReconnect(500); }, 500);
  };

  ws.onerror = function() {};

  ws.onmessage = function(e) {
    // Любое входящее сообщение — связь жива, сбрасывает таймер pong
    clearTimeout(_wsPongTimer);
    try { handleMsg(JSON.parse(e.data)); } catch (_) {}
  };
}

// Пинг каждые 2 сек, если pong не пришёл за 1.5 сек — считает обрыв
function startPing() {
  stopPing();
  _wsPingTimer = setInterval(function() {
    if (!ws || ws.readyState !== 1) return;
    // Ждёт любого ответа 1.5 сек
    _wsPongTimer = setTimeout(function() {
      // Нет ответа — помечает offline и закрывает
      setOnline(false);
      if (ws) ws.close();
    }, 1500);
    wsSend({ cmd: 'get_status' });
  }, 2000);
}

function stopPing() {
  clearInterval(_wsPingTimer);
  clearTimeout(_wsPongTimer);
}

function wsSend(obj) {
  if (ws && ws.readyState === 1) ws.send(JSON.stringify(obj));
}

// ВХОДЯЩИЕ СООБЩЕНИЯ
function handleMsg(d) {
  switch (d.type) {

    case 'status':
      setPcOn(d.pc);
      setTemp(d.temp);
      break;

    case 'temp':
      setTemp(d.val);
      break;

    case 'info':
      applyInfo(d);
      break;

      // Динамическое обновление RSSI, heap и фрагментации без перезапроса всей инфы
    case 'dyn_info':
      applyDynInfo(d);
      break;

    case 'toast':
      showToast(d.msg);
      break;

    case 'rtcfg':
      if (d.optoPower     !== undefined) document.getElementById('cfgOptoPower').value    = d.optoPower;
      if (d.optoReset     !== undefined) document.getElementById('cfgOptoReset').value    = d.optoReset;
      if (d.chachaPort    !== undefined) document.getElementById('cfgChachaPort').value   = d.chachaPort;
      if (d.tempCorr      !== undefined) document.getElementById('cfgTempCorr').value     = d.tempCorr;
      if (d.chachaEnabled !== undefined) document.getElementById('cfgChachaEnabled').checked = d.chachaEnabled;
    break;

    case 'reload':
      showToast('Перезагрузка...');
      setTimeout(function() {
        location.reload();
      }, 8000);
      break;
  }
}

// ОНЛАЙН / ОФЛАЙН
function setOnline(on) {
  var pill = document.getElementById('wsPill');
  var banner = document.getElementById('offlineBanner');
  pill.className = 'ws-pill ' + (on ? 'connected' : 'disconnected');
  banner.classList.toggle('show', !on);
}

// СТАТУС ПК
function setPcOn(on) {
  pcOn = on;
  var led = document.getElementById('pcLed');
  var state = document.getElementById('pcState');
  var sub = document.getElementById('pcSub');
  var btn = document.getElementById('btnPower');
  var icon = document.getElementById('btnIcon');
  var text = document.getElementById('btnText');
  if (on) {
    led.className = 'pc-led on';
    state.className = 'pc-info-state on';
    state.textContent = 'ON';
    sub.textContent = 'Питание активно';
    btn.classList.add('is-on');
    icon.innerHTML = '<span class="pause-icon"><span></span><span></span></span>';
    text.textContent = 'Выключить';
  } else {
    led.className = 'pc-led off';
    state.className = 'pc-info-state off';
    state.textContent = 'OFF';
    sub.textContent = 'Питание отсутствует';
    btn.classList.remove('is-on');
    icon.innerHTML = '&#9654;';
    text.textContent = 'Включить';
  }
}

// ТЕМПЕРАТУРА
// val === null → датчик не отвечал, val < -50 → ошибка чтения, иначе нормальное значение
function setTemp(val) {
  var el = document.getElementById('tempVal');
  if (val === null || val === undefined || val < -50) {
    el.textContent = 'Датчик не подключен';
    el.style.fontSize = '0.72rem';
    el.classList.add('no-sensor');
  } else {
    el.textContent = val.toFixed(1) + ' \u00B0C';
    el.style.fontSize = '';
    el.classList.remove('no-sensor');
  }
}

// ДЕЙСТВИЯ → КОМАНДЫ ДЛЯ ESP
// Вкл / Выкл ПК
function handlePower() {
  wsSend({
    cmd: 'pwr_sw'
  });
}

function doForceOff() {
  confirmAction(
    'Жёсткое выключение?',
    'ПК будет принудительно выключен. Несохранённые данные могут быть потеряны.',
    function() {
      console.log('Force Off: отправляем pwr_res');
      wsSend({ cmd: 'pwr_res' });
    },
    'reset'
  );
}

// Сохранение WiFi настроек
// Отправляет на ESP, который сохраняет через lcCfg и перезагружается
function saveWiFi() {
  var s = document.getElementById('inSSID').value.trim();
  var p = document.getElementById('inWPass').value;
  if (!s || s.length < 1 || s.length > 32) {
    showToast('\u274C Введите корректный SSID (1\u201332 символа)');
    return;
  }
  // Пустой пароль допустим для открытых сетей
  if (p.length > 0 && p.length < 8) {
    showToast('\u274C Пароль WiFi: минимум 8 символов');
    return;
  }
  confirmAction(
    'Сохранить WiFi?',
    'ESP перезагрузится и подключится к сети "' + s + '".',
    function() {
      wsSend({
        cmd: 'set_wifi',
        ssid: s,
        pass: p
      });
    },
    'accent'
  );
}

// Сохранение логина/пароля от WEB
// Хранится в lcCfg.webLogin / lcCfg.webPass — совместимо с LightConnect
function saveWebAuth() {
  var l = document.getElementById('inLogin').value.trim();
  var p = document.getElementById('inWAuth').value;
  if (l.length < 2 || l.length > 32) {
    showToast('\u274C Логин: 2\u201332 символа');
    return;
  }
  if (p.length < 4 || p.length > 32) {
    showToast('\u274C Пароль: 4\u201332 символа');
    return;
  }
  wsSend({
    cmd: 'set_auth',
    login: l,
    pass: p
  });
}

// Перезагрузка ESP
function doReboot() {
  wsSend({
    cmd: 'reboot'
  });
}

// Сброс настроек (очистка сохранённых данных + режим AP)
function doReset() {
  wsSend({
    cmd: 'reset'
  });
}

// CHACHA
function loadChaChaQR() {
  var wrap = document.getElementById('qrWrap');
  wrap.classList.add('loading');
  wrap.innerHTML = '<span id="qrStatus">Загрузка QR...</span>';
  var img = new Image();
  img.onload = function() {
    wrap.classList.remove('loading');
    wrap.innerHTML = '';
    img.style.cssText = 'display:block;width:164px;height:164px;';
    wrap.appendChild(img);
  };
  img.onerror = function() {
    wrap.classList.add('loading');
    wrap.innerHTML = '<span id="qrStatus">QR не найден</span>';
  };
  img.src = '/chacha-qr?' + Date.now();
}

function copyChaChaKey() {
  fetch('/chacha-key', { credentials: 'same-origin' })
    .then(function(r){ return r.text(); })
    .then(function(key) {
      if (navigator.clipboard && navigator.clipboard.writeText) {
        navigator.clipboard.writeText(key).then(function() {
          showToast('\u2713 Ключ скопирован');
        });
      } else {
        // Резервный метод для старых браузеров
        var ta = document.createElement('textarea');
        ta.value = key;
        ta.style.position = 'fixed';
        ta.style.opacity = '0';
        document.body.appendChild(ta);
        ta.select();
        document.execCommand('copy');
        document.body.removeChild(ta);
        showToast('\u2713 Ключ скопирован');
      }
    })
    .catch(function(){ showToast('\u274C Ошибка копирования'); });
}

function replaceChaChaKey() {
  fetch('/chacha-newkey', { method: 'POST', credentials: 'same-origin' })
    .then(function(r) {
      if (r.ok) {
        showToast('\u2713 Новый ключ сгенерирован');
        setTimeout(loadChaChaQR, 800);
      } else {
        showToast('\u274C Ошибка: ' + r.status);
      }
    })
    .catch(function(){ showToast('\u274C Ошибка сети'); });
}

// ФАЙЛОВЫЙ МЕНЕДЖЕР
function loadFS() {
  fetch('/fs-list', { credentials: 'same-origin' })
    .then(function(r){ return r.json(); })
    .then(function(data) {
      var files   = data.files;
      var fsTotal = data.total;
      var fsUsed  = data.used;

      var list = document.getElementById('fileList');
      list.innerHTML = '';

      if (!files.length) {
        list.innerHTML = '<div style="color:var(--text2);font-size:0.8rem;text-align:center;padding:8px 0">Файлов нет</div>';
      } else {
        files.forEach(function(f) {
          var item = document.createElement('div');
          item.className = 'file-item';
          var kb = (f.size / 1024).toFixed(1);
          item.innerHTML =
            '<a class="file-name" href="' + f.name + '" target="_blank">' + f.name + '</a>' +
            '<span class="file-size">' + kb + ' kB</span>' +
            '<button class="file-del" onclick="deleteFile(\'' + f.name + '\')" title="Удалить">&#10005;</button>';
          list.appendChild(item);
        });
      }

      var pct = fsTotal > 0 ? Math.round(fsUsed / fsTotal * 100) : 0;
      document.getElementById('fsUsed').textContent  = (fsUsed  / 1024).toFixed(1) + ' kB';
      document.getElementById('fsTotal').textContent = (fsTotal / 1024).toFixed(1) + ' kB';
      document.getElementById('fsFill').style.width  = Math.min(pct, 100) + '%';
    })
    .catch(function() {
      document.getElementById('fileList').innerHTML =
        '<div style="color:var(--red);font-size:0.8rem;text-align:center;padding:8px 0">Ошибка загрузки</div>';
    });
}

function deleteFile(name) {
  confirmAction(
    'Удалить файл?',
    '"' + name + '" будет удалён безвозвратно.',
    function() {
      fetch('/fs-delete?name=' + encodeURIComponent(name), {
        method: 'POST',
        credentials: 'same-origin'
      })
        .then(function(r) {
          if (r.ok) { showToast('\u2713 Удалено'); loadFS(); }
          else showToast('\u274C Ошибка удаления');
        })
        .catch(function(){ showToast('\u274C Ошибка сети'); });
    },
    'delete'
  );
}

function uploadToFS(inp) {
  if (!inp.files.length) return;
  showToast('\u2713 Загрузка...');
  var fd = new FormData();
  for (var i = 0; i < inp.files.length; i++) fd.append('file', inp.files[i]);
  fetch('/fs-upload', { method: 'POST', body: fd })
    .then(function(r) {
      if (r.ok) { showToast('\u2713 Файлы загружены'); loadFS(); }
      else showToast('\u274C Ошибка загрузки');
    })
    .catch(function(){ showToast('\u274C Ошибка сети'); });
  inp.value = '';
}

// ВРЕМЯ ВЫПОЛНЕНИЯ НАСТРОЙКИ
function loadRtCfg() {
  wsSend({ cmd: 'get_rtcfg' });
}

function updateChachaToggle() {
  // Визуальное обновление происходит автоматически через CSS :checked
  // Функция зарезервирована для возможных будущих действий при смене состояния
}

function saveRtCfg() {
  var op  = parseInt(document.getElementById('cfgOptoPower').value);
  var or_ = parseInt(document.getElementById('cfgOptoReset').value);
  var cp  = parseInt(document.getElementById('cfgChachaPort').value);
  var tc  = parseFloat(document.getElementById('cfgTempCorr').value);
  var ce  = document.getElementById('cfgChachaEnabled').checked;

  if (isNaN(op)  || op  < 100   || op  > 10000) { showToast('\u274C Power SW: 100\u201310000 мс'); return; }
  if (isNaN(or_) || or_ < 1000  || or_ > 30000) { showToast('\u274C Force Off: 1000\u201330000 мс'); return; }
  if (isNaN(cp)  || cp  < 1024  || cp  > 65535) { showToast('\u274C Порт: 1024\u201365535'); return; }
  if (isNaN(tc)  || tc  < -10   || tc  > 10)    { showToast('\u274C Коррекция: от -10.0 \u2026 до 10.0 \u00B0C'); return; }

  wsSend({ cmd: 'set_rtcfg', optoPower: op, optoReset: or_, chachaPort: cp, tempCorr: tc, chachaEnabled: ce });
}

// ОБНОВЛЕНИЕ ПРОШИВКИ (OTA)
function uploadFirmware(inp) {
  if (!inp.files.length) return;

  var wrap = document.getElementById('otaWrap');
  var fill = document.getElementById('otaFill');
  var lbl = document.getElementById('otaLbl');

  wrap.classList.add('show');
  fill.style.width = '0%';
  lbl.textContent = 'Подготовка...';

  var fd = new FormData();
  fd.append('firmware', inp.files[0]);

  var x = new XMLHttpRequest();
  x.open('POST', '/ota');

  x.upload.onprogress = function(e) {
    if (e.lengthComputable) {
      var p = Math.round(e.loaded / e.total * 100);
      fill.style.width = p + '%';
      lbl.textContent = 'Загрузка прошивки... ' + p + '%';
    }
  };

  x.onload = function() {
    if (x.status === 200) {
      fill.style.width = '100%';
      lbl.textContent = '\u2713 Готово! Перезагрузка...';
      showToast('\u2713 Прошивка загружена, перезагрузка...');
      setTimeout(function() {
        location.reload();
      }, 8000);
    } else {
      lbl.textContent = '\u274C Ошибка: ' + x.status;
      showToast('\u274C Ошибка OTA');
    }
  };

  x.onerror = function() {
    // Во время перепрошивки соединение обрывается — это нормально
    fill.style.width = '100%';
    lbl.textContent = '\u2713 Прошивка отправлена, перезагрузка...';
    showToast('\uD83D\uDD04 Перезагрузка после OTA...');
    setTimeout(function() {
      location.reload();
    }, 10000);
  };

  x.send(fd);
  inp.value = '';
}

// ИНФОРМАЦИЯ О СИСТЕМЕ
function applyInfo(d) {
  function s(id, v) {
    var e = document.getElementById(id);
    if (e && v !== undefined && v !== null) e.textContent = v;
  }

  s('i-ssid',    d.ssid);
  s('i-ip',      d.ip);
  s('i-mask',    d.mask);
  s('i-gw',      d.gw);
  s('i-mac',     d.mac);
  s('i-heap',    d.heap);
  s('i-frag',    d.frag);
  s('i-flash',   d.flash);
  s('i-cpu',     d.cpu);
  s('i-uptime',  d.uptime);
  s('i-fw',      d.fw);
  s('i-sdk',     d.sdk);
  s('i-core',    d.core);
  s('i-compile', d.compile);

  applyRssi(d.rssi);

  if (d.uptime_sec !== undefined) setUptimeBase(d.uptime_sec);

  // Дата и время клиента
  var now = new Date();
  var dd  = String(now.getDate()).padStart(2, '0');
  var mm  = String(now.getMonth() + 1).padStart(2, '0');
  var yy  = now.getFullYear();
  var hh  = String(now.getHours()).padStart(2, '0');
  var min = String(now.getMinutes()).padStart(2, '0');
  var ss  = String(now.getSeconds()).padStart(2, '0');
  s('i-date', dd + '.' + mm + '.' + yy);
  s('i-time', hh + ':' + min + ':' + ss);
}

// Динамическое обновление RSSI, heap, фрагментации (приходит раз в 2 сек автоматически)
function applyDynInfo(d) {
  applyRssi(d.rssi);

  if (d.heap !== undefined) {
    var e = document.getElementById('i-heap');
    if (e) e.textContent = d.heap;
  }
  if (d.frag !== undefined) {
    var f = document.getElementById('i-frag');
    if (f) f.textContent = d.frag;
  }
}

// RSSI: dBm → проценты + полоски
// -50 dBm → 100%, -75 dBm → 50%, -100 dBm → 0%
function applyRssi(dbm) {
  if (dbm === undefined || dbm === null) return;
  dbm = parseInt(dbm);
  var pct = Math.max(0, Math.min(100, (dbm + 100) * 2));
  var el = document.getElementById('i-rssi');
  if (el) el.textContent = pct + '% (' + dbm + ' dBm)';
  var lv = pct >= 75 ? 4 : pct >= 50 ? 3 : pct >= 25 ? 2 : 1;
  for (var i = 1; i <= 4; i++) {
    var b = document.getElementById('rb' + i);
    if (b) b.classList.toggle('lit', i <= lv);
  }
}

// ВРЕМЯ РАБОТЫ ESP (локальный счётчик, обновляется каждую секунду)
// Реальное значение приходит с ESP при открытии таба, далее обновляется локально без запросов к ESP
var _uptimeBase = 0; // Секунды, полученные с ESP
var _uptimeTs = 0; // Время получения (мс)

function setUptimeBase(seconds) {
  _uptimeBase = seconds;
  _uptimeTs = Date.now();
}

function uptimeTick() {
  if (_uptimeBase === 0 && _uptimeTs === 0) return;
  var elapsed = Math.floor((Date.now() - _uptimeTs) / 1000);
  var total = _uptimeBase + elapsed;
  var d = Math.floor(total / 86400);
  var h = Math.floor((total % 86400) / 3600);
  var m = Math.floor((total % 3600) / 60);
  var sec = total % 60;
  var str = '';
  if (d > 0) str += d + 'д ';
  str += String(h).padStart(2, '0') + ':' +
    String(m).padStart(2, '0') + ':' +
    String(sec).padStart(2, '0');
  var el = document.getElementById('i-uptime');
  if (el) el.textContent = str;
}
setInterval(uptimeTick, 1000);

// ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ИНТЕРФЕЙСА
function toggleEye(btn, id) {
  var inp = document.getElementById(id);
  inp.type = (inp.type === 'password') ? 'text' : 'password';
  var hidden = inp.type === 'password';
  // Глаз открытый / закрытый через SVG
  btn.innerHTML = hidden
    ? '<svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M1 12s4-8 11-8 11 8 11 8-4 8-11 8-11-8-11-8z"/><circle cx="12" cy="12" r="3"/></svg>'
    : '<svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M17.94 17.94A10.07 10.07 0 0 1 12 20c-7 0-11-8-11-8a18.45 18.45 0 0 1 5.06-5.94"/><path d="M9.9 4.24A9.12 9.12 0 0 1 12 4c7 0 11 8 11 8a18.5 18.5 0 0 1-2.16 3.19"/><line x1="1" y1="1" x2="23" y2="23"/></svg>';
}

function showToast(msg) {
  var t = document.getElementById('toast');
  t.innerHTML = msg;
  t.classList.add('show');
  clearTimeout(_toastT);
  _toastT = setTimeout(function() {
    t.classList.remove('show');
  }, 2800);
}

function confirmAction(title, text, cb, btnType) {
  _modalCb = cb;
  _modalBtnClass = (btnType === 'accent') ? 'btn-accent' :
    (btnType === 'reset') ? 'btn-reset' :
    (btnType === 'delete') ? 'btn-delete' : 'btn-danger';
  document.getElementById('modalTitle').textContent = title;
  document.getElementById('modalText').textContent = text;
  var btn = document.getElementById('confirmBtn');
  btn.className = 'btn ' + _modalBtnClass + ' btn-sm';
  document.getElementById('modalOverlay').classList.add('show');
}

function closeModal() {
  document.getElementById('modalOverlay').classList.remove('show');
  _modalCb = null;
}

function confirmYes() {
  var cb = _modalCb;
  closeModal();
  if (typeof cb === 'function') cb();
}

document.getElementById('modalOverlay').addEventListener('click', function(e) {
  if (e.target === this) closeModal();
});

// Автообновление текущего времени клиента каждую секунду
function updateClientTime() {
  var now = new Date();
  var hh  = String(now.getHours()).padStart(2, '0');
  var mm  = String(now.getMinutes()).padStart(2, '0');
  var ss  = String(now.getSeconds()).padStart(2, '0');
  var el = document.getElementById('i-time');
  if (el) el.textContent = hh + ':' + mm + ':' + ss;
}
setInterval(updateClientTime, 1000);

// ИНИЦИАЛИЗАЦИЯ
wsConnect();
  </script>
</body>

</html>
)=====";