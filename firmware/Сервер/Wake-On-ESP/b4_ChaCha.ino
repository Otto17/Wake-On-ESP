// Copyright (c) 2026 Otto
// License: GPL-3.0-or-later (see LICENSE)


//***** ESP_ChaCha API (ЗАЩИЩЁННЫЙ TCP API СЕРВЕР) *****//

// Позволяет управлять устройством из мобильного приложения или программы на ПК по зашифрованному каналу
// Протокол: JSON строки (такой же формат как и в WS, для унификации с приложениями)

// onChaChaMessage Обработчик сообщений, полученных по ChaCha API
void onChaChaMessage(const char* json, uint8_t clientIdx) {
  LOGF("[ChaCha] От клиента #%u: %s\n", clientIdx, json);

  String msg = String(json);
  String cmd = jsonGetStr(msg, "cmd");  // Извлекает команду из входящего JSON сообщения

  // Запрос статуса
  if (cmd == "get_status") {
    chacha.sendTo(clientIdx, buildStatusJson().c_str());  // Отправляет JSON со статусом ПК и температурой
    return;
  }

  // Запрос системной информации
  if (cmd == "get_info") {
    chacha.sendTo(clientIdx, buildInfoJson().c_str());  // Отправляет JSON с полной системной информацией
    return;
  }

  // Вкл./Выкл. ПК
  if (cmd == "pwr_sw") {
    handlePwrSw();
    chacha.sendTo(clientIdx, "{\"type\":\"toast\",\"msg\":\"Power SW\"}");  // Отправляет клиенту подтверждение действия
    return;
  }

  // Force Off
  if (cmd == "pwr_res") {
    handlePwrRes();
    chacha.sendTo(clientIdx, "{\"type\":\"toast\",\"msg\":\"Force Off\"}");
    return;
  }

  // Перезагрузка
  if (cmd == "reboot") {
    chacha.sendTo(clientIdx, "{\"type\":\"toast\",\"msg\":\"Reboot...\"}");  // Отправляет клиенту сообщение о перезагрузке
    delay(200);
    handleReboot();
    return;
  }

  // Неизвестная команда
  chacha.sendTo(clientIdx, "{\"type\":\"error\",\"msg\":\"Unknown command\"}");  // Отправляет сообщение об ошибке, если команда не распознана
}