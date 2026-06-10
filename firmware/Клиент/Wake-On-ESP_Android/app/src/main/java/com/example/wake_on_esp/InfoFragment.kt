// Copyright (c) 2026 Otto
// License: GPL-3.0-or-later (see LICENSE)

package com.example.wake_on_esp

import android.content.pm.PackageManager
import android.os.Bundle
import android.view.LayoutInflater
import android.view.View
import android.view.ViewGroup
import androidx.core.content.ContextCompat
import androidx.fragment.app.Fragment
import com.example.wake_on_esp.databinding.FragmentInfoBinding
import com.example.wake_on_esp.databinding.ItemInfoRowBinding

// InfoFragment отображает системную информацию об ESP
class InfoFragment : Fragment() {

    private var _binding: FragmentInfoBinding? = null
    private val binding get() = _binding!!

    private var firstLoad = true    // Флаг для однократной анимации скрытия загрузчика

    // onCreateView создаёт и возвращает View для фрагмента
    override fun onCreateView(
        inflater: LayoutInflater, container: ViewGroup?, savedInstanceState: Bundle?
    ): View {
        _binding = FragmentInfoBinding.inflate(inflater, container, false)
        return binding.root
    }

    // onViewCreated инициализирует UI и отображает данные, если они уже есть
    override fun onViewCreated(view: View, savedInstanceState: Bundle?) {
        super.onViewCreated(view, savedInstanceState)
        binding.layoutInfoContent.visibility = View.INVISIBLE
        binding.layoutInfoLoading.visibility = View.VISIBLE

        val info = (activity as? MainActivity)?.lastInfo
        if (info != null) {
            onInfoUpdated(info)
        }
    }

    // onInfoUpdated обновляет все строки таблицы с системной информацией ESP
    fun onInfoUpdated(info: EspRepository.InfoData?) {
        val b = _binding ?: return
        if (info == null) return

        setRow(b.rowSsid, getString(R.string.label_ssid), info.ssid)
        setRow(b.rowIp, getString(R.string.label_ip), info.ip)
        setRow(b.rowMac, getString(R.string.label_mac), info.mac)
        setRssiRow(info.rssi)
        setRow(b.rowHeap, getString(R.string.label_heap), info.heap)
        setRow(b.rowFlash, getString(R.string.label_flash), info.flash)
        setRow(b.rowCpu, getString(R.string.label_cpu), info.cpu)
        setRow(b.rowUptime, getString(R.string.label_uptime), info.uptime)
        setRow(b.rowFirmware, getString(R.string.label_firmware), "v${info.fw}")
        setRow(b.rowSdk, getString(R.string.label_sdk), info.sdk)
        setRow(b.rowCompile, getString(R.string.label_compile), info.compile)
        setRow(b.rowAppVersion, getString(R.string.label_app_version), getAppVersion())

        // При первой загрузке скрывает ProgressBar и показывает контент
        if (firstLoad) {
            firstLoad = false
            b.layoutInfoLoading.visibility = View.GONE
            b.layoutInfoContent.visibility = View.VISIBLE
        }
    }

    // getAppVersion возвращает версию приложения из versionName (app\build.gradle.kts)
    private fun getAppVersion(): String {
        return try {
            val pInfo =
                requireContext().packageManager.getPackageInfo(requireContext().packageName, 0)
            "v${pInfo.versionName}"
        } catch (_: PackageManager.NameNotFoundException) {
            "—"
        }
    }

    /**
     * setRssiRow обновляет строку RSSI: вычисляет проценты, окрашивает столбики шкалы и текст.
     *
     * Формула: -50 dBm → 100%, -75 dBm → 50%, -100 dBm → 0%
     * Уровни шкалы: pct >= 75 → 4 бара, >= 50 → 3, >= 25 → 2, иначе → 1
     * Цвет: >= 60% зелёный, >= 30% оранжевый, < 30% красный
     */
    private fun setRssiRow(dbm: Int) {
        val b = _binding ?: return
        val ctx = requireContext()

        // Вычисляет процент от -100 до -50 dBm и ограничивает в диапазоне 0-100
        val pctClamped = ((dbm + 100) * 2).coerceIn(0, 100)

        // Текст значения, обновляет только при изменении
        val text = "$pctClamped% ($dbm dBm)"
        if (b.tvRssiValue.text.toString() != text) {
            b.tvRssiValue.text = text
        }

        // Определяет количество активных столбиков
        val activeLevel = when {
            pctClamped >= 75 -> 4
            pctClamped >= 50 -> 3
            pctClamped >= 25 -> 2
            else -> 1
        }

        // Определяет цвет по качеству сигнала
        val signalColor = when {
            pctClamped >= 60 -> ContextCompat.getColor(ctx, R.color.rssi_good)
            pctClamped >= 30 -> ContextCompat.getColor(ctx, R.color.rssi_fair)
            else -> ContextCompat.getColor(ctx, R.color.rssi_poor)
        }
        val inactiveColor = ContextCompat.getColor(ctx, R.color.rssi_bar_inactive)

        // Окрашивает столбики шкалы
        listOf(b.rssiBar1, b.rssiBar2, b.rssiBar3, b.rssiBar4).forEachIndexed { index, bar ->
                bar.setBackgroundColor(if (index < activeLevel) signalColor else inactiveColor)
            }

        // Цвет текста совпадает с цветом сигнала
        b.tvRssiValue.setTextColor(signalColor)
    }

    // setRow устанавливает значение в строке, обновляя View только при изменении данных
    private fun setRow(itemBinding: ItemInfoRowBinding, label: String, value: String) {
        itemBinding.tvInfoLabel.text = label
        if (itemBinding.tvInfoValue.text.toString() != value) {
            itemBinding.tvInfoValue.text = value
        }
    }

    // onDestroyView освобождает binding и сбрасывает флаг первой загрузки
    override fun onDestroyView() {
        super.onDestroyView()
        _binding = null
        firstLoad = true
    }
}