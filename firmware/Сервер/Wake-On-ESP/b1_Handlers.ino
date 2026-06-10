// Copyright (c) 2026 Otto
// License: GPL-3.0-or-later (see LICENSE)


//***** ОБРАБОТЧИКИ КОМАНД (WEB + ChaCha API)*****//

// // handlePwrSw Инициирует короткое нажатие кнопки питания ПК (Вкл./Выкл.)
void handlePwrSw() {
  if (optoState != 0) return;  // Не активирует оптопару, если она уже активна
  activateOpto(1);             // Активирует оптопару в режиме короткого нажатия
  LOGLN(F("[PWR] Команда: Power SW (вкл/выкл)"));
}

// // handlePwrRes Инициирует долгое нажатие кнопки питания ПК (Force Off)
void handlePwrRes() {
  LOGLN(F("[PWR] handlePwrRes вызван"));
  if (optoState != 0) {
    LOGLN(F("[PWR] Оптопара занята, игнорирую"));  // Отказывает в активации, если оптопара уже используется
    return;
  }
  activateOpto(2);  // Активирует оптопару в режиме долгого нажатия
  LOGLN(F("[PWR] Force Off активирован"));
}

// handleSetWiFi Сохраняет новые учётные данные WiFi и перезагружает модуль для их применения
void handleSetWiFi(const String& ssid, const String& pass) {
  ssid.toCharArray(lcCfg.ssid, sizeof(lcCfg.ssid));  // Копирует SSID в структуру настроек LightConnect
  pass.toCharArray(lcCfg.pass, sizeof(lcCfg.pass));  // Копирует пароль WiFi в структуру настроек LightConnect

  saveConfig();  // Сохраняет обновлённые настройки в энергонезависимую память

  LOG(F("[CFG] Новый SSID: "));
  LOGLN(lcCfg.ssid);
  LOGLN(F("[CFG] Сохранено, перезагрузка..."));

  delay(500);
  ESP.restart();  // Перезагружает модуль для применения новых настроек WiFi
}

// handleSetAuth Сохраняет новые учётные данные для доступа к веб-интерфейсу
void handleSetAuth(const String& login, const String& pass) {
  login.toCharArray(lcCfg.webLogin, sizeof(lcCfg.webLogin));
  pass.toCharArray(lcCfg.webPass, sizeof(lcCfg.webPass));

  saveConfig();

  // Обновляет Basic Auth (вступит в силу при следующем запросе к HTTP серверу)
  // httpServer.authenticate() будет брать значения напрямую из lcCfg, поэтому перезапуск не нужен — обновление моментальное
  LOG(F("[CFG] Новый логин: "));
  LOGLN(lcCfg.webLogin);
  LOGLN(F("[CFG] Auth обновлён"));
}

// handleReboot Выполняет перезагрузку ESP
void handleReboot() {
  LOGLN(F("[SYS] Перезагрузка..."));
  delay(300);
  ESP.restart();
}

// handleReset Сбросывает настройки (очищает сохранённые данные и перезагружается в режим AP)
void handleReset() {
  LOGLN(F("[SYS] Сброс настроек..."));

  memset(&lcCfg, 0, sizeof(lcCfg));  // Заполняет lcCfg нулями для очистки
  memset(&rtCfg, 0, sizeof(rtCfg));  // Заполняет rtCfg нулями для очистки
  saveConfig();                      // Сохраняет пустую структуру для удаления старых настроек

// Полная очистка EEPROM/Preferences
#ifdef ESP8266
  EEPROM.begin(EEPROM_SIZE);
  for (int i = 0; i < EEPROM_SIZE; i++) EEPROM.write(i, 0xFF);  // Заполняет EEPROM 0xFF для полной очистки
  EEPROM.commit();
  EEPROM.end();
#else
  prefs.begin("woe", false);
  prefs.clear();  // Очищает все данные в Preferences
  prefs.end();
#endif

  // Форматирование файловой системы
  LOGLN(F("[SYS] Форматирование FS..."));
  LittleFS.end();     // Завершает работу с LittleFS перед форматированием
  LittleFS.format();  // Выполняет форматирование FS

  LOGLN(F("[SYS] Настройки сброшены, перезагрузка..."));
  delay(300);
  ESP.restart();  // Перезагружает модуль для старта с чистыми настройками
}

// saveConfig Сохраняет lcCfg в EEPROM (ESP8266) или Preferences (ESP32)
void saveConfig() {
#ifdef ESP8266
  EEPROM.begin(EEPROM_SIZE);
  EEPROM.write(0, 0xAB);  // Маркер валидности байт 1
  EEPROM.write(1, 0xCD);  // Маркер валидности байт 2
  EEPROM.put(2, lcCfg);   // Сохраняет структуру
  EEPROM.commit();        // Записывает изменения в физическую память
  EEPROM.end();
#else
  prefs.begin("woe", false);                       // Открывает пространство Preferences для записи
  prefs.putBytes("cfg", &lcCfg, sizeof(lcCfg));    // Сохраняет структуру lcCfg по ключу "cfg"
  prefs.end();                                     // Закрывает пространство Preferences
#endif
  LOGLN(F("[CFG] Сохранено"));
}

// loadConfig Загружает lcCfg из EEPROM (ESP8266) или Preferences (ESP32)
void loadConfig() {
  memset(&lcCfg, 0, sizeof(lcCfg));  // Обнуляет структуру перед загрузкой

#ifdef ESP8266
  EEPROM.begin(EEPROM_SIZE);
  uint8_t m0 = EEPROM.read(0);  // Считывает первый байт маркера
  uint8_t m1 = EEPROM.read(1);  // Считывает второй байт маркера
  if (m0 == 0xAB && m1 == 0xCD) {
    EEPROM.get(2, lcCfg);
    LOGLN(F("[CFG] Загружено из EEPROM"));
  } else {
    LOGLN(F("[CFG] EEPROM пустой, используем defaults"));
  }
  EEPROM.end();
#else
  prefs.begin("woe", true);                        // Открывает пространство Preferences для чтения
  if (prefs.isKey("cfg")) {                        // Проверяет наличие ключа "cfg"
    prefs.getBytes("cfg", &lcCfg, sizeof(lcCfg));  // Загружает структуру lcCfg
    LOGLN(F("[CFG] Загружено из Preferences"));
  } else {
    LOGLN(F("[CFG] Preferences пустой, используем defaults"));
  }
  prefs.end();                                  // Закрывает пространство Preferences
#endif
}

// connectWiFi Подключается к WiFi с таймаутом
bool connectWiFi(uint32_t timeout) {
  if (strlen(lcCfg.ssid) == 0) return false;

  WiFi.mode(WIFI_STA);                 // Устанавливает режим работы WiFi как станция
  WiFi.hostname("wake-on-esp");        // Устанавливает имя хоста для mDNS
  WiFi.begin(lcCfg.ssid, lcCfg.pass);  // Инициирует подключение к WiFi

  LOG(F("[WiFi] Подключение к: "));
  LOG(lcCfg.ssid);

  uint32_t start = millis();
  while (WiFi.status() != WL_CONNECTED) {  // Ожидает подключения к WiFi
    if (millis() - start >= timeout) {     // Прерывает попытку подключения по таймауту
      LOGLN(F("\n[WiFi] Таймаут"));
      return false;
    }
    delay(300);
    LOG('.');
  }
  LOGLN();
  return true;  // Возвращает true при успешном подключении
}


// ─────────────────────────────────────────────────────────
//  Сохранение runtime-настроек
// ─────────────────────────────────────────────────────────

// saveRuntimeCfg: Сохраняет runtime-настройки в энергонезависимую память
void saveRuntimeCfg() {
#ifdef ESP8266
  EEPROM.begin(EEPROM_SIZE);
  int offset = 2 + sizeof(lcCfg);  // Вычисляет смещение для хранения rtCfg после lcCfg
  EEPROM.put(offset, rtCfg);       // Сохраняет структуру rtCfg в EEPROM
  EEPROM.commit();
  EEPROM.end();
#else
  prefs.begin("woe", false);                    // Открывает пространство Preferences для записи
  prefs.putBytes("rt", &rtCfg, sizeof(rtCfg));  // Сохраняет структуру rtCfg по ключу "rt"
  prefs.end();                                  // Закрывает пространство Preferences
#endif
  LOGLN(F("[RT] Runtime cfg сохранена"));
}

// loadRuntimeCfg Загружает runtime-настройки из энергонезависимой памяти или применяет значения по умолчанию
void loadRuntimeCfg() {
  // Дефолтные значения из "a0_Settings.h"
  rtCfg.optoPower = DEFAULT_OPTO_POWER;
  rtCfg.optoReset = DEFAULT_OPTO_RESET;
  rtCfg.chachaPort = DEFAULT_CHACHA_PORT;
  rtCfg.tempCorr = DEFAULT_TEMP_CORR;
  rtCfg.chachaEnabled = DEFAULT_CHACHA_ENABLED;

#ifdef ESP8266
  EEPROM.begin(EEPROM_SIZE);
  int offset = 2 + sizeof(lcCfg);
  // Проверяет маркер валидности runtime cfg
  uint8_t marker;
  EEPROM.get(offset - 1, marker);  // Использует последний байт lcCfg как индикатор
  RuntimeCfg tmp;
  EEPROM.get(offset, tmp);
  // Простая проверка: порт должен быть в разумных пределах
  if (tmp.chachaPort >= 1024 && tmp.chachaPort <= 65535 && tmp.optoPower >= 100 && tmp.optoPower <= 10000 && tmp.optoReset >= 1000 && tmp.optoReset <= 30000) {
    rtCfg = tmp;
    LOGLN(F("[RT] Runtime cfg загружена из EEPROM"));
  } else {
    LOGLN(F("[RT] Runtime cfg: используем defaults"));
  }
  EEPROM.end();
#else
  prefs.begin("woe", true);
  if (prefs.isKey("rt")) {
    prefs.getBytes("rt", &rtCfg, sizeof(rtCfg));
    LOGLN(F("[RT] Runtime cfg загружена из Preferences"));
  } else {
    LOGLN(F("[RT] Runtime cfg: используем defaults"));
  }
  prefs.end();
#endif
}