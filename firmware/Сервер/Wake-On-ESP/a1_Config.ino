// Copyright (c) 2026 Otto
// License: GPL-3.0-or-later (see LICENSE)


//***** БИБЛИОТЕКИ, СТРУКТУРЫ, ГЛОБАЛЬНЫЕ ПЕРЕМЕННЫЕ... *****//

//  ПОДКЛЮЧЕНИЕ БИБЛИОТЕК
#ifdef ESP8266
#include <Hash.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>
#include <EEPROM.h>
#else
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <Update.h>
Preferences prefs;         // Объект для хранения настроек на ESP32
#endif

#include <LittleFS.h>
#include <WebSocketsServer.h>
#include <LightConnect.h>
#include <GyverDS18.h>
#include <ESP_ChaCha.h>

#include "b5_HTML.h"
#include "a0_Settings.h"

//  ОБЪЕКТЫ
#ifdef ESP8266
ESP8266WebServer httpServer(80);  // Объект HTTP сервера
#else
WebServer httpServer(80);  // Объект HTTP сервера
#endif

WebSocketsServer wsServer(WS_PORT);  // Объект WebSocket сервера
GyverDS18Single ds(PIN_TEMP);        // Объект для работы с датчиком температуры DS18B20
ESP_ChaCha chacha;                   // Объект для работы с ChaCha API сервера

//  ГЛОБАЛЬНЫЕ ПЕРЕМЕННЫЕ
// Температура
float tempC = -127.0f;   // Текущая считанная температура в °C
bool tempValid = false;  // Флаг валидности температуры (false, если датчик не прочитан или ошибка)

// Оптопара
uint8_t optoState = 0;   // Текущее состояние оптопары (0=неактивна, 1=короткое нажатие, 2=долгое нажатие)
uint32_t optoStart = 0;  // Время начала активации оптопары в мс

// Кнопка
bool btnLastRaw = HIGH;       // Предыдущее необработанное состояние пина кнопки
bool btnState = HIGH;         // Текущее стабильное состояние пина кнопки (после антидребезга)
uint32_t btnDebounceTs = 0;   // Время последнего изменения необработанного состояния кнопки
uint8_t btnClickCount = 0;    // Количество зарегистрированных кликов кнопки в текущей серии
uint32_t btnClickTs = 0;      // Время последнего клика кнопки для определения серии
uint32_t btnPressTs = 0;      // Время последнего нажатия кнопки (LOW)
bool btnHoldFired = false;    // Флаг срабатывания события долгого удержания кнопки
bool flagResetBlink = false;  // Флаг для мигания LED при ожидании сброса настроек

bool blockedMode = false;  // Флаг режима блокировки до нажатия кнопки или перезагрузки

uint32_t lastStatusBroadcast = 0;  // Время последней рассылки статуса WS клиентам
uint32_t lastInfoBroadcast = 0;    // Время последней рассылки динамической информации WS клиентам

// Runtime-настройки (хранятся отдельно, меняются через WEB без перепрошивки)
struct RuntimeCfg {
  uint32_t optoPower;   // мс — короткое нажатие
  uint32_t optoReset;   // мс — Force Off
  uint16_t chachaPort;  // Порт ChaCha API
  float tempCorr;       // Коррекция температуры
  bool chachaEnabled;   // ChaCha API включён
};
RuntimeCfg rtCfg;  // Экземпляр структуры RuntimeCfg

//  ПРОТОТИПЫ (для компиляции файлов в любом порядке)
void setupPins();    // Инициализирует пины модуля
void setupWiFi();    // Настраивает подключение WiFi и запускает LightConnect портал
void setupHTTP();    // Настраивает HTTP сервер и его обработчики
void setupWS();      // Настраивает WebSocket сервер
void setupChaCha();  // Настраивает ChaCha API сервер

void loopTemp();             // Опрашивает датчик температуры DS18B20
void loopButton();           // Обрабатывает физическую кнопку (клики, удержание)
void loopOpto();             // Управляет таймером оптопары
void loopStatusBroadcast();  // Рассылает текущий статус всем WS-клиентам
void loopInfoBroadcast();    // Рассылает динамическую информацию всем WS-клиентам
void loopIndicator();        // Управляет LED индикатором состояния

void activateOpto(uint8_t mode);  // Активирует оптопару в заданном режиме
void deactivateOpto();            // Деактивирует оптопару

void waitForButtonToRunPortal();  // Блокирует выполнение до нажатия кнопки для запуска портала

void onWsEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t length);  // Обработчик событий WebSocket сервера
void wsSendTXT(uint8_t num, const String& msg);                               // Отправляет текстовое сообщение по WebSocket одному клиенту
void wsBroadcastTXT(const String& msg);                                       // Отправляет текстовое сообщение по WebSocket всем клиентам
void wsBroadcastStatus();                                                     // Формирует и рассылает JSON со статусом (ПК, температура)
void wsBroadcastDynInfo();                                                    // Формирует и рассылает JSON с динамической информацией (RSSI, heap)

String buildStatusJson();   // Создаёт JSON строку с текущим статусом ПК и температурой
String buildInfoJson();     // Создаёт JSON строку с полной системной информацией
String buildDynInfoJson();  // Создаёт JSON строку с динамическими системными полями

void handleWsCommand(uint8_t num, const String& msg);         // Разбирает и выполняет команды, полученные через WebSocket
void handlePwrSw();                                           // Инициирует короткое нажатие кнопки питания ПК
void handlePwrRes();                                          // Инициирует долгое нажатие кнопки питания ПК (Force Off)
void handleSetWiFi(const String& ssid, const String& pass);   // Устанавливает новые настройки WiFi
void handleSetAuth(const String& login, const String& pass);  // Устанавливает новые учётные данные для Web интерфейса
void handleReboot();                                          // Перезагружает ESP модуль
void handleReset();                                           // Сбрасывает все настройки до заводских

void saveConfig();                           // Сохраняет основные настройки LightConnect
void loadConfig();                           // Загружает основные настройки LightConnect
void saveRuntimeCfg();                       // Сохраняет runtime-настройки
void loadRuntimeCfg();                       // Загружает runtime-настройки
bool connectWiFi(uint32_t timeout = 15000);  // Подключается к WiFi сети

void onChaChaMessage(const char* json, uint8_t clientIdx);  // Обработчик сообщений, полученных по ChaCha API

String jsonGetStr(const String& json, const String& key);  // Извлекает строковое значение из JSON по ключу
String jsonEscape(const String& s);                        // Экранирует специальные символы для JSON строки