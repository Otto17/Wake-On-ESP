// Copyright (c) 2026 Otto
// License: GPL-3.0-or-later (see LICENSE)


//***** LOOP *****//

void loop() {
  httpServer.handleClient();  // Обработка HTTP запросов (страница, OTA, файловый менеджер)
  wsServer.loop();            // Обработка WebSocket соединений и входящих сообщений
  chacha.loop();              // Обработка ChaCha TCP API соединений и пакетов

#ifdef ESP8266
  MDNS.update();  // mDNS (только ESP8266 требует ручного вызова в loop)
#endif

  loopTemp();             // Опрос датчика DS18B20 по таймеру
  loopButton();           // Обработка физической кнопки (клики, удержание, дебаунс)
  loopOpto();             // Таймер оптопары (автовыключение через DEFAULT_OPTO_POWER / DEFAULT_OPTO_RESET мс)
  loopIndicator();        // Управление LED индикатором на плате ESP
  loopStatusBroadcast();  // Рассылка статуса ПК и температуры всем WS-клиентам
  loopInfoBroadcast();    // Рассылка динамических данных (RSSI + heap) всем WS-клиентам
}

// loopStatusBroadcast Рассылает {"type":"status","pc":...,"temp":...} всем подключённым WS-клиентам
void loopStatusBroadcast() {
  if (millis() - lastStatusBroadcast < STATUS_BROADCAST_INTERVAL) return; // Защищает от частой рассылки до истечения интервала
  lastStatusBroadcast = millis();                                         // Обновляет время последней рассылки для следующего интервала
  wsBroadcastStatus();                                                    // Инициирует отправку JSON статуса всем WebSocket клиентам
}

// loopInfoBroadcast Рассылает {"type":"dyn_info","rssi":...,"heap":...} всем WS-клиентам
void loopInfoBroadcast() {
  if (millis() - lastInfoBroadcast < INFO_BROADCAST_INTERVAL) return;
  lastInfoBroadcast = millis();
  wsBroadcastDynInfo();
}

// Управляет LED индикатором на плате ESP:
// - быстрое мигание → ожидание отпускания кнопки для сброса настроек
// - горит → оптопара активна (идёт короткое или длинное нажатие кнопки питания ПК)
// - не горит → обычный режим
void loopIndicator() {
  if (flagResetBlink) {
    digitalWrite(INDICATOR, (millis() / 40) % 2 ? HIGH : LOW);
  } else if (optoState != 0) {
#ifdef ESP8266
    digitalWrite(INDICATOR, LOW);  // ESP8266: LOW = горит
#else
    digitalWrite(INDICATOR, HIGH);  // ESP32:   HIGH = горит
#endif
  } else {
#ifdef ESP8266
    digitalWrite(INDICATOR, HIGH);  // ESP8266: HIGH = не горит
#else
    digitalWrite(INDICATOR, LOW);   // ESP32:   LOW = не горит
#endif
  }
}