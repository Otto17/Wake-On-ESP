// Copyright (c) 2026 Otto
// License: GPL-3.0-or-later (see LICENSE)

package com.example.wake_on_esp

import androidx.activity.OnBackPressedCallback
import android.Manifest
import android.content.ClipboardManager
import android.content.Intent
import android.content.pm.PackageManager
import android.os.Bundle
import android.view.View
import android.widget.Toast
import androidx.activity.result.contract.ActivityResultContracts
import androidx.appcompat.app.AppCompatActivity
import androidx.core.content.ContextCompat
import androidx.lifecycle.lifecycleScope
import com.example.wake_on_esp.databinding.ActivitySetupBinding
import com.journeyapps.barcodescanner.ScanContract
import com.journeyapps.barcodescanner.ScanIntentResult
import com.journeyapps.barcodescanner.ScanOptions
import kotlinx.coroutines.launch

// SetupActivity для первичной настройки параметров подключения к ESP
class SetupActivity : AppCompatActivity() {

    private lateinit var binding: ActivitySetupBinding

    // qrScanLauncher обработчик результата сканирования QR-кода
    private val qrScanLauncher =
        registerForActivityResult(ScanContract()) { result: ScanIntentResult ->
            if (result.contents != null) {
                val hex = result.contents.trim().uppercase()
                binding.etKey.setText(hex)
            }
        }

    // cameraPermissionLauncher обработчик запроса разрешения на использование камеры
    private val cameraPermissionLauncher = registerForActivityResult(
        ActivityResultContracts.RequestPermission()
    ) { granted ->
        if (granted) launchQrScanner()
        else Toast.makeText(this, getString(R.string.perm_camera_needed), Toast.LENGTH_LONG).show()
    }

    // onCreate инициализирует UI и предзаполняет поля, если настройки уже существуют
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        binding = ActivitySetupBinding.inflate(layoutInflater)
        setContentView(binding.root)

        setupBackButton()

        // Если настройки уже есть, предзаполняет поля для удобства пользователя
        if (Prefs.isConfigured(this)) {
            binding.etHost.setText(Prefs.getHost(this))
            binding.etPort.setText(Prefs.getPort(this).toString())
            // Ключ не показывается из соображений безопасности
        }

        binding.btnPaste.setOnClickListener {
            val clipboard = getSystemService(CLIPBOARD_SERVICE) as ClipboardManager
            val text = clipboard.primaryClip?.getItemAt(0)?.text?.toString()?.trim()?.uppercase()
            if (text != null) {
                binding.etKey.setText(text)
            } else {
                Toast.makeText(this, "Буфер обмена пуст", Toast.LENGTH_SHORT).show()
            }
        }

        binding.btnScanQr.setOnClickListener {
            checkCameraAndScan()
        }

        binding.btnConnect.setOnClickListener {
            attemptConnect()
        }
    }

    // setupBackButton настраивает обработку кнопки "Назад" для полного выхода из приложения
    private fun setupBackButton() {
        onBackPressedDispatcher.addCallback(
            this,
            object : OnBackPressedCallback(true) {
                override fun handleOnBackPressed() {
                    finishAndRemoveTask()
                }
            }
        )
    }

    // checkCameraAndScan проверяет разрешение на камеру и запускает сканер
    private fun checkCameraAndScan() {
        when {
            ContextCompat.checkSelfPermission(this, Manifest.permission.CAMERA)
                    == PackageManager.PERMISSION_GRANTED -> launchQrScanner()

            else -> cameraPermissionLauncher.launch(Manifest.permission.CAMERA)
        }
    }

    // launchQrScanner запускает сканер QR-кодов с настройками для портретной ориентации
    private fun launchQrScanner() {
        val options = ScanOptions().apply {
            setPrompt("Сканер ключа ESP_ChaCha")
            setBeepEnabled(true)
            setOrientationLocked(true)
            setDesiredBarcodeFormats(ScanOptions.QR_CODE)
            setCaptureActivity(CaptureActivityPortrait::class.java)
        }
        qrScanLauncher.launch(options)
    }

    // attemptConnect проверяет данные, пытается подключиться и сохраняет настройки при успехе
    private fun attemptConnect() {
        val host = binding.etHost.text?.toString()?.trim() ?: ""
        val portStr = binding.etPort.text?.toString()?.trim() ?: "8888"
        val keyRaw = binding.etKey.text?.toString()?.trim() ?: ""

        // Валидация хоста
        if (host.isEmpty()) {
            binding.tilHost.error = getString(R.string.error_host_empty)
            return
        }
        binding.tilHost.error = null

        val port = portStr.toIntOrNull()?.takeIf { it in 1..65535 } ?: 8888

        // Валидация ключа
        val cleanedKey = ChaCha20Poly1305.normalizeKeyHex(keyRaw)
        if (cleanedKey == null) {
            binding.tilKey.error = getString(R.string.error_key_invalid)
            return
        }

        val key = ChaCha20Poly1305.hexToKey(cleanedKey)
        if (key == null) {
            binding.tilKey.error = getString(R.string.error_key_invalid)
            return
        }

        binding.tilKey.error = null

        setLoading(true)

        lifecycleScope.launch {
            try {
                // Пытается отправить тестовую команду для проверки подключения и ключа
                val client = EspClient(host, port, key)
                client.sendCommand("""{"cmd":"get_status"}""")

                // Сохраняет настройки в случае успеха
                Prefs.saveHost(this@SetupActivity, host)
                Prefs.savePort(this@SetupActivity, port)
                Prefs.saveKey(this@SetupActivity, cleanedKey)
                Prefs.setConfigured(this@SetupActivity, true)

                startActivity(Intent(this@SetupActivity, MainActivity::class.java))
                finish()

            } catch (e: Exception) {
                setLoading(false)

                // Обрабатывает разные типы ошибок для вывода понятных сообщений
                val msg = when (e) {
                    is SecurityException -> "Неверный ключ шифрования"
                    is java.net.ConnectException -> "Не удалось подключиться: $host:$port"
                    is java.net.SocketTimeoutException -> "Время ожидания истекло"
                    else -> "Ошибка: ${e.message}"
                }
                Toast.makeText(this@SetupActivity, msg, Toast.LENGTH_LONG).show()
            }
        }
    }

    // setLoading управляет состоянием загрузки, блокируя кнопку и показывая ProgressBar
    private fun setLoading(loading: Boolean) {
        binding.btnConnect.isEnabled = !loading
        binding.layoutProgress.visibility = if (loading) View.VISIBLE else View.GONE
    }
}