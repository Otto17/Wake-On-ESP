// Copyright (c) 2026 Otto
// License: GPL-3.0-or-later (see LICENSE)


//***** SETUP *****//

void setup() {
#if DEBUG_LOG
  Serial.begin(115200);  // Инициализирует Serial
  delay(3000);           // Задержка 3 сек, что бы успеть открыть Serial
#endif
  LOGLN(F("\n Wake-On-ESP v" FW_VERSION ""));

  setupPins();  // Инициализирует все пины устройства

  // Инициализирует файловую систему LittleFS, форматирует её при ошибке
  if (!LittleFS.begin()) {
    LOGLN(F("[FS] Ошибка FS, форматирование..."));
    LittleFS.format();
    LittleFS.begin();
  }
  LOGLN(F("[FS] OK"));

  loadConfig();      // Загружает основные настройки из энергонезависимой памяти
  loadRuntimeCfg();  // Загружает runtime-настройки из энергонезависимой памяти
  LOG(F("[CFG] SSID: "));
  LOGLN(lcCfg.ssid);
  LOG(F("[CFG] Login: "));
  LOGLN(lcCfg.webLogin);

  setupWiFi();  // Настраивает WiFi подключение и портал LightConnect

  // Инициализирует mDNS для доступа по доменному имени
  if (MDNS.begin("wake-on-esp")) {
    LOGLN(F("[mDNS] wake-on-esp.local"));
  }

  setupHTTP();  // Настраивает HTTP сервер и все его маршруты
  setupWS();    // Настраивает WebSocket сервер

  ds.setPeriod(TEMP_PERIOD);  // Устанавливает период опроса DS18B20
  LOGLN(F("[DS18B20] OK"));

  setupChaCha();  // Настраивает и запускает зашифрованный ChaCha API сервер

  LOGLN(F("[SETUP] Готов к работе"));
}

// setupPins Инициализирует пины модуля
void setupPins() {
  pinMode(POWER1_3V3, OUTPUT);
  pinMode(POWER2_3V3, OUTPUT);
  pinMode(INDICATOR, OUTPUT);
  pinMode(PWR_SW, OUTPUT);
  pinMode(PWR_LED, INPUT);
  pinMode(PIN_BUT, INPUT);

  digitalWrite(POWER1_3V3, HIGH);  // Постоянное питание 3.3V
  digitalWrite(POWER2_3V3, HIGH);  // Постоянное питание 3.3V
  digitalWrite(PWR_SW, LOW);       // Оптопара выкл.

#ifdef ESP8266
  digitalWrite(INDICATOR, HIGH);  // Выключает встроенный LED индикатор на ESP8266
#else
  digitalWrite(INDICATOR, LOW); // Выключает встроенный LED индикатор на ESP32
#endif

  LOGLN(F("[PINS] OK"));
}

// setupWiFi Настраивает подключение WiFi и запускает LightConnect портал
void setupWiFi() {
  bool btnPressed = (digitalRead(PIN_BUT) == LOW);  // Проверяет, нажата ли физическая кнопка при старте
  bool noSSID = (strlen(lcCfg.ssid) == 0);          // Проверяет, установлен ли SSID в сохранённых настройках

  // Запускает портал LightConnect, если кнопка нажата при старте или если SSID не задан
  if (btnPressed || noSSID) {
    LOGLN(F("[LC] Запуск портала..."));
    LightConnect.setAPName("Wake-On-ESP");  // Устанавливает имя точки доступа портала
    LightConnect.run(PORTAL_TIMEOUT);       // Запускает портал LightConnect с заданным таймаутом

    // Обрабатывает результат работы портала LightConnect
    switch (LightConnect.status()) {
      case LC_SUBMIT:
        LOGLN(F("[LC] Настройки сохранены"));
        saveConfig();  // Сохраняет новые настройки WiFi
        break;
      case LC_REBOOT:
        delay(300);
        ESP.restart();  // Перезагружает ESP после сохранения настроек
        break;
      case LC_TIMEOUT:
        LOGLN(F("[LC] Таймаут"));
        blockedMode = true;          // Устанавливает флаг режима блокировки
        waitForButtonToRunPortal();  // Переводит ESP в режим ожидания нажатия кнопки
        return;                      // Прекращает выполнение setupWiFi, так как будет перезагрузка
      case LC_EXIT:
        LOGLN(F("[LC] Закрыт"));
        break;
      default:
        break;
    }
  }

  // Пытается подключиться к WiFi, если не удалось, запускает портал LightConnect повторно
  if (!connectWiFi(15000)) {
    LOGLN(F("[WiFi] Нет соединения, запуск портала..."));
    LightConnect.setAPName("Wake-On-ESP");  // Устанавливает имя точки доступа портала
    LightConnect.run(PORTAL_TIMEOUT);       // Запускает портал LightConnect с заданным таймаутом

    switch (LightConnect.status()) {
      case LC_SUBMIT:
        saveConfig();  // Сохраняет новые настройки WiFi
        break;
      case LC_TIMEOUT:
        LOGLN(F("[LC] Таймаут повторного портала"));
        blockedMode = true;          // Устанавливает флаг режима блокировки
        waitForButtonToRunPortal();  // Переводит ESP в режим ожидания нажатия кнопки
        return;                      // Прекращает выполнение setupWiFi, так как будет перезагрузка
      default:
        break;
    }
    connectWiFi(15000);  // Повторно пытается подключиться к WiFi после работы портала
  }

  LOG(F("[WiFi] IP: "));
  LOGLN(WiFi.localIP());
}

// waitForButtonToRunPortal Блокирует выполнение до нажатия кнопки для повторного запуска портала
void waitForButtonToRunPortal() {
  LOGLN(F("[SYS] Заблокирован. Нажмите кнопку для запуска портала."));
  LOGLN(F("[SYS] Каждые 5 минут будет попытка подключения к WiFi."));

  // Ожидает отпускания кнопки, если она была зажата при входе
  while (digitalRead(PIN_BUT) == LOW) {
    delay(10);
  }

  const uint32_t WIFI_RETRY_INTERVAL = 5UL * 60UL * 1000UL;  // Определяет интервал повторной попытки подключения к WiFi
  uint32_t lastWifiRetry = millis();                         // Устанавливает таймер для первой попытки через 5 минут

  while (true) {
// Мигание LED в режиме ожидания
#ifdef ESP8266
    digitalWrite(INDICATOR, (millis() / 500) % 2 ? LOW : HIGH);  // Мигает LED в режиме ожидания на ESP8266
#else
    digitalWrite(INDICATOR, (millis() / 500) % 2 ? HIGH : LOW);  // Мигает LED в режиме ожидания на ESP32
#endif

    // Проверяет нажатие кнопки для выхода из режима ожидания и запуска портала
    if (digitalRead(PIN_BUT) == LOW) {
      delay(BTN_DEBOUNCE);
      if (digitalRead(PIN_BUT) == LOW) {

        // Ожидает отпускания кнопки
        while (digitalRead(PIN_BUT) == LOW) {
          delay(10);
        }
        LOGLN(F("[BTN] Кнопка нажата — запуск портала"));
        blockedMode = false;  // Сбрасывает флаг режима блокировки

// Выключаем LED перед запуском портала
#ifdef ESP8266
        digitalWrite(INDICATOR, HIGH);  // Выключает встроенный LED индикатор на ESP8266
#else
        digitalWrite(INDICATOR, LOW);                            // Выключает встроенный LED индикатор на ESP32
#endif

        LightConnect.setAPName("Wake-On-ESP");  // Устанавливает имя точки доступа портала
        LightConnect.run(PORTAL_TIMEOUT);       // Запускает портал LightConnect с заданным таймаутом

        // Если настройки были сохранены через портал
        if (LightConnect.status() == LC_SUBMIT) {
          saveConfig();  // Сохраняет новые настройки WiFi
          LOGLN(F("[LC] Настройки сохранены, перезагрузка..."));
          delay(300);
          ESP.restart();  // Перезагружает модуль для применения новых настроек
        } else {          // Если портал был закрыт без сохранения
          LOGLN(F("[LC] Портал закрыт без сохранения, продолжаем ожидание..."));
          while (digitalRead(PIN_BUT) == LOW) delay(10);  // Ожидает отпускания кнопки, если вдруг зажата
          lastWifiRetry = millis();                       // Сбрасывает таймер повтора попытки WiFi подключения
        }
      }
    }

    // Попытка переподключения к WiFi каждые 5 минут
    if (millis() - lastWifiRetry >= WIFI_RETRY_INTERVAL) {
      lastWifiRetry = millis();
      LOGLN(F("[WiFi] Повторная попытка подключения..."));

// Выключает LED на время попытки
#ifdef ESP8266
      digitalWrite(INDICATOR, HIGH);
#else
      digitalWrite(INDICATOR, LOW);
#endif

      // При успешном подключении к WiFi
      if (connectWiFi(15000)) {
        LOGLN(F("[WiFi] Подключено! Перезагрузка..."));
        delay(300);
        ESP.restart();  // Перезагружает ESP для полной инициализации сервисов
      } else {
        LOGLN(F("[WiFi] Не удалось подключиться, продолжаем ждать..."));
        // Возвращаеnся в режим ожидания (мигание продолжится)
      }
    }

    delay(10);
  }
}

// setupHTTP Настраивает HTTP и все маршруты
void setupHTTP() {

  // Главная страница
  httpServer.on("/", HTTP_GET, []() {                               // Определяет обработчик для корневого URL
    if (!httpServer.authenticate(lcCfg.webLogin, lcCfg.webPass)) {  // Требует аутентификацию для доступа
      return httpServer.requestAuthentication();
    }
    httpServer.send_P(200, "text/html", INDEX_HTML);  // Отправляет HTML главной страницы
  });

  // OTA
  httpServer.on(
    "/ota", HTTP_POST,

    // Финальный обработчик (вызывается после загрузки всего файла)
    []() {
      if (!httpServer.authenticate(lcCfg.webLogin, lcCfg.webPass)) {  // Требует аутентификацию для доступа
        return httpServer.requestAuthentication();
      }
      bool ok = !Update.hasError();                                       // Проверяет наличие ошибок при обновлении
      httpServer.send(ok ? 200 : 500, "text/plain", ok ? "OK" : "FAIL");  // Отправляет статус обновления
      if (ok) {
        delay(500);
        ESP.restart();  // Перезагружает ESP при успешном обновлении
      }
    },

    // Потоковый обработчик (вызывается для каждого чанка данных)
    []() {
      HTTPUpload& upload = httpServer.upload();

      if (upload.status == UPLOAD_FILE_START) {  // Начинает процесс обновления прошивки
        LOGF("[OTA] Файл: %s\n", upload.filename.c_str());

#ifdef ESP8266
        // Инициирует обновление на ESP8266, используя свободное место
        if (!Update.begin(ESP.getFreeSketchSpace())) {
          Update.printError(Serial);
        }
#else
        // Инициирует обновление на ESP32, размер определяется автоматически
        if (!Update.begin(UPDATE_SIZE_UNKNOWN, U_FLASH)) {
          Update.printError(Serial);
        }
#endif
      }

      else if (upload.status == UPLOAD_FILE_WRITE) {  // Записывает полученные данные в память
        if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) {
          Update.printError(Serial);
        }
      }

      else if (upload.status == UPLOAD_FILE_END) {  // Завершает процесс обновления прошивки
        if (Update.end(true)) {
          LOGF("[OTA] Успешно: %u байт\n", upload.totalSize);
        } else {
          Update.printError(Serial);
        }
      }
    });

  // favicon.ico из LittleFS
  httpServer.on("/favicon.ico", HTTP_GET, []() {
    if (!httpServer.authenticate(lcCfg.webLogin, lcCfg.webPass)) {  // Требует аутентификацию для доступа
      return httpServer.requestAuthentication();
    }
    File f = LittleFS.open("/favicon.ico", "r");  // Открывает иконку favicon.ico
    if (!f) {
      httpServer.send(404);  // Отправляет 404, если файл не найден
      return;
    }
    httpServer.streamFile(f, "image/x-icon");  // Отправляет файл как изображение
    f.close();
  });

  // ChaCha QR-код из LittleFS
  httpServer.on("/chacha-qr", HTTP_GET, []() {
    if (!httpServer.authenticate(lcCfg.webLogin, lcCfg.webPass)) {  // Требует аутентификацию для доступа
      return httpServer.requestAuthentication();
    }
    File f = LittleFS.open("/ChaChaQR.svg", "r");  // Открывает файл ChaChaQR.svg
    if (!f) {
      httpServer.send(404, "text/plain; charset=utf-8", "QR-код не найден");  // Отправляет 404, если файл не найден
      return;
    }
    httpServer.streamFile(f, "image/svg+xml");  // Отправляет файл как SVG
    f.close();
  });

  // Копировать ключ ChaCha (возвращает hex строку)
  httpServer.on("/chacha-key", HTTP_GET, []() {
    if (!httpServer.authenticate(lcCfg.webLogin, lcCfg.webPass)) {  // Требует аутентификацию для доступа
      return httpServer.requestAuthentication();
    }
    String key = chacha.keyAsHexString();     // Получает ключ ChaCha в HEX строке
    httpServer.send(200, "text/plain", key);  // Отправляет ключ клиенту на WEB
  });

  // Сгенерировать новый ключ ChaCha
  httpServer.on("/chacha-newkey", HTTP_POST, []() {
    if (!httpServer.authenticate(lcCfg.webLogin, lcCfg.webPass)) {  // Требует аутентификацию для доступа
      return httpServer.requestAuthentication();
    }
    chacha.generateKey(true);  // Принудительно генерирует новый ключ
    chacha.generateQR();       // Пересоздаёт QR-код для нового ключа
    LOG(F("[ChaCha] Новый ключ: "));
    LOGLN(chacha.keyAsHexString());
    httpServer.send(200, "text/plain", "OK");  // Отправляет подтверждение
  });

  // Список файлов в LittleFS
  httpServer.on("/fs-list", HTTP_GET, []() {
    if (!httpServer.authenticate(lcCfg.webLogin, lcCfg.webPass)) {  // Требует аутентификацию для доступа
      return httpServer.requestAuthentication();
    }

// Получаем размер FS
#ifdef ESP8266
    FSInfo fsInfo;
    LittleFS.info(fsInfo);
    uint32_t fsTotal = fsInfo.totalBytes;  // Получает общий размер файловой системы для ESP8266
    uint32_t fsUsed = fsInfo.usedBytes;    // Получает использованный размер файловой системы для ESP8266
#else
      uint32_t fsTotal = LittleFS.totalBytes();  // Получает общий размер файловой системы для ESP32
      uint32_t fsUsed = LittleFS.usedBytes();    // Получает использованный размер файловой системы для ESP32
#endif

    String json;
    json.reserve(512);
    json = "{\"total\":";
    json += fsTotal;
    json += ",\"used\":";
    json += fsUsed;
    json += ",\"files\":[";

    bool first = true;
#ifdef ESP8266
    Dir dir = LittleFS.openDir("/");  // Открывает корневую директорию для ESP8266
    while (dir.next()) {              // Перебирает файлы в директории
      if (!first) json += ',';
      first = false;
      json += "{\"name\":\"/" + dir.fileName() + "\",\"size\":" + dir.fileSize() + "}";
    }
#else
      File root = LittleFS.open("/");            // Открывает корневую директорию для ESP32
      File file = root.openNextFile();           // Получает следующий файл
      while (file) {                             // Перебирает файлы в директории
        if (!first) json += ',';
        first = false;
        json += "{\"name\":\"";
        json += file.name();
        json += "\",\"size\":";
        json += file.size();
        json += "}";
        file = root.openNextFile();
      }
#endif

    json += "]}";
    httpServer.send(200, "application/json", json);  // Отправляет список файлов в формате JSON
  });

  // Удаление файла из LittleFS
  httpServer.on("/fs-delete", HTTP_POST, []() {
    if (!httpServer.authenticate(lcCfg.webLogin, lcCfg.webPass)) {  // Требует аутентификацию для доступа
      return httpServer.requestAuthentication();
    }

    String name = httpServer.arg("name");  // Получает имя файла из аргументов запроса
    if (name.length() == 0) {
      httpServer.send(400, "text/plain; charset=utf-8", "Без имени");  // Отправляет ошибку, если имя файла не указано
      return;
    }

    // Добавляет слеш к пути для ESP32 LittleFS
    if (!name.startsWith("/")) name = "/" + name;
    LOGF("[FS] Удаление: %s\n", name.c_str());
    if (LittleFS.remove(name)) {  // Удаляет файл
      LOGLN(F("[FS] Удалено"));
      httpServer.send(200, "text/plain", "OK");  // Отправляет подтверждение
    } else {
      httpServer.send(404, "text/plain; charset=utf-8", "Не найдено");  // Отправляет ошибку, если файл не найден
    }
  });

  // Загрузка файла в LittleFS
  httpServer.on(
    "/fs-upload", HTTP_POST,
    []() {
      if (!httpServer.authenticate(lcCfg.webLogin, lcCfg.webPass)) {  // Требует аутентификацию для доступа
        return httpServer.requestAuthentication();
      }
      httpServer.send(200, "text/plain", "OK");  // Отправляет подтверждение начала загрузки
    },
    []() {
      HTTPUpload& upload = httpServer.upload();
      static File uploadFile;
      if (upload.status == UPLOAD_FILE_START) {  // Начинает загрузку файла
        String path = "/" + upload.filename;     // Формирует полный путь к файлу
        LittleFS.remove(path);                   // Удаляет старый файл, если он существует
        uploadFile = LittleFS.open(path, "w");   // Открывает файл для записи
        LOGF("[FS] Загрузка: %s\n", path.c_str());
      } else if (upload.status == UPLOAD_FILE_WRITE) {                     // Записывает полученные данные в файл
        if (uploadFile) uploadFile.write(upload.buf, upload.currentSize);  // Завершает загрузку файла
      } else if (upload.status == UPLOAD_FILE_END) {                       // Закрывает файл
        if (uploadFile) uploadFile.close();
        LOGF("[FS] Загружено: %u байт\n", upload.totalSize);
      }
    });

  // Определяет универсальный обработчик для несуществующих маршрутов, отдаёт файлы из LittleFS
  httpServer.onNotFound([]() {
    if (!httpServer.authenticate(lcCfg.webLogin, lcCfg.webPass)) {  // Требует аутентификацию для доступа
      return httpServer.requestAuthentication();
    }

    String path = httpServer.uri();  // Получает запрошенный путь

    // Определяет MIME тип по расширению файла
    String mime = "application/octet-stream";
    if (path.endsWith(".svg")) mime = "image/svg+xml";
    else if (path.endsWith(".ico")) mime = "image/x-icon";
    else if (path.endsWith(".html")) mime = "text/html; charset=utf-8";
    else if (path.endsWith(".css")) mime = "text/css";
    else if (path.endsWith(".js")) mime = "application/javascript";
    else if (path.endsWith(".json")) mime = "application/json";
    else if (path.endsWith(".png")) mime = "image/png";
    else if (path.endsWith(".jpg") || path.endsWith(".jpeg")) mime = "image/jpeg";
    else if (path.endsWith(".txt")) mime = "text/plain; charset=utf-8";

    if (LittleFS.exists(path)) {          // Проверяет наличие файла в LittleFS
      File f = LittleFS.open(path, "r");  // Открывает файл для чтения
      httpServer.streamFile(f, mime);     // Отправляет файл клиенту
      f.close();
    } else {
      httpServer.send(404, "text/plain; charset=utf-8", "Страница не найдена");  // Отправляет 404, если файл не найден
    }
  });

  httpServer.begin();  // Запускает HTTP сервер
  LOGLN(F("[HTTP] Запущен на порту 80"));
}

// setupWS Настраивает WebSocket сервер
void setupWS() {
  wsServer.begin();             // Запускает WebSocket сервер
  wsServer.onEvent(onWsEvent);  // Регистрирует обработчик событий WebSocket
  LOGF("[WS] Запущен на порту %d\n", WS_PORT);
}

// setupChaCha Настраивает ChaCha API сервер
void setupChaCha() {
  chacha.generateKey();               // Загружает существующий ключ ChaCha или генерирует новый при его отсутствии
  chacha.generateQR();                // Создаёт SVG файл с QR-кодом ключа для LittleFS
  chacha.onMessage(onChaChaMessage);  // Устанавливает функцию обратного вызова для обработки входящих сообщений ChaCha

  // Запускает TCP сервер ChaCha, если он включён в настройках
  if (rtCfg.chachaEnabled) {
    chacha.begin(rtCfg.chachaPort);                                        // Запуск TCP-сервера на порту "rtCfg.chachaPort"
    LOGF("[ChaCha] TCP сервер запущен на порту: %u\n", rtCfg.chachaPort);  // Вывод порта в Serial
  } else {
    LOGLN(F("[ChaCha] API отключён"));
  }
  LOG(F("[ChaCha] Ключ в HEX: "));
  LOGLN(chacha.keyAsHexString());  // Вывод ключа в Serial
}