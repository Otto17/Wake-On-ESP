// Copyright (c) 2026 Otto
// License: GPL-3.0-or-later (see LICENSE)

package com.example.wake_on_esp

import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.withContext
import org.json.JSONObject
import java.io.InputStream
import java.io.OutputStream
import java.net.InetSocketAddress
import java.net.Socket

/**
 * EspClient TCP-клиент для протокола ESP_ChaCha.
 * Каждый запрос выполняется по схеме: подключиться → зашифровать → отправить → получить ответ → закрыть соединение
 */
class EspClient(
    private val host: String, private val port: Int, private val key: ByteArray
) {

    private val connectTimeoutMs = 5000 // Таймаут подключения к сокету
    private val readTimeoutMs = 10000   // Таймаут чтения ответа

    // sendCommand отправляет JSON-команду на ESP и возвращает расшифрованный JSON-ответ
    suspend fun sendCommand(jsonRequest: String): JSONObject = withContext(Dispatchers.IO) {
        val socket = Socket()
        try {
            socket.connect(InetSocketAddress(host, port), connectTimeoutMs)
            socket.soTimeout = readTimeoutMs

            val out: OutputStream = socket.getOutputStream()
            val inp: InputStream = socket.getInputStream()

            // Шифрует и отправляет запрос
            val plaintext = jsonRequest.toByteArray(Charsets.UTF_8)
            val packet = ChaCha20Poly1305.encrypt(key, plaintext)
            out.write(packet)
            out.flush()

            // Небольшая задержка, чтобы дать ESP время на обработку запроса
            Thread.sleep(100)

            // Читает длину payload (2 байта, little-endian)
            val lenBuf = ByteArray(2)
            readFullyWithRetry(inp, lenBuf, 2)
            val payloadLen = (lenBuf[0].toInt() and 0xFF) or ((lenBuf[1].toInt() and 0xFF) shl 8)

            // Проверяет длину пакета на корректность, чтобы избежать ошибок с памятью
            // Минимум: nonce(12) + tag(16) + 1 байт данных = 29
            if (payloadLen !in 29..2048) {
                throw IllegalStateException("Invalid packet length: $payloadLen")
            }

            // Читает payload целиком (nonce + ciphertext + tag)
            val payload = ByteArray(payloadLen)
            readFullyWithRetry(inp, payload, payloadLen)

            // Собираем полный пакет для decrypt: [2 байта len][payload] (так как decrypt ожидает его целиком)
            val fullPacket = ByteArray(2 + payloadLen)
            fullPacket[0] = lenBuf[0]
            fullPacket[1] = lenBuf[1]
            System.arraycopy(payload, 0, fullPacket, 2, payloadLen)

            // Расшифровывает ответ
            val decrypted = ChaCha20Poly1305.decrypt(key, fullPacket)
                ?: throw SecurityException("Authentication failed: wrong key or corrupted packet")

            val responseStr = String(decrypted, Charsets.UTF_8)
            JSONObject(responseStr)

        } finally {
            try {
                socket.close()
            } catch (_: Exception) {
            }  // Игнорирует ошибки при закрытии
        }
    }

    // readFullyWithRetry читает ровно `size` байт, чтобы справиться с фрагментацией TCP-пакетов
    private fun readFullyWithRetry(inp: InputStream, buf: ByteArray, size: Int) {
        var read = 0
        var attempts = 0
        val maxAttempts = 50 // Защита от бесконечного цикла, если данные не приходят

        while (read < size && attempts < maxAttempts) {
            if (inp.available() > 0) {
                val n = inp.read(buf, read, size - read)
                if (n < 0) throw IllegalStateException("Connection closed by ESP")
                read += n
            } else {
                // Если данных нет, ждёт и пробует снова
                Thread.sleep(100)
                attempts++
            }
        }

        if (read < size) {
            throw IllegalStateException("Timeout: expected $size bytes, got $read")
        }
    }
}