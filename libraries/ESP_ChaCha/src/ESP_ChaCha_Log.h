// Copyright (c) 2026 Otto
// Лицензия: MIT (см. LICENSE)

#pragma once

/*
 * Управление логами ESP_ChaCha внутри библиотеки
 *
 * Включить логирование:
 *   #define ESP_CHACHA_DEBUG 1
 *
 * Выключить логирование (по умолчанию):
 *   #define ESP_CHACHA_DEBUG 0
 *
 */

#ifndef ESP_CHACHA_DEBUG
#define ESP_CHACHA_DEBUG 0
#endif

#if ESP_CHACHA_DEBUG
#define CHACHA_LOG(x)   Serial.print(x)
#define CHACHA_LOGLN(x) Serial.println(x)
#else
#define CHACHA_LOG(x)
#define CHACHA_LOGLN(x)
#endif
