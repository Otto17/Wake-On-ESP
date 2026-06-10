// Copyright (c) 2026 Otto
// License: GPL-3.0-or-later (see LICENSE)


//***** НАСТРОЙКИ ПРОЕКТА Wake-On-ESP *****//

#pragma once

// ЛОГИ В МОНИТОР ПОРТА
#define DEBUG_LOG 0  // 1 = включены, 0 = отключены

#if DEBUG_LOG
#define LOG(x) Serial.print(x)
#define LOGLN(x) Serial.println(x)
#define LOGF(...) Serial.printf(__VA_ARGS__)
#else
#define LOG(x)
#define LOGLN(x)
#define LOGF(...)
#endif

// ВЕРСИЯ ПРОШИВКИ
#define FW_VERSION "5.0"

// ПИНЫ
// Дополнительное питание с пинов для удобства разводки платы
#define POWER2_3V3 13  // GPIO13 — Постоянный HIGH (3.3V)
#define POWER1_3V3 14  // GPIO14 — Постоянный HIGH (3.3V)

#define INDICATOR 2  // GPIO2  — Встроенный LED модуля ESP8266 (индикатор)
#define PIN_BUT 4    // GPIO4  — ВХОД: физическая кнопка на плате (подтяжка через резистор 10k к 3.3V)
#define PWR_SW 5     // GPIO5  — ВЫХОД: управление оптопарой (кнопка Вкл./Выкл. питания ПК)
#define PIN_TEMP 12  // GPIO12 — Датчик температуры DS18B20
#define PWR_LED 15   // GPIO15 — ВХОД: сигнал с оптопары Power LED ПК (для определения состояния ПК)

// ФИЗИЧЕСКАЯ КНОПКА
#define BTN_CLICK_TIMEOUT 450  // Таймаут для определения количества кликов (ожидание следующего) в мс — если в этот период нет нового клика, считаем серию завершённой
#define BTN_HOLD_TIMEOUT 8000  // Таймаут определения долгого удержания для сброса настроек в мс — удержание более 8 сек → сброс при отпускании
#define BTN_DEBOUNCE 50        // Антидребезг кнопки в мс

// ТАЙМАУТ ПОРТАЛА LightConnect
#define PORTAL_TIMEOUT 300000  // Время ожидания настройке подключения к сети в мс (по умолчанию = 5 минут)

// WEBSOCKET СЕРВЕР
#define WS_PORT 81  // Порт WebSocket сервера (HTTP на 80, WS на 81)

// EEPROM (только ESP8266)
// LightConnect на ESP8266 использует EEPROM для хранения lcCfg
// Размер должен быть >= sizeof(LightConnectCfg) + 2 байта маркера
// sizeof(LightConnectCfg) = 64+64+32+32 = 192 байта, с маркером — 194
#define EEPROM_SIZE 256  // С запасом

// ПЕРИОДИЧЕСКИЕ ЗАДАЧИ
// Как часто отправлять данные всем WS-клиентам
#define STATUS_BROADCAST_INTERVAL 2000  // мс — рассылка статуса WS клиентам
#define INFO_BROADCAST_INTERVAL 2000    // мс — рассылка динамической инфо (RSSI, Свободная куча, Фрагментация кучи, Время, Время работы ESP)

// ----------------------------------------------- //

// НИЖЕ НАСТРОЙКИ ПО УМОЛЧАНИЮ (могут быть изменены через WEB без перепрошивки)
// Эти значения используются только при первом старте или после сброса настроек

// УПРАВЛЕНИЕ ОПТОПАРОЙ
// Время удержания оптопары в открытом состоянии (имитация нажатия кнопки ПК)
#define DEFAULT_OPTO_POWER 500   // мс — короткое нажатие (Вкл./Выкл.)
#define DEFAULT_OPTO_RESET 5010  // мс — долгое нажатие (принудительное выключение)

// ESP_ChaCha API
#define DEFAULT_CHACHA_PORT 8888      // Порт TCP сервера ESP_ChaCha
#define DEFAULT_CHACHA_ENABLED false  // Доступ через ChaCha API (по умолчанию отключён)

// ДАТЧИК ТЕМПЕРАТУРЫ DS18B20
#define DEFAULT_TEMP_CORR -1.0f  // Коррекция температуры в °C (со знаком + или -)
#define TEMP_PERIOD 2000         // Период опроса датчика в мс (не меньше времени конвертации при выбранном разрешении)