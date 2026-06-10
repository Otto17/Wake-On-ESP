// Copyright (c) 2026 Otto
// License: GPL-3.0-or-later (see LICENSE)

package com.example.wake_on_esp

import android.content.Context

/**
 * EspRepository предоставляет методы для взаимодействия с ESP8266/ESP32
 * Скрывает логику работы с TCP-клиентом и JSON-командами
 */
class EspRepository(context: Context) {

    // Считывает настройки из SharedPreferences при создании репозитория
    private val host = Prefs.getHost(context)
    private val port = Prefs.getPort(context)
    private val keyHex = Prefs.getKey(context)
    private val key: ByteArray = ChaCha20Poly1305.hexToKey(keyHex)
        ?: throw IllegalStateException("Invalid key in preferences")

    // client создаёт новый экземпляр TCP-клиента с текущими настройками для каждого запроса
    private fun client() = EspClient(host, port, key)

    // getStatus запрашивает статус ПК (включён или выключен), температура процессора
    suspend fun getStatus(): StatusData {
        val json = client().sendCommand("""{"cmd":"get_status"}""")
        val pc = json.getBoolean("pc")
        val temp = if (json.isNull("temp")) null else json.getDouble("temp").toFloat()
        return StatusData(pc, temp)
    }

    // getInfo запрашивает системную информацию об ESP
    suspend fun getInfo(): InfoData {
        val json = client().sendCommand("""{"cmd":"get_info"}""")
        return InfoData(
            ssid = json.optString("ssid", "—"),
            ip = json.optString("ip", "—"),
            mac = json.optString("mac", "—"),
            rssi = json.optInt("rssi", 0),
            heap = json.optString("heap", "—"),
            flash = json.optString("flash", "—"),
            cpu = json.optString("cpu", "—"),
            uptime = json.optString("uptime", "—"),
            uptimeSec = json.optLong("uptime_sec", 0),
            fw = json.optString("fw", "—"),
            sdk = json.optString("sdk", "—"),
            compile = json.optString("compile", "—")
        )
    }

    // powerSwitch отправляет команду переключения питания ПК (короткое нажатие кнопки питания)
    suspend fun powerSwitch(): String {
        val json = client().sendCommand("""{"cmd":"pwr_sw"}""")
        return json.optString("msg", "OK")
    }

    // forceOff отправляет команду принудительного выключения ПК (долгое удержание кнопки питания)
    suspend fun forceOff(): String {
        val json = client().sendCommand("""{"cmd":"pwr_res"}""")
        return json.optString("msg", "OK")
    }

    // rebootEsp отправляет команду перезагрузки самого ESP
    suspend fun rebootEsp(): String {
        val json = client().sendCommand("""{"cmd":"reboot"}""")
        return json.optString("msg", "OK")
    }

    // StatusData содержит данные о состоянии ПК
    data class StatusData(val pcOn: Boolean, val temp: Float?)

    // InfoData содержит системную информацию об ESP
    data class InfoData(
        val ssid: String, val ip: String, val mac: String,
        val rssi: Int, val heap: String, val flash: String,
        val cpu: String, val uptime: String, val uptimeSec: Long,
        val fw: String, val sdk: String, val compile: String
    )
}