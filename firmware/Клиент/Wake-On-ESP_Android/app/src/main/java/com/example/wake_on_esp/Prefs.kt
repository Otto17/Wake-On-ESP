// Copyright (c) 2026 Otto
// License: GPL-3.0-or-later (see LICENSE)

package com.example.wake_on_esp

import android.content.Context
import android.content.SharedPreferences
import androidx.core.content.edit

// Prefs предоставляет статический доступ к хранилищу настроек приложения на основе SharedPreferences
object Prefs {
    private const val PREFS_NAME = "woe_prefs"
    private const val KEY_HOST = "host"
    private const val KEY_PORT = "port"
    private const val KEY_CIPHER_KEY = "cipher_key"
    private const val KEY_CONFIGURED = "configured"

    // getPrefs возвращает экземпляр SharedPreferences
    private fun getPrefs(context: Context): SharedPreferences {
        return context.getSharedPreferences(PREFS_NAME, Context.MODE_PRIVATE)
    }

    // saveHost сохраняет IP-адрес или домен ESP
    fun saveHost(context: Context, host: String) {
        getPrefs(context).edit { putString(KEY_HOST, host) }
    }

    // getHost возвращает сохранённый IP-адрес или домен
    fun getHost(context: Context): String {
        return getPrefs(context).getString(KEY_HOST, "") ?: ""
    }

    // savePort сохраняет порт подключения
    fun savePort(context: Context, port: Int) {
        getPrefs(context).edit { putInt(KEY_PORT, port) }
    }

    // getPort возвращает сохранённый порт
    fun getPort(context: Context): Int {
        return getPrefs(context).getInt(KEY_PORT, 8888)
    }

    // saveKey сохраняет ключ шифрования в виде HEX-строки
    fun saveKey(context: Context, keyHex: String) {
        getPrefs(context).edit { putString(KEY_CIPHER_KEY, keyHex) }
    }

    // getKey возвращает сохранённый ключ шифрования
    fun getKey(context: Context): String {
        return getPrefs(context).getString(KEY_CIPHER_KEY, "") ?: ""
    }

    // setConfigured устанавливает флаг завершённой первичной настройки
    fun setConfigured(context: Context, value: Boolean) {
        getPrefs(context).edit { putBoolean(KEY_CONFIGURED, value) }
    }

    // isConfigured возвращает true, если первичная настройка была выполнена
    fun isConfigured(context: Context): Boolean {
        return getPrefs(context).getBoolean(KEY_CONFIGURED, false)
    }
}