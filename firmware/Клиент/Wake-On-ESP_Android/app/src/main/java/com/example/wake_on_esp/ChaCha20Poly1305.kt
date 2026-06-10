// Copyright (c) 2026 Otto
// License: GPL-3.0-or-later (see LICENSE)

package com.example.wake_on_esp

import java.security.SecureRandom
import javax.crypto.Cipher
import javax.crypto.spec.IvParameterSpec
import javax.crypto.spec.SecretKeySpec
import android.annotation.SuppressLint

/**
 * ChaCha20Poly1305 - реализует шифрование и расшифровка данных по алгоритму ChaCha20-Poly1305
 *
 * Использует стандартный JCE (доступен с Android API 28),
 * при недоступности — fallback на библиотеку Bouncy Castle
 *
 * Формат пакета:
 * [2 байта payloadLen LE] [12 байт nonce] [N байт ciphertext] [16 байт tag]
 * payloadLen = 12 (nonce) + N (ciphertext) + 16 (tag)
 */
object ChaCha20Poly1305 {

    private val rng = SecureRandom()    // Для генерации криптостойких nonce

    // encrypt шифрует plaintext и возвращает готовый для отправки пакет
    fun encrypt(key: ByteArray, plaintext: ByteArray): ByteArray {
        require(key.size == 32) { "Key must be 32 bytes" }

        val nonce = ByteArray(12)   // Номер для однократного использования
        rng.nextBytes(nonce)

        val cipher = createCipher(key, nonce, encrypt = true)
        val cipherWithTag = cipher.doFinal(plaintext)

        // doFinal добавляет 16-байтный тег аутентификации в конец
        val ciphertext = cipherWithTag.copyOfRange(0, plaintext.size)
        val tag = cipherWithTag.copyOfRange(plaintext.size, cipherWithTag.size)

        // Собирает пакет согласно протоколу
        val payloadLen = 12 + ciphertext.size + 16
        val packet = ByteArray(2 + payloadLen)

        packet[0] = (payloadLen and 0xFF).toByte()
        packet[1] = ((payloadLen shr 8) and 0xFF).toByte()
        System.arraycopy(nonce, 0, packet, 2, 12)
        System.arraycopy(ciphertext, 0, packet, 2 + 12, ciphertext.size)
        System.arraycopy(tag, 0, packet, 2 + 12 + ciphertext.size, 16)

        return packet
    }

    // decrypt расшифровывает пакет от ESP, возвращает plaintext или null при ошибке
    fun decrypt(key: ByteArray, packet: ByteArray): ByteArray? {
        require(key.size == 32) { "Key must be 32 bytes" }

        val payloadLen = if (packet.size >= 2) {
            (packet[0].toInt() and 0xFF) or ((packet[1].toInt() and 0xFF) shl 8)
        } else return null

        // Проверяет соответствие реальной длины пакета и заявленной
        if (packet.size != 2 + payloadLen) return null

        // Проверяет минимальную длину: nonce(12) + tag(16) + хотя бы 1 байт данных
        if (payloadLen < 29) return null

        val nonce = packet.copyOfRange(2, 14)
        val cipherLen = payloadLen - 12 - 16
        val ciphertext = packet.copyOfRange(14, 14 + cipherLen)
        val tag = packet.copyOfRange(14 + cipherLen, 14 + cipherLen + 16)

        return try {
            val cipher = createCipher(key, nonce, encrypt = false)

            // Bouncy Castle (и стандартный JCE) ожидают на входе ciphertext + tag
            val cipherWithTag = ciphertext + tag
            cipher.doFinal(cipherWithTag)
        } catch (_: Exception) {
            // При ошибке аутентификации (неверный тег) будет брошено исключение
            null
        }
    }

    /**
     * normalizeKeyHex приводит ключ к единому формату: 64 HEX-символа в верхнем регистре без разделителей
     *
     * Поддерживаемые форматы входной строки:
     *   22943882F760... — сплошной HEX
     *   0x22,0x94,0x38,... — массив с префиксами 0x
     *   22 94 38 82 ... — байты через пробел
     */
    fun normalizeKeyHex(input: String): String? {
        val withoutPrefixes = input.replace(Regex("(?i)0x"), "")
        val cleaned = withoutPrefixes.replace(Regex("[^0-9A-Fa-f]"), "").uppercase()

        // Возвращает нормализованную строку или null если длина не равна 64 символам
        return if (cleaned.length == 64) cleaned else null
    }

    // hexToKey преобразует HEX-строку ключа в массив байт, возвращает null при ошибке
    fun hexToKey(hex: String): ByteArray? {
        val cleaned = normalizeKeyHex(hex) ?: return null

        return try {
            ByteArray(32) { i ->
                cleaned.substring(i * 2, i * 2 + 2).toInt(16).toByte()
            }
        } catch (_: Exception) {
            null
        }
    }

    // ПРИВАТНОЕ

    // createCipher создаёт и инициализирует шифр ChaCha20-Poly1305
    @SuppressLint("DeprecatedProvider")
    private fun createCipher(key: ByteArray, nonce: ByteArray, encrypt: Boolean): Cipher {
        // Пытается использовать стандартный JCE, если не выходит — Bouncy Castle (для API < 28)
        val cipher = try {
            Cipher.getInstance("ChaCha20-Poly1305")
        } catch (_: Exception) {
            Cipher.getInstance("ChaCha20-Poly1305", "BC")
        }

        val keySpec = SecretKeySpec(key, "ChaCha20")
        val ivSpec = IvParameterSpec(nonce)
        val mode = if (encrypt) Cipher.ENCRYPT_MODE else Cipher.DECRYPT_MODE

        cipher.init(mode, keySpec, ivSpec)
        return cipher
    }
}