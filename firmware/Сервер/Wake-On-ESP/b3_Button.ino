// Copyright (c) 2026 Otto
// License: GPL-3.0-or-later (see LICENSE)


//***** ФИЗИЧЕСКАЯ КНОПКА *****//

// Логика:
// 1 клик  → короткое нажатие Power ПК (Вкл./Выкл.)
// 3 клика → Force Off ПК (долгое нажатие)
// Удержание → LED начинает мигать
// Отпускание после удержания → сброс настроек

// activateOpto Активирует оптопару на заданное время в зависимости от режима
void activateOpto(uint8_t mode) {
  if (optoState != 0) return;  // Не активирует оптопару, если она уже активна
  optoState = mode;            // Устанавливает режим работы оптопары
  optoStart = millis();        // Запоминает время начала активации
  digitalWrite(PWR_SW, HIGH);  // Активирует оптопару (имитирует нажатие)
  LOGF("[OPTO] Активирована, режим %u\n", mode);
}

// deactivateOpto Деактивирует оптопару, прекращая имитацию нажатия кнопки
void deactivateOpto() {
  optoState = 0;              // Сбрасывает состояние оптопары
  digitalWrite(PWR_SW, LOW);  // Деактивирует оптопару (отпускает кнопку)
  LOGLN(F("[OPTO] Деактивирована"));
}

// loopOpto Управляет автоматическим отключением оптопары после истечения заданного времени
void loopOpto() {
  if (optoState == 0) return;  // Не действует, если оптопара неактивна

  uint32_t duration = (optoState == 1) ? rtCfg.optoPower : rtCfg.optoReset;  // Определяет длительность активации в зависимости от режима

  // Проверяет, истёк ли заданный интервал
  if (millis() - optoStart >= duration) {
    deactivateOpto();
  }
}

// loopButton Обрабатывает физическую кнопку, реализуя антидребезг, распознавание кликов и долгого удержани
void loopButton() {
  bool rawNow = digitalRead(PIN_BUT);  // HIGH = отпущена, LOW = нажата

  // Антидребезг
  if (rawNow != btnLastRaw) {
    // Состояние изменилось — запуск таймера антидребезга
    btnLastRaw = rawNow;
    btnDebounceTs = millis();
  }

  // Ожидание стабилизации BTN_DEBOUNCE в мс
  if (millis() - btnDebounceTs < BTN_DEBOUNCE) return;

  // Состояние стабилизировалось
  bool prevState = btnState;
  btnState = rawNow;

  // Нажатие (HIGH → LOW)
  if (prevState == HIGH && btnState == LOW) {
    btnPressTs = millis();
    btnHoldFired = false;
  }

  // Удержание
  if (btnState == LOW && !btnHoldFired) {
    if (millis() - btnPressTs >= BTN_HOLD_TIMEOUT) {
      btnHoldFired = true;
      flagResetBlink = true;  // Начинает мигать LED
      LOGLN(F("[BTN] Удержание — отпустите для сброса"));
    }
  }

  // Отпускание (LOW → HIGH)
  if (prevState == LOW && btnState == HIGH) {
    uint32_t held = millis() - btnPressTs;

    if (btnHoldFired) {
      // Было долгое удержание — сброс настроек
      flagResetBlink = false;
      LOGLN(F("[BTN] Сброс настроек после удержания"));
      handleReset();

    } else {
      // Короткое нажатие — считает клики
      btnClickCount++;
      btnClickTs = millis();  // Обновляет таймаут ожидания следующего клика
      LOGF("[BTN] Клик #%u\n", btnClickCount);
    }
  }

  // Обработка серии кликов
  // Если кнопка отпущена И прошёл таймаут ожидания следующего клика
  if (btnState == HIGH && btnClickCount > 0) {
    if (millis() - btnClickTs >= BTN_CLICK_TIMEOUT) {

      uint8_t clicks = btnClickCount;
      btnClickCount = 0;  // Сбрасывает счётчик

      LOGF("[BTN] Серия завершена: %u кликов\n", clicks);

      switch (clicks) {
        case 1:
          // Одиночный клик → Вкл./Выкл. ПК
          handlePwrSw();
          break;

        case 3:
          // Тройной клик → Force Off
          handlePwrRes();
          break;

        default:
          // Остальные серии игнорируются
          break;
      }
    }
  }
}