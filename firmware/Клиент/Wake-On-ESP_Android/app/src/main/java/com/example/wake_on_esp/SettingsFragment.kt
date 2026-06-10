// Copyright (c) 2026 Otto
// License: GPL-3.0-or-later (see LICENSE)

package com.example.wake_on_esp

import android.Manifest
import android.content.ClipboardManager
import android.content.Context
import android.content.Intent
import android.content.pm.PackageManager
import android.os.Bundle
import android.view.LayoutInflater
import android.view.View
import android.view.ViewGroup
import android.widget.Toast
import androidx.activity.result.contract.ActivityResultContracts
import androidx.core.content.ContextCompat
import androidx.core.view.isVisible
import androidx.fragment.app.Fragment
import androidx.lifecycle.lifecycleScope
import com.example.wake_on_esp.databinding.FragmentSettingsBinding
import com.google.android.material.dialog.MaterialAlertDialogBuilder
import com.journeyapps.barcodescanner.ScanContract
import com.journeyapps.barcodescanner.ScanIntentResult
import com.journeyapps.barcodescanner.ScanOptions
import kotlinx.coroutines.launch

// SettingsFragment для управления настройками подключения, ключом и другими параметрами
class SettingsFragment : Fragment() {

    private var _binding: FragmentSettingsBinding? = null
    private val binding get() = _binding!!

    // qrScanLauncher обработчик результата сканирования QR-кода (вставляет отсканированный ключ в поле ввода)
    private val qrScanLauncher =
        registerForActivityResult(ScanContract()) { result: ScanIntentResult ->
            if (result.contents != null) {
                val hex = result.contents.trim().uppercase()
                binding.etSettingsKey.setText(hex)
            }
        }

    // cameraPermissionLauncher обработчик запроса разрешения на использование камеры
    private val cameraPermissionLauncher = registerForActivityResult(
        ActivityResultContracts.RequestPermission()
    ) { granted ->
        if (granted) launchQrScanner()
        else Toast.makeText(
            requireContext(),
            getString(R.string.perm_camera_needed),
            Toast.LENGTH_LONG
        ).show()
    }

    // onCreateView создаёт и возвращает View для фрагмента
    override fun onCreateView(
        inflater: LayoutInflater,
        container: ViewGroup?,
        savedInstanceState: Bundle?
    ): View {
        _binding = FragmentSettingsBinding.inflate(inflater, container, false)
        return binding.root
    }

    // onViewCreated заполняет поля сохранёнными значениями и назначает обработчики
    override fun onViewCreated(view: View, savedInstanceState: Bundle?) {
        super.onViewCreated(view, savedInstanceState)

        binding.etSettingsHost.setText(Prefs.getHost(requireContext()))
        binding.etSettingsPort.setText(Prefs.getPort(requireContext()).toString())

        val host = Prefs.getHost(requireContext())
        val port = Prefs.getPort(requireContext())
        if (host.isNotEmpty()) {
            binding.tvEspAddress.text = getString(R.string.esp_address_connected, host, port)
            binding.tvEspAddress.visibility = View.VISIBLE
        } else {
            binding.tvEspAddress.visibility = View.GONE
        }

        binding.btnChangeKey.setOnClickListener {
            binding.layoutNewKey.visibility = View.VISIBLE
            binding.layoutKeyStored.visibility = View.GONE
        }

        binding.btnSettingsPaste.setOnClickListener {
            val clipboard =
                requireContext().getSystemService(Context.CLIPBOARD_SERVICE) as ClipboardManager
            val text = clipboard.primaryClip?.getItemAt(0)?.text?.toString()?.trim()
            if (text != null) {
                binding.etSettingsKey.setText(text)
            } else {
                Toast.makeText(requireContext(), "Буфер обмена пуст", Toast.LENGTH_SHORT).show()
            }
        }

        binding.btnSettingsScanQr.setOnClickListener {
            checkCameraAndScan()
        }

        binding.btnSaveSettings.setOnClickListener {
            saveSettings()
        }

        binding.btnRebootEsp.setOnClickListener {
            showRebootConfirmation()
        }

        binding.btnDisconnect.setOnClickListener {
            showDisconnectConfirmation()
        }
    }

    // checkCameraAndScan проверяет разрешение на камеру и запускает сканер
    private fun checkCameraAndScan() {
        when {
            ContextCompat.checkSelfPermission(requireContext(), Manifest.permission.CAMERA)
                    == PackageManager.PERMISSION_GRANTED -> launchQrScanner()

            else -> cameraPermissionLauncher.launch(Manifest.permission.CAMERA)
        }
    }

    // launchQrScanner запускает сканер QR-кодов с настройками в портретной ориентации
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

    // saveSettings проверяет введённые данные и сохраняет их в SharedPreferences
    private fun saveSettings() {
        val host = binding.etSettingsHost.text?.toString()?.trim() ?: ""
        val portStr = binding.etSettingsPort.text?.toString()?.trim() ?: "8888"

        if (host.isEmpty()) {
            binding.tilSettingsHost.error = getString(R.string.error_host_empty)
            return
        }
        binding.tilSettingsHost.error = null

        val port = portStr.toIntOrNull()?.takeIf { it in 1..65535 } ?: 8888

        val newKeyVisible = binding.layoutNewKey.isVisible
        if (newKeyVisible) {
            val keyRaw = binding.etSettingsKey.text?.toString()?.trim() ?: ""
            val keyNormalized = ChaCha20Poly1305.normalizeKeyHex(keyRaw)

            if (keyNormalized == null || ChaCha20Poly1305.hexToKey(keyNormalized) == null) {
                binding.tilSettingsKey.error = getString(R.string.error_key_invalid)
                return
            }

            binding.tilSettingsKey.error = null
            Prefs.saveKey(requireContext(), keyNormalized)

            binding.layoutNewKey.visibility = View.GONE
            binding.layoutKeyStored.visibility = View.VISIBLE
            binding.etSettingsKey.text?.clear()
        }

        Prefs.saveHost(requireContext(), host)
        Prefs.savePort(requireContext(), port)

        if (host.isNotEmpty()) {
            binding.tvEspAddress.text = getString(R.string.esp_address_connected, host, port)
            binding.tvEspAddress.visibility = View.VISIBLE
        }

        Toast.makeText(requireContext(), getString(R.string.settings_saved), Toast.LENGTH_SHORT)
            .show()
        (activity as? MainActivity)?.refreshStatus()
    }

    // showRebootConfirmation показывает диалог подтверждения перезагрузки ESP
    private fun showRebootConfirmation() {
        MaterialAlertDialogBuilder(requireContext())
            .setTitle(getString(R.string.info_reboot_title))
            .setMessage("ESP перезагрузится, подключение будет восстановлено автоматически через несколько секунд.")
            .setNegativeButton(getString(R.string.btn_cancel), null)
            .setPositiveButton("Перезагрузить") { _, _ ->
                rebootEsp()
            }
            .show()
    }

    // rebootEsp отправляет команду перезагрузки на ESP
    private fun rebootEsp() {
        lifecycleScope.launch {
            try {
                val repo = EspRepository(requireContext())
                repo.rebootEsp()
                Toast.makeText(requireContext(), "ESP перезагружается…", Toast.LENGTH_SHORT).show()
            } catch (_: Exception) {
                // В любом случае показывает тост, так как ESP перестанет отвечать
                Toast.makeText(requireContext(), "ESP перезагружается…", Toast.LENGTH_SHORT).show()
            }
        }
    }

    // showDisconnectConfirmation показывает диалог для сброса настроек и возврата к экрану настройки
    private fun showDisconnectConfirmation() {
        MaterialAlertDialogBuilder(requireContext())
            .setTitle("Отключиться")
            .setMessage("Сбросить настройки подключения и вернуться к экрану настройки?")
            .setNegativeButton(getString(R.string.btn_cancel), null)
            .setPositiveButton("Отключиться") { _, _ ->
                Prefs.setConfigured(requireContext(), false)
                val intent = Intent(requireContext(), SetupActivity::class.java)
                intent.flags = Intent.FLAG_ACTIVITY_NEW_TASK or Intent.FLAG_ACTIVITY_CLEAR_TASK
                startActivity(intent)
            }
            .show()
    }

    // onDestroyView освобождает ресурсы View при уничтожении
    override fun onDestroyView() {
        super.onDestroyView()
        _binding = null
    }
}