// Copyright (c) 2026 Otto
// License: GPL-3.0-or-later (see LICENSE)


//***** HTTP СЕРВЕР + WebSocket *****//

// wsSendTXT Отправляет текстовое сообщение по WebSocket одному клиенту
void wsSendTXT(uint8_t num, const String& msg) {
  String tmp = msg;
  wsServer.sendTXT(num, tmp);  // Отправляет сообщение клиенту
}

// wsBroadcastTXT Отправляет текстовое сообщение по WebSocket всем клиентам
void wsBroadcastTXT(const String& msg) {
  String tmp = msg;
  wsServer.broadcastTXT(tmp);  // Отправляет сообщение всем подключённым клиентам
}

// onWsEvent Обработчик событий WebSocket сервера
void onWsEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t length) {
  switch (type) {

    // Обрабатывает новое подключение клиента
    case WStype_CONNECTED:
      {
        IPAddress ip = wsServer.remoteIP(num);  // Получает IP адрес подключившегося клиента
        LOGF("[WS] Клиент #%u: %s\n", num, ip.toString().c_str());
        wsSendTXT(num, buildStatusJson());  // Отправляет ему начальный статус ПК и температуру
        break;
      }

    // Обрабатывает отключение клиента
    case WStype_DISCONNECTED:
      LOGF("[WS] Клиент #%u отключён\n", num);
      break;

    // Обрабатывает входящее текстовое сообщение от клиента
    case WStype_TEXT:
      {
        String msg = String((char*)payload);
        LOGF("[WS] От #%u: %s\n", num, msg.c_str());
        handleWsCommand(num, msg);  // Передаёт сообщение для обработки команд
        break;
      }

    default:
      break;
  }
}

// handleWsCommand Разбирает и выполняет команды, полученные через WebSocket
void handleWsCommand(uint8_t num, const String& msg) {
  String cmd = jsonGetStr(msg, "cmd");  // Извлекает команду из JSON сообщения

  if (cmd == "get_status") {            // Обрабатывает команду запроса статуса
    wsSendTXT(num, buildStatusJson());  // Отправляет JSON со статусом ПК и температурой
    return;
  }

  if (cmd == "get_info") {            // Обрабатывает команду запроса системной информации
    wsSendTXT(num, buildInfoJson());  // Отправляет JSON с полной системной информацией
    return;
  }

  if (cmd == "pwr_sw") {  // Обрабатывает команду включения/выключения ПК
    handlePwrSw();        // Инициирует команду включения/выключения ПК
    return;
  }

  if (cmd == "pwr_res") {  // Обрабатывает команду принудительного выключения ПК
    LOGLN(F("[WS] Команда pwr_res получена"));
    handlePwrRes();  // Инициирует команду принудительного выключения ПК
    return;
  }

  // Обрабатывает запрос на установку новых настроек WiFi
  if (cmd == "set_wifi") {
    String ssid = jsonGetStr(msg, "ssid");  // Извлекает SSID из сообщения
    String pass = jsonGetStr(msg, "pass");  // Извлекает пароль WiFi из сообщения
    if (ssid.length() > 0) {                // Проверяет, что SSID не пустой
      String t1 = "{\"type\":\"toast\",\"msg\":\"Сохраняю...\"}";
      String t2 = "{\"type\":\"reload\"}";
      wsSendTXT(num, t1);  // Отправляет уведомление о сохранении
      wsSendTXT(num, t2);  // Отправляет команду на перезагрузку страницы
      delay(300);
      handleSetWiFi(ssid, pass);  // Устанавливает новые настройки WiFi
    }
    return;
  }

  // Обрабатывает запрос на установку новых учётных данных WEB интерфейса
  if (cmd == "set_auth") {
    String login = jsonGetStr(msg, "login");          // Извлекает логин из сообщения
    String pass = jsonGetStr(msg, "pass");            // Извлекает пароль из сообщения
    if (login.length() >= 2 && pass.length() >= 4) {  // Проверяет минимальную длину логина и пароля
      handleSetAuth(login, pass);                     // Устанавливает новые учётные данные
      String t = "{\"type\":\"toast\",\"msg\":\"✓ Данные сохранены\"}";
      wsSendTXT(num, t);  // Отправляет подтверждение сохранения
    }
    return;
  }

  // Обрабатывает запрос на перезагрузку модуля
  if (cmd == "reboot") {
    String t = "{\"type\":\"reload\"}";
    wsSendTXT(num, t);  // Отправляет команду на перезагрузку страницы
    delay(300);
    ESP.restart();  // Перезагружает ESP
    return;
  }

  // Обрабатывает запрос на сброс всех настроек
  if (cmd == "reset") {
    String t = "{\"type\":\"reload\"}";
    wsSendTXT(num, t);  // Отправляет команду на перезагрузку страницы
    delay(300);
    handleReset();  // Сбрасывает все настройки
    return;
  }

  // Обрабатывает команду получения runtime-настроек
  if (cmd == "get_rtcfg") {
    String s = "{\"type\":\"rtcfg\"";  // Формирует JSON строку с текущими runtime-настройками
    s += ",\"optoPower\":";
    s += rtCfg.optoPower;
    s += ",\"optoReset\":";
    s += rtCfg.optoReset;
    s += ",\"chachaPort\":";
    s += rtCfg.chachaPort;
    s += ",\"tempCorr\":";
    s += String(rtCfg.tempCorr, 2);
    s += ",\"chachaEnabled\":";
    s += rtCfg.chachaEnabled ? "true" : "false";
    s += "}";
    wsSendTXT(num, s);  // Отправляет JSON с runtime-настройками клиенту
    return;
  }

  // Обрабатывает команду сохранения новых runtime-настроек
  if (cmd == "set_rtcfg") {
    String vOP = jsonGetStr(msg, "optoPower");
    String vOR = jsonGetStr(msg, "optoReset");
    String vCP = jsonGetStr(msg, "chachaPort");
    String vTC = jsonGetStr(msg, "tempCorr");
    String vCE = jsonGetStr(msg, "chachaEnabled");

    bool changed = false;  // Флаг для отслеживания изменений в настройках

    if (vOP.length() > 0) {
      uint32_t v = vOP.toInt();
      if (v >= 100 && v <= 10000) {
        rtCfg.optoPower = v;
        changed = true;
      }
    }
    if (vOR.length() > 0) {
      uint32_t v = vOR.toInt();
      if (v >= 1000 && v <= 30000) {
        rtCfg.optoReset = v;
        changed = true;
      }
    }
    bool portChanged = false;
    if (vCP.length() > 0) {
      uint16_t v = vCP.toInt();
      if (v >= 1024 && v <= 65535 && v != rtCfg.chachaPort) {
        rtCfg.chachaPort = v;
        changed = true;
        portChanged = true;
      }
    }
    if (vTC.length() > 0) {
      float v = vTC.toFloat();
      if (v >= -10.0f && v <= 10.0f) {
        rtCfg.tempCorr = v;
        changed = true;
      }
    }

    // Обработка сервера ChaCha (отслеживает реальное изменение)
    bool chachaStateChanged = false;
    if (vCE.length() > 0) {  // Обновляет chachaEnabled, если значение предоставлено
      bool newVal = (vCE == "true");
      if (newVal != rtCfg.chachaEnabled) {
        rtCfg.chachaEnabled = newVal;
        changed = true;
        chachaStateChanged = true;
      }
    }

    // Сохраняет настройки и, если нужно, перезагружает модуль
    if (changed) {
      saveRuntimeCfg();  // Сохраняет обновлённые runtime-настройки
      String t = "{\"type\":\"toast\",\"msg\":\"\\u2713 Настройки сохранены\"}";
      wsSendTXT(num, t);  // Отправляет подтверждение сохранения

      // Перезагрузка только при изменении порта ChaCha или вкл/выкл ChaCha API
      if (portChanged || chachaStateChanged) {
        String t2 = "{\"type\":\"toast\",\"msg\":\"Настройки ChaCha изменены, перезагрузка...\"}";
        wsSendTXT(num, t2);  // Отправляет уведомление о перезагрузке
        delay(500);
        ESP.restart();  // Перезагружает ESP
      }
    }
    return;
  }
}

// wsBroadcastStatus Инициирует рассылку JSON статуса ПК и температуры всем WebSocket клиентам
void wsBroadcastStatus() {
  wsBroadcastTXT(buildStatusJson());
}

// wsBroadcastDynInfo Инициирует рассылку JSON динамической информации всем WebSocket клиентам
void wsBroadcastDynInfo() {
  wsBroadcastTXT(buildDynInfoJson());
}

// buildStatusJson Создаёт JSON строку с текущим статусом ПК и температурой
String buildStatusJson() {
  String s;
  s.reserve(64);  // Резервирует память для оптимизации
  s = F("{\"type\":\"status\",\"pc\":");
  s += (digitalRead(PWR_LED) == HIGH) ? F("true") : F("false");  // Определяет состояние ПК по сигналу PWR_LED
  s += F(",\"temp\":");
  if (tempValid) {
    s += String(tempC, 1);  // Добавляет текущую температуру, если она валидна
  } else {
    s += F("null");  // Указывает, что температура недоступна
  }
  s += '}';
  return s;
}

// buildInfoJson Создаёт JSON строку с полной системной информацией
String buildInfoJson() {
  String s;
  s.reserve(768);  // Резервирует память для оптимизации

  uint32_t uptimeSec = millis() / 1000;
  uint32_t uptimeDays = uptimeSec / 86400;
  uint32_t uptimeHours = (uptimeSec % 86400) / 3600;
  uint32_t uptimeMins = (uptimeSec % 3600) / 60;
  uint32_t uptimeSecs = uptimeSec % 60;
  char uptimeStr[32];

  // Форматирует время работы в: дни, часы, минуты, секунды
  if (uptimeDays > 0) {
    snprintf(uptimeStr, sizeof(uptimeStr), "%lud %02lu:%02lu:%02lu", (unsigned long)uptimeDays, (unsigned long)uptimeHours, (unsigned long)uptimeMins, (unsigned long)uptimeSecs);
  } else {
    snprintf(uptimeStr, sizeof(uptimeStr), "%02lu:%02lu:%02lu", (unsigned long)uptimeHours, (unsigned long)uptimeMins, (unsigned long)uptimeSecs);
  }

  // Фрагментация кучи
#ifdef ESP8266
  String fragStr = String(ESP.getHeapFragmentation()) + "%";
#else
  uint32_t freeHeap = ESP.getFreeHeap();
  uint32_t maxBlock = ESP.getMaxAllocHeap();
  uint8_t fragPct = (freeHeap > 0) ? (uint8_t)(100 - (maxBlock * 100UL / freeHeap)) : 0;
  String fragStr = String(fragPct) + "%";
#endif

  // Версия ядра
#ifdef ESP8266
  String coreVer = String("ESP8266 ") + ESP.getCoreVersion();
#else
  String coreVer = String("ESP32 ") + ESP_ARDUINO_VERSION_MAJOR + "." + ESP_ARDUINO_VERSION_MINOR + "." + ESP_ARDUINO_VERSION_PATCH;
#endif

  s = F("{\"type\":\"info\"");

  s += F(",\"ssid\":\"");
  s += jsonEscape(WiFi.SSID());  // Добавляет текущий SSID
  s += '"';
  s += F(",\"ip\":\"");
  s += WiFi.localIP().toString();  // Добавляет локальный IP адрес
  s += '"';
  s += F(",\"mask\":\"");
  s += WiFi.subnetMask().toString();  // Добавляет маску подсети
  s += '"';
  s += F(",\"gw\":\"");
  s += WiFi.gatewayIP().toString();  // Добавляет маску подсети
  s += '"';
  s += F(",\"mac\":\"");
  s += WiFi.macAddress();  // Добавляет MAC адрес
  s += '"';
  s += F(",\"rssi\":");
  s += WiFi.RSSI();  // Добавляет уровень сигнала WiFi (RSSI)
  s += F(",\"heap\":\"");
  s += String(ESP.getFreeHeap() / 1024.0f, 1);  // Добавляет объём свободной кучи
  s += F(" kB\"");
  s += F(",\"frag\":\"");
  s += fragStr;  // Добавляет процент фрагментации кучи
  s += '"';
  s += F(",\"flash\":\"");
  s += String(ESP.getFlashChipSize() / 1024.0f, 1);  // Добавляет размер флеш-памяти
  s += F(" kB\"");
  s += F(",\"cpu\":\"");
  s += ESP.getCpuFreqMHz();  // Добавляет частоту CPU
  s += F(" MHz\"");
  s += F(",\"uptime\":\"");
  s += uptimeStr;  // Добавляет отформатированную строку времени работы
  s += '"';
  s += F(",\"uptime_sec\":");
  s += uptimeSec;  // Добавляет время работы в секундах
  s += F(",\"fw\":\"");
  s += FW_VERSION;  // Добавляет версию прошивки
  s += '"';
  s += F(",\"sdk\":\"");
  s += ESP.getSdkVersion();  // Добавляет версию SDK
  s += '"';
  s += F(",\"core\":\"");
  s += coreVer;  // Добавляет версию ядра ESP
  s += '"';
  s += F(",\"compile\":\"");
  s += __DATE__;  // Добавляет дату компиляции
  s += ' ';
  s += __TIME__;  // Добавляет время компиляции скетча
  s += '"';
  s += '}';
  return s;
}

// buildDynInfoJson Создаёт JSON строку с динамическими системными полями
String buildDynInfoJson() {
  String s;
  s.reserve(128);  // Резервирует память для оптимизации

#ifdef ESP8266
  String frag = String(ESP.getHeapFragmentation()) + "%";
#else
  uint32_t freeHeap = ESP.getFreeHeap();
  uint32_t maxBlock = ESP.getMaxAllocHeap();
  uint8_t fragPct = (freeHeap > 0) ? (100 - (maxBlock * 100UL / freeHeap)) : 0;
  String frag = String(fragPct) + "%";
#endif

  s = F("{\"type\":\"dyn_info\"");
  s += F(",\"rssi\":");
  s += WiFi.RSSI();  // Добавляет текущий RSSI
  s += F(",\"heap\":\"");
  s += String(ESP.getFreeHeap() / 1024.0f, 1);  // Добавляет свободную кучу
  s += F(" kB\"");
  s += F(",\"frag\":\"");
  s += frag;  // Добавляет фрагментацию кучи
  s += '"';
  s += '}';
  return s;
}

// jsonGetStr Извлекает строковое значение из JSON по ключу
String jsonGetStr(const String& json, const String& key) {
  String sk = "\"" + key + "\":\"";
  int idx = json.indexOf(sk);
  if (idx != -1) {
    int start = idx + sk.length();
    int end = json.indexOf('"', start);
    if (end != -1) return json.substring(start, end);  // Возвращает значение строки в кавычках
  }
  sk = "\"" + key + "\":";
  idx = json.indexOf(sk);
  if (idx != -1) {
    int start = idx + sk.length();
    int end = start;
    while (end < (int)json.length() && json[end] != ',' && json[end] != '}') end++;  // Извлекает значение без кавычек
    return json.substring(start, end);
  }
  return "";  // Возвращает пустую строку, если ключ не найден
}

// jsonEscape Экранирует специальные символы для JSON строки
String jsonEscape(const String& s) {
  String r;
  r.reserve(s.length());  // Резервирует память для потенциально увеличенной строки
  for (uint16_t i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '"') r += F("\\\"");        // Экранирует кавычки
    else if (c == '\\') r += F("\\\\");  // Экранирует обратные слэши
    else if (c == '\n') r += F("\\n");   // Экранирует символы новой строки
    else if (c == '\r') r += F("\\r");   // Экранирует символы возврата каретки
    else r += c;                         // Добавляет остальные символы как есть
  }
  return r;
}